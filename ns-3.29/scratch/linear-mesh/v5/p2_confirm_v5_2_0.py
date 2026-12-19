#!/usr/bin/env python3
"""v5.2.0 P2 chain confirmation: static 512,64,512 on seeds 103-112, agg and agg+RTS, plus BEB. Usage: OUT.jsonl"""
import json, sys
from concurrent.futures import ThreadPoolExecutor
import p1_screen_v5_1_0 as s
c = s.CELLS["s4"]; js = []
for mac in ("agg", "aggrts"):
    for seed in range(103, 113):
        base = ["--disableGym=true", "--simTime=6", "--offeredLoad=150", f"--apStaCounts={c['counts']}", f"--seed={seed}"] + c["extra"] + s.MACS[mac]
        js.append(dict(cell="s4", mac=mac, seed=seed, load=150, ctl="static", cw=[512, 64, 512], args=base + ["--apCws=512,64,512"]))
        if seed < 106: js.append(dict(cell="s4", mac=mac, seed=seed, load=150, ctl="beb", cw=None, args=base + ["--dryRun=true"]))
with ThreadPoolExecutor(4) as ex, open(sys.argv[1], "a") as f:
    for r in ex.map(s.run, js): f.write(json.dumps(r) + "\n"); f.flush()
