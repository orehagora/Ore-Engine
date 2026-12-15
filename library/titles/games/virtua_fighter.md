# Breakdown: Virtua Fighter (1993, the first game; one player against an AI opponent)

Facts came from Wikipedia (the game's article) and web-search summaries naming Sega Retro, Pixel Twelve and Hardcore
Gaming 101 (their pages were not readable or not opened). Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Later games in the series (the second game's moves, escape, extra characters) are not included. Numbers not confirmed are marked "(memory)".

## 1. Core idea

A one-on-one fight in a raised square ring, seen from the side by a camera that follows the action. You have a stick and
three buttons (punch, kick, guard); the stick plus a button gives a different move depending on direction and distance.
There are no special effects or magic: it is spacing, timing, guarding and throwing. A round ends by knockout, by
pushing or knocking the other fighter off the ring (a ring-out), or by having more health when time runs out; the match is
best of three rounds. Take away the three-button move set, the ring edge, or the 3D body-based hits and it is just a
side-view brawler.

## 2. Mechanics

**Camera and view**
- **Dynamic side camera (camera zoom)**: it zooms, pans and swoops with the two fighters; fighting happens on a 3D stage but movement is mostly on one line between the two (the article calls it 2D movement in a 3D world).
- **Replays (new mechanic)**: after a finishing hit, a replay from several angles.

**Movement**
- **Walk toward / away (walking)**: stick left and right relative to the opponent; **crouch** and **jump** on the stick up and down (memory).
- **Side step (new mechanic)**: only in later games, not claimed here.

**Controls**
- **Stick and three buttons (new mechanic)**: punch, kick, guard. Different button and stick combinations, and the situation (close, far, opponent down, in the air), give each character many moves.

**Combat**
- **Strikes (melee attack)**: high, mid, low punches and kicks, some with short combos (memory for the counts).
- **Guard (blocking)**: holding guard blocks hits; low hits need a crouching guard (memory).
- **Throws and holds (new mechanic)**: close-range grabs (memory for input).
- **Knockdown and recovery (knockback)**: a hard hit knocks down; the fighter gets up after a moment (memory).
- **Fighting styles (character select)**: eight fighters each with a different martial-arts base; the boss mixes all of them.

**Round and match rules**
- **Best of three rounds (fighting rounds)**: a match goes to the first to win two rounds.
- **Three ways to win a round (ring out)**: knockout, ring-out, more health at time-up.
- **Round timer (match clock)**: 30 seconds (found in a search summary; the article does not give it).
- **Tie-break (new mechanic)**: if a draw by double knockout leaves rounds level, an extra round is played in a very small ring where one hit decides it (search summary).
- **Ring-out**: the ring has no walls; leaving it loses the round.

**Single-player flow**
- **Eight fights in a fixed order (tournament)**: all eight fighters; one of them is a duplicate of the player's own chosen fighter. After them a boss, who is a hidden last fight (search summaries disagree on whether she is an ordinary final or a bonus stage with no continue).
- **Continue (game over)**: arcade coin-up to continue (memory).

**Saving and UI**
- Arcade: no saving; health bars at top, round markers, timer in the middle (memory for layout). Home port record saves: not covered.

## 3. Themes and features

- Martial-arts tournament with eight styles from different countries, plain low-polygon fighters, flat colours.
- Ring set in outdoor and indoor stages: grass, sand, stone floors (each stage a flat surface of different material; memory).
- Camera-led presentation and replays are a headline feature (first fully 3D polygon fighting game on Sega Model 1, wireframe and flat-shaded quads, motion captured).
- Short matches, single-credit pacing.

## 4. Level layout and count

- **Stages**: one ring per fighter (about eight, memory), all the same kind: a square raised platform with open edges and a backdrop around. No map to copy: record as "square ring, no walls, a different floor and backdrop per fighter".
- **Order**: eight fixed fights, then the boss; length about 15-20 minutes for a full run (memory).
- No levels connect; each fight is self-contained.

**Units in play order** (the original's own units; sources in section 10). Each unit is one match in a raised square fighting ring on an outdoor or indoor backdrop:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Fight 1: raised square fighting ring, open edges | ring about 10 x 10 m (memory); best of three 30 s rounds | about 2 minutes | punch, kick, guard, throws, ring-out, the round rules |
| 2 | Fights 2-4: a new ring floor and backdrop each | the same ring size | about 2 minutes each | faster AI reactions, more guarding (memory) |
| 3 | Fights 5-8, one of them the mirror of the player's fighter | the same ring size | 2-3 minutes each | The AI punishes missed moves and throws more (memory) |
| 4 | Boss fight: a ring of its own (memory) | the same ring size | 2-3 minutes | an opponent with every style's moves |
| 5 | Tie-break round, only after a draw | a very small ring | under 1 minute | one hit or one push decides the round |

A full run of eight fights and the boss takes about 15-20 minutes (memory).

**Unit 1 for our build**: fight 1: one raised square fighting ring with open edges, best of three 30-second rounds against the easiest AI, about 2 minutes.

## 5. Everything with AI

Class: The AI opponent must fight under the same rules as the player: same move set, same ring, same timer.

Behaviour for the AI (memory for numbers, the sources give none): keeps a spacing of about one body length; approaches and
retreats; mixes high, mid and low attacks; guards when you attack; throws at close range; punishes a missed move; harder
opponents react faster and guard more. Difficulty rises with each of the eight fights.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Eight martial-arts fighters, one per style | Each uses one fighting style: different reach, speed, throws; all use punch, kick, guard | Eight new fighter models (new model each: e.g. stocky bearded brawler, lean hooded monk, wiry acrobat, heavy wrestler) built from the kit's parts, new names, one invented style each; not the existing streamer presets |
| E1a | Short-range power striker (memory) | Slow start-up, high damage elbows and shoulder hits; wins up close; hard to play well | new model: square-jawed fighter in plain sash |
| E1b | Fast light striker (memory) | Quick weak hits in strings, low health feel; keeps moving | new model: slim fighter, long braid, slippers |
| E1c | Combo striker, older master (memory) | Fast hand strings, quick mid and low mixes | new model: grey-bearded fighter in loose robe |
| E1d | Heavy wrestler (memory) | Slow, long reach grabs, many throws, big damage per throw | new model: huge fighter in trunks and boots |
| E1e | Heavy brawler (memory) | Slow, strong knees and headbutts, throws from close | new model: tanned bulky fighter, cap, overalls |
| E1f | Ninja-style acrobat (memory) | Fastest walk, jumps and flips, quick throws, low damage | new model: masked fighter in dark wraps |
| E1g | Kick fighter (memory) | Long fast kicks, high and mid, keeps distance | new model: tall fighter in sports jacket |
| E1h | Kick and fist fighter (memory) | Fast punches and kicks, good at mid range | new model: wiry fighter in leather vest |
| E2 | Mirror of the player's character | Uses the player's own move set | A recolour of the player's chosen body with a new name |
| E3 | Final boss (silver body, mixes all styles) | Last fight after eight; uses every style's moves; hard AI | **Mirror golem** [`mech_walker` scaled down, brushed steel] with random picks from all eight move sets |
| A1 | Other human player (versus mode) | Replaced by the same AI fighters | The AI above |

## 6. Goals and achievements

- **Goal**: beat all eight opponents, then the boss.
- **Win**: a match is won by taking two rounds (knockout, ring-out or more health at time-up).
- **Lose**: losing two rounds loses the match; without a continue the run ends.

**Unit 1 must-complete** (each one a check can tell is done):
- win fight 1 (two rounds taken);
- win one round by knockout;
- land one throw;
- block at least 5 hits with the guard in that match.

Achievements: first round won; match won; round won by ring-out; round won by knockout; round won by time; round won in
under 10 seconds; match won without losing a round; match won by two ring-outs; all fighters beaten in a row; boss
beaten; a win using only guard and throw; win after being down on health; win after a draw tie-break round; win without
using the jump; win with every fighter in turn; fight finished with nothing but one button; win using only low attacks;
win with the replay watched; all of them on hard.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The eight fighters, their names, looks and stories | Section 5 E1 and E1a-E1h, new names and styles |
| The ring stages and their backdrops per fighter | Our raised square ring with new floors and backdrops (section 4 units) |
| The boss and her look | Mirror golem (E3) |
| The real martial-art style names used for each fighter | Invented style names (e.g. "hard fist", "crane step") |
| Stages, backdrops, music | New ring floors and backdrops from props; new music |
| The game's name and logo | New title |
| The move lists (exact combinations) | New move lists written for ours |

Not allowed for a building agent: character names, the boss, the exact move inputs, stage layouts and backdrops, music, the series name.

## 8. Match against what we already have

Base: the walking sim for a fixed arena or the block sandbox; neither has a two-body fight. No fighting-game base exists; third person is walking sim only; combat is sandbox only (WHAT_WE_HAVE section 0).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera that follows both | third-person follow camera (`main.cpp camera`) | 25 | Needs two-target framing, zoom, replay angles |
| M2 Walk toward / away | walking sim `_move` | 50 | Lock to a line, face the opponent |
| M3 Jump and crouch | jump exists; no crouch | 40 | |
| M4 Three-button move set | one swing kind only | 5 | New move system |
| M5 Guard | none (no block) | 0 | New |
| M6 Throws | none | 0 | New |
| M7 Hit and hurt boxes by limb | creature boxes only | 10 | New |
| M8 Knockdown and get up | creature flinch, knockback | 20 | |
| M9 Health bars both sides | sandbox hearts, boss bar | 40 | Bar drawing exists; need two |
| M10 Round timer | none | 0 | New |
| M11 Best-of-three rounds | none | 0 | New |
| M12 Ring-out | fall out of world respawn | 35 | Turn into a loss rule |
| M13 Tie-break round | none | 0 | |
| M14 Replay from other angles | none | 0 | Needs recording |
| M15 Fixed fight order and continue | level chain `next` | 40 | |
| M16 Mocap-like body animation | kit actors, 5 clips | 15 | Need a fight clip set |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 (E1a-E1h) Eight styled fighters | streamer kit bodies, melee creature AI | 20 | Bodies exist (91); AI and moves new |
| E2 Mirror fighter | same body | 25 | |
| E3 Boss | boss code, unused | 20 | |
| E4 AI that spaces, guards, throws | hostile chase and strike | 15 | New decision loop |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Square raised ring | `platform_floating`, `landing_pad` | 70 | Flat props, no edge rule |
| F2 Different floor per fighter | textures grass, sand, flagstone | 85 | Data |
| F3 Backdrops | level pieces | 75 | Reuse |
| F4 Title and menu | main menu | 70 | Rename |
| F5 Match flow and end screen | `win` event, LEVEL CLEAR | 50 | |

Counts: mechanics 16 (80+: 0), AI 4 (80+: 0), features 5 (80+: 1). At 80 or more: 1 of 25 (4%).

## 9. To build (everything under 80)

Code
1. A fighting base: two bodies, a facing line, a three-button move set, guard, throws, hit and hurt boxes, knockdown (M4-M8, M16, E1-E4).
2. Round rules: health bars both sides, 30 s timer, best of three, ring-out, tie-break round (M9-M13).
3. A fighter AI that spaces, guards, throws and scales in difficulty (E4, E1).
4. A two-target camera with zoom and replays (M1, M14).
5. Fixed run of eight fights and the boss (M15, F5).

Model / art
- A fight clip set for the streamer kit bodies (punch, kick, guard, throw, knockdown, get up).
- Mirror golem recolour (E3).
- picture wanted: a side view of two low-polygon fighters on a square ring with the ring edge, to check the camera framing.

## 10. Not verified

Looked up: Wikipedia (controls, three win conditions, best-of-three, eight fighters plus boss, a duplicate in the order, camera, Model 1, release dates). Search summary only: the 30 s timer, the tie-break round, the boss fight's disputed status.
From memory: crouch and jump inputs, throws, knockdowns, guard heights, stage count and floors, run length, continues, the HUD layout, the AI numbers. Sega Retro and similar sources refused or returned bot-check pages. Our project: only `WHAT_WE_HAVE.md` read. Deepen pass 30 Nov 2026: no new web search (the earlier summaries cover the round rules); added the unit table and split E1 into eight style rows. New (memory): ring size about 10 x 10 m, the style row behaviours E1a-E1h, minutes per fight, the boss having its own ring, AI difficulty per fight. Trademark flag: the boss mixing all styles is the game's signature; kept, look changed, owner to decide.
