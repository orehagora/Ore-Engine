# Breakdown: Ratchet & Clank (2002, single-player 3D platform-shooter; the first game only)

Facts looked up on Wikipedia (the 2002 game's page) and GamePressure's planet list; the rest is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md` only. Edition: the 2002 PS2 game, not Going Commando, Up Your Arsenal or later.

## 1. Core idea

A third-person platform-shooter. You run and jump through short linear planet levels, smash crates for bolts (the money),
shoot swarms of robots and beasts with a growing arsenal of silly weapons, and spend bolts at vendors on new weapons and
ammo. Health is a few "nanotech" bubbles that grow with upgrades. Between levels you fly to the next planet; a few
levels hide a hoverboard race, a space fight or a Clank-only robot puzzle. Cannot be removed: (a) the wrench melee plus
a big pile of wildly different ranged weapons, (b) bolts from everything you smash and kill, spent on weapons, (c)
a hub of separate planets visited in order, each a straight route with side secrets.

## 2. Mechanics

**Camera and view**
- **Third-person follow camera**: behind the hero, player can nudge it; criticised in reviews for being awkward.
- **First-person aim for some weapons**: (memory) strafe-and-aim mode with a lock on the nearest target.

**Movement**
- **Run, jump, double jump (helipack)**: (memory) a spin-glide by Clank's jet. Later gadgets add a swing line, magnet boots,
  a grind rail pass, hover boots (memory).
- **Clank as backpack**: rides on the hero's back as a jetpack/glider; in set sections he is played alone and
  controls small helper robots that do tasks.
- **Hoverboard racing**: some races are required to progress.
- **Space combat**: ship sections between levels.

**Combat**
- **Wrench melee**: own button; the standard weapon; smashes crates and weak robots.
- **Arsenal**: up to 36 weapons and gadgets, bought or found; start with the wrench and the Bomb Glove; more unlock by mission.
- **Weapon upgrades**: gold versions of existing weapons can be bought (the 2002 game has no use-based weapon levels).
- **Ammo**: every ranged weapon has a limited ammo count refilled by crates and vendors (memory).
- **Nanotech health**: four bubbles at start, five after the first upgrade, eight after the second; health pickups from crates (memory).
- **Challenge mode**: after finishing, replay with much harder enemies, keeping bolts and weapons.

**Resources**
- **Bolts**: dropped by killed enemies and found in crates; the only currency.
- **Vendors**: stand at points inside levels; sell weapons and ammo; health upgrades are bought too.
- **Gold bolts**: hidden collectibles that can be attached to weapons to strengthen them (memory for the exact effect).
- **Collectibles**: skill points and extra cheats unlock from set feats (memory; the 2002 game has a smaller set than the sequels).

**World rules**: hazards (pits, lava, spikes), breakable crates, grind rails, locked doors opened by gadgets or
Clank's helpers; no day or night; (all memory except where noted).

**Saving and UI**: checkpoints inside levels, saves at the ship; a health bubble row and a bolt count on screen; a weapon
wheel (a quick menu) to swap guns (memory).

## 3. Themes and features

- Sci-fi cartoon galaxy; humorous tone; planets of many looks (green jungle, city, desert, ice, factory, space station).
- A tinkering hero and a small robot partner; a pompous celebrity hero as a rival; a polluting tycoon destroys planets.
- Weapon-gag humour: a weapon that turns foes into something silly, a glove that throws mines.
- Nearly all levels are linear runs with branching secret rooms.
- Bonus modes: challenge mode; hoverboard and ship interludes.

## 4. Level layout and count

- **Count**: 13 stops in the order Veldin, Novalis, Kerwan, Aridia, Rilgar, Nebula G34, Gaspar, Batalia, Quartu, Pokitaru,
  Deplanetizer, Kalebo III, then the Deplanetizer again (GamePressure list). (11 distinct places.)
- **Style**: each stop is a stage of 10-25 minutes (memory): a long path with arenas, a vendor halfway, a final gate or boss;
  a stop can be revisited with a new gadget to reach secrets (memory).
- **Progression gates**: the next planet unlocks by finishing the stop's mission; gadgets found on one planet open doors on another.
- **Pacing**: easy first hours (reviews note the early difficulty), the final trio is a space base then the villain's mech.
- **Run length**: about 10-12 hours (memory).
- **Count doubt (30 Nov 2026)**: the 13-stop list above may be short. Search summaries of other guides put a junk-heap planet between the desert and the water city and a mountain-ocean planet after the water city, and the full game is often given as about 18 planets (memory); confirm before building past unit 5.

**Units in play order** (the original's own planets; kinds of place only, our names in section 7; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Home planet: a desert plateau with rocky cliffs and a crash site | small, one path with 2-3 arenas (memory) | about 15-20 minutes (memory) | wrench melee, jump and double jump, crate smashing for bolts, the robot partner joins as a backpack (glide), first small biters |
| 2 | Second planet: green plains, a ruined town and a water-filled crater | medium | about 20-30 minutes (memory) | first vendor (bolts buy guns), the first thrown bomb gun, gun swap, health pickups, first armed robot troops, a gatekeeper to unlock the next planet |
| 3 | Desert outpost or metropolis (sources disagree on which comes first) | medium | about 20-30 minutes (memory) | the grapple swing (desert) or the heli-pack hover and the city's high walkways (metropolis) (memory); first flying drones (memory) |
| 4 | The other of the pair in unit 3 | medium | about 20-30 minutes (memory) | the other of the two gadgets; the robot-partner solo section (memory) |
| 5 | Water city with canals | medium | about 25-35 minutes (memory) | the hoverboard race (a lap race against bots), a boss-like captain fight, swimming (memory) |
| 6-13 | Later stops: a space station, a volcano world, a war-torn city, a robot factory, a beach resort, a gadget factory, the villain's battle station | medium to large | about 30-60 minutes each (memory) | space dogfights, the giant-robot form of the partner, magnet-boots walls, rail-grinding boots, disguise gadget, the villain's mech as the last boss (all memory) |

**Unit 1 for our build**: the home desert plateau with rocky cliffs, one path with 2-3 arenas, about 15-20 minutes; ends when the partner is aboard and the ship flies.

## 5. Everything with AI

Classes: light = dies in 1-3 wrench hits, medium = a few shots, boss = a long bar. Numbers per enemy are not listed in
any source I could read, so only classes are given (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small walking robots (basic grunts) | Walk or patrol, notice you by sight within about 15 m (memory), shoot short bolts or hit at 2 m; light health; drop 1-3 bolts; appear in groups of 3-6. | **Capling** [`mushroom_walker`]: knee-high walking puffball: a flat slate-blue cap with pale frilled gills and no spots, one lantern eye under the brim, bark-grey stalk body, a stubby cudgel arm; groups. (Never a red cap with white spots: that reads as another game's enemy.) |
| E2 | Hovering robot drones | Float at 3-4 m up, strafe, shoot slow orbs; die in 2-3 hits; some explode on death. | **Orb mine** [`hover_mine`]: floating armoured ball; explodes when killed. |
| E3 | Turret emplacements | Fixed, rotate to track you, fire a stream in short bursts; invulnerable until a side panel is hit or in range; light-medium health. | **Bolt turret** [`turret`]: eight-sided gun emplacement. |
| E4 | Heavy brute robots | Slow, big arm swing with a 1 s tell, high damage, medium-heavy health, drop many bolts. | **Mossback** [`orc_brute`]: huge hunched brute. |
| E5 | Flying swarm creatures (insects, bats, birds) | Dive and peck at low damage; hard to hit; light health. | **Sting cloud** [`wasp_swarm`]: three giant wasps. |
| E6 | Ground beasts and critters | Charge at you in a straight line then back off; light-medium health; drop bolts. | **Gristle runner** [`alien_crawler`]: eyeless four-legged crawler; packs of 3. |
| E7 | Armoured walkers (mini-mechs) | Walk at you, fire a cannon and a stomp; shielded from the front; medium-heavy. | **Mech walker** [`mech_walker`, retinted]: four-legged war engine. |
| E8 | Snipers and long-range robots on ledges | Stand still on high spots; shoot when you are in sight within 25 m (memory); light health. | **Ledge goblin** [`goblin`] with a sling. |
| E9 | Water or swamp creatures | Wait submerged, lunge from the water when you cross; medium health. | **Lake coil** [`sand_worm`]: ringed worm bursting out. |
| E10 | Spiked rolling or swinging hazards (not enemies but AI-timed) | Fixed timing loops of 2-3 s; instant knock back. | **Spike pendulum** [`spike_ball_swing`]. |

### Bosses (2002 edition only; exact lists partly unconfirmed)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | A giant beast boss (the Blargian Snagglebeast, named on the Wikipedia page) | Charges across an arena, claws, a ground slam; medium bar; arena with pillars; drops bolts. | **Gate Cairn** [`stone_golem`]. |
| B2 | A warship fight over a stop (a guide's boss list names a "Kerwan warship"; memory for the mechanics) | You fire at weak points while it sweeps; waves of small drones join. | **Floating fortress** (new model: hovering stone barge with cannon pods). |
| B3 | The celebrity rival hero in a space dogfight (Wikipedia: fights you in a space battle) | Ship duel: circle strafing, missile volleys, lower half-health makes it faster. | **Rival kite** (new model: small gold-and-red glider ship). |
| B4 | The tycoon in his big mech at the end (Wikipedia: Drek's mech) | Multi-phase: stomps, rockets, an area shock wave, weak core after armour breaks. | **Rampart Engine** [`mech_walker`, scaled x3]. |
| B5 | A mid-game boss tied to a female character (a guide lists "Mrs. Zurkon"; this may belong to a later game; doubt) | Not described; skipped. | none (doubt, section 10). |

Allies and neutrals: vendors (stand still, sell on use), the rival hero (gives and takes missions), a few helper
characters who talk. **Replacement**: vendors use [`h_builder`]; the rival uses [`s_hero`]; the sidekick robot [`robot_guard`] minus any
likeness (memory: shoulder-carried small robot; ours is a floating satchel, new model).

## 6. Goals and achievements

- **Goal**: stop the tycoon destroying planets; win by beating his final mech. Lose: all nanotech bubbles gone, you restart at the last checkpoint.
**Unit 1 must-complete** (each one a check can tell is done):
- Reach the end of the home-planet path and board the ship.
- The robot partner joins (the backpack glide works once).
- Smash at least 20 crates and hold at least 300 bolts (memory for both numbers; tune to the unit).
- Kill at least 10 small biters with the wrench.

- **Achievement kinds (our words)**
  1. Smash a number of crates in a level.
  2. Collect all hidden gold bolts of one place.
  3. Finish a level without taking a hit.
  4. Win each hoverboard race.
  5. Buy every weapon.
  6. Finish the game on challenge mode.
  7. Kill a number of enemies with the wrench only.
  8. Kill a number with one weapon kind.
  9. Reach a bolt total.
  10. Find all vendor spots.
  11. Defeat each boss.
  12. Complete a helper-robot puzzle fast.
  13. Upgrade the health twice.
  14. Win a space fight without damage.
  15. Finish a level under a time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Hero (a fox-cat), robot sidekick, rival celebrity hero, tycoon villain, the Blarg race | New cast: a stout moss-green burrower and a floating satchel; a gold-braid rival (`s_hero` look); a landlord villain of a "Kiln Company" (names to be made by a text writer; stored in `library/work/`) |
| Named planets and levels | Generic place kinds: jungle stop, city stop, desert stop, ice stop, factory stop, orbit station |
| Named weapons and gadgets (the list of 36) | Kinds of weapon: mine-throw glove, flame, lightning, rocket, shotgun, grapple, turret-drop, decoy, freeze, etc. ; own names later |
| Current names "Nanotech", "OmniWrench", "Gadgebots" | "Spark hearts", "the spanner", "helper bots" |
| Music, voices, jokes | Our own placeholders |
| The story of the tycoon destroying planets | Our own plot (a landlord bulldozing small moons) |

**Not-allowed list for building**: the planet names, level layouts, weapon names and effect list, boss patterns copied
level for level, the characters and their designs, the script, music.

## 8. Match against what we already have

Base: neither base is a platform-shooter. The block sandbox has combat, bow and health; the walking sim has third person
and fixed levels. Needs a new third-person combat base; scores are capped near 50 for most.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person follow camera | walking sim camera (`main.cpp camera`) | 50 | exists for the walking sim; no combat there |
| 2 Run and jump | `game.cpp _move` | 80 | tune speeds |
| 3 Double jump / glide | none | 5 | jet glide rule |
| 4 Clank rides on back | actor kit | 20 | a backpack part on a hero actor |
| 5 Playable helper-robot puzzle sections | none | 0 | second controllable body |
| 6 Hoverboard racing | none (no vehicles) | 0 | new |
| 7 Space ship combat | none | 0 | new |
| 8 Wrench melee | `sandbox.cpp attack` | 45 | one swing in third person |
| 9 36-gun arsenal | `bow.cpp` only | 15 | data-driven weapon table, many fire modes |
| 10 Lock-on strafe aim | none (`Mobs::pick` is crosshair) | 10 | |
| 11 Ammo counts | arrows only | 40 | per-weapon ammo |
| 12 Nanotech health bubbles + upgrades | `survival.cpp` hearts | 60 | fewer, bigger pips; upgrade items |
| 13 Bolts from crates and kills | item drops, pickups | 45 | currency counter, crate smash |
| 14 Vendors | villager trade list | 50 | vendor with price list |
| 15 Gold weapon upgrades | none | 10 | upgrade level on items |
| 16 Crates that break | block mining | 40 | breakable props |
| 17 Checkpoints | none in walking sim | 20 | respawn marker |
| 18 Grind rails, swing line, magnet boots | none | 0 | new traversal |
| 19 Challenge mode (second run, harder) | none | 0 | data flag |
| 20 HUD (bubbles, ammo, bolt count) | `hud.cpp sandbox_ui` | 55 | |
| 21 Collectible gold bolts | gates/notables | 30 | |
| 22 Skill points / cheats | achievements system | 40 | data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 grunts | hostile melee + `ranged` | 55 | mushroom_walker is built; needs a third-person level |
| E2 drones | none flying | 20 | flyer motion exists |
| E3 turrets | `turret` model, `ranged` | 50 | fixed ranged |
| E4 brutes | data attack `slam` | 60 | |
| E5 swarms | `wasp_swarm` model | 40 | dive attack |
| E6 beasts | `wolf`-like hostile | 65 | |
| E7 mech walkers | `mech_walker` model, `attacks` | 55 | |
| E8 snipers | `ranged` | 55 | |
| E9 water ambushers | none | 10 | no swimming |
| E10 timed hazards | `harms` blocks | 30 | |
| B1 beast boss | `_boss` code, `slam` | 50 | no creature uses it yet |
| B2 warship | none | 0 | |
| B3 space duel | none | 0 | |
| B4 mech boss | `_boss` | 45 | phases missing |
| Vendors | villager | 50 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 13 planet stops in order | `next` level chain | 45 | chain exists but unused |
| Linear levels with secrets | fixed level `items` | 50 | needs triggers, enemies |
| Level goal gate | `goal` | 80 | |
| Hub or ship between stops | none | 0 | menu level select |
| Platform-heavy levels | fixed levels (boxes) | 40 | no moving platforms |
| Visual style (PS1 cartoon) | PS1 renderer | 80 | |
| Sound (shots, hits, pickups) | `sounds.json` | 70 | |
| Auto-player for combat levels | walking-sim bot knows no enemies | 10 | |

Counts (rows): mechanics 22, AI 15, features 8 = 45. At 80 or more: 3 of 45 (7%).

## 9. To build (everything under 80)

**Code**
1. Third-person combat base: enemies, health and bolts on fixed levels (lifts rows E1-E8, mechanics 8, 12, 13; about 25 rows).
2. Weapon table with ammo and many fire modes (mechanics 9, 11, 15).
3. Triggers, breakable crates, checkpoints, moving platforms, grind rails (mechanics 16-18, features).
4. Lock-on aim and third-person camera turning (1, 10).
5. Vendors and bolt economy (13, 14).
6. Boss phase scripts using `_boss` (B1, B4).
7. Hoverboard and ship sections (6, 7, B2, B3); defer.
8. Auto-player that fights on fixed levels.

**Model / art**
- New: floating fortress, rival kite, floating satchel sidekick, a stout burrower hero (picture wanted: a hero 3/4 view for the modeller).
- Planet look sets (reuse tiling textures; tint per stop).

## 10. Not verified

- Looked up: Wikipedia (release dates, 36 weapons/gadgets, health bubbles 4/5/8, bolts, gold weapons, challenge mode, Gadgebots, sales,
  development), GamePressure (13-stop list). A web search summary said gold bolts are the 2002 collectible and weapon experience does not exist in 2002.
- From memory: all enemy numbers (sight ranges, hit counts), enemy kinds, the boss mechanics, level length, run length, glide, vendor placement, ammo behaviour.
- A navigation list on GamePressure names "Mrs. Zurkon" and "Dr. Nefarious"; I believe both belong to later games, so they are left out. Please check.
- Trademark behaviour: the arsenal-of-gag-weapons idea; kept as mechanics, new names and looks. For the owner to decide.
- Our project facts come from WHAT_WE_HAVE only; no code opened.
- Page text addressing me: none seen.
- **Deepen pass (30 Nov 2026)**: added the section 4 unit table and the unit 1 must-complete list. Looked up (web-search summaries of GamePressure, StrategyWiki and a Fandom wiki): the home planet then the plains planet are the first two; guides disagree whether the desert outpost or the metropolis is third; other guides add a junk planet before the water city and a further planet after it, so the 13-stop count above may be short (about 18, memory). Every gadget-per-planet entry, size and minute in the table is from memory.
