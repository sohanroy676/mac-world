#!/usr/bin/env python3
"""v5.1.0 P1 confirmation: chosen static CW vs BEB on held-out seeds. Usage: OUT.jsonl SEEDS  (CW choices are hard-coded from the screening table)"""
import json, sys
from concurrent.futures import ThreadPoolExecutor
import p1_screen_v5_1_0 as s
CHOICE = {("s2", "agg"): (512, 512), ("s2", "aggrts"): (256, 256), ("s4", "agg"): (256, 512, 256), ("s4", "aggrts"): (64, 512, 64)}
seeds = [int(x) for x in sys.argv[2].split(",")]
js = []
for (cell, mac), cw in CHOICE.items():
    c = s.CELLS[cell]
    for seed in seeds:
        base = ["--disableGym=true", "--simTime=6", "--offeredLoad=150", f"--apStaCounts={c['counts']}", f"--seed={seed}"] + c["extra"] + s.MACS[mac]
        js.append(dict(cell=cell, mac=mac, seed=seed, load=150, ctl="beb", cw=None, args=base + ["--dryRun=true"]))
        js.append(dict(cell=cell, mac=mac, seed=seed, load=150, ctl="static", cw=list(cw), args=base + ["--apCws=" + ",".join(map(str, cw))]))
with ThreadPoolExecutor(4) as ex, open(sys.argv[1], "a") as f:
    for r in ex.map(s.run, js):
        f.write(json.dumps(r) + "\n"); f.flush()
