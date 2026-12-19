"""v0.7.0/v0.8.0/v0.9.0: one independent DDPG agent (actor+critic+replay) per AP in one joint ns-3 simulation.

Each agent sees only its own AP's newest loss and its own reward (from parse_ap_info, not the
scalar gym reward). Local critics only. Differences from OSCAR_train.py (deliberate): warm-up
actions are sampled in [-1,1] and stored as such (the baseline stores U(0,6) in the replay).
v0.8.0: per-AP + global W&B metrics (design section 7 names; offline unless --online).
v0.9.0: --check also recomputes obs (Test A) and reward (Test D) per AP and checks episode resets (Test E).
v1.1.0: --mode independent (default, above) | global (ONE agent, one CW broadcast to every AP; state = network
loss (sum tx - sum rx)/sum tx, reward = network goodput / (offered load x all STAs x step)) | beb (ns-3 --dryRun
through the same stepping loop, no agent: standard 802.11 measured in the same per-step window).
v1.8.0: --mode central (CTDE): N local actors (each sees only its own loss) + ONE shared critic Q(s_joint, a_joint)
trained on the global goodput reward, joint replay, MADDPG-style actor update (agents/our_ddpg/central.py).
Run from this directory: ../../venv/bin/python OSCAR_multi_ap_train.py --apStaCounts 2,3 --check
"""
import argparse
import csv
import json
import math
import os
import shutil
import subprocess
import sys
import time


parser = argparse.ArgumentParser()
parser.add_argument("--apStaCounts", default="20,40")
parser.add_argument("--simTime", type=float, default=15)
parser.add_argument("--ns3Extra", default="", help="v5.3.0: extra cw.cc options passed through unchanged, comma separated k=v, e.g. staAmpdu=65535,apAmpdu=65535,addBaVo=true,apOwnCw=6;0 (use ; inside a list)")
parser.add_argument("--stepTime", type=float, default=0.01)
parser.add_argument("--historyLength", type=int, default=300)
parser.add_argument("--episodes", type=int, default=1)
parser.add_argument("--start_timesteps", type=int, default=300)
parser.add_argument("--batch_size", type=int, default=32)
parser.add_argument("--expl_noise", type=float, default=0.1)
parser.add_argument("--discount", type=float, default=0.7)
parser.add_argument("--tau", type=float, default=1e-3)
parser.add_argument("--seed", type=int, default=0)
parser.add_argument("--cwReadbackEvery", type=float, default=0.0, help="diagnostic: log STA CW readback every N sim seconds (0 = off)")
parser.add_argument("--trafficStart", type=float, default=0.0, help="diagnostic: time (s) the data sources start (0 = cw.cc default)")
parser.add_argument("--staMaxMissedBeacons", type=int, default=0, help="diagnostic: StaWifiMac MaxMissedBeacons (0 = ns-3 default 10)")
parser.add_argument("--offeredLoad", type=float, default=150.0, help="per-STA offered load in Mbps (cw.cc offeredLoad)")
parser.add_argument("--apHidden", default="", help="v3.4.0 scenario: 1-based AP pairs whose BSSs cannot hear each other, e.g. 1-3 (cw.cc --apHidden)")
parser.add_argument("--hiddenLoss", type=float, default=0.0, help="path loss in dB between hidden pairs (0 = cw.cc default 200)")
parser.add_argument("--apDir", default="", help="v4.2.0 scenario: per-AP traffic direction u (uplink, default), d (downlink) or b (both; the per-STA load in each direction), e.g. u,d,b (cw.cc --apDir)")
parser.add_argument("--apLoads", default="", help="v3.4.0 scenario: per-STA offered load in Mbps per AP, e.g. 150,150,5 (cw.cc --apLoads; default every AP uses --offeredLoad)")
parser.add_argument("--reward", choices=["local", "pf", "spf", "fair"], default="local", help="independent/shared replay reward: local = own goodput (alpha mixes in network goodput); pf = proportional fair, 1 + mean_i log(eps + r_i) / -log(eps), same value for every agent; spf (v4.0.0, RAFA) = station-weighted PF: mean over STAs of ln(max(0.01, Mbps per STA)), mapped affinely so 0.01 Mbps -> 0 and 10 Mbps -> 1 (ADR-0007)")
parser.add_argument("--rewardScale", type=float, default=1.0, help="multiplies the reward stored in replay (central/global/independent/shared; 1 = unchanged)")
parser.add_argument("--alpha", type=float, default=1.0, help="independent/shared: replay reward = alpha*own + (1-alpha)*network goodput reward (1 = strictly local)")
parser.add_argument("--obs", choices=["loss", "hist", "rafa"], default="loss", help="independent/shared state: loss = newest own loss; hist = [newest, mean, std over --obsWindow own steps, own previous action]; rafa (v4.0.0) = own [idle/20, Retry rate, goodput per active STA / min(offered load, 10 Mbps), active STAs/50, CW exponent/6], no loss (forces --extraTraces)")
parser.add_argument("--obsWindow", type=int, default=50, help="steps of the AP's own loss history used by --obs hist")
parser.add_argument("--tag", default="", help="variant label stored in config.json (used by aggregate_bench.py)")
parser.add_argument("--print_every", type=int, default=10)
parser.add_argument("--online", action="store_true", help="sync W&B online (default: offline)")
parser.add_argument("--wandb_project", default="contention_window")
parser.add_argument("--mode", choices=["independent", "global", "beb", "central", "shared", "static", "idlesense", "kw", "ucb", "ucbctx", "dac", "blade", "drlcw", "ccod", "cascade", "coord", "qcsma", "kwdirect"], default="independent")
parser.add_argument("--apCws", default="", help="static mode only: fixed CW per AP, e.g. 64,512 (no agent; cw.cc applies it from t=0)")
parser.add_argument("--cwLo", type=int, default=16, help="v4.1.0 cw.cc --cwLo: lower CW clamp (static --apCws and agent actions)")
parser.add_argument("--cwExpLo", type=float, default=0.0, help="v4.1.0: lowest CW exponent a of the controller modes (CW = 2^(4+a)); 0 = CW 16")
parser.add_argument("--cwExpHi", type=float, default=6.0, help="v4.1.0: highest CW exponent a (6 = CW 1024; 11 = CW 32768, with --cwHi 32767)")
parser.add_argument("--lyTau", type=float, default=0.3, help="cascade/coord: L2 probe window in seconds")
parser.add_argument("--lyAlpha", type=float, default=1.0, help="cascade/coord: alpha of the utility L2 ascends")
parser.add_argument("--lyDelta", type=float, default=0.35, help="cascade/coord: L2 probe size (log2 units of the target collision probability)")
parser.add_argument("--lyEta", type=float, default=0.25, help="cascade/coord: L2 step size")
parser.add_argument("--lyEtaMin", type=float, default=0.0, help="kwdirect: floor for the step size after reverts (0 = old behaviour, step size can halve to zero)")
parser.add_argument("--lyBestDecay", type=float, default=0.0, help="kwdirect: on a revert the best-seen utility moves this fraction toward the current one (0 = old behaviour)")
parser.add_argument("--rafaDlObs", action="store_true", help="v4.2.0: rafa obs for APs with --apDir d: Retry = failed attempts / (failed + delivered), active = STA count (cw.cc retry and active are uplink-only)")
parser.add_argument("--lyShrink", type=float, default=0.05, help="cascade/coord: L2 offset shrinkage per update")
parser.add_argument("--lyTol", type=float, default=0.02, help="cascade/coord: L2 guard tolerance (relative)")
parser.add_argument("--lyFloorMu", type=float, default=20.0, help="cascade/coord/qcsma/kwdirect with --floors: L2 penalty weight on the relative shortfall below each floor")
parser.add_argument("--lyBeta", type=float, default=0.5, help="coord/qcsma with --floors: weight of the virtual queues in the L3 weights")
parser.add_argument("--lyObjective", choices=["util", "delay"], default="util", help="kwdirect: L2 objective; delay = -ln(worst-AP mean p95 delay), needs --delayWindow and --extraTraces; floors act as throughput floors")
parser.add_argument("--lyDetectDelta", type=float, default=0.05, help="Page-Hinkley tolerance (relative)")
parser.add_argument("--lyDetectLam", type=float, default=3.0, help="Page-Hinkley alarm threshold (relative)")
parser.add_argument("--lyDetect", action="store_true", help="cascade/coord/qcsma/kwdirect: Page-Hinkley change detector resets L2 and L3")
parser.add_argument("--lyPeriod", type=int, default=20, help="coord: env steps per L3 decision")
parser.add_argument("--lyMute", type=float, default=8192.0, help="coord: CW of a muted BSS")
parser.add_argument("--cwHi", type=int, default=1024, help="v4.1.0 cw.cc --cwHi: upper CW clamp, at most 32767")
parser.add_argument("--cwGateC", action="store_true", help="v4.1.0 Gate C: apply agent/controller CW only every --gateCEvery steps, rounded to 2^k-1 (cw.cc --cwGateC)")
parser.add_argument("--gateCEvery", type=int, default=10)
parser.add_argument("--cwHold", action="store_true", help="v4.1.0 static: rewrite the CW to every BSS each step, so STAs keep the exact value between beacons (cw.cc --cwHold)")
parser.add_argument("--schedA", default="", help="v4.1.0 static: two-phase schedule, 1-based APs active in phase A, e.g. 1,3; the others use --schedMuteCw (cw.cc --schedA)")
parser.add_argument("--schedB", default="", help="v4.1.0 static: 1-based APs active in phase B (default: the APs not in --schedA)")
parser.add_argument("--schedPeriodSteps", type=int, default=0, help="v4.1.0 static: schedule period in steps of --stepTime")
parser.add_argument("--schedASteps", type=int, default=0, help="v4.1.0 static: length of phase A in steps")
parser.add_argument("--schedMuteCw", type=int, default=32767, help="v4.1.0 static: CW of an AP outside its phase")
parser.add_argument("--check", action="store_true", help="assert per-AP isolation every step")
parser.add_argument("--algo", choices=["ddpg", "td3"], default="ddpg", help="learner for independent/global/shared (td3: twin critics, delayed actor, target smoothing)")
parser.add_argument("--varySeeds", action="store_true", help="episode e uses ns-3 seed (seed+1)+1000*e instead of the same seed every episode")
parser.add_argument("--saveActor", default="", help="after training save every agent to DIR/agent<i>_{actor,critic,...}")
parser.add_argument("--loadActor", default="", help="load agents from DIR/agent<i>_* before the run (use with --eval)")
parser.add_argument("--eval", action="store_true", help="frozen evaluation: needs --loadActor; no exploration noise, no warm-up, no replay, no training")
parser.add_argument("--cwMinOnly", action="store_true", help="agent action sets CWmin only; CWmax stays 1023 so BEB doubling is kept (multi-AP agent modes)")
parser.add_argument("--idleTarget", type=float, default=0.0, help="idlesense / --residual: target mean idle slots per backoff gap (0 = cw.cc default 5.68)")
parser.add_argument("--idleEps", type=float, default=0.0, help="idlesense / --residual: eps in CW = 2 CW / (2 + eps CW) (0 = cw.cc default 0.001)")
parser.add_argument("--idleUp", type=float, default=0.0, help="idlesense / --residual: multiplicative CW increase 1/alpha (0 = cw.cc default 1.2)")
parser.add_argument("--residual", action="store_true", help="independent/shared: action = Delta log2 CW in [-2, 2] around the per-AP IdleSense CW (cw.cc --residual)")
parser.add_argument("--staSchedule", default="", help="cw.cc --staSchedule: per-STA on/off windows ap:first-last:start:stop[/...]")
parser.add_argument("--scenarioPool", default="", help="JSON list of scenario dicts (apStaCounts, optional apLoads/apHidden/hiddenLoss/staSchedule/rewardNorm); episode e draws one at random (seeded by --seed). Mode shared only, no --check")
parser.add_argument("--useRts", action="store_true", help="cw.cc --useRts: RTS/CTS for every frame")
parser.add_argument("--rewardNorm", type=float, default=0.0, help="cw.cc --rewardNorm: fixed per-STA reward divisor in Mbps (0 = per-AP offered load)")
parser.add_argument("--extraTraces", action="store_true", help="cw.cc --extraTraces: add retry, active, txfail, idle columns (idle = AP-sensed mean backoff idle slots per step) to trace.csv")
parser.add_argument("--obsIdle", action="store_true", help="independent/shared: state = the AP's own mean idle slots / 20 (clipped to 1) instead of its loss ratio (cw.cc --obsIdle)")
parser.add_argument("--ctrlTau", type=float, default=0.2, help="kw/ucb: probe / pull window in seconds (paper: 0.2)")
parser.add_argument("--kwDelta", type=float, default=0.2, help="kw: probe size in y = log(lam/(1-lam)) (paper: 0.2)")
parser.add_argument("--kwEta", type=float, default=0.1, help="kw: step size (paper: 0.1)")
parser.add_argument("--ucbC", type=float, default=0.3, help="ucb: exploration constant")
parser.add_argument("--fairAlpha", type=float, default=1.0, help="v4.0.0 --reward fair: alpha of the station-weighted alpha-fair reward when acting/evaluating (with --alphaInput it is also the input)")
parser.add_argument("--alphaInput", action="store_true", help="v4.0.0 RAFA step 2: alpha/4 is an extra actor input; training draws alpha per episode from --alphaSet and relabels every replay batch with fresh alphas")
parser.add_argument("--alphaSet", default="0,0.5,1,2,4", help="alphas used with --alphaInput")
parser.add_argument("--floorLambda", type=float, default=0.0, help="v4.0.0 --reward fair: training-only floor penalty lambda * sum_i max(0, floor_i - xbar_i) / sum_i floor_i (xbar = EMA of AP Mbps, 50-step time constant)")
parser.add_argument("--floors", default="", help="per-AP floors in Mbps for --floorLambda (comma-separated, from the BEB references)")
parser.add_argument("--poolRR", action="store_true", help="v4.0.0 --scenarioPool: round-robin without replacement (a fresh random order every len(pool) episodes); pool entries may carry per-AP \"floors\" for --floorLambda")
parser.add_argument("--noiseDist", choices=["gaussian", "gumbel", "gumbel-raw"], default="gaussian", help="v4.0.0 exploration noise on the action, scale max_action*expl_noise: gaussian = N(0,s); gumbel = Gumbel centred to mean 0 with SD s; gumbel-raw = Gumbel(0, scale s), not centred")
parser.add_argument("--bladeNobs", type=int, default=300, help="blade: events (idle slots + transmission events) per MAR sample (paper Algorithm 1: 300)")
parser.add_argument("--bladeMarTar", type=float, default=0.1, help="blade: target MAR (paper: 0.1)")
parser.add_argument("--bladeMarMax", type=float, default=0.35, help="blade: MAR_max (paper: 0.35)")
parser.add_argument("--bladeMinc", type=float, default=500.0, help="blade: M_inc (paper: 500)")
parser.add_argument("--bladeMdec", type=float, default=0.95, help="blade: M_dec (paper: 0.95)")
parser.add_argument("--bladeAinc", type=float, default=15.0, help="blade: A_inc (paper: 15)")
parser.add_argument("--dacBeacon", type=float, default=0.1, help="dac: update period in seconds (paper: one beacon interval, 0.1 s)")
parser.add_argument("--dacTe", type=float, default=9e-6, help="dac: empty-slot time Te in seconds (HE slot 9 us)")
parser.add_argument("--dacTc", type=float, default=257e-6, help="dac: collision duration Tc in seconds (inference for HE 20 MHz MCS 11, see docs/results/m2b-specs-v4.0.0.md)")
parser.add_argument("--dacPcol", type=float, default=0.0, help="dac: target collision probability (0 = 1 - exp(-sqrt(2 Te / Tc)), paper Eq. 20)")
parser.add_argument("--dacCw0", type=float, default=16.0, help="dac: starting CW (not stated in the paper)")
parser.add_argument("--drlRefThp", default="", help="drlcw: per-AP CSMA (BEB) reference goodput in Mbps, comma-separated (reward baseline, paper Eq. 2)")
parser.add_argument("--drlRefPer", default="", help="drlcw: per-AP CSMA (BEB) reference packet-error ratio, comma-separated")
parser.add_argument("--delayWindow", type=float, default=0.0, help="cw.cc --delayWindow: per-AP delay mean/p95 (ms) per window of this many seconds, logged as dmean,dp95,dn in trace.csv (drlcw sets it to --drlInterval; use it on a BEB run to make the drlcw delay reference)")
parser.add_argument("--drlDelayRef", default="", help="drlcw: CSV from drlcw_refs.py --delay (one BEB mean-over-APs p95 delay in seconds per decision); d_tail is scaled so BEB = 0.1 s, the paper's CSMA value (DECISION, see docs/results/m2b-specs-v4.0.0.md). Empty = the paper's raw d_tail")
parser.add_argument("--drlRef", default="", help="drlcw: JSON from drlcw_refs.py --write (thp, per, delay of one BEB run); overrides --drlRefThp/--drlRefPer/--drlDelayRef")
parser.add_argument("--drlInterval", type=float, default=0.5, help="drlcw: decision interval in seconds (paper: 0.5)")
parser.add_argument("--ccodHist", type=int, default=300, help="ccod: loss-history length fed to the CCOD agent (agents/ddpg, RLinWiFi; CCOD_train.py: 300)")
args = parser.parse_args()
if args.obs == "rafa" or args.mode in ("ucbctx", "dac", "blade", "drlcw", "cascade", "coord", "qcsma", "kwdirect") or args.delayWindow > 0:
    args.extraTraces = True  # idle, Retry and active-STA fields come from cw.cc --extraTraces

# W&B mode must be decided before wandb is imported.
if not args.online:
    os.environ.setdefault("WANDB_MODE", "offline")

import numpy as np  # noqa: E402
import torch  # noqa: E402
import wandb  # noqa: E402

from agents.our_ddpg.Our_DDPG import DDPG  # noqa: E402
from agents.our_ddpg.TD3 import TD3  # noqa: E402
from agents.our_ddpg.preprocessor import Preprocessor  # noqa: E402
from agents.our_ddpg.central import CentralDDPG  # noqa: E402
from agents.our_ddpg.utils import JointReplayBuffer, ReplayBuffer  # noqa: E402
from config import wandb_entity  # noqa: E402
from exceptions import AlreadyRunningException  # noqa: E402
from drlcw import DrlCW  # noqa: E402
from ap_layered_v4_1_0 import Cascade, Coordinated, KWDirect, QCsma  # noqa: E402
from ap_controllers import BLADE, DAC, KW, UCB, UCBCtx, parse_hidden  # noqa: E402
from multi_ap import PAYLOAD_BITS, jain, parse_ap_info, reshape_obs, step_metrics  # noqa: E402
from wrappers import EnvWrapper  # noqa: E402

counts = [int(c) for c in args.apStaCounts.split(",")]
n = len(counts)
assert n > 1, "multi-AP trainer needs >1 AP (use OSCAR_train.py for one)"
steps_per_ep = int(args.simTime / args.stepTime)
state_dim = action_dim = 1
max_action = 1
real_max_action = 6
EXP_LO, EXP_SPAN = args.cwExpLo, args.cwExpHi - args.cwExpLo  # default 0, 6: the original mapping
OFFERED_MBPS = args.offeredLoad  # per-STA offered load, cw.cc offeredLoad
LOADS = [float(x) for x in args.apLoads.split(",")] if args.apLoads else [OFFERED_MBPS] * len(args.apStaCounts.split(","))  # per-AP, per-STA load
assert len(LOADS) == n and min(LOADS) > 0, "--apLoads: one positive load per AP"
OFFERED_TOTAL = sum(c * l for c, l in zip(counts, LOADS))  # network offered load in Mbps (all STAs)
def dir_scaled(loads, apdir):
    """Mirror cw.cc: direction b offers the per-STA load twice, so the reward divisor doubles (--apDir)."""
    dirs = apdir.split(",") if apdir else ["u"] * len(loads)
    assert len(dirs) == len(loads) and set(dirs) <= {"u", "d", "b"}, "--apDir: one of u, d, b per AP"
    return [l * (2 if d == "b" else 1) for l, d in zip(loads, dirs)]


DIRS = args.apDir.split(",") if args.apDir else ["u"] * n
NORM_LOADS = dir_scaled([args.rewardNorm] * n if args.rewardNorm > 0 else LOADS, args.apDir)  # per-STA reward divisor, mirrors cw.cc --rewardNorm and --apDir
NORM_TOTAL = sum(c * l for c, l in zip(counts, NORM_LOADS))

torch.manual_seed(args.seed)
np.random.seed(args.seed)

sim_args = {"simTime": args.simTime, "envStepTime": args.stepTime, "historyLength": args.historyLength,
            "agentType": "continuous", "scenario": "basic", "apStaCounts": args.apStaCounts,
            "seed": args.seed + 1, "offeredLoad": "%g" % args.offeredLoad}  # ns-3 rejects seed 0, so ns-3 seed = python seed + 1
if args.apHidden:
    sim_args["apHidden"] = args.apHidden
if args.hiddenLoss > 0:
    sim_args["hiddenLoss"] = args.hiddenLoss
if args.apLoads:
    sim_args["apLoads"] = args.apLoads
if args.apDir:
    sim_args["apDir"] = args.apDir
if args.staSchedule:
    sim_args["staSchedule"] = args.staSchedule
pool = json.load(open(args.scenarioPool)) if args.scenarioPool else []
assert not pool or (args.mode == "shared" and (args.poolRR or not args.check)), "--scenarioPool: mode shared only; --check only with --poolRR (v4.0.0)"
if args.useRts:
    sim_args["useRts"] = "true"
if args.rewardNorm > 0:
    sim_args["rewardNorm"] = "%g" % args.rewardNorm
if args.extraTraces:
    sim_args["extraTraces"] = "true"
if args.mode == "blade":
    sim_args["bladeCounts"] = "true"  # idle slots and backoff gaps per step for BLADE's MAR
if args.mode == "drlcw":
    args.delayWindow = args.drlInterval  # cw.cc publishes per-AP delay mean / p95 once per decision interval
if args.delayWindow > 0:
    sim_args["delayWindow"] = "%g" % args.delayWindow
if args.cwReadbackEvery > 0:
    sim_args["cwReadbackEvery"] = args.cwReadbackEvery
for kv in [x for x in args.ns3Extra.split(",") if x]:
    k, v = kv.split("=", 1)
    sim_args[k] = v.replace(";", ",")  # v5.3.0
if args.trafficStart > 0:
    sim_args["trafficStart"] = args.trafficStart
if args.staMaxMissedBeacons > 0:
    sim_args["staMaxMissedBeacons"] = args.staMaxMissedBeacons
static_cws = [int(c) for c in args.apCws.split(",")] if args.apCws else []
assert (args.mode == "static") == bool(static_cws), "--mode static needs --apCws (and only static takes it)"
assert 1 <= args.cwLo <= args.cwHi <= 32767, "--cwLo/--cwHi: need 1 <= cwLo <= cwHi <= 32767"
assert not static_cws or (len(static_cws) == n and all(args.cwLo <= c <= args.cwHi for c in static_cws)), "--apCws: one CW in --cwLo..--cwHi (default 16..1024) per AP"
assert (args.cwLo, args.cwHi) == (16, 1024) or args.mode in ("static", "cascade", "coord", "qcsma", "kwdirect", "shared"), "--cwLo/--cwHi: static, layered controller and shared (v4.2.0 wide RAFA) modes only"
assert not (args.cwHold or args.schedA) or (args.mode == "static" and not args.cwMinOnly), "--cwHold/--schedA: static mode only, without --cwMinOnly"
assert bool(args.schedA) == (args.schedPeriodSteps > 0) and (not args.schedA or 1 <= args.schedASteps < args.schedPeriodSteps), "--schedA needs 1 <= --schedASteps < --schedPeriodSteps"
SCHED = None
gatec_held = {}
if args.cwGateC:
    assert not static_cws and args.mode not in ("beb", "idlesense"), "--cwGateC: agent/controller modes only"
    sim_args["cwGateC"] = "true"
    sim_args["gateCEvery"] = args.gateCEvery
if static_cws:
    sim_args["apCws"] = args.apCws
    if (args.cwLo, args.cwHi) != (16, 1024):
        sim_args["cwLo"], sim_args["cwHi"] = args.cwLo, args.cwHi
    if args.cwHold:
        sim_args["cwHold"] = "true"
    if args.schedA:
        in_a = [str(i + 1) in args.schedA.split(",") for i in range(n)]
        in_b = [str(i + 1) in args.schedB.split(",") for i in range(n)] if args.schedB else [not a for a in in_a]
        SCHED = (in_a, in_b)
        sim_args.update(schedA=args.schedA, schedPeriodSteps=args.schedPeriodSteps, schedASteps=args.schedASteps, schedMuteCw=args.schedMuteCw)
        if args.schedB:
            sim_args["schedB"] = args.schedB
if args.mode in ("beb", "idlesense"):
    sim_args["dryRun"] = "true"  # cw.cc skips setApCw for actions; beb keeps CW 16..1024, idlesense moves it by sensing (cw.cc --idleSense)
assert not (args.residual or args.obsIdle) or args.mode in ("independent", "shared"), "--residual/--obsIdle only for independent/shared"
if args.mode == "idlesense" or args.residual:
    sim_args["idleSense"] = "true"
    for k in ("idleTarget", "idleEps", "idleUp"):
        if getattr(args, k) > 0:
            sim_args[k] = getattr(args, k)
if args.residual:
    sim_args["residual"] = "true"
if args.obsIdle:
    sim_args["obsIdle"] = "true"
n_agents = {"independent": n, "global": 1, "beb": 0, "central": 0, "shared": 1, "static": 0, "idlesense": 0, "kw": 0, "ucb": 0, "ucbctx": 0, "dac": 0, "blade": 0, "drlcw": 0, "ccod": 0, "cascade": 0, "coord": 0, "qcsma": 0, "kwdirect": 0}[args.mode]  # central: one CentralDDPG object; shared: one DDPG for all APs
LOCAL_MODES = ("independent", "shared")
assert args.obs == "loss" or args.mode in LOCAL_MODES, "--obs hist only for independent/shared"
assert args.alpha == 1.0 or args.mode in LOCAL_MODES, "--alpha only for independent/shared"
assert args.reward == "local" or (args.mode in LOCAL_MODES and args.alpha == 1.0), "--reward pf only for independent/shared with --alpha 1 (pf replaces the mix)"
assert 0.0 <= args.alpha <= 1.0 and 1 <= args.obsWindow <= args.historyLength
local_dim = {"hist": 4, "rafa": 6 if args.alphaInput else 5}.get(args.obs, 1)
AGENT_MODES = ("independent", "global", "shared")
assert args.algo == "ddpg" or args.mode in AGENT_MODES, "--algo td3 only for independent/global/shared"
assert not (args.saveActor or args.loadActor or args.eval) or args.mode in AGENT_MODES + ("ccod", "drlcw"), "--saveActor/--loadActor/--eval only for independent/global/shared"
assert args.eval == bool(args.loadActor), "--eval needs --loadActor (and --loadActor needs --eval)"
assert not (args.eval and args.saveActor), "--eval does not train, so there is nothing to --saveActor"
assert not args.cwMinOnly or args.mode in AGENT_MODES + ("central", "static"), "--cwMinOnly only for agent modes and static (v4.1.0: static CWmin, doubling kept)"
if args.cwMinOnly:
    sim_args["cwMinOnly"] = "true"
learning = not args.eval  # eval: frozen actors, no noise, no warm-up, no replay, no training
expl_noise = 0.0 if args.eval else args.expl_noise
ns3_seeds = [args.seed + 1 + (1000 * e if args.varySeeds else 0) for e in range(args.episodes)]


def local_states(S_rows, prev_acts):
    """Per-AP local state from that AP's OWN history row only (row 0 = newest loss)."""
    if args.obs == "loss":
        return S_rows[:, :1].copy()
    w = S_rows[:, :args.obsWindow]
    return np.stack([S_rows[:, 0], w.mean(1), w.std(1), prev_acts], 1).astype(np.float32)

try:
    git_rev = subprocess.check_output(["git", "describe", "--tags", "--always", "--dirty"], stderr=subprocess.DEVNULL,
                                      cwd=os.path.dirname(os.path.abspath(__file__))).decode().strip()
except (OSError, subprocess.CalledProcessError):
    git_rev = "unknown"

out_dir = "results/multi-ap-%s" % time.strftime("%Y%m%d-%H%M%S")
try:  # parallel lanes can start in the same second; makedirs is the atomic check (exists-then-create raced)
    os.makedirs(out_dir)
except FileExistsError:
    out_dir += "-p%d" % os.getpid()
    os.makedirs(out_dir)
with open(os.path.join(out_dir, "config.json"), "w") as f:
    json.dump(dict(vars(args), ns3_seed=args.seed + 1, ns3_seeds=ns3_seeds, counts=counts, git_rev=git_rev), f)
trace_f = open(os.path.join(out_dir, "trace.csv"), "w", newline="")
trace = csv.writer(trace_f)
trace.writerow(["episode", "step", "ap", "state", "action", "real_action", "reward", "next_state", "cw_set",
                "cw_ap", "loss", "rx", "tx", "pp_mean", "pp_std", "actor_loss", "critic_loss"] + (["retry", "active", "txfail", "idle"] if args.extraTraces else []) + (["dmean", "dp95", "dn"] if args.delayWindow > 0 else []))

run = wandb.init(name="%s %s s%d" % (args.apStaCounts, args.mode, args.seed), entity=os.environ.get("WANDB_ENTITY", wandb_entity),
                 project=args.wandb_project, tags=["multi-ap", "mode-" + args.mode, git_rev], reinit=True,
                 config=dict(vars(args), AP_Count=n, Stations_Per_AP=counts))

Learner = TD3 if args.algo == "td3" else DDPG
agents = [Learner(local_dim, action_dim, max_action, args.discount, args.tau) for _ in range(n_agents)]
if args.loadActor:
    for i, a in enumerate(agents):
        a.load(os.path.join(args.loadActor, "agent%d" % i))
replays = [ReplayBuffer(local_dim, action_dim) for _ in range(n_agents)]  # --reward fair: replaced by TeamReplay below
ccod_agent = None
if args.mode == "ccod":  # CCOD as in CCOD_train.py (RLinWiFi agent), one CW for all APs (Global form); calls follow agents/ddpg/teacher.py train()
    from agents.ddpg.agent import Agent as CcodAgent, Config as CcodConfig  # noqa: E402
    from agents.ddpg.preprocessor import Preprocessor as CcodPre  # noqa: E402
    ccod_pre = CcodPre(False).preprocess
    ccod_agent = CcodAgent(args.ccodHist, action_size=1, config=CcodConfig(buffer_size=4 * steps_per_ep, batch_size=32, gamma=0.7, tau=1e-3,
                           lr_actor=4e-4, lr_critic=4e-3, update_every=1), actor_layers=[8, 128, 16], critic_layers=[8, 128, 16])
    if args.loadActor:
        ccod_agent.actor_local.load_state_dict(torch.load(os.path.join(args.loadActor, "ccod_actor.pt"), map_location="cpu"))
        ccod_agent.critic_local.load_state_dict(torch.load(os.path.join(args.loadActor, "ccod_critic.pt"), map_location="cpu"))
central = CentralDDPG(n, max_action, args.discount, args.tau) if args.mode == "central" else None
joint = JointReplayBuffer(n) if args.mode == "central" else None
preprocess = Preprocessor(False).preprocess


def scalar(x):
    return float(x.detach().cpu().item()) if hasattr(x, "detach") else float(x)


def agent_loss(i, name):
    """Loss of the agent that acts for AP i (independent: own; global: the shared one; beb: none -> 0)."""
    if args.mode in ("beb", "static", "idlesense", "kw", "ucb", "ucbctx", "dac", "blade", "drlcw", "ccod", "cascade", "coord", "qcsma", "kwdirect"):
        return 0.0
    if args.mode == "central":
        return scalar(central.actor_losses[i] if name == "actor_loss" else central.critic_loss)
    return scalar(getattr(agents[i if args.mode == "independent" else 0], name))


def global_reward(recs):
    """Network goodput normalized by offered load of all STAs (global and central modes)."""
    rx_g = sum(r["rx"] for r in recs)
    return min(1.0, max(0.0, rx_g * PAYLOAD_BITS / 1e6 / (NORM_TOTAL * args.stepTime)))


PF_EPS = 1e-3


def pf_reward(r_own):
    """Proportional-fair team reward from the per-AP normalized goodputs: 0 at zero goodput, about 1 at full load."""
    r_own = np.asarray(r_own, dtype=np.float64)
    return float(min(1.0, max(0.0, 1.0 + np.log(PF_EPS + r_own).mean() / -np.log(PF_EPS))))


SPF_EPS_MBPS = 0.01   # per-STA throughput floor inside the log, as in gc_analysis.py
SPF_TOP_MBPS = 10.0   # per-STA throughput that maps to reward 1 (equal-load cells offer 10 Mbps per STA)
RAFA_IDLE_SCALE, RAFA_ACTIVE_SCALE = 20.0, 50.0  # input scales, ADR-0007


def spf_reward(recs):
    """Station-weighted PF team reward: sum_i n_i ln(max(eps, x_i / n_i)) / sum n_i, mapped affinely to [0, 1]."""
    ln_eps, num = math.log(SPF_EPS_MBPS), 0.0
    for r, c in zip(recs, counts):
        y = r["rx"] * PAYLOAD_BITS / 1e6 / args.stepTime / c
        num += c * math.log(max(SPF_EPS_MBPS, y))
    u = num / sum(counts)
    return float(min(1.0, max(0.0, (u - ln_eps) / (math.log(SPF_TOP_MBPS) - ln_eps))))


def rafa_states(recs, acts_prev, loads=None, aps=None):
    """Per-AP RAFA input from that AP's own record only (idle slots, Retry rate, goodput per active STA / offered load,
    active STAs, own CW exponent). acts in [-1, 1]; CW exponent = 3 (acts + 1) = real action / 6 after scaling."""
    loads = LOADS if loads is None else loads
    aps = range(len(recs)) if aps is None else aps  # AP index of each record (for per-AP direction and STA count)
    out = np.zeros((len(recs), local_dim), dtype=np.float32)
    for i, (r, ap) in enumerate(zip(recs, aps)):
        retry, active = r["retry"], r["active"]
        if args.rafaDlObs and DIRS[ap] == "d":
            att = r["txfail"] + r["rx"]
            retry, active = (r["txfail"] / att if att > 0 else 0.0), float(counts[ap])
        act = max(1.0, active)
        gp = r["rx"] * PAYLOAD_BITS / 1e6 / args.stepTime / act
        out[i] = [min(1.0, r["idle"] / RAFA_IDLE_SCALE), min(1.0, max(0.0, retry)), min(1.0, gp / min(loads[i], SPF_TOP_MBPS)),
                  min(1.0, active / RAFA_ACTIVE_SCALE), (acts_prev[i] + 1.0) / 2.0] + ([CUR_ALPHA / 4.0] if args.alphaInput else [])
    return out


ALPHA_SET = [float(a) for a in args.alphaSet.split(",")]
assert args.reward != "fair" or (args.mode == "shared" and args.obs == "rafa"), "--reward fair: --mode shared --obs rafa only"
assert not args.alphaInput or args.reward == "fair", "--alphaInput needs --reward fair"
assert args.floorLambda == 0 or args.floors or args.scenarioPool, "--floorLambda needs --floors (or pool entries with floors)"
FLOORS = [float(f) for f in args.floors.split(",")] if args.floors else []
MAXAP = 4
CUR_ALPHA = args.fairAlpha  # alpha used for acting (input) and for the stored reward this episode
alpha_rng = np.random.RandomState(args.seed + 11)
assert not FLOORS or len(FLOORS) == n or args.scenarioPool, "--floors: one value per AP"


def fair_reward_batch(x, cnt, alphas):
    """Station-weighted alpha-fair team reward for a batch. x, cnt: [B, MAXAP] AP Mbps and station counts (0 = no AP);
    alphas: [B]. The reward maps the alpha-fair certainty equivalent per station, M = (mean_s y_s^(1-a))^(1/(1-a))
    (geometric mean at a = 1), affinely in ln M so 0.01 Mbps -> 0 and 10 Mbps -> 1. Monotone in U_alpha for fixed counts;
    equal to --reward spf at alpha 1."""
    x, cnt, alphas = np.asarray(x, np.float64), np.asarray(cnt, np.float64), np.asarray(alphas, np.float64)
    y = np.maximum(SPF_EPS_MBPS, x / np.maximum(cnt, 1.0))
    w = cnt / cnt.sum(1, keepdims=True)
    ln_m = np.empty(len(x))
    one = np.isclose(alphas, 1.0)
    ln_m[one] = (w[one] * np.log(y[one])).sum(1)
    a = alphas[~one][:, None]
    if (~one).any():
        ln_m[~one] = np.log((w[~one] * y[~one] ** (1.0 - a)).sum(1)) / (1.0 - a[:, 0])
    lo, hi = math.log(SPF_EPS_MBPS), math.log(SPF_TOP_MBPS)
    return np.clip((ln_m - lo) / (hi - lo), 0.0, 1.0)


class TeamReplay(ReplayBuffer):
    """Shared-actor replay that also keeps every AP's Mbps and station count, so a batch can be relabelled with fresh
    alphas (alpha input = last state column) and its reward recomputed; the floor penalty is stored and not relabelled."""
    def __init__(self, state_dim, action_dim, max_size=int(1e6)):
        ReplayBuffer.__init__(self, state_dim, action_dim, max_size)
        self.x = np.zeros((max_size, MAXAP))
        self.cnt = np.zeros((max_size, MAXAP))
        self.pen = np.zeros((max_size, 1))

    def add_team(self, state, action, next_state, reward, done, x, cnt, pen):
        k = self.ptr
        self.add(state, action, next_state, reward, done)
        self.x[k] = 0.0
        self.cnt[k] = 0.0
        self.x[k, :len(x)] = x
        self.cnt[k, :len(cnt)] = cnt
        self.pen[k] = pen

    def sample(self, batch_size):
        ind = np.random.randint(0, self.size, size=batch_size)
        st, nst, rw = self.state[ind].copy(), self.next_state[ind].copy(), self.reward[ind].copy()
        if args.alphaInput:
            al = np.array(ALPHA_SET)[np.random.randint(0, len(ALPHA_SET), size=batch_size)]
            st[:, -1] = al / 4.0
            nst[:, -1] = al / 4.0
            rw = (args.rewardScale * (fair_reward_batch(self.x[ind], self.cnt[ind], al) - self.pen[ind, 0]))[:, None]
        f = lambda v: torch.FloatTensor(v).to(self.device)
        return f(st), f(self.action[ind]), f(nst), f(rw), f(self.not_done[ind])


if args.reward == "fair":
    replays = [TeamReplay(local_dim, action_dim) for _ in range(n_agents)]


def explore_noise(scale):
    if args.noiseDist == "gaussian":
        return np.random.normal(0, scale)
    if args.noiseDist == "gumbel-raw":
        return np.random.gumbel(0.0, scale)
    beta = scale * math.sqrt(6.0) / math.pi  # SD of Gumbel(beta) is pi beta / sqrt 6; subtract the mean (Euler gamma * beta)
    return np.random.gumbel(0.0, beta) - 0.5772156649015329 * beta


fails = []


def check(cond, msg):
    if not cond:
        fails.append(msg)
        print("CHECK FAIL:", msg)


if args.check:
    param_ids = [{p.data_ptr() for net in (a.actor, a.actor_target, a.critic, a.critic_target)
                  for p in net.parameters()} for a in agents]
    for i in range(n_agents):
        for j in range(i + 1, n_agents):
            check(not (param_ids[i] & param_ids[j]), "agents %d,%d share parameters" % (i, j))
    check(len({id(r) for r in replays}) == n_agents, "replay buffers are not distinct")

if args.mode == "central" and args.check:
    # Execution isolation: an actor only ever receives a [B, 1] tensor; during execution B == 1 and the value is s_i.
    exec_probe = {"expect": None}

    def make_hook(i):
        def hook(module, inp):
            x = inp[0]
            check(x.dim() == 2 and x.shape[1] == 1, "actor %d input shape %s is not [B,1]" % (i, tuple(x.shape)))
            if exec_probe["expect"] is not None:
                check(x.shape[0] == 1 and abs(float(x[0, 0]) - float(exec_probe["expect"][i])) < 1e-6,
                      "actor %d execution input is not its own s_i" % i)
        return hook
    for i, a in enumerate(central.actors):
        a.register_forward_pre_hook(make_hook(i))
    ids = [{p.data_ptr() for net in (a, t) for p in net.parameters()}
           for a, t in zip(central.actors, central.actor_targets)]
    for i in range(n):
        for j in range(i + 1, n):
            check(not (ids[i] & ids[j]), "central actors %d,%d share parameters" % (i, j))
        check(not (ids[i] & {p.data_ptr() for p in central.critic.parameters()}), "actor %d shares critic parameters" % i)

picks = []
if pool:
    _rng = np.random.RandomState(args.seed + 7)
    if args.poolRR:
        picks = []
        while len(picks) < args.episodes:
            picks += [int(k) for k in _rng.permutation(len(pool))]
        picks = picks[:args.episodes]
    else:
        picks = [int(_rng.randint(len(pool))) for _ in range(args.episodes)]


def apply_cfg(cfg, episode):
    """Switch the per-AP globals to scenario cfg for this episode and return the cw.cc args for it."""
    global counts, n, LOADS, NORM_LOADS, NORM_TOTAL, FLOORS
    ep_args = {k: v for k, v in sim_args.items() if k not in ("apStaCounts", "apLoads", "apHidden", "hiddenLoss", "staSchedule", "rewardNorm", "apDir")}
    ep_args.update({k: v for k, v in cfg.items() if k not in ("name", "floors")})
    if args.apDir and "apDir" not in cfg:
        ep_args["apDir"] = args.apDir
    if float(cfg.get("rewardNorm", args.rewardNorm)) > 0:
        ep_args["rewardNorm"] = "%g" % float(cfg.get("rewardNorm", args.rewardNorm))
    else:
        ep_args.pop("rewardNorm", None)
    if "floors" in cfg:
        FLOORS = [float(f) for f in str(cfg["floors"]).split(",")]
    ep_args["seed"] = ns3_seeds[episode]
    counts = [int(c) for c in str(cfg["apStaCounts"]).split(",")]
    n = len(counts)
    LOADS = [float(x) for x in str(cfg["apLoads"]).split(",")] if "apLoads" in cfg else [OFFERED_MBPS] * n
    norm = float(cfg.get("rewardNorm", args.rewardNorm))
    NORM_LOADS = dir_scaled([norm] * n if norm > 0 else LOADS, str(cfg.get("apDir", args.apDir)))
    NORM_TOTAL = sum(c * l for c, l in zip(counts, NORM_LOADS))
    return ep_args


env = EnvWrapper(1, **(apply_cfg(pool[picks[0]], 0) if pool else sim_args))
print("APs:", counts, "steps/ep:", steps_per_ep, "out:", out_dir)
time_step = 0
ep_ns = []  # APs per episode (the pool changes it)
reward_cols = [[] for _ in range(max([n] + [len(str(c["apStaCounts"]).split(",")) for c in pool]))]
logged = []
try:
    for episode in range(args.episodes):
        if pool:
            if episode > 0:
                env.commands = env._craft_commands(apply_cfg(pool[picks[episode]], episode))
            print("episode %d scenario %s" % (episode, pool[picks[episode]].get("name", pool[picks[episode]]["apStaCounts"])), flush=True)
        elif args.varySeeds and episode > 0:
            env.commands = env._craft_commands(dict(sim_args, seed=ns3_seeds[episode]))
        print("episode %d ns-3 seed %d" % (episode, ns3_seeds[episode]), flush=True)
        try:
            env.run()
        except AlreadyRunningException:
            pass
        if args.mode == "kw":
            ctrl = KW(counts, parse_hidden(args.apHidden), args.stepTime, args.ctrlTau, args.kwDelta, args.kwEta, seed=args.seed + episode)
        elif args.mode == "ucb":
            ctrl = UCB(counts, NORM_LOADS, args.stepTime, args.ctrlTau, args.ucbC, seed=args.seed + episode)
        elif args.mode == "ucbctx":
            ctrl = UCBCtx(counts, NORM_LOADS, args.stepTime, args.ctrlTau, args.ucbC, seed=args.seed + episode)
        elif args.mode == "drlcw":
            ref = json.load(open(args.drlRef)) if args.drlRef else {}
            ctrl = DrlCW(counts, NORM_LOADS, parse_hidden(args.apHidden), ref.get("thp") or [float(v) for v in args.drlRefThp.split(",")],
                         ref.get("per") or [float(v) for v in args.drlRefPer.split(",")], args.stepTime, args.drlInterval, learning=learning,
                         seed=args.seed + episode,
                         delay_ref=ref.get("delay") or ([float(v) for v in open(args.drlDelayRef).read().split(",")] if args.drlDelayRef else None))
            if args.loadActor:
                ctrl.load(args.loadActor)
        elif args.mode == "blade":
            ctrl = BLADE(n, args.bladeNobs, args.bladeMarTar, args.bladeMarMax, args.bladeMinc, args.bladeMdec, args.bladeAinc)
        elif args.mode == "dac":
            ctrl = DAC(n, args.stepTime, args.dacBeacon, args.dacTe, args.dacTc, args.dacCw0, args.dacPcol)
        elif args.mode in ("cascade", "coord", "qcsma", "kwdirect"):
            ly_floors = [float(f) for f in args.floors.split(",")] if args.floors else None
            ly_kw = dict(step_time=args.stepTime, beacon=args.dacBeacon, te=args.dacTe, tc=args.dacTc, cw0=args.dacCw0, cw_lo=args.cwLo,
                         cw_hi=args.cwHi, tau=args.lyTau, alpha=args.lyAlpha, delta=args.lyDelta, eta=args.lyEta, shrink=args.lyShrink,
                         tol=args.lyTol, seed=args.seed + episode, floors=ly_floors, floor_mu=args.lyFloorMu)
            if args.mode == "kwdirect":
                for k in ("beacon", "te", "tc"):
                    ly_kw.pop(k)
                ly_kw["detect"] = args.lyDetect
                ly_kw["det_delta"], ly_kw["det_lam"] = args.lyDetectDelta, args.lyDetectLam
                ly_kw["objective"] = args.lyObjective
                ly_kw["eta_min"], ly_kw["best_decay"] = args.lyEtaMin, args.lyBestDecay
                ctrl = KWDirect(counts, **ly_kw)
            else:
                ly_kw["detect"] = args.lyDetect
                ly_kw["det_delta"], ly_kw["det_lam"] = args.lyDetectDelta, args.lyDetectLam
                if args.mode == "cascade":
                    ctrl = Cascade(counts, **ly_kw)
                else:
                    cls = Coordinated if args.mode == "coord" else QCsma
                    ctrl = cls(counts, parse_hidden(args.apHidden), period=args.lyPeriod, mute=args.lyMute, beta=args.lyBeta, **ly_kw)
        S = reshape_obs(env.reset()[0], n)
        if args.mode == "ccod":
            ccod_hist = np.zeros(args.ccodHist, dtype=np.float32)  # network loss history, newest first, 0 before the first step
            ccod_obs = ccod_pre(ccod_hist.reshape(-1, 1, 1))
            ccod_last = None
            ccod_noise = learning and episode < args.episodes * 4 / 5  # CCOD turns noise off for the last fifth of the episodes
        prev_acts = np.full(n, 2.0 * (0.0 - EXP_LO) / EXP_SPAN - 1.0, dtype=np.float32)  # CW starts at BEB 16 = real action 0 = act -1 (more with --cwExpLo < 0)
        ep_ns.append(n)
        if args.alphaInput and learning:  # one alpha per training episode, own stream so other draws are unchanged
            CUR_ALPHA = ALPHA_SET[alpha_rng.randint(len(ALPHA_SET))]
            print("episode %d acting alpha %g" % (episode, CUR_ALPHA), flush=True)
        xbar = np.array(FLOORS if FLOORS else [0.0] * n, dtype=np.float64)  # EMA of AP Mbps for the floor penalty, starts at the floor
        L = np.zeros((n, local_dim), dtype=np.float32) if args.obs == "rafa" else local_states(S, prev_acts)
        if args.obs == "rafa" and EXP_LO < 0:
            L[:, 4] = (prev_acts + 1.0) / 2.0  # rafa input 4 = own CW exponent; zeros only equals CW 16 with the default range
        if args.alphaInput:
            L[:, -1] = CUR_ALPHA / 4.0  # rafa: zeros, CW exponent 0 = BEB 16
        S_g = np.zeros(state_dim, dtype=np.float32)  # global mode: network loss; 0 before the first step
        ep_reward = np.zeros(n)
        for step in range(1, steps_per_ep + 1):
            acts = np.zeros(n, dtype=np.float32)
            if args.mode in ("independent", "central", "shared"):
                if args.mode == "central" and args.check:
                    exec_probe["expect"] = S[:, 0]
                for i in range(n):
                    if learning and time_step < args.start_timesteps:
                        acts[i] = np.random.uniform(-max_action, max_action)
                    else:
                        sel = agents[i] if args.mode == "independent" else agents[0] if args.mode == "shared" else None
                        a = (sel.select_action(L[i]) if sel else central.select_action(i, S[i, :state_dim])) \
                            + explore_noise(max_action * expl_noise)
                        acts[i] = np.clip(a, -max_action, max_action)[0]
                if args.mode == "central" and args.check:
                    exec_probe["expect"] = None
            elif args.mode == "ccod":
                ccod_act = ccod_agent.act(np.array(ccod_obs, dtype=np.float32), ccod_noise)
                acts[:] = 2.0 * float(np.clip(ccod_act.reshape(-1)[0], 0.0, 6.0)) / real_max_action - 1.0
            elif args.mode in ("kw", "ucb", "ucbctx", "dac", "blade", "drlcw", "cascade", "coord", "qcsma", "kwdirect"):
                acts[:] = 2.0 * (ctrl.cw_exponents() - EXP_LO) / EXP_SPAN - 1.0  # real = real_max * (acts + 1) / 2 = the controller exponent
            elif args.mode == "global":
                if learning and time_step < args.start_timesteps:
                    acts[:] = np.random.uniform(-max_action, max_action)
                else:
                    a = agents[0].select_action(S_g) + explore_noise(max_action * expl_noise)
                    acts[:] = np.clip(a, -max_action, max_action)[0]
            real = (EXP_SPAN * (acts + 1) / 2 + EXP_LO).astype(np.float32)  # beb: ignored by cw.cc (dryRun)

            obs, _, done, info = env.step(np.array([real], dtype=np.float32))
            S2 = reshape_obs(obs[0], n)
            recs = parse_ap_info(info[0], n, blade=args.mode == "blade")
            if args.mode in ("kw", "ucb", "ucbctx", "dac", "blade", "drlcw", "cascade", "coord", "qcsma", "kwdirect"):
                ctrl.observe(recs)
            if args.mode == "ccod":
                tx_c, rx_c = sum(q["tx"] for q in recs), sum(q["rx"] for q in recs)
                ccod_hist = np.roll(ccod_hist, 1)
                ccod_hist[0] = (tx_c - rx_c) / tx_c if tx_c else 0.0
                ccod_next = ccod_pre(ccod_hist.reshape(-1, 1, 1))
                if learning and ccod_last is not None and step > args.ccodHist and episode < args.episodes - 1:
                    # deviation from teacher.train: it stores the RAW next obs as the state, which cannot feed the LSTM (expects mean/std pairs);
                    # we store the processed previous and next observation
                    ccod_agent.step(ccod_obs, ccod_act, np.array([global_reward(recs)]), ccod_next, [done[0]], 2)
                ccod_last = ccod_act
                ccod_obs = ccod_next
            L2 = rafa_states(recs, acts) if args.obs == "rafa" else local_states(S2, acts)
            r_net = global_reward(recs) if args.mode in LOCAL_MODES and args.alpha < 1.0 else 0.0
            r_pf = pf_reward([x["reward"] for x in recs]) if args.reward == "pf" else 0.0
            r_spf = spf_reward(recs) if args.reward == "spf" else 0.0
            if args.reward == "fair":
                x_now = [q["rx"] * PAYLOAD_BITS / 1e6 / args.stepTime for q in recs]
                xbar += 0.02 * (np.array(x_now) - xbar)
                pen = args.floorLambda * float(np.maximum(0.0, np.array(FLOORS) - xbar).sum() / sum(FLOORS)) if args.floorLambda > 0 else 0.0
                r_spf = float(fair_reward_batch([x_now], [counts], [CUR_ALPHA])[0]) - pen

            for i in range(n):
                r = recs[i]["reward"]
                s_i, s2_i = L[i], L2[i]
                if args.mode in LOCAL_MODES and learning:
                    ri = i if args.mode == "independent" else 0
                    r_rep = args.rewardScale * (r_pf if args.reward == "pf" else r_spf if args.reward in ("spf", "fair") else args.alpha * r + (1.0 - args.alpha) * r_net)
                    if args.reward == "fair":
                        replays[ri].add_team(s_i, acts[i], s2_i, r_rep, done[0], x_now, counts, pen)
                    else:
                        replays[ri].add(s_i, acts[i], s2_i, r_rep, done[0])
                if args.check:
                    if args.mode in LOCAL_MODES and learning:
                        k = (replays[ri].ptr - 1) % replays[ri].max_size
                        check(np.allclose(replays[ri].state[k], s_i) and np.allclose(replays[ri].next_state[k], s2_i)
                              and np.isclose(replays[ri].reward[k, 0], r_rep) and np.isclose(replays[ri].action[k, 0], acts[i]),
                              "replay %d row mismatch at t=%d" % (i, time_step))
                    # cw.cc computes pow(2, 4 + a) with a float, so 4 + a is rounded to float32 before pow.
                    if args.mode == "idlesense" or args.residual:  # CW comes from the AP's own sensing: range and readback only
                        check(16 <= recs[i]["cw_set"] <= 1024 and recs[i]["cw_set"] == recs[i]["cw_ap"],
                              "AP%d cw %s/%s out of range or readback mismatch at t=%d" % (i + 1, recs[i]["cw_set"], recs[i]["cw_ap"], time_step))
                    else:
                        want_cw = (args.schedMuteCw if SCHED and not SCHED[0 if (step - 1) % args.schedPeriodSteps < args.schedASteps else 1][i] else static_cws[i]) if args.mode == "static" else 16 if args.mode == "beb" else int(min(1024, max(
                            16, 2 ** float(np.float32(4) + np.float32(real[i])))))
                        if args.cwGateC:  # applied every gateCEvery steps as 2^k-1 (cw.cc edcaRoundedCw), held in between
                            if (step - 1) % args.gateCEvery == 0:
                                gatec_held[i] = (1 << (want_cw + 1).bit_length() - 1) - 1 if want_cw > 0 else 0
                            want_cw = gatec_held[i]
                        check(recs[i]["cw_set"] == want_cw and recs[i]["cw_ap"] == want_cw,
                              "AP%d cw %s/%s != %d at t=%d" % (i + 1, recs[i]["cw_set"], recs[i]["cw_ap"], want_cw, time_step))
                    check(0.0 <= r <= 1.0, "AP%d reward %s out of [0,1]" % (i + 1, r))
                    # Test A: obs is this AP's own loss, recomputed from its own tx/rx counters
                    own_loss = (recs[i]["tx"] - recs[i]["rx"]) / recs[i]["tx"] if recs[i]["tx"] else 0.0
                    if args.obs == "hist":  # state recomputed from this AP's own row and own previous action only
                        w = S2[i, :args.obsWindow]
                        check(np.allclose(s2_i, [S2[i, 0], w.mean(), w.std(), acts[i]], atol=1e-5), "AP%d hist state mismatch at t=%d" % (i + 1, time_step))
                    if args.obs == "rafa":  # state recomputed from this AP's own record and own action only
                        check(np.allclose(s2_i, rafa_states([recs[i]], [acts[i]], [LOADS[i]], [i])[0], atol=1e-6) and s2_i.shape == (local_dim,),
                              "AP%d rafa state mismatch at t=%d" % (i + 1, time_step))
                    elif args.obsIdle:  # state is the AP's own sensed idle slots, scaled like cw.cc does
                        check(np.isclose(s2_i[0], min(1.0, recs[i]["idle"] / 20.0), atol=1e-5) and np.isclose(recs[i]["loss"], own_loss, atol=1e-5),
                              "AP%d obs %s != own idle/20 (idle %s) at t=%d" % (i + 1, s2_i[0], recs[i]["idle"], time_step))
                    else:
                        check(np.isclose(s2_i[0], own_loss if -100 <= own_loss <= 100 else 0.0, atol=1e-5) and np.isclose(recs[i]["loss"], own_loss, atol=1e-5),  # cw.cc (lines 498, 508) zeroes history values outside [-100, 100]; the raw loss is negative when rx > tx in a step
                              "AP%d obs %s / loss %s != own (tx-rx)/tx %s at t=%d" % (i + 1, s2_i[0], recs[i]["loss"], own_loss, time_step))
                    # Test D: reward = own goodput / (offered load * own STAs * step), clamped to [0,1]
                    want_r = min(1.0, max(0.0, recs[i]["rx"] * PAYLOAD_BITS / 1e6 / (NORM_LOADS[i] * counts[i] * args.stepTime)))
                    check(abs(r - want_r) < 1e-4, "AP%d reward %s != recomputed %s at t=%d" % (i + 1, r, want_r, time_step))
                    if args.reward == "pf" and i == 0:  # Test D2: pf reward recomputed from every AP's own rx counter
                        want_pf = pf_reward([min(1.0, max(0.0, q["rx"] * PAYLOAD_BITS / 1e6 / (NORM_LOADS[j] * counts[j] * args.stepTime))) for j, q in enumerate(recs)])
                        check(abs(r_pf - want_pf) < 1e-4 and 0.0 <= r_pf <= 1.0, "pf reward %s != recomputed %s at t=%d" % (r_pf, want_pf, time_step))
                reward_cols[i].append((time_step, r))  # keyed by global step: pool episodes vary the AP count
                ep_reward[i] += r
                pp = preprocess(S2[i].reshape(-1, 1, 1))[0][0]  # this AP's history only; logging only
                trace.writerow([episode, step, i + 1, float(s_i[0]), float(acts[i]), float(real[i]), r, float(s2_i[0]),
                                recs[i]["cw_set"], recs[i]["cw_ap"], recs[i]["loss"], recs[i]["rx"], recs[i]["tx"],
                                float(pp[0]), float(pp[1]), agent_loss(i, "actor_loss"), agent_loss(i, "critic_loss")]
                               + ([recs[i]["retry"], recs[i]["active"], recs[i]["txfail"], recs[i]["idle"]] if args.extraTraces else [])
                               + ([recs[i]["dmean"], recs[i]["dp95"], recs[i]["dn"]] if args.delayWindow > 0 else []))
                if args.mode == "independent" and learning and time_step >= args.start_timesteps:
                    agents[i].train(replays[i], args.batch_size)
            if args.mode == "shared" and learning and time_step >= args.start_timesteps:
                agents[0].train(replays[0], args.batch_size)  # one update per env step, same count as global
            if args.mode == "global":
                # one agent: network-wide loss as state, network goodput (normalized by all STAs) as reward
                tx_g = sum(r["tx"] for r in recs)
                rx_g = sum(r["rx"] for r in recs)
                s2_g = np.array([(tx_g - rx_g) / tx_g if tx_g else 0.0], dtype=np.float32)
                r_g = global_reward(recs) * args.rewardScale
                if learning:
                    replays[0].add(S_g, acts[0], s2_g, r_g, done[0])
                if args.check:
                    if learning:
                        k = (replays[0].ptr - 1) % replays[0].max_size
                        check(np.allclose(replays[0].state[k], S_g) and np.allclose(replays[0].next_state[k], s2_g)
                              and np.isclose(replays[0].reward[k, 0], r_g) and np.isclose(replays[0].action[k, 0], acts[0]),
                              "global replay row mismatch at t=%d" % time_step)
                    check(len({r["cw_set"] for r in recs}) == 1 and len({r["cw_ap"] for r in recs}) == 1,
                          "global mode: APs got different CWs at t=%d" % time_step)
                S_g = s2_g
                if learning and time_step >= args.start_timesteps:
                    agents[0].train(replays[0], args.batch_size)
            if args.mode == "central":
                # joint row: (s, a, r_g, r_local, s'); one critic update then N actor updates
                r_g = global_reward(recs)
                r_loc = [recs[i]["reward"] for i in range(n)]
                joint.add(S[:, 0], acts, S2[:, 0], r_g * args.rewardScale, r_loc, done[0])
                if args.check:
                    k = (joint.ptr - 1) % joint.max_size
                    check(np.allclose(joint.state[k], S[:, 0]) and np.allclose(joint.next_state[k], S2[:, 0])
                          and np.allclose(joint.action[k], acts) and np.isclose(joint.reward_g[k, 0], r_g * args.rewardScale)
                          and np.allclose(joint.reward_local[k], r_loc), "joint replay row mismatch at t=%d" % time_step)
                    check(0.0 <= r_g <= 1.0, "r_g %s out of [0,1]" % r_g)
                if time_step >= args.start_timesteps:
                    central.train(joint, args.batch_size)
                    if args.check:
                        vals = [scalar(central.critic_loss), scalar(central.q_mean)] + [scalar(x) for x in central.actor_losses]
                        check(all(np.isfinite(vals)), "non-finite central loss/Q at t=%d: %s" % (time_step, vals))
            trace_f.flush()

            obs_logged = [float(S_g[0])] * n if args.mode == "global" else [S2[i, 0] for i in range(n)]
            m = step_metrics(recs, obs_logged, [agent_loss(i, "actor_loss") for i in range(n)],
                             [agent_loss(i, "critic_loss") for i in range(n)], args.stepTime)
            m.update({"Episode": episode, "Step": step})
            logged.append(m)
            if done[0] or step == steps_per_ep:
                m.update({"AP%d/CumulativeReward" % (i + 1): ep_reward[i] for i in range(n)})
                m["Global/CumulativeReward"] = float(ep_reward.sum())
            wandb.log(m, step=time_step)

            if step % args.print_every == 0 or step == 1:
                print("ep%d step %4d | " % (episode, step) + " | ".join(
                    "AP%d cw=%4d r=%.3f loss=%.3f aL=%.3f cL=%.4f" % (
                        i + 1, recs[i]["cw_set"], recs[i]["reward"], recs[i]["loss"],
                        agent_loss(i, "actor_loss"), agent_loss(i, "critic_loss")) for i in range(n)), flush=True)
            S = S2
            L = L2
            prev_acts = acts.copy()
            time_step += 1
            if done[0]:
                break
        print("episode %d cumulative reward per AP: %s" % (episode, np.round(ep_reward, 3).tolist()))
        if args.mode == "kwdirect":
            print("kwdirect L2: updates %d reverts %d eta %.4g best_u %.4g" % (ctrl.l2.updates, ctrl.l2.reverts, ctrl.l2.eta, ctrl.l2.best_u), flush=True)
        if args.mode == "ccod":
            ccod_agent.reset()
        env.close()
    if args.saveActor and args.mode == "ccod":
        os.makedirs(args.saveActor, exist_ok=True)
        torch.save(ccod_agent.actor_local.state_dict(), os.path.join(args.saveActor, "ccod_actor.pt"))
        torch.save(ccod_agent.critic_local.state_dict(), os.path.join(args.saveActor, "ccod_critic.pt"))
        print("saved ccod agent to %s" % args.saveActor)
    elif args.saveActor and args.mode == "drlcw":
        ctrl.save(args.saveActor)
        print("saved drlcw agents to %s" % args.saveActor)
    elif args.saveActor:
        os.makedirs(args.saveActor, exist_ok=True)
        for i, a in enumerate(agents):
            a.save(os.path.join(args.saveActor, "agent%d" % i))
        print("saved %d agent(s) to %s" % (len(agents), args.saveActor))
finally:
    trace_f.close()
    wandb.finish()
    wlog = os.path.join(os.path.dirname(run.dir), "run-%s.wandb" % run.id)
    if os.path.exists(wlog):
        # wandb.finish() can return before the writer has flushed: wait for the size to settle (max ~15 s)
        prev, stable = -1, 0
        for _ in range(30):
            size = os.path.getsize(wlog)
            stable = stable + 1 if size == prev else 0
            if stable >= 3:
                break
            prev = size
            time.sleep(0.5)
        shutil.copy2(wlog, out_dir)

if args.check:
    if args.mode == "central":
        check(joint.size == time_step, "joint replay size %d != steps %d" % (joint.size, time_step))
        check(all(np.isfinite([scalar(central.critic_loss), scalar(central.q_mean)] + [scalar(x) for x in central.actor_losses])),
              "non-finite central loss/Q at end")
        print("central: critic_loss %.5f  Q_mean %.4f  actor_losses %s" % (
            scalar(central.critic_loss), scalar(central.q_mean), [round(scalar(x), 4) for x in central.actor_losses]))
    for i in range(n_agents):
        want_rows = sum(len([h for h in logged if h["Episode"] == e]) * (ep_ns[e] if args.mode == "shared" else 1) for e in range(len(ep_ns))) if learning else 0
        check(replays[i].size == want_rows, "replay %d size %d != expected rows %d" % (i, replays[i].size, want_rows))
        check(all(np.isfinite([scalar(agents[i].actor_loss), scalar(agents[i].critic_loss)])), "agent %d non-finite loss" % (i + 1))
    # v0.8.0: read the logged history back from the run's .wandb file
    from wandb.proto import wandb_internal_pb2 as pb
    from wandb.sdk.internal import datastore
    ds = datastore.DataStore()
    ds.open_for_scan(os.path.join(out_dir, "run-%s.wandb" % run.id))
    hist = []
    while True:
        data = ds.scan_data()
        if data is None:
            break
        rec = pb.Record()
        rec.ParseFromString(data)
        if rec.WhichOneof("record_type") == "history":
            hist.append({"/".join(it.nested_key) or it.key: json.loads(it.value_json)
                         for it in rec.history.item})
    check(len(hist) == time_step, "W&B history rows %d != steps %d" % (len(hist), time_step))
    def ep_keys(ne):
        ks = ["AP%d/%s" % (i + 1, k) for i in range(ne) for k in
              ("CW", "Reward", "Throughput", "LossRatio", "Observation", "ActorLoss", "CriticLoss")]
        return ks + ["Global/Throughput", "Global/Fairness", "Global/LossRatio", "Episode", "Step"]
    for h in hist:
        n = ep_ns[int(h.get("Episode", 0))]
        keys = ep_keys(n)
        miss = [k for k in keys if k not in h]
        check(not miss, "W&B row missing keys %s" % miss)
        if miss:
            break
        thr = [h["AP%d/Throughput" % (i + 1)] for i in range(n)]
        check(np.isclose(h["Global/Throughput"], sum(thr)), "Global/Throughput != sum of APs")
        check(np.isclose(h["Global/Fairness"], jain(thr)), "Global/Fairness mismatch")
    last = hist[-1] if hist else {}
    n = ep_ns[-1]
    check(all(k in last for k in ["Global/CumulativeReward"] + ["AP%d/CumulativeReward" % (i + 1) for i in range(n)]),
          "cumulative keys missing on last row")
    for h, m in zip(hist, logged):  # logged values == what the trainer computed this step
        if not all(np.isclose(h[k], m[k]) for k in ep_keys(ep_ns[int(m["Episode"])])):
            check(False, "W&B history differs from logged metrics")
            break
    # Test E: each episode restarts (Step 1 present per episode, cumulative reward = that episode only)
    for ep in range(args.episodes):
        rows = [h for h in hist if h["Episode"] == ep]
        n = ep_ns[ep] if ep < len(ep_ns) else n
        check(bool(rows) and rows[0]["Step"] == 1, "episode %d does not start at Step 1" % ep)
        if rows and "Global/CumulativeReward" in rows[-1]:
            check(np.isclose(rows[-1]["Global/CumulativeReward"], sum(sum(h["AP%d/Reward" % (i + 1)] for i in range(n)) for h in rows)),
                  "episode %d cumulative reward != sum of that episode's rewards" % ep)
        else:
            check(False, "episode %d has no cumulative reward row" % ep)
    # only this run's ns-3 processes (matched by their gym port), so parallel lanes do not see each other
    left = sorted({p for port in env.ports for p in os.popen("pgrep -f '[o]penGymPort=%d' || true" % port).read().split()})
    check(not left, "leftover ns-3 process(es): %s" % left)
    print("W&B check: %d rows, %d keys each" % (len(hist), len(keys)))
    for i in range(len(reward_cols)):
        for j in range(i + 1, len(reward_cols)):
            ri, rj = dict(reward_cols[i]), dict(reward_cols[j])
            both = sorted(set(ri) & set(rj))
            if not both:  # APs never active in the same episode
                continue
            check(not np.allclose([ri[t] for t in both], [rj[t] for t in both]),
                  "reward columns identical for AP%d and AP%d" % (i + 1, j + 1))
    print("RESULT:", "FAIL (%d)" % len(fails) if fails else "PASS", "| steps:", time_step)
    sys.exit(1 if fails else 0)
