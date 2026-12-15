# Retro arcade room: checker trim strip for a wall, 2 m long and 14 cm tall, two rows of small squares, 2 cm deep
# (front and top faces only). Tint it pale; the dark squares are painted.
#   blender -b --factory-startup --python tools\blender\props\retro_arcade_checker_strip.py
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from _room_common import *


def build(R):
    t = R.part('tile', '#d8d8e0')
    t.box((-1, -.02, 0), (1, 0, .14), 'strip', faces='ft')


def paint(T):
    c = T('tile', 'strip').col('f')
    for i in range(28):
        for j in range(2):
            if (i + j) % 2: c.rect(i / 28, j / 2, (i + 1) / 28, (j + 1) / 2, .3)


prop('retro_arcade_checker_strip', build, paint, tex=(128, 16), budget=(2, 12),
     describe='wall trim strip, long thin band of two rows of small chequer squares',
     tags=['trim', 'checker', 'chequer', 'strip', 'wall', 'arcade', 'diner'], mount='wall')
