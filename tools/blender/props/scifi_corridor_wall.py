# Sci-fi corridor wall segment, tiling 4 m along X: a kick plate along the floor, a tall panelled wall that bends inward
# near the top into a sloped upper panel, a glowing light strip in the bend, two ribs inside the segment and a bundle of
# three pipes running the full length along the kick plate.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('scifi_corridor_wall', 'level_piece', tex=(128, 64), budget=(90, 220))
L = 2.0
PRO = [(0, 0), (0, .35), (.08, .4), (.08, 2.3), (.45, 3.2)]   # (y, z) inward is +y: the wall face looks to -y
w = P.part('wall', Sheet((-L, 0, L, 3.2), grad=.3, noise=.05).grid(-L, .45, L, 2.25, 4, 2, -.1, .92, .9).grid(-L, 2.35, L, 3.15, 8, 1, -.12, .85, .7)
           .rect(-L, 0, L, .35, -.18).grid(-L, .05, L, .3, 10, 1, -.2, .5, .5), '#8a929c', island=(110, 60))
for (y0, z0), (y1, z1) in zip(PRO, PRO[1:]):
    proj(w, [(-L, -y0, z0), (L, -y0, z0), (L, -y1, z1), (-L, -y1, z1)][::-1], FULL, (-L, 0, L, 3.2), (0, 2))
g = P.part('glow_light', Sheet(grad=.2, noise=.03).grid(0, 0, 1, 1, 6, 1, .2, .9, .6), '#a0e8ff', island=(60, 6), edge=0)
quad(g, [(-L, -.1, 2.25), (-L, -.16, 2.4), (L, -.16, 2.4), (L, -.1, 2.25)])
rb = P.part('rib', Sheet(grad=.3, noise=.05).line(.5, 0, .5, 1, -.25, 1), '#4a525c', island=(20, 40))
for x in (-1.0, 1.0):
    pts = [(-.0, 0), (-.2, .4), (-.2, 2.3), (-.55, 3.2)]
    for (y0, z0), (y1, z1) in zip(pts, pts[1:]):
        pbox_pts = lambda dx: [Vector((x + dx, y0, z0)), Vector((x + dx, y1, z1))]
        a, b = pbox_pts(-.12), pbox_pts(.12)
        quad(rb, [a[0], b[0], b[1], a[1]])
        quad(rb, [Vector((x - .12, y0, z0)), Vector((x - .12, y1, z1)), Vector((x - .12, y1 + .12, z1)), Vector((x - .12, y0 + .12, z0))])
        quad(rb, [Vector((x + .12, y0 + .12, z0)), Vector((x + .12, y1 + .12, z1)), Vector((x + .12, y1, z1)), Vector((x + .12, y0, z0))])
p = P.part('pipe', 'metal', '#5a5e62', island=(60, 20), streak=.3)
for y, z, r in ((-.2, .2, .07), (-.2, .38, .05), (-.32, .3, .045)): tube(p, [((-L, y, z), r), ((L, y, z), r)], n=5, up=(0, 1, 0))
P.finish(describe='sci-fi corridor wall segment, kick plate along the floor, tall panelled wall bending inward into a sloped upper panel, glowing light strip in the bend, two structural ribs and a bundle of three pipes along the foot',
         tags=['wall', 'corridor', 'sci-fi', 'spaceship', 'station', 'panel', 'hallway', 'interior', 'tiling'], solid=None, tile=4.0,
         made_for='sci-fi corridors: repeat along X, a mirrored copy forms the other side')
