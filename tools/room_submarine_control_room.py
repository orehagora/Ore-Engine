# Owner rule (8 Dec 2026): rooms show no computer monitor; the desk carries only mouse, keyboard and microphone.
# Writes the pre-generated room record for "submarine control room" (library/pregen/rooms/submarine_control_room.json)
# and its two tiled box textures (recoloured copies of metal_grate and metal_plate). Seat at the origin facing +z;
# image-left is -x. Camera fitted with tools/room_fit_camera.py. Run from the repo root:
#   python tools/room_submarine_control_room.py
import json, os, sys
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
P = 'res://assets/props/%s/%s.glb'
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'library', 'pregen', 'rooms', 'submarine_control_room.json')
TEX = os.path.join(ROOT, 'assets', 'textures')
S = 'submarine_control_room'


def recolour(src, dst, rgb, contrast=1.0):
    """A tiled sheet carries its own colour (box_tex ignores "c"): grey g -> rgb * g / 188, contrast about 188."""
    g = np.asarray(Image.open(os.path.join(TEX, src + '.png')).convert('L'), float)
    g = 188 + (g - 188) * contrast
    out = np.clip(np.array(rgb, float)[None, None] * (g / 188)[..., None], 0, 255).astype(np.uint8)
    Image.fromarray(out, 'RGB').save(os.path.join(TEX, dst + '.png'))
    assert out.reshape(-1, 3).std(0).max() > 4, dst + ' came out flat'


recolour('metal_grate', S + '_floor', (22, 22, 24), 2.2)    # near-black grating, dark holes
recolour('metal_plate', S + '_wall', (30, 32, 27), 1.3)   # dark olive-grey riveted plates


def g(n, p, yaw=0, scale=1, c=None):
    d = {"glb": P % (n, n), "p": p, "yaw": yaw, "scale": scale}
    if c: d["c"] = c
    return d


def b(p, s, c, **k):
    d = {"p": p, "s": s, "c": c}; d.update(k); return d


CONS = {"metal": "#2a3028", "dial": "#a8a088", "glow_lamp": "#c0502a"}
CONS_AMBER = dict(CONS, glow_lamp="#c08a2a")
items = [
    b([0.3, -0.05, -0.125], [5.3, 0.1, 5.3], "#464a58"),            # grating floor (textured)
    b([0.3, 1.2, -2.8], [5.4, 2.4, 0.1], "#687060"),                # back bulkhead (textured)
    b([0.3, 1.2, 2.55], [5.4, 2.4, 0.1], "#687060"),                # front bulkhead, behind the camera
    b([0.2, 0.71, 0.82], [2.8, 0.06, 0.8], "#343c34"),              # dark steel desk top
    b([0.2, 0.7525, 0.44], [2.8, 0.025, 0.04], "#7a8478"),          # lighter rim along its edge
    g(S + "_shell", [0.3, 0.0, -0.125], 0, 1.0, {"hull": "#1a1e18", "rib": "#3e4430", "pipe": "#6a6250", "band": "#9a2418", "cage": "#2a2a26", "glow_lamp": "#ffcc60"}),
    g(S + "_hatch", [1.85, 0.04, -2.668], 0, 1.0, {"metal": "#5a6254", "wheel": "#7a1c12"}),
    g(S + "_console", [-1.3, 0.0, -2.1], 12, 1.2, CONS),
    g(S + "_console", [-0.606, 0.0, -2.248], 12, 1.2, CONS_AMBER),
    g(S + "_console", [2.15, 0.0, -2.25], -35, 1.0, CONS_AMBER),
    g(S + "_console", [2.18, 0.0, -1.45], -35, 1.0, CONS),
    g(S + "_chair", [0.0, 0.0, -0.063], 0, 1.0, {"leather": "#3e1e17", "leather_arm": "#2a120c", "metal": "#5a5a54"}),
    g("keyboard", [0.0, 0.74, 0.72], 180, 1.7, {"plastic": "#1e221c", "keys": "#7a8a76"}),
    g("castle_dungeon_mouse", [-0.6, 0.74, 0.62], 180, 0.8, {"plastic": "#666057", "cable": "#202020"}),
    g(S + "_mic", [0.732, 0.74, 0.469], 0, 1.0, {"metal": "#6a6e68", "mic": "#1a1a1c", "mesh": "#6a6a6a"}),
]
rec = {"prompt": "submarine control room",
       "tags": ["submarine", "sub", "control room", "hull", "pipes", "rivets", "periscope", "sonar", "naval", "underwater", "steel", "hatch"],
       "ref": "res://library/refs/room_%s.png" % S, "by": "claude",
       "sky": "#10140f", "ambient": "#b4baa6", "sun": [-35, 25], "seat": [0, 0, 0],
       "box_tex": {"floor": "res://assets/textures/%s_floor.png" % S, "walls": "res://assets/textures/%s_wall.png" % S, "tile_m": 1.5},
       "cam": {"p": [0.0, 1.38, 1.6], "look": [-0.05, 0.76, -0.45], "fov": 57},
       "items": items,
       "keyboard": [0.0, 0.8, 0.6], "mouse": [-0.6, 0.8, 0.58], "look_chat": [1.0, 1.25, 2.0], "look_screen": [0.0, 1.1, 2.0]}
json.dump(rec, open(OUT, 'w', encoding='utf-8'), indent=1)
print(len(items), 'items ->', os.path.abspath(OUT))
