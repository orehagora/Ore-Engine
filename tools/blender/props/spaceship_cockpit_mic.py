# Boom microphone for the "spaceship cockpit" room: a fat horizontal mic with a rounded mesh head pointing at the
# seat, a clamp ring, a short stem up to a hexagonal elbow knuckle and an upper arm reaching away up and to the right
# (out of the webcam frame). Drawn in Ore room coordinates; the item stands at the printed PLACE point.
#   blender -b --factory-startup --python tools\blender\props\spaceship_cockpit_mic.py
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_room import O
import _forest_room as FR
from _room_common import *

HEAD = (.6, 1.07, .4)      # mic tip: centre-right (projected about 0.79, 0.57 with the 8 Dec camera), clear of the seat arm
BACK = (.8, 1.03, .42)     # mic back end
KNUCKLE = (.84, 1.2, .42)
ARM_END = (1.2, 1.45, .42)  # leaves the frame at the right edge


def lerp(a, b, t): return tuple(a[i] + (b[i] - a[i]) * t for i in range(3))


def build(R):
    mesh = R.part('mesh', '#8a8a94'); mic = R.part('mic', '#141418'); arm = R.part('arm', '#34343c', mat='metal')
    p = [lerp(HEAD, BACK, t) for t in (0, .03, .12, .3, .34, .9, 1)]
    r = [0, .065, .093, .096, .06, .054, .036]
    mesh.tube([(O(*p[i]), r[i], r[i]) for i in range(4)], 'head', n=6, caps=(False, False))
    mic.tube([(O(*p[i]), r[i], r[i]) for i in range(3, 7)], 'body', n=6, caps=(False, True))
    ring = lerp(HEAD, BACK, .62)
    arm.tube([(O(ring[0] - .02, ring[1], ring[2]), .047, .047), (O(ring[0] + .02, ring[1], ring[2]), .047, .047)], 'clamp', n=6, caps=(False, False))
    arm.tube([(O(ring[0], ring[1] + .04, ring[2]), .014, .014), (O(KNUCKLE[0] - .01, KNUCKLE[1] - .03, KNUCKLE[2]), .014, .014)], 'stem', n=4, rect=True, caps=(False, False))
    k = KNUCKLE
    arm.tube([(O(k[0], k[1], k[2] + .035), .04, .04), (O(k[0], k[1], k[2] - .035), .04, .04)], 'knuckle', n=6, caps=(True, True))
    arm.tube([(O(k[0] + .02, k[1] + .02, k[2]), .024, .024), (O(*ARM_END), .022, .022)], 'upper', n=4, rect=True, caps=(False, True))       # thick main bar
    arm.tube([(O(k[0] + .03, k[1] + .06, k[2] - .02), .009, .009), (O(ARM_END[0], ARM_END[1] + .05, ARM_END[2] - .02), .009, .009)], 'spring', n=4, rect=True, caps=(False, True))
    FR.placement(R)


def paint(T):
    h = T('mesh', 'head'); h.grid(max(2, h.w // 3), max(2, h.h // 3), m=.6, hi=1.15)
    T('mic', 'body').hline(.15, .7, hi=1.15)
    T('arm', 'knuckle_c').ring(.5, .5, 1.5, .6)


prop('spaceship_cockpit_mic', build, paint, tex=(64, 64), budget=(60, 170),
     describe='boom microphone: fat horizontal mic with a rounded mesh head on a clamp ring, short stem up to a hexagonal elbow knuckle, thick upper arm with a spring rod reaching up and away',
     tags=['microphone', 'mic', 'boom', 'arm', 'podcast', 'streaming'], mount='surface')
