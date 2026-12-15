"""Paint c_robot (cute robot buddy) in the exported UV layout: warm white shell, orange crown stripe, ear dials, chest
panel, antenna ball and boot caps; a dark screen face with two glowing cyan ovals and a cyan smile; grey segmented limbs,
neck, clamp hands and soles; a pale cyan chest light.
Colours are the picture's measured colours times CAL in linear light (paint shows about 1.45x brighter in Ore).
python paint_texture.py [CAL]   (numpy + PIL; writes texture.png next to islands.json)"""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

ROOT = Path(__file__).resolve().parent
S = 4      # supersampling
CAL = float(sys.argv[1]) if len(sys.argv) > 1 else .5
# measured off library/refs/streamer_cute_round_robot_ref.png (lit sides of each colour)
SHELL, ORANGE, GREY, DARK, SCREEN, CYAN, LIGHT, SOLE = '#d4c8c4', '#e88a48', '#747078', '#5a5558', '#1c1c1e', '#6aeff6', '#d8f6f8', '#5e5d62'
KCOL = {SHELL: .75, ORANGE: .85, CYAN: 1.0, LIGHT: .8}   # pale colours darkened less than CAL alone (they go grey), as c_penguin
TORSO_R = [(.36, .2), (.43, .207), (.50, .19), (.55, .162), (.585, .1)]
HEAD_R = [(.6, .15), (.63, .232), (.69, .274), (.78, .293), (.87, .29), (.95, .262), (1.01, .2), (1.046, .11), (1.058, .02)]


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): c = np.clip(c, 0, 1); return np.where(c <= .0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - .055)
def col(h, k=1.0): k *= KCOL.get(h, 1.0); return srgb(lin(np.array(ImageColor.getrgb(h), float) / 255) * CAL * k) * 255
def shade(h, light): return col(h) * np.clip(light, .05, 2)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(a, b, m): return a + (b - a) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x / w, 1 - y / h   # u right, v up (0..1)
def tube_light(u): return .78 + .32 * np.cos((u - .5) * np.pi) ** 2   # tube uv: centre column = front, edges = back
def segments(v, n): return 1 - .28 * fade((np.abs(((v * n) % 1) - .5) - .38) / .1)   # dark grooves between segments


def paint(name, w, h, box):
    u, v = grid(w, h)
    if name == 'hips':
        return shade(SHELL, tube_light(u) * (.72 + .3 * v))
    if name == 'torso':  # left half front view, right half back view
        (x0, _, z0), (x1, _, z1) = box
        front = u < .5
        fx = np.where(front, u * 2, (1 - u) * 2)
        x, z = x0 + fx * (x1 - x0), z0 + v * (z1 - z0)
        edge = np.abs(x) / np.interp(z, [r[0] for r in TORSO_R], [r[1] for r in TORSO_R])
        return shade(SHELL, 1.04 - .32 * np.clip(edge, 0, 1) ** 3 - .12 * fade((.4 - z) / .05) + .06 * (z > .55))
    if name == 'panel':  # front view: orange shield, a grey ring round the light, darker rim
        (x0, _, z0), (x1, _, z1) = box
        x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
        r = np.hypot(x, z - .476)
        out = col(ORANGE, .82) / col(ORANGE) * shade(ORANGE, 1.0 - .18 * fade((np.abs(x) / (x1 + 1e-6) - .82) / .18) - .15 * fade((.42 - z) / .02))
        out = mix(out, shade(GREY, 1.0 + .3 * (z > .476)), fade((.046 - r) / .004))
        return mix(out, shade('#9ee8f0', .7 + 0 * u), fade((.03 - r) / .003))
    if name == 'glow_light':
        return mix(shade('#9ee8f0', .7 + 0 * u), shade(LIGHT, .9 + 0 * u), fade((.35 - np.hypot(u - .5, v - .5)) / .1))
    if name == 'neck':
        return shade(DARK, tube_light(u) * segments(v, 2))
    if name in ('glow_eye_L', 'glow_eye_R'):
        return shade(CYAN, .55 + .1 * fade((.3 - np.hypot(u - .5, (v - .5) * .6)) / .2))
    if name == 'ears':  # side view: orange ring, a grey dial face with a dark groove
        (_, y0, z0), (_, y1, z1) = box
        y, z = y0 + u * (y1 - y0), z0 + v * (z1 - z0)
        r = np.hypot(y, z - .78)
        out = shade(ORANGE, 1.0 - .25 * fade((r - .08) / .02) + .08 * (z > .8))
        out = mix(out, shade(GREY, .95 + .25 * fade((z - .78) / .05)), fade((.068 - r) / .004))
        return mix(out, shade(GREY, .55 + 0 * u), np.exp(-((r - .07) / .004) ** 2))
    if name == 'antenna':
        return shade(GREY, tube_light(u) * (.9 + .15 * v))
    if name == 'antenna_tip':  # a ball: lit on the upper front
        return shade(ORANGE, tube_light(u) * (.72 + .4 * np.sin(np.pi * v) * (.6 + .4 * v)))
    if name in ('thigh_L', 'shin_L'):
        return shade(GREY, tube_light(u) * segments(v, 2 if name == 'thigh_L' else 1.5))
    if name == 'uparm_L':
        return shade(GREY, tube_light(u) * segments(v, 3))
    if name == 'forearm_L':  # the grey elbow at the top, then the big white cuff with a shadow under its top lip
        out = shade(SHELL, tube_light(u) * (.92 + .1 * v - .15 * fade((v - .7) / .1)))
        return mix(out, shade(GREY, tube_light(u)), fade((v - .82) / .02))
    if name == 'hand_L':  # side view: grey with a lighter knuckle band
        return shade(GREY, .85 + .25 * np.exp(-((v - .7) / .2) ** 2) - .15 * fade((.25 - v) / .25))
    if name == 'foot_L':  # side view: white boot, grey sole, orange toe cap and heel cap
        (_, y0, z0), (_, y1, z1) = box
        y, z = y0 + u * (y1 - y0), z0 + v * (z1 - z0)
        out = shade(SHELL, .95 + .12 * fade((z - .12) / .05) - .1 * fade((.04 - z) / .03))
        cap = (fade((-.15 - y) / .008) * fade((.07 - z) / .01) + fade((y - .045) / .008) * fade((.075 - z) / .01))   # small toe and heel caps
        out = mix(out, shade(ORANGE, .95 + 0 * u), np.clip(cap, 0, 1))
        out = mix(out, shade(GREY, .9 + 0 * u), fade((.016 - z) / .004))
        return mix(out, shade(SHELL, .78 + 0 * u), np.exp(-((z - .092) / .006) ** 2) * fade((z - .02) / .01))  # shaft seam
    raise ValueError(name)


def head(w, h, box):
    """Face uv: the head seen from the front over its own box (back of the skull in the top rows)."""
    (x0, _, z0), (x1, _, z1) = box
    u, v = grid(w, h)
    x, z = x0 + u * (x1 - x0), z0 + v * (z1 - z0)
    r = np.abs(x) / np.interp(z, [a for a, _ in HEAD_R], [b for _, b in HEAD_R])
    light = 1.03 - .3 * np.clip(r, 0, 1) ** 3 - .12 * fade((.66 - z) / .06)
    out = shade(SHELL, light)
    stripe = fade((.096 - np.abs(x)) / .006) * fade((z - .925) / .006)
    out = mix(out, shade(ORANGE, light), stripe)
    # the screen: a dark rounded rectangle, a soft shadowed bevel round it, a faint sheen at the top
    hx, hz, rr = .216, .126, .06
    qx, qz = np.maximum(np.abs(x) - (hx - rr), 0), np.maximum(np.abs(z - .78) - (hz - rr), 0)
    sd = np.hypot(qx, qz) - rr   # <0 inside the screen
    out = mix(out, out * .78, fade((.016 - sd) / .012))
    out = mix(out, shade(SCREEN, 1 + .25 * fade((z - .86) / .05)), fade(-sd / .004))
    # the top rows (back of the skull): white with the stripe running back
    top = v > .965
    out = np.where(top[..., None], mix(shade(SHELL, .9 + 0 * u), shade(ORANGE, .9 + 0 * u), fade((.096 - np.abs(x)) / .006)), out)
    img = Image.fromarray(np.uint8(np.clip(out, 0, 255))); d = ImageDraw.Draw(img)
    P = lambda X, Z: ((X - x0) / (x1 - x0) * w * S, (1 - (Z - z0) / (z1 - z0)) * h * S)
    for sx in (-1, 1):  # eyes also painted under the glow ovals (no pupils)
        d.ellipse([*P(sx * .118 - .03, .838), *P(sx * .118 + .03, .722)], fill=tuple(int(c) for c in col(CYAN)))
    return np.asarray(img, float), P


def smile(img, P, kind):
    """The cyan smile on the screen: closed curve, half-open, open oval."""
    d = ImageDraw.Draw(img); c = tuple(int(v) for v in col(CYAN)); lw = int(.012 / .07 * abs(P(.07, 0)[0] - P(0, 0)[0]))
    if kind == 'closed':
        d.arc([*P(-.045, .755), *P(.045, .698)], 20, 160, fill=c, width=max(lw, 3))
    elif kind == 'half':
        d.chord([*P(-.045, .745), *P(.045, .69)], 0, 180, fill=c)
        d.chord([*P(-.03, .73), *P(.03, .705)], 0, 180, fill=tuple(int(v) for v in col(SCREEN)))
    else:
        d.ellipse([*P(-.034, .74), *P(.034, .685)], fill=c)
        d.ellipse([*P(-.022, .73), *P(.022, .696)], fill=tuple(int(v) for v in col(SCREEN)))


def main():
    spec = json.loads((ROOT / 'islands.json').read_text()); marks = json.loads((ROOT / 'marks.json').read_text())
    W, H = spec['texture']; atlas = Image.new('RGB', (W, H), tuple(int(c) for c in col(SHELL)))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h, marks['parts'].get(e['part'])), 0, 255))).resize((w, h), Image.LANCZOS)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        atlas.paste(tile, (x, y))
    hx, hy, hw, hh = next(e['rect'] for e in spec['islands'] if e['part'] == 'head')
    face, P = head(hw, hh, marks['head_box'])
    ma = spec['mouth_anim']; tx, ty, tw, th = ma['target']
    for n in ('half', 'open', 'closed'):   # closed last: it is the face as painted
        fr = Image.fromarray(np.uint8(np.clip(face, 0, 255))); smile(fr, P, n); fr = fr.resize((hw, hh), Image.LANCZOS)
        atlas.paste(fr.crop((tx - hx, ty - hy, tx - hx + tw, ty - hy + th)), tuple(ma['frames'][n][:2]))
    atlas.paste(fr, (hx, hy))
    atlas.save(ROOT / 'texture.png'); print('painted', atlas.size, 'CAL', CAL)


if __name__ == '__main__':
    main()
