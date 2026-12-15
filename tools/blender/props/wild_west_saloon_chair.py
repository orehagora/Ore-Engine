# Wild west saloon seat: a tall studded leather armchair. A thick padded back that flares a little to rounded top corners,
# a brass stud band round its front edge, a padded leather seat on a wooden apron, broad flat wooden arms on square
# front posts, square wooden legs. Built in Ore coordinates (front = +z toward the camera) through O().
#   blender -b --factory-startup --python tools\blender\props\wild_west_saloon_chair.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop

OUT = [(-.27, .42), (.27, .42), (.29, .99), (.25, 1.065), (.12, 1.1), (-.12, 1.1), (-.25, 1.065), (-.29, .99)]


def build(R):
    lea = R.part('leather', '#4a1614'); wood = R.part('wood', '#7a4428'); brass = R.part('metal', '#b08a40')
    def ring(z, k=1.0, dy=0.0): return [O(x * k, .42 + (y - .42) * k + dy, z) for x, y in OUT]
    # padded back: flat back face, the stud edge plane, a puffed front pulled in a little
    lea.loft([ring(-.31), ring(-.2), ring(-.15, .9, .03)], 'back', caps=('back_b', 'back_f'))
    # brass stud band round the front edge (open at the bottom)
    path = [ring(-.195)[i] for i in (0, 7, 6, 5, 4, 3, 2, 1)]
    brass.tube([(p, .014, .014) for p in path], 'studs', n=3, caps=(False, False))
    # seat cushion with a softened top, on a wooden apron
    lea.box(O(-.27, .4, .27), O(.27, .53, -.2), 'seat', faces='lfrbt', top=(-.255, -.255, .255, .19))
    wood.box(O(-.3, .3, .29), O(.3, .4, -.25), 'apron', faces='lfrb')
    # legs: back pair square under the back, front pair rising to the arms
    for s in (-1, 1):
        wood.box(O(s * .27 - .03, 0, -.22), O(s * .27 + .03, .3, -.28), 'leg', faces='lfrb')
        wood.box(O(s * .35 - .03, 0, .27), O(s * .35 + .03, .63, .21), 'post', faces='lfrb')
        wood.box(O(s * .36 - .06, .62, .33), O(s * .36 + .06, .7, -.26), 'arm', faces='lfrbt', top=(s * .36 - .055, -.32, s * .36 + .055, .25))
        wood.box(O(s * .31 - .02, .4, -.2), O(s * .31 + .02, .63, -.25), 'arm_back', faces='lfrb')
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'leather':
                if name == 'back_f':   # tufted padded face: a soft dome of light, diamond tuft dots
                    np = T.np; yy, xx = np.mgrid[0:c.h, 0:c.w]; u = xx / max(c.w - 1, 1); v = yy / max(c.h - 1, 1)
                    c.mul(np.clip(1.18 - .55 * ((u - .45) ** 2 + (v - .4) ** 2) * 2.2, .7, 1.25))
                    for k in range(14): c.dot((k + .5) / 14, .04, 1.3, 1.9)   # brass stud row along the top edge
                    for k in range(1, 9): c.dot(.02, k / 9, 1.2, 1.8); c.dot(.98, k / 9, 1.2, 1.8)
                    for j in range(4):
                        for i in range(3):
                            c.dot((i + .5 + .5 * (j % 2)) / 3.5, .15 + j * .22, 1.2, .72)
                elif name == 'seat_c': c.grad(1.12, .9)
                else: c.grad(1.08, .82)
            elif part == 'metal':
                c.grad(1.1, .9)
                for k in range(24): c.dot((k + .5) / 24, .5, 1.3, .55, hi=1.5)   # round stud heads
            elif part == 'wood':
                c.grad(1.1, .85)


prop('wild_west_saloon_chair', build, paint, tex=(128, 128), budget=(100, 240),
     describe='tall studded leather armchair: thick padded back flaring to rounded top corners, a stud band round its front edge, padded seat on a wooden apron, broad flat wooden arms on square front posts, square legs',
     tags=['chair', 'armchair', 'leather', 'studded', 'saloon', 'western', 'wood'], mount='floor')
