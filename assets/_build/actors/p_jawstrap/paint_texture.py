import os, sys
import numpy as np
from PIL import Image, ImageColor, ImageDraw, ImageFilter
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
from _paint_face_marks import big_eyes, brows

HERE = os.path.dirname(os.path.abspath(__file__))
SKIN, HAIR, BEARD = '#9a6444', '#2a1a12', '#24160e'
SEEN = np.array([.86, .68, .52])


def lin(c): return np.where(c <= .04045, c / 12.92, ((c + .055) / 1.055) ** 2.4)
def srgb(c): return np.where(c <= .0031308, c * 12.92, 1.055 * np.clip(c, 0, 1) ** (1 / 2.4) - .055)


def used_mask(info):
    x, y, w, h = info['rect']
    cover = Image.new('L', (w, h), 0)
    dr = ImageDraw.Draw(cover)
    for poly in info['polys']:
        dr.polygon([(p[0] - x, p[1] - y) for p in poly], fill=255, outline=255)
    return np.asarray(cover.filter(ImageFilter.MaxFilter(5))) > 0


def calibrate(img, info):
    x, y, w, h = info['rect']
    a = lin(np.asarray(img.crop((x, y, x + w, y + h)), float) / 255)
    used = used_mask(info)
    u = 1 - used.mean()
    if u < .01:
        return img
    sk = lin(np.array(ImageColor.getrgb(SKIN), float) / 255)
    seen_mean = a[used].mean(0)
    fill = np.clip((sk / SEEN - seen_mean * (1 - u)) / u, 0, 1)
    a[~used] = fill
    img.paste(Image.fromarray(np.uint8(np.round(srgb(a) * 255))), (x, y))
    print(info['part'], 'unused %.3f' % u, 'fill', np.round(srgb(fill) * 255))
    return img


def even_skin(img, head):
    x, y, w, h = head['rect']
    a = np.asarray(img.crop((x, y, x + w, y + h)), float)
    sk = np.array(ImageColor.getrgb(SKIN), float)
    L = a @ [.3, .55, .15]
    Ls = sk @ [.3, .55, .15]
    yy, xx = np.mgrid[:h, :w]
    mx, my = head['face_marks']['mouth'][0] - x, head['face_marks']['mouth'][1] - y
    mouth = (np.abs(xx - mx) < 7) & (np.abs(yy - my) < 4)
    shade = np.clip(L / Ls, .9, 1.05)[..., None]
    out = np.where(mouth[..., None], a, sk * shade)
    edge = (xx < 7) | (xx > w - 8)
    out = np.where(edge[..., None], sk * .9, out)
    img.paste(Image.fromarray(np.uint8(np.clip(out, 0, 255))), (x, y))
    return img


def ear_paint(img, ears):
    x, y, w, h = ears['rect']
    sk = np.array(ImageColor.getrgb(SKIN), float)
    yy, xx = np.mgrid[:h, :w].astype(float)
    edge = np.minimum(np.minimum(xx, w - 1 - xx), np.minimum(yy, h - 1 - yy))
    d = np.hypot((xx - w * .5) / (w * .5), (yy - h * .5) / (h * .5))
    v = np.where(edge < 2, 1.45, .8 - .12 * np.clip(1 - d, 0, 1))
    img.paste(Image.fromarray(np.uint8(np.clip(sk * v[..., None], 0, 255))), (x, y))
    return img


def wings(img, head):
    x0, y0 = head['rect'][:2]
    fm = head['face_marks']
    mid = head['rect'][2] / 2 + x0
    d = ImageDraw.Draw(img)
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx, cy = ex + ew / 2, ey + eh / 2
        s = -1 if cx < mid else 1
        ox = cx + s * 7.6
        d.polygon([(cx + s * 3, cy - 7.4), (ox + s * 2.6, cy - 6.6), (ox + s * 1.2, cy - 3.6), (cx + s * 4.5, cy - 5.4)], fill=(22, 12, 8))
    return img


def blush(img, head):
    fm = head['face_marks']
    mid = head['rect'][2] / 2 + head['rect'][0]
    for key in ('eye_on_image_left', 'eye_on_image_right'):
        ex, ey, ew, eh = fm[key]
        cx = ex + ew / 2 + (-4 if ex + ew / 2 < mid else 4)
        cy = ey + eh + 3
        for dx, dy in ((0, 0), (1, 0), (0, 1), (-1, 0), (0, -1)):
            p = (int(cx) + dx, int(cy) + dy)
            o = img.getpixel(p)
            img.putpixel(p, tuple(int(a * .6 + b * .4) for a, b in zip(o, (196, 70, 58))))
    return img


def lips(img, mouth):
    x, y = mouth['rect'][:2]
    for i in range(1):
        fx = x + 24 * i
        for px in range(4, 10):
            img.putpixel((fx + px, y + 4), (150, 52, 44))
        for px in range(5, 9):
            img.putpixel((fx + px, y + 3), (104, 34, 28))
            img.putpixel((fx + px, y + 5 + (i > 0)), (176, 74, 62))
        if i == 0:
            img.putpixel((fx + 6, y + 3), (236, 228, 214))
            img.putpixel((fx + 7, y + 3), (236, 228, 214))
    return img


def marks(img, parts):
    h = parts['head']
    img = even_skin(img, h)
    img = big_eyes(img, h, rx=7.4, ry=6.8, apart=.4, flat=True, rim=1.1, lid=1.8)
    img = wings(img, h)
    img = brows(img, h, lift=8.0, thick=1.9, tilt=7.0)
    img = blush(img, h)
    img = lips(img, parts['mouth'])
    nx, ny = h['face_marks']['nose'][0], h['face_marks']['nose'][1]
    sk = ImageColor.getrgb(SKIN)
    for dx in (-1, 1):
        img.putpixel((int(nx) + dx, int(ny) + 1), tuple(int(c * .62) for c in sk))
    img.putpixel((int(nx), int(ny) - 1), tuple(min(255, int(c * 1.12)) for c in sk))
    img = ear_paint(img, parts['ears'])
    b = parts['beard']
    bx, by, bw, bh = b['rect']
    img.paste(hair_crop(img.crop((bx, by, bx + bw, by + bh)), BEARD, seed=9), (bx, by))
    img = calibrate(img, h)
    img = calibrate(img, parts['ears'])
    return img


paint(HERE, skin=SKIN, hair=HAIR, iris='#e8b818',
      face=dict(smile=0, brow_tilt=.8, brow_weight=.6, lash=1.0, eye_open=1.0, contrast=1.05), hair_style=hair_crop, extra=marks)
