# p_gremlin: the s_gremlin body (copied ring for ring from build_s_gremlin.py) with a NEW head: a small bony imp skull,
# very wide flat ragged ears with two notches each (part 'ears', stays with the face), sunken eyes under a heavy brow
# ridge, a wide grin full of pointed teeth (paint, mouth frames too), a few dark spikes on the crown (part 'spikes':
# headwear in ps1_actor.gd, so a hat put on him replaces them and fits his bare skull, not the spikes).
# Proportions as s_gremlin: ~1.25 to the crown, head .28.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_gremlin', out('p_gremlin'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, TUNIC, SPIKE = '#6a7a34', '#6a5a3e', '#2a2420'

hips = K.part('hips', None, (0, 0, .56), uv='tube', color=TUNIC)
hips.tube([((0, 0, .47), .1, .08), ((0, 0, .54), .13, .1), ((0, 0, .6), .13, .1)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .6), uv='frontback', color=TUNIC)
torso.tube([((0, -.01, .57), .14, .11), ((0, -.04, .66), .16, .15), ((0, -.03, .76), .15, .14),
            ((0, .0, .86), .15, .11), ((0, .02, .91), .07, .06)], n=8, sq=.9, caps=(False, False))
neck = K.part('neck', 'torso', (0, .02, .9), uv='tube', color=SKIN)
neck.tube([((0, .025, .88), .045, .045), ((0, .0, .97), .042, .044)], n=6, caps=(False, False))
tn = K.part('tunic_hem', 'hips', (0, 0, .58), uv='tube', color=TUNIC)
tn.tube([((0, -.01, .6), .142, .112), ((0, -.012, .5), .16, .126), ((0, -.012, .4), .172, .136)], n=10, sq=.9, caps=(False, False))
for i, v in enumerate(tn.verts):
    if v.z < .42: v.z += .035 * ((i * 7) % 3) / 2

# --- the new head: smaller bony skull, a heavy brow, a pointed chin, a wide mouth
CH = (0, -.03, .95); HH = .28
K.head('neck', CH, HH, style='real', width=HH * .8, jaw=.82, nose=1.5, ears=False, mouth_w=1.6, color=SKIN)
hp = K.parts['head']; brow_z = K.marks['brow'][2]; cy = K._hp['c'].y
for v in hp.verts:  # the brow ridge juts forward, the cheeks under it are sunken
    if v.y < cy - .02:
        if abs(v.z - (brow_z + .005)) < .022: v.y -= .018
        elif brow_z - .06 < v.z < brow_z - .022 and abs(v.x) > .03: v.y += .008
# ears: wide flat ragged wings sticking out sideways, tilted back a little, two notches cut in the lower edge
ex, ey, ez = K.marks['ear_L']
U = [0, .045, .095, .135, .175, .215, .25]
TOP = [.035, .055, .075, .095, .11, .125, .14]
BOT = [-.035, -.025, .035, -.005, .065, .03, .12]  # the raised points are the notches
ea = K.part('ears', 'head', (ex, ey, ez), uv='front', color=SKIN, density=2)
def P(u, z, t): return (ex - .01 + u, ey + .25 * u + t, ez + z + .1 * u)
for side in (0, 1):  # both faces of a thin plate
    t = .004 if side else -.004
    for i in range(len(U) - 1):
        q = [P(U[i], BOT[i], t), P(U[i + 1], BOT[i + 1], t), P(U[i + 1], TOP[i + 1], t), P(U[i], TOP[i], t)]
        ea.face(q if side else q[::-1])
ea.mirror_x()
# a few dark spikes on the crown (not 'hair': a hat put on him replaces them instead of sitting on top of them)
surf = K._hp['surf']
hr = K.part('spikes', 'head', K.marks['crown'], uv='tube', color=SPIKE)
for a, t, d in ((math.pi * .86, .97, (-.1, -.15, 1)), (math.pi * 1.12, .97, (.2, .05, 1)), (math.pi * .9, .99, (-.3, .25, 1)),
                (math.pi * 1.0, .88, (.05, .6, .8)), (math.pi * 1.08, .88, (.35, .5, .9))):
    r = Vector(surf(a, t)) - Vector((0, 0, .01)); dv = Vector(d).normalized()
    hr.tube([(tuple(r), .016, .016), (tuple(r + dv * .06), .008, .008), (tuple(r + dv * .12), 0, 0)], n=4, caps=(False, False))

leg(K, .075, .52, .3, .07, (.06, .064), (.045, .048), (.048, .052), (.038, .04), SKIN, SKIN, SKIN, foot=(.055, .045, .22), splay=.03)
arm(K, (.15, .03, .86), (.2, .03, .64), (.21, .01, .44), (.03, .036), (.04, .044), (.032, .034), (.026, .028),
    SKIN, SKIN, SKIN, hand=1.3)
mirror_limbs(K)

relaxed_pose(K, head=(-4, 6, -10), arm_out=6, elbow=(20, 30), knee=16)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
