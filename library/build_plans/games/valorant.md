# Build plan: Valorant (2020, the five against five bomb mode, single player with nine AI)

Planning document for the owner. Made by `tools/build_plan.py make valorant` from `library/titles/games/valorant.md`; regenerate after the breakdown or the library changes. Every hour figure is a guess. Hand-checked: yes, planning agents, 30 Nov 2026.

**Hand note:** Already built as the tactical shooter Ember Court (`engine/game/tactical.*`, record `valorant`). Places now come from the deepened unit table: the breakdown's unit 1 is the original's city-street map with two sites (the training range is unit 0). OUR maps for this game are different: a brickworks yard and a frozen pier, both built from the arena kit's existing level pieces, so the city street kit listed below is the original's place, not a gap in our build. Unit 1 is one map played as a short match. The slots without a model in section 5 are mostly agents and bots, which use people bodies (`h_*`), so the model count is overstated. 'valorant with toys' is a look change on this record; 'Minecraft in valorant' needs the match shell in the block sandbox (HANDOFF), listed under minecraft.

## 1. Kind of world and the unit

- Kind of world: **tactical arena** (layout archetype `team_objective_map`). Runs as: **tactical**.
- The breakdown's own base line: none given.
- Share of section 8 rows at 80 or more (the file's own count): 6%.
- Unit: **map (the breakdown's unit 1 is a round)**; the breakdown states no count.
- Unit 1 for our build (section 4): the training range is unit 0 (a few minutes); the first playable unit is the city street map with two sites, a short match of 12-15 minutes.
- Units in play order (section 4's table; first-time minutes are the breakdown's, mostly from memory; human-pace time not measured):
  - 1. Training range: an indoor shooting hall and a small plant-and-defuse yard (size: small; first time: about 10-15 minutes (memory))
  - 2. First match map: a city street map, two plant sites, three lanes (mid plus two) (size: about 100 x 100 m (memory); first time: short match 12-15 minutes (our scale), full 25-45 minutes (memory))
  - 3. A desert town map with two teleporter pairs and no mid lane (memory) (size: about 120 x 120 m (memory); first time: as unit 2)
  - 4. A three-site map in a walled hilltop garden (memory) (size: about 150 x 150 m (memory); first time: as unit 2)
  - 5. A vertical city map with climbing ropes and high ledges (memory) (size: about 120 x 120 m (memory); first time: as unit 2)
  - 6+. Further maps in the pool (8-12 in rotation, memory) (size: 100-200 m across; first time: as unit 2)
- Play time of unit 1 (first-time minutes column): about 10-15 minutes (memory)

## 2. needs (every mechanic this game needs, in its mode)

States: **checked here** = a `--sim checks` file turns this on together with this mode's record key (not yet played by the auto-player, so not proven); **exists in another mode** = built and checked, but not in this mode; **exists twice** = one of the audit's doubles; **exists, no check found**; **missing** = no base or catalogue id covers it.

| Need | Kind | State in tactical | Shared item |
|---|---|---|---|
| `guns_hitscan_projectile` | base (finished) | exists in another mode | ORDER #13 |
| `walking_sim_combat_core` | base (finished) | checked here | ORDER #10 |
| `match_shell_teams_rounds` | base (finished) | checked here | ORDER #11 |
| `shooter_bot_brain` | base (untested) | checked here | ORDER #14 |
| `movement_stances_stamina` | base (finished) | exists in another mode | ORDER #16 |
| `maps_radar_fog` | base (finished) | checked here | ORDER #15 |
| `rpg_character_build` | base (finished) | exists in another mode | ORDER #19 |
| `inventory_money_shop` | base (finished) | exists in another mode | ORDER #18 |
| `walking` | mechanic | exists, no check found | - |
| `jumping` | mechanic | exists, no check found | - |
| `first-person` | mechanic | exists, no check found | - |
| `shooting` | mechanic | exists in another mode | - |
| `armour` | mechanic | exists in another mode | - |
| `crouch` | mechanic | exists in another mode | - |
| `city-zoning` | mechanic | exists in another mode | - |
| `camera-zoom` | mechanic | exists in another mode | - |
| `minimap` | mechanic | checked here | - |
| `market-prices` | mechanic | exists in another mode | - |
| `crosshair` | mechanic | exists, no check found | - |
| `mouse-look` | mechanic | exists, no check found | - |
| `spectator-camera` | mechanic | checked here | - |
| `aim-down-sights` | mechanic | exists in another mode | - |
| `dash` | mechanic | exists in another mode | - |
| `ammo` | mechanic | exists in another mode | - |
| `weapon-switching` | mechanic | exists in another mode | - |
| spike plant and defuse | own (no base covers it) | missing | this game's engine lane |
| ultimate points | own (no base covers it) | missing | this game's engine lane |

Section 2 items that match no catalogue id by name (read by hand: a base above may cover them): Run; Ladders and ropes; Fall damage; Moving inaccuracy; Recoil pattern; Knife; Friendly fire; Credits; Survival bonus; Buy phase; Keeping gear; Agent; Ultimate points; Ability kinds, grouped by effect (never listed by agent); Ability limits; Agent choice; The spike; Planting; Spike timer; Defusing; Round end rules; Round clock; Rounds; Ranked ladder; HUD; Positional sound; Kill feed and scoreboard (memory).
- V47 Anti-cheat; Saving.

## 3. must_complete for unit 1

- Goal (section 6): Goal of a match: your team reaches 13 round wins (or wins overtime). Of a round: V37.
- Goal (section 6): Lose: your team is down 13.
- Must-complete: Win one short match on the first map against the bot team (first to 7 round wins) (kind `wins`)
- Must-complete: Plant the urn at least once as attacker and defuse it at least once as defender (kind `none: needs a new kind`)
- Must-complete: Buy a rifle in a buy phase (kind `bought`)
- Must-complete: Down at least 5 bots over the match (kind `killed`)
- Must-complete: Use each of the player's ability keys at least once (kind `none: needs a new kind`)
- From section 6's own "Unit 1 must-complete" list.

## 4. What exists to build unit 1 from

- Game record in `library/prompts.json`: `valorant`.
- Level record: none; traced layout: none.
- Sheets (picture queue): study DONE, build sheet DONE, top-down plan DONE, characters DONE; feel notes not written.
- Kinds of place in unit 1 (words in unit 1's row of the unit table and the unit 1 line): city street (partial: buildings for a city not made; street props not judged), interiors (kit: furniture 84, level kit 80 passed).

Creatures by slot (section 5, in the breakdown's order: seconds in view are not known, so this order stands in for it):

| Row | Our replacement | Closest existing model | Has a model |
|---|---|---|---|
| P1 | Tinder imp | `imp`, `knight_enemy` | yes |
| P2 | Tinder goblin | `goblin`, `fire_sprite` | yes |
| P3 | Tinder brute | `orc_brute`, `haunted_armour` | yes |
| P4 | Tinder rat-thief | `rat`, `skeleton_warrior` | yes |
| P5 | One of P1. | - | no |
| P6 | fuse-urn | - | no |
| P7 | A Tinder imp. | - | no |
| P8 | A Tinder goblin with a long tube. | - | no |
| P9 | A Hollow warden. | - | no |
| P10 | A Hollow haunt. | - | no |
| P11 | A Hollow knight with a long tube. | - | no |
| P12 | snuff cup | - | no |
| P13 | Same on "coin" money. | - | no |
| P14 | A choice at start. | - | no |
| ... | 9 more rows in section 5 | | |

## 5. Build order for this game (maximum quality at least cost)

Shared items are done once in ORDER.md order; this game's own steps run in the data lane meanwhile.

| Step | What | Lane | Waits on (ORDER.md) | Hours (guess) |
|---|---|---|---|---|
| 1 | Sheets: all four DONE | data (pictures) | - | shared |
| 2 | Feel notes from the study sheet; look-alike check of the build sheet | data | - | 1 |
| 3 | Trace the top-down plan into `library/layouts/traced/valorant.json` | data | #1 (straight-down picture) | 1.5 |
| 4 | Level record from the trace; game record with the closest model in every slot | data | - | 1.5 |
| 5 | Crossable: loads, start to goal, existing parts only | data | #1, #17 | 1 |
| 6 | Mechanics in the order that unblocks most of must_complete: `walking_sim_combat_core`, `match_shell_teams_rounds`, `creature_navigation`, `guns_hitscan_projectile`, `shooter_bot_brain`, `maps_radar_fog`, `movement_stances_stamina`, `inventory_money_shop`, `rpg_character_build` | engine | #10, #11, #12, #13, #14, #15, #16, #18, #19 | shared |
| 7 | This game's own mechanics: spike plant and defuse; ultimate points | engine | - | 12 |
| 8 | Playable: needs all checked here, must_complete earned by the auto-player, clean run, 90 fps, menu | data | all above | 1 |
| 9 | Models by seconds in view: 19 creature slots without a model, kit gaps city street | data (models) | #17 | 28.5 |
| 10 | Score to 80 (layout 30, look 30, feel 20, mechanics 20; no part under 70); release | judge | all above | 1 |

Shared items this game waits on: 11 (#1, #10, #11, #12, #13, #14, #15, #16, #17, #18, #19); all done by ORDER step 19.

## 6. Units 2 and 3 (for the rolling buffer)

- Kinds of place the breakdown names beyond unit 1: village or town (kit: buildings 81 passed), desert (partial: four pieces, not judged).
- Creatures further down section 5 (likely later or bosses): A Tinder goblin with a long tube., A Hollow warden., A Hollow haunt., A Hollow knight with a long tube., snuff cup, Same on "coin" money..
- Goals that need later units: Win your first round; Win a full match against bots at each level; Win on every map; Plant the urn and see it burst; Defuse with under one second left.
- New mechanics per unit: the breakdown does not split mechanics by unit; read section 4's pacing lines above and assign by hand.

## 7. Risks and the not-allowed list

- **Conflicts:** the agent count (29 in the text, 31 in the table); the spike timer (45 vs 40 s); overtime rule (sudden death vs win-by-two); the survival bonus (1,000 or none); some prices (Bulldog 2,050 vs 2,100, Operator 4,700 vs 4,500).
- **Still from memory:** plant time (about 4 s), defuse time (about 7 s) and the half-defuse save, field of view, movement speeds, hit zone multipliers, shield sizes, reload times, ability prices, map count, run lengths, every bot behaviour a
- **Owner decision:** agents with ability kits are this game's trademark; we keep the mechanics and replace every look and name. Our setting is "Ember Court".
- **Deepen pass (30 Nov 2026)**: added the section 4 unit table (training range, then maps in a new player's order) and the unit 1 must-complete list. No new lookup: which maps a new player meets first, the map kinds (teleporter town, three-s

Not allowed (section 7): no agent from the original in look or kit, no map layout copy, no named ability, no

## 8. For `tools/game_plan.py` plan files (proposed keys)

`levels[0].needs` holds mechanic ids only, so the existing `check` accepts it; `bases`, `needs_state`, `own_missing` and `levels[0].must_complete` are new keys that `check` ignores today.

```json
{
 "bases": [
  {
   "id": "guns_hitscan_projectile",
   "mode": "tactical",
   "state": "exists in another mode"
  },
  {
   "id": "walking_sim_combat_core",
   "mode": "tactical",
   "state": "checked here"
  },
  {
   "id": "match_shell_teams_rounds",
   "mode": "tactical",
   "state": "checked here"
  },
  {
   "id": "shooter_bot_brain",
   "mode": "tactical",
   "state": "checked here"
  },
  {
   "id": "movement_stances_stamina",
   "mode": "tactical",
   "state": "exists in another mode"
  },
  {
   "id": "maps_radar_fog",
   "mode": "tactical",
   "state": "checked here"
  },
  {
   "id": "rpg_character_build",
   "mode": "tactical",
   "state": "exists in another mode"
  },
  {
   "id": "inventory_money_shop",
   "mode": "tactical",
   "state": "exists in another mode"
  }
 ],
 "levels": [
  {
   "id": "unit_1",
   "needs": [
    "walking",
    "jumping",
    "first-person",
    "shooting",
    "armour",
    "crouch",
    "city-zoning",
    "camera-zoom",
    "minimap",
    "market-prices",
    "crosshair",
    "mouse-look",
    "spectator-camera",
    "aim-down-sights",
    "dash",
    "ammo",
    "weapon-switching"
   ],
   "must_complete": [
    {
     "text": "Win one short match on the first map against the bot team (first to 7 round wins)",
     "kind": "wins"
    },
    {
     "text": "Plant the urn at least once as attacker and defuse it at least once as defender",
     "kind": null
    },
    {
     "text": "Buy a rifle in a buy phase",
     "kind": "bought"
    },
    {
     "text": "Down at least 5 bots over the match",
     "kind": "killed"
    },
    {
     "text": "Use each of the player's ability keys at least once",
     "kind": null
    }
   ],
   "minutes": "about 10-15 minutes (memory)"
  }
 ],
 "needs_state": {
  "walking": "exists, no check found",
  "jumping": "exists, no check found",
  "first-person": "exists, no check found",
  "shooting": "exists in another mode",
  "armour": "exists in another mode",
  "crouch": "exists in another mode",
  "city-zoning": "exists in another mode",
  "camera-zoom": "exists in another mode",
  "minimap": "checked here",
  "market-prices": "exists in another mode",
  "crosshair": "exists, no check found",
  "mouse-look": "exists, no check found",
  "spectator-camera": "checked here",
  "aim-down-sights": "exists in another mode",
  "dash": "exists in another mode",
  "ammo": "exists in another mode",
  "weapon-switching": "exists in another mode"
 },
 "own_missing": [
  "spike plant and defuse",
  "ultimate points"
 ],
 "new_mechanics": []
}
```
