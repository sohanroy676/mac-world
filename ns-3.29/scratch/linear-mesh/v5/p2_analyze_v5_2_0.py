#!/usr/bin/env python3
"""v5.2.0 P2: chain cell, objective sum ln(AP Mbps) (proportional fairness, alpha 1) and middle-AP floor.
Floor (decision): middle AP >= 10 % of the mean of the two outer APs, on every seed. Usage: p2_analyze.py FILE.jsonl [FILE2 ...]"""
import json, sys, math, statistics as st, collections
rows = [json.loads(l) for f in sys.argv[1:] for l in open(f)]
by = collections.defaultdict(list)
for r in rows:
    if r["assoc"] == "PASS" and r["cwcheck"] != "FAIL" and r["cell"] in ("s4", "s4x", "s4y"):
        by[(r["mac"], r["ctl"], tuple(r["cw"] or []))].append(r)
pf = lambda t: sum(math.log(max(x, 0.01)) for x in t)
def seeds_ok(rs): return all(r["thr"][1] >= 0.1 * (r["thr"][0] + r["thr"][2]) / 2 for r in rs)
print("| MAC | controller | CW | agg Mbps | per-AP | sum ln | floor on all seeds |"); print("|---|---|---|---|---|---|---|")
for mac in ("old", "agg", "aggrts"):
    cands = []
    for (m, ctl, cw), rs in by.items():
        if m != mac or len(rs) < 3: continue
        mt = [st.mean(r["thr"][i] for r in rs) for i in range(3)]
        cands.append((st.mean(pf(r["thr"]) for r in rs), ctl, cw, mt, seeds_ok(rs)))
    beb = [c for c in cands if c[1] == "beb"]
    if beb: c = beb[0]; print(f"| {mac} | BEB | - | {sum(c[3]):.1f} | {[round(x,1) for x in c[3]]} | {c[0]:.2f} | {c[4]} |")
    st_c = sorted([c for c in cands if c[1] == "static"], key=lambda c: -c[0])
    for c in st_c[:2]: print(f"| {mac} | static best PF | {list(c[2])} | {sum(c[3]):.1f} | {[round(x,1) for x in c[3]]} | {c[0]:.2f} | {c[4]} |")
    ok = sorted([c for c in st_c if c[4]], key=lambda c: -sum(c[3]))
    if ok: c = ok[0]; print(f"| {mac} | static max agg with floor | {list(c[2])} | {sum(c[3]):.1f} | {[round(x,1) for x in c[3]]} | {c[0]:.2f} | True |")
