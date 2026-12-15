# Sci-fi turret: a fixed eight-sided armoured pedestal on a wide bolted foot plate, a rounded armoured head on top that
# turns (separate part, pivot on the pedestal axis) with side trunnion cheeks and a glowing sensor eye, and a gun block
# with twin long barrels and muzzle brakes that tilts up and down (separate part, pivot on the trunnion axis).
# Faces -Y. The barrels reach forward, so the footprint is not centred on them: the origin is the turning axis.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('turret', 'enemy', tex=(128, 128), budget=(300, 900))
ARMOUR, DARK, GUN = '#8c96a0', '#3a3e46', '#4a4e58'
b = P.part('base', Sheet(grad=.3, noise=.06, round_=.15).line(0, .3, 1, .3, -.3, 1).grid(0, .05, 1, .2, 8, 1, -.3, .25, .4).rect(0, .65, 1, 1, .05), DARK, pivot=(0, 0, 0), island=(56, 36))
lathe(b, [(0, .46, .46), (.07, .46, .46), (.1, .36, .36), (.18, .25, .25), (.52, .21, .21), (.6, .24, .24), (.64, .24, .24)], n=8, phase=.5, cap1=FULL)
H = .64
h = P.part('head', Sheet(grad=.3, noise=.06, round_=.25).line(0, .45, 1, .45, -.28, 1).line(.25, 0, .25, 1, -.2, 1).line(.75, 0, .75, 1, -.2, 1).rect(0, 0, 1, .12, -.2), ARMOUR,
           parent='base', pivot=(0, 0, H), island=(56, 40))
lathe(h, [(H, .26, .3, (0, .03)), (H + .05, .32, .36, (0, .03)), (H + .26, .32, .36, (0, .03)), (H + .33, .22, .26, (0, .05))], n=8, phase=.5, sq=.55, cap1=FULL)
for sg in (-1, 1):   # trunnion cheeks
    tube(h, [((sg * .3, -.12, H + .16), .0), ((sg * .31, -.12, H + .16), .1, .1), ((sg * .37, -.12, H + .16), .1, .1), ((sg * .38, -.12, H + .16), 0)], n=6, up=(0, 0, 1))
e = P.part('glow_eye', Sheet(grad=.2, noise=.04).ell(.2, .2, .8, .8, .3), '#ff3a2a', parent='head', pivot=(0, 0, H), island=(10, 10), edge=0)
disc(e, (.15, -.335, H + .26), .045, (0, -1, .15), n=8)
T = Vector((0, -.12, H + .16))
g = P.part('gun', Sheet(grad=.3, noise=.06, round_=.3).line(0, .3, 1, .3, -.25, 1).rect(0, .85, 1, 1, -.25), GUN, parent='head', pivot=T, island=(44, 40))
tube(g, [((0, -.05, H + .16), .15, .1), ((0, -.2, H + .16), .17, .11), ((0, -.4, H + .15), .14, .09)], n=6, up=(0, 0, 1), cap0=FULL, cap1=FULL)
for sg in (-1, 1):
    tube(g, [((sg * .07, -.38, H + .15), .04), ((sg * .07, -.88, H + .15), .032), ((sg * .07, -.9, H + .15), .05), ((sg * .07, -1.0, H + .15), .05), ((sg * .07, -1.01, H + .15), .025)], n=6)
P.finish(describe='turret, fixed sci-fi gun emplacement, eight-sided armoured pedestal on a wide bolted foot plate, rounded armoured head that turns with side trunnion cheeks and a sensor eye, tilting gun block with twin long barrels and muzzle brakes',
         tags=['turret', 'gun turret', 'sentry gun', 'cannon', 'machine', 'robot', 'stationary', 'defence', 'sci-fi', 'space', 'base', 'factory', 'monster', 'enemy'],
         solid=[.9, 1.0, .9], made_for='sci-fi base, space-station and factory levels: a fixed gun that tracks the player', rig='rigid_parts', offcentre=True)
