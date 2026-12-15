# Breakdown: Brotato (2023, single player; local co-op and the DLC waves are noted but not scored)

Facts came from the Brotato community wiki (spellsandguns) pages for enemies, stats, waves, shop, dangers, experience,
consumables, upgrades, items, weapons and characters, plus Wikipedia. Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Base game numbers only; DLC enemies are listed in one row each group and flagged. Numbers marked "(memory)" were not confirmed.

## 1. Core idea

A twenty-wave survival shooter played in one small closed arena seen from above. You control one odd little character
who fires its weapons by itself at the nearest enemy; you only steer. Enemies stream in from the edges, die, and drop
currency that is both your money and your experience. Between waves you shop for weapons and items (four slots, locks,
rising reroll prices) and pick one of four stat upgrades per level gained. Merging two matching weapons makes a better
one. Waves 1-9 are 20 to 60 s, waves 10-19 are 60 s, wave 20 is 90 s and ends in one or two bosses. What cannot be
removed: auto-aim and auto-fire while you only move, a timed wave with a growing crowd, currency picked up from the floor,
the between-wave shop with merging, and stat-stacking builds that make each run different.

## 2. Mechanics

Numbers are the original's (looked up) unless marked.

### Camera and view
- **Fixed top-down arena camera**: the whole arena is on screen at once; no scrolling and no zoom.
- **Arena**: one closed rectangle, same every wave, with stationary trees placed inside it (tree count raised by a Trees stat); size (memory: about 1900 x 1000 px).

### Movement
- **Eight-direction steering**: only movement is controlled; speed is a percent stat (Speed +x% moves x% faster; at -100% you stand still).
- **No jump, dash, roll or block** for the base character; dodge is a passive chance (see Stats).
- **Arena wall stop**: you and enemies cannot leave the rectangle.

### Combat
- **Auto-aim and auto-fire**: weapons turn to the nearest enemy in range and fire by themselves; a setting switches to manual aiming.
- **Weapon slots**: six for most characters (one for the single-weapon character, twelve for the multitasker, up to 24 for the baby); two characters use no weapons at all.
- **Melee weapons**: swung or thrust, hit every enemy in their path (52 melee weapons listed on the wiki page).
- **Ranged weapons**: projectiles that normally hit one target unless a stat gives pierce or bounce.
- **Weapon tiers 1-4**: common, uncommon, rare, legendary; each tier raises damage (spear 15 to 60) and trims the attack cooldown (spear 1.52 s to 1.24 s); some weapons only appear from tier 2 up.
- **Weapon merging**: two identical weapons of one tier combine into one of the next tier in the shop screen.
- **Weapon scaling**: each weapon's damage adds a share of Melee, Ranged, Elemental, Armor, Engineering, Range, Attack Speed or the player's level.
- **Weapon classes (tags)**: 17 tags (blade, blunt, precise, primitive, medieval, naval, heavy, elemental, explosive, gun, tool, medical, support, musical, unarmed, ethereal, legendary) that items and characters key on.
- **Structures**: some weapons place turrets, landmines or gardens; they use Engineering, not Damage, and a separate structure attack speed stat.
- **Critical hits**: crit chance adds to the weapon's own chance, capped at 100% on a hit.
- **Piercing and bouncing**: projectile stats; piercing has a damage falloff stat.
- **Explosions**: explosion damage and size stats; some weapons and items explode.
- **Burning**: burn damage ticks over time, spreads to a stat-set number of enemies, tick speed is a stat.
- **Knockback**: a stat pushes hit enemies back.
- **Life steal**: each hit has an x% chance to heal 1 HP; per weapon, at most once per 0.1 s and 10 HP a second.
- **Armor and dodge**: armor takes x% off damage taken (each point means 6.66% more damage needed to kill you); dodge is capped at 60% (70% and 90% with special items).
- **Damage to elites and bosses**: a separate percent stat.
- **Contact and projectile damage on the player**: enemies deal 1 (plus per-wave growth) on touch; bosses deal 30 on touch and 23 by projectile.

### Resources, shop and growth
- **Materials**: dropped by every kill; picked up by walking over them (pickup range is a stat); they are both shop money and experience. Unpicked materials at wave end are bagged.
- **Harvesting**: a stat that gives x materials and XP at each wave end, growing 5% each time it fires.
- **Experience and levels**: XP needed per level is (level + 3) squared (16 for level 1, 25 more for level 2; 805 total for level 10; 4,310 for 20); each level gives +1 max HP and one upgrade.
- **Level-up upgrade**: pick one of 4 offered stat raises; tier is fixed at levels 1 (tier I), 5 (II), 10/15/20 (III), 25 and every 5th after (IV), random elsewhere by Luck; 16 stat kinds.
- **Shop**: up to 4 offers; 35% weapon, 65% item per slot; waves 1-2 give 2 weapons and 2 items, waves 3-5 at least one weapon.
- **Item price**: (base + wave + base x 0.1 x wave) x price multiplier, rounded down, at least 1.
- **Reroll**: increase = rounddown(0.40 x wave), at least 1; first price = rounddown(0.75 x wave) + increase; each next costs one increase more; resets each shop.
- **Locking**: free, unlimited; a locked offer keeps its price and carries to the next shop.
- **Recycling**: items and weapons return 25% of their current price.
- **Rarity by wave**: tier 2 from wave 2 (+6% a wave, max 60%), tier 3 from wave 4 (+2%, max 25%), tier 4 from wave 8 (+0.23%, max 8%); Luck multiplies the chances.
- **Items**: 208 base items in four tiers, many with a copy limit, some limited to one (stat boosts, weapon-type effects, pets and structures, economy, consumable effects).
- **Consumables**: fruit and crate heal 3 HP; a legendary crate heals 100 HP and holds a tier-4 item (dropped only by elites at danger 2+ and bosses); they stay on the floor until picked up.
- **Trees**: stationary 10 HP targets; always drop a fruit, or a crate 20% of the time.
- **Luck**: raises item and consumable drop chances and rarity.

### Waves, difficulty, modes
- **Timed waves**: 20 waves; waves 1-9 last 20, 25, 30, 35, 40, 45, 50, 55, 60 s; 10-19 last 60 s; wave 20 lasts 90 s. Surviving the timer wins the wave; the screen is cleared.
- **Elite and horde waves**: danger 2-3 has one (wave 11 or 12); danger 4-5 has three (the second on 14 or 15, the third always elite on 17 or 18); the first two are 60% elite and 40% horde.
- **Boss wave**: wave 20 spawns one boss (two at danger 5, each with 25% less health); beating it wins the run.
- **Danger levels 0-5**: +12% enemy health and damage at 3, +26% at 4, +40% at 5; elites and hordes from 2; new enemies at 1.
- **Endless mode**: chosen in the shop after wave 19; waves go on until you die; a death after wave 20 still counts as a win.
- **Curse (DLC stat)**: chance for enemies and shop items to spawn cursed (+25% damage, +15% speed, +150% health; cursed items stronger with weaker downsides).
- **Character modifiers**: 74 characters (5 open at start, 69 unlocked by progress goals); each changes base stats, scaling, weapon rules and starting loadout, and a few add a special system.
- **Unlock progress**: kills, material totals and winning runs at set dangers unlock characters, weapons and items.
- **Co-op (added later)**: local multiplayer; not scored here.

### Saving and UI
- **HUD**: health bar, wave timer, material counter, wave number, level and XP bar, stat panel.
- **Between-wave screens**: upgrade picker, shop with stat view and weapon/item lists, merge buttons.
- **Run options**: manual-aim toggle, difficulty pick before the run, character and weapon pick screens.
- **Persistent progress file**: unlocks and best danger beaten stay between runs; a single run is not resumable mid-wave (memory).

## 3. Themes and features

- A tiny bare arena under an open sky with cartoon-alien attackers; tone is light and silly, not grim.
- Run structure: short roguelite runs of about 20 to 30 minutes (memory).
- Build play: pile up a stat or a weapon class and watch the numbers break upward.
- Several arena looks exist in the DLCs; the base game has one.
- Danger ladder and unlocks give the long-term goal.
- Our version: a different arena theme and a different cast (section 7); the same loop.

## 4. Level layout and count

- Arenas: one fixed rectangle per run in the base game, the same every wave; no levels, no map, no exploration.
- Contents: a handful of stationary trees (count a stat); enemies spawn at the edge in the game's own spawn pattern (memory: markers show where they appear before they arrive).
- Waves: 20 (3 are special at danger 4+); wave length 20 to 90 s; run length about 25 minutes of wave time plus shopping.
- Pacing: slow ramp over waves 1-9, a plateau at 60 s waves 10-19, danger spikes at 11-18, boss at 20.
- Progression gate: character unlocks by progress goals, danger level unlocked by beating the one before.
- Endless: a continuation after wave 20.
- Our arena rule: one closed rectangle, one tree-like stationary prop kind, nothing copied from any one arena image.

## 5. Everything with AI

Health numbers are base + per wave. Damage and speed in the original's units (speed in pixels a second).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Tree (stationary target) | 10 HP (+5 a wave), speed 0, damage 0, from wave 1; dropping a fruit, or a crate 20% | **Glowcap** [`mushroom_big` prop used as a target]: fat stationary mushroom |
| E2 | Baby alien (basic chaser) | 3 HP (+2), speed 200-300, 1 contact damage, from wave 1; straight at player | **Rat swarmling** [`rat`] |
| E3 | Chaser (fast pack unit) | 1 HP (+1), speed 380, 1 damage, from wave 2; spawns in groups | **Bat** [`bat`] |
| E4 | Spitter (ranged keeper) | 8 HP (+1), speed 200, projectile 0.75, contact 0.6, from wave 4; stays away and fires | **Spore puff** [`spore_puff`] |
| E5 | Charger | 4 HP (+2.5), speed 400, 1 damage, wave 3; dashes every 2.5-3.5 s | **Boar** [`boar`] |
| E6 | Pursuer (accelerating) | 10 HP (+24), speed 150 rising to 600 each second, wave 11 | **Wolf** [`wolf`] |
| E7 | Bruiser | 20 HP (+11), speed 300, 2 damage, wave 8; charges every 2.5-3.5 s | **Ogre** [`armoured_ogre`] |
| E8 | Buffer | 20 HP (+3), speed 150, wave 16; keeps distance and buffs other enemies | **Ghost** [`ghost`] |
| E9 | Fly (circler, DLC-listed danger 1 on wiki) | 15 HP (+4), speed 325-375, projectile 1.0, contact 0.85, wave 4 at danger 1; orbits the player, may shoot when hit by ranged attacks | **Security drone** [`security_drone`] |
| E10 | Healer | 10 HP (+8), speed 400, danger 1 wave 7; heals nearby enemies | **Jellyfish** [`jellyfish`] |
| E11 | Looter (thief) | 5 HP (+30), speed 300-400, flees; drops a crate and 8 materials; from wave 3, 10% at 25 s then every 15 s | **Mimic** [`treasure_mimic`] |
| E12 | Helmet alien | 8 HP (+4), speed 225-275, 1 damage, wave 13 (danger 1 wave 10) | **Goblin** [`goblin`] |
| E13 | Fin alien | 12 HP (+2), speed 400, wave 15 (danger 1 wave 9) | **Fish walker** [`fish`] |
| E14 | Spawner | 10 HP (+1), speed 120, wave 14; spawns 3 junkies on death | **Spider queen** [`spider_queen`] |
| E15 | Junkie | 5 HP (+5), speed 350, projectile 1.0 and contact 1.0, wave 14; circles and shoots | **Imp** [`imp`] |
| E16 | Horned bruiser | 30 HP (+22), speed 300, 1 damage, wave 13 (danger 1 wave 8); charge every 2.5-3.5 s | **Yeti** [`yeti`] |
| E17 | Horned charger | 12 HP (+5), speed 425, wave 18 (danger 4 wave 5); charges | **Dusk beetle** [`giant_beetle`] |
| E18 | Slasher egg | 5 HP (+3), speed 0; hatches a slasher after 5 s unless killed; danger 1 wave 7 | new model: speckled egg pod |
| E19 | Slasher | 50 HP (+25), speed 250-300, slash 1.0, contact 1.15; keeps medium range and slashes; danger 1 wave 4 | **Scorpion** [`scorpion`] |
| E20 | Tentacle | 100 HP (+20), speed 175, V-shaped slash 1.0; keeps medium range; danger 3 wave 13 | **Sand worm** [`sand_worm`] |
| E21 | Lamprey (spawned by a shop item) | 30 HP (+15), speed 350, charges every 1.5 s, fires sideways | **Sewer gator** [`sewer_gator`] |
| E22 | Gobbler | 5 HP (+30), speed 300-400; eats materials to grow, mutating speed and health; 3% at 10 s from wave 1 | **Bog slime** [`slime`] |
| E23 | Elite: charger-shooter (rhino) | 750 HP, speed 250; charges and fires projectiles during the charge | **Stone golem** [`stone_golem`] |
| E24 | Elite: slasher (butcher) | 750 HP, speed 200; slashes around the player | **Haunted armour** [`haunted_armour`] |
| E25 | Elite: spawner-shooter (monk) | 700 HP, speed 350; spawns eggs and tentacles, shoots | **Wraith** [`wraith`] |
| E26 | Elite: charger (croc) | 750 HP, speed 350; charges, makes slash or projectile rings | **Wyrm** [`wyrm`] |
| E27 | Elite: area shooter (colossus) | 750 HP, speed 300; spawns projectiles across the area | **Mech walker** [`mech_walker`] |
| E28 | Elite: chase-slasher (mantis) | 750 HP, speed 250; chases, slashes, charges | **Knight** [`knight_enemy`] |
| E29 | Elite: slasher-summoner (mother) | 750 HP, speed 250; slashes and spawns fin aliens | **Orc brute** [`orc_brute`] |
| E30 | Elite: ring shooter (gargoyle) | 750 HP, speed 350; fires projectile circles and bursts | **Gargoyle** [`gargoyle`] |
| E31 | Boss A (dasher) | 29,250 HP (30,712 at danger 5), speed 300; contact 30, projectile 23; dashes and fires | **Ashwing** [`dragon_red`] |
| E32 | Boss B (area caller) | 29,250 HP, speed 200 (500 in its second mutation); drops projectile areas round the player | **Spider queen** variant: new model: huge hooded caster |
| E33 | Horde wave | many chasers at once, from waves 11-18 at danger 2+ | the same cast in bulk |
| E34 | Cursed variant (DLC) | any enemy with +25% damage, +15% speed, +150% health | tint and the same numbers |
| E35 | DLC underwater enemies, 23 regular, 9 elite, 2 boss | one fast low-health crowd with the same patterns (chaser, shooter, charger, tank) | not built; out of scope |
| E36 | Shop-spawned pet and structure helpers | item-made turrets, mines and pets that act on their own | **Turret** [`turret`], **hover mine** [`hover_mine`] |
| E37 | Merchant | there is none; the shop is a menu | menu only |

Behaviour patterns found (grouped, 14 of them): straight chaser, fast pack chaser, charger on a timer, accelerating chaser, ranged keeper, orbiter-shooter, thief that flees, healer, buffer, spawner on death, egg that hatches, mid-range slasher, grower that eats pickups, stationary target, elite with mutations on health or time, boss with two mutation stages.

## 6. Goals and achievements

- Win: survive to the end of wave 20 and defeat the boss (two at danger 5). Lose: health reaches 0. Endless mode is a bonus.
- Meta: unlock every character, weapon and item by progress goals; beat each danger level.

Achievement kinds in our words:
1. Finish a run on each danger level. 2. Win with each character. 3. Kill a number of enemies in one run and in total.
4. Collect a number of materials. 5. Hold a full set of six weapons. 6. Merge to a top tier weapon.
7. Win using only one weapon class. 8. Survive an elite wave. 9. Beat a boss under a time. 10. Take no damage for a whole wave.
11. Win with a stat at an extreme value. 12. Reach a high level. 13. Reroll many times in one shop. 14. Hold a legendary item.
15. Win with no weapons. 16. Survive past wave 20 in endless mode. 17. Heal a large amount in one run. 18. Dodge many hits.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Brotato", the potato characters and all 74 character names and their special rules | New small cast of our own "bean" or "pebble" folk, own names (new, `library/titles` brief for the building agent) |
| The weapon list (names, which weapon does what) and the item list | New weapon and item names; only kinds kept (blade, gun, turret, mine, orbiting) listed as building blocks |
| Enemy names and looks (aliens, tentacle, slasher, looter, gobbler) | Section 5 replacements by model |
| Boss names and looks | `dragon_red` and a new hooded caster |
| Arena art, music, sound | Our PS1 arena; our own `assets/sounds` |
| Exact stat names and icon set | Plain words like strength and speed may stay; icons new |

Not-allowed list for a building agent: no potato theme, no copied character, weapon or item names, no copied alien looks,
no copied item or recipe list, no copied music. Use the replacement kinds above.

## 8. Match against what we already have

Base: neither base fits. The walking sim has the camera (`cam.offset` straight above, no record uses it) but no enemies or
health. The block sandbox has creatures, health, hurt flash and bolts, but is first person and block-based. A top-down arena
shooter is a new base. Score is for the behaviour existing in any base, with a 50 cap when it only exists in the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed top-down arena camera | `cam.offset` straight above, never used | 40 | Set a record offset; no bounds logic needed for a fixed screen |
| M2 Closed rectangle arena | fixed level of boxes with a `start` | 40 | Boxes as walls; no enemies there |
| M3 Eight-direction steering with speed stat | walking sim `_move`, speed 4 m/s | 60 | World-relative WASD already fits top-down |
| M4 Auto-aim at nearest enemy | `Mobs::pick` (ray) | 10 | New nearest-target code |
| M5 Auto-fire | bow fires from a button | 10 | New: timer-driven shots |
| M6 Weapon slots (6) | one hotbar | 10 | New weapon list with timers |
| M7 Melee sweep hitting all in path | melee hits one creature | 20 | New swept shape |
| M8 Ranged projectiles | `bow.cpp` and creature bolts | 40 | Adapt arrows to enemy targets with a pierce count |
| M9 Weapon tiers and merging | none (tool tiers by item only) | 5 | New data and merge rule |
| M10 Weapon scaling by stats | `dmg` per item only | 5 | New stat formula |
| M11 Weapon tags | none | 0 | Data field |
| M12 Structures (turrets, mines) | `turret`, `hover_mine` models; no code | 10 | New placed helpers with AI |
| M13 Crit | none | 0 | Roll per hit |
| M14 Pierce and bounce | arrows stop at first creature | 15 | New |
| M15 Explosions | `area` attack shape and `breaks_blocks` | 50 | Reuse `area` shape for player-made blasts |
| M16 Burning | `burns_in_daylight` on creatures | 30 | New damage-over-time and spread |
| M17 Knockback | creature knockback 5 m/s | 70 | Tune per weapon |
| M18 Life steal | none | 0 | Roll per hit |
| M19 Armor and dodge | armour points take 4% each | 55 | Change formula, add dodge roll |
| M20 Max HP and regen | health 20, hunger-based heal | 40 | New regen stat |
| M21 Materials as pickup money and XP | xp orbs from kills | 45 | Orb drop exists; add currency use |
| M22 Harvesting | none | 0 | End-of-wave grant |
| M23 XP and levels | `add_xp, level` (10 + 5L formula) | 60 | Replace the formula; add upgrade pick |
| M24 Level-up four-choice screen | trade list screen | 35 | New screen and random draw |
| M25 Shop of four offers, lock, reroll, price rules | trade list from `village.json` | 30 | New offers draw, reroll counter, lock |
| M26 Recycle | none | 0 | Refund rule |
| M27 Item stat effects (208 kinds) | `items.json` has fixed kinds | 10 | Large data job on a new stat engine |
| M28 Consumables fruit and crate | `drops` item with heal on eat | 55 | Pick up from floor heals |
| M29 Luck | none | 0 | Multiplier on drops |
| M30 Timed waves 20 | day length only | 15 | New wave director |
| M31 Spawn at edge with markers | `_try_spawn` rings at 16-32 m | 30 | New edge spawner and tell |
| M32 Elite and horde waves | none | 10 | Wave table |
| M33 Boss wave win | boss code, dragon | 40 | Win on boss death |
| M34 Danger levels | none | 5 | Multipliers table |
| M35 Endless mode | none | 5 | Rule: continue after win |
| M36 Character picks with modifiers | streamer presets only | 10 | New data table |
| M37 Unlock progress | `achievements.json` per prompt | 40 | Extend tallies |
| M38 Curse (DLC) | none | 0 | Skip first |
| M39 HUD bars, timer, counters | sandbox hearts and bars | 40 | Add timer and counter |
| M40 Hit sound and pickup sound set | 54 sound ids | 85 | Sound data exists |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Stationary tree target | `static` motion set | 40 | Drop table; no behaviour needed |
| E2 Straight chaser | `hostile` | 60 | Walk-at-player exists; contact damage per touch |
| E3 Fast pack chaser | hostile plus groups [min, max] | 65 | Speed and group data |
| E4 Ranged keeper | `ranged` (6-11 m keep) | 70 | Retune range and reload |
| E5 Charger on timer | data attack `slam`/dash-like windup | 40 | New dash move |
| E6 Accelerating chaser | none | 15 | New speed ramp |
| E7 Bruiser | hostile heavy | 55 | Charge as E5 |
| E8 Buffer | none | 0 | New aura |
| E9 Orbiter-shooter | none; `ranged` only | 30 | New circle steering |
| E10 Healer | none | 0 | New heal aura |
| E11 Fleeing thief | passive flee when hit | 45 | Flee always and carry loot |
| E12 Helmet chaser | hostile | 60 | Data |
| E13 Fin chaser | hostile | 60 | Data |
| E14 Spawner on death | none | 5 | New spawn on death |
| E15 Junkie | `ranged` | 50 | New orbit |
| E16 Horned bruiser | hostile, E5 | 50 | Data plus dash |
| E17 Horned charger | hostile, E5 | 50 | Data plus dash |
| E18 Hatching egg | none | 5 | Timer hatch |
| E19 Mid-range slasher | `attacks` target shape | 45 | Keep distance and slash cone |
| E20 V-slash tentacle | `attacks` | 40 | New cone shape |
| E21 Lamprey | none | 30 | Dash and side shots |
| E22 Gobbler grower | `takes_blocks` | 15 | Eats pickups, grows |
| E23-E30 Eight elites | boss code `_boss` | 30 | Mutations on health or time are new |
| E31-E32 Bosses | `_boss`, dragon | 35 | Phases and rings new |
| E33 Horde wave | spawn groups, caps 12 | 25 | Caps far too low for a crowd |
| E34 Cursed variant | none | 0 | Skip |
| E35 DLC enemies | none | 0 | Skip |
| E36 Pets and structures | pets follow and fight | 45 | Reuse `_pet` for follower items |
| E37 Merchant | none (menu) | 100 | Menu only |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One fixed arena | fixed level record | 40 | Walls from boxes |
| F2 Trees inside arena | props on records | 70 | Place `mushroom_big` |
| F3 Twenty-wave run with shop gaps | menu and loading screen | 10 | New run state machine |
| F4 Between-wave shop screen | sandbox screens | 30 | New screen |
| F5 Four danger ladder | none | 5 | Data |
| F6 Character select | none | 5 | New menu |
| F7 Win and lose screens | KNOCKED OUT and LEVEL CLEAR | 50 | Reuse the text label |
| F8 Auto-player | sandbox bot, walking bot | 10 | Needs top-down kiting and shop logic |
| F9 Achievements | `achievements.cpp` | 60 | New tallies |
| F10 Endless mode | none | 5 | |

Counts: mechanics 40, AI things 37, features 10, total 87. Rows at 80 or more: 2 of 87 (about 2%): M40 and E37.

## 9. To build (everything under 80)

Code, in order of what each unblocks:
1. **Top-down arena shooter base**: arena camera, wall box, steering, hurt and death; lifts M1-M3, M20, F1, F2, F7 (40-60 to 80).
2. **Auto-aim and weapon engine**: nearest target, timers, slots, melee sweep, pierce/bounce, crit; lifts M4-M8, M13, M14 (0-40 to 80).
3. **Stat engine**: Max HP, regen, life steal, damage kinds, attack speed, armor, dodge, luck, harvesting; lifts M10, M18-M20, M22, M29.
4. **Wave director**: timers, edge spawning with tells, caps in the hundreds, elite, horde and boss waves, danger table; lifts M30-M35, E33.
5. **Currency, XP, level-up and shop**: materials, four-offer shop, lock, reroll, merge, recycle; lifts M9, M21-M27, F3, F4.
6. **Enemy moves**: dash on timer, accelerate, orbit-and-shoot, flee, heal aura, buff aura, spawn on death, hatch, grow; lifts E5-E22.
7. **Elite and boss mutations**; lifts E23-E32.
8. **Structures and pet helpers**; lifts M12, E36.
9. **Characters and unlocks**: data and progress tallies; lifts M36, M37, F6, F9.
10. **Auto-player for top-down play**; lifts F8.

Model and art: new egg pod (E18), new hooded caster boss (E32), arena floor texture, material orb, item and weapon icons (all 208 items need icons or a text-only list), a cast of 5 playable small characters.
picture wanted: one overhead mock of the arena with crowd, floor materials and HUD, to set sizes at the 276 x 191 picture.

## 10. Not verified

- Looked up on the spellsandguns Brotato wiki and Wikipedia: enemy table (base game, elites, bosses, DLC names and stats), stats and caps, waves and durations, shop rules, danger levels, experience formula, consumables, upgrades, item count, weapon tiers and slots, character count.
- Still from memory: arena size, run length in minutes, pickup range and material pickup rules, whether a mid-wave run can be resumed, wave-edge spawn markers, base character starting stats, base XP per kill, per-weapon cooldown for most weapons, per-enemy damage growth per wave for regular enemies beyond what the table lists, enemy count per wave, exact merge cost rule, and the count of ranged weapons and the total weapon count (the page was cut).
- The Jungle DLC page was marked "to be decided" on the wiki; not covered.
- From our project: `WHAT_WE_HAVE.md` only; no code opened. Scores of 80 or more are rare because no base matches.
- Owner decision flag: the "everything is auto-fired" feel is the game's signature; mechanics kept, look changed.
- Edition: base game (2023 release) numbers; the October 2024 DLC adds co-op, Curse and new waves, listed only where noted.
