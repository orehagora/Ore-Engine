# Breakdown: Jak and Daxter: The Precursor Legacy (2001, single player, PlayStation 2 original)

Facts looked up on Wikipedia (release, moves, eco, health, collectibles, bosses, plot outline) and a web-search summary of
a power-cell guide (cell and scout-fly rules). Our side from `library/titles/WHAT_WE_HAVE.md`. "(memory)" = not confirmed.

## 1. Core idea

A third-person 3D platformer set in one connected open world with no loading breaks between areas. You roam through
areas, collect "power cells" by finishing small tasks (a chase, a platform climb, a boss, a trade, a scout-fly set), and
spend those cells to open the next stretch of the world. Orbs scattered everywhere are a currency for more cells.
Take away the hub-less connected world, the cell-gated progress or the jump-and-punch moves and it stops being this game.

## 2. Mechanics

**Camera and view**
- **M1 Third-person follow camera**: player-controlled orbit; snaps behind the player; wall push-in; a free-look button (memory).
- **M2 Fixed camera sections**: some tunnels and chases pin the camera (memory).

**Movement**
- **M3 Run**: analogue walk to run, camera-relative.
- **M4 Jump and double jump**: a second press mid-air extends it.
- **M5 Rolling jump**: roll then jump to cross a longer gap.
- **M6 Crouch**: crouch then jump = a high jump (memory).
- **M7 Ledge grab**: hang on an edge, pull up.
- **M8 Swimming and surfaces**: swim on top of water, dive down (memory), edge slide on steep slopes (memory).
- **M9 Fall to respawn**: after 3 hits or a fatal hazard, restart at the start of the area's last section.

**Combat**
- **M10 Spin attack**: a close sweep hit in a circle.
- **M11 Dash punch**: lunge-punch toward a target.
- **M12 Dive attack**: from the air onto an enemy or button.
- **M13 Uppercut**: a rising punch from a dash (memory).
- **M14 Health**: 3 hit points, unlimited lives; green eco refills.

**Resources**
- **M15 Eco, green**: restores health; one pickup tops up part.
- **M16 Eco, blue**: speed boost, activates platforms and drawn-in items, in a timed burst (timer length memory).
- **M17 Eco, red**: raises attack strength and reach, timed.
- **M18 Eco, yellow**: shoot fireballs that kill enemies or break barriers, timed.
- **M19 Dark eco**: a hazard that hurts on touch; also stored as the world's danger.

**Collectibles and economy**
- **M20 Power cells**: 101 in the game; a door near the end needs 100; gained from tasks, bosses and other rewards.
- **M21 Precursor orbs**: currency, about 2000 spread through the world (memory); traded with villagers and statues for cells at fixed prices.
- **M22 Scout flies**: 7 per area; catching all 7 of an area gives one cell (so 16 cells from this, 112 flies, memory).
- **M23 Trading**: talk to a villager, pay a stack of orbs, get a cell.

**Vehicles and transport**
- **M24 Hover vehicle**: land-and-water hovercraft used on fast stretches and cell tasks; needs a cell to get long passes (memory).
- **M25 Flying bird mount**: rides a large flightless bird for jumps across gaps (a small ride-on).
- **M26 Warp tubes and teleport platforms**: a travel net between far areas (memory).

**World rules**
- **M27 Moving platforms and levers**: platforms move when blue eco is near; buttons open doors.
- **M28 Breakable crates and barrels**: contain orbs and eco.
- **M29 Checkpoints**: respawn at the last section start; not by saving anywhere.

**Saving and UI**
- **M30 Save at fixed spots**; counters for cells and orbs; a pause map (memory).

## 3. Themes and features

- Bright, cartoon fantasy: village, jungle, swamp, snow mountain, volcano, sunken ruins, cave of crystal, a glowing citadel.
- Fixed tone: fun, playful, a talking sidekick on the shoulder who comments; the hero never speaks (memory).
- Hub-less open world: areas are linked by doors, tunnels and a travel net.
- Tasks as mini-games: a chase, a race, a climb, a rescue, a fish catch, a balance puzzle (kinds only).
- Three bosses in all (the source names a giant boss and the final pair; the third is from memory).

## 4. Level layout and count

- **F1 Areas**: about 16 areas (memory), each 100-500 m across, connected in one world, most reachable once a cell gate opens.
- **F2 Gate rules**: cell thresholds open stretches (counts like 20, 36, 72, 90, 100; memory). Door at the end needs 100.
- **F3 Per-area content**: about 7 cells (from tasks and flies), 7 flies, 50-150 orbs (memory).
- **F4 Pacing**: tutorial village, open choice of several areas at once, harder mid-world areas, a vehicle section, a final run.
- **F5 Boss areas**: boss gates at three cell counts; each boss a separate arena.
- **F6 Finale**: after cell 100: a long climb and a two-part fight.
- **F7 Run length**: 10-15 hours for all cells (memory); main line shorter (about 76 cells at the end of the story, per the guide summary).

## 5. Everything with AI

Health: light = 1 hit, medium = 2-3, heavy = 4-6. All are "primate-like Lurkers" or critters in the original. (Counts of
every enemy are not recorded; patterns are grouped.)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small walking lurkers (basic) | Notice by sight within 10 m; run at you, one swing, 1 hit health; spin or punch kills; turn on seeing you hit. | **Pebble sprite** [`goblin`]: small green-skinned pebble goblin, round belly, no club |
| E2 | Spear or club lurkers | Hold a short weapon; two-step attack; 2 hits; slower. | **Gnarl guard** [`orc_brute` scaled down] |
| E3 | Jumping and leaping lurkers | Leap in an arc at you, land, leap again; vulnerable after landing. | **Hopfroth** [`slime`] |
| E4 | Flying lurkers | Fly in circles, dive on you; 1 hit; some drop eco. | **Lantern moth** [`bat`] |
| E5 | Shooting lurkers (ranged) | Stand at range; throw a slow projectile every 2-3 s; 1-2 hits. | **Seed spitter** [`carnivorous_plant`] |
| E6 | Rolling and charging enemies | Roll straight at you from range; hurt on contact; shell only open when rolling ends. | **Rolling bumper** [`snow_slider`] |
| E7 | Swarming small critters (snakes, crabs, spiders, bugs) | Wander, bite on contact; 1 hit; in groups of 3-6. | **Reed bug** [`scorpion`] / **tide skitter** [`crab`] |
| E8 | Hazard plants and grabbing plants | Fixed; lunge in a short reach; avoid or time past; yellow eco kills. | **Gape bulb** [`alien_plant`] |
| E9 | Water lurkers and big fish | Surface-lurk; jump at a swimmer; avoid by staying out. | **Pond lunge** [`sewer_gator`] |
| E10 | Lava and fire enemies | Fire-proof; spit fire in an arc; need blue or yellow eco. | **Cinder hopper** [`fire_sprite`] |
| E11 | Armoured guards | Shield or armour that blocks front hits; 4-5 hits; slow. | **Shellback** [`giant_beetle`] |
| E12 | Sentries, turrets, hover robots | Fixed or hovering; fire aimed bolts; destroyed by hits. | **Bolt post** [`turret`] / **hover drone** [`security_drone`] |
| E13 | Boss 1 (giant lurker on a lava site) | Large body, arena, throws rocks on arcs, slams ground; weak point exposed after each throw; 3 phases (memory). | **Hollow idol** [`stone_golem`, huge] |
| E14 | Boss 2 (cave or mountain boss) | Multi-pattern; moves between pillars (memory). | New: **Spindle mother** [`spider_queen`] |
| E15 | Final bosses (two sages, in a cockpit then two forms) | Two-form fight; first in a mech, then in the open; 3 hits each phase (memory). | New: **Dual crowns** [`mech_walker` and `wyrm`] |
| E16 | Friendly villagers / sages / mechanic (trade and task givers) | Stand, speak a line when near; give a task and a cell; some follow. | **Hut villagers** [`h_farmer`, `h_builder`, `h_healer`] |
| E17 | Hostile wildlife that is not aggressive (small herd animals) | Wander; flee. | **Goat** [`goat`], **woolly** [`woolly`] |
| E18 | Shoulder sidekick | Follows, comments, gives hints; never hurts. | New: **Pocket critter** [`bird` on shoulder; new rig] |

## 6. Goals and achievements

- Win: gather 100 cells, open the final door, defeat the two final bosses. Lose: no fail state (unlimited lives).
- Achievement kinds (our words): first cell; ten cells; 50 cells; all cells; first orb pile; 500 orbs; all orbs; first
  scout-fly set; all flies; trade with a villager; ride the hover vehicle; ride the bird mount; take no damage in an area;
  each eco colour used; boss one down; boss two down; finale reached; double jump over a chasm; dive on an enemy; collect
  everything in one area.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, Jak, Daxter, the sages, the villains, all character names | New names in record text; models from section 5 |
| Eco names and colours as a set (the exact four-eco palette) | Four glow kinds with own names (`heal glow`, `swift glow`, `might glow`, `flare glow`) in `items.json` |
| Precursors, lurkers, their art, the orange-furred sidekick | Our own beings and critters |
| Every named area and its layout | New areas written as style + count only (section 4) |
| Every specific cell task and puzzle chain | Task kinds only (chase, climb, race, fetch, rescue, balance) |
| Story and dialogue | New story and lines |
| Music and sound | New loops; the project sounds in `sounds.json` |
| The hovercraft and bird names | Our own: **hoverskiff**, **long-legs runner** |

Not-allowed list: no area, task or puzzle chain copied; no names; no art; no music; no story. Generic words (power, cell,
orb, eco-like glow) may stay in our own wording.

## 8. Match against what we already have

Base: the walking sim (third-person follow camera, smooth world, fixed levels, jump); but it has no combat, health,
inventory, enemies or HUD beyond one label. The combat AI lives only in the block sandbox (first person). So the score for
combat is at most 50 until the sandbox AI is moved onto smooth worlds.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | Walking sim follow camera (fixed offset, WASD world-relative) | 50 | Needs orbit and camera-relative move |
| M2 Fixed camera sections | `cam.offset` per record | 40 | Per-zone camera data |
| M3 Run | Walking sim `_move` (speed 4 m/s) | 80 | Add a run speed in `mover` |
| M4 Jump and double jump | jump 1 m; no double jump | 40 | Add one flag |
| M5 Rolling jump | none | 10 | Roll clip + longer jump |
| M6 Crouch/high jump | none | 5 | New |
| M7 Ledge grab | none | 5 | New |
| M8 Swim and slide | sandbox `_wet` (blocks only) | 20 | Smooth world has no water mechanics |
| M9 Fall to respawn | fall out of world; last floor spot | 50 | Add last-section checkpoint |
| M10 Spin attack | `sandbox attack` single swing | 25 | New arc hit |
| M11 Dash punch | none | 15 | New |
| M12 Dive attack | sandbox fall height | 10 | New |
| M13 Uppercut | none | 10 | New |
| M14 Health 3 hits | player health 20 points | 40 | Re-tune to 3, in sandbox only |
| M15 Green eco heal | food heals (sandbox) | 30 | New pickup effect |
| M16 Blue eco speed | none | 10 | Timed buff |
| M17 Red eco | none | 5 | Timed buff |
| M18 Yellow eco shots | creature bolts / bow | 20 | Player bolt exists as bow |
| M19 Dark eco hazard | `harms` block (lava) | 40 | Sandbox only; a zone hazard needed |
| M20 Power cells | pickups + gates counting (walking sim gates) | 40 | Gate counter exists; spend gate is new |
| M21 Orbs / currency | coin pickup | 40 | Counter and trade are new |
| M22 Scout flies | pickups, 6 achievements | 35 | 7-per-area rule is data + counter |
| M23 Trading | sandbox trade list | 35 | Sandbox only; no currency |
| M24 Hover vehicle | none | 0 | New vehicle |
| M25 Bird mount | `rideable` flag only | 5 | New |
| M26 Warp tubes | none | 0 | Teleport pads |
| M27 Moving platforms, levers | `lever` prop; levers open lids | 30 | Platform motion new |
| M28 Breakable crates | sandbox blocks | 15 | Smooth world has none |
| M29 Checkpoints | `checkpoint_flag` prop; "checkpoint" sound | 30 | Wiring is new |
| M30 Save and counters | `user://levels.json`; label only | 20 | New save rows and HUD counters |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Walking small foes | `goblin` + `hostile` AI (sandbox) | 40 | AI exists in the sandbox; smooth world needs it |
| E2 Weapon foes | `orc_brute` + attacks data | 40 | Same |
| E3 Leapers | `slime` neutral | 30 | Leap attack is new |
| E4 Flyers | `bat` [static motion set] | 15 | Flying AI is new |
| E5 Ranged foes | `ranged`, creature bolts | 60 | Works in sandbox |
| E6 Rollers | `snow_slider` | 15 | Charge move is new |
| E7 Critters | `scorpion`, `crab` | 40 | Hostile data |
| E8 Plant hazards | `carnivorous_plant` | 20 | Static lunge |
| E9 Water foes | none | 5 | New |
| E10 Fire foes | `burns_in_daylight` | 15 | New |
| E11 Armoured guards | `giant_beetle` | 25 | No block mechanic |
| E12 Sentries | `turret` | 40 | Fixed ranged exists |
| E13 Boss 1 | `_boss` (slam, volley) | 40 | Phase table is data |
| E14 Boss 2 | `_boss` | 30 | New phases |
| E15 Final bosses | `_boss`, `dragon` | 30 | Two-form |
| E16 Task villagers | `h_*` villagers (sandbox) | 45 | Task giving is new |
| E17 Wildlife | `goat`, `woolly` | 85 | Passive wanderers already |
| E18 Shoulder sidekick | pet follow (`_pet`) | 30 | Shoulder follow; hints are new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Connected areas | endless smooth world; gates every `gate_every` m | 45 | Fixed areas via `items`; seams are new |
| F2 Gate counts | `gate` + level chain | 40 | Counter-based gates new |
| F3 Per-area content | notables, pickups | 35 | Data authoring |
| F4 Pacing order | `next` chain | 30 | Several open at once is new |
| F5 Boss arenas | fixed level + `_boss` | 30 | Arena data |
| F6 Finale | none | 20 | New level |
| F7 Run length | n/a | 50 | Content cost |

Counts: mechanics 30, AI 18, features 7 = 55 rows. At 80 or more: 2 of 55 (4%): M3 and E17.

## 9. To build (everything under 80)

**Code**
1. Combat AI on the smooth world (move `Mobs` from the voxel sandbox to ground-sheet): lifts E1-E15, M10-M14.
2. Third-person camera upgrade: orbit, camera-relative movement, wall push-in: M1, M2.
3. Jump set: double, roll-jump, crouch-jump, ledge grab, crouch: M4-M7.
4. Counters and gates: cells, orbs, flies, trade list with currency, HUD: M20-M23, M30, F2, F3.
5. Glow (eco) buffs with timers: M15-M18, M19.
6. Checkpoints and last-section respawn: M9, M29.
7. Vehicle and mount, teleport pads: M24-M26.
8. Moving platforms and breakables: M27, M28.
9. Boss phase tables and the arenas: E13-E15, F5, F6.

**Model / art**
- Sidekick critter rig that sits on a shoulder: picture wanted: small furred critter on a shoulder, front view.
- Hoverskiff and long-legs runner: picture wanted: a low hover boat and a tall flightless bird with a saddle.
- Bosses E14, E15: new rigs.
- Connected-area kit pieces: jungle, swamp, snow, volcano, ruins (many `Level pieces` exist).

## 10. Not verified

- Looked up: Wikipedia (release, moves list, eco effects, three hit points, cells and the 100 door, scout flies 7 per area,
  orbs as currency, hover vehicle and bird mount, bosses named, plot outline); web-search summary (101 cells, 16 cells from
  flies, about 76 cells needed for the story).
- Still from memory: orb total (2000), fly total (112), area count (16), gate counts, crouch high jump, eco timer lengths, the
  third boss, mid-air double-jump rules, the boss phase counts, enemy hit counts and distances, the run length.
- Owner decision flagged: the shoulder sidekick is a trademark of the game; mechanics kept (follow and comment), look and
  name changed. The eco-colour set is also a trademark: kept as four buff kinds, renamed.
- Read in our project: only WHAT_WE_HAVE; no code opened.
