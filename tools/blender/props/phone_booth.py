# Phone booth: plinth, four corner posts, glazed sides and back with solid kick panels, heavy roof box with a lit sign
# band on all four sides, the telephone and its shelf inside on the back wall. Doorway faces -Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('phone_booth', tex=(64, 64), budget=(90, 170))
b = P.part('body', Sheet(grad=.3).outline(0, 0, 1, 1, -.15, 1), '#b8201c', island=(40, 40))
box(b, (-.5, -.5, 0), (.5, .5, .12), top=FULL)
for x in (-.44, .44):
    for y in (-.44, .44): beam(b, (x, y, .12), (x, y, 2.1), .09, .09, caps=(False, False))
box(b, (-.52, -.52, 2.1), (.52, .52, 2.42), each=True, top=FULL, bottom=FULL)
s = P.part('glow_sign', Sheet(grad=.1).outline(0, 0, 1, 1, -.3, 1).grid(.1, .25, .9, .75, 5, 1, -.3, .6, 1), '#fff0c0', island=(24, 8))
g = P.part('glass', Sheet(grad=.4, noise=.05).poly([(.1, 0), (.3, 0), (.8, 1), (.6, 1)], .18).line(.5, 0, .5, 1, -.3, 1).line(0, .33, 1, .33, -.3, 1).line(0, .66, 1, .66, -.3, 1), '#6a8a9a', island=(20, 30))
c = [(-.44, -.44), (.44, -.44), (.44, .44), (-.44, .44)]
for i in range(4):
    (x0, y0), (x1, y1) = c[i], c[(i + 1) % 4]
    pane(s, [(x0 * 1.18, y0 * 1.18, 2.1), (x1 * 1.18, y1 * 1.18, 2.1), (x1 * 1.18, y1 * 1.18, 2.42), (x0 * 1.18, y0 * 1.18, 2.42)], u0=.08, u1=.92, v0=.18, v1=.82, centre=(0, 0, 2.2))
    if i == 0: continue                                                                                     # the doorway stays open
    quad(g, [(x0, y0, .75), (x1, y1, .75), (x1, y1, 2.1), (x0, y0, 2.1)]); quad(b, [(x0, y0, .12), (x1, y1, .12), (x1, y1, .75), (x0, y0, .75)])
ph = P.part('phone', 'metal', '#22242a', island=(20, 20), streak=.2)
box(ph, (-.2, .26, 1.05), (.2, .42, 1.6), top=FULL, bottom=FULL); box(ph, (-.3, .16, .95), (.3, .42, 1.0), top=FULL, bottom=FULL)
beam(ph, (-.12, .22, 1.2), (-.12, .22, 1.52), .07, .07)                                                     # handset
P.finish(describe='phone booth, square kiosk on a plinth with four corner posts, glazed sides over solid kick panels, heavy roof box with a sign band, telephone inside',
         tags=['phone booth', 'telephone', 'kiosk', 'city', 'street', 'sidewalk', 'payphone', 'save point'], solid=[1.05, 2.42, 1.05],
         made_for='open world city sidewalks: mission phones')
