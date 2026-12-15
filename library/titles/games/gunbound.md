# Breakdown: GunBound (2004, turn-based artillery, offline against AI players)

Facts looked up: Wikipedia (GunBound page), GunBound Classic's official roster page, StrategyWiki delay table (via search summary, page itself refused), search summaries of fan guides. Numbers marked "(memory)" are unconfirmed.
Edition: the original online game as kept by the Classic revival. Later mobiles (Dragon, Knight and others), cash-shop extras and the many later versions are noted where they appear and not counted as the base game. Online features (lobbies, chat, shop, ranking) are left out; the other players are AI.

## 1. Core idea

Two teams of small armoured creatures stand on a destructible 2D landscape and take turns lobbing shells at each other. On your turn you set an angle, hold the fire button to fill a power gauge, and release; the shell flies in an arc bent by gravity and by a wind that changes every turn. Hits take health and blow a crater in the ground, so the land itself is a weapon and a danger: dig the ground away under an enemy and he falls out of the map. Each shot type costs a different amount of delay before your next turn, so heavy shots buy damage at the cost of tempo. Cannot be removed: turn order by delay, angle plus power plus wind aiming, ground that cracks, and a roster whose shells behave differently.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Side-view 2D field | A wide screen, camera follows the shell and then returns (Wikipedia: terrain and wind constantly change aim). |
| 2 | Turn order by delay (turn based) | Every unit has a delay counter; whoever has the lowest acts next; acting adds delay (Wikipedia). |
| 3 | Base delay (turn based) | Each mobile has a base delay, about 680-720 on the Classic table (search summary of StrategyWiki). |
| 4 | Shot delay (turn based) | Shot 1 adds about 50, shot 2 about 200, the special about 600 on top of base (Classic table, e.g. 770 / 960 / 1320 for the heaviest). |
| 5 | Item delay (turn based) | Using an item or dawdling adds delay; one mobile adds a further 40 (Wikipedia, search summary). |
| 6 | Turn timer (time limit) | A limited time to aim before the turn is lost (memory, about 20-30 s). |
| 7 | Angle (artillery aim) | Set by up/down; each mobile has its own allowed range (one has 10-90 degrees, search summary). |
| 8 | Power gauge | Hold fire to fill a bar, release to launch; bar position is power (search summary: one mobile has fixed power of about 2.4 bars). |
| 9 | Gravity arc (artillery aim) | Shell follows a ballistic curve (memory). |
| 10 | Wind (new mechanic) | A wind of strength and direction changes every turn; at 0-1 no effect, at 4+ strongly bends the shell (fan guide summary; Classic page: wind changes every turn). |
| 11 | Weather cells | Random weather areas each turn on the map (Classic page). |
| 12 | Three shots per mobile (weapon switching) | Shot 1 (basic, cheap), shot 2 (heavier), SS special (Wikipedia; Classic page). |
| 13 | SS gauge (special abilities) | The special can only be fired after a charge builds over several turns (Classic page: "must be charged"). |
| 14 | Mobile types (damage types) | Each mobile has a defence class (Mechanical, Shielded, Bionic) and an attack class (Laser, Explosion, Impact, Electrical) (Wikipedia). |
| 15 | Type matchup (damage types) | Each class takes about 4% more or less from certain attack classes; Explosion is neutral (Classic page). |
| 16 | Roster size (character select) | The Classic roster lists 16 (the Wikipedia page says both 20 and 24 for the whole history). |
| 17 | Health (hit points) | Each mobile has a life value; shielded ones have low life (Classic page). |
| 18 | Regenerating shield (energy shield) | Shielded mobiles get a shield that slowly heals over time (Classic page). |
| 19 | Terrain destruction (new mechanic) | A hit digs a round crater; ground is removed, never added (memory). |
| 20 | Bunging (ring out) | Digging out the ground so the enemy falls to the bottom of the map is a kill, and can win Score mode (Wikipedia). |
| 21 | Falling (new mechanic) | A mobile whose ground is gone falls and takes damage or dies at the map bottom (memory). |
| 22 | Walking | A mobile moves a short distance on its turn along the terrain, limited by slope (memory). |
| 23 | Item slots (inventory) | Items take one or two slots; six slots' worth can be carried (Wikipedia). |
| 24 | Item kinds (inventory) | Attack, defence, weather and other (Wikipedia). |
| 25 | Items named (healing items) | Heal, Heal+, Wind Change, Thunder, Dig, Dual, Dual+, Power (Classic page). |
| 26 | Items off (settings) | The room master may disable items (Wikipedia). |
| 27 | Solo mode (lives) | Each player has one life (Wikipedia). |
| 28 | Dead player minigame (slot machine) | A slot-style minigame lets dead players affect the match (Wikipedia). |
| 29 | Tag mode | Each player owns two mobiles, switch once per turn; the second starts at half health (Wikipedia). |
| 30 | Score mode | A team of n players has n+1 shared lives; bunging also wins (Wikipedia). |
| 31 | Jewel mode (objective modes) | Hit target jewels worth -5, 5, 10 or 25; first team to 100 points wins (Wikipedia). |
| 32 | Powerball mode (power up) | Powerballs drop from the sky: Thunder, Dual, Gold, Force, Bomb; Bomb deals 100 damage, stack to four (Wikipedia). |
| 33 | Team sizes (team match) | Teams of 1 to 4 per side (memory). |
| 34 | Map choice (level select) | A set of maps; the room master picks (memory). |
| 35 | Avatars (wearable cosmetics) | Cosmetic items that also give stat bonuses on some servers (Wikipedia); we skip stats. |
| 36 | Shell bounce, split, homing, curve, laser, freeze (projectiles) | Special shell behaviours per mobile (see section 5). |
| 37 | Explosion splash (explosions) | Damage drops with distance from the centre (memory). |
| 38 | Direct vs splash hit (explosions) | A direct hit does the top damage (memory). |
| 39 | Win and lose (team match) | Last team with a living member wins (memory). |
| 40 | Game over screen | Result, experience and rank (memory); we show a result only. |

## 3. Themes and features

- Cartoon mechanical creatures and gadgets on bright toy-like maps (memory).
- Maps: grass, desert, snow, space and indoor kinds (memory).
- Start setting: the first match is usually on a grassy floating island of hills in an open sky (memory).
- Short rounds of 5 to 15 minutes.
- Modes: Solo, Tag, Score, Jewel, Powerball (Wikipedia).

## 4. Level layout and count

- Layout style: one wide horizontal arena, hills and gaps, a flat-ish bottom edge that is death; sky open.
- Rules: every map is one screen wide, about 2 to 3 screens wide in the scroll (memory); spawn positions spread across the top.
- Count: the original shipped dozens of maps (memory); we need about 6 random-generated terrains.
- Pacing: a round of 8-20 turns each; rises in danger as the ground is chewed away.
- Progression: none; each match is a fresh set of mobiles.
- Never copied: any particular map shape.

**Units in play order** (the original's own units; sources in section 10). There are no levels: a unit is a kind of match a new player meets in order, each on one map:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | A first Solo match, 1 against 1 AI, on a grassy floating island in the sky (memory) | one arena about 2-3 screens wide (memory), 2 mobiles | about 5-10 minutes (rounds run 5-15 minutes, section 3) | Delay turns, angle, power gauge, wind, shot 1 and 2, craters, falling off the map |
| 2 | Solo matches with teams, 2v2 to 4v4 | the same arenas, up to 8 mobiles | about 10-15 minutes | Team targeting, the special shot and its gauge, items and item delay |
| 3 | Tag and Score modes | the same arenas | about 10-15 minutes | Two mobiles each and the switch; shared team lives and bunging for points |
| 4 | Jewel and Powerball modes | the same arenas with targets or drops | about 10-15 minutes (memory) | Target jewels to 100 points; powerballs from the sky |
| 5 | Harder map kinds: desert, snow, space and indoor arenas (memory) | arenas with steeper gaps and thin ground | about 10-15 minutes each | Stronger wind, weather cells, more bunging |

**Unit 1 for our build**: one Solo match against one AI gunner on a grassy floating island in the sky (kind of place: an island arena), about 2-3 screens wide, about 5-10 minutes.

## 5. Everything with AI

Every other player is an AI "gunner". Behaviour mechanics of the 16 roster mobiles are grouped by shot pattern. We rename all to made-up creatures; each replacement is a model from our list where one fits.

| # | In the original (pattern) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | Heavy tank (Armor type) | Piercing precise shells, high delay | `armoured_ogre` with a mortar |
| G2 | Homing swarm (Raon) | SS fires several homing missiles; direct shots weak; high delay | `wasp_swarm` |
| G3 | Splitting brawler (Bigfoot) | Shell splits over terrain, wide splash SS | `boar` with a split-shot pot |
| G4 | Close hitter (Nak) | Strong at short range, predictable at long | `orc_brute` |
| G5 | Spread specialist (Aduka) | SS fires a spread over clustered foes; needs exact angle | `spore_puff` |
| G6 | Shielded shock (Lightning) | Electric, strong against Mechanical | `ice_elemental` as a sparker |
| G7 | Sniping shield (Mage) | Laser, self-healing shield, calibrated sniping | `floating_eye` |
| G8 | Heavy shock (JD) | Heavy electric SS | `stone_golem` |
| G9 | Orbital striker (A.Sate) | SS calls down a vertical beam; position dependent | `satellite` prop as a creature |
| G10 | Curving flanker (Boomer) | Trailing curved shells that wrap round obstacles; wind sensitive | `bat` |
| G11 | Splash bomber (Trico) | Splash shots, homing SS falling from above | `jellyfish` |
| G12 | Bouncer (Turtle) | Shots 1 and 2 bounce; extra delay each second | `snapping_clam` |
| G13 | Glass cannon (Grub) | High damage, low health | `imp` |
| G14 | Freezer (Ice) | SS freezes foes in a lump of ice; area -15 damage (search summary) | `snow_slider` |
| G15 | Elite attackers (Dragon, Knight; later additions) | Top attack and mobility | `wyrm` and `knight_enemy` (post-launch, optional) |
| G16 | Bot play: aggressor | Always shoots the closest enemy, picks heavy shot when power is high | rule below |
| G17 | Bot play: bunger | Aims shots under an enemy standing on a ledge to drop him | rule below |
| G18 | Bot play: item user | Heals below 40% health, uses Dig/Dual when far | rule below |
| G19 | Bot play: SS saver | Fires the special only when 2+ enemies are within splash | rule below |
| G20 | Bot play: wind reader | Adds error that shrinks over turns (a "calibration shot" strategy from fan guides) | rule below |

How a bot must play a round: pick a target (nearest or weakest), compute angle and power from wind with an error of 10-20% on turn one that shrinks 3% per shot at the same target; choose shot 1 when delay matters, shot 2 for a kill, SS when charged and worth it; avoid standing on thin ground; heal when low; difficulty raises accuracy.

## 6. Goals and achievements

- **Goal**: win matches against AI gunners; a win count replaces rank and experience (memory).
- **Win**: destroy all enemy mobiles (or reach 100 jewels, or bunge their lives away).
- **Lose**: your team is wiped out.

**Unit 1 must-complete** (each one a check can tell is done):
- Hit the AI gunner with one shot.
- Fire one special shot once its gauge is charged.
- Knock the AI gunner's health to zero or drop it off the map.
- Win the first Solo match.
Achievement kinds: first hit; first win; first special shot hit; win a match without being hit; bunge an enemy off the map; win with each of five mobiles; hit with a bounce shot; a direct hit from the far edge; win after the heal item; win a Tag match; win Score mode; win Jewel mode with 100; collect a Bomb powerball; win a Powerball round; five wins in a row; hit two foes with one special; a kill in the wind of 4+; use every item kind; a win while at 1 health; a team win against the hardest bots.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "GunBound" | New name |
| All mobile names (Armor, Mage, Raon, Boomer, Trico, Nak, Bigfoot, Ice, Turtle, Grub, JD and the rest) and their looks | Replacement models in section 5 |
| The exact roster, each mobile's special shot designs | Same behaviours, new names and looks |
| Maps, lobby UI, avatar shop, item art | Generated terrains and our HUD |
| Music and sounds | Our loops |
| Mode names Jewel, Powerball, Tag | Our names (Targets, Drops, Pairs) |

Not-allowed list for the builder: no original mobile name or look, no map copy, no avatar art, no item icons.

## 8. Match against what we already have

Base (corrected 30 Nov 2026): the **walking sim in side view** with **combat**, the **aimed power shot** and **ball physics** (hold for a 0..1..0 gauge, strike along a heading and loft, an arc preview; no wind; untested), the **team match shell** (teams, sizes, rounds, a winner), the **turn-based battle loop** (turns in speed order; its planner simulates each choice), **inventory and healing items**, and **HUD widgets** with a countdown timer. Missing: the delay scheduler, wind, ground that cracks into craters (block breaking is block sandbox only), shell kinds and the gunner aim solver.

Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side-view 2D field | side view mode (finished) | 70 | Arena on one plane; follow the shell |
| 2 Turn order by delay | turn-based battle loop (turns in speed order) | 30 | Delay scheduler new |
| 3 Base delay | turn-based loop | 20 | Delay data new |
| 4 Shot delay | turn-based loop | 20 | Delay per shot new |
| 5 Item delay | turn-based loop | 20 | Item delay new |
| 6 Turn timer | HUD `timer` counting down then an action | 60 | Turn lost on time |
| 7 Angle | aimed power shot: heading and loft (untested) | 50 | Angle range per mobile |
| 8 Power gauge | aimed power shot gauge 0..1..0 | 70 | Gauge as is |
| 9 Gravity arc | ball physics arc (gravity 15) with the arc preview | 70 | Shell as a struck body |
| 10 Wind | None | 0 | Add force. |
| 11 Weather cells | weather states (looks only) | 30 | Weather cells that act new |
| 12 Three shots | guns base kinds and switching | 50 | Three shells per mobile as kinds |
| 13 SS gauge | special abilities with cooldowns (rpg base) | 40 | Charge by turns new |
| 14 Mobile types | damage types and resist logic (extras_a, not wired) | 30 | Wire classes |
| 15 Type matchup | damage types and resist logic (not wired) | 30 | 4% matchups as data |
| 16 Roster | creatures.json | 40 | Data, new shell kinds not data. |
| 17 Health | walking-sim combat health | 80 | Data |
| 18 Regenerating shield | none in the walking sim | 10 | Regenerating shield new |
| 19 Terrain destruction | Block break by area attack | 45 | Voxel not heightmap. |
| 20 Bunging | Area attack `breaks_blocks` | 40 | |
| 21 Falling | Fall damage 3.5 m | 55 | |
| 22 Walking | walking sim mover in side view | 80 | Short walk per turn |
| 23 Item slots | pack: bag slots (inventory_money_shop) | 60 | Six slot-worth rule |
| 24 Item kinds | pack items with kinds | 60 | Weather and dig items new |
| 25 Items named | healing items; pack | 60 | Wind Change, Dig, Dual new |
| 26 Items off | tune.json | 40 | |
| 27 Solo mode | team match shell, one life each | 50 | Turn play inside it new |
| 28 Dead minigame | slot machine logic (extras_a, not wired) | 30 | Dead players' minigame |
| 29 Tag mode | None | 0 | |
| 30 Score mode | team match: teams, rounds, respawn waves | 40 | Shared n+1 lives |
| 31 Jewel mode | objective modes of the team match | 40 | Target jewels and points |
| 32 Powerball | power-ups; waves | 40 | Drops from the sky new |
| 33 Team sizes | team match `teams` with `size` | 70 | 1-4 per side |
| 34 Map choice | record per map; level select | 60 | Map pick |
| 35 Avatars | Presets and hats | 50 | Cosmetic only. |
| 36 Special shell behaviours | Bolts, burst arrow | 25 | Bounce, split, homing to write. |
| 37 Explosion splash | Area r 3 m | 70 | |
| 38 Direct vs splash | None | 20 | |
| 39 Win and lose | team match: one team left wins | 70 | Use |
| 40 Game over screen | results panel (GAME OVER / YOU WIN, PLAY AGAIN) | 70 | Use |
AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1 Heavy tank | `armoured_ogre` | 40 | Model yes; shell AI no. |
| G2 Homing swarm | `wasp_swarm` | 30 | |
| G3 Splitter | `boar` | 25 | |
| G4 Close hitter | `orc_brute` | 40 | |
| G5 Spread | `spore_puff` | 30 | |
| G6 Shield shock | `ice_elemental` | 30 | |
| G7 Sniper shield | `floating_eye` | 30 | |
| G8 Heavy shock | `stone_golem` | 35 | |
| G9 Orbital | `satellite` | 20 | |
| G10 Curver | `bat` | 25 | |
| G11 Splash bomber | `jellyfish` | 30 | |
| G12 Bouncer | `snapping_clam` | 25 | |
| G13 Glass cannon | `imp` | 35 | |
| G14 Freezer | `snow_slider` | 25 | |
| G15 Elite | `wyrm` | 25 | |
| G16-G20 Bot play | turn-based planner simulates each choice | 40 | Aim solver with wind error new |
Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Wide arena | Fixed level | 30 | |
| F2 Random terrains | Worldgen | 35 | |
| F3 Round length 5-15 min | | 40 | |
| F4 Five modes | team match shell and objective modes | 40 | Five mode records |
| F5 Achievements | achievements.cpp | 70 | |
| F6 Unit 1: one Solo match against one AI gunner on a floating island | side view, aimed power shot, team match, turn loop | 40 | Delay turns, wind and craters missing |

Counts: 40 mechanics + 16 AI rows + 6 features = 62 rows. At 80 or more (after the 30 Nov 2026 rescore): 2 (17, 22) of 62 (3%; was 0 of 61).

## 9. To build (everything under 80)

Code
1. Turn engine: delay scheduler, turn timer, one active gunner (lifts 2-6, 27-33, 39).
2. Artillery shot model: angle, power gauge, wind, gravity arc, flight camera (lifts 7-11, 36, 38).
3. Destructible 2D ground: crater cut, bunging, falling (lifts 19-21, F2).
4. Shell kinds: pierce, split, homing, curve, bounce, beam, freeze (lifts 12, 13, 36, G1-G15).
5. Bot gunner: aiming solver with wind error, item use, target choice (lifts G16-G20).
6. Items and modes: item slots, Heal, Dig, Dual, Powerballs, Targets, Pairs (lifts 23-26, 28-32).
7. Damage kinds and shield regeneration (lifts 14, 15, 18).

Model / art
- Gunner creatures: new models with mounted guns for G3, G9, G13; reuse others.
- 2D arena backdrops. picture wanted: one arena with craters and wind arrow.

## 10. Not verified

- Looked up: Wikipedia (modes, items, mobile classes, shots, delay on items), GunBound Classic roster page (16 mobiles, classes, 4% matchup, shield, wind and weather, items), search summaries of StrategyWiki delay table and fan guides (delay numbers, boomer angle range, wind rules, Armor power).
- From memory: turn timer, walking, team sizes, map count, crater logic, splash falloff, win condition, rank, themes.
- Unsure: the roster count (16 on Classic, Wikipedia says both 20 and 24); Dragon and Knight may be later additions.
- Per-mobile health, attack and bunge numbers not found.
- Refused: dragonbound.net (403), StrategyWiki (403), a 2006 Wikipedia mirror (refused connection). Not retried.
- Nothing read in our code.
- Page text addressing the reader: none seen.
- Deepen pass (30 Nov 2026): no new lookup (no allowed site lists maps or a first-match setting). From memory: the grassy floating island start, the arena width, every minute figure beyond section 3's 5-15 minute rounds, the order a new player meets the modes. Added a section 3 start line, the unit table (5 kinds of match), the unit 1 line (an island arena), bold Goal/Win/Lose, unit 1 must-complete, row F6; tagged 33 section 2 names (30 mapped, 3 new mechanic). Rescored 31 stale rows against WHAT_WE_HAVE (side view mode, aimed power shot, ball physics, team match shell, turn-based loop and planner, HUD timer, pack inventory and healing items, special abilities, damage-types and slot logic (not wired), weather looks, level select, results panel): 0% -> 3%; corrected the section 8 base line.
