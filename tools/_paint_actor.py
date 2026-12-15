"""Shared painter for the plain library bodies and part donors built 26 Nov 2026 (s_tee_m, s_tee_f, s_rollneck and the
p_* donors of that day). Each build folder's paint_texture.py calls paint(); the kit's own ps1cloth / ps1face do the
work (cloth folds as the base coat of every garment, paint_head for face, mouth frames, neck and hair), then the hair
gets one of the value-only styles below (so a tint can recolour it without hue shifts), then the caller's extras.
python <build folder>/paint_texture.py  ->  texture.png in that folder."""
import json, os, sys
sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import numpy as np
from PIL import Image, ImageColor
from ps1cloth import folds, leather, on_canvas
from ps1face import paint_head, sync_mouth_frames

S = 4


def px(a):
    return Image.fromarray(np.uint8(np.clip(np.rint(a), 0, 255)))


def rgb(c):
    return np.array(ImageColor.getrgb(c), float)


def garment(name, w, h, colour, rib_top=0, rib_bottom=0):
    """A garment island: ps1cloth folds, a darker collar/hem band, rib lines on knitted bands (rows in island px)."""
    tile = Image.new('RGB', (w * S, h * S))
    y, x = np.mgrid[:h * S, :w * S] / S
    if name == 'torso':
        for start, width, seed in [(0, w // 2, 31), (w // 2, w - w // 2, 18)]:
            on_canvas(folds, start, 0, width, h, colour, tile, n=4, seed=seed, direction=80, spread=30, strength=.6, drop=.3)
        centre = np.where(x < w // 2, w / 4, 3 * w / 4)
        collar = np.where(x < w // 2, 4.5, 3.5) - .012 * (x - centre) ** 2
        shade = np.where(y < collar, .66, 1.) + .14 * np.exp(-((y - collar - .6) / .55) ** 2)
        shade *= 1 - .12 * np.exp(-((y - h) / 2) ** 2)  # the hem in shadow
    elif name.startswith('foot'):
        on_canvas(leather, 0, 0, w, h, colour, tile, seed=19)
        shade = np.where(y > h - 2.5, .55, 1.) + .2 * np.exp(-((y - h + 2.8) / .5) ** 2)
    else:
        on_canvas(folds, 0, 0, w, h, colour, tile, seed=hash(name) % 50, n=3, direction=65, spread=25, strength=.75)
        shade = np.ones_like(x)
        if name.startswith('sleeve'):  # a hem rolled at the open end, shadow under the armpit side
            shade *= 1 - .3 * np.exp(-((y - h + 1.2) / 1.1) ** 2)
            shade *= 1 - .2 * np.abs(np.cos(np.pi * x / w))
        if name == 'hips':
            shade *= 1 - .2 * np.exp(-(y / 4) ** 2)
    if rib_top or rib_bottom:  # knitted ribbing: fine vertical ridges on the band rows
        band = (y < rib_top) | (y >= h - rib_bottom)
        shade = np.where(band, shade * (.76 + .34 * (np.sin(x * np.pi / 1.5) > 0)), shade)  # ribs 3 px apart: 2 px apart vanished in the bust shot
    return px(np.asarray(tile) * shade[..., None])


def hand(w, h, skin):
    y, x = np.mgrid[:h * S, :w * S] / S
    v = .76 + .25 * np.exp(-((x - w * .55) / (w * .4)) ** 2) - .1 * (y / h) ** 2
    for f in (.33, .55, .78):
        t = w * f - .055 * (y - h * .55)
        v -= .36 * np.exp(-((x - t) / .6) ** 2) * np.clip((y - h * .55) / 4, 0, 1)
    return px(rgb(skin) * v[..., None] ** np.array([1, 1.3, 1.6]))


def skin_tube(w, h, skin):
    """A bare arm or leg: round shading across, a little darker at the far end."""
    y, x = np.mgrid[:h, :w].astype(float)
    u = np.abs(x / max(w - 1, 1) * 2 - 1)
    v = (.8 + .25 * (1 - u) ** .7 - .25 * u ** 3) * (1 - .1 * y / h)
    return px(rgb(skin) * v[..., None] ** np.array([1, 1.25, 1.45]))


# ---- hair styles: value only (luminance shaped, then times the hair colour) ----------------------------------------
def _value(tile):
    return np.asarray(tile.convert('L'), float) / 255


def hair_strands(tile, hair, waves=0, seed=3, light=1.0):
    """Long locks: dark grooves and lit ridges running down; waves > 0 bends them in an S every 1/waves of the height
    and adds a band of light on each wave crest (wavy hair)."""
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    v = .62 + .25 * _value(tile)
    bend = 2.2 * np.sin(y / h * np.pi * 2 * waves) if waves else 0
    for _ in range(int(w / 2.2)):
        c = rng.uniform(0, w); wd = rng.uniform(.5, 1.2); a = rng.uniform(.12, .3)
        d = (x - c - bend + w / 2) % w - w / 2
        v += a * np.exp(-(d / wd) ** 2) - a * .9 * np.exp(-((d - 1.4 * wd) / (wd * .7)) ** 2)
    if waves:  # light on each crest of the wave, shadow in each trough
        ph = np.sin(y / h * np.pi * 2 * waves + x / w * 2.5)
        v += .22 * np.clip(ph, 0, 1) ** 2 - .2 * np.clip(-ph, 0, 1) ** 2
    v *= (1.12 - .35 * (y / h) ** 1.5) * light
    return px(rgb(hair) * np.clip(v, .22, 1.6)[..., None])


def hair_lumps(tile, hair, n=60, seed=5, size=(2.5, 5.5)):
    """Chunky lumps (an afro): round blobs lit from above-left with a dark rim, packed over the island."""
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    v = np.full((h, w), .55)
    for _ in range(n):
        cx, cy, r = rng.uniform(0, w), rng.uniform(0, h), rng.uniform(*size)
        dx = (x - cx + w / 2) % w - w / 2; dy = y - cy
        d = np.sqrt(dx ** 2 + dy ** 2) / r
        lump = np.clip(1 - d, 0, 1)
        v = np.where(d < 1, .5 + .55 * lump ** .6 - .25 * np.clip((dx + dy) / r, -1, 1) * lump, v)
        v -= .25 * np.exp(-((d - 1) / .18) ** 2)  # the crease between lumps
    v *= 1.05 - .3 * (y / h)
    return px(rgb(hair) * np.clip(v, .18, 1.5)[..., None])


def hair_spikes(tile, hair, seed=7):
    """Long flat spikes: a lit plane down the middle of each spike's strip, dark edges, few long streaks."""
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    u = x / w
    v = .7 + .3 * np.cos(2 * np.pi * (u - .5)) * .5
    for _ in range(int(w / 3)):
        c = rng.uniform(0, w); a = rng.uniform(.1, .25)
        d = (x - c + w / 2) % w - w / 2
        v += a * np.exp(-(d / .8) ** 2) * np.clip(1 - y / h * rng.uniform(.3, 1), 0, 1)
    v *= 1.1 - .3 * (y / h)
    return px(rgb(hair) * np.clip(v, .25, 1.6)[..., None])


def hair_crop(tile, hair, seed=4):
    """Close-cropped hair: fine speckle, darker at the edges and lower rows (a short buzz)."""
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    v = .8 + .18 * rng.standard_normal((h, w)) * .5 + .12 * np.cos(2 * np.pi * (x / w - .5))
    v *= 1.08 - .35 * (y / h) ** 1.3
    return px(rgb(hair) * np.clip(v, .3, 1.5)[..., None])


def paint(model_dir, skin, hair, iris='#4a3a2a', face=None, hair_style=None, extra=None, ribs=None, bare=()):
    """face: keywords for ps1face.face(); hair_style(tile, hair) -> tile for every unshared hair* island; extra(img,
    parts) -> img for the caller's own marks; ribs: {part: (top rows, bottom rows)}; bare: parts painted as skin."""
    lay = json.load(open(os.path.join(model_dir, 'islands.json')))
    parts = {i['part']: i for i in lay['islands'] if not i['shares']}
    base = Image.open(os.path.join(model_dir, 'texture_base.png')).convert('RGB')
    img = base.copy()
    for name, info in parts.items():
        if name in ('head', 'mouth', 'neck') or name.startswith('hair') or name in ('ears',):
            continue
        x, y, w, h = info['rect']
        if name.startswith('hand'):
            tile = hand(w, h, skin).resize((w, h), Image.LANCZOS)
        elif name in bare:
            tile = skin_tube(w, h, skin)
        elif name.startswith(('acc_', 'hat', 'mic', 'glasses', 'emblem')):
            continue  # the caller paints its own parts in extra()
        else:
            tile = garment(name, w, h, info['color'], *(ribs or {}).get(name, (0, 0))).resize((w, h), Image.LANCZOS)
        if info['uv'] == 'tube':
            tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        img.paste(tile, (x, y))
    kw = dict(contrast=1.05, brow_tilt=0, brow_weight=1.1, smile=.3, grin=0, lash=.9, hairline=0, fringe=0)
    kw.update(face or {})
    img = paint_head(model_dir, img, skin=skin, iris=iris, hair=hair, **kw)
    if hair_style:
        for name, info in parts.items():
            if name.startswith('hair'):
                x, y, w, h = info['rect']
                tile = hair_style(img.crop((x, y, x + w, y + h)), hair)
                tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
                img.paste(tile, (x, y))
    if extra:
        img = extra(img, parts)
    img = sync_mouth_frames(model_dir, img)
    img.save(os.path.join(model_dir, 'texture.png'))
    return img


def hair_broad(tile, hair, seed=6):
    """Broad light and shade per lump or spike (no small blobs): the middle column of each tube lit, its sides and its
    far rows in shade, a few soft strand lines."""
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    u = np.abs(x / max(w - 1, 1) * 2 - 1)
    v = .5 + .45 * (1 - u) ** 1.4 - .22 * (y / h)
    for _ in range(int(w / 4)):
        c = rng.uniform(0, w)
        v += .06 * np.exp(-(((x - c + w / 2) % w - w / 2) / 1.2) ** 2)
    return px(rgb(hair) * np.clip(v, .22, 1.3)[..., None])


def blade_shade(tile, hair, seed=8):
    """Flat blades (try 2 of p_bigspiky): a lit face down the middle of each blade, the sides (undersides) and the root
    end in shade, so pale blades separate from each other instead of reading as one white mass."""
    w, h = tile.size
    rng = np.random.default_rng(seed)
    y, x = np.mgrid[:h, :w].astype(float)
    u = np.abs(x / max(w - 1, 1) * 2 - 1)
    v = .5 + .5 * (1 - u) ** 1.2
    v *= .78 + .3 * (1 - y / h)                     # the top rows (tips of upward blades) light, the lower rows dark
    for _ in range(int(w / 5)):
        c = rng.uniform(0, w)
        v -= .08 * np.exp(-(((x - c + w / 2) % w - w / 2) / .8) ** 2)
    return px(rgb(hair) * np.clip(v, .3, 1.15)[..., None])
