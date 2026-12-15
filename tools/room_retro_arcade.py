"""Retro arcade room: writes its two tiling textures and the room record library/pregen/rooms/retro_arcade.json.
Camera fitted with tools/room_fit_camera.py to the reference's chair and keyboard; landmarks placed by inverse projection.
  python tools/room_retro_arcade.py"""
import json, os
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
P = 'res://assets/props/%s/%s.glb'


def noise(seed, n=64, cells=8, amp=1.0):
    r = np.random.RandomState(seed).rand(cells, cells)
    a = np.kron(r, np.ones((n // cells, n // cells)))
    for _ in range(3): a = (a + np.roll(a, 1, 0) + np.roll(a, -1, 0) + np.roll(a, 1, 1) + np.roll(a, -1, 1)) / 5  # wraps: seamless
    return (a - a.mean()) * amp


def textures():
    n = 64; yy, xx = np.mgrid[0:n, 0:n]
    chk = ((xx // 32 + yy // 32) % 2).astype(float)                       # 2 x 2 squares a tile: 0.7 m squares at tile_m 1.4
    grey, blue = np.array([66, 68, 84]), np.array([30, 38, 82])
    fl = chk[..., None] * grey + (1 - chk[..., None]) * blue
    fl += (noise(3) * 14 + np.random.RandomState(4).randint(-2, 3, (n, n)))[..., None]   # faint: no shimmer
    wl = np.array([52, 30, 74])[None, None, :] * (1 + noise(7, cells=32, amp=.35)[..., None] + np.random.RandomState(8).randint(-3, 4, (n, n))[..., None] / 100)
    os.makedirs(os.path.join(ROOT, 'assets', 'textures'), exist_ok=True)
    Image.fromarray(np.clip(fl, 0, 255).astype(np.uint8)).save(os.path.join(ROOT, 'assets/textures/retro_arcade_floor.png'))
    Image.fromarray(np.clip(wl, 0, 255).astype(np.uint8)).save(os.path.join(ROOT, 'assets/textures/retro_arcade_wall.png'))


def place(name):  # where a model drawn in room coordinates must stand (written by its build script)
    return json.load(open(os.path.join(ROOT, 'assets/_build', name, 'place.json')))['p']


def project(cam, pts):  # same maths as tools/room_fit_camera.py: {name: point} -> {name: (u, v)} picture fractions
    p = np.array(cam['p'], float); f = np.array(cam['look'], float) - p; f /= np.linalg.norm(f)
    r = np.cross(f, [0, 1, 0]); r /= np.linalg.norm(r); u = np.cross(r, f); t = np.tan(np.radians(cam['fov']) / 2)
    return {k: ((float((np.subtract(q, p) @ r) / ((np.subtract(q, p) @ f) * t * 120 / 82)) + 1) / 2,
                (1 - float((np.subtract(q, p) @ u) / ((np.subtract(q, p) @ f) * t))) / 2) for k, q in pts.items()}


def box(p, s, c, **k): return dict(p=p, s=s, c=c, **k)
def glb(name, p, yaw=0, scale=1.0, c=None):
    d = dict(glb=P % (name, name), p=p, yaw=yaw, scale=scale)
    if c: d['c'] = c
    return d


def record():
    X0, X1, Z0, Z1, H = -2.65, 4.05, -4.65, 2.45, 2.7
    WALL, RED = '#4a3260', '#5a1c2a'
    XC, XW = (X0 + X1) / 2, X1 - X0
    it = []
    for z in (-2.9, 0.65):                                             # floor in two pieces
        it.append(box([XC, -0.05, z], [XW, 0.1, 3.55], '#404a70'))
    for x in (XC - XW / 4, XC + XW / 4): it.append(box([x, H / 2, Z0], [XW / 2, H, 0.1], WALL))   # back wall
    for z in (-2.9, 0.65):
        it.append(box([X0, H / 2, z], [0.1, H, 3.55], WALL)); it.append(box([X1, H / 2, z], [0.1, H, 3.55], WALL))
    it.append(box([XC, H / 2, Z1], [XW, H, 0.1], WALL))                                      # front wall (behind camera)
    it.append(glb('retro_arcade_ceiling', place('retro_arcade_ceiling'), 0, 1.0, {'glow_ceiling': '#282232', 'glow_beam': '#423a52'}))
    # red wainscot 0.9 m tall, 3 cm proud, checker strip above it
    it.append(box([XC, 0.45, Z0 + 0.065], [XW - 0.1, 0.9, 0.03], RED))
    it.append(box([X0 + 0.065, 0.45, -1.1], [0.03, 0.9, 7.0], RED)); it.append(box([X1 - 0.065, 0.45, -1.1], [0.03, 0.9, 7.0], RED))
    for x in (-1.65, 0.35, 2.35, 4.35): it.append(glb('retro_arcade_checker_strip', [x, 0.9, Z0 + 0.095], 0, 1.0, {'tile': '#c4c4cc'}))
    for z in (-3.65, -1.65, 0.35): it.append(glb('retro_arcade_checker_strip', [X0 + 0.095, 0.9, z], 90, 1.0, {'tile': '#c4c4cc'}))
    # neon strips along the top of the walls: pink under blue, thicker and brighter
    for y, c in ((2.34, '#ff5ab4'), (2.46, '#6a7cff')):
        it.append(box([XC, y, Z0 + 0.065], [XW - 0.1, 0.06, 0.03], c, glow=1))
        it.append(box([X0 + 0.065, y, -1.1], [0.03, 0.06, 7.0], c, glow=1))
        it.append(box([X1 - 0.065, y, -1.6], [0.03, 0.06, 6.0], c, glow=1))
    # pillar at the right: wall-textured shaft, red lower block, pale band
    it.append(box([2.5, H / 2, -2.3], [0.55, H, 0.55], WALL))
    it.append(box([2.5, 0.8, -2.3], [0.59, 1.6, 0.59], '#8a2232'))
    it.append(box([2.5, 1.67, -2.3], [0.6, 0.12, 0.6], '#b8b8c4'))
    # arcade cabinets in two groups either side of the chair, screens turned to the camera; the far-left one turned
    # 25 degrees further so its right-hand side art shows
    cam = [0.1, 1.55]
    cabs = [((-1.95, -3.5), -25, '#2c48b0', '#5aa0ff', '#ffa040'), ((-1.2, -3.8), 0, '#a02830', '#ff7a50', '#ffd040'),
            ((1.0, -3.95), 0, '#2a8a50', '#70e0a0', '#ffe060'), ((1.7, -4.2), 0, '#a05a20', '#c070ff', '#ff6080')]
    for (x, z), extra, art, scr, mq in cabs:
        yaw = round(float(np.degrees(np.arctan2(cam[0] - x, cam[1] - z))) + extra, 1)
        it.append(glb('retro_arcade_cabinet', [x, 0, z], yaw, 1.0, {'body': '#3a3450', 'art': art, 'glow_screen': scr, 'glow_marquee': mq}))
    it.append(glb('retro_arcade_gumball', [1.85, 0, -2.75], -25, 1.1, {'body': '#a82030', 'glass': '#e0d8f0', 'metal': '#a0a0a8'}))
    # cone lamps under the two deep beams (beam bottom 2.49), bright discs
    it.append(glb('retro_arcade_lamp', [0.5, 2.15, -2.3], 0, 1.0, {'metal': '#34343e', 'glow_bulb': '#fff2c8'}))
    it.append(glb('retro_arcade_lamp', [2.05, 2.15, -4.0], 0, 1.0, {'metal': '#34343e', 'glow_bulb': '#fff2c8'}))
    it.append(glb('retro_arcade_sign', [X0 + 0.06, 1.19, -2.3], 90, 1.0, {'ring': '#c02838', 'sprite': '#c8c0d8'}))
    # foreground: red-brown desk slab, chair, peripherals (beige tints about 0.52 of the wanted colour)
    it.append(box([0, 0.715, 0.95], [2.6, 0.05, 0.8], '#6e3a2a'))
    it.append(glb('retro_arcade_chair', place('retro_arcade_chair'), 0, 1.0, {'leather': '#2a2630', 'accent': '#a02030', 'metal': '#3a3a44'}))
    it.append(glb('keyboard', [0.12, 0.74, 0.82], 180, 1.5, {'plastic': '#68645a', 'keys': '#747064'}))
    it.append(glb('ice_cave_mouse', [-0.33, 0.74, 0.8], 0, 2.0, {'plastic': '#6c685c', 'seam': '#2a2824', 'cable': '#2a2a2e'}))
    MX, MZ, MYAW = -0.65, 0.45, 75
    it.append(glb('crt_monitor', [MX, 0.74, MZ], MYAW, 1.0, {'plastic': '#6e6858', 'glow_screen': '#1c2c78'}))
    fx, fz = np.sin(np.radians(MYAW)), np.cos(np.radians(MYAW))      # small bright shape just in front of the screen
    it.append(box([round(MX + fx * .235, 3), 0.95, round(MZ + fz * .235, 3)], [0.03, 0.05, 0.03], '#d8e8ff', glow=1))
    it.append(glb('retro_arcade_mic', [a + d for a, d in zip(place('retro_arcade_mic'), (-0.1, 0.06, 0))], 0, 1.0, {'metal': '#2a2a30', 'mic': '#222228', 'mesh': '#6a6a74'}))
    return {"prompt": "retro arcade", "tags": ["retro", "arcade", "neon", "cabinet", "games", "80s", "gumball", "checker", "hall", "pixel"],
            "ref": "res://library/refs/room_retro_arcade.png", "by": "claude",
            "sky": "#0e0a16", "ambient": "#8a7aa8", "sun": [-50.0, 30.0], "sun_strength": 0.5,
            "box_tex": {"floor": "res://assets/textures/retro_arcade_floor.png", "walls": "res://assets/textures/retro_arcade_wall.png", "tile_m": 1.4},
            "cam": {"p": [0.1, 1.3, 1.55], "look": [0.0, 0.92, -0.6], "fov": 62.0},
            "seat": [0.0, 0.0, 0.0], "keyboard": [0.12, 0.8, 0.72], "mouse": [-0.33, 0.8, 0.78],
            "look_chat": [1.0, 1.25, 2.0], "look_screen": [-0.65, 1.0, 0.45], "items": it}


if __name__ == '__main__':
    textures(); r = record()
    pr = project(r['cam'], {'seat_front': [0, 0.5, 0.14], 'kb_back_top': [0.12, 0.777, 0.707], 'chair_top': [0, 1.47, -0.44],
                            'chair_wing_l': [-0.36, 1.1, -0.38], 'chair_wing_r': [0.36, 1.1, -0.38], 'mon_l': [-0.9, 0.74, 0.5], 'mon_r': [-0.4, 1.15, 0.4],
                            'cab_far_left': [-1.95, 1.5, -2.7], 'cab_right': [1.2, 1.5, -3.2], 'pillar_l': [2.225, 1.0, -2.025], 'pillar_r': [2.775, 1.0, -2.575], 'gum_l': [1.6, 1.0, -2.75], 'gum_r': [2.1, 1.0, -2.75], 'sign_near_top': [-2.6, 2.2, -0.84], 'sign_far_bottom': [-2.6, 1.19, -2.36], 'cabL_top_right': [-1.6, 1.85, -3.5], 'chair_wingL': [-0.43, 1.1, -0.38], 'chair_wingR': [0.43, 1.1, -0.38], 'cab_foot': [-1.2, 0, -3.4], 'mic_head': [0.76, 0.79, 0.2]})
    for k, (u, v) in pr.items(): print('%-15s (%.2f, %.2f)' % (k, u, v))
    assert pr['seat_front'][1] < pr['kb_back_top'][1], 'seat hidden behind the keyboard'
    json.dump(r, open(os.path.join(ROOT, 'library/pregen/rooms/retro_arcade.json'), 'w', encoding='utf-8'), indent=1)
    print('items', len(r['items']), 'boxes', sum('s' in i for i in r['items']))
