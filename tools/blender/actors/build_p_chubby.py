# p_chubby: head donor, a big round friendly face (wide cheeks, a double chin) with a FULL bushy beard and moustache
# (part 'beard': takes a beard colour) falling a little below the chin, the mouth left clear, on the shared plain
# body. Taken by compose as a face ("big beard"; plain "beard" prefers p_pirate).
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_chubby', out('p_chubby'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, BEARD = '#d09a78', '#3a2618', '#3a2618'
body(K, skin=SKIN, top='#5a4a3a')
head(K, skin=SKIN, width=.24 * .98, jaw=1.55, nose=1.25)
hp = K.parts['head']; c = K._hp['c']; mz = K.marks['mouth'][2]
ez = K.marks['eye_L'][2]
def fat(v):  # big round cheeks bulging out below the eyes, a heavy double chin (the beard follows the same shape)
    z0 = v.z
    if z0 < ez - .01:
        k = min(1, (ez - .01 - z0) / .06)
        v.x = c.x + (v.x - c.x) * (1 + .3 * k)
        if v.y < c.y: v.y -= .018 * k
    if z0 < mz + .01: v.x = c.x + (v.x - c.x) * 1.08  # jowls hanging out past the jaw
    if z0 < mz - .02: v.z -= .016; v.x = c.x + (v.x - c.x) * 1.06
    return v
for v in hp.verts: fat(v)
short_hair(K, color=HAIR, front=.78, fringe=.06, side=.48, side_len=.05, thick=.15, jitter=.4, clump=1.4, seed=3)
surf = K._hp['surf']
def pt(yaw, t, out):
    if t < .06:  # below the chin the beard hangs as wide as the jaw (the skull narrows to a point there)
        p = pt(yaw, .1, out)  # already fattened
        return Vector((c.x + (p.x - c.x) * (.92 + t * 1.2), p.y + .006, p.z + (t - .1) * .24 * .8))
    p = Vector(surf(math.pi - math.radians(yaw), t)); d = Vector((p.x - c.x, p.y - c.y, 0)).normalized()
    p = fat(p)  # follow the fattened face
    return p + d * out + Vector((0, 0, -out * .8 if t < .05 else 0))
bd = K.part('beard', 'head', K.marks['mouth'], uv='front', color=BEARD, density=1.5)
Y = [-100, -76, -52, -30, -13, 0, 13, 30, 52, 76, 100]
T = [.42, .33, .28, .15, .09, .02, -.08, -.16]
def off(y, t): return .01 + .02 * max(0, .3 - t) + .012 * max(0, math.cos(math.radians(y))) * (t < .1)  # bushier low and in front
G = [[pt(y, t, off(y, t)) for y in Y] for t in T]
for j, y in enumerate(Y):  # the bottom rows fall forward and down into a full rounded end
    G[-1][j] += Vector((0, -.008, -.012 * (.6 + .4 * math.cos(math.radians(y)))))
def skip(y, t):
    return (abs(y) < 30 and .15 < t < .28) or (abs(y) < 52 and t > .33) or (30 <= abs(y) < 52 and t > .28)  # the moustache runs unbroken under the nose
for i in range(len(T) - 1):
    for j in range(len(Y) - 1):
        if skip((Y[j] + Y[j + 1]) / 2, (T[i] + T[i + 1]) / 2): continue
        bd.face([tuple(G[i][j]), tuple(G[i][j + 1]), tuple(G[i + 1][j + 1]), tuple(G[i + 1][j])])
finish(K)
