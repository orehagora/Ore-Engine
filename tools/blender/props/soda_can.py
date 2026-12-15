import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    R.part('label', '#c02020', mat='metal').tube([((0, 0, .008), .032, .032), ((0, 0, .108), .032, .032)], 'wrap', n=8, caps=(False, False), dens=1.5)
    m = R.part('metal', '#c0c0c8')
    m.tube([((0, 0, 0), .026, .026), ((0, 0, .008), .032, .032)], 'foot', n=8, caps=(True, False))
    m.tube([((0, 0, .108), .032, .032), ((0, 0, .12), .027, .027)], 'neck', n=8, caps=(False, 'lid'))            # tapered shoulder and lid
    m.quad([(-.008, -.016, .1205), (.008, -.016, .1205), (.008, .004, .1205), (-.008, .004, .1205)], 'tab', out=(0, 0, 1))


def paint(T):
    w = T('label', 'wrap')
    for i in range(w.w): w.sub(i / w.w, 0, (i + 1) / w.w, 1).rect(0, .38 + .16 * __import__('math').sin(i / w.w * 6.283), 1, .56 + .16 * __import__('math').sin(i / w.w * 6.283), 1.3)   # a wave band
    w.hline(.04, .8); w.hline(.93, .8)
    l = T('metal', 'lid'); l.ring(.5, .5, min(l.w, l.h) * .4, .7); T('metal', 'tab').frame(0, 0, 1, 1, m=.6).dot(.5, .3, 1, .5)


prop('soda_can', build, paint, tex=(64, 64), budget=(40, 170),
     describe='drinks can, upright cylinder with tapered shoulder and foot, flat lid with a pull tab',
     tags=['can', 'soda', 'drink', 'cola', 'desk', 'clutter'], mount='surface')
