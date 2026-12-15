"""Writes the "counter-strike" game record into library/prompts.json -> game (spliced in as text; valorant's record is
not touched). Every number comes from library/build_plans/games/counter_strike_brief.md. Rerun after the eight traced
maps land in library/layouts/levels/counter_strike/<slug>.json: a missing one is played on a valorant stand-in level
(marked "stand_in") until then. Usage: python tools/counter_strike_record.py [--check]
"""
import copy, json, math, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PROMPTS = os.path.join(ROOT, "library", "prompts.json")
PROMPT = "counter-strike"
SURVEY = "res://assets/pickups/survey_equipment/%s/%s"
SHEETS = "res://assets/games/counter_strike/match/tex/weapons/sheet_%s.png"
VSHEET = "res://assets/games/valorant/match/tex/weapons/%s.png"

GUNS = [
    ("cs_glock19", "Glock-19", 200, "A", 300, 30, 0.47, 20, 60, 400, "semi", 2.3, 6.10, 100, 0.53, 4.0, (2.4, 5, 0.5), "ry_chalk_pip", "pistol", "sidearm", "pistols", 0.5),
    ("cs_usp5", "USP-5", 200, "D", 300, 35, 0.505, 12, 24, 353, "semi", 2.2, 6.10, 100, 0.69, 4.0, (2.0, 5, 0.4), "ry_loop_jack", "pistol", "sidearm", "pistols", 0.5),
    ("cs_deagel", "Desert Eagel", 700, "", 300, 53, 0.932, 7, 21, 267, "semi", 2.2, 5.84, 200, 0.53, 3.9, (5.5, 2, 0.6), "ry_pocket_orrery", "pistol", "sidearm", "pistols", 0.5),
    ("cs_p25o", "P25O", 300, "", 300, 38, 0.64, 13, 39, 400, "semi", 2.2, 6.10, 100, 0.66, 4.0, (2.4, 5, 0.5), "ry_silk_gate", "pistol", "sidearm", "pistols", 0.5),
    ("cs_ak41", "AK-41", 2700, "A", 300, 36, 0.775, 30, 90, 600, "auto", 2.4, 5.46, 200, 0.92, 4.0, (9.0, 12, 2.2), "ry_latch_arc", "rifle", "rifle", "rifles", 0.9),
    ("cs_m4a5", "M4A5", 2900, "D", 300, 33, 0.70, 30, 120, 667, "auto", 3.1, 5.71, 200, 0.89, 4.0, (7.0, 11, 1.5), "ry_lantern_relay", "rifle", "rifle", "rifles", 0.9),
    ("cs_gali1", "Gali1 AR", 1800, "A", 300, 30, 0.775, 35, 140, 667, "auto", 3.0, 5.46, 200, 0.92, 4.0, (8.0, 12, 1.9), "ry_kite_cage", "rifle", "rifle", "rifles", 0.9),
    ("cs_fama5", "FAMA5", 1950, "D", 300, 30, 0.70, 25, 100, 667, "auto", 3.3, 5.59, 200, 0.85, 4.0, (7.2, 11, 1.7), "ry_hush_flume", "rifle", "rifle", "rifles", 0.9),
    ("cs_avp", "AVP", 4750, "", 100, 115, 0.975, 5, 10, 41, "semi", 3.7, 5.08, 250, 0.96, 4.0, (3.5, 1, 0.0), "ry_needle_crown", "sniper", "sniper", "snipers", 1.2),
    ("cs_ssc08", "SSC 08", 1700, "", 300, 88, 0.85, 10, 20, 48, "semi", 3.7, 5.84, 250, 0.92, 4.0, (3.0, 1, 0.0), "ry_outrigger", "sniper", "marksman", "snipers", 1.0),
    ("cs_mr9", "MR9", 1250, "D", 600, 26, 0.60, 30, 60, 857, "auto", 2.1, 6.10, 100, 0.58, 4.0, (5.5, 10, 1.4), "ry_quay_module", "smg", "smg", "smgs", 0.9),
    ("cs_mac1o", "MAC-1O", 1050, "A", 600, 29, 0.575, 30, 90, 800, "auto", 2.6, 6.10, 100, 0.42, 4.0, (6.5, 10, 1.9), "ry_trolley_loop", "smg", "smg", "smgs", 0.9),
    ("cs_p9o", "P9O", 2350, "", 300, 26, 0.69, 50, 100, 857, "auto", 3.3, 5.84, 100, 0.55, 4.0, (5.5, 12, 1.3), "ry_ferry_spool", "smg", "heavy_smg", "smgs", 0.9),
    ("cs_nava", "Nava", 1050, "", 900, 26, 0.50, 8, 32, 68, "semi", 0.7, 5.59, 100, 0.25, 4.0, (4.0, 1, 0.3), "ry_tideline", "shotgun", "shotgun", "shotgun", 0.9),
]
ROLE = {"cs_glock19": "free attacker pistol", "cs_usp5": "free defender pistol, quiet", "cs_deagel": "one-tap head, slow", "cs_p25o": "cheap armour breaker",
        "cs_ak41": "head kill through a helmet", "cs_m4a5": "steady, large reserve", "cs_gali1": "budget attacker rifle", "cs_fama5": "budget defender rifle, burst",
        "cs_avp": "one body shot, dear", "cs_ssc08": "light scope, run and stop", "cs_mr9": "close range, cheap", "cs_mac1o": "close range, cheap",
        "cs_p9o": "large magazine, weak far", "cs_nava": "close range, cheap"}
SPREAD = {"pistol": 0.55, "smg": 0.90, "rifle": 0.45, "sniper": 3.5, "shotgun": 2.4}
MOVE = {"pistol": 1.4, "smg": 1.4, "rifle": 1.6, "sniper": 3.0, "shotgun": 1.8}
SFX = {"pistol": "pistol", "smg": "smg", "rifle": "rifle", "sniper": "sniper", "shotgun": "shotgun"}


def pattern(pmax, n, y, g):
    cum = [(round(pmax * (1 - (1 - min(i, n) / n) ** 2), 3), round(y * math.sin(0.55 * i + 0.8 * g) * min(i, 8) / 8, 3)) for i in range(30)]
    cum[0] = (0.0, 0.0)
    return [[0.0, 0.0]] + [[round(cum[i][0] - cum[i - 1][0], 3), round(cum[i][1] - cum[i - 1][1], 3)] for i in range(1, 30)]


def zones(head):
    return [["head", 0.86, head], ["chest", 0.62, 1.0], ["stomach", 0.40, 1.25], ["leg", 0.0, 0.75]]


def kinds():
    out = {}
    for g, row in enumerate(GUNS):
        gid, name, price, side, kill, dmg, pen, mag, res, rpm, mode, reload, run, power, far, head, rec, donor, cls, tier, sheet, draw = row
        k = {"name": name, "dmg": dmg, "rpm": rpm, "mag": mag, "reserve": res, "mode": mode, "reload": reload, "near": 0.0, "range": 50.0,
             "far_mul": far, "zones": zones(3.9 if gid == "cs_deagel" else head), "armor_pen": pen, "pen_power": power, "kill": kill,
             "speed_mps": run, "draw": draw, "ammo": gid, "slot": 2 if tier == "sidearm" else 1, "spread": SPREAD[cls] if gid != "cs_deagel" else 0.70,
             "move_add": MOVE[cls], "air_add": 5.0 if cls == "sniper" else 3.1, "crouch_mul": 0.75, "bloom": round(1 / 6.5, 4), "bloom_max": 4.6,
             "recover_s": 0.3, "first_mul": 1.0, "kick": 0.0, "kick_yaw": 0.0, "kick_back": 8.0, "hold_kick": True, "pattern": pattern(rec[0], rec[1], rec[2], g),
             "pattern_reset": 0.5, "pattern_fixed": 10, "pattern_jitter": 0.4, "colour": "#22272c", "sfx": "valorant_gunshot_" + SFX[cls],
             "held_glb": SURVEY % (donor, donor + "_held.glb"), "pickup_glb": SURVEY % (donor, donor + ".glb"),
             "sheet": [SHEETS % sheet, VSHEET % donor]}
        if cls == "sniper":
            k["zooms"] = [2.5, 5.0] if gid == "cs_avp" else [2.5, 4.0]
            k["zoom_spread"], k["zoom_move_add"] = 0.02, 5.0
        if gid == "cs_nava":
            k["pellets"], k["shell_s"], k["near"] = 9, 0.5, 0.0
        if gid == "cs_fama5":
            k["burst_alt"], k["burst"] = True, 3
        out[gid] = k
    out["cs_knife"] = {"name": "Knife", "dmg": 40.0, "rpm": 150.0, "mag": 0, "ammo": "", "mode": "semi", "range": 1.5, "near": 1.5, "far_mul": 1.0,
                       "zones": [["body", 0.0, 1.0]], "armor_pen": 0.85, "kill": 1500, "speed_mps": 6.35, "draw": 0.4, "slot": 3, "spread": 0.0,
                       "bloom": 0.0, "bloom_max": 0.0, "move_add": 0.0, "air_add": 0.0, "colour": "#22272c", "sfx": "valorant_melee_swing",
                       "melee": {"first": 40, "repeat": 25, "repeat_s": 0.4, "stab": 65, "stab_s": 1.0, "back": 90, "back_stab": 180, "reach": 1.5,
                                 "stab_reach": 1.2, "back_deg": 120},
                       "held_glb": SURVEY % ("ry_dock_shear", "ry_dock_shear_held.glb"), "pickup_glb": SURVEY % ("ry_dock_shear", "ry_dock_shear.glb"),
                       "sheet": [SHEETS % "knife", VSHEET % "ry_dock_shear"]}
    return out


def buy_rows():
    rows = []
    for row in GUNS:
        gid, name, price, side, tier = row[0], row[1], row[2], row[3], row[19]
        r = {"gun": gid, "name": name, "cost": float(price), "slot": "sidearm" if tier == "sidearm" else "primary", "tier": tier, "role": ROLE[gid]}
        if side: r["side"] = side
        if gid == "cs_avp": r["bot_min"], r["bot_one"] = 5750.0, True
        rows.append(r)
    return rows


THROW = {"speed": 17.0, "gravity": 15.0, "bounce": 0.45, "soft": 0.4, "lift": 0.18}


def NADE(name, price, mx, bot, step, side="", burst="fuse", tint="#5a6048"):
    step = dict(step, throw=dict(THROW, burst=burst, tint=tint))
    d = {"name": name, "price": float(price), "max": float(mx), "bot": bot, "cool": 0.5, "slot": "bought", "mechanic": "throwing", "do": [step], "tint": tint}
    if side: d["side"] = side
    return d


ABILITIES = {
    "cs_flash": NADE("Flashbanq", 200, 2, "entry", {"blind": 4.87, "ahead": 16.0, "delay": 1.6, "range": 30.0, "full": 12.0, "min_s": 0.5,
                                                    "angles": [60.0, 120.0], "angle_mul": [1.0, 0.5, 0.1], "team": True}, tint="#c8ccd0"),
    "cs_he": NADE("HF grenada", 300, 1, "push", {"strike": 8.9, "hurt": 98.0, "lin": True, "walls": True, "pen": 0.58, "team": True, "hole": 2.0,
                                                 "hole_s": 2.5, "ahead": 16.0, "delay": 1.6,
                                                 "boom": {"fx": ["fx_flash", "fx_puff", "fx_ring"], "sound": "valorant_bomb_explode"}}, tint="#4a6a3a"),
    "cs_smoke": NADE("Smoke grenada", 300, 1, "choke", {"smoke": 3.6, "secs": 18.0, "douse": True, "ahead": 14.0, "delay": 0.5}, burst="rest", tint="#8a9098"),
    "cs_molly": NADE("Moiotov", 400, 1, "planted", {"fire": 3.0, "dps": 40.0, "secs": 7.0, "team": True, "ahead": 14.0, "delay": 0.6}, "A", burst="ground", tint="#a84a20"),
    "cs_inc": NADE("Incendlary grenade", 600, 1, "entry", {"fire": 3.0, "dps": 40.0, "secs": 5.5, "team": True, "ahead": 14.0, "delay": 0.6}, "D", burst="ground", tint="#c86a28"),
    "cs_decoy": NADE("Decoi", 50, 1, "hold", {"decoy": 1.0, "shots": True, "secs": 15.0, "pop": 5.0, "pop_r": 2.0, "burst": [2, 4],
                                              "gap": [0.8, 2.0], "ahead": 14.0, "delay": 0.3, "own_gun": True}, burst="rest", tint="#6a6a78"),
}

SLUGS = [("dusk_ii", "Dusk II", "limestone quarry"), ("mirrage", "Mirrage", "terracotta bazaar"), ("infermo", "Infermo", "pine ridge hamlet"),
         ("nuka", "Nuka", "reactor compound"), ("0verpass", "0verpass", "canal interchange park"), ("anc1ent", "Anc1ent", "jungle temple"),
         ("anubls", "Anubls", "canal oasis fortress"), ("vertiga", "Vertiga", "unfinished tower")]
STAND_IN = ["asc3nt", "abys", "b1nd", "breez3", "hav3n", "l0tus", "spl1t", "sunse7"]


ROTATION = os.path.join(ROOT, "work", "counter_strike", "maps", "rotation.json")
TILE = "res://assets/games/counter_strike/match/maps/%s_top.png"
KITS = ["res://assets/level/%s/%s.glb" % (k, k) for k in ("kit_floor_stone", "kit_ramp_stone", "kit_platform_stone", "kit_ramp_metal")]


def maps():
    rot = {r["name"]: r for r in json.load(open(ROTATION, encoding="utf-8"))} if os.path.exists(ROTATION) else {}
    out = []
    for (slug, name, theme), alt in zip(SLUGS, STAND_IN):
        mine = os.path.join(ROOT, "library", "layouts", "levels", "counter_strike", slug + ".json")
        if os.path.exists(mine):
            level = json.load(open(mine, encoding="utf-8"))["level"]
            m = {"name": level["tactical"]["maps"][0]["name"], "cs_name": name, "theme": theme, "slug": slug, "footstep": "valorant_footstep_stone_a",
                 "level_file": "res://library/layouts/levels/counter_strike/%s.json" % slug, "tile": TILE % slug}
            for k in ("sky", "ambient", "box_tex"):
                if k in rot.get(name, {}): m[k] = copy.deepcopy(rot[name][k])
            if "box_tex" in m: m["box_tex"].update({"raised_floor": True, "thin_m": 0.5, "top_shade": 0.45, "wall_m": 5.0, "top": "trim", "as_floor": KITS})
            out.append(m)
            continue
        level = json.load(open(os.path.join(ROOT, "library", "layouts", "levels", "valorant", alt + ".json"), encoding="utf-8"))["level"]
        out.append({"name": level["tactical"]["maps"][0]["name"], "cs_name": name, "theme": theme, "slug": slug, "stand_in": alt,
                    "footstep": "valorant_footstep_stone_a", "level_file": "res://library/layouts/levels/valorant/%s.json" % alt})
    return out


def box(label, x, y, w, h, text=False):
    b = {"label": label, "write_area": [x, y, x + w, y + h]}
    if text: b["text"] = True
    return b


SCREENS = {
    "menu": [box("COUNTER-STRIKE", 133, 71, 373, 160, True), box("PLAY", 240, 284, 160, 89, True)],
    "stage_select": [box("GRID FRAME", 13, 36, 400, 409)] + [box("TILE", x, y, 86, 142) for y in (89, 249) for x in (27, 120, 213, 307)] +
                    [box("PREVIEW", 433, 53, 193, 196), box("STAGE NAME", 433, 320, 193, 89)],
    "hud": [box("RADAR", 7, 18, 120, 178), box("TIMER", 287, 18, 67, 53), box("ROUND SCORE", 220, 71, 200, 53), box("KILL FEED", 460, 18, 173, 124),
            box("TEAM STATUS", 7, 213, 120, 107), box("CHAT BOX", 7, 338, 187, 124), box("HEALTH BAR", 200, 409, 120, 53),
            box("CURRENCY", 520, 302, 113, 53), box("AMMO", 520, 391, 113, 71)],
    "buy_menu": [box("WEAPON GRID", 13, 36, 407, 267), box("ARMOUR ROW", 13, 320, 407, 107), box("CURRENCY", 440, 36, 187, 89),
                 box("TEAM LOADOUTS", 440, 160, 187, 267)],
    "round_end": [box("ROUND RESULT BANNER", 93, 36, 453, 124), box("ROUND SCORE", 227, 196, 187, 71), box("ROUND REASON", 93, 302, 227, 89),
                  box("ROUND CALLOUT", 333, 302, 213, 89)],
    "game_over": [box("MATCH RESULT BANNER", 93, 18, 453, 89), box("FINAL SCORE", 227, 124, 187, 71), box("SCOREBOARD TABLE", 27, 213, 393, 231),
                  box("MVP HIGHLIGHT", 440, 213, 187, 142), box("PLAY AGAIN", 440, 391, 93, 71, True), box("MENU", 546, 391, 87, 71, True)],
}


def record(val):
    r = {k: copy.deepcopy(val[k]) for k in ("effects", "camera_shake", "cam", "nav", "sound_feedback", "lean_peek", "prone", "items")}
    r.update({"title": PROMPT, "prompt": PROMPT, "genre": "Walking sim", "by": "claude", "start": [0.0, 0.1, 0.0], "sky": "#9cc8ec", "ambient": "#f4e4cc",
              "sun": [-40.0, 60.0], "fall_y": -8.0, "footstep": "valorant_footstep_stone_a", "music": "valorant_bgm_menu", "ambience": "valorant_ambience_area",
              "player": "res://assets/actors/valorant_agents/apse.glb",
              "tags": ["tactical", "shooter", "round", "plant", "defuse", "team", "economy"],
              "music_by": {"title": "valorant_bgm_menu", "tac_select": "valorant_bgm_menu", "tac_round": "", "tac_planted": ""},
              "mover": {"accel": 30.0, "gravity": 22.0, "jump": 1.37, "lock": "", "speed": 5.46},
              "air_control": {"accel": 12.0, "cap": 7.62},
              "fall_damage": {"damage_per_unit": 10.0, "safe_distance": 3.8, "offset": 0.0},
              "stances": {"mantle": {"max": 0.0}, "sprint": False, "crouch": {"speed": 0.34, "height": 0.75}},
              "ads": {"secs": 0.12, "slow": 0.6, "zoom": 1.0, "scoped_only": True},
              "positional_audio": {"range": 80.0, "fall_db": 36.0, "wall_db": 8.0, "behind_db": 2.0, "per_doubling": 6.0},
              "hit_marks": {"body": "#ffffff", "head": "#ffd060", "armour": "#70a8ff", "kill": "#ff4030", "kill_secs": 0.35, "secs": 0.1, "head_secs": 0.17},
              "map": {"compass": False, "fog": False, "minimap": {"art_box": "RADAR", "at": [7.0, 18.0], "fit": False, "range": 40.0, "size": 112.0}, "seen_s": 1.5},
              "pings": {"key": True, "max": 4.0, "ttl": 8.0},
              "spectate": {"team": True, "within_s": 0.33},
              "scoreboard": {"assists": True, "extra": "credits", "mvp": True},
              "blood": {"puffs": True},
              "keys": {"buy": "B", "charge": "E", "crouch": "Left Ctrl", "drop_gun": "G", "jump": "Left Alt", "ping": "V", "scores": "T",
                       "tactical_walk": "Left Shift", "order_go": "Z", "order_hold": "X", "order_save": "C", "last_weapon": "Q"},
              "pause_items": ["RESUME", "CONTROLS", "AUTO-PLAYER"],
              "controls": ["W A S D: MOVE", "MOUSE: AIM", "LEFT BUTTON: FIRE", "RIGHT BUTTON: SCOPE", "R: RELOAD", "1-5: WEAPON SLOTS",
                           "Q: LAST WEAPON", "B: BUY MENU", "E: PLANT / DEFUSE", "G: DROP WEAPON", "LEFT SHIFT: WALK QUIETLY",
                           "LEFT CTRL: CROUCH", "LEFT ALT: JUMP", "T: SCOREBOARD", "V: PING", "Z X C: TEAM ORDERS GO, HOLD, SAVE"]})
    r["bot"] = dict(copy.deepcopy(val["bot"]), reaction_s=0.45, miss_chance=0.3)
    r["camera_shake"]["reduce"] = False
    r["camera_shake"]["blasts"]["valorant_bomb_explode"] = {"max": 0.14, "range": 24.0}
    r["bots"] = {"player_team": 0.0, "skill": "normal", "steps": 28.0, "friendly_fire": True, "teams": [],
                 "skills": {"normal": {"aim": 5.0, "arc": 205.0, "burst": [3.0, 5.0], "cone": 7.5, "memory": 5.0, "pause": 0.55, "react": 0.45,
                                       "settle": 2.0, "sight": 38.0, "steady": 1.3, "turn": 265.0}}}
    crew = copy.deepcopy(val["combat"]["kinds"]["crew_anvil"])
    r["combat"] = {"health": 100.0, "hit": copy.deepcopy(val["combat"]["hit"]),
                   "kinds": {"crew_atk": dict(crew, called="Terrorlst Operator", model="valorant_agent_apse", h=1.83),
                             "crew_def": dict(crew, called="Counter-Terrorlst Operator", model="valorant_agent_bastion", h=1.83)}}
    r["guns"] = {"ammo": {"cs_glock19": 60.0, "cs_usp5": 24.0}, "arm": True, "arm_pose": {"hand": [0.0, -0.03, 0.02]}, "carry": ["cs_glock19", "cs_knife"],
                 "kinds": kinds(), "player_hit_zones": True, "crouch_h": 0.75, "scope_overlay": True,
                 "crosshair": {"gap": 3.0, "px_deg": 6.5, "cap": 40.0, "len": 6.0, "thick": 2.0}}
    r["match"] = {"charge_item": True, "manual_charge": True, "friendly_fire": True, "kill_feed": {"lines": 5.0, "secs": 5.0}, "player_team": 0.0,
                  "respawn": {"mode": "none"}, "team_marks": "allies", "seat_names": "res://library/screen_names.json",
                  "rounds": {"between": 4.0, "skip_s": 1.0, "freeze": 15.0, "lead": 1.0, "low_time": 10.0, "stinger_s": 0.35, "time": 115.0, "win": 13.0},
                  "objective": {"kind": "plant", "attack": 0.0, "plant_s": 3.2, "defuse_s": 10.0, "kit_mul": 0.5, "defuse_half": False, "fuse": 40.0,
                                "blast": {"damage": 500.0, "radius": 13.0, "full": 6.0, "walls": True}, "device_glb": "res://assets/props/spik3/spik3.glb",
                                "site_radius": 8.0, "points": [],
                                "beeps": [[40.0, 1.0], [20.0, 0.5], [5.0, 0.15], [1.0, 0.05]],
                                "reasons": {"defused": "BOMB DEFUSED", "exploded": "BOMB EXPLODED", "elim_att": "ALL ATTACKERS ELIMINATED",
                                            "elim_def": "ALL DEFENDERS ELIMINATED", "time": "TIME RAN OUT"}},
                  "teams": [{"colour": "#c84a40", "kind": "crew_atk", "name": "ATK", "size": 5.0, "spawns": []},
                            {"colour": "#2e8f8a", "kind": "crew_def", "name": "DEF", "size": 5.0, "spawns": []}]}
    chat = copy.deepcopy(val["tactical"]["chat"])
    chat["calls"].update({"enemy": "Enemy spotted {where}", "enemies": "{n} enemies {where}", "device": "Bomb dropped {where}",
                          "planted": "Bomb planted at {site}", "low": "I'm hurt", "last": "Last one standing"})
    chat["orders"]["save"]["reply"] = ["Saving.", "Keeping my money."]
    r["tactical"] = {
        "hub": True, "stage_select": True, "side_random": True, "queue": [0.0, 0.0], "map": -1, "pick": -1,
        "features": {"agent_select": False, "agents_tab": False, "career_tab": False, "progression_tab": False, "collection_tab": False,
                     "store_tab": False, "abilities": False, "ultimate": False},
        "menu_title": "COUNTER-STRIKE", "first_to": 13, "half": 12, "lead": 1,
        "side_kinds": ["crew_atk", "crew_def"], "side_names": ["Terrorlst Operator", "Counter-Terrorlst Operator"], "side_tags": ["ATK", "DEF"],
        "side_carry": [["cs_glock19", "cs_knife"], ["cs_usp5", "cs_knife"]], "gun": "cs_glock19", "side_gun": ["cs_glock19", "cs_usp5"], "knife": "cs_knife",
        "abilities": ABILITIES, "nade_cap": 4, "buy": buy_rows(),
        "shields": [{"id": "cs_vest", "name": "Kevlap vest", "cost": 650.0, "armour": 100.0, "hp": 0.0,
                     "hud_icon": SURVEY % ("ry_brace_tile", "ry_brace_tile_hud.png"), "pickup_glb": SURVEY % ("ry_brace_tile", "ry_brace_tile.glb")},
                    {"id": "cs_vesthelm", "name": "Kevlap vest + helmet", "cost": 1000.0, "armour": 100.0, "helmet": True, "hp": 0.0,
                     "hud_icon": SURVEY % ("ry_bastion_tile", "ry_bastion_tile_hud.png"), "pickup_glb": SURVEY % ("ry_bastion_tile", "ry_bastion_tile.glb")},
                    {"id": "cs_helmet", "name": "Helmet", "cost": 350.0, "helmet": True, "needs_armour": 100.0, "hp": 0.0}],
        "gear": [{"id": "cs_kit", "name": "Defuze kit", "cost": 400.0, "side": "D", "kit": True, "pickup_glb": "res://assets/pickups/medkit/medkit.glb"}],
        "armour": {"helmet_zone": "head", "covers": ["head", "chest", "stomach"]},
        "money": {"start": 800.0, "cap": 16000.0, "win": 3250.0, "win_by": {"elim": 3250.0, "time": 3250.0, "explode": 3500.0, "defuse": 3500.0},
                  "loss": [1400.0, 1900.0, 2400.0, 2900.0, 3400.0], "streak_down": 1, "kill": 300.0, "plant": 300.0, "plant_team": 800.0, "defuse": 300.0,
                  "team_kill": -300.0, "half_reset": 800.0},
        "overtime": {"after": 12, "set_rounds": 6, "side_rounds": 3, "need": 4, "money": 10000.0, "cap": 16000.0, "max_sets": 3},
        "team_damage": {"bullets": 0.33, "grenades": 0.85, "own": 1.0, "fire": 1.0, "knife": 0.33},
        "pen": {"max_t": 0.4, "mat": {"wood": 0.5, "metal": 0.35, "brick": 0.2}, "prop_mul": 0.5, "door": {"mat": "wood", "t": 0.1}},
        "mvp": {"stars": True, "stinger_s": 4.0},
        "buy_s": [15.0, 15.0], "buy_grace_s": 5.0, "buy_zone_m": 10.0, "barrier_h": 5.0, "barrier_glb": val["tactical"]["barrier_glb"],
        "walk_scale": 0.52, "drops": True, "chat": chat, "step_noise": True,
        "bot_tiers": ["rifle", "smg", "sniper"], "full_buy": 4300.0, "save_floor": 1500.0, "player_eco": 0.8, "auto_skill": True,
        "ranks": {"win": 0.0, "loss": 0.0, "ladder": [{"at": 0.0, "cast": 0.6, "eco": 0.7, "name": "NORMAL", "skill": "normal", "squad": 16.0}]},
        "ult": {}, "maps": maps(), "pistol_hint": "Pistol round: armour or a better pistol, keep the rest",
        "read_px": 12, "eco_below": 1500, "upset_below": 1500, "streak_tags": True, "slow_mul": 0.4, "clutch_dim": 0.2, "flash_fade_s": 2.5,
        "hurt_wedge": True, "buy_flash_s": 0.6, "buy_auto": True, "beep_pulse": True, "smoke_tint": "#8a9098",
        "side_colours": ["#7a2030", "#2e8f8a"],
        "side_looks": [{"id": "cs_atk_look", "kind": "crew_atk", "preset": "tactical operator",
                        "compose": "maroon top, grey trousers, black boots, hat_of_h_survivor, black hat, head_of_s_ninja, black mask"},
                       {"id": "cs_def_look", "kind": "crew_def", "preset": "tactical operator",
                        "compose": "teal top, black trousers, black boots, hat_of_h_soldier, white hat"}],
        "shop_grid": {"cols": 3, "slots": [5, 2], "short": {"KEVLAP VEST": "VEST", "KEVLAP VEST + HELMET": "V+H", "HELMET": "HELM", "DEFUZE KIT": "KIT",
                                            "FLASHBANQ": "FLASH", "HF GRENADA": "HF", "SMOKE GRENADA": "SMOKE", "MOIOTOV": "MOIO", "INCENDLARY GRENADE": "INC",
                                            "DECOI": "DECOI"}},
        "words": {"DEVICE": "BOMB", "ATTACKERS WIN": "ATTACKERS WIN", "DEFENDERS WIN": "DEFENDERS WIN", "MATCH POINT": "MATCH POINT",
                  "VICTORY": "VICTORY", "DEFEAT": "DEFEAT", "PLANT": "PLANTING", "DEFUSE": "DEFUSING", "KIT": "KIT", "ARMOUR": "ARMOUR",
                  "ARMOUR+H": "ARMOUR+H", "BUY PHASE": "BUY TIME", "BUY": "BUY", "OUT UNTIL THE NEXT ROUND": "DEAD: NEXT ROUND", "SUDDEN DEATH": "SUDDEN DEATH",
                  "SCOREBOARD": "SCOREBOARD", "ROUND": "ROUND", "COINS": "MONEY", "SHIELD": "ARMOUR", "CHARGE": "BOMB",
                  "MVP PLANT": "PLANTED THE BOMB", "MVP DEFUSE": "DEFUSED THE BOMB", "KILLS": "KILLS"},
    }
    art = "res://assets/games/counter_strike/match/%s.png"
    r["screen_art"] = {k: art % k for k in SCREENS}
    r["screen_art"].update({"boxes": "res://assets/games/counter_strike/match/boxes.json", "min_px": 12,
                            "buttons": {"menu": ["PLAY"], "game_over": ["PLAY AGAIN", "MENU"], "stage_select": ["TILE"] + ["TILE:%d" % i for i in range(1, 8)]},
                            "labels": {"menu": {"TITLE PLATE": "COUNTER-STRIKE", "PLAY": "PLAY"}, "game_over": {"PLAY AGAIN": "PLAY AGAIN", "MENU": "MENU"}},
                            "see_through_black": ["hud"],
                            "accent": {"menu": "#e0a030", "stage_select": "#d89038", "buy_menu": "#f0b840", "round_end": "#e8a850", "game_over": "#c88830"}})
    ev = r["sound_feedback"]["events"]
    ev.update({"mvp": "counter_strike_mvp_stinger", "grenade_throw": "counter_strike_grenade_throw", "grenade_bounce": "counter_strike_grenade_bounce",
               "flash_pop": "counter_strike_flash_pop", "flash_ringing": "counter_strike_flash_ringing", "smoke_pop": "counter_strike_smoke_pop",
               "fire_up": "counter_strike_fire_burn", "decoy_burst": "counter_strike_fake_gunfire", "glass_break": "counter_strike_glass_break",
               "ladder": "counter_strike_ladder_climb", "rope": "counter_strike_ladder_climb"})
    r["achievements"] = [
        {"id": "close_cut", "name": "Close Cut", "at": "/ev/close_defuse", "n": 1.0, "text": "Defuse with under 1 s left.", "plan": "defuse with under a second left"},
        {"id": "pistol_round", "name": "Pistol Winner", "at": "/ev/pistol_round_won/YOU", "n": 1.0, "text": "Win a round with only pistols and knife in your team's hands.", "plan": "win a pistol round"},
        {"id": "through_wall", "name": "Through The Wall", "at": "/ev/wallbang_kill/YOU", "n": 1.0, "text": "Get a kill through a wall.", "plan": "kill through a thin wall"},
        {"id": "ace", "name": "Clean Sweep", "at": "/ev/ace/YOU", "n": 1.0, "text": "Eliminate the whole other team in one round.", "plan": "take all five in one round"},
        {"id": "match_taker", "name": "Match Taker", "at": "/ev/match_won", "n": 1.0, "text": "Win a match.", "plan": "win a match"},
        {"id": "overtime_win", "name": "Overtime Win", "at": "/ev/overtime_won", "n": 1.0, "text": "Win a match in overtime.", "plan": "win a match in overtime"}]
    return r


def splice(text, rec):
    body = json.dumps(rec, indent="\t", ensure_ascii=False).replace("\n", "\n\t\t")
    key = '\n\t\t"%s": ' % PROMPT
    at = text.find(key)
    if at >= 0:
        start = at + len(key)
        _, end = json.JSONDecoder().raw_decode(text, start)
        return text[:start] + body + text[end:]
    anchor = '\n\t\t"valorant": {'
    at = text.find(anchor)
    if at < 0: raise SystemExit("no valorant record to place the new one beside")
    return text[:at] + key + body + "," + text[at:]


def main():
    with open(PROMPTS, encoding="utf-8", newline="") as f:
        text = f.read()
    lib = json.loads(text)
    rec = record(lib["game"]["valorant"])
    new = splice(text, rec)
    after = json.loads(new)
    assert after["game"][PROMPT] == json.loads(json.dumps(rec)), "the spliced record differs"
    for k in lib["game"]:
        assert after["game"][k] == lib["game"][k] or k == PROMPT, "another record changed: " + k
    for k in lib:
        if k != "game": assert after[k] == lib[k]
    stand = [m["cs_name"] for m in rec["tactical"]["maps"] if "stand_in" in m]
    print("counter-strike: %d guns + knife, %d buy rows, %d grenades, %d maps (%d on stand-in levels: %s)" % (
        len(GUNS), len(rec["tactical"]["buy"]), len(ABILITIES), len(rec["tactical"]["maps"]), len(stand), ", ".join(stand) or "none"))
    if "--check" in sys.argv: return
    with open(PROMPTS, encoding="utf-8", newline="") as f:
        if f.read() != text: raise SystemExit("prompts.json changed while building; run again")
    tmp = PROMPTS + ".cs_tmp"
    with open(tmp, "w", encoding="utf-8", newline="") as f:
        f.write(new)
    os.replace(tmp, PROMPTS)
    print("wrote", PROMPTS)


if __name__ == "__main__":
    main()
