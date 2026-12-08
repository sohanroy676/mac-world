# Documentation index

Files are grouped by purpose. Version numbers in file names match the roadmap (`ROADMAP.md`). Figures and tables stay in `figures/<version>/`; the analysis scripts in `ns-3.29/scratch/linear-mesh/` write there by default.

| Folder | What it holds |
|---|---|
| `planning/` | Project spec and the per-version roadmap with completion criteria. Read first. |
| `design/` | Multi-AP design contract and the optional central-critic design and prototype. |
| `adr/` | Architecture decision records (ADR-0001 to ADR-0011, plus the template). |
| `results/` | One write-up per experiment version: baseline, validation, benchmarks, scaling, robustness, final results, v3.0.0. |
| `reports/` | Final deliverables: technical report, presentation notes, final audit. |
| `reference/` | Supporting material: OSCAR paper metrics, reproducibility guide, pre-v0.1.0 audits. |
| `figures/` | Generated tables (`tables.md`), CSVs and plots per benchmark version. |

## planning/
- `project_description.md`: full spec and terminology.
- `detailed_roadmap.md`: per-version completion criteria.
- `throughput-plan-v5.md`: approved v5 throughput plan (phases P0-P4, gates, versions v5.0.0-v5.4.0).
- `mac-world-v4-plan.html`: final plan for v3.5.0 to v4.5.0 (revision 10, 2026-11-07): rebuilt on M0-M2; RAFA, minimax GC claim, baselines, scenarios, milestones M3-M7.
- `reference/mentor-papers-review-2026-11-05.md`: review of three mentor-supplied papers and what revision 6 of the plan adopts.
- `reference/mentor-papers-review-2-2026-11-06.md`: second batch of 15 mentor papers, including the Gumbel-noise exploration test adopted in revision 7.

## design/
- `multi-ap-design-v0.2.0.md`: multi-AP design specification (v0.2.0).
- `central-critic-v1.7.0.md`: central-critic design (spec only).
- `central-critic-v1.8.0.md`: central-critic prototype.

## adr/
- `0001-record-architecture-decisions.md`
- `0002-multi-ap-v0-2-0-defaults.md`
- `0003-central-critic-ctde.md`: optional central critic (accepted as optional, negative result).
- `0004-relaxed-isolation.md`: relaxed per-AP isolation used by `--mode shared`.
- `0005-coarse-loss-matrix.md`, `0006-sta-on-off-traffic.md`, `0007-shared-actor-team-reward.md`: v3.5.0-v4.0.0 scenario and RAFA decisions.
- `0008-extended-cw-range-and-static-measurement-modes.md`: max-CW measurement modes (v4.1.0).
- `0009-uplink-downlink-traffic.md`: `--apDir` (v4.2.0).
- `0010-graded-and-one-way-bss-loss.md`: graded/one-way `--apHidden` (v4.2.0).
- `0011-throughput-mode.md`: v5 throughput mode (A-MPDU/TXOP flags, guarded ns-3 wifi edits, ns-3.36 trial).
- `adr-template.md`

## results/ (in version order)
- `baseline-v0.1.0.md`: single-AP baseline freeze.
- `validation-v0.9.0.md`, `core-v1.0.0.md`: two-AP validation and core milestone.
- `benchmark-v1.1.0.md`: first benchmarks (BEB, global, independent).
- `scaling-v1.2.0.md` to `scaling-v1.5.0.md`: 4, 6, 8, 10 APs. `scaling-v1.6.0.md`: scaling analysis 2 to 10 APs.
- `central-eval-v1.9.0.md`: central-critic evaluation and follow-ups.
- `robustness-v2.0.0.md`: robustness experiments.
- `final-results-v2.2.0.md`: final result set (81 runs, n=3).
- `improvement-v3.0.0.md`: attempt to beat Global-CW OSCAR (neutral result).
- (v3.1.0+ reports follow here; the plan behind them is `../research-beat-oscar.md`.)

## reports/
- `MAC-WORLD-Final-Report-v4.2.0.docx`: final report (Word); the build scripts are in `final-report-v4.1.0/` (`build.sh`).
- `technical-report-v2.3.0.md`: full write-up.
- `presentation-v2.4.0.md`: deck notes and demo script.
- `final-audit-v2.5.0.md`: 26-item final audit.

## reference/
- `oscar-baseline-metrics.md`: published OSCAR numbers and how they map to this project.
- `reproducibility-v2.1.0.md`: how to reproduce runs, dependencies.
- `pre_v0.1.0_audit/`: forensic audit of the inherited OSCAR code and the next-actions results.

## max-CW plan (2026-11-14)
- `planning/max-cw-optimization-plan-2026-11-14.md`: summary of the finalized plan (current working plan).
- `design/measurement-modes-v4.1.0.md`: Track A specification and validation runs; `adr/0008-extended-cw-range-and-static-measurement-modes.md`.
- `reference/wave-runbook-v4.1.0.md`: how a wave batch runs on the forks, and the one-time setup by people.

## Added by the 2026-11-30 cleanup
- `reference/branch-cleanup-2026-11-30.md`: which branches were removed, what was kept, restore commands.
- `reference/REVIEW2_IMPLEMENTATION_STATE.md`: static audit for Review 2 (2026-11-01; findings predate v4).
- `reference/industry_relevance_multi_ap_wifi_2026.md`, `reference/recent-work-beyond-oscar-2026-11-01.md`, `reference/cw-literature-survey-2026-10-29.html`: literature and industry research.
- `reports/mentor-explainer.html`: plain-language project explainer (written before v4.1.0).
- `reference/bench-*-2026-11-10.md`: compute benchmarks (HF, Azure, Actions decision); scripts in `../tools/bench/`.
- Results for v4.0.0-v4.2.0 (`results/m*-v4.0.0.md`, `wave*-v4.1.0.md`, `uplink-downlink-*-v4.2.0.md`, `graded-interference-*-v4.2.0.md`) are listed in `../ROADMAP.md`.
