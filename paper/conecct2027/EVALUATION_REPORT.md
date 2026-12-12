# CONECCT paper: independent review and revision report (2026-12-12)

Final manuscript: `paper/conecct2027/main.tex` + `refs.bib` → `main.pdf` (exactly 4 pages, IEEEtran conference, anonymous, 23 references).
Title: *Multi-AP Contention-Window Control in ns-3: MAC-Baseline Pitfalls and Static Headroom*.
Earlier versions kept in `paper/conecct2027/versions/v0..v4/`. The final manuscript is V4 plus four one-line corrections from the last area-chair check.

## How the review was run
- **Reviewers:** each round used three fresh reviewer agents: R1 for 802.11/MAC/DRL and ns-3, R2 for novelty, methods and statistics, R3 for IEEE compliance and references.
  - None of them saw the conversation that wrote the paper.
  - They read the repository code, the results docs and the raw data (`docs/figures/*.jsonl`), and checked the references on the web.
- **Area chair:** a separate agent consolidated each round and spot-checked the disputed facts itself.
- **Editor:** I (the authoring session) made the edits. So the editor was not independent; the reviewers and area chairs were.
- **Prior reviews:** in rounds 2 and 3, reviewers scored the paper first and only then read the previous meta-review. The final V3 reviewers never saw a prior review.
- **Blocked access:** one reviewer (R1, round 3) was blocked by a permission check from reading the previous meta-review. That area chair mapped R1's issues onto it instead.
- **Scores:** the rubric below is internal, not an official IEEE score. A simulated "accept" does not predict the real outcome.

## Conference guidelines (verified on official pages)
- **CONECCT 2027** ([ieee-conecct.org](https://ieee-conecct.org/)):
  - submission deadline 30 Apr 2027
  - notification 15 Jun 2027
  - conference 24–26 Aug 2027, Bengaluru
  - The 2027 author instructions are **not yet published**: the call for papers opens 1 Feb 2027, and the CFP page still shows 2019 text.
  - **This conflicts with the mentor's "Dec 15" deadline. Please confirm with the mentor which deadline is meant.**
- **CONECCT 2026 rules, used provisionally** ([CFP](https://2026.connect.ieeebangalore.org/?p=37), [policies](https://2026.connect.ieeebangalore.org/?p=52)):
  - research track 6–8 pages; industry track 4–6 pages (industry authors only); position/work-in-progress (WIP) track exactly 4 pages
  - IEEE double-column template
  - double-blind review; papers posted on arXiv are desk-rejected
  - plagiarism screening
  - review criteria: originality, technical depth, clarity, significance, relevance
- **IEEE AI policy** ([source](https://conferences.ieeeauthorcenter.ieee.org/author-ethics/guidelines-and-policies/submission-policies/)): AI-generated text, code or figures must be disclosed, naming the system and the sections where it was used.
- **Best track:** Position/WIP, exactly 4 pages, in Communication Systems track 3.4 (2026 numbering). The 4-page target fits this track only. A research-track paper would need 6–8 pages and new experiments.

## Scores (internal rubric; mean of three reviewers, V4 = area-chair consolidation)
| Criterion | V0 | V1 | V2 | V3 | Final V4 |
|---|---:|---:|---:|---:|---:|
| Research novelty (15) | 6.7 | 7.0 | 7.0 | 7.3 | 7 |
| Technical correctness (15) | 8.0 | 8.7 | 10.0 | 10.7 | 11 |
| Methodology (15) | 7.7 | 9.0 | 9.0 | 9.0 | 9 |
| Experimental design (15) | 7.7 | 8.3 | 8.0 | 9.0 | 9 |
| Results and statistical validity (15) | 7.0 | 8.0 | 9.3 | 10.0 | 10 |
| Research significance (10) | 5.0 | 5.0 | 4.7 | 4.7 | 5 |
| References (5) | 2.3 | 3.3 | 3.7 | 3.3 | 3 |
| Writing quality (5) | 3.0 | 3.3 | 3.3 | 3.0 | 3 |
| IEEE compliance (5) | 2.7 | 3.7 | 4.0 | 4.0 | 4 |
| **Overall (100)** | **50.0** | **56.3** | **59.0** | **61.0** | **61** |
| Recommendation | Weak Reject | Borderline | Borderline | Borderline / Weak Accept (WIP) | Weak Accept, WIP only (borderline) |

- **Per-reviewer totals:**
  - V0: 54 / 45 / 51
  - V1: 56 / 55 / 58
  - V2: 60 / 54 / 63
  - V3: 58 / 60 / 65
- **Target not reached.** The 85/100 target was not reached. With text edits alone, all reviewers put the ceiling at about 64–66. The remaining gap is scientific (see below), not presentation.

## What each round found, and what changed
**Round 1 (V0 → V1). V0 was 3.2 pages, so it underfilled the 4-page track.**
- **Critical problems:**
  - Per-AP isolation was claimed for every controller, but most tournament methods use team, global or central information.
  - The learner conclusions rest on a MAC that turned out to be misconfigured.
  - There was no AI-use disclosure.
- **Major problems:**
  - The abstract mixed two topologies (−5.6 % vs Table +3.8 %).
  - The v5 two-AP cell was said to have 10+10 STAs; it actually has 10+20.
  - Throughput is divided by the total simulated time, including the time before traffic starts.
  - "CW" really meant CWmin = CWmax.
  - "Role-aware" was used for a symmetric 256/256 setting.
  - Table V had no confidence intervals.
  - Tournament families were reported selectively.
  - Five references had wrong metadata, and there were only 10 references.
  - Internal names (kwdirect, RAFA, Wave 3a) could reveal the authors.
- **Changes in V1:**
  - new title
  - abstract scoped to the evidence
  - setup table (PHY, traffic, cells, DDPG)
  - information-structure column in the tournament table
  - feasibility counts
  - paired CIs for Table V
  - MAC ladder for all three cells
  - corrected topology and seed facts
  - renamed internal labels
  - AI disclosure
  - 23 verified references via BibTeX

**Round 2 (V1 → V2).**
- **New error:** all three reviewers independently found that "all 12 comparisons have Wilcoxon p = 0.016" was false. The 2-AP saturated min-AP comparison has p = 0.078; this error was introduced in the round-1 edit.
- **Also found:**
  - The tournament load was wrong: it was 10 Mbps/STA, not 150.
  - The central search used a wider CW range (4–16384) than the learners (16–1024), and this was not disclosed.
  - An existing ns-3.36 observation was left out.
  - The learner-screen budget was not stated, and the text wrongly said "same run".
  - Hyperparameters were missing.
  - "Every AP is better served" was false.
  - The per-AP fairness costs of the static settings were not reported.
- **All fixed in V2.** It also added the CW ranges, network sizes and learning rates, the training budgets, the measurement window per table, the floor caveats, and the SPSA description and citation for the central search.

**Round 3 (V2 → V3), adversarial.**
- **Critical:** the ADDBA starvation is the known ns-3 **Bug 2470**, fixed in ns-3.30. V2 had presented it as a new finding.
- **Major:**
  - V2 said RTS/CTS overhead is cheaper with control frames at HE-MCS 11. That was wrong: in this setup only RTS uses HE-MCS 11, while CTS, ACK and BlockAck go at 24 Mbps.
  - Aggregation-off is OSCAR's own released configuration, not our mistake alone.
  - The central-search details did not match the code: shrinkage toward a common level, a 2 % revert guard, and an effective range of 4–16384.
  - The statistics should be paired t-tests with Holm correction; all 12 comparisons stay significant, the weakest at p = 0.048.
- **Changes in V3:**
  - Cited Bug 2470 and reframed the audit contribution.
  - Corrected the control-frame facts and made the limitation direction-neutral.
  - Attributed aggregation-off to OSCAR's script.
  - Reported the existing tuned-EDCA family (0.88 worst-cell share, old MAC).
  - Added that the central search is significantly worse than the best fixed CW in 7 of 9 cells.
  - Removed the learner screen from the abstract and contributions.
  - Fixed the reference DOIs (Hao at MobiHoc 2025, drlCW, Spall).

**Fresh final evaluation of V3, then V4 (no reviewer saw prior reviews).**
- **Mean score:** 61. R1 58 (Borderline), R2 60 (Weak Accept, WIP only), R3 65 (Weak Accept, WIP).
- **Text-only fixes made in V4:**
  - added the learner screen's own BEB row; independent and global DDPG were only +4–5 % over BEB on the corrected MAC
  - stated the static-CW selection rule
  - stated that STAs take CW rounded to 2^k−1 from beacons
  - made the Bug 2470 wording precise
  - corrected the shared-actor variant label
  - cited WiOpt 2021 instead of arXiv
- **Area-chair check of V4:**
  - It found 4 one-line imprecisions, all corrected in the final file.
  - It confirmed exactly 4 pages, no overfull boxes, all references cited, embedded fonts and an anonymous PDF.

**Every number** in the final paper was recomputed by at least two reviewers from the raw data or traced to `docs/results/*`. No mismatches remain.

## Remaining weaknesses (not fixable by editing)
1. **The learning conclusions rest on the old MAC.** They come mainly from the non-aggregating MAC. On the corrected MAC the learner evidence is a one-seed, one-run screen.
2. **No tuned-EDCA baseline on the corrected MAC.** Tuned CWmin with BEB was not run there; the paper says it may capture much of the headroom.
3. **The positive results are oracle settings.** They are grid-found, role-aware static references, not a deployable method (CW 6 is not 2^k−1, and CWs are written out of band). The 2-AP gain is the textbook fixed-CW result (Bianchi).
4. **External validity.**
   - Only ns-3.29 is used. The bug is fixed upstream, and a one-seed ns-3.36 check gave different BEB throughput.
   - RTS is sent at HE-MCS 11.
   - Sample sizes are small: n = 3 in the scaling table, and runs are 6–20 s.
5. **Limited novelty.** The contribution is an evaluation protocol plus a cautionary result. The paper contains no new algorithm.

## Experiments that would most raise acceptance odds (estimates from the area chair, before 30 Apr 2027)
| ID | Experiment | Cost | Priority |
|---|---|---|---|
| E1 | Tuned EDCA (CWmin + BEB) on the corrected MAC, 3 cells, 3 selection + 7 held-out seeds | about 180 runs, about 25 CPU-h | mandatory before submission |
| E3 | "No A-MPDU, static" row for Table IV | under 5 CPU-h | mandatory before submission |
| E2 | Independent, global, central-search and shared learners on the corrected MAC: 5 training seeds, 7-seed evaluation (reduced version acceptable) | about 100–150 CPU-h | strongly recommended |
| E4 | Independent agents with OSCAR's hyperparameters and multi-episode training | about 20–40 CPU-h | strongly recommended |
| E5 | Learner with the AP-only CW action on the downlink cell | about 10–20 CPU-h | optional |
| — | Legacy-rate RTS rerun, ns-3.30+ replication, 4–10 APs | — | optional |

## Final meta-reviewer verdict
1. **Suitable for CONECCT?** It is in scope (AI-native networks, communication track), but only as a work-in-progress paper.
2. **Track:** Position/WIP (exactly 4 pages).
3. **Actual contribution:**
   - a floor-aware evaluation protocol, with an information label for each controller, across 12 families
   - an audit of the OSCAR-derived ns-3.29 setup: aggregation is off, and enabling it hits Bug 2470; the paper gives a workaround
   - evidence that tuned and role-aware static CWs on a corrected MAC give +19.5 % throughput and serve starved APs, which the tested learners did not find
4. **Novelty sufficient?** Marginally for WIP; not for a full paper.
5. **Results sufficient for the claims?** Yes for the claims as now worded (the static results rest on 7 held-out seeds with Holm correction). Not for any general claim about learners.
6. **Strongest rejection reasons:**
   - The learner conclusions rest on a MAC the paper itself rejects.
   - There is no tuned-EDCA comparison.
   - The positive results are non-deployable oracle settings.
   - The bug is known, and the simulator is old.
   - Three loosely linked threads share four pages.
7. **Weaknesses that editing cannot fix:** items 1–4 of the remaining weaknesses above.
8. **Most valuable experiments:** E1 and E3 (cheap), then a reduced E2.
9. **Guideline compliance:**
   - The paper meets the 2026 WIP rules: 4 pages, IEEEtran, anonymized, AI disclosure.
   - Open questions:
     - whether the AI-disclosure section conflicts with the double-blind rule to remove acknowledgements (ask the chairs)
     - the 2027 CFP details (page size, track list)
10. **Submit now?** **No, not as is.** The deadline is about 4.5 months away. Run E1 and E3, and a reduced E2 if possible, then revise and submit to the WIP track. If the mentor's Dec 15 date is a different, real deadline, the current version is the most defensible available, at about 61/100: borderline Weak Accept for WIP.

**Separate ratings:**
| Dimension | Rating |
|---|---|
| Manuscript quality | 7/10 |
| Scientific research quality | 5/10 |
| Submission readiness | 6/10 (WIP only) |

## Before submission (authors)
1. **Deadline:** confirm the deadline and track with the mentor (Dec 15 vs 30 Apr 2027), then re-check the 2027 CFP when it opens on 1 Feb 2027.
2. **AI disclosure:** confirm its wording, in particular the exact extent of AI use. Ask the chairs where it should go under double-blind review.
3. **Authors:** fill in the author block for the camera-ready version. Names, affiliations and order were not available and were not guessed. A placeholder is commented in `main.tex`.
4. **Formatting and integrity checks:** run IEEE PDF eXpress (the page size is US letter) and a plagiarism self-check. Do not post the paper on arXiv before the decision.
5. **Optional:** cite Nunez et al. as IEEE TMLCN once its DOI is confirmed; it was not verifiable online.
