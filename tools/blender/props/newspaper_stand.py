# Newspaper vending box: steel cabinet on a post and foot plate, slanted front door with a window showing the stacked
# papers, coin box on top, pull handle, a header card above. Front faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('newspaper_stand', tex=(64, 64), budget=(90, 170))
b = P.part('body', Sheet(grad=.3).outline(0, 0, 1, 1, -.14, 1), '#c03020', island=(60, 40))
END = P.area('body', (.7, 0, 1, 1), Sheet(grad=.4).outline(.1, .1, .9, .9, -.15, 1)); SIDE = (0, 0, .7, 1)
pr = [(-.2, .45), (.22, .45), (.22, 1.15), (.0, 1.15), (-.2, .95)]                                          # (y, z) side outline: slanted front top
skin(b, [[(-.26, y, z) for y, z in pr], [(.26, y, z) for y, z in pr]], SIDE, cap0=END, cap1=END)
box(b, (-.12, -.02, 1.15), (.12, .2, 1.3), top=FULL)                                                        # coin box
m = P.part('metal', 'metal', '#2a2c30', island=(30, 12), streak=.2)
box(m, (-.22, -.2, 0), (.22, .2, .04), top=FULL); beam(m, (0, 0, .04), (0, 0, .45), .1, .1, caps=(False, False))
beam(m, (-.14, -.24, .9), (.14, -.24, .9), .03, .03)                                                        # door handle
beam(m, (-.05, -.03, 1.22), (.05, -.03, 1.22), .02, .05)                                                    # coin slot
beam(m, (-.26, -.215, .47), (.26, -.215, .47), .03, .04)                                                     # kick rail
pp = P.part('paper', Sheet(grad=.2).rect(.08, .6, .92, .9, -.35).grid(.08, .1, .92, .5, 2, 4, -.25, .85, .5), '#e8e4d8', island=(20, 14))
g = P.part('glass', glass_sheet(), '#9ab0b8', island=(14, 10))
q = [(-.26, -.2, .95), (.26, -.2, .95), (.26, 0, 1.15), (-.26, 0, 1.15)]
pane(pp, q, u0=.1, u1=.9, v0=.1, v1=.9, off=.012, centre=(0, 0, .8)); pane(g, q, u0=.06, u1=.94, v0=.06, v1=.94, off=.025, centre=(0, 0, .8))
pane(pp, [(-.26, -.2, .45), (.26, -.2, .45), (.26, -.2, .95), (-.26, -.2, .95)], u0=.12, u1=.88, v0=.3, v1=.82, off=.012, centre=(0, 0, .8))   # front page card
slab(b, [(-.26, .2, 1.15), (.26, .2, 1.15), (.26, .2, 1.42), (-.26, .2, 1.42)], (0, .03, 0), face=END)      # header card
P.finish(describe='newspaper vending box, steel cabinet on a post and foot plate, slanted glazed door showing stacked papers, coin box on top, header card',
         tags=['newspaper', 'news stand', 'vending box', 'paper', 'city', 'street', 'sidewalk', 'breakable'], solid=[.55, 1.42, .45],
         made_for='open world city sidewalks')
