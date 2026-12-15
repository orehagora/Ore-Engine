# Solar panel array: a row of four tilted dark solar panels on a steel rack of legs and rails.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('solar_array', 'level_piece', tex=(64, 64), budget=(60, 200))
s = P.part('panel', Sheet(grad=.2, noise=.03).rect(0, 0, 1, 1, -.4).grid(0, 0, 1, 1, 4, 6, .15, .9, .88).outline(0, 0, 1, 1, .3, 1), '#2a3a6a', island=(50, 40), edge=0)
m = P.part('rack', 'metal', '#a8acb0', island=(20, 30), streak=.2)
for k in range(4):
    x0 = -2.0 + k * 1.0
    quad(s, [(x0 + .03, -.5, .5), (x0 + .97, -.5, .5), (x0 + .97, .4, 1.1), (x0 + .03, .4, 1.1)])
for x in (-1.9, 0, 1.9):
    beam(m, (x, -.45, 0), (x, -.45, .5), .06, .06); beam(m, (x, .35, 0), (x, .35, 1.05), .06, .06)
for y, z in ((-.47, .47), (.37, 1.05)): beam(m, (-2.0, y, z), (2.0, y, z), .05, .05)
P.finish(describe='solar panel array, row of four tilted dark grid panels on a steel rack of legs and rails',
         tags=['solar panel', 'solar', 'energy', 'power', 'sci-fi', 'base', 'outpost', 'roof'], solid=[4.0, 1.1, 1.0], made_for='sci-fi outposts and modern rooftops')
