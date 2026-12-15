# Floor lever: stepped stone base with a dark slot and four corner bolts, two iron cheek plates holding the pivot pin,
# an iron handle leaning to one side (part `handle`, origin on the pin) with a collar and a round knob on top.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _rebuild_common import *
P = RProp('lever', 'level_piece', tex=(64, 32), budget=(90, 170))
PIV = Vector((0, 0, .2)); TOPB, SIDB = (0, 0, .5, 1), (.5, 0, 1, 1)
b = P.part('base', Sheet(grad=.3, noise=.18), '#8a8880', island=(40, 20))
P.area('base', TOPB, Sheet((-.3, -.225, .3, .225), grad=0, noise=.18).outline(-.3, -.225, .3, .225, -.2, 1).rect(-.17, -.035, .17, .035, -.45).outline(-.2, -.15, .2, .15, -.2, 1))
P.area('base', SIDB, Sheet(grad=.4, noise=.18).line(0, .5, 1, .5, -.2, 1))
for lo, hi in (((-.3, -.225, 0), (.3, .225, .08)), ((-.2, -.15, .08), (.2, .15, .16))):
    box(b, lo, hi, side=SIDB); proj(b, [(lo[0], lo[1], hi[2]), (hi[0], lo[1], hi[2]), (hi[0], hi[1], hi[2]), (lo[0], hi[1], hi[2])], TOPB, (-.3, -.225, .3, .225), (0, 1))
br = P.part('bracket', 'metal', '#4a4d52', island=(16, 12), streak=.2)
for y in (-.06, .06): slab(br, [(-.1, y - .012, .16), (.1, y - .012, .16), (.045, y - .012, .27), (-.045, y - .012, .27)], (0, .024, 0))
for sx, sy in ((-1, -1), (-1, 1), (1, -1), (1, 1)): disc(br, (sx * .25, sy * .18, .083), .028, (0, 0, 1), n=5)
tube(br, [(PIV + Vector((0, -.09, 0)), .022), (PIV + Vector((0, .09, 0)), .022)], n=4, cap0=FULL, cap1=FULL)
d = Vector((math.sin(math.radians(28)), 0, math.cos(math.radians(28))))
h = P.part('handle', Sheet(grad=.2, round_=.4, noise=.1), '#5a5d62', pivot=PIV, island=(10, 40))
tube(h, [(PIV - d * .03, .034), (PIV + d * .12, .03), (PIV + d * .5, .022), (PIV + d * .52, .034), (PIV + d * .56, .034), (PIV + d * .58, .02)], n=5, up=(0, -1, 0), cap0=FULL)
k = P.part('knob', Sheet(grad=.5, noise=.06).ell(.3, .55, .5, .8, .3), '#b8281e', parent='handle', pivot=PIV, island=(20, 16), edge=0)
ball(k, PIV + d * .64, .075, n=6, rows=4)
P.finish(describe='floor lever switch, stepped stone base with a slot and four corner bolts, two iron cheek plates with a pivot pin, iron handle leaning to one side with a collar and round knob',
         tags=['lever', 'switch', 'handle', 'mechanism', 'puzzle', 'trigger', 'dungeon', 'interact'], solid=[.6, .3, .45], made_for='dungeon and puzzle levels: opens doors, moves platforms', offcentre=True)
