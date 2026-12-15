# Breakdown: Hades (2020 full release, single player; the first game only, not the sequel)

Facts from Wikipedia (article text) and the Hades fextralife wiki (weapons, boons, Mirror of Night, enemy lists, boss list); a few from web-search summaries. Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: early access began December 2018, 1.0 on 17 September 2020 (Wikipedia). Anything from the 2024 sequel is excluded.

## 1. Core idea

A fast top-down (angled overhead) action roguelike. You fight out of an underworld through four regions, each a string of small combat rooms ending in a boss. Between rooms you choose a reward door; the most important reward is a blessing (a "boon") from one of nine gods that changes your attack, special, cast, dash or call. You will die; each death returns you to a home hub where you spend what you carried on permanent upgrades, weapon choices and story talk with the cast. Cannot be removed: quick dash-and-hit combat, random reward choices that combine into builds, and dying forward (every failed run makes the next easier and advances the story).

## 2. Mechanics

**Camera and view**
- **Angled overhead camera**: fixed, follows the player, a room fits the screen; aim is with a mouse pointer or a stick direction.
- **Room-locked arenas**: doors close until all enemies die.

**Movement**
- **Run**: free 360 degree movement on a flat floor, no jump.
- **Dash**: short quick step with brief invulnerability; a dash can carry a strike (a dash-strike per weapon); a second dash is available with a talent (Greater Reflex gives one extra; fextralife).
- **Hazards in rooms**: floor traps, lava, spiked walls, exploding barrels (fextralife lists hazards that push, damage, explode or shoot).

**Combat**
- **Six weapons (fextralife)**, each with attack, special, cast and dash-strike (4 components) and 4 aspects each; one starts unlocked, five unlock with Chthonic Keys; aspects unlock and rank with Titan Blood. Our kinds: a blade, a spear, a bow, a shield, a pair of fists and a rail-gun style ranged weapon (generic kinds, no names kept).
- **Attack chains and charge**: weapon-specific combos (e.g. three-hit strings, charge release, ranged continuous fire).
- **Special**: a second weapon action with a short recharge; some ranged.
- **Cast**: a limited-ammo magic shot (a few charges, stuck in an enemy, picked back up) (memory: 3 charges).
- **Call**: a god-summon meter built up from damage; when full, a short burst of invulnerable power-up.
- **Health and death defiance**: base health 50 (memory); death defiance revives with 50% health, up to 3 ranks (fextralife), shown as small tokens.
- **Armor, shields and elite variants** on enemies; status effects (weak, charmed, chill/slow, burn-like, doom) from boons (fextralife mentions variants gaining a shield, speed or a new attack).

**Resources and crafting**
- **Room rewards**: a boon, health, coins (obols), darkness, keys, gems, nectar and more; chosen by door symbols before entering.
- **Currencies kept after death**: darkness, keys, gems, nectar, diamonds, titan blood (memory for all but darkness and keys).
- **Boons**: 9 Olympian gods (fextralife), 4 rarity levels (common, rare, epic, heroic), about 118 boon entries in the full list; slots attack, special, dash, cast, call; each offer shows 3 (memory); duo boons from two gods; 12 legendary boons (fextralife); Chaos boons with a curse-then-reward form.
- **Shops and hammers**: a shop with coin purchases; a weapon-upgrade pick of three (memory).
- **Pomegranates, well, Charon's shop**: in-run extras (memory).

**World rules and survival**
- **A run** = 4 regions: Tartarus, Asphodel, Elysium, Temple of Styx; a dozen rooms per region until the boss, except the last (Wikipedia/PCGamesN summary: "a dozen rooms"); room order randomised from set layouts.
- **Boss rewards**: a boss grants a larger reward and the next region.
- **Time**: none; no clock.
- **Heat (Pact of Punishment)**: after beating the last boss once, a menu with 15 conditions (16 in the "hell" setting) adding harder rules (more or tougher enemies, tighter times, less healing and so on); maximum 63 Heat (search summary); at high Heat extra boss changes (more furies at once, smaller hydra arena, stronger minotaur-like boss).
- **Mirror of Night** (the permanent upgrade mirror): 24 talents in 12 primary/alternate pairs; first four free, the rest unlock in four batches for 5, 10, 20 and 30 keys (65 total); max ranks per talent from 1 to 40; ranks bought with darkness. Effect kinds: damage, life, defiance, extra dash, starting coins, reward odds, enemy debuffs.
- **Keepsakes**: one small worn item per run from a character you befriended, giving a bonus (memory: about 25).
- **Relationship system**: gifts (nectar, ambrosia) raise affection with hub characters; romance paths for two characters (Wikipedia).
- **God mode**: option that makes you stronger after each failed run (Wikipedia).

**Saving and UI**
- **Auto-save** between rooms and runs; the hub is the save point.
- **HUD**: health bar and tokens, boon icons by slot, currency counters, minimap of the room chain, boss bar, call meter.

## 3. Themes and features

- **Underworld escape**: a family drama set in a mythic underworld; tone warm, witty, stylish painted art.
- **Hub**: a big house with many characters to talk to; a place you walk through between runs, with permanent upgrades.
- **Four zones** of different looks: a dungeon of stone, a river of fire and bones, a green heaven of marble, a final temple.
- **Voiced dialogue** after almost every run; a long branching story told across many runs.
- **Weapons and builds**: no two runs the same.
- **Modes**: story, a harder Heat mode, "God mode" assist.

## 4. Level layout and count

Style and rules only:
- **A run** is 4 regions in a fixed order: dungeon, burning bone river, marble garden, temple stair. Each region is a chain of about a dozen combat rooms, then a boss room (rooms per region from a search summary; memory for any one region's exact count); the last region is shorter.
- **A room** is a single flat arena 20-40 m across, one entrance and 1-4 reward doors out; enemies appear in waves; one reward per door shown by a symbol.
- **Special rooms**: shops (every few rooms), mini-boss rooms with a bigger enemy and a bonus, secret rooms (rare), challenge rooms, and a "chaos gate" side path (memory).
- **Between regions**: a short rest hall.
- **Progress gates**: the final region needs the first three; heat conditions need one clear.
- **Hub**: one large fixed house with several rooms, the exit to runs, and a mirror alcove.
- **Run length**: about 25-40 minutes a run (memory); the story needs about 10 escapes (memory) and first win usually takes more.
- Our plan: **4 region kits** (dungeon-like, fire-like, garden-like, tower-like), 10-12 arenas each, a hub.

## 5. Everything with AI

Grouped by behaviour pattern (Hades has about 30 regular enemies, 15 elite variants and 7 boss entries by fextralife list; we group into patterns). Health classes: light (1-3 hits), medium, heavy, boss.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic melee swarmers (many zone variants) | Notice at room start (they spawn aware); walk straight at you; one swing with a short tell; light health; group of 4-8. | **Capling** [`mushroom_walker`] |
| E2 | Fast chargers | Wind up then run in a line; crash into walls and stun themselves; light-medium health. | **Bristlehog** [`boar`] |
| E3 | Ranged shooters (one slow bolt) | Keep 8-12 m away; fire a slow bolt every 2-3 s; back off when near; light health. | **Sling goblin** [`goblin`] |
| E4 | Archers (fast shots, bolt spread) | Hold position on the wall; a rapid three-shot; light health. | **Bonebow** [`skeleton_warrior`] |
| E5 | Bombers (throw an area bomb that bursts after a delay) | Lob a bomb onto your position that bursts in 2 s over about 2 m; medium health. | **Pot imp** [`imp`] |
| E6 | Exploding walkers | Run at you, blast when near (area damage, kills self); light health. | **Puffbulb** [`spore_puff`] |
| E7 | Shield bearers | Front shield blocks until you hit from behind or dash behind; poke attack. | **Shieldback** [`giant_beetle`] |
| E8 | Heavy brutes | Slow, big swing with a wide tell, heavy health, knock back; may charge. | **Mossback** [`orc_brute`] |
| E9 | Spawners/summoners | Call in 2-3 weaker enemies on a cooldown; stay at the rear; medium health. | **Kindle wisp** [`fire_sprite`] |
| E10 | Healers/buffers | Heal or shield others in a beam; kill first; light health. | **Glow jelly** [`jellyfish`] |
| E11 | Teleporters and ghosts | Fade out and in beside you; swipe once; sometimes through walls. | **Pale drift** [`ghost`] |
| E12 | Flyers | Hover over walls and traps; spit a fan of bolts; medium-light. | **Sting cloud** [`wasp_swarm`] |
| E13 | Snipers and turret-like | Fixed position, a telegraphed line shot that hits on a long delay. | **Wheel post** [`turret`] |
| E14 | Burrowers and ambushers | Pop from the floor next to you after a ground tell; light-medium. | **Dune worm** [`sand_worm`] |
| E15 | Elite armoured variants of the above ("wardens") | Same pattern plus a shield bar and one extra attack; heavy; appears from room 3+. | Same bodies, a tint and a bigger scale. |
| E16 | Mini-boss rooms (a big enemy with its own pattern) | A bigger body, 2-3 attacks, wave of adds mid fight; heavy; a reward chest. | **Bellyguard** [`armoured_ogre`] |
| E17 | Static hazards (floor spikes, flame jets, pushers, boulders) | Timed or triggered; damage and knockback. | **Spike plate** [`spike_trap`] and new flame jet |
| E18 | Region 1 boss: three sisters, one per run (one fought; at high Heat all) | Phase 1: a dash and swipe with adds; phase 2: a bullet spray; speech between phases. | **Three wraiths** [`wraith` x3 in different colours]; one a run. |
| E19 | Region 2 boss: a multi-headed bone beast | Long attack combos; heads can be killed one at a time; adds; a floor lava ring. | **Bone coil wyrm** [`wyrm`, retinted] |
| E20 | Region 3 boss pair: a hero and a bull | Two fighters at once: one fast with a shield, one slow with a charge; a sync move. | **Stone champion** [`knight_enemy`] and **Hornback** [`armoured_ogre`, recoloured] |
| E21 | Final boss and his phases (father; two phases) | Phase 1 melee + summons; phase 2 wide area spells and a rolling hound; a long bar. | **The Pale King** (new model: tall robed lord with a crown of nails) |
| E22 | Hub characters (friendly; 20+ talk people) | Stand or sit in set places; talk when you press use; each has gift lines and affection steps. | New model townsfolk (streamer-kit bodies are not allowed as replacements); a few can reuse [`goblin`] or [`rat`]. |
| E23 | Gods (appear as a floating figure in a reward room) | Offer three boons; talk a short line; some give a bonus on a next visit. | **Nine star wardens**: new model, a floating mask on a robe; one per god. |
| E24 | Friendly helper summons (call) | A god's burst power, not a creature. | Effect only. |

Boss mechanics to cover: sisters' dash, bone-beast head loop, hero/bull sync, final boss summons and area spells.

## 6. Goals and achievements

**Goals**: escape through all four regions and the final boss; on the way, grow the hub, bond with characters and finish a long story. Lose: health and defiances reach zero (return to hub, keep currencies). Win: reach the surface (rep: the first time unlocks Heat, the story ends only after many more).

**Achievement kinds**:
1. Clear a first region.
2. Clear all four regions.
3. Defeat each boss at least once.
4. Win with each of the six weapons.
5. Win with each aspect of one weapon.
6. Win without taking a hit in a boss fight.
7. Win a run with only one god's boons.
8. Combine two gods' boons into a duo boon.
9. Collect one legendary boon.
10. Max a Mirror talent.
11. Raise a hub friend to a bond level.
12. Complete a Heat 10, then 20, 30 run (ranked).
13. Finish a run in under a time (a fast clear).
14. Use all death defiances and still win.
15. Find a secret room.
16. Spend a set total in shops.
17. Win with no dash used on a boss.
18. Unlock every weapon.
19. Give gifts to everyone in the hub.
20. Die ten times.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Hades", the hero, his family, the cast and their names | Our own title, hero and family of cast; data in the record |
| The mythic gods, their names, each god's boon list and wording | Nine "star wardens" with our names and our boon names (item data) |
| The four regions' names and their boss characters | Our four zones, named ours; E18-E21 bosses |
| The six weapon names and their aspects; the named hidden artifacts | Six generic weapon kinds, aspect names ours |
| The Mirror, Pact, keepsake, nectar, ambrosia, titan blood names | Our terms: **Glass of Dusk**, **Oath Ledger**, etc. |
| The exact boon list, effect numbers, duo combinations, legendary list | Our own list of effect kinds (damage, slow, chain, shield) |
| The story, dialogue, voice acting, songs and art | Fully new story text and our sound ids |
| The room layouts and the hub house plan | Our room style from section 4; own hub |
| Enemy and boss names and looks | Replacement models in section 5 |

**Not-allowed list**: no mythic name, no cast name, no boon name, no weapon name from the original, no copied dialogue, no copied room layout, no original soundtrack.

## 8. Match against what we already have

**Base it would run on**: neither base fits. The block sandbox has the combat AI, health, items and HUD bars but is first person only with blocks; the walking sim has a third-person camera and fixed levels but no combat. Realistic route: put the creature AI on fixed levels in the walking sim with an overhead camera, which is a large job.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Angled overhead camera | `cam.offset` straight above | 40 | Offset set; pointer aim and room framing are new |
| M2 Free 360 run | walking sim `_move` | 70 | Works world-relative; needs mouse aim facing |
| M3 Dash with invulnerability | none (`dash` sound only) | 5 | New: burst move + invuln frames |
| M4 Dash-strike | none | 0 | New |
| M5 Melee attack chain | sandbox melee, one swing 0.45 s | 25 | Arc hit test, combos, per-weapon tables |
| M6 Special attack | none | 0 | New |
| M7 Cast ammo shot | bow (`bow.cpp`) | 35 | Projectile exists; limited pickable ammo is new |
| M8 Ranged weapon | bow | 45 | First person only; needs aim on ground plane |
| M9 Six weapons with aspects | items.json tools | 20 | Data format for aspects is new |
| M10 Boon system (god blessings, rarity, slots) | none | 0 | New: modifier stack on attack/special/dash/cast/call |
| M11 Call meter | none | 0 | New |
| M12 Death defiance and revive | death bundle, knock-out | 25 | Revive instead of a bundle |
| M13 Permadeath loop with hub | sandbox death and wake at bed | 20 | A hub scene with run reset is new |
| M14 Mirror talents (permanent upgrades) | experience level only | 10 | New: purchase tree saved across runs |
| M15 Room chain with door reward choices | level chain `next` | 25 | New: random chain, door symbols, rewards |
| M16 Heat conditions | none | 0 | New: a list of tunable modifiers |
| M17 Status effects (slow, burn, weak, charm) | none | 0 | New |
| M18 Armor, elite shield bars | armour for the player | 15 | Shield on enemies is new |
| M19 Keepsakes and relationship gifts | none | 0 | New: dialogue and affection; no dialogue boxes exist |
| M20 Shops and currencies | trading list in the sandbox | 20 | Prices are new (no money in the sandbox) |
| M21 HUD (bars, boon icons, minimap) | sandbox HUD bars | 40 | Icons and minimap are new |
| M22 Auto-save between rooms | sandbox save | 35 | Different data |
| M23 Hazards (traps, lava) | `harms` block (lava) | 35 | Spikes, jets and timers are new |
| M24 Voiced dialogue and story scenes | none | 0 | New (largest content job) |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Melee swarm | hostile `_think` (zombie) | 75 | Data and wave spawn controller |
| E2 Chargers | data attack `windup` + movement | 45 | A line charge with wall stun is new |
| E3 Ranged shooter | `skeleton_warrior` ranged 6-11 m | 80 | Data tuning |
| E4 Archers fast shot | ranged | 70 | Fan or triple fire is a data attack with `ranged` shape |
| E5 Bomber | data attack `area` with windup | 60 | Needs a thrown arc and delayed burst |
| E6 Exploding walker | `boomer` mechanics (self_destruct) | 85 | Reuse the data attack, new model |
| E7 Shield bearer | none | 10 | Front-block rule is new |
| E8 Heavy brute | stronger hostile | 70 | Data plus knockback |
| E9 Summoner | none | 5 | Spawn adds on a timer |
| E10 Healer buffer | none | 0 | New |
| E11 Teleport ghost | tallerman teleport (`teleport` data) | 65 | Behaviour exists; through-wall float is new |
| E12 Flyer | dragon only | 20 | General flyers are new |
| E13 Turret | none | 15 | Static ranged with line telegraph |
| E14 Burrower | none | 5 | New |
| E15 Elite variants | creatures.json trait edits | 60 | Data change plus a shield value |
| E16 Mini-boss | `_boss` code, no data user | 45 | Needs data entry and phases |
| E17 Hazards | `harms` block | 30 | See M23 |
| E18-E21 Bosses (4 fights, phases) | `_boss` slam/volley | 30 | No phases, no adds, no multi-part body |
| E22 Hub characters | villager AI | 20 | No talk or gifts |
| E23 Gods (offer screen) | none | 0 | UI new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Four region kits | textures and level pieces exist | 50 | Many pieces fit (`stone_wall_segment`, `iron_gate`, `torch_wall`, `crystal`) |
| F2 Locked arena rooms | none | 0 | New door-lock logic |
| F3 Random room chain | none | 0 | New |
| F4 Hub house | `house_small`, level editor | 40 | Walkable hub with npcs and mirror prop |
| F5 Achievements | `achievements.cpp` | 55 | New counters |
| F6 Sound set | 54 sounds incl. hit, boss_roar, door | 70 | Few extras |
| F7 Models (enemies) | many finished creatures | 85 | Section 5 mapping |
| F8 Music for a run | two loops only | 15 | More tracks needed |
| F9 Story and voice | none | 0 | New |
| F10 Difficulty settings | pause options | 20 | New menu |

**Counts**: mechanics 24 + AI 20 (E18-E21 merged into one boss row) + features 10 = 54 rows. At 80 or more: E3, E6, F7 = **3 of 54 (about 6%)**.

## 9. To build (everything under 80)

**Code**
1. **Move combat AI onto fixed levels** with an overhead camera, mouse aim and lock-in arenas (lifts M1, M2, M5, F2, E1, E2, E8).
2. **Player action kit**: dash with invulnerability, special, cast ammo, weapon tables and aspects, call meter (M3-M9, M11).
3. **Boon and modifier system** with rarity, slots and duo combos (M10, M17, M18; unblocks the build variety that is the game).
4. **Run controller**: random room chain, door rewards, shops, region transitions, death defiance, return to hub (M12, M13, M15, M20, F3).
5. **Meta progression**: talent tree, Heat conditions, save of currencies (M14, M16, M22).
6. **Boss framework**: phases, adds, multi-body fights (E16, E18-E21).
7. **AI extras**: shield front, summoner, healer, burrower, flyer, turret, through-wall float (E7, E9, E10, E12-E14, E11).
8. **Dialogue boxes, speech lines, affection** (M19, M24, E22).
9. **HUD** with icons, minimap, boss bar (M21).

**Model / art**
- Hub characters, nine star wardens, The Pale King, three wraith recolours, boss adds (new models).
- Hazards: flame jet, boulder; region kits of floors and arches.
- picture wanted: one room with ten enemies and a dash trail, to judge readability on a 276 x 191 screen.
- picture wanted: the boon pick screen (three cards), to fit the HUD.

## 10. Not verified

- **Looked up**: Wikipedia (release dates, four regions, controls kinds, boons, death, Pact unlock, God mode, house meta-game, romance); fextralife (six weapons with 4 aspects each, 9 gods, 4 rarities, about 118 boon rows, 12 legendary, Mirror: 24 talents in 12 pairs and key costs 5/10/20/30, death defiance 50% and cost, boss list, enemy lists by region: Tartarus 8, Asphodel 13, Elysium 9, Styx 5 plus warden variants); web-search summaries (15 conditions or 16 in hell setting, maximum 63 Heat; rooms about a dozen per region).
- **Still from memory**: base health 50, cast 3 charges, boons per offer 3, keepsake count about 25, currencies list, run length, number of escapes for the story, shop rooms rate, secret-room details, boss phase counts and exact attack lists. Region room counts beyond "about a dozen" are memory.
- **Our project**: only `WHAT_WE_HAVE.md`; scores follow its limits column.
- **Flag for owner**: the three-sisters boss, the god-boon structure and the "talk after each death" loop are the game's trademarks; kept as mechanics with a new look and names.
- Fextralife's Pact and Chambers pages returned not-found; their facts came from search summaries or memory as marked.
