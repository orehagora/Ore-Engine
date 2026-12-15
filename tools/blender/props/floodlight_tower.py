# Floodlight tower: a tall tapering four-legged lattice mast with zig-zag bracing, a small railed platform at the top
# and a wide lamp frame holding two rows of three glowing lamps, tilted down towards the pitch.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('floodlight_tower', 'level_piece', tex=(64, 64), budget=(100, 300))
H = 12.0; B0, B1 = .9, .35
m = P.part('mast', 'metal', '#8a8e92', island=(30, 64), streak=.2)
leg = lambda sx, sy, z: Vector((sx * (B0 + (B1 - B0) * z / H), sy * (B0 + (B1 - B0) * z / H), z))
for sx in (-1, 1):
    for sy in (-1, 1): beam(m, leg(sx, sy, 0), leg(sx, sy, H), .26, .26, caps=(False, True))
br = P.part('brace', 'metal', '#8a8e92', island=(20, 64), streak=.2)
for k in range(5):
    z0, z1 = k * H / 5, (k + 1) * H / 5
    for (ax, ay), (bx, by) in (((-1, -1), (1, -1)), ((1, -1), (1, 1)), ((1, 1), (-1, 1)), ((-1, 1), (-1, -1))):
        a, b = (leg(ax, ay, z0), leg(bx, by, z1)) if k % 2 else (leg(bx, by, z0), leg(ax, ay, z1))
        beam(br, a, b, .12, .12, caps=(False, False))
pl = P.part('platform', Sheet(grad=.1, noise=.05).grid(0, 0, 1, 1, 6, 6, -.15, .8, .8), '#5a5e62', island=(24, 24))
slab(pl, [(-.7, -.9, H), (.7, -.9, H), (.7, .5, H), (-.7, .5, H)], (0, 0, .08))
for x in (-.7, .7): beam(br, (x, -.9, H + .08), (x, -.9, H + .9), .04, .04)
fr = P.part('lamp_frame', 'metal', '#3a3c40', island=(30, 20), streak=.2)
tilt = lambda x, z: Vector((x, -1.0 - (z - H - .9) * .35, z))
FR = [tilt(-2.2, H + .9), tilt(2.2, H + .9), tilt(2.2, H + 3.1), tilt(-2.2, H + 3.1)]
slab(fr, FR, (0, .3, 0))
g = P.part('glow_lamps', Sheet(grad=.1, noise=.03).rect(0, 0, 1, 1, -.5).grid(0, 0, 1, 1, 3, 2, .4, .86, .82), '#fff6d0', island=(30, 20), edge=0)
quad(g, [q + Vector((0, -.02, 0)) for q in (tilt(-2.1, H + 1.0), tilt(2.1, H + 1.0), tilt(2.1, H + 3.0), tilt(-2.1, H + 3.0))])
P.finish(describe='stadium floodlight tower, tall tapering four-legged lattice mast with zig-zag bracing, small railed platform at the top, wide lamp frame of two rows of three glowing lamps tilted down',
         tags=['floodlight', 'light tower', 'stadium', 'sports', 'arena', 'pitch', 'mast', 'lights', 'night'], solid=[1.8, 15.0, 1.8],
         made_for='sports arenas and racetracks: the corner light towers')
