# Wooden coffin lying flat: six-sided outline widest at the shoulders, a plinth band at the foot of the walls, a lid
# with a bevelled moulded edge and a raised panel, two metal grab bars on each long side.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('coffin', 'prop', tex=(64, 64), budget=(90, 170))
OUT = [(0, 1.0), (.3, .95), (.36, .42), (.23, -1.0), (-.23, -1.0), (-.36, .42), (-.3, .95)]   # head at +Y, x half widths
ring = lambda k, z, dz=0: [Vector((x * k, y * (1 - (1 - k) * .3), z)) for x, y in OUT[1:]] if False else [Vector((x * k, y * (.94 + .06 * k), z)) for x, y in OUT[1:]]
w = P.part('wood', 'planks', '#5a3a28', island=(64, 40), n=3, dir='h', nails=False); TOPR = P.area('wood', (0, .6, 1, 1), 'planks', n=4, dir='v', nails=False)
skin(w, [ring(1.06, 0), ring(1.06, .07), ring(1.0, .09), ring(1.0, .4), ring(1.05, .42), ring(1.02, .5), ring(.9, .56)], (0, 0, 1, .6))
l = P.part('lid', 'planks', '#6a4632', island=(40, 50), n=4, nails=False)
skin(l, [ring(.9, .56), ring(.72, .58), ring(.7, .62)], (0, 0, 1, .3))
top = ring(.7, .62); l.face(top, [(.5 + q.x / 1.0, .3 + .7 * (q.y + 1) / 2) for q in top])
m = P.part('metal', 'metal', '#b0a080', island=(16, 20), streak=.2)
for sx in (-1, 1):
    for y in (.15, -.45):
        x = sx * (.36 * (1 - (.42 - y) / 1.42 * .36) + .07) if y < .42 else sx * .43
        beam(m, (x, y - .14, .24), (x, y + .14, .24), .03, .05)   # (end brackets dropped: 64 triangles over budget)
P.finish(describe='wooden coffin lying flat, six-sided outline widest at the shoulders, plinth band round the foot, bevelled lid with a raised panel, metal grab bars on the sides',
         tags=['coffin', 'casket', 'horror', 'vampire', 'crypt', 'graveyard', 'dark fantasy', 'undead', 'halloween'], solid=True,
         made_for='crypts, graveyards and haunted houses')
