# Wasp swarm: three giant wasps flying together as one enemy, at different heights and angles. Each wasp: a round
# head with big dark eyes and short feelers, a narrow thorax, a thin waist, a long pointed striped abdomen ending in a
# stinger, six thin dangling legs, and two pairs of clear veined wings (a separate part per wasp so they can buzz).
# Faces -Y; each wasp is its own part (wasp_1..3) with its wings (wings_1..3) pivoting on its back.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from mathutils import Matrix
P = RProp('wasp_swarm', 'enemy', tex=(128, 128), budget=(300, 900))
BODY, WING, EYE = '#e0b024', '#c8dce4', '#1c1610'
stripes = Sheet(grad=.25, noise=.06, round_=.3)
for k in range(4): stripes.rect(0, .38 + k * .15, 1, .45 + k * .15, -.62)
stripes.rect(0, 0, 1, .3, -.25)
SPOTS = [(Vector((0, -.05, .55)), 1.0, 0), (Vector((.42, .25, 1.0)), .85, 25), (Vector((-.4, .15, .82)), .9, -20)]
for i, (O, k, yaw) in enumerate(SPOTS, 1):
    R = Matrix.Rotation(math.radians(yaw), 3, 'Z')
    T = lambda x, y, z: O + R @ (Vector((x, y, z)) * k)
    w = P.part('wasp_%d' % i, stripes, BODY, pivot=T(0, 0, 0), island=(40, 40), share=('wasp_1' if i > 1 else None))
    P.tints['wasp_%d' % i] = BODY
    tube(w, [(T(0, .02, 0), 0), (T(0, -.02, .0), .045, .045), (T(0, -.08, .005), .05, .05), (T(0, -.13, .0), .035), (T(0, -.14, 0), 0)], n=6, up=R @ Vector((0, 0, 1)))   # thorax + neck
    tube(w, [(T(0, -.135, .0), .045), (T(0, -.18, -.005), .05, .05), (T(0, -.215, -.015), .03), (T(0, -.22, -.02), 0)], n=6, up=R @ Vector((0, 0, 1)))   # head
    tube(w, [(T(0, .03, 0), .015), (T(0, .07, -.01), .055, .05), (T(0, .17, -.04), .065, .06), (T(0, .28, -.08), .04, .04), (T(0, .34, -.11), .012), (T(0, .38, -.13), 0)], n=6, up=R @ Vector((0, 0, 1)))   # abdomen + stinger
    for sg in (-1, 1):
        tube(w, [(T(sg * .02, -.2, .02), .006), (T(sg * .05, -.26, .07), .005), (T(sg * .07, -.28, .08), 0)], n=3)   # feelers
        for y in (-.1, -.06, -.02):   # dangling legs
            tube(w, [(T(sg * .03, y, -.03), .008), (T(sg * .07, y - .01, -.08), .006), (T(sg * .06, y + .02, -.16), 0)], n=3)
    ey = P.part('eyes_%d' % i, Sheet(grad=.4, noise=.05).ell(.2, .5, .5, .85, .4), EYE, parent='wasp_%d' % i, pivot=T(0, -.18, 0), island=(8, 8), share=('eyes_1' if i > 1 else None))
    P.tints['eyes_%d' % i] = EYE
    for sg in (-1, 1): ball(ey, T(sg * .033, -.19, .005), .022, .026, .03, n=5, rows=3)
    wg = P.part('wings_%d' % i, Sheet(grad=.3, noise=.05).line(.1, .1, .9, .6, -.25, 1).line(.1, .1, .7, .9, -.25, 1).outline(.05, .05, .95, .95, -.2, 1), WING, parent='wasp_%d' % i, pivot=T(0, -.06, .05),
                island=(24, 20), share=('wings_1' if i > 1 else None))
    P.tints['wings_%d' % i] = WING
    for sg in (-1, 1):
        for (a, l, wd) in ((15, .3, .08), (40, .2, .06)):   # fore and hind wing, both faces
            b_ = T(sg * .03, -.06 + (a - 15) * .002, .05); d_ = R @ Vector((sg * math.cos(math.radians(a)), math.sin(math.radians(a)), .25)).normalized()
            blade(wg, b_, b_ + d_ * l * k, wd * k, facing=R @ Vector((0, 0, 1))); blade(wg, b_ + d_ * l * k, b_, wd * k, facing=R @ Vector((0, 0, 1)))
shift(P, (0, -.08, 0))
P.finish(describe='wasp swarm, three giant wasps flying together at different heights, each with a round head and big dark eyes, short feelers, narrow thorax, long pointed striped abdomen with a stinger, thin dangling legs and two pairs of clear wings',
         tags=['wasp', 'wasps', 'swarm', 'hornet', 'bee', 'insect', 'bug', 'flying', 'group', 'forest', 'garden', 'jungle', 'cave', 'monster', 'enemy'], solid=[1.2, 1.1, .8],
         made_for='forest, garden and jungle levels: a buzzing flying swarm', rig='rigid_parts')
