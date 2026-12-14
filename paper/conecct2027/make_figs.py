import json, collections, math, sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from scipy import stats
out = sys.argv[2]
B, O = "#257de0", "#f47230"
plt.rcParams.update({"font.size": 7, "font.family": "serif", "axes.spines.top": False, "axes.spines.right": False,
                     "axes.edgecolor": "#666666", "axes.labelcolor": "#191919", "xtick.color": "#666666", "ytick.color": "#666666",
                     "pdf.fonttype": 42})
# Fig 1: per-AP throughput, saturated 20 s, BEB vs static
d = collections.defaultdict(list)
for l in open(sys.argv[1]):
    r = json.loads(l); d[(r["cell"], r["load"], r["ctl"])].append(r["thr"])
def ms(v, i):
    x = [s[i] for s in v]; n = len(x); m = sum(x)/n
    sd = (sum((a-m)**2 for a in x)/(n-1))**.5
    return m, stats.t.ppf(.975, n-1)*sd/n**.5
groups = [("s2", "2AP", ["AP1", "AP2"]), ("s4", "Chain", ["AP1", "AP2 mid", "AP3"]), ("dl", "Down", ["AP1 dl", "AP2"])]
fig, ax = plt.subplots(figsize=(3.5, 1.75))
x0, ticks, labels, w = 0, [], [], 0.38
for cell, name, aps in groups:
    for i, ap in enumerate(aps):
        for k, (ctl, c) in enumerate([("beb", B), ("static", O)]):
            m, ci = ms(d[(cell, "sat", ctl)], i)
            ax.bar(x0 + (k-0.5)*w*1.05, m, w, color=c, yerr=ci, error_kw=dict(lw=0.6, capsize=1.5, ecolor="#191919"),
                   hatch="////" if ctl == "static" else None, edgecolor="white", linewidth=0.3,
                   label=("BEB" if ctl == "beb" else "Static CW") if x0 == 0 else None)
        ticks.append(x0); labels.append(ap); x0 += 1
    x0 += 0.6
ax.set_xticks(ticks); ax.set_xticklabels(labels, fontsize=6)
ax.set_ylabel("Throughput (Mbps)")
ax.grid(axis="y", color="#e6e6e6", lw=0.4); ax.set_axisbelow(True)
for xm, name in [(0.5, "2AP"), (3.6, "Chain"), (6.7, "Down")]:
    ax.text(xm, 112, name, ha="center", fontsize=7, color="#191919")
ax.set_ylim(0, 120)
ax.legend(frameon=False, fontsize=6, loc="upper left", ncol=1, bbox_to_anchor=(0.0, 0.9))
fig.tight_layout(pad=0.2); fig.savefig(out + "/fig_perap.pdf"); plt.close(fig)
# Fig 2: scaling (Table II)
N = [2, 4, 6, 10]
g = [(32.3, 26.3), (29.5, 27.5), (31.5, 18.9), (32.2, 23.9)]
ind = [(3.8, 27.2), (-27.0, 21.8), (-35.8, 109.7), (-46.2, 12.2)]
fig, ax = plt.subplots(figsize=(3.5, 1.6))
ax.axhline(0, color="#999999", lw=0.6)
ax.errorbar([n-0.12 for n in N], [a for a, _ in g], yerr=[b for _, b in g], color=B, marker="o", ms=3.5, lw=1.2, capsize=2, elinewidth=0.6, label="Global agent")
ax.errorbar([n+0.12 for n in N], [a for a, _ in ind], yerr=[b for _, b in ind], color=O, marker="s", ms=3.5, lw=1.2, capsize=2, elinewidth=0.6, ls="--", label="Independent agents")
ax.set_xticks(N); ax.set_xlabel("Number of APs $N$ (60 STAs in total)"); ax.set_ylabel("Change vs. BEB (%)")
ax.set_ylim(-150, 80)
ax.grid(axis="y", color="#e6e6e6", lw=0.4); ax.set_axisbelow(True)
ax.legend(frameon=False, fontsize=6, loc="lower left")
fig.tight_layout(pad=0.2); fig.savefig(out + "/fig_scale.pdf"); plt.close(fig)
# Fig 3: MAC ladder (Table IV totals)
rows = ["No A-MPDU", "A-MPDU", "A-MPDU+RTS", "A-MPDU+RTS,\nstatic CW"]
tot = {"2AP": [25.4, 56.6, 82.1, 98.2], "Chain": [52.7, 134.0, 176.1, 150.1], "Down": [32.6, 68.8, 95.0, 94.7]}
worst = {"2AP": [9.1, 21.2, 30.2, 32.6], "Chain": [1.0, 0.0, 0.0, 16.9], "Down": [13.5, 2.0, 3.9, 42.2]}
cols = ["#b6d5f8", "#6aabf1", "#257de0", "#0f4a96"]
fig, axs = plt.subplots(1, 2, figsize=(3.5, 1.55))
for ax, data, yl in [(axs[0], tot, "Total (Mbps)"), (axs[1], worst, "Worst AP (Mbps)")]:
    for ci, cell in enumerate(data):
        for k in range(4):
            ax.bar(ci + (k-1.5)*0.2, data[cell][k], 0.19, color=cols[k], edgecolor="white", linewidth=0.3, label=rows[k] if ci == 0 else None)
    ax.set_xticks(range(3)); ax.set_xticklabels(list(data)); ax.set_ylabel(yl)
    ax.grid(axis="y", color="#e6e6e6", lw=0.4); ax.set_axisbelow(True)
h, l = axs[0].get_legend_handles_labels()
fig.legend(h, [s.replace("\n", " ") for s in l], frameon=False, fontsize=5.5, ncol=4, loc="upper center", bbox_to_anchor=(0.5, 1.02), handlelength=1)
fig.tight_layout(pad=0.2, rect=(0, 0, 1, 0.9)); fig.savefig(out + "/fig_ladder.pdf"); plt.close(fig)
print("ok")
