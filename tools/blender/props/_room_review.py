# Compact review picture of built props: python _review.py <out.png> name1 name2 ...   (q, front, side, back, wire, texture per row)
import sys, os
from PIL import Image, ImageDraw
B = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', '_build'); C = 230
out, names = sys.argv[1], sys.argv[2:]; sheet = Image.new('RGB', (C * 6, C * len(names)), (90, 97, 115))
for j, n in enumerate(names):
    for i, v in enumerate(('q', 'front', 'side', 'back', 'wfront', 'tex')):
        im = Image.open(os.path.join(B, n, 'texture.png' if v == 'tex' else os.path.join('renders', v + '.png'))).convert('RGBA')
        if v != 'tex': im = im.crop(im.getbbox() or (0, 0, 4, 4))
        k = min((C - 8) / im.width, (C - 8) / im.height); im = im.resize((max(1, int(im.width * k)), max(1, int(im.height * k))), Image.NEAREST if v == 'tex' or k > 1 else Image.LANCZOS)
        sheet.paste(im, (i * C + (C - im.width) // 2, j * C + (C - im.height) // 2), im)
    ImageDraw.Draw(sheet).text((4, j * C + 2), n, fill=(255, 255, 0))
sheet.save(out)
