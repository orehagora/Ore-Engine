# Treehouse trunk: the thick tree the treehouse is built round, standing at the back left of the room. A flared root
# foot, a massive slightly leaning trunk that widens again where it meets the plank roof, two boughs splitting off
# under the roof, and big pointed ivy leaves hanging down its front. Built in Ore room coordinates through O().
#   blender -b --factory-startup --python tools\blender\props\treehouse_trunk.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, jring, leafcard, placement, prop

CX, CZ = -2.0, -1.7
RC.LIGHT = (.65, -.5, .55)   # painted light from the front RIGHT: the trunk's lit side faces the room   # trunk centre on the deck (Ore)


def build(R):
    from mathutils import Vector
    import random
    bark = R.part('bark', '#bcbcbc', mat='wood'); leaf = R.part('leaf', '#bcbcbc')
    # trunk: jittered 8-sided rings, leaning a little to the right as it rises
    prof = [(0.0, .95, 0), (.25, .74, .02), (.7, .63, .05), (1.4, .6, .1), (2.0, .63, .14), (2.5, .8, .18)]
    rings = [jring(O(CX + lean, y, CZ), r, r * .95, n=10, seed=11 + i, amp=.1 if i else .2) for i, (y, r, lean) in enumerate(prof)]
    bark.loft(rings, 'trunk', caps=(False, False), grain='v')
    # boughs splitting off under the roof: one to the right toward the back wall, one to the left
    bark.tube([(O(CX + .35, 1.75, CZ - .05), .32, .3), (O(CX + .95, 2.2, CZ - .35), .25, .22), (O(CX + 1.55, 2.5, CZ - .6), .2, .18)],
              'bough_r', n=6, caps=(False, False), grain='h')
    bark.tube([(O(CX - .25, 1.95, CZ + .1), .24, .22), (O(CX - .7, 2.5, CZ + .3), .18, .16)], 'bough_l', n=6, caps=(False, False), grain='h')
    # ivy: big pointed leaves hanging down the front of the trunk (facing the facecam), in two strands
    cam = Vector(O(0, 1.25, 1.32)); rnd = random.Random(5)
    for strand, (ax, y0, y1, k) in enumerate(((.38, 2.2, .75, 9), (-.25, 2.1, 1.25, 6))):
        for j in range(k):
            y = y0 - (y0 - y1) * j / max(k - 1, 1); side = 1 if j % 2 else -1
            a = math.atan2(1.32 - CZ, 0 - CX) + ax * (1 + .15 * side)   # angle round the trunk toward the camera
            r = .65 + (.05 if y > 1.9 else 0)
            base = Vector(O(CX + math.cos(a) * r, y, CZ + math.sin(a) * r))
            out = (cam - base).normalized()
            tip = base + Vector(O(0, -.22, 0)) - Vector(O(0, 0, 0)) + Vector((side * .1, 0, 0))
            leafcard(leaf, base, tip, .24 + rnd.uniform(-.02, .03), 'ivy', out=tuple(out), bend=.02)
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'bark':
                np = T.np; rs = np.random.RandomState(7)
                a = c.a; m = a.mean(); a[...] = m + (a - m) * 2.2          # strong round light and shade (painted from the normals)
                for k in range(22):   # wavy bark furrows, broken: never straight plank lines
                    x = rs.rand(); y0 = rs.uniform(0, .6); y1 = min(1, y0 + rs.uniform(.15, .4)); dx = rs.uniform(-.04, .04)
                    c.line(x, y0, (x + dx) % 1, (y0 + y1) / 2, .55); c.line((x + dx) % 1, (y0 + y1) / 2, x, y1, .55)
                c.grad(1.18, .62)                                           # lit high up, dark at the roots
            elif part == 'leaf':
                c.line(.5, 0, .5, 1, .72)   # midrib
                c.grad(1.1, .85)


prop('treehouse_trunk', build, paint, tex=(128, 128), budget=(80, 320),
     describe='massive tree trunk with a flared root foot, leaning slightly, widening again at the top where two boughs split off under a roof, big pointed ivy leaves hanging down its front',
     tags=['tree', 'trunk', 'bark', 'ivy', 'treehouse', 'forest', 'pillar', 'roots'], mount='floor')
