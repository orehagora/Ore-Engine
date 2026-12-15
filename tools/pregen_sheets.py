"""Labelled contact sheets of the pre-generated prompts (pictures from tools/pregen_shots.gd).

    python tools/pregen_sheets.py [built.json] [shots dir] [sheets dir]

Each cell: the picture, the prompt underneath, its score (and the game's title). About 6 columns, 1920 px wide.
Sheets per group: streamers_NN (descriptive), names_NN (pop-culture lookalikes), rooms_NN, games_NN. Writes
library/pregen/sheets.json {area: {prompt: sheet file}} for LIST.md.
"""
import json
import os
import re
import sys
import textwrap

from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PRE = os.path.join(ROOT, "library", "pregen")
WIDTH, COLS, PER_SHEET = 1920, 6, 36
BAR = 8  # out of 10: a preset needs 8 or more (owner, 25 Nov 2026)
OWN = ("streamers_", "names_", "rooms_", "games_")  # the sheets this tool makes (others, e.g. forest_*, are left alone)


def font(size):
    for f in ["arialbd.ttf", "arial.ttf", "DejaVuSans.ttf"]:
        try:
            return ImageFont.truetype(f, size)
        except OSError:
            pass
    return ImageFont.load_default()


def sheet(cells, path, title):
    cw = WIDTH // COLS
    pic_w = cw - 16
    big, small = font(17), font(14)
    rows = []
    for img_path, text, note in cells:
        im = Image.open(img_path).convert("RGB") if img_path and os.path.exists(img_path) else Image.new("RGB", (240, 300), "#400")
        im = im.resize((pic_w, round(im.height * pic_w / im.width)), Image.NEAREST)
        rows.append((im, textwrap.wrap(text, 30)[:4], note))
    pic_h = max(r[0].height for r in rows)
    cell_h = pic_h + 8 + 4 * 21 + 20
    nrows = (len(rows) + COLS - 1) // COLS
    out = Image.new("RGB", (WIDTH, 50 + nrows * cell_h), "#1d1a22")
    d = ImageDraw.Draw(out)
    d.text((14, 12), title, fill="#ffd98a", font=font(24))
    for i, (im, lines, note) in enumerate(rows):
        x, y = (i % COLS) * cw + 8, 50 + (i // COLS) * cell_h
        out.paste(im, (x, y))
        for j, line in enumerate(lines):
            d.text((x, y + pic_h + 6 + j * 21), line, fill="#f2eee6", font=big)
        d.text((x, y + pic_h + 6 + len(lines) * 21), note, fill="#9fe39f", font=small)
    out.save(path)


def main():
    built = json.load(open(sys.argv[1] if len(sys.argv) > 1 else os.path.join(PRE, "built.json"), encoding="utf-8"))
    shots = sys.argv[2] if len(sys.argv) > 2 else os.path.join(PRE, "shots")
    out = sys.argv[3] if len(sys.argv) > 3 else os.path.join(PRE, "sheets")
    os.makedirs(out, exist_ok=True)
    for f in os.listdir(out):
        if f.endswith(".png") and f.startswith(OWN):
            os.remove(os.path.join(out, f))
    where = {}
    for area, groups in [("streamer", [("streamers", lambda c: not c.startswith("name")), ("names", lambda c: c.startswith("name"))]),
                         ("room", [("rooms", lambda c: True)]), ("game", [("games", lambda c: True)])]:
        index_path = os.path.join(shots, area, "index.json")
        files = json.load(open(index_path, encoding="utf-8")) if os.path.exists(index_path) else {}
        where[area] = {}
        for name, keep in groups:
            items = [(p, v) for p, v in built.get(area, {}).items() if keep(v.get("cat", "")) and v.get("score", 0) >= BAR]
            for s in range(0, len(items), PER_SHEET):
                part = items[s:s + PER_SHEET]
                fname = "%s_%02d.png" % (name, s // PER_SHEET + 1)
                cells = []
                for p, v in part:
                    note = "%s/10  %s" % (v.get("score", "?"), v.get("cat", ""))
                    if area == "game":
                        note += "  \"%s\"" % v["rec"].get("title", "")
                    cells.append((os.path.join(shots, area, files.get(p, "")) if files.get(p) else None, p, note))
                    where[area][p] = fname
                sheet(cells, os.path.join(out, fname), "%s %d  (%s)" % (name, s // PER_SHEET + 1, "prompt / score out of 10 / category"))
                print(fname, len(part))
    json.dump(where, open(os.path.join(PRE, "sheets.json"), "w", encoding="utf-8"), indent=1)
    write_lists(built, where)


# Ideas never written as answers (policy or a missing system), listed in NOT_MADE.md with the scored rejects.
SKIPPED = """## Not attempted
- Named video game characters and game/platform avatars (policy): only original archetypes were made ("blocky miner
  with a pickaxe", "cheerful plumber", "armoured space soldier", ...). No record is saved under a game's name.
- Minors and characters who are minors (e.g. most teen anime/TV leads), private people, and anyone not depictable
  neutrally from generic traits.
- Public figures whose look is mostly a face or a mask the kit cannot show (sunglasses on a moustached face, painted
  faces, full masks): the lookalike would only be "a man with short hair".
- Games needing a mechanic the walking sim lacks (racing, shooting, fighting, puzzles) or a world the endless
  generator cannot make: space / starfield sky, indoor levels (hospital corridors, sewers, dungeons with ceilings),
  underwater, hills and mountains, lava, the sea.
"""


def write_lists(built, where):
    """LIST.md (every saved prompt) and NOT_MADE.md (every answer under BAR, with the missing parts)."""
    names = {"streamer": "Streamers", "room": "Rooms", "game": "Games"}
    lines, counts = [], []
    for area in ["streamer", "room", "game"]:
        items = {p: v for p, v in built.get(area, {}).items() if v.get("score", 0) >= BAR}
        cats = {}
        for p, v in items.items():
            cats.setdefault(v.get("cat", ""), []).append((p, v))
        n_alias = sum(len(v.get("aliases", [])) for v in items.values())
        counts.append("- %s: %d prompts + %d aliases = %d records" % (names[area], len(items), n_alias, len(items) + n_alias))
        lines.append("\n## %s\n" % names[area])
        for cat in sorted(cats, key=lambda c: (c.startswith("name"), c)):
            lines.append("\n### %s (%d)\n" % (cat, len(cats[cat])))
            for p, v in cats[cat]:
                extra = ""
                if v.get("aliases"):
                    extra += "; aliases: " + ", ".join(v["aliases"])
                if v.get("local_aliases"):
                    extra += "; already understood locally (no record needed): " + ", ".join(v["local_aliases"])
                title = " \"%s\"" % v["rec"].get("title", "") if area == "game" else ""
                lines.append("- **%s**%s: %s/10, sheet %s%s" % (p, title, int(v.get("score", 0)), where.get(area, {}).get(p, "-"), extra))
    head = ["# Pre-generated prompts", "", "Saved in library/prompts.json as `\"by\": \"claude\"` records (no API call ever needed for these words).",
            "Rebuild: see SKILL.md \"Pre-generated prompts\". Scores are out of 10 for \"has the qualities of the prompt\",",
            "judged from what the game built and the sheets in library/pregen/sheets/. Only %d+ is saved." % BAR, ""] + counts
    open(os.path.join(PRE, "LIST.md"), "w", encoding="utf-8").write("\n".join(head + lines) + "\n")
    out, parts = ["# Not made (scored under %d)" % BAR, "", "Each was written as an answer, built and judged; the parts named are what is",
                  "missing from the library (the shopping list for new meshes). Rerun the build after new meshes arrive.", ""], {}
    for area in ["streamer", "room", "game"]:
        ans = json.load(open(os.path.join(PRE, "answers", area + ".json"), encoding="utf-8"))
        low = [(p, a) for p, a in ans.items() if a.get("_score", 0) < BAR or a.get("_unjudged")]
        out.append("\n## %s (%d)\n" % (names[area], len(low)))
        for p, a in low:
            out.append("- **%s** (%s/10): missing %s" % (p, a.get("_score"), ", ".join(a.get("missing", [])) or "a closer body or part"))
            for m in a.get("missing", []):
                parts[m] = parts.get(m, 0) + 1
    out.append("\n## Shopping list (missing part: how many rejected prompts need it)\n")
    out += ["- %s: %d" % (m, n) for m, n in sorted(parts.items(), key=lambda x: -x[1])]
    open(os.path.join(PRE, "NOT_MADE.md"), "w", encoding="utf-8").write("\n".join(out) + "\n\n" + SKIPPED)


if __name__ == "__main__":
    main()
