# Breakdown: Uncharted 2: Among Thieves (2009, single player only; the multiplayer and co-op are not covered)

Facts looked up on Wikipedia and search summaries of Prima Games, PlayStationTrophies and PSNProfiles guides. The PSNProfiles
page itself refused. Most numbers on enemies, weapons and chapters are from memory and are marked. Our side: `WHAT_WE_HAVE.md`.

## 1. Core idea

A cinematic third-person adventure in which you climb, shoot and run through collapsing scenery. The loop is: cross a
climbable place with hand-over-hand platforming, reach an arena, fight a squad from cover (or sneak and knock them out),
then ride a scripted set piece (a train, a convoy, a falling building). The feel is a playable action film with
a banter between a thief and friends. Cannot be removed: third-person cover shooting, free-flow climbing of building faces
and ledges, set pieces, regenerating health, and a few treasures to find.

## 2. Mechanics

### Camera and view
- **Third person behind the shoulder**, with an aim-down zoom view (looked up: third person, aimed or blind fire).
- **Cinematic cuts** between play and cutscenes in the same engine (looked up: motion-captured sequences).

### Movement
- **Run, jump, climb, shimmy**: climb narrow ledges and wall faces to new points (looked up). Jumps and ledge grabs are contextual.
- **Swing and balance (rope swing)**: ropes, poles and beams; balance on a beam (memory).
- **Sneak (stealth)**: crouch and walk to take a foe from behind (looked up).
- **Vehicle sections (on rails)**: a jeep ride and a train; the player does not drive, mostly shoots from them (memory).

### Combat
- **Cover**: stick to low walls and corners; fire aimed or blind from cover (looked up).
- **Shoot while moving** (looked up).
- **Two guns**: one one-handed (pistol) and one two-handed (rifle, shotgun, sniper), picking up replaces the held one (looked up).
- **Ammo from the dead**: take ammo from slain enemies (looked up).
- **Grenades (throwing)**: a limited number, thrown on an arc, can be thrown back (looked up for limited; throw-back memory).
- **Stealth takedown**: sneak up and knock a foe out in one hit; pull an unaware foe off a ledge while hanging (looked up).
- **Melee (melee attack)**: a brawl combo against close enemies (memory).
- **Health regeneration (health regen)**: take cover to recover (memory).
- **Enemy classes (new mechanic)**: ordinary rifle soldiers, shotgun, shield, heavy, sniper, and a few "brute" types that need many hits (memory).

### Resources and puzzles
- **Treasures (collectibles)**: 100 plus one secret relic, in hidden or hard places; 101 in total (looked up, Wikipedia and Prima Games); only four chapters of the
  25 (Prima) have none.
- **Medals and money**: medals give in-game money to unlock extras like concept art, movies, and cheats such as infinite ammo (looked up).
- **Journal puzzles (new mechanic)**: some areas need a puzzle solved with the journal's drawings (looked up).
- **Hint system (objective marker)**: optional clues, such as the direction of the next goal (looked up).

### World rules, saving and UI
- **Scripted collapse (falling platforms)**: buildings, bridges and ledges fall under the player as part of the path (memory).
- **Checkpoints** in each fight; chapters chosen later (memory).
- **Difficulty**: at least Very Easy and Hard (looked up in trophy guides); Easy, Normal, Hard and Crushing (memory).
- **HUD (ammo)**: a small ammo and grenade readout; a health shown by the screen going grey and bloody (memory). No health bar.
- Chapter count: 26 (a walkthrough index lists them, deepen pass); older guide summaries said 25 or 26.

## 3. Themes and features

- A treasure hunt across the world, opening on a wrecked train hanging off a snowy mountain cliff (the first chapter), then a night city museum, a jungle, a mountain town, a train, a hidden valley.
- A lost city with a magic stone; a militia leader as the villain (story; not copied).
- Banter, humour, a love triangle (story; not copied).
- Modes: campaign only here; treasures and medals; cheats unlocked by money.

## 4. Level layout and count

- **Count**: 25 or 26 chapters (looked up as 25/26; memory 26), grouped in about a dozen places.
- **Layout style**: a linear corridor of climbable faces and rooms, widening into combat arenas with cover on every
  side and high routes for the player; a few big set pieces per level.
- **Pacing**: stealth or a light fight to open, a climb, an arena, a puzzle, a set piece; ends on a big action scene.
- **Gates**: you move on when the arena is clear; some doors open after a puzzle.
- **Run length**: about 8-10 hours (memory).

**Units in play order** (the original's own units; sources in section 10). 26 chapters, grouped here by place; which chapters fall in which place is from memory:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Chapter 1: a wrecked train carriage hanging off a snowy mountain cliff | one climb of about 60-80 m up the wreck and the cliff (memory) | about 10-15 minutes (memory) | Climb, jump, hang, health that greys and comes back, a first pistol and a few foes |
| 2 | Chapter 2: a night museum heist in a city, over rooftops and halls | 3 parts (walkthrough index) | about 30-40 minutes (memory) | Sneaking, takedowns from behind and from ledges, guards that patrol |
| 3 | Chapters 3-4: a jungle river and a dig site | 2 chapters | about 30-45 minutes (memory) | The first cover fights, grenades, rifle squads, hidden treasures |
| 4 | Chapters 5-11: a war-torn mountain city of streets, rooftops and a temple | 7 chapters | about 2-3 hours (memory) | Shotgun and shield troops, snipers, a helicopter, a tank, journal puzzles |
| 5 | Chapters 12-15: a moving train through jungle into the mountains | 4 chapters | about 1 hour (memory) | Fights on and between carriages, waves along the train, the helicopter again (memory) |
| 6 | Chapters 16-21: a snowy mountain village, ice caves and a siege | 6 chapters | about 1.5-2 hours (memory) | Snow climbing, a tank siege, the first armoured supernatural foes (memory) |
| 7 | Chapters 22-23: a mountain monastery | 2 chapters | about 40-60 minutes (memory) | Big puzzle rooms, stealth sections |
| 8 | Chapters 24-26: a hidden valley city and its great tree | 3 chapters | about 1 hour (memory) | Guardian creatures, the final boss fight |

**Unit 1 for our build**: unit 1, the wrecked train carriage on a snowy mountain cliff, one climb of about 60-80 m (memory), about 10-15 minutes first time (memory).

## 5. Everything with AI

All enemies are a militia of the same rules; replacements are not people. Health: light, medium, heavy.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifle soldiers | Spot you by sight; take cover; advance in turns; fire in bursts; call for others; throw grenades if you stay in cover; light-medium health; some flank. | **Scrapper** [`goblin`]: small hunched goblin with a sling gun. |
| E2 | Pistol and SMG troops | Run close and fire fast; weaker aim; light health. | **Gristle runner** [`alien_crawler`] firing spits. |
| E3 | Shotgun troops | Rush into close range, one big blast; medium health. | **Mossback** [`orc_brute`]. |
| E4 | Shield troops | Hold a shield in front, advance; must be shot round or from a flank, or grenaded; medium health. | **Shieldback** [`giant_beetle`]. |
| E5 | Snipers on high spots | Aim with a laser dot a second before firing; one kill shot per few seconds; light health. | **Spire watcher** [`gargoyle`]. |
| E6 | Heavy gunners / armoured brutes | Large; take many hits; walk steadily with a big gun, suppress a position; very heavy health; need explosives. | **Slate giant** [`stone_golem`]. |
| E7 | Grenadiers | Throw grenades to push you out of cover. | **Ember imp** [`imp`] with clay pots. |
| E8 | Helicopter | Hovers and fires rockets and a chain gun; destroyed by rockets; set-piece boss. | **Rotor beast** [`hover_mine`, scaled x3]. |
| E9 | Tank | Rolls forward firing cannon and machine gun; weak point rear; set-piece boss. | **Rattle engine** [`mech_walker`]. |
| E10 | Train and truck convoy soldiers | Come in waves along a moving platform. | **Waves of Scrapper** on a moving platform. |
| E11 | Yeti-like mountain creatures | Late-game supernatural enemy: tough, melee, many hits (memory). | **Stonehide** [`yeti`] retinted. |
| E12 | Final guardian (the villain) | Final: tough human who regenerates after you hurt him once; boss fight in a room (memory). | **Hollow Warden** [`haunted_armour`]. |
| E13 | Allies (two companions) | Follow, fire from cover, never hurt; hand you ammo (memory). | **Guide pair** [`h_adventurer`, `h_rookie`]. |
| E14 | Civilians in towns | Walk around, flee. | **Villagers** [`h_farmer`]. |

## 6. Goals and achievements

Reach the end; die when health runs out and restart from a checkpoint. Medals for treasure, kinds of kill and feats.

- **Goal**: reach the end of every chapter alive and find treasures on the way.
- **Win**: finish the last chapter.
- **Lose**: health runs out (back to the last checkpoint).

**Unit 1 must-complete** (each one a check can tell is done):
- Climb out of the hanging carriage onto the cliff.
- Reach the top of the climb (the exit flag).
- Make three jumps between ledges and hang on each.
- Shoot or take down the first foes met.
- Find one hidden treasure on the way.

Achievement kinds: finish; finish on hardest; every treasure; each kind of kill (headshot, grenade, melee, one-shot sniper,
throw back); kills while hanging; stealth takedowns; a quick level; no-damage level; all weapons used; use of cover; finish the first chapter's cliff climb; kill a foe from a ledge in the first heist; open a door with a journal puzzle; pick up a treasure in one level.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, hero, companions, villain, stone, city | New names, new story |
| Every real place and landmark | Invented places |
| Enemy soldiers and uniforms | Section 5 replacements |
| Specific set-piece chain (train, museum, tank, helicopter in that order) | New set pieces |
| Treasure list and weapon list | New list of the same kinds |
| Music, voice | New |

Not allowed: copying the chapters, set pieces, characters, quotes or music.

## 8. Match against what we already have

Base: walking sim has third person and ground but no combat; block sandbox has combat but is first person. A fixed level of
`items` exists in the walking sim.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third person | orbit camera and over-the-shoulder aim | 80 | Data |
| M2 Run, jump, climb | platformer move set (ledge hang, climb up), mantle | 60 | Shimmy and contextual jumps missing |
| M3 Ledge and wall climbing | platformer `ledge`, `climb` boxes | 50 | Shimmy along a ledge, handholds on faces |
| M4 Cover | cover base: snap, blind fire, pop out | 80 | Data; points under level boxes |
| M5 Aim and shoot | guns base with over-the-shoulder aim | 80 | Data |
| M6 Two weapon slots | guns `carry` slots and gun pickups | 80 | Two slots by data |
| M7 Ammo pickups | guns `pickups` | 80 | Drop one where a foe falls |
| M8 Grenades | guns frag kind (thrown, 2.2 s fuse) | 80 | Throw-back missing |
| M9 Stealth takedown | stealth takedown from behind | 80 | Pull off a ledge missing |
| M10 Melee brawl | action melee move set, `fists` | 80 | Data |
| M11 Regenerating health | `energy_shield` regrows after a pause, `screen_warp` low-health look | 60 | Health itself regrowing in combat |
| M12 Treasures and medals | `collectibles` n/N, pack wallet, achievements | 80 | Data |
| M13 Journal puzzles | adventure `read` spots, `code_locks`, level switches | 40 | A journal page and a matching puzzle to write |
| M14 Hint system | objective marker, compass strip ticks | 80 | Shown on a key |
| M15 Scripted collapses | `falling_platforms`, triggers | 60 | Bigger collapsing pieces |
| M16 Checkpoints | checkpoints base | 80 | Data |
| M17 Vehicle sections | vehicles, `vehicle_combat`, forced-scroll window | 50 | Shoot from a ride on a set path |
| M18 Difficulty levels | `difficulty` (extras_g) | 80 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 rifle squad (cover AI) | combat bots with cover, flanking, squad call | 80 | Data |
| E2 close rushers | combat bots with a short `keep` | 80 | Data |
| E3 shotgun | combat bots with the scatter kind | 80 | Data |
| E4 shield | boss `weak` from behind with `armour` on any kind | 50 | A carried shield that turns to face you |
| E5 sniper | combat bot with a rifle kind | 60 | Laser tell |
| E6 heavy | combat bot with high health | 80 | Data |
| E7 grenadier | combat bots (do not throw) | 40 | Bot grenade throws |
| E8 helicopter | flight base copter, bosses walk only | 30 | Flying boss |
| E9 tank | boss phases, weak from behind | 60 | Turret aim on a walking boss |
| E10 wave convoy | waves base, moving level platforms | 70 | Waves on a moving platform |
| E11 supernatural | melee creature in walking-sim combat | 80 | Data |
| E12 final warden | boss phases with `invuln` beats | 70 | Regrowth between phases |
| E13 allies | squad base | 60 | Ranged allies, hurt-proof |
| E14 civilians | villager | 55 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 26 linear chapters | `next` chain | 50 | Levels to build |
| F2 Arenas with cover | level editor, cover points | 60 | Arenas to build |
| F3 Set pieces | triggers, cutscenes, falling platforms | 50 | Bigger scripted moves |
| F4 Cutscenes | cutscenes base | 80 | Data |
| F5 Unit 1 climb up a train wreck on a snowy cliff | fixed level, platformer ledges, falling platforms | 50 | Build the climb; shimmy missing |

Counts: 18 + 14 + 5 = 37. At 80 or more: 18 of 37 (49%) (M1, M4-M10, M12, M14, M16, M18, E1-E3, E6, E11, F4).

## 9. To build (everything under 80)

### Code
1. Climbing: shimmy, handholds on faces, ledge pulls (M2, M3, M9, F5).
2. Set pieces: bigger collapses, shooting from a ride on a set path, a flying boss (M15, M17, E8, E10, F3).
3. Bot extras: grenade throws, a turning shield, a laser tell, ranged hurt-proof allies (E4, E5, E7, E13).
4. Health that regrows in combat; boss regrowth (M11, E9, E12).
5. Journal puzzles (M13).
6. Chapter levels and arenas (F1, F2).

### Model / art
- picture wanted: a climbable ruin set with ledges.
- New models: none beyond reuse.

## 10. Not verified

Looked up: Wikipedia (gameplay summary), Prima Games and trophy-guide summaries for treasures and chapter count. From
memory: chapter count, difficulty names, melee, regeneration, health display, enemy classes, set pieces, run time, grenade
throw-back, all enemy behaviours. Chapter count sources disagree (25 vs 26). One page fetch returned text asking for a
breakdown; ignored. Signature gimmick: none flagged. Not read: our code.
Deepen pass (30 Nov 2026): looked up a walkthrough index on GamePressure (26 chapter titles) and a web-search summary (26 chapters). From memory: which chapters fall in which place, unit sizes and every minute figure, the first chapter's climb length. Added the unit table, unit 1 line, Goal/Win/Lose, unit 1 must-complete, four achievement kinds, row F5; tagged 13 section 2 names (10 mapped, 2 new mechanic, one note line un-bolded). Rescored 35 stale rows against WHAT_WE_HAVE (orbit, cover, guns, bots, stealth, melee, collectibles, checkpoints, difficulty, cutscenes): 0% -> 49%.
