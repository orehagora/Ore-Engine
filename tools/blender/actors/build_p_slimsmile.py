# p_slimsmile: head donor (6 Dec 2026) for the owner's pvstelblu picture (library/refs/owner_pvstelblu.png and its PS1
# sheet owner_pvstelblu_ps1.png): a slim young man with a longer lower face tapering to a pointed chin, big wide-set
# almond eyes, a small nose ridge and a thin closed smile. Built after p_calmface (judged head 75, mouth 72) read as a
# short round doll face with its chin sunk in the roll neck and a mouth that vanished.
# The head is NOT the kit's K.head (a subdivided cube rounded into a head): it is lofted here from custom cross-sections
# measured off the reference (half width / front / back per height), with the nose as a pulled ridge vertex. No hair
# (every body that borrows a face puts its own hair on it); the head box matches p_calmface's cut skull so grafted hair
# fits the same way, lifted 2 cm so the chin clears a tall collar.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, finish, CHIN
from ps1kit import Kit
from mathutils import Vector
K = Kit('p_slimsmile', out('p_slimsmile'), tex=(256, 128), tri_budget=(700, 1000))
SKIN = '#e8c0a0'
body(K, skin=SKIN, top='#c8c0cc')

RAISE = .001                      # chin 0.1 cm higher (owner 7 Dec: "make a neck", then shorter: 4.5 -> 3.5 -> 2.8 -> 2.4 -> 1.5 -> 0.1, owner's numbers) than p_calmface's (try 3 of pvstelblu: 2 cm read sunk in the roll neck, 4 cm
                                  # a long bare neck; the reference gap is about a third of eye-to-chin)
cx, cy, cz = CHIN
z0 = cz + RAISE                   # chin
HT = .248                         # chin to the cut skull top (p_calmface .227): grafted hair is fitted to this box, so
                                  # the eyes must sit at the same share of it as p_calmface's (.38) or the fringe covers them
W = .083                          # half width at the cheekbones (p_calmface .0864): slimmer
PIVOT = (cx, .0235, 1.5542)       # p_calmface's head joint: the neck and the look rotation stay the same
# (height above the chin in metres, half width, front y, back y), measured off the PS1 sheet's front face in
# eye-to-chin units: eye line .094, nose tip .054, mouth .027, the jaw tapering only in the lowest fifth
PROF = [(0.0, .010, -.064, -.050), (.0097, .026, -.070, -.030), (.026, .044, -.075, .000), (.041, .062, -.078, .030),
        (.054, .073, -.079, .050), (.069, .081, -.080, .075), (.094, W, -.079, .108), (.13, W, -.077, .121),
        (.17, .080, -.070, .1243), (.205, .072, -.056, .118), (.232, .053, -.035, .100)]
ANG = [0, 25, 50, 75, 100, 130, 160, 180, 200, 230, 260, 285, 310, 335]   # around from the front, denser on the face


def ring(t, X, F, B, nose=0.0):
    mid = (F + B) / 2; pts = []
    for a in ANG:
        s, c = math.sin(math.radians(a)), math.cos(math.radians(a))
        x = X * math.copysign(abs(s) ** .8, s)
        y = mid + ((F - mid) * abs(c) ** .7 if c >= 0 else (B - mid) * abs(c) ** .9)
        if a == 0: y -= nose
        pts.append((cx + x, y, z0 + t))
    return pts


NOSE = {.041: .006, .054: .013, .069: .005}  # the ridge: tip at .054, bridge fading up to the eyes
rings = [[(cx, -.058, z0 - .002)]]            # chin point
rings += [ring(t, X, F, B, NOSE.get(t, 0)) for t, X, F, B in PROF]
rings += [[(cx, .035, z0 + HT)]]              # crown point (the cut skull top)
hp = K.part('head', 'neck', PIVOT, None, 'face', SKIN, density=2.8)
hp.loft(rings, caps=(True, True))

# what K.head would have recorded for the painter, hats and glasses: landmarks, eye and mouth sizes
P = lambda x, z, fwd=0: (cx + x, -.079 - fwd, z0 + z)
ET = .088                         # under the profile's eye ring: the grafted fringe locks reach about .1
K.marks = dict(eye_L=P(.036, ET), eye_R=P(-.036, ET), brow=P(0, ET + .018), nose=P(0, .052, .012), mouth=P(0, .027),
               ear_L=(cx + W, .04, z0 + .1), ear_R=(cx - W, .04, z0 + .1),
               crown=(cx, .03, z0 + HT), forehead=P(0, .2))
K._eye = (.043, .029)             # big almond eyes (p_calmface .041 x .022), centres 3.6 cm out (p_calmface 3.3);
                                  # 5 cm wide, 4.7 cm out ran the whites to the face's edge (a slit in the 3/4 view)
K._mouthsz = (.046, .015)          # taller than the closed smile needs, so the half and open frames open visibly
K.face_style = 'anime'; K._woman = False
ex, ey, ez = K.marks['ear_L']; k = HT / .24
K.part('ears', 'head', K.marks['ear_L'], uv='side', color=SKIN, density=2.5).face(
    [(ex - .004 * k, ey - .012 * k, ez - .03 * k), (ex + .012 * k, ey + .012 * k, ez - .022 * k),
     (ex + .012 * k, ey + .016 * k, ez + .02 * k), (ex - .004 * k, ey - .006 * k, ez + .02 * k)]).mirror_x()
mp = K.part('mouth', 'head', K.marks['mouth'], (32 * 3, 14), 'front', SKIN); mp.frames = ['closed', 'half', 'open']; mp._texmouth = True
finish(K)
