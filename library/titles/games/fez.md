# Breakdown: Fez (2012, single player)

Facts from Wikipedia (release, four views, 64 cubes and the 32 needed, no enemies, puzzle kinds, platforms) and web-search summaries of a GamesRadar anti-cube guide, Kotaku and GamesRadar reviews (bits to cubes, doors, treasure maps, warp gate). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the 2012 game and its later ports (same content); nothing from a sequel. Many counts below are memory and marked.

## 1. Core idea

A calm 2D platformer set in a 3D world. You see the world as a flat picture from one side; a button turns the world a quarter turn, and platforms that were far apart in 3D line up in the new flat picture, so you can walk across. You gather small cube bits, eight to a cube, and cubes open doors toward the ending. There is no combat and no punishment: a fall puts you back. A second layer of hidden codes, symbols and maps asks the player to write notes. It stops being this game without: the quarter-turn rotation with flat-picture alignment, the cube-bit collection, and the quiet, no-death tone.

## 2. Mechanics

**Camera and view**
- **Four fixed views**: the world shows one of four flat sides; rotate left or right by a quarter turn (Wikipedia).
- **Smooth turn animation**: about a half second while the world spins; the player stands still (memory).
- **Zoom or look up/down**: a button looks up and down a tall tower (memory).
- **Map**: an in-game map of the rooms is available (Wikipedia).

**Movement**
- **Walk and jump**: one jump, a short float at the top and a gentle long fall (memory).
- **Climb**: vines and ladders (memory).
- **Pick up and throw**: carry a crate or bomb and throw it (memory).
- **Fall**: from a very high place you land softly, no damage; a fall into the void or a hazard resets you to the last safe spot (Wikipedia: only a quick respawn).

**Combat**
- None: no enemies, bosses or fighting (Wikipedia). Hazards are black-hole-like voids and spikes (memory).

**Resources and collecting**
- **Cube bits**: eight bits make one cube (search summary).
- **Cubes**: 64 collectibles in all, 32 gold and 32 blue anti-cubes; 32 are needed to reach the ending (Wikipedia).
- **Anti-cubes**: found by puzzle solving, not platforming (GamesRadar summary).
- **Keys and doors**: collecting cubes and keys opens doors to more rooms; doors need a set count of cubes (search summary; exact counts memory).
- **Treasure maps**: found in chests as picture codes that lead to hidden places (summary).
- **Artifacts**: rare items that count for the secret ending (summary; count memory).

**World rules**
- **Gravity and platforms**: a platform is walkable if its flat position overlaps in the current view; depth is ignored while you stand on it (memory).
- **Moving and rotating parts**: some platforms spin on a switch (memory).
- **Day and night**: the sky cycles slowly (memory).
- **Hidden warp gates**: a warp gate is where an anti-cube appears after a code is entered (summary); gates also link worlds (memory).

**Survival and time**
- No hunger, no timer, no lives (Wikipedia: no punishment).

**Saving and UI**
- **Save**: autosave on entering a room (memory).
- **HUD**: cube and key counts shown briefly; none otherwise (memory).
- **Puzzle kinds**: a cipher alphabet, glyphs, tetromino sequences, QR-like codes and obelisks (Wikipedia).

## 3. Themes and features

- **Tone**: soft, dreamy, pixel-art sunlit towers, forests, sewers and night skies; a gentle score.
- **Mystery layer**: a hidden language to decode; a second ending for the very thorough.
- **Hub**: a central small village of houses where doors lead out (memory).
- **Our version**: a small floating town of stone towers, with a made-up glyph alphabet.

## 4. Level layout and count

- **Layout style**: a connected map of about 50 or more small rooms, each a 3D block arrangement viewed flat; linked by doors and warp gates; vertical towers and a lighthouse-like peak (count memory).
- **Gating**: doors need cube counts; some routes only open from a rotated view; late gates need puzzle codes.
- **Pacing**: the first cubes within minutes; the ending after about 5-8 hours; a full completion much longer (memory).
- **Count**: 64 cubes; 32 needed; eight bits per cube.
- **Our build**: 12 rooms and a hub, each room 8 x 8 x 8 blocks, four views.

## 5. Everything with AI

No enemies. Characters are friendly and static; hazards are not creatures.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Villagers (friendly) | Stand or stroll in the hub; say a line or two when you press talk; no combat (memory). | `h_farmer`, `s_granny`, `h_critter` strolling in the hub. |
| A2 | Guide companion | Floats near the player and speaks at set places; can't be hurt (memory). | `fire_sprite` hovering at the shoulder. |
| A3 | Ambient animals (birds, fish) | Wander or fly on loops; harmless (memory). | `bird`, `fish`. |
| A4 | Void hazard | A black spot that resets you on touch; fixed place. | Spike plate (`spike_trap`) or a dark pit; resets you. |

## 6. Goals and achievements

Win: collect enough cubes and open the final door; second ending needs all 64 and the codes. Lose: nothing; falls reset.

Achievement kinds:
1. Collect the first cube.
2. Collect 8, 16, 32 cubes.
3. Collect all 64 cubes.
4. Find a hidden room.
5. Turn the world 100 times.
6. Open a locked door.
7. Find a treasure map.
8. Solve a code puzzle.
9. Use a warp gate.
10. Finish without falling.
11. Climb the tallest tower.
12. Find every artifact.
13. Talk to every villager.
14. Reach the ending.
15. Reach the secret ending.
16. Find a bit hidden behind a view.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name, hat, protagonist, companion, story and ending | New hero and tale, our own names. |
| The glyph alphabet, the QR-like codes and obelisks puzzle chain | Our own symbols and code puzzles; none copied. |
| Specific rooms, towers, and the order of the map | Rooms built from rules (section 4). |
| Pixel art, sprite style, soundtrack | Our PS1 3D look, our own music. |
| Cube and anti-cube items | Our "shard" and "hollow shard", eight crumbs to a shard. |

Not allowed for a building agent: any room or puzzle copied, the original alphabet, the soundtrack, specific code solutions.

## 8. Match against what we already have

Base: walking sim (third person, jump, pickups, goal). No fixed 2D flat-view rules, no rotation of the world, no keyed doors.

**Mechanics**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| M1 | Four-view rotation | Top-down/side cam offsets | 15 | Camera can be put at four sides; must turn on a button and align. |
| M2 | Flat-view platform alignment | Side-scroller `mover.lock` | 15 | Needs depth-ignoring walk check. |
| M3 | Walk and jump | Walking sim body | 70 | Needs float and soft fall. |
| M4 | Climb vines and ladders | Ladder blocks (sandbox) | 30 | Not in walking sim. |
| M5 | Pick up and throw | Pickups, no throw | 20 | Throw missing. |
| M6 | Respawn after fall | Fall out of world | 75 | Add hazard reset. |
| M7 | Cube bits into cubes | Pickups, counters | 60 | Needs an 8 to 1 rule. |
| M8 | Doors with count or key | None in walking sim | 20 | Doors/levers exist as props (`lever`). |
| M9 | Treasure maps and codes | None | 0 | New puzzle UI. |
| M10 | Warp gates | `next` level chain | 40 | Link rooms. |
| M11 | Map screen | None | 0 | New UI. |
| M12 | Save | Level reached | 35 | Add pickups saved. |
| M13 | No-punish tone | Walking sim has no health | 90 | Already true. |

**AI things**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| A1 | Villagers | Wander 1.5 m round spot | 55 | Needs talk lines. |
| A2 | Guide companion | Pet follow (sandbox) | 35 | Move to walking sim. |
| A3 | Ambient animals | Wander | 80 | Data. |
| A4 | Void hazard | `harms` blocks (sandbox) | 30 | Needs a walking-sim hazard. |

**Features and layout**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| F1 | Room chain | `next` chain | 55 | Needs many links and no linear order. |
| F2 | Hub | Fixed level | 55 | Props exist. |
| F3 | Tower rooms built of blocks | Level pieces (`pillar`, `stairs_block`, `platform_floating`) | 70 | Compose. |
| F4 | Glyph alphabet | Text drawing | 35 | Need glyph font. |
| F5 | Ambient music | `music_walk` | 60 | Add calm loop. |
| F6 | Secret ending | Achievements | 50 | Data. |

Counts: mechanics 13, AI 4, features 6 = 23. At 80 or more: 2 of 23 (9%) (M13, A3).

## 9. To build (everything under 80)

Code
1. **View rotation and flat-view walking** (M1, M2, M3, F3): four cameras, snap and turn, platform check using flat overlap. Biggest item.
2. **Cube bits and count-gated doors** (M7, M8, F1, F2).
3. **Room link and warp gates, with a map** (M10, M11, F1).
4. **Hazard reset and soft fall** (M6, A4).
5. **Code puzzle UI and glyph font** (M9, F4).
6. **Climb and throw** (M4, M5).

Model / art
- A tower kit with 4-view readability; glyph set; cubes and shards; a calm music loop.
- picture wanted: the same 8x8x8 room from the four sides, to check alignment readability.

## 10. Not verified

- Looked up: Wikipedia Fez (four views, 64 cubes, 32 needed, no enemies, puzzle kinds, release and platforms); web-search summaries of a GamesRadar anti-cube guide and reviews (eight bits to a cube, doors, treasure maps, warp gate). Giant Bomb not read.
- Still from memory: room count, hub details, float jump and fall behaviour, throwing, climbing, artifacts count, door counts, save model, run length, villagers.
- Our side from `WHAT_WE_HAVE.md` only.
