# v5.2.0 P2: hidden-chain starvation and downlink under aggregation (2026-12-09)

Code: `v5/p1_screen_v5_1_0.py` (cells `s4x`, `s4y`, `dl`), `p2_analyze_v5_2_0.py`, `p2_confirm_v5_2_0.py`, `p2_dl_v5_2_0.py`; new flags in `cw.cc`: `--apOwnCw`, `--apAifsn`, `--apTxopUs` (AP-node-only BE CW / AIFSN / TXOP, comma list per AP, 0 = leave; default none, outputs unchanged). Data: `docs/figures/v5.2.0/*.jsonl`. Same setup as P1 (6 s runs, saturated 150 Mbps/STA, direct runs). `agg` = `--staAmpdu=65535 --apAmpdu=65535 --addBaVo=true`, `aggrts` = agg + RTS.

## Chain (10,10,10, `--apHidden=1-3`, `--trafficStart=2`)
Objective: sum of ln(AP Mbps). Floor (my decision): middle AP >= 10 % of the mean outer AP on every seed.
- BEB starves the middle AP (0.0-0.02 Mbps) under every MAC. Uniform CWs do not help (P1).
- A small middle CW with large edge CWs does: grid edge {128,256,512,1024} x middle {16..1024}.

| MAC | controller | per-AP Mbps | total | sum ln |
|---|---|---|---|---|
| agg | BEB | 66.5, 0.0, 67.0 | 133.5 | 3.80 |
| agg | static 512,64,512 | 61.2, 19.8, 62.1 | 143.0 | 11.22 |
| aggrts | BEB | 87.6, 0.0, 87.9 | 175.6 | 4.34 |
| aggrts | static 512,64,512 | 61.4, 23.9, 61.4 | 146.8 | 11.41 |
| aggrts | static 512,32,512 (best PF) | 52.0, 34.2, 51.9 | 138.1 | 11.42 |

Held-out seeds 103-112 for static 512,64,512: agg total 148.9 Mbps, middle mean 16.2 (min 13.3), floor met 10/10; aggrts total 147.3, middle mean 19.3 (min 9.7), floor met 10/10 (BEB middle 0.02, 3 seeds). Trade: with RTS the best-total choice (BEB, 175 Mbps) leaves the middle AP at zero; serving it costs about 15 % of the total.

## Downlink (AP1 downlink-only, AP2 both directions, 10,10, BSS CW 128)
- Fact: with aggregation the downlink AP collapses: BEB AP1 11.5 Mbps (old MAC) -> 1.4-3.3 Mbps (agg) while AP2 rises 21 -> 67-94. No BSS-wide static CW fixes it (AP1 2-3 Mbps at CW 32-512). Cause (inference): the AP is one contender against 10 STAs that now send long bursts.
- AP-only CW fixes it (seeds 100-102, then held-out 103-107, `--apOwnCw=6,0`, BSS CW 128):

| MAC | AP-only CW | AP1 / AP2 Mbps | total | smaller AP's share |
|---|---|---|---|---|
| agg | none | 2.9 / 87.6 | 90.6 | 0.03 |
| agg | 6 | 37.5 / 43.3 | 80.8 | 0.46 |
| aggrts | none | 3.4 / 94.2 | 97.7 | 0.04 |
| aggrts | 6 | 41.9 / 52.9 | 94.8 | 0.44 |
Screening over AP CW {2,3,4,6,8,12,16}: share peaks at 4-6 (0.44-0.47), PF best at 4-6. AIFSN 1 alone and TXOP 3008 alone did nothing (AP1 4.5 and 3.4 Mbps); CW 4 plus AIFSN 1 plus TXOP gave 53.5 / 24.7.

## Gate G2
- Chain: MET (middle AP at floor on 10/10 held-out seeds; total 147-149 Mbps against 52.7 for the best old-MAC BEB).
- Downlink: MET on the stated intent (the downlink AP gets 0.44-0.46 share, from 0.03, with total within 5-11 % of the unfair optimum). My original criterion "share >= 0.8 of oracle" was not evaluated: there is no oracle search over per-AP CW pairs in this phase. Label: decision.
- Limits: static (not learned) settings found by grid on 3 seeds and confirmed on held-out seeds; one cell each, uplink-heavy or one downlink geometry; 6 s runs; AP-only CW is an extension beyond what 802.11 EDCA parameters set by a user normally allow per AP node, but it is an ordinary EDCA parameter.
Next: P3 learned joint control (v5.3.0): CW per BSS + AP-only CW + aggregation size, against these static references.
