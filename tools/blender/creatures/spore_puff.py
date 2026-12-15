# Spore puff (mushroom creature): a squat round puffball body with a warty skin and a pinched spout on top, a wide
# gaping mouth across the front with two small glowing eyes above it, a cluster of three small capped mushrooms
# sprouting from its back with glowing spots on the caps, two stubby root-like arms and two short stumpy legs.
# Not the mushroom walker (that one is a big cap on legs): this one is all round body. Faces -Y; limbs pivot at joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('spore_puff', 'enemy', tex=(128, 128), budget=(300, 900))
SKIN, STALK, CAP, MOUTH = '#c8b48a', '#d8ccb0', '#8a4a9a', '#2a141a'
warts = Sheet(grad=.3, noise=.1, round_=.3)
rnd = random.Random(4)
for _ in range(26):
    u, v = rnd.random(), rnd.uniform(.15, .95); r = rnd.uniform(.02, .035); warts.ell(u - r, v - r * 1.3, u + r, v + r * 1.3, rnd.choice((-.18, .16)))
Z = .5
b = P.part('body', warts, SKIN, pivot=(0, 0, Z), island=(64, 56))
lathe(b, [(.12, .0), (.14, .2, .19), (.24, .34, .32), (.42, .42, .4), (.62, .41, .39), (.8, .32, .3), (.9, .17, .16), (.96, .08, .08), (1.02, .05, .05), (1.04, 0)], n=12)
m = P.part('mouth', Sheet(grad=.2, noise=.06).rect(0, .7, 1, .82, .35).rect(0, .18, 1, .3, .3), MOUTH, parent='body', pivot=(0, -.35, .45), island=(24, 12), edge=0)
mp = [(-.27, -.33, .5), (-.12, -.42, .45), (.12, -.42, .45), (.27, -.33, .5), (.18, -.39, .34), (0, -.42, .3), (-.18, -.39, .34)]
m.face([Vector(q) for q in mp], [(0, .6), (.3, 1), (.7, 1), (1, .6), (.8, 0), (.5, 0), (.2, 0)])
eyes(P, 'body', [(sg * .1, -.395, .64) for sg in (-1, 1)], .035, normal=(.3, -1, .2), tint='#d8ff5a', n=6)
st = P.part('stalks', Sheet(grad=.3, noise=.08, round_=.3).line(.5, 0, .5, 1, -.12, 1), STALK, parent='body', pivot=(0, .1, .85), island=(20, 24))
cp = P.part('caps', Sheet(grad=.4, noise=.08, round_=.3).rect(0, 0, 1, .15, -.3), CAP, parent='stalks', pivot=(0, .1, .85), island=(36, 30))
gs = P.part('glow_spots', Sheet(grad=.2, noise=.05), '#f0ff8a', parent='caps', pivot=(0, .1, .9), island=(8, 8), edge=0)
for (x, y, z0, hgt, r) in ((.12, .16, .84, .26, .19), (-.17, .12, .8, .18, .14), (.0, .3, .7, .14, .12)):
    tube(st, [((x, y, z0 - .05), .06), ((x * 1.1, y + .02, z0 + hgt * .6), .045), ((x * 1.15, y + .03, z0 + hgt), .04)], n=5)
    top = Vector((x * 1.15, y + .03, z0 + hgt))
    lathe(cp, [(top.z - .02, r * .3, r * .3), (top.z, r, r), (top.z + r * .45, r * .85, r * .85), (top.z + r * .8, r * .4, r * .4), (top.z + r * .9, 0)], n=7, c=(top.x, top.y), cap0=FULL)
    for k in range(3):
        a = 2 * math.pi * k / 3 + x * 5; nrm = Vector((math.cos(a) * .7, math.sin(a) * .7, .7)).normalized()
        disc(gs, top + Vector((math.cos(a) * r * .62, math.sin(a) * r * .62, r * .62)), r * .18, nrm, n=5)
al = P.part('arm_L', Sheet(grad=.3, noise=.1, round_=.3).rect(0, .8, 1, 1, -.15), SKIN, parent='body', pivot=(.38, -.05, .5), island=(14, 24))
tube(al, [((.36, -.05, .52), .07, .065), ((.5, -.08, .4), .055), ((.56, -.12, .28), .045), ((.57, -.14, .24), .02), ((.56, -.15, .22), 0)], n=6)
P.mirror('arm_L', 'arm_R')
ll = P.part('leg_L', Sheet(grad=.3, noise=.1, round_=.3).rect(0, .85, 1, 1, -.2), SKIN, parent='body', pivot=(.16, 0, .2), island=(14, 18))
tube(ll, [((.16, 0, .22), .09, .09), ((.18, -.01, .08), .085, .085), ((.19, -.04, .01), .1, .1), ((.19, -.05, 0), .095, .095)], n=7, cap1=FULL)
P.mirror('leg_L', 'leg_R')
shift(P, (0, -.05, 0))
P.finish(describe='spore puff mushroom creature, squat round puffball body with warty skin and a pinched spout on top, wide gaping mouth with two small glowing eyes above, cluster of three small capped mushrooms with glowing spots on its back, stubby root-like arms, short stumpy legs',
         tags=['mushroom', 'mushroom creature', 'puffball', 'fungus', 'spore', 'plant', 'forest', 'swamp', 'cave', 'fantasy', 'monster', 'enemy'], solid=[.9, 1.0, .8],
         made_for='forest, swamp and cave levels: a waddling spore spitter', rig='rigid_parts')
