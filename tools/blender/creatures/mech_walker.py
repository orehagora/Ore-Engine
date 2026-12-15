# BOSS giant mechanical walker (about 3.5 m): a wide flat armoured hull carried high on four heavy hydraulic legs that
# arch up to the knee and plant down on round foot pads, a domed gun turret on top with a glowing sensor band, twin
# long cannons that tilt, a missile pod with a grid of tubes on each side of the hull, exhaust stacks at the back.
# Every leg is a hip part and a lower-leg part; turret turns, cannon tilts. Faces -Y; the origin is the hull centre.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('mech_walker', 'enemy', tex=(256, 256), budget=(600, 1500))
HULL, LEG, GUN, POD = '#7c806a', '#4a4c48', '#3a3c40', '#6a5c40'
plate = lambda: Sheet(grad=.3, noise=.06, round_=.15).line(0, .35, 1, .35, -.3, 1).line(0, .7, 1, .7, -.3, 1).line(.25, 0, .25, 1, -.22, 1).line(.75, 0, .75, 1, -.22, 1)
ZH = 1.85
h = P.part('hull', plate().rect(0, 0, 1, .12, -.2), HULL, pivot=(0, 0, ZH), island=(80, 56))
lathe(h, [(ZH - .2, .6, .5), (ZH, 1.0, .8), (ZH + .5, 1.05, .84), (ZH + .65, .86, .68)], n=8, phase=.5, sq=.45, cap0=FULL, cap1=FULL)
for sg in (-1, 1):   # exhaust stacks at the back
    tube(h, [((sg * .35, .55, ZH + .3), .07), ((sg * .38, .7, ZH + .7), .06), ((sg * .38, .7, ZH + .78), .07)], n=6)
ZT = ZH + .65
t = P.part('turret', plate(), HULL, parent='hull', pivot=(0, 0, ZT), island=(56, 40))
lathe(t, [(ZT - .02, .55, .55), (ZT + .2, .56, .56), (ZT + .38, .44, .44), (ZT + .48, .2, .2), (ZT + .5, 0)], n=10)
gs = P.part('glow_sensor', Sheet(grad=.1, noise=.04).rect(0, .3, 1, .7, .3), '#ff3a24', parent='turret', pivot=(0, 0, ZT), island=(30, 6), edge=0)
pts = [(math.sin(a) * .575, -math.cos(a) * .575) for a in [math.radians(x) for x in range(-50, 51, 20)]]
for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
    quad(gs, [(x0, y0, ZT + .23), (x1, y1, ZT + .23), (x1 * .985, y1 * .985, ZT + .31), (x0 * .985, y0 * .985, ZT + .31)])
CP = Vector((0, -.4, ZT + .12))
cn = P.part('cannon', Sheet(grad=.3, noise=.06, round_=.3).line(0, .2, 1, .2, -.25, 1).rect(0, .9, 1, 1, -.3), GUN, parent='turret', pivot=CP, island=(36, 56))
tube(cn, [((0, -.25, ZT + .12), .3, .14), ((0, -.62, ZT + .12), .3, .13)], n=4, up=(0, 0, 1), cap0=FULL, cap1=FULL)
for sg in (-1, 1):
    tube(cn, [((sg * .18, -.6, ZT + .12), .09), ((sg * .18, -1.55, ZT + .12), .075), ((sg * .18, -1.57, ZT + .12), .11), ((sg * .18, -1.75, ZT + .12), .11), ((sg * .18, -1.76, ZT + .12), .05)], n=6)
pd = P.part('pod_L', Sheet(grad=.25, noise=.06).grid(.05, .1, .45, .9, 3, 3, -.45, .6, .6).outline(0, 0, 1, 1, -.2, 1), POD, parent='hull', pivot=(.95, 0, ZH + .25), island=(30, 26))
pbox(pd, (1.0, -.38, ZH + .08), (1.35, .26, ZH + .6))
P.mirror('pod_L', 'pod_R')
LEGS = {'FL': ((.62, -.5, ZH + .05), (1.35, -1.0, ZH + .5), (1.5, -1.15, .22)), 'RL': ((.62, .5, ZH + .05), (1.35, 1.0, ZH + .5), (1.5, 1.15, .22))}
for k, (H0, K, F) in LEGS.items():
    H0, K, F = Vector(H0), Vector(K), Vector(F)
    hp = P.part('hip_' + k, plate(), LEG, parent='hull', pivot=H0, island=(24, 44))
    tube(hp, [(H0 - (K - H0).normalized() * .05, .3, .3), (H0 + (K - H0) * .5, .27, .3), (K, .24, .26)], n=4, up=(0, 0, 1), cap0=FULL)
    tube(hp, [(H0 + Vector((0, 0, .36)), .07), (K + Vector((0, 0, .3)), .06)], n=4)   # hydraulic ram along the top
    lg = P.part('leg_' + k, plate().rect(0, .88, 1, 1, -.25), LEG, parent='hip_' + k, pivot=K, island=(24, 60))
    tube(lg, [(K + Vector((0, 0, .16)), .28, .28), (K + (F - K) * .25, .24, .25), (K + (F - K) * .85, .19, .19), (F, .22, .22)], n=4, up=(0, 1, 0))
    tube(lg, [(K + (F - K) * .1 + Vector((.27, 0, 0)), .06), (K + (F - K) * .6 + Vector((.23, 0, 0)), .06)], n=4)   # piston on the outer side
    lathe(lg, [(0, .38, .38), (.1, .4, .4), (.2, .33, .33), (.3, .22, .22)], n=8, c=(F.x, F.y), cap0=FULL, cap1=FULL)   # round foot pad
    P.mirror('hip_' + k, 'hip_' + k[0] + 'R'); P.mirror('leg_' + k, 'leg_' + k[0] + 'R', 'hip_' + k[0] + 'R')
P.finish(describe='mechanical walker boss, giant war machine with a wide flat armoured hull on four heavy hydraulic legs arching to the knee and planting on round foot pads, domed gun turret with a glowing sensor band, twin long cannons, missile pods with tube grids on the sides, exhaust stacks',
         tags=['mech', 'walker', 'mechanical walker', 'boss', 'robot', 'machine', 'tank', 'war machine', 'quadruped', 'sci-fi', 'factory', 'military', 'monster', 'enemy'],
         solid=[3.2, 3.0, 2.6], made_for='sci-fi, factory and war levels: a giant final boss', rig='rigid_parts', offcentre=True)
