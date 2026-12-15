"""p_earphones paint (tools/_paint_actor.py): white buds and cords, a little shade on the far side."""
import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from _paint_actor import paint, px, rgb, hair_crop


def white(img, parts):
    for name in ('acc_buds', 'acc_cord'):
        x, y, w, h = parts[name]['rect']
        u = np.abs(np.mgrid[:h, :w][1] / max(w - 1, 1) * 2 - 1)
        img.paste(px(rgb('#ececee') * (1 - .3 * u ** 2)[..., None]), (x, y))
    return img


paint(os.path.dirname(os.path.abspath(__file__)), skin='#c8916c', hair='#3a2a1e', hair_style=hair_crop, extra=white)
