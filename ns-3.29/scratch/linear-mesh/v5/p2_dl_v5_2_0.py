#!/usr/bin/env python3
"""v5.2.0 P2 downlink: AP1 downlink-only vs AP2 both, BSS CW 128 static, AP1-only CW sweep. Usage: OUT.jsonl SEEDS"""
import json, sys
from concurrent.futures import ThreadPoolExecutor
import p1_screen_v5_1_0 as s
seeds = [int(x) for x in sys.argv[2].split(",")]; js = []
for mac in ("agg", "aggrts"):
    for seed in seeds:
        base = ["--disableGym=true", "--simTime=6", "--offeredLoad=150", "--apStaCounts=10,10", "--apDir=d,b", "--trafficStart=1.5", f"--seed={seed}"] + s.MACS[mac]
        for own in (0, 2, 3, 4, 6, 8, 12, 16):
            a = base + ["--apCws=128,128"] + ([f"--apOwnCw={own},0"] if own else [])
            js.append(dict(cell="dlown", mac=mac, seed=seed, load=150, ctl="static", cw=[128, 128, own], args=a))
def run(j):
    r = s.run(j); r["cwcheck"] = "n/a" if j["cw"][2] else r["cwcheck"]; return r
with ThreadPoolExecutor(4) as ex, open(sys.argv[1], "a") as f:
    for r in ex.map(run, js): f.write(json.dumps(r) + "\n"); f.flush()
