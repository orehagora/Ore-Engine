# Padded pilot seat for the "spaceship cockpit" room: tall back leaning 10 degrees with three stacked padded
# segments between raised side bolsters, a separate chamfered headrest block on a short neck, a thick seat cushion
# on a metal frame, boxy metal armrests on front and rear posts, a pedestal with a foot plate. Drawn in Ore room
# coordinates (seat at the origin, facing +z); the item stands at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\spaceship_cockpit_seat.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import O
import _forest_room as FR
from _room_common import *

TILT, PY, PZ = math.radians(10), .52, -.24


def tilt(x, y, z):
    dy, dz = y - PY, z - PZ
    return O(x, PY + dy * math.cos(TILT) + dz * math.sin(TILT), PZ + dz * math.cos(TILT) - dy * math.sin(TILT))


def pad(pt, name, x0, x1, y0, y1, zb, zf, ins, lean=True):
    """A padded block: full rectangle at the back (zb), inset by `ins` at the front (zf), front face capped."""
    f = tilt if lean else O
    back = [f(x0, y0, zb), f(x1, y0, zb), f(x1, y1, zb), f(x0, y1, zb)]
    front = [f(x0 + ins, y0 + ins, zf), f(x1 - ins, y0 + ins, zf), f(x1 - ins, y1 - ins, zf), f(x0 + ins, y1 - ins, zf)]
    pt.loft([back, front], name, caps=(False, name + '_f'))


def back_ring(y, hw, zc, dz=0.0):
    """Cross-section of the padded back at height y: side bolsters forward, a shallow dish between them, flat shell behind."""
    zf = zc + dz
    return [tilt(-hw, y, zc - .1), tilt(-hw, y, zf + .1), tilt(-hw * .72, y, zf + .13), tilt(-hw * .5, y, zf + .03),
            tilt(hw * .5, y, zf + .03), tilt(hw * .72, y, zf + .13), tilt(hw, y, zf + .1), tilt(hw, y, zc - .1)]


def build(R):
    cu = R.part('cushion', '#6a2a30', mat='fabric'); me = R.part('metal', '#6a6874')
    # pedestal (mostly behind the desk)
    me.box((-.26, -.26, 0), (.26, .26, .04), 'foot', faces='lfrbt')
    me.tube([(O(0, .04, -.02), .07, .07), (O(0, .4, -.02), .07, .07)], 'column', n=4, rect=True, caps=(False, False))
    # seat frame and a padded cushion with a raised front roll
    me.box((-.29, -.25, .32), (.29, .27, .38), 'frame', faces='lfrb')
    rs = [[O(-.28, .38, .28), O(.28, .38, .28), O(.28, .38, -.26), O(-.28, .38, -.26)],
          [O(-.28, .45, .3), O(.28, .45, .3), O(.28, .45, -.26), O(-.28, .45, -.26)],
          [O(-.26, .5, .26), O(.26, .5, .26), O(.26, .5, -.25), O(-.26, .5, -.25)]]   # seat top 0.5 m
    cu.loft(rs, 'seat', caps=(False, 'seat_top'))
    # one padded back: tall, narrowing to the top, side bolsters, pinched seams between three pads
    lv = [(.47, .3, 0), (.56, .3, .02), (.76, .29, .02), (.79, .285, -.012), (.82, .28, .02), (.98, .27, .02),
          (1.01, .265, -.012), (1.04, .26, .02), (1.12, .235, .015), (1.17, .17, -.03)]
    cu.loft([back_ring(y, hw, -.27, dz) for y, hw, dz in lv], 'back', caps=(False, 'back_top'))
    # headrest: a chamfered block on the narrowed top, a little narrower than the back
    hr = []
    for y, hw, d in ((1.24, .11, .0), (1.29, .17, .06), (1.46, .17, .06), (1.52, .12, .01)):
        hr.append([tilt(-hw, y, -.4), tilt(-hw, y, -.23 + d * .4), tilt(-hw + .04, y, -.2 + d), tilt(hw - .04, y, -.2 + d), tilt(hw, y, -.23 + d * .4), tilt(hw, y, -.4)])
    cu.loft(hr, 'head', caps=(False, 'head_top'))
    for sx in (-1, 1):                            # two grey posts in the gap under the headrest
        me.box((sx * .07 - .025, .38, 1.13), (sx * .07 + .025, .44, 1.27), 'neck', faces='lfrb')
    # grey metal armrests: a long pad on a front post and a rear post, a low side rail to the seat frame
    for sx in (-1, 1):
        a, b = sorted((sx * .3, sx * .4))
        me.box((a, -.22, .72), (b, .24, .8), 'armpad', faces='lfrbtu')
        c, d = sorted((sx * .32, sx * .38))
        me.box((c, .15, .38), (d, .22, .72), 'armpost', faces='lfrb')
        me.box((c, -.2, .38), (d, -.13, .72), 'armpost', faces='lfrb')
    for pt in R.pts.values():                     # 20% wider (the reference seat is broad), heights unchanged
        for v in pt.p.verts: v.x *= 1.2
    FR.placement(R)


def paint(T):
    c = T('cushion', 'back'); c.grad(1.08, .9); c.hline(.6, .38, px=3); c.hline(.325, .38, px=3)   # seams between the three pads
    for name in ('seat_top', 'back_top', 'head_top'):
        if T.has('cushion', name): T('cushion', name).frame(m=.8, hi=1.1)
    c = T('cushion', 'head'); c.grad(1.15, .8); c.hline(.97, .5, px=2)
    for name in ('armpad', 'frame'):
        T('metal', name).grad(1.12, .82)


prop('spaceship_cockpit_seat', build, paint, tex=(128, 128), budget=(100, 320),
     describe='padded pilot seat: one tall reclined back narrowing to a chamfered headrest, three pads with pinched seams between raised side bolsters, thick seat cushion on a metal frame, boxy metal armrests on posts, broad, pedestal foot',
     tags=['seat', 'chair', 'pilot', 'cockpit', 'spaceship', 'captain', 'armchair', 'sci-fi'], mount='floor')
