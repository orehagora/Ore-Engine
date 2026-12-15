# Weapon rack: an A-shaped wooden stand with two notched cross rails holding a spear, a halberd-like pole axe and two
# swords upright, a shield hung on the side.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('weapon_rack', 'prop', tex=(64, 64), budget=(90, 200))
w = P.part('wood', 'bark', '#6a4a30', island=(30, 40), round_=.2)
for x in (-.6, .6):
    beam(w, (x, -.3, 0), (x, 0, 1.4), .07, .07); beam(w, (x, .3, 0), (x, 0, 1.4), .07, .07)
for z, y in ((.35, -.2), (1.1, -.05)): beam(w, (-.65, y, z), (.65, y, z), .08, .06)
sh = P.part('shaft', 'bark', '#9a7048', island=(16, 40), round_=.2)
m = P.part('blades', 'metal', '#c8ccd0', island=(30, 30), streak=.2)
for x, kind in ((-.4, 'spear'), (-.13, 'sword'), (.13, 'sword'), (.4, 'axe')):
    if kind == 'sword':
        tube(m, [((x, -.12, .12), .055, .012), ((x, -.12, .95), .045, .012), ((x, -.12, 1.08), 0)], n=4)
        beam(sh, (x - .12, -.12, .12), (x + .12, -.12, .12), .04, .04); tube(sh, [((x, -.12, .05), .018), ((x, -.12, -.12 + .12), .018)], n=3)
    else:
        tube(sh, [((x, -.1, 0), .022), ((x, -.05, 1.7), .02)], n=4)
        if kind == 'spear': tube(m, [((x, -.05, 1.7), .035, .01), ((x, -.05, 1.95), 0)], n=4)
        else: quad(m, [(x, -.06, 1.45), (x + .22, -.06, 1.4), (x + .22, -.06, 1.7), (x, -.06, 1.65)])
s = P.part('shield', Sheet(grad=.3, noise=.08).ell(.4, .4, .6, .6, .3).outline(.02, .02, .98, .98, -.3, 2), '#2a4a8a', island=(20, 20))
disc(s, (.7, -.05, .8), .28, (1, 0, 0), n=8)
P.finish(describe='weapon rack, A-shaped wooden stand with two cross rails holding a spear, a pole axe and two swords upright, a round shield hung on the side',
         tags=['weapon rack', 'weapons', 'armoury', 'swords', 'spear', 'dungeon', 'castle', 'barracks', 'medieval'], solid=[1.4, 1.95, .7], made_for='armouries, barracks and dungeon guard rooms')
