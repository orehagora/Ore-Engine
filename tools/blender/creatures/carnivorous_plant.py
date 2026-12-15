# Carnivorous plant: a rooted monster plant, a fat bulb in a rosette of broad spiky ground leaves, a thick curved stalk
# with two leaves rising to a long clam-shaped head: an upper and a hinged lower trap jaw, both lined with pale spikes
# along the rims, a dark fleshy mouth inside. Fixed to the ground. Stalk, head and jaw pivot at their joints; faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('carnivorous_plant', 'enemy', tex=(128, 128), budget=(300, 900))
STALK, LEAF, HEAD, MOUTH, BONE = '#4c7a2e', '#3e6c28', '#86a032', '#8a1e2a', '#e8e0c0'
both = lambda p, pts: (tri(p, pts), tri(p, pts[::-1]))
b = P.part('base', Sheet(grad=.4, noise=.12, round_=.3).line(0, .3, 1, .3, -.2, 1), STALK, pivot=(0, 0, 0), island=(36, 24))
blob(b, (0, .02, .1), .2, .2, .16, n=8, rows=3, seed=3, jit=.12, flat_bottom=.6)
lv = P.part('leaves', Sheet(grad=.2, noise=.1).line(.5, 0, .5, 1, -.25, 1).line(.5, .3, .15, .7, -.15, 1).line(.5, .3, .85, .7, -.15, 1), LEAF, parent='base', pivot=(0, 0, .05), island=(30, 30))
for k in range(6):   # broad leaves lying out on the ground, the tip curled up, a serrated edge
    a = 2 * math.pi * (k + .25) / 6; c, s_ = math.cos(a), math.sin(a); R = lambda r, z, o=0: Vector((c * r - s_ * o, s_ * r + c * o, z))
    for side in (-1, 1):
        pts = [R(.1, .1), R(.32, .05, side * .11), R(.44, .06, side * .06), R(.54, .14)]
        both(lv, [R(.1, .1), pts[1], R(.32, .05)]); both(lv, [R(.32, .05), pts[1], pts[2]]); both(lv, [R(.32, .05), pts[2], R(.54, .14)])
st = P.part('stalk', Sheet(grad=.3, noise=.1, round_=.35).line(0, .5, 1, .5, -.15, 1), STALK, parent='base', pivot=(0, .02, .2), island=(16, 48))
tube(st, [((0, .02, .14), .08), ((0, .1, .42), .065), ((0, .17, .7), .058), ((0, .16, .88), .055), ((0, .12, .98), .06)], n=7)
sl = P.part('stalk_leaves', Sheet(grad=.2, noise=.1).line(.5, 0, .5, 1, -.25, 1), LEAF, parent='stalk', pivot=(0, .1, .45), island=(16, 16))
for sg, z in ((1, .45), (-1, .62)):
    o = Vector((0, .1 + .07 * (z - .45) / .17, z))
    both(sl, [o, o + Vector((sg * .14, -.06, .1)), o + Vector((sg * .3, -.02, .06))]); both(sl, [o, o + Vector((sg * .3, -.02, .06)), o + Vector((sg * .15, .05, -.04))])
Z = 1.0; H = Vector((0, .14, Z))   # the hinge at the back of the trap
ST = [(.16, .06, .05), (.09, .17, .12), (-.05, .21, .15), (-.19, .18, .12), (-.3, .1, .07), (-.36, .03, .03)]
hd = P.part('head', Sheet(grad=.35, noise=.1, round_=.25).line(.5, 0, .5, 1, -.2, 1).line(.25, 0, .3, 1, -.12, 1).line(.75, 0, .7, 1, -.12, 1).rect(0, 0, 1, .1, -.15), HEAD, parent='stalk', pivot=H, island=(44, 40))
arcs(hd, [(y, w, h, Z) for y, w, h in ST], a0=0, a1=180, n=6)
jw = P.part('jaw', Sheet(grad=-.2, noise=.1, round_=.25).line(.5, 0, .5, 1, -.2, 1).rect(0, .9, 1, 1, -.15), HEAD, parent='head', pivot=H, island=(44, 34))
arcs(jw, [(y, w * .92, h * .8, Z - .01) for y, w, h in ST], a0=0, a1=-180, n=6)
mo = P.part('mouth', Sheet(grad=.2, noise=.12).ell(.2, .2, .8, .8, -.2), MOUTH, parent='head', pivot=H, island=(20, 26))
tg = P.part('tongue', Sheet(grad=.2, noise=.12).ell(.2, .2, .8, .8, -.2), MOUTH, parent='jaw', pivot=H, island=(20, 26))
mo.face([Vector((ST[i][1] * sg, ST[i][0], Z)) for sg in (1, -1) for i in (range(len(ST)) if sg > 0 else reversed(range(len(ST))))])
tg.face([Vector((ST[i][1] * .92 * sg, ST[i][0], Z - .01)) for sg in (-1, 1) for i in (range(len(ST)) if sg < 0 else reversed(range(len(ST))))])
for nm, par, zz, dz, k in (('teeth', 'head', Z, -1, 1.0), ('teeth_jaw', 'jaw', Z - .01, 1, .92)):
    t = P.part(nm, 'bone', BONE, parent=par, pivot=H, island=(12, 8), cracks=0, share=('teeth' if nm == 'teeth_jaw' else None))
    if nm == 'teeth_jaw': P.tints[nm] = BONE
    for i in range(1, len(ST) - 1):
        for f in (0, .5):
            if i == len(ST) - 2 and f: continue
            y = ST[i][0] + (ST[i + 1][0] - ST[i][0]) * f; w = (ST[i][1] + (ST[i + 1][1] - ST[i][1]) * f) * k
            for sg in (-1, 1):
                tube(t, [((sg * w * .97, y, zz), .016), ((sg * w * 1.02, y - .01, zz + dz * .075), 0)], n=3)
P.K.pose_part('jaw', 28)
P.finish(describe='carnivorous plant, rooted monster plant with a fat bulb in a rosette of broad ground leaves, thick curved stalk with two leaves, long clam-shaped trap head with an upper and a hinged lower jaw lined with spikes, fleshy mouth inside',
         tags=['plant', 'carnivorous plant', 'flytrap', 'man-eating plant', 'vine', 'jungle', 'swamp', 'forest', 'garden', 'stationary', 'monster', 'enemy'],
         solid=[.6, 1.2, .6], made_for='jungle, swamp and forest levels: a rooted biter guarding a path', rig='rigid_parts')
