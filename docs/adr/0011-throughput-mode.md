# ADR-0011: Throughput mode (A-MPDU, TXOP, ns-3 wifi edits) for v5

## Status
Accepted by the owner (xyz) on 2026-12-08. Every new behaviour is opt-in; defaults and all v4.2.0 command lines stay byte-identical.

## Context
Fact: `cw.cc` forces the STA `BE_MaxAmpduSize` to 0, so uplink never aggregates (inherited from the original OSCAR code; AP default is 65535). Quick 3 s dry runs (2 APs x 10 STAs, saturated): uplink 33.5 -> 80.4 Mbps with STA A-MPDU on; TXOP 3008 us alone +61 %; downlink AP A-MPDU off 39.4 vs on 109.1. So the old setting, not the CW, was the dominant throughput limit. Unknown: how much CW control adds on a correctly configured MAC. Known problems to fix first: BlockAck starvation (one BSS got 0 packets with A-MPDU), chain middle BSS not associating, sink vs flowmon counts disagreeing.
Plan: `docs/planning/throughput-plan-v5.md` (artifact KDDzcZq5GXBHfPxJd448Jj).

## Decision
- Work on `feature/v5` (from `feature/v4` plus the flag commit f9ee21a). `feature/v4` stays untouched.
- Objective: maximise aggregate goodput with per-AP floors under standard-compliant MAC settings; report gains against "802.11 default" (A-MPDU on, BEB), never against the OSCAR no-aggregation config (kept only as the OSCAR-comparability cell family).
- New opt-in flags: `--staAmpdu --apAmpdu --beTxopUs` (exist), later `--staAmsdu --apAmsdu --trafficStart` and AP-only CW/AIFS/TXOP flags.
- Edits to ns-3 `src/wifi` are allowed when guarded (off by default, upstream change named in the commit and docs). First candidate: BlockAck fix (P0). OBSS-PD only after a gate, with its own ADR.
- Track U: trial of ns-3.36 (last version ns3-gym 1.0.2 supports). Gate G0b decides stay on 3.29 or migrate. Stack versions in CLAUDE.md change only if G0b says migrate and the owner agrees.
- Versioning: vMAJOR.MINOR.PATCH for roadmap, commits, pushes, tags. v5.0.0 = P0, v5.1.0 = P1, v5.2.0 = P2, v5.3.0 = P3, v5.4.0 = P4.

## Alternatives considered
- Stay with OSCAR config and tune CW only: rejected, the headline would compare against a crippled MAC.
- Jump to PHY/OFDMA/MLO: needs ns-3 3.38+ and a new RL bridge; future work.

## Consequences
- Old results stay valid for the old config; new cells need new oracle and BEB references.
- Learner observations change meaning (loss per A-MPDU), so learners must be retrained in P3.
- Gates are pre-registered per phase (intersection-union tests as in v4).

## Update 2026-12-09 (v5.2.0)
- Added AP-node-only EDCA flags `--apOwnCw`, `--apAifsn`, `--apTxopUs` (default none, outputs unchanged). Needed because aggregation turns the downlink AP into a starved single contender and a BSS-wide CW cannot fix it.
