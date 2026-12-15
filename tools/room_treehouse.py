"""Write the "treehouse" room record (library/pregen/rooms/treehouse.json) and its three tiling wood sheets.

  python tools/room_treehouse.py            # textures + record, then prints where landmarks land in the webcam frame

Layout (Ore room coordinates, seat at the origin facing +z): a plank deck round a massive trunk at the back left,
a plank back wall with the bookshelf, open back-right and right sides closed by railings, posts and the
treehouse_vista leaves-and-dusk-sky walls, a plank roof on beams, the hammock between the centre and right posts.
Camera fitted to the reference with tools/room_fit_camera.py (keyboard corners, chair top and arms).
"""
import json, os, sys
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
TEX = os.path.join(ROOT, 'assets', 'textures')
G = lambda n: 'res://assets/props/%s/%s.glb' % (n, n)


def wood_sheet(name, base, boards, vertical, seed, size=64):
    """Seamless plank sheet in its own colour (box_tex ignores "c"): boards with dark seams, staggered butt joints,
    soft grain along the board. vertical: seams run up the picture."""
    rs = np.random.RandomState(seed); h = w = size; img = np.ones((h, w)) * 1.0
    bw = size // boards
    for b in range(boards):   # each board its own shade, grain streaks along it
        sl = slice(b * bw, (b + 1) * bw); img[sl, :] *= rs.uniform(.86, 1.12)
        for _ in range(3):
            r = b * bw + rs.randint(1, bw - 1); a = rs.randint(0, w); L = rs.randint(w // 4, w)
            for k in range(L): img[r, (a + k) % w] *= .9
        img[b * bw, :] *= .55; img[b * bw + 1, :] *= 1.1          # seam and its lit lip
        j = rs.randint(0, w); img[sl, j] *= .6                     # butt joint (wraps, so the sheet stays seamless)
    img *= 1 + .05 * (rs.rand(h, w) - .5)
    if vertical: img = img.T
    rgb = np.clip(img[..., None] * np.array(base, float), 0, 255).astype(np.uint8)
    Image.fromarray(rgb, 'RGB').save(os.path.join(TEX, name))
    return 'res://assets/textures/' + name


def B(p, s, c='#6a4430', **k): return dict(p=list(p), s=list(s), c=c, **k)


def record():
    floor = wood_sheet('treehouse_deck.png', (78, 52, 40), 8, False, 1)
    walls = wood_sheet('treehouse_wall.png', (70, 44, 29), 6, True, 2)
    trim = wood_sheet('treehouse_trim.png', (82, 50, 30), 4, False, 3)
    items = [
        B((.15, -.05, -.5), (5.7, .1, 5.8)),                 # deck
        B((.15, 2.42, -.5), (5.7, .1, 5.8)),                 # plank roof
        B((-.95, 1.2, -3.45), (3.5, 2.4, .1)),               # back wall behind the bookshelf (open right of x .8)
        B((.2, 1.2, 2.45), (6.0, 2.4, .1)),                  # wall behind the camera
        # posts
        B((.8, 1.185, -3.38), (.16, 2.37, .16)), B((1.25, 1.185, -3.3), (.16, 2.37, .16)),
        B((2.9, 1.185, -3.3), (.16, 2.37, .16)), B((2.9, 1.185, -2.2), (.16, 2.37, .16)),
        # railings: back (centre post to the corner) and right side, top and middle rails, two balusters
        B((2.07, .75, -3.3), (1.65, .08, .08)), B((2.07, .4, -3.3), (1.65, .06, .06)),
        B((2.9, .75, -1.35), (.08, .08, 3.9)), B((2.9, .4, -1.35), (.06, .06, 3.9)),
        B((2.07, .37, -3.3), (.06, .74, .06)), B((2.9, .37, -1.0), (.06, .74, .06)),
        B((-2.6, .9, -1.2), (.08, .08, 4.4)),               # left rail behind the trunk
        # roof beams
        B((.15, 2.29, -3.3), (5.7, .16, .16), '#2e1c12', glow=1), B((.15, 2.29, -1.6), (5.7, .14, .14), '#2e1c12', glow=1),
        B((1.25, 2.29, -.5), (.14, .16, 5.8), '#2e1c12', glow=1), B((2.9, 2.29, -.5), (.16, .16, 5.8), '#2e1c12', glow=1),
        B((-.95, 2.25, -.5), (.14, .14, 5.8), '#2e1c12', glow=1),
        # desk top (only its top shows), and a crate beside the trunk
        B((0.0, .72, .645), (2.2, .05, .39)),   # desk top
        B((-1.0, .22, -2.3), (.44, .44, .44)),
        dict(glb=G('treehouse_vista'), p=[.175, -1.0, -1.05], yaw=0, scale=1.0),
        dict(glb=G('treehouse_trunk'), p=[-1.656, 0.0, -1.735], yaw=0, scale=1.0, c={'bark': '#8a5634', 'leaf': '#4a7a34'}),
        dict(glb=G('bookshelf'), p=[-1.25, 0.0, -3.2], yaw=0, scale=1.1, c={'wood': '#5a3620', 'books': '#8a3a2a', 'books_b': '#3a5a7a'}),
        dict(glb=G('rug'), p=[-.75, .01, -1.4], yaw=90, scale=1.0, c={'trim': '#7a2a2a', 'fabric': '#8a5444', 'fringe': '#b8a080'}),
        dict(glb=G('pirate_ship_captain_s_cabin_lantern'), p=[-.45, 1.45, -1.4], yaw=20, scale=.75, c={'wood': '#2a1a10', 'glow_light': '#c05818', 'rope': '#3a2e22'}),
        dict(glb=G('treehouse_hammock'), p=[2.056, .476, -2.723], yaw=0, scale=1.0, c={'cloth': '#9a3430', 'stripe': '#a89a7c', 'rope': '#8a7a5a', 'wood': '#6a4428'}),
        dict(glb=G('treehouse_plant'), p=[-1.05, 1.32, -3.2], yaw=0, scale=2.0, c={'pot': '#8a4a2a', 'leaf': '#4a7a34'}),
        dict(glb=G('treehouse_armchair'), p=[0.0, 0.0, -.025], yaw=0, scale=1.0, c={'wood': '#7a4a2a', 'cushion': '#7a3e30'}),
        dict(glb=G('keyboard'), p=[.05, .745, .71], yaw=180, scale=1.1, c={'plastic': '#8a857b', 'keys': '#938d82'}),
        dict(glb=G('volcano_lair_mouse'), p=[-.28, .745, .68], yaw=180, scale=.5, c={'plastic': '#8c8472', 'rubber_cable': '#1e1a16'}),
        dict(glb=G('treehouse_mic'), p=[.455, .745, .475], yaw=0, scale=1.0, c={'wood': '#7a4a2a', 'mic': '#3a3a3e', 'mesh': '#c8c8cc', 'metal': '#a0a0a4'}),
    ]
    rec = {
        'prompt': 'treehouse',
        'tags': ['treehouse', 'tree', 'house', 'wooden', 'planks', 'forest', 'hammock', 'lantern', 'ivy', 'dusk', 'cabin', 'outdoor'],
        'ref': 'res://library/refs/room_treehouse.png', 'by': 'claude',
        'sky': '#2a2038', 'ambient': '#a8846c', 'sun': [-35, 25], 'sun_strength': .5,
        'box_tex': {'floor': floor, 'walls': walls, 'trim': trim, 'tile_m': 1.2},
        'seat': [0, 0, 0],
        'cam': {'p': [0.0, 1.25, 1.32], 'look': [0.0, .93, .1], 'fov': 68},
        'items': items,
        'keyboard': [.05, .82, .63], 'mouse': [-.28, .79, .68],
        'look_chat': [1.0, 1.25, 2.0], 'look_screen': [0.0, 1.1, 2.0],
    }
    out = os.path.join(ROOT, 'library', 'pregen', 'rooms', 'treehouse.json')
    json.dump(rec, open(out, 'w', encoding='utf-8'), indent=1)
    return rec, out


def report(rec):
    sys.path.insert(0, os.path.dirname(__file__)); from room_fit_camera import project
    c = rec['cam']
    pts = {'chair_top_l': (-.21, 1.24, -.36), 'arm_r_front': (.37, .72, .3), 'kb_fl': (-.27, .77, .82), 'kb_fr': (.43, .77, .82),
           'crt_front_top': (-.33, 1.3, .92), 'mic_head': (.45, .92, .33), 'trunk_mid_r': (-1.1, 1.3, -2.2), 'shelf_tl': (-1.53, 1.32, -3.2),
           'shelf_br': (-.53, 0, -3.2), 'crate_top': (-1.25, .44, -1.55), 'lantern': (-.27, 1.9, -1.4), 'hamm_mid': (2.05, .52, -2.72),
           'post_c_top': (1.25, 2.37, -3.3), 'rail_back': (1.75, .79, -3.3), 'deck_edge': (1.0, 0, -3.4)}
    for k, (u, v) in project(c['p'], c['look'], c['fov'], pts).items(): print('%-14s u %.2f v %.2f' % (k, u, v))


if __name__ == '__main__':
    rec, out = record(); print('wrote', out); report(rec)
