# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Documentation

- **cleanup**: Refresh stale docs, rescue unmerged files

## [archive/claude/project-thread-n2u3lh] - 2026-11-29

### Added

- **cw**: Graded and one-way BSS loss in --apHidden
- **jobs**: Graded-interference wave 1 job list
- **jobs**: Graded-interference wave 2 job list
- **jobs**: Graded-interference wave 3 oracle grid
- **jobs**: Graded-interference wave 4 and wave 3 result

### Documentation

- **results**: Graded interference wave 1
- **results**: Graded interference wave 2
- **results**: Learner CWs and merge note
- **results**: Graded interference waves 3 and 4, ADR-0010 outcome
- **report**: Add downlink, mixed and graded interference results
- **report**: Label report v4.2.0

### Other

- Feature/v4 into graded interference; ADR to 0010
- **graded**: Wave 4 analysis script
- **graded**: Retry one wave-4a job (wandb log reader flake)

## [archive/claude/project-thread-qtjqjo] - 2026-11-28

### Added

- **sim**: Add per-AP uplink/downlink traffic flag
- **apdir**: Kwdirect guard options, wide-range and downlink-obs RAFA, U4 batches

### Changed

- **ci**: Add apDir pilot job list

### Documentation

- **apdir**: Wave U1 results and DAC rerun batch
- **apdir**: Wave U1 and U1c results
- **apdir**: Wave U2 results
- **results**: Add U3 rerun note and C1 confirmation wave
- **results**: U4 downlink kwdirect variants and learned RAFA
- **adr**: Record uplink/downlink outcome and decision

### Fixed

- **apdir**: Rafa state check uses the AP index

### Other

- **apdir**: Add wave U1 batch and pilot results
- **apdir**: Add grid extension and DAC batch
- **apdir**: Add wave U2 batch and pilot
- **apdir**: Split wave U2 into two batch files
- **apdir**: Add wave U3 kwdirect retune for downlink
- **apdir**: Add single-job rerun for a wandb crash
- **apdir**: Add U3 results and confirmation wave C1
- **apdir**: Add confirmation analysis script
- **apdir**: U4 pilot analysis and shrink-free kwdirect batch

## [archive/claude/project-thread-enj71t] - 2026-11-26

### Documentation

- **report**: Part I answers, tables and figures from the report waves (draft)
- **report**: Final data from rs2c, scorecard and build info
- **report**: Build script, final docx and status updates
- **report**: Static table of contents with page numbers, review fixes

### Other

- **report**: Collect rs2c

## [wave-rs2c-s0] - 2026-11-26

### Documentation

- **report**: Result loaders and scenario table scripts
- **report**: Scenario 8 and extension status sections

### Other

- **wave**: Collect stage 2 part B (cancelled run)
- **report**: Rerun the 17 stage 2 part B jobs lost to the cancelled run

## [wave-rs2b-s0] - 2026-11-25

### Other

- **wave**: Collect stage 2 part A (run ended with failure)
- **report**: Launch stage 2 part B (evaluation seeds 400-409)

## [wave-rs2a-s0] - 2026-11-25

### Added

- **ci**: Per-run retry means and 1 s series in wave summaries

### Changed

- **report**: Ignore build scratch output

### Documentation

- **report**: Add Part II sections and build tooling

### Other

- **wave**: Collect stage 1 wave rs1
- **report**: Launch stage 2 part A (evaluation seeds 400-409)

## [wave-rs1-s0] - 2026-11-24

### Other

- **wave**: Collect validation wave rv
- **report**: Launch stage 1 (BEB floors, static grid, learner training)

## [wave-rv-s0] - 2026-11-24

### Documentation

- **roadmap**: Add final report and post-report TODO

### Other

- **report**: Add report cells, batch generator and validation wave

## [archive/claude/project-thread-o7nshg] - 2026-11-24

### Documentation

- **results**: Wave 4a confirmation, 760 runs
- Max-CW final report and roadmap status

### Other

- **wave**: Collect Wave 4a4

## [wave-w4a4-s0] - 2026-11-23

### Other

- **wave**: Collect Wave 4a3 (cancelled run, 5/6 packs)
- **wave**: Launch Wave 4a4 (7 runs lost to the third cancelled run)

## [wave-w4a3-s0] - 2026-11-23

### Other

- **wave**: Collect Wave 4a2 (cancelled run, 28/34 packs)
- **wave**: Launch Wave 4a3 (37 runs lost to the second cancelled run)

## [wave-w4a2-s0] - 2026-11-23

### Added

- **analysis**: Confirmation table for Wave 4a

### Other

- **wave**: Collect Wave 4a
- **wave**: Launch Wave 4a2 (210 runs lost to the cancelled run)

## [wave-w4a-s0] - 2026-11-22

### Other

- **wave**: Launch Wave 4a confirmation (760 runs, 300 s)

## [wave-w4s3-s0] - 2026-11-22

### Fixed

- **train**: --check understands --cwGateC held, rounded CW

### Other

- **wave**: Gate C smoke 3 on the check-fixed image

## [wave-w4s2-s0] - 2026-11-22

### Other

- **image**: Rebuild with the Gate C probe script
- **wave**: Gate C smoke on the rebuilt image (Wave 4s2)

## [wave-w4s-s0] - 2026-11-22

### Added

- **cw**: Gate C mode, 100 ms updates rounded to 2^k-1

### Documentation

- **results**: Wave 3a tournament on seeds 300-309

### Other

- **wave**: Collect Wave 3a
- **wave**: Gate C smoke (Wave 4s)

## [wave-w3a-s0] - 2026-11-22

### Documentation

- **results**: Class B stage 2 on tournament seeds
- **results**: Wave 2l complete (66 of 66)

### Other

- **wave**: Collect Wave 2l2
- **wave**: Launch Wave 3a tournament baselines (430 runs)

## [wave-w2l2-s0] - 2026-11-21

### Other

- **wave**: Collect Wave 2l
- **wave**: Launch Wave 2l2 (5 jobs lost to pack timeout)

## [wave-w2l-s0] - 2026-11-21

### Added

- **ci**: Fetch trained actors in jobs; Wave 2l stage 2 batch

### Documentation

- **results**: Class B stage 1 ranking

### Other

- **wave**: Collect Wave 2k2 from run artifacts
- **wave**: Launch Wave 2l (class B stage 2, 66 jobs)

## [wave-w2k2-s0] - 2026-11-21

### Documentation

- **results**: Wave 2j learner pilot timings

### Other

- **wave**: Collect Wave 2j2
- **wave**: Launch Wave 2k class B stage 1
- **wave**: Raise pack timeout to 330 min
- **wave**: Collect Wave 2k
- **wave**: Collect from run artifacts when release publish fails
- **wave**: Keep trained actors on branch wave-actors
- **wave**: Launch Wave 2k2 (26 learner jobs lost to the 120 min limit)

## [wave-w2j2-s0] - 2026-11-20

### Added

- **analysis**: Max-CW share and paired test script

### Fixed

- **wave**: RAFA eval must not carry --floorLambda

### Other

- **wave**: Collect Wave 2j (partial)
- **wave**: Collect Wave 2j
- **wave**: Launch Wave 2j2 (RAFA rerun)

## [wave-w2j-s0] - 2026-11-20

### Documentation

- **results**: Wave 2i S7 delay results

### Other

- **wave**: Collect Wave 2i2
- **wave**: Launch Wave 2j learner pilot

## [wave-w2i2-s0] - 2026-11-20

### Other

- **wave**: Collect Wave 2i
- **wave**: Launch Wave 2i2 (S7 BEB/static delay baselines)

## [wave-w2i-s0] - 2026-11-20

### Added

- **ctrl**: Delay objective for kwdirect; delay in run summaries; Wave 2i batch

### Documentation

- **results**: Wave 2h seed 206 rerun passed
- **design**: S7 delay objective and class B learner plan

### Other

- **wave**: Collect Wave 2h2
- **wave**: Launch Wave 2i (S7 delay)

## [wave-w2h2-s0] - 2026-11-20

### Documentation

- **results**: Wave 2h S4 alpha 0 recheck

### Fixed

- **ci**: Print the trainer log tail of a failed job

### Other

- **wave**: Collect Wave 2h
- **wave**: Launch Wave 2h2 (rerun of failed seed 206)

## [wave-w2h-s0] - 2026-11-20

### Documentation

- **results**: Wave 2g rivals and detector retune

### Other

- **wave**: Collect Wave 2g
- **wave**: Launch Wave 2h (S4 alpha 0 recheck, seeds 200-209)

## [wave-w2g-s0] - 2026-11-20

### Added

- **m2b**: Merge BLADE; detector thresholds; Wave 2g batch

### Documentation

- **results**: Wave 2f S8 change detector

### Other

- **wave**: Collect Wave 2f
- **wave**: Launch Wave 2g (rivals sanity, detector retune)

## [wave-w2f-s0] - 2026-11-20

### Added

- **ctrl**: Change detector for kwdirect; S8 cell and Wave 2f batch

### Documentation

- **results**: Wave 2e

### Other

- **wave**: Collect Wave 2e
- **wave**: Launch Wave 2f (S8 change detector)

## [wave-w2e-s0] - 2026-11-20

### Documentation

- **results**: Wave 2d; ci(wave): launch Wave 2e

### Other

- **wave**: Collect Wave 2d results

## [wave-w2d-s0] - 2026-11-19

### Added

- **ctrl**: Alpha-aware L3 weights, Wave 2d batch, image rebuild

### Documentation

- **results**: Wave 2c finer grid and alpha 0/4

### Other

- **wave**: Collect Wave 2c results
- **wave**: Launch Wave 2d on own account

## [wave-w2c-s0] - 2026-11-19

### Documentation

- **results**: Wave 2b floor-guarded controllers

### Other

- **wave**: Collect Wave 2b results
- **wave**: Launch Wave 2c (finer grid, alpha 0 and 4)

## [wave-w2b-s0] - 2026-11-19

### Added

- **ctrl**: Floor guard, Q-CSMA, KW+ direct, change detector
- **wave**: Wave 2b batch (refs and floor-guarded controllers) and image rebuild

### Documentation

- **results**: Wave 2 first tuning grid

### Fixed

- **wave**: Drop --cwHold from the tuning batch

### Other

- **wave**: Collect Wave 2 tuning results
- **wave**: Launch Wave 2b on own account

## [wave-w2t-s0] - 2026-11-18

### Added

- **ctrl**: Layered cascade and coord controllers
- **wave**: Wave 2 tuning batch and image rebuild

### Documentation

- **results**: Add Wave 1 ceilings and Gate S

### Other

- **waves**: Collect validation part 2
- **wave**: Launch Wave 2 tuning batch on own account

## [wave-w1v-s1] - 2026-11-17

### Other

- **waves**: Start validation part 2, collect part 1

## [wave-w1v-s0] - 2026-11-17

### Other

- **waves**: Collect Wave 1 round 2 part 2
- **waves**: Start Wave 1 validation on fresh seeds

## [wave-w1-s1] - 2026-11-17

### Other

- **waves**: Start Wave 1 round 2 part 2, collect part 1

## [wave-w1-s0] - 2026-11-17

### Added

- **cw**: Add static measurement modes
- **analysis**: Add bounds, frame times, CW search
- **ci**: Add run image and wave fan-out
- **hf**: Add wave worker for Spaces
- **waves**: Add Wave 0 rehearsal batch

### Documentation

- **planning**: Add max CW optimization plan pointer
- **plan**: Record finalized max-CW plan, Track A
- **m4**: Draft analysis spec for per-scenario RAFA
- **m4**: Mark analysis spec approved (D1, D2)
- **image**: Record first run image digest
- **hf**: Fix token wording in Space files
- **waves**: Record Wave 0, add Wave 1 round 0

### Fixed

- **image**: Install ns3gym after waf configure
- **waves**: Report dispatch failures

### Other

- **image**: Trigger first run image build
- **image**: Rebuild run image for Wave 0
- **waves**: Dispatch Wave 0 rehearsal
- **waves**: Collect results on Actions
- **waves**: Collect Wave 0 again
- **waves**: Dispatch Wave 1 round 0
- **waves**: Collect Wave 1 round 0
- **waves**: Collect Wave 1 round 0 again
- **waves**: Collect Wave 1 round 0 (3rd)
- **waves**: Collect Wave 1 round 0 (4th)
- **waves**: Collect Wave 1 round 0 (5th)
- **waves**: Dispatch Wave 1 round 1
- **waves**: Collect Wave 1 round 1
- **waves**: Collect Wave 1 round 1 (2nd)
- **waves**: Collect Wave 1 round 1 (3rd)
- **waves**: Dispatch Wave 1 round 2
- **waves**: Collect Wave 1 round 2
- **waves**: Dispatch Wave 1 round 2 again
- **waves**: Run Wave 1 on this repository only
- **waves**: Add round 2 packs for this repository

## [archive/feature/v3.8.0-m2b] - 2026-11-13

### Added

- **m2b**: BLADE stable-state controller (blade mode, cw.cc --bladeCounts)

### Documentation

- **m2b**: BLADE spec and tuning batch
- **m2b**: Fix BLADE tuning estimate

## [archive/bench/two-spaces] - 2026-11-13

### Added

- **m2b**: Add contextual UCB and DAC controllers
- **m2b**: Add drlCW with per-step delay trace
- **m2b**: DrlCW references, batch 1 and chain smoke
- **m2b**: Batch 1 results, drlCW refs and HF batch 2
- **m2b**: Final-run batch and rerun tuning
- **m2b**: BEB, IdleSense and oracle-static refs on seeds 103-109
- **m2b**: DrlCW claim-seed eval batch
- **hf**: Shard option and per-job timing for two-Space test
- **ci**: Split_batch for forks, fetch_bundles repo arg, record two-Space result
- **hf**: Record CPU model in status.json

### Data

- **m2b**: Final runs of dac, ucbctx, model-static on S2/S4/S5a
- **m2b**: DrlCW stage-1 evals, GC tables and results doc
- **m2b**: Refs on seeds 103-109 and scored finals
- **m2b**: DrlCW claim-seed evals and scoring

### Documentation

- **m2b**: Specs, decisions and job plan
- **m2b**: Record cross-platform sha match for dac and ucbctx
- **memory**: Record M2b run

### Fixed

- **m2b**: Back off to context-free UCB1 in sparse contexts
- **m2b**: Clip drlCW per to [0,1], check against clipped obs
- **m2b**: Obs check follows cw.cc's [-100,100] zeroing; eval-only batch

### Other

- M2b (rivals, drlCW, finals) into feature/v4
- M2b refs, scored finals, drlCW claim batch into feature/v4
- M2b drlCW claim-seed results into feature/v4

## [archive/claude/project-thread-oing86] - 2026-11-11

### Documentation

- **m2c**: Score retrained learned rivals

### Other

- **m2c**: Rerun s5a-ccod-t1 via packs workflow
- **packs**: Set container DNS servers
- **packs**: Fall back to uv CPython 3.7 when deadsnakes is down
- **packs**: Use micromamba as the Python 3.7 fallback
- **packs**: Force pip upgrade after the micromamba fallback

## [archive/bench/lanes] - 2026-11-11

### Added

- **ci**: Run several jobs per runner (lanes) and a job runner for the HF Space
- **hf**: Job runner app for Hugging Face Space and lanes docs

### Changed

- **ci**: Rename test batch so a push cannot start a run

### Documentation

- **ci**: Record lanes test results
- **hf**: Record HF job-runner test

### Fixed

- **hf**: Serialise result pushes (GitHub 409 on concurrent commits)

### Tests

- **hf**: Add HF job-runner test batch

## [archive/docs/v4.0.0-handoff] - 2026-11-10

### Documentation

- **handoff**: V4.0.0 handoff prompt and state
- **changelog**: Regenerate with git-cliff

## [archive/feature/v4.0.0-m2c] - 2026-11-10

### Other

- **m2c**: Pre-register and launch learned rivals

## [archive/docs/m3-step3-results] - 2026-11-10

### Documentation

- **m3**: Record step 3 results, G3 fails
- **changelog**: Regenerate with git-cliff

## [archive/fix/v4.0.0-pool-reward-check] - 2026-11-10

### Added

- **trainer**: Add RAFA inputs, station-weighted PF reward, noise dist
- **ci**: Sequence jobs and step 1 batch; pre-register step 1
- **trainer**: Add alpha input with relabelling and floor penalty
- **trainer**: Round-robin pool with per-scenario floors

### Documentation

- **results**: Record Actions vs lab comparability
- **memory-bank**: Record Actions comparability check
- **m3**: Record step 0 checks, input scales, pool refs
- **m3**: Record step 1 results and the G1 decision
- **m3**: Record step 2 lambda batch, pick lambda 1
- **m3**: Record step 2b (12 episodes, alpha-0 evals)

### Fixed

- **ci**: Pick the new run dir by set difference
- **trainer**: Rafa state check uses the input size
- **trainer**: End-of-run checks follow per-episode AP count
- **train**: Align pool reward check by step

### Other

- **actions**: Merge Actions groundwork into v4
- **actions**: Add job-list runner with reference cmp
- **actions**: Ship run dirs in job logs, add step 0 batch
- **actions**: Pin torch/MKL kernels, add determinism batch
- **actions**: Add float probe job to find the CPU-vendor difference
- Rerun micro check
- Launch M3 step 1 batch (30 jobs)
- Pre-register and launch M3 step 2 lambda batch
- Launch step 2b (12 episodes at lambda 1, alpha-0 evals)
- Pre-register and launch M3 step 3 (pooled RAFA, gate G3)

## [archive/claude/project-thread-p80xpo] - 2026-11-07

### Documentation

- **plan**: Add revision 6 from mentor papers
- **changelog**: Regenerate with git-cliff
- **plan**: Add revision 7 Gumbel noise ablation
- **changelog**: Regenerate with git-cliff
- **plan**: Add revision 8 critical check fixes
- **changelog**: Regenerate with git-cliff
- **plan**: Add revision 9 second critical pass
- **changelog**: Regenerate with git-cliff
- **plan**: Rebuild plan as revision 10 on feature/v4
- **changelog**: Regenerate with git-cliff

## [3.7.0] - 2026-11-05

### Documentation

- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.7.0-handoff] - 2026-11-05

### Data

- **m1**: 30 s GC evaluation runs (a5)
- **m2**: KW, UCB, RTS and CCOD runs
- **m1,m2**: S7-S4b, S8p3 and tuning runs

### Documentation

- **changelog**: Regenerate with git-cliff
- **m2**: Batch logs, manifests and actors
- **handoff**: V3.7.0 handoff, prompt for M3

## [archive/docs/v3.7.0-m2] - 2026-11-04

### Documentation

- **m2**: Baselines result, roadmap and memory bank

## [archive/feature/v3.7.0-ccod] - 2026-11-04

### Added

- **m2**: Ccod trainer mode (Global form)

## [archive/feature/v3.7.0-controllers] - 2026-11-04

### Added

- **m2**: KW and UCB per-AP controllers
- **m2**: BEB+RTS/CTS job list (a6)
- **m2**: Kw and ucb trainer modes, tuning jobs
- **m2**: Tuning analysis, KW and UCB eval jobs

### Documentation

- **m2**: GC tables with KW, UCB and RTS at 30 s

## [archive/docs/v3.6.1-gc30] - 2026-11-03

### Documentation

- **m1**: GC tables at 30 s, seeds 100-109

## [archive/feature/actions-compute] - 2026-11-03

### Documentation

- **actions**: Record GitHub Actions smoke test results
- **actions**: Record full-cell timing results
- **actions**: Correct beb job total time

### Other

- **actions**: Add smoke-test workflow for hosted runners
- **actions**: Fail steps on pipe errors, prefer deadsnakes
- **actions**: Install python shim and trim artifact
- **actions**: Build through waf --run on a clean tree
- **actions**: Add matplotlib to Python 3.7 pins
- **actions**: Add full-cell timing workflow

## [archive/feature/v3.6.1-m1-leftovers] - 2026-11-02

### Added

- **m1**: S7-S4b, S8p3 edge grid, a5 jobs

## [archive/docs/v3.6.0-handoff] - 2026-11-02

### Documentation

- **handoff**: Commit v3.6.0 runs, rewrite prompt
- **changelog**: Regenerate with git-cliff

## [archive/feature/v3.6.0-gc-table] - 2026-11-02

### Documentation

- **m1**: Complete GC tables for S2, S4, S5a
- **changelog**: Regenerate with git-cliff

## [archive/feature/v3.6.0-idle-trace] - 2026-11-02

### Added

- **trace**: Idle column and gym-safe DELAY with extraTraces
- **m1**: Job generator and selection-seed analysis
- **m1**: GC-table job generator (a3)

### Documentation

- **m1**: Grids, gates, partial GC table
- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.6.0-plan-rev6] - 2026-11-01

### Documentation

- **plan**: Revision 6, 5 % fair-floor slack

## [3.5.0] - 2026-11-01

### Documentation

- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.5.0-handoff] - 2026-11-01

### Documentation

- **changelog**: Regenerate with git-cliff
- **handoff**: Commit v3.5.0 runs, rewrite prompt

## [archive/docs/m0-pool-refs] - 2026-11-01

### Documentation

- **m0**: Add pool BEB reference table

## [archive/feature/v3.5.0-loadtest] - 2026-11-01

### Documentation

- **m0**: Record v3.5.0 results, add tagPrefix

## [archive/fix/lane-leftover-check] - 2026-11-01

### Fixed

- **trainer**: Per-run leftover check, floor slack

## [archive/feature/v3.5.0-adrs-analysis] - 2026-11-01

### Added

- **analysis**: Add GC tables, ADR-0006/0007, pool

## [archive/feature/v3.5.0-onoff-pool] - 2026-11-01

### Added

- **sim**: Add staSchedule, scenarioPool, delay stats

## [archive/feature/v3.5.0-cw-flags] - 2026-11-01

### Added

- **cw**: Add useRts, rewardNorm, extraTraces flags

## [archive/feature/v3.5.0-lanes-port] - 2026-11-01

### Documentation

- **planning**: Add final v4 plan (revision 4)
- **planning**: Add v4 plan to beat all baselines
- **changelog**: Regenerate with git-cliff
- **planning**: Revise v4 plan and take decisions
- **changelog**: Regenerate with git-cliff
- **planning**: Apply second review to v4 plan
- **changelog**: Regenerate with git-cliff
- **changelog**: Regenerate with git-cliff
- **planning**: Apply final check to v4 plan
- **changelog**: Regenerate with git-cliff
- **changelog**: Regenerate with git-cliff
- **changelog**: Regenerate with git-cliff
- **claude**: Point roadmap status to the v4 plan
- **changelog**: Regenerate with git-cliff

### Fixed

- **lanes**: Unseeded free ports, unique run dirs

## [archive/docs/v3.3.1-handoff] - 2026-11-01

### Documentation

- **handoff**: Update session prompt and memory bank for v3.3.1

## [3.3.1] - 2026-11-01

### Documentation

- **changelog**: Regenerate with git-cliff

## [archive/docs/claude-md-roadmap] - 2026-11-01

### Documentation

- **claude**: Update roadmap status to v3.3.1

## [archive/docs/v3.3.1-run-dirs] - 2026-11-01

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.3.1**: Add run dirs for corrected IdleSense arms

## [archive/docs/v3.3.1-20-40] - 2026-11-01

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.3.1**: Add IdleSense results on 20,40

## [archive/docs/v3.3.1-results] - 2026-10-31

### Documentation

- **v3.3.1**: Add corrected IdleSense results

## [archive/fix/idlesense-paper-rule] - 2026-10-31

### Fixed

- **sensing**: Use the published Idle Sense AIMD rule

## [archive/docs/idlesense-correction] - 2026-10-31

### Documentation

- **v3.3.0**: Flag IdleSense rule as a variant

## [archive/docs/v3.3.0-run-dirs] - 2026-10-31

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.3.0**: Add run dirs for seed 2, sensing and calibration

## [archive/docs/v3.3.0-report] - 2026-10-31

### Documentation

- **report**: Add v3.3.0 sensing section

## [archive/feature/v3.3.0-sensing] - 2026-10-31

### Added

- **sensing**: Add per-AP idle-slot sensing and IdleSense

### Documentation

- **v3.3.0**: Add sensing and IdleSense results

## [archive/docs/v3.4.2-seed2-results] - 2026-10-31

### Documentation

- **results**: Add TD3 and cwMinOnly policy seed 2

## [archive/docs/v3.4.0-report-conclusion] - 2026-10-31

### Documentation

- **report**: Add v3.4.0 hidden-chain results

## [3.4.1] - 2026-10-31

### Documentation

- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.4.1-handoff] - 2026-10-31

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.1**: Add run dirs for algo, seed 1 and load arms
- **handoff**: Update session prompt and memory bank for v3.4.1

## [archive/docs/v3.4.0-seed1-algo] - 2026-10-31

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.0**: Add TD3/cwMinOnly second policy seed

## [archive/docs/v3.4.0-apload-unsaturated] - 2026-10-31

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.0**: Add unsaturated uneven-load result

## [archive/docs/v3.4.0-backlog-runs] - 2026-10-30

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.0**: Add TD3, cwMinOnly and apLoads results

## [archive/docs/v3.4.0-run-dirs-t2] - 2026-10-30

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.0**: Add trainSeed 2 run dirs (G, H)

## [archive/docs/v3.4.0-policy-seed-t2] - 2026-10-30

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.0**: Add trainSeed 2 policy-seed results

## [archive/docs/v3.4.0-policy-seed-runs] - 2026-10-29

### Documentation

- **changelog**: Regenerate with git-cliff
- **v3.4.0**: Add trainSeed 1 run dirs

## [archive/docs/v3.4.0-policy-seed] - 2026-10-29

### Documentation

- **v3.4.0**: Add trainSeed 1 policy-seed variance

## [archive/docs/v3.4.0-oracle-handoff] - 2026-10-29

### Documentation

- **v3.4.0**: Add oracle run dirs and handoff prompt
- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.4.0-oracle-eval] - 2026-10-29

### Documentation

- **v3.4.0**: Add paired static oracle at eval seeds
- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.4.0-tag-status] - 2026-10-29

### Documentation

- **v3.4.0**: Mark milestone tagged

## [archive/docs/v3.4.0-handoff] - 2026-10-29

### Documentation

- **handoff**: Rewrite session prompt for v3.4.0 follow-ups
- **v3.4.0**: Add run dirs, logs, manifests and actors
- **changelog**: Regenerate with git-cliff

## [archive/docs/v3.4.0-batch] - 2026-10-29

### Documentation

- **v3.4.0**: Add n=8 frozen-eval batch results

## [archive/docs/v3.4.0-results] - 2026-10-28

### Documentation

- **v3.4.0**: Add chain3 static gate result

## [archive/feature/v3.4.0-per-ap-scenario] - 2026-10-28

### Added

- **cw**: Opt-in hidden BSS pairs and per-AP loads
- **trainer**: Scenario flags and proportional-fair reward
- **bench**: Chain3 grid, PF/min-AP and Wilcoxon tables
- **bench**: Runner --variant, custom static grid, ADR-0005

## [archive/feature/v3.2.0-fair-protocol] - 2026-10-28

### Added

- **cw**: Add --cwMinOnly for agent actions
- **agents**: Add TD3 learner
- **trainer**: Add fair-protocol flags
- **runner**: Add v3.2.0 fair-protocol runner

### Documentation

- **results**: Add 6x10 refs and 20,40 fair-protocol pilot runs
- **v3.2.0**: Add fair-protocol report and handoff

### Fixed

- **runner**: Keep learner flags away from BEB jobs

## [archive/docs/v3.1.0-6x10-refs] - 2026-10-28

### Documentation

- **ceiling**: Add paired 6x10 BEB/Global refs

## [archive/docs/v3.1.0-handoff] - 2026-10-28

### Documentation

- **handoff**: Commit v3.1.0 runs and next-session prompt

## [archive/feature/v3.1.0-ceiling-results] - 2026-10-28

### Documentation

- **ceiling**: Add v3.1.0 static CW sweep results

## [archive/feature/v3.1.0-ceiling] - 2026-10-27

### Added

- **sweep**: Add static CW mode and ceiling sweep pilot

## [archive/docs/workflow-dev-branch] - 2026-10-27

### Documentation

- **research**: Add plan to beat OSCAR and BEB
- **workflow**: Adopt dev branch and push rule

## [main-at-v3.4.1] - 2026-10-27

### Changed

- **scratch**: Drop two unused names
- **changelog**: Add git-cliff config and generate
- **changelog**: Regenerate
- Remove unused pre-deploy checklist
- **changelog**: Regenerate

### Documentation

- **baseline**: Add OSCAR baseline metrics note
- **results**: Add A1 seeds 1-2 at 20,40
- **memory**: Update state after v3.0.0
- **memory**: Mark a1-seeds merged and pushed
- Group docs/ into topic folders
- Add v3.0.0 report section, fill refs, fix stale status
- **memory**: Record restructure and cleanup state
- **memory**: Mark restructure merged and pushed

## [3.0.0] - 2026-10-26

### Added

- **train**: Add shared mode, hist obs, mixed reward

### Documentation

- **adr**: Add ADR-0004 relaxed isolation
- **results**: Add v3.0.0 improvement report
- **memory**: Update after beat-oscar experiments
- **results**: Add v3.0.0 ablations and 3-seed stress

## [2.7.2] - 2026-10-20

### Added

- **wandb**: Add final-run sync launcher

### Documentation

- **memory**: Handoff after wandb sync script

## [2.7.1] - 2026-10-20

### Documentation

- **memory**: Handoff after v2.7.0
- **readme**: Add project root README
- **results**: Record W&B sync of final runs
- **memory**: Handoff after W&B sync and README

## [2.7.0] - 2026-10-20

### Added

- **cw**: Log inactive sinks in CW readback

### Documentation

- **audit**: Resolve opengym upstream provenance
- **central**: 22x10 seeds and reward scales

## [2.6.1] - 2026-10-20

### Documentation

- **central**: Independent mode at 22x10
- **memory**: Handoff after independent 22x10

## [2.6.0] - 2026-10-20

### Added

- **train**: Add --rewardScale for central ablation

### Documentation

- **central**: Reward-scale ablation at 22x10
- **central**: X100 seeds, references, 4..40
- **memory**: Handoff after reward-scale ablation

## [2.5.2] - 2026-10-19

### Documentation

- **robustness**: Traffic start vs association
- **robustness**: 6x10 rerun with traffic start 1
- **central**: Collapse follow-up on fixed binary
- **central**: 4..40 collapse persists on fixed binary
- **central**: 22x10 equal split also collapses
- **memory**: Handoff after traffic-start and central work

## [2.5.1] - 2026-10-19

### Documentation

- **robustness**: Measure active sinks per mode
- **memory**: Active-sink count closed

## [2.5.0] - 2026-10-19

### Documentation

- **audit**: Add v2.5.0 final audit
- Refresh README, AGENTS.md and ADR-0003
- **memory**: V2.5.0 closed

## [2.4.0] - 2026-10-19

### Documentation

- **presentation**: V2.4.0 deck outline and demo
- **memory**: V2.4.0 closed

## [2.3.0] - 2026-10-19

### Documentation

- **report**: V2.3.0 technical report draft
- **memory**: V2.3.0 closed

## [2.2.0] - 2026-10-19

### Added

- **analysis**: Reward/fairness plots, CSV export
- **analysis**: Fixed60 scaling preset

### Documentation

- **claude**: Fix repo root path
- **results**: V2.2.0 final results
- **memory**: V2.2.0 handoff
- **memory**: V2.2.0 closed

## [2.1.0] - 2026-10-19

### Added

- **train**: Meaningful W&B names and diag flags

### Documentation

- **repro**: V2.1.0 reproducibility notes
- **memory**: V2.1.0 handoff

## [2.0.0] - 2026-10-19

### Added

- **sim**: Add --offeredLoad knob
- **sim**: Optional periodic STA CW readback
- **sim**: Log active sinks in CW readback
- **sim**: Association diagnostics switches

### Documentation

- **robust**: V2.0.0 fixed-total-STA results
- **robust**: V2.0.0 AP imbalance results
- **robust**: Clarify B.3 small-AP wording
- **robust**: V2.0.0 traffic load and CW-start finding
- **robust**: V2.0.0 reruns on the fixed binary
- **robust**: V2.0.0 association diagnostic and status
- **memory**: V2.0.0 handoff

### Fixed

- **sim**: Start multi-AP agent runs at BEB CW

## [1.9.0] - 2026-10-17

### Added

- **bench**: Aggregate central mode, multi-dir

### Documentation

- **cc**: V1.9.0 central critic evaluation

## [archive/feature/v1.8.0-central-critic-prototype] - 2026-10-16

### Added

- **cc**: Add central critic mode (v1.8.0)

### Documentation

- **cc**: V1.8.0 prototype notes and handoff
- **cc**: Record v1.8.0 20,40 short check
- **cc**: V1.8.0 handoff and central traces

## [archive/feature/v1.7.0-central-critic-design] - 2026-10-16

### Documentation

- **cc**: V1.7.0 central critic design spec
- **memory**: V1.7.0 handoff

## [1.6.0] - 2026-10-16

### Added

- **analysis**: Add cross-N scaling script

### Data

- **results**: Commit v1.1-v1.5 benchmark traces

### Documentation

- **scale**: V1.6.0 scaling analysis
- **memory**: V1.6.0 closeout handoff
- **scale**: Defer fixed-STA sweep to v2.0.0

## [1.5.0] - 2026-10-16

### Documentation

- **scale**: V1.5.0 10-AP validation and n=3 results
- **memory**: V1.5.0 closeout handoff

## [archive/feature/v1.4.0-eight-aps] - 2026-10-16

### Documentation

- **scale**: V1.4.0 8-AP validation and n=3 results
- **memory**: V1.4.0 closeout handoff

## [archive/feature/v1.3.0-six-aps] - 2026-10-15

### Documentation

- **scale**: V1.3.0 6-AP validation and n=3 results

## [1.2.0] - 2026-10-15

### Data

- **bench**: Raw 4-AP runs seeds 1,2

### Documentation

- **scale**: V1.2.0 four-AP validation
- **memory**: V1.2.0 handoff and raw 4-AP results
- **scale**: V1.2.0 4-AP seeds 1,2 (n=3)
- **memory**: V1.2.0 n=3 handoff
- **memory**: V1.2.0 n=3 closeout handoff

### Fixed

- **train**: Generalise check to N APs
- **bench**: Per-AP bar plot for N APs

## [1.1.0] - 2026-10-15

### Added

- **bench**: Add beb/global modes and benchmark tools

### Documentation

- **bench**: Add v1.1.0 batch 1 results
- **bench**: V1.1.0 batch 2 partial 20,20 results
- **bench**: V1.1.0 batch 2 complete 20,20 results
- **memory**: Handoff after v1.1.0 batch 2
- **bench**: V1.1.0 batch 3 partial (20,40 beb s0)
- **bench**: V1.1.0 batch 3 partial 5/9 (20,40)
- **bench**: V1.1.0 batch 3 complete, 20,40 9/9
- **memory**: V1.1.0 handoff after merge
- **bench**: V1.1.0 20,40 n=5 seeds

### Fixed

- **sim**: Seed RNG before nodes are created
- **train**: Mirror cw.cc float32 CW in --check

## [1.0.0] - 2026-10-08

### Documentation

- **core**: Add 60-STA long-run results
- V1.0.0 close-out

## [archive/feature/v1.0.0-core] - 2026-10-08

### Added

- **core**: V1.0.0 seed pinning and BEB baseline

### Documentation

- V1.0.0 handoff, tag pending long runs

## [0.9.0] - 2026-10-08

### Added

- **train**: V0.9.0 validation checks and summary

### Documentation

- V0.9.0 validation results so far
- Add 5,15 long run to v0.9.0 validation
- Close v0.9.0 handoff

## [archive/feature/v0.8.0-wandb] - 2026-10-08

### Added

- **train**: Per-AP W&B logging

### Documentation

- Close v0.8.0 handoff

## [archive/feature/v0.7.0-independent-agents] - 2026-10-08

### Added

- **train**: Independent per-AP DDPG agents

### Documentation

- Record v0.7.0 status
- Close v0.7.0 handoff

## [archive/feature/v0.6.0-multi-ap-gym] - 2026-10-08

### Added

- **gym**: Per-AP obs, action and reward

### Documentation

- Record v0.6.0 status
- Close v0.6.0 handoff

### Tests

- **gym**: Add joint-step per-AP mapping test

## [archive/feature/v0.5.0-per-ap-cw] - 2026-10-08

### Added

- **cw**: Set contention window per AP

### Documentation

- Close v0.4.0 handoff
- Mark v0.4.0 pushed
- Record v0.5.0 per-ap cw status
- Close v0.5.0 handoff

## [archive/feature/v0.4.0-per-ap-stats] - 2026-10-08

### Added

- **stats**: Add per-ap tx/rx accounting

### Documentation

- Record v0.4.0 per-ap stats status

## [0.3.0] - 2026-10-07

### Documentation

- **design**: Define multi-ap v0.2.0

## [archive/feature/v0.3.0-two-ap-topology] - 2026-10-07

### Documentation

- Add CLAUDE.md and close v0.3.0 handoff

[unreleased]: https://github.com///compare/archive/claude/project-thread-n2u3lh..HEAD
[archive/claude/project-thread-n2u3lh]: https://github.com///compare/archive/claude/project-thread-qtjqjo..archive/claude/project-thread-n2u3lh
[archive/claude/project-thread-qtjqjo]: https://github.com///compare/archive/claude/project-thread-enj71t..archive/claude/project-thread-qtjqjo
[archive/claude/project-thread-enj71t]: https://github.com///compare/wave-rs2c-s0..archive/claude/project-thread-enj71t
[wave-rs2c-s0]: https://github.com///compare/wave-rs2b-s0..wave-rs2c-s0
[wave-rs2b-s0]: https://github.com///compare/wave-rs2a-s0..wave-rs2b-s0
[wave-rs2a-s0]: https://github.com///compare/wave-rs1-s0..wave-rs2a-s0
[wave-rs1-s0]: https://github.com///compare/wave-rv-s0..wave-rs1-s0
[wave-rv-s0]: https://github.com///compare/v4.1.0..wave-rv-s0
[archive/claude/project-thread-o7nshg]: https://github.com///compare/wave-w4a4-s0..archive/claude/project-thread-o7nshg
[wave-w4a4-s0]: https://github.com///compare/wave-w4a3-s0..wave-w4a4-s0
[wave-w4a3-s0]: https://github.com///compare/wave-w4a2-s0..wave-w4a3-s0
[wave-w4a2-s0]: https://github.com///compare/wave-w4a-s0..wave-w4a2-s0
[wave-w4a-s0]: https://github.com///compare/wave-w4s3-s0..wave-w4a-s0
[wave-w4s3-s0]: https://github.com///compare/wave-w4s2-s0..wave-w4s3-s0
[wave-w4s2-s0]: https://github.com///compare/wave-w4s-s0..wave-w4s2-s0
[wave-w4s-s0]: https://github.com///compare/wave-w3a-s0..wave-w4s-s0
[wave-w3a-s0]: https://github.com///compare/wave-w2l2-s0..wave-w3a-s0
[wave-w2l2-s0]: https://github.com///compare/wave-w2l-s0..wave-w2l2-s0
[wave-w2l-s0]: https://github.com///compare/wave-w2k2-s0..wave-w2l-s0
[wave-w2k2-s0]: https://github.com///compare/wave-w2j2-s0..wave-w2k2-s0
[wave-w2j2-s0]: https://github.com///compare/wave-w2j-s0..wave-w2j2-s0
[wave-w2j-s0]: https://github.com///compare/wave-w2i2-s0..wave-w2j-s0
[wave-w2i2-s0]: https://github.com///compare/wave-w2i-s0..wave-w2i2-s0
[wave-w2i-s0]: https://github.com///compare/wave-w2h2-s0..wave-w2i-s0
[wave-w2h2-s0]: https://github.com///compare/wave-w2h-s0..wave-w2h2-s0
[wave-w2h-s0]: https://github.com///compare/wave-w2g-s0..wave-w2h-s0
[wave-w2g-s0]: https://github.com///compare/wave-w2f-s0..wave-w2g-s0
[wave-w2f-s0]: https://github.com///compare/wave-w2e-s0..wave-w2f-s0
[wave-w2e-s0]: https://github.com///compare/wave-w2d-s0..wave-w2e-s0
[wave-w2d-s0]: https://github.com///compare/wave-w2c-s0..wave-w2d-s0
[wave-w2c-s0]: https://github.com///compare/wave-w2b-s0..wave-w2c-s0
[wave-w2b-s0]: https://github.com///compare/wave-w2t-s0..wave-w2b-s0
[wave-w2t-s0]: https://github.com///compare/wave-w1v-s1..wave-w2t-s0
[wave-w1v-s1]: https://github.com///compare/wave-w1v-s0..wave-w1v-s1
[wave-w1v-s0]: https://github.com///compare/wave-w1-s1..wave-w1v-s0
[wave-w1-s1]: https://github.com///compare/wave-w1-s0..wave-w1-s1
[wave-w1-s0]: https://github.com///compare/archive/feature/v3.8.0-m2b..wave-w1-s0
[archive/feature/v3.8.0-m2b]: https://github.com///compare/archive/bench/two-spaces..archive/feature/v3.8.0-m2b
[archive/bench/two-spaces]: https://github.com///compare/archive/claude/project-thread-oing86..archive/bench/two-spaces
[archive/claude/project-thread-oing86]: https://github.com///compare/archive/bench/lanes..archive/claude/project-thread-oing86
[archive/bench/lanes]: https://github.com///compare/archive/docs/v4.0.0-handoff..archive/bench/lanes
[archive/docs/v4.0.0-handoff]: https://github.com///compare/archive/feature/v4.0.0-m2c..archive/docs/v4.0.0-handoff
[archive/feature/v4.0.0-m2c]: https://github.com///compare/archive/docs/m3-step3-results..archive/feature/v4.0.0-m2c
[archive/docs/m3-step3-results]: https://github.com///compare/archive/fix/v4.0.0-pool-reward-check..archive/docs/m3-step3-results
[archive/fix/v4.0.0-pool-reward-check]: https://github.com///compare/archive/claude/project-thread-p80xpo..archive/fix/v4.0.0-pool-reward-check
[archive/claude/project-thread-p80xpo]: https://github.com///compare/v3.7.0..archive/claude/project-thread-p80xpo
[3.7.0]: https://github.com///compare/archive/docs/v3.7.0-handoff..v3.7.0
[archive/docs/v3.7.0-handoff]: https://github.com///compare/archive/docs/v3.7.0-m2..archive/docs/v3.7.0-handoff
[archive/docs/v3.7.0-m2]: https://github.com///compare/archive/feature/v3.7.0-ccod..archive/docs/v3.7.0-m2
[archive/feature/v3.7.0-ccod]: https://github.com///compare/archive/feature/v3.7.0-controllers..archive/feature/v3.7.0-ccod
[archive/feature/v3.7.0-controllers]: https://github.com///compare/archive/docs/v3.6.1-gc30..archive/feature/v3.7.0-controllers
[archive/docs/v3.6.1-gc30]: https://github.com///compare/archive/feature/actions-compute..archive/docs/v3.6.1-gc30
[archive/feature/actions-compute]: https://github.com///compare/archive/feature/v3.6.1-m1-leftovers..archive/feature/actions-compute
[archive/feature/v3.6.1-m1-leftovers]: https://github.com///compare/v3.6.0..archive/feature/v3.6.1-m1-leftovers
[archive/docs/v3.6.0-handoff]: https://github.com///compare/archive/feature/v3.6.0-gc-table..archive/docs/v3.6.0-handoff
[archive/feature/v3.6.0-gc-table]: https://github.com///compare/archive/feature/v3.6.0-idle-trace..archive/feature/v3.6.0-gc-table
[archive/feature/v3.6.0-idle-trace]: https://github.com///compare/archive/docs/v3.6.0-plan-rev6..archive/feature/v3.6.0-idle-trace
[archive/docs/v3.6.0-plan-rev6]: https://github.com///compare/v3.5.0..archive/docs/v3.6.0-plan-rev6
[3.5.0]: https://github.com///compare/archive/docs/v3.5.0-handoff..v3.5.0
[archive/docs/v3.5.0-handoff]: https://github.com///compare/archive/docs/m0-pool-refs..archive/docs/v3.5.0-handoff
[archive/docs/m0-pool-refs]: https://github.com///compare/archive/feature/v3.5.0-loadtest..archive/docs/m0-pool-refs
[archive/feature/v3.5.0-loadtest]: https://github.com///compare/archive/fix/lane-leftover-check..archive/feature/v3.5.0-loadtest
[archive/fix/lane-leftover-check]: https://github.com///compare/archive/feature/v3.5.0-adrs-analysis..archive/fix/lane-leftover-check
[archive/feature/v3.5.0-adrs-analysis]: https://github.com///compare/archive/feature/v3.5.0-onoff-pool..archive/feature/v3.5.0-adrs-analysis
[archive/feature/v3.5.0-onoff-pool]: https://github.com///compare/archive/feature/v3.5.0-cw-flags..archive/feature/v3.5.0-onoff-pool
[archive/feature/v3.5.0-cw-flags]: https://github.com///compare/archive/feature/v3.5.0-lanes-port..archive/feature/v3.5.0-cw-flags
[archive/feature/v3.5.0-lanes-port]: https://github.com///compare/archive/docs/v3.3.1-handoff..archive/feature/v3.5.0-lanes-port
[archive/docs/v3.3.1-handoff]: https://github.com///compare/v3.3.1..archive/docs/v3.3.1-handoff
[3.3.1]: https://github.com///compare/archive/docs/claude-md-roadmap..v3.3.1
[archive/docs/claude-md-roadmap]: https://github.com///compare/archive/docs/v3.3.1-run-dirs..archive/docs/claude-md-roadmap
[archive/docs/v3.3.1-run-dirs]: https://github.com///compare/archive/docs/v3.3.1-20-40..archive/docs/v3.3.1-run-dirs
[archive/docs/v3.3.1-20-40]: https://github.com///compare/archive/docs/v3.3.1-results..archive/docs/v3.3.1-20-40
[archive/docs/v3.3.1-results]: https://github.com///compare/archive/fix/idlesense-paper-rule..archive/docs/v3.3.1-results
[archive/fix/idlesense-paper-rule]: https://github.com///compare/archive/docs/idlesense-correction..archive/fix/idlesense-paper-rule
[archive/docs/idlesense-correction]: https://github.com///compare/archive/docs/v3.3.0-run-dirs..archive/docs/idlesense-correction
[archive/docs/v3.3.0-run-dirs]: https://github.com///compare/archive/docs/v3.3.0-report..archive/docs/v3.3.0-run-dirs
[archive/docs/v3.3.0-report]: https://github.com///compare/archive/feature/v3.3.0-sensing..archive/docs/v3.3.0-report
[archive/feature/v3.3.0-sensing]: https://github.com///compare/archive/docs/v3.4.2-seed2-results..archive/feature/v3.3.0-sensing
[archive/docs/v3.4.2-seed2-results]: https://github.com///compare/archive/docs/v3.4.0-report-conclusion..archive/docs/v3.4.2-seed2-results
[archive/docs/v3.4.0-report-conclusion]: https://github.com///compare/v3.4.1..archive/docs/v3.4.0-report-conclusion
[3.4.1]: https://github.com///compare/archive/docs/v3.4.1-handoff..v3.4.1
[archive/docs/v3.4.1-handoff]: https://github.com///compare/archive/docs/v3.4.0-seed1-algo..archive/docs/v3.4.1-handoff
[archive/docs/v3.4.0-seed1-algo]: https://github.com///compare/archive/docs/v3.4.0-apload-unsaturated..archive/docs/v3.4.0-seed1-algo
[archive/docs/v3.4.0-apload-unsaturated]: https://github.com///compare/archive/docs/v3.4.0-backlog-runs..archive/docs/v3.4.0-apload-unsaturated
[archive/docs/v3.4.0-backlog-runs]: https://github.com///compare/archive/docs/v3.4.0-run-dirs-t2..archive/docs/v3.4.0-backlog-runs
[archive/docs/v3.4.0-run-dirs-t2]: https://github.com///compare/archive/docs/v3.4.0-policy-seed-t2..archive/docs/v3.4.0-run-dirs-t2
[archive/docs/v3.4.0-policy-seed-t2]: https://github.com///compare/archive/docs/v3.4.0-policy-seed-runs..archive/docs/v3.4.0-policy-seed-t2
[archive/docs/v3.4.0-policy-seed-runs]: https://github.com///compare/archive/docs/v3.4.0-policy-seed..archive/docs/v3.4.0-policy-seed-runs
[archive/docs/v3.4.0-policy-seed]: https://github.com///compare/archive/docs/v3.4.0-oracle-handoff..archive/docs/v3.4.0-policy-seed
[archive/docs/v3.4.0-oracle-handoff]: https://github.com///compare/archive/docs/v3.4.0-oracle-eval..archive/docs/v3.4.0-oracle-handoff
[archive/docs/v3.4.0-oracle-eval]: https://github.com///compare/archive/docs/v3.4.0-tag-status..archive/docs/v3.4.0-oracle-eval
[archive/docs/v3.4.0-tag-status]: https://github.com///compare/v3.4.0..archive/docs/v3.4.0-tag-status
[archive/docs/v3.4.0-handoff]: https://github.com///compare/archive/docs/v3.4.0-batch..archive/docs/v3.4.0-handoff
[archive/docs/v3.4.0-batch]: https://github.com///compare/archive/docs/v3.4.0-results..archive/docs/v3.4.0-batch
[archive/docs/v3.4.0-results]: https://github.com///compare/archive/feature/v3.4.0-per-ap-scenario..archive/docs/v3.4.0-results
[archive/feature/v3.4.0-per-ap-scenario]: https://github.com///compare/v3.2.0..archive/feature/v3.4.0-per-ap-scenario
[archive/feature/v3.2.0-fair-protocol]: https://github.com///compare/archive/docs/v3.1.0-6x10-refs..archive/feature/v3.2.0-fair-protocol
[archive/docs/v3.1.0-6x10-refs]: https://github.com///compare/v3.1.0..archive/docs/v3.1.0-6x10-refs
[archive/docs/v3.1.0-handoff]: https://github.com///compare/archive/feature/v3.1.0-ceiling-results..archive/docs/v3.1.0-handoff
[archive/feature/v3.1.0-ceiling-results]: https://github.com///compare/archive/feature/v3.1.0-ceiling..archive/feature/v3.1.0-ceiling-results
[archive/feature/v3.1.0-ceiling]: https://github.com///compare/archive/docs/workflow-dev-branch..archive/feature/v3.1.0-ceiling
[archive/docs/workflow-dev-branch]: https://github.com///compare/main-at-v3.4.1..archive/docs/workflow-dev-branch
[main-at-v3.4.1]: https://github.com///compare/v3.0.0..main-at-v3.4.1
[3.0.0]: https://github.com///compare/v2.7.2..v3.0.0
[2.7.2]: https://github.com///compare/v2.7.1..v2.7.2
[2.7.1]: https://github.com///compare/v2.7.0..v2.7.1
[2.7.0]: https://github.com///compare/v2.6.1..v2.7.0
[2.6.1]: https://github.com///compare/v2.6.0..v2.6.1
[2.6.0]: https://github.com///compare/v2.5.2..v2.6.0
[2.5.2]: https://github.com///compare/v2.5.1..v2.5.2
[2.5.1]: https://github.com///compare/v2.5.0..v2.5.1
[2.5.0]: https://github.com///compare/v2.4.0..v2.5.0
[2.4.0]: https://github.com///compare/v2.3.0..v2.4.0
[2.3.0]: https://github.com///compare/v2.2.0..v2.3.0
[2.2.0]: https://github.com///compare/v2.1.0..v2.2.0
[2.1.0]: https://github.com///compare/v2.0.0..v2.1.0
[2.0.0]: https://github.com///compare/v1.9.0..v2.0.0
[1.9.0]: https://github.com///compare/v1.8.0..v1.9.0
[archive/feature/v1.8.0-central-critic-prototype]: https://github.com///compare/v1.7.0..archive/feature/v1.8.0-central-critic-prototype
[archive/feature/v1.7.0-central-critic-design]: https://github.com///compare/v1.6.0..archive/feature/v1.7.0-central-critic-design
[1.6.0]: https://github.com///compare/v1.5.0..v1.6.0
[1.5.0]: https://github.com///compare/v1.4.0..v1.5.0
[archive/feature/v1.4.0-eight-aps]: https://github.com///compare/v1.3.0..archive/feature/v1.4.0-eight-aps
[archive/feature/v1.3.0-six-aps]: https://github.com///compare/v1.2.0..archive/feature/v1.3.0-six-aps
[1.2.0]: https://github.com///compare/v1.1.0..v1.2.0
[1.1.0]: https://github.com///compare/v1.0.0..v1.1.0
[1.0.0]: https://github.com///compare/archive/feature/v1.0.0-core..v1.0.0
[archive/feature/v1.0.0-core]: https://github.com///compare/v0.9.0..archive/feature/v1.0.0-core
[0.9.0]: https://github.com///compare/v0.8.0..v0.9.0
[archive/feature/v0.8.0-wandb]: https://github.com///compare/v0.7.0..archive/feature/v0.8.0-wandb
[archive/feature/v0.7.0-independent-agents]: https://github.com///compare/v0.6.0..archive/feature/v0.7.0-independent-agents
[archive/feature/v0.6.0-multi-ap-gym]: https://github.com///compare/v0.5.0..archive/feature/v0.6.0-multi-ap-gym
[archive/feature/v0.5.0-per-ap-cw]: https://github.com///compare/v0.4.0..archive/feature/v0.5.0-per-ap-cw
[archive/feature/v0.4.0-per-ap-stats]: https://github.com///compare/v0.3.0..archive/feature/v0.4.0-per-ap-stats
[0.3.0]: https://github.com///compare/archive/feature/v0.3.0-two-ap-topology..v0.3.0
[archive/feature/v0.3.0-two-ap-topology]: https://github.com///tree/archive/feature/v0.3.0-two-ap-topology

<!-- generated by git-cliff -->
