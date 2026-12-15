# Asset order: what to build first

Made 2026-11-28 by script from `library/titles/games/*.md` (444) and `library/titles/review/*.md` (5), 449 games. A snapshot, not kept current: `review/` has since been emptied and `games/` holds 446 breakdowns. Sounds have their own current list, [SOUND_ORDER.md](SOUND_ORDER.md).
For each game the script took every bullet of the "model / art" part of section 9, and every section 5 replacement cell that says a new model is needed ("new model", "new:", "NEW"). That gave 1460 requests (cells where "new" meant new code, names, tints or data were dropped). Each request was sorted into a KIND by keyword rules and counted once per game, so a game that asks twice for a kind counts once. A request that names several things (for example "guns and a bat") counts toward every kind it names.

Counts are approximate: the keyword sort will misfile some lines, and kinds overlap, so rows in different tables do not add up. Backticked names (existing models) and "picture wanted" sketches were ignored when sorting, except for 2D art in table 3. Treat the order as a guide, not an exact tally.

## Table 1. Models and props (by games asking)

| Kind | Games | What it must look like | Example games |
|---|---|---|---|
| Level kit pieces (floor, wall, corridor, ramp, track) | 64 | Modular low-poly floor, wall, ramp, platform, corridor and track pieces on a shared grid, flat-shaded, snap together; stone, metal, wood and snow skins. | earthbound, ark_survival_evolved, deep_rock_galactic, mario_party, pokemon_snap, space_channel_5, tony_hawk_s_pro_skater, valorant |
| Effects (puffs, sparks, splashes, smoke) | 51 | Tiny billboard or 8-tri meshes with flat colour and a low-res texture: puff, spark, splash, ring, smoke, flash; one generic set tinted per game. | diddy_kong_racing, jetpack_joyride, beat_saber, chrono_trigger, earthbound, rez, secret_of_mana, simcity |
| Coins, gems, keys and collectible pickups | 48 | Chunky spinning pickups under 60 tris: coin, gem, key, star, orb, potion, token, badge; bright flat colours. | a_short_hike, civilization, diablo, the_thrill_of_the_fight, ace_combat_04_shattered_skies, alien_swarm, animal_crossing, banjo_kazooie |
| Furniture and interior props (bed, table, shelf, door) | 46 | Boxy furniture: bed, table, chair, sofa, shelf, desk, lamp, door, window, clock; 30 to 150 tris, 64 px textures. | frostpunk, friday_night_funkin, outer_wilds, animal_crossing, kingdom_hearts, layers_of_fear, shapez, super_meat_boy |
| Terrain and nature (trees, rocks, planets, water) | 42 | Low-poly trees, rocks, bushes, flowers, cliffs, small islands and round planets with flat or tiny-texture colour. | steep, anno_1800, firewatch, terraria, bloons_td_6, borderlands, cities_skylines, civilization |
| Buildings (house, tower, shop, castle, hangar) | 38 | Simple box-and-roof buildings with a low-res wall texture: house, shop, tower, castle wall and keep, hut, hangar, temple, factory. | cities_skylines, animal_crossing, runescape, the_witness, ace_combat_04_shattered_skies, age_of_empires_ii, alien_isolation, amnesia_the_dark_descent |
| Ground vehicle (car, kart, truck, bike, buggy) | 37 | Boxy wedge vehicles, 150 to 300 tris, four chunky wheels, one flat colour plus a window strip: car, kart, truck, van, bike, buggy, cart. | borderlands, crash_team_racing, forza_horizon_4, burnout_3_takedown, cities_skylines, clubhouse_games_51_worldwide_classics, crysis, death_stranding |
| Treasure chests, crates, barrels and containers | 35 | Cube or cylinder containers with lid and band detail: chest, crate, barrel, sack, jar, vase, locker; under 100 tris. | dead_cells, dead_space, rust, ace_combat_04_shattered_skies, alien_isolation, antichamber, crash_team_racing, detroit_become_human |
| Signs, flags, banners and course markers | 34 | Flat poles with a plate or cloth: signpost, flag, banner, gate arch, checkpoint ring, waypoint pad, start and finish marker. | the_witness, wwf_no_mercy, celeste, civilization, detroit_become_human, donkey_kong_64, dota_2, dynasty_warriors_2 |
| Machines and tech props (conveyor, console, terminal, portal) | 31 | Boxy industrial and sci-fi props: conveyor, console, terminal, generator, lever, button pad, gear, pipe, portal frame, drill, crane. | shapez, alien_isolation, metal_gear_solid, tom_clancy_s_splinter_cell, what_remains_of_edith_finch, astro_bot, bejeweled, bioshock |
| Clothing, hats, armour and wearables | 28 | Swap-on accessories for the h_* and s_* rigs: hats, helmets, coats, crowns, masks, capes, backpacks, shields, wings. | papers_please, dark_souls, outer_wilds, steep, balatro, celeste, contra, cuphead |
| Boats and ships | 27 | Chunky one-colour hulls with a mast or cabin: small boat, sloop, barge, ferry, galleon, submarine. | elite_dangerous, wipeout, sid_meier_s_pirates, assassin_s_creed_iv_black_flag, civilization, dead_space, r_type, sea_of_thieves |
| Hazards and traps (spikes, saws, mines, fire, pits) | 25 | Floor spikes, saw blades, mines, fire pots, bumpers, cones, pendulums and pit covers; sharp readable silhouettes with red or orange accents. | borderlands, diddy_kong_racing, nethack, simcity, cities_skylines, cooking_mama, diablo, double_dragon |
| Handheld and misc props (book, lantern, torch, instrument) | 23 | Small held or set-dressing props: book, lantern, torch, candle, mug, instrument, microphone, umbrella, wand, broom. | earthbound, minecraft, amnesia_the_dark_descent, baba_is_you, clubhouse_games_51_worldwide_classics, deep_rock_galactic, detroit_become_human, donkey_kong_64 |
| Guns and firearms (pistol, rifle, shotgun, launcher) | 19 | One shared gun set, boxy 40 to 120 tris each: pistol, revolver, SMG, rifle, shotgun, sniper, launcher, cannon; held pose for the h_* rigs. | ace_combat_04_shattered_skies, kill_switch, anno_1800, bayonetta, blazing_angels_squadrons_of_wwii, borderlands, cyberpunk_2077, dead_cells |
| Ball and sports equipment | 17 | Simple round or flat shapes with a 2-colour texture: balls, pucks, rackets, hoops, gloves, nets, boards. | the_thrill_of_the_fight, 1080_snowboarding, clubhouse_games_51_worldwide_classics, crash_team_racing, cyberpunk_2077, deep_rock_galactic, fifa_23, nba_2k11 |
| Food, drink and cooking items | 17 | Chunky food and cooking props with flat colours: fruit, bread, cake, pizza, plate, pan, pot, kettle, bowl, bottle. | cooking_mama, diablo, dark_souls, fall_guys, forza_horizon_4, hades, job_simulator, limbo |
| Aircraft (jet, plane, helicopter, airship) | 14 | Wedge-body aircraft with flat wings, 150 to 300 tris: fighter jet, bomber, prop plane, helicopter with spinning rotor, airship. | forza_horizon_4, x_plane, call_of_duty_warzone, crimson_skies, diddy_kong_racing, dodonpachi, fortnite, hades |
| Bows, arrows, grenades, bombs and projectiles | 13 | Bow, arrow, bolt, grenade, bomb, rocket, dart and bullet shapes; tiny meshes with a strong silhouette. | wipeout, ark_survival_evolved, asteroids, crash_team_racing, diablo, friday_night_funkin, frostpunk, jetpack_joyride |
| Melee weapons (sword, axe, club, hammer, staff) | 12 | Held weapons on a shared grip point: sword, axe, club, hammer, spear, staff, knife; 30 to 80 tris. | sekiro_shadows_die_twice, cyberpunk_2077, crysis, firewatch, geometry_wars_retro_evolved, golf_with_your_friends, mass_effect_2, max_payne |
| Statues, idols, altars and shrines | 9 | Stone statue, idol head, altar, shrine, throne, totem, fountain, gravestone; blocky carved forms with a stone texture. | minecraft, diablo, dungeon_crawl_stone_soup, dungeon_master, nethack, outer_wilds, syphon_filter, the_witness |
| Spaceship, rocket and space station | 7 | Wedge or capsule craft with engine glow: fighter, freighter, shuttle, rocket, lander, station module. | elite_dangerous, kerbal_space_program, rimworld, super_metroid, wipeout, x_com_ufo_defense, x_plane |

## Table 2. Characters and creatures (by games asking)

"Other creature" rows are named one-offs with no body type given. "Boss" counts every game that asks for a big named monster; each is a different model, but one big-beast base with swappable head, tint and weak spot would cover most.

| Kind | Games | What it must look like | Example games |
|---|---|---|---|
| Other creature (no body type given) | 147 | Named one-off monsters, machines and props, each a new model; no shared body type stated. | overlord, papers_please, the_hitchhiker_s_guide_to_the_galaxy, cyberpunk_2077, overwatch, sonic_unleashed, subnautica, valheim |
| Boss: large named monster, giant or dragon | 134 | Big (3x to 10x player size) named monster per game: giant, dragon, colossus, king or queen; 400 to 900 tris, simple 3-part rig, visible weak spot. | terraria, hollow_knight, subnautica, overlord, valheim, ark_survival_evolved, cuphead, diablo |
| Human civilian, villager, hero or NPC | 90 | New people built on the h_* and s_* kit: villager, shopkeeper, hero, contestant, crew; mostly parts and colours, not new rigs. | sekiro_shadows_die_twice, castlevania_64, diablo, nba_2k11, rivals_of_aether, dark_souls, animal_crossing, astro_bot |
| Winged flyer (bird, bat, insect, wasp) | 55 | Small flapping flyer, 80 to 200 tris, two-wing flap loop: bird, bat, wasp, moth, kite, hawk, bee. | crimson_skies, ark_survival_evolved, enter_the_gungeon, terraria, dark_souls, ace_combat_04_shattered_skies, bloodborne, dead_cells |
| Quadruped beast (wolf, bear, boar, deer, big cat, horse) | 44 | Four-legged beast on one shared walk rig: wolf, bear, boar, deer, big cat, horse and rideable mount; scalable and tintable. | elden_ring, monster_hunter_world, sekiro_shadows_die_twice, vintage_story, dark_souls, age_of_empires_ii, metal_gear_solid, red_dead_redemption |
| Robed, cloaked or masked humanoid (mage, hag, witch, regent) | 44 | Tall robed or hooded figure with a mask or pointed hat; one long-cloak body with swappable heads. | papers_please, cyberpunk_2077, return_of_the_obra_dinn, frostpunk, steep, banjo_kazooie, castlevania_64, diablo |
| Stone idol, golem and living statue | 40 | Chunky stone golem, idol head or slab creature with glowing eyes; slow stomp loop. | terraria, the_witness, minecraft, deus_ex, super_mario_64, the_sims, 20_minutes_till_dawn, alien_isolation |
| Spider, crawler and insect swarm | 37 | Many-legged crawler: spider, ant, scorpion, centipede, grub, snail; leg wiggle loop, swarm-friendly under 100 tris. | job_simulator, vintage_story, centipede, detroit_become_human, outlast, the_binding_of_isaac, minecraft, age_of_empires_ii |
| Human soldier, guard or gunman | 28 | Fatigue-clad soldier, guard, gunman or thug body with hat or helmet part and a held-weapon pose. | cyberpunk_2077, borderlands, fallout_3, metal_gear_solid, overlord, minecraft, advance_wars, assassin_s_creed_iv_black_flag |
| Sea creature (fish, shark, crab, squid, whale) | 27 | Swimming and walking sea creatures: fish, shark, crab, squid, whale, jellyfish; tail-wag and swim loop. | subnautica, ark_survival_evolved, risk_of_rain, dark_souls, amnesia_the_dark_descent, animal_crossing, assassin_s_creed_iv_black_flag, bloodborne |
| Goblin, imp, ogre and small humanoid monster | 20 | Squat humanoid monster: goblin, imp, ogre, troll, orc, gnome; big head, club or tool in hand. | bayonetta, crysis, amnesia_the_dark_descent, dead_cells, punch_out, terraria, x_com_ufo_defense, 20_minutes_till_dawn |
| Snake, lizard, frog and reptile | 17 | Low reptiles and amphibians: snake (segmented), lizard, frog, turtle, crocodile; slither or hop loop. | wild_hearts, a_short_hike, balatro, dungeon_crawl_stone_soup, enter_the_gungeon, minecraft, ark_survival_evolved, castlevania_64 |
| Slime, blob, jelly and spore creature | 16 | Round squishy blob with two eyes: slime, jelly, spore, mushroom; squash-and-stretch hop. | super_meat_boy, world_of_goo, minecraft, angry_birds, bloons_td_6, dragon_quest_builders, dungeon_crawl_stone_soup, fall_guys |
| Robot, droid and machine enemy | 16 | Boxy robots and drones: walker, turret, droid, mech; box limbs, visor eye, hover or walk loop. | vintage_story, armored_core, astro_bot, buzz_the_music_quiz, cannon_fodder, clicker_heroes, cuphead, dead_space |
| Undead (skeleton, zombie, ghost, wraith) | 11 | Skeleton, zombie, ghost or wraith: thin body, shambling walk, bone-white or translucent colours. | dayz, crysis, steep, castle_crashers, castlevania_64, castlevania_symphony_of_the_night, mega_man_2, punch_out |

Not meshes, but asked for in the same lists (build once, reuse everywhere):

| Kind | Games | What it must look like | Example games |
|---|---|---|---|
| Retints, scale variants of existing models | 43 | No new mesh: palette swaps and scale variants of models we already have (a tint set per game). | vintage_story, donkey_kong_64, the_thrill_of_the_fight, 20_minutes_till_dawn, a_short_hike, alien_isolation, animal_crossing, battle_chess |
| Animation clips and poses for existing rigs | 35 | No new mesh: shared clips for existing rigs (fight set, ride, swim, dance, crawl, aim, hit, fall). | sekiro_shadows_die_twice, 1080_snowboarding, punch_out, skate_3, dark_souls, amnesia_the_dark_descent, battle_chess, crimson_skies |

## Table 3. 2D art (HUD, cards, icons, tiles)

All 2D art is made with Picture Maker ([Picture Maker](../../AGENTS.md#local-picture-maker-image-generation-for-all-2d-art)).

| Kind | Games | What it must look like | Example games |
|---|---|---|---|
| HUD bars, counters, gauges and icon set | 54 | One shared 276 x 191 HUD pack: health, stamina and progress bars, number counters, hearts, gauges, minimap frame, crosshair, 16 x 16 icon set. | balatro, banjo_kazooie, friday_night_funkin, jetpack_joyride, monster_train, nba_2k11, trivia_crack, dark_souls |
| Tiles, textures and ground art | 49 | Seamless 64 x 64 PS1-style textures and 16 x 16 tiles: grass, stone, sand, snow, water, wood, metal, brick, board-game tile set. | baba_is_you, civilization, enter_the_gungeon, hyper_light_drifter, palworld, scrabble, subnautica, anno_1800 |
| Title cards, menus, screens, posters and text art | 19 | Pixel-font title cards, menu frames, chapter cards, backdrops and poster panels at 276 x 191. | battle_chess, final_fight, five_nights_at_freddy_s, job_simulator, layers_of_fear, mario_party, mortal_kombat, nba_2k11 |
| Cards, card frames and card backs | 14 | Card back, card frame, rarity border, cost gems and a small icon sheet for card faces. | balatro, hearthstone, monster_train, clubhouse_games_51_worldwide_classics, cuphead, inscryption, kingdom_hearts, layers_of_fear |
| Portraits and face art | 9 | Square character portraits and face sprites on flat backgrounds, 64 x 64 and 128 x 128. | advance_wars, doki_doki_literature_club, puyo_puyo, stellaris, balatro, hearthstone, luigi_s_mansion, monster_train |
| Maps, diagrams, boards and symbol sheets | 3 | Flat board, map and symbol sheets: grids, glyph sets, route maps and puzzle marks. | dungeon_master, john_madden_football, skate_3 |

## Table 4. Sounds and music (kinds only)

| Kind | Games | What it must look like | Example games |
|---|---|---|---|
| Music: original loops and themes | 48 | Original looping tracks per game (menu, level, boss, win); a pool of generic loops by mood would serve many games. | 1080_snowboarding, animal_crossing, antichamber, banjo_kazooie, bejeweled, candy_crush_saga, chrono_trigger, civilization |
| Other or unspecified sound | 20 | Sound requested without detail. | cities_skylines, double_dragon, f_zero, fifa_23, final_fight, kerbal_space_program, nethack, outrun |
| Ambient and environment sound beds (wind, rain, crowd, water) | 8 | Looping beds: wind, rain, crowd, water, cave, forest, machinery hum. | cities_skylines, detroit_become_human, kerbal_space_program, mario_party, punch_out, the_thrill_of_the_fight, dark_souls, minecraft |
| Engine, vehicle and machine sounds | 7 | Engine loops, sirens, horns, motor and machine hums. | cities_skylines, crysis, f_zero, final_fight, outrun, streets_of_rage_2, wild_hearts |
| Voice, barks, announcer and narration | 7 | Short invented voice barks, grunts, announcer lines, crowd shouts and narration beds. | job_simulator, mortal_kombat, soulcalibur, street_fighter_ii, tekken_3, tomodachi_life, unreal_tournament |
| UI, menu and pickup chimes | 4 | Menu clicks, pickup chimes, bells, alarms, beeps and buzzers. | punch_out, the_thrill_of_the_fight, trivia_crack, dark_souls |
| Impact, hit, weapon and explosion SFX | 2 | Hit, slash, gunshot, explosion and impact one-shots. | double_dragon, rivals_of_aether |

## Already have (existing models that many replacements reuse)

Do not rebuild these. Games whose section 5 names the model as a replacement, from the finished-model list in `WHAT_WE_HAVE.md`:

| Model | Games using it |
|---|---|
| `stone_golem` | 191 |
| `goblin` | 185 |
| `armoured_ogre` | 179 |
| `spore_puff` | 150 |
| `imp` | 148 |
| `rat` | 147 |
| `fire_sprite` | 143 |
| `bird` | 138 |
| `ghost` | 132 |
| `bat` | 131 |
| `turret` | 130 |
| `orc_brute` | 128 |
| `mech_walker` | 127 |
| `crab` | 125 |
| `wraith` | 124 |
| `wyrm` | 123 |
| `jellyfish` | 122 |
| `wasp_swarm` | 122 |
| `haunted_armour` | 116 |
| `scorpion` | 108 |
| `slime` | 108 |
| `giant_beetle` | 108 |
| `hover_mine` | 107 |
| `h_farmer` | 107 |
| `yeti` | 105 |
| `wolf` | 103 |
| `mushroom_walker` | 100 |
| `gargoyle` | 100 |
| `boar` | 96 |
| `knight_enemy` | 96 |
| `spider_queen` | 95 |
| `security_drone` | 94 |
| `robot_guard` | 91 |
| `goat` | 90 |
| `sand_worm` | 88 |
| `skeleton_warrior` | 88 |
| `snake` | 86 |
| `h_healer` | 83 |
| `carnivorous_plant` | 83 |
| `snapping_clam` | 82 |

Families: the `h_*` people bodies are used by 248 games and the `s_*` streamer-kit bodies by 187 games; 297 of the 382 finished models appear in at least one replacement.

## One-off

About 335 of the 1460 requests are one-offs: named single-game models (a specific boss or monster with no shared body type) that no other game asked for. They are not listed.
