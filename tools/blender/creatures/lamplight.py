# Lamplight: an eyeless smooth rounded beast, a hunched back rising to a heavy shoulder mass, four short thick splayed
# legs. Its head and jaw are a hinged wedge: a smooth eyeless upper head tapering forward to a blunt point, and a very
# long lower jaw hinged under it that drops open and slopes almost to the ground, a trough with fleshy gums along both
# jaws and irregular curved needle teeth of mixed lengths. A long glowing tongue rises out of the jaw in an S like a
# lamp (its own glow part on the jaw, so it can move). Faces -Y; jaw, tongue and legs pivot at their joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
from _refview import ref_views, sidecar
P = RProp('lamplight', 'enemy', tex=(128, 128), budget=(300, 1500))
SKIN, GUM, TOOTH, GLOW, THROAT, CLAW, SHINE, VEIN = '#1e1824', '#9a5080', '#e6dcc8', '#3070ff', '#1a0e1e', '#c8b8c4', '#8a7aa6', '#5a3a7a'
# near-black hide; its gloss and veins are separate thin light parts (the grey sheet cannot lift a highlight far above a dark tint)
rnd = [((k * 7919) % 997) / 997 for k in range(1, 200)]   # fixed pseudo-random values so every build is the same


def smooth(veins=6, seed=0):
    """glossy dark hide: a dark base (the painter clips at 0.56-1.3 of the tint, so the tint is lighter than the
    look), a soft highlight, and faint lighter veins wandering over it, no eyes"""
    S = Sheet(grad=.4, noise=.04, round_=.5).rect(0, 0, 1, 1, -.3).ell(.35, .55, .65, .9, .4)
    for k in range(veins):
        u, v = rnd[seed + 3 * k], rnd[seed + 3 * k + 1]
        du = (rnd[seed + 3 * k + 2] - .5) * .12
        for m in range(3):   # a vein of three bent segments
            dv = .08 + .06 * m
            S.line(u, v, u + du, v + dv, .32, 1.2); u, v = u + du, v + dv; du = -du
    return S


b = P.part('body', smooth(10, 0), SKIN, pivot=(0, .1, .55), island=(64, 60))
# rump (+Y) to the shoulders: the back rises to a heavy hump over the shoulders, rings nearly round
BODY = [((0, .60, .42), .1, .09), ((0, .54, .43), .19, .17), ((0, .42, .45), .26, .22), ((0, .24, .50), .3, .27), ((0, .04, .56), .34, .3),
         ((0, -.10, .60), .33, .29), ((0, -.20, .62), .28, .27)]
tube(b, BODY, n=10, up=(0, 0, 1), cap0=FULL)
# upper jaw = the front of the head: a dome running forward to a blunt snout; its underside is the roof of the maw
h = P.part('head', smooth(6, 40), SKIN, parent='body', pivot=(0, -.16, .62), island=(60, 46))
HEAD = [((0, -.14, .72), .3, .3), ((0, -.32, .76), .3, .26), ((0, -.55, .73), .25, .2), ((0, -.76, .68), .2, .14), ((0, -.92, .64), .14, .09),
         ((0, -1.0, .62), .08, .05), ((0, -1.03, .615), 0)]
tube(h, HEAD, n=10, up=(0, 0, 1))
J = Vector((0, -.2, .48))   # the hinge, at the back of the maw
j = P.part('jaw', smooth(5, 80), SKIN, parent='body', pivot=J, island=(40, 52))
# lower jaw: the same length as the upper, hinged at the back and dropped open about 30 degrees
tube(j, [((0, -.18, .42), .22, .1), ((0, -.42, .33), .21, .085), ((0, -.65, .24), .18, .07), ((0, -.85, .16), .13, .055), ((0, -.97, .12), .08, .04),
         ((0, -1.0, .11), 0)], n=8, up=(0, 0, 1), sq=.8)
GS = lambda: Sheet(grad=.3, noise=.06, round_=.35).line(0, .5, 1, .5, -.25, 2)
g = P.part('gums', GS(), GUM, parent='jaw', pivot=J, island=(18, 50))
LOW = [(.19, -.25, .50), (.18, -.42, .42), (.155, -.65, .32), (.11, -.85, .225), (.06, -.96, .175)]
for sg in (-1, 1):   # fleshy gum ridge along both rims of the lower jaw
    tube(g, [((sg * x, y, z), .04, .045) for x, y, z in LOW] + [((sg * .02, -1.0, .155), 0)], n=5, up=(0, 0, 1))
tube(g, [((0, -.22, .49), .17, .025), ((0, -.42, .405), .16, .025), ((0, -.65, .305), .13, .022), ((0, -.85, .21), .09, .02), ((0, -.95, .17), .04, .015)],
     n=6, up=(0, 0, 1))   # wet mouth floor inside the jaw
gt = P.part('gums_top', GS(), GUM, parent='head', pivot=(0, -.6, .55), island=(18, 40))
TOP = [(.22, -.32, .52), (.19, -.55, .545), (.15, -.76, .56), (.10, -.92, .57), (.05, -.99, .58)]
for sg in (-1, 1):   # gum ridge along both edges of the upper jaw
    tube(gt, [((sg * x, y, z), .04, .04) for x, y, z in TOP] + [((sg * .01, -1.02, .59), 0)], n=5, up=(0, 0, 1))
tube(gt, [((0, -.3, .51), .19, .02), ((0, -.55, .535), .16, .02), ((0, -.76, .55), .12, .018), ((0, -.92, .565), .07, .015)], n=6, up=(0, 0, 1))   # palate
th = P.part('throat', Sheet(grad=.1, noise=.04, round_=.6).ell(.35, .35, .65, .65, -.3), THROAT, parent='head', pivot=(0, -.34, .47), island=(14, 8), edge=0)
disc(th, (0, -.34, .475), .19, (0, -1, 0), n=8, ry=.055)   # the dark throat at the back of the maw


def needle(p, base, length, down, lean, curl):
    """a tooth: thick at the root, slightly curved, tapering to a point"""
    x, y, z = base; d = -1 if down else 1
    tube(p, [((x, y, z), .05, .045), ((x * (1 + lean), y - .015, z + d * length * .5), .028, .026), ((x * (1 + lean * .5), y + curl, z + d * length), 0)], n=4)


tt = P.part('teeth', Sheet(grad=.45, noise=.04).line(.5, 0, .5, 1, .15, 1), TOOTH, parent='jaw', pivot=J, island=(12, 20))
tu = P.part('teeth_top', Sheet(grad=.45, noise=.04).line(.5, 0, .5, 1, .15, 1), TOOTH, parent='head', pivot=(0, -.6, .55), island=(12, 20))
i = 0
for sg in (-1, 1):   # 14 teeth, spaced along the gums: 4 standing on each lower gum, 3 hanging from each upper gum
    for k in range(4):
        q = Vector(LOW[0]).lerp(Vector(LOW[-1]), (k + .4) / 4.2)
        needle(tt, (sg * q.x, q.y, q.z + .02), .14 + .08 * rnd[i], False, .1 * (rnd[i + 1] - .3), .025 + .02 * rnd[i + 2]); i += 3
    for k in range(3):
        q = Vector(TOP[0]).lerp(Vector(TOP[-1]), (k + .6) / 3.4)
        needle(tu, (sg * q.x, q.y, q.z - .02), .15 + .08 * rnd[i], True, .1 * (rnd[i + 1] - .3), .025 + .02 * rnd[i + 2]); i += 3


def ring_at(path, y):
    """centre z, half width, half height of a tube path at y (linear between its rings)"""
    pts = sorted([(e[0][1], e[0][2], e[1], e[2]) for e in path if len(e) == 3])
    for (y0, z0, a0, b0), (y1, z1, a1, b1) in zip(pts, pts[1:]):
        if y0 <= y <= y1:
            t = (y - y0) / (y1 - y0); return z0 + (z1 - z0) * t, a0 + (a1 - a0) * t, b0 + (b1 - b0) * t


def on(path, y, th, lift):
    """the point on a tube's surface at y, th radians round from the top (negative = the creature's right), lifted out"""
    zc, rx, ry = ring_at(path, y)
    return (math.sin(th) * (rx + lift), y, zc + math.cos(th) * (ry + lift))


sh = P.part('shine', Sheet(grad=.3, noise=.03, round_=.4).line(.5, 0, .5, 1, .2, 2), SHINE, parent='body', pivot=(0, .1, .8), island=(14, 40))
for th in (.6, .2):   # sheen strips along the hunched back on the lit side
    tube(sh, [(on(BODY, y, th, .012), .05 if th > .4 else .03, .006) for y in (.5, .36, .2, .04, -.1)], n=4, up=(0, 0, 1))
shh = P.part('shine_head', Sheet(grad=.3, noise=.03, round_=.4).line(.5, 0, .5, 1, .2, 2), SHINE, parent='head', pivot=(0, -.5, .9), island=(12, 30))
for th in (.5,):   # and over the dome of the head
    tube(shh, [(on(HEAD, y, th, .012), .05, .006) for y in (-.2, -.38, -.56, -.74, -.9)], n=4, up=(0, 0, 1))
vn = P.part('veins', Sheet(grad=.2, noise=.05, round_=.3), VEIN, parent='body', pivot=(0, .2, .5), island=(10, 30))
for sg in (-1, 1):   # faint raised veins wandering down the flanks
    for path in ([(.46, 1.0), (.36, 1.25), (.27, 1.1), (.18, 1.4)], [(.12, .8), (.02, 1.05), (-.06, .9), (-.14, 1.2)]):
        tube(vn, [(on(BODY, y, sg * th, .006), .009, .007) for y, th in path], n=3, up=(0, 0, 1))
tg = P.part('glow_tongue', Sheet(grad=.5, noise=.03, round_=.5).line(.5, 0, .5, 1, .15, 2), GLOW, parent='jaw', pivot=(0, -.3, .47), island=(18, 60))
# along the mouth floor, out over the jaw tips, then up in an S like a lamp
tube(tg, [((0, -.3, .48), .06, .09), ((0, -.5, .40), .065, .1), ((0, -.72, .30), .06, .095), ((0, -.92, .23), .055, .085), ((0, -1.08, .25), .06, .08),
          ((0, -1.16, .38), .065, .075), ((0, -1.17, .54), .06, .07), ((0, -1.12, .67), .055, .065), ((0, -1.13, .78), .045, .07), ((0, -1.21, .85), .04, .075),
          ((0, -1.30, .83), .03, .05), ((0, -1.35, .79), 0)], n=6, up=(1, 0, 0))   # up=(1,0,0): the path turns vertical, a z-up frame would twist
LEG = lambda s_: smooth(3, s_).rect(0, .82, 1, 1, .14)
fl = P.part('leg_FL', LEG(120), SKIN, parent='body', pivot=(.24, -.12, .40), island=(20, 24))
tube(fl, [((.24, -.12, .44), .15, .16), ((.29, -.16, .2), .13, .13), ((.32, -.19, .07), .11, .11), ((.33, -.22, .025), .14, .12), ((.33, -.23, 0), .14, .12)], n=8, cap1=FULL)
rl = P.part('leg_RL', LEG(150), SKIN, parent='body', pivot=(.22, .42, .38), island=(20, 24))
tube(rl, [((.22, .42, .42), .15, .18), ((.28, .45, .2), .12, .13), ((.30, .42, .07), .1, .1), ((.31, .39, .025), .13, .11), ((.31, .38, 0), .13, .11)], n=8, cap1=FULL)
for nm, (fx, fy) in (('claws_FL', (.33, -.23)), ('claws_RL', (.31, .38))):   # short claws poking forward out of each foot
    c = P.part(nm, Sheet(grad=.4, noise=.04), CLAW, parent='leg_' + nm[-2:], pivot=(fx, fy - .1, .03), island=(8, 8))
    for dx in (-.06, 0, .06):
        tube(c, [((fx + dx, fy - .09, .035), .022, .02), ((fx + dx * 1.2, fy - .16, .02), .012, .01), ((fx + dx * 1.3, fy - .2, 0), 0)], n=3)
P.mirror('leg_FL', 'leg_FR'); P.mirror('leg_RL', 'leg_RR')
P.mirror('claws_FL', 'claws_FR', 'leg_FR'); P.mirror('claws_RL', 'claws_RR', 'leg_RR')
shift(P, (0, .37, 0))
P.finish(describe='eyeless smooth rounded beast with a hunched back and heavy shoulder hump on four short thick splayed legs, gaping maw with a long upper jaw and an equally long lower jaw hinged at the back, fleshy gums, a dark throat and big irregular curved needle teeth, short clawed feet, a long glowing tongue rising in an S like a lamp',
         tags=['beast', 'lure', 'angler', 'blind', 'eyeless', 'jaw', 'teeth', 'gums', 'tongue', 'glowing', 'lamp', 'void', 'cave', 'swamp', 'monster', 'enemy'],
         solid=[.8, 1.0, 1.6], made_for='cave, swamp and alien levels: a lurker that lures with its glowing tongue', rig='rigid_parts')
sidecar(P, anim='quadruped')
ref_views(P, [('ref_q', 65, .2)])
