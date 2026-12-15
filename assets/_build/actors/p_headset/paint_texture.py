"""p_headset paint (tools/_paint_actor.py): white plastic band and cups, shaded with a lit middle and dark edges."""
import os, sys
sys.path.insert(0, r'tools')
import numpy as np
from _paint_actor import paint, px, rgb, hair_crop


def plastic(img, parts):
    for name in ('hat', 'hat_cups'):
        x, y, w, h = parts[name]['rect']
        yy, xx = np.mgrid[:h, :w].astype(float)
        u = np.abs(xx / (w - 1) * 2 - 1)
        v = .95 - .35 * u ** 2
        if name == 'hat_cups':  # rows: head ring, body, bevel, plate: the bevel row lit, a dark seam before the plate
            r = yy / h
            v = v * np.where(r > .72, 1.05, 1.0) - .25 * np.exp(-((r - .7) / .05) ** 2) + .12 * np.exp(-((r - .5) / .08) ** 2)
        else:
            v -= .25 * np.exp(-((u - 1) / .15) ** 2)
        img.paste(px(rgb('#d8d8dc') * np.clip(v, .3, 1.1)[..., None]), (x, y))
    return img


paint(os.path.dirname(os.path.abspath(__file__)), skin='#c8916c', hair='#3a2a1e', hair_style=hair_crop, extra=plastic)
