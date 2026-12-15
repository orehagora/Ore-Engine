# Haunted attic seat: a dark-red padded office armchair. A tall thick padded back with chamfered top corners and a
# headrest seam, a thick padded seat, dark arm pads on square posts, a short column and a square foot (behind the desk).
# Built in Ore coordinates (front = +z toward the camera) through O().
#   blender -b --factory-startup --python tools\blender\props\haunted_attic_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    pad = R.part('cushion', '#8a2e2a'); arm = R.part('wood', '#2a2226'); base = R.part('metal', '#2a2a2e')
    # padded back: reclined a little, widest across the middle, chamfered top corners, a puffed front ring
    def outline(z, k=1.0, inset=0.0):   # tall rounded back: straight sides, a round top
        tilt = lambda y: z - (y - .55) * .1
        pts = [(-.32, .55 + inset), (.32, .55 + inset), (.35, .95), (.33, 1.15 - inset), (.25, 1.29 - inset), (.1, 1.35 - inset),
               (-.1, 1.35 - inset), (-.25, 1.29 - inset), (-.33, 1.15 - inset), (-.35, .95)]
        return [O(x * k, y, tilt(y)) for x, y in pts]
    pad.loft([outline(-.36), outline(-.22), outline(-.18, .9, .03)], 'back', caps=('back_c', 'back_f'))
    # headrest bulge across the top of the face
    def head(z, k):
        tilt = lambda y: z - (y - .55) * .1
        return [O(x * k, y, tilt(y)) for x, y in ((-.22, 1.08), (.22, 1.08), (.24, 1.2), (.15, 1.29), (-.15, 1.29), (-.24, 1.2))]
    pad.loft([head(-.2, 1.0), head(-.12, .9)], 'head', caps=(False, 'head_f'))
    # seat cushion: soft rounded top edge
    pad.box(O(-.31, .4, .26), O(.31, .55, -.26), 'seat', faces='lfrbt', top=(-.29, -.24, .29, .24))
    # arm pads on square posts
    for s in (-1, 1):
        arm.box(O(s * .37 - .025, .45, .14), O(s * .37 + .025, .66, .09), 'arm_post', faces='lfrb')
        arm.box(O(s * .37 - .025, .45, -.16), O(s * .37 + .025, .66, -.21), 'arm_post', faces='lfrb')
        arm.box(O(s * .37 - .05, .66, .22), O(s * .37 + .05, .73, -.24), 'arm', faces='lfrbt')
    # column and a square foot (only the streamer's legs see it)
    base.box(O(-.04, .1, .04), O(.04, .4, -.04), 'column', faces='lfrb')
    base.box(O(-.3, 0, .3), O(.3, .1, -.3), 'foot', faces='lfrbt', top=(-.06, -.06, .06, .06))
    placement(R)


def paint(T):
    np = T.np
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'cushion':
                if name == 'back_f':   # padded face: a soft dome of light, the headrest seam across near the top
                    yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                    c.mul(np.clip(1.15 - .5 * ((u - .45) ** 2 + (v - .55) ** 2) * 2.2, .7, 1.2))
                    c.hline(.3, .55, hi=1.15, px=2); c.hline(.62, .65, hi=1.12)   # padded panels
                    c.vline(.33, .7, y0=.3, y1=1); c.vline(.67, .7, y0=.3, y1=1)
                elif name == 'head_f': c.mul(1.1); c.frame(0, 0, 1, 1, m=.7, hi=1.1)
                elif name == 'seat_c': c.mul(1.05); c.frame(.06, .06, .94, .94, m=.8, hi=1.08)
                else: c.grad(1.1, .82)
            elif part == 'wood': c.grad(1.12, .85)
            else: c.grad(1.05, .9)


prop('haunted_attic_chair', build, paint, tex=(128, 128), budget=(60, 200),
     describe='padded office armchair: tall thick padded back with chamfered top corners and a headrest seam, thick padded seat, dark arm pads on square posts, short column on a square foot',
     tags=['chair', 'seat', 'office', 'armchair', 'padded', 'gaming', 'attic'], mount='floor')
