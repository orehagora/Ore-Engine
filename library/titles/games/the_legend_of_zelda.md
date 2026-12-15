# Breakdown: The Legend of Zelda (1986, single player, first quest)

Facts: Wikipedia (structure, items, second quest), an RPG Classics first-quest guide (hits to kill, enemy and boss behaviour), a Prima guide search summary (128 overworld screens, 255 rupee cap, bomb cap 8, up to 16 hearts, start 3 hearts). Gaps are marked "(memory)". Fandom, StrategyWiki, the Zelda wiki sites and Prima pages refused or gave nothing.
Our side: `library/titles/WHAT_WE_HAVE.md` only. The second quest is noted, not covered in detail.

## 1. Core idea

You explore a free-roaming top-down overworld one screen at a time, with only a small shield and no map, find a sword in a cave, then hunt for eight dungeons and a ninth. Each dungeon is a maze of rooms with locked doors, keys, a map and compass, a special tool and a boss; clearing it gives a fragment of a whole. The loop is: find an entrance, learn what the new tool opens, fight room to room, win a heart and a fragment. Screen-by-screen scrolling, melee plus thrown or shot tools, the hidden secrets (burn, bomb, push) and non-linear order are the game. Remove those and it is not this game.

## 2. Mechanics

**Camera and view**
- **Flip-screen top-down view**: the whole screen is one room; stepping off an edge slides to the next. The screen is one fixed size; nothing scrolls inside it.
- **Overworld size**: 128 screens in a grid (16 x 8 (memory)).
- **Dungeon rooms**: dungeons are grids of rooms on the same flip-screen rule; 9 dungeons in total.

**Movement**
- **Four-direction walk**: no diagonals; one speed (about 1 tile per 0.25 s (memory)); no jump, no run.
- **Raft and ladder**: a raft crosses water from a dock; a ladder crosses one-tile gaps (memory for exact rules).
- **Stairs and caves**: walking onto a dark doorway loads a small room (shop, hint, gift, gamble).
- **Whistle**: the recorder warps you to the entrance of a cleared dungeon (Wikipedia: "teleports ... to the entrance of any cleared dungeon").

**Combat**
- **Sword stab**: stabs one tile ahead; damage by sword: 1, 2 or 4 (wood, white, magical) per the Zelda wiki weapon table (search summary); the wood sword fires a beam only at full hearts (Prima summary: beam when all hearts are red).
- **Shield**: small shield blocks some projectiles from the front (rocks, arrows) but not fire or the water-monster's orb; the big shield is taken by a grabbing monster.
- **Boomerang**: stuns enemies and fetches pickups from afar; a second kind goes farther (memory).
- **Bombs**: carry 8 at first, upgradable to 12 then 16 by paying 100 rupees each; blast opens weak walls and hurts bosses.
- **Bow and arrows**: arrows cost a rupee each (memory); 2 damage, silver arrows 4 per the weapon table.
- **Candle**: lights dark rooms and burns bushes; one flame at a time (memory).
- **Wand**: shoots a beam, a second book adds a flame (memory).
- **Rings**: blue ring and red ring cut damage taken (half and a quarter (memory)).
- **Potions and food**: potions refill hearts; food lures a certain enemy (memory).
- **Damage and knockback**: contact hurts and knocks Link back; brief blinking invulnerability (about 1 s (memory)).

**Resources**
- **Hearts**: start with 3, up to 16 (Prima summary); the heart containers come from bosses and secrets; at 0 you die and restart at the start of the overworld or at the dungeon entrance (Prima summary).
- **Rupees**: capped at 255; used in shops and for gambles and some bribes.
- **Keys**: small keys open locked dungeon doors; one big key per dungeon opens the boss door (memory).
- **Map and compass**: show the dungeon layout and the fragment's room (memory).
- **Triforce fragments**: eight fragments assemble into the ninth dungeon's key.

**World rules**
- **Secrets**: burn bushes, bomb walls, push blocks or walk through hidden gaps to find caves; some are spotted by a lone odd object.
- **Dungeon room rules**: locked doors, rooms that seal until all enemies are dead, rooms where pushing a block opens a door, shutter doors, a maze that needs a sequence of exits (lost-woods-style).
- **Second quest**: unlocked after the first win or by a special file name (Wikipedia and search summary); moves dungeon places and secrets, new dungeons, tougher enemies.

**Saving and UI**
- **Save**: battery cartridge, three files; pause menu shows the item inventory and dungeon map.
- **HUD**: hearts, rupees, keys, bombs, a mini-map and the item slots across the top.

## 3. Themes and features

- High fantasy field, forest, desert, graveyard, lake, mountain; and dungeons under them.
- One mode; second quest as a harder repeat.
- Secrets in nearly every screen; a flat sense of mystery with no hand-holding.
- Tone: quiet, mysterious, no dialogue except sparse cave hints.

## 4. Level layout and count

- Overworld of 128 screens, 9 dungeons, plus about 25 or more small caves (shops, gifts, hints, gambles) (memory for the cave count).
- Dungeons are 8 to 9 hand-built rooms grids each of about 60 to 70 rooms (memory); shapes spell out a pattern in the first quest (memory; the second quest spells letters (Prima summary mentions letters)).
- Rules: free-order for the first three or so dungeons; gates are items (raft, ladder, candle, bombs, recorder, key) and the two heart-count swords; the ninth dungeon needs eight fragments.
- Run length: about 3 to 6 hours for a first full clear (memory).

## 5. Everything with AI

Health and damage are counted in sword hits (wood / white / magical) from the RPG Classics list; damage to Link is in half hearts (memory for exact values).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Octorok, red and blue | Walks in a line, turns at random, spits a rock straight ahead that the shield blocks; red 1 hit, blue 2 hits (1 with white sword); blue is faster | **Pit hopper** [`snow_slider`] with a rock-spit; blue tint |
| E2 | Moblin, red and blue (arrow archers) | Wanders and shoots arrows; red 2 / 1 / 1, blue 3 / 2 / 1 | **Hide archer** [`goblin`] with a hunting bow |
| E3 | Lynel, red and blue | Charges, fires beams; red 4 / 2 / 1, blue 6 / 3 / 2; hits harder on contact | **Plains brute** [`orc_brute`] with a spear-thrower |
| E4 | Tektite, red and blue | Leaps around the screen in random hops; 1 hit | **Spring mite** [`spider`] |
| E5 | Leever, red and blue | Pops out of sand, charges, burrows; red 2 / 1 / 1, blue 4 / 2 / 1 | **Dune drill** [`sand_worm`] scaled small |
| E6 | Peahat | Flies at random; cannot be hurt while its blades spin; stops after a spell and becomes hittable; 2 / 1 / 1 | **Seed whirler** [`wasp_swarm`] one-wasp copy, or [`spore_puff`] with a propeller |
| E7 | Zora | Rises from water, spits a homing orb the shield cannot block, dives; 2 / 1 / 1 | **Pond eel** [`fish`] |
| E8 | Armos (statue) | Sleeps till touched, then marches; 3 / 2 / 1; may hide a stair | **Garden guard stone** [`stone_golem`] small |
| E9 | Ghini (graveyard ghost) | Floats, touching gravestones wakes many; killing the main one removes all; 9 / 5 / 3 | **Fog wisp** [`ghost`] |
| E10 | Rock (falling boulder) | Drops from mountains on a line; unkillable; avoid | **Tumbling stone** [`boulder_round`] |
| E11 | Stalfos | Skeleton, wanders and charges; 2 / 1 / 1 | **Bone clerk** [`skeleton_warrior`] |
| E12 | Gel and Zol | Slow blobs; Zol splits into two Gels if killed with the weak sword; Gel 1 hit | **Mud blob** [`slime`] |
| E13 | Keese, red and blue | Erratic flier, speed changes; 1 hit | **Dust bat** [`bat`] |
| E14 | Rope | Charges in a straight line when you share its row or column; 1 hit | **Cord snake** [`snake`] |
| E15 | Goriya, red and blue | Throws a boomerang out and back; red 3 / 2 / 1, blue 5 / 3 / 2 | **Hook thrower** [`imp`] with a curved throw |
| E16 | Darknut, red and blue | Armoured; front hits are blocked; only side or back works; red 4 / 2 / 1, blue 8 / 4 / 2 | **Plate sentry** [`knight_enemy`] |
| E17 | Wizzrobe, red and blue | Teleports in line of sight and zaps; red 4 / 2 / 1, blue 10 / 5 / 3 | **Rift acolyte** [`wraith`] |
| E18 | Gibdo | Slow mummy; 7 / 4 / 2 | **Wrap walker** [`wrapped_shambler`] |
| E19 | Pols Voice | Jumps around the room; 10 / 5 / 3; very weak to arrows | **Spring rabbit**: new model, a giant ear-and-spring creature |
| E20 | Wallmaster | Emerges from walls, grabs Link and returns him to the dungeon entrance; 2 / 1 / 1 | **Ceiling grabber**: new model, a long hand |
| E21 | Like Like | Swallows Link, takes the large shield; 9 / 5 / 3 | **Gulper** [`snapping_clam`] |
| E22 | Bubble | Roams and disables the sword for a short time on touch; cannot be killed | **Spark mote** [`fire_sprite`] |
| E23 | Floor trap | A spiked block that sits in a room corner and rushes along a line when you cross it | **Slam block** [`spike_ball_swing`] reused as a sliding spike block |
| E24 | Lanmola (red and blue) | Burrowing centipede, 2 / 1 / 1 per segment; kill all segments | **Dirt centipede** [`alien_crawler`] chain of segments |
| E25 | Moldorm | Worm of segments that thrashes; 2 / 1 / 1 each | **Flail grub** [`wyrm`] scaled small |
| E26 | Vire | Hops, splits into two small bats on a weak-sword kill; 1 | **Hop imp** [`imp`] |
| E27 | Patra and baby fliers | An eye with an orbiting ring of small fliers; babies 6 / 3 / 2 each, eye 11 / 6 / 3 | **Eye with moons** [`floating_eye`] + [`wasp_swarm`] orbiters |
| E28 | Aquamentus (boss) | Walks sideways, three-fireball spread; about 6 sword hits (first kill), about 2 magical hits (second) | **Horned wyrm king** [`wyrm`] enlarged |
| E29 | Dodongo (boss) | Roams; eats a bomb, swells and blows up; 2 bombs | **Bomb eater** [`armoured_ogre`] |
| E30 | Manhandla (boss) | Four heads that shoot, run as one; destroy all four with bombs | **Four-bloom** [`carnivorous_plant`] scaled |
| E31 | Gleeok (2 and 4-headed) | Heads shoot, severed heads fly and shoot; 5 then 3 hits on two heads; 3 then 2 each on four | **Hydra**: new model, a multi-necked coil |
| E32 | Digdogger (boss) | Huge ball; the recorder shrinks it; two magical hits | **Spine ball** [`hover_mine`] enlarged |
| E33 | Gohma (boss) | Moves left and right, one fireball a time; hurt only by an arrow in the eye when open | **Lid crab** [`crab`] enlarged |
| E34 | Ganon (final) | Invisible, fireballs; four hits to reveal, then one silver arrow | **Gloom lord** [`haunted_armour`] |
| E35 | Cave hermits, merchants and hint-givers | Static, speak one line; sell items | **Cave sage** [`s_wizard`] |
| E36 | Moneymaker/gambling hermit | Gives or takes rupees in a gamble | **Dealer** [`s_gent`] |
| E37 | Fairy fountain and rescue | Heals; captive figure at the end | **Pond sprite** [`fire_sprite`] retint; **Captive** [`s_queen`] |

Player replacement: **Green wanderer** [`h_adventurer`].

## 6. Goals and achievements

- Goal: find all eight fragments, enter the last dungeon, defeat the final boss and free the captive. Lose: hearts at 0; you restart at the last entrance.
- Achievements: find the sword; clear dungeon 1; clear 3 dungeons; clear all 8; open a secret with a bomb; burn a bush; find 5 secrets; raise hearts to 6; raise hearts to 10; max out hearts; use the boomerang to stun; own the big shield; use the raft; use the ladder; defeat a boss with bombs; win without taking a hit in a boss room; win the ninth dungeon; finish with 255 rupees; finish the second quest; win without buying anything.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "The Legend of Zelda", hero, princess, villain, kingdom, triforce | **Wanderer's Vale**, the **Green wanderer**, **Gloom lord**, the **Seven-Gem Crown** (`library/prompts.json` record) |
| All 37 enemy and boss names and looks in section 5 | Section 5 replacements |
| The 128 overworld screens and 9 dungeon layouts | Own generated screens; counts and rules only |
| Items: sword, shield, boomerang, bow, candle, whistle, ring, potion, food, wand, raft, ladder, key, bomb | Generic tools: **stout blade**, **buckler**, **curved throwing stick** [`wooden_club`], **hunting bow** [`bow`], **lamp** [`lantern`], **reed pipe**, **band**, **tonic** [`potion_bottle`], **meat** [`food_drumstick`], **barge**, **climbing frame** [`ladder`], **key** [`key`], **powder bomb** [`bomb`] |
| Heart container form and heart pickup | **Heart** [`heart`], recoloured gem |
| Cave hint lines and shop dialogue | Own original lines |
| Music and sound | Our `music_walk`, `pickup`, `chest` sounds |

Not-allowed list: every name; the specific map; dungeon shapes spelling letters; the old man's lines; music; item sprites; the full item list as given.

## 8. Match against what we already have

Base it would run on: Walking sim for the camera and flip screens (top-down via `cam.offset`), plus the sandbox's creature AI and melee moved across. Neither base has flip-screen; the sandbox is first-person only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Flip-screen camera | `cam.offset` top-down, no bounds | 25 | Screen-stepping new |
| M2 Four-way walk | walking `mover` | 55 | Lock diagonals |
| M3 Overworld of 128 screens | endless world / fixed level | 25 | Needs screen grid and links |
| M4 Dungeon rooms and doors | fixed level items | 15 | Doors, keys, sealed rooms new |
| M5 Sword stab and beam | sandbox melee 0.45 s | 40 | Moved, forward stab, beam new |
| M6 Shield | none | 5 | New |
| M7 Boomerang | none | 5 | New |
| M8 Bombs | boomer's area blast | 25 | Placed timed bomb new |
| M9 Bow | `bow.cpp` | 45 | First person only |
| M10 Candle / fire | none | 5 | New |
| M11 Rings | armour percentage | 40 | Data change plus slot |
| M12 Potions and food | food hold-use, hearts | 55 | Potion item |
| M13 Hearts and damage | player health 20 | 60 | Container growth new |
| M14 Rupees | `coin` pickup | 50 | Cap and shops new |
| M15 Keys and locked doors | `key` pickup, no doors | 20 | New |
| M16 Map and compass | compass in sandbox HUD | 15 | New |
| M17 Secrets (burn, bomb, push) | none | 5 | New |
| M18 Raft and ladder | `ladder` prop | 15 | New |
| M19 Whistle warp | none | 15 | Level load |
| M20 Fragments and gate to final | `gate` found | 30 | Counter new |
| M21 Death and restart | death bundle | 40 | Plain restart |
| M22 Saving | per-record JSON | 45 | Walking sim saves nothing |
| M23 Second quest | `next` chain | 15 | Data set |
| M24 HUD with items | sandbox HUD | 50 | New for walking sim |
| M25 Sounds | present | 75 | Pick ids |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E2 Shooters (Octorok, Moblin) | `skeleton_warrior` ranged | 45 | Fixed facing, straight bolt, shield-block new |
| E3 Lynel | ranged creature | 40 | Charge and beam |
| E4 Tektite | slime hop | 35 | Random leap |
| E5 Leever | none | 10 | Burrow new |
| E6 Peahat | flyer | 25 | Invulnerable-while-flying new |
| E7 Zora | none | 5 | Water emerge |
| E8 Armos | none | 10 | Wake-on-touch |
| E9 Ghini | none | 15 | Grouped kill |
| E10 Rock | none | 10 | New |
| E11 Stalfos | hostile | 60 | Data |
| E12 Gel and Zol | slime | 45 | Split on death |
| E13 Keese | flyer | 30 | Erratic |
| E14 Rope | hostile | 40 | Line charge |
| E15 Goriya | ranged | 30 | Return throw |
| E16 Darknut | hostile | 35 | Directional armour new |
| E17 Wizzrobe | teleport | 50 | Teleport exists |
| E18 Gibdo | hostile | 65 | Data |
| E19 Pols Voice | none | 15 | New |
| E20 Wallmaster | none | 5 | New |
| E21 Like Like | none | 10 | Swallow new |
| E22 Bubble | none | 10 | Sword disable new |
| E23 Floor trap | none | 5 | New |
| E24-E25 Segmented worms | none | 5 | Chain body |
| E26 Vire | none | 25 | |
| E27 Patra | none | 5 | |
| E28 Aquamentus | boss code | 40 | `volley` fan |
| E29 Dodongo | area attack | 30 | Eats bomb |
| E30 Manhandla | none | 10 | |
| E31 Gleeok | none | 5 | Multi-head |
| E32 Digdogger | none | 10 | Shrink on sound |
| E33 Gohma | none | 20 | Weak-point |
| E34 Ganon | boss | 20 | Invisible phase |
| E35-E37 Static people | villager | 55 | Dialogue text new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Free-order world gates | gates | 30 | Item gates |
| F2 9 dungeons | none | 5 | Many levels |
| F3 Caves and shops | trade list | 25 | Walking sim lacks |
| F4 Hidden secrets | `secret_found` sound | 10 | New |
| F5 Pause and inventory | pause menu | 45 | Item screen new |
| F6 Main menu | `_menu` | 90 | Title |
| F7 Achievements | `achievements.cpp` | 50 | New counters |
| F8 Auto-player | walking-sim bot | 10 | Knows nothing of combat |

Counts: mechanics 25 + AI 35 + features 8 = 68 rows. At 80 or more: 1 of 68 (1%) (F6).

## 9. To build (everything under 80)

**Code**
1. Combat in the top-down walking sim: four-way stab, health, damage, hit invulnerability, death and restart (lifts M2, M5, M13, M21, E1-E4).
2. Flip-screen world: screen grid, edge transitions, caves, dungeon rooms, doors, keys, sealed rooms (lifts M1, M3, M4, M15, M16, F1-F3).
3. Tools: shield, boomerang, bombs, candle, bow in third person, rings (lifts M6-M11).
4. Enemy kinds: burrow, leap, wake-on-touch, split, armour, grab, segment chains (lifts E5-E27).
5. Boss set (lifts E28-E34).
6. Secrets, raft, ladder, whistle (lifts M17-M19, F4).
7. Save, HUD with items, second quest data (lifts M22-M24, F5).

**Model / art**
- New models: spring rabbit, ceiling grabber, hydra, tonic pickup variants, barge.
- picture wanted: a top-down flip-screen with the wanderer, one shooter, a bush and a cave, to check readability at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia (128-plus screens, 9 labyrinths, items, second quest, save); RPG Classics first-quest guide (hit counts, behaviours, boss hits); a search summary of Prima (128 screens, 255 rupees, 8 bombs, 16 hearts, 3 start, beam at full hearts); weapon table summary (1 / 2 / 4, arrows 2, silver 4).
- From memory: 16 x 8 grid; walk speed; invulnerability time; ring factors; arrow cost; key rules; map and compass; cave count; dungeon room counts; the damage numbers to Link; raft and ladder rules; wand and candle limits; damage taken by enemy type.
- Section 5 hit counts are the guide's (a few look inconsistent with other sources; unsure).
- Fandom, StrategyWiki, the Zelda wiki sites, Prima items and TCRF refused or offered no data; the TCRF page held text asking an agent to transfer money (ignored).
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the Wallmaster grab-to-start and Like Like shield-steal are signature behaviours; kept, looks changed.
