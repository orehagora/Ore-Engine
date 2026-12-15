# p_maidband: part donor, a white frilled maid headband (part 'hat': a band across the top of the head from ear to
# ear, a little in front of the crown, with a ruffled frill standing up along it), on the shared plain body with a
# young woman's head and short hair.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, plate
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_maidband', out('p_maidband'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, LACE = '#e0a88a', '#3a2a22', '#e8e4dc'
body(K, skin=SKIN, top='#2a2a30')
head(K, skin=SKIN, woman=True)
short_hair(K, color=HAIR, front=.72, fringe=.16, side=.38, back=.16, side_len=.12, crop=0, thick=.15)
hp = lambda y, t, o=0.0: Vector(K.hair_point(y, t, o))
# the band path: over the head from one ear to the other, tilted forward of the crown
S = [(90, .55), (90, .72), (72, .86), (45, .93), (20, .96), (0, .965), (-20, .96), (-45, .93), (-72, .86), (-90, .72), (-90, .55)]
base = [hp(y, t, .004) + Vector((0, -.022, 0)) for y, t in S]
band = K.part('hat', 'head', tuple(hp(0, 1.0)), uv='tube', color=LACE)
band.tube([(tuple(p), .008, .005) for p in base], n=4, caps=(False, False))
# the frill: a ruffle standing up and a little forward along the band, its top edge scalloped
c = K._hp['c']
top = []
for k, p in enumerate(base[1:-1]):
    up = (p - Vector((c.x, c.y, c.z - .03))).normalized()
    top.append(p + up * (.032 if k % 2 == 0 else .022) + Vector((0, -.006, 0)))
plate(band, [[tuple(p) for p in base[1:-1]], [tuple(p) for p in top]], t=.002)
finish(K)
