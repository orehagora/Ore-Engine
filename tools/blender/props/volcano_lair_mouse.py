# Volcano lair mouse: a blocky two-button mouse, flat foot, faceted top sloping down to the front, a cross seam between
# the buttons, a wired cable from the front. Blender coordinates, front = -Y.
#   blender -b --factory-startup --python tools\blender\props\volcano_lair_mouse.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    body = R.part('plastic', '#4a4246'); cab = R.part('rubber_cable', '#2a2426')
    # built at twice real size (owner: it must read from the webcam); the cable stops after 12 cm
    body.loft([rect(-.068, -.116, .068, .11, 0), rect(-.068, -.116, .068, .11, .036), rect(-.056, -.1, .056, .09, .072)], 'body', caps=(False, 'top'), colnames=None)
    cab.tube([((0, -.116, .024), .006, .006), ((.01, -.18, .008), .006, .006), ((.02, -.236, .006), .006, .006)], 'cable', n=3, caps=(False, False))

def paint(T):
    c = T('plastic', 'top'); c.vline(.5, .6, 0, .55); c.hline(.55, .65)   # button split and the cross seam
    T('plastic', 'body').grad(1.1, .85)


prop('volcano_lair_mouse', build, paint, tex=(64, 64), budget=(20, 80),
     describe='blocky two-button computer mouse at twice real size, flat foot, faceted top sloping to the front, a cross seam between the buttons, wired cable',
     tags=['mouse', 'computer', 'peripheral', 'wired', 'lair', 'volcano'], mount='surface')
