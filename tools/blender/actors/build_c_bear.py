# c_bear: streamer body for "cute bear in a hoodie", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_bear_in_a_hoodie_ref.png (front view only; depth is a guess).
# A stout teddy cub ~2.9 heads tall: a very big head as wide as the hoodie (widest at the cheeks), round ears with a
# pale inner disc at the upper corners, a round pale muzzle sticking out with a dark triangle nose, an oversized blue
# hoodie (hood folded down round the neck as a fat collar with a V showing fur, two pale drawstrings with square ends,
# wide sleeves with a folded cuff, kangaroo pocket, hem at mid-thigh), chunky fur mittens, short legs, round paw feet.
# The head is our own 12-corner rings (not K.head); the muzzle is in the head mesh so the texture mouth frames
# (mouth_anim) can open it; the nose is part 'nose' (HEAD_OWN). The hood lies DOWN so it is parented to the torso
# ('hood' starts with a noun 'hoodie'/'top'/'jacket' reach, not headwear). Drawstrings = 'strings' (no noun reaches).
# Measured off the picture (1.15 m from feet to crown, 1 px = .001173 m, z = (999 - y_px) * .001173, centre x 766):
# ear tops 1.125, crown 1.106, ear centres x +-.195 z 1.04 r .094, head widest +-.252 at .84, eyes x +-.115 z .89,
# nose z .832, muzzle centre z .80 half w .1, mouth z .775, chin ~.71, hood collar .63-.75 (+-.245), shoulders .585,
# body +-.25, sleeve cuffs out to +-.38 at z .42, hands to z .29 (x +-.35), hem .21, legs x +-.111 half w .088,
# feet centre x +-.14 half w .096, height .09.
import sys, os, json; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_bear', out('c_bear'), tex=(256, 128), tri_budget=(700, 1000))
FUR, MUZ, BLUE, STR, NOSE = '#a8682e', '#c9a274', '#5585ad', '#cec7b1', '#5a2e17'

# --- hips (fur, mostly inside the hoodie) and the hoodie body down to mid-thigh
hips = K.part('hips', None, (0, 0, .25), uv='tube', color=FUR, island=(16, 8))
hips.tube([((0, 0, .13), .15, .12), ((0, 0, .25), .2, .16)], n=8, caps=(True, False))
TORSO = [((0, -.004, .2), .236, .19), ((0, -.008, .28), .252, .2), ((0, -.008, .42), .25, .2),
         ((0, -.004, .52), .236, .19), ((0, 0, .595), .195, .165), ((0, .01, .655), .12, .11)]
torso = K.part('torso', 'hips', (0, 0, .25), uv='frontback', color=BLUE, density=1.5)
torso.tube(TORSO, n=10, sq=.9, caps=(True, False))
# neck: fur filling the V of the hood (skin group)
neck = K.part('neck', 'torso', (0, 0, .62), uv='front', color=FUR, island=(10, 8))
neck.tube([((0, -.02, .6), .1, .125), ((0, -.02, .73), .11, .13)], n=6, caps=(False, False))

# --- kangaroo pocket: a raised trapezoid on the front (starts with 'torso' so "red hoodie" reaches it)
pk = K.part('torso_pocket', 'torso', (0, -.2, .34), uv='front', color=BLUE, island=(16, 8))
def pring(y, k):
    return [Vector((-.15 * k, y, .27)), Vector((.15 * k, y, .27)), Vector((.105 * k, y, .41)), Vector((-.105 * k, y, .41))]
pk.loft([pring(-.19, 1.0), pring(-.214, .97)], caps=(False, True))

# --- hood folded down: a fat roll round the neck, both ends meeting in a V at the front (parented to the torso)
HP = [(.02, -.168, .63), (.09, -.17, .672), (.172, -.12, .705), (.207, -.02, .715), (.17, .1, .722), (0, .168, .73)]
HR = [(.04, .035), (.062, .055), (.074, .064), (.076, .066), (.084, .07), (.088, .074)]
path = [((x, y, z), a, b) for (x, y, z), (a, b) in zip(HP, HR)]
path = path + [((-x, y, z), a, b) for (x, y, z), a, b in reversed(path[:-1])]
hood = K.part('hood', 'torso', (0, 0, .7), uv='tube', color=BLUE, density=1.2)
hood.tube(path, n=6, up=(0, 0, 1), caps=(True, True))
# drawstrings out of the V, hanging down the chest, square pale ends
st = K.part('strings', 'hood', (0, -.19, .64), uv='front', color=STR, island=(12, 12))
for sx in (-1, 1):
    x = sx * .065
    st.tube([((x, -.19, .64), .009, .007), ((x, -.208, .52), .009, .007),
             ((x, -.209, .515), .02, .012), ((x, -.21, .47), .02, .012)], n=4, caps=(False, True))

# --- head: a big ball of our own rings, widest at the cheeks, bottom tucked into the hood
HEAD = [((0, -.005, .735), .19, .17), ((0, -.008, .80), .238, .2), ((0, -.008, .85), .252, .21),
        ((0, -.006, .91), .246, .21), ((0, -.002, .98), .228, .2), ((0, .002, 1.04), .19, .17), ((0, .004, 1.088), .11, .1)]
hd = K.part('head', 'neck', (0, 0, .72), uv='face', color=FUR, density=2.4)
hd.tube(HEAD, n=12, sq=.92, caps=(False, True))
# muzzle: a rounded pale box sticking out of the face, in the head mesh (the texture mouth opens on its front)
hd.tube([((0, -.17, .80), .1, .056), ((0, -.238, .802), .098, .056), ((0, -.268, .804), .076, .043)], n=8, up=(0, 0, 1), caps=(False, True))
# nose: a dark triangle wedge on top of the muzzle front (HEAD_OWN 'nose')
nb = K.part('nose', 'head', (0, -.26, .832), uv='front', color=NOSE, island=(8, 6))
nb.loft([[Vector((-.036, -.25, .846)), Vector((.036, -.25, .846)), Vector((0, -.252, .812))],
         [Vector((-.03, -.276, .842)), Vector((.03, -.276, .842)), Vector((0, -.272, .815))]], caps=(False, True))
# the strip of mouth pictures (no polygons): closed, half, open
mo = K.part('mouth', 'head', (0, -.27, .775), island=(48, 10), uv='front', color=MUZ); mo.frames = ['closed', 'half', 'open']

# --- ears: two thick round discs at the upper corners (HEAD_OWN 'ears'), pale inner disc painted on the front
ea = K.part('ears', 'head', (0, 0, 1.03), uv='front', color=FUR, density=1.6)
for sx in (-1, 1):
    c = Vector((sx * .2, .01, 1.035))
    ea.tube([(tuple(c + Vector((0, .035, 0))), .08, .08), (tuple(c + Vector((0, -.03, 0))), .094, .094)], n=8, up=(0, 0, 1), caps=(True, True))

# --- legs: short thick fur legs, round paw feet
th = K.part('thigh_L', 'hips', (.105, 0, .2), uv='tube', color=FUR, island=(10, 8))
th.tube([((.105, 0, .22), .085, .085), ((.11, -.005, .13), .09, .086)], n=6, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.11, -.005, .13), uv='tube', color=FUR, island=(12, 10))
sh.tube([((.11, -.005, .145), .089, .085), ((.12, -.01, .075), .085, .08)], n=6, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.125, -.01, .07), uv='front', color=FUR, density=1.6)
ft.tube([((.13, .05, .05), .082, .048), ((.135, -.015, .055), .096, .055), ((.137, -.075, .045), .085, .042)], n=6, sq=.85, up=(0, 0, 1), caps=(True, True))

# --- arms: wide drooping sleeves with a folded cuff (uparm/forearm = the sleeve), chunky fur mittens with a thumb
SH, EL, WR = Vector((.2, 0, .55)), Vector((.29, -.012, .45)), Vector((.335, -.022, .37))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=BLUE)
ua.tube([(tuple(SH + Vector((-.04, 0, .01))), .075, .08), (tuple(SH + Vector((.03, -.004, -.03))), .088, .09),
         (tuple(EL), .086, .084)], n=8, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=BLUE)
d = (WR - EL).normalized()
fa.tube([(tuple(EL - d * .01), .085, .083), (tuple(WR - d * .045), .074, .072), (tuple(WR - d * .04), .094, .09),
         (tuple(WR + d * .005), .09, .087)], n=8, caps=(False, True))
W = WR + d * .0
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=FUR, density=2)
hn.tube([((W.x, W.y, W.z + .01), .046, .047), ((W.x + .007, W.y - .005, W.z - .06), .062, .058),
         ((W.x + .006, W.y - .006, W.z - .125), .04, .038)], n=6, sq=.8, caps=(False, True))
hn.tube([((W.x - .035, W.y - .03, W.z - .035), .022, .02), ((W.x - .056, W.y - .042, W.z - .07), .017, .016), ((W.x - .062, W.y - .046, W.z - .092), 0, 0)],
        n=4, caps=(False, False))
for a in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand'): K.mirror(a + '_L', a + '_R')

# mouth_anim: the target is the smile's pixels on the muzzle front in the head island ('face' uv = flat from the
# front over the head's own box); the three frames sit side by side in the 'mouth' strip. Written by finish().
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); dd = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / dd.x * (w - 1), y0 + .5 + (1 - (z - a.z) / dd.z) * (h - 1))
    (l, t), (r, bt) = px(-.055, .8), px(.055, .755)
    mx, my, mw, mh = K.parts['mouth'].rect; fw = mw // 3
    tw, th_ = min(int(r - l) + 2, fw), min(int(bt - t) + 2, mh)
    tx, ty = int(round((l + r) / 2 - tw / 2)), int(round(t))
    K._manim = dict(target=[tx, ty, tw, th_], frames={n: [mx + i * fw, my, tw, th_] for i, n in enumerate(('closed', 'half', 'open'))})
    json.dump(dict(head_box=[list(a), list(b)], parts={n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
                   for n, p in K.parts.items() if p.verts}), open(os.path.join(K.out, 'marks.json'), 'w'))
    return used
K._pack = _pack

K.face_yaw = 20
K.finish(render=not os.environ.get('S_NORENDER'))
