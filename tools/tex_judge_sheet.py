import sys
from PIL import Image, ImageDraw
S = sys.argv[1]
ref = Image.open('library/refs/tex_blocks6.png').convert('RGB')
cells = {'melt': (0, 0), 'slag': (1, 0), 'door': (2, 0), 'wheat': (0, 1), 'ladder': (1, 1), 'glass': (2, 1)}
texs = {'melt': ['melt'], 'slag': ['slag'], 'door': ['door'], 'wheat': ['wheat_0', 'wheat_1', 'wheat_2', 'wheat_3'], 'ladder': ['ladder'], 'glass': ['glass']}
keys = {'melt': 'melt', 'slag': 'slag', 'wheat': 'wheat_0..wheat_3', 'door': 'door, door_open, door_z, door_z_open', 'ladder': 'ladder, ladder_z', 'glass': 'glass'}
names = ['melt', 'slag', 'wheat', 'door', 'ladder', 'glass']; R = 400; C = (100, 0, 1180, 580); G = (int(R * (C[2] - C[0]) / (C[3] - C[1])), R)
W = 20 + R + 12 + G[0] + 12 + 200 + 20; sh = Image.new('RGB', (W, len(names) * (R + 40) + 40), (44, 46, 52)); d = ImageDraw.Draw(sh)
d.text((20, 10), 'Block textures: Worker reference | in game (about two blocks away, game-only view) | the grey texture as stored (tinted in game; black = cut out)', fill=(240, 240, 240))
for k, n in enumerate(names):
    y = 40 + k * (R + 40); cx, cy = cells[n]
    sh.paste(ref.crop((cx * 512 + 4, cy * 512 + 4, cx * 512 + 508, cy * 512 + 508)).resize((R, R)), (20, y + 16))
    sh.paste(Image.open(S + '/shots/tex_%s.png' % n).convert('RGB').crop(C).resize(G), (20 + R + 12, y + 16))
    ts = texs[n]
    for j, tn in enumerate(ts):
        s = 200 if len(ts) == 1 else 98
        sh.paste(Image.open('assets/textures/%s.png' % tn).convert('RGB').resize((s, s), Image.NEAREST), (20 + R + 12 + G[0] + 12 + (j % 2) * 102, y + 16 + (j // 2) * 102))
    d.text((20, y), '%s   (blocks.json: %s; assets/textures/%s.png)' % (n.upper(), keys[n], ', '.join(ts)), fill=(255, 220, 120))
sh.save('library/pregen/sheets/tex_judge.png'); print(sh.size)
