# c_beekid: streamer body for "cute bee kid", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_bee_kid_ref.png (front view only: depth, the back and the wings' tilt are guessed).
# A small chibi child in a bumble bee costume: a round yellow hood up over the head (as wide as the fat body) with a
# thick rim round the face that closes under the chin, two zigzag antennae ending in black bobbles; the round face with
# a choppy blond fringe, big brown eyes, blush and an open smile (texture mouth); a fat round body suit with three black
# and three yellow bands (paint, each band edge on a ring of faces); two pale blue rounded wings behind the shoulders
# that show past them from the front; black sleeves, black mitten gloves with a thumb, black legs, small yellow boots.
# Measured off the picture (1 px = .001 m, z = (1005 - y_px) * .001, centre x 766):
# bobbles centre x +-.17 z .96 r .038; hood top .875, half widths .85:.118 .81:.152 .765:.172 .725:.181 .685:.187
# .645:.17 .61:.14 .585:.105; face half width .128, chin .585, eyes x +-.06 z .69, fringe top .80; body bands (z):
# yellow to .54, black .54-.48, yellow .48-.41, black .41-.345, yellow .345-.26, black .26-.23; body half widths
# .445:.125 .405:.147 .365:.16 .325:.162 .285:.153 .245:.12; wings visible x .1-.272, z .457-.615; arm x .17 at
# z .445, mitten centre x .25 z .34, bottom .293; legs x +-.065 half .035; boots z 0-.13, half .042 -> .06.
# Parts: hood = headwear `hood` (hides hair), so the fringe is the head's own `brows`. `hood_rim` (thick rim loop)
# is under the hood. `antennae` under the hood: no GROUPS noun reaches it, stays black. `wings` under the torso: no
# noun reaches it, stays pale blue. The body stripes are paint on `torso` (see paint_texture.py).
import sys, os, json, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs, relaxed_pose
from ps1kit import Kit
from mathutils import Vector, Matrix
K = Kit('c_beekid', out('c_beekid'), tex=(256, 128), tri_budget=(700, 1000))
YEL, BLK, SKIN, HAIR, WING = '#d8a232', '#2e2828', '#e2b494', '#d8b060', '#9eaebc'

# --- trunk: the fat round bee body; every band edge (z .54 .48 .41 .345 .26) is a ring
hips = K.part('hips', None, (0, 0, .26), uv='tube', color=BLK, island=(12, 8))
hips.tube([((0, .005, .2), .085, .075), ((0, 0, .27), .12, .105)], n=4, caps=(True, False))
TORSO = [((0, .004, .232), .085, .078), ((0, 0, .26), .135, .122), ((0, -.004, .3), .157, .143), ((0, -.006, .345), .163, .149),
         ((0, -.004, .41), .148, .136), ((0, .002, .48), .121, .11),
         ((0, .004, .54), .106, .097), ((0, .01, .6), .085, .08)]
torso = K.part('torso', 'hips', (0, 0, .27), uv='frontback', color=YEL, density=1.4)
TORSO = [(c, rx * (1.05 if .25 < c[2] < .5 else 1), ry * (1.05 if .25 < c[2] < .5 else 1)) for c, rx, ry in TORSO]  # judge try 1: body a little narrow
torso.tube(TORSO, n=10, sq=.92, caps=(False, False))
neck = K.part('neck', 'torso', (0, .01, .57), uv='tube', color=SKIN, island=(6, 6))
neck.tube([((0, .01, .55), .04, .04), ((0, .015, .63), .038, .038)], n=4, caps=(False, False))

# --- head: the kit's anime head (round, big low eyes), fringe and side locks as the head's own 'brows'
K.head('neck', (0, -.02, .585), .235, width=.262, style='anime', nose=.55, mouth_w=1.3, ears=False, color=SKIN)
K.hair(front=.68, side=.4, back=.55, fringe=.26, side_len=.06, back_len=0, thick=.17, lift=.06, sub=2, points=1, jitter=.8,
       clump=2.0, sweep=.2, curl=.3, show_brows=True, face_locks=0, seed=4, color=HAIR)
K._commit_hair(); K._hair = None
hr = K.parts.pop('hair'); hr.name = 'brows'; K.parts['brows'] = hr

# --- the hood: 10 corners, crown to chin, open at the face (columns 3-5 = +-54 degrees) from the z .81 ring down
HY = .045
HOOD = [((0, HY + .01, .876), 0, 0), ((0, HY + .008, .855), .11, .104), ((0, HY + .005, .81), .152, .145),
        ((0, HY, .765), .172, .164), ((0, HY, .725), .181, .172), ((0, HY, .685), .187, .178), ((0, HY, .645), .171, .163),
        ((0, HY + .005, .61), .142, .136), ((0, HY + .01, .585), .108, .104)]
hd = K.part('hood', 'head', (0, HY, .7), uv='frontback', color=YEL, density=1.2)
hd.tube(HOOD, n=10, sq=1, caps=(False, False), gap=([3, 4, 5], 2))


def corner(j, k):
    """Corner k (0 = back; 3..6 bound the opening) of hood ring j, as the tube makes it (phase .5, path running down)."""
    (c, rx, ry) = HOOD[j]; a = 2 * math.pi * (k + .5) / 10
    return Vector((-rx * math.sin(a), c[1] + ry * math.cos(a), c[2]))


# round the face opening (the gap alone gives a square visor): its edge corners moved onto an oval, x half widths
# measured off the picture's inner rim, each point put back on the hood's surface at its ring
OPEN = {2: (.085, .80), 3: (.118, None), 4: (.133, None), 5: (.138, None), 6: (.132, None), 7: (.115, None)}
moved = {}
for j, (hx_, hz_) in OPEN.items():
    (c, rx, ry) = HOOD[j]
    for k, sgn in ((3, -1), (6, 1)):
        moved[k, j] = Vector((sgn * hx_, c[1] - ry * math.sqrt(max(0, 1 - (hx_ / rx) ** 2)), hz_ or c[2]))
for k, sgn in ((4, -1), (5, 1)):   # the top edge arches up over the fringe
    (c, rx, ry) = HOOD[2]; moved[k, 2] = Vector((sgn * .035, c[1] - ry * .98, .828))
for (k, j), p in moved.items():
    o = corner(j, k)
    for v in hd.verts:
        if (v - o).length < 1e-6: v.x, v.y, v.z = p
def corner_m(j, k): return moved.get((k, j), corner(j, k))


# the thick rim: one closed loop round the opening (up the left edge, over the brow, down the right) and under the chin
loop = [corner_m(j, 3) for j in (8, 7, 5, 3)] + [corner_m(2, 3), corner_m(2, 4), corner_m(2, 5), corner_m(2, 6)] + [corner_m(j, 6) for j in (3, 5, 7, 8)]
loop += [Vector((0, -.05, .563)), loop[0]]
rim = K.part('hood_rim', 'hood', (0, -.06, .7), uv='tube', color=YEL)
rim.tube([(tuple(p + (p - Vector((0, HY, p.z))).normalized() * .004), .025, .025) for p in loop], n=4, caps=(False, False))

# --- antennae: zigzag stalks from the hood top out to black bobbles (x +-.17, z .96)
an = K.part('antennae', 'hood', (0, .03, .9), uv='tube', color=BLK)
for sx, r0 in ((1, (0, 0, .5, 1)), (-1, (.5, 0, 1, 1))):
    a, b = Vector((sx * .06, .035, .858)), Vector((sx * .148, .035, .938))
    d = (b - a); side = Vector((-d.z, 0, d.x)).normalized() * .011 * sx
    pts = [a + d * (i / 4) + side * (0 if i in (0, 4) else (1 if i % 2 else -1)) for i in range(5)]
    an.tube([(tuple(p), .009, .009) for p in pts], n=3, caps=(False, False), rect=(r0[0], 0, r0[2], .55))
    c = Vector((sx * .17, .035, .962))
    an.tube([((c.x, c.y, c.z - .046), 0, 0), ((c.x, c.y, c.z - .02), .042, .042), ((c.x, c.y, c.z + .02), .042, .042),
             ((c.x, c.y, c.z + .046), 0, 0)], n=5, caps=(False, False), rect=(r0[0], .55, r0[2], 1))

# --- wings: two pale rounded ovals behind the shoulders, reaching x .275 so they show past the shoulders from the front
wg = K.part('wings', 'torso', (0, .1, .53), uv='front', color=WING, density=1.3)
for sx in (1, -1):
    # one flat 8-cornered plate, both sides (the outer edge leans back 3 cm); no thickness, nothing to see side-on
    ov = [Vector((sx * (.172 + .125 * math.cos(t)), .1 + .03 * (math.cos(t) * .5 + .5), .54 + .09 * math.sin(t))) for t in
          [2 * math.pi * i / 8 for i in range(8)]]
    wg.face(ov); wg.face([v + Vector((0, .003, 0)) for v in ov[::-1]])

# --- legs: black, cheap (behind the desk), small yellow boots
th = K.part('thigh_L', 'hips', (.065, 0, .25), uv='tube', color=BLK, island=(8, 8))
th.tube([((.065, 0, .26), .038, .038), ((.066, -.003, .17), .035, .035)], n=4, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.066, -.003, .17), uv='tube', color=BLK, island=(8, 8))
sh.tube([((.066, -.003, .18), .035, .035), ((.068, 0, .115), .033, .033)], n=4, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.069, 0, .12), uv='side', color=YEL, density=1.3)
ft.tube([((.069, 0, .135), .044, .044), ((.072, -.004, .045), .05, .05)], n=5, caps=(False, False))
ft.tube([((.072, .045, .032), .052, .032), ((.076, -.07, .028), .056, .03)], n=5, sq=.7, up=(0, 0, 1), caps=(True, True))

# --- arms: black sleeves about 30 degrees out, chunky black mitten gloves with a thumb on the inside
SH, EL, WR = Vector((.11, 0, .53)), Vector((.178, -.004, .452)), Vector((.235, -.008, .396))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=BLK)
ua.tube([(tuple(SH + Vector((-.03, 0, .005))), .036, .038), (tuple(SH + Vector((.015, 0, -.03))), .039, .039), (tuple(EL), .036, .036)],
        n=5, caps=(False, False))
d = (WR - EL).normalized()
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=BLK)
fa.tube([(tuple(EL - d * .015), .036, .036), (tuple(WR + d * .01), .034, .034)], n=5, caps=(False, False))
W = WR
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=BLK, density=1.6)
hn.tube([((W.x, W.y, W.z + .012), .036, .032), ((W.x + .004, W.y - .003, W.z - .035), .046, .036), ((W.x + .004, W.y - .004, W.z - .075), .042, .032),
         ((W.x + .003, W.y - .004, W.z - .1), .022, .018)], n=5, sq=.85, caps=(False, True))
hn.tube([((W.x - .028, W.y - .012, W.z - .03), .017, .016), ((W.x - .046, W.y - .018, W.z - .058), .013, .012), ((W.x - .05, W.y - .02, W.z - .075), 0, 0)],
        n=3, caps=(False, False))
Rh = Matrix.Rotation(-math.atan2(d.x, -d.z) * .6, 3, 'Y')   # the mitten follows the forearm partly
for v in hn.verts: v.x, v.y, v.z = W + Rh @ (v - W)
mirror_limbs(K)

# torso z range and band edges for the painter (the torso island is projected flat front/back, rows = z)
json.dump(dict(torso_z=[TORSO[0][0][2], TORSO[-1][0][2]], bands=[.54, .48, .41, .345, .26]),
          open(os.path.join(K.out, 'bee_marks.json'), 'w'))

relaxed_pose(K, head=(2, -3, -6), arm_out=0, elbow=(8, 14), knee=8)
K.face_yaw = -12
K.finish(render=not os.environ.get('S_NORENDER'))
