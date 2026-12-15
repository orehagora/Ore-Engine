"""Which layout archetype each of the 449 breakdowns falls into (read from section 4, then judged by hand).

    python library/layouts/archetype_map.py      writes ARCHETYPES.md and archetypes.json next to this file
"""
import json
import os

HERE = os.path.dirname(os.path.abspath(__file__))

ABOUT = {
    "single_screen": "One fixed screen, board, table or room; no travel between places (puzzle, board, card, arcade, rhythm without lanes, menu games).",
    "closed_arena": "One closed space fought or played in again and again: wave survival fields, fighting rings, deathmatch arenas, a skate park, a job site.",
    "open_world": "One big seamless land split into regions with landmarks, camps and towns; the player goes anywhere, soft gates by danger.",
    "linear_level": "A level as a one-way path of areas with fights, set-piece arenas, checkpoints and a boss; side rooms off the path.",
    "room_chain": "Rooms joined by doors, mostly one way forward, some locked by keys or puzzles found further on (adventure, horror, keycard shooters).",
    "side_scroll_stage": "A stage seen from the side, a strip of screens left to right (or a vertical scroller) with pits, checkpoints and an end boss.",
    "hub_and_spokes": "A safe hub with doors to worlds or levels that open as counts rise; each spoke an open or linear level of its own.",
    "interconnected_gated": "One web of areas joined by many ways, shortcuts opened from the far side, ability or key gates, rest points (metroidvania, souls).",
    "one_building": "One house, mansion, station or site of rooms on a few floors, opened bit by bit by keys; a save room.",
    "city_grid": "A city of street grid and blocks, driven or walked, missions placed in blocks, traffic on the streets.",
    "islands": "A sea with islands reached by boat or flight; each island its own small area.",
    "race_loop": "A closed circuit driven in laps, start/finish line, checkpoints, boosts, shortcuts.",
    "course": "A point-to-point course from a start gate to a finish line: downhill runs, rail shooters, obstacle courses, long roads.",
    "lane_runner": "One straight strip in lanes coming at the player, endless or song-long: endless runners, rhythm lanes, flappy tubes.",
    "lanes_map": "Two bases joined by lanes (MOBA) or one path from entry to exit with build spots (tower defence, lawn lanes).",
    "dungeon_floors": "Floors of rooms and corridors made new each run, stairs down from the boss or exit room (roguelike, dungeon crawler, ARPG).",
    "maze": "A maze of corridors on a grid, pellets or bricks, chasers; or a cave graph of many small rooms.",
    "sports_field": "A pitch, court, ring-free field or golf course with the sport's own lines and two ends.",
    "strategy_map": "A tile or hex map with bases, resources and terrain; armies move over it (RTS, 4X, tactics, board strategy).",
    "node_map": "Stops on a map joined by paths; the player picks the next stop (deck runs, party boards, chains of planets or scenes).",
    "build_plot": "One plot, farm, park or colony the player builds on, with an entry road and resources.",
    "team_objective_map": "A multiplayer map of two spawns and objectives or flags in the middle; every other seat is an AI bot.",
    "battle_royale": "A big island map with towns and loot; a shrinking safe circle; last squad standing.",
    "mission_field": "A very large open mission space (air, mech, tank) with a few objective zones; no walls but terrain.",
    "star_systems": "A galaxy of star systems joined by jump lanes or gates; each system an open space.",
    "overworld_dungeons": "An overworld of fields and towns walked between, dungeons entered from it (classic RPG and adventure).",
}

MAP = """
single_screen: 3d_pinball_for_windows_space_cadet adventure_capitalist angry_birds asteroids baba_is_you balatro battle_chess
 bejeweled bookworm breakout buzz_the_music_quiz candy_crush_saga centipede clicker_heroes clubhouse_games_51_worldwide_classics
 cookie_clicker cooking_mama cut_the_rope dig_dug diner_dash dogz doki_doki_literature_club donkey_kong dr_mario duck_hunt
 five_nights_at_freddy_s frogger galaga gwent_the_witcher_card_game hearthstone her_story job_simulator just_dance
 kirby_s_pinball_land magic_the_gathering_arena n nintendogs osu overcooked papers_please parappa_the_rapper pinball_fantasies
 pong princess_maker_2 puyo_puyo puzzle_bobble scrabble space_invaders steins_gate super_meat_boy tamagotchi tetris
 touhou_bunkachou_shoot_the_bullet town_of_salem trivia_crack unpacking warioware_inc_mega_microgame wordle world_of_goo
 you_don_t_know_jack yu_gi_oh_forbidden_memories
closed_arena: 20_minutes_till_dawn armored_core besiege brawlhalla brotato cuphead dragon_ball_z_budokai_tenkaichi_3
 fight_night_round_3 fishing_planet geometry_wars_retro_evolved gunbound mortal_kombat powerwash_simulator punch_out
 quake_iii_arena risk_of_rain rivals_of_aether robotron_2084 scorched_earth sega_bass_fishing smash_tv soulcalibur
 street_fighter_ii super_smash_bros_melee tekken_3 the_simpsons_wrestling the_thrill_of_the_fight tony_hawk_s_pro_skater
 twisted_metal unreal_tournament vampire_survivors vigilante_8 virtua_fighter worms wwe_smackdown_vs_raw_2011 wwf_no_mercy
 dynasty_warriors_2
open_world: a_short_hike ark_survival_evolved baldur_s_gate_3 borderlands crysis dayz death_stranding destiny_2 don_t_starve
 dragon_quest_builders elden_ring euro_truck_simulator_2 fallout_3 far_cry_3 firewatch forza_horizon_4 green_hell
 jak_and_daxter_the_precursor_legacy just_cause_2 lego_island microsoft_flight_simulator my_summer_car nier_automata palworld
 pikmin project_winter proteus red_dead_redemption runescape rust slender_the_eight_pages steep subnautica terraria
 the_elder_scrolls_iii_morrowind the_elder_scrolls_v_skyrim the_forest the_legend_of_zelda_breath_of_the_wild
 the_legend_of_zelda_tears_of_the_kingdom the_long_dark the_witcher_3_wild_hunt the_witness valheim vintage_story
 world_of_warcraft x_plane minecraft
linear_level: alien_swarm back_4_blood bayonetta call_of_duty_4_modern_warfare cannon_fodder crash_bandicoot gears_of_war
 god_of_war goldeneye_007 half_life halo_combat_evolved kill_switch left_4_dead mass_effect_2 max_payne medievil ninja_gaiden
 peter_jackson_s_king_kong resident_evil_4 spec_ops_the_line space_channel_5 syphon_filter the_darkness the_last_of_us
 the_lord_of_the_rings_the_two_towers the_simpsons_game uncharted_2_among_thieves castlevania_64
room_chain: alone_in_the_dark amnesia_the_dark_descent colossal_cave_adventure day_of_the_tentacle dead_space detroit_become_human
 doom dragon_s_lair fatal_frame grim_fandango heavy_rain phoenix_wright_ace_attorney  quake soma
 the_hitchhiker_s_guide_to_the_galaxy the_secret_of_monkey_island undertale wolfenstein_3d zork
side_scroll_stage: braid castle_crashers celeste commando contra dodonpachi double_dragon final_fight gradius ikaruga
 kirby_s_adventure larax_and_zaco lemmings limbo mega_man_2 metal_slug olliolli r_type rayman sonic_the_hedgehog
 streets_of_rage_2 super_mario_bros touhou_koumakyou_the_embodiment_of_scarlet_devil
hub_and_spokes: among_us antichamber astro_bot banjo_kazooie bioshock conker_s_bad_fur_day dauntless deus_ex digimon_world
 donkey_kong_64 hyper_light_drifter kingdom_hearts monster_hunter_world myst overlord paper_mario persona_5 ratchet_and_clank
 sly_cooper_and_the_thievius_raccoonus sonic_unleashed spyro_the_dragon super_mario_64 super_mario_galaxy super_mario_sunshine
 the_legend_of_zelda_majora_s_mask the_legend_of_zelda_skyward_sword the_talos_principle tomodachi_life wild_hearts
 zone_of_the_enders
interconnected_gated: alien_isolation bloodborne castlevania_symphony_of_the_night devil_may_cry fez hollow_knight ico
 metal_gear_solid metroid_prime ori_and_the_blind_forest sekiro_shadows_die_twice super_metroid tunic dark_souls
one_building: gone_home hitman_blood_money hotline_miami i_m_on_observation_duty layers_of_fear luigi_s_mansion night_trap
 outlast p_t phasmophobia resident_evil return_of_the_obra_dinn thief_the_dark_project tom_clancy_s_splinter_cell
 what_remains_of_edith_finch dishonored
city_grid: assassin_s_creed carmageddon crazy_taxi cyberpunk_2077 dead_rising_2_case_zero driver grand_theft_auto_iii
 grand_theft_auto_san_andreas grand_theft_auto_v l_a_noire midnight_club_street_racing need_for_speed_most_wanted roadster_city
 saints_row silent_hill skate_3 sleeping_dogs tom_clancy_s_the_division garry_s_mod
islands: anno_1800 assassin_s_creed_iv_black_flag dead_or_alive_xtreme_beach_volleyball dredge pilotwings_64 raft
 sea_of_thieves sid_meier_s_pirates stranded_deep the_legend_of_zelda_the_wind_waker
race_loop: burnout_3_takedown crash_team_racing diddy_kong_racing f_zero gran_turismo mario_kart_64 ridge_racer wipeout
course: 1080_snowboarding dear_esther fall_guys jalopy journey outrun panzer_dragoon paperboy pokemon_snap rez roblox
 ski_or_die ssx star_fox_64 time_crisis trackmania_nations_forever turbo_golf_racing
lane_runner: beat_saber chrome_dinosaur_runner dance_dance_revolution flappy_bird friday_night_funkin guitar_hero
 helicopter_game jetpack_joyride subway_surfers swing_copters temple_run
lanes_map: bloons_td_6 dota_2 kingdom_rush league_of_legends monster_train plants_vs_zombies smite
dungeon_floors: dead_cells deep_rock_galactic diablo diablo_ii dungeon_crawl_stone_soup dungeon_master enter_the_gungeon hades
 nethack path_of_exile rogue spelunky the_binding_of_isaac torchlight ultima_underworld_the_stygian_abyss
maze: bomberman pac_man
sports_field: everybody_s_golf fifa_23 fifa_street golf_with_your_friends john_madden_football mario_golf nba_2k11 nba_jam
 nba_street pro_evolution_soccer_6 supersonic_acrobatic_rocket_powered_battle_cars track_and_field wii_sports rocket_league
strategy_map: advance_wars age_of_empires_ii catan civilization command_and_conquer final_fantasy_tactics_advance
 fire_emblem_three_houses heroes_of_might_and_magic_iii into_the_breach rome_total_war starcraft stellaris vandal_hearts
 warcraft_iii_reign_of_chaos x_com_ufo_defense
node_map: inscryption mario_party the_little_prince_among_the_stars slay_the_spire
build_plot: animal_crossing cities_skylines dwarf_fortress factorio farming_simulator_22 frostpunk harvest_moon rimworld
 rollercoaster_tycoon satisfactory shapez simcity stardew_valley the_sims theme_hospital theme_park
team_objective_map: battlefield_1942 overwatch splatoon starsiege_tribes team_fortress_2 tom_clancy_s_rainbow_six_siege
 valorant counter_strike
battle_royale: apex_legends call_of_duty_warzone fortnite pubg_battlegrounds
mission_field: ace_combat_04_shattered_skies blazing_angels_squadrons_of_wwii crimson_skies mechwarrior_2_31st_century_combat
star_systems: elite_dangerous eve_online freelancer kerbal_space_program no_man_s_sky outer_wilds
overworld_dungeons: chrono_trigger dragon_quest earthbound final_fantasy_vii lost_odyssey pokemon_red_and_blue secret_of_mana
 temtem the_legend_of_zelda the_legend_of_zelda_a_link_to_the_past the_legend_of_zelda_ocarina_of_time
 ultima_iv_quest_of_the_avatar zelda_ii_the_adventure_of_link
"""


def parse():
    out, cur = {}, None
    for line in MAP.strip().splitlines():
        if ":" in line and not line.startswith(" "):
            cur, line = line.split(":", 1)
            out[cur] = []
        out[cur] += line.split()
    return out


if __name__ == "__main__":
    import glob
    m = parse()
    titles = os.path.join(os.path.dirname(HERE), "titles")
    stems = {os.path.basename(f)[:-3]: f for f in glob.glob(os.path.join(titles, "games", "*.md")) + glob.glob(os.path.join(titles, "review", "*.md"))}
    have = {s for v in m.values() for s in v}
    resolved = {}
    for a, lst in m.items():  # names written short here match the longest stem that starts with them
        for s in lst:
            hit = s if s in stems else next((k for k in sorted(stems) if k.startswith(s)), None)
            resolved.setdefault(a, []).append(hit or ("?" + s))
    missing = sorted(set(stems) - {s for v in resolved.values() for s in v})
    bad = [s for v in resolved.values() for s in v if s.startswith("?")]
    order = sorted(resolved, key=lambda a: -len(resolved[a]))
    json.dump({a: sorted(resolved[a]) for a in order}, open(os.path.join(HERE, "archetypes.json"), "w"), indent=1)
    lines = ["# Layout archetypes", "", "Every breakdown (%d) read by its section 4 (a keyword pass, then judged by hand) and put in one archetype."
             % len(stems), "Most used first. Each has an example layout in `archetypes/<id>.{json,png}` (contact sheet: `archetypes/_sheet.png`).",
             "The game list per archetype is also in `archetypes.json`. Games that mix two kinds are filed under the one their first",
             "playable area shows.", ""]
    for a in order:
        lines += ["## %s (%d games)" % (a, len(resolved[a])), "", ABOUT[a], "", ", ".join(sorted(resolved[a])), ""]
    if missing:
        lines += ["## not yet filed", "", ", ".join(missing), ""]
    open(os.path.join(HERE, "ARCHETYPES.md"), "w", encoding="utf-8").write("\n".join(lines))
    print(len(stems), "breakdowns;", sum(len(v) for v in resolved.values()), "filed; missing", missing, "unknown", bad)
    print([(a, len(resolved[a])) for a in order])
