# Castle dungeon wall banner: a long cloth with a swallowtail foot hanging from a wooden pole with end knobs,
# a gold rim showing round the cloth, the room's eagle emblem proud of the cloth.
# Wall piece: origin at the footprint centre, bottom at 0 (place it by its bottom edge), front -Y.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_banner.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

W, H, N = .34, 1.36, .26   # half width, cloth height, notch height


def build(R):
    c = R.part('cloth', '#8a1c22'); g = R.part('gold', '#c08a38'); w = R.part('wood', '#5a3a20')
    for s in (-1, 1):   # two convex halves meet at the centre line
        half = [(0, N), (0, H), (s * W, H), (s * W, 0)]
        slab(c, half if s > 0 else half[::-1], 0, .02, 'cloth')
        rim = [(0, N - .045), (0, H - .006), (s * (W + .03), H - .006), (s * (W + .03), -.05)]
        slab(g, rim if s > 0 else rim[::-1], .012, .026, 'rim', caps=(True, False))
    emblem(g, 0, H * .6, .22, -.012)
    w.tube([((-W - .09, .01, H + .02), .022, .022), ((W + .09, .01, H + .02), .022, .022)], 'pole', n=6)
    for s in (-1, 1):
        w.loft([ring((s * (W + .09), .01, H + .02), .04, .04, 4, t=(1, 0, 0)), ring((s * (W + .14), .01, H + .02), .04, .04, 4, t=(1, 0, 0)), [Vector((s * (W + .17), .01, H + .02))]], 'knob', caps=(True, False))


def paint(T):
    q = T('cloth', 'cloth'); q.mat('cloth', seed=3, level=1.0); q.grad(1.06, .88)
    T('gold', 'emblem').grad(1.12, .9)
    p = T('wood', 'pole')
    for x in (.3, .7): p.vline(x, .85)


prop('castle_dungeon_banner', build, paint, tex=(128, 128), budget=(60, 260), mount='wall',
     describe='hanging wall banner, long cloth with a swallowtail foot and a rim, eagle emblem on the cloth, wooden pole with end knobs',
     tags=['banner', 'flag', 'tapestry', 'heraldry', 'castle', 'dungeon', 'medieval', 'wall hanging'])
made_for('castle_dungeon_banner', 'castle dungeon streaming room')
