# Mine cart on a rail segment, tiling 2 m along Y: two steel rails on four wooden sleepers running the full length (open
# ends), and a riveted iron mine cart with flared sides on four small wheels sitting on them, half full of ore.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('mine_cart_rail', 'level_piece', tex=(64, 64), budget=(100, 260))
L, G = 1.0, .32   # half length, half gauge
sl = P.part('sleeper', 'planks', '#6a4a30', island=(30, 20), n=1, dir='h', nails=False)
for k in range(4): x = -L + .25 + k * .5; pbox(sl, (x - .1, -.55, 0), (x + .1, .55, .07))
rl = P.part('rail', 'metal', '#8a8e92', island=(40, 10), streak=.3)
for y in (-G, G): skin(rl, [[Vector((-L, y + dy, z)) for dy, z in ((-.04, .07), (-.02, .15), (.02, .15), (.04, .07))], [Vector((L, y + dy, z)) for dy, z in ((-.04, .07), (-.02, .15), (.02, .15), (.04, .07))]], closed=False)
c = P.part('cart', Sheet(grad=.3, noise=.08).grid(0, .1, 1, .9, 6, 2, .12, .12, .12).line(0, .5, 1, .5, -.2, 1), '#5a4a40', island=(50, 40))
lo = hring((0, 0, .3), .5, .32, 4, sq=.01); hi = hring((0, 0, .85), .62, .42, 4, sq=.01); inn = hring((0, 0, .8), .56, .36, 4, sq=.01)
skin(c, [lo, hi, inn]); flat(c, lo)
o = P.part('ore', 'ramp', '#5a5654', island=(24, 14), edge=0); rnd = random.Random(7)
lskin(o, [jring((0, 0, .72), .55, .35, 6, rnd, .1), jring((0, 0, .88), .35, .22, 6, rnd, .2, .04), [Vector((0, 0, .98))]], (0, 0, .5), 5)
wl = P.part('wheels', 'metal', '#3a3c40', island=(20, 20), streak=.1)
for x in (-.3, .3):
    for y in (-G, G): skin(wl, [[Vector((x + .12 * math.cos(a), y - .03, .27 + .12 * math.sin(a))) for a in (2 * math.pi * k / 7 for k in range(7))],
                               [Vector((x + .12 * math.cos(a), y + .03, .27 + .12 * math.sin(a))) for a in (2 * math.pi * k / 7 for k in range(7))]], cap0=FULL, cap1=FULL)
P.finish(describe='mine cart on a rail segment, two steel rails on wooden sleepers, riveted iron mine cart with flared sides on four small wheels, half full of ore',
         tags=['mine cart', 'minecart', 'rail', 'track', 'mine', 'mining', 'sandbox', 'cave', 'tiling'], solid=None, tile=2.0,
         made_for='mines and caves: repeat the rail along X, the cart part can roll')
