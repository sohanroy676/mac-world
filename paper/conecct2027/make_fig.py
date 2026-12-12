"""Figure for the CONECCT 2027 paper. Values copied from docs/results/v5.5.0-robustness.md
(Stage B, held-out seeds 300-306, saturated load) and docs/results/p4-integration-v5.4.0.md (s2 sat)."""
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

fig, ax = plt.subplots(1, 2, figsize=(3.5, 1.9), gridspec_kw={"width_ratios": [1, 1.1]})

# (a) minimum per-AP throughput, saturated, BEB vs role-aware static (v5.5.0)
cells = ["2 AP", "Chain", "Downlink"]
beb = [33.8, 0.0, 4.3]
v5 = [38.3, 38.0, 49.2]
x = np.arange(3); w = 0.38
ax[0].bar(x - w/2, beb, w, label="BEB", color="#9aa5b1")
ax[0].bar(x + w/2, v5, w, label="Role-aware", color="#1f6f8b")
ax[0].set_xticks(x); ax[0].set_xticklabels(cells, fontsize=6)
ax[0].set_ylabel("Min-AP Mbps", fontsize=6.5)
ax[0].tick_params(labelsize=6)
ax[0].legend(fontsize=5.5, frameon=False, loc="upper left")
ax[0].set_title("(a) Worst AP, saturated", fontsize=6.5)

# (b) MAC ladder, 2-AP saturated total throughput (p4, seeds 200-209)
labs = ["v4 MAC", "+A-MPDU", "+RTS", "+role CW"]
vals = [25.4, 56.6, 82.1, 98.2]
ax[1].bar(range(4), vals, color=["#9aa5b1", "#9aa5b1", "#9aa5b1", "#1f6f8b"])
ax[1].set_xticks(range(4)); ax[1].set_xticklabels(labs, fontsize=5.5, rotation=20)
ax[1].set_ylabel("Total Mbps", fontsize=6.5)
ax[1].tick_params(labelsize=6)
ax[1].set_title("(b) 2-AP saturated total", fontsize=6.5)
for a in ax:
    a.spines[["top", "right"]].set_visible(False)
plt.tight_layout(pad=0.4)
plt.savefig("figs/fig1.pdf")
