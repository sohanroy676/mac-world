# v5.3.0 P3: learned control on the corrected MAC, hidden chain (2026-12-09)

Setup (fact): 10,10,10 STAs, `--apHidden 1-3`, `--trafficStart 2`, saturated 150 Mbps/STA, MAC = `--staAmpdu=65535 --apAmpdu=65535 --addBaVo=true --useRts=true`, 30 s, one seed (0), trainer `OSCAR_multi_ap_train.py` (new pass-through `--ns3Extra`), CPU, ns-3.29 optimized, gym stepping 10 ms. Per-AP Mbps = delivered packets (`DELAY ... n=`, whole run after traffic start) x 1464 B / 28 s. Raw lines: `docs/figures/v5.3.0/*.delay.txt`. Single seed, one training run each: screening, not statistics.

| controller | AP1 | AP2 (middle) | AP3 | total | sum ln |
|---|---|---|---|---|---|
| BEB | 121.0 | 0.0 | 125.3 | 246.4 | 5.0 |
| static 512,64,512 (P2 reference) | 99.0 | 23.1 | 99.0 | 221.1 | 12.3 |
| static 512,32,512 | 84.2 | 35.9 | 84.3 | 204.3 | 12.5 |
| kwdirect (default) | 128.3 | 0.1 | 128.4 | 256.7 | 6.8 |
| kwdirect + floor 10 Mbps on middle | 111.5 | 4.9 | 111.5 | 227.9 | 11.0 |
| independent DDPG (OSCAR-style, loss obs) | 129.1 | 0.0 | 127.9 | 257.0 | 5.1 |
| global DDPG (one CW for all) | 128.9 | 0.0 | 128.9 | 257.9 | 6.7 |
| shared RAFA, fair reward, floor 10, 4 episodes x 15 s | (last episode) 109 | 4 | 109 | 223 | about 11 |

Findings:
- Fact: no existing controller serves the starved middle AP as well as the P2 static setting. The best (kwdirect with a floor) reaches 4.9 Mbps against 23-36 for the static pair; sum ln 11.0 vs 12.3-12.5.
- Fact: kwdirect with a floor drove all three CWs to the 1024 clamp (identical results for three step-size variants). Shared RAFA converged to CW about 950 for all APs. Neither found the asymmetric pattern (middle CW small, edges large) that the grid found.
- Inference: the reward/observation signals the learners see are flat for the starved AP (its goodput is about 0, so its local loss and reward give no gradient toward a lower CW), and the learners' action coupling (shared CW range, symmetric start) favors uniform CW. The v4 role-aware RAFA features (Retry, idle) did not help in this budget.
- Not tried: a learner with a role-asymmetric initial CW, per-AP CW limits, or the longer v4 training budgets (v4 used 6 episodes x many seeds on Actions); learning of the AP-only CW or aggregation size (needs a new action interface in `cw.cc`); multiple seeds; unsaturated loads.

## Gate G3
NOT met on this budget: no learned or online controller is within 5 % of, or better than, the best static setting on this chain cell, and none meets the middle-AP floor where the static setting does. Recorded as a result, not a claim: learned joint control is not needed to obtain the P2 gains, and the learners as built here do not find them.
Decision: keep the P2 static role-aware settings as the v5 headline reference and do not spend more compute on P3 without a new learner design. Proceed to P4 (integration and report).
