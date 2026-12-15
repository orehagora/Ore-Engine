# platform fighter: generation plan (Judge's ledger)

Prompt and title for briefs: **platform fighter**. Display title (owner asked for its own): chosen in Planning.
Run id: **pf-71207** (7 Dec 2026). Coordinator: ore-judge. Route: signed-in the coding agent (subagent of the main session).
Pre plan: [platform_fighter_preplan.md](platform_fighter_preplan.md), one stock match vs AI, about 6 min (4-8).

Elapsed estimate (prompt to playable, minutes; estimate): research 15, planning 20, coding 60 (one builder in
`engine/build`, on the critical path), art/sound 40 (parallel with coding), stitching 30, fun and clean up 25.
Critical path about 150 min; over the 60 min target because the mechanics are new C++ and need a full build per round.

## Requirements (coverage of the owner's request)

| # | Requested element | Acceptance check | Plan link | Delivered / evidence | Status |
|---|---|---|---|---|---|
| R1 | Percent damage | a hit raises a shown % and never kills by itself | | | open |
| R2 | Knockback grows with percent | same move launches further at 100% than at 0% (sim check with numbers) | | | open |
| R3 | Ring-outs off a floating stage | crossing a blast line (side, top, bottom) loses a stock; stage floats with a drop under it | | | open |
| R4 | Ledges | an off-stage fighter can grab the stage edge and get back up | | | open |
| R5 | Stocks | each fighter has N stocks, respawn with brief protection, last with stocks wins | | | open |
| R6 | Character select | a roster screen picks the human's fighter before the match; AI seats pick theirs | | | open |
| R7 | AI opponents, every other seat AI | no second-seat human input anywhere; AI fights, recovers to the stage, the auto-player can play the human seat | | | open |
| R8 | Original names, characters, stages, look | not-allowed list: each avoided copy and where its replacement lives | | | open |
| R9 | Genre feel | fun monitor's Guide book score passes (80%, no unfixed no in B) at Planning and Stitching | | | open |
| R10 | Reuse mechanics, extend, no second copy | new behaviour lives in the existing `versus` / `percent_damage` code paths; report lists new vs reused | | | open |
| R11 | Record in `library/prompts.json`, game key "platform fighter", prompt "platform fighter", "genre" reads as a platform fighter, own "title" | read the record back | | | open |
| R12 | Do not edit `engine/core/library.cpp`, `library/genres.json`, `library/title_scenarios.json` | diff shows none of the three touched by this run | | | open |

## Assignments

For each new fighter, first enter its name or visual description in [scripts/New Fighter.cmd](../../../scripts/New%20Fighter.cmd). Save and review the generated PS1 splash before assigning its model, rig or roster card. The [fighter splash preset](../../../assets/games/smash_bros_ultimate/roster_portraits/splash_preset.json) fixes the lighting, smooth low-poly shading, camera framing and blue-striped backdrop. Carry the exact prompt and saved source image into the fighter's modeling brief.

| ID | Phase | Work | Owner | Inputs | Output | Acceptance | Status | Evidence |
|---|---|---|---|---|---|---|---|---|
| P1 | Pre plan | run length | ore-planner | prompt | platform_fighter_preplan.md | title, mode, run length with source | COMPLETE | 6 min (4-8), `library/title_playtimes.json` rivals_of_aether (HowLongToBeat source in that row). Approved by AI model Dec 2026 |
| S1 | Researching | genre rules and numbers: damage, knockback, hitstun, launch angles, DI, ledges, recovery, blast zones, stocks, movement | ore-planner A | repo refs, web | `library/refs/platform_fighter/study/MECHANICS_STUDY.md` | accuracy >= 90, detail >= 90 | COMPLETE | 93 / 90 after revision 1 (Research scores) |
| S2 | Researching | structure and presentation: menu flow, character select, HUD, stage proportions, roster archetypes, CPU behaviour, sound cue kinds; plus engine facts (what `versus`, `percent_damage`, UI screens already do) | ore-planner B | repo refs, engine headers, web | `.../study/PRESENTATION_STUDY.md`, `.../study/ENGINE_FACTS.md` | accuracy >= 90, detail >= 90 | COMPLETE | 94 / 90 (Research scores) |
| B1 | Planning | the Ore build brief (exact plan) | ore-planner (plan writer) | S1, S2, F1, Judge's decisions below | `library/build_plans/games/platform_fighter.md` | Judge approves; fun monitor Planning score >= 80%, no unfixed no in B | IN PROGRESS (pf-71207) | |

## Judge's decisions for the plan (7 Dec 2026)

- **One implementation.** The match is the existing `versus` base with a new rule set switched on by a record key inside `"versus"` (working name `"platform"`): percent in place of health, knockback from percent and weight, stocks, a blast box, soft platforms, ledges, air jump, shield/dodge. Percent and knockback numbers reuse the `percent_damage` idea; ledge, air jump and variable jump reuse the platformer / `air_jump` units where their code can be called for a versus fighter; no second copy of any of them. Old `versus` records keep playing unchanged.
- **Seats.** Human in seat 1 against one AI fighter (1v1). `Versus` is hard-coded to two fighters (`f[2]`); 3-4 fighter free-for-all is recorded as wanted, not built, unless the coding owner finds it cheap.
- **Stocks 3**, no timer shown under 8:00 (a match is about 6 minutes).
- **Roster 4** original fighters on four archetypes (all-rounder, heavy, fast light, zoner). Existing Ore actor bases with run-time tints and parts are matched first (owner rule: compose base + modifiers); new models only for gaps.
- **Stages 2** as data (three soft platforms; flat), one floating-island model kit.
- **Keys** inside the fixed left-hand set; every other seat AI; the auto-player can play the human seat.
| F1 | Researching to end | game appeal / fun monitor | ore-planner (appeal) | S1, S2, guide book | `platform_fighter_fun_mechanics.md`, Guide book score here | list reviewed; scores at both gates | IN PROGRESS (pf-71207) | |

## Source accuracy judgment

Judge, 7 Dec 2026 (run pf-71207). This is an original game, so the sources set the genre's feel, not content to copy.
Claims checked by Judge against the study text and its own knowledge of the published values (Judge has no web tool;
no page was re-fetched by Judge): Melee knockback formula, launch speed 0.03 x KB and decay 0.051, hitstun 0.4 x KB,
hitlag floor(d/3+3), weights (117/104/100/87/75/60), Fox walk 1.6 / run 2.2 / fall 2.8 / gravity 0.23, Battlefield 136.8
wide, blast 224 side / 200 top / 108.8 bottom, platforms 27.2 and 54.4, Melee shield 60 HP, respawn 2 s protection. All
agree. Engine facts: the `versus.h` header read by Judge agrees with ENGINE_FACTS section 1 (f[2], ring_out, events);
the stale U I J K L comment was caught by S2. Not checked by Judge: Rivals of Aether and Brawlhalla formulas, Ultimate
frame data in section 10 (taken from the researcher's citations). Reference confidence: 85/100 for Smash numbers, 60 for
RoA/BH.

Accepted evidence gaps (scope: tuning starts from generated values, labelled in the plan): per-option ledge get-up frame
counts; per-move knockback/growth/angle; a game-model character height (a lore height of 11.2 units is the proxy);
RoA and BH menus, HUD, stage sizes and CPU behaviour; no cue was listened to; no footage or captures were taken (no
copyrighted images saved, by design).

## Research scores

| Assignment | Rev | Accuracy | Detail | Evidence / missed / corrections | Decision |
|---|---|---|---|---|---|
| S1 MECHANICS_STUDY.md | 0 | 93 | 87 | about 150 web-cited rows, formulas match; missed: per-move frame data, ledge get-up frames, unit scale (memory or Unknown) | returned |
| S1 | 1 | 93 | 90 | section 10 adds Mario (Ultimate) frame data for 15 moves, ledge intangibility, 1 unit about 0.1 m and height ratios; still Unknown: per-option get-up frames, per-move KB (accepted gaps) | PASS |
| S2 PRESENTATION_STUDY.md + ENGINE_FACTS.md | 0 | 94 | 90 | every claim tagged W/M/Unknown; engine facts carry file:line; missed: RoA/BH screens (pages blocked; accepted gap) | PASS |
| F1 fun mechanics list (researching part) | 0 | n/a | n/a | 14 moments, 20 rows (11 must, 8 should, 1 nice). Corrections for the Planning pass: the match is 3 stocks, not 1 (rows 10, 11 and the header); URLs were not fetched (labelled) | reviewed, corrections sent with the Planning scoring pass |

## Guide book score

(pending)

## Not-allowed list

(pending)
