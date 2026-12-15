"""Numbers for build_layouts.py: name -> (archetype, title, params). Titles say how many more levels the breakdown lists.
Game numbers live in specs_*.py (one file per batch, so parallel agents do not edit the same file)."""
import glob
import importlib
import os

ARCHETYPES = {a: (a, "archetype example", {}) for a in [
    "single_screen", "closed_arena", "open_world", "linear_level", "room_chain", "side_scroll_stage", "hub_and_spokes",
    "interconnected_gated", "one_building", "city_grid", "islands", "race_loop", "course", "lane_runner", "lanes_map",
    "dungeon_floors", "maze", "sports_field", "strategy_map", "node_map", "build_plot", "team_objective_map",
    "battle_royale", "mission_field", "star_systems", "overworld_dungeons"]}
GAMES = {}
for _f in sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(__file__)), "specs_*.py"))):
    GAMES.update(importlib.import_module(os.path.basename(_f)[:-3]).G)
