"""Picture Maker reference contact sheets (4 x 3 cells, PS1 style) for the pre-generated streamer prompts.

    python tools/pregen_refs.py plan            # writes library/pregen/refs/plan.json (12 prompts per sheet)
    python tools/pregen_refs.py run [first] [last]   # asks Picture Maker for each missing sheet, one at a time, then cuts cells
    python tools/pregen_refs.py cut NN          # re-cut one sheet into refs/cells/<slug>.png
    python tools/pregen_refs.py redo NN         # delete and remake one sheet

Order: maker scores 9-10 first, then 7-8. Descriptions use the answer's rewrite (generic traits) and its
`missing` parts; a name prompt never sends the name. index.json maps prompt -> {sheet, cell, desc, maker}.
"""
import json
import os
import re
import subprocess
import sys
import time

from PIL import Image

from ore_picture import generate
from ore_usage import data_root

LIBRARY = os.environ.get("STREAM_LIBRARY") or data_root() / "library"
PRE = os.path.join(LIBRARY, "pregen")
REFS = os.path.join(PRE, "refs")
CELLS = os.path.join(REFS, "cells")
COLS, ROWS = 4, 3
DROP = {"streamer", "cosy", "non-human", "action-adventure"}  # tags that say nothing about the look


def slug(p):
    return re.sub(r"[^a-z0-9]+", "_", p.lower()).strip("_")


def desc(p, a):
    tags = [t.strip() for t in a.get("rewrite", "").split(",") if t.strip() and t.strip() not in DROP]
    d = ", ".join(tags)
    if a.get("missing"):
        d += "; also " + ", ".join(a["missing"])
    if not a.get("_cat", "").startswith("name"):
        d = "%s (%s)" % (p, d)
    return d.replace('"', "'")


def plan():
    ans = json.load(open(os.path.join(PRE, "answers", "streamer.json"), encoding="utf-8"))
    shots = json.load(open(os.path.join(PRE, "shots", "streamer", "index.json"), encoding="utf-8"))
    items = [(p, a) for p, a in ans.items() if a.get("_score", 0) >= 7 and p in shots]
    items.sort(key=lambda x: 0 if x[1]["_score"] >= 9 else 1)  # stable: 9-10 first, then 7-8
    sheets = []
    for s in range(0, len(items), COLS * ROWS):
        sheets.append([{"prompt": p, "desc": desc(p, a), "maker": a["_score"]} for p, a in items[s:s + COLS * ROWS]])
    os.makedirs(REFS, exist_ok=True)
    json.dump(sheets, open(os.path.join(REFS, "plan.json"), "w", encoding="utf-8"), indent=1)
    print(len(items), "prompts,", len(sheets), "sheets")


def request(n, cells):
    lines = " ".join("Cell %d: %s." % (i + 1, c["desc"]) for i, c in enumerate(cells))
    return ("Landscape 3:2 contact "
            "sheet: a grid of 4 columns by 3 rows of 12 equal cells separated by thin black lines, numbered 1 to 12 left to "
            "right then top to bottom with a small white number in the top-left corner of each cell and no other text. Each "
            "cell is a different ORIGINAL character (not a real person, not a known character, no logos, no writing) made as "
            "a late-1990s PlayStation 1 era low-poly 3D model, Final Fantasy 8 class: about 800 triangles, chunky polygons, "
            "small low-resolution pixelated textures, flat lighting. Every cell shows the same framing: a bust from the chest "
            "up, facing the camera, centred, on a plain grey-blue background. Match each description exactly: hair shape and "
            "colour, facial hair, headwear, build, skin, clothing and its colours, and the one prop if one is named (held in "
            "frame). %s" % lines)


def cut(n):
    sheets = json.load(open(os.path.join(REFS, "plan.json"), encoding="utf-8"))
    path = os.path.join(REFS, "streamer_ref_%02d.png" % n)
    im = Image.open(path).convert("RGB")
    w, h = im.size
    cw, ch = w / COLS, h / ROWS
    pad = 0.02  # trims the black grid lines
    os.makedirs(CELLS, exist_ok=True)
    idx_path = os.path.join(REFS, "index.json")
    idx = json.load(open(idx_path, encoding="utf-8")) if os.path.exists(idx_path) else {}
    for i, c in enumerate(sheets[n - 1]):
        x, y = (i % COLS) * cw, (i // COLS) * ch
        box = (round(x + cw * pad), round(y + ch * pad), round(x + cw * (1 - pad)), round(y + ch * (1 - pad)))
        im.crop(box).save(os.path.join(CELLS, slug(c["prompt"]) + ".png"))
        idx[c["prompt"]] = {"sheet": "streamer_ref_%02d.png" % n, "cell": i + 1, "desc": c["desc"], "maker": c["maker"],
                            "file": "cells/" + slug(c["prompt"]) + ".png"}
    json.dump(idx, open(idx_path, "w", encoding="utf-8"), indent=1)


def make(n, cells):
    path = os.path.join(REFS, "streamer_ref_%02d.png" % n)
    for attempt in range(2):
        t = time.time()
        with open(os.path.join(REFS, "streamer_ref_%02d_log.txt" % n), "w", encoding="utf-8") as log:
            generate(request(n, cells), path, width=1152, height=768, log=log)
        ok = os.path.exists(path)
        print("sheet %02d attempt %d: %s in %ds" % (n, attempt + 1, "ok" if ok else "MISSING", time.time() - t), flush=True)
        if ok:
            cut(n)
            return True
    return False


SCENE = {
    "room": "the view from a webcam on a desk in a small bedroom: a plain young streamer sits in a black gaming chair in "
            "the centre foreground with a keyboard and mouse at the bottom edge, and the room fills the background behind "
            "them. The room is",
    "game": "a first-person view at eye height, walking along an endless open outdoor game world under the sky, no hands "
            "or weapon in view, no interface. The world is",
}


def area_run(area):
    """Rooms and games: refs/<area>_plan.json [[{prompt, desc, maker}] x6], 3 x 2 cells per sheet."""
    pp = os.path.join(REFS, area + "_plan.json")
    sheets = json.load(open(pp, encoding="utf-8"))
    for n, cells in enumerate(sheets, 1):
        name = "%s_ref_%02d.png" % (area, n)
        path = os.path.join(REFS, name)
        lines = " ".join("Cell %d: %s %s." % (i + 1, SCENE[area], c["desc"]) for i, c in enumerate(cells))
        req = ("Landscape 3:2 contact sheet: a grid of 3 columns "
               "by 2 rows of 6 equal cells separated by thin black lines, numbered 1 to 6 left to right then top to bottom "
               "with a small white number in the top-left corner of each cell and no other text, no logos. Each cell is a "
               "late-1990s PlayStation 1 era low-poly 3D game screenshot: chunky polygons, small low-resolution pixelated "
               "textures, flat painted lighting, slight fog. %s"
               % lines)
        for attempt in range(2):
            if os.path.exists(path):
                break
            with open(os.path.join(REFS, name.replace(".png", "_log.txt")), "w", encoding="utf-8") as log:
                generate(req, path, width=1152, height=768, log=log)
            print(name, "ok" if os.path.exists(path) else "MISSING", flush=True)
        if not os.path.exists(path):
            continue
        im = Image.open(path).convert("RGB")
        cw, ch = im.width / 3, im.height / 2
        os.makedirs(CELLS, exist_ok=True)
        for i, c in enumerate(cells):
            x, y = (i % 3) * cw, (i // 3) * ch
            c["file"] = "%s_%s.png" % (area, slug(c["prompt"]))
            im.crop((round(x + cw * .02), round(y + ch * .02), round(x + cw * .98), round(y + ch * .98))).save(os.path.join(CELLS, c["file"]))
    json.dump(sheets, open(pp, "w", encoding="utf-8"), indent=1)


def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else "run"
    if cmd == "plan":
        return plan()
    if cmd in ("room", "game"):
        return area_run(cmd)
    sheets = json.load(open(os.path.join(REFS, "plan.json"), encoding="utf-8"))
    if cmd == "cut":
        return cut(int(sys.argv[2]))
    if cmd == "redo":
        n = int(sys.argv[2])
        p = os.path.join(REFS, "streamer_ref_%02d.png" % n)
        if os.path.exists(p):
            os.remove(p)
        return make(n, sheets[n - 1])
    first = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    last = int(sys.argv[3]) if len(sys.argv) > 3 else len(sheets)
    for n in range(first, last + 1):
        if not os.path.exists(os.path.join(REFS, "streamer_ref_%02d.png" % n)):
            make(n, sheets[n - 1])


if __name__ == "__main__":
    main()
