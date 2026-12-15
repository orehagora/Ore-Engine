# Breakdown: Celeste (2018, single player, the base game plus the free late chapter)

Facts come from the game's own published player source on GitHub (movement numbers, read directly), Wikipedia, and the Celeste fan wiki at celeste.ink (entities). Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A precision platformer: you climb a mountain one single-screen room at a time, with a jump, a one-use eight-way air dash and a limited wall grip. Touching a hazard kills you at once and you restart the same room in under a second, so failing is cheap and learning is the game. What cannot go: the single air dash that refills only on touch-down (or on a gem), instant retry in the same room, and forgiving input timing (coyote time, jump buffer, corner correction). Without those it stops being this game.

## 2. Mechanics

All numbers are pixels per second in a game drawn at 320 x 180 with 8 px tiles (so 8 px = 1 tile), from the game's player source.

**Camera and view**
- **View**: 2D side view, one room fills the screen (about 40 x 22.5 tiles); the camera locks to the room and scrolls only inside bigger rooms.
- **Room swap**: leaving the screen edge loads the next room with a short slide; spawn point is per room.

**Movement**
- **Run**: top speed 90, acceleration 1000 on the ground; air acceleration is 65% of that; slowing down from over-speed uses 400.
- **Gravity and fall**: gravity 900; max fall speed 160; holding down raises max fall to 240 (accel 300); near the top of a jump (speed under 40) gravity is halved, giving a float.
- **Jump**: launch speed 105 up plus 40 sideways boost in the held direction; jump height is variable: holding the button keeps the rise for up to 0.2 s.
- **Coyote time**: you may still jump 0.1 s after leaving a ledge.
- **Jump buffer**: a jump press shortly before landing still counts (about 0.08 s, memory).
- **Corner correction**: head bumps are nudged up to 4 px around a corner; dashes nudge 4 px too; jump-through ledges nudge 6 px.
- **Wall jump**: when within 3 px of a wall you can kick off it; sideways speed 130 (run plus boost), control forced for 0.16 s.
- **Wall slide**: touching a wall while falling and pushing into it caps the fall at 20 and starts at a slow slide for up to 1.2 s.
- **Duck**: crouch lowers the body; ducking sliding keeps friction 500.
- **Dash**: press the dash button with a direction (8 ways, or facing if none): a burst at 240 for 0.15 s, then speed drops to 160 (diagonal-up end speed x0.75); freeze-frame of 0.05 s at the start; one dash by default, refilled on touching the ground, a green gem, a bounce, or grabbing a wall when you are tired; cooldown 0.2 s before the next dash, refill cooldown 0.1 s. Dash input is buffered too.
- **Dash tricks**: a downward dash that ends on the ground gives a "super jump" (horizontal 260, 1.25 times for ducking), a "hyper" low skid jump, and a wall version (speed 160 up, side 170); frozen-time bonus jumps are all kept on the same buttons.
- **Climb**: hold grab at a wall: stamina total 110; climbing up costs about 45.5 a second at speed 45 up; hanging still costs 10 a second; jumping off the wall costs 27.5; going down is free at 80; below 20 stamina the player flashes and starts to slip at 30. Stamina refills on touching ground.
- **Climb hop**: pushing up at a ledge top hops over with 120 up, 100 sideways.
- **Bounce**: bouncing on a creature or spring gives 140 up (super bounce 185); the dash is refilled.
- **Swim**: in water the player floats and paddles; no breath limit (memory).
- **Launch and bubbles**: some objects fling the player at 280 and cancel below 220.

**Hazards and objects (rules, not placement)**
- **Instant death**: spikes, spinners, falling off the bottom, being crushed; respawn in the same room with full dash, about 0.9 s (memory).
- **Dash gems**: green gems refill a dash and respawn after a few seconds (memory); a second gem kind gives two dashes.
- **Moving blocks**: blocks that fly when you dash at them, give momentum if you ride them, and return after (memory).
- **Falling blocks, crumbling platforms, bubbles, springs, dream-block (dash through solid with locked direction at 240), feather (free flight about 5 s), core flip (hot/cold toggles), cassette blocks (two phases flip on a beat).**
- **Collectibles**: strawberries collected after standing safe for 0.15 s; some are winged or locked; heart-shaped crystals open gates; tape cassettes unlock B-side rooms.

**Assist mode** (looked up): game speed lowered, unlimited dashes, invincibility; a "variant" menu also offers more.

**Progression and saving**
- **Chapters**: a prologue plus 9 numbered chapters (7 mountain chapters, a core chapter, and the free late chapter); each has an A side, B side (unlocked by a cassette) and C side (short, very hard).
- **Save**: auto-save at room end; per-chapter berry count, deaths, time.
- **Death and timing**: death count and clear time shown per chapter; a speedrun timer option.

## 3. Themes and features

- Tone: a young climber facing anxiety and self-doubt; warm, hopeful, pixel-art world; no combat.
- Each chapter has its own setting and one new gimmick (snow, hotel, wind, ice, temple, mirror, summit, core heat/cold).
- Cutscenes between rooms; a doppelganger of the heroine as the main antagonist and later ally.
- A joyful soundtrack that shifts with the chapter and has remixed B-side versions.
- Optional extra layers: strawberries, crystal hearts, tapes, golden berries that need a no-death run.

## 4. Level layout and count

- Style: a chapter is a chain of 30-50 one-screen or wide rooms (memory), each a self-contained puzzle of jumps and dashes with one safe checkpoint every few rooms.
- Count (looked up): prologue + chapters 1-9 as above; every chapter 1-8 has A, B and C sides; the late chapter has a single long run with an extra mini-gimmick each room.
- Pacing: a new mechanic is taught in a quiet room, combined in the next two, then tested hard; B sides remix the same mechanics; C sides are three rooms each.
- Gates: crystal hearts unlock the core chapter door (4 / 15 / 23 hearts, looked up); cassettes unlock B sides; all B sides unlock C sides.
- Run length: an A side is 20-40 minutes, a full clear around 8-12 hours (memory).
- We record this as style, rules and counts only; no room, chapter or puzzle is copied.

## 5. Everything with AI

Health class: every hazard kills in one hit; the player has no health. Bosses are beaten by reaching a goal or surviving a pattern.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Seeker (purple one-eyed hunter) | Waits, notices the player when in line, charges in a straight dash once the path is clear; kills on touch; stomping stuns it briefly and refills the dash; crush destroys it. | **Hunter mine** [`hover_mine`, retinted moss] |
| E2 | Snowball | Launched from the right side across a room; deadly from the side or below; stomped from above it bounces the player and refills the dash. | **Rolling boulder** [`boulder_round`] |
| E3 | Spinner (crystal ring) | Static ring that kills on touch; sometimes in connected rows; some move along a path. | **Spore burst** [`spore_puff`, retinted] |
| E4 | Dust bunny | Black lethal hazard, static or moving like a blade. | **Bristle wasp nest** [`wasp_swarm`, retinted dark] |
| E5 | Blade (spinning star) | Spins along a line or circle; kills on contact. | **Swinging ball** [`spike_ball_swing`] |
| E6 | Pufferfish (late chapter) | Touch the dotted lower area and it explodes, launching the player; bouncing on it pushes it down. | **Bounce clam** [`snapping_clam`] |
| E7 | Heroine's double, chaser (up to 5) | Appears 3 s behind the player (then 1 s behind the previous one) and follows her path through walls; touch kills. | **Echo wraith** [`wraith`] |
| E8 | Heroine's double, boss | Fires beams and red shots on a pattern, jumps to a new spot when hit by a shield-bounce; player survives rooms of shots until its hits are done. | **Mirror knight** [`haunted_armour`] |
| E9 | Hotel host boss (ghost) | Charges at the player; deadly from the side or below; stomping from above refills the dash. | **Slab giant** [`armoured_ogre`] |
| E10 | Fireball and ice ball (core chapter) | Fireballs fast and deadly on a path in hot mode; iceballs slower, bouncing off the top refills dash. | **Ember sprite** [`fire_sprite`] and **frost shard** [`ice_elemental`] |
| E11 | Hot bumper / core block | Hot bumper kills; ordinary bumper flings the player; core block flings you away. | **Bounce pad** [`spring_pad`] and a hot variant (retint) |
| E12 | Lightning (late chapter) | Wall-blocking arcs deadly until the generator is destroyed. | **Arc gate** [new model: a pair of posts with a glowing line] |
| E13 | Crusher (prologue) | Falls when the player is near; crushes. | **Slab crusher** [`platform_floating`, with spikes] |
| E14 | Spikes, trigger spikes | Spikes kill on touch from the pointed side; trigger spikes harmless until you leave them, then turn lethal. | **Spike plate** [`spike_trap`] |
| E15 | Falling block | Falls after being touched or triggered; some carry spikes. | **Drop crate** [`crate`] |
| E16 | Bird guide (tutorial) | Flies ahead and shows the next dash direction. | **Guide bird** [`bird`] |
| A1 | Friendly NPCs (hotel guests, old woman, bird, mother, summit hiker) | Stand in place and talk in scripted cutscenes; no AI. | **Villager statues** [`h_farmer`, `h_explorer`, `s_granny`, `h_hunter`] |
| P1 | Player (the climber) | Not AI; replacement is a new model: a small climber with a long scarf-hair whose colour shows the dash state (red = ready, blue = used, pink = two dashes). | new model: small climber, scarf hair |

Rule note: hair colour states (auburn, cyan, pink) are looked up; ours get different colours.

## 6. Goals and achievements

- Goal: reach the summit (the end of the last mountain chapter), then optionally clear every B and C side, collect all strawberries and hearts, finish the late chapter.
- Lose: there is no lose; each death sends you to the room start. Win: finishing the last chapter.
- Achievements (our words): finish the prologue; clear any room without dashing; clear a room with no jump; first collected berry; first gem dash; kill a room's boss; finish chapter 1; finish chapters 2-4; finish chapter 7; collect a crystal heart; collect a tape; open a core door; all hearts; clear a B side; clear a C side; a golden run (no death in a chapter); die under 100 times in a chapter; die over 1,000 times total; use the climb for a whole room; clear a room in assist mode; finish all chapters.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, heroine name, her double's name, the mountain, chapter and level names | New names (our prompt record) |
| Story, dialogue, cutscenes (the panic attack story, mountain theme) | A different short story of our own |
| Every room and chapter layout; the dash puzzle chains | New rooms from the style rules in section 4 |
| Characters (hotel host, bird, old woman, hiker, guests) | Our `h_*` / `s_*` figures in section 5 |
| Soundtrack and B-side remixes | Our own chiptune loops (section 9) |
| Pixel art of strawberries, crystal heart, tapes | Our pickups: `fruit_apple`, `gem`, `star` |
| The strawberry and dash-gem trademarks | `fruit_apple` for berries, `gem` for dash refills |
| Seeker, dust bunny, spinner, pufferfish, chaser shapes | Models in section 5 |

Not-allowed list for a building agent: no original room layout, no names, no dialogue or story beats, no recorded or recomposed original music, no exact art, no names from chapter titles.

## 8. Match against what we already have

Base: the walking sim (smooth world, one body, record `mover`, `mover.lock` x for side view). It has no dash, no wall grip, no stamina, no hazards, no instant restart and no side-view record. The block sandbox has fights and creatures but only first person.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view, one room per screen, locking camera | `cam.offset` to the side with `mover.lock` | 40 | Fixed side camera per room; room locking and swaps are new |
| M2 Run (90, accel 1000, air x0.65) | walking `mover` speed/accel | 70 | Retune speed and accel; air multiplier new |
| M3 Gravity, max fall, fast fall, half-gravity float | `mover.gravity` 22 | 50 | Add max fall and apex float |
| M4 Variable-height jump (hold 0.2 s) | `mover` jump 1 m, fixed | 30 | Hold-to-extend jump new |
| M5 Coyote time 0.1 s | none (digest says no coyote) | 10 | Timer after leaving floor |
| M6 Jump buffer | none | 10 | Timer before landing |
| M7 Corner correction | floor snap, steps 9 cm | 15 | Nudge on head or side bump |
| M8 Wall jump | none | 5 | Wall probe + kick |
| M9 Wall slide | none | 5 | Cap fall near wall |
| M10 Duck | none | 0 | Crouch height |
| M11 Eight-way air dash with one charge | none | 5 | New dash state, charge counter |
| M12 Dash freeze-frame and end speed | none | 5 | Time pause 0.05 s |
| M13 Super jump / hyper / wall variants | none | 0 | Dash-state exits |
| M14 Climb and stamina bar | ladder climb in sandbox only | 15 | New state, HUD bar |
| M15 Climb hop at ledge | none | 0 | Hop state |
| M16 Bounce on enemies, springs | none (no rigid bodies, no stomps) | 5 | Contact test from above |
| M17 Water swim | sandbox flowing water only | 15 | Water zone |
| M18 Instant death and same-room respawn | sandbox death differs (bundle, bed) | 20 | Instant reset to room spawn |
| M19 Dash gems and refill sources | pickups | 20 | Pickup gives a dash |
| M20 Moving, falling, crumbling blocks | none (no moving platforms) | 5 | Movers with triggers |
| M21 Dream block, feather, core flip, bubbles, cassette blocks | none | 0 | Each a new object state |
| M22 Strawberries, hearts, tapes | pickups | 40 | Counters per chapter, gates |
| M23 Assist mode | `library/tune.json` | 20 | Options for game speed, dash, invincible |
| M24 Chapter list, B and C side unlocks, save | `next` chain, `levels.json` | 40 | Level chain with unlock flags |
| M25 Deaths and time per chapter | stats exist, no HUD | 25 | Counters + label |
| M26 Cutscenes with dialogue | cheer clip; no dialogue boxes | 5 | Text box system |
| M27 Moving-hazard paths (spinner rows, blades) | creatures wander 1.5 m | 10 | Path followers |
| M28 Sounds and music loops | 54 sounds, two loops | 35 | Add tracks |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Seeker | sandbox creature chase (16 m, through walls) | 20 | Line-of-sight charge needs new AI; `hover_mine` finished |
| E2 Snowball | none | 10 | Projectile on a lane; `boulder_round` finished |
| E3 Spinner | static prop | 25 | Kill zone with prop |
| E4 Dust bunny | none | 10 | Moving kill zone |
| E5 Blade (path) | none | 10 | Path mover; `spike_ball_swing` finished |
| E6 Pufferfish | none | 5 | Launch on touch |
| E7 Echo chaser (replays path) | none | 5 | Record and replay the player path |
| E8 Double boss | sandbox boss code (slam, volley) | 15 | Pattern shots; code is first person only |
| E9 Ghost boss charge | sandbox boss `slam` | 15 | Side-view charge |
| E10 Fireball / iceball | creature bolts (16 m/s) | 25 | Path ball, hot/cold state |
| E11 Bumper and core block | none | 5 | Launch zone |
| E12 Lightning gate | none | 5 | Toggle hazard |
| E13 Crusher | none | 5 | Trigger fall |
| E14 Spikes | `spike_trap` prop, block `harms` (lava) | 30 | Harm zones from a block's `harms` |
| E15 Falling block | sand/gravel fall in sandbox | 20 | Trigger and fall |
| E16 Guide bird | `bird` model, static | 10 | Scripted flight |
| A1 Friendly NPCs | villager strolls | 10 | Static NPCs + text |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Room style (one-screen rooms, chain of 30-50) | level editor adds models, fixed levels with `start` and `goal` | 40 | Hand-built rooms |
| F2 Chapter structure A/B/C | `next` chain | 35 | Data |
| F3 Gimmick set per chapter (wind, ice, temple, core) | none | 10 | Per-chapter mechanics |
| F4 Enemy models | `hover_mine` 92, `boulder_round` 92, `spore_puff` 91, `wasp_swarm` 92, `spike_ball_swing` 91, `snapping_clam` 91, `wraith` 92, `haunted_armour` 91, `armoured_ogre` 91, `fire_sprite` 91, `ice_elemental` 91, `spring_pad` 91, `spike_trap` 95 | 90 | Reuse |
| F5 Setting props (hotel, temple, mirror, ridge) | `tavern_front`, `temple_pyramid`, `cliff_face`, `ice_spire`, `snowy_pine`, `windmill` | 85 | Reuse |
| F6 Pickups (berry, gem, heart, tape) | `fruit_apple` 93, `gem` 93, `star` 93, `key` 92 | 90 | Reuse |
| F7 Player model | none | 0 | New model |
| F8 PS1 look and pixel-art feel | PS1 renderer | 60 | PS1 3D instead of flat pixels |
| F9 Cutscene dialogue and story | none | 5 | New |
| F10 Room-by-room camera and spawn | `cam.offset`, `start` | 30 | Room trigger system |

Counts: mechanics 28 + AI 17 + features 10 = 55 rows; at 80 or more: 3 of 55 (5%).

## 9. To build (everything under 80)

**Code**
1. Platformer core state machine, 2D side view, room spawn and instant retry (lifts M1-M13, M18, M25, F10).
2. Dash with charge, gems and refills; climb with stamina (M11-M15, M19, M14).
3. Hazard kit: kill zones, falling/moving blocks, springs, bubbles, dream blocks (M16, M20, M21, E1-E6, E10-E15).
4. Room, chapter, B and C side flow, saving, assist mode (M22-M25, F1-F3).
5. Echo chaser and boss patterns (E7-E9, M27).
6. Cutscenes and text boxes (M26, F9).

**Model / art**
- Player climber with a scarf-hair (F7) and a doubled colour state.
- Arc gate model (E12); pickup retints (F6).
- picture wanted: a mock-up of a one-screen room at 276 x 191 with the climber, a spring and a gem.
- Sounds: jump, dash, land, gem, death, berry; chapter loops with remixes.

## 10. Not verified

- Looked up: the game's own player source on GitHub (every movement constant in section 2: run, gravity, jump, dash, climb, bounce, wall, super jumps, freeze time); Wikipedia (2018 release, eight base chapters plus a free late chapter, B sides, C sides, assist options); the celeste.ink fan wiki (entities, 5 chasers, heart door counts 4/15/23, 110 stamina, 5 s feather, 0.15 s berry safe time).
- From memory: jump buffer length (about 0.08 s), respawn time, swim details, gem respawn time, room counts per chapter, run length, a prologue plus chapters 1-9 split (the Wikipedia page says eight base chapters; the fan wiki numbers chapters 1-9, so I counted the prologue separately), the 175-style berry count was not used.
- Doubt: the Wikipedia fetch was truncated at 100,000 characters, so it was not fully read.
- Owner call: the double (a mirrored shadow self that chases) is the game's signature; behaviour kept, look and name changed.
- Our project: only `WHAT_WE_HAVE.md` read.
