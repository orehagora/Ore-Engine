# Writes the pre-generated room record for "neon cyberpunk apartment" (library/pregen/rooms/neon_cyberpunk_apartment.json)
# and its two seamless 64 px box textures (assets/textures/neon_cyberpunk_apartment_{wall,floor}.png).
# Seat at the origin facing +z; image-left is -x. Camera fitted with tools/room_fit_camera.py. Run from the repo root.
import json, os, sys
import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, 'library', 'pregen', 'rooms', 'neon_cyberpunk_apartment.json')
P = 'res://assets/props/%s/%s.glb'
TEX = 'res://assets/textures/neon_cyberpunk_apartment_%s.png'


def smooth_noise(rs, n, cells):
    """Seamless value noise (n x n) from a cells x cells random grid, wrapped."""
    g = rs.rand(cells, cells); x = np.arange(n) * cells / n; i = x.astype(int); f = x - i; f = f * f * (3 - 2 * f)
    a = g[np.ix_(i, i)]; b = g[np.ix_(i, (i + 1) % cells)]; c = g[np.ix_((i + 1) % cells, i)]; d = g[np.ix_((i + 1) % cells, (i + 1) % cells)]
    fx = f[None, :]; fy = f[:, None]
    return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy


def textures():
    rs = np.random.RandomState(7); n = 64
    # wall: mottled magenta-purple plaster with small warm stains (the reference's blotchy pink walls), no lines
    m = .8 + .25 * smooth_noise(rs, n, 4) + .12 * smooth_noise(rs, n, 16)
    wall = np.array([80, 28, 82], float)[None, None, :] * m[..., None]
    for _ in range(18):
        y, x = rs.randint(0, n, 2); r = rs.randint(1, 3)
        yy, xx = np.mgrid[0:n, 0:n]; dy = np.minimum(abs(yy - y), n - abs(yy - y)); dx = np.minimum(abs(xx - x), n - abs(xx - x))
        wall[(dy ** 2 + dx ** 2) <= r * r] *= np.array([1.12, .92, .8])
    # floor: 2 x 2 worn square tiles with dark grout, each tile its own shade
    m = .85 + .2 * smooth_noise(rs, n, 8)
    shade = rs.uniform(.86, 1.1, (2, 2)); t = np.kron(shade, np.ones((32, 32)))
    floor = np.array([68, 26, 72], float)[None, None, :] * (m * t)[..., None]
    for k in (0, 32):
        floor[k:k + 2, :] *= .38; floor[:, k:k + 2] *= .38
        floor[k + 2, :] *= 1.12; floor[:, k + 2] *= 1.08
    for name, a in (('wall', wall), ('floor', floor)):
        a = np.clip(a, 0, 255).astype(np.uint8); assert a.std() > 4, name + ' texture is flat'
        Image.fromarray(a, 'RGB').save(os.path.join(ROOT, 'assets', 'textures', 'neon_cyberpunk_apartment_%s.png' % name))


def g(n, p, yaw=0, scale=1, c=None):
    d = {"glb": P % (n, n), "p": p, "yaw": yaw, "scale": scale}
    if c: d["c"] = c
    return d


def b(lo, hi, c, **k):
    """Box from corner lo to corner hi."""
    d = {"p": [round((a + z) / 2, 4) for a, z in zip(lo, hi)], "s": [round(z - a, 4) for a, z in zip(lo, hi)], "c": c}; d.update(k); return d


FRAME, TRIM, WALL = "#140c1c", "#1a2a34", "#6a3068"
items = [
    # shell: x -3.0 .. 3.5, z -3.4 .. 2.6, y 0 .. 2.7. The kitchen corner (x < -0.6, z < -0.6 floor; back wall x < -0.6;
    # left wall z < -2.5) is the cyan zone model, so these boxes stop at its edges (no overlap).
    b([-.6, -.1, -3.45], [3.55, 0, 2.65], "#4a2850"),
    b([-3.05, -.1, -.6], [-.6, 0, 2.65], "#4a2850"),
    b([-3.05, 2.7, -3.45], [3.55, 2.8, 2.65], "#1a0e20"),
    # near left wall: under 2 m per box so it takes a pinker plain tint instead of the sheet
    b([-3.05, 0, -2.5], [-2.95, 1.99, 2.6], "#8a3a7a"), b([-3.05, 1.99, -2.5], [-2.95, 2.7, 2.6], "#8a3a7a"),
    b([3.45, 0, -3.4], [3.55, 2.7, 2.6], WALL),
    b([-2.95, 0, 2.6], [3.45, 2.7, 2.7], WALL),
    b([-.6, 0, -3.5], [1.25, 2.7, -3.4], WALL),
    # window hole x 1.25..3.45, y 1.1..2.45: the wall under and over it is 2.05 m tall so it takes the wall sheet
    b([1.25, -.95, -3.5], [3.45, 1.1, -3.4], WALL),
    b([1.25, 2.45, -3.5], [3.45, 4.5, -3.4], WALL),
    # dark window frame: sill, head, jambs, two mullions (three panes)
    b([1.2, 1.04, -3.5], [3.45, 1.12, -3.3], FRAME), b([1.25, 2.43, -3.5], [3.45, 2.49, -3.36], FRAME),
    b([1.25, 1.12, -3.5], [1.31, 2.43, -3.36], FRAME), b([1.96, 1.12, -3.48], [2.01, 2.43, -3.42], FRAME),
    b([2.69, 1.12, -3.48], [2.74, 2.43, -3.42], FRAME),
    # kitchen alcove: soffit, a bright cyan strip light under it, a teal splashback behind the counter
    b([-2.95, 2.46, -3.4], [-.85, 2.69, -2.55], TRIM),
    b([-2.75, 2.4, -2.85], [-1.15, 2.46, -2.65], "#70ffff", glow=1),
    b([-2.95, .94, -3.398], [-1.75, 1.62, -3.385], "#1a8a94"),
    # posters: one big one with my own neon emblem (an upright bar crossed by a cyan bar), two small ones
    b([-.25, 1.55, -3.4], [.3, 2.35, -3.38], "#2a1a50"),
    b([.0, 1.68, -3.38], [.05, 2.22, -3.37], "#ff40c0", glow=1),
    b([-.12, 1.92, -3.375], [.17, 1.97, -3.365], "#40d8ff", glow=1),
    b([.42, 1.5, -3.4], [.64, 1.8, -3.38], "#2a1a50"), b([.48, 1.58, -3.38], [.58, 1.7, -3.37], "#c040ff", glow=1),
    b([.74, 1.4, -3.4], [.96, 1.7, -3.38], "#2a1a50"), b([.8, 1.48, -3.38], [.9, 1.6, -3.37], "#ff40a0", glow=1),
    # a pipe up the wall and along the top of the window wall (under 2 m, so tinted, not sheeted)
    b([1.08, .6, -3.39], [1.14, 2.58, -3.33], "#3a2a48"), b([1.08, 2.58, -3.39], [3.45, 2.64, -3.33], "#3a2a48"),
    # nightstand by the bed head
    b([.85, 0, -3.36], [1.3, .6, -2.96], "#2a1a2c"),
    # desk top, dark purple-brown, with a magenta sheen strip 5 mm proud along the edge the camera sees
    b([-1.3, .69, .5], [1.4, .74, 1.34], "#4a2a40"),
    b([-1.3, .69, .48], [1.4, .745, .62], "#6a2a60", glow=1),   # far edge reads lit (unlit glow colour)
]
items += [
    g("neon_cyberpunk_apartment_zone", [-1.8, 0, -2.1], 0, 1, {"floor": "#1e4a56", "wall": "#1a5a62"}),
    g("neon_cyberpunk_apartment_city", [4.5, -2.0, -7.14], 0, 1),
    g("neon_cyberpunk_apartment_kitchen", [-2.35, 0, -3.075], 0, 1, {"cabinet": "#3a7a84", "counter": "#2a4a52", "metal": "#6a9aa4", "glow_strip": "#70ffff"}),
    g("neon_cyberpunk_apartment_fridge", [-1.33, 0, -3.02], 0, 1, {"metal": "#5a8a94", "handle": "#1e3038", "card": "#7a5a3a"}),
    g("bed", [2.41, 0, -2.83], 90, 1, {"wood": "#1a1018", "sheet": "#9a88b8", "blanket": "#6a2ac0", "pillow": "#e0d8f0"}),
    g("table_lamp", [1.075, .6, -3.16], 0, 1.5, {"metal": "#2a1a30", "glow_shade": "#ff60f0"}),
    g("neon_cyberpunk_apartment_chair", [0, 0, 0], 0, 1, {"leather": "#1c1820", "accent": "#e0307a", "metal": "#2a2630", "wheel": "#101014", "pad": "#8a8490"}),
    g("keyboard", [-.05, .74, .72], 180, 1.85, {"plastic": "#6a6256", "keys": "#7a7266"}),
    g("castle_dungeon_mouse", [-.62, .74, .78], 180, 1, {"plastic": "#6a6256", "cable": "#1a1a1e"}),
    g("neon_cyberpunk_apartment_mic", [1.026, .748, .363], 0, 1, {"metal": "#3a3444", "mic": "#1e1a22", "mesh": "#6a6870"}),
]
rec = {"prompt": "neon cyberpunk apartment",
       "tags": ["cyberpunk", "neon", "apartment", "city", "night", "kitchen", "bedroom", "window", "futuristic", "synthwave"],
       "ref": "res://library/refs/room_neon_cyberpunk_apartment.png", "by": "claude",
       "sky": "#140a20", "ambient": "#6a4a7a", "sun": [-35, 25], "sun_strength": 0.45, "seat": [0, 0, 0],
       "cam": {"p": [0.0, 1.36, 1.56], "look": [-0.12, 0.83, -0.7], "fov": 57},
       "box_tex": {"walls": TEX % 'wall', "floor": TEX % 'floor', "tile_m": 1.2},
       "items": items,
       "keyboard": [-0.05, 0.8, 0.6], "mouse": [-0.62, 0.8, 0.66], "look_chat": [1.0, 1.25, 2.0], "look_screen": [0.0, 1.1, 2.0]}
if __name__ == '__main__':
    textures()
    json.dump(rec, open(OUT, 'w', encoding='utf-8'), indent=1)
    print(len(items), 'items ->', os.path.abspath(OUT))
