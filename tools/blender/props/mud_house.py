# Mud house: a small desert mud-brick house. Walls lean in a little toward the top, corners rounded, a thick rounded
# parapet round a flat roof, wooden beam ends sticking out under the parapet on the front and left side, a recessed
# plank door and small square windows as real holes with depth, a cloth awning over the door, a step at the door.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('mud_house', 'level_piece', tex=(128, 128), budget=(200, 420))
HX, HY, H, R, B = 2.2, 1.7, 2.6, .35, .2   # half width, half depth, wall height, corner radius, lean-in at the top


def half(z, grow=0.0): i = B * z / H - grow; return HX - i, HY - i


def ring(z, grow=0.0, r=R):
    """the rounded-rectangle outline at height z: 12 points, 3 per corner, starting at the front-right corner"""
    hx, hy = half(z, grow); out = []
    for cx, cy, a0 in ((1, -1, -90), (1, 1, 0), (-1, 1, 90), (-1, -1, 180)):
        for k in range(3):
            a = math.radians(a0 + 45 * k); out.append(Vector((cx * (hx - r) + r * math.cos(a), cy * (hy - r) + r * math.sin(a), z)))
    return out


# crumbled plaster: lighter worn patches and cracks on the plaster (the brick under it is its own part, below)
S = Sheet(grad=0, noise=0); rnd = random.Random(5)
for _ in range(7):
    x, y = rnd.uniform(.05, .9), rnd.uniform(.1, .8); S.ell(x, y, x + rnd.uniform(.05, .12), y + rnd.uniform(.04, .1), rnd.uniform(.06, .12))
for _ in range(5):
    x, y = rnd.uniform(.1, .9), rnd.uniform(.3, .9); S.line(x, y, x + rnd.uniform(-.04, .04), y - rnd.uniform(.08, .2), -.22, 1)
w = P.part('wall', 'plaster', '#c8925a', island=(110, 60), ops=S.ops)
rv = P.part('reveal', Sheet(grad=.5, noise=.1, round_=.2), '#8a6440', island=(24, 24))
bk = P.part('brick', 'blocks', '#a8603c', island=(40, 28), rows=5, cols=4)
WALL = FULL


def wall(face, u0, u1, holes, dark, doorp, bricks=()):
    """one straight wall with rectangular holes (u0, u1, z0, z1, kind) cut through it as reveals 15 cm deep"""
    def W(u, z):
        hx, hy = half(z)   # u is squeezed with the lean so the wall ends meet the corners at every height
        return Vector((u * (hx - R) / (HX - R), -hy, z)) if face == 'front' else Vector((-hx, u * (hy - R) / (HY - R), z))
    inward = Vector((0, .28, 0)) if face == 'front' else Vector((.28, 0, 0))
    ax = (0, 2) if face == 'front' else (1, 2); bd = (-HX, 0, HX, H) if face == 'front' else (-HY, 0, HY, H)
    us = sorted({u0, u1} | {h[0] for h in holes} | {h[1] for h in holes}); zs = sorted({0, H} | {h[2] for h in holes} | {h[3] for h in holes})
    for a, b in zip(us, us[1:]):
        for c, d in zip(zs, zs[1:]):
            if any(h[0] <= a and b <= h[1] and h[2] <= c and d <= h[3] for h in holes): continue
            proj(w, [W(a, c), W(b, c), W(b, d), W(a, d)], WALL, bd, ax)
    for a, b, c, d, kind in holes:
        o = [W(a, c), W(b, c), W(b, d), W(a, d)]; i = [q + inward for q in o]
        for k in range(4):
            if k == 0 and c == 0: continue   # a door has no sill
            flat(rv, [o[k], o[(k + 1) % 4], i[(k + 1) % 4], i[k]])
        quad(doorp if kind == 'door' else dark, i)
    for patch in bricks:   # bare brick where the plaster has crumbled away: a pane 1.5 cm proud, jagged top edge
        out = -inward.normalized() * .015
        flat(bk, [W(u, z) + out for u, z in patch])


dk = P.part('dark', Sheet(grad=-.3, noise=.05).rect(0, .85, 1, 1, .25), '#2a2018', island=(12, 12))
dr = P.part('door', 'door', '#6a4a30', island=(24, 40), n=4, ring=False)
bot, top = ring(0), ring(H)
hx0, hy0 = half(0)
wall('front', -(HX - R), HX - R, [(-1.45, -.95, .95, 1.4, 'w'), (.15, .95, 0, 1.65, 'door'), (1.3, 1.7, .95, 1.4, 'w')], dk, dr,
     [[(-1.84, 0), (-.6, 0), (-.6, .3), (-.9, .45), (-1.25, .4), (-1.45, .7), (-1.84, .85)],
      [(1.0, 0), (1.84, 0), (1.84, .7), (1.6, .55), (1.35, .6), (1.15, .3)], [(-.3, 2.0), (.0, 2.05), (-.05, 2.3), (-.35, 2.25)]])
wall('left', -(HY - R), HY - R, [(-.35, .15, .95, 1.4, 'w')], dk, dr,
     [[(-1.34, 0), (-.55, 0), (-.6, .35), (-.9, .5), (-1.34, .75)], [(.5, 0), (1.34, 0), (1.34, .6), (1.0, .45), (.75, .3)],
      [(.6, 1.6), (.95, 1.55), (.9, 1.85), (.62, 1.8)]])
for i, j in ((2, 3), (5, 6)): flat(w, [bot[i], bot[j], top[j], top[i]], sub(FULL, .2, 0, .8, 1))   # right and back walls
for i in (0, 1, 3, 4, 6, 7, 9, 10): flat(w, [bot[i], bot[i + 1], top[i + 1], top[i]], sub(FULL, 0, 0, .15, 1))   # rounded corners
# parapet: a rounded lip out and up from the wall top, then in over to the roof
rf = P.part('roof', 'dirt', '#b07a4c', island=(50, 40))
lip = [top, ring(H + .12, .03), ring(H + .2, -.1, .3), ring(H + .2, -.32, .2), ring(H + .06, -.32, .2)]
skin(w, lip[:4], sub(FULL, 0, .86, 1, 1)); skin(rf, lip[3:], sub(FULL, 0, 0, 1, .1))
flat(rf, lip[4], sub(FULL, 0, .1, 1, 1))
# the step at the door
pbox(w, (.05, -hy0 - .28, 0), (1.05, -hy0 + .05, .12), sub(FULL, .9, .9, 1, 1), skip='b')
# beam ends under the parapet
wd = P.part('wood', 'bark', '#7a5030', island=(30, 20), round_=.2)
zb = 2.28; hxb, hyb = half(zb)
for x in (-1.6, -.5, .55, 1.6): beam(wd, (x, -hyb + .12, zb), (x + .02, -hyb - .48, zb + .01), .21, .2, caps=(False, True))
for y in (-.9, .1, 1.0): beam(wd, (-hxb + .12, y, zb), (-hxb - .48, y + .02, zb + .01), .21, .2, caps=(False, True))
# the awning: two sagging cloth panels out from the wall over the door, and a ragged flap hanging off the front
cl = P.part('cloth', Sheet(grad=.2, noise=.1).rect(0, 0, 1, .12, -.2).rect(.3, .3, .45, 1, .12).rect(.7, .3, .8, 1, .12), '#c05a3a', island=(30, 30))
yw = -half(2.0)[1] - .01
E0 = [Vector((x, yw, 2.0)) for x in (-.1, .55, 1.2)]
E1 = [Vector((x, yw - .3, 1.86 - (.04 if x == .55 else 0))) for x in (-.1, .55, 1.2)]
E2 = [Vector((x, yw - .58, 1.74 - (.05 if x == .55 else 0))) for x in (-.1, .55, 1.2)]
for A_, B_ in ((E0, E1), (E1, E2)):
    for k in range(2): slab(cl, [A_[k], A_[k + 1], B_[k + 1], B_[k]], (0, 0, -.03))
flap = [E2[0], E2[1], E2[2], E2[2] + Vector((0, 0, -.2)), E2[1] + Vector((.2, 0, -.14)), E2[1] + Vector((0, 0, -.22)), E2[0] + Vector((0, 0, -.16))]
slab(cl, flap, (0, .03, 0))
P.finish(describe='mud house, small flat-roofed adobe house with leaning walls and rounded corners, thick rounded parapet, wooden beam ends sticking out under the roof, recessed plank door with a cloth awning and a step, small square recessed windows',
         tags=['house', 'mud house', 'adobe', 'mud brick', 'hut', 'flat roof', 'desert', 'village', 'town', 'oasis', 'nomad', 'awning', 'dwelling'],
         solid=[4.5, 2.85, 3.5], made_for='desert villages and oasis towns')
