# Robot guard: a tall boxy humanoid machine, a broad armoured chest with a glowing round core, a box head with a
# glowing visor band across the face and a short antenna, square shoulder pads, a backpack power unit with vents,
# rounded-box limbs with dark joints and bolt heads, heavy square feet. humanoid() parts with origins at the joints.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('robot_guard', 'enemy', tex=(256, 128), budget=(700, 1000))
HULL, DARK = '#8a98aa', '#34363e'
panel = Sheet(grad=.3, noise=.05, streak=.15).outline(.05, .08, .95, .92, -.25, 1).line(0, .5, 1, .5, -.2, 1)
chest = Sheet(grad=.3, noise=.05, streak=.15).outline(.04, .1, .46, .9, -.25, 1).outline(.54, .1, .96, .9, -.25, 1).grid(.6, .2, .9, .4, 1, 4, -.25, .8, .5)
d = P.humanoid(dict(skin=HULL, hips=DARK, neck=DARK, hand=DARK), dict(skin=panel, torso=chest, hips=Sheet(grad=.2, noise=.06).grid(0, 0, 1, 1, 6, 2, -.2, .7, .6)),
               chestr=(.26, .15), shr=(.28, .14), waistr=(.13, .1), arm=(.06, .055, .048), hand=(.12, .055, .035), leg=(.085, .072, .06), calf=.07,
               foot=(.3, .085, .07), sq=.35, limb_sq=.45, limb_n=8, shx=.25)
NT = d['neck_top']
h = P.part('head', Sheet(grad=.3, noise=.05).outline(.06, .1, .94, .9, -.2, 1).rect(.06, .1, .44, .3, -.15), HULL, pivot=(0, 0, NT), parent='neck', island=(40, 30))
lathe(h, [(NT, .1, .1), (NT + .03, .11, .12), (NT + .2, .11, .12), (NT + .24, .09, .1)], n=8, phase=.5, sq=.25, cap0=FULL, cap1=FULL)
g = P.part('glow_visor', Sheet(grad=.2, noise=.05).rect(0, .35, 1, .65, .35), '#ff3a24', pivot=(0, 0, NT), parent='head', island=(20, 6), edge=0)
quad(g, [(-.1, -.125, NT + .1), (.1, -.125, NT + .1), (.1, -.123, NT + .165), (-.1, -.123, NT + .165)])
an = P.part('antenna', Sheet(grad=.3, noise=.05), DARK, pivot=(0, 0, NT + .24), parent='head', island=(6, 16))
tube(an, [((.05, .03, NT + .23), .012), ((.05, .03, NT + .38), .008)], n=4)
ball(an, (.05, .03, NT + .4), .022, n=5, rows=3)
c = P.part('glow_core', Sheet(grad=.2, noise=.04).ell(.15, .15, .85, .85, .2).ell(.35, .35, .65, .65, .35), '#40c8ff', parent='torso', pivot=(0, 0, d['chest']), island=(12, 12), edge=0)
disc(c, (0, -d['chestr'][1] - .03, d['chest'] + .02), .055, (0, -1, 0), n=8)
pk = P.part('pack', Sheet(grad=.3, noise=.05).grid(.1, .2, .9, .8, 1, 5, -.28, .8, .5).outline(.04, .04, .96, .96, -.2, 1), DARK, parent='torso', pivot=(0, 0, d['chest']), island=(30, 24))
pbox(pk, (-.15, d['chestr'][1] - .02, d['waist'] + .06), (.15, d['chestr'][1] + .13, d['sh'] + .02))
bt = P.part('bolts', 'metal', '#c8ccd2', parent='torso', pivot=(0, 0, d['chest']), island=(8, 8), streak=.1)
for sg in (-1, 1):
    for z in (d['chest'] + .12, d['chest'] - .1): disc(bt, (sg * .15, -d['chestr'][1] - .006, z), .016, (0, -1, 0), n=5)
pd = P.part('pad_L', panel, HULL, pivot=(d['shx'], 0, d['sh'] - .03), parent='uparm_L', island=(24, 20))
sx = d['shx']; z = d['sh']
lathe(pd, [(z - .12, .1, .1, (sx + .03, 0)), (z + .03, .11, .11, (sx + .03, 0)), (z + .08, .08, .09, (sx + .02, 0))], n=8, phase=.5, sq=.25, cap1=FULL)
P.mirror('pad_L', 'pad_R')
P.scale(1.04)
P.finish(describe='robot guard, tall boxy humanoid machine, broad armoured chest with a glowing round core, box head with a glowing visor band and a short antenna, square shoulder pads, backpack power unit with vents, rounded-box limbs with dark joints, heavy square feet',
         tags=['robot', 'robot guard', 'android', 'mech', 'machine', 'security', 'sci-fi', 'factory', 'monster', 'enemy'], solid=[.8, 1.95, .5],
         made_for='sci-fi and city levels: a patrolling security guard', rig='humanoid')
