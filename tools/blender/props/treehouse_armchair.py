# Treehouse armchair: a chunky wooden armchair with plaid cushions. Thick square front and back posts, broad flat arm
# boards running past the front posts, a plank apron under the seat, a thick plaid seat cushion and a tall plaid back
# cushion with cut top corners, leaning back a little. Built in Ore coordinates (front = +z) through O().
#   blender -b --factory-startup --python tools\blender\props\treehouse_armchair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    wood = R.part('wood', '#bcbcbc'); pad = R.part('cushion', '#bcbcbc')
    AX = .4   # arm centre line
    for s in (-1, 1):
        wood.box(O(s * AX - .05, 0, .28), O(s * AX + .05, .74, .18), 'post_f', faces='lfrb')           # front post
        wood.box(O(s * AX - .05, 0, -.18), O(s * AX + .05, .74, -.28), 'post_b', faces='lfrb')         # back post
        wood.box(O(s * AX - .08, .74, .36), O(s * AX + .08, .84, -.3), 'arm', faces='lfrbtu')        # broad arm board
    wood.box(O(-.37, .28, .24), O(.37, .4, -.24), 'apron', faces='lfrb')                                # seat frame
    pad.box(O(-.33, .4, .27), O(.33, .53, -.22), 'seat', faces='lfrbt', top=(-.32, -.25, .32, .2))    # thick seat cushion
    # tall back cushion, cut top corners, leaning back: three outlines from back to front
    def outline(z, lean, k=1.0, lift=0.0):
        return [O(-.29 * k, .5, z), O(.29 * k, .5, z), O(.29 * k, 1.12 + lift, z - lean), O(.21 * k, 1.24 + lift, z - lean * 1.1),
                O(-.21 * k, 1.24 + lift, z - lean * 1.1), O(-.29 * k, 1.12 + lift, z - lean)]
    pad.loft([outline(-.3, .1), outline(-.18, .1), outline(-.13, .1, .93, -.02)], 'back', caps=('back_c', 'back_f'))
    placement(R)


def plaid(c, n=5, m=.72, line=1.18):
    """Tartan check: broad dark bands both ways (darker where they cross) and thin light lines between."""
    for i in range(n):
        a = (i + .15) / n; b = a + .4 / n
        c.rect(a, 0, b, 1, m); c.rect(0, a, 1, b, m)
        c.vline(min(a + .7 / n, .999), line); c.hline(min(a + .7 / n, .999), line)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'cushion':
                plaid(c, 6 if name in ('back_f', 'back') else 4)
                if name == 'back_f':
                    np = T.np; yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                    c.mul(np.clip(1.12 - .45 * ((u - .45) ** 2 + (v - .4) ** 2) * 2.2, .75, 1.15))
            else:
                c.grad(1.08, .86)


prop('treehouse_armchair', build, paint, tex=(128, 128), budget=(80, 260),
     describe='chunky wooden armchair: thick square posts, broad flat arm boards, plank seat apron, thick seat cushion and a tall leaning back cushion with cut top corners, plaid upholstery',
     tags=['chair', 'armchair', 'seat', 'wooden', 'plaid', 'cushion', 'cabin', 'treehouse', 'rustic'], mount='floor')
