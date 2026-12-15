import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, short_hair, finish, CHIN
from ps1kit import Kit
from mathutils import Vector

K = Kit('p_squaregoatee', out('p_squaregoatee'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#a8754f', '#3b2514'
SIZE = float(os.environ.get('SQ_SIZE', '.275'))
body(K, skin=SKIN, top='#2a2a2e')
K.head('neck', CHIN, SIZE, width=SIZE * .93, depth=SIZE * .8, jaw=1.22, style='anime', nose=.7, mouth_w=.8, color=SKIN)
hp = K.parts['head']
vs = hp.verts
chin = min(v.z for v in vs)
top = max(v.z for v in vs)
H = top - chin
cx = sum(v.x for v in vs) / len(vs)
cy = (min(v.y for v in vs) + max(v.y for v in vs)) / 2


def band(z):
    return round((z - chin) / .006)


bins = {}
for v in vs:
    b = bins.setdefault(band(v.z), [1e-4, 1e-4, 1e-4])
    b[0] = max(b[0], abs(v.x - cx))
    b[1] = max(b[1], cy - v.y)
    b[2] = max(b[2], v.y - cy)

N, MIX = 3.2, .75
for v in vs:
    t = (v.z - chin) / H
    if t < .3:
        continue
    A, BF, BB = bins[band(v.z)]
    u = (v.x - cx) / A
    w = (v.y - cy) / (BF if v.y < cy else BB)
    e = math.hypot(u, w)
    if e < 1e-6:
        continue
    s = (abs(u) ** N + abs(w) ** N) ** (1 / N)
    k = 1 + (e / s - 1) * MIX * min(1.0, (t - .3) / .2)
    v.x = cx + (v.x - cx) * k
    v.y = cy + (v.y - cy) * k

for v in vs:
    t = (v.z - chin) / H
    if t > .95:
        v.z = chin + H * (.95 + (t - .95) * .5)

ears = K.parts.get('ears')
if ears:
    for sgn in (1, -1):
        side = [v for v in ears.verts if (v.x - cx) * sgn > 0]
        if not side:
            continue
        ec = Vector((sum(v.x for v in side), sum(v.y for v in side), sum(v.z for v in side))) / len(side)
        for v in side:
            d = Vector((v.x, v.y, v.z)) - ec
            v.x, v.y, v.z = ec.x + d.x * 1.3 + sgn * .012, ec.y + d.y * 1.15, ec.z + d.z * 1.3

short_hair(K, color=HAIR)
finish(K)
