# Metal bleachers segment, tiling 4 m along X: an open steel frame (two side frames of a raking stringer, uprights and a
# foot rail, inside the segment) carrying four tiers of plank seat benches with a footboard in front of each, and a back
# guard rail. Seats, footboards and rails run the full length with open ends.
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _env_common import *
P = EProp('bleachers_metal', 'level_piece', tex=(64, 64), budget=(90, 240))
L = 2.0; TD, TH = .75, .42      # tier depth and rise
s = P.part('seat', 'planks', '#c8ccd0', island=(50, 30), n=2, dir='h', nails=False)
f = P.part('footboard', 'planks', '#9aa0a6', island=(50, 30), n=2, dir='h', nails=False)
for k in range(4):
    y = -1.4 + k * TD; z = .45 + k * TH
    pbox(s, (-L, y + .3, z), (L, y + .62, z + .05), skip='lr')
    pbox(f, (-L, y - .05, z - .25), (L, y + .28, z - .21), skip='lr')
m = P.part('frame', 'metal', '#5a5e62', island=(30, 50), streak=.2)
for x in (-1.3, 1.3):
    beam(m, (x, -1.5, 0), (x, 1.75, 1.85), .08, .1)
    for k in range(4):
        y = -1.4 + k * TD + .45; beam(m, (x, y, 0), (x, y, .45 + k * TH), .07, .07, caps=(False, True))
    beam(m, (x, 1.7, 0), (x, 1.7, 2.9), .07, .07)
for z in (2.4, 2.9): tube(m, [((-L, 1.7, z), .03), ((L, 1.7, z), .03)], n=4, up=(0, 1, 0))
P.finish(describe='metal bleachers segment, open steel frame with raking stringers and uprights carrying four tiers of plank seat benches, a footboard in front of each, back guard rail',
         tags=['bleachers', 'stands', 'seating', 'grandstand', 'stadium', 'sports', 'arena', 'spectators', 'tiling'], solid=None, tile=4.0,
         made_for='sports pitches, arenas and race tracks: repeat along X for a long stand')
