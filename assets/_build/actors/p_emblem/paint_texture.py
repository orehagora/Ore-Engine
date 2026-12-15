"""p_emblem paint (tools/_paint_actor.py): orange spikes lit in the middle, a white gem with a lit upper half."""
import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from _paint_actor import paint, px, rgb, hair_crop


def emblem(img, parts):
    for name, col in (('acc_emblem', '#e07010'), ('acc_emblem_gem', '#ececf2')):
        x, y, w, h = parts[name]['rect']
        yy, xx = np.mgrid[:h, :w].astype(float)
        v = 1.05 - .35 * (yy / h) - .15 * np.abs(xx / w * 2 - 1)
        img.paste(px(rgb(col) * np.clip(v, .5, 1.2)[..., None]), (x, y))
    return img


paint(os.path.dirname(os.path.abspath(__file__)), skin='#a8754f', hair='#3b2514', hair_style=hair_crop, extra=emblem)
