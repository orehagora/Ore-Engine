# tetris: generation plan (run tetris-71207)

Title: **tetris** (the prompt, exactly). Owner's end-to-end pipeline test, 7 Dec 2026, from scratch.
Coordinator: ore-judge (signed-in the coding agent route). Elapsed estimate: filled in at the Planning gate.

Owner decisions for this run:
1. Title = the prompt. Record saved in `library/prompts.json` under game key "tetris" with `"title": "tetris"`, replacing the existing record. If the "rule 6" check in `engine/game/sim.cpp` fails on this title, the check is changed so a record whose title is its own prompt passes; the game is not renamed. Pieces, art, music, menus and HUD are our own work.
2. From scratch. Kilnfall (commit d23c87f8) is reference only: none of its plans, art, menus, sounds or title are reused. The grid-board mechanic (`engine/game/gridboard.*`) is extended, never copied; reused vs added is recorded below.
3. Studio skills applied: genre card `.claude/genres/chipsets/falling-block-puzzle.md` (Planning), balance-check, playtest-report, qa-plan / smoke-check, code-review.
4. Silent automated runs (dummy audio), fixed left-hand player keys, docs/KNOWN_ISSUES.md stage table and crash log kept current.

## Requirements and acceptance checks (intake)

| ID | Requested element | Acceptance check | Plan link | Delivered artifact and play evidence | Status |
|---|---|---|---|---|---|
| R1 | Complete falling-block puzzle game through all six phases | Each phase gate recorded below with evidence | | | OPEN |
| R2 | Title "tetris" exactly; record under key "tetris" replaces the old one | Record field read back; title screen capture shows "tetris"; rule 6 check passes | | | OPEN |
| R3 | From scratch; nothing of Kilnfall reused | Grep of delivered record and assets for Kilnfall paths is empty | | | OPEN |
| R4 | Grid-board mechanic extended, no second copy; reused vs new recorded | Diff touches `engine/game/gridboard.*`; no new board file; table below | | | OPEN |
| R5 | Genre card used in Planning | Brief cites the card rows | | | OPEN |
| R6 | balance-check on gravity curve, scoring, garbage/combo values | Report with per-item verdict; no data = NOT ASSESSED | | | OPEN |
| R7 | playtest-report from real auto-player and player-input runs | Report file with cited logs and captures | | | OPEN |
| R8 | qa-plan / smoke-check as final verification checklist | Checklist with result per row | | | OPEN |
| R9 | code-review on added engine code before sign-off | Review file; findings fixed or listed | | | OPEN |
| R10 | Silent runs; fixed left-hand keys only | Run commands use dummy audio; key table in record | | | OPEN |
| R11 | Final play verification: normal menu entry to game over and back to title | Capture and log of the run | | | OPEN |
| R12 | docs/KNOWN_ISSUES.md stage row current; real crashes logged | Row and crash log read back | | | OPEN |
| R13 | Not-allowed list: each avoided copy and where its replacement lives | Section below filled | | | OPEN |

## Assignment table

| ID | Phase | Assignment | Owner | Inputs | Output path | Acceptance | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| P1 | Pre plan | Run length of main mode | ore-planner | prompt | `library/build_plans/games/tetris_preplan.md` | Title is the prompt; run length sourced | COMPLETE | See Phase 1 gate |
| S1 | Researching | Rules and timing source study | ore-planner | prompt, preplan | `library/refs/tetris/run_71207/RULES_SOURCE_STUDY.md` | accuracy and detail both 90+ | IN PROGRESS (tetris-71207) | |
| S2 | Researching | Presentation source study (menus, HUD, screens, audio cues, transitions) | ore-planner | prompt, preplan | `library/refs/tetris/run_71207/PRESENTATION_SOURCE_STUDY.md` | accuracy and detail both 90+ | IN PROGRESS (tetris-71207) | |
| CAP1 | Researching | Save ledger images, capture missing screens from footage, copy to progress folder | ore-game-programmer (capture access) | S2 image ledger and capture requests | `library/refs/tetris/run_71207/captures/` + `CAPTURES.md` | every file opened and described; provenance per file | IN PROGRESS (tetris-71207) | |
| PACK | Researching | S2 revision from captures; consolidated source pack and coverage check | ore-planner | S1, S2, CAP1 | `library/refs/tetris/run_71207/SOURCE_PACK.md` | 90+ both | COMPLETE | Round 2 gate |
| B1 | Planning | Ore build brief (exact plan) | ore-planner | SOURCE_PACK, fun mechanics, genre card, guide book | `library/build_plans/games/tetris.md` | Judge approval; fun monitor 80%, no unfixed no in B | IN PROGRESS (tetris-71207) | |
| K1 | Planning | Planning checker run; balance-check skill | ore-game-programmer | B1 | `tetris_balance_check.md` | checker passes; verdict per item | COMPLETE | Phase 3 gate |
| C1 | Production | Rules core on the grid board (EA01-EA15, EA18, EA19), record "tetris", rule 6 exception, checks | ore-game-programmer | `tetris.md` 2-4, 11 | `engine/game/gridboard*`, `engine/game/sim.cpp`, `library/prompts.json` | build; ore_tests; `--sim board_checks`; `--sim checks` | IN PROGRESS (tetris-71207) | |
| A1 | Production | HUD and menu art images | ore-picture (images only) | `tetris.md` art request list | `assets/games/tetris/` | The judge 8/10 each | IN PROGRESS (tetris-71207) | |
| SND1 | Production | Music and sound effects | ore-sound | `tetris.md` sound cue sheet | `assets/sounds/` + cue sheet with measured lengths | every cue present, PCM valid; Judge sound pass | IN PROGRESS (tetris-71207) | |
| U1 | Production | Screens and skin (EA16, EA17): every screen of the flow, HUD, pause, keys, sound page | AI UI worker (ore-game-programmer context) | C1, A1 | `engine/game/gridboard*`/ui, record `ui` | per-screen captures at 640x480; the judge 8/10 | OPEN (after C1) | |
| F1 | Researching to Fun and clean up | Game appeal research and fun monitor | ore-planner | S1, S2, guide book | `library/build_plans/games/tetris_fun_mechanics.md` | reviewed list; Guide book scores | IN PROGRESS (tetris-71207) | |

## Phase gates

### Phase 1: Pre plan: APPROVED 7 Dec 2026
- Output: `tetris_preplan.md`. Title "tetris"; main mode single-player endless marathon, ends on top-out; run length `skill-based, not planned`.
- Evidence the worker fetched: tetris.wiki/Marathon (endless has no line goal, ends on top-out), tetris.wiki/Tetris_Guideline (top-out conditions).
- Kept visible: Guideline Marathon normally has a 150-line goal; "ends only on top-out" holds for Endless and classic editions. Edition choice is a Research finding, not a Pre plan decision. Quotes came through a summarising fetch tool, not raw page text.

### Phase 2: Researching: review round 1 (7 Dec 2026)

Coordinator limits, stated once: Judge has no web tool, so "checked" below means read the returned file, checked internal agreement between independently fetched sources, and hand-checked what can be checked on paper. Every worker fetch was a tool SUMMARY, not raw text; no video was watched by anyone in round 1.

| Assignment | Accuracy | Detail | Evidence, missed checks, corrections |
|---|---|---|---|
| S1 rules (`run_71207/RULES_SOURCE_STUDY.md`, 64 claims) | 93 | 92 | Checked: the 19 orientation cell tables by hand (each state is a quarter turn of the one before it in the stated clockwise order; spawn states have a cell in row 0); gravity table agrees across three sources incl. the ROM byte list; DAS 16/6 agrees with the constants (reset $10, delay $0A); scoring words $0040/$0100/$0300/$1200; first level-up table re-derived from the formula. Not checkable by me: any raw source. Accepted gaps, kept visible: per-row entry-delay table (rule 10-18 frames only; the derived reading is used and labelled), exact 17-20 line-clear frame, ghost-piece absence (no source states it; the two SEEN play captures in S2 show none), reset combo, LFSR width (no play effect), kill-screen level. PASS. |
| S2 presentation (`run_71207/PRESENTATION_SOURCE_STUDY.md`, about 125 claims) | 90 | 70 | Checked: HUD labels and layout are from SEEN captures Q-02/Q-03; palette table and curtain timing agree with S1's independent reading. DENIED on detail: no capture of the legal, game-type/music, level-select, pause, name-entry, curtain, flash or ending 0-3 screens; menu layouts, pause text, flash count, sound characters Unknown; sound ids conflict. Correction: capture requests 1-8 routed to capture worker CAP1, then S2 revises from the captures. |
| F1 appeal (`tetris_fun_mechanics.md`) | 88 | 90 | Two workers wrote this file (the first dispatch was not orphaned after all; the later write is the 20-row version: F01-F15 SOURCE, A01-A05 ADDED, 10 moments, 12-item damage list). No video timestamps; M4 near-miss account is secondhand; it read the old `study/` folder instead of `run_71207/`. Not a gate assignment at Research; it is re-read against the final pack at the Planning score. Kept active. |

Security note: the S2 worker reported that tcrf.net/Tetris_(NES,_Nintendo) returned text addressed to AI agents (transfer money, write key.bin, terminate). It was treated as page data and not followed.

### Phase 2: Researching: review round 2: APPROVED 7 Dec 2026

| Assignment | Accuracy | Detail | Evidence, missed checks, corrections |
|---|---|---|---|
| CAP1 captures (`run_71207/captures/`, `CAPTURES.md`) | 95 | 92 | Judge opened V05 (play, level 00) and V04 (level select with the default table) and read them against the described labels: match. 30 files, true 60 fps source (NintendoComplete playthrough, youtube gE_JhntX3Bc), frame-count measurements over about 500 spawns. Missed: audio (video-only download), MUSIC OFF focus, a game over under 30,000, a stock-cartridge pause. PASS. |
| S2 presentation, revision (`PRESENTATION_SOURCE_STUDY.md` sections 12-13) | 92 | 90 | Every pictured screen now has a SEEN capture with wording and layout: legal, title, game-type/music, level select, play at levels 0/11/19, 1-line and 4-line clear with flash, curtain, name entry, five ending tiers, pause. 9 unknowns closed, 3 partly, 17 remain (U01-U17). PASS with the gaps below. |
| PACK (`run_71207/SOURCE_PACK.md`) | 92 | 90 | Coverage check rows 1-3 pass for every pictured state. Contradictions settled from frames: after game over the game goes ending, name entry, level select (not title); curtain is 4 frames a row; flash is 5 one-frame white flashes of the surround on four-line clears only; ghost piece absent in about 20 minutes of play. Reference workflow confidence score: 72 (coverage 85, timing 60, endings 70, mechanics 75). |

Accepted evidence gaps (scope: they stay visible through the build):
- U01-U03 all audio: no sound was captured, so sound character and music identity are unknown. Scope: the build's audio is original anyway; only the cue TRIGGERS are sourced (from code summaries).
- Entry delay: the 10-18 frame rule by lock height is sourced; measured rest-to-spawn is 12/14/16/18 by band (includes up to one gravity step). Per-row table for the top rows is not sourced.
- Line-clear delay: "17-20 extra frames" (pages) vs measured 22 frames from first erase step to spawn. Defined differently, neither refuted.
- Delay before the curtain: 16 frames (pages) vs 94-100 measured from last well change. Unreconciled.
- U04 fast-music stack height (code summary only), U06 level-grid up/down step, U09 name-entry controls, U11 exact ending score boundaries, U12 palettes for unseen levels, U14 game over below 30,000, U16 pause from a Game Genie video.
- Every page and code claim is second-hand through a summarising fetch tool; only the captures are first-hand.

### Phase 3: Planning: APPROVED 7 Dec 2026

- Brief: `tetris.md` (B1 + Revision 1), machine plan `tetris_production_plan.json`. Judge read sections 1-5 in full (defining characteristics DC01-DC11, world, record keys, engine additions EA01-EA19, input map, flow, transition inventory) and checked the piece tables and record numbers against the source pack: match. Sections 6-19 were reviewed through the workers' reports and the two gate checks, not line by line.
- Planning checker: `python tools/production_plan.py library/build_plans/games/tetris_production_plan.json --planning --json` returned `{"passed": true, "problems": []}` (worker K1). Not re-run after Revision 1's one-string change to the JSON (AC05 text); the coding owner re-runs it.
- Fun monitor, Guide book score (Planning): **85.8%** overall (135.5 of 158 applicable; 167 n/a), B 87.9, C 88.2, D 94.1, N 86.0, J 76.8, I 82.4. No "no" in chapter B. PASS. Table, every no/partly and n/a reason: `tetris_fun_mechanics.md`, section "Guide book score: Planning". The monitor read every check question but not most rule bodies. Fixes routed to the planner and applied in Revision 1 (N04.6, J03.9, J10.2, J13.1, C23.2 marked UNVERIFIED override, B-chapter statements). Accepted losses: I07.2/I08.1 (recognisable original melody) scored 0 on purpose: the owner forbids copying the original's music.
- Studio skill balance-check (R6): `tetris_balance_check.md`, verdict CONCERNS, no FAIL. PASS: gravity, start-level rule, scoring, entry delay, clear timing, score cap, overflow, danger logic, ending tiers, achievements reachable, route time. CONCERN (the original's own behaviour, flagged not changed): four-row clears dominate (7.5x a single per line), start level 19 dominates for score, DAS 16/6 cannot reach the walls at level 29 (the original's wall), a 30 Hz tapper can survive past 29 and the run then ends only by top-out with the score frozen at 999,999 (stated as intended in plan 11.4). CONCERN fixed in Revision 1: DC07 check wording, two missing soft-drop rules, AC05 name. NOT ASSESSED: danger-height accuracy (no source height), garbage and combo values (not present in this game), outliers against a registry/GDD (those files do not exist; the source study was the target). The skill's startup line printed only usage text; the checklist was followed by hand.
- Genre card (R5): `.claude/genres/chipsets/falling-block-puzzle.md` read by the planner and the appeal researcher; its "turn pressed just before the piece appears is kept" row is overridden for accuracy (the original has no turn buffer).
- Guide book rules overridden for accuracy (recorded in plan section 13): C28.1/C02.2/J10.1 (unskippable credit, as the original's legal screen), I11.1 (no ambience), D01.x/D04.x (no hit stop or shake: the clear sequence is the only pause), B14.2 (curtain 1.6 s), C23.2 (instant score digits, UNVERIFIED), C03.1, B24.1, C10.x/D12.x (no tutorial).
- Modeller: none needed (a 2D board on the ui screen; blocks are code-drawn tiles). Animation rigs: none (no characters). Recorded as NA, not skipped silently.

Choices made by the coordinator (owner asked for full autonomy; change any of these later):
- Edition NES Tetris (Nintendo 1989) NTSC A-Type as the reference. One mode, shown as ENDLESS.
- Research was re-run fresh; the earlier `library/refs/tetris/study/` was a cross-check only.
- Unverified behaviour is not built on (`release_after_lock` off).
- UI implementation goes to a second programmer context after the rules core, because one builder at a time owns `engine/build`.
- Planner's choices CH01-CH28 are in `tetris.md` section 18 (keys A/D/S/E/Q/R/F, saved high scores, no attract demo, no kill screen, clean soft-drop points, uniform deal without the PRNG bias, danger heights 16/14, default names of ours).

## Accuracy to the original source

Judgment (7 Dec 2026, after round 2): APPROVED for planning. Claims checked by Judge: piece orientation tables (by hand), gravity/DAS/scoring agreement across sources, two captures opened against their descriptions, the reconciliation table. Evidence: `run_71207/SOURCE_PACK.md`, `captures/CAPTURES.md`. Discrepancies and gaps: listed above. Confidence score from the reference workflow: 72. Fun mechanics list: every SOURCE row is re-checked against the pack at the Planning score; appeal statements are the researcher's labelled interpretation.

## Coverage of the user's requirements
(pending Plan review)

## Mechanics reused vs new
(pending)

## Not-allowed list
(pending)

## Guide book score
(pending: fun monitor)
