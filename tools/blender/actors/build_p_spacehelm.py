# p_spacehelm: part donor, a round astronaut helmet (part 'hat': a bubble shell well clear of the head, open over the
# whole face, a thick neck ring below the chin) with a clear glass visor suggested by two pale reflection streaks set
# 1.5-3 cm in front of the face, clear of the eyes (child 'glass', keeps its colour), on the shared plain body with a
# young woman's head and short hair. The hair stays visible inside the helmet.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish, hatring
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_spacehelm', out('p_spacehelm'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, SHELL, GLASS = '#e0a88a', '#5a3a26', '#d8d6d0', '#a8c8d8'
body(K, skin=SKIN, top='#c8c8c4', trous='#b8b8b4', boot='#5a5a60')
head(K, skin=SKIN, woman=True)
short_hair(K, color=HAIR, front=.72, fringe=.16, side=.4, back=.2, side_len=.1, crop=0)
def ring(t, o, k):  # a ring round the hair's outline, centred, NOT pressing the hair (it stays visible inside)
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    return Vector(((L.x + R.x) / 2, (F.y + B.y) / 2 - .01, max(L.z, F.z, B.z))), (L.x - R.x) / 2 * k, (B.y - F.y) / 2 * k
top = Vector(K.hair_point(0, 1.0)).z + .045
r9, r8, r5, r2, r0 = ring(.95, .05, 1.02), ring(.82, .05, 1.26), ring(.55, .05, 1.34), ring(.28, .05, 1.3), ring(.05, .035, 1.18)
hm = K.part('hat', 'head', tuple(r5[0]), uv='tube', color=SHELL)
cx, cy = r5[0].x, r5[0].y
T = lambda r: (tuple(r[0]), r[1], r[2])
m = r5  # the widest ring; above it a true dome up to the top, open over the face from the brow down
dome = [(tuple(m[0] + (Vector((cx, cy + .01, top)) - m[0]) * f), m[1] * math.sqrt(1 - f * f), m[2] * math.sqrt(1 - f * f)) for f in (.93, .75, .45)]
hm.tube([((cx, cy + .01, top), 0, 0)] + dome + [T(r5), T(r2), T(r0)], n=10, caps=(False, False), gap=([3, 4, 5], 3))
nz = r0[0].z - .07
hm.tube([T(r0), ((cx, cy + .01, nz + .03), .125, .118), ((cx, cy + .01, nz), .13, .122), ((cx, cy + .01, nz - .05), .14, .13)], n=10, caps=(False, False))  # the neck ring, a deep collar down onto the shoulders
# the glass: two pale reflection streaks across the opening, in front of the face, away from the eyes, then the pane
gl = K.part('glass', 'hat', K.marks['nose'], uv='front', color=GLASS, island=(12, 10))
fy = min(v.y for v in K.parts['head'].verts) - .03  # 3 cm in front of the nose tip
eL = Vector(K.marks['eye_L']); br = Vector(K.marks['brow'])
for (x0, z0), (x1, z1), w in (((-.075, br.z + .045), (-.01, br.z + .075), .012), ((.05, eL.z - .085), (.085, eL.z - .03), .009)):
    gl.face([(x0, fy + .006, z0), (x1, fy, z1), (x1, fy, z1 - w), (x0, fy + .006, z0 - w)])
# the pane itself: a curved sheet of glass filling the face opening on the shell's surface (see-through in the game:
# ps1_actor.gd draws parts named 'glass' with ps1/p_glass.gdshader; the painted streaks show as bright reflections)
def on_shell(yaw, t, k):
    cc, ax, ay = ring(t, .05, k); a = math.radians(yaw)
    return (cc.x + ax * math.sin(a) * .97, cc.y - ay * math.cos(a) * .99, cc.z)
from _p_body import plate
plate(gl, [[on_shell(y, t, k) for y in (-60, -30, 0, 30, 60)] for t, k in ((.86, 1.2), (.68, 1.28), (.45, 1.33), (.22, 1.29), (.06, 1.18))], two=False)
finish(K)
