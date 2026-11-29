"""Tables for scenarios 7 (graded and one-way interference) and 8 (uplink and downlink) from the committed result docs
docs/results/graded-interference-w4-v4.2.0.md and uplink-downlink-c1-v4.2.0.md (alpha 1 blocks). stdlib only. Writes generated/tbl_h7_graded.md and tbl_h8_dir.md."""
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))
RES = os.path.join(HERE, "..", "..", "..", "results")
GEN = os.path.join(HERE, "..", "generated")


def blocks(path):
    out, cur = {}, None
    for line in open(path):
        m = re.match(r"## Cell (\w+) alpha (\d)", line)
        if m:
            cur = (m.group(1), int(m.group(2)))
            out[cur] = {}
        elif cur and line.startswith("| ") and not line.startswith("| method") and not line.startswith("|---"):
            c = [x.strip() for x in line.strip().strip("|").split("|")]
            out[cur][c[0]] = c
    return out


def row(c):
    # method, n, per-AP, mean U, floors met, share, dU
    return c[2], c[3], c[4], c[5]


def table(path, cells, names, methods, labels, note, cols):
    b = blocks(path)
    t = ["| Cell | Method | Per-AP goodput (Mbit/s) | Utility U | Floors met | Share of the oracle's gain |", "|---|---|---|---|---|---|"]
    for cell in cells:
        for mk, lab in zip(methods, labels):
            keys = [k for k in b[(cell, 1)] if re.fullmatch(mk, k)]
            if not keys:
                continue
            ap, u, fl, sh = [], [], [], []
            na = cell == "ow100"
            for k in keys:
                a, uu, ff, ss = row(b[(cell, 1)][k])
                ap.append(a); u.append(float(uu)); fl.append(ff); sh.append(ss)
            if len(keys) == 1:
                t.append("| %s | %s | %s | %s | %s | %s |" % (names[cell], lab, ap[0], uu, ff, "n/a" if na and lab != "BEB" else ss))
            else:
                shv = [float(s) for s in sh if s not in ("-", "")]
                t.append("| %s | %s (%d training seeds, seeds 103-107) | %s | %.2f | %s | %s |" % (names[cell], lab, len(keys), ap[0] + " (first seed)", sum(u) / len(u), "/".join(f.split("/")[0] for f in fl) + " of 5", "n/a" if na else (("%.2f to %.2f" % (min(shv), max(shv))) if shv else "-")))
    t.append("")
    t.append(note)
    return "\n".join(t) + "\n"


g = table(os.path.join(RES, "graded-interference-w4-v4.2.0.md"), ["g85", "g100", "ow100"],
          {"g85": "1-3 at 85 dB", "g100": "1-3 at 100 dB", "ow100": "1>3 at 100 dB (one-way)"},
          ["beb", "idlesense", "dac514", r"f1-a1", r"kwdirect-a1", r"rafa-t\d", r"global-t\d"],
          ["BEB", "IdleSense", "DAC", "Exact static oracle", "kwdirect", "RAFA", "Global-CW OSCAR"],
          "Held-out seeds 103 to 122 (60 s runs, second half), 20 seeds per non-learned method; learners are scored on seeds 103 to 107. U is the proportional-fair utility of the per-AP goodputs (alpha 1). Share = (U - U of BEB) / (U of the oracle - U of BEB); not given for the one-way cell, where only one grid point meets the floors, so the oracle is not an optimum there. 'Floors met' counts the seeds in which every AP keeps at least 95 % of min(its BEB goodput, one third of BEB's total).", None)
open(os.path.join(GEN, "tbl_h7_graded.md"), "w").write(g)
d = table(os.path.join(RES, "uplink-downlink-c1-v4.2.0.md"), ["u3", "b3", "m3", "d3", "b4", "d4"],
          {"u3": "3 APs, uplink", "b3": "3 APs, both", "m3": "3 APs, mixed (u, d, b)", "d3": "3 APs, downlink", "b4": "4 APs, both", "d4": "4 APs, downlink"},
          ["beb", "idlesense", "dac514", "f1-a1", "kwdirect-a1"], ["BEB", "IdleSense", "DAC", "Exact static oracle", "kwdirect"],
          "Held-out seeds 103 to 122 (60 s runs, second half), 20 seeds per row, alpha 1. The oracle is the exact static CW point chosen on seeds 0 to 2 (CW down to 4). Share as in the graded table; 'Floors met' as in the graded table.", None)
open(os.path.join(GEN, "tbl_h8_dir.md"), "w").write(d)
print(g); print(d)
