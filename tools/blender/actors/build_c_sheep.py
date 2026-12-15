# c_sheep: streamer body for "cute sheep", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_sheep_ref.png (front view only; depth is a guess).
# A chubby upright sheep ~1.15 m: a huge lumpy cream wool ball body (hips + torso, lumps in the OUTLINE: ring radii
# alternate bump/valley up the body and the corners of each ring alternate out/in, staggered ring to ring), a lumpy wool
# cap over the head (part 'brows', a HEAD_OWN name, so a hat swap never takes it off), a dark round face with a smile,
# two long droopy dark ears sticking out sideways ('ears'), thin dark arms out ~40 degrees (the wool is wider than the
# shoulders, the picture's arms splay that far), dark hoof-mitten hands, short dark legs, hoof feet, a red ribbon collar
# ('ribbon') and a gold bell ('bell'): neither name is reached by a garment noun, so both keep their colour.
# The head is our own 10-corner rings (not K.head); the texture mouth (mouth_anim) is set by hand as in c_bear.
# Measured off the picture (silhouette per row against the grey background; 1.15 m feet to cap top, 1 px = .001164 m,
# z = (1000 - y_px) * .001164, centre x 748): cap top 1.15, cap half widths .115 @1.094, .217 @1.048, .253 @1.0,
# .282 @.954, .285 @.908, .287 @.861; face +-.178, chin .663, eyes x +-.093 z .80 (46 x 75 px), smile z .727 x +-.042;
# ears root (+-.18, .815) to tip (+-.40, .72); collar .64-.67 +-.15; bell z .53-.64, lip +-.06; body half widths .242 @.629,
# .275 @.582, .289 @.559, .305 @.35-.47, .295 @.30, .253 @.256, .228 @.233, .187 @.186, .151 @.163, bottom .145;
# hands centre (+-.39, .396), bottom .343, half width .058; legs x +-.12 half .035 z .07-.15; hooves +-.136 half .059, 0-.07.
import sys, os, json; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_sheep', out('c_sheep'), tex=(256, 128), tri_budget=(700, 1000))
WOOL, FACE, LIMB, HOOF, RED, GOLD = '#e6d4b8', '#625153', '#54494b', '#3f3639', '#9a1f1c', '#d9a84e'


def lumps(n, i, amp):
    """corner multipliers: alternate out/in round the ring, staggered from ring to ring (cloud lumps)"""
    return [1 + amp * (1 if (k + i) % 2 == 0 else -1) for k in range(n)]


# --- wool body: hips close the bottom of the ball, the torso rises to the collar. (z, half width, bump amp)
DR = .84  # depth / width
hips = K.part('hips', None, (0, 0, .22), uv='tube', color=WOOL)
# phase=0 puts a corner exactly on each side of the outline, so the staggered out/in corners make the outline bumps
hips.tube([((0, .0, .145), .13, .13 * DR, lumps(12, 0, .06)), ((0, .0, .182), .2, .2 * DR, lumps(12, 1, .075)),
           ((0, 0, .225), .245, .245 * DR, lumps(12, 0, .075))], n=12, phase=0, caps=(True, False))
TOR = [(.215, .245), (.27, .275), (.32, .296), (.37, .308), (.42, .312), (.47, .307), (.52, .298), (.565, .288),
       (.605, .255), (.635, .16)]
torso = K.part('torso', 'hips', (0, 0, .22), uv='frontback', color=WOOL, density=1.4)
torso.tube([((0, 0, z), w, w * (DR if z < .6 else .78), lumps(12, i, .075 if z < .6 else .05 if z < .63 else .0)) for i, (z, w) in enumerate(TOR)],
           n=12, phase=0, caps=(False, False))
neck = K.part('neck', 'torso', (0, 0, .62), uv='tube', color=FACE, island=(6, 6))
neck.tube([((0, -.03, .6), .08, .07), ((0, -.04, .69), .08, .07)], n=4, caps=(False, False))

# --- ribbon collar round the neck line (front a little lower) and the bell hanging from its front
rb = K.part('ribbon', 'torso', (0, -.03, .65), uv='tube', color=RED, island=(40, 6))
rb.tube([((0, -.035, .638), .162, .15), ((0, -.035, .668), .158, .146)], n=12, caps=(False, False))
for v in rb.verts: v.z -= .02 * max(0.0, -(v.y + .035) / .15)
bl = K.part('bell', 'ribbon', (0, -.215, .645), uv='front', color=GOLD, island=(12, 12))
bl.tube([((0, -.215, .655), 0, 0), ((0, -.222, .645), .028, .026), ((0, -.236, .617), .04, .037), ((0, -.252, .578), .045, .041),
         ((0, -.266, .545), .066, .058)],
        n=6, caps=(False, True))

# --- head: a round dark face of our own rings, pushed forward so the face sits in front of the wool shoulders
HEAD = [((0, -.045, .662), .11, .095), ((0, -.05, .69), .155, .13), ((0, -.052, .735), .178, .15), ((0, -.05, .79), .183, .155),
        ((0, -.046, .85), .172, .15), ((0, -.04, .9), .14, .13), ((0, -.035, .935), .08, .08)]
hd = K.part('head', 'neck', (0, -.04, .67), uv='face', color=FACE, density=2.4)
hd.tube(HEAD, n=10, caps=(False, False))
# the strip of mouth pictures (no polygons): closed, half, open
mo = K.part('mouth', 'head', (0, -.2, .727), island=(48, 16), uv='front', color=FACE); mo.frames = ['closed', 'half', 'open']

# --- wool cap: a lumpy cloud over the skull, its front edge riding up to the forehead, sides and back hanging lower.
# HEAD_OWN name 'brows' (never headwear). (z, half width, half depth, amp)
CAP = [(.72, .235, .215, .06), (.78, .275, .24, .08), (.84, .29, .25, .08), (.895, .292, .252, .08), (.95, .29, .25, .08),
       (1.0, .262, .235, .09), (1.05, .218, .2, .1), (1.1, .14, .13, .1)]
cp = K.part('brows', 'head', (0, 0, .95), uv='frontback', color=WOOL, density=1.6)
cp.tube([((0, .0, z), w, d, lumps(12, i, a)) for i, (z, w, d, a) in enumerate(CAP)] + [((0, .0, 1.15), 0, 0)], n=12, phase=0, caps=(False, False))
for v in cp.verts:  # shear the low rings: front up, back down (forehead clear, wool down the nape)
    if abs(v.z - .72) < 1e-4 and (v.x / .235) ** 2 + (v.y / .215) ** 2 > 1.01: v.z -= .03   # out corners hang lower: a scalloped edge
    k = max(0.0, 1 - (v.z - .72) / .25)
    v.z += (.7 * max(0.0, -v.y) - .35 * max(0.0, v.y)) * k

# --- ears: long droopy dark leaves sticking out sideways and a little down (HEAD_OWN 'ears')
ea = K.part('ears', 'head', (0, -.02, .8), uv='front', color=FACE, density=1.4)
ea.tube([((.165, -.015, .805), .035, .02), ((.24, -.025, .79), .066, .029), ((.32, -.035, .757), .078, .032),
         ((.385, -.04, .726), .056, .026), ((.408, -.04, .714), 0, 0)], n=6, caps=(False, False))
ea.mirror_x()

# --- legs: short dark legs under the wool, hoof feet with a flared base
th = K.part('thigh_L', 'hips', (.12, 0, .2), uv='tube', color=LIMB, island=(6, 6))
th.tube([((.12, 0, .2), .04, .04), ((.121, -.004, .12), .037, .036)], n=4, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.121, -.004, .12), uv='tube', color=LIMB, island=(8, 6))
sh.tube([((.121, -.004, .13), .037, .036), ((.128, -.01, .06), .036, .034)], n=4, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.132, -.01, .06), uv='front', color=HOOF, density=1.3)
ft.tube([((.134, .035, .036), .05, .034), ((.135, -.012, .036), .06, .037), ((.136, -.06, .03), .055, .03)],
        n=6, sq=.75, up=(0, 0, 1), caps=(True, True))

# --- arms: thin dark arms splayed out past the wool, hoof mittens (a dark cleft painted on the front)
SH, EL, WR = Vector((.25, 0, .535)), Vector((.33, -.012, .462)), Vector((.378, -.02, .41))
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=LIMB, island=(10, 8))
ua.tube([(tuple(SH + Vector((-.03, 0, .025))), .034, .034), (tuple(EL), .031, .03)], n=6, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=LIMB, island=(10, 8))
d = (WR - EL).normalized()
fa.tube([(tuple(EL - d * .01), .031, .03), (tuple(WR), .029, .028)], n=6, caps=(False, False))
hn = K.part('hand_L', 'forearm_L', tuple(WR), uv='front', color=LIMB, density=1.6)
W = WR
hn.tube([(tuple(W - d * .005), .03, .029), (tuple(W + d * .035), .052, .046), (tuple(W + d * .085), .056, .048),
         (tuple(W + d * .12), .036, .032)], n=6, sq=.85, caps=(False, True))
mirror_limbs(K)

# mouth_anim: the target is the smile's pixels on the head island ('face' uv = flat from the front over the head's own
# box); the three frames sit side by side in the 'mouth' strip. Written by finish() into islands.json.
_pack0 = K._pack
def _pack():
    used = _pack0()
    hv = K.parts['head'].verts; a = Vector([min(v[i] for v in hv) for i in range(3)]); b = Vector([max(v[i] for v in hv) for i in range(3)]); dd = b - a
    x0, y0, w, h = K.parts['head'].rect
    px = lambda x, z: (x0 + .5 + (x - a.x) / dd.x * (w - 1), y0 + .5 + (1 - (z - a.z) / dd.z) * (h - 1))
    (l, t), (r, bt) = px(-.06, .752), px(.06, .7)
    mx, my, mw, mh = K.parts['mouth'].rect; fw = mw // 3
    tw, th_ = min(int(r - l) + 2, fw), min(int(bt - t) + 2, mh - 6)
    tx, ty = int(round((l + r) / 2 - tw / 2)), int(round(t))
    oy = (mh - th_) // 2  # frames sit mid-strip with face-coloured rows round them (mip levels blend the neighbours in)
    K._manim = dict(target=[tx, ty, tw, th_], frames={n: [mx + i * fw, my + oy, tw, th_] for i, n in enumerate(('closed', 'half', 'open'))})
    json.dump(dict(head_box=[list(a), list(b)], parts={n: [[min(v[i] for v in p.verts) for i in range(3)], [max(v[i] for v in p.verts) for i in range(3)]]
                   for n, p in K.parts.items() if p.verts}), open(os.path.join(K.out, 'marks.json'), 'w'))
    return used
K._pack = _pack

K.face_yaw = 20
K.finish(render=not os.environ.get('S_NORENDER'))
