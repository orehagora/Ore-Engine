# Bow: a recurve bow standing upright, two long flat limbs curving away from a thick wrapped grip and flicking back
# at the tips, a thin string from tip to tip.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('bow', 'pickup', tex=(32, 128), budget=(90, 170))
Z0 = .56   # the grip's middle; the bow stands on its lower tip
# (height from the middle, x of the limb's centre, half thickness in X, half width in Y): belly towards +X
L = [(0, 0, .034, .036), (.08, -.006, .03, .036), (.18, -.045, .024, .034), (.3, -.11, .02, .03), (.42, -.17, .017, .026), (.5, -.18, .014, .02), (.55, -.13, .01, .014)]
b = P.part('bow', Sheet(grad=0, noise=.1, streak=.25).line(.5, 0, .5, 1, .15, 1), '#7a4a26', island=(10, 70))
path = [((x, 0, Z0 - z), rx, ry) for z, x, rx, ry in reversed(L)] + [((x, 0, Z0 + z), rx, ry) for z, x, rx, ry in L[1:]]
tube(b, path, n=4)
g = P.part('grip', Sheet(grad=.2, noise=.06).grid(0, 0, 1, 1, 1, 7, -.25, 1, .5), '#4a3020', island=(10, 18))
tube(g, [((.002, 0, Z0 - .09), .032, .034), ((.008, 0, Z0), .038, .038), ((.002, 0, Z0 + .09), .032, .034)], n=6, cap0=FULL, cap1=FULL)
s = P.part('string', Sheet(grad=0, noise=.04), '#e8e0c8', island=(4, 40))
top, bot = Vector((L[-2][1] - .002, 0, Z0 + L[-2][0])), Vector((L[-2][1] - .002, 0, Z0 - L[-2][0]))
beam(s, bot, top, .006, .006)
P.finish(describe='recurve bow standing upright, two long flat limbs curving away from a thick wrapped grip and flicking back at the tips, thin string',
         tags=['bow', 'recurve bow', 'archery', 'weapon', 'ranged', 'hunter', 'fantasy', 'collectible'], solid=None, made_for='any game: a ranged weapon pickup', rig='rigid_parts', offcentre=True)
