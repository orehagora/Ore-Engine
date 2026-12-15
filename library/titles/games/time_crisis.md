# Breakdown: Time Crisis (1995 arcade, the first game; the light gun becomes the mouse)

Facts came from Wikipedia's article and a web-search digest (Wikipedia, a film-institute feature, fan wiki summaries). Anything not confirmed is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md`; no code was opened.

## 1. Core idea

An on-rails first-person shooter. The game moves you to a firing position; you shoot a group of enemies with a light gun,
and an enemy shot that is about to hit you forces you to hide behind cover. A pedal toggles between shooting and ducking;
reloading happens only while hidden. A per-area clock keeps you from sitting hidden. What cannot go: the pop out / hide
and reload loop, the clock that punishes waiting, and enemies that telegraph an attack so you must decide when to duck.

## 2. Mechanics

**Camera and view**
- **Rail camera**: first-person view that moves by itself between firing positions; the player does not steer.
- **Aim point**: the gun points at the screen; the mouse stands for it, the crosshair is the aim.

**Movement**
- **Automatic advance**: after a group is cleared, the view travels to the next position.

**Combat**
- **Cover toggle**: a foot pedal (a button on consoles) switches between standing to shoot and ducking; the original is built around this.
- **Reload**: only possible while ducked. Magazine size is not confirmed here (memory: 6 or so).
- **Enemy shots**: a hit loses a life; an enemy shows a tell before shooting (memory), after which ducking avoids the shot.
- **Destructibles**: barrels and crates can explode and kill enemies near them (confirmed in the digest).
- **Boss health bars**: bosses and some tougher enemies have a bar that must be emptied (confirmed).

**Resources**
- **Lives**: a set number per credit; one is lost when hit or when a hazard is not dodged. Count (memory: 3 by default, operator-set).
- **Extra life**: one fan source says 1 per 40 direct hits; unconfirmed, treat as memory.
- **Ammo**: unlimited with reload.

**World rules**
- **Time limit**: each area starts with 1 minute (confirmed); the clock keeps running through transitions. Clearing a battle adds time; shooting certain optional targets quickly adds a few seconds.
- **Running out of time or lives** ends the game (confirmed).

**Added in the deepening pass**
- **Scripted entrance**: A stage opens with a short scripted arrival (a boat run ashore, a zipline into a building) before the first gunfight, then an "Action!" cue and the clock starts (looked up: a BFI feature, one stage).
- **Clock at zero**: Wikipedia says running out of time ends the game; one feature says the clock at zero drains health instead. Which is right for the arcade is unconfirmed; the file keeps game over and notes both.
- **Cover stops fire**: While ducked the player cannot be hit; standing in the open any enemy shot that fires lands (looked up: ducking avoids fire). A shot lands a set time after its tell (memory: about 0.5-1 s).
- **Hazards**: Besides enemy shots a life is lost to a hazard not avoided (looked up from Wikipedia: "fail to avoid a hazard"); kinds are not listed, memory: falling objects, vehicle charges and blasts.
- **Auto-reload by duck**: Ducking reloads at once; there is no manual reload (looked up: reload through the cover system).
- **Hit streak**: A hit counter that rewards a run of hits without a miss; one tip says a life after 40 direct hits, another says 10 in a row (looked up: conflicting tips, unconfirmed).
- **Optional bonus targets**: Enemies or objects that need not be shot but give a few extra seconds when shot quickly (looked up: Wikipedia marks it uncited).
- **Two players**: The arcade cabinet takes two guns with shared clock and separate lives (memory).
- **Time attack**: Pick one of three stages, unlimited lives, a tight clock (confirmed; listed above).
- **Continue**: Insert more credit to continue after game over on the arcade cabinet; the home port gives a few continues (memory).

**Survival and time**
- **Stages and areas**: 3 stages of 3 areas each (9 areas), 1 boss per stage = 3 bosses (confirmed; one source gives 4 areas per stage; the 3 is better supported).

**Saving and UI**
- **HUD**: time, lives, ammo and a bar for tougher enemies (memory for layout). Score is shown (memory).
- **Console edition extras (not the arcade)**: an added Special mode with a branching path and several endings, and an added extra mission with three paths; the on-screen cursor can use a controller; no recoil from the gun. These are listed only so a builder can decide on them; the breakdown targets the arcade game.
- **Time attack**: pick one of three stages, unlimited lives, tight clock (confirmed).
- **Console frame rate and enemy cap**: The home port halves the frame rate, cuts polygons and limits how many enemies are on screen at once (looked up); three scenes were dropped (restaurant, missile room, boat race).

## 3. Themes and features

- Action-film tone: a rescue and a coup, armed soldiers in a fortress, port and city, with a villain per stage.
- Short sessions: about 15 minutes for a run (memory).
- Cabinet feel: gun, pedal and bright, loud 3D.
- Home version halves the frame rate and cuts three planned scenes (confirmed for console).

## 4. Level layout and count

- **Layout style**: a corridor of firing positions. Each area is a chain of gunfights (fixed groups); cover is a wall, crate or pillar at each position.
- **Count**: 3 stages, 3 areas each, 9 areas, 3 boss fights. Advance gate: clear the group.
- **Pacing**: small groups first, then tougher types, the boss at the end of the stage; the clock tightens the rhythm.
- **Run length**: about 15 minutes (memory).

## 5. Everything with AI

All enemy kinds are from memory (the lookups did not list them); behaviour numbers are unconfirmed, marked.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifle soldiers (the common kind, a few colours) | Pop out of cover, aim for a short tell, fire one shot or a burst; die in one or two hits (memory) | `robot_guard` with our colours |
| E2 | Close-in rushers (knife or melee, memory) | Run across the lane, strike if they arrive | `goblin` |
| E3 | Grenade or bazooka thrower | Throws a slow projectile from range (memory); can be shot out of the air or in the hand | `imp` throwing a `bomb` prop |
| E4 | Heavy gunners with armour | Take several hits (health bar), continuous fire | `armoured_ogre` |
| E5 | Snipers and elevated shooters | Fire from far, small target, long tell | `turret` |
| E6 | Helicopters and vehicles (memory) | Strafe, drop troops | `security_drone` and `mech_walker` |
| E8 | Goons that reposition | Armed goons move between firing spots while the player is hidden, so waiting behind cover does not stall them; on pop-up the player meets a new layout (looked up from a BFI feature) | `robot_guard` with a short walk between marks |
| E9 | Boomerang assassins (home-port Special mode only; outside the arcade game) | Throw a returning blade in an arc; shootable in the air; bosses of the extra mission (looked up that they exist) | `imp` throwing a returning ring; flag in section 10 |
| E10 | Knife throwers | Throw a fast thin projectile at a set tell from mid distance; die in one hit (memory) | `goblin` with a dart |
| E11 | Runners entering from the sides | Run in from off screen, stop at a firing mark and then fire; some run past without firing (memory) | `skeleton_warrior` |
| E12 | Window and door spawners | Enemies appear in fixed doorways or windows on a timed wave and a second wave follows when the first is cleared (memory) | Same models; data lists of spawns |
| E13 | Fire stagger | Gunners in a group never fire on the same frame; each waits a different delay after its tell so the player must duck in turn (memory) | AI rule on gunners |
| E14 | Escort gunship (home-port Special mode) | Hovers, strafes with bursts, drops troops; destroyed by hits on a weak point (looked up that it appears) | `security_drone` |
| E15 | Spider-legged battle tank (home-port Special mode) | Heavy; walks to a firing position, fires shells and bursts; large health bar (looked up that it appears) | `mech_walker` |
| E16 | Boss adds | A boss fight starts with a small group, then adds more guards at set health marks (memory) | Same models |
| E17 | Hit and death reactions | A hit staggers the enemy for about 0.3 s without cancelling a started shot; a kill drops it from cover or off a ledge (memory) | Motion states hit and die |
| E7 | Three bosses, one per stage | A health bar, a named signature weapon each, patterns with tells and weak points | `stone_golem`, `spider_queen`, `wyrm`; keep the three-pattern structure, change looks and names (trademark flag in 10) |

## 6. Goals and achievements

- Goal: clear all 9 areas before the clock or lives run out; rescue the hostage (story, ours is different). Lose: time up or no lives.
- Achievement kinds: clear an area at full time left; clear a stage without losing a life; beat a boss without a hit; destroy a barrel to kill two enemies;
  perfect reload (never shoot while empty); clear a stage under a set time; finish the game with a life spare; shoot a grenade out of the air;
  no ducking in one area; 100 hits in a row; unlock time attack; finish time attack on each of three stages; kill every optional bonus target; hit a boss weak point; beat the game on one credit.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name and logo | Prompt-title only |
| The story, villain, hero, hostage, dialogue | New plot in the record |
| Boss names and signature weapons | Section 5 replacements, new names |
| Specific stages and rooms (fortress, port, city order) | Generated corridors by style and counts |
| Music and voices | New music, our sound ids |
| Gun and pedal cabinet art | New |
| Extra mission and Special mode content | Not built; branching only as a kind |

Not-allowed for a building agent: stage layouts, the named bosses and moves, the soundtrack, story and characters.

## 8. Match against what we already have

Base: block sandbox, because it has first person, a crosshair pick, creature bolts, health and a boss bar. The walking sim has no enemies. The rail camera, the cover toggle and the clock do not exist.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Rail camera between positions | first person, no scripted travel | 15 | A route of points and a mover |
| M2 Mouse crosshair aim | crosshair, `Mobs::pick` | 55 | Free cursor instead of fixed centre (memory: no cursor in play) |
| M3 Hitscan gun with fire rate | bow hit rule, melee | 40 | Instant ray, ammo count |
| M4 Reload in cover | bow draw (no reload) | 15 | Ammo state |
| M5 Cover toggle | none | 5 | New duck state and invulnerability while hidden |
| M6 Enemy tell then shot | data attacks `windup` with a pulsing tell | 60 | Reuse; shot hits only if not ducked |
| M7 Lives | death bundle, no lives | 10 | Life counter, no bundle |
| M8 Time limit per area | none | 10 | A clock with bonuses |
| M9 Time bonus for fast kills | none | 0 | Reward rule |
| M10 Exploding objects | `area` attack, `breaks_blocks` | 45 | Prop with area damage on shot |
| M11 Boss health bar | boss bar in sandbox HUD | 85 | Reuse |
| M12 Score | none | 0 | Counter |
| M13 Time attack mode | record data | 25 | Mode flag |
| M14 Stage and area chain | level chain `next` | 30 | Nine fixed records |
| M15 Achievements | achievements | 65 | New counters |
| M16 Hurt flash | red flash | 90 | As is |
| M17 Ammo counter | none ("no ammo counter") | 10 | HUD |
| M18 Extra life by hits | none | 0 | Counter rule |
| M19 Save | sandbox save | 20 | Only the high score matters |
| M20 Sound (gun, hit, alert) | `shoot`, `hit`, `enemy_alert` | 80 | Data |
| M21 Scripted entrance | none | 5 | Scripted camera path with a clip |
| M22 Clock at zero rule | none | 10 | Game over or health drain |
| M23 Cover stops fire | none | 5 | Hit test off while ducked |
| M24 Hazards | `harms` blocks (sandbox) | 15 | Lane hazards with a tell |
| M25 Auto-reload on duck | bow draw | 10 | Ammo state, with M5 |
| M26 Hit streak | none | 0 | Counter and rule |
| M27 Optional bonus targets | none | 5 | Targets giving seconds |
| M28 Two players | none | 0 | Not planned; one player |
| M29 Continue | `game_over` sound | 10 | Credit rule or none |
| M30 Console limits on enemy count | none | 100 | A rule we can simply obey |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rifle soldiers | ranged `bone archer` (keeps range, bolt per reload) | 45 | They never leave cover positions; pop-out and tell |
| E2 Rushers | hostile melee | 55 | Run on a lane |
| E3 Throwers | ranged creature bolts | 45 | Slow arc, shootable |
| E4 Heavies | high-health hostile | 55 | Health bar |
| E5 Snipers | ranged | 40 | Long range, big tell |
| E6 Air and vehicles | `dragon` flyer, drones | 20 | Strafing rule |
| E7 Bosses | `boss` code, data attacks | 40 | Patterns with weak points |
| E8 Reposition goons | creature wander | 15 | Move between marks while hidden |
| E9 Boomerang assassins | creature bolts | 10 | Returning projectile; console only |
| E10 Knife throwers | creature bolts | 40 | Fast thin bolt |
| E11 Runners | hostile melee | 40 | Run to a mark and stop |
| E12 Spawners | `_try_spawn` | 15 | Placed timed waves |
| E13 Fire stagger | `reload` timer per creature | 40 | Random delay per shooter |
| E14 Gunship | `dragon` flyer, drones | 20 | Strafe and drop troops |
| E15 Battle tank | `boss` code | 25 | Walker with shells |
| E16 Boss adds | none | 15 | Spawn on health mark |
| E17 Hit reactions | motion sets hit, die | 70 | Rule: stagger without cancel |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Corridor of firing positions | fixed level | 30 | Hand-built records; level editor lacks cover and spawn points |
| F2 Cover objects | `crate_stack`, `stone_wall_segment`, `road_barrier` | 80 | Props exist; cover rule is code (M5) |
| F3 Nine areas, three themes | none built | 15 | Build the records |
| F4 Bright action music | `music_walk` | 35 | New track |
| F5 PS1 look | PS1 renderer | 90 | As is |

Counts: 47 rows (30 + 17 + 5). At 80 or more: 6 of 47 (13%) (M11, M16, M20, M30, F2, F5).

## 9. To build (everything under 80)

**Code**
1. Rail mover and fixed firing positions, with clear-to-advance (M1, M14, F1, F3).
2. Cover toggle with reload and invulnerability while ducked (M4, M5, M3).
3. Per-area clock with time bonuses and lives (M7, M8, M9, M18).
4. Enemies that stay at positions, pop out, show a tell, and shoot (E1, E3, E5; M6).
5. Boss patterns with weak points (E7).
6. Cursor aim without mouse look, ammo HUD, score (M2, M12, M17).
7. Enemy cadence and movement rules: reposition, fire stagger, runners, spawners, boss adds (E8, E11, E12, E13, E16, E10).
8. Hit streak, bonus targets, hazards, clock-at-zero rule, scripted entrance, continue (M21, M22, M24, M26, M27, M29).
9. Returning projectile and heavy units for extra missions only if wanted (E9, E14, E15).

**Model / art**
- Eight enemy kinds retinted with firing poses (E1-E6).
- Cover sets and explosive barrels (F2, M10).
- picture wanted: a three-position corridor with cover, for the level author.

## 10. Not verified

- Looked up: Wikipedia (stages, areas, bosses, time, lives, cover pedal, console differences); a search digest of Wikipedia, a film-institute feature and fan summaries (time attack, health bars, destructibles).
- Deepening pass: Wikipedia again (3 stages, 3 areas, one-minute clock, bonuses, console Special mode and cut scenes), the BFI feature (goons reposition, clock cue, drain at zero), a search digest (life tips conflict: 1 per 40 hits or 10 in a row). The Time Crisis wiki on Fandom refused. The clock-at-zero rule conflicts between sources. Home-port Special mode enemies (boomerang assassins, gunship, spider tank) are looked up as existing but are outside the arcade game; flag E9, E14, E15.
- From memory: every enemy kind and its behaviour numbers, magazine size, life count, extra life, HUD layout, run length, score.
- Project: scores only from WHAT_WE_HAVE; no code opened. Whether the mouse can move a free cursor over the picture is unconfirmed.
- Flag for owner: the boss gimmick (signature weapons) is the original's trademark; mechanics kept, looks changed.
- Page text addressing me: none.
