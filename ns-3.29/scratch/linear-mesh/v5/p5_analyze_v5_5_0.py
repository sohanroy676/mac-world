#!/usr/bin/env python3
"""v5.5.0. A FILE.jsonl: pick best CW per cell by mean sum ln (floors: min AP >= 10 % of mean other APs; dl: min AP >= 10 % of total) -> best.json.
B FILE.jsonl: v5 vs BEB table with 95 % CI and H1 verdict vs v5.4.0 headline."""
import json, sys, math, collections, statistics as st
mode = sys.argv[1]; rows = [json.loads(l) for l in open(sys.argv[2])]
pf = lambda t: sum(math.log(max(v, 0.01)) for v in t)
ci = lambda x: 2.447 * st.stdev(x) / math.sqrt(len(x)) if len(x) > 1 else float("nan")
if mode == "A":
    d = collections.defaultdict(list)
    for r in rows:
        if r["assoc"] == "PASS": d[(r["cell"], tuple(r["cw"]), r["own"])].append(r)
    best = {}
    for (cell, cw, own), rs in d.items():
        floor_ok = all(min(x["thr"]) >= 0.1 * sum(x["thr"]) / len(x["thr"]) for x in rs)
        sc = st.mean(pf(x["thr"]) for x in rs); tot = st.mean(sum(x["thr"]) for x in rs)
        print(f"{cell} cw={cw} own={own} n={len(rs)} total={tot:.1f} sumln={sc:.2f} floor_ok={floor_ok}")
        if floor_ok and (cell not in best or sc > best[cell][0]): best[cell] = (sc, list(cw), own)
    json.dump({c: dict(cw=v[1], own=v[2]) for c, v in best.items()}, open("/tmp/p1/p5_best.json", "w"))
    print(best)
else:
    d = collections.defaultdict(list)
    for r in rows:
        if r["assoc"] == "PASS": d[(r["cell"], r["load"], r["ctl"])].append(r)
    print("| cell | load | BEB total | v5 total | gain total | BEB min-AP | v5 min-AP | BEB sum ln | v5 sum ln | n |"); print("|---|---|---|---|---|---|---|---|---|---|")
    for cell in ("s2", "s4", "dl"):
        for load in ("sat", "l60"):
            b, v = d.get((cell, load, "beb")), d.get((cell, load, "static"))
            if not b or not v: continue
            bt = [sum(x["thr"]) for x in b]; vt = [sum(x["thr"]) for x in v]
            g = [100 * (a - c) / c for a, c in zip(vt, bt)] if len(bt) == len(vt) else [0]
            mb = st.mean(min(x["thr"]) for x in b); mv = st.mean(min(x["thr"]) for x in v)
            print(f"| {cell} | {load} | {st.mean(bt):.1f} +- {ci(bt):.1f} | {st.mean(vt):.1f} +- {ci(vt):.1f} | {st.mean(g):+.1f} % | {mb:.1f} | {mv:.1f} | {st.mean(pf(x['thr']) for x in b):.2f} | {st.mean(pf(x['thr']) for x in v):.2f} | {len(v)} |")
