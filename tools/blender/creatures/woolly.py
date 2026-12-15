# Woolly (critter, the block sandbox's "fleeceback"): a plump farm animal whose body is a big round fleece built from
# about twenty overlapping wool masses (not a smooth barrel), each painted lit on top and shadowed underneath; a dark
# face with a short blunt muzzle under a cap of three wool masses, small dark ears sticking out sideways and drooping,
# pale eyes; four short thin dark legs with darker hooves, the fleece covering their tops; a round puff of a tail.
# No horns, no beard (so it never reads as the goat). Faces -Y; legs and tail pivot at their joints, the head at the neck.
# Build: blender -b --factory-startup --python tools/blender/creatures/woolly.py
import sys, os, random; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from _refview import ref_views, sidecar
P = RProp('woolly', 'enemy', tex=(128, 128), budget=(600, 1200))
WOOL, SKIN, HOOF = '#a8987a', '#3a3234', '#2a2224'
rnd = random.Random(7)


def fleece(seed):
    """one wool mass: lit top, darker creases low down where the masses meet, a few soft curls of light and shade"""
    r = random.Random(seed); S = Sheet(grad=.7, noise=.08, round_=.18)
    for k in range(16):
        u, v = r.uniform(0, .92), r.uniform(.3, .9); w = r.uniform(.06, .12)
        S.ell(u, v, u + w, v + w * .7, .05 if k % 2 else -.03)
    return S.rect(0, 0, 1, .32, -.12).rect(0, 0, 1, .18, -.14)


# body: a round hump about as tall as it is long: a low-poly core ellipsoid with wool masses pushed out of it all round
# (rows by height, each mass its own size), the back raised behind the head, the fleece hanging low over the legs
C = Vector((0, .12, .48)); RX, RY, RZ = .31, .28, .34
b = P.part('body', fleece(1), WOOL, island=(64, 56), pivot=(0, .12, .45))
ball(b, C, RX, RY, RZ, n=8, rows=4)
masses = []
for el, n, r0 in ((-45, 6, .22), (2, 6, .23), (42, 5, .22), (78, 2, .2)):
    for i in range(n):
        az = 360 * (i + (.5 if el in (2, 78) else 0)) / n + rnd.uniform(-10, 10)
        a, e = math.radians(az), math.radians(el + rnd.uniform(-6, 6))
        d = Vector((math.sin(a) * math.cos(e) * RX, -math.cos(a) * math.cos(e) * RY, math.sin(e) * RZ))   # az 0 = the front
        masses.append((C + d * .85 + Vector((0, 0, .07 * max(0.0, d.y / RY) * max(0.0, math.sin(e) + .3))), r0 * rnd.uniform(.9, 1.1)))
for c, r in masses:
    ball(b, c, r, r * 1.05, r * .9, n=6, rows=4, phase=rnd.uniform(0, 1))
# head: big (about a third of the body's height), carried level: a squarish tube from the neck to a broad blunt box
# muzzle with a flat front; small pale eyes under a cap of five wool masses wider than the face; flat ears out sideways
NK = Vector((0, -.3, .54))
h = P.part('head', Sheet(grad=-.25, noise=.07, round_=.45).rect(0, .86, 1, 1, -.2), SKIN, parent='body', pivot=NK, island=(40, 32))
tube(h, [((0, -.27, .57), .14, .16), ((0, -.38, .58), .165, .19), ((0, -.48, .56), .16, .17), ((0, -.545, .53), .145, .145),
         ((0, -.57, .52), .13, .125)], n=6, up=(0, 0, 1), sq=.7, cap0=FULL, cap1=(.3, .75, .7, 1))
eyes(P, 'head', [(sg * .14, -.46, .6) for sg in (-1, 1)], .024, normal=(1, -.5, .15), name='eyes', tint='#9a8e78', pupil=('#14100c', .62), n=5)
cap = P.part('wool_cap', None, WOOL, parent='head', pivot=NK, share='body')
for c, r in (((0, -.45, .74), .14), ((-.15, -.4, .72), .13), ((.15, -.4, .72), .13), ((0, -.34, .8), .15), ((0, -.25, .74), .13)):
    ball(cap, c, r, r, r * .85, n=6, rows=4, phase=.3)
e = P.part('ears', Sheet(grad=.2, noise=.06).rect(.25, .2, .75, .85, .2), SKIN, parent='head', pivot=NK, island=(14, 10))
for sg in (-1, 1):   # flat leaves held out sideways from under the cap, drooping a little at the tip
    tube(e, [((sg * .15, -.4, .64), .07, .018), ((sg * .29, -.42, .61), .105, .018), ((sg * .42, -.44, .54), 0)], n=3, up=(0, 0, 1), phase=0)
# legs: short and a bit thick, dark, with a lighter hoof block at the bottom; their tops end inside the fleece
LEG = lambda: Sheet(grad=.2, noise=.06, round_=.3).rect(0, .74, 1, 1, .28).line(0, .74, 1, .74, -.3, 1)
fl = P.part('leg_FL', LEG(), SKIN, parent='body', pivot=(.14, -.1, .28), island=(10, 22))
tube(fl, [((.14, -.1, .28), .052, .052), ((.14, -.105, .06), .045, .047), ((.14, -.11, 0), .052, .054)], n=5, cap1=FULL)
rl = P.part('leg_RL', None, SKIN, parent='body', pivot=(.14, .34, .28), share='leg_FL')
tube(rl, [((.14, .34, .28), .052, .052), ((.14, .345, .06), .045, .047), ((.14, .35, 0), .052, .054)], n=5, cap1=FULL)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
tl = P.part('tail', None, WOOL, parent='body', pivot=(0, .52, .7), share='body')
ball(tl, (0, .6, .72), .09, .085, .085, n=6, rows=4)
P.finish(describe='woolly farm animal, plump round fleece made of lumpy wool masses, dark face with a short blunt muzzle under a woolly cap, small drooping ears out to the sides, no horns, short thin dark legs with hooves, round puff tail',
         tags=['woolly', 'wool', 'fleece', 'animal', 'farm', 'livestock', 'grazer', 'meadow', 'village', 'critter', 'wildlife'],
         solid=[.5, .8, .95], made_for='block sandbox: a passive day animal on grass that gives wool (creatures.json woolly)', rig='rigid_parts')
sidecar(P, kind='critter', anim='quadruped')
ref_views(P, [('ref_q', 40, .2), ('ref_side', 90, .05)])
