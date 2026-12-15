# Second pass: games whose section 4 asks for more than the first numbers gave.
G = {
 "dark_souls": ("interconnected_gated", "closed first area, then the hub with three ways open at once (about 24 areas)",
                {"grid": (5, 3), "cell": (36, 30), "enemy": "undead", "side": "LOWER WAY (deadly early)", "shortcuts": 4,
                 "notes": ["three ways leave the hub at once; the wrong two are the gate (danger, not walls)",
                           "first goal of the full game: two ringing goals, one at the top of the upper way, one at the bottom of the lower way"]}),
 "bloodborne": ("interconnected_gated", "first city area and its shortcuts (17 locations)",
                {"grid": (4, 3), "cell": (34, 28), "enemy": "beast", "hub": "SAFE DREAM HUB", "tut": "WAKING ROOM (closed)", "shortcuts": 4}),
 "celeste": ("side_scroll_stage", "chapter 1: chain of one-screen rooms (30-50 per chapter)",
             {"n": 16, "boss": False, "cp": 4, "enemy": None, "label": "ROOM", "hazard": "SPIKES", "size": (20, 12)}),
 "doom": ("room_chain", "map 1 of 36: rooms behind colour keys, an exit switch at the end",
          {"n": 11, "keys": 3, "arenas": (4, 8), "enemy": "monster", "side": 3, "cp": 0,
           "notes": ["three colour keys, each found before its own door", "one hidden side room holds a secret exit in later maps"]}),
 "counter_strike": ("team_objective_map", "one bomb map: two spawns, two target sites, a middle (7 in the pool)", {"size": (180, 150)}),
 "dredge": ("islands", "the start region of 5 archipelagos", {"n": 8, "sea": 160, "goal": "FAR SPOT", "enemy": "sea thing"}),
 "anno_1800": ("islands", "the start sea (a second sea listed)", {"n": 7, "sea": 140, "goal": "CLAIM ISLAND"}),
 "assassin_s_creed_iv_black_flag": ("islands", "the open sea, first region", {"n": 8, "sea": 160, "enemy": "guard"}),
}
