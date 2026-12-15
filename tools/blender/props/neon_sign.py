import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

OUT = [(-.10, .13), (.10, .13), (.17, .12), (.21, .07), (.22, 0), (.20, -.05), (.16, -.06), (.11, -.01),
       (-.11, -.01), (-.16, -.06), (-.20, -.05), (-.22, 0), (-.21, .07), (-.17, .12)]        # game controller outline (x, z)
Y = -.02


def build(R):                                                    # hangs on a wall: the back (+Y) is the wall side
    g = R.part('glow_tube', '#ff40c0'); n = len(OUT); P = [Vector((x, Y, z)) for x, z in OUT]
    rings = [ring(P[i], .011, n=3, t=P[(i + 1) % n] - P[i - 1], face=(0, -1, 0)) for i in range(n)]
    g.loft(rings + [rings[0]], 'tube', caps=(False, False))      # one closed loop of glass tube
    s = R.part('glow_sign', '#40e0ff')
    q = lambda x0, z0, x1, z1: s.quad([(x0, Y, z0), (x1, Y, z0), (x1, Y, z1), (x0, Y, z1)], 'mark', out=(0, -1, 0))
    q(-.145, .055, -.075, .075); q(-.12, .03, -.10, .10)          # the plus of the d-pad
    q(.085, .07, .11, .095); q(.125, .035, .15, .06)              # two buttons
    R.part('backing', '#18181c').box((-.26, 0, -.09), (.26, .015, .16), 'board')
    w = R.part('metal', '#3a3a40')
    for sx in (-1, 1): w.poly([(sx * .22, .008, .16), (sx * .21, .008, .16), (0, .008, .25), (0, .008, .24)], 'chain', out=(0, -1, 0))


def paint(T):
    t = T('glow_tube', 'tube'); t.vline(.5, 1.2, px=max(1, t.w // 6)); t.stripes(14, .92)
    b = T('backing', 'board').col('f'); b.mul(.8)
    for x, y in ((.04, .08), (.96, .08), (.04, .92), (.96, .92)): b.dot(x, y, 1, 1.5)
    T('metal', 'chain').stripes(6, .7)


prop('neon_sign', build, paint, tex=(64, 64), budget=(40, 170),
     describe='neon wall sign in the shape of a game controller outline, one closed loop of glowing tube with a plus sign and two dots inside, on a dark back board hung from a chain',
     tags=['neon', 'neon sign', 'sign', 'gaming', 'light', 'wall', 'streamer', 'decoration'], mount='wall')
