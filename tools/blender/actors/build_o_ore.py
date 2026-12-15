# o_ore: Ore, the owner's own character (library/refs/owner_ore.webp, owner_ore.md). FF8-class budget, 256x128 sheet.
# One smooth near-black creature about three heads tall: a big round head (a third of his height, wider than his
# shoulders) on a thin short neck stem, shoulders sloping straight down from the neck into thick arms flared about 20
# degrees, big blunt mitts level with the crotch and clear of the small hip, a trunk widest at the armpits, short
# tapering legs in an A stance (a triangular gap from the crotch) on low wedge feet turned out. Two huge round glossy
# eyes (glow_eye_*: self-lit domes, round from the front, highlight squares glow_hl_*), a pink dash mouth painted on the
# face (texture mouth frames), nothing else on the face. Shaded smooth (owner, 26 Nov 2026): smooth normals (the kit)
# and soft painted gradients (paint_o_ore.py). The white-and-pink outline is not geometry: sidecar "outline" (two
# inside-out passes in ps1_actor.gd). Measured off the owner's picture (1.19 m + outline). No pose: the game actor is
# this rest pose. Order: python build (Blender), paint_o_ore.py, then tools/make_actors.py o_ore.
import sys, os, math, json; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _s_body import out
from ps1kit import Kit
K = Kit('o_ore', out('o_ore'), tex=(256, 128), tri_budget=(700, 1000))
BODY, EYE, HL = '#10030c', '#ff2bd6', '#f8c8ee'
N = 14  # head corners


def ring(z, hw, hd, flat=0.0):
    """One head ring: N corners; the corners near the front come forward by `flat` (the eyes sit on a flatter face)."""
    pts, f = [], -math.cos(math.pi / N)
    for k in range(N):
        a = 2 * math.pi * (k + .5) / N  # 0 = back, pi = front
        c = math.cos(a)
        if c < -.5: c = c + (f - c) * flat
        pts.append((hw * math.sin(a), hd * c, z))
    return pts


# --- trunk: small hip, widest at the armpits, shoulders sloping straight into a thin neck stem (no collar)
hips = K.part('hips', None, (0, 0, .45), uv='tube', color=BODY)
hips.tube([((0, 0, .47), .094, .074), ((0, 0, .43), .1, .08), ((0, .003, .405), 0, 0)], n=10, caps=(False, False))
torso = K.part('torso', 'hips', (0, 0, .45), uv='tube', color=BODY)
torso.tube([((0, 0, .425), .102, .084), ((0, 0, .5), .11, .088), ((0, -.003, .585), .136, .093), ((0, 0, .655), .152, .093),
            ((0, .004, .715), .15, .084), ((0, .008, .782), .052, .046)], n=10, caps=(False, False))  # widest at the armpits, straight taper to a small hip
neck = K.part('neck', 'torso', (0, .008, .775), uv='tube', color=BODY)
neck.tube([((0, .008, .765), .046, .044), ((0, .008, .835), .045, .043)], n=8, caps=(False, False))

# --- head: chin .80, crown 1.19, widest .21 low on the head (as drawn), face flattened round the eyes
head = K.part('head', 'neck', (0, .008, .81), uv='tube', color=BODY, density=2.5)
head.loft([[(0, .01, .80)], ring(.814, .112, .102, .2), ring(.852, .156, .142, .45), ring(.93, .207, .19, .7),
           ring(1.03, .205, .19, .7), ring(1.112, .152, .142, .35), ring(1.163, .1, .095, .1), [(0, .006, 1.19)]], caps=(False, False))


def face_y(x, z):
    """y of the head's front surface straight in front of (x, z) (frontmost hit)."""
    hit = None
    for f, _ in head.faces:
        for i in range(1, len(f) - 1):
            a, b, d = head.verts[f[0]], head.verts[f[i]], head.verts[f[i + 1]]
            den = (b.z - d.z) * (a.x - d.x) + (d.x - b.x) * (a.z - d.z)
            if abs(den) < 1e-12: continue
            l1 = ((b.z - d.z) * (x - d.x) + (d.x - b.x) * (z - d.z)) / den; l2 = ((d.z - a.z) * (x - d.x) + (a.x - d.x) * (z - d.z)) / den
            if min(l1, l2, 1 - l1 - l2) >= -1e-9:
                y = l1 * a.y + l2 * b.y + (1 - l1 - l2) * d.y
                if hit is None or y < hit: hit = y
    return hit


# --- eyes: domes facing straight forward (perfectly round from the front), base sunk into the face, front proud of it
ER, EX, EZ = .064, .087, .968
for s, sx in (('L', 1), ('R', -1)):
    cx = EX * sx
    ys = [face_y(cx + ER * math.cos(t) * .98, EZ + ER * math.sin(t) * .98) for t in [i * math.pi / 8 for i in range(16)]] + [face_y(cx, EZ)]
    back, front = max(ys) + .008, min(ys) - .007
    e = K.part('glow_eye_' + s, 'head', (cx, front, EZ), uv='front', color=EYE, density=5, share='glow_eye_L' if s == 'R' else None)
    e.tube([((cx, back, EZ), ER, ER), ((cx, front, EZ), ER, ER), ((cx, front - .005, EZ), 0, 0)], n=16, up=(0, 0, 1), caps=(False, False))
    # two highlight squares at the upper left as the viewer sees it (the character's right, -x), 2.8 mm in front of the dome
    h = K.part('glow_hl_' + s, 'glow_eye_' + s, (cx, front, EZ), uv='front', color=HL, island=(3, 3), share='glow_hl_L' if s == 'R' else None)
    for dx, dz, w in ((-.25, .45, .5), (-.52, 0, .38)):
        px, pz, hw_ = cx + dx * ER, EZ + dz * ER, w * ER / 2
        yy = front - .005 * (1 - math.hypot(dx, dz)) - .0028
        h.face([(px - hw_, yy, pz - hw_), (px + hw_, yy, pz - hw_), (px + hw_, yy, pz + hw_), (px - hw_, yy, pz + hw_)])

# --- the texture mouth (no mouth polygon): a strip of three pictures; paint_o_ore.py finds where the dash lands on the
# head's island and writes mouth_anim.json, merged into islands.json after every build (below)
mp = K.part('mouth', 'head', (0, face_y(0, .858), .858), (36 * 3, 16), 'front', '#f7a8e0'); mp.frames = ['closed', 'half', 'open']

# --- arms: thick, continuing the shoulder slope, flared about 20 degrees, widening into big blunt mitts
ua = K.part('uparm_L', 'torso', (.11, 0, .72), uv='tube', color=BODY)  # first ring small and buried under the shoulder slope: no notch
ua.tube([((.09, 0, .745), .03, .03), ((.13, 0, .70), .055, .052), ((.155, 0, .62), .057, .054), ((.172, 0, .56), .055, .053)], n=8, caps=(False, False))
fa = K.part('forearm_L', 'uparm_L', (.172, 0, .56), uv='tube', color=BODY)
fa.tube([((.172, 0, .575), .054, .052), ((.192, -.004, .5), .052, .048)], n=8, caps=(False, False))
hd = K.part('hand_L', 'forearm_L', (.192, -.004, .5), uv='tube', color=BODY, density=1.3)
hd.tube([((.194, -.004, .515), .046, .044), ((.202, -.006, .465), .05, .05), ((.21, -.006, .42), .048, .047),
         ((.213, -.005, .398), .036, .036)], n=8, caps=(False, True))

# --- legs: short tapering wedges in an A stance, a triangular gap from the crotch; low wedge feet turned out
th = K.part('thigh_L', 'hips', (.058, 0, .43), uv='tube', color=BODY)
th.tube([((.058, 0, .45), .06, .064), ((.076, -.003, .25), .054, .056)], n=8, caps=(False, False))
sh = K.part('shin_L', 'thigh_L', (.076, -.003, .25), uv='tube', color=BODY)
sh.tube([((.076, -.003, .265), .053, .055), ((.084, 0, .16), .05, .051), ((.092, .003, .06), .046, .047)], n=8, caps=(False, False))
ft = K.part('foot_L', 'shin_L', (.092, .003, .06), uv='tube', color=BODY)
turn = math.radians(15)
def toe(x, y, z):  # foot points turned about the ankle so the toe (-y) points out (+x)
    dx, dy = x - .092, y - .003
    return (.092 + dx * math.cos(turn) - dy * math.sin(turn), .003 + dx * math.sin(turn) + dy * math.cos(turn), z)
fpath = [(.095, .055, .046, .062, .046), (.098, -.01, .04, .074, .04), (.1, -.08, .024, .076, .024)]  # top slopes down to the toe
ft.tube([(toe(x, y, z), w, hh) for x, y, z, w, hh in fpath], n=6, sq=.7, up=(0, 0, 1), caps=(True, True))

for a in ('thigh', 'shin', 'foot', 'uparm', 'forearm', 'hand'):
    K.mirror(a + '_L', a + '_R'); K.own_island(a + '_R')  # own paint: the light comes from his right, not mirrored
K.face_yaw = 0
K.finish(render=not os.environ.get('S_NORENDER'))
ma = os.path.join(K.out, 'mouth_anim.json')  # the mouth target found by paint_o_ore.py (the kit finds it only on 'face' heads)
if os.path.exists(ma):
    p = os.path.join(K.out, 'islands.json'); isl = json.load(open(p)); isl['mouth_anim'] = json.load(open(ma)); json.dump(isl, open(p, 'w'))
