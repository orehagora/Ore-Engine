# Forest treehouse room: the tree stump with pale purple crystals (the bedside-table role of room_forest.png).
# A wide stump with five root flares and a flat sawn top, a cluster of five leaning crystal prisms on the top and an
# ivy runner hanging over the front edge.
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_common import *

ROOTS = 5


def stump_ring(z, r, root, rnd, n=15):
    """Uneven contour: every third corner of n is a root flare pushed out by `root`."""
    out = []
    for k in range(n):
        a = 2 * math.pi * k / n + .2; rr = r * (1 + rnd.uniform(-.05, .05)) + (root if k % 3 == 0 else 0)
        out.append(Vector((math.cos(a) * rr, math.sin(a) * rr, z + (rnd.uniform(-.01, .01) if z > 0 else 0))))
    return out


def build(R):
    rnd = random.Random(11)
    b = R.part('bark', '#5e4028'); w = R.part('wood', '#9a7448')
    rings = [stump_ring(0, .29, .2, rnd), stump_ring(.08, .28, .08, rnd), stump_ring(.24, .26, .02, rnd), stump_ring(.52, .25, 0, rnd)]
    b.loft(rings, 'trunk', caps=(False, False))
    top = [Vector((q.x * .93, q.y * .93, .53)) for q in rings[-1]]
    b.loft([rings[-1], top], 'rim', caps=(False, False))   # the bark lip standing round the cut
    w.poly(top, 'cut', out=(0, 0, 1))
    c = R.part('crystal', '#a898e2')
    for (x, y), (dx, dy), r, L in (((-.02, .04), (.05, 0), .07, .34), ((-.12, .0), (-.55, -.15), .055, .24), ((.08, .07), (.5, .15), .055, .26),
                                   ((-.03, -.08), (-.15, -.6), .05, .19), ((.09, -.05), (.6, -.45), .045, .16)):
        prism(c, (x, y, .53), (dx, dy, 1), r, L, rnd, 'cr', n=5)
    lf = R.part('leaf', '#3e6e26')
    # an ivy runner: a thin stem over the front-right edge and down the bark, with leaves along it
    path = [Vector(p) for p in ((.05, -.12, .54), (.13, -.2, .53), (.17, -.25, .42), (.16, -.28, .28), (.2, -.31, .14), (.24, -.34, .04))]
    lf.loft([ucontour(p, .012, .012, 4, rnd, .1, t=(path[min(i + 1, 5)] - path[max(i - 1, 0)])) for i, p in enumerate(path)], 'stem', caps=(False, False))
    for p, d in ((path[1], (-.6, -.3, -.5)), (path[2], (.8, 0, -.5)), (path[3], (-.8, 0, -.4)), (path[4], (.8, 0, -.6)), (path[5], (-.7, 0, -.3)), (path[0], (-.7, -.3, .1))):
        leaf(lf, p + Vector((0, -.02, 0)), d, .13, .11, 'lf', lift=0, face=(p.x * 2, -1, .3))


def paint(T):
    cut = T('wood', 'cut')
    for k, r in enumerate((3, 6, 9, 12, 15, 18)): cut.ring(.5, .5, r * cut.w / 40, m=.86 if k % 2 else .8, t=1.2)
    cut.line(.5, .5, .85, .35, .82)
    tr = T('bark', 'trunk')
    for i in range(22): tr.vline(i / 22 + .01, .72 + .1 * (i % 3) / 2, 0, 1)   # bark furrows running up the stump
    T('bark', 'rim').mul(.92)
    T('crystal', 'cr').grad(1.2, .78)


prop('forest_stump_crystals', build, paint, tex=(128, 128), budget=(60, 330),
     describe='tree stump with flared roots, flat sawn top with growth rings, a cluster of five leaning crystal prisms on top, an ivy runner hanging down the front',
     tags=['stump', 'tree stump', 'crystal', 'crystals', 'ivy', 'forest', 'treehouse', 'side table', 'nature'])

if IN_BLENDER:  # this prop belongs to the forest room, not the template
    f = os.path.join(PROJ, 'assets', 'props', 'forest_stump_crystals', 'forest_stump_crystals.json'); d = json.load(open(f)); d['made_for'] = 'forest treehouse room'
    json.dump(d, open(f, 'w'), indent=1)
