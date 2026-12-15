# p_wizhat: part donor, a floppy WIDE-brimmed wizard hat (part 'hat', child 'band') on the shared plain body.
# Brim radius about twice the head's, the brim edge sagging and wavy; a tall cone bent back at two thirds, the tip
# drooping; a band just above the brim (own part, keeps its leather colour). Taken by compose as "wide wizard hat".
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_wizhat', out('p_wizhat'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, HAT, BAND = '#c08a6a', '#9a9690', '#2e3a78', '#4a3422'
body(K, skin=SKIN)
head(K, skin=SKIN, jaw=.95, nose=1.4)
short_hair(K, color=HAIR)
SIT = .85
H = K._hp['H']
def ring(t, o=.006):
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    return Vector(((L.x + R.x) / 2, (F.y + B.y) / 2, max(L.z, F.z, B.z))), (L.x - R.x) / 2 * 1.1, (B.y - F.y) / 2 * 1.1
c0, rx, ry = ring(SIT)
K._hair['hat'] = SIT + .04  # the kit presses the hair flat under the band (as K.hat does)
top = Vector(K.hair_point(0, 1.0)).z + .015
hat = K.part('hat', 'head', tuple(c0), uv='tube', color=HAT)
R = .34  # brim radius: about twice the head's half width with hair
path = [(c0 + Vector((0, .005, -.026)), R, R * .96), (c0 + Vector((0, 0, -.006)), rx * 1.9, ry * 1.9),
        (c0 + Vector((0, 0, -.004)), rx * 1.03, ry * 1.03), (c0 + Vector((0, 0, max(top - c0.z, .06) * .5)), rx * .94, ry * .94),
        (c0 + Vector((0, .015, top - c0.z + .09)), rx * .68, ry * .68), (c0 + Vector((.01, .04, top - c0.z + .2)), rx * .42, ry * .42),
        (c0 + Vector((.05, .11, top - c0.z + .28)), rx * .22, ry * .22), (c0 + Vector((.12, .2, top - c0.z + .22)), 0, 0)]  # bent back and to one side
hat.tube([(tuple(p), a, b) for p, a, b in path], n=10, caps=(False, False))
for v in hat.verts:  # a soft floppy brim: the edge waves and sags more at the sides
    d = math.hypot(v.x - c0.x, v.y - c0.y)
    if d > rx * 1.5 and v.z < c0.z - .01:
        a = math.atan2(v.x - c0.x, v.y - c0.y)
        v.z += .012 * math.sin(a * 3 + .5) - .032 * abs(math.sin(a)) ** 2 + .034 * max(0, -math.cos(a)) ** 1.5  # front edge lifted: eyes stay in view
# the band: a ring standing just proud of the hat's wall above the brim
bd = K.part('band', 'hat', tuple(c0), uv='tube', color=BAND)
bd.tube([(tuple(c0 + Vector((0, 0, -.002))), rx * 1.08, ry * 1.08), (tuple(c0 + Vector((0, 0, .03))), rx * 1.0, ry * 1.0)], n=10, caps=(False, False))
finish(K)
