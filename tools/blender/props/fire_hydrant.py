# Fire hydrant: flanged foot, stout barrel, collar and domed bonnet with a top nut, two side outlets and a bigger
# front outlet with caps.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('fire_hydrant', tex=(64, 64), budget=(90, 170))
b = P.part('body', Sheet(grad=.5, round_=0).line(0, .7, 1, .7, -.22, 1).line(0, .12, 1, .12, -.22, 1), '#c8281e', island=(50, 40))
lathe(b, [(0, .17), (.06, .17), (.08, .115), (.5, .115), (.53, .15), (.57, .14), (.68, .07), (.72, 0)], n=8)
c = P.part('cap', 'metal', '#9aa0a8', island=(24, 12), streak=.2)
for sg in (-1, 1): skin(c, [xring(sg * .08, (0, .4), .06, n=5), xring(sg * .2, (0, .4), .07, n=5)], cap1=FULL)
skin(c, [yring(-.08, (0, .36), .075, n=5), yring(-.22, (0, .36), .085, n=5)], cap1=FULL)
lathe(c, [(.7, .045), (.78, .045)], n=4, cap1=FULL)
P.finish(describe='fire hydrant, flanged foot, stout barrel with a collar and domed bonnet, top nut, two side outlets and a larger front outlet with caps',
         tags=['hydrant', 'fire hydrant', 'city', 'street', 'sidewalk', 'water', 'breakable'], solid=[.35, .78, .35],
         made_for='open world city sidewalks (knock it over for a water jet)')
