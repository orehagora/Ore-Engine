# Sand worm (head rising): the front of a huge ringed worm bursting up out of a heaped ring of sand and curving
# forward, the thick body made of fat ridged segments, an armoured wedge-shaped head plate ending in a hooked beak,
# two curved hooked mandibles at the sides, a row of three small glowing eyes along each side of the head.
# Not the round petal-mouthed kind: this one has a beaked armoured head. Body, head and mandibles pivot at joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('sand_worm', 'enemy', tex=(128, 128), budget=(300, 900))
FLESH, PLATE, SAND = '#b88a64', '#5a4632', '#d8c08a'
sd = P.part('sand', Sheet(grad=.3, noise=.16, round_=.1).line(0, .5, 1, .45, -.12, 1).line(0, .75, 1, .8, -.12, 1), SAND, pivot=(0, 0, 0), island=(56, 24))
rnd = random.Random(5)
lathe(sd, [(0, .95, .95), (.1, .82, .82), (.2, .62, .62), (.22, .5, .5), (.15, .4, .4)], n=12, mul=lambda j: [1 + rnd.uniform(-.1, .1) for _ in range(12)])
segs = Sheet(grad=0, noise=.08, round_=.3)
for k in range(1, 9): segs.line(0, k / 9, 1, k / 9, -.45, 2)
b = P.part('body', segs, FLESH, parent='sand', pivot=(0, 0, .1), island=(56, 60))
path = []
for k in range(10):
    t = k / 9; c = Vector((0, -.62 * t ** 1.8, .1 + 1.45 * t - .1 * t ** 3)); r = .4 - .1 * t
    path.append((c, r * (1.06 if k % 2 else .97), r * (1.06 if k % 2 else .97)))
tube(b, path, n=10, up=(0, -1, 0))
HP = path[-1][0]
h = P.part('head', Sheet(grad=.35, noise=.08, round_=.25).line(.5, 0, .5, 1, -.25, 1).line(0, .4, 1, .4, -.3, 1.5).line(0, .7, 1, .7, -.3, 1.5), PLATE, parent='body', pivot=HP, island=(40, 40))
tube(h, [(HP + Vector((0, .1, -.03)), .33, .33), (HP + Vector((0, -.08, .1)), .32, .3), (HP + Vector((0, -.3, .1)), .24, .2), (HP + Vector((0, -.48, .02)), .12, .1),
         (HP + Vector((0, -.58, -.1)), .05, .05), (HP + Vector((0, -.56, -.2)), 0)], n=8, up=(0, 0, 1))
for nm, sg in (('jaw_L', 1), ('jaw_R', -1)):
    j = P.part(nm, Sheet(grad=.35, noise=.08, round_=.3).rect(0, .7, 1, 1, .2), PLATE, parent='head', pivot=HP + Vector((sg * .22, -.12, -.12)), island=(12, 26), share=('jaw_L' if sg < 0 else None))
    P.tints[nm] = PLATE; A = HP + Vector((sg * .22, -.12, -.12))
    tube(j, [(A, .06, .05), (A + Vector((sg * .1, -.18, -.1)), .045, .04), (A + Vector((sg * .02, -.36, -.12)), .03), (A + Vector((-sg * .1, -.44, -.08)), 0)], n=5)
eyes(P, 'head', [HP + Vector((sg * (.29 - .03 * k), -.04 - .1 * k, .1 + .01 * k)) for sg in (-1, 1) for k in range(3)], .04, normal=(1, -.4, .3), tint='#ff7a20', n=5)
P.finish(describe='sand worm head rising, the front of a huge ringed worm bursting up from a heaped ring of sand and curving forward, fat ridged segments, armoured wedge-shaped head plate with a hooked beak, two curved hooked mandibles, rows of small glowing eyes',
         tags=['sand worm', 'worm', 'giant worm', 'burrower', 'beast', 'desert', 'sand', 'dunes', 'cave', 'stationary', 'monster', 'enemy'], solid=[1.0, 1.9, 1.0],
         made_for='desert and dune levels: a burrower that bursts up and bites', rig='rigid_parts', offcentre=True)
