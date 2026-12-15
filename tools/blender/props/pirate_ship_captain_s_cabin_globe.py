# Floor globe for the "pirate ship captain's cabin" room: a round globe (rings at even angles) held in a brass
# meridian half-ring and a flat brass horizon ring, on a turned wooden column with three splayed feet. 1.0 m tall.
#   blender -b --factory-startup --python tools\blender\props\pirate_ship_captain_s_cabin_globe.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

NAME = 'pirate_ship_captain_s_cabin_globe'
C, RG = .74, .25     # globe centre height and radius


def build(R):
    g = R.part('globe', '#5a6a90'); m = R.part('metal', '#c09040'); w = R.part('wood', '#5a3418')
    n = 8; rings = [[Vector((0, 0, C + RG))]]
    for a in (55, 0, -55):   # even angles, not heights (kit rule)
        k = math.radians(a); rings.append(ring((0, 0, C + RG * math.sin(k)), RG * math.cos(k), RG * math.cos(k), n))
    rings.append([Vector((0, 0, C - RG))])
    g.loft(rings, 'ball', caps=(False, False))
    # horizon ring: flat brass annulus at the globe's equator, 2 cm outside it
    ri, ro, seg = RG + .02, RG + .075, 10
    for i in range(seg):
        a0, a1 = 2 * math.pi * i / seg, 2 * math.pi * (i + 1) / seg
        P = lambda r, a: Vector((r * math.cos(a), r * math.sin(a), C))
        m.poly([P(ri, a0), P(ro, a0), P(ro, a1), P(ri, a1)], 'horizon', uvs=[(i / seg, 0), (i / seg, 1), ((i + 1) / seg, 1), ((i + 1) / seg, 0)], out=(0, 0, 1))
    # meridian: a brass half-ring in the XZ plane round the globe, from the horizon down under it and up over the top
    rm, seg = RG + .035, 9
    for i in range(seg):
        a0, a1 = math.pi * (-.75 + 1.5 * i / seg), math.pi * (-.75 + 1.5 * (i + 1) / seg)
        P = lambda r, a: Vector((r * math.sin(a), .01, C + r * math.cos(a)))
        m.poly([P(rm, a0), P(rm + .03, a0), P(rm + .03, a1), P(rm, a1)], 'meridian', uvs=[(0, i / seg), (1, i / seg), (1, (i + 1) / seg), (0, (i + 1) / seg)], out=(0, -1, 0))
    # stand: column from the feet to under the horizon ring, three struts up to the ring
    w.tube([((0, 0, .1), .05, .05), ((0, 0, .26), .07, .07), ((0, 0, .36), .035, .035), ((0, 0, C - RG - .02), .04, .04)], 'column', n=5, caps=(False, True))
    for k in range(3):
        a = math.radians(90 + 120 * k); d = Vector((math.cos(a), math.sin(a), 0))
        w.tube([(d * .03 + Vector((0, 0, .12)), .03, .025), (d * .32 + Vector((0, 0, .015)), .025, .015)], 'foot', n=4, rect=True, face=(0, 0, 1), caps=(False, True))
        w.tube([(d * .05 + Vector((0, 0, .38)), .015, .015), (d * (RG + .05) + Vector((0, 0, C - .005)), .015, .015)], 'strut', n=3, caps=(False, False))


def paint(T):
    b = T('globe', 'ball'); r = T.np.random.RandomState(4)
    for k in range(9):   # pale continents on the dark sea
        b.dot(r.uniform(.05, .95), r.uniform(.25, .75), r.uniform(2.5, 5), 1.45)
    b.grad(1.08, .9)
    T('metal', 'horizon').grad(1.15, .9); T('metal', 'meridian').gradx(1.15, .85)
    for n in ('column', 'foot'): T('wood', n).grad(1.05, .85)


prop(NAME, build, paint, tex=(64, 64), budget=(60, 200),
     describe='floor globe on a stand: round globe in a brass meridian half-ring and a flat horizon ring, turned wooden column with three splayed feet',
     tags=['globe', 'world globe', 'map', 'pirate', 'captain', 'cabin', 'study', 'navigation', 'floor'])
made_for(NAME, "pirate ship captain's cabin streaming room")
