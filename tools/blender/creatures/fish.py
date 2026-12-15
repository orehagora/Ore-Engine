# Fish: a deep-bellied predatory fish with a humped back, a blunt head with a big underbite (part `jaw`, hinged)
# lined with sharp teeth, glowing eyes, a tall spiky dorsal fin, two side fins, a pale belly, scales, and a forked
# tail on a narrow tail stalk. Faces -Y.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('fish', 'enemy', tex=(128, 64), budget=(300, 600))
SC = '#4a6a7a'
b = P.part('body', 'scales', SC, island=(60, 40), size=2.4, round_=.35, grad=0, ops=Sheet().rect(0, 0, .2, 1, .24).rect(.8, 0, 1, 1, .24).rect(.42, 0, .58, 1, -.12).ops)
Z = .24   # the body's middle height
tube(b, [((0, .4, Z + .02), .01, .025), ((0, .32, Z + .02), .03, .05), ((0, .2, Z + .02), .07, .12), ((0, .12, Z + .025), .088, .155), ((0, .04, Z + .03), .1, .18), ((0, -.04, Z + .035), .108, .19), ((0, -.12, Z + .04), .11, .19),
         ((0, -.26, Z + .05), .09, .15), ((0, -.35, Z + .07), .065, .1), ((0, -.4, Z + .08), .035, .05)], n=12, up=(0, 0, 1), cap1=FULL)
J = Vector((0, -.2, Z - .04))
j = P.part('jaw', Sheet(grad=.2, noise=.08).rect(0, 0, .3, 1, .22).rect(.7, 0, 1, 1, .22), SC, pivot=J, parent='body', island=(24, 16))
tube(j, [((0, -.18, Z - .06), .08, .05), ((0, -.32, Z - .06), .07, .045), ((0, -.44, Z - .02), .045, .03)], n=8, up=(0, 0, 1), cap1=FULL)
te = P.part('teeth', 'bone', '#f0ead4', pivot=J, parent='jaw', island=(10, 8), cracks=0)
for k in range(6):   # teeth up the jaw's front rim
    a = math.pi * (k + .5) / 6; x = .045 * math.cos(a) * 1.4; y = -.44 + .07 * math.sin(a) * .9 + .02
    tube(te, [(Vector((x * .9, y, Z)), .009), (Vector((x * .9, y, Z + .05)), 0)], n=3)
eyes(P, 'body', [(sg * .072, -.3, Z + .12) for sg in (-1, 1)], .028, normal=(1, -.4, .2), tint='#ffcc30', n=6, pupil=('#101010', .45))
fn = Sheet(grad=.3, noise=.08)
for k in range(6): fn.line(.1 + k * .15, 0, .05 + k * .16, 1, -.2, 1)
ft = P.part('fin_top', fn, '#c04030', pivot=(0, 0, Z + .2), parent='body', island=(30, 16))
fp = [(0, .2, Z + .12), (0, .12, Z + .32), (0, .05, Z + .22), (0, -.02, Z + .38), (0, -.1, Z + .24), (0, -.17, Z + .34), (0, -.22, Z + .18)]
flat(ft, fp); flat(ft, [(x + .006, y, z) for x, y, z in fp])
fl = P.part('fin_L', fn, '#c04030', pivot=(.09, -.14, Z - .02), parent='body', island=(16, 12))
sp = [(.09, -.2, Z - .02), (.2, -.12, Z - .1), (.22, -.04, Z - .06), (.1, -.08, Z - .0)]
flat(fl, sp); flat(fl, [(x, y, z - .006) for x, y, z in sp])
P.mirror('fin_L', 'fin_R')
tl = P.part('tail', fn, '#c04030', pivot=(0, .38, Z + .02), parent='body', island=(30, 20))
tp = [(0, .36, Z), (0, .5, Z - .2), (0, .58, Z - .22), (0, .52, Z + .02), (0, .58, Z + .26), (0, .5, Z + .24), (0, .36, Z + .05)]
flat(tl, tp); flat(tl, [(x + .006, y, z) for x, y, z in tp])
P.finish(describe='predatory fish, deep belly and humped back, blunt head with a big hinged underbite lined with sharp teeth, glowing eyes, tall spiky dorsal fin, two side fins, scales, forked tail',
         tags=['fish', 'piranha', 'predator', 'water', 'sea', 'river', 'underwater', 'swimming', 'monster', 'enemy'], solid=[.3, .45, .9],
         made_for='water levels: a biting swimmer', rig='rigid_parts')
