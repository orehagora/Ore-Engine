# Breakdown: Kingdom Hearts (2002, single-player action RPG; the first game only, not Final Mix extras or sequels)

Facts looked up on Wikipedia (the 2002 game's page) and the Kingdom Hearts wiki (khwiki.com: Heartless list, boss list); the rest
is marked "(memory)". Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Edition note: Drive forms, reaction commands, limit breaks, Gummi-ship-as-world and the "Organization" are later games; none is used here.

## 1. Core idea

A real-time action RPG in a chain of small themed worlds. You swing a key-shaped weapon with a combo button, lock on to one
enemy, open a command menu (attack, magic, items, summon) at the bottom left, and fight with two AI party members who
attack and heal on their own. Enemies are a species of dark creatures that grow in number; you gain levels and abilities,
find a few summoning gems, collect currency orbs, and seal each world's keyhole after a boss. Worlds are reached by a
rail-shooter flight between them. Cannot be removed: (a) lock-on combat with a combo plus command menu, (b) two AI companions,
(c) many small worlds each ending in a sealed keyhole boss, (d) levelling with HP/MP and abilities.

## 2. Mechanics

**Camera and view**
- **Third-person camera**: player-controlled behind the hero; lock-on holds one enemy; (memory) it clips in tight rooms.

**Movement**
- **Run, jump, glide**: jump, a later glide ability, dodge roll and wall-run style abilities are unlocked by levelling (memory for which).
- **Swim and fly in some worlds**: the hero changes form in some worlds (Wikipedia: "can change form in some worlds").

**Combat**
- **Combo attack**: one button; three-hit and longer combos grow with abilities (memory).
- **Command menu**: bottom left; attack, magic, items, summon, party; a spell can be put on a shoulder button for instant use (Wikipedia).
- **HP and MP**: both bars grow with experience; magic uses MP; melee hits refill MP; if HP is gone the game ends and you restart from the area or boss start (Wikipedia).
- **Orbs**: enemies drop green (HP), blue (MP) and yellow (money) orbs (Wikipedia).
- **Party**: two AI companions in most worlds; some worlds swap in a different one (Wikipedia: e.g. one in Halloween Town); you can give them simple strategy choices (memory).
- **Magic**: fire, ice, thunder, cure, gravity, stop, aero kinds (memory), each with levels.
- **Summons**: four (Dumbo, Bambi, Mushu, Simba) from gems found in worlds; two more (Tinker Bell, the Genie) unlocked after clearing two worlds (Wikipedia).
- **Defence and escape**: guard, dodge roll (memory).
- **Boss design**: weak point on or under a body part; a combo breaks a guard (memory).

**Resources and crafting**
- **Munny**: yellow-orb money; spent at shops (memory).
- **Item synthesis**: crafting by Moogles from dropped materials (Wikipedia).
- **Potions, ethers, tents**: heal HP, MP and a campsite (memory).

**World rules**: each world has a keyhole sealed after its boss; doors opened by items or puzzles; platform sections and puzzles with blocks (memory).

**Progression**
- **Levels and abilities**: enemies grant experience; new abilities appear on level-up (Wikipedia); the first tutorial choice sets which of strength, defence or magic is favoured (Wikipedia).
- **Level cap**: 99 (memory).
- **Gummi ship**: rail-shooter between worlds; normal drive from the start, warp drive later for instant travel between visited worlds (Wikipedia). A builder where you assemble the ship from blocks (memory).

**Saving and UI**: save points; HP/MP bars and companion bars on screen; a log of commands; a map screen.

## 3. Themes and features

- Bright fairy-tale worlds seen through a fantasy-anime lens; heart and light versus darkness.
- Fourteen worlds in total, thirteen reachable; ten from licensed films and four original (Wikipedia).
- A friendly hero trio on an adventure; story-heavy cutscenes.
- Optional hard bosses (a tournament, secret fights), optional world (a cup battle area).
- Mini-games: flying, gathering, a race; synthesis; a summon-power system.

## 4. Level layout and count

- **Count**: 14 worlds including a start island, a hub town, a final fortress and "the end of the world"; 13 reachable (Wikipedia).
- **Style**: each world is a cluster of 4-8 connected rooms joined by loading doors (memory); a hub plaza, a small mall, side paths; ends in a keyhole room.
- **Progression**: story order is semi-open; worlds unlock by finding gummi route points and by story flags; a hub town is revisited.
- **Pacing**: opening tutorial, three or four easy worlds, a hub with a slow reveal, then a final stretch and a boss rush (memory).
- **Run length**: about 25-35 hours (memory).

## 5. Everything with AI

Classes: light = 1-3 combos, medium = a few combos, heavy = many, boss = a long bar. All numbers are memory unless said.
The 35 enemies introduced in this game (khwiki) are grouped by behaviour into 22 patterns. Replacement rule: new look,
same behaviour. Heartless as a species name, its heart-shaped emblem and its black-and-yellow-eyed look go on the redesign list.

### Regular enemies (the dark species, 35 kinds in 22 patterns)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Shadow-type crawlers (Shadow, Darkball) | Swarm in groups of 3-8; crawl low, leap and claw in two hits; notice by sight at 12 m; light health; some float; drop yellow orbs. | **Gristle runner** [`alien_crawler`], packs. |
| E2 | Soldier-type fighters (Soldier, Large Body) | Walk, hop and slash; Large Body is slow, belly-guard in front, weak behind, medium health. | **Capling** [`mushroom_walker`] / **Mossback** [`orc_brute`] for the large kind. |
| E3 | Elemental casters (Red Nocturne, Blue Rhapsody, Yellow Opera, Green Requiem) | Float; stay at 6-10 m; cast fire, ice, thunder or heal-support in a 2 s windup; light health; weak to the opposite element; Green supports others. | **Kindle wisp** [`fire_sprite`], recoloured per element. |
| E4 | Air divers (Air Soldier, Air Pirate) | Fly in a circle, dive at the player every 5 s; light health. | **Gust bell** [`hover_mine`, retinted]. |
| E5 | Defenders (Defender, Sheltering Zone) | Slow walk, big shield blocks all front hits; open from behind; medium health. | **Wallcrab** [`crab`, scaled]. |
| E6 | Animal pouncers (Powerwild, Bouncywild) | Bound at you, pounce, spinning claw; Bouncywild bounces off walls; light-medium. | **Snow slider** [`snow_slider`]. |
| E7 | Stone statues that wake (Gargoyle) | Stay still until near, then fly and dive; medium health. | **Perch fiend** [`gargoyle`]. |
| E8 | Wyverns (Wyvern, Angel Star) | Winged; swoops and a tail slap; breath-like bolt; medium. | **Brood bat** [`bat`]. |
| E9 | Thieves (Bandit, Fat Bandit) | Run in and steal an item or money then flee; kill to get it back; Fat Bandit heavier. | **Glintshell** (new model: thumb-sized hermit crab) [item thief]. |
| E10 | Mushroom group (White Mushroom, Black Fungus, Rare Truffle) | Stand still, release a spore or status cloud on being hit, run away when you keep distance; Rare Truffle is a rare drop runner. | **Spore puff** [`spore_puff`]. |
| E11 | Spiders/pots (Pot Spider, Barrel Spider) | Roll and spin into you; weak top; light. | **Rafter spider** [`spider`]. |
| E12 | Pirates and sailors (Pirate, Battleship) | Ground slashers on ships; Battleship a ship-sized gun platform. | **Bilge Captain** [`ghost_pirate`]. |
| E13 | Water creatures (Aquatank, Sea Neon) | Wait in water, strike from below; Sea Neon glows and stings; tanky. | **Jelly bell** [`jellyfish`]. |
| E14 | Magic users (Wizard) | Stay back, cast fire and bolt volleys, teleport; light. | **Hushveil** [`wraith`]. |
| E15 | Knights (Wight Knight) | Walk and heavy sword swings; blocks; medium-heavy. | **Haunted plate** [`haunted_armour`]. |
| E16 | Invisible (Invisible, Search Ghost) | Only a flicker is seen; attack from near; Search Ghost drifts, sets a trap line. | **Pale drift** [`ghost`]. |
| E17 | Screwdiver | A spinning drill-top; spins in to ram. | **Rattlewheel** [`wheel_sentry`]. |
| E18 | Bit Sniper | Fixed long-range pixel gun; shoots in a 2 s pattern. | **Bolt turret** [`turret`]. |
| E19 | Shadow Sora | A copy of the hero in the dark; mirrors the hero's combo. (Uses the hero's likeness; special case.) | **Mirror shade** (new model: a shaded copy of the player). |
| E20 | Darkball | Floating spheres, group, burst; light. | **Orb mine** [`hover_mine`]. |
| E21 | Soldier packs near a boss (summoned) | Spawn in waves of 4. | reuse Capling. |
| E22 | Fungus stationary traps | Static; hit gives a status. | **Carnivorous plant** [`carnivorous_plant`]. |

### Bosses (groups by pattern)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Giant floating-hands boss (Darkside) | Hands and body float separate; hit the hands to open the head; shadow-pool attack; medium bar. | **Gate Cairn** [`stone_golem`] with floating fists. |
| B2 | Armoured pair (Guard Armor, Opposite Armor) | Parts of the suit detach and move on their own; kill the torso; Opposite Armor uses a mirrored swing. | **Haunted plate** [`haunted_armour`]. |
| B3 | Trickmaster | A staff-wielder with a fast spin and fire arcs. | **Rampart Engine** [`mech_walker`]. |
| B4 | Stealth Sneak | Hides, turns invisible, ambushes. | **Pale drift** [`ghost`]. |
| B5 | Pot Centipede | A long segmented body; hit the head/tail; goes underground. | **Wyrm** [`wyrm`]. |
| B6 | Parasite Cage | Caged heart; jump in and out; spins. | **Hanging cage** new model. |
| B7 | Behemoth (optional) | Horned ape-like; charge, leaps. | **Yeti** [`yeti`]. |
| B8 | Phantom (optional) | Big floating cloak; magic orbs. | **Wraith** [`wraith`, scaled]. |
| B9 | Kurt Zisa (optional) | Multi-armed; many spinning blades. | **Spider queen** [`spider_queen`]. |
| B10 | AntiSora | Dark copy; mirrored combos; faster. | **Mirror shade**. |
| B11 | Ansem (final), World of Chaos (final form) | Multi-stage; many attack arrays; fly; damage windows. | **Brood Matron** [`spider_queen`, retinted]; World of Chaos: **Deep Eyes** [`floating_eye`]. |
| B12 | Licensed-film villains (22 listed bosses across 10 worlds: Queen of Hearts, Hades, Jafar, Ursula, Hook, Maleficent, Chernabog, etc.) | Each a unique pattern: summon minions, a big transformed final, a single weak point. All **redesigned**. | New original villains by pattern: **Card Warden** [`knight_enemy`], **Cave Warden** [`stone_golem`], **Lamp Warden** [`wraith`], **Tide Queen** [`snapping_clam`, scaled], **Hook Warden** [`ghost_pirate`], **Dragon Warden** [`dragon_red`, recoloured], **Night Mountain** [`gargoyle`, scaled]. |
| B13 | Optional tournament fighters from another game (cameo fighters) | Hard duels; special long attack. | Dropped: licensed; replace with **Duel Knights** [`knight_enemy`]. |

### Allies and neutrals

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Two permanent companions (a duck mage, a dog knight) | Follow within 6 m; attack nearby enemy; cast cure when HP low (memory); you set a few options. | Pets [`wolf`] (fighter) and [`goblin`] (healer) — pet code exists, no magic. |
| A2 | Companion swaps per world (a skeleton, a lion, others) | Same AI, different attack. | Per-world pet kinds from creatures.json. |
| A3 | Moogles (shop and synthesis) | Stand still; sell; craft. | **Capling** shopkeepers. |
| A4 | Summons (Dumbo, Bambi, Mushu, Simba, Tinker Bell, Genie) | Appear for 20-30 s (memory), attack/heal. | **Mud elephant** (new), **fawn spirit** (new), etc. |
| A5 | Townsfolk | Stand, talk. | `h_*` villager actors. |

## 6. Goals and achievements

- **Goal**: seal each world's keyhole, find the missing friends, beat the final boss. **Lose**: HP is 0; restart from the area or boss (Wikipedia).
- **Achievement kinds (our words)**
  1. Seal each world.
  2. Defeat each optional boss.
  3. Reach a level number.
  4. Win the tournament.
  5. Collect every summon.
  6. Synthesise N items.
  7. Defeat 1000 enemies.
  8. Finish with no revive item.
  9. Beat a boss without being hit.
  10. Collect all treasure chests of a world.
  11. Finish the gummi routes.
  12. Win a flight race.
  13. Max a magic spell.
  14. Reach a money total.
  15. Max out a stat.
  16. Win with only the hero (no party).

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| All film worlds (10) and their characters (every licensed film character, e.g. the queen, the sea witch, the lion) | Ten original small worlds: card garden, lamp desert, tide cove, toy workshop, night orchard, snow mountain, ship deck, jungle hollow, gear tower, moon lawn (new set kits from `Level pieces`) |
| The 4 original worlds and their layouts | Our own hubs, stored as style: plaza + side paths + keyhole room |
| The hero, his two companions, the rival, the sorcerers | New cast: burrower hero [`h_trainer` base recolour], pet fighter [`wolf`], pet healer [`goblin`] |
| The key weapon (the blade shaped like a key) | A **spanner-blade** (new weapon model) |
| The enemy species "Heartless" and its heart emblem | **Shadelings** (names to be written) |
| The name "Munny", "synthesis", moogles, gummi ship | "Pebbles", "tinkering", cappers, "kite" |
| Final Fantasy and other-franchise cameos (a tournament fighter, a mercenary) | Removed |
| Music, themes, voices | Our own placeholders |
| The story | Our own plot |

**Not-allowed list for building**: every film character and world, every Final Fantasy cameo, the key weapon, the heart emblem,
the exact boss patterns by world, the exact abilities list, the story and its names.

## 8. Match against what we already have

Base: block sandbox for combat (first person, creatures, pets), walking sim for third person and worlds. No base is a
third-person action RPG with a command menu.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person camera | walking sim follow cam | 50 | no mouse turning |
| 2 Lock-on | `Mobs::pick` crosshair | 10 | |
| 3 Run, jump | `game.cpp _move` | 80 | |
| 4 Glide, roll, wall-run abilities | none | 0 | |
| 5 Combo melee | `attack` single swing | 35 | chain combo table |
| 6 Command menu | pause menu only | 15 | in-game cursor menu |
| 7 HP and MP, HP-bar | `survival.cpp` hearts, hunger | 45 | MP bar new |
| 8 Orb drops (HP/MP/money) | item drops, xp orb | 55 | |
| 9 AI party of two | `_pet` (follow, fight) | 55 | needs healing, strategies |
| 10 Magic spells | none (bolts exist) | 25 | |
| 11 Summons | none | 0 | |
| 12 Experience and levelling | `add_xp, level` | 30 | stats from level |
| 13 Ability unlocks | none | 5 | |
| 14 Munny and shops | trading (no money) | 25 | |
| 15 Synthesis | `crafting.cpp` | 45 | |
| 16 Items (potions, tents) | food heals | 50 | |
| 17 Gummi-ship rail shooter | none | 0 | |
| 18 Warp/travel between worlds | `next` chain, realms gateways | 35 | |
| 19 Keyhole boss seals | goal gate | 40 | |
| 20 Save points | auto-save | 40 | |
| 21 Game over restart at area | wake at bed | 55 | |
| 22 Mini-games | none | 0 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 crawlers | `alien_crawler`, hostile | 70 | packs |
| E2 soldiers | `mushroom_walker`, hostile | 70 | |
| E3 casters | `ranged` | 55 | element status missing |
| E4 air divers | dragon dive code only | 30 | |
| E5 defenders | none (no blocking) | 15 | |
| E6 pouncers | `hostile` + hop | 55 | |
| E7 statues | `gargoyle` (flyer), no wake rule | 40 | |
| E8 wyverns | flyer motion, `ranged` | 40 | |
| E9 thieves | none | 10 | |
| E10 mushrooms | `spore_puff`, no status | 35 | |
| E11 spiders | `spider`, climber | 60 | |
| E12 pirates | `ghost_pirate` | 55 | |
| E13 water | none (no swimming) | 5 | |
| E14 magic users | `teleport`, `ranged` | 55 | |
| E15 knights | `knight_enemy` | 55 | |
| E16 invisible | none | 5 | |
| E17-E22 misc | various | 40 | |
| B1 giant-hands boss | `_boss` | 30 | |
| B2 armoured pair | none | 15 | |
| B3-B9 | `_boss` slam/volley | 35 | |
| B10 mirror copy | none | 5 | |
| B11 final stages | dragon (phases none) | 25 | |
| B12 film villains (new ones) | `_boss` | 30 | |
| A1 AI companions | `_pet` | 55 | |
| A4 summons | none | 5 | |
| A3 shopkeepers | villager trades | 50 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 14 worlds as small themed levels | fixed level `items` | 45 | |
| World chain with a hub | `next` chain | 40 | |
| Themed kits | level pieces and textures | 70 | |
| Keyhole room | `goal` | 60 | |
| Cutscene story | none | 0 | no dialogue boxes |
| HUD with companion bars | `hud.cpp` | 45 | |
| PS1 look | renderer | 80 | |
| Sound | `sounds.json` | 65 | |

Counts (rows): mechanics 22, AI 25, features 8 = 55. At 80 or more: 2 of 55 (4%).

## 9. To build (everything under 80)

**Code**
1. A third-person combat base on fixed levels: combo melee, lock-on, HP/MP, enemy AI in worlds (mechanics 1, 2, 5, 7; AI E1-E15; about 30 rows).
2. In-game command menu and spells with MP (6, 10, 11).
3. Companion AI with heal and strategy (9, A1, A4).
4. Boss phase scripting (all B rows).
5. Blocking, status effects, stealing, invisibility (E5, E9, E10, E16).
6. Money, shops, synthesis (14, 15).
7. Level-up with abilities (12, 13).
8. Dialogue and cutscene boxes (3D-world labels).
9. Rail-shooter and mini-games (17, 22): defer.

**Model / art**
- New: spanner-blade, mirror shade, card warden set, ten world kits (picture wanted: a small world sample for each kit), hanging cage, mud elephant, fawn spirit.

## 10. Not verified

- Looked up: Wikipedia (platform, release, party, command menu, HP/MP, orbs, summons, synthesis, 14 worlds: 10 licensed and 4 original, gummi drives, Final Mix date), khwiki (35 Heartless introduced in this game; list of boss names tagged as from the first game).
- From memory: all numbers on enemies, 22-pattern grouping of the 35 (kind-by-kind behaviours not read), level cap 99, run length, combo lengths, how long summons last, abilities.
- Boss list: khwiki's list mixed games; I kept only boss names tagged for this game; the "22 listed bosses" count is my rough count of the Disney section.
- Edition: Drive forms and a few cameo fighters are from later games and left out; optional bosses (Behemoth, Phantom, Kurt Zisa) I believe exist in this game (listed by khwiki as from it).
- Trademark behaviour: command menu and two-AI-companion combat; kept as mechanics, new looks. For the owner to decide.
- Our project facts come from WHAT_WE_HAVE only; no code opened.
- Page text addressing me: none seen.
