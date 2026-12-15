# Star: a puffy five-pointed star standing upright, every point bevelled into a ridge that rises to a raised centre
# on both faces, every facet painted by the way it faces the light so the star sparkles.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('star', 'pickup', tex=(64, 32), budget=(60, 170))
RO, RI, D, Z = .2, .085, .07, .2
s = P.part('star', 'ramp', '#ffd028', island=(60, 16), base='plain', steps=6, lo=-.3, hi=.32)
out = [Vector((math.sin(math.pi * k / 5) * (RO if k % 2 == 0 else RI), 0, Z + math.cos(math.pi * k / 5) * (RO if k % 2 == 0 else RI))) for k in range(10)]
C = Vector((0, 0, Z))
for sg in (-1, 1):   # rim edge, a bevel ring, a ridge ring and the raised centre on each face
    ed = [q + Vector((0, sg * .016, 0)) for q in out]
    bev = [C + (q - C) * .8 + Vector((0, sg * D * .35, 0)) if k % 2 == 0 else C + (q - C) * .95 + Vector((0, sg * D * .3, 0)) for k, q in enumerate(out)]
    mid = [C + (q - C) * .45 + Vector((0, sg * D * .7, 0)) if k % 2 == 0 else C + (q - C) * .7 + Vector((0, sg * D * .6, 0)) for k, q in enumerate(out)]
    lskin(s, [out, ed, bev, mid, [C + Vector((0, sg * D, 0))]], C, steps=6)
P.finish(describe='puffy five-pointed star standing upright, bevelled points rising to a raised centre on both faces, sparkling facets',
         tags=['star', 'collectible', 'power-up', 'invincibility', 'bonus', 'score', 'magic', 'platformer'], solid=None, made_for='any game: a bonus or power-up', rig='rigid_parts')
