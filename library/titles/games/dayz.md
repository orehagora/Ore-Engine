# Breakdown: DayZ (standalone, full release 2018; single player, other survivors are AI)

Facts came from Wikipedia (release, maps, scores), the community DayZ modding wiki on github.io (infected AI
modifiers, ranges, damage conversions), the guildorder wiki (survival mechanics, map sizes), gamepressure.com (infected
stages and drop chance) and web-search summaries (character stats, animals). Edition: the standalone game on its
first map only; later maps (a forest map, a cold archipelago, a desert map) and expansions are not covered.
The infected AI page is the modding wiki of the current engine and may differ from 2018 values.

## 1. Core idea

A cold, slow, first-person survival game on a big map: you wake on a beach with nothing, scavenge buildings for
clothes, food, water, medicine and weapons, avoid or fight infected people, keep a handful of body meters alive, and
decide what to do about the other survivors you meet, who can help or kill you. One life: death wipes you.
What cannot be removed: permanent death with a fresh start, a hunger/thirst/cold/blood/illness set of meters that you
must feed constantly, looted gear that you carry on your body and in your bags, noise and sight deciding whether
infected notice you, and wary meetings with strangers.

## 2. Mechanics

### Camera and view
- **First person and third person**: both exist (servers can force first person). Eye height, head lean and free
  look with the head separate from the body are in the game (memory).
- **Stances (crouch)**: stand, crouch, prone; sprint; stance changes the noise and sight of the character.

### Movement
- **Walk, jog, sprint**: three speeds (numbers memory); sprint drains stamina; a loaded or injured player is slower.
- **Vault and climb**: step over low walls, climb ladders, hop onto small ledges.
- **Falls (new mechanic)**: a long drop breaks legs and can kill (limits memory).
- **Swim (swimming)**: shallow wading; deep water is shallow-only in practice (memory).

### Combat
- **Melee (melee attacks)**: fists, knives, axes, bats; light and heavy swing; a block raises a guard; a hit on a head or leg does
  more; blocked light attacks against infected do no real damage.
- **Firearms (shooting)**: realistic ballistics (drop and travel time), recoil, jams, weapon condition, magazines, attachments,
  and ammo kinds; bolt rifles, shotguns, pistols, assault rifles. The exact list of guns and numbers is memory.
- **Bows and crossbows (projectiles)**: a quiet weapon with retrievable arrows.
- **Hit zones (new mechanic)**: damage goes to a body zone; a headshot kills far faster; for infected the zone weights are torso 65, arms
  and legs 50 each, head 2.
- **Shock and unconscious (downed)**: hits build shock; at the limit you fall unconscious and wake after some time;
  epinephrine revives.
- **Bleeding and injuries (status effects)**: each wound bleeds separately; rags and bandages stop it; broken legs need a splint
  and slow you; sprains and cuts also exist.

### Survival and body
- **Health (health bar)**: 0 to 100, start 100 (a community wiki table); regenerates slowly when fed, watered and warm.
- **Blood (new mechanic)**: 0 to 5,000, start 5,000; bleeding drains it; low blood blurs vision, then kills; regenerates slowly or by
  a saline bag, or a matching blood bag.
- **Shock (new mechanic)**: 0 to 100, start 100; unconscious when it reaches zero.
- **Energy (hunger)**: a start of 600 and a maximum of 5,000 on one wiki page, 1,000 on another (sources disagree);
  drains with time, faster when sprinting or carrying a lot; at zero health drops.
- **Water (thirst)**: start value from memory (about 1,800 on a doc); drains likewise.
- **Temperature**: a heat buffer, not degrees; wet clothes, wind, night and cold drain it; dry layers, shelter and fire
  restore it; heavy clothing plus sprinting overheats and raises thirst.
- **Wetness (new mechanic)**: rain and swimming soak clothing and cool you.
- **Vomiting (new mechanic)**: eating or drinking above full wastes it.
- **Illness (status effects)**: cholera (dirty water), salmonella (raw meat), food poisoning (rotten food), a cold or flu (cold and
  wet), and wound infection (dirty bandages); cures are tetracycline, charcoal tablets and warmth.
- **Stomach and food (hunger)**: foods have energy and water; some spoil; cooking is possible.
- **Sleep**: not part of the base game (memory).

### Items, crafting, bases
- **Inventory**: items occupy a grid in clothes, vest, backpack and hands; weight and slot size limit what you carry.
- **Clothing (equipment slots)**: layers give warmth and storage; condition wears and can be repaired with a kit.
- **Crafting**: bandages from rags, fire from sticks and bark, a fireplace, a bow, a splint, a sharpened stick, gear
  repairs, cooking, a fishing rod, a trap.
- **Fishing and hunting**: catch fish; kill and gut animals for meat and hides.
- **Farming**: plant seeds in a garden plot (memory).
- **Base building**: a flag pole and wooden or metal walls, gates and fences; code locks; a tent for storage. Placement
  rules are memory.
- **Vehicles (driving)**: cars and trucks that need a set of parts (wheels, battery, spark plug, radiator filled, fuel) before
  they run; also boats and one helicopter in the full game (memory); a car can be wrecked.
- **Loot (chests with loot)**: a central economy places items in buildings on a timer; loot respawns; higher tiers sit at military sites.
- **Random events**: gas zones, helicopter crash sites with loot and extra infected; toxic areas deal 3 damage per
  tick to unprotected players (modding wiki).
- **Servers (new mechanic)**: many players on one server; here replaced by AI survivors.

### UI and saving
- **No HUD (new mechanic)** by default; status shows as icons and a character panel; no map unless you carry a paper map; no
  minimap; a compass item.
- **Saving (save and load)**: the world and character persist on the server; death ends the character.

## 3. Themes and features

- Post-outbreak eastern-Europe-like countryside: forests, villages, farms, a coast, an airfield and military bases.
- Grim, quiet, low-music tone; ambient wind, distant gunshots; scarcity drives all tension.
- Survival sim of meters and tools; no quests, no story; players make the story.
- Trust and betrayal with other survivors; robbery, kindness, base raids.
- Hunting, fishing, cooking and gardening for long-term life.
- Mid-game gear races for military loot; a late-game of base building and vehicles.

## 4. Level layout and count

- **One huge open map**: about 225 km2 (one wiki; another says about 230 km2; a third tool gives 15,360 m by 15,360 m
  with about 218 locations and 11,678 loot buildings; the last two from web-search summaries). Terrain: rolling hills,
  forests, a long south and east coast, many villages, a few big towns on the coast, two inland towns, three military
  sites (a big airfield in the northwest, a smaller airfield in the northeast, a base in the far north).
- **Layout rules**: roads link towns; towns have mixed civilian buildings; military and industrial buildings give better
  loot; wild forests and mountains between; no loading screens; no levels or gates.
- **Spawn**: new characters appear on the coast with almost nothing; the first need is water and food, the second
  is clothes, then a weapon.
- **Counts**: 1 map in the base design; 3 military sites; about 218 map locations (web search).
- **Run length**: a life lasts minutes to many hours; there is no end.
**Units in play order** (the original's own units; sources in section 10). The game has one open map; the rows are its kinds of place in the order a fresh character moves through them:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Coast spawn: a shore strip with small fishing villages | a few km of coast (memory) | 20-40 minutes (memory) | first water and food, rags and bandages, the first civilian infected, stances and noise |
| 2 | The big coastal towns | 3-4 towns (memory) | 1-2 hours (memory) | dense infected, police infected, the first guns, illness from dirty water |
| 3 | Inland villages, farms and forests | most of the map | hours (memory) | hunting and gutting, wolves, bears, deer, fire and cooking, the cold |
| 4 | The three military sites | 3 sites (checked above) | 1-3 hours each (memory) | soldier and officer infected, better guns, bandit bots |
| 5 | Long life anywhere: bases and vehicles | the whole map | open-ended | base building, car parts, random events |

**Unit 1 for our build**: unit 1, the coast spawn: one shore strip about 1 km long with one small fishing village of 8-12 enterable houses, about 30-45 minutes.

- Our map: one invented coastal region about 15 km square cut down for our engine, with 1 coast, 3 big towns, 1 airfield
  and 1 northern base, many hamlets; no real map copied.

## 5. Everything with AI

Health classes for infected: light dies in 2 to 4 hits, medium 5 to 8, heavy 9 or more (numbers memory; patch notes say
health was rebalanced by tier in a later patch, values not found).

### Infected and animals

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Civilian infected (walkers; most common) | Five mind states: calm, disturbed, alerted, chase, fight; wander near their spawn; notice you by sight (modifiers: running 1.0, walking 0.66, idle 0.3; standing 1.5, crouched 0.6, prone 0.15) and by noise (sprint 1.0, run 0.8, crouch-run 0.6, walk 0.4, still 0; boots 0.85, sneakers 0.6, barefoot 0.45; rain lowers it); can sense you indoors but lose interest over time; four speeds (still, walk, run, sprint); chase attacks have 2 variants at about 2.4 m reach, 20 degree cone; close fight attacks have 10 variants at 1.4 to 1.7 m reach, 30 degree cone, 0.1 to 0.6 s cooldowns; melee blocked inside 60 degrees; leg damage above 74 cripples into a crawler; they can hit for bleeding and shock; about a 30% drop chance of an item | **Hollow villagers**: gaunt pale sleepwalkers, new model "moss-grey shambler in rags" (not `zombie`, not `wrapped_shambler`) |
| E2 | Soldier and heavy soldier infected | Same AI with more health and more damage; found at military sites and checkpoints; drop military ammo | **Plated hollows**: the same new shambler in rusted armour plates (retinted new model) |
| E3 | Military officer infected | More health than soldiers; rarer; found at the big military sites | **Brass hollow**: new shambler with a tall hat of tin, same scale as E2 |
| E4 | Police infected, heavy police infected | Heavier than civilians; at police stations; drop pistols ammo and handcuffs (memory) | **Watchman hollow**: new shambler with a lantern and a baton |
| E5 | Runner infected (added in a later patch of the standalone) | Faster chase speed; still weak in the fight stage | **Sprint hollow**: leaner retint of the new shambler |
| E6 | Crawlers (an infected with crippled legs) | Crawl slowly; hit very short range; can barely fight; made by shooting legs | **Crawl hollow**: same model in a crawl pose (new clip) |
| E7 | Wolves | Hunt in packs; aggressive when you stay in their zone; run faster than you; bite for bleeding | [`wolf`] retinted ash grey |
| E8 | Bears | A lone threat; the most dangerous animal; heavy damage and health; charge | **Cave bear** (new model: huge brown shaggy bear walking on four legs; no `yeti`) |
| E9 | Deer and stags, hinds | Graze in open land away from the coast; flee when they hear or see you; give meat and hide | [`goat`] retinted tawny with antlers (new head part) |
| E10 | Wild boar and pigs | Wander; aggressive when cornered; give meat | [`boar`] |
| E11 | Cows, chickens, roosters | Passive farm animals at farm spots; give meat or eggs | [`woolly`], [`bird`] |
| E12 | Fish | Caught by rod; random | [`fish`] |

### Other players (replaced by AI survivors)

Every other player on a server is an AI survivor. The bot has a role card (a mix of these), a spawn on the coast,
a gear need list, a mood towards you, and a memory.

| # | In the original | Behaviour mechanics a bot needs | Our replacement |
|---|---|---|---|
| P1 | Friendly survivor ("friendly") | Starts near the coast with nothing; loots towns in order of need; avoids infected by crouching and keeping distance; waves, stops and speaks when it sees you unarmed; trades or shares food if you are hurt; flees if shot at; a "friendly" bot never shoots first | Bot driven by a mood score; look from the people bodies `h_survivor`, `h_civilian`, `h_adventurer` (streamer presets are not allowed) |
| P2 | Neutral or cautious survivor | Keeps 15 to 30 m away; raises a weapon if you approach armed; shoots if you get within 8 m or aim at it; otherwise walks off; will stay watching | `h_explorer`, `h_farmer` |
| P3 | Bandit (kills on sight) | Hunts at military sites and roads for loot and gear; ambushes from cover at 30 to 150 m with a rifle; loots your body; fires in short bursts and relocates; rushes close with a pistol or melee if you are low on ammo | `h_hunter`, `h_soldier`, `h_agent` |
| P4 | Hunters and fishers | Camp near deer and rivers; quiet; keep a bow or bolt rifle; mostly avoid fights | `h_farmer`, `h_explorer` |
| P5 | Base builders | Build and lock a small base; carry items home; defend it with a rifle; raid others; log off away from the base (we have the bot sleep inside) | `h_builder`, `h_marine` |
| P6 | Medics and helpers | Carry saline, bandages; heal a hurt player when asked by a gesture | `h_healer` |
| P7 | Fresh spawns who beg or follow | Come near and follow you if you are friendly; steal if you drop your guard | `h_rookie`, `h_trainer` |
| P8 | Gangs (2 to 4 survivors moving together) | Move in file; one scouts; kill if outnumbering you; hold a fixed spot | mix of the above |

Bot play rules (for P1 to P8): each bot has hunger, thirst and temperature like the player; it eats and drinks when
low; loots the nearest unlooted building in its wish order (food, drink, clothes, a weapon, ammo, a pack); fights
with a weapon if it has ammo and the odds are good, otherwise it flees; keeps its distance to infected, using stealth;
meets the player with the mood chosen at spawn and may change it after a hit or a gift; may die and respawn as a new
character on the coast with a new look.

## 6. Goals and achievements

- Play: stay alive as long as possible; get clothes, food, a weapon, a pack, a vehicle, a base; reach the far
  military site; no scripted end.
- Lose: death. Win: none; the self-chosen goal (a base, a vehicle, a trip across the map).
- **Goal**: stay alive as long as possible and build up gear, a base and a vehicle.
- **Win**: none in the original; our build counts unit 1 done when its must-complete list is done.
- **Lose**: death wipes the character.

**Unit 1 must-complete** (each one a check can tell is done):
- Drink from a well or a bottle found in the village.
- Eat one meal.
- Craft one bandage from rags and stop a bleed.
- Kill one infected or slip past three unseen.
- Search every house of the village (8-12).
- Achievement kinds (our own words):
  1. Survive a set number of minutes.
  2. Find a drink.
  3. Eat a cooked meal.
  4. Craft a fire.
  5. Craft a bandage and stop a bleed.
  6. Wear full cold-weather gear.
  7. Hold a firearm.
  8. Kill an infected with a melee weapon.
  9. Kill an infected without being noticed.
  10. Kill an animal and take its meat.
  11. Catch a fish.
  12. Survive a night outdoors.
  13. Cure an illness.
  14. Reach each military site.
  15. Make and run a vehicle.
  16. Build a base with a lockable door.
  17. Help a bot survivor.
  18. Be robbed and live.
  19. Survive a wolf pack.
  20. Cross the map on foot.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The name DayZ and "Chernarus" and its towns, landmarks and airfields | Invented names; invented map in section 4 |
| The exact map layout, building positions and loot tables | Our own map; kinds of loot per building type only |
| The infected look and names (Zed, walker, hopper...) | Hollows (E1 to E6) |
| Real firearms (named rifles, pistols, ammo) with real makes | Invented weapon names and generic shapes: bolt rifle, pump shotgun, revolver, pipe pistol, bow |
| Real vehicle makes (several named civilian cars and trucks) | Generic `car_sedan`, `truck_pickup`, `van_delivery` retinted, invented names |
| Clothing and gear brands (military patterns, packs) | Invented patterns and names |
| Music, sounds, the radio | Our sound set; two music loops |
| Specific random-event details (crash sites, gas zones) | Invented "wreck sites" and "fog zones" |
| Player-versus-player server rules, names | AI survivors (section 5) |
| Specific item list and crafting recipes | Kinds only; our own recipes |

Not-allowed list: no place name from the game; no real gun or car make; no item list copy; no infected names; no
copy of any building arrangement; no original sounds or music.

## 8. Match against what we already have

**Base**: the block sandbox (first person, hunger, health, damage, armour, creatures, spawning, day and night, crafting,
taming, a save; now also stances, stamina, stealth guards, guns, status effects, packs and squad allies) is far the nearest base. Rescored 30 Nov 2026. The walking sim is a smooth world without enemies. DayZ needs a smooth wide
open world with buildings you can enter and a survival layer, so it is a hybrid: sandbox survival rules on a world
without caves and with buildings, at best 50 for those rows (WHAT_WE_HAVE section 0).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | sandbox first person | 90 | Exists |
| M2 Third person option | orbit camera (block sandbox too) | 80 | Toggle in the pause menu |
| M3 Stances (crouch, prone, sprint) | stances in the sandbox: sprint, crouch, prone with noise numbers | 85 | Use as is |
| M4 Walk, jog, sprint | stances sprint 1.6x with stamina | 85 | Use as is |
| M5 Vault and climb | stances mantle (two blocks); ladders | 75 | Low-wall vault |
| M6 Falls | sandbox fall damage | 75 | Tune thresholds, add leg break |
| M7 Melee | sandbox attack | 60 | Add block, heavy swing |
| M8 Firearms (ballistics, ammo, jams) | guns base (block sandbox or walking sim): kinds, ammo, reload | 65 | Drop and travel time, jams, condition |
| M9 Bows | `bow.cpp` | 70 | Retrieve arrows |
| M10 Hit zones | one box per creature | 10 | Head, torso, limbs |
| M11 Shock and unconscious | squad downed-revive; stun effect | 25 | Shock meter and wake-up |
| M12 Bleeding and wounds | status effects (timed ticks) | 45 | One bleed per wound |
| M13 Health | 20-point hearts | 65 | Rescale to 100 or keep hearts |
| M14 Blood | none | 5 | New meter |
| M15 Energy (hunger) | hunger 20 points, drains | 80 | Tune the numbers |
| M16 Water (thirst) | none | 15 | Copy hunger meter, add drinks |
| M17 Temperature and wetness | `body-temperature` (walking sim); swimming `wet` effect | 30 | Heat buffer from weather and clothes |
| M18 Illness | status effects | 35 | Illness kinds with cures |
| M19 Inventory grid and clothes | 36 slots stacks | 30 | Clothing storage, weight |
| M20 Crafting | 2x2 / 3x3 grids, 47 recipes | 60 | New recipes as data |
| M21 Fire and cooking | furnace with fuel | 50 | Open fire |
| M22 Hunting and gutting | creature drops | 65 | Add skinning |
| M23 Fishing | fishing base (screen mode); aquatic fish | 30 | Rod and catch roll |
| M24 Farming | hoe, wheat in 4 stages | 70 | Plots |
| M25 Base building | placing blocks, doors | 55 | Walls, locks, flag |
| M26 Vehicles | vehicle mover (walking sim only) | 40 | Cars with parts in the sandbox |
| M27 Central economy loot | random loot and rarity (walking sim) | 35 | Timed respawn per building |
| M28 Random events | `random-events` (extras_g) | 45 | Wreck sites and fog zones |
| M29 Day and night | `_day` clock | 80 | Exists (move to the open world) |
| M30 Weather | weather states (looks only) | 40 | Rain that wets |
| M31 Saving | sandbox save | 65 | Add character death wipe |
| M32 Permadeath | `permadeath` (roguelike run, walking sim) | 30 | Wipe the save at death |
| M33 No HUD | HUD exists | 60 | Hide bars, add a panel |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Civilian infected | stealth guards in the sandbox: sight, light, hearing, alert, search | 60 | Modifiers, five states, cone attacks |
| E2 Soldier infected | same, kind data | 60 | Data |
| E3 Officer infected | same, kind data | 60 | Data |
| E4 Police infected | same, kind data | 60 | Data |
| E5 Runner infected | same with a speed trait | 65 | Data |
| E6 Crawlers | none | 15 | Leg-cripple conversion |
| E7 Wolves | `wolf`; path finding and packs (`nav`) | 75 | Pack hostile data |
| E8 Bears | hostile traits | 60 | New model |
| E9 Deer | `goat` passive flee | 75 | Flee on noise |
| E10 Boar | `boar` | 80 | Data |
| E11 Farm animals | `woolly` | 80 | Data |
| E12 Fish | swimming base `fish` aquatic kind | 50 | Rod catch |
| P1 Friendly bot | squad allies; shooter bot brain on sandbox creatures | 30 | Mood score |
| P2 Neutral bot | shooter bot brain | 20 | Keep distance, warn, shoot |
| P3 Bandit bot | shooter bot brain with cover (bots use cover in both worlds) | 50 | Ambush and loot |
| P4 Hunter bot | shooter bot brain | 20 | Hunt and fish |
| P5 Builder bot | sandbox bot builds a hut | 40 | Defend, return |
| P6 Medic bot | squad downed-revive | 30 | Heal on a gesture |
| P7 Follower bot | squad allies follow | 55 | Follow and steal |
| P8 Gang bot | shooter bot brain teams | 40 | Gang moves |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Huge open map | endless voxel and smooth worlds | 45 | Pick one and scale |
| F2 Towns and enterable buildings | village huts, 3 to 5 | 35 | Many building kinds |
| F3 Military sites | none | 5 | |
| F4 Coast and sea | swimming base deep lakes; no sea | 25 | Coast and sea |
| F5 Roads | roads base (walking sim) | 35 | Roads between towns |
| F6 Loot tiers by place | random loot tables (walking sim) | 35 | Tiers by building kind |
| F7 Survivor models | `h_` people bodies (streamer presets not allowed) | 90 | Exists |
| F8 Hollow models | none matching | 10 | New model |
| F9 Animal models | wolf, boar, goat, bird, fish, woolly | 85 | |
| F10 Achievements | `achievements.cpp`, a record's own list | 80 | Data |
| F11 Auto-player | sandbox bot | 45 | New needs |
| F12 Unit 1: coast strip with a fishing village | voxel world, village huts; swimming base water | 45 | Shore strip and 8-12 houses |

Counts: mechanics 33 rows, AI 20 rows, features 12 rows = 65. Rows at 80 or more: M1, M2, M3, M4, M15, M29, E10, E11, F7, F9, F10 =
11 of 65 (17%).

## 9. To build (everything under 80)

### Code
1. Infected perception and states (lifts E1 to E6): sight/noise modifiers, five states, cone attacks, leg crawl.
2. Body meters: blood, water, temperature, wetness, illness, bleeding, shock (lifts M11 to M14, M16 to M18).
3. Stances and noise (lifts M3, M4, E1).
4. AI survivor bots with moods and roles (lifts P1 to P8, F11).
5. Firearms and hit zones (lifts M8, M10).
6. Large map with towns, buildings, military sites, coast (lifts F1 to F6).
7. Loot economy with tiers and respawn (lifts M27, F6).
8. Vehicles (lifts M26).
9. Weather and temperature link (lifts M17, M30).
10. Permadeath rule and no-HUD option (lifts M32, M33).
11. Fishing, skinning, farming plots, base locks (lifts M22 to M25).

### Model / art
- New: hollow shambler set (E1 to E6), cave bear, antlers for the deer, military and police gear, wreck prop.
- picture wanted: one ragged moss-grey shambler front and side, for the hollow model.
- picture wanted: a coastal village with enterable houses, for the town generator.

## 10. Not verified

- Looked up: Wikipedia (release, maps, authors, sales), the community modding wiki (infected AI modifiers, ranges,
  attacks, damage conversions, hit weights, contamination), guildorder wiki (qualitative survival mechanics, map
  sizes of the first map), gamepressure (infected stages, 30% drop), web-search summaries (character stat ranges,
  animals, infected tiers, patch notes on infected).
- Disagreements: energy start 600 vs 1,000; map size 225 vs 230 km2; the bear kind.
- Still from memory: movement speeds, stamina, fall limits, melee numbers, gun list, infected health and damage,
  detection ranges in metres (the wiki gave only modifiers), vehicle part list and vehicle kinds, inventory sizes,
  base building rules, farming, random events, the absence of sleep, no minimap, loot respawn timing.
- Sources that refused or errored: Fandom pages, some guide sites (two 403, a 402, a 429, a 410, three 404).
- The infected-type list (walker, hopper, crawler) came from a guide that may describe the earlier mod; E2 to E6 follow
  patch-note summaries.
- Our project: only WHAT_WE_HAVE was read; no code opened.
- Deepen pass 30 Nov 2026: no new lookups; the units table uses the map facts above. New "(memory)" facts: the length of coast, the count of coastal towns, every time in the units table, our unit 1 village size. Added the units table, unit 1 line, Goal/Win/Lose lines, must-complete list, bracket words on section 2 names (8 marked new mechanic), row F12. Corrected section 5: streamer presets used for survivor bots swapped for people bodies (TEMPLATE rule). Rescored 35 stale section 8 rows (orbit camera, stances, stamina, mantle, guns, status effects, stealth guards, packs, swimming, shooter bots with cover, squad allies, random events, loot, roads, achievements): 11% -> 17% at 80+.
- Owner decision: the signature zombie and the "survivor meets stranger" tension are kept as mechanics; the look is changed.
