# Level layouts: status

One row per step and per game. "started" is written before the work begins, "done" only when the files exist and
`python tools/level_layout.py check` passes on them. Times are local.

| Row | What | Started | Done | Files | Check |
|---|---|---|---|---|---|
| step 1 | tool `level_layout.py` (render, check, sheet) + test | 2026-11-29 20:38 | 2026-11-29 20:44 | tools/level_layout.py, tests/level_layout_test.py, library/layouts/README.md | PASS (test RESULT PASS) |
| step 2 | archetypes: ARCHETYPES.md + one example each in archetypes/ (26) | 2026-11-29 20:47 | 2026-11-29 20:51 | ARCHETYPES.md, archetypes.json, archetypes/*.json+png, archetypes/_sheet.png, build_layouts.py, specs.py, archetype_map.py | PASS (26/26) |
| step 3 | games digit + a-f: 157 breakdowns (valorant is held by another agent) | 2026-11-29 20:51 | 2026-11-29 21:09 | games/<stem>.json+png (157), games/_sheet_0-f.png, specs_0af1-4.py | PASS (157/157) |
| 1080_snowboarding | course layout: first downhill slope (7 more level types listed) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/1080_snowboarding.json, games/1080_snowboarding.png | PASS |
| 20_minutes_till_dawn | closed_arena layout: first map: one big open field (2 more maps listed) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/20_minutes_till_dawn.json, games/20_minutes_till_dawn.png | PASS |
| a_short_hike | open_world layout: the one island: spine trail and side branches | 2026-11-29 21:04 | 2026-11-29 21:04 | games/a_short_hike.json, games/a_short_hike.png | PASS |
| ace_combat_04_shattered_skies | mission_field layout: mission 1 of 18 | 2026-11-29 21:04 | 2026-11-29 21:04 | games/ace_combat_04_shattered_skies.json, games/ace_combat_04_shattered_skies.png | PASS |
| advance_wars | strategy_map layout: first campaign map (about 20 more) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/advance_wars.json, games/advance_wars.png | PASS |
| age_of_empires_ii | strategy_map layout: a random land map, 2 players | 2026-11-29 21:04 | 2026-11-29 21:04 | games/age_of_empires_ii.json, games/age_of_empires_ii.png | PASS |
| alien_isolation | interconnected_gated layout: first station section (19 missions listed) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/alien_isolation.json, games/alien_isolation.png | PASS |
| alien_swarm | linear_level layout: mission 1 of 7 | 2026-11-29 21:04 | 2026-11-29 21:04 | games/alien_swarm.json, games/alien_swarm.png | PASS |
| amnesia_the_dark_descent | room_chain layout: first zone of 4-6 (plus prologue and finale) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/amnesia_the_dark_descent.json, games/amnesia_the_dark_descent.png | PASS |
| animal_crossing | build_plot layout: the one town (5 x 6 acres) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/animal_crossing.json, games/animal_crossing.png | PASS |
| antichamber | hub_and_spokes layout: hub and zones of rule rooms | 2026-11-29 21:04 | 2026-11-29 21:04 | games/antichamber.json, games/antichamber.png | PASS |
| apex_legends | battle_royale layout: one match map (6 in rotation) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/apex_legends.json, games/apex_legends.png | PASS |
| ark_survival_evolved | open_world layout: the one island (about 48 sq km, shown scaled) | 2026-11-29 21:04 | 2026-11-29 21:04 | games/ark_survival_evolved.json, games/ark_survival_evolved.png | PASS |
| armored_core | closed_arena layout: mission 1 of about 50 | 2026-11-29 21:04 | 2026-11-29 21:05 | games/armored_core.json, games/armored_core.png | PASS |
| assassin_s_creed | city_grid layout: first district of one city (3 cities) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/assassin_s_creed.json, games/assassin_s_creed.png | PASS |
| asteroids | single_screen layout: the one wrap-around screen | 2026-11-29 21:05 | 2026-11-29 21:05 | games/asteroids.json, games/asteroids.png | PASS |
| astro_bot | hub_and_spokes layout: first galaxy: hub ship and its planets (6 galaxies) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/astro_bot.json, games/astro_bot.png | PASS |
| baba_is_you | single_screen layout: a first level (481 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/baba_is_you.json, games/baba_is_you.png | PASS |
| back_4_blood | linear_level layout: act 1, level 1 (33 missions) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/back_4_blood.json, games/back_4_blood.png | PASS |
| baldur_s_gate_3 | open_world layout: act 1 map (3 acts) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/baldur_s_gate_3.json, games/baldur_s_gate_3.png | PASS |
| banjo_kazooie | hub_and_spokes layout: the hub tower and its worlds (9 worlds) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/banjo_kazooie.json, games/banjo_kazooie.png | PASS |
| battle_chess | single_screen layout: the one board | 2026-11-29 21:05 | 2026-11-29 21:05 | games/battle_chess.json, games/battle_chess.png | PASS |
| battlefield_1942 | team_objective_map layout: one ground map (16 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/battlefield_1942.json, games/battlefield_1942.png | PASS |
| bayonetta | linear_level layout: chapter 1 of 16 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/bayonetta.json, games/bayonetta.png | PASS |
| beat_saber | lane_runner layout: one song: 4 lanes x 3 layers | 2026-11-29 21:05 | 2026-11-29 21:05 | games/beat_saber.json, games/beat_saber.png | PASS |
| bejeweled | single_screen layout: the one 8x8 board | 2026-11-29 21:05 | 2026-11-29 21:05 | games/bejeweled.json, games/bejeweled.png | PASS |
| besiege | closed_arena layout: first island, first level (55 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/besiege.json, games/besiege.png | PASS |
| bioshock | hub_and_spokes layout: first districts off the transit line (about 13) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/bioshock.json, games/bioshock.png | PASS |
| blazing_angels_squadrons_of_wwii | mission_field layout: mission 1 of 18 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/blazing_angels_squadrons_of_wwii.json, games/blazing_angels_squadrons_of_wwii.png | PASS |
| bloons_td_6 | lanes_map layout: a beginner map (73-77 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/bloons_td_6.json, games/bloons_td_6.png | PASS |
| bomberman | maze layout: stage 1 of 50 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/bomberman.json, games/bomberman.png | PASS |
| bookworm | single_screen layout: the one letter board | 2026-11-29 21:05 | 2026-11-29 21:05 | games/bookworm.json, games/bookworm.png | PASS |
| borderlands | open_world layout: first region (8-10 regions) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/borderlands.json, games/borderlands.png | PASS |
| braid | side_scroll_stage layout: first world: 6 puzzle screens (6 worlds) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/braid.json, games/braid.png | PASS |
| brawlhalla | closed_arena layout: one stage (about 55 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/brawlhalla.json, games/brawlhalla.png | PASS |
| brotato | closed_arena layout: the one arena, 20 waves | 2026-11-29 21:05 | 2026-11-29 21:05 | games/brotato.json, games/brotato.png | PASS |
| burnout_3_takedown | race_loop layout: first event (173 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/burnout_3_takedown.json, games/burnout_3_takedown.png | PASS |
| buzz_the_music_quiz | single_screen layout: the one studio stage | 2026-11-29 21:05 | 2026-11-29 21:05 | games/buzz_the_music_quiz.json, games/buzz_the_music_quiz.png | PASS |
| call_of_duty_4_modern_warfare | linear_level layout: level 1 of about 18 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/call_of_duty_4_modern_warfare.json, games/call_of_duty_4_modern_warfare.png | PASS |
| call_of_duty_warzone | battle_royale layout: one map, 5 sectors | 2026-11-29 21:05 | 2026-11-29 21:05 | games/call_of_duty_warzone.json, games/call_of_duty_warzone.png | PASS |
| candy_crush_saga | single_screen layout: level 1 (episodes of 15) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/candy_crush_saga.json, games/candy_crush_saga.png | PASS |
| cannon_fodder | linear_level layout: mission 1, phase 1 (24 missions, 72 phases) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/cannon_fodder.json, games/cannon_fodder.png | PASS |
| carmageddon | city_grid layout: first location (11 locations, 36 tracks) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/carmageddon.json, games/carmageddon.png | PASS |
| castle_crashers | side_scroll_stage layout: stage 1 of about 12 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/castle_crashers.json, games/castle_crashers.png | PASS |
| castlevania_64 | linear_level layout: stage 1 (10 per route) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/castlevania_64.json, games/castlevania_64.png | PASS |
| castlevania_symphony_of_the_night | interconnected_gated layout: castle entrance quarter (about 13 zones) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/castlevania_symphony_of_the_night.json, games/castlevania_symphony_of_the_night.png | PASS |
| catan | strategy_map layout: the one 19-tile island | 2026-11-29 21:05 | 2026-11-29 21:05 | games/catan.json, games/catan.png | PASS |
| chrome_dinosaur_runner | lane_runner layout: the one endless strip | 2026-11-29 21:05 | 2026-11-29 21:05 | games/chrome_dinosaur_runner.json, games/chrome_dinosaur_runner.png | PASS |
| chrono_trigger | overworld_dungeons layout: first era: home town and first dungeon (7 eras) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/chrono_trigger.json, games/chrono_trigger.png | PASS |
| cities_skylines | build_plot layout: first 2x2 km tile (25 tiles) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/cities_skylines.json, games/cities_skylines.png | PASS |
| civilization | strategy_map layout: the start continent of one world map | 2026-11-29 21:05 | 2026-11-29 21:05 | games/civilization.json, games/civilization.png | PASS |
| clicker_heroes | single_screen layout: the one scene, zone counter | 2026-11-29 21:05 | 2026-11-29 21:05 | games/clicker_heroes.json, games/clicker_heroes.png | PASS |
| clubhouse_games_51_worldwide_classics | single_screen layout: one table game (51 listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/clubhouse_games_51_worldwide_classics.json, games/clubhouse_games_51_worldwide_classics.png | PASS |
| colossal_cave_adventure | room_chain layout: surface and upper cave (about 140 rooms) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/colossal_cave_adventure.json, games/colossal_cave_adventure.png | PASS |
| command_and_conquer | strategy_map layout: mission 1 (13-15 per side) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/command_and_conquer.json, games/command_and_conquer.png | PASS |
| commando | side_scroll_stage layout: area 1 of 8 (vertical scroller) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/commando.json, games/commando.png | PASS |
| conker_s_bad_fur_day | hub_and_spokes layout: hub landscape and chapters (8-10) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/conker_s_bad_fur_day.json, games/conker_s_bad_fur_day.png | PASS |
| contra | side_scroll_stage layout: stage 1 of 8 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/contra.json, games/contra.png | PASS |
| crash_bandicoot | linear_level layout: island 1, level 1 (32 levels) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/crash_bandicoot.json, games/crash_bandicoot.png | PASS |
| crash_team_racing | race_loop layout: first trophy track (16) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/crash_team_racing.json, games/crash_team_racing.png | PASS |
| crazy_taxi | city_grid layout: the one city, first fares | 2026-11-29 21:05 | 2026-11-29 21:05 | games/crazy_taxi.json, games/crazy_taxi.png | PASS |
| crimson_skies | mission_field layout: mission 1 of 24 | 2026-11-29 21:05 | 2026-11-29 21:05 | games/crimson_skies.json, games/crimson_skies.png | PASS |
| crysis | open_world layout: mission 1: wide beach and jungle (11 missions) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/crysis.json, games/crysis.png | PASS |
| cuphead | closed_arena layout: one boss arena (about 19 bosses) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/cuphead.json, games/cuphead.png | PASS |
| cut_the_rope | single_screen layout: stage 1 (sets of 25) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/cut_the_rope.json, games/cut_the_rope.png | PASS |
| cyberpunk_2077 | city_grid layout: first district (7 districts) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/cyberpunk_2077.json, games/cyberpunk_2077.png | PASS |
| alone_in_the_dark | one_building layout: mansion: 3 floors of rooms, keys between floors (about 35 areas listed) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/alone_in_the_dark.json, games/alone_in_the_dark.png | PASS |
| dance_dance_revolution | lane_runner layout: one song chart: 4 arrow lanes | 2026-11-29 21:05 | 2026-11-29 21:05 | games/dance_dance_revolution.json, games/dance_dance_revolution.png | PASS |
| dauntless | hub_and_spokes layout: hub town and beast islands (6-8 islands) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/dauntless.json, games/dauntless.png | PASS |
| day_of_the_tentacle | room_chain layout: one house in one era (3 eras of the same rooms) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/day_of_the_tentacle.json, games/day_of_the_tentacle.png | PASS |
| dayz | open_world layout: the coast start of one huge map (about 225 sq km) | 2026-11-29 21:05 | 2026-11-29 21:05 | games/dayz.json, games/dayz.png | PASS |
| dead_cells | dungeon_floors layout: first biome (15 biomes + 4 boss arenas) | 2026-11-29 21:05 | 2026-11-29 21:06 | games/dead_cells.json, games/dead_cells.png | PASS |
| dead_or_alive_xtreme_beach_volleyball | islands layout: the one resort island and its venues | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dead_or_alive_xtreme_beach_volleyball.json, games/dead_or_alive_xtreme_beach_volleyball.png | PASS |
| dead_rising_2_case_zero | city_grid layout: the one small town | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dead_rising_2_case_zero.json, games/dead_rising_2_case_zero.png | PASS |
| dead_space | room_chain layout: chapter 1 of 12: chain of rooms on one deck | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dead_space.json, games/dead_space.png | PASS |
| dear_esther | course layout: the one island walk: shore to the high point | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dear_esther.json, games/dear_esther.png | PASS |
| death_stranding | open_world layout: first region (3 regions east to west) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/death_stranding.json, games/death_stranding.png | PASS |
| deep_rock_galactic | dungeon_floors layout: one generated cave (11 biomes) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/deep_rock_galactic.json, games/deep_rock_galactic.png | PASS |
| destiny_2 | open_world layout: first destination zone (4 destinations) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/destiny_2.json, games/destiny_2.png | PASS |
| detroit_become_human | room_chain layout: chapter 1: chain of scenes (32 chapters) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/detroit_become_human.json, games/detroit_become_human.png | PASS |
| deus_ex | hub_and_spokes layout: first hub level with several ways in (about 15 missions) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/deus_ex.json, games/deus_ex.png | PASS |
| devil_may_cry | interconnected_gated layout: castle first wing (23 missions) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/devil_may_cry.json, games/devil_may_cry.png | PASS |
| diablo | dungeon_floors layout: dungeon level 1 under the town (16 levels) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/diablo.json, games/diablo.png | PASS |
| diablo_ii | dungeon_floors layout: act 1 first wild area (4-5 acts) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/diablo_ii.json, games/diablo_ii.png | PASS |
| diddy_kong_racing | race_loop layout: first world, first track (20 tracks) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/diddy_kong_racing.json, games/diddy_kong_racing.png | PASS |
| digimon_world | hub_and_spokes layout: the hub town and zones around it (about 15) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/digimon_world.json, games/digimon_world.png | PASS |
| dishonored | one_building layout: mission 1: a district with a sealed target building (about 9) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dishonored.json, games/dishonored.png | PASS |
| dodonpachi | side_scroll_stage layout: stage 1 of 6 (vertical shooter) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dodonpachi.json, games/dodonpachi.png | PASS |
| dogz | single_screen layout: the one room | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dogz.json, games/dogz.png | PASS |
| doki_doki_literature_club | single_screen layout: the one school room (about 5 backgrounds) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/doki_doki_literature_club.json, games/doki_doki_literature_club.png | PASS |
| don_t_starve | open_world layout: one random world: biome patches and roads | 2026-11-29 21:06 | 2026-11-29 21:06 | games/don_t_starve.json, games/don_t_starve.png | PASS |
| donkey_kong_64 | hub_and_spokes layout: the hub island and its worlds (8 worlds) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/donkey_kong_64.json, games/donkey_kong_64.png | PASS |
| dota_2 | lanes_map layout: the one map: 2 bases, 3 lanes, a river | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dota_2.json, games/dota_2.png | PASS |
| double_dragon | side_scroll_stage layout: mission 1 of 4 | 2026-11-29 21:06 | 2026-11-29 21:06 | games/double_dragon.json, games/double_dragon.png | PASS |
| dr_mario | single_screen layout: the one bottle | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dr_mario.json, games/dr_mario.png | PASS |
| dragon_ball_z_budokai_tenkaichi_3 | closed_arena layout: one open 3D arena (20+ stages) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dragon_ball_z_budokai_tenkaichi_3.json, games/dragon_ball_z_budokai_tenkaichi_3.png | PASS |
| dragon_quest | overworld_dungeons layout: the start continent, first town and cave (5 towns, 5 dungeons) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dragon_quest.json, games/dragon_quest.png | PASS |
| dragon_quest_builders | open_world layout: chapter 1 land (4 chapters) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dragon_quest_builders.json, games/dragon_quest_builders.png | PASS |
| dragon_s_lair | room_chain layout: the first scenes of the castle line (30+) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dragon_s_lair.json, games/dragon_s_lair.png | PASS |
| driver | city_grid layout: city 1 of 4 | 2026-11-29 21:06 | 2026-11-29 21:06 | games/driver.json, games/driver.png | PASS |
| dungeon_crawl_stone_soup | dungeon_floors layout: dungeon depth 1 (15 levels + branches) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dungeon_crawl_stone_soup.json, games/dungeon_crawl_stone_soup.png | PASS |
| dungeon_master | dungeon_floors layout: level 1 (14 levels) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dungeon_master.json, games/dungeon_master.png | PASS |
| dwarf_fortress | build_plot layout: one embark site | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dwarf_fortress.json, games/dwarf_fortress.png | PASS |
| dynasty_warriors_2 | closed_arena layout: stage 1 of 8: one open field of war | 2026-11-29 21:06 | 2026-11-29 21:06 | games/dynasty_warriors_2.json, games/dynasty_warriors_2.png | PASS |
| earthbound | overworld_dungeons layout: hometown and the first dungeon (8 sanctuaries) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/earthbound.json, games/earthbound.png | PASS |
| elden_ring | open_world layout: first region (6 main regions) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/elden_ring.json, games/elden_ring.png | PASS |
| elite_dangerous | star_systems layout: the start bubble of systems | 2026-11-29 21:06 | 2026-11-29 21:06 | games/elite_dangerous.json, games/elite_dangerous.png | PASS |
| enter_the_gungeon | dungeon_floors layout: chamber 1: about 20 rooms (5 main chambers) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/enter_the_gungeon.json, games/enter_the_gungeon.png | PASS |
| euro_truck_simulator_2 | open_world layout: first country: towns joined by roads (75 cities) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/euro_truck_simulator_2.json, games/euro_truck_simulator_2.png | PASS |
| eve_online | star_systems layout: the home region of systems | 2026-11-29 21:06 | 2026-11-29 21:06 | games/eve_online.json, games/eve_online.png | PASS |
| everybody_s_golf | sports_field layout: hole 1 of 18, first course (6 courses) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/everybody_s_golf.json, games/everybody_s_golf.png | PASS |
| f_zero | race_loop layout: first track (15 tracks, 3 leagues) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/f_zero.json, games/f_zero.png | PASS |
| factorio | build_plot layout: the start area of an endless map | 2026-11-29 21:06 | 2026-11-29 21:06 | games/factorio.json, games/factorio.png | PASS |
| fall_guys | course layout: one race round (31 races listed) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fall_guys.json, games/fall_guys.png | PASS |
| fallout_3 | open_world layout: the vault exit and first wasteland (8 districts) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fallout_3.json, games/fallout_3.png | PASS |
| far_cry_3 | open_world layout: first island part: outposts and towers (34 outposts) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/far_cry_3.json, games/far_cry_3.png | PASS |
| farming_simulator_22 | build_plot layout: one map: farm yard and fields | 2026-11-29 21:06 | 2026-11-29 21:06 | games/farming_simulator_22.json, games/farming_simulator_22.png | PASS |
| fatal_frame | one_building layout: the mansion: prologue and chapter 1 (4 chapters) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fatal_frame.json, games/fatal_frame.png | PASS |
| fez | interconnected_gated layout: the start village and first rooms (about 50 rooms) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fez.json, games/fez.png | PASS |
| fifa_23 | sports_field layout: the one pitch | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fifa_23.json, games/fifa_23.png | PASS |
| fifa_street | sports_field layout: one walled street court (10 venues) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fifa_street.json, games/fifa_street.png | PASS |
| fight_night_round_3 | closed_arena layout: the ring | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fight_night_round_3.json, games/fight_night_round_3.png | PASS |
| final_fantasy_tactics_advance | strategy_map layout: a first battle grid (about 300 missions) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/final_fantasy_tactics_advance.json, games/final_fantasy_tactics_advance.png | PASS |
| final_fantasy_vii | overworld_dungeons layout: the first city part and first dungeon (about 25 dungeons) | 2026-11-29 21:06 | 2026-11-29 21:06 | games/final_fantasy_vii.json, games/final_fantasy_vii.png | PASS |
| final_fight | side_scroll_stage layout: round 1 of 6 | 2026-11-29 21:06 | 2026-11-29 21:06 | games/final_fight.json, games/final_fight.png | PASS |
| fire_emblem_three_houses | strategy_map layout: chapter 1 battle grid | 2026-11-29 21:06 | 2026-11-29 21:06 | games/fire_emblem_three_houses.json, games/fire_emblem_three_houses.png | PASS |
| firewatch | open_world layout: the tower hub and first trails (about 5 days) | 2026-11-29 21:06 | 2026-11-29 21:07 | games/firewatch.json, games/firewatch.png | PASS |
| fishing_planet | closed_arena layout: first lake (27 waterways) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/fishing_planet.json, games/fishing_planet.png | PASS |
| flappy_bird | lane_runner layout: the one endless strip | 2026-11-29 21:07 | 2026-11-29 21:07 | games/flappy_bird.json, games/flappy_bird.png | PASS |
| fortnite | battle_royale layout: one island match map | 2026-11-29 21:07 | 2026-11-29 21:07 | games/fortnite.json, games/fortnite.png | PASS |
| forza_horizon_4 | open_world layout: the open map: city, highland, lakes (shown scaled) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/forza_horizon_4.json, games/forza_horizon_4.png | PASS |
| freelancer | star_systems layout: the home region (48 systems) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/freelancer.json, games/freelancer.png | PASS |
| friday_night_funkin | lane_runner layout: week 1, song 1 (7 weeks of 3) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/friday_night_funkin.json, games/friday_night_funkin.png | PASS |
| frostpunk | build_plot layout: the one crater | 2026-11-29 21:07 | 2026-11-29 21:07 | games/frostpunk.json, games/frostpunk.png | PASS |
| frogger | single_screen layout: the one screen: 5 road rows, a median, 5 river rows, 5 bays | 2026-11-29 21:07 | 2026-11-29 21:07 | games/frogger.json, games/frogger.png | PASS |
| dig_dug | single_screen layout: round 1: sky strip and 4 earth bands | 2026-11-29 21:07 | 2026-11-29 21:07 | games/dig_dug.json, games/dig_dug.png | PASS |
| centipede | single_screen layout: the one field and the player strip | 2026-11-29 21:07 | 2026-11-29 21:07 | games/centipede.json, games/centipede.png | PASS |
| breakout | single_screen layout: the one wall | 2026-11-29 21:07 | 2026-11-29 21:07 | games/breakout.json, games/breakout.png | PASS |
| donkey_kong | single_screen layout: screen 1: 6 sloping girders and ladders (4 screens) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/donkey_kong.json, games/donkey_kong.png | PASS |
| 3d_pinball_for_windows_space_cadet | single_screen layout: the one table: zones top to bottom | 2026-11-29 21:07 | 2026-11-29 21:07 | games/3d_pinball_for_windows_space_cadet.json, games/3d_pinball_for_windows_space_cadet.png | PASS |
| angry_birds | single_screen layout: level 1 of 63: launch left, stack right | 2026-11-29 21:07 | 2026-11-29 21:07 | games/angry_birds.json, games/angry_birds.png | PASS |
| five_nights_at_freddy_s | single_screen layout: the office and the rooms the cameras see (11 cameras) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/five_nights_at_freddy_s.json, games/five_nights_at_freddy_s.png | PASS |
| diner_dash | single_screen layout: restaurant 1, level 1 (about 40 levels) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/diner_dash.json, games/diner_dash.png | PASS |
| duck_hunt | single_screen layout: the one scene: sky over a grass strip | 2026-11-29 21:07 | 2026-11-29 21:07 | games/duck_hunt.json, games/duck_hunt.png | PASS |
| adventure_capitalist | single_screen layout: the one list screen (2 more worlds) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/adventure_capitalist.json, games/adventure_capitalist.png | PASS |
| cookie_clicker | single_screen layout: the one screen of three columns | 2026-11-29 21:07 | 2026-11-29 21:07 | games/cookie_clicker.json, games/cookie_clicker.png | PASS |
| balatro | single_screen layout: the one table (8 antes x 3 rounds) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/balatro.json, games/balatro.png | PASS |
| cooking_mama | single_screen layout: one dish: a straight line of tasks (76 dishes) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/cooking_mama.json, games/cooking_mama.png | PASS |
| among_us | hub_and_spokes layout: one ship map: a central room ringed by 14 rooms | 2026-11-29 21:07 | 2026-11-29 21:07 | games/among_us.json, games/among_us.png | PASS |
| dark_souls | interconnected_gated layout: closed first area, then the hub with three ways open at once (about 24 areas) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/dark_souls.json, games/dark_souls.png | PASS |
| bloodborne | interconnected_gated layout: first city area and its shortcuts (17 locations) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/bloodborne.json, games/bloodborne.png | PASS |
| celeste | side_scroll_stage layout: chapter 1: chain of one-screen rooms (30-50 per chapter) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/celeste.json, games/celeste.png | PASS |
| doom | room_chain layout: map 1 of 36: rooms behind colour keys, an exit switch at the end | 2026-11-29 21:07 | 2026-11-29 21:07 | games/doom.json, games/doom.png | PASS |
| counter_strike | team_objective_map layout: one bomb map: two spawns, two target sites, a middle (7 in the pool) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/counter_strike.json, games/counter_strike.png | PASS |
| dredge | islands layout: the start region of 5 archipelagos | 2026-11-29 21:07 | 2026-11-29 21:07 | games/dredge.json, games/dredge.png | PASS |
| anno_1800 | islands layout: the start sea (a second sea listed) | 2026-11-29 21:07 | 2026-11-29 21:07 | games/anno_1800.json, games/anno_1800.png | PASS |
| assassin_s_creed_iv_black_flag | islands layout: the open sea, first region | 2026-11-29 21:07 | 2026-11-29 21:07 | games/assassin_s_creed_iv_black_flag.json, games/assassin_s_creed_iv_black_flag.png | PASS |
| v2 samples | outlines + props (v2): ratchet_and_clank, dead_space, a_short_hike; the other layouts wait for the owner | 2026-11-30 | 2026-11-30 | games/<key>.v2.json+png, levels/<key>.v2.json | PASS (check, layout_to_level --check, test RESULT PASS) |
| v2 round 2 | ratchet_and_clank open air: traced from Picture Maker references (library/refs/layout_ratchet_and_clank_top/_view.png), drop edges, plateau heights, ramps, bridge; --open-air option, sample crash_bandicoot | 2026-11-30 | 2026-11-30 | traced/ratchet_and_clank.json, games/<key>.v2.json+png, levels/<key>.v2.json | PASS (check, layout_to_level --check, test RESULT PASS) |
