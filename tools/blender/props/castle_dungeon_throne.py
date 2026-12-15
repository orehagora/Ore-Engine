# Castle dungeon throne (the sitter faces -Y): square wooden back posts rising to pyramid finials, a tall padded back
# with a rounded top inside a gold rim, the room's eagle emblem 1.4 cm proud of the pad, flat wooden arms on square
# front legs, a boxed seat apron and a thick red seat cushion. Seat top about 0.52 m.
#   blender -b --factory-startup --python tools\blender\props\castle_dungeon_throne.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _castle_dungeon_common import *

X = .34   # post centre lines


def build(R):
    w = R.part('wood', '#7a4a26')
    for k, s in enumerate((-1, 1)):
        beam(w, (s * X, .25, 0), (s * X, .25, 1.36), .1, .1, 'post', 11 + k, stations=2, corners=4, caps=(False, False))
        c = Vector((s * X, .25, 1.36))   # pyramid finial on a small collar
        w.loft([rect(c.x - .065, c.y - .065, c.x + .065, c.y + .065, 1.36), rect(c.x - .065, c.y - .065, c.x + .065, c.y + .065, 1.40), [c + Vector((0, 0, .58 - .36 + .0))]], 'finial', caps=(True, False))
        beam(w, (s * X, -.28, 0), (s * X, -.28, .62), .085, .085, 'leg', 21 + k, stations=2, corners=4, caps=(False, False))
        w.box((s * X - .06, -.40, .62), (s * X + .06, .30, .68), 'arm')
    w.box((-X, -.30, .30), (X, .25, .42), 'apron', faces='lfrb')   # seat box between the legs

    c = R.part('cushion', '#8a1c22')
    sec = pillow(.56, .10)
    c.loft([contour((x, -.03, .47), [(a * k, b * k) for a, b in sec], 'x') for x, k in ((-.30, .85), (-.28, 1), (.28, 1), (.30, .85))], 'seat')
    arch = [(-.25, .52), (.25, .52), (.25, 1.08), (.2, 1.18), (.11, 1.24), (0, 1.26), (-.11, 1.24), (-.2, 1.18), (-.25, 1.08)]
    slab(c, [(x * .9, .52 + (z - .52) * .96) for x, z in arch], .2, .25, 'back')   # the red pad, inset in the gold rim

    g = R.part('gold', '#c08a38')
    slab(g, [(x * 1.1, z + (.0 if z < .6 else .035)) for x, z in arch], .215, .27, 'rim', caps=(True, False))
    emblem(g, 0, .86, .2, .186)


def paint(T):
    for n in ('post', 'leg', 'arm', 'apron', 'finial'):
        if T.has('wood', n):
            p = T('wood', n)
            for x in (.2, .45, .7, .9): p.vline(x, .84)
    for n in ('seat', 'back'):
        q = T('cushion', n); q.mat('fabric', seed=4 + len(n), level=1.0); q.grad(1.08, .86)
    T('gold', 'emblem').grad(1.12, .9)


prop('castle_dungeon_throne', build, paint, tex=(128, 128), budget=(120, 420),
     describe='wooden throne, square back posts rising to pyramid finials, tall padded back with a rounded top inside a rim, an eagle emblem on the back, flat arms on square front legs, boxed seat with a thick cushion',
     tags=['chair', 'throne', 'wooden chair', 'castle', 'dungeon', 'medieval', 'royal', 'seat', 'streamer', 'desk'])
made_for('castle_dungeon_throne', 'castle dungeon streaming room')
