# Contributing

## Branches
- `main` and `dev` are frozen history. Do not commit to or merge into them.
- `feature/v4` is the integration branch. Branch from it (`feature/...`, `fix/...`, `docs/...`) and open a pull request into it.
- Tags (`vX.Y.Z`) mark closed milestones and are created only with the owner's approval.

## Before you open a pull request
- Build succeeds: `cd ns-3.29 && ./waf build --target=linear-mesh` (a stale binary is not validation).
- Run the smallest check that proves the change, for example a 2 s dry run (see the README quickstart). There is no unit-test framework; do not add one.
- Check per-AP statistics and per-AP CW before any long training run.
- Keep the change minimal; no unrelated refactors. Say when you touch upstream ns-3 or ns3-gym code.
- Update the docs the change affects (`ROADMAP.md`, `docs/`, `memory-bank/`). Regenerate `CHANGELOG.md` with `git-cliff -o CHANGELOG.md` (config `cliff.toml`); never hand-edit it.

## Commits
Conventional Commits: `type(scope): summary` (under 50 characters, imperative), then one to three lines on why.
Stage specific files. Never commit secrets, `wandb/`, `results/`, `CW_data*`, `cw.csv`, pcaps, virtualenvs or build outputs.

## Reporting results
Label statements as fact, decision, inference or unknown. Report failures as they are, with the run that shows them.
Project rules for AI-assisted sessions are in `CLAUDE.md` and `AGENTS.md`.
