# Statue on a plinth: a tall moulded square plinth with a blank plaque, carrying an abstract robed figure (no one real):
# a long draped body tapering up to bowed shoulders, a smooth hooded head, and one arm raised holding a flame bowl.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('statue_plinth', 'level_piece', tex=(64, 64), budget=(100, 220))
pl = P.part('plinth', 'blocks', '#9a968e', island=(40, 40), rows=4, cols=2)
sq = lambda z, r: hring((0, 0, z), r, r, 4, sq=.01)
skin(pl, [sq(0, .7), sq(.25, .7), sq(.3, .55), sq(1.4, .5), sq(1.5, .62), sq(1.6, .62)], cap1=FULL)
pq = P.part('plaque', Sheet(grad=.2).outline(.06, .1, .94, .9, -.3, 1).line(.2, .5, .8, .5, -.25, 1), '#b8a060', island=(16, 10))
quad(pq, [(-.3, -.51, .7), (.3, -.51, .7), (.3, -.51, 1.0), (-.3, -.51, 1.0)])
s = P.part('figure', Sheet(grad=.4, noise=.12, round_=.35).grid(0, 0, 1, .7, 7, 1, -.12, .35, 1), '#c8c4bc', island=(50, 64))
Z = 1.6
lathe(s, [(Z, .42), (Z + .4, .34), (Z + 1.2, .26), (Z + 1.65, .3, .22), (Z + 1.75, .16), (Z + 1.8, .14), (Z + 2.0, .16, .17, (0, .02)), (Z + 2.2, .1, .12, (0, .03)), (Z + 2.28, 0, 0, (0, .04))], n=7)
tube(s, [((.24, 0, Z + 1.6), .08), ((.42, -.05, Z + 1.9), .07), ((.48, -.08, Z + 2.25), .06)], n=5)
tube(s, [((-.24, 0, Z + 1.6), .08), ((-.3, -.12, Z + 1.25), .07), ((-.12, -.25, Z + 1.15), .06)], n=5)
lathe(s, [(Z + 2.25, .04), (Z + 2.3, .16), (Z + 2.36, .17)], n=6, c=(.48, -.08), cap0=FULL)
P.finish(describe='statue on a plinth, tall moulded square plinth with a plaque carrying an abstract robed hooded figure with one arm raised holding up a bowl',
         tags=['statue', 'monument', 'plinth', 'sculpture', 'town', 'square', 'rpg', 'landmark', 'memorial'], solid=[1.4, 4.0, 1.4],
         made_for='town squares, temples and palace gardens')
