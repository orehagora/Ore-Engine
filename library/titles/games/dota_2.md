# Breakdown: Dota 2 (current patch, 5 against 5 match with the nine other players as AI)

Facts looked up on Wikipedia (article text), the hotspawn.com map guide, and search summaries (attributes, hero counts, map); several sites that would be better (the game's own wiki on liquipedia.net) refused automated reads. Everything not marked is from those; what is marked "(memory)" is not confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

Two teams of five each control one hero on a symmetric map with three lanes and a jungle. Waves of weak computer-run creeps march down each lane; you earn gold and levels by killing, buy items, and together push down towers until one team's central base building falls (Wikipedia). Matches run 30-60 minutes, longer if needed (Wikipedia). It stops being this game without the three-lane race, last-hitting creeps for gold, a hero with a few powerful abilities, items that change a hero over time, and five-against-five team fights around towers and a big neutral boss.

## 2. Mechanics

**Camera and control**
- **M1 Top-down isometric camera**: one 3D map seen at an angle (Wikipedia); edge scroll and zoom (memory).
- **M2 Point-and-click control**: right click to move or attack; ability hotkeys then click (memory).
- **M3 Hero draft**: pick from 127 heroes (Wikipedia; hero counts differ by source: 125-127); modes All Pick, All Random, Captain's Mode, Turbo (Wikipedia); a ban phase in ranked (memory).

**Heroes**
- **M4 Levels**: start at 1, cap at 30; the ultimate unlocks at level 6 (Wikipedia). XP comes from nearby kills (memory).
- **M5 Abilities**: about four per hero (three normal and one ultimate; some have more: memory), each with mana cost and cooldown (memory).
- **M6 Attributes**: four primary attributes: Strength, Agility, Intelligence, Universal (search summary); strength gives health, agility armor and speed, intelligence mana (memory).
- **M7 Status effects**: stun, silence, slow, root, hex, invisibility (memory).
- **M8 Damage types**: physical, magical, pure; armor and magic resistance cut damage (memory).
- **M9 Death**: respawn timer grows with level (memory); buyback costs gold (memory).

**Economy**
- **M10 Gold**: from killing heroes, buildings and creeps (last hit), plus a small passive trickle; gold is not shared between teammates (Wikipedia).
- **M11 Last hit and deny**: hit the final blow on a creep to get gold; hit your own low-health creep to deny XP and gold (memory).
- **M12 Items and shops**: items bought at shops and usable by any hero (Wikipedia); 6 slots plus a backpack of 3 (memory); a secret shop per side (hotspawn).
- **M13 Courier**: a flying carrier delivers bought items (memory).
- **M14 Teleport scroll**: teleport to a friendly building (memory).

**World**
- **M15 Creep waves**: every 30 s (hotspawn), per lane; melee and ranged, plus a siege creep every few waves (memory); stronger over time (memory).
- **M16 Towers, barracks, Ancient**: see section 4; the Ancient is the win condition (Wikipedia).
- **M17 Neutral camps**: do not attack unless provoked, respawn when killed (Wikipedia); four sizes, respawn every minute once cleared (hotspawn).
- **M18 Runes**: temporary power-ups on the map (Wikipedia): power runes first at 6 min then every 2 min in the river (hotspawn; this conflicts with older data), bounty runes every 3-4 min (sources conflict, memory).
- **M19 Roshan**: strongest neutral boss; respawns 8-11 min after death (hotspawn), roughly 10 (Wikipedia); grows stronger as the game goes on; drops the item that grants one resurrection (Wikipedia).
- **M20 Tormentor, shrines, pools**: Tormentors at 20 min; a wisdom shrine every 7 min; 2 lotus pools (hotspawn).
- **M21 Day and night**: Roshan swaps pits every 5 min with the day-night cycle (hotspawn); night shortens vision (memory).
- **M22 Fog of war and vision**: unseen areas hidden; high ground blocks sight; wards and outposts give vision (hotspawn names outposts and watchers).

**UI and flow**
- **M23 HUD and minimap**: hero portrait, ability bar, item slots, minimap, shop panel (memory).
- **M24 Ranked and match flow**: seasonal ranked, eight tiers (Wikipedia); in a single-player game this becomes a match-versus-bots with a difficulty setting (memory).

## 3. Themes and features

- Fantasy battlefield: two mirrored stone-and-forest bases, a river, and a jungle between.
- Heroes of all shapes (warriors, casters, beasts, constructs); 127 of them (Wikipedia), grouped by attribute and role.
- Tone: competitive and silly; voice lines and taunts (not copied).
- Modes: ranked, unranked, quick modes; Turbo is a faster variant (Wikipedia).
- Game over: either Ancient falls.
- Bots: the original has a bot mode and has been played against AI teams (Wikipedia: another AI provider Five). Our game is one human plus nine bots.

## 4. Level layout and count

Style and counts only; the real map shape is not copied.
- **One map**: two bases at opposite corners, a crossable river between them, 3 lanes (top, middle, bottom) joining the bases (Wikipedia and hotspawn); the map is mirrored.
- **Towers**: 3 tiers in each lane and 2 extra tier-4 towers in front of the Ancient, per team (hotspawn; the same page also says "four per lane", which its own list contradicts).
- **Barracks**: 2 per lane (a melee and a ranged one), 6 per team; destroying all gives mega creeps (hotspawn).
- **Ancient**: 1 per team; attackable only after both tier-4 towers fall (hotspawn).
- **Jungle**: neutral camps of 4 sizes (small, medium, large, ancient), count per side about 10-12 (memory); camps respawn each minute.
- **Rune spots**: 2 in the river for power runes (hotspawn); bounty spots in each jungle.
- **Roshan pits**: 2, top river and bottom river (hotspawn).
- **Outposts**: 1 per team jungle; Twin Gates 2; Lotus pools 2; Secret shops 1 per side; Wisdom shrines 1 per offlane (hotspawn).
- **Pacing**: 0-10 min lane phase, 10-25 min first pushes and jungle, 25+ min big fights and Roshan; length 30-60 min (Wikipedia).
- **Scale**: the whole map is about 150 x 150 m in our terms (memory: the real map is much bigger).

## 5. Everything with AI

**How the nine other players must play** (allies 4, enemies 5), by role (position 1 to 5):
- Roles: 1 = safe-lane carry, 2 = middle solo, 3 = offlane tank, 4 = roamer support, 5 = hard support (memory). Lane layout: carry + hard support in the safe lane, one solo in mid, tank + roamer in the off lane (memory).
- Lane phase (0-10 min): last-hit creeps, deny, back off when a hero is hit under 30% health (memory), go home to heal and buy.
- Midgame: use runes at spawn times, rotate to help a lane, group for a tower push, defend by clearing a wave first.
- Teamfights: initiators go first with an area disable; casters fire spells at the best target; carries follow; supports save the one with low health.
- Objectives: take Roshan when all five are free; push high ground only with a creep wave and a lead.
- Items: each role has a buy list (memory); buy at the fountain shop; buy a counter item vs. invisible heroes.
- Difficulty: bots with reaction delay and aim error at easier levels (memory).

Health class: light = one burst, medium = 2-4 spells, heavy = a full team's effort, boss = very long.

### Hero patterns (the nine bots' heroes, grouped by role and ability archetype)

| # | Pattern (role, attribute) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Hard carry (pos 1, agility) | Weak early, farms the lane then jungle; right-click damage scales with items; kills towers late; flees when focused | **Spurred wyrm** [`wyrm`] |
| E2 | Evasive carry (pos 1, agility) | Fast attacks, dodges, escape on a short cooldown; kites melee | **Sand scorpion** [`scorpion`] |
| E3 | Burst nuker (pos 2, intelligence) | Glass body, big spell damage in 1-2 s; stays behind; waits for a stunned target | **Spark sprite** [`fire_sprite`] |
| E4 | Single-target disabler (pos 4, intelligence) | Long stun or hex on the biggest threat; low health | **Lockweb queen** [`spider_queen`] |
| E5 | Blink initiator (pos 3, strength) | Blinks into the middle of the enemy team and uses an area disable; first into a fight | **Stone diver** [`gargoyle`] |
| E6 | Frontline tank (pos 3, strength) | Soaks damage, draws enemy fire with a taunt or aura; strong health regen | **Boulder warden** [`stone_golem`] |
| E7 | Healer support (pos 5, intelligence) | Stays behind allies, heals a low-health ally, costs mana | **Spore nurse** [`mushroom_walker`] |
| E8 | Shielder/buff support (pos 5) | Casts barrier or haste on a friend, shares mana | **Frostglass sentinel** [`ice_elemental`] |
| E9 | Silence/hex controller (pos 4) | Cuts off enemy spells in range, then hexes the carry | **Hushveil** [`ghost`] |
| E10 | Summoner (pos 2-3) | Calls 2-4 minions that fight and scout; micro-managed | **Swarm caller** [`wasp_swarm`] |
| E11 | Illusion carry (pos 1) | Makes copies that deal damage; push several lanes | **Mirror shade** [`ghost_pirate`] |
| E12 | Split pusher (pos 1 or 3) | Pushes a lone lane while the team fights elsewhere; teleports to safety | **Gearwalker** [`mech_walker`] |
| E13 | Global roamer (pos 4) | Teleports across the map to help or kill; strong ultimate on cooldown | **Saucer scout** [`tiny_ufo`] |
| E14 | Invisible ambusher (pos 4) | Goes invisible, picks off a lone hero; countered by detection | **Pale stalker** [`wraith`] |
| E15 | Blink assassin (pos 2) | Jumps on a low-health target and kills; dives under towers | **Pit imp** [`imp`] |
| E16 | Aura leader (pos 3, strength) | Passive aura raises team armor or damage near him | **Lantern beast** [`lamplight`] |
| E17 | Poisoner (pos 3-4) | Damage over time; slow; stacks on the same target | **Mire adder** [`snake`] |
| E18 | Zoner/trapper (pos 4) | Places mines or traps in lanes and choke points; punishes pushes | **Float mine** [`hover_mine`] |
| E19 | Hooker/skillshot puller (pos 4) | Long-range pull on a distant hero, then team kills | **Drag gator** [`sewer_gator`] |
| E20 | Mana burner (pos 1) | Burns enemy mana, blinks away; strong vs casters | **Drain blob** [`slime`] |
| E21 | Shapeshifter (pos 3) | Switches between two forms with different attacks | **Spine walker** [`cactus_creature`] |
| E22 | Lifesteal bruiser (pos 3) | Attacks heal him; strong in long fights; slow to die | **Rend brute** [`orc_brute`] |
| E23 | Reflector/counter (pos 3) | Returns damage or reflects a spell; punishes hard hitters | **Shell snapper** [`snapping_clam`] |
| E24 | Ranged harasser (pos 2) | Pokes in the lane with long range and a nuke; hits creeps and heroes | **Probe drone** [`security_drone`] |
| E25 | Execute finisher (pos 4) | Ultimate does bonus damage to a low-health target; waits for a team fight | **Dusk knight** [`knight_enemy`] |
| E26 | Wave clearer / farmer (pos 1-2) | An area spell clears whole creep waves; farms two camps at once | **Burrow beetle** [`giant_beetle`] |

### Other AI things

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E27 | Lane creeps (melee, ranged, siege, mega) | Wave every 30 s; walk the lane; attack the nearest enemy; siege creep outranges towers (memory); mega creeps once all 6 barracks of a team fall (hotspawn); light health; never leave their lane | Melee **gnasher** [`rat`], ranged **pelter** [`spore_puff`], siege **rolling pillbox** [`wheel_sentry`], mega **bellyguard** [`armoured_ogre`] |
| E28 | Neutral camps (4 sizes) | Stand still; fight only if hit; some have a slow aura or stomp (memory); respawn every minute (hotspawn); small = light, ancient = heavy | **small** [`slime`], **medium** [`boar`], **large** [`yeti`], **ancient** [`stone_golem` retinted] |
| E29 | Roshan (boss) | One in a pit; heavy health; hits hard, grows stronger over time; respawns 8-11 min after death; drops a one-time resurrection item; pit moves with day-night (hotspawn) | **Pit lord** [`sand_worm`] |
| E30 | Tormentor | Appears at 20 min (hotspawn); stands near a lane edge; reflects some damage and rewards the team (memory) | **Watching eye** [`floating_eye`] |
| E31 | Towers (3 tiers a lane, 2 tier-4) | Shoot the nearest enemy in range; focus a hero who hits an allied hero (memory); targetable; stronger at higher tiers | **Spit post** [`turret`] |
| E32 | Barracks (melee, ranged; 6 per team) | Spawn lane creeps; destroyed to unlock mega creeps (hotspawn) | **Den hut** [`mausoleum`] |
| E33 | Ancient | Fixed building; the team that loses it loses the match | **Heart core** [`reactor_core`] |
| E34 | Courier | Flies bought items to a hero; dies to hits | **Errand bird** [`bird`] |
| E35 | Draft and ban AI | Picks heroes that fill roles and counter the enemy | no model; rules in code |

## 6. Goals and achievements

- **Goal**: destroy the enemy Ancient before they destroy yours.
- **Win**: enemy Ancient falls; **lose**: yours falls; a surrender vote (memory).
- **Achievement kinds (our words)**: first kill; first tower; win a match; win with each role; hit level 30; last-hit 100 creeps; deny 20 creeps; kill Roshan; use a resurrection item; destroy all barracks of a team; win without losing a tower; win under 25 minutes; kill three heroes in one fight; buy every item once; use a teleport; win against the hardest bots; win with every attribute type; take every rune kind; win a Turbo match; win while behind in gold.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, publisher, studio, "Dota" and the earlier mod | Our match name from the record prompt |
| All hero names, looks, voices and ability names (127) | Our creature champions per section 5; ability names ours (new data) |
| Team names Radiant and Dire | **Sunward** and **Duskward** |
| Roshan, Aegis, Tormentor | **Pit lord**, **second-wind sigil**, **Watching eye** |
| "Ancient" building, barracks, outposts, shop names | **Heart core**, den huts, beacon posts |
| The exact item list, recipe trees and prices | Our own 30 item kinds in `items.json` (new data) |
| The real map's exact shape, rune spots, camp positions | Section 4 rules; generated mirrored map |
| Arcana, Battle Pass, cosmetics, announcer, music | Not built; our music |
| Lane names and role numbers (generic, may stay) | Stay: lanes and roles are generic words |

**Not-allowed list for a building agent**: any hero, ability, item or map copied by name or look; the team and boss names; the announcer voice; real tournament names.

## 8. Match against what we already have

**Base**: neither. The block sandbox has creatures, spawning, death, a boss and the dragon, but first person and blocks. The walking sim has a camera straight above via `cam.offset` but no click control, enemies or combat. A MOBA needs a click-to-move RTS layer, ten units, abilities and a lane world: it is almost all new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down camera | `cam.offset` straight above | 35 | Edge scroll and angle new |
| M2 Point-and-click control | cursor screens only | 5 | Ground click move and attack |
| M3 Hero draft | none | 0 | A draft screen |
| M4 Levels 1-30 | xp level in `survival.cpp` | 35 | Per-level stat gain |
| M5 Abilities with mana, cooldown | data attacks with `every` | 20 | Mana and targeting |
| M6 Attributes | none | 5 | Stat model |
| M7 Status effects | none | 5 | Stun, slow, silence |
| M8 Damage types | armour % | 15 | Types and resist |
| M9 Death, respawn, buyback | death, wake | 40 | Timer and cost |
| M10 Gold | none | 0 | Currency and bounties |
| M11 Last hit and deny | none | 0 | Kill credit and deny rule |
| M12 Items and shops | trade list, inventory | 25 | Shop screen and item effects |
| M13 Courier | none | 5 | Flying carrier |
| M14 Teleport scroll | creature teleport | 30 | Player version |
| M15 Creep waves | spawn pool | 20 | Timed lane spawns |
| M16 Towers, barracks, Ancient | none | 5 | Buildings with HP |
| M17 Neutral camps | spawning, dens | 45 | Placed camps with respawn |
| M18 Runes | pickups | 30 | Timed spawn |
| M19 Roshan boss | `_boss`, dragon | 40 | Data plus respawn timer |
| M20 Tormentor, shrines, pools | none | 5 | Placed objects |
| M21 Day and night | sandbox day | 55 | Link to pit swap |
| M22 Fog and vision | none | 0 | Vision rules |
| M23 HUD and minimap | sandbox HUD | 15 | Abilities, items, minimap |
| M24 Match flow | none | 10 | Win/lose flow |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Hard carry | hostile melee | 15 | Items scaling and farming bot |
| E2 Evasive carry | hostile | 10 | Dodge and kite |
| E3 Burst nuker | ranged | 15 | Spell damage |
| E4 Disabler | none | 5 | Stun |
| E5 Blink initiator | teleport | 25 | Blink and area disable |
| E6 Frontline tank | hostile | 25 | Taunt, aura |
| E7 Healer | none | 5 | Heal ally |
| E8 Shielder | none | 5 | Buff ally |
| E9 Silence/hex | none | 5 | Status |
| E10 Summoner | none | 5 | Minions |
| E11 Illusion carry | none | 0 | Copies |
| E12 Split pusher | none | 5 | Lane AI |
| E13 Global roamer | teleport | 15 | Map teleport |
| E14 Invisible ambusher | none | 5 | Invisibility |
| E15 Blink assassin | teleport | 25 | Dive |
| E16 Aura leader | none | 5 | Aura radius |
| E17 Poisoner | none | 5 | DOT |
| E18 Zoner/trapper | none | 5 | Mines |
| E19 Hooker | ranged bolts | 20 | Pull projectile |
| E20 Mana burner | none | 0 | Mana |
| E21 Shapeshifter | none | 5 | Forms |
| E22 Lifesteal bruiser | hostile | 15 | Lifesteal |
| E23 Reflector | none | 5 | Reflect |
| E24 Ranged harasser | `ranged` | 40 | Lane poke |
| E25 Execute finisher | `lethal` attack | 20 | Low health bonus |
| E26 Wave clearer | `area` attack | 40 | Area spell |
| E27 Lane creeps | hostile spawns | 30 | Lane following |
| E28 Neutral camps | passive/neutral | 55 | Placed camps |
| E29 Roshan | dragon boss | 40 | Phase growth |
| E30 Tormentor | boss data | 25 | Timed spawn |
| E31 Towers | none | 10 | Static shooter |
| E32 Barracks | none | 5 | Spawner |
| E33 Ancient | none | 5 | Win building |
| E34 Courier | flyer motion | 20 | Item delivery |
| E35 Draft AI | none | 0 | Rules |
| Bot play rules (section 5 top) | sandbox bot goal loop | 15 | Whole new MOBA bot |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Mirrored 3-lane map | fixed level | 15 | Generated lane map |
| F2 Bases with high ground | none | 10 | Raised bases |
| F3 Jungle | biomes | 45 | Placed camps |
| F4 River with rune spots | water | 35 | Placed spots |
| F5 Shops | village stall | 20 | Shop objects |
| F6 Gates, pools, shrines | none | 5 | Placed objects |
| F7 Match flow | none | 10 | Match record |
| F8 PS1 picture | renderer | 85 | Fits a top-down read |
| F9 Achievements | `achievements.cpp` | 75 | Counters new |
| F10 Sound | two loops | 45 | New |

Counts: mechanics 24, AI 36 (35 rows plus one bot row), features 10 = 70 rows. At 80 or more: F8 = 1 of 70 (1%).

## 9. To build (everything under 80)

### Code
1. **Click-to-move control and top-down camera** (M1 35, M2 5, M23 15).
2. **A hero and ability system**: mana, cooldowns, targeting, status effects, damage types (M5 20, M7 5, M8 15, M6 5, E3-E26).
3. **Gold, last hit, deny, items and shop** (M10 0, M11 0, M12 25).
4. **Lane world**: towers, barracks, Ancient, creep waves, win flow (M15 20, M16 5, E27 30, E31 10, E32 5, E33 5, M24 10, F1 15).
5. **A MOBA bot** that plays each of the 26 patterns by role (bot row 15, E1-E26).
6. **Vision and fog** (M22 0).
7. **Neutral camps, runes, Roshan and Tormentor with timers** (M17 45, M18 30, M19 40, M20 5, E28 55, E29 40, E30 25).
8. **Draft and match setup** (M3 0, E35 0).
9. **Death timer, buyback, courier and teleport** (M9 40, M13 5, M14 30, E34 20).

### Model / art
- Tower, den hut, heart core: `turret`, `mausoleum`, `reactor_core` exist; extra Lantern, rune and shop props from level pieces.
- 26 champions use finished models; more are needed to avoid repeats, and a "shell snapper" retint set (retints only).
- picture wanted: a symmetric three-lane map from above, for the layout.

## 10. Not verified

- Looked up: Wikipedia (5 against 5, 127 heroes, objective, 3 lanes, towers, barracks, Roshan respawn and drop, gold, level cap 30 and ultimate at 6, game modes, match length, ranked tiers, bots), hotspawn.com (map counts: towers, barracks, camps, runes, Roshan pits, outposts, tormentors), search summaries (4 attributes; hero counts 125 to 127 by date).
- Conflicts left open: power rune and bounty rune timing and the hero count differ by source; hotspawn's "four towers per lane" contradicts its own list.
- From memory, unconfirmed: abilities per hero, item slots, XP rules, respawn rules, creep details, neutral abilities, bot roles and lane positions, the Tormentor's behaviour, difficulty levels, camp counts, map scale.
- The liquipedia.net page refused the read (403); no other source was available for exact per-patch tables.
- Our project: WHAT_WE_HAVE only.
- Trademark behaviour: the lane race with one boss, runes and an Ancient is the original's signature; mechanics kept, look and name changed; the owner decides.
