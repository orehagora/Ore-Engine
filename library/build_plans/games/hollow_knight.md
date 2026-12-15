# hollow knight: generation plan

Run `hollow-knight-81208`, directed by Judge (generation lead, started by the main session 8 Dec 2026). The title is `hollow knight`, exactly as typed. One game, one mode: the single-player campaign. Third title of `library/matching/PLAN.md`.

**Hard limit while the valorant run is active:** no job that edits `engine/`, builds, or runs OreEngine / ore_game / ore_tests (model captures in Ore included). Those rows are QUEUED (engine tree) until the main session says the tree is free. Files owned by the valorant run are not touched. Shared registries are appended to only (re-read before each write, own entries only).

Judge has no shell and no clock in this run: scores from scripts are run by workers, and progress lines are written at every dispatch and every return (well inside 30 minutes of each other while workers are active).

## Requirements (coverage of the request)

| # | Requested | Acceptance check | Covered by | Status |
|---|---|---|---|---|
| R1 | Six phases in order from Pre plan | Each phase has a gate line below before the next starts | this file | open |
| R2 | Title kept exactly; one mode; names one character off the original; no "kiln" | Title string `hollow knight` on every brief; not-allowed list kept | Not-allowed list below | open |
| R3 | Matcher run at 100 (fun 80) | `score.py hollow_knight` output | K1, MA1 | open |
| R4 | Layouts from an image-model sheet, then traced; smooth walls, seamless textures | Sheet files exist before any trace job | L1, C3 | open |
| R5 | Characters = base presets + run-time modifiers; missing things in `library/catalog/wanted.json` | Roster file; wanted entries | RO1 | open |
| R6 | Keys from the fixed left-hand set; any second seat AI | Key table in the plan | MA1, C1 | open |
| R7 | Mechanics exist once, extended | Each planned mechanic mapped to a `library/mechanics.json` id or `new:` | MA1, C1 | open |
| R8 | Fun monitor: Guide book score 80%, no unfixed no in B | Guide book score section | FM1 | open |
| R9 | Playable = all mechanics + completable game (after phase 6 only) | Auto-player menu to ending | C4, F1 (engine tree) | open |

## Jobs

| Job | Phase | Owner | Input | Output | Done when | Status |
|---|---|---|---|---|---|---|
| PP1 pre plan | 1 | ore-planner | prompt | `library/build_plans/games/hollow_knight_preplan.md` | title, main mode, run length with source | COMPLETE: approved by Judge, about 27 h main story (second-hand: HowLongToBeat refused the read; svg.com article of 3 May 2021 quotes it), completionist 65.15 h stored |
| RS-A world research | 2 | ore-planner | web sources | `work/hollow_knight/research/world.md` | areas, links, gates, order, benches, stations, NPCs, shops, map system, menus, HUD, transitions, endings, achievements; each claim cited | IN PROGRESS (hollow-knight-81208) |
| RS-B mechanics and actors research | 2 | ore-planner | web sources | `work/hollow_knight/research/mechanics_actors.md` | player moves with numbers, charms, spells, items, every enemy and boss with behaviour and animations, sound facts; each claim cited | IN PROGRESS (hollow-knight-81208) |
| FM1 appeal researcher / fun monitor | 2-6 | ore-planner | web sources, guide book, each batch | `work/hollow_knight/research/appeal.md`, later the Guide book score here | Fun mechanics list with cited moments; Planning and Stitching scores | IN PROGRESS (hollow-knight-81208) |
| CAP1 direct captures | 2 | general worker (opus) | published source images | `work/hollow_knight/research/captures/` + `LEDGER.md` | menu, HUD, inventory, map, areas, actors saved unedited with provenance; gaps listed | IN PROGRESS (hollow-knight-81208) |

## Progress log (run hollow-knight-81208)
- 8 Dec 2026, start: read AGENTS.md, docs/PLAN_FAST_GAMES.md (to line 645), matching PLAN/MATCHER/LESSONS, the valorant match build plan, and what is stored for this title (`library/titles/games/hollow_knight.md` breakdown, `library/mechanic_needs/games/hollow_knight.json`, `library/layouts/games/hollow_knight.json`, playtime entry in `library/title_playtimes.json`). The three valorant-build lessons are already in LESSONS.md (lines "valorant build" x3); nothing added.
- 8 Dec 2026, step 2: PP1 returned and approved (phase 1 gate passed): `hollow_knight_preplan.md`, run length about 27 h main story, source second-hand and labelled so. Phase 2 opened: RS-A, RS-B, FM1 and CAP1 dispatched together.

## Judgments
(Judge records each part's score, evidence and corrections here.)

## Not-allowed list
(Each avoided copy and where its replacement lives.)

## Choices made by Judge
- The stored breakdown's section 7 (rename everything to new words: "blade", "spirit", "coin") is superseded by the owner's later rule (one character changed per original name, never a different word). This run follows the later rule.

## Queued for the engine tree
(Nothing may start here until the main session frees the tree.)
