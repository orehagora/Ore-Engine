# Volcano lair seat: a red padded chair in a riveted iron frame. The back frame is a square iron bar with chamfered top
# corners round a thick padded panel; a padded seat on a solid iron plinth; iron arm rests on square posts.
# Built in Ore coordinates (front = +z toward the camera) through O().
#   blender -b --factory-startup --python tools\blender\props\volcano_lair_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    iron = R.part('metal', '#4e3c36'); pad = R.part('cushion', '#8e2a22')
    zb = -0.24   # back plane
    # back frame: square bar up the sides, chamfered top corners
    iron.tube([(O(-.29, .4, zb), .045, .05), (O(-.29, 1.08, zb), .045, .05), (O(-.2, 1.2, zb), .045, .05),
               (O(.2, 1.2, zb), .045, .05), (O(.29, 1.08, zb), .045, .05), (O(.29, .4, zb), .045, .05)],
              'frame', n=4, rect=True, face=O(0, 0, 1), caps=(True, True))
    # padded back panel: chamfered outline, a puffed middle ring in front
    def outline(z, k=1.0, lift=0.0):
        return [O(-.235 * k, .47, z), O(.235 * k, .47, z), O(.235 * k, 1.07 + lift, z), O(.17 * k, 1.15 + lift, z), O(-.17 * k, 1.15 + lift, z), O(-.235 * k, 1.07 + lift, z)]
    pad.loft([outline(zb - .03), outline(zb + .05), outline(zb + .085, .9, -.02)], 'back', caps=('back_c', 'back_f'))
    # seat cushion and the iron plinth under it
    pad.box(O(-.26, .4, .27), O(.26, .51, -.21), 'seat', faces='lfrbt', top=(-.25, -.26, .25, .2))  # top rect in Blender x, y: a soft rounded-off edge
    iron.box(O(-.24, 0, .22), O(.24, .4, -.22), 'plinth', faces='lfrbt')
    # arm rests on square posts
    for s in (-1, 1):
        iron.box(O(s * .3 - .03, .4, .2), O(s * .3 + .03, .66, .14), 'arm_post', faces='lfrb')
        iron.box(O(s * .3 - .05, .64, .3), O(s * .3 + .05, .73, -.22), 'arm', faces='lfrbt')
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'metal':
                c.grad(1.08, .9)
                if name == 'frame':
                    for y in (.06, .3, .5, .7, .94): c.dot(c.fu, y, 1.4, .5, hi=1.6)
                elif name in ('arm', 'arm_c'):
                    for x in (.15, .85): c.dot(x, .5, 1.4, .5, hi=1.6)
            elif part == 'cushion':
                if name == 'back': c.grad(1.12, .82)
                elif name == 'back_f':   # the padded face: soft dome of light, darker towards the frame
                    np = c.T.np; yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                    c.mul(np.clip(1.15 - .5 * ((u - .45) ** 2 + (v - .4) ** 2) * 2.2, .7, 1.2))
                else: c.grad(1.1, .85)


prop('volcano_lair_chair', build, paint, tex=(128, 128), budget=(100, 260),
     describe='padded chair in a riveted iron frame: square iron bar round a thick padded back with chamfered top corners, padded seat on a solid iron plinth, iron arm rests on square posts',
     tags=['chair', 'seat', 'throne', 'iron', 'padded', 'armchair', 'lair', 'volcano'], mount='floor')
