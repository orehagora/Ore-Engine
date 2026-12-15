# p_spiky: hair donor (body and bare head from _p_hair_donor.py; only the hair is modelled).
# BIG SPIKY ANIME HAIR (try 4, after the judge: "a thin flat fan, a crest from the side"): a full shell with a jagged
# fringe and 12 FAT 4-sided pyramid clumps with wide overlapping bases, of different sizes and directions: three fall
# forward over the brow, the crown ones go up and forward, the side ones out and up, and a full back.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _p_hair_donor import donor, cone, finish

K = donor('p_spiky')
K.hair(front=.74, side=.48, back=.24, fringe=.2, side_len=.07, back_len=.08, thick=.28, lift=.14, clump=2, jitter=.6,
       seed=3, color='#5a4636')
K.hair_lock(-22, .3, -6).hair_lock(26, .28, 8)
# (name, yaw, height, length, base radius, tip sweep x/y/z): yaw 0 front, 90 the character's left, 180 back
CLUMPS = [
    ('hair_spike_f1', -30, .92, .03, .058, (-.02, -.045, -.11)),   # fringe clumps hanging down over the brow
    ('hair_spike_f2', 8, .94, .035, .064, (.005, -.05, -.12)),
    ('hair_spike_f3', 42, .9, .03, .054, (.025, -.04, -.1)),
    ('hair_spike_t1', -5, .98, .12, .078, (0, -.04, .05)),         # crown: up and forward
    ('hair_spike_t2', 150, .95, .14, .078, (.01, .06, .045)),      # crown: up and back
    ('hair_spike_t3', -140, .93, .115, .072, (-.02, .06, .03)),
    ('hair_spike_l1', 72, .82, .125, .072, (.055, .01, .04)),      # sides: out and up
    ('hair_spike_r1', -76, .82, .13, .072, (-.055, .01, .04)),
    ('hair_spike_l2', 108, .6, .1, .066, (.05, .035, -.01)),       # low sides: out and back
    ('hair_spike_r2', -108, .6, .1, .066, (-.05, .035, -.01)),
    ('hair_spike_b1', 180, .74, .08, .078, (0, .05, .06)),         # a full back: up and back, down and back
    ('hair_spike_b2', 175, .5, .06, .068, (0, .04, -.07)),
]
for name, yaw, h, ln, r, sw in CLUMPS:
    cone(K, name, yaw, h, ln, r, sw, n=4, rings=(1, .55), inset=.02)
finish(K)
