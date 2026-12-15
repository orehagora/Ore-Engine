# p_pirate: head donor, a weathered rugged man of about 45 with a full SHORT beard and moustache as their own part
# ('beard': takes a beard colour, "red beard"), the mouth left clear between them so the mouth frames show, and a
# black eye patch on a strap over his left eye (paint), on the shared plain body. Taken by compose as a face
# ("beard", "bearded"): the body's own hair and hat (dreadlocks, tricorn) go on it.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, plate
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_pirate', out('p_pirate'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, BEARD = '#b87e5a', '#2e2218', '#3a2818'
body(K, skin=SKIN, top='#6a5a48')
head(K, skin=SKIN, jaw=1.18, nose=1.35, nose_bend=.05)
short_hair(K, color=HAIR, front=.78, fringe=.1, side=.48, side_len=.05, crop=.6, seed=7)
surf, c = K._hp['surf'], K._hp['c']
def pt(yaw, t, out=.009):  # a point on the face pushed out from the skull's middle (under the chin: also down)
    p = Vector(surf(math.pi - math.radians(yaw), t)); d = Vector((p.x - c.x, p.y - c.y, 0)).normalized()
    return p + d * out + Vector((0, 0, -out * .8 if t < .05 else 0))
bd = K.part('beard', 'head', K.marks['mouth'], uv='front', color=BEARD, density=1.5)
# one grid over the jaw from sideburn to sideburn; quads over the mouth and the upper cheeks are left out, so the beard
# is cheeks + chin + a moustache with the mouth clear between them
Y = [-100, -76, -52, -30, -13, 0, 13, 30, 52, 76, 100]
T = [.42, .3, .25, .17, .1, .03, -.04]
G = [[pt(y, t, .006 + .006 * max(0, .3 - t)) for y in Y] for t in T]
def skip(y, t):
    return (abs(y) < 30 and .17 < t < .25) or (abs(y) < 52 and t > .3) or (abs(y) < 13 and t > .25)
for i in range(len(T) - 1):
    for j in range(len(Y) - 1):
        if skip((Y[j] + Y[j + 1]) / 2, (T[i] + T[i + 1]) / 2): continue
        bd.face([tuple(G[i][j]), tuple(G[i][j + 1]), tuple(G[i + 1][j + 1]), tuple(G[i + 1][j])])
finish(K)
