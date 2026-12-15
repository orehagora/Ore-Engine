# Wrapped shambler: a tall gaunt figure bound head to foot in overlapping cloth strips, a narrow wrapped head with one
# dark slit across the eyes and two small glowing eyes in it, sunken chest, long thin arms, torn strip ends hanging
# loose from the forearms, the waist and one shin, a ragged hip wrap. humanoid() parts unposed, origins at the joints.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _enemy_common import *
import _common as CR
P = RProp('wrapped_shambler', 'enemy', tex=(256, 128), budget=(300, 900))
WRAP, DARK = '#c2b48e', '#3a3026'


def wrap(seed, n=9, tilt=.07):
    """overlapping bandage strips: slanted dark seams with a light lip under each, every band its own tone"""
    rnd = random.Random(seed); s = Sheet(grad=.25, noise=.1, round_=.3)
    for k in range(n):
        v = (k + rnd.uniform(.1, .5)) / n; t = rnd.uniform(-tilt, tilt); s.rect(0, v - .5 / n, 1, v + .5 / n, rnd.uniform(-.08, .08))
        s.line(0, v, 1, v + t, -.4, 1.2); s.line(0, v - .02, 1, v + t - .02, .15, 1)
    return s


d = P.humanoid(dict(skin=WRAP), dict(skin=wrap(1), torso=wrap(2, 12), hips=wrap(3, 5), thigh=wrap(4, 8), shin=wrap(5, 8), uparm=wrap(6, 7), forearm=wrap(7, 7),
               hand=wrap(8, 4), foot=wrap(9, 4), neck=wrap(10, 3)),
               chestr=(.17, .1), shr=(.19, .1), waistr=(.12, .085), arm=(.045, .037, .03), leg=(.075, .055, .042), calf=.05, hunch=.15, neck_top=1.46)
K_ = P.K   # uneven stance: the right shoulder and arm sag lower, the torso sinks on that side (shape only, joints unposed)
for n_ in ('uparm_R', 'forearm_R', 'hand_R'):
    p_ = K_.parts[n_]; p_.verts = [v + Vector((.015, 0, -.08)) for v in p_.verts]; p_.pivot = p_.pivot + Vector((.015, 0, -.08)); p_._key = {}
tp_ = K_.parts['torso']; tp_.verts = [v - Vector((0, 0, .07 * min(1, -v.x / .2))) if v.x < -.03 and v.z > d['chest'] else v for v in tp_.verts]; tp_._key = {}
NT = d['neck_top']; Y = -d['hunch'] * 1.4 - .05
h = P.part('head', wrap(11, 8).rect(.12, .52, .38, .62, -.35), WRAP, pivot=(0, Y, NT), parent='neck', island=(44, 40))
ball(h, (0, Y - .02, NT + .1), .095, .11, .135, n=8, rows=5)
eyes(P, 'head', [(sg * .036, Y - .13, NT + .12) for sg in (-1, 1)], .022, normal=(.3, -1, 0), tint='#9cff5a', n=5)
# torn strip ends hanging loose, both faces
lo = P.part('loose', Sheet(grad=.3, noise=.12).line(.5, 0, .5, 1, -.15, 1).rect(0, 0, 1, .15, -.2), WRAP, parent='forearm_L', pivot=d['elbow'] + (0,), island=(14, 30))
ex, ez = d['elbow']; wx, wz = d['wrist']; y0 = d['y'] - d['hunch']


def strip(p, top, drop, w=.045, sway=.04):
    a = Vector(top); pts = [a, a + Vector((sway * .5, .01, -drop * .5)), a + Vector((sway, .02, -drop))]
    L = [q + Vector((-w / 2, 0, 0)) for q in pts]; R = [q + Vector((w / 2 * (1 - .4 * i), 0, 0)) for i, q in enumerate(pts)]
    for i in range(2):
        f = [L[i], R[i], R[i + 1], L[i + 1]]; quad(p, f); quad(p, f[::-1])


strip(lo, (ex + (wx - ex) * .4, y0 + .035, ez + (wz - ez) * .4), .4, w=.06, sway=.06)
strip(lo, (ex + (wx - ex) * .7, y0 - .03, ez + (wz - ez) * .7), .3, w=.055, sway=-.05)
strip(lo, (wx + .01, y0 - .045, wz + .02), .42, w=.1, sway=.05)   # thick trailing wrist strip
strip(lo, (wx - .01, y0 + .045, wz + .03), .3, w=.08, sway=-.06)
P.K.parts['loose'].pivot = Vector((ex, y0, ez))
P.mirror('loose', 'loose_R', 'forearm_R')
hw = P.part('hipwrap', Sheet(grad=.3, noise=.12).line(.3, 0, .3, 1, -.15, 1).line(.7, 0, .7, 1, -.15, 1).rect(0, .8, 1, 1, -.2), WRAP, parent='hips', pivot=(0, 0, d['crotch'] + .1), island=(30, 20))
pw, pd = d['pelvis']; z0 = d['crotch'] + .12
for k in range(7):   # ragged flaps round the hips
    a = 2 * math.pi * (k + .5) / 7; c, s_ = math.sin(a), -math.cos(a); dr = (.16, .26, .2, .3, .18, .24, .14)[k]
    A = Vector((c * (pw + .02), s_ * (pd + .025), z0)); B = Vector((math.sin(a + .75) * (pw + .02), -math.cos(a + .75) * (pd + .025), z0))
    f = [A, B, B + Vector((math.sin(a + .75) * .03, -math.cos(a + .75) * .03, -dr * .8)), A + Vector((c * .03, s_ * .03, -dr))]; quad(hw, f); quad(hw, f[::-1])
sh_ = P.part('loose_shin', Sheet(grad=.3, noise=.12).line(.5, 0, .5, 1, -.15, 1), WRAP, parent='shin_L', pivot=(d['knee'][0], 0, d['knee'][1]), island=(10, 20))
strip(sh_, (d['knee'][0] + .05, -.02, d['knee'][1] - .08), .3, w=.05, sway=.07)
def drag(p, x, w, L):   # a thick strip from the ankle wrap trailing on the ground behind
    A = [Vector((x - w / 2, .05, .16)), Vector((x + w / 2, .05, .16))]; B = [Vector((x - w / 2 + .01, .14, .02)), Vector((x + w / 2 - .01, .16, .02))]; C = [Vector((x - w / 2 + .03, .16 + L, .01)), Vector((x + w / 2 - .02, .2 + L, .01))]
    for a_, b_ in ((A, B), (B, C)): f = [a_[0], a_[1], b_[1], b_[0]]; quad(p, f); quad(p, f[::-1])
drag(sh_, d['ankle'][0], .1, .22)
ar_ = P.part('loose_ankle_R', Sheet(grad=.3, noise=.12).line(.5, 0, .5, 1, -.15, 1), WRAP, parent='shin_R', pivot=(-d['knee'][0], 0, d['knee'][1]), island=(10, 20))
drag(ar_, -d['ankle'][0], .09, .1)
tr = P.part('loose_head', Sheet(grad=.3, noise=.12).line(.5, 0, .5, 1, -.15, 1), WRAP, parent='head', pivot=(0, Y, NT + .13), island=(10, 24))
strip(tr, (.05, Y + .1, NT + .14), .5, w=.08, sway=.08)
P.finish(describe='wrapped shambler, tall gaunt figure bound head to foot in overlapping cloth strips, narrow wrapped head with two small glowing eyes in a dark slit, sunken chest, long thin arms, torn strip ends hanging from the forearms, ragged hip wrap',
         tags=['mummy', 'wrapped', 'bandages', 'undead', 'shambler', 'humanoid', 'tomb', 'desert', 'pyramid', 'crypt', 'dungeon', 'horror', 'monster', 'enemy'], solid=[.6, 1.7, .4],
         made_for='tomb, desert and crypt levels: a slow undead walker', rig='humanoid')
