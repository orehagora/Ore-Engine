"""Judging sheet for a batch of head parts (head-part agent's helper).
python tools/_p_sheet.py <rows.json> <shots dir> <out png> <title>
rows.json: [{"name": "p_wizhat", "ref": [ref png, [x0, y0, x1, y1]], "shots": ["wizhat_0", ...], "score": 9, "note": "..."}]
Each row: Worker reference crop | the part on its donor (front, three-quarter, side) | grafted on others, then the
name, the proposed score and what is still off."""
import json, os, sys, textwrap
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pregen_sheets import font  # noqa: E402

rows, shots, out, title = json.load(open(sys.argv[1], encoding="utf-8")), sys.argv[2], sys.argv[3], sys.argv[4]
W, H, REF_W, TXT = 192, 240, 432, 330
img = Image.new("RGB", (REF_W + 6 * (W + 4) + TXT, 50 + len(rows) * (H + 8)), "#1d1a22")
d = ImageDraw.Draw(img)
d.text((12, 12), title, fill="#ffd98a", font=font(22))
for i, r in enumerate(rows):
    y = 50 + i * (H + 8)
    ref = Image.open(r["ref"][0]).convert("RGB").crop(tuple(r["ref"][1]))
    s = min(REF_W / ref.width, H / ref.height)
    img.paste(ref.resize((int(ref.width * s), int(ref.height * s)), Image.LANCZOS), (0, y))
    for k, sh in enumerate(r["shots"][:6]):
        p = os.path.join(shots, sh + ".png")
        if os.path.exists(p):
            img.paste(Image.open(p).convert("RGB").resize((W, H), Image.LANCZOS), (REF_W + 4 + k * (W + 4), y))
    tx = REF_W + 6 * (W + 4) + 8
    d.text((tx, y + 4), r["name"], fill="#ffffff", font=font(20))
    d.text((tx, y + 30), "proposed %s/10" % r["score"], fill="#9fe39f" if r["score"] >= 9 else "#ff9f8f", font=font(20))
    for j, line in enumerate(textwrap.wrap(r["note"], 34)[:8]):
        d.text((tx, y + 60 + j * 20), line, fill="#e8e4dc", font=font(16))
img.save(out)
print(out)
