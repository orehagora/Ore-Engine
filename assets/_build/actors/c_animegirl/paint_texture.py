"""Paint c_animegirl (cute anime girl) in the exported UV layout: pastel-pink hair, round young face with big violet
anime eyes (tall iris, darker top, two highlights, dark upper lash line), blush and an open smile in all three mouth
frames; cream cable-knit cardigan (V band, three brown buttons, two pockets, ribbed hem and cuffs), white blouse and
collar, sky-blue bow, navy pleated skirt, white thigh-high socks, brown loafers, white ribbon bows.
python paint_texture.py   (numpy + PIL; writes texture.png next to islands.json)
Colours = the picture's measured colours scaled in linear light by CAL (Ore shows paint about 1.45x brighter)."""
import json, sys
from pathlib import Path
import numpy as np
from PIL import Image, ImageColor, ImageDraw

sys.dont_write_bytecode = True
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import ps1face

ROOT = Path(__file__).resolve().parent
S = 4
def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): return np.where(c <= .0031308, c * 12.92, 1.055 * np.clip(c, 0, 1) ** (1 / 2.4) - .055)
def cal(c, k): return '#%02x%02x%02x' % tuple(int(round(v * 255)) for v in srgb(lin(np.array(ImageColor.getrgb(c)) / 255) * k))
# measured off the picture (lit mid tones); CAL per colour (try 1: .45 all, skin .6)
CAL = dict(hair=.5, cream=.56, navy=.5, blue=.72, white=.55, sock=.45, shoe=.5, skin=.46)   # try 3: measured off tries 1-2's Ore shots
HAIR, CREAM, NAVY = cal('#dc8f9c', CAL['hair']), cal('#dfc5ab', CAL['cream']), cal('#4a466d', CAL['navy'])
BLUE, WHITE, SOCK = cal('#83a0de', CAL['blue']), cal('#e8e2ea', CAL['white']), cal('#e2d9e1', CAL['sock'])
SHOE, SKIN, BUTTON = cal('#65443b', CAL['shoe']), cal('#f6ccb6', CAL['skin']), cal('#8a5f48', CAL['shoe'])   # skin: owner wants lighter, pinker (aim #f3c9b5 seen in Ore)


def rgb(c): return np.array(ImageColor.getrgb(c), float)
def tint(c, light): return rgb(c) * np.maximum(light, .1)[..., None]
def fade(a): t = np.clip(a, 0, 1); return t * t * (3 - 2 * t)
def mix(base, col, m): return base + (np.asarray(col, float) - base) * np.asarray(m, float)[..., None]
def grid(w, h): y, x = (np.indices((h * S, w * S)) + .5) / S; return x, y, x / w, y / h


def knit(u, v, w, colour, ribs=10, top=.14, around=True):
    """Cream cable knit: vertical rib stripes (one darker groove per rib) and a soft light from above."""
    light = .95 + top * (.5 - v)
    if around: light += .12 * (np.sin(np.pi * u) ** 2 - .5)
    ph = (u * ribs) % 1
    light -= .1 * np.exp(-((ph - .5) / .09) ** 2)
    return tint(colour, light)


def torso(w, h):
    x, y, u, v = grid(w, h)
    front = u < .5; uu = np.where(front, u * 2, (u - .5) * 2)
    X = -.195 + uu * .39; Z = .655 + (1 - v) * .415      # front half: world x (character's right on the left), z
    col = knit(uu, v, w, CREAM, ribs=12)
    col *= (1 - .12 * fade((abs(uu - .5) - .36) / .12))[..., None]
    band = rgb(CREAM) * .93
    hem = fade((.69 - Z) / .005)                      # ribbed hem band
    col = mix(col, tint(CREAM, .9 + .1 * np.sin(x * S * 1.6)), hem)
    col = mix(col, rgb(CREAM) * .76, np.exp(-((Z - .691) / .004) ** 2) * .9)
    col = mix(col, rgb(CREAM) * .86, hem * np.exp(-(((x * S * .5) % 2 - 1) / .25) ** 2) * .5)   # thin even ribs in one clean hem band
    # V-neck band: 1.6 cm either side of the line from (+-.06, 1.07) to (0, .86), then a placket down the centre front
    vx = np.where(Z > .86, .06 * (Z - .86) / .21, 0)
    dv = np.abs(abs(X) - vx)
    vb = front * (dv < .018) * (Z > .7)
    col = mix(col, tint(CREAM, .92 + .08 * np.sin(Z * 900)), vb * .9)
    col = mix(col, rgb(CREAM) * .72, front * np.exp(-((abs(X) - vx - .018) / .003) ** 2) * (Z > .72) * .8)
    col = mix(col, rgb(CREAM) * .78, front * (Z < .86) * np.exp(-(X / .003) ** 2) * .7)
    # inside the V the blouse shows (shirt_front plate covers it; painted white too so seams never show cream)
    col = mix(col, rgb(WHITE) * .95, front * (Z > .86) * (abs(X) < vx - .002))
    return mix(col, tint(CREAM, .9 + .1 * np.sin(x * S * 1.6)), (~front) * hem)   # pass 5: pockets and buttons come from the projection
    # pockets: patches at x .05-.135 each side, z .75-.84, a ribbed top edge and a darker outline
    for sx in (-1, 1):
        px_ = (X * sx > .05) & (X * sx < .14) & (Z > .72) & (Z < .82) & front
        edge = px_ & ((X * sx < .056) | (X * sx > .134) | (Z < .726))
        # the pocket flap: a band over the top with a pointed lower edge and a dark shadow under it
        fl = (X * sx > .05) & (X * sx < .14) & front & (Z < .835) & (Z > .79 - .02 * (1 - abs((X * sx - .095) / .045)))
        col = mix(col, tint(CREAM, 1.02 + .05 * np.sin(x * S * 1.6)), fl)
        col = mix(col, rgb(CREAM) * .62, front & (X * sx > .05) & (X * sx < .14) & (np.abs(Z - (.79 - .02 * (1 - abs((X * sx - .095) / .045)))) < .004))
        col = mix(col, rgb(CREAM) * .74, edge * .85)
        col = mix(col, tint(CREAM, .97 + .06 * np.sin(x * S * 1.6)), px_ & (Z > .9))
        
    # three brown buttons down the placket (z .857, .793, .731)
    for bz in (.845, .785, .725):
        r = np.hypot(X - .0, Z - bz)
        col = mix(col, rgb(BUTTON) * (1.05 - 6 * (Z - bz))[..., None] if False else rgb(BUTTON), front * fade((.015 - r) / .003))
        col = mix(col, rgb(BUTTON) * 1.5, front * fade((.006 - np.hypot(X + .004, Z - bz - .004)) / .002) * .6)
        col = mix(col, rgb(BUTTON) * .6, front * np.exp(-((r - .0145) / .0025) ** 2) * .9)
    # back half: plain knit, a ribbed hem
    back = ~front
    col = mix(col, tint(CREAM, .9 + .1 * np.sin(x * S * 1.6)), back * hem)
    return col


def paint(name, w, h):
    x, y, u, v = grid(w, h)
    if name == 'torso': return torso(w, h)
    if name == 'hair_fringe': return hair_shell(w, h)
    if name in ('uparm_L', 'forearm_L'): return knit(u, v, w, CREAM, ribs=6)
    if name == 'sleeve_cuff_L': return tint(CREAM, .88 + .12 * np.sin(np.pi * u) ** 2 - .12 * ((x * S / 2) % 2 < 1))
    if name in ('hips', 'skirt'):  # pleats: dark creases at the in-folds (odd corners), light at the out-folds
        ph = (u * 10) % 2
        light = .92 + .12 * (.5 - v) + .14 * np.exp(-((ph - 0) / .25) ** 2) + .14 * np.exp(-((ph - 2) / .25) ** 2) - .28 * np.exp(-((ph - 1) / .18) ** 2)
        light *= 1 - .18 * np.exp(-((v - .97) / .04) ** 2)
        return tint(NAVY, light)
    if name in ('thigh_L', 'shin_L'):
        light = .95 + .1 * np.sin(np.pi * u) ** 2 - .08 * v
        col = tint(SOCK, light)
        if name == 'thigh_L': col = mix(col, rgb(SOCK) * .78, np.exp(-((v - .06) / .04) ** 2) * .8)   # the sock's top edge
        return col
    if name == 'hand_L':  # two finger lines down the lower half (side view: u runs front to back)
        col = tint(SKIN, .94 + .1 * np.sin(np.pi * u) - .08 * v)
        return mix(col, rgb(SKIN) * .62, (v > .55) * (np.exp(-((u - .42) / .04) ** 2) + np.exp(-((u - .62) / .04) ** 2)) * .8)
    if name in ('skin_thigh_L', 'neck', 'hand_L'):
        return tint(SKIN, (.94 + .1 * np.sin(np.pi * u) - .08 * v) * (.92 if name == 'neck' else 1))
    if name == 'foot_L':  # loafer, side view: lighter upper, dark sole, a strap line across the instep
        col = tint(SHOE, .95 + .15 * (.5 - v))
        col = mix(col, rgb(SHOE) * .45, fade((v - .78) / .06))
        col = mix(col, rgb(SHOE) * .7, np.exp(-((u - .45) / .03) ** 2) * (v < .6) * .8)
        return col
    if name in ('shirt_front', 'shirt_collar'):
        col = tint(WHITE, .96 + .06 * (.5 - v) - .06 * np.exp(-((u - .5) / .05) ** 2) * (name == 'shirt_front'))
        return col
    if name == 'bow':  # blue, darker toward the knot and in two fold lines per wing
        r = np.abs(u - .5) * 2
        light = .9 + .18 * r - .25 * np.exp(-(r / .12) ** 2) * (v < .55) + .06 * np.sin(r * 14)
        return tint(BLUE, light)
    if name == 'ribbon_L':  # white satin, cool grey folds
        light = .92 + .1 * (.5 - v) + .05 * np.sin(u * 12 + v * 6)
        return tint(WHITE, light) * (1 - .1 * np.exp(-((u - .5) / .12) ** 2))[..., None]
    raise ValueError(name)


def hair_shell(w, h, seed=4):
    """Smooth pastel hair (the picture's is soft faceted pink, not fine dark strands): a few broad locks with soft
    darker edges, a shine band near the top, tips only a little darker. Shared by the shell, tails, locks and ahoge."""
    x, y, u, v = grid(w, h); rnd = np.random.RandomState(seed)
    nl = 9; cuts = np.concatenate([[0], np.cumsum(rnd.uniform(.7, 1.4, nl))]); cuts /= cuts[-1]
    li = np.clip(np.searchsorted(cuts, u, side='right') - 1, 0, nl - 1); pp = (u - cuts[li]) / (cuts[li + 1] - cuts[li])
    lock = np.sin(np.pi * pp) ** .5; off = rnd.uniform(-.05, .05, nl)[li]
    light = .86 + .12 * lock + off + .16 * np.exp(-((v - .28) / .1) ** 2) * lock - .1 * np.clip((v - .6) / .4, 0, 1)
    light -= .16 * fade((np.abs(u - .5) - .3) / .18)   # darker pink round the back seam: the tails' undersides and the nape
    return tint(HAIR, light)


def up4(a): return np.asarray(Image.fromarray(np.uint8(np.clip(a, 0, 255))).resize((a.shape[1] * S, a.shape[0] * S), Image.BICUBIC))
def down4(im, w, h): return np.asarray(im.resize((w, h), Image.LANCZOS), float)


def paint_eyes(face, boxes):
    """Big sparkling anime eyes: a little white sclera, a tall violet iris darker at the top and lighter at the bottom,
    a dark pupil, two white highlights, a thick dark upper lash line with a flick at the outer corner."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    for i, (x, y, w, h) in enumerate(boxes):
        X, Y, W_, H_ = x * S, y * S, w * S, h * S; out = -1 if i == 0 else 1   # the outer corner: image left for the first eye
        d.ellipse([X - 3, Y + 2, X + W_ + 3, Y + H_], fill=(250, 246, 248))                      # sclera
        d.ellipse([X + W_ * .1, Y + H_ * .06, X + W_ * .9, Y + H_ * .98], fill=(58, 24, 70))      # iris rim, dark
        d.ellipse([X + W_ * .16, Y + H_ * .2, X + W_ * .84, Y + H_ * .94], fill=(112, 54, 140))   # violet
        d.ellipse([X + W_ * .22, Y + H_ * .52, X + W_ * .78, Y + H_ * .92], fill=(178, 112, 210)) # light lower half
        d.ellipse([X + W_ * .36, Y + H_ * .34, X + W_ * .64, Y + H_ * .7], fill=(40, 14, 50))     # pupil
        d.ellipse([X + W_ * .2, Y + H_ * .2, X + W_ * .5, Y + H_ * .44], fill=(255, 255, 255))    # big highlight
        d.ellipse([X + W_ * .58, Y + H_ * .62, X + W_ * .74, Y + H_ * .76], fill=(255, 255, 255)) # small highlight
        d.chord([X - 5, Y - 4, X + W_ + 5, Y + H_ * .6], 183, 357, fill=(30, 14, 20))   # thick upper lash line
        d.arc([X + 1, Y - 14, X + W_ - 1, Y + 2], 205, 335, fill=(140, 70, 80), width=3)   # thin brow            # upper lash line
        d.ellipse([X - 4, Y + H_ * .06, X + W_ + 4, Y + H_ * .56], fill=None)
        ox = X + (0 if out < 0 else W_)
        d.polygon([(ox, Y + H_ * .2), (ox + out * 7, Y + H_ * .05), (ox + out * 6, Y + H_ * .3)], fill=(30, 14, 20))   # flick
        d.line([X + W_ * .25, Y + H_ + 1, X + W_ * .75, Y + H_ + 1], fill=(150, 90, 80), width=2)  # soft lower lid
    out_ = down4(im, hw, hh); m = np.zeros((hh, hw))
    for x, y, w, h in boxes: m[max(0, y - 2):y + h + 2, max(0, x - 3):x + w + 3] = 1
    return mix(face, out_, m)


def smile(face, mx, top, th, k):
    """An open happy smile with a tongue, inside the mouth window (top .. top+th): k 0 = rest, 1 = talking, 2 = wide."""
    hh, hw = face.shape[:2]; im = Image.fromarray(up4(face)); d = ImageDraw.Draw(im)
    X, Y = mx * S, (top + 1.0) * S; w = (7.2 + .6 * k) * S; h = (4.6 + 1.0 * k) * S
    h = min(h, (th - 1.6) * S)
    d.chord([X - w, Y - h, X + w, Y + h], 0, 180, fill=(110, 30, 40), outline=(70, 22, 24), width=3)
    d.ellipse([X - w * .55, Y + h * .35, X + w * .55, Y + h * 1.1], fill=(232, 118, 122))
    d.line([X - w - 2, Y - 1, X + w + 2, Y - 1], fill=(70, 22, 24), width=3)
    out = down4(im, hw, hh); m = np.zeros((hh, hw)); m[int(top):int(top + th), int(mx - 12):int(mx + 13)] = 1
    return mix(face, out, m)


# ---- pass 5 (owner 60 -> 75 -> 73): the front islands are PROJECTED from the reference picture instead of painted by hand
REF = ROOT.parents[3] / 'library' / 'refs' / 'streamer_cute_anime_girl_ref.png'
KPX, CXP, GYP = .00153, 768, 1005        # picture: metres per pixel, centre column, sole row (measured)
def body(x, z): return CXP + x / KPX, GYP - z / KPX
def zmap(z0, z1, p0, p1):                 # model z range -> picture z range, x unchanged
    return lambda x, z: body(x, p0 + (z - z0) * (p1 - p0) / (z1 - z0))
# head: picture visible face at eye level .191 m -> the model's .214 (x .89); chin 1.155 -> 1.13 and eye line 1.2546 -> the
# kit's eye mark 1.2504 (z .827); the picture's mouth then lands on the kit mouth window moved to z 1.176 in the build
def head_map(x, z): return body(x * .89, 1.155 + (z - 1.13) * .827)
def rect_map(px0, py0, px1, py1):
    def f(x, z, bb): return px0 + (x - bb[0]) / (bb[1] - bb[0]) * (px1 - px0), py1 - (z - bb[2]) / (bb[3] - bb[2]) * (py1 - py0)
    f.rect = True; return f
# part -> (map, colour family CAL, flat part?)
PROJ = {'head': (head_map, .48, False), 'hair_fringe': (head_map, CAL['hair'], True),
        'torso': (zmap(.655, 1.07, .69, 1.07), CAL['cream'], False), 'uparm_L': (body, CAL['cream'], False),
        'forearm_L': (body, CAL['cream'], False), 'sleeve_cuff_L': (body, CAL['cream'], False),
        'shirt_front': (body, CAL['white'], True), 'bow': (rect_map(712, 298, 822, 372), CAL['blue'], True),
        'ribbon_L': (rect_map(840, 48, 918, 158), CAL['white'], True), 'skirt': (zmap(.61, .725, .615, .69), CAL['navy'], False),
        'hand_L': (body, .48, False)}   # pass 6: socks and bare thigh stay procedural (projection drew the gap between the legs as a seam)


KNIT = ('torso', 'uparm_L', 'forearm_L', 'sleeve_cuff_L')


def project(img, spec):
    """Rasterise every texel of the listed parts' triangles, find its model point, map it into the picture, area-average
    the picture over the texel's footprint, calibrate (linear x CAL) and blend by how much the triangle faces the front.
    Texels that land on the picture's grey background keep the procedural paint."""
    pic = np.asarray(Image.open(REF).convert('RGB'), float); H_, W_ = pic.shape[:2]
    bg = np.median(np.concatenate([pic[:20, :20].reshape(-1, 3), pic[:20, -20:].reshape(-1, 3)]), 0)
    ii = np.zeros((H_ + 1, W_ + 1, 3)); ii[1:, 1:] = pic.cumsum(0).cumsum(1)
    def boxavg(cx, cy, r):
        x0, x1 = int(max(0, cx - r)), int(min(W_, cx + r + 1)); y0, y1 = int(max(0, cy - r)), int(min(H_, cy + r + 1))
        if x1 <= x0 or y1 <= y0: return None
        return (ii[y1, x1] - ii[y0, x1] - ii[y1, x0] + ii[y0, x0]) / ((x1 - x0) * (y1 - y0))
    mesh = json.loads((ROOT / 'mesh.json').read_text()); out = np.asarray(img, float).copy(); done = {}
    for name, (fn, k, flat) in PROJ.items():
        tris = [np.array(t, float) for t, pn in zip(mesh['tris'], mesh['parts']) if pn == name]
        if not tris: print('PROJECT: no triangles for', name); continue
        allv = np.concatenate([t[:, :3] for t in tris]); cen = allv.mean(0)
        bb = (allv[:, 0].min(), allv[:, 0].max(), allv[:, 2].min(), allv[:, 2].max()); n_px = 0
        for t in tris:
            P, UV = t[:, :3], t[:, 3:5]
            nrm = np.cross(P[1] - P[0], P[2] - P[0]); a3 = np.linalg.norm(nrm)
            if a3 < 1e-12: continue
            nrm /= a3
            if np.dot(nrm, P.mean(0) - cen) < 0: nrm = -nrm
            if name == 'head' and nrm[1] > .35: continue          # back of the skull: the hair rows
            w = 1.0 if flat else float(np.clip((-nrm[1] - .15) / .35, 0, 1)) if name != 'head' else float(np.clip((.35 - nrm[1]) / .35, 0, 1))
            if w <= 0: continue
            auv = abs((UV[1, 0] - UV[0, 0]) * (UV[2, 1] - UV[0, 1]) - (UV[2, 0] - UV[0, 0]) * (UV[1, 1] - UV[0, 1])) / 2
            if auv < 1e-9: continue
            mpt = np.sqrt(a3 / 2 / auv)                              # model metres per texel
            x0, x1 = int(np.floor(UV[:, 0].min())), int(np.ceil(UV[:, 0].max())); y0, y1 = int(np.floor(UV[:, 1].min())), int(np.ceil(UV[:, 1].max()))
            T = np.array([[UV[0, 0] - UV[2, 0], UV[1, 0] - UV[2, 0]], [UV[0, 1] - UV[2, 1], UV[1, 1] - UV[2, 1]]])
            if abs(np.linalg.det(T)) < 1e-12: continue
            Ti = np.linalg.inv(T)
            for py in range(y0, y1 + 1):
                for px in range(x0, x1 + 1):
                    l1, l2 = Ti @ np.array([px + .5 - UV[2, 0], py + .5 - UV[2, 1]]); l3 = 1 - l1 - l2
                    if min(l1, l2, l3) < -.02 or not (0 <= px < out.shape[1] and 0 <= py < out.shape[0]): continue
                    q = l1 * P[0] + l2 * P[1] + l3 * P[2]
                    X, Y = fn(q[0], q[2], bb) if getattr(fn, 'rect', False) else fn(q[0], q[2])
                    sc = (1.0 if getattr(fn, 'rect', False) else .89 if fn is head_map else 1.0)
                    c = boxavg(X, Y, max(.5, mpt * sc / KPX / 2))
                    if c is None or np.abs(c - bg).sum() < 22: continue
                    if name in KNIT and (c[0] - c[1] > 45 or q[2] < .70): continue   # pink tail crossing the cardigan, or the hem band: keep the knit
                    c = srgb(lin(c / 255) * k) * 255
                    out[py, px] = out[py, px] + (c - out[py, px]) * w; n_px += 1
        done[name] = n_px
    print('PROJECT texels:', done)
    return out


def main():
    spec = json.loads((ROOT / 'islands.json').read_text())
    base = Image.open(ROOT / 'texture_base.png').convert('RGB')
    isl = {e['part']: e for e in spec['islands']}
    img = ps1face.paint_head(str(ROOT), base.copy(), skin=SKIN, iris='#6a3a8a', hair=HAIR, smile=1, grin=1, blush=.6, hairline=0,
                             fringe=0, eye_open=1.1, sclera='#fbf8f2', socket_depth=0)
    hx, hy, hw, hh = isl['head']['rect']
    face = np.asarray(img.crop((hx, hy, hx + hw, hy + hh)), float)
    face[3:] = rgb(SKIN)                     # procedural fallback only: the projection paints the face
    img.paste(Image.fromarray(np.uint8(np.clip(face, 0, 255))), (hx, hy))
    x, y, w, h = isl['hair']['rect']; img.paste(Image.fromarray(np.uint8(np.clip(hair_shell(w, h), 0, 255))).resize((w, h), Image.LANCZOS), (x, y))
    for e in spec['islands']:
        if e['shares'] or e['part'] in ('head', 'mouth', 'hair'): continue
        x, y, w, h = e['rect']
        tile = Image.fromarray(np.uint8(np.clip(paint(e['part'], w, h), 0, 255))).resize((w, h), Image.LANCZOS)
        if e['uv'] == 'tube': tile.paste(tile.crop((0, 0, 1, h)), (w - 1, 0))
        img.paste(tile, (x, y))
    arr = project(img, spec)
    # mouth frames: closed = the picture's own mouth as projected; half/open = only the mouth window edited (taller opening)
    tx, ty, tw, th = [int(q) for q in isl['head']['mouth_target']]
    face = arr[hy:hy + hh, hx:hx + hw].copy(); mx = tx - hx + tw / 2
    frames = {'closed': face, 'half': smile(face, mx, ty - hy, th, 1), 'open': smile(face, mx, ty - hy, th, 2)}
    mo = isl['mouth']['rect']; arr[mo[1]:mo[1] + mo[3], mo[0]:mo[0] + mo[2]] = rgb(SKIN)
    for n, (fx, fy, fw, fh) in spec['mouth_anim']['frames'].items():
        arr[fy:fy + th, fx:fx + tw] = frames[n][ty - hy:ty - hy + th, tx - hx:tx - hx + tw]
    Image.fromarray(np.uint8(np.clip(arr, 0, 255))).save(ROOT / 'texture.png')
    print('painted', dict(hair=HAIR, cream=CREAM, navy=NAVY, blue=BLUE, white=WHITE, sock=SOCK, shoe=SHOE, skin=SKIN), 'mouth window', (tx, ty, tw, th))


if __name__ == '__main__':
    main()
