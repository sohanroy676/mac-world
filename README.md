# MAC-WORLD: Multi-AP contention-window optimisation

Per-AP and shared contention-window (CW) control for multi-AP 802.11 networks, built on the
[OSCAR](https://doi.org/10.1109/ICC45041.2023.10279663) DDPG approach and evaluated in one shared
[ns-3.29](https://www.nsnam.org/) simulation through [ns3-gym](https://github.com/tkn-tub/ns3-gym).

The project extends OSCAR from 1 AP / 1 agent / 1 CW to N APs in a single simulation, each with its own
agent (actor + critic) and CW, then benchmarks learned and non-learned controllers against standard 802.11
binary exponential backoff (BEB) and against the best static CW.

> **Final report:** [`docs/reports/MAC-WORLD-Final-Report-v4.2.0.docx`](docs/reports/MAC-WORLD-Final-Report-v4.2.0.docx)
> (download the file from GitHub; Word format).
> **Status:** v5 (throughput, ADR-0011) on `feature/v5`, core plan v5.0.0-v5.4.0 done (results in `docs/results/p*-v5.*.md`); `feature/v4` is frozen at tag `v4.2.0`. `main` and `dev` are frozen history.

## Key findings
Source: final report, Part I (seeds 400-409, 17 cells) and `docs/results/maxcw-final-report-v4.1.0.md`.
- Global-CW OSCAR (one agent, one CW for all APs) improves on BEB by +15 % to +57 % in the 12 single-domain cells, within 8.5 points of the best static CW.
- Independent per-AP OSCAR, trained with a small budget, is below BEB in 16 of 16 saturated cells.
- In the hidden-chain topology no controller raises the starved middle BSS without lowering total goodput; per-AP controllers lift it at about 5 % total cost.
- Best online max-CW controller (`kwdirect`): worst-cell share 0.85 against a 0.95 target (not met); it is a central controller, so it is not like-for-like with isolated per-AP agents.
- Limits and open questions are listed in each results file; read them before quoting a number.

## Repository layout
| Path | Contents |
|---|---|
| `ns-3.29/scratch/linear-mesh/` | Project code: `cw.cc` (scenario), `OSCAR_multi_ap_train.py`, controllers, benchmark and analysis scripts, `agents/` |
| `ns-3.29/contrib/opengym/` | ns3-gym (upstream, unmodified) |
| `docs/` | Planning, design, ADRs, results, reports, reference (index: [`docs/README.md`](docs/README.md)) |
| `.github/` | GitHub Actions: job runner, wave workflows, image build, helper scripts |
| `tools/bench/` | Portable compute-benchmark scripts |
| `ROADMAP.md`, `CHANGELOG.md` | Version plan and status; generated changelog |
| `memory-bank/`, `CLAUDE.md`, `AGENTS.md` | Working notes and rules for AI-assisted sessions |
| `bake/`, `netanim-3.108/`, `pybindgen-*`, `build.py` | Upstream ns-3-allinone (unmodified) |

## Controllers (`--mode`)
| Mode | Meaning |
|---|---|
| `independent` | one DDPG agent per AP, strict per-AP isolation (default) |
| `global` | one shared CW agent |
| `beb` | standard 802.11 BEB baseline |
| `central` | optional shared critic (negative result, `docs/results/central-eval-v1.9.0.md`) |

Further controllers (RAFA, KW, UCB, CCOD, DAC, `kwdirect` and others) are described in `docs/results/`.

## Requirements (pinned, do not change without approval)
ns-3.29 (C++, GCC 11.4) · ns3-gym 1.0.0 / py 0.1.0 · Python 3.7.16 · PyTorch 1.13.1 · Gym 0.26.2 ·
NumPy 1.21.6 · protobuf 3.20.3 · pyzmq 26.2.1 · W&B 0.18.7 · Ubuntu 22.04. Setup and seed behaviour:
[`docs/reference/reproducibility-v2.1.0.md`](docs/reference/reproducibility-v2.1.0.md).

## Quickstart
```bash
git clone https://github.com/sohanroy676/mac-world.git && cd mac-world
git checkout feature/v4
cd ns-3.29 && ./waf build --target=linear-mesh        # rebuild; a stale binary is not validation
# short dry run, no gym
./waf --run "scratch/linear-mesh/linear-mesh --dryRun=true --disableGym=true --apStaCounts=20,40 --simTime=2"
cd scratch/linear-mesh
../../venv/bin/python OSCAR_multi_ap_train.py --apStaCounts 20,20 --check    # 2-AP training
../../venv/bin/python benchmark_v1_1_0.py --help                              # resumable benchmark runner
```
Run one ns-3 job at a time. W&B runs offline unless `--online` is given. The `venv` must be created locally
(see the reproducibility guide). Large experiments run on GitHub Actions; see
[`docs/reference/wave-runbook-v4.1.0.md`](docs/reference/wave-runbook-v4.1.0.md).

## Documentation map
- Start here: [`docs/README.md`](docs/README.md), [`ROADMAP.md`](ROADMAP.md)
- Spec and design: `docs/planning/project_description.md`, `docs/design/multi-ap-design-v0.2.0.md`, `docs/adr/` (ADR-0001 to 0010)
- Results by version: `docs/results/`
- Reports: `docs/reports/` (final report v4.2.0, technical report, audit)
- Branch history and restore points: `docs/reference/branch-cleanup-2026-11-30.md`

## Contributing
See [`CONTRIBUTING.md`](CONTRIBUTING.md). `main`, `dev` and `feature/v4` are frozen; work branches from `feature/v5`. Version everything as vMAJOR.MINOR.PATCH.

## Citation
See [`CITATION.cff`](CITATION.cff). Please also cite the original method: Grasso, Raftopoulos, Schembra,
"OSCAR: A Contention Window Optimization Approach Using Deep Reinforcement Learning", ICC 2023, pp. 459-465,
doi:10.1109/ICC45041.2023.10279663.

## License
No project license has been chosen yet, so all rights are reserved by the authors for project code.
Bundled upstream components keep their own licenses: ns-3 is GPL-2.0 (`ns-3.29/LICENSE`), ns3-gym under
its upstream terms (`ns-3.29/contrib/opengym/`).

## Authors
Sohan Roy Talari and M Pranay Reddy, Department of CSE, Vasavi College of Engineering.
