# Wild west saloon room: writes the tinted plank textures and the room record library/pregen/rooms/wild_west_saloon.json.
# Run from the repo root with system Python. Positions were worked out from the reference by projecting through the
# record camera (fov 68, 120 x 82): see unproject() below.
import json, os
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..'))
SLUG = 'wild_west_saloon'
CAM = {'p': [-0.14, 1.5, 1.55], 'look': [-0.1, 0.8, -0.5], 'fov': 68.0}


def unproject(u, v, axis, val, cam=CAM, asp=120 / 82):
    """The point on the plane (axis = val) seen at picture fraction (u, v) from the record camera."""
    p = np.array(cam['p'], float); f = np.array(cam['look'], float) - p; f /= np.linalg.norm(f)
    r = np.cross(f, [0, 1, 0]); r /= np.linalg.norm(r); up = np.cross(r, f); t = np.tan(np.radians(cam['fov']) / 2)
    d = f + r * (u - .5) * 2 * t * asp + up * (.5 - v) * 2 * t
    return p + d * (val - p[axis]) / d[axis]


def textures(floor_rgb, wall_rgb):
    g = np.asarray(Image.open(os.path.join(ROOT, 'assets/textures/wood_planks.png')).convert('L')).astype(float)
    g /= g.mean()
    for name, rgb, im in (('floor', floor_rgb, g), ('wall', wall_rgb, g.T)):   # wall: planks turned upright on the back wall
        out = np.clip(im[..., None] * np.array(rgb, float), 0, 255).astype(np.uint8)
        Image.fromarray(out, 'RGB').save(os.path.join(ROOT, 'assets/textures/%s_%s.png' % (SLUG, name)))


def P(name): return 'res://assets/props/%s/%s.glb' % (name, name)


def box(p, s, c, **kw): return dict(p=p, s=s, c=c, **kw)


def record():
    W = -5.45   # back wall centre (front face -5.40)
    items = [
        # shell: floor, ceiling, back wall cut round the doorway, side walls, front wall behind the camera
        box([0.3, -0.05, -1.4], [8.8, 0.1, 8.2], '#6e4a40'),
        box([0.3, 3.35, -1.4], [8.8, 0.1, 8.2], '#2e1a12'),
        box([-1.0, 1.65, W], [6.2, 3.3, 0.1], '#644030'),
        box([4.15, 1.65, W], [0.9, 3.3, 0.1], '#644030'),
        box([2.85, 2.975, W], [1.7, 0.65, 0.1], '#5a3828'),
        box([-4.1, 1.65, -1.4], [0.1, 3.3, 8.2], '#584030'),
        box([4.65, 1.65, -1.4], [0.1, 3.3, 8.2], '#50342c'),
        box([0.3, 1.65, 2.75], [8.8, 3.3, 0.1], '#584030'),
        # ceiling beams and the post behind the seat
        box([0.75, 3.17, -1.4], [0.22, 0.26, 8.0], '#3a2216'),
        box([0.3, 3.17, -3.5], [8.6, 0.24, 0.22], '#3a2216'),
        # the street through the doorway: dust, two false fronts, dusk sky (unlit)
        box([2.85, -0.03, -7.0], [3.0, 0.06, 3.0], '#8a6060', glow=1),
        box([2.1, 1.1, -8.3], [1.4, 2.2, 0.2], '#6a5a70', glow=1),
        box([3.7, 0.9, -8.0], [1.2, 1.8, 0.2], '#5a4a62', glow=1),
        box([2.85, 2.0, -8.6], [4.0, 4.0, 0.1], '#9070b8', glow=1),
        # wall sconces and table candles
        box([1.3, 2.0, -5.36], [0.1, 0.16, 0.06], '#ff9a40', glow=1),
        box([4.25, 2.0, -5.36], [0.1, 0.16, 0.06], '#ff9a40', glow=1),
        box([3.3, 0.82, -2.6], [0.07, 0.1, 0.07], '#ffd070', glow=1),
        # desk top running under the camera
        box([-0.05, 0.71, 1.15], [2.8, 0.06, 1.3], '#6e3a24'),
        {'glb': P('wild_west_saloon_bar'), 'p': [-2.2, 0, -4.601], 'yaw': 0, 'scale': 1.0,
         'c': {'wood': '#4a2c1a', 'shade': '#2a1a12', 'glass': '#b07028', 'glass_green': '#5a8a38', 'glass_red': '#a8382a', 'metal': '#a08038', 'wood_barrel': '#8a5430'}},
        {'glb': P('wild_west_saloon_skull'), 'p': [-2.75, 2.36, -5.3], 'yaw': 0, 'scale': 1.35, 'c': {'bone': '#c8b498', 'horn': '#b8a080'}},
        {'glb': P('wild_west_saloon_doors'), 'p': [2.85, 0, -5.28], 'yaw': 0, 'scale': 1.0, 'c': {'wood': '#5a3420', 'wood_door': '#5a3622', 'curtain': '#6a1e1a'}},
        {'glb': P('picture_frame'), 'p': [-0.05, 1.45, -5.38], 'yaw': 0, 'scale': 1.7, 'c': {'wood': '#5a3a20', 'mount': '#4a3020', 'picture': '#a06a58', 'metal': '#3a3a40'}},
        {'glb': P('wild_west_saloon_lamp'), 'p': [-1.6, 1.9, -3.9], 'yaw': 0, 'scale': 1.55},
        {'glb': P('wild_west_saloon_lamp'), 'p': [3.2, 1.95, -3.3], 'yaw': 0, 'scale': 1.55},
        {'glb': P('wild_west_saloon_stool'), 'p': [-2.5, 0, -3.5], 'yaw': 0, 'scale': 1.0, 'c': {'wood': '#5a3420', 'leather': '#6a2622'}},
        {'glb': P('wild_west_saloon_stool'), 'p': [-1.2, 0, -3.5], 'yaw': 0, 'scale': 1.0, 'c': {'wood': '#5a3420', 'leather': '#6a2622'}},
        {'glb': P('wild_west_saloon_table'), 'p': [3.3, 0, -2.6], 'yaw': 0, 'scale': 1.0, 'c': {'wood': '#6a4026'}},
        # the seat and the desk set
        {'glb': P('wild_west_saloon_chair'), 'p': [0, 0, -0.05], 'yaw': 0, 'scale': 1.0, 'c': {'leather': '#3a1210', 'wood': '#6a3820', 'metal': '#b08a40'}},
        {'glb': P('wild_west_saloon_crt'), 'p': [-0.85, 0.74, 0.5], 'yaw': 60, 'scale': 1.0, 'c': {'plastic': '#635f56', 'glow_sky': '#9a70b0', 'glow_sand': '#c07a4a'}},
        {'glb': P('keyboard'), 'p': [0.0, 0.74, 0.66], 'yaw': 180, 'scale': 1.4, 'c': {'plastic': '#3a3630', 'keys': '#686458'}},
        {'glb': P('volcano_lair_mouse'), 'p': [-0.45, 0.74, 0.62], 'yaw': 180, 'scale': 2.0, 'c': {'plastic': '#635b53', 'rubber_cable': '#2a2220'}},
        {'glb': P('wild_west_saloon_mic'), 'p': [0.712, 0.74, 0.44], 'yaw': 0, 'scale': 1.0},
        {'glb': P('wild_west_saloon_braces'), 'p': [0.75, 0, -3.5], 'yaw': 0, 'scale': 1.0},
    ]
    return {
        'prompt': 'wild west saloon',
        'tags': ['wild', 'west', 'western', 'saloon', 'cowboy', 'bar', 'wooden', 'frontier', 'whiskey', 'desert'],
        'ref': 'res://library/refs/room_%s.png' % SLUG, 'by': 'claude',
        'sky': '#2a1a14', 'ambient': '#c8a088', 'sun': [-35.0, 25.0], 'sun_strength': 0.6,
        'box_tex': {'floor': 'res://assets/textures/%s_floor.png' % SLUG, 'walls': 'res://assets/textures/%s_wall.png' % SLUG, 'tile_m': 2.0},
        'seat': [0.0, 0.0, 0.0], 'cam': CAM, 'items': items,
        'keyboard': [0.0, 0.8, 0.56], 'mouse': [-0.45, 0.8, 0.54],
        'look_chat': [1.0, 1.25, 2.0], 'look_screen': [-0.75, 0.95, 0.6],
    }


if __name__ == '__main__':
    textures((70, 45, 40), (52, 33, 23))
    json.dump(record(), open(os.path.join(ROOT, 'library/pregen/rooms/%s.json' % SLUG), 'w'), indent=1)
    print('wrote', SLUG)
