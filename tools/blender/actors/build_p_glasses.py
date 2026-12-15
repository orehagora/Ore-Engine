# p_glasses: part donor, thin ROUND wire glasses (part 'glasses': two rims, a bridge, two arms to the ears) standing
# about 1.5 cm in front of the eyes, on the shared plain body with a man's face. Taken by compose as the "glasses"
# slot (sidecar glasses_tags), fitted to any head by the head's size, worn together with any hat.
# build_p_glasses_square.py / build_p_sunglasses.py run this file with SHAPE = 'square' / 'sun': the same part with
# the same vertex layout (the island is fixed, so all three share one painted sheet); 'sun' adds dark lens plates.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
SHAPE = globals().get('SHAPE', 'round')
NAME = {'round': 'p_glasses', 'square': 'p_glasses_square', 'sun': 'p_sunglasses'}[SHAPE]
K = Kit(NAME, out(NAME), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, FRAME = '#c8916c', '#4a3626', '#2a2a2e'
body(K, skin=SKIN, top='#5a6a5e')
head(K, skin=SKIN, jaw=1.02)
short_hair(K, color=HAIR)
gl = K.part('glasses', 'head', K.marks['nose'], uv='front', color=FRAME, island=(24, 8))
N = 10
def rim(eye, r):  # 8 points round a lens centre: a circle, or a rounded rectangle for 'square'
    pts = []
    for i in range(N):
        a = 2 * math.pi * i / N + math.pi / N
        x, z = math.cos(a), math.sin(a)
        if SHAPE != 'round':  # a rounded rectangle, wider than tall
            k = 1 / max(abs(x), abs(z)) ** .85; x, z = x * k * 1.18, z * k * .82
        pts.append(eye + Vector((x * r, 0, z * r)))
    return pts
R = .022 if SHAPE == 'round' else .021
for sx in (1, -1):
    e = Vector(K.marks['eye_L' if sx > 0 else 'eye_R']) + Vector((0, -.016, 0))
    o, i = rim(e, R + .0035), rim(e, R)
    for k in range(N):
        gl.face([tuple(o[k]), tuple(o[(k + 1) % N]), tuple(i[(k + 1) % N]), tuple(i[k])])
    if SHAPE == 'sun':  # a dark lens plate filling the rim
        gl.face([tuple(p) for p in i])
    # the arm: from the rim's outer edge back along the side of the head to the top of the ear
    ear = Vector(K.marks['ear_L']); ear.x *= sx
    a0 = e + Vector((sx * (R + .003) * (1.18 if SHAPE != 'round' else 1), 0, .004))
    a1 = Vector((ear.x + sx * .006, ear.y - .01, ear.z + .016))
    gl.face([tuple(a0), tuple(a1), tuple(a1 + Vector((0, 0, .005))), tuple(a0 + Vector((0, 0, .005)))])
# the bridge over the nose
eL, eR = (Vector(K.marks[n]) + Vector((0, -.016, 0)) for n in ('eye_L', 'eye_R'))
w = R * (1.18 if SHAPE != 'round' else 1)
b0, b1 = eL - Vector((w, 0, -.004)), eR + Vector((w, 0, .004))
mid = (b0 + b1) / 2 + Vector((0, -.003, .004))
gl.face([tuple(b0), tuple(mid), tuple(mid + Vector((0, 0, .004))), tuple(b0 + Vector((0, 0, .004)))])
gl.face([tuple(mid), tuple(b1), tuple(b1 + Vector((0, 0, .004))), tuple(mid + Vector((0, 0, .004)))])
finish(K)
