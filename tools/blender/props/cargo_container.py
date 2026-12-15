# Cargo container: long steel box with ribbed side walls, a heavy corner post at each corner, a top and bottom rail,
# double doors at one end with four upright locking bars and handles.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('cargo_container', 'level_piece', tex=(128, 128), budget=(90, 300))
HX, HY, Z = 1.22, 3.05, 2.6
SIDE, END, TOP = (0, 0, 1, .45), (0, .45, .5, 1), (.5, .45, 1, 1)
b = P.part('body', 'sheet', '#2a6a8a', island=(120, 110))
P.area('body', SIDE, Sheet((-HY, 0, HY, Z), grad=.25, noise=.06).grid(-HY, .2, HY, Z - .2, 22, 1, -.22, .45, 1).grid(-HY + .07, .2, HY + .07, Z - .2, 22, 1, .12, .2, 1))
P.area('body', END, Sheet((-HX, 0, HX, Z), grad=.25, noise=.06).line(0, 0, 0, Z, -.4, 1.4).grid(-HX, .2, HX, Z - .2, 6, 1, -.15, .4, 1))
P.area('body', TOP, Sheet((-HY, -HX, HY, HX), grad=0, noise=.08).grid(-HY, -HX, HY, HX, 8, 1, -.1, .85, .9))
for sg in (-1, 1): proj(b, [(sg * HX, -HY, 0), (sg * HX, HY, 0), (sg * HX, HY, Z), (sg * HX, -HY, Z)], SIDE, (-HY, 0, HY, Z), (1, 2))
for sg in (-1, 1): proj(b, [(-HX, sg * HY, 0), (HX, sg * HY, 0), (HX, sg * HY, Z), (-HX, sg * HY, Z)], END, (-HX, 0, HX, Z), (0, 2))
proj(b, [(-HX, -HY, Z), (HX, -HY, Z), (HX, HY, Z), (-HX, HY, Z)], TOP, (-HY, -HX, HY, HX), (1, 0))
f = P.part('frame', 'metal', '#3a3c40', island=(40, 60), streak=.2)
for sx in (-1, 1):
    for sy in (-1, 1): beam(f, (sx * (HX - .06), sy * (HY - .06), 0), (sx * (HX - .06), sy * (HY - .06), Z), .16, .16, caps=(False, True))
    for z in (.08, Z - .08): beam(f, (sx * (HX - .02), -HY + .12, z), (sx * (HX - .02), HY - .12, z), .1, .16, caps=(False, False))
for sy in (-1, 1): beam(f, (-HX + .12, sy * (HY - .02), Z - .08), (HX - .12, sy * (HY - .02), Z - .08), .1, .16, caps=(False, False))
k = P.part('bars', 'metal', '#c8c8c8', island=(16, 40), streak=.1)
for x in (-.85, -.35, .35, .85):
    tube(k, [((x, -HY - .05, .15), .03), ((x, -HY - .05, Z - .15), .03)], n=4)
    beam(k, (x, -HY - .05, 1.2), (x + (.18 if x > 0 else -.18) * (1 if abs(x) < .5 else -1), -HY - .07, 1.2), .05, .05)
P.finish(describe='shipping cargo container, long steel box with ribbed corrugated side walls, heavy corner posts and rails, double end doors with four upright locking bars and handles',
         tags=['container', 'cargo', 'shipping', 'crate', 'dock', 'port', 'sci-fi', 'industrial', 'warehouse', 'cover'], solid=True,
         made_for='sci-fi bases, docks and industrial levels; cover in shooters')
