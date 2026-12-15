# c_mushroomkid: streamer body for "cute mushroom kid", FF8-class budget (700-1000 triangles, one 256x128 sheet).
# Reference: library/refs/streamer_cute_mushroom_kid_ref.png (front view only; depth is a guess).
# A chibi forest-sprite child about 3.3 heads tall under a huge TALL BELL toadstool cap (small flat top, straight
# sloping sides flaring to a rim ~1.9x the head width, warm brown with pale flecks) whose pale ribbed gill underside
# shows from the front as a cream band framing the head; round face, choppy light-brown fringe and side locks, small
# pointed ears sticking out sideways, big brown eyes, rosy cheeks, small smile; a short poncho of three rows of big
# pointed leaves (tips zigzag the outline) from the neck to the hips; bare arms; cream leggings; small brown shoes.
# Measured off the picture (cap top y=13 .. soles y=997, 1 px = .00117 m, z = (997 - y) * .00117, centre x = 768):
# cap half widths z 1.135:.024, 1.12:.07, 1.05:.12, .956:.167, .909:.211, .862:.259, .815:.305, .745:.345 (rim);
# cap front edge z .874, back rim edge (seen under the cap) z .61; face half width .13, chin z .638, eyes z .74;
# ear tips x +-.2 z .735; collar z .605 half .09; shoulder leaves half .23 at z .465; leaf hem tips z .29 half .165;
# hands at x +-.27 z .32-.40; legs x +-.055 half .045; shoes z 0-.1.
# Parts: cap = 'hat' (takes "red hat"), its underside 'gills' (no GROUPS noun reaches it: stays cream);
# leaf poncho = 'capelet' (shoulder row), 'capelet_mid', 'capelet_hem' (GROUPS "top", "robe", "dress" reach 'capelet').
import sys, os, json, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out, mirror_limbs
from ps1kit import Kit
from mathutils import Vector
K = Kit('c_mushroomkid', out('c_mushroomkid'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR, CAP, GILL, LEAF, LEG, SHOE = '#d0a078', '#7a5a32', '#8c4e2b', '#c8b08a', '#6a7028', '#c8b48e', '#6e4424'

# --- trunk: small kid body (hidden under the poncho, painted leaf green on top, cream leggings at the hips)
hips = K.part('hips', None, (0, 0, .3), uv='tube', color=LEG)
hips.tube([((0, .002, .225), .085, .066), ((0, 0, .315), .118, .085)], n=8, sq=.85, caps=(True, False))
torso = K.part('torso', 'hips', (0, 0, .3), uv='frontback', color=LEAF)
torso.tube([((0, 0, .3), .12, .087), ((0, -.004, .46), .128, .09), ((0, .006, .58), .07, .06)], n=8, sq=.85, caps=(False, False))
neck = K.part('neck', 'torso', (0, .006, .57), uv='tube', color=SKIN, island=(8, 8))
neck.tube([((0, .006, .56), .045, .042), ((0, -.004, .665), .042, .04)], n=6, caps=(False, False))

# --- head: big round chibi head (kit anime head, own pointed ears below)
K.head('neck', (0, -.03, .638), .30, width=.375, density=3, style='anime', nose=.55, ears=False, color=SKIN)
K.hair(front=.68, side=.42, back=.12, fringe=.16, side_len=.15, show_brows=True, back_len=.14, thick=.2, lift=.1, sub=2, points=1,
       jitter=.6, clump=2, sweep=.15, curl=.2, seed=3, color=HAIR)
# small pointed ears sticking out sideways (and a little up) between the side locks
ex, ey, ez = K.marks['ear_L']
ears = K.part('ears', 'head', (ex, ey, ez), uv='side', color=SKIN, density=2)
ears.tube([((ex - .02, ey + .004, ez - .03), .028, .012), ((ex + .03, ey + .012, ez - .018), .022, .01), ((ex + .095, ey + .028, ez + .006), 0, 0)],
          n=4, phase=0, caps=(False, False))
ears.mirror_x()

# --- the cap: a tall bell (own rings), small flat top, straight sloping sides, flared rim; sheared so the front lifts
YC = K.marks['crown'][1]
N = 16
CAPR = [(1.153, 0), (1.143, .075), (1.095, .108), (1.03, .138), (.91, .222), (.82, .315), (.745, .362)]
hat = K.part('hat', 'head', (0, YC, .86), uv='tube', color=CAP, density=1.0)
hat.tube([((0, YC, z), r, r) for z, r in CAPR], n=N, caps=(False, False))
# the rim lip turns under, then the ribbed gill underside runs in and up to the hair
gills = K.part('gills', 'hat', (0, YC, .78), uv='tube', color=GILL, density=1.0)
gills.tube([((0, YC, .74), .359, .359), ((0, YC, .79), .295, .295, [1, .92] * (N // 2)), ((0, YC, .845), .23, .23)],
           n=N, caps=(False, False))
SHEAR, SHEAR_BACK = .4, .62  # the front rim rides up to the forehead, the back drops to the neck so the gills show from a camera above
for _n in ('hat', 'gills'):
    for v in K.parts[_n].verts: v.z += (SHEAR if v.y < YC else SHEAR_BACK) * (YC - v.y)

# --- leaf poncho: three rows of big pointed leaves; each row's bottom ring alternates leaf tip (down, out) and notch
def leaf_row(name, top, bot, n=20, drop=.04, rise=.018, out_=1.07, mid=None):
    """top/bot = (z, half width, half depth); bottom ring: even corners = leaf tips, odd = notches (n/2 leaves)."""
    p = K.part(name, 'torso', (0, 0, top[0]), uv='tube', color=LEAF, density=1.3)
    path = [((0, 0, top[0]), top[1], top[2])]
    if mid: path.append(((0, 0, mid[0]), mid[1], mid[2]))
    path.append(((0, 0, bot[0]), bot[1], bot[2], [out_ if k % 2 == 0 else .96 for k in range(n)]))
    p.tube(path, n=n, phase=0, caps=(False, False))
    k0 = len(p.verts) - n  # the last ring's corners (welded verts are appended in ring order)
    for k, v in enumerate(p.verts[k0:]):
        v.z += -drop if k % 2 == 0 else rise
    return p
leaf_row('capelet', (.635, .085, .075), (.465, .31, .2), n=16, mid=(.57, .24, .16), drop=.06, rise=.02, out_=1.18)
leaf_row('capelet_mid', (.52, .15, .115), (.385, .225, .16), n=16, drop=.055, rise=.02, out_=1.14)
leaf_row('capelet_hem', (.43, .148, .112), (.305, .19, .14), n=16, drop=.055, rise=.02, out_=1.14)

# --- legs: cheap (they sit behind the desk), cream leggings, small brown shoes
th = K.part('thigh_L', 'hips', (.056, 0, .3), uv='tube', color=LEG)
th.tube([((.055, 0, .31), .05, .05), ((.058, -.005, .175), .042, .044)], n=5, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.058, -.005, .175), uv='tube', color=LEG)
sh.tube([((.058, -.005, .185), .041, .043), ((.062, 0, .085), .034, .035)], n=5, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.062, 0, .08), uv='side', color=SHOE)
ft.tube([((.064, .04, .05), .042, .045), ((.068, -.03, .052), .054, .05), ((.072, -.1, .034), .048, .034)], n=5, sq=.6, up=(0, 0, 1), caps=(True, True))

# --- bare arms angled out from under the shoulder leaves, chunky mitten hands with a thumb
SH, EL, WR = Vector((.155, 0, .495)), Vector((.25, -.004, .405)), Vector((.305, -.012, .33))  # hangs about 25-30 degrees out
ua = K.part('uparm_L', 'torso', tuple(SH), uv='tube', color=SKIN)
ua.tube([(tuple(SH + Vector((-.03, 0, 0))), .036, .038), (tuple(SH + Vector((.02, -.002, -.04))), .042, .043), (tuple(EL), .036, .037)], n=5, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', tuple(EL), uv='tube', color=SKIN)
fa.tube([(tuple(EL + Vector((-.003, 0, .012))), .035, .036), (tuple(WR + Vector((0, 0, .01))), .029, .031)], n=6, caps=(False, False))
W = WR
hn = K.part('hand_L', 'forearm_L', tuple(W), uv='side', color=SKIN, density=1.6)
hn.tube([((W.x, W.y, W.z + .012), .026, .03), ((W.x + .004, W.y - .004, W.z - .03), .034, .044), ((W.x + .005, W.y - .006, W.z - .068), .031, .042),
         ((W.x + .004, W.y - .006, W.z - .095), .02, .03)], n=6, sq=.8, caps=(False, True))
hn.tube([((W.x - .022, W.y - .02, W.z - .02), .013, .012), ((W.x - .036, W.y - .03, W.z - .046), .01, .01), ((W.x - .04, W.y - .034, W.z - .062), 0, 0)],
        n=4, caps=(False, False))
mirror_limbs(K)

K.face_yaw = 15
K.face_pitch = -4
K.finish(render=not os.environ.get('S_NORENDER'))
