"""Build the Ore title menu catalog and its visual index. Requires Pillow."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
import json
from pathlib import Path
import re
import subprocess

from PIL import Image, ImageDraw, ImageFont, ImageOps

ROOT = Path(__file__).resolve().parents[1]
ART = ROOT / "assets/menus"
DEFAULT_OUT = ROOT / "library/refs/menus/catalog"

# Reusable background plates, type, and color for each level archetype.
THEMES = {
    "arcade": ("bungee", "centre", "#9bb8ff"),
    "wilderness": ("cinzel", "left", "#f5ca87"),
    "arena": ("russo", "right", "#ff9b94"),
    "hub": ("cinzel", "left", "#ffd09f"),
    "corridor": ("orbitron", "left", "#85d1ff"),
    "platforms": ("luckiest_guy", "centre", "#e0adff"),
    "dungeon": ("medieval", "left", "#cee897"),
    "city": ("orbitron", "right", "#8febff"),
    "alpine": ("russo", "left", "#b9d4ff"),
    "build": ("pixelify", "left", "#c3eba0"),
    "interior": ("special_elite", "left", "#ffbf83"),
    "strategy": ("cinzel", "right", "#b7caff"),
    "court": ("bangers", "centre", "#f8d68b"),
    "circuit": ("russo", "right", "#ffda7d"),
    "islands": ("pixelify", "left", "#83eeda"),
    "space": ("orbitron", "left", "#eabaff"),
}
ARCHETYPES = {
    "single_screen": "arcade",
    "open_world": "wilderness",
    "closed_arena": "arena",
    "hub_and_spokes": "hub",
    "linear_level": "corridor",
    "side_scroll_stage": "platforms",
    "room_chain": "dungeon",
    "city_grid": "city",
    "course": "alpine",
    "build_plot": "build",
    "one_building": "interior",
    "strategy_map": "strategy",
    "dungeon_floors": "dungeon",
    "interconnected_gated": "dungeon",
    "sports_field": "court",
    "overworld_dungeons": "hub",
    "lane_runner": "platforms",
    "islands": "islands",
    "team_objective_map": "arena",
    "race_loop": "circuit",
    "lanes_map": "strategy",
    "star_systems": "space",
    "mission_field": "corridor",
    "battle_royale": "wilderness",
    "node_map": "strategy",
    "maze": "dungeon",
}
AGENTS = ("sable", "kestrel", "rook", "wren", "juno", "bram", "flint")
EXTRA_FLOWS = {
    "valorant": "../ember-court/menu-flow.png",
    "slay_the_spire": "../deepwell/menu-flow.png",
    "minecraft": "../blockwood-ramble/menu-flow.png",
    "ratchet_and_clank": "../spanner-run/menu-flow.png",
}


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def font(name, size):
    return ImageFont.truetype(str(ART.parent / "fonts" / f"{name}.ttf"), size)


def split_atlas(path, folder, names, cols, rows, portrait=False):
    folder.mkdir(parents=True, exist_ok=True)
    with Image.open(path) as source:
        for i, name in enumerate(names):
            x, y = i % cols, i // cols
            box = (round(x * source.width / cols) + 1, round(y * source.height / rows) + 1,
                   round((x + 1) * source.width / cols) - 1, round((y + 1) * source.height / rows) - 1)
            tile = source.crop(box).convert("RGB")
            if portrait:
                tile = ImageOps.fit(tile, (160, 160), centering=(0.5, 0.30))
            tile.save(folder / f"{name}.jpg", quality=93, optimize=True)


def catalog_display_title(catalog_id):
    for folder in ("games", "review"):
        path = ROOT / "library" / "titles" / folder / f"{catalog_id}.md"
        if path.is_file():
            heading = path.read_text(encoding="utf-8-sig").splitlines()[0].lstrip("# ").strip()
            name = re.sub(r"^(?:title |template )?breakdown:\s*", "", heading, flags=re.IGNORECASE)
            return re.split(r"\s+\(|:\s*template breakdown|\s+[-–—]\s+(?:template|breakdown)",
                            name, maxsplit=1, flags=re.IGNORECASE)[0].strip("* ")
    raise FileNotFoundError(f"Missing catalog heading for {catalog_id}")


def make_manifest(titles, scenarios):
    saved = read_json(ROOT / "library/prompts.json")["game"]
    designs = read_json(ART / "catalog-designs.json")
    curated = read_json(ART / "titles.json")
    result, prompts = {}, {}
    for catalog_id, entry in titles.items():
        display = catalog_display_title(catalog_id)
        prompts[catalog_id] = {
            "title": display,
            "background": f"{display} ps1 main menu background image",
            "logo": f"{display} ps1 title logo",
            "button": f"{display} ps1 main menu button without text",
            "assemble": (f"combine these to make the {display} main menu with buttons that work "
                         f"in the same way that {display} does it"),
        }
        scenario = scenarios.get(catalog_id)
        record = scenario if scenario else saved[entry["keys"][0]]
        theme = ARCHETYPES[entry["archetype"]]
        family_font, align, base = THEMES[theme]
        seed = sha256(catalog_id.encode()).digest()
        tint = tuple(int(base[i:i + 2], 16) for i in (1, 3, 5))
        accent = "#" + "".join(f"{min(255, max(105, c + (seed[i] % 39 - 19))):02x}" for i, c in enumerate(tint))
        presentation = {
            "display_title": display, "font": family_font, "align": align, "accent": accent,
            "layers": catalog_id,
        }
        own = curated.get(record["title"], {})
        artwork = f"individual/{catalog_id}.jpg"
        if (ART / artwork).is_file():
            presentation.update(file=artwork, align="left")
        elif own.get("file"):
            presentation.update(file=own["file"], accent=own.get("accent", accent))
        else:
            presentation.update(file=f"catalog/{theme}.jpg", grade=0.24)
        if not (ART / presentation["file"]).is_file():
            raise FileNotFoundError(ART / presentation["file"])
        labels = designs.get(catalog_id, {}).get("action_labels")
        if catalog_id == "1080_snowboarding":
            labels = {"NEW GAME": "START"}
        if labels:
            presentation["action_labels"] = labels
        result[record["title"]] = presentation
    (ART / "catalog.json").write_text(json.dumps(result, ensure_ascii=False, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    DEFAULT_OUT.mkdir(parents=True, exist_ok=True)
    (DEFAULT_OUT / "title-prompts.json").write_text(json.dumps(prompts, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    return result


def arrow(draw, x, y, color):
    draw.line(((x, y), (x + 23, y)), fill=color, width=2)
    draw.line(((x + 16, y - 6), (x + 23, y), (x + 16, y + 6)), fill=color, width=2)


def flow_image(output, id, result, presentation):
    name = presentation["display_title"]
    accent = presentation.get("accent", "#a4def5")
    action = presentation.get("action_labels", {}).get(result["action"], result["action"]).title()
    destination = result["opens"]
    image = Image.new("RGB", (760, 356), "#0e1420")
    draw = ImageDraw.Draw(image)
    with Image.open(output / f"{id}.png") as frame:
        image.paste(frame, (24, 90))
    draw.rectangle((24, 23, 71, 26), fill=accent)
    title_font = font("russo", 26)
    size = 26
    while title_font.getlength(name) > 712 and size > 10:
        size -= 1
        title_font = font("russo", size)
    draw.text((24, 37), name, font=title_font, fill="#f6efe2")
    draw.text((474, 104), action.upper(), font=font("russo", 15), fill=accent)
    arrow(draw, 475, 145, accent)
    draw.text((474, 165), destination.upper(), font=font("russo", 17), fill="#f6efe2")
    draw.multiline_text((474, 211), "Click the highlighted action\nor press Enter to open it.", spacing=7,
                        font=font("pixelify", 18), fill="#c8d8e9")
    image.save(output / "flows" / f"{id}.png")


def make_index(out, result, art):
    flows = out / "flows"
    flows.mkdir(exist_ok=True)
    pages = []
    ids = sorted(result)
    for page, start in enumerate(range(0, len(ids), 48), 1):
        group = ids[start:start + 48]
        image = Image.new("RGB", (1200, ((len(group) + 4) // 5) * 151 + 45), "#0e1420")
        draw = ImageDraw.Draw(image)
        draw.text((10, 12), f"ORE ENGINE GAME CATALOG   {page:02}", font=font("russo", 16), fill="#f6efe2")
        for i, id in enumerate(group):
            x, y = (i % 5) * 240 + 8, (i // 5) * 151 + 45
            with Image.open(out / f"{id}.png") as raw:
                image.paste(raw.resize((224, 126), Image.Resampling.LANCZOS), (x, y))
            label = art[result[id]["title"]]["display_title"]
            face = font("pixelify", 13)
            while label and face.getlength(label) > 223:
                label = label[:-1]
            draw.text((x, y + 129), label, font=face, fill="#dbe4ee")
            flow_image(out, id, result[id], art[result[id]["title"]])
        name = f"gallery-{page:02}.png"
        image.save(out / name)
        pages.append(f"[Gallery {page:02}]({name})")
    lines = [
        "# Ore Engine title catalog", "",
        f"All {len(result)} catalog entries have a rendered start menu and an annotated action image.",
        "Use the Game box prompt in Ore Engine to open the starter scenario. The art column shows which titles "
        "have their own background, wordmark, and button assets.", "",
        "[Four menu prompts for all titles](title-prompts.json)", "",
        " · ".join(pages), "",
        "| Title shown | Game box prompt | Main menu | Flow | Concept |",
        "| --- | --- | --- | --- | --- |",
    ]
    for id in ids:
        data = result[id]
        prompt = data["prompt"].replace("|", r"\|")
        presentation = art[data["title"]]
        name = presentation["display_title"].replace("|", r"\|")
        layers = ART / presentation.get("layers", id)
        if all((layers / filename).is_file() for filename in ("background.png", "title.png", "button.png")) or id == "valorant":
            concept = "Individual menu art"
        else:
            concept = f"[Reference](concepts/{id}.png)" if (out / "concepts" / f"{id}.png").is_file() else "Shared menu art"
        sequence = EXTRA_FLOWS.get(id)
        extra = f" · [Screen sequence]({sequence})" if sequence and (out / sequence).is_file() else ""
        lines.append(f"| {name} | {prompt} | [Menu]({id}.png) | [Flow](flows/{id}.png){extra} | {concept} |")
    if out != DEFAULT_OUT.resolve():
        (out / "title-prompts.json").write_bytes((DEFAULT_OUT / "title-prompts.json").read_bytes())
    (out / "README.md").write_text("\n".join(lines) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--portraits", type=Path)
    parser.add_argument("--setup-art", action="store_true")
    parser.add_argument("--engine", type=Path, default=ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe")
    parser.add_argument("--out", type=Path, default=DEFAULT_OUT)
    parser.add_argument("--jobs", type=int, default=3)
    parser.add_argument("--reuse", action="store_true")
    args = parser.parse_args()
    titles = read_json(ROOT / "library/titles.json")["titles"]
    scenarios = read_json(ROOT / "library/catalog/scenario_fixtures.json")["scenarios"]
    if args.portraits:
        split_atlas(args.portraits, ART / "agents", AGENTS, 4, 2, portrait=True)
    art = make_manifest(titles, scenarios)
    if args.setup_art:
        return
    art = {**read_json(ART / "titles.json"), **art}
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    if args.jobs < 1:
        parser.error("--jobs must be at least one")
    if not args.reuse:
        def render(shard):
            log = out / f"results-{shard}.log"
            with log.open("w", encoding="utf-8") as stream:
                run = subprocess.run([str(args.engine.resolve()), "--sim", "catalog_menus", str(out), str(shard), str(args.jobs)],
                                     cwd=ROOT, stdout=stream, stderr=subprocess.STDOUT)
            if run.returncode:
                print(f"Shard {shard} reported an error in {log}")
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            list(pool.map(render, range(args.jobs)))
    result = {}
    for shard in range(args.jobs):
        path = out / f"results-{shard}.json"
        if path.exists():
            result.update(read_json(path))
    missing = sorted(set(titles) - result.keys())
    if missing:
        raise SystemExit(f"Missing {len(missing)} rendered menus: {', '.join(missing)}")
    make_index(out, result, art)
    print(f"Rendered menu and flow images for all {len(result)} catalog titles.")


if __name__ == "__main__":
    main()
