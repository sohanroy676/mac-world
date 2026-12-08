#!/usr/bin/env python3
"""v5.1.0 P1 screening: MAC config x static CW grid vs BEB. Usage: p1_screen_v5_1_0.py OUT.jsonl [--cells s2,s4] [--seeds 100,101,102]"""
import argparse, itertools, json, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
BIN = os.environ.get("CWBIN", "/home/user/mac-world/ns-3.29/build/scratch/linear-mesh/linear-mesh")
LIB = os.path.dirname(BIN).rsplit("/build/", 1)[0] + "/build/lib"
MACS = {
  "old":  ["--staAmpdu=0", "--apAmpdu=0"],
  "agg":  ["--staAmpdu=65535", "--apAmpdu=65535", "--addBaVo=true"],
  "aggrts": ["--staAmpdu=65535", "--apAmpdu=65535", "--addBaVo=true", "--useRts=true"],
}
CELLS = {
  "s2": dict(counts="10,20", extra=["--trafficStart=1.5"], grid=[(c, c) for c in (16, 32, 64, 128, 256, 512)]),
  "s4": dict(counts="10,10,10", extra=["--apHidden=1-3", "--trafficStart=2"],
             grid=[(e, m, e) for e in (32, 64, 128, 256) for m in (32, 128, 512, 1024)]),
  # v5.2.0 P2: small middle CW to serve the hidden-node victim
  "s4x": dict(counts="10,10,10", extra=["--apHidden=1-3", "--trafficStart=2"],
              grid=[(e, m, e) for e in (128, 256, 512) for m in (16, 24, 32, 64)]),
  "s4y": dict(counts="10,10,10", extra=["--apHidden=1-3", "--trafficStart=2"],
              grid=[(1024, m, 1024) for m in (32, 64, 128)]),
  # v5.2.0 P2: downlink-only AP1 vs both-direction AP2
  "dl": dict(counts="10,10", extra=["--apDir=d,b", "--trafficStart=1.5"], grid=[(c, c) for c in (32, 64, 128, 256, 512)]),
}
def jobs(cells, seeds, macs, load):
    for cell in cells:
        c = CELLS[cell]
        for mac, seed in itertools.product(macs, seeds):
            base = ["--disableGym=true", "--simTime=6", f"--offeredLoad={load}", f"--apStaCounts={c['counts']}", f"--seed={seed}"] + c["extra"] + MACS[mac]
            yield dict(cell=cell, mac=mac, seed=seed, load=load, ctl="beb", cw=None, args=base + ["--dryRun=true"])
            for cw in c["grid"]:
                yield dict(cell=cell, mac=mac, seed=seed, load=load, ctl="static", cw=list(cw), args=base + ["--apCws=" + ",".join(map(str, cw))])
def run(j):
    env = dict(os.environ, LD_LIBRARY_PATH=LIB)
    with tempfile.TemporaryDirectory() as d:
        out = subprocess.run([BIN] + j["args"], cwd=d, env=env, capture_output=True, text=True, timeout=3600)
    txt = out.stdout + out.stderr
    aps = re.findall(r"^AP(\d+) stas=(\d+) .*?throughput=([\d.]+) Mbps jain_flows=([\d.]+)", txt, re.M)
    r = dict(j); r.pop("args")
    r["thr"] = [float(a[2]) for a in aps]; r["jain"] = [float(a[3]) for a in aps]
    r["cwcheck"] = "PASS" if "Per-AP CW check: PASS" in txt else ("n/a" if j["ctl"] == "beb" else "FAIL")
    r["assoc"] = "PASS" if "Association check: PASS" in txt else "FAIL"
    return r
if __name__ == "__main__":
    ap = argparse.ArgumentParser(); ap.add_argument("out"); ap.add_argument("--cells", default="s2,s4")
    ap.add_argument("--seeds", default="100,101,102"); ap.add_argument("--macs", default="old,agg,aggrts")
    ap.add_argument("--load", type=float, default=150); ap.add_argument("-j", type=int, default=4)
    a = ap.parse_args()
    js = list(jobs(a.cells.split(","), [int(s) for s in a.seeds.split(",")], a.macs.split(","), a.load))
    print(len(js), "jobs", file=sys.stderr)
    done = set()
    if os.path.exists(a.out):
        for l in open(a.out): r = json.loads(l); done.add((r["cell"], r["mac"], r["seed"], r["load"], r["ctl"], tuple(r["cw"] or [])))
    js = [j for j in js if (j["cell"], j["mac"], j["seed"], j["load"], j["ctl"], tuple(j["cw"] or [])) not in done]
    with ThreadPoolExecutor(a.j) as ex, open(a.out, "a") as f:
        for r in ex.map(run, js):
            f.write(json.dumps(r) + "\n"); f.flush()
