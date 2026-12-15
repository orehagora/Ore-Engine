# Breakdown: Hotline Miami (2012, single-player)

Looked up 28 Nov 2026 on Wikipedia (the game page, gameplay section) and web-search summaries (GameSpot and Giant Bomb snippets for chapter, weapon and mask counts). Fandom, Giant Bomb pages, StrategyWiki and the Cutting Room Floor were not read. Anything marked (memory) is listed in section 10.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`. Edition: the 2012 first game only; the sequel's added playable characters, levels and weapons are not used.

## 1. Core idea

A top-down, fast, brutal action game where one hit kills you and one hit kills nearly every enemy. Each level is a building of rooms full of armed guards; you plan a route, burst in, kill everyone in seconds and, when you die, restart the floor at once. Score comes from fast chains and varied kills. Masks you pick give small special abilities. What cannot be removed: the top-down view, one-hit deaths both ways, instant restart, floors of rooms with patrols, and the score chain rating.

## 2. Mechanics

### Camera and view
- **M1 Top-down view**: a fixed overhead camera on a 2D pixel-art scene (Wikipedia).
- **M2 Camera pull (new mechanic)**: holding a key slides the view ahead of the player to see farther (memory).
- **M3 Lock-on**: you can lock onto an enemy without manual aiming (Wikipedia).

### Movement
- **M4 Move on a plane (new mechanic)**: 8-direction walk, no jump, no sprint (memory); doors are walked through or kicked.
- **M5 Door tricks**: knocking an enemy down with a door (Wikipedia).

### Combat
- **M6 One-hit kills**: one attack can kill the player or an enemy (Wikipedia).
- **M7 Melee and ranged weapons (melee attacks, shooting)**: crowbars and firearms (Wikipedia); 3 groups: melee blunt and edged, firearms, thrown (search summary); about 35 weapons (search summary, Giant Bomb).
- **M8 Finishing moves (new mechanic)**: a downed enemy is finished by a stomp or a weapon-specific kill (Wikipedia: finishing move).
- **M9 Human shield and wall kick (new mechanic)**: grab an enemy as cover, or kick one into a wall (Wikipedia).
- **M10 Throwing**: throw a held weapon (a brick killing two enemies is an achievement, Wikipedia).
- **M11 Noise (noise detection)**: loud guns draw nearby guards; silenced weapons do not (memory).
- **M12 Ammo limits**: guns have a clip with no reload; empty guns are thrown (memory).

### Resources and score
- **M13 Masks (new mechanic)**: choose an animal mask before each chapter; masks give small abilities such as faster finishing or better visibility (Wikipedia); 26 masks (search summary, Giant Bomb); unlocked by high scores or found in levels (search summary).
- **M14 Score and combo**: points for kills, bonuses for method and speed of several kills (Wikipedia); a combo timer (memory).
- **M15 End-of-chapter rating (missions)**: a tally, letter grade and play-style label (such as coward or sadist) (Wikipedia).
- **M16 Unlocks**: high scores unlock masks and weapons (Wikipedia).

### World and rules
- **M17 Chapters and floors (new mechanic)**: 19 chapters (GameSpot via search), each a building of several floors (Wikipedia).
- **M18 Phone message mission**: each chapter opens with a call giving a place and a job (Wikipedia).
- **M19 Instant restart**: dying restarts the floor or level in a moment (Wikipedia).
- **M20 Drug-like visual warping (screen warp)**: wavy colours and a pulsing screen (memory).
- **M21 Alternative character (new mechanic)**: a late chapter plays a different fighter who only uses a knife (Wikipedia).
- **M22 Between-level interludes (new mechanic)**: a safe place with shop-like visits and story talks (memory).
- **M23 Achievements**: challenge-based (Wikipedia).
- **M24 Music (music and ambience)**: synth tracks tied to each chapter (memory).

## 3. Themes and features

- A late-1980s coastal city in neon pink and blue; violent, drugged, dream-like.
- Tone: grim, ironic, ends with a reveal that blames the player's bloodlust.
- Modes: single-player story, a harder unlock (memory).

## 4. Level layout and count

- **F1 Chapters**: 19 (search summary; Giant Bomb says over 20, counts differ).
- **F2 Floors per chapter**: 2-4 floors, each cleared before the next (memory).
- **F3 Floor design rule**: a flat plan of connected rooms with doors and corridors, 6-20 enemies per floor (memory), a patrol or two, a gun-holder in a doorway, loose weapons lying in rooms. Style only, not a copy of a floor.
- **F4 Boss chapters**: several chapters end in a boss fight in a closed room (Wikipedia mentions bosses); about 4 (memory).
- **F5 Order**: fixed, each unlocked by finishing the last.
- **F6 Pacing**: ten-second to two-minute clears with instant retries; interludes between.
- **F7 Run length**: about 4-6 hours (memory).
- **F8 Chapter order**: a prelude, chapters 1-15 as the first fighter, then 4 chapters as the second fighter; two extra chapters were added in a later update (looked up; sources count 19 to 20 chapters).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Prelude: a short training room (indoors) (memory) | one small floor | about 2-5 minutes (memory) | moving, hitting, picking up and throwing, door knock-downs |
| 2 | Chapter 1: a gang-held apartment building (indoors, apartment rooms) (memory) | 2-3 floors (memory), 6-20 guards a floor | about 10-15 minutes (memory) | melee and gun guards, the score chain, the grade screen, the first mask pick |
| 3 | Chapters 2-5: other gang buildings (indoors: clubs, offices, homes) (memory) | 2-4 floors each | about 10-15 minutes each (memory) | dogs, heavier thugs, patrols, more masks and weapons |
| 4 | Chapters 6-15: larger and harder buildings with bosses (indoors) | 2-4 floors each, about 4 boss rooms (memory) | about 12-20 minutes each (memory) | bosses in closed rooms, sleepers, long guard lines, top grades |
| 5 | The second fighter's 4 chapters (indoors) | 2-4 floors each | about 10-15 minutes each (memory) | knife only, a different way through known kinds of building |
| 6 | Two extra chapters added later (indoors) | 2-4 floors each | about 10-15 minutes each (memory) | harder guard mixes |

**Unit 1 for our build**: unit 2 with the prelude folded in: indoors, a two-floor apartment building of small rooms and corridors (about 30 x 20 m a floor), 6-10 guards a floor, about 10 minutes first time (memory).

picture wanted: a top-down floor plan sketch showing rooms, doors, patrols and weapon pickups.

## 5. Everything with AI

Health numbers are one hit for nearly all (Wikipedia), others memory.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Melee guards | Walk toward you when they notice; one hit kills them and you; may be knocked down by a door (Wikipedia, memory for details) | **Hollow brawler** [`zombie`] |
| E2 | Pistol guards | Shoot from range when they see you; one hit kills you (memory) | **Bone gunman** [`skeleton_warrior`] |
| E3 | Rifle and shotgun guards | Fire bursts, stand still or patrol (memory) | **Bone gunman** with a wider spread |
| E4 | Dogs | Fast, bite and chase; weak (Wikipedia names dogs as an enemy type) | **Kiln hound** [`shadow_hound`] |
| E5 | Heavier thugs | Take two hits or a stomp; hit hard (memory) | **Boiler brute** [`armoured_ogre`] |
| E6 | Bosses | Fixed room fights, each with a pattern (Wikipedia mentions bosses; patterns memory) | **Hulk captain** [`stone_golem`], **blade rider** [`knight_enemy`] |
| E7 | Sleepers, drunks and idle guards | Stand or sit until a noise; wake slowly (memory) | Same, with a hush rule on [`zombie`] |
| E8 | Alert and ally call | A guard who sees you shouts and turns others (Wikipedia: AI reactions range from immediate to none) | Alarm shout rule |
| E9 | Player | Silent masked fighter | our player body (top-down) |

## 6. Goals and achievements

- **Goal**: finish every chapter and reach the end; score is secondary (Wikipedia).
- **Win**: finish the last chapter.
- **Lose**: a single hit; instant retry.

**Unit 1 must-complete** (each one a check can tell is done):
- Kill every guard on floor 1 and take the stairs to floor 2.
- Kill every guard on floor 2.
- Pick up a dropped gun and kill a guard with it.
- Knock a guard down with a door.
- Walk back to the exit to end the chapter and see the grade screen.

Achievement kinds (our words):
1. Finish each chapter.
2. Earn the top grade in a chapter.
3. Kill two with one throw.
4. Finish a floor with no gun.
5. Finish a chapter with only fists.
6. Never be seen on a floor.
7. Kill ten in one chain.
8. Unlock all masks.
9. Unlock all weapons.
10. Beat each boss.
11. Finish with no death.
12. Use a door to kill.
13. Use a human shield for five kills.
14. Win with a mask that slows you.
15. Find all hidden pickups.
16. Finish in a set time.
17. Complete the knife-only chapter.
18. Finish the game in one sitting.
19. Defeat a boss without taking a hit.
20. Reach a chain score target.
21. Clear the first floor of the first chapter.
22. Kill a guard with a door.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, characters, bosses, phone voice, story and twist | New names and story |
| Specific chapters and floor plans | Our own, from section 4 rules |
| The animal masks as drawn and named | Our own masks, own animals |
| Weapon list as such | Our own weapon kinds, plain names |
| Music, neon art, pixel look, distortion styling | Ours |
| The 19-chapter structure | Our own count |

Not allowed: no copy of a floor, character, boss, mask design, soundtrack, phone message or story twist.

## 8. Match against what we already have

Base it would run on: the **walking sim**, fixed levels, with `"top_down"`, `"combat"`, `"melee"`, `"guns"`, `"stealth"`, `"bots"` and `"bosses"` (rescored 30 Nov 2026 against WHAT_WE_HAVE: top-down, walking-sim combat, guns, stealth guards and shooter bots now exist).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down view | top_down_mode | 85 | as is |
| M2 Camera pull | none | 10 | a held key slides the view ahead |
| M3 Lock-on | lock-on (orbit camera only) | 40 | lock-on with the top-down camera |
| M4 8-way move | top_down `"move": "eight"` | 90 | faster speed, data |
| M5 Door tricks | level piece `door` opens on touch | 30 | a door that knocks a guard down |
| M6 One-hit kills | walking-sim combat `health` and damage | 80 | health 1 both ways |
| M7 Weapons | melee weapons as data, guns kinds | 85 | our weapon list |
| M8 Finishing | melee stagger | 20 | a finish on a downed guard |
| M9 Shield and kick | none | 0 | New |
| M10 Throwing | guns `throwing` (frag) | 55 | throw the held weapon |
| M11 Noise | stealth hearing, `Stealth::make_noise` | 55 | guns do not call make_noise yet |
| M12 Ammo limits | guns `mag`, `ammo` | 80 | no reload: data |
| M13 Masks | character `classes` with `feeds` | 60 | a mask pick screen per chapter |
| M14 Score and combo | `score_counter`, `killstreaks` | 60 | a combo timer |
| M15 Rating | mission results screen with a `grade` | 85 | as is |
| M16 Unlocks | roguelike `unlockables` | 55 | unlock by score |
| M17 Chapters and floors | level chain `next`, level piece `exit` | 70 | no record uses `next` yet |
| M18 Phone message | mission briefing panel | 80 | as is |
| M19 Instant restart | `instant_retry`, continue points | 70 | restart the floor on death |
| M20 Visual warp | `screen_warp` | 85 | as is |
| M21 Alt character | a second record with another body | 40 | knife-only rule |
| M22 Interludes | fixed level with `talk` people | 50 | shop-like visits |
| M23 Achievements | list per record | 80 | Data |
| M24 Music | two loops | 35 | More tracks |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Melee guards | walking-sim combat hostile as stealth guards | 85 | data |
| E2 Pistol guards | shooter_bot_brain with guns, sight | 80 | one-hit shot |
| E3 Rifle guards | bots `burst`, scatter kind | 80 | data |
| E4 Dogs | `shadow_hound` packs | 85 | Data |
| E5 Heavy thugs | hostile, higher health | 75 | two hits |
| E6 Bosses | boss_phases | 80 | data |
| E7 Sleepers | stealth guard standing at its post | 70 | a sitting state |
| E8 Alert shout | stealth `call` 10 m | 85 | as is |
| E9 Player | player actor, top-down | 75 | our body |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 19 chapters | level chain | 60 | level set |
| F2 Floors | fixed level, `exit` to the next | 70 | room layouts |
| F3 Room design | fixed level + top_down `rooms` | 70 | authoring |
| F4 Boss rooms | boss `arena` | 80 | as is |
| F5 Fixed order | level chain `next` | 70 | chain |
| F6 Pacing | `instant_retry` | 30 | design |
| F7 Run length | minutes per game | 5 | More content |
| F8 Chapter order with a second fighter | level chain, a second record | 50 | the switch of fighter is new |

Counts: mechanics 24 + ai things 9 + features and layout 8 = 41 rows. At 80 or more: 16 of 41 (39%). Mechanics 9/24 (M1, M4, M6, M7, M12, M15, M18, M20, M23), AI things 6/9 (E1, E2, E3, E4, E6, E8), features 1/8 (F4) (was 2 of 40, 5%, before the 30 Nov 2026 rescore).

## 9. To build (everything under 80)

Code
1. Close fight extras: door knock-downs, finishing a downed guard, human shield and wall kick, throwing the held weapon (M5 30, M8 20, M9 5, M10 55).
2. Noise from guns into stealth hearing; sitting sleepers (M11 55, E7 70).
3. Score chain with a combo timer, mask pick per chapter, unlock by score (M14 60, M13 60, M16 55).
4. Floor restart on death and the chapter chain with a second fighter (M19 70, M17 70, F1 60, F2 70, F5 70, F8 50, M21 40).
5. Lock-on and a camera pull in the top-down view (M3 40, M2 10).
6. Interlude levels (M22 50).

Model / art
- Mask set (new models), floor tile set, a dozen weapon props.
- picture wanted: the end-of-chapter rating screen layout.

## 10. Not verified

- 30 Nov 2026 deepen pass: one web search (summaries of Giant Bomb's chapter list, Wikipedia via Wikiwand, ludo.guide): a prelude then chapters 1-15 as the first fighter, 4 as the second, two extra chapters added later; counts 19 or 20. Added: the unit table and unit 1 line, F8, Win and the unit 1 must-complete list, achievements 21-22 (unit 1), bracket ids on 13 section 2 names. New (memory) marks: every unit's kind of building, floor counts and minutes (the first chapter as an apartment building is from memory). Rescored 35 section 8 rows (5% -> 39%).
- Looked up: Wikipedia Hotline Miami (top-down, one-hit kills, finishing, human shield, masks, scoring, lock-on, achievement, bosses and dogs as enemy kinds, alternative knife-only character, 19 chapters per a GameSpot snippet); search summaries (about 35 weapons, 26 masks, three weapon groups).
- Still from memory: camera pull, ammo and noise rules, enemy kinds E2, E3, E5, E7, floor counts, enemy counts per floor, boss count, interludes, run length, distortion effect, combo timer.
- Edition: only the first game; weapon and mask counts may include sequel items if the snippet mixed them.
- Read in our project: only `WHAT_WE_HAVE.md`.
- For the owner to decide: the one-hit-kills-both-ways rule is the game's trademark; kept, with everything else changed.
