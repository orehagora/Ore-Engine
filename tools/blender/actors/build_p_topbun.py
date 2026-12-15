# p_topbun: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# BUN ON TOP: hair pulled up tight (smooth sides, a short clean edge above the brows) into a round bun sitting on the
# crown, so it shows above the head from the front and the side.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, tube, finish
from mathutils import Vector

K = donor('p_topbun', woman=True)
K.hair(front=.7, side=.46, back=.3, fringe=.05, side_len=.03, back_len=0, thick=.17, lift=.09, clump=2, jitter=.35,
       show_brows=True, seed=2, color='#5a4636')
P = Vector(K.hair_point(160, .97, -.015))
tube(K, 'hair_bun', [(tuple(P), .03, .03), (tuple(P + Vector((0, -.004, .025))), .056, .052), (tuple(P + Vector((0, -.008, .06))), .064, .06),
                     (tuple(P + Vector((0, -.01, .095))), .05, .047), (tuple(P + Vector((0, -.01, .118))), .022, .02),
                     (tuple(P + Vector((0, -.01, .124))), 0, 0)], n=6)
finish(K)
