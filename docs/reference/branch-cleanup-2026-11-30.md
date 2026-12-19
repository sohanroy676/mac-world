# Branch cleanup, 2026-11-30

**Kept:** `main` (frozen), `dev` (frozen history up to v3.3.1), `feature/v4` (integration), `release/v2.8.2` (22 unmerged commits on a different docs layout; tag `v2.8.2` does not contain them), `wave-actors` and `wave-collected` (workflow-written data, orphan history, written by `wave-collect.yml`).

**Rescued into `feature/v4`:** Review 2 audit, industry-relevance, recent-work and literature docs, mentor explainer, benchmark scripts and compute docs (`tools/bench/`, `docs/reference/bench-*`).

**Not rescued (judged redundant):** `bench/hf-results` (HF job status dumps; summary in `docs/reference/two-spaces-test-2026-11-13.md`); `claude/project-thread-2z48ar`, `-rjopz9` (patch-equivalent commits already in `feature/v4`).

## Restore a deleted branch
`git branch <name> <sha>` then `git push origin <name>` using the SHA below (`archive/<name>` tags, if created, point to the same SHA; GitHub keeps unreachable commits only for a limited time).

## Branches proposed for deletion (name, tip SHA, merged into feature/v4?)
| branch | tip | merged |
|---|---|---|
| `bench/actions-scale` | `fe9ac6e007` | no (content rescued or redundant) |
| `bench/azure` | `71487bacd6` | no (content rescued or redundant) |
| `bench/common` | `b15757a0ab` | no (content rescued or redundant) |
| `bench/hf` | `92dd69def7` | no (content rescued or redundant) |
| `bench/hf-results` | `fabb1c8e55` | no (content rescued or redundant) |
| `bench/hf-scale` | `271c5b7f8e` | no (content rescued or redundant) |
| `bench/lanes` | `d3e743757c` | yes |
| `bench/two-spaces` | `6038ccea0c` | yes |
| `claude/project-thread-2z48ar` | `19422e3ea0` | no (content rescued or redundant) |
| `claude/project-thread-enj71t` | `c70c8b44d4` | yes |
| `claude/project-thread-fbdl9g` | `b09ae5374f` | no (content rescued or redundant) |
| `claude/project-thread-inm5oa` | `0c18f18ce8` | no (content rescued or redundant) |
| `claude/project-thread-n2u3lh` | `585cbca45b` | yes |
| `claude/project-thread-o6n12n` | `02719a7fa8` | no (content rescued or redundant) |
| `claude/project-thread-o7nshg` | `8740d1ebbb` | yes |
| `claude/project-thread-oing86` | `0bd81b59ed` | yes |
| `claude/project-thread-p80xpo` | `c288a767fe` | yes |
| `claude/project-thread-qtjqjo` | `73f6048def` | yes |
| `claude/project-thread-rjopz9` | `447fa2dc54` | no (content rescued or redundant) |
| `docs/claude-md-roadmap` | `b829accdf9` | yes |
| `docs/idlesense-correction` | `e9a92eefcc` | yes |
| `docs/m0-pool-refs` | `c972b92b1a` | yes |
| `docs/m3-step3-results` | `bf8dc07572` | yes |
| `docs/v3.1.0-6x10-refs` | `813bae819d` | yes |
| `docs/v3.1.0-handoff` | `27045a1d20` | yes |
| `docs/v3.3.0-report` | `d325f4a0d9` | yes |
| `docs/v3.3.0-run-dirs` | `a8536b3bc3` | yes |
| `docs/v3.3.1-20-40` | `5f796a052a` | yes |
| `docs/v3.3.1-handoff` | `b243be1f33` | yes |
| `docs/v3.3.1-results` | `0ac2c835c3` | yes |
| `docs/v3.3.1-run-dirs` | `821a8de8cc` | yes |
| `docs/v3.4.0-apload-unsaturated` | `1d8da8ed0b` | yes |
| `docs/v3.4.0-backlog-runs` | `cd78ed1d9f` | yes |
| `docs/v3.4.0-batch` | `8ba69f19ee` | yes |
| `docs/v3.4.0-handoff` | `3b1536420e` | yes |
| `docs/v3.4.0-oracle-eval` | `bde4c0e191` | yes |
| `docs/v3.4.0-oracle-handoff` | `ba8072ee51` | yes |
| `docs/v3.4.0-policy-seed` | `86d8983890` | yes |
| `docs/v3.4.0-policy-seed-runs` | `7a98464839` | yes |
| `docs/v3.4.0-policy-seed-t2` | `8b343dfbf6` | yes |
| `docs/v3.4.0-report-conclusion` | `d85318d6e2` | yes |
| `docs/v3.4.0-results` | `c20863d3bb` | yes |
| `docs/v3.4.0-run-dirs-t2` | `ae9f062ab1` | yes |
| `docs/v3.4.0-seed1-algo` | `cb65ed2a11` | yes |
| `docs/v3.4.0-tag-status` | `922b180603` | yes |
| `docs/v3.4.1-handoff` | `25c48b184c` | yes |
| `docs/v3.4.2-seed2-results` | `8d4d64acbb` | yes |
| `docs/v3.5.0-handoff` | `f81a94ba32` | yes |
| `docs/v3.6.0-handoff` | `9efd02cb76` | yes |
| `docs/v3.6.0-plan-rev6` | `63f5d8e56f` | yes |
| `docs/v3.6.1-gc30` | `855058ecd8` | yes |
| `docs/v3.7.0-handoff` | `b2b9990d08` | yes |
| `docs/v3.7.0-m2` | `57af5ff6db` | yes |
| `docs/v4.0.0-handoff` | `bec02dd93b` | yes |
| `docs/workflow-dev-branch` | `9d7541ae8e` | yes |
| `feature/actions-compute` | `190f348128` | yes |
| `feature/v0.3.0-two-ap-topology` | `495db3983b` | yes |
| `feature/v0.4.0-per-ap-stats` | `89e646f13d` | yes |
| `feature/v0.5.0-per-ap-cw` | `f46a32b2fa` | yes |
| `feature/v0.6.0-multi-ap-gym` | `08e2dd3839` | yes |
| `feature/v0.7.0-independent-agents` | `f2749e9386` | yes |
| `feature/v0.8.0-wandb` | `fda31ab6ac` | yes |
| `feature/v1.0.0-core` | `19a2dc993e` | yes |
| `feature/v1.3.0-six-aps` | `52dd3b380e` | yes |
| `feature/v1.4.0-eight-aps` | `78bac36097` | yes |
| `feature/v1.7.0-central-critic-design` | `382b5daa69` | yes |
| `feature/v1.8.0-central-critic-prototype` | `98f006055b` | yes |
| `feature/v3.1.0-ceiling` | `0fdeeae8ff` | yes |
| `feature/v3.1.0-ceiling-results` | `ae28022576` | yes |
| `feature/v3.2.0-fair-protocol` | `8335ce1689` | yes |
| `feature/v3.3.0-sensing` | `d425e692be` | yes |
| `feature/v3.4.0-per-ap-scenario` | `6a2e059a94` | yes |
| `feature/v3.5.0-adrs-analysis` | `7af8ad92f2` | yes |
| `feature/v3.5.0-cw-flags` | `c014edc053` | yes |
| `feature/v3.5.0-lanes-port` | `5ed507cfe2` | yes |
| `feature/v3.5.0-loadtest` | `235501d1d0` | yes |
| `feature/v3.5.0-onoff-pool` | `5fccc968f6` | yes |
| `feature/v3.6.0-gc-table` | `fb138087c8` | yes |
| `feature/v3.6.0-idle-trace` | `9a47aa966a` | yes |
| `feature/v3.6.1-m1-leftovers` | `82e2ae2192` | yes |
| `feature/v3.7.0-ccod` | `a4571c829a` | yes |
| `feature/v3.7.0-controllers` | `5f3ce7dd5b` | yes |
| `feature/v3.8.0-m2b` | `01dcb94e08` | yes |
| `feature/v4.0.0-m2c` | `8f7396941c` | yes |
| `fix/idlesense-paper-rule` | `0ef2481672` | yes |
| `fix/lane-leftover-check` | `d5446d6ebf` | yes |
| `fix/v4.0.0-pool-reward-check` | `399162fe52` | yes |

## Delete commands
```bash
git push origin --delete bench/actions-scale
git push origin --delete bench/azure
git push origin --delete bench/common
git push origin --delete bench/hf
git push origin --delete bench/hf-results
git push origin --delete bench/hf-scale
git push origin --delete bench/lanes
git push origin --delete bench/two-spaces
git push origin --delete claude/project-thread-2z48ar
git push origin --delete claude/project-thread-enj71t
git push origin --delete claude/project-thread-fbdl9g
git push origin --delete claude/project-thread-inm5oa
git push origin --delete claude/project-thread-n2u3lh
git push origin --delete claude/project-thread-o6n12n
git push origin --delete claude/project-thread-o7nshg
git push origin --delete claude/project-thread-oing86
git push origin --delete claude/project-thread-p80xpo
git push origin --delete claude/project-thread-qtjqjo
git push origin --delete claude/project-thread-rjopz9
git push origin --delete docs/claude-md-roadmap
git push origin --delete docs/idlesense-correction
git push origin --delete docs/m0-pool-refs
git push origin --delete docs/m3-step3-results
git push origin --delete docs/v3.1.0-6x10-refs
git push origin --delete docs/v3.1.0-handoff
git push origin --delete docs/v3.3.0-report
git push origin --delete docs/v3.3.0-run-dirs
git push origin --delete docs/v3.3.1-20-40
git push origin --delete docs/v3.3.1-handoff
git push origin --delete docs/v3.3.1-results
git push origin --delete docs/v3.3.1-run-dirs
git push origin --delete docs/v3.4.0-apload-unsaturated
git push origin --delete docs/v3.4.0-backlog-runs
git push origin --delete docs/v3.4.0-batch
git push origin --delete docs/v3.4.0-handoff
git push origin --delete docs/v3.4.0-oracle-eval
git push origin --delete docs/v3.4.0-oracle-handoff
git push origin --delete docs/v3.4.0-policy-seed
git push origin --delete docs/v3.4.0-policy-seed-runs
git push origin --delete docs/v3.4.0-policy-seed-t2
git push origin --delete docs/v3.4.0-report-conclusion
git push origin --delete docs/v3.4.0-results
git push origin --delete docs/v3.4.0-run-dirs-t2
git push origin --delete docs/v3.4.0-seed1-algo
git push origin --delete docs/v3.4.0-tag-status
git push origin --delete docs/v3.4.1-handoff
git push origin --delete docs/v3.4.2-seed2-results
git push origin --delete docs/v3.5.0-handoff
git push origin --delete docs/v3.6.0-handoff
git push origin --delete docs/v3.6.0-plan-rev6
git push origin --delete docs/v3.6.1-gc30
git push origin --delete docs/v3.7.0-handoff
git push origin --delete docs/v3.7.0-m2
git push origin --delete docs/v4.0.0-handoff
git push origin --delete docs/workflow-dev-branch
git push origin --delete feature/actions-compute
git push origin --delete feature/v0.3.0-two-ap-topology
git push origin --delete feature/v0.4.0-per-ap-stats
git push origin --delete feature/v0.5.0-per-ap-cw
git push origin --delete feature/v0.6.0-multi-ap-gym
git push origin --delete feature/v0.7.0-independent-agents
git push origin --delete feature/v0.8.0-wandb
git push origin --delete feature/v1.0.0-core
git push origin --delete feature/v1.3.0-six-aps
git push origin --delete feature/v1.4.0-eight-aps
git push origin --delete feature/v1.7.0-central-critic-design
git push origin --delete feature/v1.8.0-central-critic-prototype
git push origin --delete feature/v3.1.0-ceiling
git push origin --delete feature/v3.1.0-ceiling-results
git push origin --delete feature/v3.2.0-fair-protocol
git push origin --delete feature/v3.3.0-sensing
git push origin --delete feature/v3.4.0-per-ap-scenario
git push origin --delete feature/v3.5.0-adrs-analysis
git push origin --delete feature/v3.5.0-cw-flags
git push origin --delete feature/v3.5.0-lanes-port
git push origin --delete feature/v3.5.0-loadtest
git push origin --delete feature/v3.5.0-onoff-pool
git push origin --delete feature/v3.6.0-gc-table
git push origin --delete feature/v3.6.0-idle-trace
git push origin --delete feature/v3.6.1-m1-leftovers
git push origin --delete feature/v3.7.0-ccod
git push origin --delete feature/v3.7.0-controllers
git push origin --delete feature/v3.8.0-m2b
git push origin --delete feature/v4.0.0-m2c
git push origin --delete fix/idlesense-paper-rule
git push origin --delete fix/lane-leftover-check
git push origin --delete fix/v4.0.0-pool-reward-check
```
