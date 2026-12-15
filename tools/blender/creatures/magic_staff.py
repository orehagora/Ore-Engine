# Magic staff: a long gnarled wooden shaft with a slight bend and two knots, a metal collar under the head, the top
# splitting into three curled claws that cradle a big glowing orb.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('magic_staff', 'pickup', tex=(32, 128), budget=(90, 170))
w = P.part('staff', 'bark', '#7a5232', island=(12, 80), round_=.3)
tube(w, [((0, 0, 0), .024, .024), ((.008, 0, .3), .028, .028), ((.004, .0, .58), .036, .034), ((-.008, 0, .9), .03, .03),
         ((.006, 0, 1.02), .032, .03), ((0, 0, 1.22), .028, .028)], n=5, cap0=FULL)
OC = Vector((0, 0, 1.39)); OR = .1
for k in range(3):   # claws: from the shaft top out and around the orb, tips curling in over it
    a = 2 * math.pi * k / 3 + .3; d = Vector((math.sin(a), -math.cos(a), 0))
    tube(w, [(Vector((0, 0, 1.22)) + d * .012, .026, .026), (OC + d * (OR + .03) + Vector((0, 0, -.06)), .024, .024), (OC + d * (OR + .02) + Vector((0, 0, .04)), .016, .016),
             (OC + d * (OR * .55) + Vector((0, 0, .1)), 0)], n=3, rect=(0, .85, 1, 1))
m = P.part('metal', 'metal', '#c8a040', island=(12, 8), streak=.2, bands=0)
lathe(m, [(1.17, .036), (1.215, .036), (1.23, .03)], n=6)
g = P.part('glow_tip', Sheet(grad=.3, noise=.05, round_=.3).ell(.55, .55, .75, .8, .3), '#60c8ff', island=(20, 16))
ball(g, OC, OR, n=7, rows=4)
P.finish(describe='magic staff, long gnarled wooden shaft with two knots and a slight bend, metal collar, top splitting into three curled claws that cradle a big glowing orb',
         tags=['staff', 'magic staff', 'wand', 'wizard', 'mage', 'weapon', 'magic', 'fantasy', 'collectible'], solid=None, made_for='any game: a magic weapon pickup', rig='rigid_parts')
