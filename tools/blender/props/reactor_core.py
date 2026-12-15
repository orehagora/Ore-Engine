# Reactor core: an eight-sided stepped plinth, a glowing core column inside a cage of six upright ribs with two
# clamping rings, a heavy domed cap with four coolant pipes curving down into the plinth.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('reactor_core', 'level_piece', tex=(128, 64), budget=(150, 320))
m = P.part('casing', Sheet(grad=.3, noise=.05).grid(0, 0, 1, 1, 8, 1, -.1, .85, .7).line(0, .5, 1, .5, -.2, 1), '#5a6270', island=(80, 40))
lathe(m, [(0, 1.5), (.35, 1.45), (.4, 1.2), (.7, 1.15), (.72, .7)], n=8, cap1=FULL)
lathe(m, [(3.0, .9), (3.4, .85), (3.75, .45), (3.85, 0)], n=8, cap0=FULL)
g = P.part('glow_core', Sheet(grad=.2, noise=.1).grid(0, 0, 1, 1, 1, 8, .25, 1, .4), '#40c0ff', island=(40, 60), edge=0)
lathe(g, [(.72, .48), (3.0, .48)], n=8)
r = P.part('ribs', 'metal', '#3a3c40', island=(40, 40), streak=.2)
for k in range(6):
    a = 2 * math.pi * k / 6; d = Vector((math.cos(a), math.sin(a), 0))
    beam(r, d * .66 + Vector((0, 0, .7)), d * .66 + Vector((0, 0, 3.02)), .1, .14, up=(0, 0, 1))
for z in (1.3, 2.4): lathe(r, [(z - .07, .72), (z + .07, .72)], n=8)
p = P.part('pipe', 'metal', '#8a8e92', island=(40, 30), streak=.3)
for k in range(4):
    a = 2 * math.pi * (k + .5) / 4; d = Vector((math.cos(a), math.sin(a), 0))
    tube(p, [(d * .55 + Vector((0, 0, 3.45)), .09), (d * 1.25 + Vector((0, 0, 3.0)), .1), (d * 1.35 + Vector((0, 0, .4)), .11)], n=4)
P.finish(describe='reactor core, eight-sided stepped plinth, glowing core column in a cage of six upright ribs with two clamping rings, heavy domed cap with four coolant pipes curving down into the plinth',
         tags=['reactor', 'core', 'power', 'generator', 'sci-fi', 'engine room', 'energy', 'spaceship', 'station', 'objective'], solid=[3.0, 3.85, 3.0],
         made_for='sci-fi engine rooms and bases: an objective to protect or destroy')
