# Sound order: what sounds the games need

Made by `tools/sound_order.py` (rerun it after breakdowns or sounds change) from `library/titles/games/*.md`
(446 games). A game asks for a sound when (a) one of its lines that talks about sound, music or
ambience names it (keyword sort; "not allowed" and "not verified" lines skipped), or (b) it needs a mechanic
(`mechanics_needed.json`) whose rule below makes that noise. Each sound counts once per game. "Covered by" names files in
`assets/sounds/` (by id; `<id>_<n>.wav`) that already fit; "engine plays" says whether any engine code or record plays that id.

**Counts are approximate**: the keyword sort misfiles some lines, mechanic rules are guesses about what makes a noise, and
rows overlap. Treat the order as a guide, not an exact tally. All sounds are our own synthesised sounds (`tools/make_sounds.py`),
described by what they do; none copies or imitates any game's sound, jingle, theme or voice.

Self-check: 446 breakdowns read, 6635 sound requests (game x sound), 3778 covered by an existing file, 2857 to be made.

"Ref clips": how many clips in the owner's style reference set (`$ORE_REFS\sounds`, catalogue
`$SOUND_LIBRARY\catalog.json`; named as the style source in `.claude/skills/stream-everything-ps1/motion-sound-voice.md`)
have a title with the same keyword. It hints where his taste has examples to measure (length, attack, pitch centre). Measure
only: never copy, sample, pitch-shift or trace them.

## Table 1. Sound effects (most games first)

| Sound | Kind | Games | What it must sound like | Covered by | Engine plays | Ref clips | Example games |
|---|---|---|---|---|---|---|---|
| footstep | movement | 186 | soft dry step per surface (grass, stone, wood), four variations each | `footstep_grass`, `footstep_stone`, `footstep_wood` | yes | 0 | 1080_snowboarding, a_short_hike, alien_isolation, alien_swarm, amnesia_the_dark_descent, among_us |
| ui_move | UI | 176 | tiny cursor tick | `ui_move` | yes | 3 | 1080_snowboarding, a_short_hike, ace_combat_04_shattered_skies, alien_isolation, alien_swarm, alone_in_the_dark |
| ui_denied | UI | 136 | low buzz for not allowed | `ui_denied` | yes | 4 | a_short_hike, ace_combat_04_shattered_skies, adventure_capitalist, age_of_empires_ii, animal_crossing, armored_core |
| jump | movement | 135 | short rising blip with a soft whoosh | `jump` | yes | 2 | a_short_hike, alien_swarm, alone_in_the_dark, antichamber, apex_legends, assassin_s_creed |
| buy | UI | 133 | coin-drop register ching for buying or selling | `pickup_coin` | yes | 3 | a_short_hike, ace_combat_04_shattered_skies, adventure_capitalist, age_of_empires_ii, animal_crossing, armored_core |
| hit_light | combat | 127 | short light smack | `hit_light` | yes | 15 | 1080_snowboarding, 3d_pinball_for_windows_space_cadet, alien_swarm, angry_birds, apex_legends, armored_core |
| land | movement | 127 | low soft thump on landing | `land` | yes | 0 | a_short_hike, alone_in_the_dark, antichamber, apex_legends, assassin_s_creed, astro_bot |
| ui_back | UI | 123 | falling two-note cancel | `ui_back` | yes | 2 | 1080_snowboarding, a_short_hike, ace_combat_04_shattered_skies, alien_isolation, alien_swarm, animal_crossing |
| ui_select | UI | 122 | bright two-note confirm | `ui_select` | yes | 5 | 1080_snowboarding, a_short_hike, ace_combat_04_shattered_skies, alien_isolation, alien_swarm, animal_crossing |
| hurt | combat | 115 | player hurt: short low buzz-thump (non-vocal) | `hurt` | yes | 27 | 20_minutes_till_dawn, advance_wars, amnesia_the_dark_descent, apex_legends, banjo_kazooie, brawlhalla |
| gunshot | weapons | 114 | short dry crack with a noise tail, a few calibres (pistol, rifle, shotgun) | `shoot` | yes | 8 | 20_minutes_till_dawn, ace_combat_04_shattered_skies, alien_isolation, alien_swarm, angry_birds, armored_core |
| pickup_item | pickups | 107 | soft pop for a generic item, ammo box or loot | to be made | no | 3 | 1080_snowboarding, 20_minutes_till_dawn, ace_combat_04_shattered_skies, advance_wars, armored_core, back_4_blood |
| player_death | combat | 107 | player defeated: falling tone and a thud | to be made | no | 10 | 20_minutes_till_dawn, advance_wars, apex_legends, asteroids, banjo_kazooie, battle_chess |
| score_tick | UI | 101 | fast counting ticks for a score tally | to be made | no | 0 | 3d_pinball_for_windows_space_cadet, ace_combat_04_shattered_skies, adventure_capitalist, balatro, baldur_s_gate_3, beat_saber |
| projectile_hit | weapons | 90 | bullet or arrow hits a wall or target | `projectile_hit` | yes | 1 | 20_minutes_till_dawn, ace_combat_04_shattered_skies, alien_isolation, alien_swarm, angry_birds, apex_legends |
| game_over | feedback | 86 | falling sad sting | `game_over` | yes | 5 | asteroids, banjo_kazooie, bioshock, bloons_td_6, bomberman, bookworm |
| door_open | doors and switches | 82 | creaky wooden door opening | `door_open` | yes | 14 | advance_wars, amnesia_the_dark_descent, among_us, animal_crossing, baba_is_you, back_4_blood |
| pickup_coin | pickups | 82 | short bright coin blip | `pickup_coin` | yes | 1 | a_short_hike, adventure_capitalist, alien_swarm, balatro, banjo_kazooie, bejeweled |
| explosion | weapons | 72 | big noise burst with a low rumble tail | `explosion` | yes | 15 | 20_minutes_till_dawn, alien_swarm, angry_birds, armored_core, asteroids, back_4_blood |
| notify | UI | 71 | quest, mission or objective update chime | to be made | no | 2 | 3d_pinball_for_windows_space_cadet, a_short_hike, ace_combat_04_shattered_skies, adventure_capitalist, alien_swarm, anno_1800 |
| engine | vehicles | 66 | engine loop that pitches with speed, idle and rev | to be made | no | 3 | battlefield_1942, borderlands, burnout_3_takedown, call_of_duty_4_modern_warfare, call_of_duty_warzone, carmageddon |
| level_clear | feedback | 66 | cheerful short fanfare at the end of a level | `level_clear`, `goal_reached` | yes | 7 | 1080_snowboarding, 3d_pinball_for_windows_space_cadet, ace_combat_04_shattered_skies, anno_1800, assassin_s_creed, baba_is_you |
| place_block | environment | 66 | block or piece placed thock, building snap | `land` | yes | 2 | a_short_hike, age_of_empires_ii, anno_1800, antichamber, ark_survival_evolved, besiege |
| menu_open | UI | 64 | paper or panel swish when the map, inventory or menu opens | to be made | no | 0 | a_short_hike, alone_in_the_dark, amnesia_the_dark_descent, apex_legends, armored_core, baldur_s_gate_3 |
| swim | movement | 63 | water stroke splash and bubbles | `swim_splash` | yes | 0 | a_short_hike, ark_survival_evolved, assassin_s_creed_iv_black_flag, astro_bot, banjo_kazooie, call_of_duty_warzone |
| underwater | movement | 61 | muffled bubble burble while under water, short gasp-like tone on surfacing | to be made | no | 0 | a_short_hike, ark_survival_evolved, assassin_s_creed_iv_black_flag, astro_bot, banjo_kazooie, call_of_duty_warzone |
| pickup_gem | pickups | 60 | sparkly two-tone gem chime | `pickup_gem` | yes | 5 | a_short_hike, alien_swarm, banjo_kazooie, bejeweled, bomberman, brawlhalla |
| climb | movement | 59 | hand-grab tap on a ladder rung or ledge | `climb` | yes | 2 | a_short_hike, alone_in_the_dark, apex_legends, assassin_s_creed, astro_bot, back_4_blood |
| door_close | doors and switches | 59 | door shutting thud | to be made | no | 0 | advance_wars, amnesia_the_dark_descent, animal_crossing, baba_is_you, banjo_kazooie, battle_chess |
| shell | weapons | 56 | small bright tinkle of a falling shell | to be made | no | 0 | ace_combat_04_shattered_skies, alien_isolation, alien_swarm, assassin_s_creed_iv_black_flag, astro_bot, blazing_angels_squadrons_of_wwii |
| boss_roar | creatures | 54 | low synthetic roar (non-vocal) | `boss_roar` | yes | 2 | ace_combat_04_shattered_skies, banjo_kazooie, borderlands, brotato, clicker_heroes, conker_s_bad_fur_day |
| extra_life | pickups | 53 | happy jingle for an extra life | to be made | no | 0 | asteroids, banjo_kazooie, bloons_td_6, bomberman, candy_crush_saga, commando |
| magic_cast | magic | 53 | shimmering bell sweep | `magic_cast` | yes | 4 | battle_chess, castle_crashers, chrono_trigger, clicker_heroes, destiny_2, devil_may_cry |
| weather | environment | 53 | rain loop, thunder clap, wind gust | to be made | no | 8 | 1080_snowboarding, ace_combat_04_shattered_skies, advance_wars, ark_survival_evolved, battlefield_1942, call_of_duty_warzone |
| achievement | UI | 52 | short bright unlock sparkle | `secret_found` | no | 1 | 3d_pinball_for_windows_space_cadet, a_short_hike, alien_swarm, asteroids, back_4_blood, bookworm |
| armour_hit | combat | 52 | metallic clink when armour or an energy shield soaks a hit; shield-break shatter | to be made | no | 0 | age_of_empires_ii, apex_legends, bloodborne, crimson_skies, crysis, cyberpunk_2077 |
| throw | combat | 51 | throw whoosh, then a thunk where it lands | `swing` | yes | 2 | alone_in_the_dark, amnesia_the_dark_descent, assassin_s_creed, battlefield_1942, besiege, brawlhalla |
| swing | combat | 49 | air swish of a weapon or fist | `swing` | yes | 6 | 1080_snowboarding, assassin_s_creed, battle_chess, beat_saber, brawlhalla, chrono_trigger |
| checkpoint | feedback | 48 | soft chime when progress is saved | `checkpoint` | yes | 3 | age_of_empires_ii, alone_in_the_dark, astro_bot, battle_chess, besiege, civilization |
| glide | movement | 48 | steady soft wind rush loop while gliding or flying | to be made | no | 0 | a_short_hike, angry_birds, banjo_kazooie, besiege, celeste, crysis |
| trap | doors and switches | 48 | trap spring snap, spike clang, saw whirr | to be made | no | 1 | banjo_kazooie, castlevania_64, contra, crash_bandicoot, dead_cells, deep_rock_galactic |
| reload | weapons | 47 | two metal clicks and a slide | to be made | no | 0 | 20_minutes_till_dawn, advance_wars, angry_birds, back_4_blood, borderlands, buzz_the_music_quiz |
| powerup | pickups | 46 | rising arpeggio for a power-up | `powerup` | yes | 1 | adventure_capitalist, banjo_kazooie, bloons_td_6, bomberman, candy_crush_saga, carmageddon |
| timer_warn | UI | 45 | urgent ticking when time runs low, buzzer at zero | to be made | no | 5 | balatro, bayonetta, beat_saber, bomberman, buzz_the_music_quiz, cooking_mama |
| enemy_alert | creatures | 44 | sharp alert stab when an enemy notices you | `enemy_alert` | yes | 0 | ace_combat_04_shattered_skies, alien_isolation, back_4_blood, command_and_conquer, crysis, day_of_the_tentacle |
| monster_idle | creatures | 44 | low growl, chitter or gurgle for monsters nearby, a few voices | to be made | no | 9 | alien_isolation, back_4_blood, banjo_kazooie, brotato, conker_s_bad_fur_day, crash_bandicoot |
| hit_heavy | combat | 43 | heavy crunching thump | `hit_heavy` | yes | 7 | 1080_snowboarding, 20_minutes_till_dawn, assassin_s_creed, brawlhalla, brotato, dance_dance_revolution |
| crowd | environment | 42 | synth crowd cheer and boo | to be made | no | 8 | armored_core, bomberman, buzz_the_music_quiz, dead_rising_2_case_zero, dishonored, dr_mario |
| block | combat | 41 | dull shield knock | `block` | yes | 2 | angry_birds, antichamber, apex_legends, beat_saber, besiege, castle_crashers |
| level_up | feedback | 40 | rising arpeggio when the player levels up | `powerup` | yes | 2 | alien_swarm, ark_survival_evolved, balatro, besiege, borderlands, brawlhalla |
| magic_impact | magic | 39 | sparkle burst where a spell lands | `projectile_hit` | yes | 2 | castle_crashers, clicker_heroes, devil_may_cry, diablo, diablo_ii, dishonored |
| boost | vehicles | 38 | boost whoosh and roar | to be made | no | 0 | antichamber, ark_survival_evolved, armored_core, astro_bot, bloons_td_6, burnout_3_takedown |
| fire | environment | 38 | crackling fire loop and a torch whoosh | to be made | no | 4 | ark_survival_evolved, besiege, cookie_clicker, dayz, dungeon_master, dwarf_fortress |
| craft | UI | 37 | hammer tap and a done chime when an item is crafted | to be made | no | 0 | ark_survival_evolved, bioshock, cooking_mama, cyberpunk_2077, day_of_the_tentacle, dayz |
| status_tick | combat | 37 | poison bubble, burn crackle, freeze crystal tick per status hit | to be made | no | 2 | 20_minutes_till_dawn, bookworm, castlevania_symphony_of_the_night, dauntless, dead_cells, deep_rock_galactic |
| text_blip | UI | 35 | per-letter dialogue blip, a few pitches for different speakers | to be made | no | 3 | baldur_s_gate_3, breakout, catan, clubhouse_games_51_worldwide_classics, conker_s_bad_fur_day, crimson_skies |
| aircraft | vehicles | 34 | propeller or jet loop; helicopter rotor chop | to be made | no | 1 | ace_combat_04_shattered_skies, alien_swarm, angry_birds, banjo_kazooie, besiege, blazing_angels_squadrons_of_wwii |
| crash | vehicles | 34 | metal crunch and scrape on a crash | to be made | no | 0 | 1080_snowboarding, assassin_s_creed_iv_black_flag, battlefield_1942, burnout_3_takedown, carmageddon, cities_skylines |
| countdown | UI | 33 | three beeps and a higher go beep | to be made | no | 3 | alien_isolation, armored_core, bayonetta, bomberman, cooking_mama, diddy_kong_racing |
| dash | movement | 33 | fast air whoosh | `dash` | yes | 3 | alien_swarm, armored_core, brawlhalla, castle_crashers, celeste, crazy_taxi |
| machine_move | doors and switches | 32 | moving platform or elevator hum and clank | to be made | no | 6 | anno_1800, astro_bot, braid, castlevania_64, crash_bandicoot, dance_dance_revolution |
| enemy_die | creatures | 30 | enemy defeated: pop and falling tone | `enemy_die` | yes | 2 | among_us, apex_legends, banjo_kazooie, brotato, conker_s_bad_fur_day, crash_bandicoot |
| button | doors and switches | 29 | small button or pressure plate click | `lever` | yes | 3 | call_of_duty_warzone, castlevania_64, conker_s_bad_fur_day, crysis, day_of_the_tentacle, doom |
| skid | vehicles | 29 | tyre screech on a drift or hard brake | to be made | no | 2 | burnout_3_takedown, carmageddon, conker_s_bad_fur_day, crazy_taxi, diddy_kong_racing, dogz |
| creature_attack | creatures | 28 | snap, bite or screech as a creature attacks | to be made | no | 7 | banjo_kazooie, brotato, conker_s_bad_fur_day, crash_bandicoot, cuphead, dead_rising_2_case_zero |
| empty_click | weapons | 27 | dry tiny click when out of ammo | to be made | no | 0 | 20_minutes_till_dawn, advance_wars, back_4_blood, borderlands, call_of_duty_warzone, conker_s_bad_fur_day |
| fish | environment | 27 | line cast whip, plop, reel clicks, bite tug | to be made | no | 0 | a_short_hike, animal_crossing, assassin_s_creed_iv_black_flag, battle_chess, clubhouse_games_51_worldwide_classics, dayz |
| lever | doors and switches | 27 | lever or switch clunk | `lever` | yes | 3 | among_us, castlevania_64, conker_s_bad_fur_day, crysis, day_of_the_tentacle, doom |
| pet_happy | creatures | 27 | happy chirp or purr when a pet or companion is pleased | to be made | no | 5 | baba_is_you, baldur_s_gate_3, cyberpunk_2077, dead_or_alive_xtreme_beach_volleyball, digimon_world, dogz |
| round | feedback | 27 | round start bell and round end gong; announcer call as text plus a sting | to be made | no | 3 | apex_legends, balatro, command_and_conquer, crysis, doki_doki_literature_club, duck_hunt |
| charge | combat | 26 | rising hum while charging, release burst | to be made | no | 1 | 3d_pinball_for_windows_space_cadet, angry_birds, dauntless, dragon_ball_z_budokai_tenkaichi_3, dynasty_warriors_2, eve_online |
| combo | combat | 26 | rising pitched tick per combo step | to be made | no | 0 | 1080_snowboarding, assassin_s_creed, brawlhalla, dance_dance_revolution, devil_may_cry, double_dragon |
| stalker | creatures | 26 | heartbeat and a rising hiss when the hunter is close | to be made | no | 0 | advance_wars, amnesia_the_dark_descent, asteroids, baba_is_you, back_4_blood, castlevania_64 |
| radar | UI | 25 | radar or scanner sweep beep | to be made | no | 0 | ace_combat_04_shattered_skies, age_of_empires_ii, bioshock, blazing_angels_squadrons_of_wwii, death_stranding, dota_2 |
| board_roll | movement | 24 | rolling wheels or ski carve loop, grind scrape, trick land clack | to be made | no | 2 | 1080_snowboarding, balatro, celeste, dogz, golf_with_your_friends, hotline_miami |
| chest_open | doors and switches | 24 | chest lid creak and a sparkle | `chest_open` | yes | 0 | a_short_hike, balatro, chrono_trigger, civilization, crash_bandicoot, crash_team_racing |
| secret | feedback | 24 | mysterious rising sparkle | `secret_found` | no | 0 | a_short_hike, banjo_kazooie, bomberman, dodonpachi, doom, dungeon_master |
| animal | creatures | 23 | synth animal calls: moo, cluck, bark, neigh, bird chirp | to be made | no | 16 | ark_survival_evolved, digimon_world, dogz, duck_hunt, elden_ring, elite_dangerous |
| goal | feedback | 23 | goal or lap-finish ding | `goal_reached` | no | 1 | 1080_snowboarding, banjo_kazooie, candy_crush_saga, crash_team_racing, diddy_kong_racing, everybody_s_golf |
| horn | vehicles | 23 | car horn honk; siren loop for police | to be made | no | 1 | burnout_3_takedown, carmageddon, catan, cities_skylines, diddy_kong_racing, don_t_starve |
| pause | UI | 23 | soft pause chime | `pause` | yes | 0 | 3d_pinball_for_windows_space_cadet, animal_crossing, dance_dance_revolution, diddy_kong_racing, donkey_kong_64, firewatch |
| teleport | movement | 22 | shimmering up-down sweep | to be made | no | 4 | antichamber, asteroids, crash_team_racing, dead_cells, diablo, diablo_ii |
| ball | environment | 21 | ball kick, bounce, net swish, whistle | to be made | no | 7 | 3d_pinball_for_windows_space_cadet, clubhouse_games_51_worldwide_classics, fifa_23, fifa_street, galaga, golf_with_your_friends |
| mine | environment | 21 | pick on stone and wood chop | `footstep_stone`, `footstep_wood` | yes | 1 | alien_swarm, animal_crossing, cannon_fodder, elite_dangerous, eve_online, f_zero |
| stamina_out | movement | 21 | tired low puff when stamina runs out | to be made | no | 0 | bloodborne, dauntless, death_stranding, diablo_ii, dungeon_master, elden_ring |
| heal | combat | 20 | soft rising sparkle when healed | `pickup_heart` | yes | 10 | apex_legends, back_4_blood, bioshock, bomberman, call_of_duty_warzone, cyberpunk_2077 |
| pickup_key | pickups | 20 | small metal key jingle | `pickup_key` | yes | 2 | 3d_pinball_for_windows_space_cadet, banjo_kazooie, braid, castlevania_64, doom, fatal_frame |
| water | environment | 20 | splash, drip and flowing water | `swim_splash` | yes | 5028 | dear_esther, doom, firewatch, fishing_planet, frogger, grand_theft_auto_iii |
| double_jump | movement | 18 | second, higher jump blip with a small flutter | to be made | no | 0 | bayonetta, castle_crashers, cyberpunk_2077, dead_cells, devil_may_cry, duck_hunt |
| revive | combat | 17 | warm rising chord when a downed ally gets up | to be made | no | 0 | back_4_blood, borderlands, castle_crashers, deep_rock_galactic, fez, fortnite |
| rhythm_hit | feedback | 17 | note hit tick, perfect sparkle, miss thud | to be made | no | 0 | asteroids, beat_saber, centipede, cooking_mama, dance_dance_revolution, doki_doki_literature_club |
| alarm | environment | 16 | alarm wail or warning klaxon | to be made | no | 2 | ace_combat_04_shattered_skies, among_us, ark_survival_evolved, bioshock, bookworm, deep_rock_galactic |
| dig | environment | 16 | shovel dig and soil thud | `footstep_grass` | yes | 1 | battle_chess, bloons_td_6, clicker_heroes, dayz, digimon_world, don_t_starve |
| door_locked | doors and switches | 16 | rattle of a locked door | `door_locked` | yes | 1 | braid, castlevania_64, doom, fatal_frame, fez, guitar_hero |
| low_health | feedback | 16 | slow warning beep when health is low | to be made | no | 1 | advance_wars, cuphead, friday_night_funkin, kill_switch, medievil, nethack |
| slide | movement | 16 | scraping slide noise, 0.4 s | to be made | no | 7 | 1080_snowboarding, apex_legends, celeste, crash_team_racing, destiny_2, kirby_s_adventure |
| cook | environment | 15 | sizzle loop and a done ding | to be made | no | 2 | ark_survival_evolved, cookie_clicker, green_hell, my_summer_car, no_man_s_sky, overcooked |
| weapon_switch | weapons | 15 | quick cloth and metal rattle | to be made | no | 1 | factorio, goldeneye_007, guitar_hero, hollow_knight, just_cause_2, layers_of_fear |
| game_start | feedback | 14 | bright start sting | `game_start`, `new_game_loaded` | yes | 3 | buzz_the_music_quiz, five_nights_at_freddy_s, friday_night_funkin, galaga, gradius, pac_man |
| grapple | movement | 13 | rope fire zip, then a metal clack when it catches | to be made | no | 0 | buzz_the_music_quiz, just_cause_2, metroid_prime, persona_5, quake_iii_arena, sekiro_shadows_die_twice |
| parry | combat | 13 | bright metal ring with a tiny freeze | to be made | no | 0 | cuphead, dead_cells, elden_ring, fight_night_round_3, hollow_knight, nier_automata |
| pickup_heart | pickups | 13 | warm rising health chime | `pickup_heart` | yes | 10 | amnesia_the_dark_descent, asteroids, bioshock, bomberman, fatal_frame, five_nights_at_freddy_s |
| footstep_more | movement | 12 | steps on metal (clang), snow (crunch), sand (hiss), water (slosh), carpet (thud) | to be made | no | 4 | 1080_snowboarding, animal_crossing, call_of_duty_warzone, euro_truck_simulator_2, lego_island, mechwarrior_2_31st_century_combat |
| machine | environment | 12 | factory or conveyor hum loop, clanks | to be made | no | 1 | anno_1800, bioshock, command_and_conquer, dwarf_fortress, factorio, farming_simulator_22 |
| time_fx | magic | 12 | slowed reverse whoosh for bullet time, rewind or time stop | to be made | no | 0 | alien_swarm, blazing_angels_squadrons_of_wwii, braid, detroit_become_human, fifa_street, forza_horizon_4 |
| lockpick | doors and switches | 11 | tiny pin clicks and a clunk when it opens; keypad beeps | to be made | no | 1 | alien_isolation, alien_swarm, bioshock, deus_ex, nier_automata, night_trap |
| ping | UI | 11 | map ping blip | to be made | no | 0 | apex_legends, call_of_duty_warzone, chrome_dinosaur_runner, deep_rock_galactic, diablo_ii, midnight_club_street_racing |
| break | doors and switches | 10 | wood or crate smash, glass shatter, brick crumble | to be made | no | 19 | angry_birds, apex_legends, bomberman, guitar_hero, gwent_the_witcher_card_game, sly_cooper_and_the_thievius_raccoonus |
| instrument | environment | 10 | playable instrument notes: a few pitched tones | to be made | no | 38 | donkey_kong_64, guitar_hero, halo_combat_evolved, osu, outer_wilds, pokemon_snap |
| summon | magic | 10 | low swell and a pop as something appears | to be made | no | 1 | 20_minutes_till_dawn, bayonetta, diablo_ii, dungeon_crawl_stone_soup, final_fantasy_vii, kingdom_hearts |
| critical | combat | 9 | sharp extra crack on a critical hit | to be made | no | 1 | borderlands, brotato, elden_ring, fallout_3, final_fantasy_vii, pokemon_red_and_blue |
| rocket | weapons | 9 | rocket launch whoosh with a hiss trail | to be made | no | 0 | ace_combat_04_shattered_skies, call_of_duty_4_modern_warfare, call_of_duty_warzone, cyberpunk_2077, into_the_breach, lego_island |
| transform | magic | 8 | warbling rising sweep for a transformation, evolve or grow and shrink | `powerup` | yes | 0 | 20_minutes_till_dawn, digimon_world, factorio, layers_of_fear, pokemon_red_and_blue, temtem |
| zip_swing | movement | 8 | cable zip loop or a vine creak and whoosh on a swing | to be made | no | 0 | dead_rising_2_case_zero, overlord, sly_cooper_and_the_thievius_raccoonus, the_legend_of_zelda_a_link_to_the_past, the_legend_of_zelda_ocarina_of_time, the_simpsons_game |
| auto_fire | weapons | 7 | machine-gun loop of rapid cracks with a clean stop | `shoot` | yes | 0 | call_of_duty_4_modern_warfare, call_of_duty_warzone, cuphead, puzzle_bobble, smite, touhou_koumakyou_the_embodiment_of_scarlet_devil |
| bow | weapons | 7 | string stretch creak and a twang | `shoot` | yes | 1 | apex_legends, command_and_conquer, mortal_kombat, overlord, panzer_dragoon, rivals_of_aether |
| card | UI | 7 | card draw flick, card play slap, shuffle riffle | to be made | no | 12 | balatro, gwent_the_witcher_card_game, hearthstone, magic_the_gathering_arena, monster_train, ski_or_die |
| fall_respawn | movement | 7 | falling whistle and a soft pop on respawn | to be made | no | 0 | chrome_dinosaur_runner, crash_bandicoot, hotline_miami, jak_and_daxter_the_precursor_legacy, steep, super_meat_boy |
| portal | doors and switches | 7 | humming swirl loop and a whoosh on entry | to be made | no | 0 | antichamber, diablo, diablo_ii, path_of_exile, the_talos_principle, torchlight |
| spaceship | vehicles | 7 | ship thrust hum and a hyperspace swoosh | to be made | no | 0 | asteroids, dredge, elite_dangerous, eve_online, freelancer, kerbal_space_program |
| boat | vehicles | 6 | outboard motor and bow splashes | to be made | no | 1 | fishing_planet, grand_theft_auto_iii, my_summer_car, no_man_s_sky, the_legend_of_zelda_skyward_sword, the_witcher_3_wild_hunt |
| bump | movement | 6 | dull thud into a wall | `bump` | yes | 4 | 3d_pinball_for_windows_space_cadet, breakout, fall_guys, kirby_s_pinball_land, pinball_fantasies, pong |
| jump_scare | feedback | 6 | loud harsh stab for a scare | to be made | no | 14 | dead_space, doki_doki_literature_club, layers_of_fear, outlast, p_t, rollercoaster_tycoon |
| jetpack | movement | 5 | rough hissing thrust loop with a start and a stop | to be made | no | 1 | armored_core, jetpack_joyride, outer_wilds, sekiro_shadows_die_twice, starsiege_tribes |
| bounce | movement | 4 | springy boing | to be made | no | 2 | fall_guys, kirby_s_pinball_land, sonic_the_hedgehog, supersonic_acrobatic_rocket_powered_battle_cars |
| dice | UI | 4 | dice rattle and roll clatter | to be made | no | 1 | baldur_s_gate_3, catan, clubhouse_games_51_worldwide_classics, skate_3 |
| push_block | doors and switches | 4 | stone scrape while pushing | to be made | no | 1 | dogz, olliolli, valheim, you_don_t_know_jack |
| slot_spin | UI | 4 | reel spin clicks and a win ding | to be made | no | 9 | destiny_2, grand_theft_auto_iii, grand_theft_auto_san_andreas, grand_theft_auto_v |
| artillery | weapons | 3 | distant thump and a falling whistle | `explosion` | yes | 0 | secret_of_mana, sid_meier_s_pirates, unreal_tournament |
| ground_pound | movement | 3 | falling whistle then a heavy thud | to be made | no | 1 | banjo_kazooie, super_mario_64, super_mario_bros |
| laser | weapons | 3 | buzzing zap or beam hum | to be made | no | 6 | galaga, kirby_s_adventure, metroid_prime |
| overheat | weapons | 3 | steam hiss and a locked buzz when a weapon overheats | to be made | no | 0 | among_us, armored_core, dead_space |
| pinball | environment | 3 | flipper clack, bumper ding, ball roll | to be made | no | 0 | 3d_pinball_for_windows_space_cadet, kirby_s_pinball_land, pinball_fantasies |
| wanted | feedback | 3 | tense siren sting when the wanted level rises; jail door clank | to be made | no | 1 | crimson_skies, theme_park, what_remains_of_edith_finch |
| boomerang | weapons | 2 | whirring loop that comes and goes | to be made | no | 0 | the_legend_of_zelda, the_legend_of_zelda_a_link_to_the_past |
| mech | vehicles | 2 | heavy servo stomp and whine | to be made | no | 1 | into_the_breach, tomodachi_life |
| photo | UI | 2 | camera shutter click | to be made | no | 3 | phasmophobia, pokemon_snap |
| takedown | combat | 2 | quiet muffled grab and thump | to be made | no | 0 | cyberpunk_2077, uncharted_2_among_thieves |
| door_metal | doors and switches | 1 | sliding metal or sci-fi door hiss | to be made | no | 3 | donkey_kong_64 |
| vehicle_enter | vehicles | 1 | door click and engine start | to be made | no | 0 | farming_simulator_22 |

## Table 2. Music and ambience (most games first)

| Sound | Kind | Games | What it must sound like | Covered by | Engine plays | Ref clips | Example games |
|---|---|---|---|---|---|---|---|
| music_explore | music | 375 | calm walking loop while exploring | `music_walk` | yes | 5 | 1080_snowboarding, 3d_pinball_for_windows_space_cadet, a_short_hike, advance_wars, adventure_capitalist, age_of_empires_ii |
| amb_field | ambience | 80 | outdoor field with birds and wind | `ambience_garden` | yes | 2 | a_short_hike, amnesia_the_dark_descent, anno_1800, assassin_s_creed_iv_black_flag, astro_bot, bloodborne |
| game_over_music | music | 78 | short game over sting | `game_over` | yes | 0 | asteroids, banjo_kazooie, bloons_td_6, bomberman, breakout, candy_crush_saga |
| music_town | music | 70 | warm cheerful town or shop loop | to be made | no | 2 | ace_combat_04_shattered_skies, adventure_capitalist, animal_crossing, armored_core, astro_bot, borderlands |
| amb_forest_night | ambience | 64 | insects, owls and a night breeze | to be made | no | 1 | animal_crossing, ark_survival_evolved, castlevania_64, chrome_dinosaur_runner, cookie_clicker, cooking_mama |
| amb_water | ambience | 63 | waves, a river or a beach | to be made | no | 0 | a_short_hike, animal_crossing, ark_survival_evolved, assassin_s_creed_iv_black_flag, astro_bot, banjo_kazooie |
| music_story | music | 45 | slow sad or tender story cue for cutscenes | to be made | no | 4 | ace_combat_04_shattered_skies, alone_in_the_dark, baldur_s_gate_3, beat_saber, blazing_angels_squadrons_of_wwii, castlevania_symphony_of_the_night |
| music_boss | music | 43 | heavy driving boss loop | to be made | no | 0 | balatro, banjo_kazooie, bloodborne, brotato, chrono_trigger, conker_s_bad_fur_day |
| music_battle | music | 42 | faster tense battle loop | to be made | no | 3 | baldur_s_gate_3, battle_chess, battlefield_1942, bayonetta, brotato, castle_crashers |
| music_rhythm | music | 42 | full songs with a steady tempo map for rhythm play | to be made | no | 0 | 3d_pinball_for_windows_space_cadet, assassin_s_creed_iv_black_flag, battlefield_1942, beat_saber, buzz_the_music_quiz, conker_s_bad_fur_day |
| victory_jingle | music | 41 | short win jingle | `level_clear` | yes | 1 | banjo_kazooie, bomberman, civilization, diddy_kong_racing, dig_dug, digimon_world |
| amb_storm | ambience | 39 | rain and thunder loop | to be made | no | 7 | advance_wars, ark_survival_evolved, battlefield_1942, call_of_duty_warzone, crysis, dear_esther |
| music_race | music | 33 | fast upbeat race loop | to be made | no | 0 | 1080_snowboarding, ace_combat_04_shattered_skies, blazing_angels_squadrons_of_wwii, cities_skylines, crash_team_racing, cyberpunk_2077 |
| music_overworld | music | 31 | bright travelling loop for a world map or open world | to be made | no | 0 | assassin_s_creed_iv_black_flag, borderlands, castle_crashers, castlevania_64, cyberpunk_2077, digimon_world |
| music_stealth | music | 26 | quiet pulsing stealth loop that rises when spotted | to be made | no | 0 | advance_wars, baba_is_you, crysis, death_stranding, dishonored, dungeon_crawl_stone_soup |
| music_horror | music | 25 | low droning tension bed | to be made | no | 2 | advance_wars, alone_in_the_dark, baba_is_you, castlevania_64, dayz, dishonored |
| amb_space | ambience | 24 | ship hum and space drone | to be made | no | 2 | celeste, crysis, dead_space, dr_mario, dredge, elite_dangerous |
| amb_city | ambience | 21 | distant traffic and city hum | to be made | no | 0 | burnout_3_takedown, catan, cities_skylines, crazy_taxi, cyberpunk_2077, diddy_kong_racing |
| amb_underwater | ambience | 18 | muffled underwater drone | to be made | no | 0 | ark_survival_evolved, assassin_s_creed_iv_black_flag, centipede, dead_cells, deep_rock_galactic, devil_may_cry |
| amb_wind_snow | ambience | 17 | cold wind for snow, mountains and desert | to be made | no | 4 | ark_survival_evolved, dayz, dear_esther, dwarf_fortress, fishing_planet, frostpunk |
| amb_room | ambience | 16 | quiet indoor room tone | `ambience_room` | no | 0 | animal_crossing, braid, call_of_duty_warzone, dead_rising_2_case_zero, forza_horizon_4, frostpunk |
| amb_dungeon | ambience | 15 | cave drips and low air | `ambience_dungeon` | no | 0 | 20_minutes_till_dawn, alien_isolation, alone_in_the_dark, amnesia_the_dark_descent, dear_esther, diablo |
| music_dungeon | music | 12 | low dark dungeon or cave loop | to be made | no | 0 | 20_minutes_till_dawn, alien_isolation, conker_s_bad_fur_day, dear_esther, diablo, five_nights_at_freddy_s |
| amb_crowd | ambience | 11 | stadium or arena crowd bed | to be made | no | 3 | clubhouse_games_51_worldwide_classics, fifa_23, fight_night_round_3, nba_2k11, nba_jam, nba_street |
| music_menu | music | 9 | slow calm title loop | `music_title` | no | 0 | friday_night_funkin, frogger, nba_2k11, sid_meier_s_pirates, super_smash_bros_melee, supersonic_acrobatic_rocket_powered_battle_cars |
| amb_horror | ambience | 8 | dark drone and odd creaks | to be made | no | 3 | amnesia_the_dark_descent, diablo, fatal_frame, five_nights_at_freddy_s, layers_of_fear, p_t |
| music_layers | music | 8 | adaptive layers that come in with danger or speed | to be made | no | 1 | dear_esther, friday_night_funkin, guitar_hero, journey, parappa_the_rapper, proteus |
| music_puzzle | music | 8 | light thinking loop | to be made | no | 0 | buzz_the_music_quiz, celeste, gwent_the_witcher_card_game, mega_man_2, resident_evil, tetris |
| amb_factory | ambience | 7 | machine hall drone | to be made | no | 1 | anno_1800, command_and_conquer, dwarf_fortress, farming_simulator_22, limbo, quake |

## Table 3. Per mechanic

Every mechanic in `library/mechanics.json` that makes a noise of its own, with the sound events it needs. "Games" is from
`mechanics_needed.json`. "Plays today" lists the sound ids called in the engine files its `where` names (empty: nothing found there).

| Mechanic | Games | Sound events | Covered | Plays today (in its files) |
|---|---|---|---|---|
| walking | 142 | footstep | 1 of 1 |  |
| jumping | 125 | jump, land | 2 of 2 | block, bump, chest_open, climb, dash, door_open, footstep_grass, footstep_stone, footstep_wood, game_start, hit_heavy, hit_light, jump, land, level_clear, lever, magic_cast, new_game_loaded, pause, pickup_coin, pickup_gem, powerup, swing, ui_back, ui_denied, ui_move, ui_select |
| difficulty | 103 | ui_move, ui_select, ui_back | 3 of 3 |  |
| score | 74 | score_tick | 0 of 1 | game_over, level_clear, ui_back, ui_denied, ui_move, ui_select |
| climbing | 54 | climb | 1 of 1 | climb, dash, hit_heavy, jump, swing |
| lives | 53 | extra_life, player_death, game_over, game_over_music | 2 of 4 | game_over, level_clear, ui_back, ui_denied, ui_move, ui_select |
| shooting | 52 | gunshot, projectile_hit, shell | 2 of 3 | hit_heavy, pickup_coin, pickup_heart |
| armour | 51 | armour_hit | 0 of 1 |  |
| day-night | 51 | amb_forest_night | 0 of 1 | block, chest_open, door_open, footstep_grass, footstep_stone, footstep_wood, hit_heavy, hit_light, jump, land, magic_cast, pickup_coin, pickup_gem, powerup, swing, ui_back, ui_denied, ui_move, ui_select |
| shops | 50 | buy, ui_denied, music_town | 2 of 3 | pickup_coin, ui_denied, ui_select |
| crouch | 49 | footstep | 1 of 1 | climb, dash, hit_heavy, jump, swing |
| swimming | 45 | swim, underwater, amb_water | 1 of 3 |  |
| upgrades | 44 | buy, ui_denied | 2 of 2 | hit_heavy, level_clear, pickup_coin, pickup_heart, ui_denied, ui_select |
| hazards | 43 | trap, hurt | 1 of 2 |  |
| use-item-on | 43 | pickup_item | 0 of 1 | bump, game_start, jump, land, level_clear, lever, new_game_loaded, pause, pickup_coin, ui_back, ui_select |
| inventory | 41 | menu_open, ui_move | 1 of 2 | pickup_coin, ui_denied, ui_select |
| sprint | 41 | footstep | 1 of 1 | pickup_coin |
| throwing | 40 | throw | 1 of 1 | hit_heavy, pickup_coin, pickup_heart |
| economy | 38 | buy, ui_denied | 2 of 2 | level_clear, pickup_coin, ui_denied |
| weather | 38 | weather, amb_storm | 0 of 2 |  |
| magic-spells | 36 | magic_cast, magic_impact | 2 of 2 |  |
| blocking | 35 | block | 1 of 1 | enemy_alert, hit_heavy, swing |
| one-hit-death | 34 | hurt, player_death | 1 of 2 |  |
| power-ups | 33 | powerup | 1 of 1 |  |
| stats | 33 | level_up | 1 of 1 | magic_cast, powerup, ui_select |
| missions | 32 | notify, level_clear | 1 of 2 | game_over, level_clear |
| move-in-out | 32 | door_open, door_close | 1 of 2 | ui_select |
| vehicle-only | 30 | engine | 0 of 1 |  |
| building | 28 | place_block | 1 of 1 |  |
| checkpoints | 28 | checkpoint | 1 of 1 | checkpoint, pickup_coin |
| city-zoning | 28 | place_block | 1 of 1 |  |
| ammo | 27 | reload, empty_click, pickup_item | 0 of 3 | hit_heavy, pickup_coin, pickup_heart |
| combos | 26 | swing, hit_light, hit_heavy, combo | 3 of 4 | enemy_alert, hit_heavy, swing |
| pickups | 26 | pickup_coin, pickup_gem | 2 of 2 |  |
| quests | 26 | notify | 0 of 1 | game_over, level_clear |
| achievements | 24 | achievement | 1 of 1 |  |
| aiming | 24 | gunshot, projectile_hit | 2 of 2 | hit_heavy, jump, pickup_coin, pickup_heart |
| flight-only | 24 | glide, aircraft | 0 of 2 |  |
| status-effects | 23 | status_tick | 0 of 1 |  |
| boost | 22 | boost | 0 of 1 | land, ui_select |
| bosses | 22 | enemy_die, monster_idle, creature_attack, boss_roar, music_boss | 2 of 5 |  |
| crafting | 22 | craft | 0 of 1 |  |
| fast-travel | 22 | music_overworld | 0 of 1 |  |
| stamina | 22 | stamina_out | 0 of 1 |  |
| game-over | 21 | game_over, game_over_music | 2 of 2 | game_over, level_clear, ui_back, ui_denied, ui_move, ui_select |
| switches | 21 | lever, button | 2 of 2 | door_locked, door_open, hit_heavy, hurt, lever, pickup_coin, pickup_key |
| fishing | 20 | fish, amb_water | 0 of 2 | level_clear, ui_denied |
| mining | 20 | mine | 1 of 1 |  |
| stealth | 20 | enemy_alert, music_stealth | 1 of 2 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| driving | 19 | engine, skid, crash | 0 of 3 | land, ui_select |
| trading | 18 | buy, ui_denied | 2 of 2 | pickup_coin, ui_denied, ui_select |
| cutscenes | 17 | text_blip, music_story | 0 of 2 | level_clear |
| double-jump | 17 | double_jump | 0 of 1 |  |
| downed-revive | 17 | revive | 0 of 1 | enemy_alert, enemy_die, game_over, hit_heavy, hit_light, hurt, magic_cast, pickup_gem, pickup_heart, powerup, projectile_hit, shoot |
| zero-gravity | 17 | glide, amb_space | 0 of 2 |  |
| equipment | 16 | menu_open, ui_move | 1 of 2 | magic_cast, powerup, ui_select |
| high-score-stats | 16 | achievement | 1 of 1 |  |
| keys-and-doors | 16 | pickup_key, door_open, door_close, door_locked | 3 of 4 | door_locked, door_open, hit_heavy, hurt, lever, pickup_key |
| pause-menu | 16 | ui_move, ui_select, ui_back, pause | 4 of 4 | checkpoint, pickup_coin |
| arena | 15 | music_battle | 0 of 1 | bump, game_start, jump, land, level_clear, lever, new_game_loaded, pause, pickup_coin, ui_back, ui_select |
| collectibles | 15 | pickup_coin, pickup_gem | 2 of 2 |  |
| cooking | 15 | fire, cook | 0 of 2 |  |
| diving | 15 | swim, underwater, amb_underwater | 1 of 3 | swim_splash |
| slipstream | 15 | boost | 0 of 1 |  |
| dash | 14 | dash | 1 of 1 | climb, dash, hit_heavy, jump, pickup_coin, swing |
| knockback | 14 | hurt, player_death, hit_heavy | 2 of 3 |  |
| seasons | 14 | amb_forest_night | 0 of 1 |  |
| slide | 14 | slide | 0 of 1 | climb, dash, hit_heavy, jump, swing |
| time-limit | 14 | countdown, timer_warn | 0 of 2 | game_over, level_clear, ui_back, ui_denied, ui_move, ui_select |
| radar | 13 | radar | 0 of 1 |  |
| farming | 12 | dig | 1 of 1 |  |
| mounts | 12 | animal, footstep | 1 of 2 | land, ui_select |
| moving-platforms | 12 | machine_move | 0 of 1 | door_locked, door_open, hit_heavy, hurt, lever, pickup_key |
| save-load | 12 | checkpoint | 1 of 1 |  |
| torch-battery | 12 | fire | 0 of 1 |  |
| companions | 11 | pet_happy | 0 of 1 | checkpoint, enemy_alert, enemy_die, game_over, hit_heavy, hit_light, hurt, magic_cast, pickup_gem, pickup_heart, powerup, projectile_hit, shoot, ui_select |
| grappling-hook | 11 | grapple | 0 of 1 |  |
| housing | 11 | door_open, door_close, amb_room | 2 of 3 | checkpoint, door_locked, door_open, hit_heavy, hurt, lever, pickup_coin, pickup_key, ui_denied, ui_select |
| minimap | 11 | radar | 0 of 1 |  |
| parry | 11 | parry | 0 of 1 | enemy_alert, hit_heavy, swing |
| road-network | 11 | horn, amb_city | 0 of 2 | hurt, level_clear, ui_back |
| tricks | 11 | board_roll | 0 of 1 |  |
| aim-down-sights | 10 | gunshot, projectile_hit | 2 of 2 |  |
| aim-power-shot | 10 | charge | 0 of 1 |  |
| charge-tackle | 10 | charge | 0 of 1 |  |
| critical-hits | 10 | critical | 0 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| drifting | 10 | skid | 0 of 1 | land, ui_select |
| explosives | 10 | throw, explosion | 2 of 2 | hit_heavy, pickup_coin, pickup_heart |
| skiing | 10 | board_roll | 0 of 1 |  |
| summons | 10 | summon | 0 of 1 | hurt, pickup_heart, powerup |
| wall-jump | 10 | jump, land | 2 of 2 | climb, dash, hit_heavy, jump, swing |
| dodge-roll | 9 | dash | 1 of 1 | enemy_alert, hit_heavy, swing |
| gliding | 9 | glide | 0 of 1 | hurt, jump, land, pickup_coin |
| healing-items | 9 | heal | 1 of 1 |  |
| health-bar | 9 | low_health | 0 of 1 |  |
| teleport | 9 | teleport | 0 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_coin, pickup_heart, powerup, projectile_hit, shoot |
| carry-weight | 8 | menu_open, ui_move | 1 of 2 |  |
| damage-types-resist | 8 | status_tick | 0 of 1 |  |
| hiding | 8 | stalker, music_horror, music_stealth | 0 of 3 |  |
| hit-points | 8 | hurt, player_death, low_health | 1 of 3 |  |
| market-prices | 8 | buy, ui_denied | 2 of 2 | level_clear, pickup_coin, ui_denied |
| npc-crowds | 8 | music_town, amb_city | 0 of 2 | hurt, level_clear, ui_back |
| tag-mode | 8 | round | 0 of 1 |  |
| board-tricks | 7 | board_roll | 0 of 1 |  |
| bonus-stage-room | 7 | pickup_coin, pickup_gem, secret | 3 of 3 | ui_denied, ui_move |
| bullet-time | 7 | time_fx | 0 of 1 |  |
| chase-sequences | 7 | stalker, music_horror | 0 of 2 |  |
| damage-types | 7 | status_tick | 0 of 1 |  |
| durability | 7 | craft | 0 of 1 |  |
| permadeath | 7 | game_over, game_over_music | 2 of 2 |  |
| portals | 7 | teleport, portal | 0 of 2 | bump, hurt, ui_select |
| swinging | 7 | zip_swing | 0 of 1 | hurt, jump, land |
| temperature | 7 | fire, amb_wind_snow | 0 of 2 |  |
| time-trial | 7 | countdown, timer_warn, goal, music_race | 1 of 4 | checkpoint, level_clear, powerup, ui_select |
| vehicle-ram | 7 | crash | 0 of 1 |  |
| ball-sport-team | 6 | ball, amb_crowd | 0 of 2 |  |
| combine-items | 6 | craft | 0 of 1 | bump, game_start, jump, land, level_clear, lever, new_game_loaded, pause, pickup_coin, ui_back, ui_select |
| disguises | 6 | enemy_alert | 1 of 1 | enemy_alert, hit_heavy |
| docking | 6 | spaceship, amb_space | 0 of 2 |  |
| enchanting-brewing | 6 | magic_cast, magic_impact | 2 of 2 |  |
| hacking | 6 | lockpick | 0 of 1 | ui_denied, ui_move |
| ledge-grab | 6 | climb | 1 of 1 | climb, dash, hit_heavy, jump, swing |
| loans | 6 | buy, ui_denied | 2 of 2 | level_clear, pickup_coin, ui_denied |
| prestige | 6 | achievement | 1 of 1 | level_clear, pickup_coin, ui_denied |
| projectiles | 6 | bow, projectile_hit | 2 of 2 | hit_heavy, pickup_coin, pickup_heart |
| relationships | 6 | pet_happy | 0 of 1 | ui_select |
| skill-tree | 6 | level_up | 1 of 1 | magic_cast, powerup, ui_select |
| special-moves | 6 | charge | 0 of 1 | level_clear |
| tournament-bracket | 6 | crowd | 0 of 1 |  |
| traffic | 6 | engine, crash, horn, amb_city | 0 of 4 | hurt, level_clear, ui_back |
| transform-evolve | 6 | transform | 1 of 1 |  |
| turn-based | 6 | music_battle | 0 of 1 |  |
| wearable-cosmetics | 6 | menu_open, ui_move | 1 of 2 |  |
| auto-aim | 5 | gunshot, projectile_hit | 2 of 2 | hit_heavy, pickup_coin, pickup_heart |
| ball-rolling | 5 | ball | 0 of 1 |  |
| boats | 5 | boat, water, amb_water | 1 of 3 | land, ui_select |
| breeding-family | 5 | animal | 0 of 1 |  |
| budget-ledger | 5 | buy, ui_denied | 2 of 2 | level_clear, pickup_coin, ui_denied |
| click-to-move | 5 | footstep | 1 of 1 | ui_select |
| dialogue | 5 | text_blip | 0 of 1 | ui_back, ui_move, ui_select |
| dialogue-choices | 5 | text_blip, music_story | 0 of 2 | ui_back, ui_move, ui_select |
| instant-retry | 5 | fall_respawn | 0 of 1 |  |
| open-world | 5 | music_explore, amb_field, music_overworld | 2 of 3 |  |
| tutorial-prompts | 5 | text_blip | 0 of 1 |  |
| unlockables | 5 | achievement | 1 of 1 |  |
| auto-fire | 4 | shell, auto_fire | 1 of 2 |  |
| body-temperature | 4 | fire, amb_wind_snow | 0 of 2 |  |
| boss-phases | 4 | boss_roar, music_boss | 1 of 2 | block, boss_roar, enemy_alert, enemy_die, explosion, hit_heavy, magic_cast, pickup_coin, pickup_heart, powerup, projectile_hit, shoot, swing |
| bribery | 4 | buy, ui_denied | 2 of 2 |  |
| character-select | 4 | ui_move, ui_select, ui_back | 3 of 3 |  |
| crafting-stations | 4 | craft | 0 of 1 |  |
| dual-wield | 4 | gunshot, projectile_hit, weapon_switch | 2 of 3 | hit_heavy, pickup_coin, pickup_heart |
| emotes-gestures | 4 | pet_happy | 0 of 1 |  |
| hub-world | 4 | music_explore, amb_field, music_town | 2 of 3 |  |
| inspect-items | 4 | pickup_item | 0 of 1 | bump, game_start, jump, land, level_clear, lever, new_game_loaded, pause, pickup_coin, ui_back, ui_select |
| interiors | 4 | footstep_more, door_open, door_close, amb_room | 2 of 4 |  |
| jamming | 4 | gunshot, projectile_hit | 2 of 2 |  |
| lockpicking | 4 | lockpick | 0 of 1 | ui_denied, ui_move |
| on-rails | 4 | machine_move | 0 of 1 | hurt, jump, level_clear, shoot |
| oxygen | 4 | alarm, amb_underwater | 0 of 2 |  |
| planes | 4 | aircraft | 0 of 1 | land, ui_select |
| quick-time-events | 4 | countdown, timer_warn | 0 of 2 | level_clear |
| random-events | 4 | notify | 0 of 1 |  |
| score-counter | 4 | score_tick | 0 of 1 |  |
| smelting | 4 | craft | 0 of 1 |  |
| taming | 4 | animal | 0 of 1 |  |
| waypoint | 4 | ping | 0 of 1 |  |
| auto-run | 3 | footstep | 1 of 1 | hurt, jump, level_clear, shoot |
| ball-physics | 3 | ball | 0 of 1 | hit_heavy |
| cheat-codes | 3 | secret | 1 of 1 |  |
| clicker | 3 | score_tick | 0 of 1 | level_clear, pickup_coin, ui_denied |
| decorating | 3 | place_block | 1 of 1 |  |
| delivery | 3 | notify | 0 of 1 |  |
| dice | 3 | dice | 0 of 1 |  |
| directional-influence-knock | 3 | hurt, player_death | 1 of 2 | ui_denied, ui_move |
| energy-shield | 3 | armour_hit | 0 of 1 |  |
| falling-blocks | 3 | music_puzzle | 0 of 1 | level_clear, ui_denied |
| gifts | 3 | pet_happy | 0 of 1 | ui_select |
| health-regen | 3 | heal | 1 of 1 |  |
| hit-feedback | 3 | hurt, player_death, hit_heavy | 2 of 3 |  |
| jetpack | 3 | jetpack | 0 of 1 |  |
| killstreaks | 3 | auto_fire, rocket, notify | 1 of 3 |  |
| loot-drops | 3 | pickup_item | 0 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_coin, pickup_heart, powerup, projectile_hit, shoot, swing |
| melee-attack | 3 | swing, hit_light, hit_heavy | 3 of 3 | enemy_alert, hit_heavy, swing |
| overworld-map | 3 | music_overworld | 0 of 1 |  |
| pets | 3 | pet_happy | 0 of 1 | hurt, pickup_heart, powerup |
| production-chains | 3 | machine, amb_factory | 0 of 2 | level_clear, pickup_coin, ui_denied |
| sanity | 3 | stalker, music_horror | 0 of 2 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| subtitles-language | 3 | text_blip | 0 of 1 |  |
| time-rewind | 3 | time_fx | 0 of 1 |  |
| variable-jump | 3 | jump, land | 2 of 2 | climb, dash, hit_heavy, jump, swing |
| base-building | 2 | place_block | 1 of 1 | hit_heavy, land, ui_denied, ui_move |
| boomerang | 2 | boomerang | 0 of 1 |  |
| breakable-blocks | 2 | break | 0 of 1 |  |
| cleaning | 2 | break | 0 of 1 |  |
| creature-pathfinding | 2 | enemy_alert | 1 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| damage-numbers | 2 | score_tick | 0 of 1 | enemy_alert, enemy_die, game_over, hit_heavy, level_clear, magic_cast, pickup_heart, powerup, projectile_hit, shoot, ui_back, ui_denied, ui_move, ui_select |
| detective-evidence | 2 | text_blip | 0 of 1 |  |
| ground-pound | 2 | ground_pound | 0 of 1 | climb, dash, hit_heavy, jump, swing |
| helicopters | 2 | aircraft | 0 of 1 | checkpoint, shoot, ui_select |
| hover-craft-ride | 2 | engine | 0 of 1 | ui_denied, ui_move |
| jump-scares | 2 | jump_scare, music_horror, amb_horror | 0 of 3 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| level-select | 2 | ui_move, ui_select, ui_back | 3 of 3 |  |
| match-clock | 2 | countdown, timer_warn | 0 of 2 |  |
| music-ambience | 2 | music_explore, amb_field | 2 of 2 | bump, game_start, jump, land, level_clear, lever, new_game_loaded, pause, pickup_coin, ui_back, ui_select |
| ping-markers | 2 | ping | 0 of 1 |  |
| pressure-plates | 2 | lever, button | 2 of 2 | ui_denied, ui_move |
| ring-out | 2 | round | 0 of 1 | level_clear |
| starting-loadout | 2 | menu_open, ui_move | 1 of 2 |  |
| stealth-takedown | 2 | takedown | 0 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| takeover | 2 | ui_select | 1 of 1 |  |
| title-menu | 2 | ui_move, ui_select, ui_back, music_menu, game_start | 5 of 5 |  |
| tool-tiers | 2 | craft, mine | 1 of 2 |  |
| treasure-maps | 2 | chest_open, secret | 2 of 2 |  |
| underwater | 2 | swim, underwater, amb_underwater | 1 of 3 | swim_splash |
| vehicle-combat | 2 | rocket, gunshot | 1 of 2 |  |
| accessibility-toggles | 1 | ui_move, ui_select, ui_back | 3 of 3 |  |
| active-time | 1 | music_battle | 0 of 1 |  |
| ambient-wildlife | 1 | animal | 0 of 1 |  |
| arrest-jail | 1 | wanted | 0 of 1 |  |
| biomes | 1 | footstep_more, amb_wind_snow | 0 of 2 |  |
| block-placing | 1 | place_block | 1 of 1 |  |
| board-movement | 1 | dice | 0 of 1 |  |
| code-locks | 1 | lockpick | 0 of 1 | ui_denied, ui_move |
| conveyors | 1 | machine_move, machine, amb_factory | 0 of 3 |  |
| coyote-time | 1 | jump, land | 2 of 2 | climb, dash, hit_heavy, jump, swing |
| effect-interpreter | 1 | card | 0 of 1 |  |
| elite-variants | 1 | enemy_alert | 1 of 1 |  |
| enemy-ai | 1 | enemy_alert, enemy_die, monster_idle, creature_attack | 2 of 4 |  |
| enemy-waves | 1 | enemy_alert, enemy_die, monster_idle, creature_attack, music_battle | 2 of 5 | enemy_alert, level_clear |
| enter-vehicle | 1 | engine, vehicle_enter | 0 of 2 | land, ui_select |
| escort-rescue | 1 | notify | 0 of 1 |  |
| fall-respawn | 1 | fall_respawn | 0 of 1 | hurt, jump, land |
| flapping | 1 | double_jump | 0 of 1 | hurt, jump, level_clear, shoot |
| grid-build | 1 | place_block | 1 of 1 | hit_heavy, land, ui_denied, ui_move |
| hold-to-charge | 1 | charge | 0 of 1 |  |
| hotbar | 1 | menu_open, ui_move | 1 of 2 |  |
| hyperspace-jump | 1 | teleport, spaceship | 0 of 2 |  |
| item-synergies | 1 | powerup | 1 of 1 |  |
| life-needs | 1 | music_town | 0 of 1 | ui_select |
| lockpick-pins | 1 | lockpick | 0 of 1 | ui_denied, ui_move |
| loot-containers | 1 | chest_open | 1 of 1 |  |
| loot-rarity | 1 | slot_spin | 0 of 1 |  |
| match-3 | 1 | music_puzzle | 0 of 1 |  |
| mechs | 1 | rocket, gunshot, mech | 1 of 3 | land, ui_select |
| offline-progress | 1 | score_tick | 0 of 1 | level_clear, pickup_coin, ui_denied |
| overheat-lockout | 1 | overheat | 0 of 1 | hit_heavy, pickup_coin, pickup_heart |
| physics-objects | 1 | push_block | 0 of 1 | hit_heavy |
| playable-instrument | 1 | instrument | 0 of 1 |  |
| practice-dummies | 1 | enemy_die, monster_idle, creature_attack | 1 of 3 | ui_denied, ui_move |
| real-time-pause | 1 | time_fx, pause | 1 of 2 |  |
| rhythm-notes | 1 | rhythm_hit, music_rhythm | 0 of 2 |  |
| room-graph | 1 | door_open, door_close, music_dungeon, amb_dungeon | 2 of 4 |  |
| save-slots | 1 | ui_move, ui_select, ui_back, checkpoint | 4 of 4 | checkpoint, pickup_coin |
| security-cameras | 1 | radar, alarm | 0 of 2 |  |
| skateboarding | 1 | board_roll | 0 of 1 |  |
| snap-pieces | 1 | place_block | 1 of 1 |  |
| special-abilities | 1 | magic_cast, magic_impact | 2 of 2 | magic_cast, powerup, ui_select |
| streamer-reactions | 1 | crowd, ui_select | 1 of 2 |  |
| taunt-aggro | 1 | enemy_alert | 1 of 1 | hurt, pickup_heart, powerup |
| torches-light | 1 | fire | 0 of 1 |  |
| tower-placement | 1 | place_block | 1 of 1 | hit_heavy, land, ui_denied, ui_move |
| trivia | 1 | music_puzzle | 0 of 1 |  |
| twin-stick-aim | 1 | gunshot, projectile_hit | 2 of 2 |  |
| unit-production | 1 | machine, amb_factory | 0 of 2 |  |
| vehicle-damage | 1 | explosion, crash | 1 of 2 |  |
| wall-run | 1 | footstep, dash | 2 of 2 |  |
| weapon-switching | 1 | weapon_switch | 0 of 1 | hit_heavy, pickup_coin, pickup_heart |
| zip-lines | 1 | zip_swing | 0 of 1 | pickup_coin |
| ammo-counter | 0 | reload, empty_click, pickup_item | 0 of 3 | hit_heavy, pickup_coin, pickup_heart |
| arcade-handling | 0 | engine, skid | 0 of 2 | land, ui_select |
| artillery-aim | 0 | artillery | 1 of 1 |  |
| base-defence | 0 | enemy_die, monster_idle, creature_attack, alarm | 1 of 4 | hurt, ui_select |
| board-movement-dice | 0 | dice | 0 of 1 |  |
| bot-combat | 0 | swing, hit_light, hit_heavy | 3 of 3 |  |
| bot-driving | 0 | engine | 0 of 1 | land, ui_select |
| bot-menus | 0 | ui_move, ui_select, ui_back | 3 of 3 |  |
| bot-opponents | 0 | music_battle | 0 of 1 | pickup_heart |
| bot-stuck-recovery | 0 | bump | 1 of 1 |  |
| bounce-pads | 0 | bounce | 0 of 1 | climb, dash, hit_heavy, jump, swing |
| bullet-patterns | 0 | auto_fire | 1 of 1 | hurt, jump, level_clear, shoot |
| cage-trap | 0 | trap, hurt | 1 of 2 |  |
| calendar-events | 0 | notify | 0 of 1 |  |
| car-stealing | 0 | engine, vehicle_enter | 0 of 2 | hurt, level_clear, ui_back |
| card-draft | 0 | card | 0 of 1 |  |
| card-hand | 0 | card | 0 of 1 |  |
| cargo-delivery | 0 | notify | 0 of 1 |  |
| character-customiser | 0 | ui_move, ui_select, ui_back | 3 of 3 |  |
| code-lock-panel | 0 | door_metal, lockpick | 0 of 2 | ui_denied, ui_move |
| creature-animation | 0 | monster_idle | 0 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| darkness-hazard | 0 | trap, hurt | 1 of 2 |  |
| deck-building | 0 | card | 0 of 1 |  |
| destructible-props | 0 | explosion, break | 1 of 2 | door_locked, door_open, enemy_alert, hit_heavy, hurt, lever, pickup_coin, pickup_heart, pickup_key, swing |
| double-damage-powerup | 0 | critical, powerup | 1 of 2 |  |
| endless-world | 0 | music_explore, amb_field | 2 of 2 |  |
| faction-infighting | 0 | enemy_die, monster_idle, creature_attack | 1 of 3 |  |
| factory-belts | 0 | machine, amb_factory | 0 of 2 |  |
| falling-platforms | 0 | machine_move | 0 of 1 |  |
| farm-animals | 0 | animal | 0 of 1 |  |
| fighting-rounds | 0 | crowd, round, amb_crowd | 0 of 3 | level_clear |
| flying | 0 | glide | 0 of 1 |  |
| footsteps | 0 | footstep, footstep_more | 1 of 2 |  |
| ghost-hunting | 0 | radar, music_horror, amb_horror | 0 of 3 |  |
| goal-gates | 0 | door_metal | 0 of 1 |  |
| goals-scoring | 0 | ball, goal | 1 of 2 | hit_heavy |
| golf-swing | 0 | ball | 0 of 1 |  |
| gravity-flip | 0 | music_puzzle | 0 of 1 |  |
| grid-step | 0 | footstep | 1 of 1 |  |
| grid-tactics | 0 | music_battle | 0 of 1 | enemy_die |
| grow-shrink | 0 | transform | 1 of 1 |  |
| hacking-terminal | 0 | door_metal, lockpick | 0 of 2 | ui_denied, ui_move |
| idle-income | 0 | score_tick | 0 of 1 | level_clear, pickup_coin, ui_denied |
| interact-use | 0 | pickup_item | 0 of 1 |  |
| kart-items | 0 | kart_item | 0 of 1 |  |
| launch-physics | 0 | bounce | 0 of 1 |  |
| leaderboards | 0 | achievement | 1 of 1 |  |
| level-based | 0 | level_clear, music_explore, amb_field | 3 of 3 |  |
| level-bonus-tally | 0 | score_tick, level_up | 1 of 2 | ui_denied, ui_move |
| level-clear | 0 | level_clear | 1 of 1 |  |
| level-pieces | 0 | place_block | 1 of 1 | door_locked, door_open, hit_heavy, hurt, lever, pickup_key |
| light-beams | 0 | music_puzzle | 0 of 1 | ui_denied, ui_move |
| limited-light | 0 | music_horror, amb_horror | 0 of 2 |  |
| low-gravity | 0 | glide | 0 of 1 |  |
| map-screen | 0 | menu_open, ui_move | 1 of 2 |  |
| maze-generator | 0 | music_dungeon, amb_dungeon | 1 of 2 |  |
| meta-progression | 0 | achievement | 1 of 1 |  |
| monster-battles | 0 | music_battle | 0 of 1 |  |
| monster-collecting | 0 | pet_happy | 0 of 1 |  |
| motorbikes | 0 | engine | 0 of 1 | land, ui_select |
| night-monsters | 0 | enemy_die, monster_idle, creature_attack, amb_forest_night | 1 of 4 |  |
| noise-detection | 0 | enemy_alert | 1 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| npc-schedules | 0 | music_town | 0 of 1 | ui_select |
| objective-marker | 0 | notify | 0 of 1 | game_over, level_clear |
| objective-modes | 0 | notify | 0 of 1 | checkpoint, enemy_alert, game_over, hurt, level_clear, pickup_coin, ui_select |
| order-serving | 0 | buy, ui_denied | 2 of 2 |  |
| parkour | 0 | footstep | 1 of 1 |  |
| patrol-ai | 0 | enemy_alert | 1 of 1 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| percent-damage | 0 | hurt, player_death | 1 of 2 |  |
| photo-mode | 0 | photo | 0 of 1 |  |
| photography | 0 | photo | 0 of 1 |  |
| pinball-flippers-bumpers | 0 | pinball | 0 of 1 | ui_denied, ui_move |
| power-up-suits | 0 | transform | 1 of 1 |  |
| present-evidence | 0 | text_blip | 0 of 1 | bump, game_start, jump, land, level_clear, lever, new_game_loaded, pause, pickup_coin, ui_back, ui_select |
| pressure-plates-held | 0 | lever, button | 2 of 2 | ui_denied, ui_move |
| procedural-runs | 0 | music_dungeon, amb_dungeon | 1 of 2 |  |
| pushing-blocks | 0 | push_block | 0 of 1 | hit_heavy |
| pvp-arena | 0 | crowd, round, music_battle | 0 of 3 | checkpoint, enemy_alert, game_over, hurt, level_clear, pickup_coin, ui_select |
| quiz-questions | 0 | music_puzzle | 0 of 1 |  |
| race-ai | 0 | countdown, timer_warn, engine, music_race | 0 of 4 | checkpoint, level_clear, powerup, ui_select |
| race-track | 0 | goal, music_race | 1 of 2 | land, ui_select |
| racing-laps | 0 | countdown, timer_warn, engine, goal, music_race | 1 of 5 | checkpoint, level_clear, powerup, shoot, ui_select |
| reach-goal | 0 | level_clear, goal | 2 of 2 |  |
| reroll-offers | 0 | buy, ui_denied | 2 of 2 |  |
| run-upgrades | 0 | powerup | 1 of 1 |  |
| scanner-pulse | 0 | radar | 0 of 1 |  |
| settings-menu | 0 | ui_move, ui_select, ui_back | 3 of 3 |  |
| shrinking-zone | 0 | countdown, timer_warn | 0 of 2 |  |
| sim-handling | 0 | engine | 0 of 1 |  |
| slingshot-pull-release | 0 | bow | 1 of 1 | ui_denied, ui_move |
| slot-machine-gacha | 0 | slot_spin | 0 of 1 |  |
| social-deduction | 0 | round | 0 of 1 |  |
| spaceflight | 0 | spaceship, amb_space | 0 of 2 | checkpoint, shoot, ui_select |
| stalker | 0 | stalker, music_horror | 0 of 2 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| stomp-enemies | 0 | ground_pound | 0 of 1 | climb, dash, hit_heavy, jump, swing |
| surface-gels | 0 | music_puzzle | 0 of 1 |  |
| surface-grip | 0 | skid | 0 of 1 | land, ui_select |
| team-match | 0 | round | 0 of 1 | checkpoint, enemy_alert, game_over, hurt, level_clear, pickup_coin, ui_select |
| team-play | 0 | crowd, ball, amb_crowd | 0 of 3 | pickup_heart |
| things-worth-a-look | 0 | secret | 1 of 1 |  |
| tilt-board-maze | 0 | push_block | 0 of 1 | ui_denied, ui_move |
| time-loop | 0 | time_fx | 0 of 1 |  |
| vehicle-building | 0 | craft | 0 of 1 |  |
| vehicle-tuning | 0 | engine | 0 of 1 | land, ui_select |
| virtual-pet | 0 | pet_happy | 0 of 1 |  |
| virtual-pet-care | 0 | pet_happy | 0 of 1 |  |
| vision-cones | 0 | enemy_alert, music_stealth | 1 of 2 | enemy_alert, enemy_die, hit_heavy, magic_cast, pickup_heart, powerup, projectile_hit, shoot |
| voting-round | 0 | round | 0 of 1 |  |
| voxel-world | 0 | mine | 1 of 1 |  |
| walking-sim-combat | 0 | swing, hit_light, hit_heavy | 3 of 3 | enemy_alert, enemy_die, game_over, hit_heavy, hit_light, hurt, magic_cast, pickup_coin, pickup_gem, pickup_heart, powerup, projectile_hit, shoot, swing |
| wanted-level | 0 | horn, alarm, wanted | 0 of 3 | hurt, level_clear, ui_back |
| word-puzzle | 0 | music_puzzle | 0 of 1 |  |
| xp-levels | 0 | level_up | 1 of 1 | magic_cast, powerup, ui_select |

382 mechanics have sound events; 329 make no noise of their own (camera, bot, layout and data mechanics).

## To be made first (top 30 missing, by games)

1. **pickup_item** (pickups, 107 games): soft pop for a generic item, ammo box or loot.
2. **player_death** (combat, 107 games): player defeated: falling tone and a thud.
3. **score_tick** (UI, 101 games): fast counting ticks for a score tally.
4. **notify** (UI, 71 games): quest, mission or objective update chime.
5. **music_town** (music, 70 games): warm cheerful town or shop loop.
6. **engine** (vehicles, 66 games): engine loop that pitches with speed, idle and rev.
7. **amb_forest_night** (ambience, 64 games): insects, owls and a night breeze.
8. **menu_open** (UI, 64 games): paper or panel swish when the map, inventory or menu opens.
9. **amb_water** (ambience, 63 games): waves, a river or a beach.
10. **underwater** (movement, 61 games): muffled bubble burble while under water, short gasp-like tone on surfacing.
11. **door_close** (doors and switches, 59 games): door shutting thud.
12. **shell** (weapons, 56 games): small bright tinkle of a falling shell.
13. **extra_life** (pickups, 53 games): happy jingle for an extra life.
14. **weather** (environment, 53 games): rain loop, thunder clap, wind gust.
15. **armour_hit** (combat, 52 games): metallic clink when armour or an energy shield soaks a hit; shield-break shatter.
16. **glide** (movement, 48 games): steady soft wind rush loop while gliding or flying.
17. **trap** (doors and switches, 48 games): trap spring snap, spike clang, saw whirr.
18. **reload** (weapons, 47 games): two metal clicks and a slide.
19. **music_story** (music, 45 games): slow sad or tender story cue for cutscenes.
20. **timer_warn** (UI, 45 games): urgent ticking when time runs low, buzzer at zero.
21. **monster_idle** (creatures, 44 games): low growl, chitter or gurgle for monsters nearby, a few voices.
22. **music_boss** (music, 43 games): heavy driving boss loop.
23. **crowd** (environment, 42 games): synth crowd cheer and boo.
24. **music_battle** (music, 42 games): faster tense battle loop.
25. **music_rhythm** (music, 42 games): full songs with a steady tempo map for rhythm play.
26. **amb_storm** (ambience, 39 games): rain and thunder loop.
27. **boost** (vehicles, 38 games): boost whoosh and roar.
28. **fire** (environment, 38 games): crackling fire loop and a torch whoosh.
29. **craft** (UI, 37 games): hammer tap and a done chime when an item is crafted.
30. **status_tick** (combat, 37 games): poison bubble, burn crackle, freeze crystal tick per status hit.

## Existing sounds the engine never plays

435 of 560 ids (451 of the 630 files) are named by no engine call or record: `amb_kiln`, `ambience_dungeon`, `ambience_room`, `counter_strike_ambience_0verpass`, `counter_strike_ambience_anc1ent`, `counter_strike_ambience_anubls`, `counter_strike_ambience_dusk_ii`, `counter_strike_ambience_infermo`, `counter_strike_ambience_mirrage`, `counter_strike_ambience_nuka`, `counter_strike_ambience_vertiga`, `counter_strike_announce_attackers_win`, `counter_strike_announce_bomb_defused`, `counter_strike_announce_bomb_down`, `counter_strike_announce_defenders_win`, `counter_strike_announce_last_round`, `counter_strike_announce_match_point`, `counter_strike_announce_round_begins`, `counter_strike_fake_gunfire`, `counter_strike_fire_burn`, `counter_strike_flash_pop`, `counter_strike_flash_ringing`, `counter_strike_glass_break`, `counter_strike_grenade_bounce`, `counter_strike_grenade_throw`, `counter_strike_ladder_climb`, `counter_strike_mvp_stinger`, `counter_strike_smoke_pop`, `counter_strike_voice_call_device_a`, `counter_strike_voice_call_device_b`, `counter_strike_voice_call_enemies_a`, `counter_strike_voice_call_enemies_b`, `counter_strike_voice_call_enemy_a`, `counter_strike_voice_call_enemy_b`, `counter_strike_voice_call_last_a`, `counter_strike_voice_call_last_b`, `counter_strike_voice_call_low_a`, `counter_strike_voice_call_low_b`, `counter_strike_voice_call_planted_a`, `counter_strike_voice_call_planted_b`, `dead_air_ending`, `dead_air_opening`, `goal_reached`, `mus_kiln_play`, `mus_kiln_rush`, `mus_kiln_title`, `mus_tetris_1`, `mus_tetris_1_fast`, `mus_tetris_2`, `mus_tetris_2_fast`, `mus_tetris_3`, `mus_tetris_3_fast`, `mus_tetris_end`, `mus_tetris_hi`, `music_title`, `p2_voice_at-01`, `p2_voice_at-02`, `p2_voice_at-03`, `p2_voice_at-04`, `p2_voice_at-05`, `p2_voice_at-06`, `p2_voice_at-07`, `p2_voice_at-08`, `p2_voice_at-09`, `p2_voice_at-10`, `p2_voice_at-11`, `p2_voice_at-12`, `p2_voice_at-13`, `p2_voice_at-14`, `p2_voice_at-15`, `p2_voice_at-16`, `p2_voice_mp-01`, `p2_voice_mp-02`, `p2_voice_mp-03`, `p2_voice_mp-03a`, `p2_voice_mp-04`, `p2_voice_mp-05`, `p2_voice_mp-06`, `p2_voice_mp-07`, `p2_voice_mp-08`, `p2_voice_mp-09`, `p2_voice_mp-10`, `p2_voice_mp-11`, `p2_voice_mp-12`, `p2_voice_mp-13`, `p2_voice_mp-14`, `p2_voice_mp-15`, `p2_voice_mp-16`, `p2_voice_sp-01`, `p2_voice_sp-02`, `p2_voice_sp-03`, `p2_voice_sp-03a`, `p2_voice_sp-03b`, `p2_voice_sp-04`, `p2_voice_sp-05`, `p2_voice_sp-06`, `p2_voice_sp-07`, `p2_voice_sp-08`, `p2_voice_sp-09`, `p2_voice_sp-10`, `p2_voice_sp-11`, `p2_voice_sp-12`, `p2_voice_sp-13`, `p2_voice_sp-14`, `p2_voice_sp-15`, `p2_voice_sp-16`, `p2_voice_sp-17`, `p2_voice_sp-18`, `p2_voice_sp-19`, `p2_voice_sp-20`, `p2_voice_sp-21`, `p2_voice_sp-22`, `p2_voice_sp-23`, `p2_voice_sp-24`, `p2_voice_sp-25`, `p2_voice_sp-26`, `p2_voice_sp-27`, `p2_voice_sp-28`, `p2_voice_sp-29`, `p2_voice_sp-30`, `p2_voice_sp-31`, `p2_voice_sp-32`, `p2_voice_sp-33`, `p2_voice_sp-34`, `p2_voice_sp-35`, `p2_voice_sp-36`, `p2_voice_sp-37`, `p2_voice_sp-38`, `p2_voice_sp-39`, `p2_voice_sp-40`, `p2_voice_sp-41`, `p2_voice_sp-42`, `p2_voice_sp-43`, `p2_voice_sp-44`, `p2_voice_sp-45`, `p2_voice_sp-46`, `p2_voice_sp-47`, `p2_voice_sp-48`, `p2_voice_sp-49`, `p2_voice_sp-50`, `p2_voice_sp-51`, `p2_voice_sp-52`, `p2_voice_sp-53`, `p2_voice_sp-54`, `p2_voice_sp-55`, `portal_acid_splash`, `portal_ambience_area`, `portal_ambience_brick`, `portal_bgm_boss`, `portal_bgm_brick`, `portal_bgm_menu`, `portal_bgm_teal`, `portal_bullet_impact`, `portal_button_release`, `portal_camera_swivel`, `portal_checkpoint`, `portal_close`, `portal_cube_buzz`, `portal_cube_drop`, `portal_death`, `portal_door_open`, `portal_elevator_ding`, `portal_emancipation_zap`, `portal_energy_ball_hum`, `portal_energy_catch`, `portal_enter`, `portal_explosion`, `portal_fizzle`, `portal_footstep`, `portal_gas_hiss`, `portal_gunshot`, `portal_heal`, `portal_hurt`, `portal_incinerator_roar`, `portal_jingle_victory`, `portal_jump`, `portal_land`, `portal_menu_back`, `portal_menu_move`, `portal_menu_select`, `portal_open`, `portal_pause`, `portal_pickup`, `portal_resume`, `portal_rocket_launch`, `portal_shot_blue`, `portal_shot_orange`, `portal_switch_press`, `portal_turrat_down`, `portal_turrat_spot`, `puyo_puyo_bgm_menu`, `puyo_puyo_combo_tick`, `puyo_puyo_danger_warning`, `puyo_puyo_garbage_land`, `puyo_puyo_garbage_offset`, `puyo_puyo_garbage_send`, `puyo_puyo_jingle_game_over`, `puyo_puyo_jingle_victory`, `puyo_puyo_line_clear`, `puyo_puyo_menu_move`, `puyo_puyo_menu_select`, `puyo_puyo_new_high_score`, `puyo_puyo_pause`, `puyo_puyo_perfect_clear`, `puyo_puyo_piece_lock`, `puyo_puyo_piece_move`, `puyo_puyo_piece_rotate`, `puyo_puyo_ready_go`, `puyo_puyo_soft_drop`, `puyo_puyo_top_out`, `puyo_puyo_voice_2`, `puyo_puyo_voice_3`, `puyo_puyo_voice_4`, `puyo_puyo_voice_5`, `puyo_puyo_voice_6`, `puyo_puyo_voice_7`, `puyo_puyo_voice_line`, `secret_found`, `sfx_ttr_back`, `sfx_ttr_blocked`, `sfx_ttr_clear`, `sfx_ttr_curtain`, `sfx_ttr_four`, `sfx_ttr_letter`, `sfx_ttr_level`, `sfx_ttr_liftoff`, `sfx_ttr_lock`, `sfx_ttr_move`, `sfx_ttr_ok`, `sfx_ttr_pause`, `sfx_ttr_resume`, `sfx_ttr_shift`, `sfx_ttr_turn`, `snd_budget_low`, `snd_clean_kiln`, `snd_closing_bell`, `snd_cold_push`, `snd_cold_warn`, `snd_danger_tick`, `snd_ember_pop`, `snd_fire_1`, `snd_fire_2`, `snd_fire_3`, `snd_flash_bell_1`, `snd_flash_bell_2`, `snd_flash_bell_3`, `snd_flash_bell_4`, `snd_flash_denied`, `snd_flash_start`, `snd_full_firing`, `snd_heat_full`, `snd_heat_hum`, `snd_heat_up`, `snd_hold`, `snd_hold_denied`, `snd_land_soft`, `snd_land_thud`, `snd_last_bell`, `snd_level_bell_1`, `snd_level_bell_10`, `snd_level_bell_2`, `snd_level_bell_3`, `snd_level_bell_4`, `snd_level_bell_5`, `snd_level_bell_6`, `snd_level_bell_7`, `snd_level_bell_8`, `snd_level_bell_9`, `snd_lock_tick`, `snd_mosaic_place`, `snd_overflow`, `snd_ready`, `snd_score_tick`, `snd_shift`, `snd_smothered`, `snd_soft_drop`, `snd_star_1`, `snd_star_2`, `snd_star_3`, `snd_stoke_1`, `snd_stoke_2`, `snd_stoke_3`, `snd_stoke_4`, `snd_stoke_5`, `snd_stoke_6`, `snd_stoke_7`, `snd_stoke_end`, `snd_toast`, `snd_turn`, `snd_turn_blocked`, `takeover_off`, `takeover_on`, `tetris_back_to_back`, `tetris_bgm_danger`, `tetris_bgm_menu`, `tetris_combo_tick`, `tetris_danger_warning`, `tetris_hard_drop`, `tetris_hold_swap`, `tetris_jingle_game_over`, `tetris_level_up`, `tetris_line_clear`, `tetris_line_clear_4`, `tetris_menu_move`, `tetris_menu_select`, `tetris_new_high_score`, `tetris_pause`, `tetris_perfect_clear`, `tetris_piece_lock`, `tetris_piece_move`, `tetris_piece_rotate`, `tetris_ready_go`, `tetris_resume`, `tetris_rotate_blocked`, `tetris_soft_drop`, `tetris_top_out`, `tetris_tspin_clear`, `valorant_ability_cast`, `valorant_ability_denied`, `valorant_ability_ready`, `valorant_announcer_call`, `valorant_announcer_call_defused`, `valorant_announcer_call_last_alive`, `valorant_announcer_call_match_point`, `valorant_announcer_countdown`, `valorant_bgm_danger`, `valorant_bgm_select`, `valorant_bomb_defuse`, `valorant_bomb_plant`, `valorant_bomb_tick`, `valorant_bullet_impact`, `valorant_chat_message`, `valorant_countdown_beep`, `valorant_dash`, `valorant_death`, `valorant_door_break`, `valorant_door_open`, `valorant_dry_fire`, `valorant_explosion`, `valorant_footstep`, `valorant_footstep_metal_b`, `valorant_footstep_sand_b`, `valorant_footstep_stone_b`, `valorant_footstep_wood_b`, `valorant_gunshot`, `valorant_gunshot_far`, `valorant_headshot_hit`, `valorant_heal`, `valorant_hit_confirm`, `valorant_hurt`, `valorant_jingle_defeat`, `valorant_jingle_round_start`, `valorant_jingle_victory`, `valorant_jump`, `valorant_kill_confirm`, `valorant_land`, `valorant_melee_hit`, `valorant_menu_back`, `valorant_menu_move`, `valorant_menu_select`, `valorant_pause`, `valorant_pickup`, `valorant_ping_marker`, `valorant_portal_enter`, `valorant_reload`, `valorant_resume`, `valorant_round_lose`, `valorant_round_win`, `valorant_shield_hit`, `valorant_switch_press`, `valorant_ui_buy`, `valorant_ui_error`, `valorant_ultimate_cast`, `valorant_ultimate_ready`, `valorant_voice_call_device_a`, `valorant_voice_call_device_b`, `valorant_voice_call_drop_a`, `valorant_voice_call_drop_b`, `valorant_voice_call_dropped_a`, `valorant_voice_call_dropped_b`, `valorant_voice_call_enemies_a`, `valorant_voice_call_enemies_b`, `valorant_voice_call_enemy_a`, `valorant_voice_call_enemy_b`, `valorant_voice_call_last_a`, `valorant_voice_call_last_b`, `valorant_voice_call_low_a`, `valorant_voice_call_low_b`, `valorant_voice_call_planted_a`, `valorant_voice_call_planted_b`, `valorant_voice_call_thanks_a`, `valorant_voice_call_thanks_b`, `valorant_voice_line`, `valorant_voice_reply_defuse_1_a`, `valorant_voice_reply_defuse_1_b`, `valorant_voice_reply_defuse_2_a`, `valorant_voice_reply_defuse_2_b`, `valorant_voice_reply_fall_back_1_a`, `valorant_voice_reply_fall_back_1_b`, `valorant_voice_reply_fall_back_2_a`, `valorant_voice_reply_fall_back_2_b`, `valorant_voice_reply_go_1_a`, `valorant_voice_reply_go_1_b`, `valorant_voice_reply_go_2_a`, `valorant_voice_reply_go_2_b`, `valorant_voice_reply_help_1_a`, `valorant_voice_reply_help_1_b`, `valorant_voice_reply_help_2_a`, `valorant_voice_reply_help_2_b`, `valorant_voice_reply_hold_1_a`, `valorant_voice_reply_hold_1_b`, `valorant_voice_reply_hold_2_a`, `valorant_voice_reply_hold_2_b`, `valorant_voice_reply_ping_1_a`, `valorant_voice_reply_ping_1_b`, `valorant_voice_reply_ping_2_a`, `valorant_voice_reply_ping_2_b`, `valorant_voice_reply_plant_1_a`, `valorant_voice_reply_plant_1_b`, `valorant_voice_reply_plant_2_a`, `valorant_voice_reply_plant_2_b`, `valorant_voice_reply_push_1_a`, `valorant_voice_reply_push_1_b`, `valorant_voice_reply_push_2_a`, `valorant_voice_reply_push_2_b`, `valorant_voice_reply_rotate_1_a`, `valorant_voice_reply_rotate_1_b`, `valorant_voice_reply_rotate_2_a`, `valorant_voice_reply_rotate_2_b`, `valorant_voice_reply_save_1_a`, `valorant_voice_reply_save_1_b`, `valorant_voice_reply_save_2_a`, `valorant_voice_reply_save_2_b`, `valorant_weapon_draw`, `valorant_zipline_ride`. They cover these needed sounds: achievement, amb_dungeon, amb_room, goal, level_clear, music_menu, secret.

Engine calls that name an id with no file (silent today): `goal`, `pickup`, `ui`, `ui_click`.

