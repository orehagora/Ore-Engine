"""Paint c_beekid (cute bee kid) in the exported UV layout: a felt bumble bee costume (yellow hood with a darker inner
rim, black antennae and bobbles, a fat body suit with three yellow and three black bands, black sleeves, mittens and
legs, small yellow boots), pale blue wings with a few cell lines and a soft glint, a round child's face with big dark
brown eyes, blush and an open smile, a blond fringe.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)
Colours are the picture's measured colours times CAL in linear light (Ore shows paint about 1.45x brighter); pale
colours are darkened less than saturated ones so they do not go grey. Body bands are painted by world z from
bee_marks.json, so each band edge sits on a ring of the torso's faces."""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import ps1face

ROOT = Path(__file__).resolve().parent
S = 4
# measured off library/refs/streamer_cute_bee_kid_ref.png
YEL, HOODY, BLK, SKIN, HAIR, WING = '#dca530', '#d89c28', '#302a2a', '#e4b692', '#d8ac62', '#94a6b6'
CAL = {YEL: .42, HOODY: .4, BLK: .6, SKIN: .76, HAIR: .5, WING: .36}   # try 2: Ore shot measured against the picture


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h): return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL.get(h, .55)) * 255
def hexc(h): return '#%02x%02x%02x' % tuple(int(round(v)) for v in col(h))
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]


def mottle(w, h, seed, amp=.035):
    """A faint blocky felt mottle (2-texel blocks), like the picture's."""
    n = np.random.RandomState(seed).uniform(-1, 1, (h // 2 + 2, w // 2 + 2))
    y, x = np.indices((h * S, w * S)) // (2 * S)
    return 1 + amp * n[y, x]


def paint(name, w, h, marks):
    y, x = (np.indices((h * S, w * S)) + .5) / S
    u, v = x / w, y / h
    if name == 'torso':  # left half front, right half back; rows = world z; bands by z
        uu = np.where(u < .5, u * 2, (u - .5) * 2)
        z0, z1 = marks['torso_z']; z = z1 - (y - .5) / (h - 1) * (z1 - z0)
        e = [z1 + 1] + marks['bands'] + [z0 - 1]
        black = np.zeros_like(z)
        for i in range(len(e) - 1):  # yellow, black, yellow, black, yellow, black from the top
            if i % 2: black = np.where((z < e[i]) & (z >= e[i + 1]), 1, black)
        light = (.9 + .1 * (z - .35) / .25 + .14 * (np.sin(np.pi * uu) ** 2 - .5)) * mottle(w, h, 2)
        return mix(shade(YEL, light), shade(BLK, light * 1.05), black)
    if name == 'hood':  # front half: darker toward the opening edge (inner rim), lit on top
        uu = np.where(u < .5, u * 2, (u - .5) * 2)
        light = (.92 + .22 * (.45 - v)) * mottle(w, h, 3)
        light *= 1 - .1 * fade((abs(uu - .5) - .36) / .12)
        return shade(HOODY, light)
    if name == 'hood_rim':  # the tube's inside (towards the face) darker, the outside lit
        return shade(HOODY, (.8 + .25 * np.sin(np.pi * u) ** 2) * mottle(w, h, 4, .025))
    if name == 'antennae':  # stalks (top 55%) and the bobbles (lower rows), near black with a faint light ridge
        light = .9 + .25 * np.sin(np.pi * ((u * 2) % 1)) ** 4
        bob = v > .55
        light = np.where(bob, .85 + .35 * fade((.75 - abs(v - .7) * 3)) * (np.sin(np.pi * ((u * 2) % 1)) ** 2), light)
        return shade(BLK, light)
    if name == 'wings':  # pale blue panes, lighter middles, a darker rim and a few cell lines, one soft glint each
        c = col(WING)
        out = np.empty((h * S, w * S, 3))
        for side, cx in ((0, .25), (1, .75)):
            m = (u < .5) if side == 0 else (u >= .5)
            dx, dy = (u - cx) / .25, (v - .5) / .5
            r = np.sqrt(dx ** 2 + dy ** 2)
            light = 1.02 + .14 * (1 - r) - .22 * fade((r - .78) / .2)
            cells = (np.abs(((dx + .15 * dy) * 3.2) % 1 - .5) < .06) | (np.abs(((dy - .25 * dx) * 2.6) % 1 - .5) < .07)
            light = light - .1 * (cells & (r < .8))
            g = np.exp(-((dx + .35) / .18) ** 2 - ((dy + .35) / .2) ** 2)
            tile = c * light[..., None] * mottle(w, h, 5 + side, .03)[..., None]
            tile = mix(tile, np.array([238., 244, 250]) * .78, g * .6)
            out = np.where(m[..., None], tile, out)
        return out
    if name in ('hips', 'thigh_L', 'shin_L', 'uparm_L', 'forearm_L'):
        return shade(BLK, (.85 + .3 * np.sin(np.pi * u) ** 2) * mottle(w, h, len(name)))
    if name == 'hand_L':  # side view: mitten, a faint thumb seam
        return shade(BLK, (.95 + .15 * (.5 - v)) * mottle(w, h, 9))
    if name == 'foot_L':  # side view: the boot, a darker sole band and a lighter cuff at the top
        light = (.95 + .1 * (.5 - v)) * mottle(w, h, 6)
        light *= 1 - .3 * fade((v - .8) / .06)
        light *= 1 + .08 * fade((.12 - v) / .06)
        return shade(YEL, light)
    if name == 'neck':
        return shade(SKIN, .85 + 0 * u)
    raise ValueError(name)


def up4(a): return np.asarray(Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((a.shape[1] * S, a.shape[0] * S), Image.BICUBIC))
def down4(im, w, h): return np.asarray(im.resize((w, h), Image.LANCZOS), float)


def paint_eyes(face, boxes):
    """Big tall dark-brown oval eyes (no ringed iris): lighter lower half, one white highlight, a thin dark upper lid."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    for x, y, w, h in boxes:
        X, Y, W_, H_ = x * S, y * S, w * S, h * S
        d.ellipse([X, Y, X + W_, Y + H_], fill=(28, 15, 9))
        d.ellipse([X + 3, Y + 4, X + W_ - 3, Y + H_ - 3], fill=(52, 28, 14))
        d.ellipse([X + W_ * .22, Y + H_ * .56, X + W_ * .78, Y + H_ * .9], fill=(90, 52, 26))
        d.ellipse([X + W_ * .2, Y + H_ * .14, X + W_ * .55, Y + H_ * .44], fill=(255, 255, 255))
        d.arc([X - 3, Y - 1, X + W_ + 3, Y + H_ * .8], 205, 335, fill=(20, 10, 6), width=4)
    out = down4(im, hw, hh); m = np.zeros((hh, hw))
    for x, y, w, h in boxes: m[max(0, y - 2):y + h + 2, max(0, x - 2):x + w + 2] = 1
    return mix(face, out, m)


def smile(face, mx, top, k):
    """A big open smile with a tongue: k 0 = rest (still open, as the picture), 1 = talking, 2 = wide."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    X, Y = mx * S, (top + .6) * S; w = (7.0 + .5 * k) * S; h = (4.4 + 1.2 * k) * S
    d.chord([X - w, Y - h, X + w, Y + h], 0, 180, fill=(96, 32, 26), outline=(52, 20, 14), width=3)
    d.ellipse([X - w * .5, Y + h * .35, X + w * .5, Y + h * 1.05], fill=(214, 100, 96))
    out = down4(im, hw, hh); m = np.zeros((hh, hw)); m[int(top):int(top + 8), int(mx - 10):int(mx + 11)] = 1
    return mix(face, out, m)


def main():
    spec = json.loads((ROOT / 'islands.json').read_text())
    marks = json.loads((ROOT / 'bee_marks.json').read_text())
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    isl = {e['part']: e for e in spec['islands']}
    sk_hex, hair_hex = hexc(SKIN), hexc(HAIR)
    img = ps1face.paint_head(str(ROOT), base.copy(), skin=sk_hex, iris='#4a2e1c', hair=hair_hex, smile=1, grin=1, blush=.6, hairline=0,
                             fringe=0, eye_open=1.1, sclera='#fbf8f2', socket_depth=0)
    hx, hy, hw, hh = isl['head']['rect']; fm = isl['head']['face_marks']
    face = np.asarray(img.crop((hx, hy, hx + hw, hy + hh)), float)
    # no skin brighter than the skin colour: the kit's anime face paint lights cheekbones + nose bridge up to 1.4x the skin in one band
    # under the eyes, and Ore's light on those upward-facing rows turns it into a pale streak across the face (not seen unlit in Blender)
    _sl = np.array(ImageColor.getrgb(sk_hex), float) @ [.299, .587, .114]
    face = face * np.minimum(1, _sl / np.maximum(face @ [.299, .587, .114], 1))[..., None]
    # clear the kit's eyes, brows and mouth to plain skin (sampled under the eyes), then draw the cartoon face
    el, er = fm['eye_on_image_left'], fm['eye_on_image_right']
    def clear(y0, y1, x0, x1):  # each row blended between the skin just left and right of the box: no visible patch
        for r in range(y0, y1):
            a, b = face[r, x0 - 1].copy(), face[r, x1].copy()
            face[r, x0:x1] = a + (b - a) * ((np.arange(x0, x1) - x0 + .5) / (x1 - x0))[:, None]
    clear(el[1] - 6, el[1] + el[3] + 2, el[0] - 3, er[0] + er[2] + 3)
    tx, ty, tw, th = [int(q) for q in isl['head']['mouth_target']]; tx -= hx; ty -= hy
    clear(ty - 1, ty + th + 1, tx - 2, tx + tw + 2)
    yy, xx = np.indices((hh, hw)) + .5
    face *= (1 - .05 * fade((el[1] - 4 - yy) / 8))[..., None]
    for cx in (hw / 2 - hw * .27, hw / 2 + hw * .27):  # round blush under the outer eyes
        b = np.exp(-((xx - cx) / 4.5) ** 2 - ((yy - (el[1] + el[3] + 4)) / 2.6) ** 2)
        face = mix(face, col('#d8836b') / col(SKIN) * np.array(face[int(hh * .6), int(hw / 2)]) * 1.0, b * .65)
    ecy = el[1] + el[3] / 2 + 1; ew, eh = round(hw * .15), round(hh * .25)
    boxes = [[round(hw / 2 + sx * hw * .225 - ew / 2), round(ecy - eh / 2), ew, eh] for sx in (-1, 1)]
    face = paint_eyes(face, boxes)
    nx, ny = fm['nose'][0] - hx, fm['nose'][1] - hy
    face[int(ny), int(nx)] = face[int(ny), int(nx)] * .82
    frames = {n: smile(face, nx, ty, k_) for n, k_ in (('closed', 0), ('half', 1), ('open', 2))}
    face = frames['closed']
    img.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))), (hx, hy))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth', 'brows'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h, marks), 0, 255)))
        tile = tile.resize((w, h), Image.NEAREST if e['part'] == 'torso' else Image.LANCZOS)  # torso: keep band edges hard
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        img.paste(tile, (x, y))
    for n, (fx, fy, fw, fh) in spec['mouth_anim']['frames'].items():  # every frame = the face's own mouth area with another mouth
        img.paste(Image.fromarray(np.uint8(np.clip(frames[n][ty:ty + th, tx:tx + tw], 0, 255))), (fx, fy))
    img.save(ROOT / 'texture.png')
    print('painted', img.size, hexc(YEL), hexc(BLK), sk_hex, hair_hex, hexc(WING))


if __name__ == '__main__':
    main()
