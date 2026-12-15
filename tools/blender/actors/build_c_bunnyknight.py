# c_bunnyknight: streamer body for "cute bunny knight", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_bunny_knight_ref.png (front view only; every depth is a guess).
# A small upright white rabbit ~2.5 heads to the crown: a big round fluffy head (1.9x the breastplate's width), two
# very long broad ears (part 'ears', HEAD_OWN): the character's right ear straight up, the left one folded over at the
# top with the tip hanging out to the side; tall dark oval eyes set wide, pink nose, round blush, open smile; a steel
# breastplate with a centre ridge and a V bottom (torso), a short pleated blue tunic below it ('tunic'), a short blue
# cape open at the front with a closed collar band and a round steel brooch ('capelet', 'brooch'), round steel shoulder
# caps ('plate_shoulder_L/R' under the upper arms), steel bracers on the forearms ('plate_bracer_L/R'), bare white fur
# arms and chunky open hands, white thighs, steel boots (shin + foot), a fluffy round tail ('tail') showing beside the
# tunic on the character's left as in the picture. No helmet: ears and face stay bare.
# Name reach (engine/core/library.cpp GROUPS): there is NO "armour"/"armor" or "cape" noun. 'tunic' is reached by
# "jacket" and "top"; 'capelet' by "top", "robe" and "dress"; shin/foot by "boots". torso (breastplate), the plates and
# brooch keep their steel: torso is in sidecar "skin" so garment nouns skip it, plate_*/brooch start with no noun.
# Measured off the picture (1536x1024, ground y 985, centre x 746, 1 px = .00165 m, z = (985 - y_px) * .00165):
# head crown 1.10, widest +-.241 at .876, chin .755; eyes x +-.10 z .915 (half .029 x .04); nose z .875; mouth z .80-.86;
# blush x +-.173 z .858; right ear (-x) root (-.115, 1.03) widest half .095 at 1.30-1.37, tip (-.225, 1.594);
# left ear rises to (.19, 1.355), folds at (.25, 1.39), tip (.375, 1.19); breastplate half .127-.13, top .70, V point
# .425; tunic .49-.33, hem half .155; cape collar .72-.65, hem .27 half .25; shoulder caps x +-.215 z .57-.665 half .08;
# shoulder (.15, .615), elbow (.235, .545), wrist (.305, .45), hand to z .35; bracer half .064; thighs x +-.08 half .05
# z .40-.23; boots top .23 half .065, foot half .075; tail centre (.15, .09, .35) radius .075.
import sys, os, json, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_bunnyknight', out('c_bunnyknight'), tex=(256, 128), tri_budget=(700, 1000))
FUR, PINK, STEEL, BLUE, TUNIC = '#e5dbd5', '#e3939a', '#9d9d9b', '#6487a5', '#7399ba'
Y = Vector((0, 1, 0))


def flat_ring(c, s, t, w, th, n):
    """n points round centre c: wide (w) along s, thin (th) along t. Corner 0 lies on +s."""
    c, s, t = Vector(c), Vector(s).normalized(), Vector(t).normalized()
    return [c + s * math.cos(2 * math.pi * k / n) * w + t * math.sin(2 * math.pi * k / n) * th for k in range(n)]


# --- hips (white fur, hidden under the tunic) and the pleated tunic skirt
hips = K.part('hips', None, (0, 0, .42), uv='tube', color=FUR, island=(8, 6))
hips.tube([((0, 0, .36), .09, .08), ((0, 0, .47), .1, .085)], n=6, caps=(True, False))
tu = K.part('tunic', 'hips', (0, 0, .46), uv='tube', color=TUNIC, density=1.2)
tu.tube([((0, -.004, .5), .118, .1), ((0, -.004, .42), .136, .115), ((0, 0, .33), .158, .135, [1.05, .95] * 6)], n=12, caps=(False, False))

# --- breastplate (torso): a barrel with a ridge down the front (phase 0 puts a corner at the front) and a V bottom
TORSO = [((0, -.005, .47), .113, .093), ((0, -.008, .53), .128, .105), ((0, -.006, .6), .14, .11), ((0, 0, .675), .132, .1),
         ((0, 0, .725), .095, .08)]  # try 2: wider top so the plate reaches the shoulder caps
torso = K.part('torso', 'hips', (0, 0, .47), uv='frontback', color=STEEL, density=1.3)
torso.tube(TORSO, n=10, phase=0, caps=(False, False))
for v in torso.verts:
    if v.z < .48 and v.y < -.06:
        v.z -= .045 * max(0, 1 - abs(v.x) / .1)
neck = K.part('neck', 'torso', (0, 0, .7), uv='tube', color=FUR, island=(6, 6))
neck.tube([((0, 0, .68), .07, .065), ((0, 0, .78), .075, .07)], n=6, caps=(False, False))

# --- cape: a collar band closed round the neck, open at the front below the shoulders, hanging behind the arms
cp = K.part('capelet', 'torso', (0, 0, .7), uv='tube', color=BLUE, density=1.2)
cp.tube([((0, -.005, .74), .1, .09), ((0, .01, .685), .175, .135), ((0, .02, .5), .24, .175),  # try 2: a narrow collar band
         ((0, .025, .25), .29, .205, [  # try 3: hem wider, lower and further forward so the sides show from the front
          1, .97, 1.02, 1, .97, 1.02, 1, .97, 1.02, 1, .97, 1.02])],
        n=12, caps=(False, False), gap=([2, 3, 4, 5, 6, 7, 8], 1))
br = K.part('brooch', 'capelet', (0, -.13, .71), uv='front', color=STEEL, island=(6, 6))
br.loft([[Vector((.022 * math.sin(a), -.126, .71 + .022 * math.cos(a))) for a in [2 * math.pi * k / 6 for k in range(6)]],
         [Vector((0, -.144, .71))]], caps=(False, False))

# --- head: a big round ball of our own 12-corner rings, widest at the cheeks, a rounded top
HEAD = [((0, -.005, .755), .11, .1), ((0, -.01, .785), .18, .16), ((0, -.012, .825), .222, .192), ((0, -.012, .876), .241, .205),
        ((0, -.01, .93), .226, .195), ((0, -.006, .985), .198, .175), ((0, 0, 1.04), .16, .145), ((0, .004, 1.085), .1, .095),
        ((0, .006, 1.103), 0, 0)]
hd = K.part('head', 'neck', (0, 0, .76), uv='face', color=FUR, density=2.2)
hd.tube(HEAD, n=12, sq=.9, caps=(False, False))
mo = K.part('mouth', 'head', (0, -.2, .83), island=(60, 13), uv='front', color=FUR); mo.frames = ['closed', 'half', 'open']

# --- ears (HEAD_OWN 'ears'): broad flat leaves lofted along a spine; right ear straight, left ear folded at the top
EAR_R = [((-.112, .01, 1.03), .052, .022), ((-.135, .02, 1.16), .074, .022), ((-.168, .03, 1.30), .094, .02),
         ((-.196, .035, 1.445), .084, .016), ((-.21, .035, 1.53), .052, .012), ((-.226, .035, 1.594), 0, 0)]
EAR_L = [((.112, .01, 1.03), .052, .022), ((.135, .02, 1.16), .07, .022), ((.16, .03, 1.27), .078, .02),
         ((.2, .035, 1.36), .07, .018), ((.26, .035, 1.385), .056, .016), ((.33, .03, 1.29), .042, .013), ((.378, .028, 1.19), 0, 0)]
ea = K.part('ears', 'head', (0, 0, 1.0), uv='front', color=FUR, density=1.3)
for spine in (EAR_R, EAR_L):
    P = [Vector(c) for c, _, _ in spine]; rings = []
    for i, (c, w, th) in enumerate(spine):
        if w == 0: rings.append([P[i]]); continue
        d = (P[min(i + 1, len(P) - 1)] - P[max(i - 1, 0)]).normalized(); s = d.cross(Y).normalized()
        r = flat_ring(P[i], s, Y, w, th, 6)
        for k in (1, 2): r[k] += Y * .008                                                   # the pink front a little hollow
        rings.append(r)
    ea.loft(rings, caps=(False, False))

# --- legs: white thighs, steel boots (shin = shaft with a flared cuff, foot = rounded toe)
th = K.part('thigh_L', 'hips', (.08, 0, .4), uv='tube', color=FUR, island=(10, 6))
th.tube([((.078, 0, .41), .056, .055), ((.082, -.004, .225), .05, .05)], n=6, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.082, -.004, .23), uv='tube', color=STEEL, island=(14, 10))
sh.tube([((.083, -.004, .24), .074, .071), ((.083, -.004, .205), .065, .063), ((.085, -.002, .075), .06, .058)], n=6, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.086, -.01, .07), uv='top', color=STEEL, density=1.3)
ft.tube([((.086, .055, .052), .06, .052), ((.092, -.035, .056), .084, .056), ((.104, -.125, .04), .07, .04)],  # try 3: chunkier
        n=6, sq=.8, up=(0, 0, 1), caps=(True, True))

# --- arms: bare white fur, steel shoulder caps and bracers, chunky open hands ~37 degrees out
SH, EL, WR = Vector((.15, 0, .615)), Vector((.235, -.01, .545)), Vector((.305, -.02, .45))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=FUR, island=(12, 7))
ua.tube([(tuple(SH + Vector((-.03, 0, .01))), .052, .052), (tuple(EL), .048, .047)], n=6, caps=(False, False))
pa = K.part('plate_shoulder_L', 'uparm_L', tuple(SH), uv='tube', color=STEEL, density=1.3)  # try 2: a rounder dome with a lip
pa.tube([((.198, -.005, .55), .084, .082), ((.198, -.005, .575), .082, .08), ((.195, -.005, .625), .07, .068), ((.19, -.005, .66), .043, .042),
         ((.187, -.005, .676), 0, 0)], n=8, caps=(False, False))  # try 3: narrower (outer edge +-.28 as in the picture)
d = (WR - EL).normalized()
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=FUR, island=(12, 7))
fa.tube([(tuple(EL - d * .01), .047, .046), (tuple(WR + d * .01), .044, .042)], n=6, caps=(False, False))
bc = K.part('plate_bracer_L', 'forearm_L', tuple(EL), uv='tube', color=STEEL, island=(20, 10))
L = (WR - EL).length
bc.tube([(tuple(EL + d * L * .08), .058, .057), (tuple(EL + d * L * .3), .066, .064), (tuple(EL + d * L * .95), .061, .059)], n=8, caps=(False, False))
hn = K.part('hand_L', 'forearm_L', tuple(WR), uv='front', color=FUR, density=1.6)
hdir = (d + Vector((0, 0, -.5))).normalized(); s = hdir.cross(Y).normalized(); t = s.cross(hdir).normalized()
hn.loft([flat_ring(WR, s, t, .044, .036, 6), flat_ring(WR + hdir * .05, s, t, .062, .034, 6),
         flat_ring(WR + hdir * .095, s, t, .058, .026, 6), [WR + hdir * .118]], caps=(False, False))
tb = WR + hdir * .035 + s * .055
hn.loft([flat_ring(WR + hdir * .02 + s * .03, hdir, t, .02, .017, 4), flat_ring(tb, hdir, t, .017, .014, 4), [tb + (hdir + s).normalized() * .03]], caps=(False, False))
for a_ in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand', 'plate_shoulder', 'plate_bracer'): K.mirror(a_ + '_L', a_ + '_R')

# --- tail: a fluffy ball at the back, set out to the character's left so it shows beside the tunic as in the picture
tl = K.part('tail', 'hips', (.12, .07, .36), uv='front', color=FUR, island=(10, 10))
TC = Vector((.15, .09, .35))
tl.loft([flat_ring(TC + Vector((0, 0, -.06)), (1, 0, 0), (0, 1, 0), .045, .042, 6),
         [p + Vector((0, 0, 0)) for p in flat_ring(TC + Vector((0, 0, -.015)), (1, 0, 0), (0, 1, 0), .078, .072, 6)],
         flat_ring(TC + Vector((0, 0, .035)), (1, 0, 0), (0, 1, 0), .07, .066, 6)], caps=(True, True))

# mouth_anim: the target is the smile under the nose on the head island ('face' uv = flat from the front over the
# head's own box); the three frames sit side by side in the 'mouth' strip. Written by finish() into islands.json.
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); dd = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / dd.x * (w - 1), y0 + .5 + (1 - (z - a.z) / dd.z) * (h - 1))
    (l, t_), (r, bt) = px(-.05, .868), px(.05, .806)  # the whole open smile fits inside the 20 x 13 px frames
    mx, my, mw, mh = K.parts['mouth'].rect; fw = mw // 3
    tw, th_ = min(int(r - l) + 2, fw), min(int(bt - t_) + 2, mh)
    tx, ty = int(round((l + r) / 2 - tw / 2)), int(round(t_))
    K._manim = dict(target=[tx, ty, tw, th_], frames={n: [mx + i * fw, my, tw, th_] for i, n in enumerate(('closed', 'half', 'open'))})
    json.dump(dict(head_box=[list(a), list(b)], parts={n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
                   for n, p in K.parts.items() if p.verts}), open(os.path.join(K.out, 'marks.json'), 'w'))
    return used
K._pack = _pack

K.face_yaw = 20
K.finish(render=not os.environ.get('S_NORENDER'))
