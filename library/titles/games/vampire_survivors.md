# Breakdown: Vampire Survivors (2022 full release, single player, base game plus its stated updates)

Facts looked up on Wikipedia (release dates, run lengths, slots, chest sizes, Reaper) and by web-search summaries; the weapon, item, character, stage and enemy counts and all enemy numbers could not be reached on a checked wiki (the fan wiki refused or 404ed) and are marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened. No card, weapon, character or stage list is recorded: only kinds of building blocks.

## 1. Core idea

You move one small hero round a flat map with nothing but a direction input. Weapons fire by themselves on timers. Waves of enemies grow thicker every minute and you kill them to drop gems; gems fill a bar, each full bar offers a choice of 3 or 4 upgrades. Weapons and passive items fill six slots each, and a weapon at max level plus the right passive can evolve in a chest into a screen-clearing form. At the time limit a death figure arrives that cannot be killed. What cannot be removed: auto-fire, move-only control, a thickening swarm, pick-one-of-three level ups, the weapon + passive pairing that evolves, chests, and a run that ends at death or at the limit.

## 2. Mechanics

### Camera and view
- **Top-down 2D**: fixed camera follows the hero; the map is a flat scrolling field (some stages wrap round and have no edges, others are bounded) (memory).
- **Controls**: eight-direction move; one pause; no aiming. Mobile and pad ports exist (Wikipedia gives the port dates: Xbox Nov 2022, mobile Dec 2022, Switch Aug 2023, PS Aug 2024).

### Movement
- **Move speed**: a stat the hero and passives change; all heroes move at about the same base speed (memory).
- **Walls and bounds**: stages are open; some have walls, rivers or a bounded box (memory).
- **Facing**: the hero turns to the last move direction; many weapons fire "forward" along it.

### Combat
- **Auto-fire weapons**: each weapon has a cooldown, an area, a damage, an amount of projectiles, a duration and a speed; all upgraded by level. Wikipedia: six weapon slots.
- **Weapon aim patterns**: forward along facing; at the nearest enemy; at a random enemy; in a ring round the hero; a returning arc; a zone laid down under the hero; a orbit that stays round the hero; a bouncing shot; a piercing line; a screen-wide pulse (memory).
- **Weapon levels**: levels 1 to 8 per weapon, each level a small change from a table (memory).
- **Evolution**: a max-level weapon plus its paired passive or other item, opened from a chest, becomes one stronger form. Wikipedia: one ultimate form for most weapons.
- **Union / combo forms**: a few weapon pairs merge into one (memory).
- **Passive items**: six passive slots (Wikipedia). They raise stats: damage, cooldown, area, speed, duration, amount, health, regen, armour, move speed, magnet range, luck, growth (xp), greed (gold), curse (harder enemies), revival.
- **Armour**: flat damage taken is cut by the armour number, never below 1 (memory).
- **Contact damage**: enemies hurt only by touching; hero has a short hit pause (memory).
- **Damage numbers**: floating numbers on hit; enemies flash and knock back a little (memory).
- **Revival**: a stat that grants a number of extra lives per run (memory).
- **Banish, skip, reroll**: spend a limited token to remove a choice, skip the level up, or redraw the 3-4 options (memory).

### Resources and crafting
- **Experience gems**: dropped by kills in tiers (small, medium, large); walking over them (or the magnet) collects them.
- **Level up**: a full bar pauses the game and shows 3 or 4 choices of new or upgraded weapons and passives (Wikipedia: 3 or 4).
- **Chests**: dropped by elites and bosses; open for 1, 3 or 5 random items, the last two allow evolutions (Wikipedia: 1, 3 or 5 items).
- **Gold**: coins drop during a run; kept after the run to buy permanent starting bonuses (memory).
- **Floor pickups**: heal food, magnet pulling all gems, a bomb-like screen clear, a treasure map, a timer freeze, gold bags (memory).
- **Meta shop**: a power-up list bought with gold giving small permanent stat bonuses, each with ranks, and a refund (memory).
- **Unlocks**: characters, stages, weapons and extra rule cards unlocked by achievements and conditions (memory).
- **Arcana cards**: a second rule layer; a pick of one at set times and from purple chests that changes weapon behaviour or stats (memory; the Castlevania wiki summary calls them passive abilities given at the start and from purple chests).

### World rules
- **Spawn waves**: a schedule per minute of enemy kinds and counts; the spawn ring sits just off screen; numbers swell every minute, with a boss minute marked (memory).
- **Time limit**: Wikipedia: stages are 15, 20 or 30 minutes, a soft limit. At the limit one death figure arrives, and one more each minute after it.
- **Death figure**: fast, cannot be killed by normal damage (a special item removes it), kills at one touch (memory).
- **Stage extras**: stage hazards (lightning strikes, light sources holding items, moving platforms, a river current) (memory).
- **Light sources**: breakable lamps hold floor pickups (memory).
- **Hidden items**: some stages hide secret pickups or characters (memory).
- **Challenge rules**: a hurry mode (faster everything), a hyper mode, an endless mode, an inverse mode with mirrored layout (memory).

### Survival and time
- **Health**: one bar; at 0 you die unless a revival remains; health regenerates slowly by a stat.
- **Run clock**: shown top middle; the whole game is the clock.

### Saving and UI
- **HUD**: health bar under the hero, xp bar along the top, level number, gold, kill count, clock, weapon and passive icon strips at the corner.
- **Pause menu** with stats and weapon list; **end-of-run summary** with kills, gold and damage per weapon; **saving**: after a run, to one profile (memory).

## 3. Themes and features

- A dark gothic comedy tone: a haunted castle and graveyard, with silly cartoonish monsters and pixel art in an old 16-bit style.
- Many stages with different themes (library, forest, tower, mines, factory, rooftop, sea, snow, and others) (memory), each with its own enemy set, gold rate and rule.
- Large roster of heroes, each starting with a weapon and a small perk or flaw (memory).
- Extra story-style adventures and cross-over expansions sold later (the Castlevania wiki summary names one expanded in October 2025); not carried.
- Modes: normal run, endless, hyper, hurry, a co-op mode for up to four on one screen (memory), and a card variant spin-off Vampire Crawlers (Wikipedia: April 2026, separate game, not carried).
- Tone of play: power fantasy built from a fragile start; the screen ends full of effects.

## 4. Level layout and count

- **Count**: about 15 base stages plus more in DLC (memory; Wikipedia says only that an update added a snow stage). We target 6 stages of our own.
- **Layout style**: one single open arena per stage, no rooms to clear and no goal object. Three kinds: wrap-round endless field; bounded box with walls; a long strip or river with moving parts.
- **Size**: roughly 3 to 10 screens across, props scatter on a jittered grid (memory).
- **Pacing**: one stage is one 15, 20 or 30 minute run (Wikipedia). Difficulty is the wave schedule, not the map.
- **Order and gates**: first stage open; the others unlock by reaching a time, killing a boss, owning a weapon, or a hidden condition (memory). Our rule: each stage unlocks by surviving the previous stage's limit.
- **Run length**: 15 to 30 minutes, then optional play past the limit while one more death figure arrives each minute.
- Never copied: the real maps, their hazards in exact place, and their unlock conditions.

## 5. Everything with AI

All enemies share one rule: walk straight at the hero (no path finding), pushing each other apart, hurt by touch (memory). Health classes: light = 1-3 hits, medium = 5-15, heavy = 30+, boss = a long bar. Counts are huge, so the roster is grouped by behaviour pattern (23 patterns). The rows give our replacement as a kind, shape and name; none resembles the original's creature. Because our base has no swarm AI, "model" is the existing finished model; motion sets are in brackets in WHAT_WE_HAVE.

| # | In the original (pattern) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Slow basic walkers (zombie-type) | Walk straight at the hero at about slow speed, touch = small damage, 1 hit to die, spawn in thick ring from minute 1 (memory) | **Capling** [`mushroom_walker`] |
| E2 | Fast bats and flyers | Fly straight, faster than the hero, swoop by in lines, light health, come in flocks | **Dart moth** [`bat`] |
| E3 | Ghosts that pass through everything | Drift through walls, constant slow speed, never block, medium health | **Pale drift** [`ghost`] |
| E4 | Skeletons | Walk straight, medium speed, medium health, some throw bones in an arc | **Rattlewire** [`skeleton_warrior`] |
| E5 | Medusa heads and sine-wave flyers | Fly across the screen in a sine path, hit on touch, spawn in waves from the side | **Wobble jelly** [`jellyfish`] |
| E6 | Mud men and tanky bruisers | Slow, heavy health, drop a gem and sometimes a floor pickup | **Stone golem** [`stone_golem`] |
| E7 | Elite mini-bosses carrying a chest | Bigger, faster, much health, drop a chest on death; announced by a marker | **Mossback** [`orc_brute`] |
| E8 | Pack runners (wolves, dogs) | Move in packs of 5-12 at once, fast, light health | **Gristle runner** [`alien_crawler`] |
| E9 | Ranged shooters | Stop at 6-10 m and fire a slow bolt, then move again; light health | **Ledge goblin** [`goblin`] |
| E10 | Swarm waves in a ring | A full ring of enemies spawns around the hero and walks inward at one time (the "ring" event) | **Sting cloud** [`wasp_swarm`] |
| E11 | Wall waves | A straight line of enemies sweeps across the screen with a gap in it, killing nothing but touching | **Rolling hulks** [`wheel_sentry`, retinted] |
| E12 | Exploding enemies | Run at the hero and burst in an area on death or on touch | **Pop puff** [`spore_puff`] |
| E13 | Splitters | Die into 2-3 smaller copies | **Bog slime** [`slime`] |
| E14 | Healer or aura enemies | Boost health or speed of others near them | **Kindle wisp** [`fire_sprite`] |
| E15 | Teleporting enemies | Blink next to the hero every few seconds | **Hushveil** [`wraith`] |
| E16 | Burrowers and ambushers | Pop up under the hero after a ground tell | **Rafter spider** [`spider`] |
| E17 | Flee-then-return gold carriers | Run away from the hero, drop gold, never touch | **Glintshell** (new model: tiny hermit crab in a glittering shell) |
| E18 | Plant-type stationary enemies | Do not move; hurt only in reach; bait for kills | **Chomp bulb** [`carnivorous_plant`] |
| E19 | Boss: large single | Huge health, slow, a ranged fan of bolts every few seconds, arrives at set minute | **Spider queen** [`spider_queen`] |
| E20 | Boss: charger | Telegraphed straight rush, then a pause | **Dune ox** (new model: heavy horned plains beast) |
| E21 | Boss: swarm summoner | Spawns enemy waves while alive, shielded by them | **Wyrm** [`wyrm`] |
| E22 | Boss: arena drifter (lights out) | Stage-wide dark with the boss moving as a lamp-carrier | **Armoured ogre** [`armoured_ogre`] |
| E23 | The death figure (time-limit boss) | At the limit: arrives, cannot be hurt by normal weapons, one touch kills, speed above the hero's, one extra every minute after the limit (Wikipedia) | **The Hourglass Warden** (new model: tall faceless hooded figure holding a sand clock) |

Rules for the growth of strength: enemy health multiplies with time and with the curse stat (memory). Spawn rule: one budget per minute, split across kinds listed per stage (memory). Drops: gems by tier; elites and bosses drop chests (Wikipedia chest sizes).

No ally, merchant or player-AI exists in the original; there is no multiplayer opponent. In the co-op mode (not carried) other players would be AI: follow the lead player at 3-5 m and use the same auto-fire.

## 6. Goals and achievements

Goal: survive until the limit and past it; kill count, gold and time are the score. Lose when health reaches 0 with no revival, or when the death figure touches you. Win condition: reach the limit alive and then (optional) kill the final boss of a stage.

Achievement kinds:
1. Survive a first minute.
2. Reach the stage limit.
3. Reach level 20 / 50 / 80.
4. Kill 1,000 / 10,000 enemies in one run.
5. Evolve a first weapon.
6. Evolve every weapon of a kind.
7. Fill all six weapon slots with evolved forms.
8. Open a chest with five items.
9. Beat a mid-run boss.
10. Survive the death figure for one minute.
11. Win with a hero that starts with no weapon.
12. Finish a run with no passives.
13. Hold maximum gold.
14. Unlock every stage.
15. Collect a floor pickup of each kind.
16. Use banish or reroll tokens until none are left.
17. Survive a ring event with no damage.
18. Reach the end of an endless mode run.
19. Beat a stage without picking up an item.
20. Finish with a revival used.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Vampire Survivors", "Poncle", and the vampire/castle setting | New name and setting from the record; genre font from `library/prompts.json` |
| Every hero, name, look and starting weapon | Our heroes from finished bodies (`s_*`, `h_*`; never a streamer preset) with our own names |
| Every weapon and passive name and the full list; weapon/passive pairs for evolutions | Our own list generated from the aim patterns and stat kinds in section 2; new pairings |
| Stage names, layouts, hazards in place, unlock conditions | Our stage types in section 4 |
| Enemy and boss names and pixel art | Replacements in section 5 |
| The death figure (the Reaper) | The Hourglass Warden (new model) |
| Music and sound | `sounds.json` ids; two new loops |
| Arcana names and effects | Our rule cards by kind |
| DLC story content and cross-over characters (licensed) | Dropped |

Not-allowed list for a building agent:
- the name Vampire Survivors, Poncle, any hero, weapon, passive, arcana, stage, enemy or boss name;
- the real weapon/passive evolution pairs, stage maps, spawn schedules, hero stat sheets;
- any licensed cross-over character, art or music.

## 8. Match against what we already have

Base: neither base fits well. Closest is the walking sim for the top-down camera idea (`cam.offset` straight above; no record uses it) and the block sandbox for combat. WHAT_WE_HAVE section 0: no combat in the walking sim, no enemies that chase; sandbox combat is first person only. Auto-fire swarm combat, a screen full of enemies and instant effects (no particle system) all need new code.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down camera | `cam.offset` above the body (`main.cpp camera`) | 40 | Straight-down offset; walking sim only |
| M2 Eight-direction move | walking sim `_move` | 70 | WASD is world-relative, which suits this |
| M3 Pause | pause menu in both bases | 80 | Works |
| M4 Auto-fire weapon timers | sandbox bow `bow.cpp` (timed shot, projectile) | 20 | Timer-driven fire without input |
| M5 Weapon aim patterns | `creatures.cpp _shoot` bolts, `bow.cpp` | 15 | New: ring, orbit, bounce, pierce, zone |
| M6 Weapon levels | tool `uses` / items.json fields | 10 | Level table data |
| M7 Evolution and pairing | none | 0 | Data rule + chest check |
| M8 Passive stat items | armour points only (`survival.cpp`) | 10 | Stat sheet with 12 stats |
| M9 Armour as flat cut | armour 4% per point | 30 | Change to flat |
| M10 Hero health, revival | 20 hearts (`survival.cpp`) | 40 | One bar, extra lives |
| M11 Contact damage with hit pause | creature hit once a second within 1.7 m | 60 | Almost the same rule |
| M12 XP gems and magnet | xp orbs from kills (`survival.cpp add_xp`) | 45 | Tiers of gems; magnet radius stat |
| M13 Level up choose 3 or 4 | xp levels exist; no choice screen | 20 | New choice screen on cursor stack |
| M14 Chests with 1, 3, 5 items | chests 27 slots (`sandbox_world.cpp`) | 20 | New open-and-roll chest |
| M15 Gold and meta shop | none | 5 | New save and screen |
| M16 Floor pickups | pickups in walking sim, sandbox drops | 45 | Heal, magnet, screen clear are new effects |
| M17 Spawn waves by minute | `_try_spawn` pool, caps 12 wild | 20 | New budget schedule; cap raised to hundreds |
| M18 Time limit and death figure | none | 5 | Timer and unkillable chaser |
| M19 Stage hazards | lava `harms` block | 20 | New moving hazards |
| M20 Banish, skip, reroll | none | 0 | Counters on the choice screen |
| M21 Arcana cards | none | 0 | Data rules |
| M22 Unlocks | achievements data list | 35 | Unlock conditions |
| M23 Damage numbers and flash | hurt flash only | 15 | 2D text pop-ups (`hud.cpp`) |
| M24 Run summary | none | 10 | End screen |
| M25 Endless wrap-round map | `worldgen.cpp` endless chunks | 60 | Flat variant of the endless ground |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Slow walkers | hostile `_think` walks to 1.1 m | 50 | Same rule; no 16 m limit, thousands count |
| E2 Fast flyers | `wasp_swarm` flyer set; only the dragon flies | 25 | Free flight with no gravity |
| E3 Wall-passing ghosts | none (no wall pass) | 15 | Ignore collisions flag |
| E4 Skeleton shooters | ranged `_shoot` | 55 | Data attack |
| E5 Sine flyers | none | 10 | Path function |
| E6 Heavy bruisers | high-health creature | 60 | Data change |
| E7 Elite with chest | `drops` | 40 | Drop a chest |
| E8 Packs | packs for `shadow_hound` (group spawn) | 55 | Group spawn data |
| E9 Ranged shooter | ranged keeps 6-11 m | 70 | Same |
| E10 Ring spawn | none | 5 | Ring event |
| E11 Wall wave | none | 5 | Line event |
| E12 Exploder | `boomer` area attack (not to be reused as model) | 65 | Rule exists; new model |
| E13 Splitter | none | 5 | Spawn on death |
| E14 Aura | none | 5 | Buff radius |
| E15 Teleporter | teleport `when` far | 75 | Data |
| E16 Burrower | none | 5 | Ground tell |
| E17 Fleeing carrier | passive flee at 2.2x | 60 | Flee forever |
| E18 Stationary plant | `carnivorous_plant` static | 55 | No movement |
| E19-E22 Bosses | boss code `_boss` (slam, volley), nothing uses it | 40 | Add one-per-minute and charger |
| E23 Death figure | none | 5 | Unkillable chaser |
| E24 Many models | finished models in section "creature models" | 85 | All replacements exist except 3 |
| E25 Auto-player for this game | bots only walk and fight in the sandbox | 10 | New bot: dodge and pick |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One flat open arena | `worldgen.cpp` | 55 | Flat ground with no props blocking |
| F2 Six stages | `next` chain of records | 40 | Records per stage |
| F3 Many projectiles on screen | bolts, arrows one at a time | 10 | Pooled projectile system |
| F4 Particles and screen clears | `_puff` only | 5 | New effect pool |
| F5 TV picture fit | 276 x 191 | 30 | Hundreds of enemies must read at this size |
| F6 HUD bars and icon strips | sandbox HUD bars (`hud.cpp`) | 50 | New strips |
| F7 Sound | 54 sounds | 65 | Reuse |
| F8 Achievements | `achievements.cpp` | 55 | New counters |
| F9 Saving the profile | sandbox save only | 20 | New file |
| F10 Co-op | none | 0 | Dropped |

Counts: mechanics 25 + AI 25 + features 10 = 60 rows. At 80 or more: 2 of 60 (3%): M3 pause and E24 (the models row, a model score not a mechanic).

## 9. To build (everything under 80)

### Code
1. Top-down swarm combat base (flat arena, hundreds of enemies, pooled projectiles, auto-fire timers, contact damage): lifts M1, M2, M4, M5, M11, M17, E1, E2, E8, F1, F3.
2. Level-up choice screen with the weapon + passive data, evolution and chests: M6, M7, M8, M13, M14, M20, M21.
3. Enemy pattern set (free flight, wall-pass, sine, splitter, ring/line events, aura, burrow): E2-E5, E10-E16, E19-E23.
4. Time limit, death figure and stage hazards: M18, M19, E23.
5. Gold, meta shop, unlocks, summary, save: M15, M22, M24, F9.
6. HUD strips, damage numbers, effects pool: M23, F4, F6.
7. Bot that dodges and chooses upgrades: E25.

### Model / art
- New models: Glintshell, Dune ox, Hourglass Warden.
- Gem tiers, chest, floor pickups, weapon effect sprites.
- picture wanted: a mock of the 276 x 191 screen with 100 small enemies, to settle readability.
- Two new music loops.

## 10. Not verified

- Looked up: Wikipedia Vampire Survivors (release Oct 20 2022 full; ports; run lengths 15/20/30; six weapon and six passive slots; level up 3 or 4; chests 1/3/5; death figure at the limit plus one a minute; a snow stage added; spin-off April 2026). A web-search summary gave the Arcana description.
- Still from memory: stage and weapon, passive and hero counts, weapon levels 1-8, armour rule, revival, banish/skip/reroll, enemy behaviours and speeds, spawn schedules, gold shop, modes, co-op, stage hazards, unlock conditions, floor pickup kinds, meta shop. Fan wikis (including the one on wiki.gg) were not reachable; the fandom wiki refuses.
- Scores are from WHAT_WE_HAVE only; no project code was opened.
- Flag for the owner: the death figure is the game's trademark (the Reaper): mechanics kept, new look and name.
