# Roadmap

- Read the `docs/planning/detailed_roadmap.md` for a more detailed roadmap of the project.

## Now — Core Two-AP Implementation

### v0.1.0 — Baseline
- Freeze and reproduce the existing single-AP OSCAR baseline.
- Status: ✅ CLOSED 2026-09-16 — tag `v0.1.0` on `major-project`. Freeze runner
  + docs + smoke validation + episode-1 baseline numbers recorded (full
  3-episode run stopped by user decision during episode 2; redo anytime with
  one command). See `docs/results/baseline-v0.1.0.md`.

### v0.2.0 — Design
- Define multi-AP topology, observations, actions, rewards, statistics, and ns3-gym interface.
- Status: ✅ CLOSED 2026-09-16 — design contract accepted with one shared
  ns-3 process, two APs by default, per-AP DDPG agents, AP-local observation/
  reward/CW/statistics, sequential joint stepping, and no central critic in the
  core v1 path. See `docs/design/multi-ap-design-v0.2.0.md` and ADR-0002.

### v0.3.0 — Two APs
- Create two APs in one ns-3 simulation.
- Support different station counts per AP.
- Status: ✅ CLOSED 2026-10-07 — tag `v0.3.0` on `main`. 2 APs / unequal
  STAs in one ns-3 sim, per-STA association and per-AP sink traffic verified, no RL dependency.

### v0.4.0 — Per-AP Statistics
- Separate throughput, packet, loss/collision, reward, and other required measurements by AP.
- Status: ✅ CLOSED 2026-10-08 — tag `v0.4.0` on `main`. Per-AP rx/PHY-tx/app-tx, loss, throughput, totals and Jain; validated on 2,3 / 5,15 / 20,40 and single-AP.

### v0.5.0 — AP-Specific CW
- Give each AP independent CW control.
- Status: ✅ CLOSED 2026-10-08 — tag `v0.5.0` on `main`. Per-AP CW via per-node paths + `--apCws` + readback check; validated on 5,15 and single-AP.

### v0.6.0 — Multi-AP ns3-gym
- Support multiple AP observations, actions, and rewards through the Python/ns-3 interface.
- Status: ✅ CLOSED 2026-10-08 — tag `v0.6.0` on `main`. Joint per-AP obs/action/reward via ns3-gym; validated on 2,3 / 5,15 and single-AP.

### v0.7.0 — Independent Agents
- Add one independent AP-level DDPG Actor-Critic agent per AP.
- Status: ✅ CLOSED 2026-10-08 — tag `v0.7.0` on `main`. Independent per-AP DDPG agents; `OSCAR_multi_ap_train.py --check` PASS on 2,3; single-AP unchanged.

### v0.8.0 — W&B
- Add clear per-AP and aggregate experiment logging.
- Status: ✅ CLOSED 2026-10-08 — tag `v0.8.0` on `main`. Metrics: `APi/{CW,Reward,Throughput,LossRatio,Observation,ActorLoss,CriticLoss,CumulativeReward}`, `Global/{Throughput,Fairness,LossRatio,CumulativeReward}`, `Episode`, `Step` (design §7 names; roadmap's `LossRate`/`AggregateThroughput` map to `LossRatio`/`Throughput`). Throughput = rx·1464·8/(stepTime·1e6) Mbps; Fairness = Jain over per-AP throughput computed in Python (ns-3 jain field not used); Global/LossRatio = Σ(tx−rx)/Σtx.

### v0.9.0 — Validation
- Validate the complete two-AP system with different station distributions.
- Status: ✅ CLOSED 2026-10-08 — tag `v0.9.0` on `main`. Tests A–F PASS (short runs); long training done for 2,3 and 5,15 only; 20,20 / 20,40 long runs deferred. See `docs/results/validation-v0.9.0.md`.

### v1.0.0 — Core Milestone
- Working, repeatable two-AP multi-agent OSCAR implementation.
- Status: ✅ CLOSED 2026-10-08; tag `v1.0.0` (closeout done; see core-v1.0.0). 20,20/20,40 long runs done (20,20 trained 30.0 vs BEB 32.2 Mbps; 20,40 trained 32.3 vs BEB 29.2). Seed-pinned identical-rerun check + BEB baseline comparison on 2,3, 5,15, 20,20, 20,40. See `docs/results/core-v1.0.0.md`.

## Next — Scaling and Benchmarking

### v1.1.0
- Benchmark against relevant baseline configurations.
- Status: ✅ CLOSED 2026-10-15, tagged `v1.1.0` + pushed, in main. 42/42 benchmark runs PASS (20,40 extended to n=5). CI-supported gains: global-CW +26.0 ± 13.1 % vs BEB at 20,20 and +31.9 ± 11.8 % at 20,40 (n=5); independent per-AP -9.3 ± 31.0 % at 20,40 (CI includes 0). See `docs/results/benchmark-v1.1.0.md` §4c, §5.

### v1.2.0
- Scale to 4 APs.
- Status: ✅ 4 APs, n=3 (global +30.5 ± 27.2 %, CI excludes 0; independent -18.6 ± 47.6 %, CI includes 0). Tagged `v1.2.0` + pushed 2026-10-15. See `docs/results/scaling-v1.2.0.md`.

### v1.3.0
- Scale to 6 APs.
- Status: ✅ validation + 9 long runs (5,10,15,20,25,30, seeds 0-2, n=3) PASS 2026-10-15, merged to main + pushed, tagged `v1.3.0` + pushed 2026-10-15. Global +36.4 ± 49.3 % (CI includes 0, beats BEB at 3/3 seeds); independent -21.6 ± 81.0 % (bimodal). See `docs/results/scaling-v1.3.0.md`.

### v1.4.0
- Scale to 8 APs.
- Status: ✅ validation + 9 long runs (5,10,...,40, seeds 0-2, n=3) PASS 2026-10-16, merged to main + pushed 2026-10-16, tagged `v1.4.0` + pushed 2026-10-16. Global +40.1 ± 92.7 % (CI includes 0, beats BEB at 3/3 seeds); independent -37.1 ± 96.8 % (CI includes 0). See `docs/results/scaling-v1.4.0.md`.

### v1.5.0
- Scale to 10 APs.
- Status: ✅ validation + 9 long runs (4,8,...,40 = 220 STAs, seeds 0-2, n=3) PASS 2026-10-16, merged to main + pushed 2026-10-16, tagged `v1.5.0` + pushed 2026-10-16. Global +41.0 ± 83.9 % (CI includes 0, beats BEB at 3/3 seeds); independent -53.5 ± 27.6 % (CI excludes 0). Full-size dry association check FAILS (late association + deassoc bursts, see doc §3). See `docs/results/scaling-v1.5.0.md`.

### v1.6.0
- Analyze scaling behavior and performance.
- Status: ✅ analysis done on branch `feature/v1.6.0-scaling-analysis` (merged to main + pushed 2026-10-16, tagged `v1.6.0` + pushed 2026-10-16): recomputed from raw traces v1.1.0..v1.5.0, no new runs. See `docs/results/scaling-v1.6.0.md`, `docs/figures/v1.6.0/`.

## Later — Central Critic

### v1.7.0
- Design centralized critic.
- Status: ✅ TAGGED `v1.7.0` + pushed 2026-10-16. Spec merged to main (6e482ce): one shared global-reward critic, local actors (CTDE), timeboxed v1.8/v1.9, optional. See `docs/design/central-critic-v1.7.0.md`, `docs/adr/0003-central-critic-ctde.md`.

### v1.8.0
- Implement centralized critic prototype.
- Status: ✅ prototype on branch `feature/v1.8.0-central-critic-prototype` (code 3a292d0, merged to main + pushed; TAGGED `v1.8.0` + pushed 2026-10-16): `--mode central` passes `--check` at 2,3 (short + full) and 20,40 (short). See `docs/design/central-critic-v1.8.0.md`.

### v1.9.0
- Evaluate centralized critic against independent AP agents.
- Status: ✅ evaluation DONE 2026-10-17 on branch `feature/v1.9.0-central-eval` (in main, tagged `v1.9.0` + pushed): 6/6 runs PASS. Rule NOT met: N=10 central vs independent -5.80 ± 10.48 Mbps (CI includes 0, 0/3 above; central ~3.2 Mbps, below BEB). Optional/negative result; next v2.x. See `docs/results/central-eval-v1.9.0.md`.

## Later — Finalization

### v2.0.0
- Additional robustness experiments.
- Fixed-total-STA sweep (separate AP count from load; deferred from v1.6.0).
- Status: ✅ CLOSED 2026-10-19 (branch `feature/v2.0.0-robustness`, merged to main + pushed, TAGGED `v2.0.0` after merge; no CI is configured on the repo): fixed-total-STA, AP imbalance, traffic load, rerun on the CW-start-fixed binary, and the large-N association diagnostic. Write-up `docs/results/robustness-v2.0.0.md`. v1.9.0 TAGGED + pushed.

### v2.1.0
- Reproducibility and cleanup.
- Status: ✅ CLOSED 2026-10-19 (branch `feature/v2.1.0-reproducibility`, merged to main + pushed, TAGGED `v2.1.0`; no CI is configured): W&B names/tags, `--trafficStart`/`--staMaxMissedBeacons` pass-through in the trainer, `--trafficStart`/`--offeredLoad` in the runner, `git_rev` in config.json, seed/reset verified, dependencies documented. Defaults unchanged (4 modes byte-identical traces). `docs/reference/reproducibility-v2.1.0.md`.

### v2.2.0
- Final experimental results.
- Status: ✅ CLOSED 2026-10-19 (merged to main + pushed, TAGGED `v2.2.0`; no CI configured). Analysis only, no new runs: final set = fixed-binary v2.0.0 `*-cwfix` runs (81, n=3). `docs/results/final-results-v2.2.0.md`, `docs/figures/v2.2.0/`. Raw data local, W&B sync deferred.

### v2.3.0
- Technical report.
- Status: ✅ CLOSED 2026-10-19 (merged to main + pushed, TAGGED `v2.3.0`; no CI configured). `docs/reports/technical-report-v2.3.0.md`, Markdown; citations are `[REF:key]` placeholders for the user to fill.

### v2.4.0
- Presentation and demonstration.
- Status: ✅ CLOSED 2026-10-19 (merged to main + pushed, TAGGED `v2.4.0`; no CI configured). 14-slide deck (private slides artifact, link in `docs/reports/presentation-v2.4.0.md`), outline + demo script, one 33 s demo rehearsal PASS. Open: title slide team/course names, user review.

### v2.5.0
- Final project audit.
- Status: ✅ CLOSED 2026-10-19 (merged to main + pushed, TAGGED `v2.5.0`; no CI configured). `docs/reports/final-audit-v2.5.0.md`: 26 items, short reruns PASS, src identical to ns-3.29, opengym core identical to ns3-gym db016f8b3. FAIL: references (21 placeholders). PARTIAL: W&B online sync, README, report/deck review, raw-data reproducibility.

### v3.0.0
- Beat Global-CW OSCAR with per-AP-CW agents (trainer-only: `--mode shared`, `--obs hist`, `--alpha`, `--rewardScale`, `--tag`).
- Status: ✅ experiments DONE 2026-10-26, merged to main, pushed, tagged `v3.0.0`. A1 3-seed follow-up (2026-10-27, branch `docs/a1-seeds`): +6.9 ± 26.7 % vs Global, CI spans 0. Best variant V5 is Global-level with lower seed variance at 20,40 and 5,55, not a proven gain: 20,40 +2.8 ± 16.9 %; imbalance 3 seeds +5.0 ± 13.6 % (5,55), +3.8 ± 10.8 % (5,5,5,45) vs Global; 6x10 seed 0 -0.9 %. Ablations (seed 0): shared mode needs neither hist obs nor x100 (A1 39.09, A2 37.38). Per-AP CWs do not separate. `docs/results/improvement-v3.0.0.md`, `docs/adr/0004-relaxed-isolation.md`.

### v3.1.0
- Ceiling: static CW sweep (`--mode static --apCws`), D1 payoff matrix, 20,40 and 6x10. Research idea #1.
- Status: ✅ experiments DONE 2026-10-28 (50 static jobs PASS, branches `feature/v3.1.0-ceiling-results`, `docs/v3.1.0-handoff`; merged to dev, pushed, TAGGED `v3.1.0`; no CI configured; run dirs force-added with user approval). 20,40 n=3: best static common CW 512,512 = 39.62 ± 0.21 Mbps, +12.32 ± 0.84 vs BEB, +3.45 ± 6.77 vs Global (CI spans 0). Rule NOT met: headroom over Global is smaller than the CI width. No per-AP split beat the best common CW (off-diagonal grid seed 0 n=1; D1 n=3 below it). 6x10 diagonal seed 0 plateaus at 512-768 (about 39.7, unpaired). `docs/results/ceiling-v3.1.0.md`.

### v3.2.0
- Fair protocol: multi-episode training, save/load actor, frozen noise-free eval, n >= 8 paired seeds, `--alpha 0` independent, CWmin-only flag, TD3 option (ideas #2, #3, #8, #9).
- Status: ✅ tooling DONE 2026-10-28 on `feature/v3.2.0-fair-protocol` (merged to dev, pushed; not tagged): `--varySeeds`, `--saveActor/--loadActor --eval`, `--algo td3`, `--cwMinOnly` (cw.cc, rebuilt), `fair_protocol_v3_2_0.py`; defaults byte-identical, short-run checks PASS, 20,40 pilot (n=1): frozen shared 39.74 vs BEB 27.33 Mbps. NOT done: the n >= 8 batch (spent on v3.4.0 by user choice), Wilcoxon test. `docs/results/fair-protocol-v3.2.0.md`.

### v3.3.0
- Sensing + heuristics: idle-slot/busy-fraction and MacTxDataFailed observations, IdleSense (and optionally Bianchi) mode, residual RL (ideas #4, #5, #6).
- Status: ✅ DONE 2026-10-31 on `feature/v3.3.0-sensing` (not tagged). `cw.cc --idleSense/--residual/--obsIdle` (own-radio idle-slot sensing), trainer `--mode idlesense`, `--residual`, `--obsIdle`; defaults byte-identical (10533/9000, smoke 10.59458). On `10,10,10 --apHidden 1-3`, n=8: IdleSense with the published rule (Heusse Fig. 6, target 3.3 derived for this PHY) gives the highest aggregate (78.12) but the worst fairness (PF 6.68, -0.80 vs BEB, middle AP 0.53 Mbps); residual RL on it is unstable over 3 policy seeds (PF 7.93 / 8.19 / 6.57); the idle-slot observation matches the static oracle on PF (8.87 / 8.70 / 8.92) but is not shown better than the loss observation. IdleSense on `20,40` (n=8): 38.77 ± 0.21 Mbps vs Global-CW 38.65 ± 0.40 (paired +0.11 ± 0.25, p=0.31) and BEB +40 %, no learning. Bianchi not done. `docs/results/sensing-heuristics-v3.3.0.md`.

### v3.4.0
- Per-AP scenario: partial-overlap loss matrix + fairness reward (ideas #7, #14). Needs user approval first (touches "detailed interference modelling" out-of-scope line).
- Status: ✅ DONE 2026-10-29, TAGGED `v3.4.0` (66cf363, pushed; no CI). Approved by user (ADR-0005). Scenario + tooling DONE and merged to dev (`--apHidden/--hiddenLoss/--apLoads`, `--reward pf`, `--pf` tables, Wilcoxon); static gate on `10,10,10 --apHidden 1-3` PASSED (asymmetric 256,128,256 beats best common on PF utility by +0.15 ± 0.02, 256,64,256 on min-AP by +7.62 ± 0.27 Mbps, n=3). Frozen-eval batch n=8 DONE (BEB, Global, independent --alpha 0, independent/shared --reward pf; 2 training episodes): independent pf beats BEB and Global on PF utility and min-AP (p=0.008, all 8 seeds) at lower aggregate throughput. Paired static oracle at eval seeds 100-107 DONE 2026-10-29 (§4b; independent pf is -0.03 ± 0.01 PF vs 256,128,256, min-AP -3.3 Mbps). Policy-seed variance DONE (trainSeeds 0-2, §4c-§4d). TD3/cwMinOnly DONE at seeds 0-2 (§4e, §4h, §4i; rankings not stable, TD3 seed 2 ties Global on PF). `--apLoads` 150,150,20 non-informative (§4f); 150,150,1 DONE (§4g). `docs/results/per-ap-scenario-v3.4.0.md`.

### v3.5.0 to v4.5.0 (final plan, revision 10, 2026-11-07)
- Plan: `docs/planning/mac-world-v4-plan.html` (also https://claude.ai/artifact/QZmPYcMVgPhZgJXJUDp3Ax). Replaces the old optional v3.5.0 (#11/#10/#13 become M6 stretch or are dropped).
- Claim (revision 10): Claim 1 (primary, minimax robustness) = RAFA significantly better than each rival in that rival's weakest cell and a higher worst-cell GC than every rival; Claim 2 (secondary) = within 0.05 GC of the best feasible rival in every conclusive core cell. 13 core cells (S2/S4/S5a at alpha 0, 1 and max-min; S7 x2; S8 x2). Claims tested on confirmation seeds 103-109 (110-119 where power is low); Stage 1 seeds 100-102 only select.
- Revision 10 (2026-11-07): merges the feature/v4 line (rev 6: 5 % slack, load 10) with the thread-branch rev 6-9 (mentor papers); rebuilt on M0-M2; 21 fixes (CW granularity check, max-min cells, floor-slack sensitivity, S2 gate in M3 step 1, stronger rivals M2c, drlCW + Patras DAC + model-based static M2b, loss input dropped, fixed lambda, pool at load 10 with round-robin 24 episodes, 2-lane compute ~305 h core).
- Method RAFA: shared DDPG actor; own-radio idle-slot, Retry-bit, loss and load inputs; STA-weighted alpha-fair team reward with alpha as input (relabelled per batch); STA-weighted fair floor vs BEB; scenario randomisation; 3-seed ensemble. Dropped on v3.3/v3.4 evidence: residual on IdleSense, TD3, backoff-mode action.
- Milestones: M0 v3.5.0 foundations (lanes/port fix, load test with fixed reward normaliser, Retry/delay/effective-CW traces, on/off traffic ADR-0006, --useRts, per-episode scenarios, GC tables) -> M1 v3.6.0 oracle grids + first GC table + gates G0a/G0b -> M2 v3.7.0 baselines (Gawlowicz KW, BEB+RTS/CTS, drlCW, Patras PI, UCB, CCOD, BLADE-style if clear) -> M3 v4.0.0 RAFA in 3 steps x 3 seeds -> M4 v4.1.0 core suite S2/S4/S5/S7/S8, n=10 two-stage -> M5 v4.2.0 extended S1/S3/S6/S9 -> M6 stretch -> M7 v4.5.0 write-up. Minimum complete result = M0-M4 (~180 serial h).
- Revision 5 (final check): the fair floor is a constraint for every method (floor-breaking results are infeasible; constrained and unconstrained both reported); degenerate-cell rule; GC_D on log p99 for delay cells; eps = 0.01 Mbps/STA in u_alpha; RAFA 6 seeds = two ensembles, both must pass; fixed ~24-config training pool with BEB references; Claim 1 intersection-union test, Claim 2 Holm over all cell x baseline pairs; Stage 1 = 3 seeds, Stage 2 adds top 3 + each baseline's weakest cell; S7 cut to 2 configs, S8 phases = suite configs; convergence check for adaptive baselines; active-station input; training ns-3 seeds 2001+; analysis spec committed before M4. Minimum complete result M0-M4 ~210 serial h.
- Status: M0 (v3.5.0) code + load test DONE 2026-11-01 on `feature/v4` (revision 6: 5 % floor slack; load 10 + `--rewardNorm 150` adopted for equal-load cells); pool BEB references done; run dirs committed; TAGGED `v3.5.0` on `feature/v4` (not merged into `dev`). `docs/results/m0-foundations-v3.5.0.md`.
- Status: M1 (v3.6.0) DONE 2026-11-02 on `feature/v4`: oracle grids (S4, S5a, S8 phase 3, S2), gates G0a/G0b, IdleSense convergence, first GC tables S2/S4/S5a (eval seeds 100-102, n=3), 258 jobs PASS, run dirs committed, TAGGED `v3.6.0`. Open: S7-S4 load redesign, S8p3 edge CW below 64, Stage-2 seeds 103-109. Leftovers closed in v3.6.1 (S7-S4b, S8p3 edge CW 16/32, GC at 30 s and seeds 100-109). `docs/results/m1-oracle-grids-v3.6.0.md`.
- Status: M2 (v3.7.0) DONE 2026-11-05 on `feature/v4`, TAGGED `v3.7.0`: BEB+RTS/CTS, KW, UCB, CCOD (Global form) scored on S2/S4/S5a (n=10, 30 s); drlCW, Patras PI, BLADE-style not built (texts not read). Next: M3 (RAFA). `docs/results/m2-baselines-v3.7.0.md`.
- Status 2026-11-10: M3 (v4.0.0) steps 0-3 DONE on GitHub Actions; G1 failed (shared actor kept), G2 passed, G3 FAILED so RAFA is per-scenario (lambda 1, 6 episodes). `docs/results/m3-step3-results-v4.0.0.md`. Not tagged. Next: M2b/M2c, then M4.
- Status 2026-11-24: max-CW plan (S2/S4/S5a) DONE and TAGGED `v4.1.0`: Wave 4a confirmation 760/760, best online controller kwdirect worst-cell share 0.85 (target 0.95 not met), Gate C worst 0.41. `docs/results/maxcw-final-report-v4.1.0.md`.
- Status 2026-11-30: M3 steps 0-3, M2b/M2c rival results (`docs/results/m2b-results-v4.0.0.md`, `m2c-results-v4.0.0.md`) and the max-CW plan are DONE and merged into `feature/v4`. Final report v4.1.0 merged (PR #2).
- Status 2026-11-30 (v4.2.0 work, merged, NOT yet tagged): uplink/downlink traffic `--apDir` (ADR-0009, PR #4, `docs/results/uplink-downlink-*-v4.2.0.md`), graded/one-way interference `--apHidden a>b:dB` (ADR-0010, PR #3, `docs/results/graded-interference-*-v4.2.0.md`), report labelled v4.2.0 (PR #5).
- `v4.2.0` TAGGED 2026-12-07 on `feature/v4`; repo cleanup done (87 old branches removed, see `docs/reference/branch-cleanup-2026-11-30.md`).
- Next: OBSS-PD approximation (needs approval + ADR); model-based downlink method.

### Final report and post-report work (started 2026-11-24)
- Report: "MAC-WORLD" Word report on v4.1.0, `docs/reports/final-report-v4.1.0/` (script-built, branch `claude/project-thread-enj71t`). Part I answers the mentor's eight scenarios (1A-1D, 2A-2C, 3A-3D, 4A-4D, 5, 6, 7) with new runs on seeds 400-409 on the owner's own GitHub Actions; Part II is the full project report. Scenario 2D, scenario 7 asymmetry, scenario 8 and the OBSS-PD extension are not supported by the simulator today and are listed in the TODO below.
- Status 2026-11-26: report built and pushed (`build.sh`); PR open, awaiting owner review.
- Post-report TODO (after the report is merged): `docs/planning/post-report-todo.md` - (1) mixed uplink/downlink traffic (mentor scenario 8), (2) graded/asymmetric interference and distances (mentor 2D, 7), (3) OBSS-PD approximation (mentor extension; needs approval, PHY change), plus TCP and bursty traffic.

## v5 — Throughput (started 2026-12-08, branch `feature/v5`)
- Plan: `docs/planning/throughput-plan-v5.md`; decision: ADR-0011. `feature/v4` is frozen at `v4.2.0`.
- v5.0.0 P0 correctness and measurement (BlockAck starvation, metrics, warm-up, optimized build, ns-3.36 trial, gates G0 and G0b). Status: ✅ code done 2026-12-08 on `feature/v5` (gate G0 met; `--addBaVo` fixes ADDBA starvation; G0b: stay on ns-3.29, ns-3.36 trial in `tools/ns336/`); `docs/results/p0-blockack-v5.0.0.md`. Tag `v5.0.0` pending xyz.
- v5.1.0 P1 re-baseline on a correct MAC (gate G1: CW headroom). Status: ✅ done 2026-12-09, gate G1 MET (static CW beats BEB by +53 % / +20 % / +32 % held out on s2 agg / s2 agg+RTS / s4 agg; s4 agg+RTS only +3.6 %); chain middle AP still starved. `docs/results/p1-rebaseline-v5.1.0.md`. Tag `v5.1.0` pending xyz.
- v5.2.0 P2 fairness and downlink under aggregation (gate G2). Status: ✅ done 2026-12-09, gate G2 MET: chain middle AP at floor 10/10 held-out seeds with static 512,64,512 (BEB 0); downlink AP restored from share 0.03 to 0.45 with new `--apOwnCw`. `docs/results/p2-fairness-downlink-v5.2.0.md`. Tag `v5.2.0` pending xyz.
- v5.3.0 P3 learned joint CW + aggregation control, only if G1 passes (gate G3). Status: ✅ done 2026-12-09, gate G3 NOT met (negative result): independent, global, kwdirect(+floor) and shared RAFA do not reach the static role-aware setting on the hidden chain (middle AP 0-5 Mbps vs 23-36). `docs/results/p3-learned-control-v5.3.0.md`. Tag `v5.3.0` pending xyz.
- v5.4.0 P4 integration and report. Status: ✅ done 2026-12-10 (240 runs, seeds 200-209): v5 stack vs 802.11 default (agg+RTS): s2 saturated +19.6 %, chain middle AP 0 -> 16.9 Mbps (total -15 %), downlink AP 3.9 -> 42.2 Mbps at equal total. `docs/results/p4-integration-v5.4.0.md`. Tag `v5.4.0` pending xyz. Optional extensions (PHY, channels, OBSS-PD, 4-10 AP cells, learner redesign) not started.
- v5.5.0 robustness at 20 s (reduced from 30 s for compute): ✅ 2026-12-12, gate H1 met for signs (s2 +19.5 %, chain middle AP 0 to 38 Mbps, downlink AP 4.3 to 49 Mbps); `docs/results/v5.5.0-robustness.md`. Next v5.6.0 (4-10 APs). Continuation plan: https://claude.ai/artifact/1retUCig1y779WtvaQNG46

## Not Planned for v1

- Mobility
- Dynamic station addition
- Detailed AP interference modeling
- Per-station Actor agents
