# Breakdown: Five Nights at Freddy's (2014, single player, the first game)

Facts looked up on community guides and Wikipedia (section 10); all lines are in our own words. Our side comes from
`library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You sit in one small office for a night (12 AM to 6 AM, about nine minutes of real time) and never leave the chair.
Four machines wander a building you can only see through a bank of security camera views. Two side doors can be shut
and two side lights checked, but every camera look, door and light drains one shared power supply. If a machine
reaches your office while the way in is open, you lose; if power runs out, you are on a timer to lose. Remove the
single seat, the camera bank, the doors-versus-power trade-off, or the machines that only move when you are not
watching, and it stops being this game. The feel is dread from information you must pay for.

## 2. Mechanics

Numbers are the original's (section 10). Ours may differ.

| # | Mechanic | How it works |
|---|---|---|
| 1 | Fixed seat | The player never moves; the view turns left and right a little (about 30 degrees) and looks at the office. |
| 2 | Camera monitor | A tablet raises and lowers on a button; while up you view one of 11 camera feeds (one is audio only), switched by a map. Raising or lowering is a short animation. |
| 3 | Camera feeds | 11 views of rooms, halls and closets; each shows who stands there; a feed flickers with static when something moves. |
| 4 | Two doors | Left and right steel doors, shut or open on a button each, shut doors stop the machine at that side. |
| 5 | Two hall lights | A light per side shows the door window: a shape means a machine is at the door. Cannot be on while the door is shut on that side. |
| 6 | Power | Starts at 99%. Base drain with nothing on is about 1% every 9-10 s; each of five tools (monitor, two doors, two lights) adds one usage level; at most three can be on at once (4 bars shown). Drain at 1, 2, 3, 4 bars is about 1% per 9.6, 5-6, 4 and 2-3 s. |
| 7 | Power-out | At 0% the monitor drops and stays down, lights go out, doors open; the clock keeps going. One machine arrives on a timer of about 10-60 s unless 6 AM is reached first. |
| 8 | Night clock | 6 hours, about 90 s each, 12 AM to 6 AM; reaching 6 AM wins the night. |
| 9 | Movement opportunity | Each machine rolls on its own interval (Bonnie 4.97 s, Chica 4.98 s, Freddy 3.02 s, Foxy 5.01 s): a random 1-20 equal to or below its AI level moves it. So each AI level is +5% per roll. |
| 10 | AI level by night | Level 0-20 per machine, rising by night and at set hours (see section 5). |
| 11 | Room graph | Machines move along fixed links between rooms, never backwards past the stage (Bonnie never returns to the first room). |
| 12 | Door attack and jam | A machine at a door waits; if the door is shut it retreats to an earlier room; if open when its turn comes, you lose. Bringing the monitor up while one stands at a shut door lets it in. |
| 13 | Hide-when-watched rule | A machine cannot move while the camera shows it (Freddy, and Foxy in his cove: any camera at all pauses Foxy). |
| 14 | Sound cues | Footsteps, kitchen clatter, laughs, a music box tune and breathing tell where machines are without the monitor. |
| 15 | Jumpscare loss | A short fast screen attack with a loud sound, then the title/retry; no health, one hit ends it. |
| 16 | Rare event | A 1-in-100,000-level chance that a camera poster changes; lowering the monitor puts a figure in the room; raising and lowering again within 5 s dismisses it, else the game crashes. |
| 17 | Phone call | A recorded voice on nights 1-4 (an unknown caller night 5) can be muted after about 20 s; the night-1 call runs to about 2 AM, covering the quiet time. |
| 18 | Night progression | Night 1-5 in order, then a sixth night (faster), then a custom night where each AI is set 0-20; completing nights gives stars. |
| 19 | Save and menu | Continue from the last night reached; menu with new game, continue, extra nights once unlocked. |
| 20 | HUD | Clock and night number top right, power % and usage bars bottom left; map on the monitor; nothing else. |

## 3. Themes and features

- A closed family restaurant at night: bright decor gone sinister, dim office, one desk lamp.
- Tone: slow dread, no weapons, no help, nothing but watching and timing.
- Four machine characters shaped like friendly stage mascots, always in character poses.
- A recorded mentor voice that teaches the rules and then, over the nights, goes quiet.
- Modes: story nights 1-5, a harder night 6, a custom night with sliders.
- Pixel-perfect still renders instead of free 3D: the world is a set of fixed camera pictures.

## 4. Level layout and count

- One level only, in two layers: the office (a small box about 3 x 3 m with a desk, a door gap each side, a monitor and
  a wall clock) and the building the cameras see.
- Building: 11 camera views (10 with pictures, 1 audio only) across a stage room, a dining hall, two side corridors
  (one with a corner), a supply closet, a kitchen (audio only), washrooms, and a cove with a curtain. Two corridors lead
  to the two office doors; this is a mirror-ish plan with a left route and a right route.
- Routes: a machine needs 3-5 steps along links to reach a door (for example 4 steps along the quickest route).
- Run length: one night about 9 minutes; nights 1-5 give about 45 minutes, plus the sixth and the custom night.
- Gates: night n+1 opens when night n is survived; night 6 after night 5; the custom night after night 6; the final
  star after the custom night at a very high setting.
- Pacing: nothing moves for the first couple of in-game hours on night 1; difficulty rises by AI level, not by new rooms.

## 5. Everything with AI

Health is not used; every AI is a stalker that ends the run on contact. "Level" = AI level 0-20. Opportunities
are the dice rolls from mechanic 9.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The leader bear | Slowest to start. Follows a fixed path through six rooms to the right corner of the office. Rolls every 3.02 s but does not move while the monitor is on him, and pauses when others leave or enter his room. At the right corner he can only attack when the monitor is up on a view other than that corner and the right door is open; once in the office with the monitor down he kills 25% each second; raising the monitor pauses the timer. Gives a laugh heard 1-5 times en route; hunts the player in power-out with a three-stage song and flashing eyes. Levels per night: 0, 0, 1, 1-2, 3, 4. | **Rubble Warden** (`stone_golem`): hulking cut-stone figure; rumbles replace the laughs; its eyes glow in the dark. |
| E2 | The rabbit guitarist | Starts in the stage room; left route only (through the supply closet or the left corner) to the left door. Rolls every 4.97 s. At the door: stands in the light window; if the left door is shut he returns to the dining room and tries again; if you raise the monitor with the door shut he jams in. Levels per night: 0, 3, 0, 2, 5, 10; +1 at 2, 3 and 4 AM. | **Gloam Wisp** (`wraith`): tall hooded floating figure that can only be seen as a dark outline in the door window; foot sound replaced with a low hum. |
| E3 | The chicken singer | Starts in the stage room; right route (restrooms, kitchen with pans heard on audio only, then right corner) to the right door. Rolls every 4.98 s. Same door rule as E2 on the right side; also may stand at the hall window. Levels per night: 0, 1, 5, 4, 7, 12; +1 at 3 and 4 AM. | **Hush Spinner** (`spider_queen`): huge-bellied spider that clatters on the kitchen pots when too far away; stands at the right door. |
| E4 | The pirate fox | Lives behind a curtain in a cove with four stages: hidden, peeking, leaning, running. Rolls every 5.01 s; a roll fails while the monitor is up (any camera). At stage 4 he runs to the left door; if the left door is shut he bangs on it, costs 1% power, then 6%, 11%... (+5% each time) and resets to stage 1; if open, he kills. If the camera shows the run-up hall he starts the run early; unwatched, he runs after 25 s. Levels per night: 0, 1, 2, 6, 5, 16; +1 at 3 and 4 AM. | **Cove Hound** (`shadow_hound`): gaunt hound that hides behind a hanging cloth, stages the same; hound bark on door hits. |
| E5 | The rare golden figure | Appears only if a camera's poster changes (about 1 in 100,000 per view of that camera); on lowering the monitor it stands in the office; raising it and lowering it again within 5 s removes it; otherwise it kills and crashes the game. | **Pale Echo** (`ghost`): a sheet ghost that replaces the picture in a frame; same timing. |
| E6 | The recorded phone caller | Scripted voice per night (nights 1-4, then one unknown caller on 5), mutable after about 20 s; no movement, gives tutorial hints. | **Message Reel** (new model: wall tape recorder with a flashing light, same sounds as a call); voice lines are new text and speech. |
| E7 | The jumpscare attack (the kill event of every machine) | Attacker snaps to full-screen face; 1-2 s; sound sting; returns to title/retry. Interruptible by power-out only for a few cases. | Same event, with each replacement's face (above). |

Look-alike groups: E2/E3 share the door-and-jam rule; E1/E4 are watch-pauses. The caller is not a threat.

## 6. Goals and achievements

- Win: reach 6 AM alive on each night, then clear night 6, then clear the custom night at 20/20/20/20.
- Lose: any machine inside the office when the monitor is down, or while the power-out timer expires.
- Stars: three (nights 1-5, night 6, custom night at a very high setting).

Achievement kinds (our words):
1. Survive night 1. 2. Survive night 2. 3. Survive night 3. 4. Survive night 4. 5. Survive night 5. 6. Survive the
sixth night. 7. Clear the custom night at all four set to the maximum. 8. Finish a night with more than 20% power left.
9. Finish a night with under 3% power left. 10. Finish a night without raising the monitor more than 10 times.
11. Shut a door on a machine that is standing in the door window. 12. Survive a power-out until morning. 13. Bring the
rare figure in and dismiss it in time. 14. Stop the cove machine 3 times in one night. 15. Hear every kind of sound
cue once. 16. Mute the call the first moment possible. 17. Finish a night using the lights fewer than 5 times.
18. Finish a night with both doors never shut. 19. Never let one machine pass the half-way room in a night.
20. Unlock every night.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the four mascot characters (names, looks) | Own title; E1-E4 replaced as in section 5 (`creatures.json` keys for the models above) |
| The building and the pizza restaurant theme | A night-time workshop-museum of crafted figures; rooms named by us (hall, store, kitchen-hall, cove, closet) |
| The phone caller, his lines and the tutorial script | A message reel, new lines (E6) |
| The jumpscare art and sounds, the music box and the laugh | New sound ids and own face art |
| The golden figure and its poster gag | A pale echo in a picture frame (E5) |
| The star and night names, "Custom Night" menu art | Own words ("Long Night"); same structure |
| The office look and the monitor/map art | Own office from `desk`, `crt_monitor`, `ceiling_lamp_flicker`, `wall_clock`, `door` |

Not allowed list for a building agent: no restaurant mascot shapes (bear with hat and bow, rabbit, chicken with a bib,
fox with a hook); no copied name, quote, catchphrase, jingle, jumpscare picture or lore; no copied room plan or camera
labels (such as the original's letter-number names); keep the nights count and AI tables as numbers only.

## 8. Match against what we already have

Base: neither base fits. The nearest is the walking sim (fixed level of `items`, HUD text label) for the office, but
no camera switching, no enemies, no bars. The block sandbox holds the creature AI, a clock, and HUD bars but cannot
hold a seated player or rooms with cameras.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Fixed seat | walking sim `mover` lock axes, `cam.offset` | 40 | Lock both axes, add small look turn, no motion |
| 2 Camera monitor | none; the level editor free camera is a debug tool | 5 | New camera-feed system |
| 3 Camera feeds | none (no render to texture or picture-in-picture in the 3D renderer) | 5 | Draw each room from a fixed camera onto the TV picture |
| 4 Two doors | placed doors that open and shut (sandbox world) | 40 | A button-driven door state; walking sim has doors for goals only |
| 5 Two hall lights | torch omni lights (`sandbox.cpp _torchlight`) | 30 | Switchable light with a window pose |
| 6 Power | none; hunger bar drain is the nearest | 30 | One shared meter with usage levels |
| 7 Power-out | knocked-out screen and timers in `survival.cpp` | 15 | New timed event |
| 8 Night clock | sandbox day clock (record `sandbox.day`) | 50 | Rescale to six hours; sandbox only |
| 9 Movement opportunity | `Mobs` think timer | 30 | Add per-creature interval and 1-20 roll |
| 10 AI level by night | `library/tune.json` data per record | 60 | Table of levels per night and hour |
| 11 Room graph | none; creatures have no path finding | 5 | New link graph |
| 12 Door attack and jam | data attack at range with a clear line (`attacks`) | 30 | Attack gate on door state |
| 13 Hide-when-watched | tallerman teleport `looked_at` only | 25 | Pause while in view |
| 14 Sound cues | 54 sound ids, no positional audio | 45 | Add hum, clatter, laugh variants; per-room mix |
| 15 Jumpscare loss | red hurt flash and KNOCKED OUT screen | 40 | Full-screen face and sound; replace the knockout |
| 16 Rare event | none | 5 | New random rare event |
| 17 Phone call | none; `core/stream.cpp` voice is off | 10 | Play a clip with a mute button |
| 18 Night progression | `level chain` (`next`, `levels.json`) | 60 | Each night is a record in a chain |
| 19 Save and menu | main menu CONTINUE | 80 | Uses the level reached |
| 20 HUD | sandbox HUD bars and text; walking sim text label | 35 | Clock and power labels in the walking sim |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Freddy-class stalker | `creatures.json` hostile with `windup` attacks | 25 | Needs the path, watch rule, laugh sounds and slow kill timer |
| E2 left stalker | same | 25 | Needs door state and retreat graph |
| E3 right stalker | same | 25 | Same, mirrored |
| E4 cove runner | `shadow_hound` + `windup` | 30 | Needs stages, curtain, power-hit |
| E5 rare figure | none | 5 | New event and model reuse (`ghost`) |
| E6 phone caller | none | 10 | Audio clip system |
| E7 jumpscare | hurt flash | 40 | New full-screen event |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Office room | `desk`, `crt_monitor`, `door`, `ceiling_lamp_flicker`, `wall_clock` props | 85 | Place in a fixed level |
| F2 Building of 11 rooms | fixed level of `items` and level pieces | 60 | Built with the editor |
| F3 Two-route plan | editor | 70 | Place rooms and links |
| F4 Nights 1-5 chain | `next` chain | 60 | Records per night |
| F5 Night 6 and custom | records and `tune.json` | 60 | Same |
| F6 Dread sound and ambience | `ambience` dungeon/room | 70 | Use existing loops |
| F7 Dark PS1 look | PS1 renderer, fog | 85 | Tuning only |
| F8 Achievement list | `achievements.cpp` data list | 70 | Data only, plus new counters |

Counts: mechanics 20 rows, AI 7 rows, features 8 rows = 35 rows. At 80 or more: 3 of 35 (9%) (mechanic 19, F1, F7).

## 9. To build (everything under 80)

### Code

1. **A seated, camera-bank game mode** (a third base): fixed seat, monitor up and down, 11 feeds on the TV picture,
   door and light buttons (lifts 1-5, F2, F3: scores 5-40 up).
2. **Shared power meter with usage levels, power-out sequence** (lifts 6, 7).
3. **Room graph with dice-roll opportunities, AI levels by night and hour, watch-pause rule** (lifts 9-13, E1-E4).
4. **Door and light state affecting attacks** (lifts 4, 5, 12, E2, E3).
5. **Night clock of six hours and night chain with stars** (lifts 8, 18, F4, F5).
6. **Full-screen jumpscare and rare event, phone clip with mute** (lifts 15-17, E5-E7).
7. **Positional sound cues** (lifts 14).

### Model / art

- New `Message Reel` tape recorder and a poster frame variant. Other models are reused (section 5).
- picture wanted: a still of the office from the seat with a doorway each side, to size the TV picture.
- picture wanted: a camera-feed look (grey, static, timestamp) in our own style.

## 10. Not verified

- Looked up: Wikipedia (summary, release, nights, doors, power), a Steam community strategy guide (power usage by tools,
  Foxy's power cost, Freddy and Golden Freddy rules, phone calls), a second Steam guide (routes, night 6 and 7 notes,
  rare figure), a Steam forum post (drain by usage, power milestones), ModDB technical post (interval seconds, via
  search summary), a fan test site (AI levels by night and the +1 at set hours), a GameFAQs guide (rare figure chance).
- Conflicts: night length is "about ten minutes" on Wikipedia and about nine (90 s an hour) on the Steam guide; the
  rare-figure chance is 1 in 100,000 (Steam guide) versus 0.001% per view (GameFAQs); I kept 1-in-100,000.
  Source sites that refused automated reads: the main fandom wiki, StrategyWiki, one more.
- From memory: the 99% start and the 11 camera count; the power-out time range comes from the Steam guide.
- WHAT_WE_HAVE was trusted; no code was opened. Owner decision: the jumpscare and the stalker-who-moves-when-unwatched
  are the trademark behaviours; kept the mechanics, changed the look.
