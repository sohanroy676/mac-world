# v5.1.0 P1: re-baseline on a corrected MAC (2026-12-08/09)

Code: `ns-3.29/scratch/linear-mesh/v5/p1_screen_v5_1_0.py`, `p1_confirm_v5_1_0.py`, `p1_analyze_v5_1_0.py`. Data: `docs/figures/v5.1.0/{screen,confirm}.jsonl` (per run: per-AP Mbps, Jain, CW and association checks, all PASS). Optimized ns-3.29 build, direct runs (`--disableGym`, static CW via `--apCws`, which ns-3 rounds to 2^k-1 on the STAs).

## Setup (fact)
- Cells (reduced from v4 for speed, 6 s runs): `s2` = 10,20 STAs, `--trafficStart=1.5`; `s4` = 10,10,10 hidden chain `--apHidden=1-3`, `--trafficStart=2`. Uplink, saturated (150 Mbps/STA offered).
- MAC configs: `old` = STA/AP A-MPDU off (v4.2.0); `agg` = `--staAmpdu=65535 --apAmpdu=65535 --addBaVo=true` (the "802.11 default" reference); `aggrts` = agg + `--useRts=true`.
- Controllers: BEB (dry run) and static uniform grids (s2: 16..512; s4: edges {32,64,128,256} x middle {32,128,512,1024}). Screening seeds 100-102 (216 runs). Confirmation of the chosen CW on held-out seeds 103-107 (40 runs).
- Floor: each AP >= 0.95 x its BEB mean. Headroom = best static aggregate vs BEB aggregate.

## Results
Screening (seeds 100-102, selection seeds, so optimistic):

| cell | MAC | BEB agg Mbps | BEB per-AP | best static CW | static agg | headroom |
|---|---|---|---|---|---|---|
| s2 | old | 25.4 | 9.2, 16.1 | 256,256 | 31.4 | +23.8 % |
| s2 | agg | 57.4 | 21.0, 36.4 | 512,512 | 84.8 | +47.7 % |
| s2 | aggrts | 79.8 | 33.9, 45.9 | 256,256 | 98.5 | +23.5 % |
| s4 | old | 52.7 | 25.8, 1.0, 25.9 | none meets floors | | |
| s4 | agg | 133.5 | 66.5, 0.0, 67.0 | 256,512,256 | 175.3 | +31.3 % |
| s4 | aggrts | 175.6 | 87.6, 0.0, 87.9 | 64,512,64 | 180.6 | +2.9 % |

Held-out confirmation (seeds 103-107, mean gain of static over BEB, 95 % CI from t, n=5):

| cell | MAC | BEB | static | gain |
|---|---|---|---|---|
| s2 | agg | 57.1 | 87.5 | +53.4 % +-6.7 |
| s2 | aggrts | 81.6 | 97.9 | +20.2 % +-7.6 |
| s4 | agg | 133.2 | 175.8 | +32.0 % +-1.4 |
| s4 | aggrts | 174.3 | 180.5 | +3.6 % +-1.9 |

## Findings
- Correct aggregation is the dominant lever: BEB goes 25 -> 57 Mbps (s2) and 53 -> 133 Mbps (s4) from `old` to `agg`; RTS/CTS adds a further +40 % (s2) and +31 % (s4) on top of aggregation (it hurt without aggregation in the earlier quick tests).
- Gate G1 (CW headroom >= 5 % in >= 2 cells, held out): MET. Three of four cell x MAC combinations clear it, with `agg` s2 and s4 the strongest. Note the headroom shrinks to +3.6 % on s4 with RTS.
- Chain middle AP: starved under every controller (0.0 Mbps BEB, 0.2 Mbps with the best static). A uniform or per-AP static CW does not fix it in these runs, which is the P2 target (RTS, size caps, schedules/muting); the aggregate gain in s4 comes from the two outer APs.
- Limits: reduced cells, one traffic load (saturated), no unsaturated loads 0.6/0.9 yet, A-MSDU factor not implemented, statics only (no oracle search beyond the grid, no learner), chosen CW per cell from the same 3 seeds as the screen (confirmation seeds are independent).

## Decision
G1 passes, so P3 (learned joint CW + aggregation control) stays in the plan. Reference for later phases: "802.11 default" = `agg` (and `aggrts` as the strong variant).
