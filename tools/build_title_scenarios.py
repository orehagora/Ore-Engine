"""Generate original, inspectable starter scenarios for the named title catalogue."""
import argparse
from collections import Counter
from copy import deepcopy
import json
from pathlib import Path
import re

from audit_title_mechanics import (
    FIXED_PRICE_SHOP_TITLES, LIB, RANGED_ENEMY_IDS, RANGED_VARIANT_TITLES, read, resolve_catalogue_id,
)

OUTPUT = LIB / "catalog/scenario_fixtures.json"
# Keep the original numbering for generated names after a title is removed.
RETIRED_TITLE_SLOTS = {"portal_2"}
# Titles added after the catalogue's initial numbering take their slots at the end.
APPENDED_TITLE_SLOTS = ("the_binding_of_isaac_rebirth", "teamfight_tactics")
SCREEN = (
    "grid-tactics", "deck-building", "card-hand", "match-3", "falling-blocks",
    "word-puzzle", "rhythm-notes", "board-world", "board-movement-dice",
    "trivia", "fishing", "idle-income", "clicker", "turn-based",
)
SPATIAL = (
    "fighting-rounds", "ball-sport-team", "race-track", "racing-laps",
    "unit-commands", "base-defence", "auto-run", "flapping",
)
SHOOTER_MATCHES = ("objective-modes", "team-match", "pvp-arena")
PLACEMENT = {"checkpoints", "hazards", "pickups", "keys-and-doors", "switches"}
# Independently attachable record sections. Mode owners and demo level data go through the profile selection.
SPATIAL_ROOTS = {
    "fp", "cam", "mover", "ground_jump", "ground_run", "air_jump", "air_control", "fall_damage", "jump_buffer", "wall_slide", "ladder_climb", "orbit", "top_down", "platformer", "stances", "prone", "lean_peek", "swim",
    "speedometer", "map", "guns", "failure_policy", "door_interactions", "sound_feedback", "ammo_clip_reload", "ammo_unlimited", "reload_timing", "contact_damage", "combat", "currency", "currency_hud", "results_screen", "melee", "nav", "ranged_enemies", "enemy_turrets", "enemy_patrols", "enemy_fliers", "stealth", "clock", "bosses", "boss_health_bar", "boss_arena_lock", "physics", "scoreboard",
    "loot", "pack", "economy", "ui", "saves", "autosave", "character", "squad", "waves", "enemy_splits", "camera_views",
    "sport_broadcast", "sport_shot_clock", "sport_player_switch", "sport_periods", "sport_overtime", "sport_points_result", "sport_roster",
    "sport_passing", "sport_pass_styles", "sport_pass_icons", "sport_hoop_scoring", "sport_free_throws",
    "enemy_death_effects",
    "sport_fouls", "sport_scoreboard", "sport_half_court", "sport_clear_arc", "sport_live_edges", "sport_target_score",
    "traverse", "side", "pause", "keys", "settings_menu", "score_counter", "lives", "difficulty", "timer_hud",
    "high_scores", "tutorial", "hit_feedback", "effects", "one_hit", "time_limit", "quest_hud",
    "level_tally", "triggers", "scenes", "cutscene_skip", "quests", "quest_log", "talk", "adventure", "camera_zoom", "healing_items",
    "damage_types", "critical_hits", "killstreaks", "leaderboard", "fast_travel", "items",
    "achievements", "achievement_list", "hop", "factions", "interiors", "drop_in", "select", "wardrobe", "loadout", "bots",
}
SCREEN_ROOTS = {"ui", "failure_policy", "sound_feedback", "achievement_list", "saves", "autosave", "clock", "keys", "settings_menu", "difficulty", "time_limit",
                "achievements", "high_scores", "tutorial", "timer_hud", "currency", "currency_hud", "results_screen"}
ENGINE_NATIVE = {"title-menu", "settings-menu", "loading-screen", "pause-menu", "game-only-mode",
                 "takeover", "frame-rate-watchdog", "real-time", "bot-menus"}
def orbit_view(distance, height, fov=60, side=0):
    return {"mode": "orbit", "distance": distance, "height": height, "fov": fov, "side": side}


def chase_view(distance, height, fov=60):
    return {"mode": "chase", "distance": distance, "height": height, "fov": fov}


FIRST_VIEW = {"mode": "first"}
SEAT_VIEW = {"mode": "cockpit"}
CAMERA_VIEW_PROFILES = {
    "1080_snowboarding": {"ride": [chase_view(5.5, 2.0), chase_view(8.5, 3.4, 66)]},
    "dayz": {"foot": [FIRST_VIEW, orbit_view(3.5, 1.65, 64, 0.35)]},
    "fallout_3": {"foot": [FIRST_VIEW, orbit_view(3.1, 1.58, 59, 0.65)]},
    "farming_simulator_22": {"foot": [FIRST_VIEW, orbit_view(4.0, 1.75)],
                             "ride": [chase_view(8.0, 3.2), SEAT_VIEW]},
    "fishing_planet": {"foot": [FIRST_VIEW, orbit_view(3.9, 1.9, 57, 0.18)]},
    "freelancer": {"ride": [chase_view(9, 2.8, 65), {"mode": "cockpit", "fov": 68}]},
    "grand_theft_auto_v": {"foot": [orbit_view(2.7, 1.75, 62, 0.35), orbit_view(4.5, 2.0, 65, 0.20),
                                   orbit_view(6.1, 2.2, 68), FIRST_VIEW],
                          "ride": [chase_view(5.3, 2.1, 61), chase_view(7.8, 3, 66), chase_view(10.4, 3.7, 68), SEAT_VIEW]},
    "microsoft_flight_simulator": {"ride": [SEAT_VIEW, chase_view(13, 3.5, 62), chase_view(23, 7, 68)]},
    "midnight_club_street_racing": {"ride": [chase_view(6, 2.4), chase_view(9.2, 3, 66), SEAT_VIEW]},
    "nba_2k11": {"court": [
        {"mode": "baseline", "label": "BEHIND THE BASKET", "distance": 5.5, "height": 8, "fov": 59, "follow": 0.24},
        {"mode": "sideline", "label": "LOW SIDELINE", "distance": 8.8, "height": 3.5, "fov": 70, "follow": 0.38},
    ]},
    "need_for_speed_most_wanted": {"ride": [chase_view(6, 2.25), chase_view(8.5, 3.2, 65), SEAT_VIEW]},
    "no_man_s_sky": {"foot": [FIRST_VIEW, orbit_view(4.3, 1.85, 65, 0.3)],
                     "ride": [SEAT_VIEW, chase_view(12.0, 3.6, 68)]},
    "ridge_racer": {"ride": [chase_view(7.1, 2.5, 64), SEAT_VIEW]},
    "star_fox_64": {"ride": [chase_view(8.3, 2.15, 62), chase_view(13.7, 3, 66), SEAT_VIEW]},
    "starsiege_tribes": {"foot": [FIRST_VIEW, orbit_view(4.8, 2.05, 63)]},
    "steep": {"ride": [chase_view(5.7, 2.35, 64), SEAT_VIEW]},
}
VIEW_RIDE_STARTERS = {
    "1080_snowboarding": ("board", True),
    "farming_simulator_22": ("car", False),
    "freelancer": ("spacecraft", True),
    "microsoft_flight_simulator": ("plane", True),
    "no_man_s_sky": ("spacecraft", False),
    "star_fox_64": ("spacecraft", True),
    "steep": ("board", True),
}
SPEEDOMETER_PROFILES = {
    "burnout_3_takedown": {"unit": "km/h"},
    "carmageddon": {"unit": "mph"},
    "euro_truck_simulator_2": {"unit": "km/h", "limit": 80, "zones": [
        {"bounds": [-9, -14, 9, 6], "limit": 50},
        {"bounds": [-9, -36, 9, -14], "limit": 70},
    ]},
    "f_zero": {"unit": "km/h"},
    "microsoft_flight_simulator": {"source": "air", "unit": "kt"},
    "midnight_club_street_racing": {"unit": "mph"},
    "need_for_speed_most_wanted": {"unit": "mph"},
    "outrun": {"unit": "km/h"},
    "ridge_racer": {"unit": "km/h", "revs": True},
    "trackmania_nations_forever": {"unit": "km/h"},
}
HOOP_TITLES = {"nba_2k11", "nba_jam", "nba_street"}
BROADCAST_VIEWS = {
    "nba_street": {"mode": "sideline", "label": "COURTSIDE", "distance": 6.7, "height": 5.4, "fov": 66,
                   "follow": 0.62, "ball_weight": 0.94},
    "nba_2k11": {"mode": "sideline", "label": "BROADCAST", "distance": 8.0, "height": 11, "fov": 67,
                "follow": 0.82, "ball_weight": 0.94},
    "pro_evolution_soccer_6": {"mode": "sideline", "label": "WIDE BROADCAST", "distance": 14.0, "height": 15,
                              "fov": 69, "follow": 0.88, "ball_weight": 0.96},
}
SPORT_RULE_ROOTS = {"camera-broadcast-side": "sport_broadcast", "shot-clock": "sport_shot_clock",
                    "control-switch-teammate": "sport_player_switch", "match-quarters": "sport_periods",
                    "overtime": "sport_overtime", "win-by-points": "sport_points_result", "two-vs-two": "sport_roster",
                    "pass-to-teammate": "sport_passing", "pass-types": "sport_pass_styles", "pass-icon-receiver": "sport_pass_icons",
                    "three-point-line": "sport_hoop_scoring", "score-one-two-arc": "sport_hoop_scoring", "free-throws": "sport_free_throws",
                    "fouls-personal-team": "sport_fouls", "sport-scoreboard-hud": "sport_scoreboard",
                    "camera-court-side-follow": "sport_broadcast", "three-vs-three-half-court": "sport_half_court",
                    "possession-reset-clear": "sport_clear_arc", "no-shot-clock-no-fouls": "sport_live_edges",
                    "win-first-to-target-by-two": "sport_target_score"}
PINBALL_SOUND_TITLES = {"3d_pinball_for_windows_space_cadet", "pinball_fantasies"}
ENEMY_DEATH_PROFILES = {
    "hollow_knight": ("burst", "#e7aa65", 0.48, 10, 0.8, False, "enemy_die"),
    "hotline_miami": ("collapse", "#a23a36", 1.45, 9, 1.14, True, "enemy_die"),
    "hyper_light_drifter": ("vanish", "#e36997", 0.60, 13, 1.0, False, "projectile_hit"),
    "kill_switch": ("collapse", "#918878", 0.94, 5, 0.7, True, "enemy_die"),
    "kingdom_hearts": ("vanish", "#9d7bd6", 0.65, 14, 1.1, False, "magic_cast"),
    "kingdom_rush": ("burst", "#b87d55", 0.59, 8, 0.8, False, "enemy_die"),
    "kirby_s_adventure": ("burst", "#ffd86e", 0.40, 10, 0.62, False, "powerup"),
    "left_4_dead": ("collapse", "#ac4c45", 1.1, 7, 0.63, True, "enemy_die"),
    "max_payne": ("collapse", "#97443e", 1.3, 8, 0.75, True, "enemy_die"),
    "medievil": ("burst", "#b2d6a2", 0.75, 12, 1.0, True, "enemy_die"),
}
ENEMY_SPLIT_PROFILES = {
    "enter_the_gungeon": ("amber_blob", "Amber blob", [2, 0.1, -5], "#9f633e", (0.95, 0.54, 0.29), (15, 7, 2), 3),
    "risk_of_rain": ("trail_jelly", "Trail jelly", [5, 0.1, 0], "#a68663", (1.15, 0.72, 0.38), (18, 8, 3), 2),
    "vampire_survivors": ("mire_blob", "Mire blob", [1, 0.1, -5], "#5d916e", (1.05, 0.47), (14, 3), 2),
}
ENEMY_SPLIT_PENDING = {
    "castle_crashers": "needs evidence for the splitting enemy",
    "geometry_wars_retro_evolved": "needs the edition's projectile-driven splitter rules",
    "into_the_breach": "needs grid-turn splitting and evidence for the reported unit",
    "kingdom_rush": "needs the scenario's tower lanes and wave roster",
    "path_of_exile": "needs the sibling-dependent enemy revival rule",
    "stardew_valley": "needs the mine's splitting encounter",
    "the_legend_of_zelda": "needs weapon-dependent splitting for the encounter",
}
SOUND_CUE_PROFILES = {
    "20_minutes_till_dawn": ({"footstep_grass": "footstep_wood", "hit_light": "projectile_hit"}, {"wave_start": "enemy_alert"}),
    "a_short_hike": ({"land": "footstep_grass", "pickup_coin": "pickup_gem"}, {"glide": "dash"}),
    "advance_wars": ({"shoot": "hit_heavy", "pickup_coin": "pickup_gem"}, {"order": "lever"}),
    "adventure_capitalist": ({"pickup_coin": "pickup_gem", "level_clear": "powerup"}, {"repaid": "chest_open"}),
    "age_of_empires_ii": ({"hit_light": "hit_heavy", "footstep_grass": "footstep_wood"}, {"order": "lever"}),
    "alien_swarm": ({"footstep_grass": "footstep_stone", "projectile_hit": "hit_light"}, {"wave_start": "enemy_alert"}),
    "alone_in_the_dark": ({"footstep_grass": "footstep_wood", "land": "bump"}, {"examine": "secret_found"}),
    "amnesia_the_dark_descent": ({"footstep_grass": "footstep_stone", "hit_light": "bump"}, {"broke": "hit_heavy"}),
    "animal_crossing": ({"ui_select": "chat_pop", "pickup_coin": "pickup_gem"}, {"friend_up": "powerup"}),
    "anno_1800": ({"footstep_grass": "footstep_wood", "pickup_coin": "pickup_gem"}, {"borrowed": "lever", "repaid": "chest_open"}),
    "angry_birds": ({"ui_select": "pickup_gem"}, {
        "broke": {"wood_panel": "hit_light", "glass_panel": "pickup_gem", "stone_panel": "hit_heavy",
                  "target": "enemy_die"},
        "sling_fired": "enemy_alert", "sling_hit": "projectile_hit",
    }),
    "antichamber": ({"footstep_grass": "footstep_stone", "pickup_coin": "pickup_gem"}, {"secret": "secret_found"}),
    "armored_core": ({"land": "hit_heavy", "dash": "climb", "projectile_hit": "hit_heavy"}, {"shield": {"break": "explosion"}}),
    "assassin_s_creed": ({"footstep_grass": "footstep_stone", "hit_light": "projectile_hit"}, {"climb": "climb"}),
    "assassin_s_creed_iv_black_flag": ({"footstep_grass": "footstep_wood", "land": "bump"}, {"glide": "dash"}),
}
SOUND_PROFILE_PENDING = {
    "1080_snowboarding": "needs board, snow, and trick feedback",
    "ace_combat_04_shattered_skies": "needs aircraft and warning cues",
    "among_us": "needs the report, vote, sabotage, and task owners",
    "apex_legends": "needs directional gunfire and footstep playback",
    "ark_survival_evolved": "needs the survival scenario's harvesting and creature cues",
    "cut_the_rope": "needs the rope, bubbles, and feeding events",
}
NO_FAIL_TITLES = {
    "day_of_the_tentacle", "dear_esther", "firewatch", "fishing_planet", "grim_fandango",
    "harvest_moon", "job_simulator", "powerwash_simulator", "proteus", "return_of_the_obra_dinn",
    "the_talos_principle", "the_witness", "tomodachi_life", "unpacking", "what_remains_of_edith_finch",
}
NO_FAIL_INCOMPATIBLE = {
    "lives", "one-hit-death", "game-over", "time-limit", "enemy-ai", "bosses", "boss-phases",
    "downed-revive", "hit-points", "health-bar",
}
TIMER_SECS = {"20_minutes_till_dawn": 1200, "bomberman": 200, "overcooked": 180,
              "time_crisis": 60, "tony_hawk_s_pro_skater": 120}
TIMER_LIMITS = set(TIMER_SECS) | {"ace_combat_04_shattered_skies", "kill_switch", "max_payne", "n"}
TIMER_PLAY = {"just_cause_2", "mario_golf", "sonic_the_hedgehog", "sonic_unleashed", "super_meat_boy"}
TIMER_RACE = {"1080_snowboarding", "midnight_club_street_racing", "outrun", "ssx"}
TIMER_UNATTACHED = {"papers_please": "needs the booth's working-day clock",
                    "smite": "needs a match clock",
                    "subway_surfers": "needs active power-up durations",
                    "super_mario_bros": "needs the level countdown and game-time display units"}
CURRENCY_DROPS = {
    "nier_automata": ("MONEY", 3, 7), "palworld": ("GOLD", 2, 6), "paper_mario": ("COINS", 1, 3),
    "resident_evil_4": ("PESETAS", 50, 150), "risk_of_rain": ("GOLD", 1, 4),
}
CURRENCY_NAMES = {"monster_hunter_world": "MONEY", "rimworld": "SILVER", "rollercoaster_tycoon": "CASH",
                  "rome_total_war": "TREASURY", "stardew_valley": "GOLD"}
CURRENCY_COUNTERS = {
    "brotato": ("MATERIALS", "top_right"), "castle_crashers": ("GOLD", "top_right"),
    "dark_souls": ("SOULS", "bottom_right"), "elden_ring": ("RUNES", "bottom_right"),
    "need_for_speed_most_wanted": ("CASH", "top_right"), "ninja_gaiden": ("ESSENCE", "top_right"),
    "no_man_s_sky": ("UNITS", "top_right"), "overlord": ("GOLD", "top_right"),
    "palworld": ("GOLD", "top_right"), "paper_mario": ("COINS", "top_right"),
    "risk_of_rain": ("GOLD", "top_right"),
    "theme_hospital": ("CASH", "bottom_right"), "theme_park": ("CASH", "top_right"),
}
JUMP_HEIGHTS = {
    "cuphead": 1, "cyberpunk_2077": 1, "dead_cells": 1.2, "dead_rising_2_case_zero": 0.6,
    "fall_guys": 1.5, "grand_theft_auto_v": 0.9, "green_hell": 0.75,
    "peter_jackson_s_king_kong": 0.7, "rust": 0.9, "saints_row": 1, "satisfactory": 1,
    "the_talos_principle": 1.05, "the_witcher_3_wild_hunt": 0.9, "unreal_tournament": 1.6,
    "vintage_story": 1.1, "virtua_fighter": None, "wild_hearts": 1,
}
DEFAULT_RUN_TITLES = {
    "hitman_blood_money", "hollow_knight", "ico", "just_cause_2", "kill_switch", "kingdom_hearts",
    "l_a_noire", "left_4_dead", "lost_odyssey", "mass_effect_2", "max_payne",
}
FIRST = ("Amber", "Ashen", "Birch", "Bright", "Copper", "Dawn", "Drift", "Dusk", "Ember",
         "Fern", "Flint", "Frost", "Glass", "Hollow", "Iron", "Ivory", "Jade", "Lantern",
         "Mist", "Moss", "Quiet", "Slate", "Solar", "Violet")
LAST = ("Basin", "Beacon", "Bridge", "Circuit", "Cove", "Crossing", "Field", "Forge",
        "Garden", "Glen", "Harbor", "Haven", "Hearth", "Isle", "Junction", "Meadow",
        "Pass", "Pier", "Quarry", "Reach", "Reef", "Ridge", "Vale", "Watch")


def merge(a, b):
    """Return the selected preset with recursively merged settings."""
    out = deepcopy(a)
    for k, v in b.items():
        out[k] = merge(out[k], v) if k in out and isinstance(out[k], dict) and isinstance(v, dict) else deepcopy(v)
    return out


def preset(mechanic, genre):
    data = mechanic.get("record", {})
    return merge(data.get("any", {}), data.get(genre, {}))


def leaves(value, path=()):
    if isinstance(value, dict):
        for key, child in value.items():
            yield from leaves(child, (*path, key))
    else:
        yield path, value


def is_conflict(a, b):
    return any((x[:len(y)] == y or y[:len(x)] == x) and (x != y or u != v)
               for x, u in leaves(a) for y, v in leaves(b))


def number(atoms, mechanic, keys, unit):
    for atom in atoms:
        if mechanic not in (atom.get("existing_id"), atom["id"]):
            continue
        for key in keys:
            value = str(atom.get("numbers", {}).get(key, ""))
            match = re.fullmatch(r"(\d+(?:\.\d+)?)" + unit, value.strip(), re.IGNORECASE)
            if match:
                return float(match[1])
    return None


def range_value(raw, unit):
    match = re.fullmatch(r"(?:about |every )?(\d+(?:\.\d+)?)\s*(?:-|to)\s*(\d+(?:\.\d+)?)\s*" + unit, str(raw).strip())
    return [float(match[1]), float(match[2])] if match else None


def adapted_patch(ident, p, atoms, genre, screen, goal):
    if ident == "first-person" and not screen:
        return {"fp": True}
    if ident == "melee-attack" and not screen and genre == "Walking sim":
        return {"melee": {}, "combat": {}}
    if ident == "double-jump" and not screen:
        p.pop("platformer", None)  # the named legacy preset is for explicit platformer prompts
        count = number(atoms, ident, ("air jumps", "extra jumps"), r"")
        if count is not None and count.is_integer():
            p["air_jump"]["count"] = int(count)
    if ident == "jump-buffer":
        window = number(atoms, ident, ("time", "window"), r"\s*s")
        if window is not None:
            p["jump_buffer"] = window
    if ident == "fall-damage" and not screen:
        safe = number(atoms, ident, ("safe_distance", "safe", "threshold", "drop"), r"\s*(?:m|blocks?)?")
        rate = number(atoms, ident, ("damage_per_unit",), r"")
        if safe is not None:
            p["fall_damage"]["safe_distance"] = safe
        if rate is not None:
            p["fall_damage"]["damage_per_unit"] = rate
    if ident in {"health-bar", "hit-points"} and not screen and genre == "Walking sim":
        hp = number(atoms, "hit-points", ("max", "points", "health", "hp"), r"(?:\s*hp)?")
        return {"combat": {"health": hp or 20}}
    if ident == "enemy-ai" and not screen and genre == "Walking sim":
        return {"combat": {}, "nav": {"kinds": "hostile"}}
    if ident == "bosses" and not screen and genre == "Walking sim":
        return {"combat": {}, "bosses": {"watch_guard": {"kind": "zombie", "called": "WATCH GUARD",
                                                        "health": 40, "ahead": 16, "arena": {"radius": 9}}}}
    if ident in {"save-load", "save-slots"} and genre == "Walking sim":
        return {"saves": {"slots": 1}}
    if ident in {"level-based", "level-clear", "reach-goal"} and goal is not None:
        return {"goal": goal}
    if goal is not None and ident == "checkpoints":
        mark = "res://assets/level/checkpoint_flag/checkpoint_flag.glb"
        return {"saves": {"slots": 1}, "items": [{"glb": mark, "p": [0, 0, -9],
                                                  "checkpoint": "trail post", "ghost": 1}]}
    if goal is not None and ident == "hazards":
        return {"items": [{"kind": "hazard", "p": [5, 0, -10], "damage": 2}]}
    if goal is not None and ident == "pickups":
        coin = "res://assets/pickups/pk_coin/pk_coin.glb"
        return {"saves": {}, "items": [{"id": "trail_coin", "glb": coin, "p": [2, 0.2, -8],
                                        "take": True, "ghost": 1}]}
    if goal is not None and ident == "keys-and-doors":
        return {"items": [{"kind": "key", "key": "blue", "p": [-4, 0.25, -7]},
                          {"kind": "locked_door", "key": "blue", "p": [-5, 0, -14]}]}
    if goal is not None and ident == "switches":
        return {"items": [{"kind": "switch", "id": "trail_switch", "p": [5, 0, -7], "sets": "trail_open"},
                          {"kind": "door", "flag": "trail_open", "p": [7, 0, -14]}]}
    if ident == "coyote-time" and "platformer" in p:
        window = number(atoms, ident, ("time", "window"), r"\s*s")
        if window is not None:
            p["platformer"]["coyote"] = window
    if ident == "difficulty" and "difficulty" in p:
        p["difficulty"]["level"] = "normal"
    return p


def normalize(key):
    return re.sub(r"\s+", " ", key.lower().strip())


LIFT_PROFILES = {
    "dark_souls": {"at": (13, -3), "rise": 3.5, "speed": 1.4, "mode": "shuttle", "wait": 0},
    "elden_ring": {"at": (5, -15), "rise": 4.5, "speed": 1.8, "mode": "ride", "wait": 2.5},
    "dead_space": {"at": (-12, -4), "rise": 4.2, "speed": 2.0, "mode": "call", "initial_stop": 1},
    "soma": {"at": (11, -3), "rise": 3.2, "speed": 1.5, "mode": "call", "initial_stop": 1},
}


def lift_route(profile):
    x, z = profile["at"]
    rise = profile["rise"]
    items = [
        {"kind": "lift", "id": "route_lift", "p": [x, -1.5, z], "to": [0, rise, 0],
         "speed": profile["speed"], "mode": profile["mode"], "wait": profile.get("wait", 0)},
        {"id": "lift_landing", "p": [x + 3.24, rise - 0.3, z], "s": [4, 0.6, 4], "c": "#77746b"},
        {"glb": "res://assets/level/checkpoint_flag/checkpoint_flag.glb", "p": [x + 3.6, rise, z],
         "checkpoint": "upper_landing", "yaw": -90, "ghost": 1},
    ]
    if profile["mode"] == "call":
        panels = [[-2.2, 0.35, 0.8], [2.2, 0.35, 0.8]]
        items[0].update(initial_stop=profile["initial_stop"], panel_offsets=panels)
        for stop, (dx, dy, dz) in enumerate(panels):
            items.append({"id": f"lift_panel_{stop}", "p": [x + dx, stop * rise + dy, z + dz],
                          "s": [0.35, 0.7, 0.3], "c": "#9aaebb", "ghost": 1})
    return items


def scenario(slug, title, catalogue, bases, index):
    evidence = LIB / "mechanic_needs/games" / (slug + ".json")
    need = read(evidence) if evidence.is_file() else {}
    atoms = need.get("atoms", [])
    ordered_atoms = sorted(atoms, key=lambda x: x.get("first_unit") != 1)
    resolved = [resolve_catalogue_id(a, catalogue, slug)[0] for a in ordered_atoms]
    candidates = list(dict.fromkeys([*resolved, *title.get("mechanics", [])]))
    candidates = [i for i in candidates if i in catalogue]
    if slug == "into_the_breach" and "grid-tactics" not in candidates:
        candidates.insert(0, "grid-tactics")
    if slug == "hades" and "ammo-clip-reload" in candidates and "ammo-unlimited" in catalogue:
        candidates.append("ammo-unlimited")
    if slug in PINBALL_SOUND_TITLES and "sfx-feedback" in candidates and "pinball-flippers-bumpers" not in candidates:
        candidates.append("pinball-flippers-bumpers")
    if slug == "angry_birds" and "sfx-feedback" in candidates and "slingshot-pull-release" not in candidates:
        candidates.append("slingshot-pull-release")
    no_fail = slug in NO_FAIL_TITLES and "no-fail-state" in candidates
    incompatible = set(NO_FAIL_INCOMPATIBLE) if no_fail else set()
    if slug == "farming_simulator_22":
        incompatible.add("auto-run")  # a driving cruise control is separate from the foot autorunner
    if slug == "freelancer":
        incompatible.add("base-defence")  # the active ship is the player, not a strategy cursor
    if slug == "dark_souls":
        incompatible.add("drop-in")  # the catalogue preset starts with a parachute descent
    if slug == "microsoft_flight_simulator":
        incompatible.add("side-scroller")
    if slug in HOOP_TITLES:
        incompatible |= {"bot-opponents", "shooting", "aiming", "blocking", "score", "stats", "combos", "co-op-bot"}
    if slug == "nba_street":
        incompatible |= {"diving", "time-limit"}
    if slug == "pro_evolution_soccer_6":
        incompatible |= {"bot-opponents", "shooting", "aiming"}
    if slug in PINBALL_SOUND_TITLES:
        incompatible |= {"shooting", "bot-opponents", "use-item-on", "side-scroller", "missions",
                         "combos", "lock-on", "switches", "hazards", "lives", "level-based",
                         "level-bonus-tally", "difficulty"}
    if no_fail and slug in {"job_simulator", "proteus", "what_remains_of_edith_finch"}:
        incompatible |= {"score", "score-counter", "high-scores", "hit-feedback"}
    if no_fail and slug == "tomodachi_life":
        incompatible |= {"ball-sport-team", "reach-goal", "level-clear", "level-based"}
    arch, world = title.get("archetype"), need.get("world", "")
    voxel_atoms = {"voxel-world", "block-placing", "mining"}
    voxel_evidence = {a.get("existing_id") or a["id"] for a in ordered_atoms}
    block = world == "block world" or (not world and voxel_atoms.issubset(candidates)) or (
        "voxel-world" in voxel_evidence and voxel_atoms.issubset(voxel_evidence))
    genre = "Block sandbox" if block else "Walking sim"
    base = bases[genre]
    screen = genre == "Walking sim" and (
        slug == "into_the_breach" or world.startswith("screen") or (arch in {"single_screen", "node_map"} and any(i in candidates for i in SCREEN))
    ) and slug not in PINBALL_SOUND_TITLES
    family = next((i for i in SCREEN if i in candidates and preset(catalogue[i], genre)), None) if screen else None
    if not screen and genre == "Walking sim":
        families = SHOOTER_MATCHES + SPATIAL if arch in {"team_objective_map", "closed_arena"} else SPATIAL
        family = next((i for i in families if i in candidates and i not in incompatible and preset(catalogue[i], genre)), None)
    # Original starter floor and layout. The preset can supply a complete prototype arena or board.
    name = FIRST[index // len(LAST)] + " " + LAST[index % len(LAST)]
    rec = {"title": name.upper(), "genre": genre, "by": "title-scenario",
           "cam": {"offset": [0, 4, 6.5]}, "start": [0, 0.1, 0],
           "mover": {"speed": 4, "accel": 30, "gravity": 22, "jump": 1, "lock": ""},
           "sky": "#263249", "ambient": "#b8adc7"}
    terrain = {"p": [0, -0.25, -14], "s": [40, 0.5, 64], "c": "#526666"}
    if genre == "Block sandbox":
        rec.update({k: deepcopy(base[k]) for k in ("sandbox", "mover", "cam", "start", "items") if k in base})
        rec["sandbox"]["seed"] = 1231 + index * 37
    elif screen:
        rec["ui"] = {"screen": True, "bg": "#192230"}
    elif world == "endless world":
        rec["world"] = deepcopy(base["world"])
        rec["world"].pop("gate", None)  # discovery goals do not need a physical gate
        rec["world"]["seed"] = 1231 + index * 37
    else:
        rec["items"] = [terrain]
        if not family and slug != "tomodachi_life" and slug not in PINBALL_SOUND_TITLES:
            rec["goal"] = [17, 0.1, 0] if slug == "super_meat_boy" else [0, 0.1, -22]

    if not family and screen:
        rec["ui"]["menu"] = {"items": [{"text": "SURVEY", "do": "add surveys 1", "bot": True}]}
        rec["ui"]["hud"] = [{"kind": "label", "text": "SURVEYS {surveys}", "at": [5, 18]}]

    if not screen and slug in VIEW_RIDE_STARTERS:
        kind, start_in_ride = VIEW_RIDE_STARTERS[slug]
        vehicle = {"kind": kind, "at": [2, -3], "yaw": 0}
        if slug == "farming_simulator_22":
            vehicle.update(top=10, accel=3.0, drift=False, eye=1.6)
        if slug == "freelancer":
            vehicle.update(cockpit=[0, 0.55, -1.6])
        if slug == "microsoft_flight_simulator":
            vehicle.update(guns=False)
        if start_in_ride:
            rec["vehicle_only"] = {}
            rec.pop("goal", None)
        rec["vehicles"] = [vehicle]
    if not screen and "hud-speedometer" in candidates:
        if slug == "euro_truck_simulator_2":
            rec["vehicles"] = [{"kind": "car", "model": "res://assets/props/v_truck/v_truck.glb",
                                "at": [0, -2], "top": 25, "accel": 3, "drift": False}]
            rec["vehicle_only"] = {}
        elif slug == "f_zero":
            rec["vehicles"] = [{"kind": "hover", "at": [0, -2], "top": 25, "accel": 10}]
            rec["vehicle_only"] = {}
        elif slug == "outrun":
            rec["vehicles"] = [{"kind": "car", "at": [0, -2], "top": 30, "accel": 8}]
            rec["vehicle_only"] = {}
    if not screen and slug == "midnight_club_street_racing":
        rec["race"] = {"kind": "car", "laps": 3, "rivals": 3}
        rec.pop("goal", None)

    choices, pending, used = [], {}, set()
    native = set()
    goal = rec.get("goal")
    settings = {}
    ranked = [i for i in candidates if i != family]
    dependent = {"boss-health-bar", "boss-arena-lock", "quest-log", "cutscene-skip", "scoreboard",
                 "ladder-climb", "ammo-clip-reload", "ammo-unlimited", "timer-hud", "currency", "results-screen", "jumping", "ground-running", "achievements-list"}
    # Add the lift route after mechanics that replace the starter's item list.
    ranked.sort(key=lambda i: (3 if i == "moving-platforms" and slug in LIFT_PROFILES else
                               2 if i in {"hud-currency-counter", "reload-timing", "milestone-autosave", "contact-damage"} else int(i in dependent),
                               goal is not None and i in PLACEMENT))
    for ident in ([family] if family else []) + ranked:
        if ident in incompatible:
            adapter_reasons = {
                ("farming_simulator_22", "auto-run"): "needs a vehicle cruise control",
                ("freelancer", "base-defence"): "needs the flight encounter's rules",
                ("dark_souls", "drop-in"): "needs the session's summon and join rules",
                ("microsoft_flight_simulator", "side-scroller"): "needs a flight scene",
            }
            pending[ident] = adapter_reasons.get((slug, ident), "needs rules for a pinball table" if slug in PINBALL_SOUND_TITLES
                                                  else "the scenario uses a non-combat or nonterminal rule instead")
            if slug in HOOP_TITLES or slug == "pro_evolution_soccer_6":
                pending[ident] = "needs the sport's own rules or stats"
            continue
        m = catalogue[ident]
        p = adapted_patch(ident, preset(m, genre), atoms, genre, screen, goal)
        lift_items = lift_route(LIFT_PROFILES[slug]) if ident == "moving-platforms" and slug in LIFT_PROFILES else []
        if lift_items:
            p = {}
        if ident == "hud-speedometer":
            profile = SPEEDOMETER_PROFILES.get(slug)
            if not profile or screen:
                pending[ident] = "needs the scenario's vehicle speed source"
                continue
            p = {"speedometer": {"source": "ground", **deepcopy(profile)}}
        if ident == "shops" and slug in FIXED_PRICE_SHOP_TITLES and not screen:
            starter_stock = {
                "cuphead": ("COINS", {"spread_kit": {"called": "SPREAD KIT", "gun": "scatter", "price": 4},
                                       "trail_charm": {"called": "TRAIL CHARM", "price": 3}}),
                "dead_rising_2_case_zero": ("CASH", {"scatter_kit": {"called": "SCATTER KIT", "gun": "scatter", "price": 5000},
                                                    "medicine": {"called": "MEDICINE", "price": 25000}}),
                "elden_ring": ("RUNES", {"field_tonic": {"called": "FIELD TONIC", "price": 4},
                                         "trail_kit": {"called": "TRAIL KIT", "price": 8}}),
                "pokemon_red_and_blue": ("CASH", {"field_tonic": {"called": "FIELD TONIC", "price": 5},
                                                 "capture_supply": {"called": "CAPTURE SUPPLY", "price": 8}}),
                "saints_row": ("CASH", {"scatter_kit": {"called": "SCATTER KIT", "gun": "scatter", "price": 12},
                                       "shell_pack": {"called": "SHELL PACK", "ammo": {"shells": 8}, "price": 5},
                                       "rations": {"called": "RATIONS", "price": 4},
                                       "workwear": {"called": "WORKWEAR", "price": 6}}),
            }
            money_name, stock = starter_stock[slug]
            documented_price = number(atoms, "shop-buy-with-currency", ("dose",), r"\s*cash")
            if documented_price is not None and "medicine" in stock:
                stock["medicine"]["price"] = int(documented_price)
            p = {"pack": {"money_name": money_name, "items": stock,
                          "shops": {"market": {"name": "OUTPOST MARKET", "at": [0, -3],
                                               "reach": 2.5, "sells": list(stock)}}}}
        if ident == "physics-objects" and slug == "angry_birds":
            p["physics"]["bodies"] = [
                {"id": "launched_body", "kind": "ball", "mass": 2, "at": [0, 0.34, -2]},
                {"id": "wood_panel", "kind": "crate", "mass": 2, "breaks": 4, "at": [0, 0.45, -6.5]},
                {"id": "glass_panel", "kind": "pot", "mass": 1, "breaks": 2.6, "at": [-1.1, 0.25, -7]},
                {"id": "stone_panel", "kind": "stone_block", "mass": 5, "breaks": 6.5, "at": [1.15, 0.5, -7.5]},
                {"id": "target", "kind": "ball", "mass": 1.3, "breaks": 3.6, "at": [0, 0.35, -8.5]},
            ]
        if ident == "slingshot-pull-release" and slug == "angry_birds":
            p["slingshot"].update(target=[0, -8.5], speed=15, lift=0.7, pull_time=0.75)
        if slug in PINBALL_SOUND_TITLES and ident in {"ball-physics", "pinball-flippers-bumpers"}:
            center = [1, -4] if slug == "3d_pinball_for_windows_space_cadet" else [0, -3]
        if ident == "ball-physics" and slug in PINBALL_SOUND_TITLES:
            p["physics"].pop("goals", None)
            p["physics"]["bodies"] = [{"id": "ball", "kind": "ball", "at": [center[0], 0.3, center[1]]}]
        if ident == "pinball-flippers-bumpers" and slug in PINBALL_SOUND_TITLES:
            p["pinball"].update(ball_at=center, bumpers=[
                {"at": [center[0] - 0.15, center[1] + 0.25], "r": 0.85, "kick": 6},
                {"at": [center[0] + 2.8, center[1] - 3.2], "r": 0.75, "kick": 7},
            ], flippers=[
                {"at": [center[0] + 1.4, center[1] - 2.4], "reach": 1.1, "kick": 8, "dir": [-0.3, -1]},
                {"at": [center[0] + 0.7, center[1] + 2.8], "reach": 1.2, "kick": 8, "dir": [0.3, -1]},
            ])
        if ident == "ball-sport-team" and slug in HOOP_TITLES:
            court = p["sport"]
            count = 5 if slug == "nba_2k11" else 3
            court.update(pitch={"size": [15, 28], "centre": [0, -14]},
                         goal={"mode": "hoop", "width": 0.49, "height": 3.05, "long_range": 6.75},
                         kick={"pass": 13 if slug == "nba_street" else 12, "shoot": 14, "lift": 1.2, "reach": 1.05},
                         shoot_range={"nba_2k11": 10.5, "nba_jam": 9.5, "nba_street": 9.5}[slug],
                         teams=[{"name": "EMBER", "colour": "#bd553b", "size": count},
                                {"name": "SLATE", "colour": "#375a90", "size": count}],
                         rules={"offside": False, "foul": slug == "nba_2k11", "win": 0, "time": 180})
            if count == 5:
                for team in court["teams"]:
                    team["roles"] = ["def", "def", "mid", "fwd", "fwd"]
            if slug == "nba_street":
                court["pitch"] = {"size": [15, 16], "centre": [0, -8]}
                court["rules"].update(win=0, time=180, shot_clock=24, foul=True)
            p["physics"]["bodies"][0].update(at=[0, 0.12, -8 if slug == "nba_street" else -14], r=0.12, mass=0.62)
            p["fp"] = False
            terrain["c"] = "#a97548"
        if ident in SPORT_RULE_ROOTS:
            profile = {
                "camera-broadcast-side": BROADCAST_VIEWS.get(slug) if slug != "nba_street" else None,
                **({"camera-court-side-follow": BROADCAST_VIEWS[slug], "three-vs-three-half-court": True,
                    "possession-reset-clear": True, "no-shot-clock-no-fouls": True,
                    "win-first-to-target-by-two": {"target": 21, "margin": 2}} if slug == "nba_street" else {}),
                "pass-to-teammate": True if slug in HOOP_TITLES else None,
                "pass-types": True if slug in {"nba_2k11", "nba_street"} else None,
                "pass-icon-receiver": True if slug == "nba_2k11" else None,
                "three-point-line": {"inside": 2, "outside": 3, "arc": 7.24, "corner": 6.7, "free_throw": 1}
                                    if slug in {"nba_2k11", "nba_jam"} else None,
                "score-one-two-arc": {"inside": 1, "outside": 2, "arc": 6.5, "corner": 6.2}
                                     if slug == "nba_street" else None,
                "free-throws": {"distance": 4.2, "release": 0.64, "window": 0.15} if slug == "nba_2k11" else None,
                "fouls-personal-team": {"personal_limit": 6, "bonus_from": 5, "bonus_shots": 2, "reserves_per_team": 4}
                                       if slug == "nba_2k11" else None,
                "sport-scoreboard-hud": True if slug == "nba_2k11" else None,
                **({"shot-clock": {"seconds": 24}, "control-switch-teammate": True,
                    "match-quarters": {"count": 4, "seconds": 300 if slug == "nba_2k11" else 180, "break_seconds": 2},
                    "overtime": {"seconds": 300}, "win-by-points": True,
                    "two-vs-two": {"players_per_team": 2} if slug == "nba_jam" else None}
                   if slug in {"nba_2k11", "nba_jam"} else {}),
            }.get(ident)
            if profile is None or "sport" not in settings:
                pending[ident] = "needs the sport's own rules and court"
                continue
            p = {SPORT_RULE_ROOTS[ident]: deepcopy(profile)}
        if ident == "camera-view-toggle":
            profile = CAMERA_VIEW_PROFILES.get(slug)
            if profile is None or screen:
                pending[ident] = "needs the scenario's camera views"
                continue
            p = {"camera_views": deepcopy(profile)}
        if slug == "into_the_breach" and ident == "grid-tactics":
            p["abilities"] = {
                "units": [
                    {"id": "anchor", "side": 0, "vals": {"hp": 5, "speed": 9, "move": 3, "armoured": 1}, "piles": {"skills": ["ram"]}},
                    {"id": "kite", "side": 0, "vals": {"hp": 4, "speed": 8, "move": 4, "flying": 1}, "piles": {"skills": ["pulse"]}},
                    {"id": "relay", "side": 0, "vals": {"hp": 4, "speed": 7, "move": 3}, "piles": {"skills": ["beam"]}},
                    {"id": "crawler", "side": 1, "vals": {"hp": 4, "speed": 4, "move": 3}, "piles": {"skills": ["claw"]}},
                    {"id": "spitter", "side": 1, "vals": {"hp": 4, "speed": 3, "move": 3}, "piles": {"skills": ["spit"]}},
                ],
                "defs": {i: {"name": i.upper(), "range": r, "do": [{"damage": dmg}]}
                         for i, r, dmg in [("ram", 1, 2), ("pulse", 2, 1), ("beam", 3, 1), ("claw", 1, 1), ("spit", 3, 1)]},
            }
            p["abilities"]["templates"] = {
                "burrower": {"side": 1, "vals": {"hp": 3, "speed": 2, "move": 2}, "piles": {"skills": ["claw"]}},
                "skirmisher": {"side": 1, "vals": {"hp": 2, "speed": 5, "move": 2}, "piles": {"skills": ["spit"]}},
            }
            for attack in p["abilities"]["defs"].values():
                attack["grid_impact"] = True
            defs = p["abilities"]["defs"]
            defs["beam"]["grid_flame"] = True
            defs["lance"] = {"name": "ARC LANCE", "range": 3, "grid_impact": True, "do": [{"damage": 2}]}
            defs["lance_plus"] = {"name": "ARC LANCE+", "range": 4, "grid_impact": True, "do": [{"damage": 3}]}
            defs["ram_plus"] = {"name": "RAM+", "range": 1, "grid_impact": True, "grid_push": 1, "do": [{"damage": 3}]}
            defs["ward"] = {"name": "WARD", "aim": "none", "grid_requires": "tactics_hit_shields",
                            "do": [{"apply": "grid_hit_shield", "to": "self"}]}
            defs["freeze"] = {"name": "FREEZE", "range": 2, "grid_requires": "tactics_freeze_status",
                              "do": [{"apply": "grid_frozen"}]}
            defs["claw"]["do"].append({"apply": "grid_web"})
            p["abilities"]["units"][0]["piles"]["skills"].append("ward")
            p["abilities"]["units"][2]["piles"]["skills"].append("freeze")
            p["abilities"]["defs"]["repair"] = {"name": "REPAIR", "aim": "none", "grid_repair": True, "do": [{"heal": 1}]}
            for unit in p["abilities"]["units"]:
                if unit["side"] == 0:
                    unit["piles"]["skills"].append("repair")
            for attack in ("ram", "pulse"):
                p["abilities"]["defs"][attack]["grid_push"] = 1
            p["battle"] = {"start": True, "pace": 0.35, "end": "results"}
            p["tactics"] = {"overview": True, "at": {"anchor": [1, 2], "kite": [1, 4], "relay": [2, 3],
                                                     "crawler": [5, 2], "spitter": [5, 4]},
                            "walls": [[3, 2], [3, 3], [4, 5]], "cover": [[4, 2], [2, 1]]}
        if slug == "into_the_breach" and ident == "pilot-passive-skill":
            p = {"tactics_pilots": {"crew": {
                "anchor": {"name": "VALE", "colour": "#ffd786", "passive": {"health": 1},
                           "levels": [{"xp": 2, "skill": {"move": 1}}, {"xp": 4, "skill": {"health": 1}}]},
                "kite": {"name": "PERRIN", "colour": "#70f1e1", "passive": {"move": 1},
                         "levels": [{"xp": 2, "skill": {"health": 1}}, {"xp": 4, "skill": {"armour": 1}}]},
                "relay": {"name": "MICA", "colour": "#e9b8fa", "passive": {"armour": 1},
                          "levels": [{"xp": 2, "skill": {"move": 1}}, {"xp": 4, "skill": {"health": 1}}]},
            }}}
        if slug == "into_the_breach" and ident == "grid-weapon-slots":
            p = {"tactics_weapon_slots": {"slots": 2, "units": {"anchor": 1, "crawler": 1, "spitter": 1}}}
        if slug == "into_the_breach" and ident == "reactor-core-power":
            p = {"tactics_reactor": {"upgrades": {
                "hull": {"name": "ANCHOR +1 HEALTH", "kind": "health", "unit": "anchor", "cost": 1, "max": 2},
                "thrusters": {"name": "RELAY +1 MOVE", "kind": "move", "unit": "relay", "cost": 1, "max": 2},
            }}}
        if slug == "into_the_breach" and ident == "weapon-upgrade-power":
            p = {"tactics_weapon_upgrades": {"upgrades": {
                "arc_lance": {"name": "UPGRADE KITE ARC LANCE", "kind": "weapon", "unit": "kite", "cost": 1,
                              "ability": "lance", "replacement": "lance_plus"},
                "ram": {"name": "UPGRADE ANCHOR RAM", "kind": "weapon", "unit": "anchor", "cost": 1,
                        "ability": "ram", "replacement": "ram_plus"},
            }}}
        if slug == "into_the_breach" and ident == "reputation-reward":
            p = {"tactics_reputation": {"main": 1, "bonus": 1, "island_ends": [0, 1]}}
        if slug == "into_the_breach" and ident == "shop-after-island":
            p = {"tactics_island_shop": {"stock": {
                "arc_lance": {"name": "ARC LANCE (KITE)", "kind": "weapon", "price": 2, "unit": "kite", "ability": "lance"},
                "coil_core": {"name": "REACTOR CORE", "kind": "core", "price": 1, "amount": 1},
                "grid": {"name": "GRID REPAIR", "kind": "grid", "price": 1, "amount": 1},
            }}}
        if slug == "into_the_breach" and ident == "power-grid-shared":
            p = {"tactics_power_grid": {"start": 5, "max": 7, "missions": [
                {"at": {"anchor": [1, 5], "kite": [1, 6], "relay": [2, 3], "crawler": [6, 6], "spitter": [5, 2]},
                 "buildings": [{"at": [1, 1], "hp": 1, "population": 125},
                               {"at": [3, 6], "hp": 2, "population": 225},
                               {"at": [6, 5], "hp": 2, "population": 200}]},
            ]}}
        if slug == "into_the_breach" and ident == "mission-objectives-bonus":
            primary = {"kind": "survive", "text": "DEFEND THE GRID"}
            p = {"tactics_mission_objectives": {"stages": [
                {"main": primary, "bonus": [{"kind": "protect", "at": [2, 0], "text": "PROTECT WEST HABITAT"},
                                             {"kind": "defeat", "count": 2, "text": "DEFEAT HOSTILES"}]},
                {"main": primary, "bonus": [{"kind": "protect", "at": [3, 6], "text": "PROTECT SOUTH HABITAT"},
                                             {"kind": "limit_hits", "limit": 1, "text": "LIMIT BUILDING HITS"}]},
            ]}}
        if slug == "into_the_breach" and ident == "building-civilian-tile":
            p = {"tactics_buildings": {"tiles": [
                {"at": [2, 0], "hp": 1, "population": 110}, {"at": [4, 0], "hp": 2, "population": 150},
                {"at": [6, 5], "hp": 2, "population": 240},
            ]}}
        if slug == "into_the_breach" and ident in {"terrain-forest-burns", "terrain-sand-smoke", "terrain-acid-pool"}:
            tiles = {
                "terrain-forest-burns": ("tactics_forest", [[2, 4], [7, 2]]),
                "terrain-sand-smoke": ("tactics_sand", [[1, 6], [5, 6]]),
                "terrain-acid-pool": ("tactics_acid_pools", [[2, 6], [6, 1]]),
            }
            terrain, coords = tiles[ident]
            p = {terrain: {"tiles": coords}}
        if slug == "into_the_breach" and ident == "terrain-mountain-block":
            p = {"tactics_mountains": {"tiles": [[3, 1], [6, 3]]}}
        if slug == "into_the_breach" and ident == "terrain-ice-tile":
            p = {"tactics_ice": {"tiles": [[2, 5], [5, 5]]}}
        if slug == "into_the_breach" and ident == "push-into-water-drown":
            p = {"tactics_deep_water": {"tiles": [[4, 1], [6, 2]], "cue": "swim_splash"}}
        if slug == "into_the_breach" and ident == "push-into-chasm-kill":
            p = {"tactics_chasms": {"tiles": [[6, 4], [4, 6]]}}
        if ident == "push-collision-damage" and slug == "into_the_breach":
            p = {"tactics_push_collision": {"damage": 1, "obstacles": [
                {"at": [4, 3], "hp": 2}, {"at": [5, 1], "hp": 1},
            ]}}
        if ident == "emerge-tiles-telegraph" and slug == "into_the_breach":
            p = {"tactics_reinforcements": {"block_damage": 1, "block_priority": 9, "retry_blocked": True, "schedule": [
                {"id": "burrower", "kind": "burrower", "at": [2, 2], "after_round": 1},
                {"id": "skirmisher", "kind": "skirmisher", "at": [5, 3], "after_round": 2},
            ]}}
        if ident == "enemy-death-effect":
            death = (("burst", "#f4ad51", 0.52, 9, 0.75, False, "enemy_die")
                     if slug == "into_the_breach" else ENEMY_DEATH_PROFILES.get(slug))
            if not death or (screen and slug != "into_the_breach"):
                pending[ident] = ("needs the grid unit's death animation" if slug == "into_the_breach"
                                  else "needs the scenario's enemy defeat cue")
                continue
            mode, colour, duration, count, spread, body, cue = death
            p = {"enemy_death_effects": {"mode": mode, "colour": colour, "duration": duration,
                                          "particles": count, "spread": spread, "body": body, "cue": cue}}
        if ident == "enemy-split-on-death":
            profile = ENEMY_SPLIT_PROFILES.get(slug)
            if profile is None:
                pending[ident] = ENEMY_SPLIT_PENDING.get(slug, "needs the scenario's splitting enemy")
                continue
            stem, called, at, tint, scales, health, count = profile
            names = [stem, stem + "_small", stem + "_tiny"][:len(scales)]
            actors = {name: {"model": "slime", "called": called if i == 0 else "Small " + called.lower(),
                             "behaviour": "hostile", "health": hp, "speed": 1.8 + 0.45 * i,
                             "damage": max(1, 2 - i), "tint": tint, "scale": scale}
                      for i, (name, scale, hp) in enumerate(zip(names, scales, health))}
            actors[stem]["at"] = at
            for name in names[1:]:
                actors[name]["split_child"] = True
            rules = {name: {"kind": child, "count": count if i == 0 else 2, "spread": 0.66 - 0.2 * i}
                     for i, (name, child) in enumerate(zip(names, names[1:]))}
            p = {"combat": {}, "enemy_splits": {"kinds": actors, "on_death": rules}}
        if ident == "sfx-feedback":
            if slug in PINBALL_SOUND_TITLES:
                remap, events = ({"ui_select": "pickup_gem"}, {
                    "bumper": "bump" if slug == "3d_pinball_for_windows_space_cadet" else "hit_light",
                    "flipped": "swing",
                })
            else:
                profile = SOUND_CUE_PROFILES.get(slug)
                if profile is None:
                    pending[ident] = SOUND_PROFILE_PENDING.get(slug, "needs the scenario's action cues")
                    continue
                remap, events = profile
            p["sound_feedback"] = {"remap": remap, "events": events}
        if ident == "door-open":
            profiles = {
                "dayz": {"activation": "use", "time": 0.48},
                "dead_space": {"activation": "proximity", "time": 0.65, "reach": 2.2, "close_delay": 1.2},
                "hitman_blood_money": {"activation": "use", "time": 0.5, "noise": 2.5},
                "kingdom_hearts": {"activation": "use", "time": 0.7},
                "left_4_dead": {"activation": "use", "time": 0.35},
                "luigi_s_mansion": {"activation": "use", "time": 0.65},
                "max_payne": {"activation": "use", "time": 0.34},
                "medievil": {"activation": "use", "time": 0.6},
                "phasmophobia": {"activation": "drag", "drag_rate": 0.012, "time": 0.3, "reach": 1.65},
                "pubg_battlegrounds": {"activation": "use", "time": 0.38, "noise": 14},
                "quake": {"activation": "proximity", "time": 0.42, "reach": 2, "close_delay": 1},
                "resident_evil": {"activation": "use", "time": 0.65},
                "return_of_the_obra_dinn": {"activation": "use", "time": 0.55},
            }
            settings_for_door = profiles.get(slug)
            if not settings_for_door or screen or genre != "Walking sim":
                pending[ident] = "needs the scenario's door placement and interaction"
                continue
            door = p["door_interactions"]["side_door"]
            door.update(settings_for_door)
            if door["activation"] in {"proximity", "flags"}:
                door.update(open=[2.0, 0, 0], turn=[0, 0, 0])
            if slug == "dead_space":
                p["door_interactions"]["staff_door"] = {
                    **door, "name": "MAINTENANCE ROOM", "p": [-4, 0, -12], "requires": ["maintenance_access"],
                }
        if ident == "no-fail-state":
            if not no_fail:
                pending[ident] = "needs the scenario's permitted setbacks and completion rules"
                continue
            if slug == "the_talos_principle":
                p["failure_policy"]["checkpoint"] = True
            if slug in {"fishing_planet", "the_witness"}:
                p["failure_policy"]["objective_failure"] = True
        if ident == "contact-damage":
            tuning = {
                "20_minutes_till_dawn": {"cooldown": 0.8},
                "brotato": {"cooldown": 0.55, "per_wave": 1, "boss_amount": 30},
                "hollow_knight": {"cooldown": 1.0},
                "kirby_s_adventure": {"cooldown": 0.9},
                "larax_and_zaco": {"cooldown": 0.7},
                "mega_man_2": {"amount": 2, "cooldown": 1.0},
                "ori_and_the_blind_forest": {"cooldown": 0.8},
                "smash_tv": {"cooldown": 0.65},
                "spelunky": {"cooldown": 0.8},
                "super_mario_bros": {"cooldown": 1.0},
                "super_mario_galaxy": {"cooldown": 1.0},
                "super_mario_sunshine": {"cooldown": 1.0},
                "super_metroid": {"amount": 2, "cooldown": 0.8},
                "vampire_survivors": {"cooldown": 0.75, "contact_only": True},
            }.get(slug)
            if tuning is None or screen:
                pending[ident] = {
                    "sonic_the_hedgehog": "needs damage gating by curl and spin",
                    "spyro_the_dragon": "needs the follower colour damage states",
                    "star_fox_64": "needs craft shield and terrain impact rules",
                    "panzer_dragoon": "needs the flying avatar's collision body",
                    "outlast": "needs the enemy grab and strike responses",
                    "kingdom_rush": "needs evidence for direct player contact damage",
                    "kingdom_hearts": "needs evidence for direct body damage apart from enemy attacks",
                }.get(slug, "needs the scenario's contact damage rules")
                continue
            p["contact_damage"].update(tuning)
        if ident == "milestone-autosave":
            if slug == "saints_row":
                pending[ident] = "needs confirmation for mission autosave in the 2006 game"
                continue
            event = {"grand_theft_auto_v": "quest", "monster_hunter_world": "mission_return"}.get(slug)
            mission = next((q for q in settings.get("quests", []) if q.get("mission")), None)
            if event is None or not mission:
                pending[ident] = "needs the scenario's save milestone"
                continue
            if slug == "monster_hunter_world" and "watch_guard" not in settings.get("bosses", {}):
                pending[ident] = "needs the starter hunt encounter"
                continue
            p["autosave"]["events"] = {event: [mission["id"]]}
        if ident == "periodic-autosave" and slug == "valheim":
            p["autosave"] = {"every": 1800, "on_leave": True}
        elif ident == "periodic-autosave":
            for atom in (a for a in atoms if a["id"] in {"autosave", "save-autosave"}):
                interval = number([atom], atom["id"], ("interval", "every"), r"\s*s")
                if interval is not None:
                    p["autosave"]["every"] = interval
                    break
        if ident == "enemy-flier-swoop":
            flight = {
                "borderlands": (3, {"model": "bird", "windup": 0.42, "dive_speed": 10, "orbit_radius": 1.25}),
                "dark_souls": (3, {"model": "bat", "effect": "poison", "windup": 0.48, "orbit_radius": 1.1}),
                "dead_cells": (1, {"at": [7, 2.5, 0], "lane": True, "windup": 0.25, "dive_speed": 11}),
                "elden_ring": (1, {"windup": 0.5, "reload": 2.1, "orbit_radius": 1.3}),
                "mega_man_2": (1, {"at": [11, 2.8, 0], "lane": True, "windup": 0.36, "reload": 1.6}),
                "metroid_prime": (2, {"at": [1, 3.2, -6], "orbit_radius": 0, "windup": 0.24, "notice_range": 7}),
                "monster_hunter_world": (2, {"at": [3, 2.8, -9], "dive_speed": 11, "windup": 0.22, "reload": 2.2}),
                "nier_automata": (1, {"model": "security_drone", "at": [0, 1.6, -8],
                                      "pattern": "burst", "burst": 2, "burst_gap": 0.14, "reload": 1.7}),
                "no_man_s_sky": (3, {"model": "bird", "at": [1, 3.4, -5], "pattern": "follow",
                                     "terrain_relative": True, "follow_seconds": 7, "follow_height": 3.8,
                                     "orbit_radius": 1.6, "reload": 7, "speed": 4.2}),
                "ori_and_the_blind_forest": (1, {"at": [8, 2.8, 0], "lane": True, "windup": 0.34}),
                "palworld": (1, {"model": "bird", "dive_speed": 8, "reload": 2.4}),
                "path_of_exile": (1, {"windup": 0.42, "dive_speed": 10}),
                "resident_evil": (4, {"model": "bird", "at": [1, 2.8, -8], "orbit_radius": 1.2,
                                     "windup": 0.45, "notice_range": 10}),
            }.get(slug)
            if flight is None:
                pending[ident] = {
                    "god_of_war": "needs grabs, carrying a victim, and release",
                    "the_witcher_3_wild_hunt": "needs projectile flight, breath attacks, and weapon-specific grounding",
                }.get(slug, "needs scenario flight and attack rules")
                continue
            count, details = flight
            scout = p["enemy_fliers"]["air_scout"]
            scout.update(details)
            at = scout["at"]
            for bird in range(1, count):
                p["enemy_fliers"][f"air_scout_{bird + 1}"] = {
                    **scout, "at": [at[0] + (bird - count / 2) * 1.15, at[1] + 0.22 * bird, at[2] - 0.8 * bird],
                    "orbit_phase": round(bird * 6.283 / count, 2), "delay": round(0.4 + 0.22 * bird, 2),
                }
        if ident == "enemy-walker-patrol":
            walker = {
                "cuphead": {"model": "mushroom", "at": [9, 0.1, 0], "route": [[9, 0], [15, 0]],
                            "speed": 1.8, "patrol_sight": True, "patrol_chase": True, "notice_range": 9},
                "mega_man_2": {"model": "robot_guard", "speed": 1.7, "patrol_chase": True,
                              "notice_range": 12, "hop_obstacles": True},
                "r_type": {"model": "robot_guard", "speed": 1.7, "patrol_chase": True,
                           "notice_range": 16, "patrol_sight": True, "hop_obstacles": True},
                "rayman": {"model": "rat", "speed": 2, "at": [7, 0.1, 0],
                           "route": [[7, 0], [13, 0]], "patrol_wait": 0.1},
                "sly_cooper_and_the_thievius_raccoonus": {
                    "model": "robot_guard", "at": [-4, 0.1, -7], "route": [[-4, -7], [4, -7], [4, -12], [-4, -12]],
                    "patrol_stealth": True, "ping_pong": False, "speed": 1.55,
                },
                "soma": {"model": "robot_guard", "at": [-5, 0.1, -8], "route": [[-5, -8], [3, -8], [3, -14], [-5, -14]],
                         "patrol_stealth": True, "ping_pong": False, "speed": 1.25},
                "sonic_the_hedgehog": {"model": "robot_guard", "speed": 2.3, "patrol_wait": 0},
                "sonic_unleashed": {"model": "robot_guard", "speed": 2.4, "health": 1, "dash_vulnerable": True},
                "spelunky": {"model": "snake", "speed": 1.2, "health": 1, "patrol_wait": 0.15},
                "spyro_the_dragon": {"model": "robot_guard", "at": [-3, 0.1, -9], "route": [[-3, -9], [4, -9]],
                                     "patrol_chase": True, "patrol_sight": True, "notice_range": 7, "health": 1},
                "super_mario_bros": {"model": "rat", "speed": 1.35, "health": 1, "patrol_chase": True,
                                     "notice_range": 6, "walk_off_ledge": True},
                "super_meat_boy": {"model": "sand_worm", "called": "BURROW WORM", "patrol_chase": True,
                                   "patrol_sight": True, "notice_range": 20, "health": 2, "speed": 2.1,
                                   "at": [12, 0.1, 0], "route": [[12, 0], [15, 0]]},
                "super_mario_galaxy": {"model": "stone_golem", "at": [4, 0.1, -8],
                                       "route": [[4, -8], [9, -8], [9, -13], [4, -13]],
                                       "speed": 2, "ping_pong": False, "roll_on_route": True},
            }.get(slug)
            if walker is None:
                pending[ident] = "needs scenario patrol and attack rules"
                continue
            p["enemy_patrols"]["route_walker"].update(walker)
            if slug in {"cuphead", "r_type"}:
                p["enemy_patrols"]["route_walker"].update(fire_on_route=True, attacks=[
                    {"ranged": True, "range": [1.5, 12], "damage": 1, "every": 1.6, "windup": 0.2}
                ])
            if slug == "rayman":
                p["contact_damage"] = {"amount": 1, "cooldown": 0.8}
            if slug == "sonic_unleashed":
                p["platformer"] = {"stomp": 1}
            if slug == "super_meat_boy":
                kind = p["enemy_patrols"]["route_walker"]
                p["enemy_patrols"]["burrow_two"] = {**kind, "at": [14, 0.1, 0], "route": [[13, 0], [16, 0]]}
                p["enemy_patrols"]["burrow_three"] = {**kind, "at": [16, 0.1, 0], "route": [[15, 0], [18, 0]]}
                p["combat"]["place"] = []
        if ident == "enemy-turret":
            turret = {
                "borderlands": {"fire_range": 30, "front_mult": 0.25, "burst": 3, "reload": 2},
                "cuphead": {"at": [7, 0.1, 0], "yaw": 90, "reload": 1.6, "bolt_speed": 10},
                "cyberpunk_2077": {"off_flag": "turret_off", "fire_range": 22, "burst": 3},
                "elden_ring": {"fire_range": 24, "arc": 100, "reload": 2.3},
                "mega_man_2": {"at": [6, 0.1, 0], "yaw": 90, "burst": 3, "burst_gap": 0.13},
                "metal_slug": {"at": [7, 0.1, 0], "yaw": 90, "burst": 4, "turn_rate": 130,
                               "burst_gap": 0.13, "reload": 1.8},
                "metroid_prime": {"fire_range": 15, "reload": 1.55, "bolt_speed": 14},
                "ori_and_the_blind_forest": {"at": [8, 0.45, 0], "yaw": 90, "fixed_aim": True,
                                             "timed": True, "reload": 1.45, "bolt_speed": 7, "damage": 1},
                "rayman": {"at": [8, 0.1, 0], "yaw": 90, "fire_range": 11, "gravity": 4,
                           "bolt_speed": 8, "reload": 2.8, "damage": 1},
                "tom_clancy_s_splinter_cell": {"fire_range": 18, "arc": 85, "burst": 3,
                                               "turn_rate": 95, "reload": 1.45},
                "tom_clancy_s_the_division": {"fire_range": 20, "burst": 3, "health": 15, "reload": 1.6},
            }.get(slug)
            if turret is None:
                pending[ident] = {
                    "panzer_dragoon": "needs the aerial player route and cliff gun placements",
                    "red_dead_redemption": "needs a mounted gunner and sweeping burst",
                    "rez": "needs shootable projectiles and rail targeting",
                }.get(slug, "needs the scenario's emplacement behavior and mounts")
                continue
            kind = p["enemy_turrets"]["emplacement"]
            kind.update(turret)
            if slug == "mega_man_2":
                p["enemy_turrets"]["wall_emplacement"] = {**kind, "at": [12, 0.8, 0], "muzzle_height": 0.1, "mount_roll": 90}
                p["enemy_turrets"]["ceiling_emplacement"] = {**kind, "at": [17, 2.5, 0], "muzzle_height": -0.15, "mount_roll": 180}
            if slug == "tom_clancy_s_the_division":
                p["enemy_turrets"]["security_drone"] = {**kind, "model": "security_drone", "called": "SECURITY DRONE",
                                                          "at": [-5, 2.5, -13], "hover_bob": 0.2, "health": 9}
            if slug == "cyberpunk_2077":
                p["hacking"] = [{"id": "security_terminal", "at": [2, -4], "opens": "turret_off",
                                 "len": 4, "time": 12}]
        if ident in RANGED_ENEMY_IDS:
            if slug in RANGED_VARIANT_TITLES:
                pending[ident] = "needs the scenario's enemy behavior or projectile rules"
                continue
            actor = next(iter(p["ranged_enemies"].values()))
            for atom in (a for a in atoms if a["id"] == ident):
                nums = atom.get("numbers", {})
                band = range_value(nums.get("range"), "m")
                notice = range_value(nums.get("notice"), "m")
                cadence = range_value(nums.get("rate", nums.get("every")), "s")
                if band:
                    actor.update(range=band, fire_range=band[1], notice_range=max(actor["notice_range"], band[1] + 5))
                if notice:
                    actor["notice_range"] = notice[1]
                if cadence:
                    actor["reload"] = sum(cadence) / 2
                if "slow" in atom.get("what", "").lower():
                    actor["bolt_speed"] = 9
            if block:
                actor["on"] = ["grass", "dirt", "stone", "sand", "snow"]
        if ident == "no-fall-damage" and slug in {"antichamber", "dead_cells", "pikmin", "valorant"}:
            pending[ident] = "needs the scenario's immunity or landing response"
            continue
        if ident == "air-control":
            description = next((a.get("what", "").lower() for a in atoms if a["id"] == ident), "")
            if slug in {"steep", "ssx"}:
                pending[ident] = "needs airborne vehicle or board controls"
                continue
            if any(word in description for word in ("steering", "steer")) and any(word in description for word in ("small", "a little")):
                p["air_control"]["accel"] = 5
            if "momentum kept" in description:
                p["air_control"]["friction"] = 0
        if ident == "lean-peek" and (slug == "thief_the_dark_project" or "orbit" in settings or "side" in settings):
            pending[ident] = "needs the scenario's camera or lean direction"
            continue
        ladder_items = []
        if ident == "ladder-climb":
            if slug in {"fez", "final_fantasy_vii", "gears_of_war", "mega_man_2", "sly_cooper_and_the_thievius_raccoonus",
                        "tom_clancy_s_the_division", "valheim"}:
                pending[ident] = "needs scenario-specific ladder input, placement or action restrictions"
                continue
            rule = p["ladder_climb"]
            if block:
                rule["sneak_hold"] = True
            elif "side" in settings:
                if not any("H" in row for row in settings["side"].get("tiles", {}).get("rows", [])):
                    pending[ident] = "needs a side-view ladder placement"
                    continue
            elif screen or "world" in rec or (family and family != "auto-run"):
                pending[ident] = "needs a ladder placement in the scenario"
                continue
            else:
                rule["zones"] = [{"base": [0, 0, -5], "height": 3, "reach": 0.65, "walk_off": True}]
                if slug == "half_life":
                    rule["input"] = "look"
                if slug in {"soma", "spec_ops_the_line", "outlast", "metal_gear_solid", "nier_automata"}:
                    rule["lock_horizontal"] = True
                ladder_items = [
                    {"p": [x, 1.5, -5], "s": [0.08, 3, 0.12], "c": "#a68044", "ghost": 1}
                    for x in (-0.29, 0.29)
                ]
                ladder_items.extend(
                    {"p": [0, y * 0.4, -5], "s": [0.54, 0.07, 0.12], "c": "#c8a050", "ghost": 1}
                    for y in range(1, 8)
                )
                ladder_items.append({"p": [0, 2.85, -6.4], "s": [2, 0.3, 1.8], "c": "#526666"})
        if ident == "scoreboard":
            match = settings.get("match")
            if not match:
                pending[ident] = "needs match seats to track"
                continue
            if slug == "starsiege_tribes" and match.get("objective", {}).get("kind") != "capture":
                pending[ident] = "needs capture objectives to count"
                continue
            if slug == "starsiege_tribes":
                p["scoreboard"]["extra"] = "captures"
            elif slug in {"quake_iii_arena", "splatoon", "team_fortress_2"}:
                p["scoreboard"]["extra"] = "score"
            if slug == "unreal_tournament":
                p["keys"] = {"scores": "Tab"}
        if ident == "cutscene-skip":
            desc = next((a.get("what", "").lower() for a in atoms if a["id"] == ident), "")
            if any(variant in desc for variant in ("holding", "or a line", "keeps control")):
                pending[ident] = "needs the scenario's cutscene interaction"
                continue
            if not settings.get("scenes"):
                pending[ident] = "needs scenario cutscenes to skip"
                continue
        if ident == "quest-log" and not settings.get("quests"):
            pending[ident] = "needs scenario quests to list"
            continue
        if ident == "boss-arena-lock":
            desc = next((a.get("what", "").lower() for a in atoms
                         if a["id"] in {"boss-arena-lock", "boss-arena-locked"}), "")
            if any(variant in desc for variant in ("shutter", "no rings", "ghost")):
                pending[ident] = "needs the scenario's arena entry or exit rule"
                continue
            if not any(b.get("arena", {}).get("radius", 0) > 0 for b in settings.get("bosses", {}).values()):
                pending[ident] = "needs the scenario's bounded boss encounter"
                continue
        if ident == "fighting-rounds" and slug == "mortal_kombat" and "versus" in p:
            p["versus"].setdefault("rounds", {})["time"] = 99
        if ident == "missions" and slug == "grand_theft_auto_v" and p.get("quests"):
            mission = p["quests"][0]
            mission["name"] = "COURIER RUN"
            mission["mission"]["briefing"] = "PICK UP THE DELIVERY, THEN DROP IT AT THE NEXT STOP."
            mission["stages"] = [
                {"text": "PICKUP", "objectives": [{"text": "REACH THE PICKUP", "enter": [-6, 0, -14], "r": 6}]},
                {"text": "DELIVERY", "objectives": [{"text": "REACH THE DROP-OFF", "enter": [-22.5, 0, -24.25], "r": 6}]},
            ]
        if ident == "missions" and slug == "monster_hunter_world" and p.get("quests"):
            mission = p["quests"][0]
            mission["name"] = "RIDGE HUNT"
            mission["mission"]["briefing"] = "FOLLOW THE TRAIL AND HUNT THE WATCH GUARD."
            mission["stages"] = [{"text": "HUNT", "objectives": [
                {"text": "DEFEAT THE WATCH GUARD", "boss": "WATCH GUARD", "at": [0, 0, -16]},
            ]}]
        if ident == "missions" and slug == "tom_clancy_s_the_division" and p.get("quests"):
            q = p["quests"][0]
            q.update(name="OUTPOST SECURITY", reward={"xp": 100, "money": 20})
            q["mission"]["briefing"] = "CLEAR THE THREAT TO SECURE THE OUTPOST."
            q["stages"] = [{"text": "SECURE THE OUTPOST", "objectives": [
                {"text": "DEFEAT A RAIDER", "defeat": "zombie"}]}]
            p["pack"] = {}
            p["ui"] = {"vars": {"xp": 0}}
        if ident == "racing-laps" and "race" in p:
            if slug == "ridge_racer":
                p["race"]["finish_prizes"] = [{"score": score, "money": reward} for score, reward in
                                                ((100, 20), (70, 15), (45, 10), (25, 5))]
                p["pack"] = {}
            if slug == "trackmania_nations_forever":
                p["race"].update(laps=1, rivals=0, course_id="time_trial_oval")
                p["race"]["medals"] = [{"label": label, "time": seconds} for label, seconds in
                                        (("AUTHOR", 22), ("GOLD", 27), ("SILVER", 32), ("BRONZE", 40))]
        if ident == "results-screen":
            report = p["results_screen"]
            elapsed = {"key": "time", "format": "time"}
            if slug == "dance_dance_revolution" and "rhythm" in settings:
                report.update(source="rhythm", fields=["score", {"key": "maxcombo", "label": "MAX COMBO"},
                                                        "perfect", "great", "good", "misses", "grade"])
            elif slug == "osu" and "rhythm" in settings:
                report.update(source="rhythm", fields=["score", "grade", {"key": "accuracy", "format": "percent"},
                                                        {"key": "maxcombo", "label": "MAX COMBO"},
                                                        "perfect", "great", "good", "misses"])
            elif slug == "starsiege_tribes" and "match" in settings:
                report.update(source="match", fields=["rounds", "kills", "deaths", "captures", "score"])
            elif slug == "overwatch" and "match" in settings:
                report.update(source="match", fields=["rounds", "team_kills", "team_deaths", "eliminations_medal"])
            elif slug == "starcraft" and "rts" in settings:
                report.update(source="rts", fields=["winner", elapsed, "surviving_units", "structures", "enemy_sides_defeated"])
            elif slug == "soulcalibur" and "versus" in settings:
                report.update(source="versus", fields=["rounds_won", "rounds_lost"])
            elif slug == "pro_evolution_soccer_6" and "sport" in settings:
                report.update(source="sport", fields=["score", "home_scorers", "away_scorers",
                                                       "home_shots", "away_shots", "passes"])
            elif slug in {"nba_jam", "nba_street"} and "sport" in settings:
                report.update(source="sport", fields=["score", "home_shots", "away_shots", "passes"])
            elif slug == "tom_clancy_s_the_division" and any(
                q.get("mission") and q.get("reward", {}).get("xp") for q in settings.get("quests", [])
            ):
                report.update(source="mission", fields=[elapsed, "kills", {"key": "reward", "label": "CASH REWARD"}, "xp"])
            elif slug == "trackmania_nations_forever" and settings.get("race", {}).get("medals"):
                report.update(source="race", fields=[elapsed, "medal", {"key": "best", "label": "PERSONAL BEST", "format": "time"}])
            elif slug == "ridge_racer" and settings.get("race", {}).get("finish_prizes"):
                report.update(source="race", fields=["place", elapsed, "score", "reward"])
            elif slug in {"midnight_club_street_racing", "need_for_speed_most_wanted"} and (
                "race" in rec or "race" in settings
            ):
                report.update(source="race", fields=["place", elapsed])
            elif (goal is not None or "goal" in settings) and slug in {"sonic_unleashed", "star_fox_64", "steep"} and "score_counter" in settings:
                report["fields"] = ["score", elapsed, "kills"]
            elif slug == "dynasty_warriors_2" and (goal is not None or "goal" in settings) and "combat" in settings:
                report["fields"] = [{"key": "kills", "label": "KOS"}, elapsed, "items"]
            else:
                pending[ident] = "needs the scenario's ending and result statistics"
                continue
        if ident == "jumping":
            if screen or slug not in JUMP_HEIGHTS or (slug in {"cuphead", "dead_cells"} and "platformer" not in settings) or (
                slug == "virtua_fighter" and "versus" not in settings
            ):
                pending[ident] = "needs the scenario's ground jump or airborne response"
                continue
            height = JUMP_HEIGHTS[slug]
            if height is not None:
                p["ground_jump"]["height"] = height
            if slug == "fall_guys":
                p["mover"] = {"gravity": 13}
        if ident == "ground-running":
            if screen or slug not in DEFAULT_RUN_TITLES | {"cuphead", "dead_cells", "peter_jackson_s_king_kong"}:
                pending[ident] = "needs the scenario's run input or acceleration behavior"
                continue
            if slug in {"cuphead", "dead_cells"}:
                p["ground_run"].update(instant=True, speed=6 if slug == "cuphead" else 6.2)
            if slug == "peter_jackson_s_king_kong":
                p["ground_run"].update(hold=True, speed=6)
        if ident == "stealth" and slug == "cyberpunk_2077" and "stealth" in p:
            p["combat"] = {"place": [
                {"kind": "zombie", "at": [0, 0.1, -1.3], "yaw": 180, "patrol": [[0, -1.3], [0, -10]]}
            ]}
        if ident == "quests" and slug == "cyberpunk_2077" and p.get("quests"):
            p["quests"] = [{"id": "outpost_contract", "name": "OUTPOST CONTRACT", "reward": {"xp": 25},
                            "stages": [{"text": "COMPLETE THE CONTRACT", "objectives": [
                                {"text": "DEFEAT A RAIDER", "defeat": "zombie"}]}]}]
        if ident == "achievements-list":
            profiles = {
                "fall_guys": [
                    ("first_checkpoint", "FIRST CHECKPOINT", "/ev/checkpoint/trail post", "reach the checkpoint marker"),
                    ("course_clear", "COURSE CLEAR", "/ev/win", "finish the course"),
                ],
                "cyberpunk_2077": [
                    ("silent_approach", "SILENT APPROACH", "/ev/takedown", "approach a guard from behind for a takedown"),
                    ("contract_complete", "CONTRACT COMPLETE", "/ev/quest/outpost_contract", "finish the outpost contract"),
                    ("route_complete", "ROUTE COMPLETE", "/ev/win", "reach the route's end"),
                ],
                "dark_souls": [
                    ("watch_guard_down", "GUARD DEFEATED", "/ev/boss_down", "defeat the watch guard"),
                    ("smith_blade", "SMITH'S BLADE", "/ev/bought/blade", "visit the smith and purchase a blade"),
                    ("trail_complete", "TRAIL COMPLETE", "/ev/win", "complete the trail"),
                ],
                "elden_ring": [
                    ("watch_guard_down", "GUARD DEFEATED", "/ev/boss_down", "defeat the watch guard"),
                    ("trail_memento", "TRAIL MEMENTO", "/ev/use/scroll", "collect the trail memento"),
                    ("trail_complete", "TRAIL COMPLETE", "/ev/win", "complete the trail"),
                ],
                "dead_space": [
                    ("raider_down", "RAIDER DOWN", "/killed/zombie", "defeat a raider"),
                    ("engineering_upgrade", "ENGINEERING UPGRADE", "/ev/bought/gloves", "buy an upgrade"),
                    ("maintenance_logs", "MAINTENANCE LOGS", "/ev/use/maintenance_log", "collect the two maintenance logs", 2),
                    ("escape_complete", "ESCAPE COMPLETE", "/ev/win", "reach extraction"),
                ],
            }
            if slug not in profiles or (not goal and "goal" not in settings):
                pending[ident] = "needs reachable goals for the scenario's achievement list"
                continue
            if slug in {"dark_souls", "elden_ring"} and not settings.get("bosses"):
                pending[ident] = "needs the scenario's boss objectives"
                continue
            p["achievement_list"] = {
                "include_base": bool(settings.get("achievements")),
                "goals": [{"id": key, "name": name, "at": event, "plan": plan, "n": target[0] if target else 1}
                          for key, name, event, plan, *target in profiles[slug]],
            }
        if ident == "time-limit" and slug in TIMER_LIMITS and "ui" in p:
            widget = next((w for w in p["ui"].get("hud", []) if w.get("kind") == "timer" and "down" in w), None)
            if widget is not None:
                widget["id"] = "run"
                if slug in TIMER_SECS:
                    widget["down"] = TIMER_SECS[slug]
                if slug == "20_minutes_till_dawn":
                    widget["then"] = "win"
        if ident == "timer-hud":
            timer = p["timer_hud"]
            if slug in TIMER_UNATTACHED:
                pending[ident] = TIMER_UNATTACHED[slug]
                continue
            if "versus" in settings:
                timer.update(source="round", format="seconds", anchor="top_center", size=16, y=2)
            elif slug in TIMER_RACE and "race" not in settings:
                pending[ident] = "needs the scenario's race clock"
                continue
            elif "race" in settings:
                timer.update(source="race", label="TIME")
            elif "match" in settings:
                timer.update(source="match")
            elif slug in TIMER_LIMITS:
                limit = next((w for w in settings.get("ui", {}).get("hud", []) if w.get("id") == "run"), None)
                if limit is None:
                    pending[ident] = "needs a scenario time limit"
                    continue
                timer.update(source="limit", timer_id="run")
                if slug == "n":
                    timer.update(format="bar", anchor="top_center", width=90)
                if slug == "time_crisis":
                    timer.update(size=16, anchor="top_center")
                if slug == "bomberman":
                    timer.update(anchor="top_center")
            elif slug in TIMER_PLAY:
                timer.update(source="play", label="TIME")
            else:
                pending[ident] = "needs the scenario's clock source"
                continue
        if ident == "currency":
            if slug in CURRENCY_DROPS and "combat" in settings:
                name, fewest, most = CURRENCY_DROPS[slug]
                p["currency"]["name"] = name
                p["combat"] = {"drops": {"any": [["money", fewest, most]]}}
                if slug == "paper_mario":
                    p["currency"]["cap"] = 999
                if slug == "resident_evil_4":
                    p["pack"] = {
                        "items": {"light_box": {"called": "LIGHT ROUNDS", "ammo": {"light": 12}, "price": 100},
                                  "treasure": {"called": "TREASURE", "sell": 100}},
                        "shops": {"merchant": {"name": "MERCHANT", "at": [5, -8], "reach": 2.5,
                                               "sells": ["light_box"], "buys": ["treasure"]}},
                    }
            elif slug == "monster_hunter_world" and "bosses" in settings and settings.get("economy", {}).get("upgrades"):
                p["currency"] = {"name": CURRENCY_NAMES[slug], "rewards": {"boss_down": 40}}
            elif slug == "rimworld" and "trader" in settings.get("pack", {}).get("shops", {}):
                p["currency"]["name"] = CURRENCY_NAMES[slug]
                p["pack"] = {"items": {"rope": {"price": 5}, "pelt": {"sell": 5}},
                             "shops": {"trader": {"sells": ["rope"], "buys": ["pelt"]}}}
            elif slug == "stardew_valley" and "wheat" in settings.get("economy", {}).get("resources", {}):
                p["currency"]["name"] = CURRENCY_NAMES[slug]
                p["economy"] = {"market": {"wheat": {"called": "WHEAT", "price": 2, "fair": 2,
                                                    "demand": 0.5, "into": "money"}}}
            elif slug in {"rome_total_war", "rollercoaster_tycoon"} and settings.get("economy", {}).get("income"):
                p["currency"]["name"] = CURRENCY_NAMES[slug]
            else:
                pending[ident] = "needs the scenario's currency sources and spending rules"
                continue
        if ident == "hud-currency-counter":
            hud = p["currency_hud"]
            if slug == "bloons_td_6" and "towers" in settings:
                hud.update(source="tower", label="CASH", anchor="top_left")
            elif slug in CURRENCY_COUNTERS:
                name, anchor = CURRENCY_COUNTERS[slug]
                hud.update(label=name, anchor=anchor)
                if "pack" not in settings and "currency" not in settings:
                    if "money" in settings.get("economy", {}).get("resources", {}):
                        hud["source"] = "economy"
                    else:
                        pending[ident] = "needs the scenario's currency balance"
                        continue
            else:
                pending[ident] = "needs the scenario's displayed currencies"
                continue
        if ident == "projectiles" and slug == "hades" and "guns" in p:
            carry = p["guns"].get("carry", [])
            if "sidearm" in carry:
                carry[carry.index("sidearm")] = "repeater"
                p["guns"].setdefault("ammo", {})["heavy"] = 60
        if ident == "projectiles" and slug == "valheim" and "guns" in p:
            p["guns"].update(carry=["crossbow", "lobber"], ammo={"bolts": 20, "frags": 3})
        if ident == "ammo-unlimited":
            if "guns" not in settings or slug not in {"cannon_fodder", "enter_the_gungeon", "hades", "left_4_dead", "tom_clancy_s_the_division"}:
                pending[ident] = "needs the correct unlimited weapon in the scenario"
                continue
            if slug == "cannon_fodder":
                carry = settings["guns"].get("carry", ["sidearm", "repeater", "frag"])
                p["ammo_unlimited"]["kinds"] = carry[:1]
            elif slug == "hades":
                if "repeater" not in settings["guns"].get("carry", []):
                    pending[ident] = "needs the automatic starter weapon"
                    continue
                p["ammo_unlimited"]["kinds"] = ["repeater"]
        if ident == "reload-timing":
            if slug == "tom_clancy_s_the_division":
                pending[ident] = "needs evidence for the reported perfect-timed reload"
                continue
            if not settings.get("guns") or "ammo_clip_reload" not in settings:
                pending[ident] = "needs scenario weapons with magazine reloads"
                continue
            timing = {
                "alien_swarm": {"good": [0.45, 0.57], "quick_seconds": 0.12, "jam_seconds": 0.45},
                "gears_of_war": {"good": [0.30, 0.75], "perfect": [0.48, 0.57],
                                 "quick_seconds": 0.22, "jam_seconds": 0.55, "bonus_damage": 1.3},
            }.get(slug)
            if timing is None:
                pending[ident] = "needs the scenario's timing windows and outcomes"
                continue
            p["reload_timing"] = timing
        if ident == "ammo-clip-reload":
            if "guns" not in settings:
                pending[ident] = "needs scenario weapons"
                continue
            if slug == "dayz":
                pending[ident] = "needs removable magazines and loading loose rounds"
                continue
            # Use the starter's sidearm and repeater as the reference pistol and automatic weapon roles.
            kind_tuning = {
                "deus_ex": {"sidearm": {"seconds": 2}},
                "gears_of_war": {"repeater": {"capacity": 60}},
                "half_life": {"sidearm": {"capacity": 17}, "repeater": {"capacity": 50}},
                "halo_combat_evolved": {"sidearm": {"capacity": 12}, "repeater": {"capacity": 60}},
                "red_dead_redemption": {"sidearm": {"capacity": 6}},
                "hades": {"repeater": {"capacity": 12, "seconds": 0.7}},
                "20_minutes_till_dawn": {"sidearm": {"capacity": 12, "seconds": 1.2},
                                          "repeater": {"capacity": 24, "seconds": 1.8}},
                "alien_swarm": {"sidearm": {"seconds": 1.4}, "repeater": {"seconds": 1.4}},
                "valheim": {"crossbow": {"capacity": 1, "seconds": 2.1}},
                "peter_jackson_s_king_kong": {"sidearm": {"seconds": 0.9}, "repeater": {"seconds": 0.9}},
                "tom_clancy_s_the_division": {"sidearm": {"seconds": 1.6}, "repeater": {"seconds": 2.4}},
            }.get(slug)
            reload = p["ammo_clip_reload"]
            if kind_tuning:
                reload["kinds"] = kind_tuning
            if slug == "grand_theft_auto_iii":
                reload["manual"] = False
            if slug in {"20_minutes_till_dawn", "alien_swarm"}:
                reload["auto_after_last_shot"] = True
            if slug == "valheim" and "crossbow" not in settings["guns"].get("carry", []):
                pending[ident] = "needs the scenario's crossbow"
                continue
            if slug == "peter_jackson_s_king_kong":
                reload["on_empty"] = False
            if slug == "hades":
                if "repeater" not in settings["guns"].get("carry", []):
                    pending[ident] = "needs the automatic starter weapon"
                    continue
        if ident == "boss-health-bar":
            boss_bar = next((a.get("what", "").lower() for a in atoms
                             if a["id"] in {"boss-health-bar", "hud-boss-health-bar"}), "")
            if "no boss bar" in boss_bar:
                p = {"boss_health_bar": False}
            elif any(phrase in boss_bar for phrase in ("when hit", "some fights", "notch")):
                pending[ident] = "needs a boss-specific display trigger"
                continue
            elif not settings.get("bosses"):
                pending[ident] = "needs the scenario's boss encounter"
                continue
            else:
                if "bottom" in boss_bar:
                    p["boss_health_bar"]["anchor"] = "bottom"
                if any(phrase in boss_bar for phrase in ("while fought", "while fighting", "boss fight", "during his fight")):
                    p["boss_health_bar"]["visibility"] = "encounter"
        if "bots" in p and (genre != "Walking sim" or family in SHOOTER_MATCHES):
            pending[ident] = "needs a scenario-specific adapter"
            continue
        if ident in SHOOTER_MATCHES and ident == family and "shooting" in candidates:
            for team, colour, name in zip(p["match"]["teams"], ("#98663f", "#587a9a"), ("AMBER", "RAIN")):
                team.update(kind="skeleton_warrior", colour=colour, name=name)
        if not p and ident in ENGINE_NATIVE:
            native.add(ident)
            continue
        if not p and not lift_items:
            pending[ident] = "no applicable configuration"
            continue
        if ident != family:
            allowed = SCREEN_ROOTS if screen else SPATIAL_ROOTS | {"goal"}
            if slug == "into_the_breach":
                allowed |= {"enemy_death_effects", "tactics", "tactics_move_then_act", "tactics_path_blockers", "tactics_round_limit",
                            "tactics_enemy_intents", "tactics_relative_intents", "tactics_enemy_phase", "tactics_enemy_friendly_fire",
                            "tactics_reinforcements", "tactics_attack_order_view", "tactics_push", "tactics_push_collision",
                            "tactics_deep_water", "tactics_chasms", "tactics_mountains", "tactics_ice", "tactics_forest",
                            "tactics_sand", "tactics_acid_pools", "tactics_fire_status", "tactics_acid_status",
                            "tactics_smoke_status", "tactics_repair", "tactics_hit_shields", "tactics_freeze_status",
                            "tactics_web_status", "tactics_health_pips", "tactics_weapon_damage", "tactics_power_grid",
                            "tactics_buildings", "tactics_building_defense", "tactics_civilians", "tactics_mission_objectives",
                            "tactics_reputation", "tactics_reputation_expires", "tactics_island_shop",
                            "tactics_reactor", "tactics_weapon_upgrades", "tactics_repair_between", "tactics_armour",
                            "tactics_weapon_slots", "tactics_certain_attacks", "tactics_pilots", "tactics_pilot_xp",
                            "tactics_unit_disabled", "tactics_pilot_carry", "tactics_player_phase", "tactics_end_phase_confirm",
                            "tactics_undo_move", "tactics_reset_player_phase"}
            if ident == "pinball-flippers-bumpers" and slug in PINBALL_SOUND_TITLES:
                allowed |= {"pinball"}
            if ident == "slingshot-pull-release" and slug == "angry_birds":
                allowed |= {"slingshot"}
            if ident == "enemy-turret" and slug == "cyberpunk_2077" and not screen:
                allowed |= {"hacking"}
            if set(p) - allowed or ("ui" in p and p["ui"].get("screen") and not screen):
                pending[ident] = "needs a scenario-specific adapter"
                continue
            if genre == "Block sandbox" and set(p) & {"top_down", "side", "platformer", "traverse", "melee"}:
                pending[ident] = "requires a different mover"
                continue
        if m.get("status") != "done":
            pending[ident] = "runtime implementation pending"
            continue
        group = m.get("group")
        if group and group in used:
            pending[ident] = "shares a mechanic group"
            continue
        additions = lift_items or ladder_items or (p.pop("items", []) if goal is not None and ident in PLACEMENT else [])
        if ident == "door-open":
            additions = [
                {"p": [1.9, 1.25, -8], "s": [1.8, 2.5, 0.42], "c": "#677782"},
                {"p": [6.1, 1.25, -8], "s": [1.8, 2.5, 0.42], "c": "#677782"},
                {"p": [1, 1.25, -10], "s": [0.42, 2.5, 4.3], "c": "#677782"},
                {"p": [7, 1.25, -10], "s": [0.42, 2.5, 4.3], "c": "#677782"},
                {"p": [4, 1.25, -12], "s": [6.4, 2.5, 0.42], "c": "#677782"},
            ]
            if slug in {"dayz", "left_4_dead"}:
                additions.append({"kind": "creature", "creature": "zombie", "p": [4, 0.1, -10.5]})
            if slug == "dead_space":
                additions.append({"kind": "switch", "p": [-6, 0, -9], "id": "maintenance_access",
                                  "sets": "maintenance_access", "reach": 0.9})
        if ident == "enemy-flier-swoop" and slug == "metroid_prime":
            additions = [{"p": [1, 4.55, -6.5], "s": [4, 0.25, 3], "c": "#4d535d"}]
        if ident == "enemy-walker-patrol" and slug == "super_meat_boy":
            additions = [{"id": "lure_saw", "kind": "hazard", "name": "SAW", "p": [8, 0, 0],
                          "size": [0.9, 1.2, 1.2], "damage": 20, "enemy_damage": 5,
                          "affects_enemies": list(p["enemy_patrols"]), "ghost": 1,
                          "glb": "res://assets/level/hz_saw/hz_saw.glb"}]
        if ident == "enemy-walker-patrol" and slug in {"mega_man_2", "r_type"}:
            additions = [{"p": [9, 0.2, 0], "s": [0.8, 0.4, 1.2], "c": "#78848e"}]
        if ident == "enemy-turret" and slug == "cyberpunk_2077":
            additions = [{"p": [2, 0, -4], "scale": 0.88, "ghost": 1,
                          "glb": "res://assets/props/computer_console/computer_console.glb"}]
        if ident == "enemy-turret" and slug == "mega_man_2":
            additions = [{"p": [12.8, 0.5, 0], "s": [0.6, 1, 1.4], "c": "#697687"},
                         {"p": [17, 3.35, 0], "s": [2, 0.35, 1.4], "c": "#697687"}]
        if ident == "contact-damage" and slug in {"20_minutes_till_dawn", "kirby_s_adventure"}:
            if slug == "20_minutes_till_dawn":
                name, model, at = "Sleeping idol", "stone_golem", [5, 0, -12]
            else:
                name, model, at = "Spike orb", "hover_mine", [6, 0.15, 0]
            additions = [{"kind": "hazard", "name": name, "p": at, "s": [1, 1, 1], "damage": 1,
                          "every": p["contact_damage"]["cooldown"], "ghost": 1,
                          "glb": f"res://assets/enemies/{model}/{model}.glb"}]
        if ident == "achievements-list" and slug in {"dead_space", "elden_ring"}:
            entries = [("maintenance_log_1", "maintenance_log", [2, 0.2, -5]),
                       ("maintenance_log_2", "maintenance_log", [-2, 0.2, -11])] if slug == "dead_space" else [
                           ("trail_memento", "scroll", [3, 0.2, -8])]
            additions = [{"id": item, "name": event, "p": at, "take": True, "ghost": 1,
                          "glb": "res://assets/pickups/scroll/scroll.glb"} for item, event, at in entries]
        if ident == "currency" and slug == "resident_evil_4":
            additions = [
                {"kind": "breakable", "id": "supply_crate", "glb": "res://assets/level/c_crate/c_crate.glb",
                 "p": [1, 0, -6], "drops": [["money", 100, 100], ["treasure", 1, 1]]},
            ]
        if is_conflict(settings, p):
            pending[ident] = "conflicting preset settings need tuning"
            continue
        settings = merge(settings, p)
        choice = {"id": ident, "defaults": False, "patch": p}
        if additions:
            choice["append_items"] = additions
        choices.append(choice)
        if group:
            used.add(group)

    if ("race" in settings or "race" in rec) and rec.get("items") and rec["items"][0] is terrain:
        # The default oval starts at x=0 and extends to x=-90, with grid and recovery room beyond it.
        terrain.update(p=[-45, -0.25, 0], s=[200, 0.5, 200])

    if not screen and genre == "Walking sim" and not family and (
        not settings.get("bots", {}).get("teams") and
        ("guns" in settings or "melee" in settings or any(c["id"] == "enemy-ai" for c in choices))
    ):
        rec.setdefault("combat", {})["place"] = [{"kind": "zombie", "at": [-3, 0.1, -10]},
                                                 {"kind": "skeleton_warrior", "at": [3, 0.1, -15]}]
    if any(c["id"] == "contact-damage" for c in choices) and "place" not in rec.get("combat", {}):
        rec.setdefault("combat", {})["place"] = [{"kind": "zombie", "at": [-2, 0.1, -8]}]
    independent_rules = {**SPORT_RULE_ROOTS, "move-then-act": "tactics_move_then_act",
                         "turn-limit-battle": "tactics_round_limit", "move-path-blockers": "tactics_path_blockers",
                         "enemy-telegraph-tiles": "tactics_enemy_intents", "enemy-attack-relative-aim": "tactics_relative_intents",
                         "enemy-phase-in-order": "tactics_enemy_phase", "enemy-friendly-fire": "tactics_enemy_friendly_fire",
                         "emerge-tiles-telegraph": "tactics_reinforcements", "attack-order-view": "tactics_attack_order_view",
                         "push-one-tile": "tactics_push", "push-collision-damage": "tactics_push_collision",
                         "push-into-water-drown": "tactics_deep_water", "push-into-chasm-kill": "tactics_chasms",
                         "terrain-mountain-block": "tactics_mountains", "terrain-ice-tile": "tactics_ice",
                         "terrain-forest-burns": "tactics_forest", "terrain-sand-smoke": "tactics_sand",
                         "terrain-acid-pool": "tactics_acid_pools", "status-fire-burn": "tactics_fire_status",
                         "status-smoke-cancel": "tactics_smoke_status", "status-acid-double": "tactics_acid_status",
                         "idle-repair": "tactics_repair", "status-shield": "tactics_hit_shields",
                         "status-frozen": "tactics_freeze_status", "status-web-hold": "tactics_web_status",
                         "unit-health-small": "tactics_health_pips", "weapon-damage-small": "tactics_weapon_damage",
                         "power-grid-shared": "tactics_power_grid", "building-civilian-tile": "tactics_buildings",
                         "building-defend-chance": "tactics_building_defense", "civilians-saved-count": "tactics_civilians",
                         "mission-objectives-bonus": "tactics_mission_objectives", "reputation-reward": "tactics_reputation",
                         "reputation-no-carry": "tactics_reputation_expires", "shop-after-island": "tactics_island_shop",
                         "reactor-core-power": "tactics_reactor", "weapon-upgrade-power": "tactics_weapon_upgrades",
                         "hud-speedometer": "speedometer",
                         "full-repair-between": "tactics_repair_between", "status-armour": "tactics_armour",
                         "grid-weapon-slots": "tactics_weapon_slots", "no-random-combat": "tactics_certain_attacks",
                         "pilot-passive-skill": "tactics_pilots", "pilot-xp-levels": "tactics_pilot_xp",
                         "unit-disabled-not-dead": "tactics_unit_disabled", "pilot-carry-time-travel": "tactics_pilot_carry",
                         "player-phase-any-order": "tactics_player_phase", "end-turn-confirm": "tactics_end_phase_confirm",
                         "undo-move": "tactics_undo_move", "reset-turn-once": "tactics_reset_player_phase",
                         "enemy-death-effect": "enemy_death_effects", "camera-view-toggle": "camera_views", "enemy-split-on-death": "enemy_splits", "sfx-feedback": "sound_feedback", "door-open": "door_interactions", "no-fail-state": "failure_policy", "air-control": "air_control", "jump-buffer": "jump_buffer",
                         "wall-slide": "wall_slide", "quest-log": "quest_log", "cutscene-skip": "cutscene_skip",
                         "periodic-autosave": "autosave", "rotating-autosave": "autosave",
                         "manual-save-only": "autosave", "milestone-autosave": "autosave", "boss-arena-lock": "boss_arena_lock",
                         "scoreboard": "scoreboard", "ladder-climb": "ladder_climb",
                         "prone": "prone", "lean-peek": "lean_peek", "ammo-clip-reload": "ammo_clip_reload", "ammo-unlimited": "ammo_unlimited", "reload-timing": "reload_timing",
                         "timer-hud": "timer_hud", "currency": "currency", "results-screen": "results_screen", "contact-damage": "contact_damage",
                         "jumping": "ground_jump", "ground-running": "ground_run", "achievements-list": "achievement_list"}
    if any(choice["id"] == "timer-hud" and choice["patch"]["timer_hud"]["source"] == "limit" for choice in choices):
        limit = next(choice for choice in choices if choice["id"] == "time-limit")
        next(w for w in limit["patch"]["ui"]["hud"] if w.get("id") == "run")["show"] = False
    for choice in choices:
        if choice["id"] in independent_rules:
            rec[independent_rules[choice["id"]]] = False
        if choice["id"] == "hud-currency-counter":
            hud = choice["patch"]["currency_hud"]
            rec["currency_hud"] = {"enabled": False, "source": hud["source"]}
            hud["enabled"] = True
    if slug in FIXED_PRICE_SHOP_TITLES and any(choice["id"] == "shops" for choice in choices):
        pack = settings.get("pack", {})
        if "money" not in pack and "market" in pack.get("shops", {}):
            cheapest = min(pack["items"][item]["price"] for item in pack["shops"]["market"]["sells"])
            rec.setdefault("pack", {})["money"] = cheapest
    if any(choice["id"] == "boss-health-bar" and choice["patch"]["boss_health_bar"] for choice in choices):
        rec["boss_health_bar"] = False
    if block and any(choice["id"] == "fall-damage" for choice in choices):
        rec["fall_damage"] = False  # this selectable scenario starts clean when the overlay is removed
    if any("goal" in choice["patch"] for choice in choices):
        rec.pop("goal", None)
    if rec.get("items"):
        for choice in choices:
            patch = choice["patch"]
            if isinstance(patch.get("items"), list):
                patch["items"] = deepcopy(rec["items"]) + patch["items"]
    rec["mechanic_overlays"] = choices
    return rec, pending, sorted(native)


def generate():
    registry = read(LIB / "titles.json")
    titles = registry["titles"]
    catalogue = {x["id"]: x for x in read(LIB / "mechanics.json")["mechanics"]}
    prompts = read(LIB / "prompts.json")
    saved = {**read(LIB / "catalog/mechanic_fixture_games.json"), **prompts["game"]}
    retired = prompts.get("retired_game_prompts", [])
    bases = {"Walking sim": saved["endless walking simulator through meadows, forests and ruins"],
             "Block sandbox": saved["endless block world to mine, craft and build in"]}
    scenarios, aliases, pending, native = {}, {}, {}, {}
    legacy_slots = titles.keys() | RETIRED_TITLE_SLOTS
    slots = sorted(legacy_slots.difference(APPENDED_TITLE_SLOTS)) + list(APPENDED_TITLE_SLOTS)
    targets = {}
    for index, slug in enumerate(slots):
        if slug not in titles:
            continue
        title = titles[slug]
        keys = list(dict.fromkeys(normalize(k) for k in [*title.get("keys", []), slug.replace("_", " ")] if k))
        if any(key == prefix or key.startswith(prefix + " ") for key in keys for prefix in retired):
            continue
        authored = next((k for k in keys if k in saved), None)
        targets[slug] = {"saved": authored} if authored else {"scenario": slug}
        for key in keys:
            aliases.setdefault(key, targets[slug])
        if authored:
            continue
        prototype, unresolved, native[slug] = scenario(slug, title, catalogue, bases, index)
        prototype["prompt"] = keys[0]
        scenarios[slug], pending[slug] = prototype, unresolved
    for key, slug in registry.get("aliases", {}).items():
        if slug in targets:
            aliases.setdefault(key, targets[slug])
    return {"aliases": aliases, "scenarios": scenarios, "pending": pending, "native": native}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    data = generate()
    sections = []
    for section, rows in data.items():
        lines = ['    ' + json.dumps(k, ensure_ascii=False) + ': ' +
                 json.dumps(v, ensure_ascii=False, separators=(",", ":")) for k, v in rows.items()]
        sections.append('  "' + section + '": {\n' + ',\n'.join(lines) + '\n  }')
    text = '{\n' + ',\n'.join(sections) + '\n}\n'
    if args.check:
        if not OUTPUT.exists() or OUTPUT.read_text(encoding="utf-8") != text:
            parser.exit(1, "Title scenarios need regeneration\n")
    else:
        OUTPUT.write_bytes(text.encode("utf-8"))
    counts = Counter(reason for rows in data["pending"].values() for reason in rows.values())
    print(len(data["scenarios"]), "starter scenarios,", sum(len(r["mechanic_overlays"]) for r in data["scenarios"].values()), "selections")
    for key, count in counts.most_common():
        print(f"{count} {key}")


if __name__ == "__main__":
    main()
