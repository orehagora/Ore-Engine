# Breakdown: Worms (1995, the first game; hot-seat or against computer teams, so the other teams are AI)

Facts came from Wikipedia, the Worms World wiki (miraheze), a Lilura1 review of the Amiga version, the Worms fandom wiki through a search summary, a MobyGames summary and a Neoseeker weapons FAQ summary (its numbers are not tied to this game version, so they are not used as facts).
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A turn-based artillery duel on a cut-out landscape seen from the side. Two to four teams of four little worms stand on a lumpy island over water. On your turn you pick one of your worms, walk and jump him, choose a weapon, aim with an angle line and a power charge, and fire; the shell flies on a curve (the bazooka is pushed by wind), blows a round hole in the ground and knocks nearby worms about. A turn runs against a clock, then the next team goes. Worms that fall off the edge or into the sea die; the last team standing wins. Cannot be removed: the destructible side-cut terrain, turn order with a clock, weapons that fly on arcs and cause round craters, knock-back into water, wind, and the silly cast of weapons and tools.

## 2. Mechanics

### View, movement and the turn
- **Side view**: the whole landscape is wider than one screen and scrolls with the active worm or a shot (memory for size).
- **Walk and jump**: a worm walks along the ground, jumps forward or does a high back-flip; short hills are climbed, steep ones are not (memory). A long fall hurts and ends the turn at once (search summary).
- **Turn timer**: each turn is 45 to 100 seconds, set in game options (Worms World wiki). A turn ends on firing (after a short retreat time, memory: the option was set at 3-5 seconds in later games) or when time runs out.
- **Team order**: teams rotate, and each team cycles through its worms in turn.
- **Teams**: up to 4 teams of 4 worms (search summary of Wikipedia-agreeing sources; Amiga review says 1-4 worms and 1-4 squads); 16 premade team names (Worms World wiki).
- **Health**: 100 hit points per worm (search summary); dead at 0.
- **Water death**: a worm that falls into water or off the map dies (Wikipedia, search summary).
- **Sudden death**: after the time limit, the water rises or health drops so games end (Wikipedia names the setting; the exact version: search summary).

### Weapons and tools
- **Weapon list**: bazooka (the default), homing missile, grenade, cluster bomb, shotgun, uzi, fire punch, dragon ball, dynamite, mine, air strike, teleport, blowtorch, pneumatic drill, ninja rope, bungee, girder, kamikaze, prod, skip go, surrender (Worms World wiki); the Amiga listing adds a minigun and names 22 in all (Lilura1 review). Two secret weapons: banana bomb and sheep (Worms World wiki).
- **Bazooka**: flies on a curve and is moved by wind and gravity (MobyGames and fandom summary); the power is charged by holding fire; one site says up to about 45 damage at best (not version-specific; treat as unconfirmed).
- **Thrown weapons**: grenade and cluster bomb fly and bounce, with a fuse set before the throw (memory: 1-5 seconds).
- **Hitscan guns**: shotgun, uzi fire a few shots in a line (memory for shot counts).
- **Melee**: fire punch and prod knock a neighbour away; dragon ball is a rising flame punch (memory).
- **Placed weapons**: dynamite with a fuse (memory 5 seconds); land mine that triggers when a worm comes close (memory).
- **Air strike**: choose a point; several bombs fall along a line (memory: count).
- **Movement tools**: ninja rope swings from the ceiling or terrain; bungee drops and bounces; teleport moves a worm to a clicked spot; girder places a plank; blowtorch and pneumatic drill dig a tunnel (Worms World wiki).
- **Special**: kamikaze flies the worm into a target and explodes him (memory).
- **Crates**: drop on a parachute during play; picking one up gives a weapon or health (memory; the wiki says secret weapons come from crates).
- **Ammo**: weapons are limited by game scheme; schemes can be saved (Wikipedia). Supplies per weapon: (memory).

### Terrain and world
- **Destructible terrain**: explosions carve round craters; ground is a bitmap of dirt in front of a sky (Wikipedia, circular cavities).
- **Landscapes**: random from a text seed, about 55,000 in the first game (Wikipedia; the Amiga review says 4.3 billion; sources disagree); 10 themes (Worms World wiki lists beach, candy, desert, forest, Geiger, Hell, Junk, Mars, 'Nam, snow; the Amiga review lists a slightly different ten).
- **Wind**: a random wind blows left or right each turn, pushing light projectiles (search summary; strength numbers: memory). Gravity and friction are modelled (Amiga review).
- **Water**: bottom of the map; deep enough to drown (Wikipedia).
- **Objects**: explosive barrels and mines in some schemes (Wikipedia).

### Modes and saving
- **Modes**: League, Friendly, Tournament, Training (Amiga review).
- **Players**: any mix of humans and computer teams (Wikipedia); up to 4 teams at once on one screen; the Amiga review mentions 16 players by pass-around.
- **Cheat codes** on option screens unlock secret weapons (Worms World wiki).
- **Saving**: league and tournament progress saved (memory).
- **UI**: a health number under each worm, team names in team colours, a wind meter, a power bar, a timer, a weapon menu (memory).

## 3. Themes and features

- Cartoon war between teams of cheerful worms: a slapstick tone, silly weapons (a sheep, a banana, an old-lady-style joke weapon in later games, not in this one).
- Landscapes by theme, each a different tint and detail on the same shape of terrain.
- Voices: comic voice-clips when a worm is hurt, falls or fires (memory).
- Modes: friendly, league, tournament, training.
- Team customisation: team name, worm names, flag, grave style (memory).

## 4. Level layout and count

- Layout style: one random landscape per match: a lump of ground floating over water with caves, overhangs, small islands and hills; can be wide with several islands (memory).
- Count: about 55,000 or billions of seeds, so the count is "any"; 10 themes.
- Rules: ground can be dug or built; the map edges and the water kill; worms start spread out at random.
- Progression: League: matches against computer teams of rising skill (memory); Tournament: players pass the controller (memory); no campaign story.
- Run length: a match 10-40 minutes.
- Gates: none besides who survives.

## 5. Everything with AI

In the original the computer controls whole teams. One AI personality per computer team; the page "AI is tailorable" (Amiga review) gives no detail, so every behaviour below is from memory of how it plays and is marked.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | Computer team worms (4 per team, 100 health each) | On its turn the AI: (1) picks which worm moves (the one with the best shot, memory); (2) decides an action: walk toward a target or an item crate, or shoot from where it stands; (3) chooses a weapon, usually a bazooka, grenade or shotgun, with a random mistake in aim at low skill (memory); (4) fires and then flees in the retreat time; wind is partly ignored at low skill (memory); 100 health | **Four-grub teams**: each team a different small creature, new bodies [`slime`, `snow_slider`, `crab`, `mushroom_walker`]; all with a 100 health class (health point model "hop and wobble") |
| W2 | Teams' difficulty levels | Several skill settings (Amiga review "tailorable"): at higher skill aim error shrinks and tools like rope and teleport are used (memory) | **Skill dial** (new data): aim error, risk, tool use |
| W3 | Target choice | Picks the closest or weakest worm, or one standing near water (to push in) (memory) | Same rule, new code |
| W4 | Crate hunting | The AI walks to a crate when none of its worms can shoot (memory) | Crate rule |
| W5 | Fire-and-hide | After firing it moves out of line of sight (memory) | Retreat rule |
| W6 | Human opponents on one screen | Another person's turn; our case is AI instead | **Opponent teams** play as W1-W5 |
| W7 | Wind | A random event each turn, same for all (not an AI) | **Wind roll** (new code) |
| W8 | Crates | Drop on parachute at random spots; a team's worm picks them up by walking | **Parachute crates** [`treasure_chest` prop] |
| W9 | Mines and barrels | Static objects; mine triggers on closeness; barrel explodes when hurt; sit still | **Spike mines** [`hover_mine`]; **oil barrels** [`barrel`/`oil_drum`] |
| W10 | Sheep and banana secret weapons | A sheep walks and explodes; a banana splits into several bombs (memory for counts) | **Bouncing berries**, **trotting lambs** [`woolly`] (the name changed; kept mechanics, flagged) |
| W11 | Sudden death | Rising water or reduced health after the time limit | **Tide rise** (new data) |

Count: 11 rows (W1 covers every computer worm).

## 6. Goals and achievements

Goal: be the last team with a living worm; lose when your last worm is dead; a draw if all die in the same blast (memory). League play adds a table.

Achievement kinds (our words):
1. Win a first match.
2. Win a match with no worm lost.
3. Knock an enemy worm into the water.
4. Kill two worms with one shot.
5. Kill a whole team in one turn.
6. Use the rope to cross a gap.
7. Win using only a rope and an air strike.
8. Drop a worm with a single dynamite.
9. Dig through to an enemy.
10. Use the teleport to escape.
11. Win after being down three worms.
12. Pick up a secret weapon crate.
13. Win on the largest map.
14. Win a league.
15. Win a tournament.
16. Survive sudden death.
17. Win without using a bazooka.
18. Kill with a kamikaze.
19. Last worm standing at under 10 health.
20. Win against the strongest computer skill.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and the worm characters | New title and four small creatures per team (record) |
| The 16 team names | New team names |
| Weapon names where distinctive (dragon ball, prod, kamikaze as named, banana bomb, sheep) | New names, same mechanics: "rising fist", "poke", "dive bomb", "berry bomb", "lamb" |
| Landscape theme list as given | Eight to ten new themes as tints (record) |
| Voice clips and music | New sounds |
| The exact weapon list and each count in a scheme | Our own list; kinds of weapon (arc shell, thrown, gun, melee, placed, strike, tool) as rules only |
| Menus, bars, wind meter style | Our own HUD |
| Cheat codes | Our own |

Not-allowed list for a building agent:
- worm look and voice, team names, weapon names as in the original, the exact scheme and supply table;
- landscape art, backdrops, music;
- the secret weapons by name.

## 8. Match against what we already have

Base: block sandbox. It has a 1 m voxel world with real mining, an arrow with gravity 12 m/s2, an area attack that removes blocks within min(radius, 4) m, and a cursor-driven bag screen. Nothing is turn-based or side-on. The first person camera is the only one that fully works. So terrain destruction and arrows borrow from the sandbox and everything about turns, wind, rope and side view is new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view that scrolls | `cam.offset` side, `mover.lock` (untested) | 30 | Side camera; follow shot |
| M2 Walk and jump along ground | walking sim `_move` | 55 | Speed data; 2D lock |
| M3 Back-flip jump | none | 10 | New jump state |
| M4 Turn timer | none | 5 | Clock on HUD |
| M5 Turn order between teams | none | 0 | Turn manager |
| M6 100 health and death | health 20 hearts | 30 | Per-worm health |
| M7 Fall damage | fall damage (sandbox) | 55 | Same rule, turn ends |
| M8 Water death | flowing water only, no drowning | 15 | Kill-plane |
| M9 Destructible terrain, round craters | `breaks_blocks` area attack in a block world | 45 | Block world with spherical removal; fine voxels |
| M10 Aim line and charged power | bow draw 1.0 s, arrow speed and damage by draw | 40 | Re-use the draw rule, add angle |
| M11 Arc shell with wind | arrow gravity 12; no wind | 40 | Add wind force |
| M12 Grenade bouncing and fuse | none | 10 | Bounce rule |
| M13 Hitscan guns | bow ray, bolts | 30 | Multi-shot rays |
| M14 Melee punches and prod | melee 0.45 s | 25 | Knock-back strikes |
| M15 Dynamite and mines | boomer blast only | 25 | Placed timed blast |
| M16 Air strike | none | 5 | Row of falling shells |
| M17 Ninja rope | none (no swings) | 0 | Rope physics |
| M18 Teleport | creature `teleport` | 40 | Player-driven jump |
| M19 Girder and digging tools | place and mine blocks | 55 | Cheaper in blocks |
| M20 Crates and pick-up | pick-ups and `drops` | 40 | Parachute drop |
| M21 Wind | none | 0 | Per-turn random |
| M22 Sudden death | none | 0 | Water rise |
| M23 Knock-back of worms | creature and player knockback | 50 | Scale by blast |
| M24 Landscape generator by seed | worldgen seed | 40 | A 2D cut-out version |
| M25 Weapon menu with limits | hotbar, inventory | 35 | Weapon grid |
| M26 Team HUD and health numbers | sandbox HUD bars | 25 | Over-head numbers need world-to-screen |
| M27 Pause | pause menu | 80 | Works |
| M28 Saving | sandbox save | 30 | League table only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| W1 Four-grub AI teams | `slime`, `snow_slider`, `crab`, `mushroom_walker` models; hostile AI | 15 | Turn AI is new |
| W2 Skill dial | none | 0 | Data |
| W3 Target choice | player-only targeting | 10 | Rule |
| W4 Crate hunting | none | 10 | Walk to item |
| W5 Fire-and-hide | creature flee | 20 | Retreat rule |
| W6 Opponent teams | none | 0 | Same bot, other teams |
| W7 Wind roll | none | 0 | Data |
| W8 Parachute crates | `treasure_chest`, drops | 45 | Falling chest |
| W9 Mines and barrels | `hover_mine`, `barrel`, `boomer` blast | 40 | Static triggers |
| W10 Lambs and berries | `woolly`, explosion | 30 | Walking bomb |
| W11 Sudden death | none | 0 | Water rise |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Random landscapes, many themes | worldgen biomes, six block biomes | 35 | 2D profile with tints |
| F2 Teams of four, up to four teams | single player | 5 | Roster |
| F3 League, friendly, tournament, training | menu choices | 15 | Mode menu |
| F4 Team setup screen | none | 5 | New screen |
| F5 TV picture fit | 276 x 191 | 55 | Small worms and numbers |
| F6 Sound | explosion, shoot, hurt, swing | 60 | Reuse; voices new |
| F7 Achievements | data lists | 50 | Counters |
| F8 Auto-player | sandbox bot | 5 | New turn bot |

Counts: mechanics 28 + AI 11 + features 8 = 47 rows. At 80 or more: 1 of 47 (2%): M27 pause.

## 9. To build (everything under 80)

### Code
1. Turn manager and clock: M4, M5, F2, F3, W1-W6.
2. Side-view terrain with round holes and falling worms: M1, M2, M8, M9, M24, F1.
3. Weapon set: aimed charge, arc with wind, bounce, hit rays, placed items, strike: M10-M16, W7.
4. Movement tools: rope, teleport, jump variants, girder: M3, M17-M19.
5. Team AI with a skill dial: W1-W6, F8.
6. Crates, mines, barrels, secret weapons, sudden death: M20, M22, W8-W11.
7. HUD with world-to-screen numbers; team screens: M26, F4.

### Model / art
- Four team creatures with face, idle, walk, jump, fall, hurt, dead clips (models exist; clips do not).
- Eight to ten landscape tints and a side-cut sky.
- Weapons and crate models; hole and splash effects (the project has one puff only).
- picture wanted: a match screen mock with terrain, four teams' creatures, wind meter and timer at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (1995 release, up to four teams, circular craters, 55,000 seeds, sudden death exists, platforms, over twenty weapons, any mix of human and AI teams); Worms World wiki (four worms, 45-100 second turns, 16 team names, weapon list, secret weapons, ten themes); Lilura1 review (22 weapons including minigun, 4.3 billion landscapes, modes, 1-4 squads); search summaries of MobyGames and fandom pages (wind affects the bazooka, 100 hit points, water death, fall damage, sudden death forms).
- Sources disagree: landscape count (about 55,000 versus 4.3 billion), team-size range, theme list.
- Still from memory: all weapon damage and radius numbers, fuse times, shot counts, retreat time, wind strength range, supply counts, crate contents, the AI's actual aim and target rules, skill settings, map size, run length.
- Not tried: Fandom, Neoseeker, GameFAQs (refused); the Worms knowledge base pages from the wiki were not opened.
- Flag for the owner: sheep and banana weapons are the original's trademark joke; kept mechanics, new looks and names.
- Scores from WHAT_WE_HAVE only; `mover.lock` side view untested per that file.
