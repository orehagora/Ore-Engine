"""Judging sheet for keyword builds: 12 cells, each = the base preset | the result, labelled with the prompt and what
the engine said it built.
python tools/_keyword_sheet.py <built.json> <shots dir (holding streamer/index.json)> <out png> <title>"""
import json, os, sys, textwrap
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pregen_sheets import font  # noqa: E402

built, shots, out, title = json.load(open(sys.argv[1], encoding="utf-8"))["streamer"], sys.argv[2], sys.argv[3], sys.argv[4]
files = json.load(open(os.path.join(shots, "streamer", "index.json"), encoding="utf-8"))
keys = sorted(built)
pairs = [(keys[i], keys[i + 1]) for i in range(0, len(keys), 2)]  # "NN a base: x" sorts before "NN b prompt"
W, H, COLS, LABEL = 200, 250, 3, 70
cell = 2 * W + 4
img = Image.new("RGB", (COLS * (cell + 12) + 12, 50 + ((len(pairs) + COLS - 1) // COLS) * (H + LABEL + 12)), "#1d1a22")
d = ImageDraw.Draw(img)
d.text((12, 12), title, fill="#ffd98a", font=font(22))
for n, (b, p) in enumerate(pairs):
    x, y = 12 + (n % COLS) * (cell + 12), 50 + (n // COLS) * (H + LABEL + 12)
    for k, key in enumerate((b, p)):
        f = os.path.join(shots, "streamer", files.get(key, ""))
        if files.get(key) and os.path.exists(f):
            img.paste(Image.open(f).convert("RGB").resize((W, H), Image.LANCZOS), (x + k * (W + 4), y))
    d.text((x, y + H + 4), p[5:], fill="#ffffff", font=font(18))
    for j, line in enumerate(textwrap.wrap(built[p].get("note", ""), 52)[:2]):
        d.text((x, y + H + 28 + j * 18), line, fill="#c8c4bc", font=font(14))
img.save(out)
print(out)
