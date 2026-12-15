# c_robot: streamer body for "cute robot buddy", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_round_robot_ref.png (front view only; every depth is a guess).
# A small round robot: a big rounded-box head (wider than the body) with a dark screen face (two glowing ovals, a
# curved smile: the texture mouth frames), an orange stripe over the crown, round orange ear dials with grey centres,
# a short grey antenna with an orange ball, an egg body with a raised orange chest panel and a round glowing light,
# short grey arms with big white cuffs and grey three-fingered clamp hands, short grey legs in big white boots.
# Not K.head (a human face): the head is our own 12-corner rounded-box rings, uv 'face'.
# Measured off the picture (1536x1024, centre x 768, feet at y 1000; 1 px = .0012 m): ball top 1.156, head .60-1.058
# (+-.293), screen +-.216 x .654-.906, eyes +-.118 at .78 (+-.03 x +-.058), smile .685-.74, ear dials at .78 (r .1),
# neck .565-.6, body egg .27-.585 (widest +-.207 at .43), panel .40-.564, light at .476, cuffs at x +-.29 z .345-.43,
# boots 0-.19 at x +-.13.
import sys, os, json; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs
from ps1kit import Kit
from mathutils import Vector, geometry
K = Kit('c_robot', out('c_robot'), tex=(256, 128), tri_budget=(700, 1000))
SHELL, ORANGE, GREY, DARK, SCREEN, CYAN = '#cfc3bf', '#e08040', '#6c6870', '#5a5558', '#1e1e20', '#60e8f0'


def front_y(part, x, z):
    """y of the part's frontmost surface straight in front of (x, z)."""
    best = None; o = Vector((x, -2, z)); d = Vector((0, 1, 0))
    for f, _ in part.faces:
        P = [part.verts[i] for i in f]
        for i in range(1, len(P) - 1):
            h = geometry.intersect_ray_tri(P[0], P[i], P[i + 1], d, o, True)
            if h is not None and (best is None or h.y < best): best = h.y
    return best


# --- body: an egg; hips close the bottom, the torso rises to the neck
hips = K.part('hips', None, (0, 0, .36), uv='tube', color=SHELL, island=(30, 12))
hips.tube([((0, 0, .282), .135, .115), ((0, 0, .36), .2, .165)], n=12, caps=(True, False))
TORSO = [((0, 0, .36), .2, .165), ((0, 0, .43), .207, .17), ((0, 0, .50), .19, .158), ((0, 0, .55), .162, .138), ((0, 0, .585), .1, .09)]
torso = K.part('torso', 'hips', (0, 0, .36), uv='frontback', color=SHELL, density=1.4)
torso.tube(TORSO, n=12, caps=(False, True))
# the chest panel: a raised orange shield lying on the front of the egg (keeps its colour: no garment noun reaches it)
pn = K.part('panel', 'torso', (0, -.17, .48), uv='front', color=ORANGE, density=1.6)
ROWS = [(.566, .108), (.53, .132), (.48, .14), (.43, .118), (.402, .078)]
grid = [[(t * hw, front_y(torso, t * hw, z) - .015, z) for t in (-1, -.5, 0, .5, 1)] for z, hw in ROWS]
for r in range(len(grid) - 1):
    for c in range(4): pn.face([grid[r][c], grid[r][c + 1], grid[r + 1][c + 1], grid[r + 1][c]])
yl = front_y(torso, 0, .476) - .007
gl = K.part('glow_light', 'panel', (0, yl, .476), uv='front', color='#c8f4f8')
gl.tube([((0, yl + .004, .476), .03, .03), ((0, yl - .012, .476), .025, .025)], n=8, up=(0, 0, 1), caps=(False, True))
neck = K.part('neck', 'torso', (0, 0, .57), uv='tube', color=DARK, island=(10, 6))
neck.tube([((0, 0, .56), .05, .048), ((0, 0, .63), .045, .043)], n=6, caps=(False, False))

# --- head: a rounded box of our own rings, flat screen front, a dome on top
HEAD = [((0, 0, .60), .15, .135), ((0, 0, .63), .232, .205), ((0, 0, .69), .274, .24), ((0, 0, .78), .293, .252),
        ((0, 0, .87), .29, .25), ((0, 0, .95), .262, .228), ((0, 0, 1.01), .2, .178), ((0, 0, 1.046), .11, .1), ((0, 0, 1.058), 0, 0)]
hd = K.part('head', 'neck', (0, 0, .6), uv='face', color=SHELL, density=2.3)
hd.tube(HEAD, n=12, sq=.55, caps=(True, False))
# ear dials: an orange ring with a grey face on each side (HEAD_OWN 'ears', so a hat swap keeps them)
ea = K.part('ears', 'head', (0, 0, .78), uv='side', color=ORANGE, density=1.6)
for sx in (1, -1):
    ea.tube([((sx * .268, 0, .78), .098, .098), ((sx * .322, 0, .78), .1, .1), ((sx * .336, 0, .78), .07, .07)], n=8, caps=(False, True), up=(0, 0, 1))
# the glowing eyes: flat ovals a hair in front of the screen (HEAD_OWN 'glow_eye_*', lit by themselves)
import math
for s, sx in (('L', 1), ('R', -1)):
    ex, ez = sx * .118, .78
    pts = [(ex + .03 * math.cos(a), 0, ez + .058 * math.sin(a)) for a in (2 * math.pi * k / 8 for k in range(8))]
    pts = [(x, front_y(hd, x, z) - .004, z) for x, _, z in pts]
    K.part('glow_eye_' + s, 'head', (ex, pts[0][1], ez), uv='front', color=CYAN, island=(6, 8)).face(pts)
# the strip of mouth pictures (no polygons): closed, half, open
mo = K.part('mouth', 'head', (0, -.25, .71), island=(42, 10), uv='front', color=CYAN); mo.frames = ['closed', 'half', 'open']
# antenna: a grey stalk bending to the right, an orange ball (headwear: a hat replaces it)
an = K.part('antenna', 'head', (.02, 0, 1.045), uv='tube', color=GREY, island=(6, 10))
an.tube([((.012, 0, 1.03), .016, .016), ((.016, 0, 1.1), .015, .015), ((.04, 0, 1.138), .014, .014)], n=4, caps=(False, False))
tp = K.part('antenna_tip', 'antenna', (.062, 0, 1.16), uv='tube', color=ORANGE, island=(12, 8))
tp.tube([((.062, 0, 1.114), 0, 0), ((.062, 0, 1.128), .033, .033), ((.062, 0, 1.16), .048, .048), ((.062, 0, 1.192), .033, .033), ((.062, 0, 1.206), 0, 0)],
        n=6, caps=(False, False))

# --- legs: short grey stubs into big rounded white boots
th = K.part('thigh_L', 'hips', (.075, 0, .33), uv='tube', color=GREY, island=(8, 10))
th.tube([((.075, 0, .33), .037, .037), ((.1, -.005, .2), .035, .035)], n=6, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.1, -.005, .2), uv='tube', color=GREY, island=(8, 8))
sh.tube([((.1, -.005, .21), .035, .035), ((.122, -.01, .13), .034, .034)], n=6, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.125, -.01, .15), uv='side', color=SHELL, density=1.5)
ft.tube([((.127, -.012, .195), .062, .064), ((.128, -.014, .09), .07, .072)], n=6, caps=(True, False))
ft.tube([((.128, .07, .056), .072, .052), ((.131, -.02, .064), .096, .064), ((.135, -.12, .054), .09, .052), ((.138, -.178, .036), .052, .032)],
        n=6, sq=.7, up=(0, 0, 1), caps=(True, True))

# --- arms: grey segmented upper arm about 40 degrees out, a big white cuff, a grey three-fingered clamp
ua = K.part('uparm_L', 'torso', (.155, 0, .54), uv='tube', color=GREY)
ua.tube([((.13, 0, .552), .034, .034), ((.2, -.002, .5), .037, .037), ((.268, -.005, .446), .033, .033)], n=6, caps=(False, True))
fa = K.part('forearm_L', 'uparm_L', (.272, -.005, .445), uv='tube', color=GREY)
fa.tube([((.272, -.005, .448), .032, .032), ((.284, -.008, .43), .056, .056), ((.3, -.012, .342), .054, .054)], n=6, caps=(False, True))
W = Vector((.305, -.012, .35))
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=GREY, density=2)
hn.tube([((.304, -.012, .352), .03, .034), ((.314, -.015, .318), .036, .04), ((.318, -.016, .292), .03, .035)], n=6, caps=(False, True))
for p0, p1, p2 in (((.33, -.034, .302), (.345, -.04, .262), (.326, -.036, .232)),      # front finger, curling in
                   ((.33, .008, .302), (.345, .01, .262), (.326, .008, .232)),          # back finger
                   ((.296, -.034, .306), (.284, -.044, .278), (.29, -.04, .256))):      # thumb, inner side
    hn.tube([(p0, .014, .013), (p1, .013, .012), (p2, 0, 0)], n=4, caps=(False, False))
for v in hn.verts: v[:] = W + (v - W) * 1.5   # the picture's clamps are big and chunky
mirror_limbs(K)

# mouth_anim: the target is the smile's pixels on the head island ('face' uv = flat from the front over the head's box);
# the three frames sit side by side in the 'mouth' strip. Written by finish() into islands.json.
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); d = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / d.x * (w - 1), y0 + .5 + (1 - (z - a.z) / d.z) * (h - 1))
    (l, t), (r, bt) = px(-.06, .745), px(.06, .675)
    mx, my, mw, mh = K.parts['mouth'].rect; fw = mw // 3
    tw, th_ = min(int(r - l) + 2, fw), min(int(bt - t) + 2, mh)
    tx, ty = int(round((l + r) / 2 - tw / 2)), int(round(t))
    K._manim = dict(target=[tx, ty, tw, th_], frames={n: [mx + i * fw, my, tw, th_] for i, n in enumerate(('closed', 'half', 'open'))})
    json.dump(dict(head_box=[list(a), list(b)], parts={n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
                   for n, p in K.parts.items() if p.verts}), open(os.path.join(K.out, 'marks.json'), 'w'))
    return used
K._pack = _pack

K.face_yaw = 15
K.finish(render=not os.environ.get('S_NORENDER'))
