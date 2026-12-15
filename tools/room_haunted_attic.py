# Writes the pre-generated room record for "haunted attic" (library/pregen/rooms/haunted_attic.json) and prints where
# key points land in the webcam picture (fractions, as room_fit_camera.py measures the reference).
# Seat at the origin facing +z; image-left is -x. Run from the repo root: python tools/room_haunted_attic.py
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_fit_camera import project

P = 'res://assets/props/%s/%s.glb'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..', 'library', 'pregen', 'rooms', 'haunted_attic.json')
CAM = {"p": [0.24, 1.34, 1.55], "look": [-0.06, 0.71, -0.75], "fov": 56.3}   # fitted to the reference (room_fit_camera.py)


def g(n, p, yaw=0, scale=1, c=None):
    d = {"glb": P % (n, n), "p": p, "yaw": yaw, "scale": scale}
    if c: d["c"] = c
    return d


def b(p, s, c, **k):
    d = {"p": p, "s": s, "c": c}; d.update(k); return d


DESK = "#5e3428"
items = [
    # floor (box_tex planks) in two pieces under the shell: x -2.5 .. 3.15, z -3.6 .. 2.45
    b([0.325, -0.05, -2.1], [5.65, 0.1, 3.0], "#54403e"), b([0.325, -0.05, 0.925], [5.65, 0.1, 3.05], "#54403e"),
    # moonlight on the floor under the window, 1.5 cm above the boards
    b([1.3, 0.02, -2.95], [0.75, 0.01, 0.6], "#6a74a8", glow=1),
    # desk top
    b([0.0, 0.715, 1.0], [3.2, 0.05, 0.9], DESK),
    # boxes stacked at the right under the eaves
    b([2.8, 0.21, -2.75], [0.46, 0.42, 0.46], "#5e4636"), b([2.85, 0.56, -2.85], [0.38, 0.28, 0.38], "#6a5040"),
    g("haunted_attic_shell", [0.325, 0, -0.575], 0, 1.0,
      {"wood": "#4a3a40", "beam": "#2e1e18", "wall": "#2e2836", "glow_window": "#6a74c0", "web": "#7a7a88"}),
    g("rug", [0.0, 0.012, -1.6], 0, 1.3, {"trim": "#4a1a20", "fabric": "#4a2626", "fringe": "#6a5e50"}),
    g("haunted_attic_chair", [0.0, 0.0, -0.07], 0, 1.0, {"cushion": "#4a1618", "wood": "#2a2226", "metal": "#222226"}),
    g("bookshelf", [-1.4, 0.0, -2.5], 15, 1.05, {"wood": "#4a3020", "books": "#4a2020", "books_b": "#22304a"}),
    g("haunted_attic_skull", [-1.45, 1.26, -2.45], 20, 1.35, {"bone": "#b0aa98"}),
    g("haunted_attic_cloth_table", [-1.63, 0.0, -1.75], 10, 1.0, {"cloth": "#5a564e", "wood": "#3a2a24"}),
    g("haunted_attic_candelabra", [-1.65, 0.64, -1.76], 20, 1.0, {"metal": "#8a6a30", "candle": "#c8b890", "glow_flame": "#ffc040"}),
    dict(g("treasure_chest", [1.9, 0.0, -2.75], -15, 1.1, {"wood": "#3a2a22", "lid": "#3a2a22", "metal": "#1a1614", "lid_metal": "#1a1614", "lock": "#a08850"}), glb="res://assets/level/treasure_chest/treasure_chest.glb"),
    g("keyboard", [0.15, 0.74, 0.72], 180, 1.6, {"plastic": "#5e5a54", "keys": "#686460"}),
    g("castle_dungeon_mouse", [-0.32, 0.74, 0.62], 180, 0.6, {"plastic": "#6e6a62", "cable": "#202020"}),
    g("haunted_attic_mic", [0.72, 0.74, 0.6], 0, 0.5, {"metal": "#2a2628", "mic": "#1a1618", "mesh": "#9a9aa0"}),
]
rec = {"prompt": "haunted attic", "tags": ["haunted", "attic", "spooky", "rafters", "cobweb", "moon", "candle", "skull", "gothic", "halloween", "loft", "wooden"],
       "ref": "res://library/refs/room_haunted_attic.png", "by": "claude",
       "sky": "#0c0a14", "ambient": "#6a6a98", "sun": [-35, 25], "sun_strength": 0.4, "seat": [0, 0, 0],
       "cam": CAM, "box_tex": {"floor": "res://assets/textures/haunted_attic_floor.png", "tile_m": 2.0},
       "items": items,
       "keyboard": [0.15, 0.8, 0.6], "mouse": [-0.32, 0.8, 0.56], "look_chat": [1.0, 1.25, 2.0], "look_screen": [0.0, 1.1, 2.0]}
json.dump(rec, open(OUT, 'w', encoding='utf-8'), indent=1)
print(len(items), 'items ->', os.path.abspath(OUT))

# self-check: where things land (want = measured on the reference)
pts = {'chair top mid': ([0, 1.35, -0.4], (.53, .32)), 'arm l front': ([-.37, .73, .16], (.33, .65)), 'arm r front': ([.37, .73, .16], (.67, .70)),
       'kb back l': ([-.23, .77, .6], (.24, .76)), 'kb front r': ([.47, .77, .84], (.70, .99)),
       'mouse': ([-.32, .77, .62], (.83, .9)),
       'mic head': ([0.72 - .227 * .5, .74 + .55 * .5, .6], (.80, .60)), 'mic base': ([0.72 + .183 * .5, .76, .6], (.91, .84)),
       'shelf top': ([-1.4, 1.26, -2.5], (.29, .20)), 'skull': ([-1.45, 1.43, -2.45], (.31, .27)), 'candle top': ([-1.65, 1.2, -1.76], (.235, .30)),
       'table foot': ([-1.63, 0, -1.75], (.25, .60)), 'trunk top': ([1.9, .74, -2.75], (.85, .40)), 'window mid': ([1.18, 1.2, -3.55], (.72, .26)),
       'boxes': ([2.82, .6, -2.8], (.96, .48)), 'rug far': ([0, 0, -2.25], (.55, .58))}
o = project(CAM['p'], CAM['look'], CAM['fov'], {k: v[0] for k, v in pts.items()})
for k, v in pts.items(): print('%-20s at (%.2f, %.2f)  want (%.2f, %.2f)' % (k, o[k][0], o[k][1], v[1][0], v[1][1]))
