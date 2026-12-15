# Breakdown: Dynasty Warriors 2 (2000, single-player Musou and Free modes; PS2 edition)

Facts came from Wikipedia (DW2 and DW3 pages) and web-search summaries of a Koei wiki page (the wiki itself refuses automated reads).
Numbers not found are marked "(memory)" and listed in section 10. Later sequels' features are excluded on purpose (section 10).

## 1. Core idea

You are one named warrior dropped into a big open battlefield of hundreds of weak soldiers. You cut through crowds with
a short combo string and a charged area attack, defeat enemy officers (tougher fighters with a name and a health bar),
and reach the objective of the battle before your side's strength collapses. The feel is power fantasy: one fighter
beats dozens at a time, with a KO counter climbing. Cannot be removed: crowds of fodder that die in one or two hits,
officers that are real fights, a free-roaming battlefield, and the charge-up area attack.

## 2. Mechanics

- **Camera and view**: Third-person camera behind the fighter, free to roam anywhere inside the stage (looked up: free roaming). Lock-on: none (memory).
- **Movement**: Run on foot; jump (memory); mount a horse by standing next to it and pressing a button; riding is faster, gives higher-priority moves, makes you resistant to most ground attacks, and KOs made from the saddle do not count toward the KO total (looked up).
- **Normal attack string**: Repeated attack presses make a string of about 4-6 hits with a finisher that knocks crowds away (memory). Each character has one weapon type.
- **Charge attack**: Attack plus a direction held gives a heavier move that launches enemies (memory).
- **Musou gauge**: A bar that fills when you hit and are hit (memory); pressing the Musou button spends it on a big area attack; how long it lasts depends on how full the gauge is and how long the button is held (looked up). A guard that costs a small part of the gauge exists (looked up).
- **Guard**: Hold to block frontal hits (memory).
- **KO counter**: Count of defeated enemies; milestones give a bonus and a drop (memory).
- **Experience and level**: Defeating enemies raises the fighter's level, which raises health and attack (memory); levels carry between stages in the saved character (memory).
- **Pickups**: Defeated officers and soldiers drop meat/health restoratives and weapon or stat items (memory).
- **Weapon upgrades**: Collecting weapon pickups raises the weapon's strength in steps; the DW2 limit is not confirmed (the DW3 limit of 4 was found, so DW3's count must not be assumed) (memory).
- **Morale and bases**: Each army has a morale; defeating officers lowers the enemy's and a gate-captain's base opens a route; cutting enemy lines stops reinforcements from being called (looked up in general terms).
- **Stage objectives**: Defeat the enemy commander, survive, or reach a goal; some stages add timed events such as an ambush or an ally under attack (memory).
- **Time limit**: Each stage has a time limit (memory).
- **Game modes**: Musou Mode follows the chosen officer's story stage by stage; Free Mode replays stages already cleared (looked up). Both appeared first in this game (looked up).
- **Saving and UI**: Character data saved on a memory card; HUD shows health, Musou gauge, KO count, a minimap with ally and enemy dots, and a morale/time readout (memory).

## 3. Themes and features

- Large ancient-war battlefields in a civil-war age, grand and heroic in tone.
- Three armies of equal footing plus a rebel group; the player picks a side's fighter.
- 28 playable fighters, 9 of them chosen by default and 14 new to the series (looked up).
- Rival officers with taunts and a story line before and after each stage (memory).
- Single player only; no co-op or versus (two-player arrived in DW3, looked up).
- Rock-style music over fights (memory).

## 4. Level layout and count

- **Count**: 8 stages in the story mode, running over a 50-year span from 184 to 234 (looked up).
- **Shape**: One open arena per stage: a field with a fortress or camp on each side, gates, bridges, and a few narrow passes (memory). Roughly 3-6 minutes of fighting per stage when played quickly (memory).
- **Progression**: Stages are played in story order for each fighter's army; each clear unlocks the stage in Free Mode (looked up).
- **Gates**: Win by killing a named commander or surviving the timer; gate captains guard entrances and their defeat opens the route (memory).
- **Pacing**: Rising enemy officer count; an ambush or reinforcement event mid-stage; the commander at the far end (memory).
- **Run length**: A full playthrough of one army is a few hours (memory).

## 5. Everything with AI

Health class: light = dies in 1-2 hits, medium = 5-10, heavy = 10-20, boss = long bar. All replacements are fantasy
creatures so no real person appears; where our model exists it is named.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Foot soldiers (huge crowds, in three armies and a rebel group) | Stand in formations or walk toward the nearest enemy; one swing then retreat or hold; light health, tiny damage; spawn from bases in waves (memory); knocked flying by the string finisher | **Capling swarm** [`mushroom_walker`] in two colours per side |
| E2 | Archers on walls and in groups | Hold a spot; fire volleys when the fighter is in sight within about 20 m (memory); light health | **Ledge goblin** [`goblin`] with a sling |
| E3 | Cavalry units | Fast charge along a line, knock down; light-medium health (memory) | **Gristle runner** [`alien_crawler`] packs |
| E4 | Gate captains (guard the base) | Stand near a gate with a bigger weapon; medium health; defeating one opens the base and lowers morale (memory) | **Shieldback** [`giant_beetle`] with a bar |
| E5 | Ordinary named officers (most of the 28 fighters, as enemies) | Walk to the fighter once seen; 3-5 hit strings with a tell; guard, jump, and sometimes use a charge attack; medium to heavy health; a taunt when met; drop an item on defeat | **Trio of officer kinds**: armoured [`knight_enemy`], axe giant [`orc_brute`], long-limbed duelist [`skeleton_warrior`] |
| E6 | Fast duelist officers (bow, spear, twin blades) | Faster strings, more dodging, medium health | **Wasp duelist** [`wasp_swarm`] one wasp, big |
| E7 | Heavy officers (huge weapon, high damage) | Slow strong swings, knock-down; heavy health | **Stone giant** [`stone_golem`] |
| E8 | Strategist officers | Keep away, throw ranged or area attack with a charge-up; light-medium health | **Ember imp** [`imp`] with a blast pot |
| E9 | Commander of each side (stage boss) | Long health bar; uses Musou-like area attack when low; rides a horse in some stages (memory); defeat ends the stage | **Wyrm** [`wyrm`] and **ashwing** [`dragon_red`] as two commander looks |
| E10 | Allied soldiers and allied officers | Fight the enemy nearest them; follow a line to the objective; allied officers can be lost, which loses the stage in some stages (memory); the player is never ordered by them | Same models in the player's colour: **Capling swarm**, **Shieldback**, **Ledge goblin** |
| E11 | Allied commander | Stays near the base; stage lost if killed (memory) | **Stone giant** in the player's colour |
| E12 | Horses (loose, rideable) | Stand near the player; mount on a button | **Goat** [`goat`] (a large coloured one) |
| E13 | Special-event units (ambush squads, flame traps, fire arrows) | Spawn at a stage time or position (memory) | Reuse E1-E3 with a data tag |

## 6. Goals and achievements

Win: reach the stage objective. Lose: the fighter is defeated, the allied commander falls, or time runs out (memory).

Achievement kinds (our words):
1. Clear every stage of one army's story.
2. Clear a stage with no recovery pickup used.
3. Reach a KO count of 100 in one stage.
4. Reach a KO count of 500 in one stage.
5. Defeat 10 officers in one stage.
6. Defeat the enemy commander in under half the time limit.
7. Open every base in one stage.
8. Ride a horse for 200 m.
9. Defeat 20 enemies from the saddle (does not count toward KO, so stand-in: defeat a commander mounted).
10. Fill and spend the Musou gauge 10 times in one stage.
11. Reach a high fighter level.
12. Upgrade the weapon to its top step.
13. Defeat an officer with one Musou attack.
14. Unlock every fighter.
15. Replay all cleared stages in Free Mode.
16. Finish a stage without being hit by an archer volley.
17. Finish a stage with all allied officers alive.
18. Defeat three officers in 10 seconds.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| All 28 fighters and their historical and novel identities (real historical people and a literary cast) | 28 generic fantasy warriors named by a role + animal-plant look; models from section 5 |
| The three kingdom names, rebel group, banner colours and emblems | Three invented armies with colour banners (data in the record) |
| Each stage's specific battle, map, date, order of objectives and the scripted events | Eight invented battlefields described only by counts and style in section 4 |
| Story cutscenes, taunts and dialogue | New short text lines in the record |
| Music and voice acting | Our own music_walk style tracks; no voice |
| Specific signature weapons and Musou move names | Generic weapon words and our own move names |
| Series logos, the "Musou" word as a mode name | "Rampage" |

Not-allowed list for a building agent: real or literary characters' names or looks, the exact stage list, any original map shape, the exact weapon or item lists, any original music.

## 8. Match against what we already have

Base to run on: the **walking sim** (third-person camera, fixed levels) has the camera but no enemies; the **block sandbox** has the whole combat AI but first person only and a block world. Neither can host a crowd brawler as is. Route (b) of the Dark Souls breakdown applies: move combat onto fixed levels, or build third person in the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person free camera | Walking sim follow camera (`game.cpp`) | 50 | Exists in walking sim only; no combat there |
| 2 Run and jump | `game.cpp _move` | 80 | Values only |
| 3 Horse mount | `rideable` flag in `creatures.json` (flag only) | 5 | Ride state, faster speed, saddle immunity |
| 4 Attack string | `sandbox.cpp attack` (one swing 0.45 s) | 30 | Multi-hit string with timing and clip |
| 5 Charge attack | none | 5 | Held-attack launch move |
| 6 Musou gauge | `survival.cpp` meters (hunger, xp bar) | 25 | New fill-on-hit bar and area attack (`area` data attack exists) |
| 7 Guard | armour share (`hurt`) | 5 | Raise to block front hits |
| 8 KO counter | kill stats per kind | 40 | Show it on the HUD |
| 9 Experience and level | `survival.cpp add_xp` | 55 | Make levels give health and attack |
| 10 Pickups | drops [item,min,max,chance] | 65 | Data change plus meat/weapon items |
| 11 Weapon upgrades | tool wear and tiers in `items.json` | 30 | Pickup raises a tier |
| 12 Morale and bases | none | 0 | New counter and gate-captain trigger |
| 13 Stage objectives | goal and `LEVEL CLEAR` (walking sim) | 35 | Add commander-defeat win and timer |
| 14 Time limit | none in walking sim | 10 | Clock and lose state |
| 15 Modes (Musou, Free) | `next` chain and CONTINUE | 35 | Free mode = level select (none yet) |
| 16 Saving and HUD | sandbox save and HUD | 40 | Sandbox only; walking sim has one label |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Foot soldiers | hostile creatures, `Mobs` (cap 8 hostile) | 30 | Cap and spawn are far too low for hundreds; needs a crowd limit |
| E2 Archers | `ranged` behaviour | 60 | Same code |
| E3 Cavalry | `hostile` with high speed (kiln hound 3.0) | 55 | Data change plus knockdown |
| E4 Gate captains | hostile with data attacks | 40 | Add base-open on death |
| E5 Ordinary officers | `attacks` with windup | 55 | Strings and guard needed |
| E6 Duelists | data attacks | 45 | Dodge missing |
| E7 Heavy officers | `boss` code, slam | 55 | Same |
| E8 Strategists | ranged/teleport | 50 | Area charge |
| E9 Commanders | `boss` code (unused) | 50 | Boss bar exists |
| E10 Allied soldiers | pets fight hostiles within 10 m | 25 | Allied side faction missing |
| E11 Allied commander | none | 0 | Loss rule |
| E12 Horses | none | 5 | Ride |
| E13 Event units | spawning rules | 20 | Timed and placed spawns missing |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open battlefield arena | block world or fixed level | 40 | Block level with level editor, no creature placing |
| F2 Eight stages | records chained with `next` | 45 | Needs level editor palette |
| F3 Bases and gates | `gate` markers (walking sim) | 20 | Hold bases with creatures |
| F4 Fighters (28 choices) | `h_*` and `s_*` bodies | 70 | Character select missing |
| F5 Story text between stages | none | 5 | New |
| F6 Auto-player | `sandbox_bot` | 25 | Needs combat bot |

Counts: 16 mechanics, 13 AI, 6 features = 35. At 80 or more: 1 of 35 (3%; only row 2).

## 9. To build (everything under 80)

### Code
1. **Combat on fixed levels or third-person block sandbox** (F1 40, 1 50, 4 30, E1-E9).
2. **Crowd spawner with large caps and cheap far-away AI** (E1 30, E10 25, E13 20).
3. **Attack string, charge attack and Musou gauge area attack** (4 30, 5 5, 6 25).
4. **Factions and allies on a side** (E10, E11, 12 0).
5. **Stage rules: commander win, timer, lose, bases** (12 0, 13 35, 14 10, F3 20).
6. **Horse ride** (3 5, E12 5).
7. **Character select and Free Mode** (15 35, F4 70).
8. **Crowd brawler bot** (F6 25).

### Model / art
- Banner colour variants of E1-E4 (data tint only).
- `picture wanted: a wide shot of one army camp for the stage palette`.

## 10. Not verified

- Looked up: Wikipedia (DW2: release, modes, 28 characters, 9 defaults, 14 new, the 8 stages with dates; DW3: what came later, 4-level weapons, two-player), web-search summary of a Koei wiki page (horse, Musou gauge).
- Still from memory: combo length, charge attack, lock-on, guard, level-up, drops, weapon upgrade steps and cap, morale and gate-captain rules, time limit, stage length, ambush events, HUD, music style, enemy ranges.
- From WHAT_WE_HAVE: all scores. Code not opened.
- Edition: no DW3 or later features included (no two-player, no musou-per-weapon level 4 assumed).
- Owner decision: the Musou attack's big area crowd-clear is the signature; kept, renamed "Rampage".
