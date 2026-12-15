# p_longman: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# LONG STRAIGHT HAIR FOR A MAN, hanging straight and CLOSE: a centre parting, the shell cut at the jaw, a lock from
# each cheek that hugs the jaw and neck and falls to the shoulders just BEHIND them, and a broad back mass down to the
# shoulder blades. Nothing stands out from the head like pigtails.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish
from mathutils import Vector

K = donor('p_longman')
HAIR = '#5a4636'
K.hair(front=.8, side=.16, back=.12, fringe=.06, side_len=.05, back_len=.05, flare=.04, clump=2, jitter=.3,
       thick=.15, lift=.1, show_brows=True, seed=5, color=HAIR)
B = Vector(K.hair_point(180, .3, -.02))
tube(K, 'hair_back', [(tuple(B + Vector((0, -.015, .04))), .085, .045), (tuple(B + Vector((0, -.01, -.06))), .095, .04),
                      (tuple(B + Vector((0, .005, -.15))), .1, .034), (tuple(B + Vector((0, .03, -.23))), .09, .026),
                      (tuple(B + Vector((0, .04, -.28))), 0, 0)], n=6)
for sx, side in ((1, 'L'), (-1, 'R')):
    S = Vector(K.hair_point(80 * sx, .3, -.018))
    tube(K, 'hair_lock_' + side, [(tuple(S), .026, .04), (tuple(S + Vector((-sx * .006, .025, -.07))), .028, .04),
                                  (tuple(S + Vector((-sx * .016, .06, -.14))), .026, .034), (tuple(S + Vector((-sx * .02, .085, -.2))), .02, .026),
                                  (tuple(S + Vector((-sx * .022, .095, -.24))), 0, 0)], n=6)
finish(K)
