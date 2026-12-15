# Breakdown: Swing Copters (2014, single player, mobile one-button game)

Facts from Wikipedia and from review pages (Macworld, GSMArena) read directly, plus search summaries (Time, Kill Screen, MobyGames, TouchArcade; some of those pages refused a direct read). Own words. Our side from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A one-button, endless, upward climb: you wear a spinning rotor on your head and rise on your own; one tap anywhere flips which way you drift sideways, and momentum builds the longer you stay in one direction. You must thread narrow openings in rows of metal girders while swinging hammers sit beside every opening, and any touch ends the run at once. One point per opening. Without the self-rising body, the sideways momentum flip on a tap, the narrow girder gaps and the swinging hammers, it is not this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | One-button control (new mechanic) | A tap anywhere on the screen swaps the sideways direction; no separate left and right buttons (Macworld). |
| 2 | Automatic rise (auto run) | The character climbs steadily by itself once the run starts (GSMArena, search summary); the speed was not found. |
| 3 | Sideways momentum (new mechanic) | It accelerates in the direction it faces: slow at first, faster the longer you hold that way (search summary, GSMArena). Too slow a tap drifts you into the hammer path; too fast a tap loses control (guide summary). |
| 4 | Upward scroll (new mechanic) | The view follows the climb; the world is a tall column the width of the screen (inferred from the climbing play; not stated). |
| 5 | Girder rows (hazards) | Rows of metal girders with narrow openings; the layout is random each run (Macworld). |
| 6 | Opening width (new mechanic) | Narrow, only a little wider than the character (reviews: "narrow"); size not found. |
| 7 | Hammers (hazards) | A swinging hammer sits on each side of every opening, so every gap is guarded; swing sideways across the lane (Macworld, GSMArena). Swing speed and arc not found. |
| 8 | Hit rule (one hit death) | Touching a girder, a hammer or the screen edge ends the run; hammers can seem to kill without visible contact, so the hit shape may be larger than the picture (Macworld). |
| 9 | Fall and game over | After a hit the character falls; a short wait (about 3 seconds in one review) before you can retry (GSMArena). |
| 10 | Score | One point per opening passed without a hit (a search summary citing a wiki-style aggregator; treat as likely, not firm). Most new players score 1 or 2; double digits is rare (GSMArena, Macworld). |
| 11 | High score | The best score is kept (Wikipedia). |
| 12 | Medals (high score) | Bronze, silver, gold and platinum medals at score thresholds; a search summary gives 20, 30, 60 and 80 after a version 1.1.0 change (one source of doubtful quality, so memory-level). |
| 13 | Unlocks | Earning medals unlocks more characters that look different and play the same (search summary). |
| 14 | Difficulty | Very hard at the start with no gentle opening; a later update made it easier (GSMArena). |
| 15 | First tap (new mechanic) | Whether the first tap starts the climb was not found. |
| 16 | Restart (instant retry) | A tap restarts after the wait. |
| 17 | Ads | Ads on the free version, removable for about one dollar on iOS (GSMArena). Not for us. |
| 18 | Sound and look (music ambience) | Bright pixel-style art and simple sounds (memory). |

## 3. Themes and features

- A bright, cartoon building-site look: steel beams and a sky background.
- Tone: silly and cruel; instant restarts; "one more try" frustration.
- No story, no levels, one mode: endless.
- A sequel, Swing Copters 2, came in December 2015 (Wikipedia); not covered here.

## 4. Level layout and count

- One endless tower; no levels, no map. Layout is random: each row has one opening in a different place.
- Rows are spaced so that each needs a direction change or two; the first row comes soon after the start (reviewers failed before the first gap, so the start is not gentle).
- Run length: about 5 seconds to reach a score of 2 (Macworld); a good run is a minute or so (memory).
- Progression: none beyond score and medals.

**Units in play order** (the original's own units; sources in section 10). One endless climb with no levels, so the units are its score stages up to each medal. The backdrop is open sky with clouds (a Construct remake tutorial), not a kind of place, so no place word fits:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First openings, score 0-19 (open sky, girder rows) | up to 19 rows | under 1 minute per run; about 5-15 minutes of retries to first pass a gap (memory) | tap flip, momentum, girder rows, swinging hammers, instant death |
| 2 | Score 20-29 (first medal) | 10 more rows | about 1 minute per run (memory) | nothing new; steady rhythm needed |
| 3 | Score 30-59 (second medal) | 30 more rows | 1-2 minutes per run (memory) | hammers out of step (memory) |
| 4 | Score 60-79 and 80 on (third and fourth medal) | open-ended | 2-3 minutes per run (memory) | no new things; endurance |

**Unit 1 for our build**: the first 20 rows of the climb in open sky, a run of under 1 minute, with about 5-15 minutes of retries.

## 5. Everything with AI

There are no living enemies. The only moving threats are the hammers, with fixed behaviour.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Hammer on each side of an opening | Swings sideways on a fixed rhythm; speed and arc not found (hit area may look bigger than the picture). | **Spiked weight on a chain** (`spike_ball_swing`, finished model); one on each side of each opening. |
| E2 | Moving hammers of different speeds | Some pairs move faster or out of step with others (memory, unconfirmed). | Same model, differing swing speeds in the record. |

No other AI. The player's character is the original's own, so it is replaced (section 7).

## 6. Goals and achievements

- **Goal**: pass as many openings as you can before a hit.
- **Win**: no win condition; each medal threshold is a stage won.
- **Lose**: touch a girder, a hammer or the screen edge.

**Unit 1 must-complete** (each one a check can tell is done):
- Pass one opening.
- Pass five openings in one run.
- Reach a score of 20 in one run (the first medal).
- Restart after a fall with one tap.

- **Achievement kinds (our words):**
  1. Pass your first opening.
  2. Reach 5, 10, 20 and 30 openings.
  3. Earn each of the four medals.
  4. Pass three openings in a row without tapping more than twice each.
  5. Reach the first medal within a single day of playing.
  6. Pass an opening hugging the left edge.
  7. Pass an opening hugging the right edge.
  8. Play ten runs in total.
  9. Restart within a second of falling.
  10. Unlock every character.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and its maker's name | Our title from the prompt; genre word only ("climbing one-tap"). |
| The propeller-helmeted character | **Rotor robot:** `s_robot` with a new spinning two-leaf rotor part on a stalk (new model part; a hat slot exists on kit actors). |
| The rotor hat as the visible gimmick | A leaf rotor on a stalk, different look from a hat. |
| Metal girders and the building-site look | Hanging rope-and-plank shelves or pipe bars (`pipe_run`, `wood_planks`), a cloud-and-sky backdrop. |
| The hammers | Spiked weights on chains (`spike_ball_swing`). |
| Medal names and thresholds | Our own: copper, tin, brass, glass at 10, 20, 40, 60. |
| Unlockable character looks | Our own tints of the robot. |
| Music and sound | Our own (`stream/sfx` set). |

Not-allowed list for a building agent: no helmet with rotors, no hammer sprite, no original art or sounds, no sequel's characters.

## 8. Match against what we already have

Base: neither base fits well. The walking sim has a mover with gravity and a jump only; the climb, tap-to-flip momentum and swinging hazards need new code.

**Mechanics**

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 One-button control | `jumping` input | 25 | Use the jump key as the tap; behaviour new. |
| M2 Automatic rise | none | 5 | Constant upward velocity on the body. |
| M3 Sideways momentum with flip | `walking` accel and move_toward | 35 | Acceleration code exists; a flip on tap and no steering is new. |
| M4 Upward scroll | third-person camera follow | 30 | A follow offset exists; vertical follow with fixed X is new data (record `mover.lock` x). |
| M5 Girder rows (random) | `worldgen.cpp` gates | 20 | Gate rows from a seed; rows with one opening are new. |
| M6 Opening width | level boxes | 40 | Data. |
| M7 Hammers | none (no moving hazards) | 5 | Swinging object with a hit zone is new. |
| M8 Hit rule and edge | `harms` blocks (sandbox) | 15 | Game-over on touch is new. |
| M9 Fall and game over | `game_over` sound, level clear text | 30 | Text exists; wait and retry is new. |
| M10 Score by openings | none (`score` not done) | 0 | New counter. |
| M11 High score | `user://levels.json`, achievements.json | 40 | Save a number. |
| M12 Medals | `achievements` | 45 | Tally thresholds as data. |
| M13 Unlocks | none | 10 | New. |
| M14 Difficulty ramp | none | 10 | New. |
| M15 Restart | `menu_choose` | 50 | Start again exists. |
| M16 HUD score text | `g.hud` single text | 40 | One centred number is possible. |
| M17 Sound | sfx system | 60 | Playback works. |

**AI things**

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Hammer swing | `spike_ball_swing` model (91, art only) | 20 | A swinging motion and hit zone are new code. |
| E2 Varied hammer speeds | none | 5 | Per-record values. |

**Features and layout**

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Endless tower | endless world chunks | 30 | Vertical chunks are new. |
| F2 Girder/shelf pieces | `pipe_run`, `wall_shelf`, textures | 65 | Models exist as looks. |
| F3 Player character | `s_robot` (93) | 60 | Needs a rotor part. |
| F4 Sky backdrop | sky colour | 60 | Record value. |
| F5 Bot plays it | walking-sim bot | 10 | The bot knows nothing of hazards or gaps. |

Counts: mechanics 17, AI things 2, features 5; total 24. At 80 or more: 0 of 24 (0%). Highest is M17 at 60 and F2 at 65.

## 9. To build (everything under 80)

**Code**
1. Vertical-climb body: automatic rise, tap-to-flip sideways momentum (M1-M3; 5-35). Unblocks the game.
2. Vertical follow camera with fixed X (M4; 30).
3. Row generator with one opening per row and a safe gap size (M5, M6, F1; 20-40).
4. Swinging hammers with hit zones and the hit rule, edge death (E1, E2, M7, M8; 5-20).
5. Score, high score, medals, restart wait (M9-M13, M15, M16; 0-50).
6. Difficulty ramp (M14; 10).
7. Bot that can play it: look ahead one row, tap to line up (F5; 10).

**Model / art**
1. Leaf rotor part for `s_robot` (F3; 60).
2. Plank or pipe shelf with a gap, two variants (F2; 65).
3. Sky backdrop strip (F4; 60).

picture wanted: one shelf row with the robot, the swinging weights and the gap, to fix the scale.

## 10. Not verified

**Looked up:** Wikipedia (release date 21 August 2014, platforms, tap to change direction, hit ends the game, sequel date, Metacritic 56); Macworld (one tap flips, hammers on both sides, random girders, score 2 in five seconds, medal exists); GSMArena (auto rise, momentum, hammers, edge death, ads, three-second wait, easier update).
**From search summaries only (pages refused):** one point per gate, medal thresholds 20/30/60/80 (a wiki-style aggregator, doubtful), medals unlocking characters, one source on momentum.
**Not found, from memory:** climb speed, hammer arcs and speeds, opening width, row spacing, whether the first tap starts the climb, art and sound details, exact hit shapes.
**Our project:** scores from `WHAT_WE_HAVE.md` only; no code opened. Nothing here needs a rule decision from the owner.
**Deepen pass 30 Nov 2026:** one web search for the backdrop; a Construct remake tutorial and MobyGames describe clouds and a colour-changing sky only, no city. The unit table uses the doubtful medal thresholds (20/30/60/80). New (memory): minutes per run and retry time per stage, hammers out of step at stage 3.
