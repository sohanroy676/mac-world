# v5 throughput plan (approved 2026-12-08, no deadline, no lab-hour cap)

Source: project file `plans/throughput-plan-v2-draft-2026-12-08.md` plus the final round (distance topology T1, ns-3.36 Track U). Decisions: ADR-0011.

| Version | Phase | Content | Gate |
|---|---|---|---|
| v5.0.0 | P0 correctness and measurement | Fix BlockAck starvation (forced HE BlockAck per MPDU, qos-txop.cc) and metric mismatch (sink vs flowmon); `--trafficStart` warm-up; A-MSDU flags; optimized build with logging; per-AP association check; delay p50/p95; ns-3.36 differential trial (3-4 days) | G0: defaults identical to v4.2.0, optimized == debug, chain warm-up result recorded. G0b: stay on 3.29 or migrate to 3.36 |
| v5.1.0 | P1 re-baseline | Screen A-MPDU x RTS x A-MSDU x TXOP x load on S2/S4/S5a/chain, u/d/b; define 802.11 default; static oracle and BEB; confirm seeds 103-112 | G1: CW headroom >= 5 % in >= 2 cells, else P3 cut |
| v5.2.0 | P2 fairness and downlink | Chain RTS / size caps / schedules; AP-only CW, AIFS, TXOP | G2: chain middle AP at floor on 10/10 seeds; downlink share >= 0.8 of oracle |
| v5.3.0 | P3 learned joint control (if G1) | Runtime A-MPDU readback, env step check, retrain RAFA/Global, 2-D kwdirect | G3: >= +5 % over best static per cell or floors met |
| v5.4.0 | P4 integration and report | Full stack vs 802.11 default vs OSCAR config, n=10 held-out seeds | - |

Optional extensions after v5.4.0 (each with an ADR): PHY sensitivity, channel assignment K<N, CCA/TX power then OBSS-PD, C-SR scheduler. Track U (ns-3.36) and T1 (distance topology) are decided at G0b.
