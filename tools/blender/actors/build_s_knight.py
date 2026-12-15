# s_knight: FF8-class armoured knight streamer, a broad man of about 35 (700-1000 triangles, one 256x128 sheet), no reference.
# New for the library: a knight's open-faced helmet (rounded skull, cheek guards, a nasal-free open face, a short
# plume swept back; part 'helmet' with child 'plume'), plate armour: breastplate, big rounded pauldrons on the
# upper arms, a skirt of tassets, greaves and armoured boots; stubble and a scar (painted).
# Proportions: ~1.80 to the crown (helmet ~1.86), head .24, shoulders with pauldrons ~.56, tasset hem ~.80.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, leg, arm, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector
K = Kit('s_knight', out('s_knight'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, STEEL, MAIL, CLOTH, PLUME = '#c08a64', '#3a2a1e', '#8a9098', '#5a5e64', '#5a2228', '#9a2a2a'

hips = K.part('hips', None, (0, 0, .97), uv='tube', color=MAIL, island=(14, 10))
hips.tube([((0, 0, .86), .112, .09), ((0, 0, 1.02), .15, .104)], n=8, sq=.85, caps=(False, False))
# breastplate: a deep rounded chest, a narrow waist, broad shoulders
torso = K.part('torso', 'hips', (0, 0, 1.02), uv='frontback', color=STEEL)
torso.tube([((0, -.006, .98), .17, .12), ((0, -.004, 1.07), .158, .116), ((0, -.026, 1.25), .2, .15),
            ((0, .006, 1.4), .205, .13), ((0, .012, 1.48), .108, .084)], n=8, sq=.8, caps=(False, False))
neck = K.part('neck', 'torso', (0, .005, 1.47), uv='tube', color=MAIL)
neck.tube([((0, .01, 1.45), .06, .06), ((0, 0, 1.55), .05, .052)], n=6, caps=(False, False))
# gorget: a steel collar ring round the neck
gg = K.part('gorget', 'torso', (0, .008, 1.47), uv='tube', color=STEEL)
gg.tube([((0, .008, 1.445), .118, .1), ((0, .01, 1.505), .07, .066)], n=8, caps=(False, False))
# tassets: a skirt of plates over the hips, flaring to mid-thigh
ts = K.part('tassets', 'hips', (0, 0, 1.0), uv='tube', color=STEEL)
ts.tube([((0, -.004, 1.0), .172, .122), ((0, -.004, .9), .2, .142), ((0, -.006, .8), .214, .156, [1, 1.03, 1, .96, 1, 1.03, 1, .96])],
        n=8, sq=.82, caps=(False, False))

# --- head: square jaw; short hair under an open-faced helmet with cheek guards and a short plume
K.head('neck', (0, -.045, 1.535), .24, style='real', jaw=1.15, ears=False, color=SKIN)
K.hair(front=.74, side=.5, back=.2, fringe=.12, side_len=.04, back_len=.06, thick=.14, lift=.07, clump=2, jitter=.5, crop=1, seed=3, color=HAIR)
def hring(t, o, k=1.0, dy=0.0):
    L, R, F, B = (Vector(K.hair_point(a, t, o)) for a in (90, -90, 0, 180))
    return ((L.x + R.x) / 2, (F.y + B.y) / 2 + dy, max(L.z, F.z, B.z)), (L.x - R.x) / 2 * k, (B.y - F.y) / 2 * k
hm = K.part('helmet', 'head', K.hair_point(0, .9), uv='tube', color=STEEL)
rr = [hring(1.0, .02, .5), hring(.9, .024, 1.0), hring(.7, .026, 1.06), hring(.45, .024, 1.06, .004), hring(.18, .02, 1.02, .01)]
top = Vector(rr[0][0]) + Vector((0, 0, .018))
hm.tube([(tuple(top), 0, 0)] + rr, n=10, caps=(False, False), gap=([3, 4, 5], 3))
# the brow band: the helmet's rim over the eyes stands out a little (a second, slightly wider ring at the front)
pl = K.part('plume', 'helmet', tuple(top), uv='tube', color=PLUME)
pl.tube([(tuple(top + Vector((0, -.04, -.01))), .018, .02), (tuple(top + Vector((0, .02, .05))), .03, .05),
         (tuple(top + Vector((0, .11, .05))), .028, .045), (tuple(top + Vector((0, .2, -.04))), 0, 0)], n=4, caps=(True, False))

# --- legs: mail at the thigh (under the tassets), steel knee and greaves, armoured boots
leg(K, .09, .94, .53, .1, (.082, .088), (.066, .07), (.066, .072), (.054, .058), MAIL, STEEL, STEEL, foot=(.05, .056, .25))
# --- arms: mail sleeves, a steel couter ring at the elbow, steel gauntlet cuffs, gauntlets
arm(K, (.205, .012, 1.43), (.268, .02, 1.15), (.28, .008, .92), (.04, .054), (.058, .064), (.058, .062), (.044, .048),
    MAIL, STEEL, STEEL, cuff=(.058, .06), hand=1.15)
# the pauldron: a big rounded shoulder plate on the upper arm (moves with it)
pd = K.part('pauldron_L', 'uparm_L', (.205, .012, 1.42), uv='tube', color=STEEL)
pd.tube([((.15, .012, 1.45), .03, .07), ((.205, .012, 1.445), .068, .094), ((.255, .012, 1.395), .074, .096), ((.275, .012, 1.32), .062, .086)],
        n=8, caps=(True, False))
mirror_limbs(K); K.mirror('pauldron_L', 'pauldron_R')

relaxed_pose(K, head=(3, -3, -8), arm_out=6, elbow=(12, 22))
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
