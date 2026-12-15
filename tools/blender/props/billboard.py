# Billboard on posts: wide picture board in a frame high on two steel posts with braces, a catwalk under it, three
# lamps on arms lighting it from above. The picture (its own part) is abstract shapes, no words. Faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('billboard', tex=(128, 64), budget=(90, 170))
m = P.part('metal', 'metal', '#3a3d42', island=(40, 30), streak=.3)
for x in (-1.8, 1.8):
    beam(m, (x, .15, 0), (x, .15, 6.3), .2, .2, caps=(False, True)); beam(m, (x, .9, 0), (x, .2, 3.4), .1, .1, caps=(False, False))
box(m, (-3.1, -.75, 2.9), (3.1, -.05, 2.98), top=FULL, bottom=FULL)                                         # catwalk
for a, b in (((-3.1, 3.0), (3.1, 3.0)), ((-3.1, 6.3), (3.1, 6.3))): beam(m, (a[0], 0, a[1]), (b[0], 0, b[1]), .16, .14)   # frame rails
for x in (-3.1, 3.1): beam(m, (x, 0, 3.0), (x, 0, 6.3), .14, .16, caps=(False, False))
S = Sheet((0, 0, 6, 3.1), grad=.15)
S.rect(0, 0, 6, 1.0, -.25); S.ell(3.6, 1.0, 5.4, 2.8, .3); S.poly([(0, 1.0), (1.4, 2.3), (2.4, 1.5), (3.2, 2.0), (4.4, 1.0)], -.1); S.rect(.4, .3, 3.4, .7, .28); S.outline(0, 0, 6, 3.1, .3, 2)
p = P.part('picture', S, '#e8a040', island=(60, 31))
quad(p, [(-3.0, -.08, 3.1), (3.0, -.08, 3.1), (3.0, -.08, 6.2), (-3.0, -.08, 6.2)])
bk = P.part('back', 'planks', '#5a5d62', island=(40, 20), n=8); quad(bk, [(3.0, .07, 3.1), (-3.0, .07, 3.1), (-3.0, .07, 6.2), (3.0, .07, 6.2)])
g = P.part('glow_lamp', lens_sheet(2), '#fff2c8', island=(10, 6))
for x in (-2, 0, 2):
    beam(m, (x, 0, 6.3), (x, -.8, 6.65), .05, .05, caps=(False, False))
    box(m, (x - .25, -1.0, 6.62), (x + .25, -.75, 6.72), top=FULL); quad(g, [(x - .22, -.98, 6.615), (x + .22, -.98, 6.615), (x + .22, -.77, 6.615), (x - .22, -.77, 6.615)])
P.finish(describe='billboard on two steel posts with braces, wide framed picture board, catwalk under it, three lamps on arms above',
         tags=['billboard', 'sign', 'advert', 'hoarding', 'city', 'highway', 'roadside', 'racing', 'rooftop'], solid=[6.3, 6.7, 1.0],
         made_for='open world city roadsides; racing track scenery', offcentre=True)
