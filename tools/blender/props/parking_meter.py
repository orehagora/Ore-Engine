# Parking meter: twin heads on a T-bar on a slim post with a foot plate; each head has a rounded top, a dial window
# (glass) and a coin knob. Dials face -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('parking_meter', tex=(64, 32), budget=(90, 170))
m = P.part('metal', 'metal', '#70767e', island=(16, 60), streak=.3)
lathe(m, [(0, .09), (.03, .09), (.05, .035), (1.0, .03)], n=6)
beam(m, (-.2, 0, 1.0), (.2, 0, 1.0), .06, .06)
h = P.part('head', Sheet(grad=.4).outline(0, 0, 1, 1, -.15, 1), '#5a6068', island=(40, 30))
g = P.part('glass', glass_sheet().line(.5, .1, .7, .8, -.3, 1), '#c8d8e0', island=(12, 8))
pr = [(-.1, 1.03), (.1, 1.03), (.1, 1.26), (.07, 1.35), (0, 1.39), (-.07, 1.35), (-.1, 1.26)]             # (x offset, z): the head outline seen from the front
for cx in (-.2, .2):
    skin(h, [[(cx + x, -.06, z) for x, z in pr], [(cx + x, .06, z) for x, z in pr]], cap0=FULL, cap1=FULL)
    quad(g, [(cx - .07, -.068, 1.22), (cx + .07, -.068, 1.22), (cx + .06, -.068, 1.33), (cx - .06, -.068, 1.33)])
    box(m, (cx - .03, -.1, 1.1), (cx + .03, -.06, 1.16), top=FULL, bottom=FULL)                              # coin knob
P.finish(describe='twin parking meter, two round-topped heads with dial windows and coin knobs on a T-bar, slim post with a foot plate',
         tags=['parking meter', 'meter', 'city', 'street', 'sidewalk', 'coin', 'breakable', 'post'], solid=[.3, 1.4, .2],
         made_for='open world city sidewalks')
