# python review.py out.png name1 name2 ...  -> one picture: per model front, q, side, back, wireframe and its texture
import sys, os, json
from PIL import Image, ImageDraw
B = r'assets\_build'
out, names = sys.argv[1], sys.argv[2:]; TH = int(os.environ.get('TH', 230)); CW = int(os.environ.get('CW', 170)); cols = 2 if len(names) > 3 else 1; strips = []
for n in names:
    d = os.path.join(B, n); ims = []
    al = [Image.open(os.path.join(d, 'renders', v + '.png')).convert('RGBA') for v in ('front', 'q', 'side', 'back', 'wfront')]
    for im in al:
        im = Image.alpha_composite(Image.new('RGBA', im.size, (90, 97, 115, 255)), im).convert('RGB').crop(im.getchannel('A').getbbox() or (0, 0, im.width, im.height)); k = min(CW / im.width, (TH - 14) / im.height)
        c = Image.new('RGB', (CW, TH), (90, 97, 115)); im = im.resize((max(1, int(im.width * k)), max(1, int(im.height * k))), Image.LANCZOS); c.paste(im, ((CW - im.width) // 2, TH - im.height)); ims.append(c)
    t = Image.open(os.path.join(d, 'texture.png')).convert('RGB'); k = min(TH / t.height, 260 / t.width); ims.append(t.resize((int(t.width * k), int(t.height * k)), Image.NEAREST))
    s = Image.new('RGB', (sum(i.width for i in ims) + 4, TH), (30, 30, 30)); x = 0
    for i in ims: s.paste(i, (x, 0)); x += i.width
    st = json.load(open(os.path.join(d, 'stats.json'))); ImageDraw.Draw(s).text((4, 2), '%s  %d tris  %.2f x %.2f x %.2f m' % (n, st['tris'], st['width'], st['height'], st['depth']), fill=(255, 255, 0))
    strips.append(s)
w = max(s.width for s in strips); rows = (len(strips) + cols - 1) // cols
sheet = Image.new('RGB', (w * cols, TH * rows), (30, 30, 30))
for i, s in enumerate(strips): sheet.paste(s, ((i % cols) * w, (i // cols) * TH))
sheet.save(out); print(sheet.size)
