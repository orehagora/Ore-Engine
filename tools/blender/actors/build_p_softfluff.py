# p_softfluff: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled), 5 Dec 2026.
# SOFT FLUFFY LAYERED SHORT HAIR (references library/refs/owner_pvstelblu.png, three views owner_pvstelblu_ps1.png):
# a rounded dome about 1.5 face-widths wide with a full rounded back; broad flat wedge tufts LIE ALONG it in three
# layers and point DOWN (and a little back at the sides), only their short tips breaking the outline; the fringe is
# broad overlapping wedges down to the eyes - one between the eyes, the rest above or outside them.
# Try 2 (try 1 judged hair 72: tufts leaving the head sideways read as a spiky starburst): no tuft points outwards.
# Part names follow p_bigspiky's (hair_scalp, hair_spike_00..10, hair_fringe_9/26/42/71) because the preset's
# background jobs name those parts; here a "spike" part is a group of wedges.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, finish
from mathutils import Vector

K = donor('p_softfluff')
# try 2b: thick .24 gave a narrow helmet and let the rounder anime head's skull show through; .4 gives the dome width
# try 3: thick .55 for a dome about 1.5 face widths (.4 measured about 1.25 and read as a bowl)
K.hair(front=.63, side=.28, back=.05, fringe=.1, side_len=.08, back_len=.08, thick=.55, lift=.1, clump=1, jitter=.3,
       seed=5, color='#c8eef2')
C = tuple(K._hp['c'])


def part(name):
    return K.part(name, 'hair', C, uv='tube', color=K.parts['hair'].color, share='hair')


def wedge(p, yaw, h0, h1, width, swing=0.0, lift=.026):
    """A broad flat wedge lying on the hair from (yaw, h0) down to h1 (0 chin .. 1 crown), its tip swung `swing`
    degrees round the head; it stands off the shell a little more towards the tip, so only the tip breaks the
    outline. A flat four-sided tube whose width lies along the head's surface (up = the outward normal), 12
    triangles. (Try 2a used the kit's lock(): its facets came out dark, flipped, at the judging distance.)"""
    pts = [Vector(K.hair_point(yaw + swing * k, h0 - (h0 - h1) * k, -.004 + lift * k)) for k in (0, .45, 1)]
    up = (pts[1] - Vector(C)).normalized()
    w = width / 2
    p.tube([(tuple(pts[0]), w, w * .22), (tuple(pts[1]), w * .85, w * .2), (tuple(pts[2]), 0, 0)],
           n=4, up=tuple(up), caps=(False, False))


# (yaw, from height, to height, width, swing[, lift]) per wedge; try 3: eight tips lift 3-4 cm off the shell (crown,
# cheeks, over the ears, nape) so the outline is ragged, not a bowl; three layers, grouped two to three per part
GROUPS = [
    [(0, 1.0, .8, .07, 0), (45, 1.0, .78, .07, 10, .035), (-45, 1.0, .78, .07, -10, .03)],          # crown layer, falling forward and out
    [(100, .99, .8, .07, 15), (-100, .99, .8, .07, -15), (160, .99, .76, .075, 0, .035)],
    [(-160, .99, .78, .075, 0)],
    [(70, .88, .6, .065, 12), (-70, .88, .6, .065, -12)],                              # middle layer over the temples
    [(105, .86, .55, .065, 14), (-105, .86, .55, .065, -14)],                          # middle layer over the ears
    [(140, .86, .5, .07, 10), (-140, .86, .5, .07, -10), (180, .86, .48, .075, 0)],    # middle layer at the back
    [(58, .66, .36, .05, -6, .03), (-58, .66, .36, .05, 6, .03)],                                  # beside the cheeks, curving in
    [(95, .62, .28, .065, 8, .04), (-95, .62, .28, .065, -8, .04)],                               # over the ears, down past them
    [(130, .62, .3, .06, 6), (-130, .62, .3, .06, -6)],                                # lower back
    [(165, .6, .22, .06, 0, .035), (-165, .6, .22, .06, 0, .03)],                                 # nape
    [(30, .95, .72, .065, 6), (-30, .95, .72, .065, -6)],                              # front of the crown, over the fringe roots
]
for i, g in enumerate(GROUPS):
    p = part('hair_spike_%02d' % i)
    for t in g:
        wedge(p, *t)

# the fringe: broad overlapping wedges to eye level, eyes at about +-20 degrees and height .45-.5
wedge(part('hair_fringe_42'), 0, .84, .44, .055, -3)         # the one between the eyes, to eye level
wedge(part('hair_fringe_9'), 17, .86, .53, .085, 7)         # over the left brow, down to the top of the eye
wedge(part('hair_fringe_26'), -17, .86, .53, .085, -7)      # over the right brow
p = part('hair_fringe_71')
wedge(p, 38, .82, .44, .075, 7, .02); wedge(p, -38, .82, .44, .075, -7, .02)   # outside both eyes, down the temples
finish(K)
