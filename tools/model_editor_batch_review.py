"""Render Model Editor variants in Ore and lay out reference comparisons."""

import argparse
import json
import math
import struct
import subprocess
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont, ImageOps


ROOT = Path(__file__).resolve().parents[1]
SHEETS = ROOT / "library/pregen/sheets"
JUDGE = ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe"
REFERENCE = {
    "terrain": {
        "na_tree_round": (0, 22, 220, 306), "na_tree_dead": (425, 3, 646, 311),
        "na_rock_small": (660, 170, 809, 287), "na_rock_large": (843, 62, 1083, 291),
        "na_rock_flat": (3, 421, 219, 555), "na_bush": (225, 391, 428, 578),
        "na_flowers": (439, 393, 629, 577), "na_cliff": (637, 361, 855, 589),
        "na_island": (861, 328, 1060, 610), "na_planet": (1068, 374, 1279, 582),
    },
    "beasts": {
        "horse": (96, 0, 473, 328), "cow": (536, 4, 925, 325),
        "sheep": (92, 328, 443, 627), "pig": (523, 343, 937, 631),
    },
    "containers": {
        "c_chest": (8, 59, 276, 332), "c_crate": (282, 35, 545, 341),
        "c_barrel": (575, 19, 811, 341), "c_sack": (840, 21, 1090, 341),
        "c_jar": (11, 409, 266, 707), "c_vase": (336, 383, 496, 714),
        "c_locker": (602, 365, 775, 727),
    },
    "furniture": {
        "fu_bed": (5, 100, 247, 311), "fu_table": (254, 119, 468, 303),
        "fu_chair": (470, 78, 608, 316), "fu_sofa": (623, 117, 899, 323),
        "fu_bookshelf": (909, 60, 1096, 362), "fu_desk": (5, 421, 277, 618),
        "fu_floor_lamp": (290, 358, 429, 641), "fu_door": (470, 356, 644, 655),
        "fu_window": (675, 384, 884, 641), "fu_clock": (908, 414, 1102, 633),
    },
}


def preview_angle(raw, degrees):
    """Add a view rotation to a scratch GLB. The delivered model keeps its source orientation."""
    length = struct.unpack_from("<I", raw, 12)[0]
    document = json.loads(raw[20:20 + length])
    angle = math.radians(degrees) / 2
    for node in document["nodes"]:
        if "children" in node:
            node["children"] = [i + 1 for i in node["children"]]
    scene = document["scenes"][document.get("scene", 0)]
    document["nodes"].insert(0, {"name": "Preview rotation",
                                "rotation": [0, math.sin(angle), 0, math.cos(angle)],
                                "children": [i + 1 for i in scene["nodes"]]})
    scene["nodes"] = [0]
    data = json.dumps(document, separators=(",", ":")).encode()
    data += b" " * (-len(data) % 4)
    binary = raw[20 + length:]
    return struct.pack("<IIIII", 0x46546C67, 2, 20 + len(data) + len(binary), len(data), 0x4E4F534A) + data + binary


def render(work, rows):
    data = work / "preview_data"
    for subdir in ("library", "assets", "game/sandbox"):
        (data / subdir).mkdir(parents=True, exist_ok=True)
    (data / "game/sandbox/creatures.json").write_text("{}", encoding="utf-8")
    index = []
    for item in rows:
        for key in ("model", "variant"):
            name = item.get("prior", item[key]) if key == "model" else item[key]
            relative = Path("assets") / item["folder"] / name / (name + ".glb")
            source, target = ROOT / relative, data / relative
            raw = source.read_bytes()
            meta = source.with_suffix(".json").read_text(encoding="utf-8")
            index.append(json.loads(meta))
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(preview_angle(raw, -92) if item["family"] == "beasts" else raw)
            target.with_suffix(".json").write_text(meta, encoding="utf-8")
    (data / "assets/index.json").write_text(json.dumps(index), encoding="utf-8")
    results = {}
    for family, crops in REFERENCE.items():
        results[family] = {}
        group = [item for item in rows if item["family"] == family]
        if not group:
            continue
        for key in ("model", "variant"):
            path = work / f"{family}_{key}.png"
            cols = 5
            command = [str(JUDGE), "--data", str(data), "--judge", "sheet",
                       *((item.get("prior", item[key]) if key == "model" else item[key]) for item in group),
                       "--view", "3q", "--cols", str(cols), "--out", str(path)]
            subprocess.run(command, check=True)
            sheet = Image.open(path).convert("RGB")
            cols = min(cols, len(group))
            results[family][key] = {}
            for i, item in enumerate(group):
                x, y = i % cols * 160, 24 + i // cols * 230
                results[family][key][item["model"]] = sheet.crop((x, y + 17, x + 160, y + 187))
    return results


BG = "#0c1620"
CARD = "#152533"
TITLE = "#f0f7fa"
MUTED = "#a8bfcc"
ACCENT = "#a1e0d4"


def font(size, bold=False):
    return ImageFont.truetype("segoeuib.ttf" if bold else "segoeui.ttf", size)


def put(image, item, x, y, width, height):
    swatch = Image.new("RGB", (width, height), item.getpixel((0, 0)))
    item = ImageOps.contain(item, (width, height), Image.Resampling.NEAREST)
    swatch.paste(item, ((width - item.width) // 2, (height - item.height) // 2))
    image.paste(swatch, (x, y))


def title_for(name):
    natural = {"na_tree_round": "Round tree", "na_tree_dead": "Dead tree",
               "na_rock_small": "Small rock", "na_rock_large": "Large rock", "na_rock_flat": "Flat rock"}
    if name in natural:
        return natural[name]
    return name.removeprefix("na_").removeprefix("c_").removeprefix("fu_").replace("_", " ").capitalize()


def compare(family, rows, rendered, output, prefix, redo):
    rows = [item for item in rows if item["family"] == family]
    ref = Image.open(ROOT / "library/refs" / f"{family}_ref.png").convert("RGB")
    width, card_width, card_height = 1248, 593, 255
    image = Image.new("RGB", (width, 109 + ((len(rows) + 1) // 2) * (card_height + 14)), BG)
    draw = ImageDraw.Draw(image)
    label = "Farm animals" if family == "beasts" else family.capitalize()
    draw.text((25, 14), label, font=font(38, True), fill=TITLE)
    draw.text((27, 61), "Final scripted edit and save per model. Shared authoring, earlier passes and previews were untimed.",
              font=font(16), fill=MUTED)
    for i, item in enumerate(rows):
        x, y = 24 + i % 2 * 606, 96 + i // 2 * (card_height + 14)
        draw.rounded_rectangle((x, y, x + card_width, y + card_height), 9, fill=CARD)
        name = item["model"]
        draw.text((x + 13, y + 8), title_for(name), font=font(17, True), fill=TITLE)
        draw.text((x + 579, y + 10), f'{item["elapsed"]:.3f} s', font=font(15), fill=ACCENT, anchor="ra")
        draw.text((x + 13, y + 33), item["detail"], font=font(14), fill=MUTED)
        images = [ref.crop(REFERENCE[family][name]), rendered["model"][name], rendered["variant"][name]]
        labels = ("Reference", "First pass", "Redo") if redo else ("Reference", "Before", "After")
        for j, (heading, view) in enumerate(zip(labels, images)):
            cx = x + 13 + j * 192
            draw.text((cx, y + 59), heading, font=font(13, True), fill=TITLE)
            put(image, view, cx, y + 79, 182, 165)
    image.save(output / f"{prefix}_{family}.png")


def gallery(rows, rendered, output, prefix, redo):
    width, card_width, card_height, gap, cols = 1232, 136, 165, 14, 8
    images = Image.new("RGB", (width, 104 + math.ceil(len(rows) / cols) * (card_height + gap)), BG)
    draw = ImageDraw.Draw(images)
    draw.text((26, 12), f"{len(rows)} models rebuilt for reference review" if redo else f"{len(rows)} models reworked",
              font=font(39, True), fill=TITLE)
    draw.text((28, 63), "Ore Engine previews of the exported GLB variants", font=font(17), fill=MUTED)
    for i, item in enumerate(rows):
        x, y = 23 + i % cols * (card_width + gap), 102 + i // cols * (card_height + gap)
        draw.rounded_rectangle((x, y, x + card_width, y + card_height), 6, fill=CARD)
        name = item["model"]
        put(images, rendered[item["family"]]["variant"][name], x + 7, y + 7, card_width - 14, 113)
        draw.text((x + 9, y + 126), title_for(name), font=font(15, True), fill=TITLE)
        draw.text((x + 9, y + 146), item["family"], font=font(12), fill=MUTED)
    images.save(output / f"{prefix}_gallery.png")


def timing_report(rows, output_dir, prefix, benchmark):
    output = [
        "# Model Editor batch timings",
        "",
        "The clock measures the final scripted import, mesh edit, texture pass, and GLB and Blender file saves for each model.",
        "Shared recipe authoring, earlier passes, validation, engine renders, and layout work are outside those timings.",
        "",
    ]
    if benchmark:
        combined = benchmark["setup"] + benchmark["cached"]
        improvement = 100 * (1 - combined / benchmark["uncached"])
        output.extend([
            f'**Like-for-like speed test.** Preparing the shared palettes once cut the {benchmark["models"]}-model'
            f' edit-and-save subtotal from {benchmark["uncached"]:.3f} s to {combined:.3f} s'
            f' including palette preparation ({improvement:.1f}% less time).',
            "The test preceded the last visual refinements. The same recipes were run both ways and the atlas pixels"
            " and triangle counts matched for every asset.",
            "",
        ])
    output.extend(["| Source | Variant folder | Edit and save (seconds) | Triangles |",
                   "|---|---|---:|---:|"])
    for item in rows:
        folder = f'../../../assets/{item["folder"]}/{item["variant"]}'
        output.append(f'| {item["model"]} | [{item["variant"]}]({folder}) | {item["elapsed"]:.3f} | {item["triangles"]} |')
    (output_dir / f"{prefix}_timings.md").write_text("\n".join(output) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("work", type=Path, help="Scratch directory containing the batch timing records")
    parser.add_argument("--pilot", action="store_true", help="Preview only completed work in the scratch directory")
    args = parser.parse_args()
    work = args.work.resolve()
    files = [work / f"{name}.json" for crops in REFERENCE.values() for name in crops]
    rows = [json.loads(file.read_text(encoding="utf-8")) for file in files if file.exists() or not args.pilot]
    redo = all("prior" in row for row in rows)
    prefix = "model_editor_redo" if redo else "model_editor_batch"
    output = work if args.pilot else SHEETS
    rendered = render(work, rows)
    for family in {row["family"] for row in rows}:
        compare(family, rows, rendered[family], output, prefix, redo)
    gallery(rows, rendered, output, prefix, redo)
    if not args.pilot:
        comparison = work / "cache_comparison.json"
        benchmark = json.loads(comparison.read_text(encoding="utf-8")) if redo and comparison.exists() else None
        timing_report(rows, output, prefix, benchmark)


if __name__ == "__main__":
    main()
