# p_bull: a bull-headed giant (minotaur) for the streamer: the shared plain body made broad, with a NEW head: a bull's
# skull with a long broad muzzle, flat ears out to the sides (part 'ears'), wide horns curving out and forward and a
# brass nose ring. Horns and ring are part 'brows' (a HEAD_OWN name in ps1_actor.gd), so they stay with the face when
# a crown or hat goes on. It is also a body: sidecar tags minotaur / bull, so compose picks it for those prompts.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, leg, arm, mirror_limbs, finish
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_bull', out('p_bull'), tex=(256, 128), tri_budget=(700, 1000))
HIDE, HORN, RING, LOIN, BOOT = '#6a4430', '#d8c8a0', '#c8a040', '#4a3a2a', '#3a2a20'
# a broad heavy torso, bare (hide-coloured), a loincloth belt, thick limbs
hips = K.part('hips', None, (0, 0, .97), uv='tube', color=LOIN, island=(12, 8))
hips.tube([((0, 0, .84), .13, .1), ((0, 0, 1.02), .17, .12)], n=8, sq=.85, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=HIDE)
torso.tube([((0, -.006, .98), .18, .13), ((0, -.03, 1.2), .23, .16), ((0, .006, 1.42), .26, .15), ((0, .02, 1.5), .13, .1)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .01, 1.48), uv='tube', color=HIDE)
neck.tube([((0, .02, 1.45), .1, .09), ((0, .0, 1.58), .085, .085)], n=6, caps=(False, False))
# the bull head: a big skull, the lower face pulled forward into a long broad muzzle
K.head('neck', (0, -.07, 1.56), .27, width=.27 * .82, jaw=1.25, nose=.8, ears=False, mouth_w=1.3, color=HIDE)
hp = K.parts['head']; c = K._hp['c']; ez = K.marks['eye_L'][2]; mz = K.marks['mouth'][2]
for v in hp.verts:
    if v.y < c.y - .02 and v.z < ez - .01:  # the muzzle: forward and wide, deepest at the nose
        k = min(1, (ez - .01 - v.z) / (ez - mz))
        v.y -= .07 * k; v.x *= 1 + .12 * k
    if v.z > ez + .05: v.x *= 1.06  # a broad flat brow between the horns
ex, ey, ez2 = K.marks['ear_L']
ea = K.part('ears', 'head', (ex, ey, ez2), uv='side', color=HIDE, density=2)
ea.tube([((ex - .01, ey, ez2 + .03), .03, .012), ((ex + .05, ey + .01, ez2 + .03), .028, .01), ((ex + .1, ey + .02, ez2 + .02), 0, 0)], n=4, caps=(True, False))
ea.mirror_x()
# horns (part 'brows': stays with the face): from the top sides of the skull out, up and forward, tapering
br = K.part('brows', 'head', K.marks['crown'], uv='tube', color=HORN, density=1.2)
H0 = Vector(K._hp['surf'](math.pi / 2 + .5, .9))
br.tube([(tuple(H0 - Vector((.02, 0, 0))), .03, .03), (tuple(H0 + Vector((.08, -.01, .01))), .026, .026), (tuple(H0 + Vector((.16, -.04, .06))), .018, .018),
         (tuple(H0 + Vector((.2, -.08, .14))), 0, 0)], n=6, caps=(True, False))
br.mirror_x()
# the nose ring: a small brass hoop under the muzzle's tip (same part)
nose = Vector(K.marks['nose']); ny = min(v.y for v in hp.verts)
R = [Vector((.022 * math.cos(a), ny - .004, nose.z - .02 + .022 * math.sin(a))) for a in [math.radians(d) for d in range(200, 341, 35)]]
for a_, b_ in zip(R, R[1:]):
    br.face([tuple(a_), tuple(b_), tuple(b_ + Vector((0, 0, -.006))), tuple(a_ + Vector((0, 0, -.006)))])
leg(K, .1, .94, .52, .1, (.1, .1), (.075, .078), (.08, .084), (.06, .064), HIDE, HIDE, BOOT, foot=(.055, .06, .26))
arm(K, (.23, .012, 1.43), (.31, .02, 1.15), (.32, .008, .9), (.05, .062), (.075, .08), (.066, .07), (.052, .056), HIDE, HIDE, HIDE, hand=1.25)
mirror_limbs(K)
finish(K)
