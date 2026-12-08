#!/usr/bin/env python3
"""v5.1.0 P1: headroom = (best static - BEB)/BEB per cell x MAC. Floor: every AP >= 0.95 x its BEB mean."""
import json, sys, statistics as st, collections
rows = [json.loads(l) for l in open(sys.argv[1])]
by = collections.defaultdict(list)
for r in rows:
    if r["assoc"] != "PASS" or r["cwcheck"] == "FAIL": continue
    by[(r["cell"], r["mac"], r["ctl"], tuple(r["cw"] or []))].append(r)
def mean_aps(rs): return [st.mean(x["thr"][i] for x in rs) for i in range(len(rs[0]["thr"]))]
print("| cell | MAC | BEB agg | BEB per-AP | best static CW | static agg | headroom | floors |")
print("|---|---|---|---|---|---|---|---|")
for cell in sorted({k[0] for k in by}):
    for mac in ("old", "agg", "aggrts"):
        b = by.get((cell, mac, "beb", ()))
        if not b: continue
        bm = mean_aps(b); bagg = sum(bm)
        best = None
        for k, rs in by.items():
            if k[:3] != (cell, mac, "static") or len(rs) < len(b): continue
            m = mean_aps(rs)
            ok = all(m[i] >= 0.95 * bm[i] for i in range(len(m)))
            if ok and (best is None or sum(m) > best[0]): best = (sum(m), k[3], m)
        if best is None: print(f"| {cell} | {mac} | {bagg:.1f} | {[round(x,1) for x in bm]} | none feasible | | | |"); continue
        print(f"| {cell} | {mac} | {bagg:.1f} | {[round(x,1) for x in bm]} | {list(best[1])} | {best[0]:.1f} | {100*(best[0]-bagg)/bagg:+.1f} % | ok |")
