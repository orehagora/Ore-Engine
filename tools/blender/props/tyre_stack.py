# Tyre stack: four fat tyres piled into a barrier post, alternating two parts so every other tyre can be painted, a
# dark hole down the middle. Line them up for a tyre wall.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('tyre_stack', tex=(64, 32), budget=(90, 170))
T = lambda: Sheet(grad=.5, noise=.14).grid(0, .35, 1, .65, 16, 1, -.2, .45, 1).line(0, .82, 1, .82, .16, 1)
a = P.part('tyre', T(), '#2a2a2e', island=(50, 16)); b = P.part('tyre_alt', T(), '#e8e8e4', island=(50, 16))
for i in range(4):
    z = i * .22; p = a if i % 2 == 0 else b
    skin(p, [hring((0, 0, z), .27, n=8, phase=i * .5), hring((0, 0, z + .11), .33, n=8, phase=i * .5), hring((0, 0, z + .22), .27, n=8, phase=i * .5)])
skin(b, [hring((0, 0, .88), .27, n=8, phase=1.5), hring((0, 0, .88), .17, n=8, phase=1.5)], (0, .7, 1, 1))
h = P.part('hole', Sheet(grad=.1), '#0a0a0c', island=(8, 8)); flat(h, hring((0, 0, .875), .17, n=8, phase=1.5))
flat(a, hring((0, 0, 0), .27, n=8))
P.finish(describe='stack of four fat tyres piled into a barrier post, alternate tyres a second colour, dark hole down the middle',
         tags=['tyre', 'tire', 'tyre stack', 'tyre wall', 'barrier', 'racing', 'track', 'kart', 'circuit', 'bumper'], solid=[.66, .88, .66],
         made_for='racing and kart tracks: corner barriers')
