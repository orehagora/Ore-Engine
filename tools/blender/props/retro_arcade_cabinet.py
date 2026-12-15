# Retro arcade room: upright arcade cabinet. Side profile (bottom, front, a control panel jutting forward, the screen
# leaning back under an overhanging marquee, flat top, back) lofted across the width; a proud side-art panel on
# both sides with our own art (two sweeping diagonal bands and a ringed planet, no known machine's art), a
# glowing screen and marquee. Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_cabinet.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *

HW = .33  # half width
PROF = [(.35, 0), (-.30, 0), (-.30, .86), (-.40, .94), (-.38, 1.0), (-.20, 1.06), (-.12, 1.50), (-.36, 1.56), (-.36, 1.85), (.30, 1.85)]


def build(R):
    from mathutils import Vector
    body = R.part('body', '#3a3450'); art = R.part('art', '#3050c0'); scr = R.part('glow_screen', '#60a0ff')
    mq = R.part('glow_marquee', '#ffb040')
    # columns: 0 bottom, 1 front, 2 lip, 3 lip front, 4 panel top, 5 screen, 6 marquee under, 7 marquee front, 8 top, 9 back
    body.loft([[Vector((-HW, y, z)) for y, z in PROF], [Vector((HW, y, z)) for y, z in PROF]], 'shell', skip=(0,))
    # side art, 1.5 cm proud of the viewer-left side
    pts = [(.30, .06), (-.25, .06), (-.25, .84), (-.10, 1.47), (.27, 1.47)]
    art.poly([Vector((-HW - .015, y, z)) for y, z in pts], 'side', out=(-1, 0, 0))
    art.poly([Vector((HW + .015, y, z)) for y, z in pts], 'side', out=(1, 0, 0))   # same art on both sides
    # screen 1 cm in front of the leaning screen face, inset
    a, b = Vector((0, -.20, 1.06)), Vector((0, -.12, 1.50)); d = b - a; n = Vector((0, -d.z, d.y)).normalized() * .01
    p0, p1 = a + d * .06 + n, a + d * .94 + n
    scr.quad([Vector((-.25, p0.y, p0.z)), Vector((.25, p0.y, p0.z)), Vector((.25, p1.y, p1.z)), Vector((-.25, p1.y, p1.z))], 'screen', out=(0, -1, .3))
    mq.quad([Vector((-.29, -.371, 1.59)), Vector((.29, -.371, 1.59)), Vector((.29, -.371, 1.82)), Vector((-.29, -.371, 1.82))], 'marquee', out=(0, -1, 0))


def paint(T):
    s = T('body', 'shell')
    s.mul(.95)
    p = s.col(4); p.mul(.75)                      # control panel: darker, a stick and four buttons
    p.dot(.25, .5, 2.2, .45, hi=1.5)
    for k, x in enumerate((.48, .58, .68, .78)): p.dot(x, .45 + .1 * (k % 2), 1.6, 1.45)
    s.col(1).frame(.08, .08, .92, .55, m=.7)       # coin door outline
    s.col(1).rect(.4, .2, .6, .3, .6)
    a = T('art', 'side'); a.mul(.62)              # dark field with two light sweeping bands and a ringed planet
    for k in range(40):
        y = k / 40
        a.rect(max(0, .05 + y * .55), y, min(1, .22 + y * .55), y + .026, 1.75)
        a.rect(max(0, .32 + y * .55), y, min(1, .40 + y * .55), y + .026, 1.45)
    a.dot(.28, .22, 5, 1.6); a.ring(.28, .22, 8, 1.5, 1.5)
    for x, y in ((.75, .12), (.85, .35), (.15, .6), (.7, .9)): a.dot(x, y, 1.2, 1.8)
    sc = T('glow_screen', 'screen'); sc.mul(.55)  # dark play field, pale dots, a little ship shape and a bar
    for x, y in ((.2, .2), (.7, .15), (.4, .4), (.85, .5), (.15, .7), (.6, .65)): sc.dot(x, y, 1, 1.9)
    sc.rect(.42, .72, .58, .86, 1.9); sc.rect(.48, .64, .52, .72, 1.9); sc.rect(.1, .9, .9, .95, 1.5)
    m = T('glow_marquee', 'marquee'); m.grad(1.1, .9)
    for k in range(6): m.rect(.1 + k * .14, .3, .18 + k * .14, .7, .72)   # blocky shapes, no letters


prop('retro_arcade_cabinet', build, paint, tex=(128, 128), budget=(30, 120),
     describe='upright arcade cabinet, side profile with a control panel jutting forward, screen leaning back under an overhanging lit marquee, flat top, proud side-art panel on both sides',
     tags=['arcade', 'cabinet', 'machine', 'game', 'retro', 'screen'], mount='floor')
