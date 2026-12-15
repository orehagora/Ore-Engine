"""Review picture for an h_* build: front, three-quarter, side, back and the face close-up side by side.
python _h_look.py h_name [...]        -> assets/_build/actors/<name>/_look.png
python _h_look.py --contact           -> assets/_build/actors/_h_contact.png (every h_* _look.png, labelled)"""
import os, sys, glob
from PIL import Image, ImageDraw
ROOT = r'assets\_build\actors'
BG = (88, 96, 112)


def trimmed(path):
    im = Image.open(path).convert('RGBA'); return im.crop(im.getbbox())


def look(name):
    r = os.path.join(ROOT, name, 'renders')
    views = [trimmed(os.path.join(r, v + '.png')) for v in ('front', 'q', 'side', 'back')]
    H = 600; views = [v.resize((max(1, round(v.width * H / v.height)), H), Image.LANCZOS) for v in views]
    face = trimmed(os.path.join(r, 'face.png')); face = face.resize((round(face.width * 300 / face.height), 300), Image.LANCZOS)
    ff = trimmed(os.path.join(r, 'face_front.png')); ff = ff.resize((round(ff.width * 300 / ff.height), 300), Image.LANCZOS)
    W = sum(v.width for v in views) + max(face.width, ff.width) + 30 * 6
    img = Image.new('RGB', (W, H + 40), BG); x = 30
    for v in views: img.paste(v, (x, 20), v); x += v.width + 30
    img.paste(face, (x, 20), face); img.paste(ff, (x, 20 + 300), ff)
    img.save(os.path.join(ROOT, name, '_look.png')); print('look', name, img.size)


def contact():
    files = sorted(glob.glob(os.path.join(ROOT, 'h_*', '_look.png')))
    cells = []
    for f in files:
        im = Image.open(f).convert('RGB'); im = im.resize((round(im.width * 300 / im.height), 300), Image.LANCZOS)
        d = ImageDraw.Draw(im); d.text((8, 6), os.path.basename(os.path.dirname(f)), fill=(255, 255, 255)); cells.append(im)
    cols = 3; w = max(c.width for c in cells); rows = (len(cells) + cols - 1) // cols
    sheet = Image.new('RGB', (w * cols, 300 * rows), BG)
    for i, c in enumerate(cells): sheet.paste(c, ((i % cols) * w, (i // cols) * 300))
    sheet.save(os.path.join(ROOT, '_h_contact.png')); print('contact', len(cells), sheet.size)


if __name__ == '__main__':
    if sys.argv[1:] == ['--contact']: contact()
    else:
        for n in sys.argv[1:]: look(n)
