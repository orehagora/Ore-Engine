"""p_lightstubble paint (tools/_paint_actor.py + _paint_face_marks.py): medium-tan skin, light stubble on chin, jaw and
upper lip (a soft band and chin patch at low strength), calm dark eyes, straight brows."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
from _paint_face_marks import beard_line


def stubble(img, parts):
    return beard_line(img, parts['head'], colour='#3a2a22', width=3.5, goatee=(4.0, 7.0), inset=1.0, alpha=.38)


paint(os.path.dirname(os.path.abspath(__file__)), skin='#c99573', hair='#2a1a1e', iris='#3a2418',
      face=dict(smile=0, brow_tilt=.3, brow_weight=1.5, lash=1.3, eye_open=.85), hair_style=hair_crop, extra=stubble)
