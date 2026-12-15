# Hover mine: a floating armoured ball with a raised seam belt round its middle, eight blunt contact prongs sticking out
# all round (four on the upper half, four on the lower, staggered), a glowing warning light ring on the belt and a
# glowing beacon on top, a short thruster nozzle underneath. Hovers with the nozzle just off the ground.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
P = RProp('hover_mine', 'enemy', tex=(128, 128), budget=(300, 900))
HULL, DARK = '#5a6068', '#2e3036'
Z = .42; R = .26
b = P.part('body', Sheet(grad=.35, noise=.06, round_=.2).line(0, .3, 1, .3, -.25, 1).line(0, .7, 1, .7, -.25, 1).line(.25, 0, .25, 1, -.2, 1).line(.75, 0, .75, 1, -.2, 1), HULL, pivot=(0, 0, Z), island=(56, 44))
ball(b, (0, 0, Z), R, n=12, rows=6)
bt = P.part('belt', Sheet(grad=.2, noise=.06).grid(0, .1, 1, .9, 12, 1, -.3, .3, .8), DARK, parent='body', pivot=(0, 0, Z), island=(40, 8))
lathe(bt, [(Z - .05, R * 1.0), (Z - .04, R * 1.08), (Z + .04, R * 1.08), (Z + .05, R * 1.0)], n=12)
g = P.part('glow_light', Sheet(grad=.1, noise=.04).rect(0, .3, 1, .7, .3), '#ff3a20', parent='body', pivot=(0, 0, Z), island=(40, 6), edge=0)
lathe(g, [(Z - .015, R * 1.085), (Z + .015, R * 1.085)], n=12)
bc = P.part('glow_beacon', Sheet(grad=.2, noise=.04).ell(.2, .3, .7, .9, .3), '#ff6a30', parent='body', pivot=(0, 0, Z + R), island=(12, 12), edge=0)
lathe(bc, [(Z + R - .01, .05), (Z + R + .03, .05), (Z + R + .06, .035), (Z + R + .07, 0)], n=6)
pr = P.part('prongs', Sheet(grad=.4, noise=.06, round_=.3).rect(0, .75, 1, 1, .2), DARK, parent='body', pivot=(0, 0, Z), island=(20, 20))
for k in range(8):
    a = math.pi / 2 * (k // 2) + (math.pi / 4 if k % 2 else 0); el = math.radians(35 if k % 2 else -35)
    d = Vector((math.cos(a) * math.cos(el), math.sin(a) * math.cos(el), math.sin(el))); c = Vector((0, 0, Z))
    tube(pr, [(c + d * (R - .02), .045), (c + d * (R + .1), .03), (c + d * (R + .13), .045), (c + d * (R + .15), 0)], n=5)
th = P.part('thruster', Sheet(grad=-.2, noise=.06).rect(0, 0, 1, .3, -.3), DARK, parent='body', pivot=(0, 0, Z - R), island=(20, 14))
lathe(th, [(Z - R - .16, .08), (Z - R - .14, .1), (Z - R - .05, .08), (Z - R + .03, .06)], n=8)
P.finish(describe='hover mine, floating armoured ball with a raised seam belt, eight blunt contact prongs sticking out all round, glowing warning light ring and beacon on top, short thruster nozzle underneath',
         tags=['mine', 'hover mine', 'bomb', 'drone', 'robot', 'machine', 'floating', 'hovering', 'explosive', 'trap', 'sci-fi', 'space', 'underwater', 'monster', 'enemy'],
         solid=[.7, .7, .7], made_for='sci-fi, space and underwater levels: a drifting explosive trap', rig='rigid_parts')
