# Start / finish gantry: two lattice towers on feet either side of a 12 m track, a deep lattice beam across, a
# checkered banner on both faces and a row of five start lamps hanging under the middle. The track runs along Y.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('start_gantry', tex=(128, 64), budget=(40, 200))
L = Sheet(grad=.2).outline(0, 0, 1, 1, -.1, 2)
for i in range(4): L.line(0, i / 4, 1, (i + 1) / 4, -.38, 1.5); L.line(1, i / 4, 0, (i + 1) / 4, -.38, 1.5); L.line(0, i / 4, 1, i / 4, -.3, 1)
m = P.part('metal', L, '#8a9098', island=(30, 60))
for sg in (-1, 1):
    box(m, (sg * 6.6 - .35, -.35, .2), (sg * 6.6 + .35, .35, 6.2), each=True, top=FULL)
    box(m, (sg * 6.6 - .6, -.6, 0), (sg * 6.6 + .6, .6, .2), top=FULL)
for y in (-.35, .35): quad(m, [(-6.25, y, 5.0), (-6.25, y, 6.2), (6.25, y, 6.2), (6.25, y, 5.0)])           # the beam: the lattice runs across
for z in (5.0, 6.2): quad(m, [(-6.25, -.35, z), (-6.25, .35, z), (6.25, .35, z), (6.25, -.35, z)])
b = P.part('banner', Sheet(grad=.1, noise=.05).check(0, 0, 1, 1, 16, 2, .34), '#f4f4f4', island=(80, 10))
for sg in (-1, 1): quad(b, [(-4 * -sg, sg * .37, 5.15), (4 * -sg, sg * .37, 5.15), (4 * -sg, sg * .37, 6.05), (-4 * -sg, sg * .37, 6.05)])
h = P.part('housing', Sheet(grad=.3).outline(0, 0, 1, 1, -.2, 1), '#1a1c20', island=(30, 8))
box(h, (-1.6, -.2, 4.4), (1.6, .2, 5.0), top=FULL, bottom=FULL)
g = P.part('glow_lights', Sheet(grad=.3, noise=.05).ell(.2, .5, .6, .9, .2), '#ff2a1a', island=(10, 10))
an = [2 * math.pi * k / 6 for k in range(6)]
for i in range(5):
    for sg in (-1, 1): g.face([(-1.2 + i * .6 + .2 * math.sin(a), sg * .215, 4.7 + .2 * math.cos(a)) for a in an], [(.5 + .5 * math.sin(a), .5 + .5 * math.cos(a)) for a in an])
P.finish(describe='start and finish gantry, two lattice towers on feet with a deep lattice beam across the track, checkered banner on both faces, row of five round start lamps',
         tags=['gantry', 'start line', 'finish line', 'start lights', 'racing', 'track', 'circuit', 'kart', 'arch', 'checkered'], solid=None,
         made_for='racing and kart tracks: start / finish line (drive under it; towers are 13 m apart)', kind='level_piece')
