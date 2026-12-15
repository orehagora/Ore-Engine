# c_penguin: streamer body for "cute penguin in a scarf", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_penguin_in_a_scarf_ref.png (front view only; depth is a guess).
# A chubby upright penguin, head and body one pear (head ~40% of the height, no visible neck): navy back, sides and
# head, a white heart-shaped face mask pointed between the eyes, big white belly (both paint), tall dark eyes, pink
# blush, a short orange diamond beak, a ribbed bobble hat with a turned-up cuff and a pom-pom, a fat striped scarf ring
# with one long striped end down the chest ending in a fringe, short navy flippers with teal mittens, big flat feet.
# The head is our own rings (not K.head, which reads as a human child). Upper beak = part 'nose' (a HEAD_OWN name:
# 'beak' is not in engine/core/actor.cpp kHeadOwn); the lower beak is a wedge in the head mesh itself so the head's
# texture mouth frames (mouth_anim) can open it while the streamer talks.
# Measured off the picture (1.10 m to the pom top, 1 px = .00111 m, z = (1000 - y_px) * .00111): pom top 1.10,
# hat crown 1.03, cuff .79-.89 (+-.23), head widest +-.245 at .70, eyes z .753 x +-.102, beak centre z .683,
# scarf ring .545-.64 (+-.21), shoulders .53, body widest +-.258 at .28, body bottom .08, feet z 0-.11 at x +-.13.
import sys, os, json; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_penguin', out('c_penguin'), tex=(256, 128), tri_budget=(700, 1000))
NAVY, WHITE, BEAK, TEAL, CREAM, FOOT = '#252a45', '#e0d6cb', '#e08025', '#2a7570', '#d6cabd', '#d8761c'

# --- body: one pear with the head; hips close the bottom, the torso rises to the scarf
hips = K.part('hips', None, (0, 0, .2), uv='tube', color=NAVY)
hips.tube([((0, -.005, .05), .12, .1), ((0, -.012, .11), .205, .175), ((0, -.012, .2), .245, .212)], n=12, caps=(True, False))
TORSO = [((0, -.012, .19), .243, .21), ((0, -.018, .29), .258, .225), ((0, -.014, .40), .248, .216),
         ((0, -.006, .50), .224, .196), ((0, 0, .58), .19, .17)]
torso = K.part('torso', 'hips', (0, 0, .2), uv='frontback', color=NAVY, density=1.6)
torso.tube(TORSO, n=12, caps=(False, False))
neck = K.part('neck', 'torso', (0, 0, .55), uv='tube', color=NAVY, island=(6, 6))
neck.tube([((0, 0, .53), .15, .14), ((0, 0, .6), .15, .14)], n=4, caps=(False, False))

# --- head: a big egg of our own rings, widest at the cheeks, narrowing into the scarf and up under the hat
HEAD = [((0, .0, .555), .15, .14), ((0, -.004, .61), .19, .175), ((0, -.008, .67), .238, .212), ((0, -.008, .73), .246, .216),
        ((0, -.004, .80), .224, .2), ((0, 0, .87), .196, .18), ((0, .004, .93), .15, .14)]
hd = K.part('head', 'neck', (0, 0, .57), uv='face', color=NAVY, density=2.2)
hd.tube(HEAD, n=12, caps=(False, True))
# lower beak: a small wedge in the head mesh (the texture mouth opens it)
LB = [((0, -.19, .662), .046, .017), ((0, -.222, .658), .038, .014), ((0, -.25, .662), 0, 0)]
hd.tube(LB, n=4, up=(0, 0, 1), phase=0, caps=(False, False))
# upper beak: a short diamond sticking out of the face (HEAD_OWN name 'nose')
nb = K.part('nose', 'head', (0, -.2, .69), uv='front', color=BEAK, density=2)
nb.tube([((0, -.19, .696), .06, .034), ((0, -.232, .692), .054, .03), ((0, -.29, .678), 0, 0)], n=4, up=(0, 0, 1), phase=0, caps=(False, False))
# the strip of mouth pictures (no polygons): closed, half, open
mo = K.part('mouth', 'head', (0, -.23, .655), island=(42, 10), uv='front', color=BEAK); mo.frames = ['closed', 'half', 'open']

# --- bobble hat: a ribbed crown, a fat turned-up cuff, a round pom-pom
hat = K.part('hat', 'head', (0, 0, .9), uv='tube', color=TEAL)
hat.tube([((0, 0, .875), .205, .19), ((0, .002, .95), .2, .186), ((0, .004, 1.0), .168, .156), ((0, .004, 1.026), .1, .094),
          ((0, .004, 1.032), 0, 0)], n=12, caps=(False, False))
cuff = K.part('hat_cuff', 'hat', (0, 0, .84), uv='tube', color=TEAL)
cuff.tube([((0, -.004, .786), .224, .207), ((0, -.004, .806), .238, .22), ((0, -.002, .875), .236, .218), ((0, 0, .898), .21, .195)],
          n=12, caps=(False, False))
pom = K.part('hat_pom', 'hat', (0, .004, 1.03), uv='tube', color=CREAM)
pom.tube([((0, .004, .985), 0, 0), ((0, .004, 1.0), .048, .046), ((0, .004, 1.03), .068, .064), ((0, .004, 1.068), .062, .058),
          ((0, .004, 1.092), .036, .034), ((0, .004, 1.102), 0, 0)], n=8, caps=(False, False))

# the hat sits pushed back: its front rides up to z ~.87 over the forehead, the sides stay at ~.79 (as in the picture)
from mathutils import Matrix
_tilt = Matrix.Translation((0, 0, .855)) @ Matrix.Rotation(-0.36, 4, 'X') @ Matrix.Translation((0, 0, -.855))
for _n in ('hat', 'hat_cuff', 'hat_pom'):
    _p = K.parts[_n]; _p.pivot = _tilt @ _p.pivot
    for _v in _p.verts: _v[:] = _tilt @ _v + Vector((0, .0, .015))

# --- scarf: a fat ring round the neck line and one long end down the chest (character's left), fringed
sc = K.part('scarf', 'torso', (0, 0, .59), uv='tube', color=TEAL, density=1.2)
sc.tube([((0, -.004, .53), .222, .204), ((0, -.008, .588), .246, .226), ((0, -.006, .646), .226, .209)], n=12, caps=(False, False))
fl = K.part('scarf_flap', 'scarf', (.097, -.21, .58), uv='front', color=TEAL, density=1.2)
FL = [((.094, -.218, .6), .066, .014), ((.096, -.24, .5), .07, .014), ((.098, -.264, .4), .072, .014),
      ((.098, -.274, .3), .072, .014), ((.098, -.272, .252), .072, .014)]
fl.tube(FL, n=4, caps=(False, True))
for dx in (-.054, -.018, .018, .054):  # the fringe: four short strands
    fl.tube([((.098 + dx, -.27, .256), .011, .006), ((.098 + dx * 1.08, -.268, .225), .009, .005), ((.098 + dx * 1.12, -.264, .198), 0, 0)],
            n=3, caps=(False, False))

# --- legs: hidden stubs inside the body (the rig needs them) and big flat orange feet
th = K.part('thigh_L', 'hips', (.11, 0, .2), uv='tube', color=NAVY, island=(6, 6))
th.tube([((.11, 0, .2), .05, .05), ((.12, -.01, .13), .045, .045)], n=4, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.12, -.01, .13), uv='tube', color=NAVY, island=(6, 6))
sh.tube([((.12, -.01, .14), .045, .045), ((.13, -.02, .06), .04, .04)], n=4, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.13, -.02, .05), uv='top', color=FOOT, density=1.2)
ft.tube([((.13, .02, .04), .05, .03), ((.133, -.09, .038), .074, .034), ((.138, -.21, .022), .088, .022, [1, 1.05, 1.1, .9, 1.1, 1.05])],
        n=6, sq=.6, up=(0, 0, 1), caps=(True, True))

# --- flippers held a little out, longer than the picture so the hands reach a keyboard; chunky teal mittens
SH, EL, WR = Vector((.2, 0, .535)), Vector((.29, -.01, .41)), Vector((.335, -.018, .305))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=NAVY)
ua.tube([(tuple(SH + Vector((-.035, 0, .0))), .04, .05), (tuple(SH + Vector((.028, -.004, -.04))), .052, .056),
         (tuple(EL), .047, .048)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=NAVY)
fa.tube([(tuple(EL + Vector((-.004, 0, .015))), .046, .047), (tuple(WR + Vector((0, 0, .012))), .036, .038)], n=6, caps=(False, True))
W = WR
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=TEAL, density=2)
hn.tube([((W.x, W.y, W.z + .018), .032, .036), ((W.x + .004, W.y - .004, W.z - .035), .046, .052), ((W.x + .006, W.y - .006, W.z - .085), .044, .05),
         ((W.x + .005, W.y - .006, W.z - .122), .03, .036)], n=6, sq=.8, caps=(False, True))
hn.tube([((W.x - .03, W.y - .022, W.z - .03), .017, .016), ((W.x - .05, W.y - .034, W.z - .062), .013, .013), ((W.x - .056, W.y - .038, W.z - .082), 0, 0)],
        n=4, caps=(False, False))
mirror_limbs(K)

# mouth_anim: the target is the lower beak's pixels on the head island ('face' uv = flat from the front over the
# head's own box); the three frames sit side by side in the 'mouth' strip. Written by finish() into islands.json.
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); d = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / d.x * (w - 1), y0 + .5 + (1 - (z - a.z) / d.z) * (h - 1))
    (l, t), (r, bt) = px(-.05, .68), px(.05, .638)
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
