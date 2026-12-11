# v5 tags and one-page summary (2026-12-11)

Tag commands (run locally; cloud sessions cannot push tags):
```
git fetch origin
git tag v5.0.0 a69120af && git tag v5.1.0 730ea94c && git tag v5.2.0 2094bce6 && git tag v5.3.0 91d69fee && git tag v5.4.0 51e3efd8
git push origin v5.0.0 v5.1.0 v5.2.0 v5.3.0 v5.4.0
```
All commits are on `feature/v5`. CHANGELOG.md was not regenerated: git-cliff is not installed in the cloud session; run `~/.venvs/changelog/bin/git-cliff -o CHANGELOG.md` locally after tagging.

## v5 in one page
- Problem: v4.2.0 ran with A-MPDU off on STAs and AP; turning it on exposed an ns-3.29 bug (ADDBA responses expire in a saturated AP queue) that starves STAs.
- Fixes (all default-off flags): `--addBaVo`, `--staAmpdu/--apAmpdu`, `--beTxopUs`, AP-only `--apOwnCw/--apAifsn/--apTxopUs`; trainer `--ns3Extra`.
- Results (docs/results/p0..p4-*-v5.*.md): aggregation + RTS is the dominant gain (2-AP 25 to 82 Mbps); on top, role-aware static CW gives +19.6 % (2-AP), serves the hidden-chain middle AP (0 to 16.9 Mbps, total -15 %), and restores the downlink AP (3.9 to 42.2 Mbps at equal total).
- Negative result: independent, global, kwdirect and shared RAFA do not find these settings (G3).
- Limits: 6 s runs, 2 to 3 APs, static settings from grid search.
