# Space station ring segment, tiling 4 m along X: a habitat tube section with a raised window bay bulging from each side
# (glowing window strip in it), a heavy rib at each joint end and one in the middle, and a docking collar with a flange
# ring on top. The tube runs the full length with open ends.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('station_ring', 'level_piece', tex=(64, 64), budget=(90, 260))
L, R = 2.0, 1.2
h = P.part('hull', Sheet(grad=.3, noise=.05).grid(0, 0, 1, 1, 4, 1, -.08, .95, 1).line(0, .5, 1, .5, -.2, 1), '#c8ccd4', island=(60, 40))
ring = lambda x, k=1.0: [Vector((x, R * k * math.sin(a), R + R * k * math.cos(a) * .9)) for a in (2 * math.pi * j / 10 for j in range(10))]
skin(h, [ring(-L), ring(L)], vs=[0, 1])
bay = P.part('bay', 'sheet', '#9aa2ac', island=(40, 30), grad=.3)
g = P.part('glow_windows', Sheet(grad=.2, noise=.03).rect(0, 0, 1, 1, -.4).grid(0, 0, 1, 1, 5, 1, .3, .8, .7), '#a0e0ff', island=(40, 8), edge=0)
for sg in (-1, 1):
    y = sg * R
    pbox(bay, (-1.4, min(y, y + sg * .25), .75), (1.4, max(y, y + sg * .25), 1.65), skip='r' if sg < 0 else 'f')
    pts = [(-1.3, y + sg * .26, 1.0), (1.3, y + sg * .26, 1.0), (1.3, y + sg * .26, 1.4), (-1.3, y + sg * .26, 1.4)]
    quad(g, pts if sg < 0 else [pts[1], pts[0], pts[3], pts[2]])
r = P.part('rib', 'metal', '#5a626c', island=(30, 20), streak=.2)
for x0, x1 in ((-L, -L + .18), (-.09, .09), (L - .18, L)): skin(r, [ring(x0, 1.07), ring(x1, 1.07)])
c = P.part('collar', 'metal', '#8a929c', island=(30, 20), streak=.2)
lathe(c, [(2.1, .45), (2.55, .45), (2.6, .6), (2.72, .6), (2.75, .4)], n=8, cap1=FULL)
P.finish(describe='space station ring segment, habitat tube section with a raised window bay on each side, heavy ribs at both joints and the middle, docking collar with a flange on top',
         tags=['space station', 'ring', 'habitat', 'module', 'sci-fi', 'space', 'orbit', 'tube', 'docking', 'tiling'], solid=None, tile=4.0, made_for='space station exteriors: repeat along X')
