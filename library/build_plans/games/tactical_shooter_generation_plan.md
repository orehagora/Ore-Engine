# tactical shooter: generation plan (Judge's ledger)

Prompt and title for briefs: **tactical shooter**. Display title (original, owner can rename at review): chosen in Planning.
Run id: **ts-71207** (7 Dec 2026). Coordinator: ore-judge. Route: signed-in the coding agent (subagent of the main session).
Record key: `tactical shooter` in `library/prompts.json` (re-keyed from `valorant`; see C2).
Supersedes [valorant_generation_plan.md](valorant_generation_plan.md) (run 50764-39322843, blocked in planning, never produced).

Elapsed estimate: pending (filled at brief approval).

## Owner decisions (7 Dec 2026, relayed by the main session)

- An ORIGINAL tactical shooter, not a copy. The "make it exactly / close to the original" fidelity rule does not apply.
- Nothing from Valorant, Counter-Strike, Rainbow Six, CoD or Battlefield: no map layout, map name, agent, ability or
  signature callout set. Generic genre words (A/B/C site, Mid, Long, Short, Heaven, Window, Link, Lobby, Spawn) are fine.
- Each map layout starts from a NEW Picture Maker sheet for an original layout. The earlier Picture Maker sheet that copied a
  Valorant map (Haven) was declined and is not used.
- Start from the existing build (`library/games/valorant-a86a29a4.json`, `engine/game/tactical.*`): extend, never a second copy.
- Every prompt meaning "tactical shooter" loads this game: the plain words plus call of duty, cod, battlefield,
  counter strike, counter-strike, csgo, cs2, rainbow six, valorant.
- Full game scope: every mode, all maps, menus, HUD, achievements, verified from the normal menu entry to the end of a match.
- Second seats always AI. Fixed left-hand keys. Silent automated runs.

## Requirements (coverage of the owner's request)

| # | Requested element | Acceptance check | Plan link | Delivered / evidence | Status |
|---|---|---|---|---|---|
| R1 | An original tactical shooter with its own title and record | record read back: key `tactical shooter`, own `title`, no other game's name in any shown string | | | open |
| R2 | Reroute: each of the ten words loads this game | test in `engine/tests` passes for: tactical shooter, call of duty, cod, battlefield, counter strike, counter-strike, csgo, cs2, rainbow six, valorant | C2 | | open |
| R3 | `game_name` never shows another game's name | same test: for each word the shown name is the record's title | C2 | | open |
| R4 | Every mode of the game | each planned mode entered from the menu and played to its end in Ore | | | open |
| R5 | All maps, each from a new Picture Maker layout sheet | per map: sheet path, traced level file, tactical map checks pass | | | open |
| R6 | Menus and HUD | per-screen review at 640 x 480, every label read | | | open |
| R7 | Achievements | every planned achievement earned on its route | | | open |
| R8 | Verified menu entry to the end of a match | normal-entry run in Ore, silent (dummy audio) | | | open |
| R9 | Mechanics extended, no second copy | coding reports list new vs reused; diff has no duplicate of an existing mechanic | | | open |
| R10 | Second seats AI; fixed left-hand keys | no second-seat input; keys inside QWERT ASDFG ZXCVB 1-5 + left Shift/Alt/Ctrl | | | open |
| R11 | Not-allowed list | each avoided copy and where its replacement lives, in this file | | | open |
| R12 | Genre feel | fun monitor's Guide book score passes at Planning and Stitching | F1 | | open |
| R13 | docs/KNOWN_ISSUES.md stage table and work lists marked; crashes logged | rows read back | | | open |

## Assignments

| ID | Phase | Work | Owner | Inputs | Output | Acceptance | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| P1 | Pre plan | run length of the main mode | ore-planner | prompt, `library/title_playtimes.json`, `library/titles/PLAYTIME_TARGETS.md` | `tactical_shooter_preplan.md` | title, mode, run length with source | COMPLETE | one standard match about 35 min (30-40), `library/title_playtimes.json` line 8266; short match 12-15 min listed apart. Local files only, wiki not re-opened. Approved by AI model Dec 2026 |
| S1 | Researching | genre rules and numbers (generic, across the genre): rounds, clocks, economy, damage by zone and armour, accuracy by movement state, objective item flow, ability kinds, bot behaviour, modes the genre ships | ore-planner A | web, `library/titles/games/valorant.md` and `counter_strike.md` as leads only | `library/refs/tactical_shooter/study/MECHANICS_STUDY.md` | accuracy >= 90, detail >= 90 | IN PROGRESS (ts-71207) | |
| S2 | Researching | engine facts: what `engine/game/tactical.*`, the hub, the record, the levels, HUD, achievements and checks already do; every name, layout or kit in the existing build traceable to a named game; presentation facts of the genre (menu flow, HUD, loading) | ore-planner B | engine source, records, level files, web | `library/refs/tactical_shooter/study/ENGINE_FACTS.md`, `.../PRESENTATION_STUDY.md` | accuracy >= 90, detail >= 90 | IN PROGRESS (ts-71207) | |
| F1 | Researching to end | game appeal / fun monitor | ore-planner (appeal) | S1, S2, guide book, `library/titles/EXTRA_FUN_MECHANICS.md` | `tactical_shooter_fun_mechanics.md`, Guide book score here | list reviewed; scores at both gates | IN PROGRESS (ts-71207) | |

## Source accuracy judgment

(pending)

## Research scores

(pending)

## Guide book score

(pending)

## Not-allowed list

(pending)
