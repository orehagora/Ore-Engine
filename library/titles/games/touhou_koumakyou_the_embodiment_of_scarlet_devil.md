# Breakdown: Touhou Koumakyou: the Embodiment of Scarlet Devil (2002, single player, original Windows game)

Looked up 28 Nov 2026: Wikipedia (this game and the series page), search summaries of the Touhou wikis, a strategy page and TV Tropes. The Touhou wiki sites, Fandom and Giant Bomb refused or gave only menus, so most scoring numbers are from memory and marked "(memory)". Bullet patterns are recorded as kinds, never as this game's spell cards.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A small player ship-like figure sits at the bottom of a fixed rectangle on a vertically scrolling screen and flies in eight directions while an automatic shot fires upward. Enemies and bosses fill the rectangle with hundreds of slow, patterned bullets. The player wins by reading the pattern and slipping through gaps with a tiny hitbox, shown when moving slowly. Bosses fight in timed "named attack" phases with a score bonus for clearing them without dying or using the screen-clearing bomb. Take away the dense readable patterns, the tiny hitbox with a slow mode, or the bomb-and-graze risk reward, and it stops being this game.

## 2. Mechanics

### Camera and view
- **Fixed playfield**: a portrait rectangle (about 384 x 448 of a 640 x 480 window (memory)) with a score panel on the right; scrolling background art in layers, no camera movement.
- **Top-down view only**: no depth, no zoom.

### Movement
- **Eight-direction free flight** in the playfield, clamped at the edges; speed normal and slow.
- **Focus (slow) mode**: hold a key: movement slows (about 2 px against 4 px a frame (memory)), the shot narrows to a focused form, and the small hitbox is shown on later games; the original game did not show it (Wikipedia).
- **Tiny hitbox**: only a few pixels in the middle of the body counts; the drawn body is much bigger (memory for the radius).

### Combat
- **Auto-fire shot**: holds the shot key; shot power levels up to a maximum of 128 power points (Wikipedia, search summary); more power adds more shot streams, with steps at set power values (memory).
- **Shot types**: 2 characters with 2 shot types each, so 4 combinations (Wikipedia); one is a homing needle style, one a wide spread, the others a narrow strong beam and a bomb-focused kind (memory for details).
- **Bomb**: a limited number per life (3 at start by default, adjustable in options, Wikipedia); bomb gives short invulnerability, clears enemy bullets and hurts enemies a lot (Wikipedia series page); a bomb used within about 6 frames after a hit stops the death, the "deathbomb" (search summary: 6 frames, said to shrink after each success).
- **Lives**: 3 at start by default, adjustable (Wikipedia); a hit removes one life, the player respawns with brief invulnerability (memory); game over at 0 with a continue screen (memory for number of continues).
- **Extra lives**: given at score thresholds (Wikipedia); the values are (memory).
- **Graze**: a bullet passing within a small ring of the hitbox gives 500 points (Wikipedia, search summary) and is counted.

### Resources and scoring
- **Power items** from enemies; full power also adds an auto-collect line at the top of the screen that pulls every item to the player (search summary).
- **Point items**: worth more the higher on screen they are collected (search summary); the top value is (memory).
- **Bonus items** (extra bomb, extra life pickup, big power) from some enemies and bosses (memory).
- **Boss phase bonus**: a named-attack phase gives a bonus that shrinks with the phase timer and is lost if the player dies or bombs (search summary of a strategy page); clearing the game also gives a bonus that depends on not dying and not bombing.
- **Difficulty**: 4 levels plus Extra; difficulty changes bullet counts, fire rate, movement patterns, and which named phases are used (search summary).
- **Dynamic rank** that eases or toughens the next stage based on deaths and power (memory).

### World rules
- **Stages**: 6 stages plus one Extra Stage opened by clearing the game on any one difficulty without a continue (search summary and Wikipedia).
- **Ending branches**: Easy difficulty ends after stage 5 with a bad ending (Wikipedia); 2 characters each have their own story text (memory).
- **Sub-bosses**: in stages 1, 3 and 5 a sub-boss appears (search summary); the final stage's sub-boss is a returning earlier boss (search summary).
- **Stage rhythm**: waves of small enemies, a sub-boss, more waves, then a boss with several phases (memory).
- **Dialogue before a boss**: short back-and-forth text with a portrait (memory).

### Saving and UI
- **Score screen**: best scores per character and difficulty, a log of every named phase seen with captures and clear counts (search summary: 64 phases total).
- **Practice**: pick a stage once cleared (memory); replay saving (memory).
- **HUD side panel**: score, hi-score, lives, bombs, power, graze count (memory).
- **Music**: one track per stage and boss (memory).

## 3. Themes and features

- A gothic mansion world behind a wall of mist, with a night-time and moon-lit tone, reached by an investigator through lake, forest, cellar and clock tower style areas.
- A cast of mostly young women who are not human: nature spirits, a vampire family, magicians and a maid.
- Very fast, loud, melodic chiptune-style rock for each stage.
- Dense decorative bullets: the screen is meant to be pretty as well as deadly.
- An extra stage for players who finish without a continue.
- A fan culture of one-credit clears (not a mode of the game).

## 4. Level layout and count

- **Stage count**: 6 main stages plus 1 Extra Stage (Wikipedia); 7 main bosses in a run (6 stage bosses plus the extra stage boss; the roster of seven bosses is confirmed by a Touhou wiki list).
- **Stage shape**: a one-direction scroll with no choices; about 2-3 minutes of small waves, one sub-boss in some stages (1, 3, 5, final: search summary), then the boss; whole run roughly 35-45 minutes (memory).
- **Boss shape**: each boss has 2 plain phases and 1-3 named phases; the final boss has more; the extra boss has the most (memory); 64 named phases in the game across difficulties (search summary).
- **Progression**: no gating; a new difficulty or character is free; the Extra Stage is the only unlock.
- **Difficulty**: 4 levels; a later level raises bullet counts and speed and lets in harder named phases.
- **Pacing**: stage 1 teaches a few patterns slowly; each later stage adds one new idea (a gimmick such as fog, a time effect, or mirrors) (memory).
- **Playfield size**: one 384 x 448 box for all stages (memory).

## 5. Everything with AI

All the roster is original in this game. Enemies are grouped by behaviour; bullet patterns are listed as kinds below. No name, drawing or phase from the original is reused.

### Regular enemies

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small flyers that come in a line (winged girls, spirits) | Enter from a side or the top in a column, fly a fixed arc, fire 1-3 aimed single bullets then leave; 1 hit points kind of 1-3 shots of the base shot (memory); drop a power or point item | **Dusk bat** [`bat`] flock |
| E2 | Small flyers that drop and stop | Fly to a set point, stop, fire a ring of 8-12 bullets then fly off; 3-5 shots (memory) | **Spark mote** [`fire_sprite`] |
| E3 | Fast diving enemies | Drop straight at the player's column, then turn away; no bullets; hurts on contact | **Wasp swarm** [`wasp_swarm`] |
| E4 | Mid-size enemy with a spread (bigger flyers) | Hover at the top, fire a fan of 5-7 bullets, repeat every 1.5 s (memory); 10-20 shots (memory); drops bigger items | **Floating eye** [`floating_eye`] |
| E5 | Item carriers | Slow flyers coloured differently; killing one gives a large power or bomb item; fire nothing | **Jellyfish** [`jellyfish`] (tint) |
| E6 | Enemy pairs that mirror | Two enemies enter from opposite sides, fire mirrored bullets | **Hover mine** [`hover_mine`] pair |
| E7 | Ground-lane turret kinds | Fixed to the scroll, fire an aimed line burst; no movement | **Turret** [`turret`] |
| E8 | Enemies that run laps (circle a point) | Orbit a set centre firing bullets outward then leave | **Ghost** [`ghost`] |
| E9 | Familiars (orbiting helpers of bosses) | Orbit the boss, fire aimed bullets, die with the phase | **Tiny ufo** [`tiny_ufo`] |
| E10 | Sub-boss | Larger body, health about 1.5x a mid enemy (memory), one or two plain phases | **Gargoyle** [`gargoyle`] |

### Bosses (7)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | First stage boss (weak darkness caster) | 2 phases; slow move, ring and spiral kinds; low health | **Hollow-eye bloom** [`carnivorous_plant`] |
| B2 | Second stage boss (small ice fairy) | 3 phases; freezing-style bullets that slow after leaving the boss; speeds up in a later phase | **Frost sprite** [`ice_elemental`] |
| B3 | Third stage boss (gate guard, martial) | 3 phases; fast aimed and crossing lines; moves about the whole width | **Hulk brute** [`orc_brute`] |
| B4 | Fourth stage boss (reading magician) | 4 phases; elemental sets (one element per phase); many slow overlapping streams | **Stone golem** [`stone_golem`] |
| B5 | Fifth stage boss (maid, time and knives) | 4 phases; thrown lines of blades that stop and restart; time-skip dash | **Rust sentry** [`robot_guard`] |
| B6 | Final boss (vampire ruler) | 5+ phases; big mix of lasers, ring bursts, aimed lines | **Wraith** [`wraith`] |
| B7 | Extra boss (small sister, destroyer) | 7+ phases; the most complex sets; clones of herself in one phase | **Spider queen** [`spider_queen`] |

### Bullet pattern kinds (original patterns not reused)

| # | Kind | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Aimed single | One bullet fired at the player's position when fired; speed medium | Bullet bolt with a glowing ball |
| P2 | Aimed burst | 3-5 single bullets in a row at the same angle, 0.1 s apart | same bolt data |
| P3 | Fan | 3-9 bullets spread over a set angle, one aim point | same |
| P4 | Ring | N (8-32) bullets in an even circle round the shooter | same |
| P5 | Spiral | Ring with a turning start angle each shot, so arms rotate | same, rotating emitter |
| P6 | Double spiral | Two spirals turning opposite ways | same |
| P7 | Random scatter | Bullets in random directions and speeds | same |
| P8 | Rain | Bullets spawn along the top edge and fall at set speeds | same |
| P9 | Curtain | A wall of bullets with one gap moving sideways | same |
| P10 | Laser line | A long thick beam with a warning line first, then a hit zone | beam box with tell |
| P11 | Rotating laser | A beam that sweeps through an arc | same |
| P12 | Slow-fast speed change | Bullets stop or slow after leaving the shooter then speed up in a new direction | bolt with speed phases |
| P13 | Split bullets | A bullet bursts into smaller ones after a delay | same |
| P14 | Homing bullets | Bullets that curve gently to the player for 1-2 s | same |
| P15 | Bounce bullets | Bullets reflect off the playfield edges once or twice | same |
| P16 | Cross lines | Two sets of bullets crossing at an angle | same |
| P17 | Bullets that freeze in place | Bullets stop in a grid then all start at once | same |
| P18 | Orbiting bullets | Bullets circle the boss first, then fly outwards | same |
| P19 | Knife lines (fast thin) | Fast narrow bullets in parallel lines | same |
| P20 | Time-stop patterns | The bullet field freezes (for the player too in some, memory), then resumes with new directions | pause state |
| P21 | Mirror and clone patterns | Copies of the boss fire from other spots | clones |
| P22 | Gap patterns (safe lane) | A pattern built with a lane of fixed width the player must find | same |
| P23 | Chase bullets from the side | Bullets from the screen sides toward the middle | same |
| P24 | Mixed set | Two of the above fired together | same |

Bullet counts, speeds and hit sizes: the number of bullets on screen rises to several hundred at hardest points (memory).

### Allies, merchants and others

None in the playfield. The story characters appear only in the dialogue before a boss; our replacement is a portrait and a text box [`h_mascot`, `s_maid`, `s_wizard` heads].

## 6. Goals and achievements

- **Win**: beat the last stage boss; Extra Stage after that.
- **Lose**: out of lives and out of continues; game over.
- **Side goals**: score, no-bomb run, no-death run, all phases captured, no-continue clear.

Achievement kinds (our words):
1. Clear stage 1.
2. Clear all six stages on one difficulty.
3. Clear on each of the four difficulties.
4. Clear with each shot type.
5. Clear the Extra Stage.
6. Finish a stage without dying.
7. Finish a stage without a bomb.
8. Graze 100, 1000 bullets in one stage.
9. Clear a boss phase with no death and no bomb.
10. Capture 10, 30, 64 named phases.
11. Beat a boss in the first 10 seconds of a phase.
12. Reach full power.
13. Collect 100 point items in a stage.
14. Earn an extra life by score.
15. Clear without a continue.
16. Deathbomb a hit.
17. Beat a stage on Easy.
18. Finish a run in one sitting under 40 minutes.
19. See every ending.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, studio and series names | Our own name |
| All characters and bosses, their names and looks | Section 5 replacements; our own names in the names list |
| The named attack phases, their names and art, the exact patterns of each | Pattern kinds P1-P24; each phase is composed new |
| The seven stage themes and their order | Our own theme set of 7 with new names |
| The music | Our own tracks |
| The story and dialogue | Our own short texts |
| The endings and the character stories | Our own |
| The shot-type designs and the two playable characters | Our own two figures and four shots |

Not allowed: no character, boss, spell-card name or pattern from this game or the series; no music, no portrait, no mansion layout; the word "Touhou" and "Scarlet" must not appear.

## 8. Match against what we already have

Base it would run on: neither base. The block sandbox has first-person movement and bolts; the walking sim has a camera offset and a mover but no shooting. A new "shmup" base is needed: a fixed top-down playfield, a free-flying body, bullets as data, and a bullet-pattern engine. Everything below counts the pieces that exist.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed playfield view | `cam.offset` above (walking sim) | 20 | No record uses it; add a fixed rectangle and a scroll |
| M2 Eight-direction flight | `mover` walking | 20 | Remove gravity, clamp to the rectangle |
| M3 Focus mode | none | 5 | Speed toggle and hitbox sprite |
| M4 Tiny hitbox | bolts hit 0.8 x 1.8 m box | 15 | Circle test of small radius |
| M5 Auto-fire and power levels | bow, needs draw | 10 | Held fire, level table |
| M6 Four shot types | none | 5 | Data per type |
| M7 Power items | pickups exist | 20 | Power counter |
| M8 Bomb | burst arrow area 3 m, 6 damage | 20 | Clear bullets, invulnerable window |
| M9 Deathbomb window | none | 0 | 6-frame timer |
| M10 Lives and game over | 20 health, KNOCKED OUT, wake | 15 | Count lives |
| M11 Graze | none | 0 | Ring test, counter |
| M12 Score and extends | stats counters | 10 | Score value, thresholds |
| M13 Point items by height | pickups | 5 | Value by y |
| M14 Auto-collect line | drops fly to the player | 25 | Pull-all on a line |
| M15 Named boss phases | boss code `slam`, `volley` | 15 | Phase list with timer |
| M16 Boss bar and phase timer | boss bar | 35 | Add timer and phase count |
| M17 Continue and Extra unlock | CONTINUE, achievements | 25 | Per-run flag |
| M18 Scripted wave stage | none, spawning random | 5 | Timeline of waves |
| M19 Difficulty select | no pre-play options | 5 | Menu item |
| M20 Respawn invulnerability | hurt flash, wake | 40 | Flicker timer |
| M21 Side panel HUD | 2D drawing, bars | 30 | New panel layout |
| M22 Dynamic rank | none | 0 | Hidden counter |
| M23 Dialogue before boss | no dialogue boxes | 5 | Text box with portrait |
| M24 Score and phase log | achievements saved | 25 | Per-phase record |
| M25 Music per stage | 2 music loops | 25 | More tracks |
| M26 Hundreds of bullets on screen | bolts each a box, caps small | 10 | Batched bullet pool |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Line flyers | `bat` static, flyers exist | 15 | Scripted paths |
| E2 Stop-and-ring flyers | `fire_sprite` flyer | 15 | Ring emitter |
| E3 Divers | `wasp_swarm` | 30 | Straight dive |
| E4 Spread hover enemies | `floating_eye` ranged | 25 | Fan emitter |
| E5 Item carriers | `jellyfish` | 20 | Drop table |
| E6 Mirrored pairs | `hover_mine` | 10 | Mirror spawn |
| E7 Fixed turrets | `turret`, ranged bolts | 55 | Aimed burst data |
| E8 Orbit-and-fire | `ghost` | 15 | Orbit path |
| E9 Familiars | `tiny_ufo` | 15 | Orbit boss |
| E10 Sub-boss | `gargoyle` | 20 | Phase code |
| B1 First boss | `carnivorous_plant` | 15 | Phases, patterns |
| B2 Second boss | `ice_elemental` | 15 | Speed-change bullets |
| B3 Third boss | `orc_brute` | 10 | Fast lines |
| B4 Fourth boss | `stone_golem` | 10 | Overlapping streams |
| B5 Fifth boss | `robot_guard` | 10 | Time-stop |
| B6 Final boss | `wraith` | 10 | Big pattern set |
| B7 Extra boss | `spider_queen` | 10 | Clones |
| P1 Aimed single | creature bolt | 55 | Bolt exists, aimed a little high |
| P2 Aimed burst | `ranged` reload | 40 | Burst of N |
| P3 Fan | `volley` fan of bolts | 60 | Boss code only |
| P4 Ring | `volley`, `area` | 30 | Circular emitter |
| P5-P6 Spirals | none | 10 | Turning emitter |
| P7 Scatter | none | 15 | Random angle |
| P8 Rain | none | 10 | Top edge emitter |
| P9 Curtain with gap | none | 5 | Lane generator |
| P10-P11 Lasers | none | 5 | Beam box |
| P12 Speed change | bolt gravity only | 10 | Speed phases |
| P13 Split | none | 5 | Spawn on timer |
| P14 Homing | none | 5 | Curve toward target |
| P15 Bounce | bolts stop in blocks | 10 | Reflect |
| P16-P17 Cross, freeze | none | 5 | Timed start |
| P18 Orbiting | none | 5 | Boss-centred |
| P19 Thin fast lines | none | 20 | Bolt data |
| P20 Time-stop | none | 0 | Global pause |
| P21 Clones | none | 0 | Copy actors |
| P22-P24 Gap, side, mixed | none | 5 | Compose |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Six stages plus Extra | level chain `next` | 35 | Scripted stage records |
| F2 Linear scroll | none | 10 | Scroll rate |
| F3 Sub-boss and boss structure | boss code | 15 | Wave timeline |
| F4 Four difficulties | none | 5 | Data scales |
| F5 Ending branch by difficulty | none | 0 | Text per run |
| F6 Stage backgrounds in layers | ground sheet | 20 | Layered quads |
| F7 PS1-style look, 276 x 191 picture | PS1 renderer | 50 | Low-res suits; art style unlike the original |
| F8 Bullet art and glow | unshaded glow parts | 40 | Glow bolt exists |
| F9 Main menu | main menu | 85 | Add difficulty, character |
| F10 Achievements | achievements list | 80 | Data and new counters |
| F11 Auto-player | none for shooting | 5 | Dodge bot |
| F12 Sound and music | 54 sounds, shoot, explosion | 55 | Needs fast tracks |
| F13 Score screen | none | 10 | New screen |

Counts: mechanics 26, AI things 10 + 7 + 19 pattern rows (some cover two or three kinds) = 36, features 13; total 75.
At 80 or more: 2 of 75 (2.7%): F9 (85), F10 (80).

## 9. To build (everything under 80)

Code:
1. **Shmup base**: fixed playfield view, free-flight body, tiny circle hitbox, auto-fire, lives, bombs, respawn. Lifts M1-M10, M20, M26.
2. **Bullet engine**: a pooled bullet type with speed phases, aim, homing, bounce, split and time-stop; emitters (ring, fan, spiral, rain, curtain, laser). Lifts P1-P24, E1-E10, M26.
3. **Stage timeline and boss phases**: waves, sub-boss, boss phases with a timer and bonus rules. Lifts M15-M18, B1-B7, F1-F4.
4. **Scoring layer**: graze, score, extends, point value by height, auto-collect line, dynamic rank. Lifts M11-M14, M22.
5. **Menus and HUD**: side panel, difficulty and character select, score and phase log, dialogue box. Lifts M19, M21, M23, M24, F13.
6. **Dodge bot** for the auto-player. Lifts F11.

Model / art:
- Flat sprite quads for bullets (8 shapes), enemies and bosses at 2D sizes; the creatures in section 5 are 3D and would be shown as flat billboards.
- picture wanted: a playfield rectangle with a side panel at 276 x 191.
- picture wanted: one bullet sprite sheet with eight shapes and three colours.
- Two player figures and four shots; boss portraits for the dialogue.

## 10. Not verified

Looked up (site names only): Wikipedia (this game: 2002, 4 difficulties, 6 stages plus Extra, lives and bombs 3 default, power 128, graze 500, hitbox not shown, 2 characters x 2 shots, Easy ends after stage 5; series page: bomb, focus, graze); search summaries of the Touhou wiki, a strategy page and TV Tropes (6-frame deathbomb window, 64 named phases, sub-bosses in stages 1, 3, 5, the final stage's returning sub-boss, boss roster of seven, item rules, bonus loss rule). Touhou wiki, Fandom and Giant Bomb refused; the maribelhearn wiki gave only a boss list.

Still from memory: playfield and window size, focus speed numbers, hitbox radius, extend score values, point item maximum, number of continues, power steps, shot type details, enemy hit points, the run length, boss phase counts, bullet speeds and the number of bullets on screen, dynamic rank, stage pacing details, music counts.

Our project: all from WHAT_WE_HAVE; no code opened. Owner decisions flagged: none (the original's behaviour is patterns of bullets, which are generic kinds).
