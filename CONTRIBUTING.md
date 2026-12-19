# Contributing to Multi-AP OSCAR

Thanks for your interest. This project extends OSCAR (DDPG contention-window tuning for
802.11) to N APs, each with its own agent, in one ns-3 simulation.
By participating you agree to the [Code of Conduct](CODE_OF_CONDUCT.md).

## Ways to contribute
- Report bugs or ask questions using the [issue templates](../../issues/new/choose).
- Propose features or experiments (open an issue first for anything large).
- Improve docs, scripts or analysis.
- Accessibility problems with docs, figures or outputs: use the accessibility template (see [ACCESSIBILITY.md](ACCESSIBILITY.md)).
- Security problems: see [SECURITY.md](SECURITY.md), not a public issue.

## Setup
Pinned stack: ns-3.29, ns3-gym 1.0.0, Python 3.7, PyTorch 1.13.1, Gym 0.26.2, NumPy 1.21.6.
Do not change versions without discussion. Build and run steps are in the
[README](README.md) quickstart and `docs/reference/reproducibility-v2.1.0.md`.

## Workflow
1. Fork or branch from the integration branch (`feature/v5`). Do not target `main`, `dev` or `feature/v4` (frozen history).
2. Name branches `feature/...`, `fix/...` or `docs/...`.
3. Keep changes minimal and focused. No unrelated refactors.
4. Open a pull request using the template.

## Before opening a pull request
- `cd ns-3.29 && ./waf build --target=linear-mesh` succeeds (a stale binary is not validation).
- Run the smallest check that proves the change, for example:
  `./waf --run "scratch/linear-mesh/linear-mesh --dryRun=true --disableGym=true --apStaCounts=20,40 --simTime=2"`
- Check per-AP statistics and per-AP CW before any long training run.
- Keep per-AP isolation: no AP may see another AP's local observations.
- State when you touch upstream ns-3 or ns3-gym code.
- Update affected docs (`ROADMAP.md`, `docs/`). Regenerate `CHANGELOG.md` with `git-cliff -o CHANGELOG.md`; never hand-edit it.
- There is no unit-test framework; do not add one without discussion.

## Commits
Conventional Commits: `type(scope): summary` (under 50 characters, imperative), plus one to three lines on why.
Stage specific files. Never commit secrets, `wandb/`, `results/`, `CW_data*`, `cw.csv`, pcaps, virtualenvs or build outputs.

## Reporting results
Label claims as fact, decision, inference or unknown. Report failures as they are, with the run that shows them.
