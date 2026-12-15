"""Side-by-side judging sheets: Worker reference cell (left) and the in-game shot (right), 12 pairs per sheet.

    python tools/pregen_judge.py streamer       # library/pregen/judge/streamer_judge_NN.png + index.json
    python tools/pregen_judge.py room|game      # 6 pairs per sheet, from refs/<area>_plan.json

Proposed scores come from library/pregen/judge/scores*.json {prompt: [score, reason, part]} (hand-written by the
judging agent, one file per sheet; empty until scored). Sheet NN shows the prompts of reference sheet NN in the same cell order.
"""
import json
import os
import sys
import textwrap

from PIL import Image, ImageDraw

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pregen_sheets import font  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PRE = os.path.join(ROOT, "library", "pregen")
OUT = os.path.join(PRE, "judge")
WIDTH = 1920
BG = (88, 100, 125)


def fit(path, w, h):
    box = Image.new("RGB", (w, h), BG)
    if path and os.path.exists(path):
        im = Image.open(path).convert("RGB")
        s = min(w / im.width, h / im.height)
        im = im.resize((round(im.width * s), round(im.height * s)), Image.LANCZOS)
        box.paste(im, ((w - im.width) // 2, (h - im.height) // 2))
    return box


def sheet(rows, cols, path, title, pic_w, pic_h):
    pw = WIDTH // cols
    cell_h = pic_h + 4 * 21 + 14
    out = Image.new("RGB", (WIDTH, 50 + (len(rows) + cols - 1) // cols * cell_h), "#1d1a22")
    d = ImageDraw.Draw(out)
    d.text((14, 12), title, fill="#ffd98a", font=font(24))
    for i, r in enumerate(rows):
        x, y = (i % cols) * pw + 8, 50 + (i // cols) * cell_h
        out.paste(fit(r["ref"], pic_w, pic_h), (x, y))
        out.paste(fit(r["shot"], pic_w, pic_h), (x + pic_w + 4, y))
        d.text((x + pic_w + 8, y + 2), str(i + 1), fill="#ffffff", font=font(18))
        ty = y + pic_h + 4
        for line in textwrap.wrap(r["prompt"], 2 * pic_w // 10)[:2]:
            d.text((x, ty), line, fill="#f2eee6", font=font(18))
            ty += 21
        mine = r.get("mine")
        col = "#9fe39f" if mine is not None and mine >= 9 else "#ff9f8f" if mine is not None else "#cccccc"
        note = "maker %s  |  mine %s" % (r["maker"], "-" if mine is None else mine)
        if r.get("reason"):
            note += ": " + r["reason"]
        for line in textwrap.wrap(note, 2 * pic_w // 9)[:2]:
            d.text((x, ty), line, fill=col, font=font(16))
            ty += 20
    out.save(path)


def main():
    area = sys.argv[1] if len(sys.argv) > 1 else "streamer"
    os.makedirs(OUT, exist_ok=True)
    scores = {}  # scores.json or scores_*.json (one file per judged sheet)
    for f in sorted(os.listdir(OUT)):
        if f.startswith(("scores", "area_scores")) and f.endswith(".json"):  # area_scores_*: rooms, games
            scores.update(json.load(open(os.path.join(OUT, f), encoding="utf-8")))
    shots_dir = os.path.join(PRE, "shots", area)
    shots = json.load(open(os.path.join(shots_dir, "index.json"), encoding="utf-8"))
    plan_name = "plan.json" if area == "streamer" else area + "_plan.json"
    plan = json.load(open(os.path.join(PRE, "refs", plan_name), encoding="utf-8"))
    ip = os.path.join(OUT, "index.json")
    index = json.load(open(ip, encoding="utf-8")) if os.path.exists(ip) else []
    index = [e for e in index if e.get("area", "streamer") != area]
    per, cols, pw, ph = (12, 4, 232, 290) if area == "streamer" else (6, 2, 472, 354)
    for n, cells in enumerate(plan, 1):
        rows = []
        for i, c in enumerate(cells):
            ref = os.path.join(PRE, "refs", "cells", c.get("file", "") or "") if c.get("file") else None
            if area == "streamer":
                from pregen_refs import slug
                ref = os.path.join(PRE, "refs", "cells", slug(c["prompt"]) + ".png")
            s = scores.get(c["prompt"], [None, "", ""])
            rows.append({"prompt": c["prompt"], "maker": c["maker"], "ref": ref,
                         "shot": os.path.join(shots_dir, shots[c["prompt"]]) if c["prompt"] in shots else None,
                         "mine": s[0], "reason": s[1]})
            index.append({"area": area, "prompt": c["prompt"], "sheet": "%s_judge_%02d.png" % (area, n), "pair": i + 1,
                          "maker": c["maker"], "mine": s[0], "reason": s[1], "part": s[2] if len(s) > 2 else ""})
        if not all(r["ref"] and os.path.exists(r["ref"]) for r in rows):
            print("sheet %02d: references not ready, skipped" % n)
            continue
        sheet(rows, cols, os.path.join(OUT, "%s_judge_%02d.png" % (area, n)),
              "%s judge %d   left: Worker reference   right: in game   (maker score | proposed score: reason)" % (area, n), pw, ph)
        print("%s_judge_%02d.png" % (area, n))
    json.dump(index, open(ip, "w", encoding="utf-8"), indent=1)


if __name__ == "__main__":
    main()
