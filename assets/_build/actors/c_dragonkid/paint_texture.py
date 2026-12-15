"""Paint c_dragonkid (cute dragon kid) in the exported UV layout: a soft green felt dragon onesie with cream belly,
cuffs, horns, spikes, claws and sleepy eye discs; a round child's face with big brown eyes, blush and an open smile;
a choppy dark brown fringe. python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)
Colours are the picture's measured colours darkened for Ore's actor shading (Ore shows paint about 1.45x brighter):
saturated green by DARK_G, the pale cream and skin less (DARK_P) so they do not go grey."""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import ps1face

ROOT = Path(__file__).resolve().parent
S = 4
# measured off the picture: green #7a9a72 (lit top #9ab892), cream #d8c7a6, skin #ddad8d, hair #3d2f27
DARK_G, DARK_P = 1 / 1.45, 1 / 1.22
def scale(c, k): return '#%02x%02x%02x' % tuple(int(min(255, v * k)) for v in ImageColor.getrgb(c))
GREEN, CREAM, SKIN, HAIR = scale('#7a9a72', DARK_G * 1.1), scale('#d8c7a6', DARK_P * .8), scale('#ddad8d', DARK_P), scale('#3d2f27', .85)
IRIS = '#4a2e1c'


def rgb(c): return np.array(ImageColor.getrgb(c), float)
def tint(c, light): return rgb(c) * np.maximum(light, .1)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(base, col, m): return base + (col - base) * np.asarray(m)[..., None]


def felt(x, y, u, v, colour, seed=1, top=.18, around=True):
    """Soft felt: lit from above, rounded across a tube, with a faint blocky mottle like the picture's."""
    rng = np.random.RandomState(seed)
    light = .92 + top * (.5 - v)
    if around: light += .14 * (np.sin(np.pi * u) ** 2 - .5)
    blk = rng.uniform(-1, 1, (int(y.shape[0] / S / 2) + 2, int(x.shape[1] / S / 2) + 2))
    light += .035 * blk[(y / 2).astype(int), (x / 2).astype(int)]
    return tint(colour, light)


def paint(name, w, h):
    y, x = (np.indices((h * S, w * S)) + .5) / S
    u, v = x / w, y / h
    if name in ('torso',):  # left half front, right half back: soft folds under the arms
        uu = np.where(u < .5, u * 2, (u - .5) * 2)
        return felt(x, y, uu, v, GREEN, 2) * (1 - .12 * fade((abs(uu - .5) - .38) / .1))[..., None]
    if name == 'hood':  # front half: a darker inner rim round the face opening and two nostril marks on the snout brow
        uu = np.where(u < .5, u * 2, (u - .5) * 2)
        col = felt(x, y, uu, v, GREEN, 3, top=.35, around=False)
        col *= (1 - .12 * fade((abs(uu - .5) - .36) / .12))[..., None]
        front = u < .5
        # nostrils: hood x from -.24 to .24, z .975 (row 0) to .61; two slanted dashes at x +-.055, z .845
        for sx in (-1, 1):
            cu, cv = (.5 + sx * .055 / .48), (.975 - .845) / .365
            d = ((uu - cu) / .05) ** 2 + ((v - cv - .02 * sx * (uu - cu) / .05) / .022) ** 2
            mk = fade((1 - d) / .4) * front
            col = mix(col, rgb('#1f2a1d'), mk * .9)
        return col
    if name == 'dragon_eyes':  # two cream discs side by side, each with a dark sleepy lid curve below its middle
        col = tint(CREAM, 1.02 + .1 * (.5 - v))
        for cu in (.22, .78):
            du = (u - cu) / .2
            arc = .5 + .22 * (1 - du ** 2)
            ln = fade((.09 - abs(v - arc)) / .05) * (abs(du) < .85)
            col = mix(col, rgb('#2a1e18'), ln * .95)
        return col
    if name in ('horns', 'crest', 'back_spikes', 'tail_spikes', 'claws_L'):  # cream, shaded darker toward the root
        return tint(CREAM, .9 + .22 * (1 - v) + .08 * np.sin(np.pi * u))
    if name == 'belly':
        return tint(CREAM, .98 + .1 * (.5 - v) - .08 * ((u - .5) * 2) ** 2)
    if name == 'cuff_L':
        return tint(CREAM, .88 + .18 * np.sin(np.pi * u) ** 2 - .1 * v)
    if name in ('hips', 'hood_rim', 'uparm_L', 'forearm_L', 'thigh_L', 'shin_L', 'tail'):
        return felt(x, y, u, v, GREEN, len(name) * 7)
    if name == 'foot_L':  # side view: a darker sole band
        col = felt(x, y, u, v, GREEN, 5, around=False)
        return col * (1 - .25 * fade((v - .78) / .08))[..., None]
    if name in ('hand_L', 'neck'):
        return tint(SKIN, (.92 + .12 * np.sin(np.pi * u) - .1 * v) * (.86 if name == 'hand_L' else 1))
    raise ValueError(name)


def up4(a): return np.asarray(Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((a.shape[1] * S, a.shape[0] * S), Image.BICUBIC))
def down4(im, w, h): return np.asarray(im.resize((w, h), Image.LANCZOS), float)


def paint_eyes(face, boxes):
    """Big tall dark-brown oval eyes (no white ring, no hazel iris): a slightly lighter lower half, one white highlight,
    a thin dark upper lid line."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    for x, y, w, h in boxes:
        X, Y, W_, H_ = x * S, y * S, w * S, h * S
        d.ellipse([X, Y, X + W_, Y + H_], fill=(30, 17, 11))
        d.ellipse([X + 3, Y + 4, X + W_ - 3, Y + H_ - 3], fill=(62, 36, 20))
        d.ellipse([X + W_ * .2, Y + H_ * .55, X + W_ * .8, Y + H_ * .92], fill=(98, 58, 30))
        d.ellipse([X + W_ * .18, Y + H_ * .12, X + W_ * .56, Y + H_ * .42], fill=(255, 255, 255))
        d.arc([X - 3, Y - 1, X + W_ + 3, Y + H_ * .8], 205, 335, fill=(22, 12, 8), width=4)
    out = down4(im, hw, hh); m = np.zeros((hh, hw))
    for x, y, w, h in boxes: m[max(0, y - 2):y + h + 2, max(0, x - 2):x + w + 2] = 1
    return mix(face, out, m)


def smile(face, mx, top, k):
    """A big open smile (about 20% of the face's width) with a tongue, inside the mouth rectangle: k 0 = rest, 1 = talking, 2 = wide."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    X, Y = mx * S, (top + .8) * S; w = (6.4 + .5 * k) * S; h = (4.2 + 1.6 * k) * S
    d.chord([X - w, Y - h, X + w, Y + h], 0, 180, fill=(74, 22, 24), outline=(46, 18, 14), width=3)
    d.ellipse([X - w * .5, Y + h * .4, X + w * .5, Y + h * 1.05], fill=(218, 104, 106))
    out = down4(im, hw, hh); m = np.zeros((hh, hw)); m[int(top):int(top + 9), int(mx - 9):int(mx + 10)] = 1
    return mix(face, out, m)


def main():
    spec = json.loads((ROOT / 'islands.json').read_text())
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    isl = {e['part']: e for e in spec['islands']}
    img = ps1face.paint_head(str(ROOT), base.copy(), skin=SKIN, iris=IRIS, hair=HAIR, smile=1, grin=1, blush=.6, hairline=0,
                             fringe=0, eye_open=1.1, sclera='#fbf8f2', socket_depth=0)
    hx, hy, hw, hh = isl['head']['rect']; fm = isl['head']['face_marks']
    face = np.asarray(img.crop((hx, hy, hx + hw, hy + hh)), float)
    # no skin brighter than the skin colour: the kit's anime face paint lights cheekbones + nose bridge up to 1.4x the skin in one band
    # under the eyes, and Ore's light on those upward-facing rows turns it into a pale streak across the face (not seen unlit in Blender)
    _sl = np.array(ImageColor.getrgb(SKIN), float) @ [.299, .587, .114]
    face = face * np.minimum(1, _sl / np.maximum(face @ [.299, .587, .114], 1))[..., None]
    # clear the kit's eyes, brows and mouth to plain skin (sampled under the eyes), then draw the cartoon face
    el, er = fm['eye_on_image_left'], fm['eye_on_image_right']
    sk = face[el[1] + el[3] + 3, el[0] + 2].copy()
    face[el[1] - 6:el[1] + el[3] + 2, el[0] - 3:er[0] + er[2] + 3] = sk
    tx, ty, tw, th = [int(q) for q in isl['head']['mouth_target']]; tx -= hx; ty -= hy
    face[ty - 1:ty + th + 1, tx - 2:tx + tw + 2] = sk
    yy, xx = np.indices((hh, hw)) + .5
    # soft shading: darker toward the jaw sides and under the hood's brow
    face *= (1 - .1 * fade((abs(xx - hw / 2) / (hw / 2) - .55) / .4) - .12 * fade((el[1] - 4 - yy) / 8))[..., None]
    # blush ovals under the outer eyes
    for cx in (hw / 2 - hw * .25, hw / 2 + hw * .25):
        b = np.exp(-((xx - cx) / 5) ** 2 - ((yy - (el[1] + el[3] + 5)) / 2.4) ** 2)
        face = mix(face, rgb('#d98a80') * .85, b * .7)
    # eyes a little bigger and wider apart than the kit's (the picture's eyes sit at +-.58 of the face's half width)
    # eye centres at +-.47 of the island's half width (wide apart, like the picture), tall ovals ~25% of the face's height
    ecy = el[1] + el[3] / 2 + 1; ew, eh = round(hw * .14), round(hh * .21)
    boxes = [[round(hw / 2 + sx * hw * .235 - ew / 2), round(ecy - eh / 2), ew, eh] for sx in (-1, 1)]
    face = paint_eyes(face, boxes)
    nx, ny = fm['nose'][0] - hx, fm['nose'][1] - hy
    face[int(ny), int(nx)] = face[int(ny), int(nx)] * .8
    frames = {n: smile(face, nx, ty, k_) for n, k_ in (('closed', 0), ('half', 1), ('open', 2))}
    face = frames['closed']
    img.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))), (hx, hy))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth', 'brows'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h), 0, 255))).resize((w, h), Image.LANCZOS)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        img.paste(tile, (x, y))
    for n, (fx, fy, fw, fh) in spec['mouth_anim']['frames'].items():  # every frame = the face's own mouth area with another mouth
        img.paste(Image.fromarray(np.uint8(np.clip(frames[n][ty:ty + th, tx:tx + tw], 0, 255))), (fx, fy))
    img.save(ROOT / 'texture.png')
    print('painted', img.size, GREEN, CREAM, SKIN, HAIR)


if __name__ == '__main__':
    main()
