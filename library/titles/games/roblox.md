# Breakdown: Roblox (2006 to now, the platform: shared avatar, building and play rules, plus the five commonest kinds of experience; other players are AI)

Facts: Wikipedia ("Roblox"), Roblox's own creator docs (characters, genres list), web-search summaries of the docs and DevForum (Humanoid defaults). Anything not found is marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Roblox is not one game but a shop of many small games ("experiences") that all share one avatar, one currency, one physics world of parts, one friends list and one scripting language. You pick an experience, appear in it as your own customised blocky avatar among other players, and play whatever its maker built. What cannot be removed: the shared avatar that walks, jumps and has health in every experience, the world made of simple solid parts and terrain, the many different small games sitting on top, and other people in the same space. For our project the platform is a rule set; each of the five experience kinds in section 4 is a layout style that can be loaded on that rule set, and the other players are AI.

## 2. Mechanics

**Camera and view**
- **Third-person orbit camera**: the default is a camera behind and above the avatar that the player turns with the mouse (hold right button) and zooms with the wheel, all the way into first person (memory for the zoom limits).
- **First-person option**: zoom fully in or the experience locks it (memory).
- **HUD**: top bar for menu, chat, player list; the experience adds its own panels (Wikipedia: chat in game; memory for layout).

**Movement (the shared avatar)**
- **Walk speed**: 16 studs per second by default (docs summary).
- **Jump**: default jump height 7.2 studs (docs summary); older setting jump power 50 (docs summary).
- **Studs to metres**: one stud is about 0.28 m (memory); so the default walk is about 4.5 m/s and the jump about 2 m (derived).
- **Swim, climb, sit**: the avatar swims in water, climbs ladders and truss, sits on seats (memory); the Humanoid handles walking, jumping and swimming states (docs).
- **Auto-jump** on mobile for small steps (memory).

**Combat (only where an experience adds it)**
- **Health**: default maximum 100 and slow regeneration while alive (docs summary for 100; regeneration rate memory: about 1% a second).
- **Death**: health at 0 breaks the avatar into parts and respawns it after a few seconds at a spawn point (memory).
- **Tools**: a held tool (sword, gun, building tool) is used with a click; kinds are per experience.
- **Damage**: set by each experience; no platform rule.

**Resources and shops**
- **Robux**: the shared paid currency; developers can cash out at 30,000 Robux and above (Wikipedia). Not carried into our game.
- **In-experience currency**: each experience has its own coins, gems or cash (memory).
- **Avatar items**: hats, hair, faces, clothes, bodies, mostly made by other users (Wikipedia: user-made accessories since 2019).

**World rules**
- **World of parts**: blocks, wedges, spheres, cylinders and models, each with size, colour and material; anchored (fixed) or free (falls, pushes) (memory).
- **Terrain**: smooth voxel terrain with materials, water, from the May 2015 physics update (Wikipedia).
- **Physics**: the 2015 update moved from blocky behaviour to smoother motion (Wikipedia); free parts fall, slide, collide and can be welded and hinged (memory).
- **Lighting**: day and night cycle, fog and sky set per experience (memory).
- **Servers**: each experience instance is a private server holding a limited number of players (memory: often 6-50, up to a few hundred in some). Players join a friend's server or any open one.
- **Scripting**: experiences are programmed in Luau, a modified Lua 5.1 (Wikipedia); server scripts and client scripts; saved data per player.
- **Studio**: the free editor where everyone builds (Wikipedia).

**Social and safety**
- **Chat**: in-game text chat, direct messages and groups; talk is limited by age band (a 12-year-old can talk only to ages 9-15; Wikipedia); voice only for 13 and up with age check.
- **Ratings**: experiences are rated 9+, 13+ and 17+ (Wikipedia).
- **Friends and following**: join a friend's server from a list (memory).

**Saving and UI**
- **Per-player data**: coins, inventory, levels are kept by the experience (memory).
- **Menu**: Esc opens a menu with resume, settings, leave game, reset character (memory).

## 3. Themes and features

- Tone: bright, cartoony, social, trend-driven; every experience has its own mood from cosy town life to horror.
- Official genre list: Action, Adventure, Education, Entertainment, Obby & Platformer, Party & Casual, Puzzle, RPG, Roleplay & Avatar Sim, Shooter, Shopping, Simulation, Social, Sports & Racing, Strategy, Survival, Utility (docs; 17 top-level groups).
- Features: avatar dress-up, emotes, friends, hangout hubs, limited-time events (memory).
- We use the five layout styles of section 4; the rest of the list is out.

## 4. Level layout and count

Each of the five styles is one reusable layout recipe, never a copy of any real experience.

**Style 1: Obstacle course (the "obby" kind).**
- A start platform, then 30-50 stages in a line or climbing tower (memory), each stage a short jumping challenge: gaps, moving platforms, spinning bars, lava floors, disappearing tiles, ladders.
- A checkpoint pad every 5-10 stages; falling off sends you to the last pad.
- Stage difficulty rises; a finish platform at the end. Run: 10-30 minutes.

**Style 2: Base builder (the "tycoon" kind).**
- A plot of ground per player (4-8 plots around a central square, memory).
- A button on the floor next to each purchasable thing; stepping on it spends coins and builds the next piece in a fixed order (machine, conveyor, more rooms).
- A dropper makes items that run along a belt into a collector that gives coins. Run: open ended; 30-60 minutes to finish the tree (memory).

**Style 3: Click-and-grow (the "simulator" kind).**
- A hub with a spawn, a shop, a sell point and several zones outwards, each unlocked by a higher currency cost (memory: 5-10 zones).
- Action: click or walk to gather a resource, carry it to the sell point, spend coins on bigger capacity, pets that help, and a gate to the next zone.
- Run: open ended.

**Style 4: Town roleplay (the "life" kind).**
- One shared town of 15-40 buildings: houses you can enter and furnish, a shop, a school, a cafe, a hospital; roads and paths between them (memory).
- Mostly free play: sit, emote, use tools like food or a phone, claim a house; light jobs earn coins to buy furniture. No win. Run: open ended.

**Style 5: Round-based match (the "survival and shooter" kind).**
- A lobby with a countdown, then a vote or random map from a small set; 2-5 minutes per round, 8-16 players (memory); one or two roles (hunter and runner, or two teams).
- A map is a compact arena with cover, 2-3 routes and respawn pads; at the end a score screen and a return to the lobby. Lose = health 0; win = last one standing, most points, or the objective.

Common to all: a spawn pad, safe from harm; a shop or a menu; a number of players around you; no fixed number of levels, the platform has millions of experiences (Wikipedia: over 20 million per year).

## 5. Everything with AI

All other players are AI. The avatar body is a shared standard (R15: 15 mesh body parts, docs; the older R6 uses 6, memory). Our replacement is a person from the people kit (not the streamer presets), with the original's blocky look not copied: a PS1-style person with hair, hat and clothes mods applied at run time.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Another player, general | Walks at 16 studs/s, jumps 7.2 studs, 100 health, picks a goal, sits and emotes at times, says short chat lines, may leave or join over time; never cheats (no flying, no speed hacks). | **Kit person** [`h_adventurer`, `h_civilian`, `s_pupil`, `s_worker`]: clothes and hats at random per bot. |
| A2 | Obby runner (style 1) | Heads to the next stage; jumps gaps when it is within a jump; dies at 0 health from lava or falls and respawns at the last checkpoint; slower at hard stages; sometimes waits for others. | Kit person; plus bot fails 1 in 5 hard jumps. |
| A3 | Tycoon owner (style 2) | Walks to the next button it can afford, steps on it, collects coins from the collector, never enters another's plot. | Kit person with a shop apron mod [`s_chef` hat or `s_worker` hard hat]. |
| A4 | Simulator grinder (style 3) | Loop: walk to a resource, gather until the bag is full, walk to sell, buy the next upgrade it can afford, move to the next zone when cheap enough; follows pets. | Kit person [`s_farmer`] with a pet follower [`snow_slider`]. |
| A5 | Town roleplayer (style 4) | Wanders between buildings, sits on benches, goes in and out of houses, picks a job for a while, greets near players with an emote. | Kit person [`s_gent`, `s_granny`, `s_maid`]. |
| A6 | Round player, runner (style 5) | In a lobby it waits; in a round picks a hiding place or an escape route, avoids the hunter's line of sight, moves at 16 studs/s; killed at 0 health, spectates. | Kit person [`h_survivor`]. |
| A7 | Round player, hunter / shooter (style 5) | Chases the nearest visible target, shoots when in range with a delay of 0.5-1 s and a miss chance of 30% (our tuning); respawns on a pad; picks cover when hurt. | Kit person [`h_soldier`]. |
| A8 | Shop NPC or quest giver (any style) | Stands at a spot, turns toward the nearest player within 10 m, offers a list; no walking. | Kit person [`h_farmer`, `h_builder`]. |
| A9 | Pet that follows (simulator) | Follows the owner at a short distance, copies jumps, helps gather (a bonus to gather speed); teleports if beyond 30 m. | Our pet creatures [`rat`, `snow_slider`, `bird`]. |
| A10 | Hazard (obby and match maps) | Lava floor, spinning bar, moving platform, disappearing tile: timed non-AI motions on a loop; lava deals 100 health at once or over time. | Props: `spike_trap`, `spike_ball_swing`, `platform_floating`, `melt` texture. |
| A11 | Round-match referee | Runs the lobby timer, picks the map, roles, keeps score, ends the round, resets. | non-model rule. |

Chat bots: each AI player may say one line from a fixed list of short phrases every 20-60 s (memory); no real chat is read.

## 6. Goals and achievements

- Goals: as each experience says: finish the course, build every part of the base, reach the last zone, enjoy the town, win rounds. No platform win or lose.
- Achievements: reach spawn in each style; finish the first obby stage; reach the first checkpoint; clear all obby stages; finish the obby without falling twice; buy the first tycoon piece; finish the tycoon tree; collect 100 resources in the simulator; unlock the second zone; hatch the first pet; reach the last zone; sit on three benches; enter ten buildings; buy a piece of furniture; win a round; win as hunter; win as runner; survive five rounds; meet ten other players; change your look three times; play in each of the five styles.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Roblox" and its logo, "Robux", "Studio", "experiences" in their trademark use | Our title from the prompt; currency **coins**; the editor stays our level editor |
| The classic blocky avatar look (R6 and R15 bodies, the face, the default clothes) | PS1-style kit people (section 5) |
| The names, maps and layouts of any real experience (every obby, tycoon, pet simulator, roleplay town, shooter) | Our five style recipes in section 4, built new |
| The default sounds (the oof death sound, the footsteps, the menu clicks) | Our own `sounds.json` clips |
| The chat bubble and the avatar editor look | Our 2D layer text |
| Characters and mascots from experiences | None; ours are generic people |
| The platform's age rating wording and filter | Not copied |

Not-allowed list: the name and logo; Robux; the avatar look and face; the death sound; any real experience's name, map, level, item list or story; official characters; licensed music.

## 8. Match against what we already have

Base it would run on: Walking sim (third person, fixed level or world) for styles 1-4, and the block sandbox only for creature combat in style 5. The walking sim's camera follows from a fixed offset and is not an orbit; combat only exists in first person.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person orbit camera | fixed follow camera at `cam.offset`, WASD world-relative | 30 | Mouse orbit and camera-relative moving are new |
| M2 First-person zoom-in | first person camera exists | 50 | Switch mid-play |
| M3 Walk 16 studs/s | walking speed 4 m/s default; tuning record `mover` | 80 | Set speed 4.5 m/s (derived), data change |
| M4 Jump 7.2 studs | jump 1 m default; `mover` | 80 | Set jump to about 2 m, data change; walls still need the 9 cm step rule |
| M5 Swim, climb, sit | ladders yes; swimming only in the sandbox; sit none | 30 | Sit and swim for the walking sim are new |
| M6 Health 100 and regeneration | player health 20 hearts; sandbox only | 30 | Change scale; not in the walking sim |
| M7 Death and respawn | sandbox death bundle, wake at bed | 35 | Instant respawn at pad is new; walking sim has no death |
| M8 Tools held and used | sandbox hand and items | 35 | Only in the sandbox |
| M9 Parts-based world, anchored or free | solid boxes in a fixed level; no free bodies | 30 | Anchored only; free parts need physics |
| M10 Smooth terrain | endless smooth world | 70 | Height sheet exists, no overhangs |
| M11 Physics (free parts, hinges) | none | 0 | Large new build |
| M12 Day and night, sky | sandbox clock; sky colour in records | 40 | Walking sim has no clock |
| M13 Servers with other players | none (no network); AI placeholders needed | 0 | Replaced by A1-A9 |
| M14 Scripting | records and tune.json only | 15 | Experiences become data records |
| M15 Editor | level editor | 55 | Models and blocks; no scripts |
| M16 Chat | none | 0 | Fixed short lines drawn as text |
| M17 Avatar dress-up | head, hair and hat swaps; kit presets | 65 | Mods exist; no screen to pick |
| M18 In-experience coins | stat counters | 25 | New counter and shop |
| M19 Per-player saving | sandbox save; `levels.json` | 40 | Fine for coins and zones |
| M20 Esc menu with leave and reset | pause menu | 75 | Add RESET CHARACTER |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 General AI player | kit people as actors; wander only | 30 | Models done; goal picking and joining are new |
| A2 Obby runner | walking-sim bot A* | 25 | The bot walks and jumps; no stage logic |
| A3 Tycoon owner | none | 5 | New |
| A4 Simulator grinder | none | 5 | New loop |
| A5 Town roleplayer | villager strolls and goes in at night | 45 | Closest; sitting and jobs are new |
| A6 Round runner | creature flee at 2.2x | 35 | Sandbox only; adapt |
| A7 Round hunter/shooter | hostile + ranged creature code | 40 | Sandbox only; adapt to people models |
| A8 Shop NPC | villager trade list | 50 | Trade screen exists in the sandbox |
| A9 Pet follower | tamed pet | 65 | Follow, fight and teleport exist in the sandbox |
| A10 Hazards | `spike_trap`, `platform_floating` props | 20 | Models only; no motion or damage in the walking sim |
| A11 Referee | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Style 1 obby layout | fixed level with gates; `goal`; `platform_floating`, `rope_bridge` | 50 | Needs moving hazards and checkpoints (`checkpoint_flag` model exists) |
| F2 Style 2 tycoon plots | none | 5 | Buttons, buildable pieces, belts |
| F3 Style 3 simulator zones | endless world with gates; pickups | 25 | Resource nodes, bag, sell, zones |
| F4 Style 4 town | village of huts | 40 | Larger, walk-in houses need level pieces `house_small`, `shop_front` |
| F5 Style 5 round arena | none | 5 | Lobby, vote, round timer |
| F6 Spawn pad and checkpoints | start point; `checkpoint_flag` model | 55 | Respawn on fall exists (back at last floor spot) |
| F7 Main menu | `game.cpp _menu` | 90 | Style select |
| F8 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F9 Achievements | `achievements.cpp` | 45 | New counters |
| F10 Auto-player | walking-sim bot | 20 | A* walking only |

Counts: mechanics 20 + AI 11 + features 10 = 41 rows. At 80 or more: 4 of 41 (10%) (M3, M4, F7, F8).

## 9. To build (everything under 80)

**Code**
1. Orbit camera with camera-relative movement and a first-person toggle (lifts M1, M2).
2. Player rules in the walking sim: health, death, respawn at pad, swim and sit (lifts M5, M6, M7).
3. Moving and harming hazards, checkpoints, stage layouts (lifts A10, F1, F6).
4. Simple free-body physics for parts (lifts M9, M11) and a data format for experience records (M14).
5. Style 2 and style 3 loops: buttons that build, droppers and belts; gather, carry, sell, upgrade, zones (lifts F2, F3, A3, A4, M18).
6. Style 5 loop: lobby, round timer, roles, vote and scoring (lifts F5, A6, A7, A11).
7. AI-player brains for each style plus a join and leave schedule and short chat lines (lifts A1-A9, M13, M16).
8. Dress-up screen and RESET (lifts M17, M20); a bot that plays each style (F10).

**Model / art**
- New small models: floor button, dropper, belt, spinning bar, lava tile (a texture exists: `melt`), seat, house furniture set.
- picture wanted: one town street with five kit people in different clothes at 276 x 191, to check that people stay readable at TV size.

## 10. Not verified

- Looked up: Wikipedia "Roblox" (users, Studio, Luau on Lua 5.1, Robux and the 30,000 cash-out, genres, physics update May 2015, chat rules and age bands, ratings 9+ 13+ 17+, accessories by users); Roblox creator docs "characters" (R15 with 15 mesh parts) and "experience genres" (the 17 groups and sub-genres); a web-search summary of the Humanoid class (walk speed 16, jump height 7.2, jump power 50, health 100).
- From memory (marked where used): R6 six parts; stud to metre 0.28; health regeneration; respawn delay; jump and swim details; server sizes; camera zoom limits; the layout counts of each style (stages, plots, zones, buildings, round length and players); the lines the AI says; menu items.
- Not looked up: the creator-docs pages for R6 and Humanoid defaults loaded no numbers directly; defaults come from the search summary.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the "oof" death sound and the blocky avatar are signature; changed. The five style recipes are our own reading of common styles, not a copy of any experience.
