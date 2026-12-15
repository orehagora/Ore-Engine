# Breakable crate stack: three square wooden crates, two side by side on the ground and one on top set back and turned,
# each with a board frame, a cross brace and a painted crack mark showing it can be smashed.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('crate_stack', 'prop', tex=(64, 64), budget=(60, 170))
w = P.part('crate', 'crate', '#b8885a', island=(50, 50), f=.14, ops=Sheet().line(.62, .9, .7, .7, -.4, 1.2).line(.7, .7, .64, .55, -.4, 1.2).line(.7, .7, .82, .62, -.4, 1.2).ops)
S = .55
def crate(c, yaw):
    ca, sa = math.cos(yaw), math.sin(yaw); rot = lambda x, y: (c[0] + ca * x - sa * y, c[1] + sa * x + ca * y)
    lo = [rot(-S / 2, -S / 2), rot(S / 2, -S / 2), rot(S / 2, S / 2), rot(-S / 2, S / 2)]
    for i in range(4):
        a, b = lo[i], lo[(i + 1) % 4]; quad(w, [(a[0], a[1], c[2]), (b[0], b[1], c[2]), (b[0], b[1], c[2] + S), (a[0], a[1], c[2] + S)])
    quad(w, [(q[0], q[1], c[2] + S) for q in lo])
crate((-.3, 0, 0), .05); crate((.3, .02, 0), -.08); crate((0, .06, S), .4)
P.finish(describe='breakable crate stack, two square wooden crates side by side with a third turned on top, board frames, cross braces and crack marks',
         tags=['crate', 'crates', 'breakable', 'box', 'stack', 'platformer', 'smash', 'loot', 'cover'], solid=[1.15, 1.1, .6],
         made_for='platformer and action levels: smash for pickups')
