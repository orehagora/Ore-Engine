"""p_goatee paint, try 2 (judge 62): LARGE yellow eyes (each about a quarter of the face wide) with a dark ring and
outline, heavy angled brows right on top of them, a clear dark chinstrap band along the jaw, a small goatee tuft and a
thin moustache, warm brown skin (tools/_paint_actor.py + _paint_face_marks.py)."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
from _paint_face_marks import big_eyes, beard_line, brows


def marks(img, parts):
    h = parts['head']
    img = big_eyes(img, h, rx=6.8, ry=6.0, apart=1.2, flat=True, rim=1.25, lid=1.4)  # try 3: a quarter of the face wide, nearly round, flat graphic paint
    img = brows(img, h, lift=8.0, thick=2.2, tilt=3.0)  # thick wedges angled down to the nose, touching the eyes' tops
    return beard_line(img, h, width=2.6, goatee=(1.8, 4.5), inset=1.2, alpha=.95)


paint(os.path.dirname(os.path.abspath(__file__)), skin='#a8754f', hair='#3b2514', iris='#e8b818',
      face=dict(smile=0, brow_tilt=.8, brow_weight=.6, lash=1.0, eye_open=1.0, contrast=1.05), hair_style=hair_crop, extra=marks)
