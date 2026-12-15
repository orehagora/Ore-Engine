"""Render review candidates, verify selected exports, and publish comparison sheets."""

import argparse
import json
import math
import shutil
import struct
import subprocess
from collections import defaultdict
from pathlib import Path

from PIL import Image, ImageDraw, ImageOps

from model_editor_batch_review import JUDGE, ROOT, font, preview_angle

BACKGROUND = "#131b24"
PANEL = "#1b2a38"
FOREGROUND = "#f1f5f9"
MUTED = "#aac0d1"
OUTPUT = ROOT / "library/pregen/sheets/catalogue_100"


def review_pose(raw, row):
    family, name = row["family"], row["name"]
    yaw = {"Terrain props": -65, "Creatures": -92, "Signs": -18, "Vehicles": 112}.get(family, 0)
    pitch = 20 if family in ("Ground", "Water") or name in (
        "sg_pad", "hz_pit", "fx_splash", "fx_ring", "kit_track_asphalt", "b_pad_octagon",
    ) or name.startswith(("kit_floor_", "kit_platform_")) else 0
    lift = 0.60 if name.startswith("oa_cliff_lip") else 0.16 if name in ("fx_splash", "fx_ring") else 0
    if pitch:
        width, _, depth = row["metadata"]["size"]
        lift = max(lift, 0.5 * math.hypot(width, depth) * math.sin(math.radians(pitch)) + 0.025)
    if name == "na_island":
        lift = 1.6
    if not (yaw or pitch or lift):
        return raw
    raw = preview_angle(raw, yaw)
    if not (pitch or lift):
        return raw
    size = struct.unpack_from("<I", raw, 12)[0]
    data = json.loads(raw[20:20 + size])
    _, y, _, w = data["nodes"][0]["rotation"]
    angle = math.radians(pitch) * 0.5
    sine, cosine = math.sin(angle), math.cos(angle)
    x, z = math.cos(math.radians(35)) * sine, math.sin(math.radians(35)) * sine
    data["nodes"][0]["rotation"] = [x * w - z * y, cosine * y, z * w + x * y, cosine * w]
    data["nodes"][0]["translation"] = [0, lift, 0]
    payload = json.dumps(data, separators=(",", ":")).encode()
    payload += b" " * (-len(payload) % 4)
    binary = raw[20 + size:]
    return struct.pack("<5I", 0x46546c67, 2, 20 + len(payload) + len(binary),
                       len(payload), 0x4e4f534a) + payload + binary


def time_for(row):
    return sum(candidate["elapsed"] + candidate.get("discarded_edit_seconds", 0)
               for candidate in row["candidates"])


def data_for(work, rows):
    data = work / "render_data"
    for subfolder in ("library", "assets", "game/sandbox"):
        (data / subfolder).mkdir(parents=True, exist_ok=True)
    (data / "game/sandbox/creatures.json").write_text("{}", encoding="utf-8")
    index = []
    for row in rows:
        for source in [row["name"]] + [item["name"] for item in row["candidates"]]:
            rel = Path("assets") / row["folder"] / source / (source + ".glb")
            path = (ROOT if source == row["name"] else work) / rel
            destination = data / rel
            metadata = json.loads(path.with_suffix(".json").read_text(encoding="utf-8-sig"))
            index.append(metadata)
            destination.parent.mkdir(parents=True, exist_ok=True)
            posed = review_pose(path.read_bytes(), row)
            if not destination.exists() or destination.read_bytes() != posed:
                destination.write_bytes(posed)
            destination.with_suffix(".json").write_text(json.dumps(metadata), encoding="utf-8")
    (data / "assets/index.json").write_text(json.dumps(index), encoding="utf-8")
    return data


def render(work, data, rows):
    views = work / "views_final"
    views.mkdir(exist_ok=True)
    for start in range(0, len(rows), 8):
        models = [name for row in rows[start:start + 8]
                  for name in [row["name"]] + [candidate["name"] for candidate in row["candidates"]]
                  if not fresh(views / f"{name}.png", data / "assets" / row["folder"] / name / f"{name}.glb")]
        if not models:
            continue
        path = work / f"native_{start}.png"
        cols = min(len(models), 5)
        subprocess.run([str(JUDGE), "--data", str(data), "--judge", "sheet", *models,
                        "--view", "3q", "--cols", str(cols), "--out", str(path)], check=True)
        with Image.open(path) as sheet:
            for i, name in enumerate(models):
                x, y = i % cols * 160, 24 + i // cols * 230
                sheet.crop((x, y + 13, x + 160, y + 186)).convert("RGB").save(views / f"{name}.png")
    return views


def fresh(preview, glb):
    return preview.exists() and preview.stat().st_mtime >= glb.stat().st_mtime


def reference_for(row):
    if not row["reference"]:
        return None
    with Image.open(ROOT / "library/refs" / (row["reference"] + ".png")) as source:
        image = source.convert("RGB")
    crop = row["crop"]
    if not crop:
        return image
    if crop[2] <= 6 and crop[3] <= 4:
        x, y, cols, rows = crop
        w, h = image.size
        return image.crop((x * w // cols, y * h // rows, (x + 1) * w // cols, (y + 1) * h // rows))
    return image.crop(tuple(crop))


def paste(canvas, image, x, y, w, h):
    if image is not None:
        view = ImageOps.contain(image, (w, h), Image.Resampling.NEAREST)
        canvas.paste(view, (x + (w - view.width) // 2, y + (h - view.height) // 2))


def sheet(destination, title, inputs, views, choices=None):
    open_review = choices is None
    column_width = 169 if open_review else 216
    columns = 6 if open_review else 3
    width = column_width * columns + 24
    row_height = 196 if open_review else 223
    image = Image.new("RGB", (width, 64 + len(inputs) * row_height), BACKGROUND)
    draw = ImageDraw.Draw(image)
    draw.text((14, 12), title, font=font(30, True), fill=FOREGROUND)
    for i, row in enumerate(inputs):
        name = row["name"]
        y = 57 + i * row_height
        draw.rounded_rectangle((8, y, width - 8, y + row_height - 7), 6, fill=PANEL)
        selected = row["candidates"] if open_review else [row["candidates"][choices[name]["stage"] - 1]]
        suffix = "" if open_review else f"  ·  Iteration {selected[0]['stage']}  ·  {time_for(row):.2f} s"
        draw.text((17, y + 5), name + suffix, font=font(17, True), fill=FOREGROUND)
        entries = [("Reference" if row["reference"] else "No separate reference", reference_for(row)),
                   ("Before", Image.open(views / f"{name}.png"))]
        for candidate in selected:
            entries.append((f"Iteration {candidate['stage']}" if open_review else "After",
                            Image.open(views / f"{candidate['name']}.png")))
        for j, (label, view) in enumerate(entries):
            x = 15 + j * column_width
            draw.text((x + 5, y + 28), label, font=font(13, True), fill=MUTED)
            paste(image, view, x, y + 49, column_width - 8, row_height - 58)
            if view is not None:
                view.close()
    image.save(destination)


def verify(path, expected):
    raw = path.read_bytes()
    magic, version, length, chunk_length, marker = struct.unpack_from("<5I", raw)
    assert (magic, version, length, marker) == (0x46546c67, 2, len(raw), 0x4e4f534a)
    data = json.loads(raw[20:20 + chunk_length])
    primitives = [item for mesh in data["meshes"] for item in mesh["primitives"]]
    triangles = sum(data["accessors"][primitive["indices"]]["count"] // 3 for primitive in primitives)
    assert triangles == expected and data["images"]
    assert all("TEXCOORD_0" in primitive["attributes"] for primitive in primitives)


def publish(work, views, rows, choices):
    assert len(rows) == len(choices) == 100
    OUTPUT.mkdir(exist_ok=True)
    report = ["# 100 model comparisons", "",
              "Before and after panels are Ore renders of the source and selected GLBs at the same viewing angle.",
              "Some assets use a family or scene reference. The dragon uses its source asset brief.",
              "Times sum the automated edits and exports, including discarded fourth-pass attempts. Authoring, rendering and visual review are excluded.",
              "Selections are assistant judgments. The asset score stays pending owner review.", ""]
    groups = defaultdict(list)
    for row in rows:
        groups[row["family"]].append(row)
    for family, members in groups.items():
        report.extend([f"## {family}", ""])
        for start in range(0, len(members), 7):
            path = OUTPUT / f"{family.lower().replace(' ', '_')}_{start // 7 + 1:02}.png"
            batch = members[start:start + 7]
            sheet(path, family, batch, views, choices)
            report.append(f"[Before-and-after sheet for {len(batch)} models]({path.name})")
            report.append("")
        report.extend(["| Model | Selected | All four edits | Visual decision |",
                       "|---|---:|---:|---|"])
        for row in members:
            name = row["name"]
            choice = choices[name]
            assert choice["stage"] in (3, 4)
            best = row["candidates"][choice["stage"] - 1]
            selected = best["name"]
            prefix = Path("assets") / row["folder"] / selected
            src = work / prefix
            verify(src / f"{selected}.glb", best["triangles"])
            target = ROOT / prefix
            target.mkdir(exist_ok=True)
            for extension in (".json", ".glb", ".blend"):
                file = selected + extension
                shutil.copyfile(src / file, target / file)
            link = "../../../../" + (prefix / f"{selected}.glb").as_posix()
            total = time_for(row)
            report.append(f"| [{name}]({link}) | {best['stage']} | {total:.2f} s | {choice['reason']} |")
        report.append("")
    (OUTPUT / "index.md").write_text("\n".join(report), encoding="utf-8")
    (OUTPUT / "review.json").write_text(json.dumps([
        {key: val for key, val in row.items() if key != "metadata"} | {"selected": choices[row["name"]]}
        for row in rows], indent=2), encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("work", type=Path)
    parser.add_argument("--choices", type=Path)
    args = parser.parse_args()
    work = args.work.resolve()
    rows = json.loads((work / "catalog.json").read_text(encoding="utf-8"))
    rows = [dict(row, candidates=json.loads((work / f"{row['name']}.json").read_text(encoding="utf-8")))
            for row in rows if (work / f"{row['name']}.json").is_file()]
    views = render(work, data_for(work, rows), rows)
    if args.choices:
        publish(work, views, rows, json.loads(args.choices.read_text(encoding="utf-8")))
    else:
        for start in range(0, len(rows), 5):
            sheet(work / f"review_{start // 5 + 1:02}.png", "Four candidate passes", rows[start:start + 5], views)
    print(f"Rendered {len(rows)} before images and {len(rows) * 4} candidates.")


if __name__ == "__main__":
    main()
