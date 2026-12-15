# Treasure pedestal: a stepped round stone pedestal with a carved band, a velvet cushion on top holding a glowing orb relic.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('treasure_pedestal', 'prop', tex=(64, 64), budget=(90, 170))
s = P.part('stone', Sheet(grad=.3, noise=.1).line(0, .55, 1, .55, -.2, 1).grid(0, .6, 1, .75, 10, 1, -.15, .5, 1), '#a8a090', island=(50, 40))
lathe(s, [(0, .5), (.12, .5), (.14, .38), (.24, .38), (.26, .25), (.85, .2), (.9, .32), (.98, .32)], n=8, cap1=FULL)
c = P.part('cushion', 'fabric', '#8a1a2a', island=(20, 16))
lathe(c, [(.98, .2, .2), (1.03, .22, .22), (1.08, .15, .15)], n=4, sq=.4, phase=.5, cap1=FULL)
g = P.part('glow_relic', Sheet(grad=.4, noise=.05).ell(.2, .55, .45, .8, .3), '#ffd040', island=(20, 20), edge=0)
ball(g, (0, 0, 1.2), .12, n=6, rows=3)
P.finish(describe='treasure pedestal, stepped round stone pedestal with a carved band, velvet cushion on top holding a glowing orb relic',
         tags=['pedestal', 'treasure', 'relic', 'altar', 'dungeon', 'temple', 'artifact', 'goal', 'puzzle'], solid=[1.0, 1.32, 1.0], made_for='dungeon treasure rooms and temple goals')
