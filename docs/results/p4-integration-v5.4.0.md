# v5.4.0 P4: integration, v5 stack vs 802.11 default vs OSCAR config (2026-12-09/10)

Code: `v5/p4_integration_v5_4_0.py`, `p4_analyze_v5_4_0.py`; data `docs/figures/v5.4.0/p4.jsonl` (240 runs, all association checks PASS). Held-out seeds 200-209 (never used for any selection), n=10, 6 s runs, uplink unless noted, direct (non-gym) runs.

Configs: `oscar` = STA/AP A-MPDU off, BEB (the v4.2.0 setting); `default` = A-MPDU on both sides + `--addBaVo`, BEB; `default_rts` = default + RTS/CTS; `v5` = default_rts + the static role-aware settings found on other seeds: s2 BSS CW 256,256; chain 512,64,512; downlink BSS CW 128 plus AP1-only CW 6. Cells: `s2` 10,20 STAs; `s4` chain 10,10,10 `--apHidden=1-3`; `dl` AP1 downlink-only, AP2 both (10,10). Loads: `sat` = 150 Mbps/STA; `unsat` = 0.6 x the default_rts BEB capacity per STA (s2 1.6, s4 3.5, dl 2.9 Mbps/STA; capacity from P1/P2 runs).

## Results (total Mbps with 95 % CI, per-AP mean, sum of ln per-AP Mbps)
| cell | load | config | n | total Mbps (95 % CI) | per-AP mean | min-AP mean | sum ln |
|---|---|---|---|---|---|---|---|
| s2 | sat | oscar | 10 | 25.4 +- 0.1 | [9.1, 16.4] | 9.1 | 5.00 |
| s2 | sat | default | 10 | 56.6 +- 1.3 | [21.2, 35.4] | 21.2 | 6.60 |
| s2 | sat | default_rts | 10 | 82.1 +- 1.4 | [30.2, 51.9] | 30.2 | 7.33 |
| s2 | sat | v5 | 10 | 98.2 +- 0.4 | [32.6, 65.6] | 32.6 | 7.67 |
| s2 | unsat | oscar | 10 | 25.3 +- 0.1 | [9.1, 16.2] | 9.1 | 4.99 |
| s2 | unsat | default | 10 | 36.0 +- 0.5 | [12.2, 23.8] | 12.2 | 5.67 |
| s2 | unsat | default_rts | 10 | 35.2 +- 1.4 | [11.7, 23.5] | 11.7 | 5.61 |
| s2 | unsat | v5 | 10 | 37.9 +- 0.0 | [12.6, 25.3] | 12.6 | 5.77 |
| s4 | sat | oscar | 10 | 52.7 +- 0.2 | [25.9, 1.0, 25.8] | 1.0 | 6.50 |
| s4 | sat | default | 10 | 134.0 +- 1.3 | [67.2, 0.0, 66.9] | 0.0 | 3.80 |
| s4 | sat | default_rts | 10 | 176.1 +- 2.5 | [87.7, 0.0, 88.3] | 0.0 | 4.92 |
| s4 | sat | v5 | 10 | 150.1 +- 2.5 | [66.6, 16.9, 66.7] | 16.9 | 11.17 |
| s4 | unsat | oscar | 10 | 51.9 +- 0.1 | [25.2, 1.5, 25.2] | 1.5 | 6.89 |
| s4 | unsat | default | 10 | 64.7 +- 0.3 | [25.2, 14.2, 25.2] | 14.2 | 9.11 |
| s4 | unsat | default_rts | 10 | 58.3 +- 1.6 | [25.2, 7.9, 25.2] | 7.9 | 8.48 |
| s4 | unsat | v5 | 10 | 75.6 +- 0.0 | [25.2, 25.2, 25.2] | 25.2 | 9.68 |
| dl | sat | oscar | 10 | 32.6 +- 0.6 | [13.5, 19.1] | 13.5 | 5.00 |
| dl | sat | default | 10 | 68.8 +- 1.6 | [2.0, 66.8] | 2.0 | 4.85 |
| dl | sat | default_rts | 10 | 95.0 +- 1.4 | [3.9, 91.1] | 3.9 | 5.85 |
| dl | sat | v5 | 10 | 94.7 +- 0.1 | [42.2, 52.5] | 42.2 | 7.70 |
| dl | unsat | oscar | 10 | 29.6 +- 0.1 | [3.5, 26.0] | 3.5 | 4.51 |
| dl | unsat | default | 10 | 52.7 +- 0.9 | [15.8, 36.9] | 15.8 | 6.36 |
| dl | unsat | default_rts | 10 | 61.5 +- 0.9 | [17.1, 44.4] | 17.1 | 6.63 |
| dl | unsat | v5 | 10 | 55.7 +- 0.2 | [22.9, 32.8] | 22.9 | 6.62 |

## Findings
- Fact: the dominant gain is aggregation plus RTS on a correct MAC, not CW tuning: saturated s2 25.4 (oscar) -> 82.1 (default_rts) Mbps; chain 52.7 -> 176.1; downlink 32.6 -> 95.0. These are gains over the v4.2.0 configuration, not over 802.11.
- Fact: against the 802.11 default (default_rts, the strong reference), the v5 stack gives: s2 saturated +19.6 % total (98.2 vs 82.1, CIs disjoint) and a higher minimum AP (32.6 vs 30.2); chain saturated the middle AP goes from 0.0 to 16.9 Mbps at a cost of 15 % total (150.1 vs 176.1), sum ln 11.2 vs 4.9; downlink saturated the starved AP goes from 3.9 to 42.2 Mbps with the same total (94.7 vs 95.0).
- Fact: unsaturated (0.6 capacity), s2: v5 +7.7 % over default_rts (37.9 vs 35.2; CIs touch), chain: every AP at its offered 25.2 Mbps under v5 where default_rts leaves the middle at 7.9 and default at 14.2; downlink: v5 total 55.7 vs 61.5 for default_rts (worse by 9 %) but the downlink AP is better served (22.9 vs 17.1) and the other AP worse (32.8 vs 44.4).
- Inference: where the default is fair (s2 unsaturated, downlink unsaturated) the v5 gains vanish or trade AP against AP; the benefit is largest where hidden-node or AP-as-one-contender starvation exists.
- Limits: static settings (grid-found), not a learned controller (P3 gate G3 not met); 6 s runs, one seed per cell for each pair; three cells, 2-3 APs, uplink plus one downlink mix; no 4 to 10 AP cells, no mixed capacity re-measurement; saturation level comes from measured capacities of the default_rts BEB, so `unsat` loads are approximate; the grid-chosen CWs were tuned at 6 s and could shift for longer runs; no comparison with the v4 learned controllers on the new MAC beyond P3's one chain run.

## Summary of v5 (gates)
G0 met (defaults byte-identical, optimized == debug), G0b stay on ns-3.29, G1 met (static CW beats BEB +20 to +53 % held out), G2 met (chain middle AP and downlink AP restored), G3 not met (learned controllers do not find the role-aware settings), P4 above.
