# Haunted attic candlestick: a brass three-candle candelabra (about 1.6x real size so it reads on the webcam):
# a stepped round foot, a turned stem with two knobs, a cross arm whose ends turn up into cups, three cream candles
# with glowing flames (the middle candle highest).
#   blender -b --factory-startup --python tools\blender\props\haunted_attic_candelabra.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import *  # O, placement, prop


def build(R):
    brass = R.part('metal', '#8a6a30'); wax = R.part('candle', '#c8b890'); fire = R.part('glow_flame', '#ffb040')
    t = lambda y, r: (O(0, y, 0), r, r)
    brass.tube([t(0, .085), t(.03, .06), t(.08, .022), t(.25, .022), t(.27, .03)],
               'stem', n=4, caps=(True, False))
    # the arm: out to both sides, curving up into the cups
    for s in (-1, 1):
        brass.tube([(O(0, .265, 0), .014, .014), (O(s * .11, .27, 0), .014, .014), (O(s * .14, .32, 0), .014, .014)],
                   'arm', n=3, caps=(False, False))
    for x, y in ((-.14, .32), (0, .27), (.14, .32)):
        brass.tube([(O(x, y, 0), .016, .016), (O(x, y + .035, 0), .03, .03)], 'cup', n=4, caps=(True, True))
    for x, y, h in ((-.14, .355, .11), (0, .305, .2), (.14, .355, .11)):
        wax.tube([(O(x, y, 0), .018, .018), (O(x, y + h, 0), .018, .018)], 'wax', n=3, caps=(False, True))
        fire.tube([(O(x, y + h, 0), .02, .02), (O(x, y + h + .03, 0), .035, .035), (O(x, y + h + .1, 0), 0, 0)], 'flame', n=3, caps=(True, False))
    placement(R)


def paint(T):
    for part, pans in T.parts.items():
        for name in pans:
            c = T(part, name)
            if part == 'metal': c.grad(1.15, .85)
            elif part == 'candle': c.grad(1.12, .88)
            else: c.grad(1.25, .9)


prop('haunted_attic_candelabra', build, paint, tex=(64, 64), budget=(60, 200),
     describe='three-candle candelabra: stepped round foot, turned stem with knobs, cross arm turning up into three cups, three candles (middle one taller) with flames',
     tags=['candle', 'candelabra', 'candlestick', 'light', 'gothic', 'haunted', 'flame'], mount='surface')
