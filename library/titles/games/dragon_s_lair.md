# Breakdown: Dragon's Lair (1983, arcade, single player, laserdisc)

Facts looked up on Wikipedia (laserdisc, quick-time play, length) and web-search summaries of the Dragon's Lair Project, Giant Bomb, Arcade History and TCRF-derived text (scene cycles, mirrored scenes, lives, difficulty).
Our side comes from `library/titles/WHAT_WE_HAVE.md`. Anything marked "(memory)" was not confirmed.

## 1. Core idea
An interactive cartoon. A pre-drawn film plays room by room; at set moments an on-screen cue (a flash on an object, a path, a ledge) expects exactly one input in a short window: a joystick direction or the action button. The right input plays the next piece of film; the wrong or late one plays a short comic death scene and costs a life. There is no free movement: you learn the timing of each room by dying. Remove the film-driven rooms with a single correct answer per beat and it stops being this game.

## 2. Mechanics
**Camera and view**
- **Film view (fixed camera)**: fixed cinematic shots chosen by the film; the player never moves a camera.
**Input**
- **Directional prompt (button prompts)**: joystick left, right, up or down at the right instant.
- **Action prompt (button prompts)**: one button strikes the sword at the right instant.
- **Timing window (new mechanic)**: a fraction of a second to about a second per cue (exact windows (memory)); the cue is usually not shown on the first play in the original (a flash helps in some modes (memory)).
**Outcomes**
- **Correct input (new mechanic)**: the scene plays on to the next beat.
- **Wrong or late input (one hit death)**: a death scene plays (about 50,000 frames of animation cover all scenes and deaths).
- **Lives**: a start count set on the machine (3 or 5 are common settings, 3 typical); unlimited-lives code exists (looked up).
**World rules**
- **Scene order (new mechanic)**: scenes are played in cycles; the machine picks unplayed scenes by rows, three cycles in all, then the final scene; many scenes also exist as mirror images (left-right swapped) counted as separate (looked up).
- **Difficulty**: a machine setting that changes timing and adds harder versions of some scenes into the shuffle (looked up).
- **Replay (new mechanic)**: after a death the game cuts to a different scene; the scene you died in is queued and played again later, straight after the third cycle and before the final scene; at most 8 scenes are queued per player with unlimited lives (Dragon's Lair Project sequence notes; corrected 30 Nov).
**Scoring**
- Every scene starts with an automatic 49 points (fan walkthrough); points per correct move and bonuses (values (memory)).
**UI**
- Score, lives and credit text over the film; attract mode playing clips.

## 3. Themes and features
- Fairy-tale rescue; comic-fantasy tone; hand-drawn cartoon quality.
- Many small one-room set-pieces linked by a castle.
- A final confrontation scene after all room cycles.
- Mirrored versions for replay.
- Attract loop with highlights.

## 4. Level layout and count
- One castle as a hub-less line of rooms; each scene is a room of 3-10 beats (memory).
- About 22 minutes of total animation; a perfect run takes about 12 minutes or less (looked up).
- Scenes number in the 30s in the US set (a count of 38 and the figure for the European extras (memory); the final scene is numbered 29 in one sequence listing (looked up)). Some scenes were left out of the US version (looked up).
- Sources give 38 to 42 episodes across versions; the US set dropped some, including the castle-entry opening that other versions start on (looked up).
- Progression: no gates; order is selected by the cycle rule above; the last scene is only reached after the cycles end. A death moves play to another scene; the failed one comes back in a replay block before the final (corrected 30 Nov).
- Rule: rooms are recorded as kinds of building blocks: trap room, creature chase, platform hop, boss duel, riddle room, ride sequence.

**Units in play order** (the original's own units; sources in section 10). Every unit is a set of rooms inside one castle (interior: halls, stairs, pits, caverns under it); rooms are grouped by cycle, never named:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Cycle 1: first row of castle rooms (interior halls and a falling-floor room) | about 8-10 rooms (memory), 3-10 beats each | about 3-5 minutes of play, many deaths (memory) | direction and sword prompts, trap rooms, small creature chases |
| 2 | Cycle 2: second row (castle interior, cellars, a ride) | about 8-10 rooms (memory) | about 3-5 minutes (memory) | mirrored rooms, sword duels with armour, a ride sequence with steering prompts |
| 3 | Cycle 3: third row (deeper castle, caverns) | about 8-10 rooms (memory) | about 3-5 minutes (memory) | giants, magic captors, fire and flood rooms; hard versions on a high setting |
| 4 | Replay block | up to 8 queued rooms | 1-3 minutes (memory) | every room you died in, played again before the end |
| 5 | Final scene: the dragon's den (castle hoard cavern) | 1 room, the longest beat chain | about 1-2 minutes (memory) | the dragon's timed flame, the one fight where a foe is hurt |

A perfect run of all units takes about 12 minutes (looked up).

**Unit 1 for our build**: cycle 1: a castle interior of about 8 rooms (memory), each 3-10 beats, about 3-5 minutes when played clean.

## 5. Everything with AI
Health: all dangers are scripted; none can be hurt except in the final duel.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | The hero knight | Player-driven only through prompts; dies in a scripted way on failure; fights with a sword in duels | **Kettle** [`s_knight`]: broad plate knight, new name, short kilt |
| 2 | The big fire-breathing dragon (final scene) | Scripted; fires a fan of flame on a timer; you strike in the right beat; heavy | **The Ashwing** [`dragon_red`] (already in the project, different from the original) |
| 3 | Floor and wall traps (falling boards, spikes, melt floors) | Trigger on a missed prompt, kill at once | **Trap pieces** [`spike_trap`, `pressure_plate`] |
| 4 | Crawling and skittering monsters (snakes, bats, spiders, giant bugs) | Scripted approach; correct prompt dodges or strikes; one-hit kill on fail | **Ledge bats** [`bat`], **rafter spiders** [`spider`], **mire adders** [`snake`] |
| 5 | Armoured ghost knights and living armour | Scripted sword duels with 2-4 beats | **Haunted suits** [`haunted_armour`] |
| 6 | Giant creatures (ogre-type, robot-type) | Stomp on a beat; escape by prompt | **Bellyguard** [`armoured_ogre`], **hulk golem** [`stone_golem`] |
| 7 | Flying and ride scenes | Timed steering prompts; fail crashes | **Carts** [`mine_cart_rail`] and **gust bell** [`hover_mine`] |
| 8 | Ghosts, wizards and magic captors | Scripted taunt, then spell on timer; one prompt dodges | **Pale drift** [`ghost`], **Hushveil** [`wraith`] |
| 9 | Fire elementals, ice and water menace | Flame or flood fills a room; run on prompts | **Kindle wisp** [`fire_sprite`], **frostglass hulk** [`ice_elemental`] |
| 10 | Captive and princess | Waits; no AI | **The Lantern keeper** [`h_trainer`] (new character, new name) |

## 6. Goals and achievements
- **Goal**: clear every scene and win the final.
- **Win**: beat the final scene after the three cycles and the replay block.
- **Lose**: all lives gone.

**Unit 1 must-complete** (each one a check can tell is done):
- Clear one room with every beat answered in time.
- Answer one direction prompt and one sword prompt correctly.
- Clear every room of cycle 1 (deaths allowed; failed rooms queued).
- Reach the first room of cycle 2 with at least one life left.

Achievement kinds:
1. Clear your first room. 2. Clear three rooms in a row. 3. Reach the half-way room. 4. Clear a mirrored room. 5. Clear a room on the first try. 6. Clear 10 rooms without dying. 7. Survive a trap with under half a second left. 8. Win a duel. 9. Defeat the final foe. 10. Finish a run in one sitting without losing a life. 11. See all death scenes (one tally). 12. Clear a hard-version room. 13. Finish with lives left. 14. Reach each of the three cycles. 15. Finish under 20 minutes.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, princess, dragon, wizard (names, looks) | Section 5 rows 1, 2, 10; own names |
| Title and "Dirk" and "Daphne" naming | Own title and names |
| Each specific room, its trap order and the exact film beats | Rooms built from our block types (section 4) |
| The art style and animation | Our PS1 models; no hand-drawn film |
| Music and voice lines | New short loops in `sounds.json` style |

Not allowed for a builder: any original room, its beat sequence, character names, film art, music.

## 8. Match against what we already have
Base: walking sim (levels of items), because the sandbox is first person and needs real movement. We have no film playback and no cue-and-answer rule.

**Mechanics**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Fixed cinematic camera per scene | Fixed `cam.offset` | 40 | Per-scene camera positions |
| Directional prompt input | Arrow keys exist | 40 | Prompt reader |
| Action button strike | Mine/use button | 40 | Reuse button |
| Timing window check | None | 0 | New timer |
| Prompt cue display | One text label | 30 | Marker overlay |
| Success plays next beat | None | 0 | Scripted beat player |
| Fail plays death scene | KNOCKED OUT screen | 20 | Scripted death clip |
| Lives | Death bundle | 10 | New lives |
| Scene cycle order and mirroring | `next` chain | 20 | Playlist with mirror flag |
| Difficulty setting | `tune.json` | 50 | Data |
| Scoring | Stats | 20 | Counter |
| HUD text | One label | 30 | Score and lives |

**AI things**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Hero | `s_knight` | 60 | New name and clips |
| Dragon | `dragon_red` | 50 | Scripted fan flame |
| Traps | `spike_trap` | 50 | Scripted trigger |
| Small monsters | creatures models | 40 | Scripted moves |
| Duel foes | `haunted_armour` | 40 | Scripted swing clips |
| Giants | `armoured_ogre` | 40 | Scripted stomp |
| Ride scenes | None | 10 | Rail motion |
| Ghosts and wizards | `ghost` | 40 | Scripted |
| Elements | `fire_sprite` | 40 | Scripted |
| Captive | `h_trainer` | 70 | Idle only |

**Features and layout**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Room-by-room film | Level `items` chain | 30 | Rooms as small levels |
| About 30 scenes | `next` chain | 20 | Many small records |
| Final scene | Goal | 40 | Last record |
| Attract mode | Menu | 20 | Loop |
| Achievements | Data lists | 70 | New counters |
| Sound | `hit_heavy`, `game_over`, `door` | 70 | Data |
| Look | PS1 | 80 | Data |
| Units 1-5: three cycles, replay block, final | `next` chain | 20 | Playlist with a queue of failed rooms (up to 8) |

Counts: 12 + 10 + 8 = 30. At 80 or more: 1 of 30 (3%).

## 9. To build (everything under 80)
**Code**
1. Scripted-beat scene runner: cue, window, success and fail clips (lifts mechanics 2-7; AI 3-9).
2. Scene playlist with cycles, mirrors, difficulty and the failed-room replay queue (mechanics 9, 10; features 1, 2 and the unit row at 20).
3. Lives, score and HUD (mechanics 8, 11, 12).
4. Authored animation clips per beat (the real cost: combat and cinematic clips; our clips are only idle, walk, run, jump, cheer).
**Model / art**
- New short clip sets for each scene kind; models reuse existing.
- picture wanted: a prompt-cue mockup (arrow glow on a ledge) for HUD design.

## 10. Not verified
- Looked up: Wikipedia (laserdisc, quick-time play, 22-minute length, 12-minute perfect run, 50,000 frames); search summaries of the Dragon's Lair Project, Giant Bomb, Arcade History and TCRF-derived text (cycle rule, mirrored scenes, lives, difficulty, final scene 29, scenes cut from the US version).
- From memory: total scene count and beat counts, timing windows, scoring values, replay rule, death after-effects.
- Our side from WHAT_WE_HAVE only; no code read.
- 30 Nov 2026 deepen pass: web-search summaries (Wikipedia, the Dragon's Lair Project sequence and walkthrough pages, Arcade History, the arcade museum) for 38-42 episodes, the US set dropping the opening castle-entry scene, 49 points at the start of each scene, and the replay rule (failed scenes queued, at most 8, replayed after cycle 3 before the final). Two earlier lines were corrected (death returning to the start of a room; replay marked memory). New (memory): rooms per cycle and minutes per unit in the section 4 table.
- Flag for owner: the "wrong move, comic death" structure is the trademark; kept, art and story replaced.
