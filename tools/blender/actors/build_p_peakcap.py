# p_peakcap: part donor, a peaked uniform cap (part 'hat', children 'visor' and 'badge') on the shared plain body.
# A straight band sitting level just above the brows, then a crown flaring out clearly WIDER than the band with a
# flat top raised at the front, a shiny black visor (own part: keeps black when the cap is recoloured) and a plain
# oval badge plate on the crown front (own part, gold, no emblem). Hair tucked under: no fringe over the eyes.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, hatring, plate
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_peakcap', out('p_peakcap'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, CAP, VISOR, BADGE = '#c8916c', '#3a2a1e', '#22284a', '#141418', '#c9a23a'
body(K, skin=SKIN, top='#3a4058')
head(K, skin=SKIN, jaw=1.08)
short_hair(K, color=HAIR, fringe=0)
c0, rx, ry = hatring(K, .7)
top = Vector(K.hair_point(0, 1.0)).z
zc = max(c0.z + .066, top + .006) - c0.z  # crown edge height above the band's bottom
hat = K.part('hat', 'head', tuple(c0), uv='tube', color=CAP)
f = Vector((0, -.012, 0))  # the crown sits a little forward
hat.tube([(tuple(c0), rx, ry), (tuple(c0 + Vector((0, 0, .036))), rx, ry), (tuple(c0 + Vector((0, 0, .042))), rx * 1.03, ry * 1.03),
          (tuple(c0 + f + Vector((0, 0, zc))), rx * 1.52, ry * 1.4), (tuple(c0 + f + Vector((0, 0, zc + .012))), rx * 1.45, ry * 1.34),
          (tuple(c0 + f + Vector((0, 0, zc + .016))), 0, 0)], n=10, caps=(False, False))
for v in hat.verts:  # the crown's front rises (the classic forward tilt), the back stays low
    if v.z > c0.z + .05: v.z += .018 * max(0, (c0.y - v.y) / (ry * 1.3))
# the visor: a curved peak out of the band's front, sloping down, two-sided so it is solid from below
vs = K.part('visor', 'hat', tuple(c0 + Vector((0, -ry, 0))), uv='top', color=VISOR)
def e(deg, k, d, dz): a = math.radians(deg); return (c0.x + rx * k * math.sin(a), c0.y - ry * k * math.cos(a) - d, c0.z + dz)
A = [-70, -40, -14, 14, 40, 70]
plate(vs, [[e(a, 1.02, 0, .004) for a in A], [e(a, 1.02, .065 * math.cos(math.radians(a)) ** .6, -.016) for a in A]], t=.003)
# the badge: a small plain oval plate on the crown's front, a little proud of the cloth
kz = .5; bz = c0.z + .042 + kz * (zc - .042)  # the badge lies on the crown's flaring front, tilted with it
fy = ry * (1.03 + .37 * kz); bz += .018 * fy / (ry * 1.3); by = c0.y - .012 * kz - fy - .006
slope = .37 * ry / (zc - .042)  # how far the crown's front moves forward per metre up
bg = K.part('badge', 'hat', (0, by, bz), uv='front', color=BADGE)
pts = [(.026 * math.cos(math.radians(a)), by - .018 * math.sin(math.radians(a)) * slope, bz + .018 * math.sin(math.radians(a))) for a in range(0, 360, 45)]
bg.face(pts[::-1])
finish(K)
