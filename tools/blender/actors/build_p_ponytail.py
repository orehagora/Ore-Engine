# p_ponytail: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# LONG HIGH PONYTAIL: hair pulled back tight from the face (a short clean fringe edge above the brows), a tie on the
# crown, and a long 6-sided tail (about 35 cm) that rises, arcs over and swings down to the character's LEFT side,
# so it shows past the cheek and neck from the front and from the side, ending behind the left shoulder.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish
from mathutils import Vector

K = donor('p_ponytail', woman=True)
HAIR = '#5a4636'
K.hair(front=.82, side=.5, back=.3, fringe=.06, side_len=.03, back_len=0, thick=.14, lift=.08, clump=2, jitter=.35,
       show_brows=True, seed=2, color=HAIR)
P = Vector(K.hair_point(180, .9, -.012))
tube(K, 'hair_tie', [(tuple(P), .03, .03), (tuple(P + Vector((0, .025, .03))), .033, .033),
                     (tuple(P + Vector((0, .04, .045))), 0, 0)], n=6, caps=(False, False))
tube(K, 'ponytail', [(tuple(P + Vector((0, .03, .035))), .03, .028), (tuple(P + Vector((.01, .07, .06))), .05, .044),
                     (tuple(P + Vector((.05, .115, .02))), .056, .046), (tuple(P + Vector((.11, .13, -.08))), .055, .044),
                     (tuple(P + Vector((.16, .11, -.19))), .048, .038), (tuple(P + Vector((.185, .09, -.3))), .036, .03),
                     (tuple(P + Vector((.19, .085, -.39))), 0, 0)], n=6)
finish(K)
