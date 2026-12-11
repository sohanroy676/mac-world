#!/usr/bin/env python3
"""v5.5.0 robustness at 20 s. Stage A (tuning seeds 290-292, saturated): local CW grid around the v5.4.0 settings.
Stage B (held-out seeds 300-309): default_rts BEB vs v5 (CW from --best JSON) at sat and 0.3/0.6/0.9 load.
Usage: p5_robust_v5_5_0.py A OUT.jsonl | B OUT.jsonl BEST.json"""
import itertools, json, sys
from concurrent.futures import ThreadPoolExecutor
import p1_screen_v5_1_0 as s
SIM = "--simTime=20"
CELLS = {
  "s2": dict(counts="10,20", extra=["--trafficStart=1.5"], loads=dict(l30=0.8, l60=1.6, l90=2.4)),
  "s4": dict(counts="10,10,10", extra=["--apHidden=1-3", "--trafficStart=2"], loads=dict(l30=1.75, l60=3.5, l90=5.25)),
  "dl": dict(counts="10,10", extra=["--apDir=d,b", "--trafficStart=1.5"], loads=dict(l30=1.45, l60=2.9, l90=4.35)),
}
GRID = {  # (BSS CWs, AP-only CW or None)
  "s2": [((c, c), None) for c in (128, 256, 512)],
  "s4": [((e, m, e), None) for e in (256, 512, 1024) for m in (32, 64, 128)],
  "dl": [((b, b), f"{o},0") for b in (64, 128, 256) for o in (4, 6, 8)],
}
def args(cell, load, seed, ctl, cw=None, own=None):
    c = CELLS[cell]
    a = [ "--disableGym=true", SIM, f"--offeredLoad={load}", f"--apStaCounts={c['counts']}", f"--seed={seed}"] + c["extra"] + s.MACS["aggrts"]
    if ctl == "beb": a.append("--dryRun=true")
    else:
        a.append("--apCws=" + ",".join(map(str, cw)))
        if own: a.append(f"--apOwnCw={own}")
    return a
def job(cell, lname, load, seed, ctl, cw=None, own=None):
    return dict(cell=cell, mac="aggrts", seed=seed, load=lname, ctl=ctl, cw=list(cw) if cw else None, own=own, args=args(cell, load, seed, ctl, cw, own))
def run(j):
    r = s.run(j); r["own"] = j["own"]
    if j["own"]: r["cwcheck"] = "n/a"
    return r
if __name__ == "__main__":
    stage, out = sys.argv[1], sys.argv[2]; js = []
    if stage == "A":
        for cell, g in GRID.items():
            for seed in (290, 291):
                for cw, own in g: js.append(job(cell, "sat", 150, seed, "static", cw, own))
    else:
        best = json.load(open(sys.argv[3]))
        for cell in CELLS:
            cw, own = best[cell]["cw"], best[cell]["own"]
            for lname, load in [("sat", 150), ("l60", CELLS[cell]["loads"]["l60"])]:
                for seed in range(300, 307):
                    js.append(job(cell, lname, load, seed, "beb"))
                    js.append(job(cell, lname, load, seed, "static", cw, own))
    print(len(js), "jobs", file=sys.stderr)
    with ThreadPoolExecutor(4) as ex, open(out, "a") as f:
        for r in ex.map(run, js): f.write(json.dumps(r) + "\n"); f.flush()
