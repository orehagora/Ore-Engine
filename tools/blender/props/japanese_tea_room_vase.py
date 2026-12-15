# Round-bellied vase with a blossom branch (front = -Y): six-sided lathe body with a narrow neck and flared lip, three
# thin twigs fanning out of the mouth, pink five-petal blossoms along them facing the room.
import sys, os, math; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _forest_rough import *

TWIGS = [[(0, 0, .25), (-.06, -.01, .40), (-.13, -.02, .52)], [(0, 0, .25), (.03, 0, .42), (.07, -.02, .60)], [(0, 0, .25), (.09, -.01, .36), (.18, -.03, .44)]]


def build(R):
    c = R.part('ceramic', '#6e6a5e')
    prof = [(.05, 0), (.088, .07), (.06, .17), (.03, .22), (.048, .265)]
    c.loft([ring((0, 0, h), r, r, 6, (0, 0, 1)) for r, h in prof], 'body', caps=('foot', False))
    w = R.part('wood', '#3a2418')
    for k, tw in enumerate(TWIGS):
        w.tube([(tw[0], .008, .008), (tw[2], .004, .004)], 'twig', n=3, caps=(False, True))
    b = R.part('blossom', '#f0a8bc')
    rnd = random.Random(4)
    for tw in TWIGS:
        for f in (.45, .75, 1.0):
            a, bb = (Vector(tw[1]), Vector(tw[2])) if f > .5 else (Vector(tw[0]), Vector(tw[1]))
            q = a.lerp(bb, f if f > .5 else f * 2) + Vector((rnd.uniform(-.015, .015), -.018, rnd.uniform(-.01, .01)))
            r = rnd.uniform(.022, .03)
            b.poly([(q.x + r * math.cos(t), q.y, q.z + r * math.sin(t)) for t in [2 * math.pi * i / 4 + .4 for i in range(4)]], 'petals', out=(0, -1, 0))


def paint(T):
    v = T('ceramic', 'body')
    v.hline(.42, .6, px=2); v.hline(.5, .75)                  # two glaze bands round the belly
    for i in range(6): v.dot((i + .5) / 6, .62, 1.6, .7)       # a row of painted dots
    T('blossom', 'petals').dot(.5, .5, 1.2, .75)


prop('japanese_tea_room_vase', build, paint, tex=(64, 64), budget=(40, 110),
     describe='round-bellied vase with a narrow neck and flared lip holding three thin twigs with pink blossoms',
     tags=['vase', 'flowers', 'blossom', 'branch', 'ikebana', 'japanese', 'tea room', 'decor', 'pot'], mount='surface')
made_for('japanese_tea_room_vase', 'japanese tea room streaming room')
