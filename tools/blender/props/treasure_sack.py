# Treasure sack pickup: a fat cloth sack slumped on its base, tied at the neck with a cord, a frilled top, with coins
# spilling out at its foot.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('treasure_sack', 'pickup', tex=(64, 64), budget=(40, 120))
s = P.part('sack', 'fabric', '#a88a5a', island=(40, 40))
lathe(s, [(0, .16), (.16, .25), (.3, .17), (.38, .07), (.4, .06), (.44, .1), (.48, .08, .08, (.01, 0))], n=7, mul=[1, 1.05, .95, 1.08, .97, 1.03, .96], cap0=FULL)
c = P.part('cord', 'rope', '#5a3a20', island=(16, 8))
lathe(c, [(.37, .08), (.41, .08)], n=7)
g = P.part('coins', Sheet(grad=.2, noise=.04).ell(.15, .15, .85, .85, .25).ell(.3, .3, .7, .7, -.15), '#e8c040', island=(16, 16), edge=0)
rnd = random.Random(6)
for k in range(4):
    c0 = Vector((rnd.uniform(-.18, .22), -.28 - rnd.uniform(0, .08), .012 + k * .004)); disc(g, c0, .05, (rnd.uniform(-.2, .2), 0, 1), n=6)
P.finish(describe='treasure sack, fat cloth sack slumped on its base, tied at the neck with a cord, frilled top, coins spilling at its foot',
         tags=['treasure', 'sack', 'bag', 'loot', 'money', 'gold', 'coins', 'pickup', 'rpg'], solid=True, rig='none',
         made_for='loot pickups in RPG and adventure games')
