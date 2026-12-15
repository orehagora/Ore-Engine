import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):                                                    # hangs from the ceiling: the top (z = height) touches it
    R.part('metal', '#3a3a40').tube([((0, 0, .12), .20, .20), ((0, 0, .09), .215, .215), ((0, 0, .07), .19, .19)], 'rim', n=8, caps=(True, False))
    R.part('glow_dome', '#f8e0a0').tube([((0, 0, .075), .188, .188), ((0, 0, .035), .145, .145), ((0, 0, .008), .065, .065), ((0, 0, 0), 0, 0)], 'dome', n=8, caps=(False, False))


def paint(T):
    d = T('glow_dome', 'dome'); d.grad(.88, 1.12)                 # brightest at the bottom of the bowl
    T('metal', 'rim').hline(.5, .75, hi=1.15)


prop('ceiling_light', build, paint, tex=(64, 64), budget=(40, 170),
     describe='flush ceiling light, round metal rim against the ceiling with a shallow glass dome bowl hanging below',
     tags=['ceiling light', 'lamp', 'light', 'dome', 'ceiling'], mount='ceiling')
