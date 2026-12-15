# Forest treehouse room: the ivy / leafy growth of room_forest.png on the floor. A short broken branch stub leaning
# out of a moss mound, ivy climbing it, and big pointed ivy leaves fanning out on arching stems.
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_common import *


def build(R):
    rnd = random.Random(31)
    m = R.part('moss', '#3e5a22', mat='leaf')
    m.loft([ucontour((0, 0, 0), .36, .32, 8, rnd, .15), ucontour((0, 0, .07), .24, .2, 8, rnd, .15), ucontour((.02, 0, .12), .1, .09, 8, rnd, .1)], 'mound', caps=(False, True))
    b = R.part('bark', '#5e4028', mat='wood')
    spine = [Vector(p) for p in ((0, .02, .02), (.02, .03, .25), (.06, .04, .45), (.1, .05, .58))]
    rad = (.085, .07, .06, .05)
    rings = [ucontour(p, r, r, 6, rnd, .12, t=(spine[min(i + 1, 3)] - spine[max(i - 1, 0)])) for i, (p, r) in enumerate(zip(spine, rad))]
    rings[-1] = [q + Vector((0, 0, rnd.uniform(-.05, .04))) for q in rings[-1]]   # a jagged broken top
    b.loft(rings, 'stub', caps=(False, True))
    lf = R.part('leaf', '#3e6e26')
    # leaves climbing the stub, facing out of the bark
    for z, a in ((.12, -1.9), (.24, -.9), (.34, -2.6), (.44, -1.4), (.54, -2.2)):
        c = spine[0].lerp(spine[-1], z / .58); o = Vector((math.cos(a), math.sin(a), 0))
        leaf(lf, c + o * .07, o * .5 + Vector((0, 0, .6)), .19, .17, 'climb', lift=0, face=o)
    # big leaves fanning out from the mound on arching stems
    s = R.part('stem', '#4a6a2a', mat='leaf')
    for k in range(9):
        a = 2 * math.pi * (k + rnd.uniform(-.2, .2)) / 9 - 1.6; o = Vector((math.cos(a), math.sin(a), 0)); h = rnd.uniform(.2, .42)
        p0 = Vector((0, 0, .08)) + o * .08; p1 = p0 + o * .14 + Vector((0, 0, h)); p2 = p1 + o * .1 + Vector((0, 0, -.02))
        s.loft([ucontour(p, .01, .01, 3, rnd, .1, t=(p2 - p0)) for p in (p0, p1, p2)], 'st', caps=(False, False))
        leaf(lf, p2, o + Vector((0, 0, .1)), .25, .22, 'fan', lift=.25, tip_drop=.6)


def paint(T):
    T('bark', 'stub').stripes(7, .8, vertical=True, duty=.2)
    T('moss', 'mound').mul(.95)


prop('forest_ivy_clump', build, paint, tex=(128, 128), budget=(100, 330),
     describe='leafy ivy growth, a short broken branch stub with ivy climbing it on a low moss mound, big pointed leaves fanning out on arching stems',
     tags=['ivy', 'plant', 'leaves', 'vine', 'fern', 'undergrowth', 'forest', 'treehouse', 'nature'])

if IN_BLENDER:  # this prop belongs to the forest room, not the template
    f = os.path.join(PROJ, 'assets', 'props', 'forest_ivy_clump', 'forest_ivy_clump.json'); d = json.load(open(f)); d['made_for'] = 'forest treehouse room'
    json.dump(d, open(f, 'w'), indent=1)
