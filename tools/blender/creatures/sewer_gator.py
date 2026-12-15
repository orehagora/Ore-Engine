# Sewer gator: a long low armoured reptile, a broad flat body with two rows of bony scutes down the back, a long flat
# snout with raised eye bumps and glowing eyes, a hinged lower jaw, jagged teeth along both jaws, four short
# sprawling legs with splayed clawed feet, a long heavy tail with a ridged crest. Faces -Y; parts pivot at joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('sewer_gator', 'enemy', tex=(128, 128), budget=(300, 900))
HIDE, SCUTE, TOOTH = '#4e5c3a', '#33402a', '#e4dcc0'
sc = lambda: dict(size=2.6, round_=.3, grad=.1, ops=Sheet().rect(0, 0, .15, 1, .25).rect(.85, 0, 1, 1, .25).ops)
Z = .26
b = P.part('body', 'scales', HIDE, pivot=(0, 0, Z), island=(70, 50), **sc())
tube(b, [((0, -.62, Z + .02), .14, .1), ((0, -.5, Z + .02), .22, .13), ((0, -.2, Z + .03), .3, .15), ((0, .15, Z + .02), .29, .14), ((0, .42, Z), .2, .11)], n=8, up=(0, 0, 1), sq=.8)
s = P.part('scutes', Sheet(grad=.4, noise=.08, round_=.2), SCUTE, parent='body', pivot=(0, 0, Z + .15), island=(20, 20))
for y in (-.42, -.28, -.14, 0, .14, .28):
    for sg in (-1, 1):
        c = Vector((sg * .09, y, Z + .15 - abs(y) * .05)); tube(s, [(c - Vector((0, .05, .02)), .035, .02), (c + Vector((0, .03, .04)), 0)], n=4, up=(0, -1, 0))
HP = Vector((0, -.6, Z + .04))
h = P.part('head', 'scales', HIDE, parent='body', pivot=HP, island=(40, 40), **sc())
tube(h, [((0, -.58, Z + .05), .15, .1), ((0, -.72, Z + .07), .16, .085), ((0, -.9, Z + .05), .11, .05), ((0, -1.12, Z + .04), .085, .04), ((0, -1.2, Z + .04), .07, .035), ((0, -1.22, Z + .04), 0)], n=8, up=(0, 0, 1), sq=.7)
for sg in (-1, 1):   # raised eye bumps
    ball(h, (sg * .08, -.72, Z + .13), .045, .05, .04, n=6, rows=3, a0=-20)
eyes(P, 'head', [(sg * .095, -.755, Z + .145) for sg in (-1, 1)], .022, normal=(.4, -1, .3), tint='#d8e040', n=5, ry=.014)
J = Vector((0, -.62, Z))
j = P.part('jaw', 'scales', HIDE, parent='head', pivot=J, island=(36, 24), **sc())
tube(j, [((0, -.6, Z - .01), .14, .05), ((0, -.9, Z - .02), .1, .035), ((0, -1.15, Z - .02), .075, .028), ((0, -1.19, Z - .02), 0)], n=6, up=(0, 0, 1), sq=.7)
for nm, par, z, dz, w0 in (('teeth', 'head', Z + .02, -1, .1), ('teeth_jaw', 'jaw', Z - .005, 1, .095)):
    t = P.part(nm, 'bone', TOOTH, parent=par, pivot=J, island=(10, 8), cracks=0, share=('teeth' if nm == 'teeth_jaw' else None))
    P.tints[nm] = TOOTH
    for k in range(6):
        y = -.78 - k * .07; w = w0 - k * .006
        for sg in (-1, 1): tube(t, [((sg * w, y, z), .011), ((sg * (w + .005), y - .005, z + dz * .045), 0)], n=3)
P.K.pose_part('jaw', 12)
LEGS = {'leg_FL': [(.2, -.38, Z), (.38, -.42, Z + .03), (.42, -.46, .03)], 'leg_RL': [(.2, .28, Z), (.4, .3, Z + .04), (.45, .36, .03)]}
for nm, pts in LEGS.items():
    lg = P.part(nm, Sheet(grad=.3, noise=.08, round_=.3).rect(0, .82, 1, 1, -.2), HIDE, parent='body', pivot=pts[0], island=(14, 26))
    tube(lg, [(pts[0], .08, .07), (pts[1], .065, .06), (pts[2], .05, .045)], n=6)
    f = Vector(pts[2]) - Vector((0, 0, .02))
    for k in (-1, 0, 1):   # splayed toes with claws
        d_ = Vector((.06 * k + .03, -.1, 0)); tube(lg, [(f, .03, .015), (f + d_, .015, .01), (f + d_ * 1.35, 0)], n=4)
    P.mirror(nm, nm[:-1] + 'R')
tl = P.part('tail', 'scales', HIDE, parent='body', pivot=(0, .42, Z), island=(30, 70), **sc())
tube(tl, [((0, .4, Z), .2, .11), ((0, .75, Z - .02), .14, .09), ((0, 1.1, Z - .06), .08, .07), ((0, 1.4, Z - .1), .04, .045), ((0, 1.55, Z - .12), 0)], n=6, up=(0, 0, 1))
for k in range(7):   # tail crest
    y = .48 + k * .13; z0 = Z + .1 - k * .022; tube(tl, [((0, y, z0 - .03), .015, .035), ((0, y + .04, z0 + .07 - k * .006), 0)], n=3, up=(0, -1, 0))
shift(P, (0, -.17, 0))
P.finish(describe='sewer gator, long low armoured reptile with two rows of bony scutes down the back, long flat snout with raised eye bumps and glowing eyes, open hinged jaw with jagged teeth, four short sprawling legs with clawed feet, long heavy tail with a ridged crest',
         tags=['alligator', 'gator', 'crocodile', 'sewer gator', 'reptile', 'beast', 'sewer', 'swamp', 'river', 'water', 'monster', 'enemy'], solid=[.8, .5, 2.6],
         made_for='sewer, swamp and river levels: a lurking water ambusher', rig='rigid_parts')
