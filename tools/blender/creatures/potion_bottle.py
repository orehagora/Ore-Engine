# Potion bottle: a round-bellied flask with a flat base, the lower two thirds full of liquid, glass shoulders rising
# into a long narrow neck with a lip, a cork plug and a highlight down the glass.
import sys, os; sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'props'))
from _rebuild_common import *
P = RProp('potion_bottle', 'pickup', tex=(64, 64), budget=(90, 170))
N = 8
li = P.part('liquid', Sheet(grad=-.2, noise=.06, round_=.3).rect(.56, .3, .64, .9, .35).rect(0, .9, 1, 1, .25), '#d0283c', island=(40, 22))
lathe(li, [(0, .07), (.03, .106), (.095, .115), (.125, .108)], n=N, cap0=(.3, .3, .7, .7))
gl = P.part('glass', Sheet(grad=.2, noise=.05, round_=.2).rect(.56, .1, .64, .9, .4).rect(0, .82, 1, .92, .2), '#b8e8f0', island=(30, 30))
lathe(gl, [(.125, .108), (.155, .09), (.19, .04), (.255, .03), (.262, .042), (.272, .038)], n=N)
ck = P.part('cork', Sheet(grad=.3, noise=.2), '#a87a4a', island=(12, 10))
lathe(ck, [(.24, .03), (.3, .03)], n=N, cap1=FULL)
P.finish(describe='potion bottle, round-bellied flask with a flat base, lower two thirds full of liquid, glass shoulders into a long narrow neck with a lip, cork plug',
         tags=['potion', 'bottle', 'flask', 'elixir', 'health potion', 'mana', 'magic', 'heal', 'collectible'], solid=None, made_for='any game: a healing or magic potion', rig='rigid_parts')
