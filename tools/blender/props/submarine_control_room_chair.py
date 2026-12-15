# Submarine operator's chair: a padded leather seat on a single steel pedestal with a round foot, a tall padded back
# with chamfered corners leaning back a little, a separate wider headrest block on top, and padded arm rests on square
# steel posts. Seat top at 0.5 m, built at the size the room needs (never scaled up). Front = +z (built through O()).
#   blender -b --factory-startup --python tools\blender\props\submarine_control_room_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    st = R.part('metal', '#8a8a84'); pad = R.part('leather', '#7a3424'); arm = R.part('leather_arm', '#5a2418')
    # pedestal: round foot, column, a spider plate under the seat
    st.tube([(O(0, 0, 0), .27, .27), (O(0, .04, 0), .25, .25), (O(0, .06, 0), .07, .07), (O(0, .34, 0), .055, .055), (O(0, .38, 0), .16, .14)],
            'pedestal', n=6, caps=(False, True))
    # seat cushion with a rounded-off top edge
    pad.loft([rect(-.28, -.27, .28, .24, .38), rect(-.28, -.28, .28, .24, .47), rect(-.25, -.25, .25, .21, .5)], 'seat', caps=(True, 'seat_t'), colnames=None)

    # back: chamfered outline lofted front to back, leaning back 6 cm over its height
    def back(z, k=1.0, y0=.54, y1=1.1):
        lean = lambda y: -(y - .54) * .11
        return [O(-.25 * k, y0, z + lean(y0)), O(.25 * k, y0, z + lean(y0)), O(.27 * k, y1 - .1, z + lean(y1 - .1)), O(.22 * k, y1, z + lean(y1)),
                O(-.22 * k, y1, z + lean(y1)), O(-.27 * k, y1 - .1, z + lean(y1 - .1))]
    pad.loft([back(-.3), back(-.2), back(-.17, .93)], 'back', caps=('back_c', 'back_f'))
    # headrest: wider padded block resting on the back
    pad.loft([back(-.32, .95, 1.1, 1.32), back(-.2, .95, 1.1, 1.32), back(-.18, .86, 1.1, 1.32)], 'head', caps=('head_c', 'head_f'))
    # back support bar from the pedestal plate up behind the back
    st.box(O(-.05, .36, -.2), O(.05, .66, -.3), 'strut', faces='lfrb')
    # arm rests on square posts with an L bracket under the seat
    for s in (-1, 1):
        st.box(O(s * .38 - .025, .4, .16), O(s * .38 + .025, .64, .1), 'post', faces='lfrb')
        st.box(O(s * .27, .4, .16), O(s * .38, .44, .1), 'bracket', faces='frbt')
        arm.box(O(s * .38 - .055, .64, .25), O(s * .38 + .055, .72, -.18), 'arm', faces='lfrbt', top=None)
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'leather':
                if name in ('back_f', 'head_f', 'seat_t'):   # padded face: soft dome of light, darker towards the edges, a seam
                    np = c.T.np; yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                    c.mul(np.clip(1.15 - 1.1 * ((u - .45) ** 2 + (v - .4) ** 2), .7, 1.2))
                    if name == 'back_f': c.vline(.32, .8); c.vline(.68, .8)
                else: c.grad(1.1, .82)
            else: c.grad(1.08, .86)


prop('submarine_control_room_chair', build, paint, tex=(128, 128), budget=(100, 220),
     describe="operator's chair: padded leather seat on a single pedestal with a round foot, tall padded back with chamfered corners, a separate wider headrest block, padded arm rests on square steel posts",
     tags=['chair', 'seat', 'operator', 'pedestal', 'leather', 'armchair', 'submarine', 'captain'], mount='floor')
