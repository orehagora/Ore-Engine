# Ghost pirate: a gaunt spectral sailor, a knotted bandana over a long narrow skull with sunken glowing eyes and a
# ragged beard, a long open coat with tails hanging to the knees and wide cuffs, a wide sash at the waist, baggy
# trousers tucked into tall boots, a curved cutlass held forward in the right fist. humanoid() parts unposed.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('ghost_pirate', 'enemy', tex=(256, 128), budget=(500, 900))
SPECTRE, COAT, PANTS, BOOT, BAND, SASH = '#9adcc8', '#34465a', '#5a5248', '#2a2622', '#a83434', '#c8a040'
coat = Sheet(grad=.3, noise=.1, round_=.3).line(.25, 0, .25, 1, -.2, 1).line(.75, 0, .75, 1, -.25, 1).rect(.47, 0, .53, 1, -.25)
d = P.humanoid(dict(skin=SPECTRE, torso=COAT, hips=COAT, uparm=COAT, forearm=COAT, thigh=PANTS, shin=BOOT, foot=BOOT),
               dict(skin=Sheet(grad=.3, noise=.12, round_=.3), torso=coat, uparm=coat, forearm=coat, thigh='fabric', shin=Sheet(grad=.3, noise=.08, round_=.3).line(0, .85, 1, .85, -.3, 1.5), foot='hide'),
               chestr=(.18, .11), shr=(.2, .1), waistr=(.13, .09), arm=(.05, .045, .04), leg=(.085, .07, .065), calf=.068, hunch=.04)
NT = d['neck_top']; Y = -.06
h = P.part('head', Sheet(grad=.3, noise=.12, round_=.3).ell(.12, .45, .42, .62, -.3), SPECTRE, pivot=(0, Y, NT), parent='neck', island=(44, 40))
ball(h, (0, Y + .01, NT + .14), .09, .105, .13, n=8, rows=5)
tube(h, [((0, Y - .085, NT + .14), .016, .02), ((0, Y - .12, NT + .1), .014, .014), ((0, Y - .11, NT + .085), 0)], n=4)   # long nose
eyes(P, 'head', [(sg * .04, Y - .108, NT + .132) for sg in (-1, 1)], .026, normal=(.3, -1, 0), tint='#fff060', n=5)
bd = P.part('beard', Sheet(grad=.3, noise=.14).line(.3, 0, .35, 1, -.2, 1).line(.6, 0, .55, 1, -.2, 1), '#5e9a8c', parent='head', pivot=(0, Y, NT + .05), island=(20, 20))
tube(bd, [((0, Y - .03, NT + .1), .085, .06), ((0, Y - .07, NT + .03), .07, .045), ((0, Y - .08, NT - .05), .045, .03), ((0, Y - .07, NT - .1), 0)], n=7, up=(0, -1, 0))
bn = P.part('bandana', Sheet(grad=.3, noise=.1).line(0, .4, 1, .4, -.2, 1), BAND, parent='head', pivot=(0, Y, NT + .2), island=(30, 24))
ball(bn, (0, Y + .01, NT + .15), .1, .115, .135, n=8, rows=3, a0=18, a1=90)
for sg in (-1, 1):   # knot tails at the back
    f = [Vector((sg * .01, Y + .11, NT + .17)), Vector((sg * .05, Y + .11, NT + .17)), Vector((sg * .09, Y + .17, NT + .04)), Vector((sg * .04, Y + .15, NT + .03))]
    quad(bn, f); quad(bn, f[::-1])
ct = P.part('coat_tails', coat, COAT, parent='hips', pivot=(0, 0, d['waist']), island=(36, 30))
pw, pd = d['pelvis']; z0 = d['crotch'] + .14
for k in range(6):   # open coat tails round the sides and back down to the knees
    a0, a1 = math.radians(50 + 52 * k), math.radians(50 + 52 * (k + 1)); r0 = (pw + .03, pd + .035)
    A = Vector((math.sin(a0) * r0[0], -math.cos(a0) * r0[1], z0)); B = Vector((math.sin(a1) * r0[0], -math.cos(a1) * r0[1], z0))
    o = lambda a: Vector((math.sin(a) * .07, -math.cos(a) * .07, 0))
    f = [A, B, B + o(a1) + Vector((0, 0, -.38)), A + o(a0) + Vector((0, 0, -.38 + (.04 if k % 2 else 0)))]; quad(ct, f); quad(ct, f[::-1])
sa = P.part('sash', Sheet(grad=.3, noise=.1).line(0, .5, 1, .5, -.2, 1), SASH, parent='hips', pivot=(0, 0, d['waist']), island=(30, 10))
lathe(sa, [(d['crotch'] + .14, d['pelvis'][0] + .025, d['pelvis'][1] + .025), (d['waist'] + .03, d['waistr'][0] + .025, d['waistr'][1] + .025)], n=8)
f = [Vector((.08, -.12, d['crotch'] + .16)), Vector((.13, -.11, d['crotch'] + .16)), Vector((.15, -.12, d['crotch'] - .1)), Vector((.1, -.13, d['crotch'] - .08))]; quad(sa, f); quad(sa, f[::-1])
wx, wz = d['wrist']; hl = d['hand'][0]; G = Vector((-wx, d['y'] - d['hunch'] - .03, wz - hl * .55))
cu = P.part('cutlass', Sheet(grad=.4, noise=.05).line(0, .75, .8, .75, .35, 1).rect(.8, 0, 1, 1, -.2), '#c8d0d8', parent='hand_R', pivot=G, island=(14, 40))
tube(cu, [(G + Vector((0, .06, 0)), .015), (G + Vector((0, -.04, 0)), .015)], n=4)   # grip
tube(cu, [(G + Vector((0, -.04, -.05)), .008, .012), (G + Vector((0, -.04, .05)), .008, .012)], n=4)   # guard
tube(cu, [(G + Vector((0, -.05, 0)), .006, .03), (G + Vector((0, -.3, .02)), .005, .034), (G + Vector((0, -.52, .07)), .004, .03), (G + Vector((0, -.66, .14)), 0)], n=4, up=(0, 0, 1))
P.finish(describe='ghost pirate, gaunt spectral sailor with a knotted bandana, long narrow skull with sunken glowing eyes and a ragged beard, long open coat with tails to the knees, wide sash, baggy trousers in tall boots, curved cutlass held forward',
         tags=['pirate', 'ghost pirate', 'ghost', 'undead', 'sailor', 'humanoid', 'cutlass', 'sword', 'ship', 'sea', 'island', 'haunted', 'monster', 'enemy'], solid=[.6, 1.7, .5],
         made_for='ship, island and haunted levels: a spectral sword fighter', rig='humanoid', offcentre=True)
