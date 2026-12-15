# Dark knight: a tall humanoid in plate armour, a flat-topped great helm with a narrow dark eye slit and two glowing
# eyes inside it, a tall plume sweeping back, domed shoulder plates, a cloth tabard hanging front and back from the
# belt, a skirt of plates over the hips, a long sword held forward in the right fist and a kite shield with a
# painted chevron on the left forearm. humanoid() parts with origins at the joints.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
import _common as CR
P = RProp('knight_enemy', 'enemy', tex=(256, 128), budget=(700, 1000))
ARM, CLOTH, MAIL = '#6a6e7a', '#8a1a24', '#4a4c54'
plate = Sheet(grad=.3, noise=.06, round_=.4, streak=.2).line(0, .5, 1, .5, -.25, 1).line(0, .52, 1, .52, .2, 1)
chest = Sheet(grad=.3, noise=.06, round_=.2).line(.25, .1, .25, .95, .25, 1.5).line(.1, .4, .4, .4, -.25, 1).line(.6, .4, .9, .4, -.25, 1)
d = P.humanoid(dict(skin=ARM, hips=MAIL, hand=MAIL), dict(skin=plate, torso=chest, hips=Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 8, 4, -.15, .7, .6)),
               chestr=(.21, .13), shr=(.23, .12), waistr=(.15, .1), arm=(.06, .052, .042), hand=(.11, .05, .03), leg=(.085, .068, .05), calf=.066,
               foot=(.28, .065, .06), limb_n=6)
NT = d['neck_top']
h = P.part('head', Sheet(grad=.25, noise=.06, round_=.3, streak=.2).rect(0, .62, 1, .66, .25).line(.5, 0, .5, .62, .2, 1), ARM, pivot=(0, 0, NT), parent='neck', island=(40, 34))
lathe(h, [(NT - .02, .1, .11), (NT + .05, .125, .13), (NT + .22, .125, .13), (NT + .27, .11, .12), (NT + .28, .0, .0)], n=10)
v = P.part('visor', Sheet(grad=.2, noise=.04), '#141418', pivot=(0, 0, NT), parent='head', island=(16, 6), edge=0)
quad(v, [(-.1, -.123, NT + .145), (.1, -.123, NT + .145), (.1, -.123, NT + .17), (-.1, -.123, NT + .17)])
quad(v, [(-.01, -.124, NT + .04), (.01, -.124, NT + .04), (.01, -.124, NT + .145), (-.01, -.124, NT + .145)])
eyes(P, 'head', [(sg * .045, -.128, NT + .157) for sg in (-1, 1)], .012, normal=(0, -1, 0), tint='#ff3a20', n=4)
pl = P.part('plume', Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 1, 6, -.18, 1, .4), CLOTH, pivot=(0, 0, NT + .28), parent='head', island=(14, 30))
tube(pl, [((0, -.04, NT + .27), .025, .04), ((0, .0, NT + .4), .03, .06), ((0, .14, NT + .46), .025, .05), ((0, .3, NT + .38), .015, .03), ((0, .38, NT + .24), 0)], n=4, up=(1, 0, 0))
CR.shoulder_pad(P.K, d, ARM, k=1.25); P.K.mirror('pad_L', 'pad_R'); P.adopt('pad_L', ARM, plate); P.tints['pad_R'] = ARM
CR.loincloth(P.K, d, ARM, drop=.14, name='tasset'); P.adopt('tasset', ARM, Sheet(grad=.3, noise=.06, streak=.2).line(0, .5, 1, .5, -.25, 1))
tb = P.part('tabard', Sheet(grad=.25, noise=.1).poly([(.4, .3), (.5, .7), (.6, .3)], .25), CLOTH, pivot=(0, 0, d['waist']), parent='hips', island=(30, 30))
for sy in (-1, 1):   # cloth panels front and back from the belt to above the knee, a little flared
    yy = sy * (d['waistr'][1] + .03)
    quad(tb, [(-.11, yy + sy * .03, .58), (.11, yy + sy * .03, .58), (.12, yy, d['waist'] + .05), (-.12, yy, d['waist'] + .05)])
# long sword in the right fist pointing forward; kite shield on the left forearm
wx, wz = d['wrist']; hl = d['hand'][0]; F = Vector((-wx, -.02, wz - hl * .5))
sw = P.part('sword', 'metal', '#d0d4da', pivot=(-wx, 0, wz), parent='hand_R', island=(50, 12), streak=.3)
beam(sw, F + Vector((0, .09, 0)), F + Vector((0, -.06, 0)), .03, .03, (0, 0, .15, 1))
beam(sw, F + Vector((-.13, -.07, 0)), F + Vector((.13, -.07, 0)), .035, .035, (.15, 0, .3, 1))
x = F.x; Z = F.z
slab(sw, [(x - .006, -.08, Z - .035), (x - .006, -.85, Z - .028), (x - .006, -.95, Z), (x - .006, -.85, Z + .028), (x - .006, -.08, Z + .035)], (.012, 0, 0), (.3, 0, 1, 1))
ex, ez = d['elbow']; cx, cz = ex + (wx - ex) * .5 + .08, ez + (wz - ez) * .5
SB = (-.22, -.38, .22, .3)
sh = P.part('shield', Sheet(SB, grad=.3, noise=.1).poly([(-.22, .05), (0, .22), (.22, .05), (.22, -.06), (0, .11), (-.22, -.06)], .5), CLOTH, pivot=(ex, 0, ez), parent='forearm_L', island=(36, 44))
K_ = [(-.22, .3), (.22, .3), (.22, .05), (.14, -.2), (0, -.38), (-.14, -.2), (-.22, .05)]
face = [Vector((cx + .035, -a, cz + b)) for a, b in K_]
proj(sh, face, FULL, (-.22, cz - .38, .22, cz + .3), (1, 2))
sr = P.part('shield_rim', 'metal', ARM, pivot=(ex, 0, ez), parent='forearm_L', island=(30, 8), streak=.2)
skin(sr, [[q + Vector((.004, 0, 0)) for q in face], [Vector((cx, q.y * 1.04, cz + (q.z - cz) * 1.04)) for q in face]], FULL)
P.scale(1.08)
P.finish(describe='dark knight in plate armour, flat-topped great helm with a narrow eye slit and glowing eyes, tall plume sweeping back, domed shoulder plates, cloth tabard, plate skirt, long sword held forward, kite shield with a chevron',
         tags=['knight', 'dark knight', 'armour', 'soldier', 'guard', 'sword', 'shield', 'castle', 'medieval', 'monster', 'enemy', 'boss'], solid=[.8, 2.0, .6],
         made_for='castle and dungeon levels: an armoured guard or boss', rig='humanoid', offcentre=True)
