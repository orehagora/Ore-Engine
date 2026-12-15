# Breakdown: Beat Saber (2019 full release, the VR rhythm game; motion becomes mouse and keys)

Facts come from Wikipedia's Beat Saber article, the Beat Saber Modding Group wiki (bsmg.wiki: ranking guide, map format pages) and web-search summaries (Meta blog, Android Central, Windows Central). Anything not found is marked "(memory)".
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.
Version note: the base game (2019) has one saber per hand and blocks, bombs and walls. Arcs and chains came with the OST 5 update; they are listed as optional extras and marked as later additions.

## 1. Core idea

Coloured blocks fly toward you down a lane in time with a song. You hold one saber per hand (one red-family, one blue-family) and slice each block with the matching saber, in the direction its arrow shows, on the beat. Bombs must be avoided and walls dodged with your head. A white energy bar fills on good cuts and drains on mistakes; empty it and the song ends. What cannot be removed: blocks locked to a song's beat, two colours matched to two hands, a cut direction per block, a swing that is scored by size and accuracy, and the dodge/avoid objects. Here the hands become a mouse (and keys) and the song is our own music.

## 2. Mechanics

**Input and view**
- **Two sabers**: one per controller, default red on the left and blue on the right, colours can be changed (looked up, Wikipedia).
- **Our input**: left mouse button = left saber, right mouse button = right saber; the mouse flick direction at the click gives the cut direction; keys as a second scheme (see M3).
- **Camera**: the player stands still on a platform and faces down the track; head movement is free (VR) (memory). Ours: fixed camera, mouse moves a small head-dodge offset.
- **Head tracking for walls**: a wall hurts when the player's head is inside it (looked up). Ours: a dodge key or mouse side-move.
- **Platform**: a small stage and a sparse neon environment per song (memory).

**Blocks and notes**
- **Grid**: blocks come in one of 12 positions on a 4 wide, 3 high grid (looked up, Wikipedia).
- **Colours**: two colours, each only cut by its own saber (looked up).
- **Arrow blocks**: must be cut in the arrow's direction, one of 8 directions (looked up).
- **Dot blocks**: can be cut from any side but not poked (looked up).
- **Bombs**: must not be hit; hitting one hurts the energy and breaks the combo (looked up).
- **Walls**: oncoming obstacles you pass through by moving your head; touching one drains energy and halves the multiplier (looked up; the multiplier halving is from the ranking guide).
- **Chains** (later addition): a lead block followed by smaller linked pieces; after the lead cut only touching the links matters; scores differently (looked up, Wikipedia and a search summary).
- **Arcs** (later addition): a thin line showing a suggested saber path between two blocks; scores differently (looked up).
- **Block speed and spawn**: blocks approach at a speed set per song and difficulty; timing is in beats (looked up, bsmg: map objects are timed in beats).
- **Block count and density**: set per song and difficulty; the song list shows note, bomb and obstacle counts and notes per second (looked up, bsmg).
- **Sliced block effect**: the block splits into two halves with a flash and a hit sound (memory).

**Scoring**
- **Cut score**: up to 115 points a block before the multiplier: up to 70 for the approach swing (about 100 degrees), up to 30 for the follow-through (about 60 degrees), up to 15 for how near the centre the cut lands (looked up, bsmg ranking guide).
- **Multiplier**: steps 1x, 2x, 4x, 8x (looked up). The combo counts needed to climb are 2, 4 and 8 cuts per step (memory).
- **Combo loss**: a miss, a wrong-direction or wrong-colour cut, a bomb or a wall halves the multiplier (looked up).
- **Miss**: scores 0 and breaks the combo (looked up).
- **Rank grades**: accuracy percent mapped to letters: SS 90-99.99, S 80-89.99, A 65-79.99, B 50-64.99, C 35-49.99, D 20-34.99, E below 20 (looked up, bsmg).
- **Perfect score**: a practical maximum is below 100% because it needs 115 on every block with no break (looked up).
- **Chain and arc points**: not found; guess small fixed points per link (memory).

**Energy and failing**
- **Energy bar**: white, starts half full, rises on good cuts, falls on wrong-direction or wrong-colour cuts, misses, bombs and walls; the song ends at empty (looked up, Wikipedia).
- **Gain and loss sizes**: a few percent per block, larger for bombs and walls (memory; exact sizes not found).
- **Fail screen and retry**: a quick restart (memory).

**Modes and settings**
- **Difficulty levels**: five per song: Easy, Normal, Hard, Expert, Expert+ (looked up, search summary).
- **Characteristics**: Standard (two sabers), One Saber, No Arrows, 90 degrees (blocks come from a 90 degree arc), 360 degrees (blocks and walls from all around) (looked up, search summary; platform support differs between sources).
- **Modifiers**: chosen before a song; some raise the score multiplier and some lower it. Examples: No Fail (play on at empty energy, score lowered), Super Fast Song (150% speed) (looked up, Wikipedia and bsmg). Others such as one-life modes (4 Lives, 1 Life) are memory-level (partly seen in bsmg).
- **Campaign**: a set of themed levels with goals (memory).
- **Party mode**: offline play on one machine with names typed after each song and a local leaderboard (looked up, search summary).
- **Online multiplayer**: other players play the same song side by side and compare scores (looked up that multiplayer exists; sizes and rules memory).
- **Custom songs and maps**: community maps load from a folder; the format is JSON of beat-timed objects (looked up, bsmg).
- **Songs**: the base game ships a handful of own tracks and sells packs by licensed artists (looked up, Wikipedia: Monstercat pack 2019, a metal band pack Dec 2024). Count of the base list: not found.
- **Explicit songs setting**: added 2024, opt in for ages 13 and up (looked up).

**Presentation**
- **HUD**: score, combo, multiplier ring, energy bar, accuracy percent, song progress ring (memory).
- **Lighting**: stage lights follow the beat via a light-show file (looked up: bsmg lists a lightshow file apart from the beatmap).
- **Sound**: each cut plays a hit tone; wrong cuts and bombs have their own sounds (memory).
- **Results screen**: score, rank, accuracy, max combo, new best (memory).
- **Calibration**: audio and visual latency offset setting (memory).

## 3. Themes and features

- A neon laser-blade look: dark stage, glowing coloured blocks, glowing sabers.
- The tone is energetic and music first, with no story.
- Our version: a PS1 low-poly neon tunnel with chunky blocks and two glowing bars as the blades.
- Songs by genre moods (electro, rock, calm) written by us.
- Modes kept: Standard, One Saber, No Arrows, 90 degrees, No Fail, Super Fast, Party.
- Environments change per song, with simple geometry (rings, pillars, floor grid).
- A score board per song; a campaign of linked levels is optional.

## 4. Level layout and count

- A "level" is one song and one difficulty: an object timeline over the song's length. It is not a place.
- Style: a straight track from the player into the distance, 4 lanes by 3 layers of block positions, walls spanning one to several lanes, bombs placed on the lanes between notes.
- Pacing: calm sections, build-ups with patterns (zigzags, stacks, doubles), a peak, an outro. Density rises with difficulty.
- Counts for the original: five difficulties per song and the five characteristics (looked up). Number of base songs: not found.
- Rules for ours: 8 own songs of 1.5-3 minutes, 3 difficulties each at first (Easy, Hard, Expert), 3 characteristics (Standard, One Saber, 90 degrees), 24 level files in data.
- Progression: free song select; optional campaign unlocking songs in order.
- Run length: one song, 1.5-4 minutes; a session is several songs.
- Never copied: any original song, map, note pattern or custom community map.

## 5. Everything with AI

There are no enemies and no AI players in single play. Moving things on the track are rules-driven objects. Online multiplayer rivals become AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Standard block (colour A or B) | Flies down its lane at the song's speed, arrives on its beat, must be cut with the same colour saber in the arrow's direction; 115 points at best | [`crate`] tinted two colours, new "cut in two" split effect |
| E2 | Dot block | Same but any direction counts | [`crate`] with a dot mark |
| E3 | Bomb | Flies like a block; touching it drains energy and halves the multiplier; never needs a cut | [`bomb`] (pickup model, round iron ball) |
| E4 | Wall obstacle | A slab spanning lanes; the head must stay out of its volume for its length | [`stone_wall_segment`] or a glowing slab (new model: neon panel) |
| E5 | Chain (later) | A lead block plus 3-5 linked pieces along a short curve | new model: small linked beads |
| E6 | Arc (later) | A visual curve joining two blocks; hint of a path | new model: thin glowing ribbon |
| E7 | Online rival | Plays the same song and posts a score, shown in a side list | AI ghost: a bot that scores by a chosen accuracy and misses on a random 2-12% of notes |
| E8 | Rival skill tiers | Different accuracy and combo skill per player | data table: accuracy 55-97%, miss rate, rank letter |
| E9 | Light show | Stage lights flash on the beat from a data file | bot-free data driven lights (our light list) |

No creatures, bosses, merchants or animals exist (looked up, none described).

## 6. Goals and achievements

- Goal: finish a song with energy left and the best score and rank you can. Lose: energy hits zero (unless No Fail).
- Achievements (our own words): finish a song; finish on each difficulty; first S rank; first SS rank; a song with no miss; a song with no bomb hit; a 100-note combo; reach 8x; finish without a wall touch; finish with One Saber; finish a 90 degree level; finish with No Arrows; use Super Fast and pass; beat an AI rival; beat all rivals on one song; play 10 songs; play every own song; hit 5,000 total blocks; finish a song at full energy; pass a campaign set.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the word "saber", the logo | "Beam Beat" with "beams" for blades (title data) |
| Licensed songs and packs, the base songs | Our own composed tracks (music files, never reused) |
| Specific song maps and every community map | Our own timelines written for our songs (level data) |
| Block, bomb and wall looks | Our crate, ball and panel models (section 9) |
| Stage and environment designs | Own neon rings and pillars (art) |
| Campaign levels and names | Our own set names |
| UI layout, sounds, the cut hit sound | Own sounds and HUD |

Not-allowed list for a building agent: no licensed or original songs, no original or community note patterns, no original logo, no copied environment art.

## 8. Match against what we already have

Base: the walking sim (fixed level, one text HUD label, third person). It has no rhythm, no timeline, no music beat clock and no combat. Sound has two music loops only and no beat sync. Mouse and keys exist for walking and the sandbox only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Two colour sabers on two buttons | mouse buttons mine/use | 20 | New input binding, two colours |
| M2 Cut direction from mouse flick | mouse look | 10 | New gesture reader |
| M3 Key scheme (arrows or QWE) | keyboard keys | 20 | New |
| M4 Fixed stage camera | third person follow camera | 40 | Fixed camera record |
| M5 Head dodge | none | 0 | New |
| M6 12 position grid | none | 0 | New |
| M7 Block colour match | none | 0 | New |
| M8 Arrow directions (8) | none | 0 | New |
| M9 Dot blocks | none | 0 | New |
| M10 Bombs | `boomer` blast | 10 | New |
| M11 Walls | none | 0 | New |
| M12 Chains | none | 0 | New |
| M13 Arcs | none | 0 | New |
| M14 Beat-timed spawn from a timeline | none | 0 | New song clock |
| M15 Block speed per song | none | 0 | New |
| M16 Block split effect | `_puff` effect | 25 | New split |
| M17 Cut score 115 | none | 0 | New |
| M18 Multiplier 1-8x | none | 0 | New |
| M19 Combo loss halves | none | 0 | New |
| M20 Rank letters | achievements counters | 15 | New grade table |
| M21 Energy bar | health hearts | 20 | New bar |
| M22 Fail and retry | KNOCKED OUT screen | 20 | New |
| M23 Difficulty levels | none | 0 | Data files |
| M24 Characteristics (One Saber, No Arrows, 90) | none | 0 | New |
| M25 Modifiers | pause options | 15 | New |
| M26 Campaign | level chain `next` | 40 | Reuse chain |
| M27 Party mode / local board | none | 0 | New |
| M28 Online multiplayer | none | 0 | AI rivals instead |
| M29 Custom map loading | records and tune.json | 30 | New file format |
| M30 HUD (score, combo, ring) | one text label | 20 | New 2D drawing |
| M31 Results screen | LEVEL CLEAR text | 40 | Extend |
| M32 Latency calibration | none | 0 | New |
| M33 Music playing in time | music loops | 15 | Beat clock needed |
| M34 Light show | none | 0 | New |
| M35 Hit sounds | `hit light`, `swing`, `block` | 60 | New variants |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Standard block | `crate` model, no logic | 20 | Logic new |
| E2 Dot block | same | 20 | Same |
| E3 Bomb | `bomb` pickup model | 30 | Logic new |
| E4 Wall | `stone_wall_segment` model | 30 | Logic new |
| E5 Chain | none | 0 | New |
| E6 Arc | none | 0 | New |
| E7 AI rival | sandbox bot (other genre) | 5 | New score bot |
| E8 Skill tiers | none | 5 | Table |
| E9 Light show | torch lights | 10 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Song timelines (data) | records in prompts.json | 25 | New format |
| F2 Straight track stage | fixed level items | 50 | Build one |
| F3 Neon environments | level pieces | 40 | New pieces |
| F4 8 own songs | music_title, music_walk | 10 | Compose |
| F5 Difficulties and characteristics set | none | 0 | Data |
| F6 Block, bomb, wall models | `crate`, `bomb`, `stone_wall_segment` | 60 | Tint, new split halves |
| F7 Saber models | none | 0 | New glowing bars |
| F8 Stage platform and rings | `landing_pad`, `crystal` | 60 | Reuse |
| F9 Menu with song select | main menu | 30 | Extend |
| F10 PS1 look | renderer | 100 | Already |
| F11 Achievements | achievements list | 60 | New counters |
| F12 Auto-player | walking-sim bot | 5 | New: plays timeline perfectly |
| F13 Sounds | `sounds.json` | 60 | Add |

Counts: mechanics 35 + AI 9 + features 13 = 57 rows; at 80 or more: 1 of 57 (2%): F10.

## 9. To build (everything under 80)

**Code**
1. Rhythm core: song clock, timeline data, spawn on beat, block lanes, cut detection with direction and colour, scoring, multiplier, energy, fail and results (M1-M3, M6-M9, M14, M15, M17-M19, M21, M22, E1, E2).
2. Hazards: bombs, walls, head dodge (M5, M10, M11, E3, E4).
3. Modes and options: difficulties, characteristics, modifiers, 90 degree rotation, campaign, party board (M23-M27, F5).
4. Chains and arcs, later (M12, M13, E5, E6).
5. HUD and results 2D drawing, rank letters, latency calibration (M20, M30-M32).
6. AI rivals and the auto-player that plays the timeline (E7, E8, F12).
7. Sound and lights: beat-synced music clock, light show, split effect (M16, M33, M34, E9).

**Model / art**
- Block with a split pair, dot mark, bomb ball, neon wall panel, glowing blade bars, chain beads, arc ribbon, stage and rings.
- picture wanted: the first-person track view at 276 x 191 showing a lane grid, blocks and the energy bar, to check readability.
- Sounds and music: 8 own songs, cut tones, wrong-cut and bomb sounds.

## 10. Not verified

- Looked up: Wikipedia (12 positions, 8 directions, dot blocks, bombs, walls, energy bar behaviour, chains and arcs, modifiers such as No Fail and Super Fast Song, release dates, explicit songs setting, pack dates); bsmg.wiki ranking guide (115 points split 70/30/15, multiplier steps 1x-8x and halving, rank letter bands); bsmg map pages (beat-based timing, separate lightshow file, counts on song select); web-search summaries (five difficulties, characteristics One Saber, No Arrows, 90 and 360, arcs from update 1.20.0, party mode board).
- Still from memory: combo counts for each multiplier step, energy sizes, camera and platform, HUD, calibration, campaign, results screen, sound details, base song count (not found), chain and arc scoring, one-life modifiers.
- Our project: only `WHAT_WE_HAVE.md` read.
- Doubt: 360 and 90 degree availability differs between sources.
- Owner call: mouse flicks are less precise than motion; pick a gentle direction tolerance (45 degrees) and test with a human.
