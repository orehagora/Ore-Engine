# Skyscraper segment: 12 m square, 8 m tall slice of an office tower (two floors). Glass curtain wall on all four
# sides with painted mullions and floor lines, four corner piers and a spandrel band at the foot. Stacks to any
# height; the flat top closes the highest one.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _city_common import *
P = CProp('skyscraper_segment', tex=(128, 128), budget=(40, 200))
G = Sheet(grad=.35, noise=.1).grid(0, 0, 1, 1, 6, 2, -.06, .9, .8, .14)
for i in range(1, 6): G.line(i / 6, 0, i / 6, 1, -.34, 1.5)
G.rect(0, .44, 1, .56, -.3); G.poly([(.05, .6), (.3, .6), (.55, 1), (.3, 1)], .16)
g = P.part('glass', G, '#3a6a8a', island=(80, 60), edge=0)
H = 5.7
for i in range(4):
    a = math.pi / 2 * i; c, s = math.cos(a), math.sin(a); R = lambda x, y, z: (x * c - y * s, x * s + y * c, z)
    quad(g, [R(-H, -H, .8), R(H, -H, .8), R(H, -H, 8), R(-H, -H, 8)])
f = P.part('frame', 'blocks', '#8a8f96', island=(60, 40), rows=6, cols=3, bevel=.05, jit=.06)
skin(f, [hring((0, 0, 0), 6, n=4, sq=.01), hring((0, 0, .8), 6, n=4, sq=.01), hring((0, 0, .8), H, n=4, sq=.01)])   # spandrel band and its ledge
for x in (-1, 1):
    for y in (-1, 1): box(f, (x * 5.65 - .35, y * 5.65 - .35, .8), (x * 5.65 + .35, y * 5.65 + .35, 8))     # corner piers
flat(f, hring((0, 0, 8), 6, n=4, sq=.01))
P.finish(describe='skyscraper segment, square two-floor slice of an office tower, glass curtain wall with mullions on four sides, corner piers, spandrel band at the foot',
         tags=['skyscraper', 'tower', 'office', 'building', 'high-rise', 'city', 'downtown', 'skyline', 'stackable'], solid=[12, 8, 12],
         made_for='open world city downtown: stack for towers of any height', kind='level_piece')
