# Breakdown: Space Channel 5 (1999, single player, the first game on Dreamcast)

Facts came from Wikipedia (gameplay, releases) and web-search summaries (Sega Retro, Hardcore Gaming 101, Sega-16 and
GameSpot snippets; those pages themselves refused or were down). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
The thin source set is why many numbers carry "(memory)". Edition: the 1999 Dreamcast game only (Part 2 is left out).
Songs, the dance moves' choreography and every real or celebrity likeness (the cameo is a pop star) are never reused.

## 1. Core idea

A call-and-response rhythm show. Enemies dance a short pattern of directions and button calls to a beat; the player
answers it back in time on the same inputs. A reporter walks a fixed route through four reports (stages), alternating
dance rounds with short shooting rounds that free captives. A single Ratings meter (viewer share) rises on correct
answers and falls on misses; it is both score and life, and hitting zero ends the run. Boss rounds use a heart meter.
Freed captives join a parade that dances behind the reporter. What cannot be removed: the call-and-response round on a
beat clock, the per-input timing judgement, the Ratings meter that doubles as life, and the cheerful camp tone.

## 2. Mechanics

### Camera and view
- **M1 Fixed show camera (fixed camera)**: third-person, the player never steers it; it cuts and dollies between set angles (wide,
  close on the dancer, behind the player) to show the round. Not controllable.
- **M2 Camera reacts to rating (new mechanic)**: high rating brings more flamboyant angles and zooms; low rating gives flat framing (memory).

### Movement
- **M3 Walk on rails**: the reporter moves along a fixed path by herself between rounds, one beat per step; no free
  walking, no jumping, no collision.
- **M4 Round triggers**: every enemy group on the route starts a round when the reporter reaches it; the route is
  linear with set pieces (ship interiors, corridors, a stage floor).

### Rhythm rounds
- **M5 Call and response (rhythm)**: the enemy performs a pattern ("call"), then the player repeats it ("response"); the
  response must follow the same order and the same beat.
- **M6 Six inputs (new mechanic)**: four directions (up, down, left, right) and two action buttons (Wikipedia). Each input is paired
  with a shouted sound, so correct play also sounds like a chant.
- **M7 Timing judgement (rhythm)**: each input is judged against the beat: good, off, or miss. The exact window in milliseconds
  was not found (memory: roughly a tenth of a second either side; treat as tunable data).
- **M8 Pattern length (note chart)**: early rounds have 3-4 inputs; later rounds go to 8 or more, in sub-phrases (memory).
- **M9 Held and repeated calls (new mechanic)**: some calls are a run of the same input or a held button on a long beat (memory).
- **M10 Off-beat patterns (note chart)**: later rounds put calls between beats, syncopated, so you must answer on the call's own
  timing, not the metronome (memory).
- **M11 Tempo and song per report (rhythm)**: each report has its own tempo and backing track; rounds are authored to that
  track. Nothing in the original's songs may be reused.
- **M12 Beat clock (notes to the beat)**: all judging runs on one clock from the music; pausing or frame drops must not shift it.
- **M13 Wrong order costs (new mechanic)**: a wrong input in a pattern drops the meter and, in the original, makes the enemy repeat
  or the round restart (memory, unsure which).

### Shooting rounds
- **M14 Aimed shot by input (quick time events)**: in a shooting round, enemies stand in set positions; a direction input picks the side
  or height and an action button fires (Wikipedia: alternating dance and shooting sections). Hits are judged by the
  same beat timing.
- **M15 Rescue (rescue the captive)**: captives stand among the enemies; hitting them with the rescue input frees them. Freed captives are
  counted. The exact count per stage is not confirmed (memory).
- **M16 Parade (companions)**: each freed captive joins a line that dances behind the reporter for the rest of the stage and
  copies the player's moves; a bigger line looks better and helps the rating (memory on the help).

### Rating, health and ending
- **M17 Ratings meter (health bar)**: lower-right of the screen; successful actions raise it, missed or failed actions lower it;
  zero ends the game (Wikipedia).
- **M18 Minimum rating gate (new mechanic)**: a stage can also fail if the rating is below a required level at a checkpoint
  (Wikipedia: failing minimum requirements). The values were not found (memory).
- **M19 Boss hearts (boss phases)**: in boss rounds the reporter has a heart meter; each mistake costs one heart (Wikipedia). The
  starting count was not found (memory: five).
- **M20 Rating shown in the between-round dance (emotes)**: the walk between rounds is a dance whose energy follows the
  current rating, from a shrug at a very low rating to a lively routine at a high one (search summary).
- **M21 Rival interruptions (new mechanic)**: rival reporters (Wikipedia names two) appear mid-stage and compete; they test the same
  skill but with their own song and pattern style (memory on the detail).
- **M22 Stage count and length (new mechanic)**: four reports (Wikipedia), a few minutes of play each; the whole game finishes in
  roughly 1-2 hours (memory).
- **M23 Rating-dependent branching (unlockables)**: a new game from a finished save unlocks alternate routes and new enemy patterns
  depending on the rating reached (Wikipedia).
- **M24 Replaced bystander (new mechanic)**: one bystander in a stage is replaced by a guest cameo when the story reaches it; it is a
  licensed likeness, so we drop it.
- **M25 Allies (companions)**: a rescued or rival-turned-ally character joins the dance in later rounds (Wikipedia names an ally).

### Saving and UI
- **M26 Results and continue (instant retry)**: at the end of a stage a rating readout; a failed stage offers retry from the stage
  start (memory).
- **M27 On-screen prompts (quick time events)**: no scrolling note chart; the cue is the enemy's own dance and a flash of the called
  input; the meter and a small hearts row are the only HUD (memory on the flash).
- **M28 Voice calls (new mechanic)**: the reporter's sung responses ("chu" and short shouts) are the game's feedback sound.
- **M29 Controller only (new mechanic)**: no mouse and no menus in play; pad buttons only (memory).
- **M30 Frame and style (new mechanic)**: a bright retro-futurist art style, saturated colour, big grins, a dance for every moment.

## 3. Themes and features

- Start: the docking bay of a spaceport, a space station's hangar where the first report opens (the first stage).
- A cheerful, camp future-TV-news setting: a reporter races other reporters for the best story.
- Aliens that force everyone to dance, defeated by out-dancing them: a friendly fight where nobody is hurt.
- Mixed pop, lounge and funk soundtrack in a retro-futurist style; every report is its own song (not reused).
- Four set locations: a docking spaceport, a drifting cargo ship interior, a derelict hull, a final broadcast arena
  (shape only; exact originals not copied).
- A visible parade of rescued dancers, and a cameo moment.
- Replay value: higher rating unlocks alternate routes in a new game (M23).

## 4. Level layout and count

- **Count**: 4 reports (Wikipedia). Each is a linear corridor of 4-8 encounters (memory) ending in a boss round.
- **Structure**: dance round, short walk, shooting round, dance round... then boss. No branching in the first run;
  branching appears only after a finished save (M23).
- **Length**: a stage lasts a few minutes (memory); the walk between rounds is a rhythmic strut.
- **Gates**: each encounter must be cleared to advance; the rating gate (M18) must be met at the end of the stage.
- **Pacing**: patterns grow longer and faster across the four reports; the last report is the hardest.
- **Difficulty**: one fixed difficulty on the original (memory); the New Game Plus changes patterns.
**Units in play order** (the original's own units; sources in section 10). Four reports, played in a fixed order on the first run; the kinds of place are the file's own shapes (section 3):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Report 1: a spaceport's docking bay and halls (a space station hangar) | 4-6 encounters and a boss round (memory) | about 10-15 minutes (memory) | Call and response with 3-4 calls, the first shooting round and captives, the Ratings meter, the first boss with hearts |
| 2 | Report 2: a drifting cargo spaceship's interior | 5-7 encounters and a boss (memory) | about 15-20 minutes (memory) | Longer patterns, the first rival reporter, the parade growing |
| 3 | Report 3: a derelict hull | 5-8 encounters and a boss (memory) | about 15-20 minutes (memory) | Held and repeated calls, off-beat calls, the second rival, an ally joining |
| 4 | Report 4: a final broadcast arena | 6-8 encounters and a three-phase final boss (memory) | about 20-25 minutes (memory) | The fastest patterns, shooting mixed into the boss round |

**Unit 1 for our build**: unit 1, report 1 in a spaceport's docking bay (a space station hangar), 4-6 encounters and a boss round along a rail path of about 150 m (memory), about 10-15 minutes first time (memory).

- **Rule for our version**: stages are authored sequences of rounds on a set path; we author four new ones, each
  with its own place, song and boss; we never copy the original's patterns or stage order.

## 5. Everything with AI

"Dancer" means an enemy whose only AI is a scripted pattern; its behaviour is a fixed set of rounds, not reactive.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic dancing aliens (the main enemy type) | Stand in a group; perform a pattern of 3-8 calls to the beat, one at a time; reprise or repeat on a wrong answer; freed or defeated on a correct answer; they never attack; patterns are scripted per round. A scripted mime performed their movements (Wikipedia), so our moves must be our own. | **Jig crab** [`crab`]: waist-high spiky-shelled crabs that clack their claws in patterns; flip upside down when beaten. |
| E2 | Shooting-round aliens | Stand at set screen positions, lean out on a beat; hit by the right direction + fire in time; a missed beat makes them dodge back; light, one hit each. | **Peekspore** [`spore_puff`]: round warty puffballs that pop up from floor vents and puff out on the beat. |
| E3 | Captives in shooting rounds | Stand or sit among enemies; freed by a rescue input in time; join the parade; harmed by a stray hit (lowers meter) (memory). | **Stranded dancer** (new model): a small round-eyed traveller in a patched jumpsuit with a lamp on the head. |
| E4 | Rival reporter, first (a lithe rival) | Takes the same stage, performs her own pattern set with a different tempo; beating her with a better rating moves the story on; she steals meter if you lose (memory). | **Glint rival** [`s_robot`]: boxy screen-faced robot reporter with a bouncy walk and a rival tune of our own. |
| E5 | Rival reporter, second (pink, cheeky) | Boss-style round with a heart meter; patterns mix fast calls and delayed answers; tests off-beat timing (memory). | **Candy rival** [`s_bunny`]: bouncy long-eared dancer in a candy-coloured suit. |
| E6 | Ally / unlocked rival (a muscular helper who later joins) | Appears as a story partner; joins the parade; no AI beyond scripted dance. | **Brawn pal** [`h_fighter`]: broad friendly dancer who copies the lead. |
| E7 | Boss of report 1-2 (a flamboyant overseer) | Boss round: heart meter; long patterns in phases (first easy, then fast); wrong input costs a heart; a defeat ends the phase. | **Master of ceremony** [`s_gent`]: a tall top-hatted showman who conducts the aliens with a baton. |
| E8 | Boss of report 3 | Boss round with a special mechanic: patterns include held notes and call pairs (memory). | **Gloom clown** [`ghost_pirate`]: gaunt painted spectre in a stage costume with a long coat. |
| E9 | Final boss (a big alien leader) | Longest round: three phases, speed-ups and off-beat calls; the final phase interleaves a shooting round (memory). | **Grand grump** [`armoured_ogre`]: a huge round-bellied ogre in a sparkling gown who stamps the beat. |
| E10 | Background crowd, parade dancers | Pure animation; copy the player's inputs with a delay; no AI. | **Chorus line** [`h_mascot`]: chibi dancers repeating the lead. |
| E11 | Guest cameo bystander | A one-off scripted replace of a bystander; no AI. | Dropped; replace with a plain bystander [`s_pupil`]. |
| E12 | Floating hostages (shooting-section) | Move on fixed arcs between enemy positions (memory). | **Drift lantern** [`fire_sprite`]: tiny floating lamp-sprites to rescue. |

Notes: no enemy ever attacks the reporter. A mistake only costs rating or hearts. Every enemy is on rails and
scripted; there is no sensing, path finding or chasing, only authored beats.

## 6. Goals and achievements

- **Goal**: reach the end of the fourth report with the show's rating above its minimum; free as many captives as
  possible; finish with the best rating for alternate routes.
- **Win**: finish the last boss round with hearts left.
- **Lose**: Ratings meter at zero; hearts at zero in a boss round; failing a stage's minimum rating.

**Unit 1 must-complete** (each one a check can tell is done):
- Answer 4 call-and-response rounds with the meter above zero.
- Free at least 3 captives in the shooting round.
- Beat the report's boss with at least one heart left.
- End the report with the rating at or above its minimum.

Achievement kinds (our words): 1 finish report 1; 2 finish report 2; 3 finish report 3; 4 finish the whole show;
5 a stage without a missed input; 6 a boss round without losing a heart; 7 free every captive in a stage; 8 free every
captive in the game; 9 reach a full-rating screen; 10 reach the lowest rating and survive; 11 a pattern of eight
answered perfectly; 12 an off-beat pattern answered perfectly; 13 start a new game after finishing; 14 take an
alternate route; 15 beat a rival with a higher rating than she gets; 16 a parade of ten dancers; 17 finish in under a
set time; 18 finish a stage with every captive freed and no missed input.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The reporter protagonist, her name, look, voice and catchphrases | A new reporter, `s_robot`-free human preset such as `h_agent` (new name, our own shouts) |
| The Space Channel 5 name, the channel, the "Morolian" aliens, the rivals, the ally, the bosses and their names | Our names in section 5 (`jig crab`, `glint rival`...) and a new channel name |
| Songs, melodies, and the voice work of the call sounds | New original tracks; the called words must not be "chu" or the original sounds |
| The cameo celebrity (a real pop star) | A plain bystander; never a real person |
| The real choreography and the mime-performed enemy moves | Our own moves (stored as data of beat positions) |
| The report layouts, stage order, patterns and boss patterns | New authored rounds; never copy the original charts |
| Story and dialogue | A new story and new lines |

Not-allowed list for the building agent: no original name, character, story, song, pattern chart, rating thresholds
copied from the original, no real person's likeness, no "chu" chant, no stage-by-stage copy.

## 8. Match against what we already have

Base it would run on: the walking sim with fixed camera zones and cutscene cameras, triggers and quick-time prompts, HUD widgets, for the stage and the walk; each round is the rhythm chart base (screen mode: a written chart, timing windows, combo, a life gauge that fails at 0, a rank), which today runs only as a screen with no body, so it must be drawn over the 3D stage (rescored 30 Nov 2026; rhythm rows held at 70 for that join). No sound is played or listened to by the chart.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed show camera | fixed camera zones, cutscene camera moves | 80 | Data |
| M2 Camera reacts to rating | trigger rules on a ui value, cutscene cameras | 40 | Cuts by rating band |
| M3 Walk on rails | forced-scroll stage, cutscene camera | 70 | One step per beat |
| M4 Round triggers | triggers base `enter` zones | 80 | Data |
| M5 Call and response | rhythm chart (taps on lanes), QTE prompts | 50 | A call phase before the answer |
| M6 Six inputs | rhythm lanes on the arrow keys | 60 | Two action lanes |
| M7 Timing judgement | rhythm windows perfect / great / good | 70 | Screen mode only |
| M8 Pattern length | written `chart` | 70 | Screen mode only |
| M9 Held and repeated calls | rhythm taps only | 40 | Held notes |
| M10 Off-beat patterns | eighth-beat chart grid | 70 | Screen mode only |
| M11 Tempo and song per report | chart `tempo`; no sound played | 50 | Tracks and playback |
| M12 Beat clock | rhythm clock on the 60 fixed steps | 60 | Tie to the playing track |
| M13 Wrong order costs | rhythm life gauge drop on a miss | 70 | Screen mode only |
| M14 Aimed shot by input | QTE key prompts, guns | 40 | Direction pick on the beat |
| M15 Rescue | triggers on a key, flags | 30 | Rescue on a correct input |
| M16 Parade | squad allies follow | 40 | Copy the moves |
| M17 Ratings meter | rhythm life gauge and rank, HUD `bar` | 70 | Screen mode only |
| M18 Minimum rating gate | rhythm rank C / B / A / S, trigger conditions | 60 | Gate at the stage end |
| M19 Boss hearts | HUD `icons` lives row | 80 | Data |
| M20 Rating-driven walk dance | `actor.cpp` clips idle/walk/run/cheer | 25 | Pick a dance clip by rating band; needs more clips |
| M21 Rival interruptions | triggers starting a chart round | 30 | Rival patterns |
| M22 Stage count and length | `game.cpp` `next` level chain | 55 | Four records chained |
| M23 Rating-dependent branching | flags, `level_select` | 50 | Route by rating flag |
| M24 Replaced bystander | none | 0 | Dropped by rule |
| M25 Allies | none | 5 | Scripted extra dancer |
| M26 Results and continue | rhythm rank readout, `instant_retry`, LEVEL CLEAR | 70 | Retry from the stage start |
| M27 On-screen prompts | QTE prompt with a time bar, rhythm lanes | 60 | Arrow flash per call |
| M28 Voice calls | `sfx.cpp` sound ids | 40 | New sound clips for calls |
| M29 Controller only | keyboard + mouse | 40 | Keys only |
| M30 Frame and style | PS1 renderer | 50 | Saturated tints exist; needs spotlights and stage dressing |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Basic dancing aliens | `crab` model, a chart per round | 30 | Dance clips |
| E2 Shooting-round aliens | `spore_puff` [blob] | 20 | Pop-up on beat script |
| E3 Captives | none | 10 | New model and rescue trigger |
| E4 Rival reporter | `s_robot` actor | 25 | Model there; pattern script new |
| E5 Second rival | `s_bunny` actor | 25 | Same |
| E6 Ally | squad ally | 50 | Dances, no fighting |
| E7 Boss round one | `s_gent` + boss bar | 25 | Heart meter + phased patterns |
| E8 Boss round two | `ghost_pirate` | 25 | Same |
| E9 Final boss | `armoured_ogre` | 25 | Same, with a mix of shooting and dance |
| E10 Parade dancers | squad allies follow | 40 | Copy with a delay |
| E11 Cameo | `s_pupil` | 60 | Plain bystander |
| E12 Floating captives | `fire_sprite` [flyer] | 40 | Model there, moves on arcs |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Four linear reports | fixed levels, level chain, forced scroll | 60 | Four rail paths |
| F2 Round-based pacing | triggers starting chart rounds | 50 | The join of the walk and the rounds |
| F3 Stage dressing (sets) | level pieces `scoreboard`, `podium`, `neon_sign`, `holo_table` | 70 | Palette available |
| F4 Original soundtrack style | `music_title`, `music_walk` | 10 | Need new tracks (a new composer or generated) |
| F5 Alternate routes after clear | flags, `level_select` | 50 | A route flag |
| F6 Save and continue | save slots, CONTINUE | 80 | Data |
| F7 Achievements | `achievements.cpp` | 55 | New list as data; needs new counters |
| F8 Menu and loading | `game.cpp _menu` | 85 | Data only |
| F9 Unit 1 spaceport docking bay report | fixed level, triggers, chart rounds | 50 | The stage and its rounds |

Counts: mechanics 30 rows, AI 12 rows, features 9 rows = 51 rows. At 80 or more: 5 of 51 (10%) (M1, M4, M19, F6, F8).

## 9. To build (everything under 80)

### Code
1. **Rhythm rounds on the 3D stage** (the chart base drawn over a walking-sim stage, with a call phase, held notes and two action lanes): lifts M5-M13, M17, M18, M26, F2, F9 to 80.
2. **Track playback tied to the chart clock**: lifts M11, M12, F4.
3. **Shooting-round mode** (direction pick + fire on beat; rescue; parade copying the moves): lifts M14-M16, E2, E3, E10, E12.
4. **Bosses, rivals and allies as chart rounds**: lifts M21, E4-E9.
5. **Camera cuts by rating, route flags, dance clips**: lifts M2, M20, M23, F5, E1.

### Model / art
- Stranded dancer (new model), enemy dance clips for existing creatures, stage dressing of showpieces, rating-band dance clips.
- picture wanted: the HUD layout (arrow glyphs, meter, hearts) at 276 x 191 so a modeller can check legibility.
- Tracks: four original songs and call sounds (not "chu").

## 10. Not verified

- Looked up: Wikipedia (stage count 4, six inputs, ratings meter, boss hearts, game over rules, New Game Plus, release dates);
  web-search summaries of Sega Retro, Hardcore Gaming 101, Sega-16 and GameSpot (rating-dependent walk dance, parade, Part 2
  contrasts). The Sega Retro page itself refused; Hardcore Gaming 101 was down.
- Still from memory: hit-window milliseconds, starting hearts, rating thresholds, captive counts per stage, pattern
  lengths, boss list and order, rival names and details, off-beat patterns, held calls, retry rules, game length, the
  camera reaction, the dance-pad question. Around 18 items.
- Edition check: Part 2 additions (a rescue beam, hidden prompts, more routes) were left out.
- Our project: read only WHAT_WE_HAVE. Unsure whether the engine has any beat-synchronous audio clock (score 40 for
  M12 is a guess).
- Owner decision: the "chu" chant is the game's trademark; we change the words but keep the beat-and-chant feel.
- Sources' inconsistency noted: Wikipedia lists the Europe release as 6 vs 8 October 2000.
- Deepen pass (30 Nov 2026): no new lookup; the four places are the file's own shapes and the encounter counts, rail length and every minute figure in the unit table are (memory). Added the unit table, unit 1 line, a section 3 start line, unit 1 must-complete, row F9; tagged 28 section 2 names (17 mapped, 11 new mechanic). Rescored 30 stale rows against WHAT_WE_HAVE (rhythm chart base, fixed and cutscene cameras, triggers and quick-time prompts, HUD widgets, squad followers, save slots); the rhythm rows stop at 70 because the chart base is screen mode only. Corrected section 8's base line: 2% -> 10%.
