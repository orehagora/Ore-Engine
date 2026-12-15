# Roast drumstick held up at a slant: a fat pear of meat with a crisp scored skin, narrowing to a bare bone that ends
# in a two-knob knuckle.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('food_drumstick', 'pickup', tex=(64, 32), budget=(90, 170))
d = Vector((.5, 0, .87)).normalized(); o = Vector((-.11, 0, .02)); at = lambda t: o + d * t
ms = Sheet(grad=-.3, round_=.3, noise=.16).ell(.3, .5, .55, .85, .22)
for v in (.3, .45, .6, .75): ms.line(.1, v, .9, v + .08, -.2, 1)
m = P.part('meat', ms, '#b8642a', island=(40, 30))
tube(m, [(at(0), 0), (at(.025), .065), (at(.09), .105), (at(.16), .11), (at(.23), .08), (at(.28), .04), (at(.3), .024)], n=7, up=(0, -1, 0))
b = P.part('bone', 'bone', '#f0e6cc', island=(24, 30), cracks=1)
tube(b, [(at(.29), .022), (at(.4), .02), (at(.43), .03)], n=5, up=(0, -1, 0), rect=(0, 0, 1, .5))
sd = Vector((d.z, 0, -d.x))
for sg in (-1, 1): ball(b, at(.445) + sd * sg * .028, .034, n=5, rows=3, rect=(0, .5, 1, 1))
P.finish(describe='roast drumstick held up at a slant, fat pear of meat with a crisp scored skin narrowing to a bare bone with a two-knob knuckle',
         tags=['drumstick', 'food', 'meat', 'chicken leg', 'health', 'heal', 'collectible'], solid=None, made_for='any game: food that heals', offcentre=True)
