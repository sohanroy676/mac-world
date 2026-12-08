#!/usr/bin/env python3
import json, sys, math, collections, statistics as st
rows = [json.loads(l) for l in open(sys.argv[1])]
d = collections.defaultdict(list)
for r in rows:
    if r["assoc"] == "PASS": d[(r["cell"], r["load"], r["mac"])].append(r)
def ci(x): return 2.262 * st.stdev(x) / math.sqrt(len(x)) if len(x) > 1 else float("nan")
pf = lambda t: sum(math.log(max(v, 0.01)) for v in t)
print("| cell | load | config | n | total Mbps (95 % CI) | per-AP mean | min-AP mean | sum ln |"); print("|---|---|---|---|---|---|---|---|")
for cell in ("s2", "s4", "dl"):
    for load in ("sat", "unsat"):
        for mac in ("oscar", "default", "default_rts", "v5"):
            rs = d.get((cell, load, mac))
            if not rs: continue
            tot = [sum(r["thr"]) for r in rs]; k = len(rs[0]["thr"])
            per = [st.mean(r["thr"][i] for r in rs) for i in range(k)]
            print(f"| {cell} | {load} | {mac} | {len(rs)} | {st.mean(tot):.1f} +- {ci(tot):.1f} | {[round(x,1) for x in per]} | {min(per):.1f} | {st.mean(pf(r['thr']) for r in rs):.2f} |")
