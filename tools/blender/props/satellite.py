# Satellite: a boxy foil-wrapped body, two long solar wings on booms, a dish antenna on top and a thin aerial.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('satellite', 'prop', tex=(64, 64), budget=(60, 170))
b = P.part('body', Sheet(grad=.2, noise=.2).grid(0, 0, 1, 1, 3, 3, .12, .9, .9), '#d8b040', island=(30, 30))
pbox(b, (-.4, -.4, 0), (.4, .4, .9)); quad(b, [(-.4, -.4, 0), (-.4, .4, 0), (.4, .4, 0), (.4, -.4, 0)])
s = P.part('panel', Sheet(grad=.1, noise=.04).rect(0, 0, 1, 1, -.4).grid(0, 0, 1, 1, 6, 3, .15, .85, .8), '#2a4a8a', island=(50, 20), edge=0)
m = P.part('boom', 'metal', '#c8ccd0', island=(14, 20), streak=.1)
for sg in (-1, 1):
    beam(m, (sg * .4, 0, .45), (sg * .7, 0, .45), .05, .05)
    for y in (-.01, .01): quad(s, [(sg * .7, y, .15), (sg * 2.3, y, .15), (sg * 2.3, y, .75), (sg * .7, y, .75)] if sg * (1 if y < 0 else -1) > 0 else [(sg * 2.3, y, .15), (sg * .7, y, .15), (sg * .7, y, .75), (sg * 2.3, y, .75)])
d = P.part('dish', Sheet(grad=0, noise=.05).ell(.4, .4, .6, .6, -.3), '#e8e8e8', island=(20, 20))
lathe(d, [(1.0, .05), (1.15, .3), (1.22, .38)], n=8, cap0=FULL)
tube(m, [((0, 0, .9), .03), ((0, 0, 1.0), .03)], n=4); tube(m, [((.3, .3, .9), .01), ((.3, .3, 1.6), .008)], n=3)
P.finish(describe='satellite, boxy foil-wrapped body, two long solar panel wings on booms, dish antenna on top and a thin aerial',
         tags=['satellite', 'space', 'orbit', 'sci-fi', 'solar panels', 'probe', 'communications'], solid=[4.6, 1.6, .8], made_for='space levels and sci-fi skies')
