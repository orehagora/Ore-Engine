"""Repaint the p_glasses atlas with the existing packed UV layout."""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageColor

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
from ps1cloth import folds, leather, metal, on_canvas
from ps1face import paint_head, sync_mouth_frames

ROOT = Path(__file__).resolve().parent
SCALE = 4
SKIN = '#c8916c'
FRAME = '#2a2a2e'


def rgb(value):
    return np.array(ImageColor.getrgb(value), dtype=float)


def pixels(data):
    return Image.fromarray(np.uint8(np.clip(data, 0, 255)))


def coordinates(w, h):
    y, x = np.mgrid[:h*SCALE, :w*SCALE]
    return (x + .5) / SCALE, (y + .5) / SCALE


def soft(distance, width):
    return np.exp(-(distance / width) ** 2)


def material(fn, w, h, colour, **settings):
    tile = Image.new('RGB', (w*SCALE, h*SCALE))
    on_canvas(fn, 0, 0, w, h, colour, tile, big=SCALE, **settings)
    return np.asarray(tile, dtype=float)


def shirt_panel(w, h, colour, back):
    x, y = coordinates(w, h)
    u = (x / w - .5) * 2
    cloth = material(folds, w, h, colour, seed=44 if back else 38,
                     n=5, strength=.85, direction=76, spread=35, round_=.29, drop=.23)
    # The neck binding follows the sloping shoulders at the top of each panel.
    neck = (2.6 if back else 5.0) - (u / .54)**2 * 4
    shade = 1 - .33 * soft(y-neck, 1.1) + .10 * soft(y-neck-1.6, .8)
    shade -= .17 * soft(abs(u)-.91, .20) * soft(y-18, 10)
    shade -= .24 * soft(y-h+1.5, 1.1)
    if back:
        shade -= .12 * soft(u, .19) * soft(y-h*.45, h*.36)
    return pixels(cloth * shade[..., None])


def body_tile(part, w, h, colour):
    x, y = coordinates(w, h)
    if part == 'torso':
        tile = Image.new('RGB', (w*SCALE, h*SCALE))
        for back in (False, True):
            tile.paste(shirt_panel(w//2, h, colour, back), (back*w*SCALE//2, 0))
        return tile
    if part == 'hand_L':
        light = .70 + .32 * soft(x-10, 6.3) - .12 * soft(y, 2.5)
        for i, centre in enumerate((5.3, 8.9, 12.6, 16)):
            axis = centre - .09*(y-14)
            light += .10 * soft(x-axis, 1.3) * soft(y-14-i*.3, 1.9)
            light -= .24 * soft(x-axis+1.7, .56) * np.clip((y-15)/4, 0, 1)
            light += .08 * soft(x-axis, 1) * soft(y-23.8, 1.3)
        return pixels(rgb(SKIN) * light[..., None] ** [1, 1.25, 1.45])
    if part == 'foot_L':
        surface = material(leather, w, h, colour, seed=8, worn=.24)
        welt = 1-.45 * (y > h-2) + .18 * soft(y-h+2.5, .55)
        welt -= .16 * soft(x-15-.75*y, .7)
        # The side UV runs from the low toe at left to the high heel at right.
        toe = .22 * soft(x-8, 8) * soft(y-7, 1.5)
        quarter_edge = 25 + .53*(y-5)
        quarter = .12*soft(x-quarter_edge+1, 1) - .20*soft(x-quarter_edge, .65)
        welt += toe + quarter + .22 * soft(y-h+2.8, .58)
        return pixels(surface * welt[..., None])
    settings = {
        'hips': (31, 2, 70), 'thigh_L': (17, 5, 68), 'shin_L': (21, 4, 113),
        'uparm_L': (5, 3, 68), 'forearm_L': (9, 3, 115)
    }
    seed, count, angle = settings[part]
    cloth = material(folds, w, h, colour, seed=seed, direction=angle, n=count, strength=.92)
    shade = np.ones_like(x)
    if part == 'forearm_L':
        shade -= .25 * soft(y-h+2.0, .68)
    if part in ('thigh_L', 'shin_L'):
        shade -= .16 * soft(x-w*.24, .56)
    return pixels(cloth * shade[..., None])


def paint():
    layout = json.loads((ROOT/'islands.json').read_text())
    islands = {e['part']: e for e in layout['islands'] if not e['shares']}
    base = Image.open(ROOT/'texture_base.png').convert('RGB')
    canvas = base.resize(tuple(v*SCALE for v in base.size), Image.NEAREST)
    boxes = []
    for part, entry in islands.items():
        if part in ('head', 'ears', 'neck', 'mouth', 'hair', 'glasses'):
            continue
        x, y, w, h = entry['rect']
        tile = body_tile(part, w, h, entry['color'])
        canvas.paste(tile, (x*SCALE, y*SCALE))
        boxes.append((x, y, w, h))
    # Filter each packed region in isolation so adjacent materials cannot bleed.
    img = base.copy()
    for x, y, w, h in boxes:
        box = (x*SCALE, y*SCALE, (x+w)*SCALE, (y+h)*SCALE)
        img.paste(canvas.crop(box).resize((w,h), Image.LANCZOS), (x,y))
    img = img.quantize(colors=256, dither=Image.NONE).convert('RGB')
    img = paint_head(ROOT, img, skin=SKIN, iris='#58402d', hair='#4a3626',
                     brow_tilt=0.0, smile=.04, contrast=1.24, brow_weight=1.04,
                     eye_open=.94, lash=.75, blush=.05, hairline=.12, fringe=2)
    # Two shallow forehead creases, positioned between hairline and brow.
    hx, hy, hw, hh = islands['head']['rect']
    marks = islands['head']['face_marks']
    bx, by = marks['brow']
    face_box = (hx, hy, hx+hw, hy+hh)
    face = np.asarray(img.crop(face_box), dtype=float)
    yy, xx = np.mgrid[hy:hy+hh, hx:hx+hw]
    relief = np.ones_like(xx, dtype=float)
    for offset, span, depth in ((9, 12, .115), (14, 10, .075)):
        axis = by-offset-.017*(xx-bx)**2+.35*np.sin((xx-bx)*.34)
        fade = np.exp(-((xx-bx)/span)**4)
        relief += fade * (.032*soft(yy-axis-1, .8)-depth*soft(yy-axis, .85))
    img.paste(pixels(face * relief[..., None]), (hx,hy))
    # A soft helix and recessed concha inside the side-projected ear.
    ex, ey, ew, eh = islands['ears']['rect']
    yy, xx = np.mgrid[:eh, :ew]
    u, v = (xx-ew*.49)/(ew*.31), (yy-eh*.47)/(eh*.39)
    radius = np.sqrt((u+.17*v)**2 + v**2)
    ear_light = 1+.105*soft(radius-.85,.20)-.24*soft(radius,.66)
    ear_light += .07*soft(u+.18,.22)*soft(v-.15,.44)
    ear = np.asarray(img.crop((ex,ey,ex+ew,ey+eh)), dtype=float)
    img.paste(pixels(ear * ear_light[...,None]), (ex,ey))
    # Extract just the central reflection of the metal base; uniform along the frame.
    x, y, w, h = islands['glasses']['rect']
    profile = np.asarray(metal(h, w, FRAME, streak=.5)).mean(axis=(0,2))
    streak = np.clip((profile-profile.mean()) / np.ptp(profile), 0, 1) * 8
    rows = np.rint(rgb(FRAME) + streak[:,None])
    img.paste(pixels(np.repeat(rows[:,None,:], w, axis=1)), (x,y))
    for entry in islands.values():
        if entry['uv'] == 'tube':
            x, y, w, h = entry['rect']
            img.paste(img.crop((x,y,x+1,y+h)), (x+w-1,y))
    sync_mouth_frames(ROOT, img).save(ROOT/'texture.png')


if __name__ == '__main__':
    paint()
