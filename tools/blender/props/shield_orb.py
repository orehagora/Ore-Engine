# Shield orb pickup: a glowing ball held in a ring cage of three crossed metal bands, with a small heater-shield emblem
# floating in front of it.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('shield_orb', 'pickup', tex=(64, 64), budget=(40, 120))
g = P.part('glow_orb', Sheet(grad=.4, noise=.05).ell(.2, .55, .45, .8, .35), '#60b0ff', island=(30, 30), edge=0)
ball(g, (0, 0, .3), .2, n=6, rows=4)
m = P.part('band', 'metal', '#d8c070', island=(30, 20), streak=.1)
for k in range(2):
    a = math.pi / 2 * k; d = Vector((math.cos(a), math.sin(a), 0))
    sd = Vector((-d.y, d.x, 0)) * .02   # a flat band (tube bands cost 60 triangles each)
    pts = [Vector((0, 0, .3)) + d * .25 * math.cos(t) + Vector((0, 0, .25 * math.sin(t))) for t in (2 * math.pi * j / 10 for j in range(10))]
    for i in range(10): quad(m, [pts[i] - sd, pts[(i + 1) % 10] - sd, pts[(i + 1) % 10] + sd, pts[i] + sd])
s = P.part('emblem', Sheet(grad=.3, noise=.04).line(.5, .1, .5, .9, -.3, 1).line(.15, .6, .85, .6, -.3, 1), '#e8e8f0', island=(20, 20))
sh = [(-.09, .43), (.09, .43), (.09, .33), (0, .22), (-.09, .33)]
s.face([Vector((x, -.3, z)) for x, z in sh], [(.5 + x / .18, (z - .22) / .21) for x, z in sh])
s.face([Vector((x, -.3, z)) for x, z in sh][::-1], [(.5 + x / .18, (z - .22) / .21) for x, z in sh][::-1])
P.finish(describe='shield orb, glowing ball in a cage of crossed metal bands with a small shield emblem floating in front',
         tags=['shield', 'orb', 'armour', 'protection', 'power-up', 'pickup', 'buff', 'defence'], solid=True, rig='none',
         made_for='shield and armour power-ups in action and platformer games')
