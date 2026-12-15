# Fallen log lying along X: bark tube, cut ends with growth rings, one branch stub.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _level_common import *
P = Prop('log', tex=(64, 32), budget=(30, 170))
b = P.part('bark', 'bark', '#5a3b26', island=(60, 60), round_=.5)
R = [xring(x, (0, .29), r, r * .96, n=8, mul=m) for x, r, m in [(-.85, .3, [1, 1.05, .95, 1, 1.05, 1, .95, 1]), (0, .27, None), (.85, .29, [1.05, 1, 1, .95, 1, 1.05, 1, .95])]]
skin(b, R)
b.tube([((.3, -.05, .45), .09, .09), ((.38, -.22, .72), .075, .075)], n=5, caps=(False, False))
w = P.part('wood', 'endgrain', '#b89a68', island=(30, 30))
flat(w, R[0]); flat(w, R[2]); flat(w, hring((.38, -.22, .72), .075, n=5))
P.finish(describe='fallen tree log lying on its side, bark cylinder with cut ends showing growth rings and a branch stub', tags=['log', 'trunk', 'timber', 'fallen', 'wood', 'forest', 'outdoor', 'seat', 'obstacle'], solid=[1.7, .55, .6], made_for='walled garden template')
