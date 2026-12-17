R"DOOMER({
  "L1": {
    "points": {"start": [8,0,40], "goal": [44,0,9], "next": "doomer shooter l2"},
    "settings": {"version": 4, "stage": "L1", "start_yaw_deg": 0, "goal_normal": [1,0,0],
      "sentinel_glb": "res://assets/games/doomer_shooter/sentinel/sentinel.glb",
      "goal_width_m": 3.4, "goal_height_m": 2.9, "replay_key": "doomer shooter"}
  },
  "L2": {
    "points": {"start": [40,0,39], "goal": [5,0,8]},
    "settings": {"version": 4, "stage": "L2", "start_yaw_deg": 90, "goal_normal": [-1,0,0],
      "sentinel_glb": "res://assets/games/doomer_shooter/sentinel/sentinel.glb",
      "goal_width_m": 3.4, "goal_height_m": 2.9, "replay_key": "doomer shooter"}
  },
  "bindings": {
    "hit-points": {"combat": {"health": 100}},
    "shooting": {"guns": {"carry": ["doomer_nailgun"], "ammo": {}, "pickups": [], "kinds": {
      "doomer_nailgun": {"held_glb": "res://assets/games/doomer_shooter/weapon/nailgun.glb",
        "ammo": "doomer_nails", "mode": "auto", "mag": 6, "rpm": 600,
        "reload": 0.8, "draw": 0, "dmg": 24, "near": 7, "far_mul": 0.5833333333, "range": 18,
        "speed": 90, "gravity": 0, "size": 0.01, "pellets": 1, "spread": 0, "bloom": 0,
        "move_add": 0, "air_add": 0, "kick": 0, "kick_yaw": 0, "kick_back": 0}
    }}},
    "ammo-clip-reload": {"ammo_clip_reload": {"manual": true, "on_empty": false,
      "auto_after_last_shot": false, "kinds": {"doomer_nailgun": {"capacity": 6, "seconds": 0.8}}}},
    "ammo-unlimited": {"ammo_unlimited": {"kinds": ["doomer_nailgun"]}}
  }
})DOOMER"
