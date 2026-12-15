# Level time test: "ratchet and clank" (stage two: existing parts only)

Wall clock, 30 Nov 2026, one agent in its own worktree. Times from `date +%T`. Both spellings ("ratchet and clank",
"rachet and clank") load the same record and level.

## Set-up cost (not making the level)

| Step | Start | End | Took |
|---|---|---|---|
| Read HANDOFF, brief, breakdown, layout picture, level record | 09:16:59 | 09:20 | 3 min |
| Configure + full compile of `engine/build` in the worktree (background, PC shared with four other agents' builds) | 09:17:18 | 09:51:02 | 34 min (phase 1 ran meanwhile) |
| Parity baseline before any data change | 09:45:41 | 09:47:29 | 2 min |

## Making the level

| Phase | Start | End | Took | Notes |
|---|---|---|---|---|
| 1 Game record from existing parts | 09:20 | 09:48 | 28 min | most of it reading how records, pieces, creatures and bosses are written (first time anyone did this); the record itself is a 40-line script |
| Engine fix to load a level record (kept apart, inside phase 1) | 09:27 | 09:29 | 2 min | `"level_file"` in `Game::prepare` (game.cpp `with_level_file`) |
| 2 Load in a sim: level builds, player on the ground at the start | 09:51:42 | 09:52:30 | 1 min | loaded first time; kit origin (bottom centre) and wall direction (yaw 0 along x) confirmed from the glb bounds |
| 3 Auto-player reaches the goal (record fixes only) | 09:52:30 | 09:58:40 | 6 min | five record fixes, see below; goal reached at 47.7 s of sim time |
| New sim check + pictures | 10:00 | 10:03 | 3 min | |

**Making the level, phases 1-3: about 38 minutes** (09:20 - 09:58:40), of which about 25 were reading engine code
that a second level would not need again. Set-up apart: about 37 minutes, almost all the compile.

## Record fixes in phase 3 (data only)

1. Every 2 m opening widened to 4 m (8 wall pieces out; the gate door at scale 2): the auto-player's 1 m path grid
   with 0.4 m body room sees a 2 m gap as shut.
2. Double jump off (no `"platformer"` key, the plain mover's one jump): with two jumps the auto-player climbed the
   2.6 m kit walls (and an `ore_tests` check holds that no library game has `"platformer"` yet).
3. The boss gets an arena (`bosses.gate_cairn.arena.radius` 7) and wakes by a trigger.
4. Arena 1, path 2 + arena 2 and the boss wake by `"triggers"` when the player enters their room: the shooting
   auto-player walks straight at a foe it cannot see (no path round walls), so foes next door held it at a wall.
5. Lighter foes (`combat.creatures` health 6-8, damage 2) and 30 player health: seven bone archers killed it 21 times.

## Result

- `--sim walk "ratchet and clank" 120 1` (and "rachet and clank"): the auto-player earns Scrap Heap (27.1 s), Gate
  Opener (33.1 s), Stop Cleared = the goal (43.7 s), Pot Breaker (59.7 s); no stuck spots logged.
- New `--sim checks` line (pieces_checks.cpp): the record loads its level from `level_file`, the plan names the
  gate lever, the auto-player reaches the goal.
- Pictures (engine `--sim pic ... hud`, silent): `level_time_test/1_start.png`, `2_enemies.png`, `3_boss.png`,
  `4_goal.png`.

# Round 2: the open-air island (layout v2 + traversal given)

The owner rejected the walled level; a traced open-air layout (`library/layouts/levels/ratchet_and_clank.v2.json`,
from `library/layouts/games/ratchet_and_clank.v2.json`) and the traversal base (`"traverse"`) were made by other
agents. Same worktree, same build. The old record file `ratchet_and_clank.json` is kept for comparison.

## Set-up cost

| Step | Start | End | Took |
|---|---|---|---|
| Merge traversal + layouts v2 branches, read traverse.h, the v2 record and sheet | 11:42:34 | 11:45 | 3 min |
| Merge breakables/spoils and sections branches (asked mid-round), resolve 5 conflicts (CMakeLists, sim.cpp, prompts.json, achievements.cpp, game.cpp) | 11:58 | 12:06 | 8 min |
| Builds of the merged tree (one stopped half way for the second merge) | 11:43 | 12:42:42 | about 50 min |

## Making the level

| Phase | Start | End | Took | Notes |
|---|---|---|---|---|
| 1 Record on the island (level_file v2, traverse, boss on the dais, swaps, achievements) | 11:45 | 11:55 | 10 min | a script, rerun after each regeneration |
| 2 First load in a sim | 12:42:50 | 12:43 | 1 min | loaded first time; player on the 0.4 m pad; reached the goal at 118.7 s but no creature was alive (see 3) |
| 3 Fixes until the auto-player crosses, fights and earns everything | 12:43 | 13:06 | 23 min | data, converter and engine fixes below |
| Converter fixes (inside phase 3) | 12:47 | 12:59 | about 8 min | |
| Engine fixes (inside phase 3) | 12:51 | 13:05 | about 12 min | |
| Pictures | 13:06 | 13:07:30 | 2 min | |

**Making the level, round 2: about 34 minutes** (10 + 1 + 23), of which about 20 went on converter and engine fixes
that the next open-air level will not need again. Set-up apart: about an hour, almost all merging and compiling.

## Fixes in round 2

Data (the v2 level record and the game record):
- Creatures woken by `"triggers"` 30 m from their drawn place (boss: 14 m from its dais): placed creatures more than
  56 m from the player are removed at once by the creature code (`Mobs` FAR_ = 56), and most of the island is further
  than that from the start, so none were alive.
- The three hangar-rim spawns moved 1 m inward (within the sheet's 1 m): at the rim the shooting auto-player aimed at a
  crawler it could neither hit nor reach for minutes.
- Bolt pull radius `combat.magnet` 3 -> 5: bolts dropped by the pool edge were 3 m away and out of reach.
- The sheet's 43 crates are the `"breakable"` containers (no extra ones); the start's three pots and Pot Breaker went
  (not on the sheet), Crate Breaker (10 crates) took its place; the lever achievement went (no lever on the island).
- The record is marked `"hand": true`.

Converter (`tools/layout_to_level.py`), so the next level comes out right:
1. A link ramp's high end goes where the floor actually steps up on the ramp's centre line (the 2 m cells), not at the
   drawn link point; two of the three ramps were half on the upper floor.
2. Every ramp sits 0.1 m above its foot floor (`RAMP_LIFT`), so its top ends just over the upper floor: the player's
   0.3 m round body meets the upper floor's edge while still on the ramp, and the mover steps only 0.09 m.
3. Bridge rail segments stop at a ramp's foot (one stood on the bridge ramp).
4. An output file marked `"hand": true` is not overwritten (levels.md); `triggers` and `traverse` are level keys the
   checker accepts.

Engine (small; listed for review):
1. `traverse.cpp` walk links up a ramp sample every 1/16 of the step, so a ramp's side edge counts as the ledge it is
   for the mover (4 samples let the planner walk onto a ramp from its side, where the mover stops).
2. `traverse.cpp` the route and the fight walk aim at the next cell, not two ahead, when either is on a ramp (no
   corner cut over a ramp's side).
3. `traverse.cpp` a creature knocked below the kill height dies.
4. `game.cpp` the stuck net's "step ahead" puts the body on that cell's own floor in open air (it used to put it
   0.5 m above its old height, inside a plateau's side, where it stayed).

## Result (round 2)

- `--sim walk "ratchet and clank" 300 1` (and "rachet and clank"): all six achievements (Bolt Collector 35 s, Gold
  Arsenal 54 s, Nanotech 60 s, Crate Breaker 75 s, Scrap Heap 100 s, Stop Cleared = the goal 169.6 s), boss down,
  0 falls, 2 stuck spots logged (a crate at the landing's drop edge, about 8 s; the hangar's north-west corner while
  shooting, about 20 s).
- Sim checks (pieces_checks.cpp): the island loads from its level_file, traverse on, the plan shows, the goal is
  reached with 0 falls; the spoils check (crates, vendor, achievements, robot looks, goal) passes on the island.
- Pictures `level_time_test/v2/`: 1_landing_pad, 2_outpost, 3_arch_pass, 4_bridge, 5_hangar_boss_wakes,
  6_hangar_goal. No high view of the whole island: the picture path has no free camera.

# Round 3: retint with existing models (the owner: "Yes, retint first")

Judged about 55 after round 2 (structure right, look wrong). Existing models and colours only, in the data: a layout
`"look"` block (colours, model swaps, water, cliffs) read by `tools/layout_to_level.py`, in both layout sources
(`library/layouts/games/ratchet_and_clank.v2.json`, `library/layouts/traced/ratchet_and_clank.json`); the level
record regenerated and the hand edits applied again (it is `"hand": true`).

| Step | Start | End | Took | Notes |
|---|---|---|---|---|
| Set-up: copy the free camera (`view`) into `--sim pic`, build | 14:17:28 | 14:19 | 2 min | from the maps branch, `pic()` only |
| Look up models, part names, how tints apply, the sky spec | 14:19 | 14:21 | 2 min | a tint multiplies each part's grey paint |
| Converter `look` support + the island's look | 14:21 | 14:24 | 3 min | |
| First overview; palette, cliff rock, water | 14:24 | 14:26 | 2 min | |
| Auto-player broken by the retint: find and fix | 14:26 | 14:34 | 8 min | bisect of the changes (below) |
| Checks restructured, pictures, side-by-side | 14:34 | 14:37 | 3 min | |

**Round 3: about 20 minutes**, of which 8 went on the auto-player (the swapped models moved where fights happen).

## What changed (wanted -> used)
- Ground: grey stone -> the same kit tiles tinted orange-tan `#c47a44`; under every ground tile a plain rock box
  `#6a2e1c` down to y -9 (drawn only), so plateau sides read as dark red-brown cliffs and the gaps under ledges close.
- Platforms, ramps, stairs: the ground colour. Bridge deck: grey `#8a8680` (bridge rooms keep their own colour).
- Rocks (rock_large), outcrops (cliff_face), the arch (dune_arch): orange and red-brown.
- Landing huts (mud_house): pink walls, red roofs.
- Houses: castle keeps -> house_small (violet walls, gold timbers, purple roofs). At 1.3x (the sheet's footprint) it
  boxed in the vendor and the run failed; at 1.0x the houses are smaller than drawn.
- Outpost tower: b_tower tinted violet. cottage_round (round, conical gold roof, nearer the domed tower) broke the
  auto-player's run (undoing only that swap restored all six achievements), so it is not used.
- Hangar: b_hangar purple roof, violet walls, near-black doors; its doors face +z, the approach; the goal arch and the
  exit moved into the doorway (106, 17), 3 m from the sheet's goal star, as asked.
- Bridge rails: wooden fence -> road_barrier (concrete, the same 2 m) tinted stone grey, its lamps dark.
- Pool: a blue sheet `#163a70` at y -3 (kit tiles, drawn only, nothing else on that plane; a fall still goes through).
- Sky: `#4a2a6a`, ambient `#c8b0d8`. The record's sky is one flat colour (plus fog); no gradient, moon or clouds. A
  moon model was tried and dropped: the draw distance is 120 m, so it sits close and reads as a box.
- Stuck spots, data fixes within the sheet's 1 m: the landing crate on the drop edge (31,117)->(30,117) and the bush
  beside it (25,121)->(25,120). The hangar's north-west corner spot did not recur on the final runs.

## Result (round 3)
- `--sim walk "ratchet and clank" 300` seeds 1, 2, 3 (the fixed level is the same on every seed: identical runs): all
  six achievements, the goal at 138.6 s, 0 falls, 1 knock-out, 4 wins; 2 stuck spots logged at (55,62) by the arch
  pass's pendulum and (122,7) on the hangar's east rim.
- Sim checks: the island loads from its level_file with traverse and shows its plan; the spoils run (achievements on,
  as in play) breaks crates, buys at the vendor, reaches the goal with 0 falls. The goal-only run without
  achievements fell once into the pool's notch (60,51) in a fight, so the crossing is checked with achievements on.
- Pictures `level_time_test/v3/`: 1_landing_pad, 2_outpost, 3_arch_pass, 4_bridge, 5_hangar_approach,
  6_hangar_goal_in_door, 7_overview, side_by_side (reference left). The overview cannot hold the whole island: the
  camera's far plane is 120 m and the island is about 150 m corner to corner; it shows the arch pass to the hangar.
