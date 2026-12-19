#!/usr/bin/env python3
"""v5.4.0 P4: OSCAR config / 802.11 default / v5 stack on held-out seeds 200-209, saturated and unsaturated (0.6 x agg+RTS BEB capacity).
Usage: OUT.jsonl [-j 4]"""
import json, sys
from concurrent.futures import ThreadPoolExecutor
import p1_screen_v5_1_0 as s
CELLS = {
  "s2": dict(counts="10,20", extra=["--trafficStart=1.5"], load_unsat=1.6, v5=dict(cw="256,256", own=None)),
  "s4": dict(counts="10,10,10", extra=["--apHidden=1-3", "--trafficStart=2"], load_unsat=3.5, v5=dict(cw="512,64,512", own=None)),
  "dl": dict(counts="10,10", extra=["--apDir=d,b", "--trafficStart=1.5"], load_unsat=2.9, v5=dict(cw="128,128", own="6,0")),
}
js = []
for cell, c in CELLS.items():
    for load, lname in ((150, "sat"), (c["load_unsat"], "unsat")):
        for seed in range(200, 210):
            base = ["--disableGym=true", "--simTime=6", f"--offeredLoad={load}", f"--apStaCounts={c['counts']}", f"--seed={seed}"] + c["extra"]
            def add(name, mac, ctl, extra):
                js.append(dict(cell=cell, mac=name, seed=seed, load=lname, ctl=ctl, cw=None, args=base + s.MACS[mac] + extra))
            add("oscar", "old", "beb", ["--dryRun=true"])
            add("default", "agg", "beb", ["--dryRun=true"])
            add("default_rts", "aggrts", "beb", ["--dryRun=true"])
            v = c["v5"]
            add("v5", "aggrts", "static", [f"--apCws={v['cw']}"] + ([f"--apOwnCw={v['own']}"] if v["own"] else []))
if __name__ == "__main__":
    def run(j):
        r = s.run(j); r["cwcheck"] = "n/a" if j["mac"] == "v5" and "--apOwnCw" in " ".join(j["args"]) else r["cwcheck"]; return r
    with ThreadPoolExecutor(4) as ex, open(sys.argv[1], "a") as f:
        for r in ex.map(run, js): f.write(json.dumps(r) + "\n"); f.flush()
