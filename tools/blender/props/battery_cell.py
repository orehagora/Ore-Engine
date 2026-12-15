# Battery cell pickup: a fat upright cylinder cell with metal end caps, a glowing core showing through four slots in
# the casing, and a small terminal knob on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('battery_cell', 'pickup', tex=(64, 64), budget=(40, 120))
m = P.part('caps', 'metal', '#9aa0a8', island=(30, 20), streak=.2)
lathe(m, [(0, .1), (.06, .12), (.08, .12)], n=8, cap0=FULL)
lathe(m, [(.42, .12), (.44, .12), (.5, .1)], n=8, cap1=FULL)
lathe(m, [(.5, .04), (.55, .04)], n=6, cap1=FULL)
c = P.part('casing', Sheet(grad=.2, noise=.05).grid(0, 0, 1, 1, 4, 1, -.6, .4, .8), '#2a3a5a', island=(40, 30))
lathe(c, [(.08, .115), (.42, .115)], n=8)
g = P.part('glow_core', Sheet(grad=.3, noise=.05).grid(0, 0, 1, 1, 1, 5, .3, 1, .5), '#40ffb0', island=(20, 30), edge=0)
for k in range(4):
    a = 2 * math.pi * (k + .5) / 4; d = Vector((math.cos(a), math.sin(a), 0)) * .118; sd = Vector((-d.y, d.x, 0)).normalized() * .03
    quad(g, [d - sd + Vector((0, 0, .13)), d + sd + Vector((0, 0, .13)), d + sd + Vector((0, 0, .37)), d - sd + Vector((0, 0, .37))])
P.finish(describe='battery cell, fat upright cylinder with metal end caps, glowing core showing through four slots, small terminal on top',
         tags=['battery', 'cell', 'power', 'energy', 'ammo', 'pickup', 'sci-fi', 'charge'], solid=True, rig='none',
         made_for='energy and ammo pickups in sci-fi and survival games')
