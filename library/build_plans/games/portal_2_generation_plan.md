# portal 2 · generation plan (run 39348-40967578)

Coordinator: Judge. Started 4 Dec 2026, about 19:39 (first worker timestamp). Phase file: `work/auto-generation/39348-40967578.phase` = `planning`.

**This file was rewritten from the coordinator's session.** The first copy, `portal_2_fun_mechanics.md` beside it and `work/auto-generation/asset-requests.md` were found missing from disk when the solo study returned. The coordinator did not delete them and the cause is unknown. The two study files under `library/refs/portal_2_clean/study/` were not affected.

**Elapsed estimate (estimate, not measured):** planning 45 min, coding 60 and modelling 60 in parallel, sound 30 in parallel, assembly and verification 60. About 165 min prompt-to-playable, over the 60-minute target. Actual: planning is blocked, see gate status.

## Intake

- Prompt: `game_prompt: "portal 2"`. Display title everywhere: **portal 2**.
- Named existing title, no narrower scope: full released game. Single Player (62 map loads), co-op with Art Therapy (50 loads, AI partner in the second seat), 19 motion-control chambers.
- Fresh plan per the intake rule. Inputs reused: recordings, captures and ledgers under `library/refs/portal_2_clean` and `library/refs/portal_2_source`. The earlier shipped campaign (`tools/portal2`, 284/284 stages) is an existing Ore asset to check at integration, not the plan.
- Carried risk: Picture Maker Sol declined same-flow campaign production three times in the earlier checkpoint.

## Requirement coverage (judgment 2)

| # | Requested element | Acceptance check | Plan document / assignment | Delivered artifact and Ore evidence | Status |
|---|---|---|---|---|---|
| U1 | The game `portal 2`, full released scope | Every mode's route playable from menu to ending | R1, R2b; build brief B1 (not started) | | Open |
| U2 | Exact title **portal 2** and saved main menu | Game box shows title and saved menu; New Game starts the route | R2b section C; Picture Maker UI (blocked) | | Open |
| U3 | Source order of chambers, puzzles, mechanic introductions, scene beats | Per-map input run plus matched source/Ore views | R1, R2b | | Open |
| U4 | Original meshes, materials, fresh dialogue with audio and captions | Model reviews; every cue auditioned | Modelling, sound (not started) | | Open |
| U5 | HUD, menus, loading transitions in PS1 style | Per-screen review at smallest viewport; transition captures | R2b section C; Picture Maker UI (blocked) | | Open |
| U6 | Achievements earnable on route | Each unlocked in play | B1 (not started) | | Open |
| U7 | Second seat is AI | Co-op completes with AI partner | B1 (not started) | | Open |
| U8 | Fun mechanics list implemented and checked in play | Each accepted entry passes its check | R3 | | Open |

User exception on record: documented gaps in unseen geometry are accepted (CHECKPOINTS.md), scope: rooms known only from recorded views.

## Assignment table

| ID | Owner | Output | Accuracy | Detail | Status |
|---|---|---|---:|---:|---|
| R1 | ore-planner, solo source study | `library/refs/portal_2_clean/study/SOLO_STUDY.md` | 92 | 62 | Returned, detail failed; revision needs frames |
| R2 | ore-picture, co-op/motion/UI/animation study | (none) | | | Not run: `python -B tools/ore_worker.py` denied by permissions |
| R2b | ore-planner, same coverage reassigned | `library/refs/portal_2_clean/study/COOP_UI_STUDY.md` | 93 | 55 | Returned, detail failed; revision needs frames |
| R3 | ore-planner, game appeal | `portal_2_fun_mechanics.md` (30 rows, file now missing from disk) | 92 | 70 | Batch 1 returned, detail failed; file must be restored or redone in batch 2 |
| C1 | ore-game-programmer, frame capture | `library/refs/portal_2_clean/study/captures/` | | | Not run: ffmpeg/ffprobe denied in Bash; 0 of 18 requests answered |
| X1 | ore-picture, cross-review of R1 and R2b | | | | Pending the Picture Maker permission |
| R4 | ore-planner, consolidation and coverage check | | | | Waiting on R1, R2b revisions |
| B1 | ore-planner, build brief and production_plan.json | | | | Waiting on R4 |

## Review log

**R2 (Picture Maker), 19:39.** Dispatch denied by the permission system. Nothing produced, unscored. Not worked around; coverage reassigned to ore-planner as R2b. Picture Maker cross-review and all later Picture Maker UI and image work remain blocked.

**R3 batch 1, accuracy 92, detail 70.** Checked 16 citations: 7 quoted lines in `mechanics/map-mechanics.csv` (rows 3, 14, 18, 42, 49, 71, 106), 5 rule quotes in `mechanics/README.md`, scene IDs and time ranges SP-05, SP-10, SP-14, SP-42, SP-48, SP-50 to SP-53 in `scenes/SOLO.md`. All matched; interpretation labelled. Not checked: footage, co-op scene IDs, capture files, catalogue names. Detail failures: no attributed player reaction (web search denied), 22 rows with Unknown response timing, F29 and F30 thin, F02 (shot rejection) and F22 (death/respawn) without an observed moment. Corrections: fill timings from the two studies, add attributed reactions, rework F29/F30, captures for F02/F22, swap in Ore asset IDs after B1.

**R2b, accuracy 93, detail 55.** Checked: `portal_2_source/coop_review/coop_508.000s.png` opened and matches the Hub description (STEPS TAKEN board, 374 and 407, "01 TEAM BUILDING", door pictogram, split screen); frames 451, 535, 641, 660 exist; `scenes/fixed-sequences.csv` C01 to C03 match; the quoted `inventory/MAPS.md` row 68 is correct. Not checked: guide text behind the discrepancies, loads 66 to 111, sections C, D, B line by line, footage. Detail failures (worker confidence 50): no per-chamber windows for 39 base chambers, no dimensions, transfers X2, X6, X10, X12, X14 to X16 unseen, animation and motion rows mostly Unknown. 18 capture requests in the study's table (a).

**C1, frame capture.** ffmpeg and ffprobe exist; Bash denied for both. Nothing written, unscored, not retried.

**R1, accuracy 92, detail 62.** Load 0, 62 loads and the ending present (82 headings) in the nine-item format; load 11 read in full with citations per item. Confirmed on the pack side: `inventory/MAPS.md` row 40 "timed switches", `inventory/ASSETS.md` Oracle Turret "Chapter 3", `portal_2_source/WALKTHROUGHS.md` Chapter 7 at 7,522 s. Not checked: guide text behind the discrepancies, the worker's 13 frames, the other 61 loads line by line, footage, `sp_a5_credits`, the `sp_a3_02` omission. Detail failures (worker confidence 58: area 80, timing 35, scenes 60, mechanics 55): dimensions and overheads Unknown in every load, most map changes not frame-confirmed, voice onsets Unknown, about 125 steps Unknown. 12 capture requests in the study's section (a).

## Planning gate status

**Not passed.** No assignment reaches 90 on detail; X1, C1, R4, B1 have not run; no build brief; the planning checker has not run. The phase file stays `planning` and production is not dispatched. Re-dispatching researchers without frames or web access would repeat guide-only evidence, so revisions wait on the blockers below.

| # | Blocked | Reason | What to supply |
|---|---|---|---|
| 1 | Picture Maker cross-review, all HUD/menu work, PS1 production images | `python -B tools/ore_worker.py` denied for ore-picture | Allow it, or name another route |
| 2 | 30 capture requests (18 co-op/UI, 12 solo) | `ffmpeg`/`ffprobe` denied in Bash | Allow them on `work/portal-2-research/*.mkv`, output to `library/refs/portal_2_clean/study/captures/` |
| 3 | Attributed player reactions; web sources for both studies | WebSearch/WebFetch denied for ore-planner | Allow web access, or accept as Unknown |
| 4 | Co-op overheads, hub map ID, pause menu, invite flow, achievement toast | Needs noclip views and a live game copy | Supply the views, or accept as gaps |
| 5 | Plan, Fun mechanics list and request file vanished from disk mid-run | Cause unknown | Say whether another process cleans these folders |

## Source accuracy (judgment 1)

**Not approved.** Checked so far: 16 Fun mechanics citations, 1 co-op frame opened plus 4 frame paths and 3 timing rows, 3 solo discrepancy quotes; all supported by the pack. No one in this run has opened the footage itself. Reference workflow confidence (worker-reported): solo 58, co-op/UI 50. Pack errors reported by the studies, for R4 to reconcile: MAPS rows 40, 68, 86; the SP-23 hallway anchor; the Oracle Turret chapter; the Radio row; the gesture row in `mechanic-index.csv`; Chapter 7 at 7,517 vs 7,522 s. Unresolved: hub map ID, `sp_a3_02`, the finale countdown identity, where `sp_a4_finale4` ends.
