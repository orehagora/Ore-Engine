"""Capture Ore Engine menus and draw per-title flow boards. Requires Pillow."""
import argparse
import json
from pathlib import Path
import re
import subprocess

from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
ART = ROOT / "assets" / "menus"
SCREENS = {
    "main-menu": ("Main menu", "Select a button with the mouse or press Enter or Space. Use the arrow keys or W/S to move focus."),
    "saved-menu": ("Main menu with a save", "Continue opens the saved world. New Game asks before replacing it."),
    "delete-world": ("Reset confirmation", "Delete World? starts a fresh world. Continue keeps and opens the existing world."),
    "lobby-agents": ("Agent roster", "Browse the local roster and each agent’s ability kit."),
    "lobby-career": ("Career", "View your saved rank and most recent match result."),
    "lobby-progression": ("Progression", "View your current rank and the points needed to advance."),
    "lobby-collection": ("Collection", "Browse weapons and their in-match costs."),
    "lobby-store": ("Store", "View available cosmetic offers."),
    "lobby-settings": ("Settings", "Adjust volume, mouse speed or invert vertical aim."),
    "match-search": ("Match search", "Wait for a match against simulated opponents, or click Cancel to return to the lobby."),
    "match-lobby": ("Match lobby", "Find Match begins another search. Career shows your ladder status."),
    "agent-select": ("Agent select", "Choose a portrait to preview its role and abilities. Lock In confirms the choice."),
    "world-loading": ("World loading", "After you confirm the reset, the game prepares the fresh world."),
    "agent-locked": ("Agent locked", "Your allied lineup appears while the countdown runs. The displayed map loads with those picks."),
    "match-loading": ("Match loading", "The game prepares the selected agent and arena automatically."),
    "buy-menu": ("Buy menu", "Click an affordable item to buy it. Done returns you to the round."),
    "route-map": ("Route map", "Select one of the gold-outlined rooms at the bottom to begin the run."),
    "campaign-focus": ("Campaign route focus", "Use the arrow keys or W/S to move the highlight between routes."),
    "pause": ("Pause", "Resume the chamber or open Keys and Options."),
    "pause-keys": ("Keys", "Select a movement or interaction key to rebind it."),
    "pause-keys-bottom": ("More keys", "Scroll to see the fixed controls and restore default keys."),
    "pause-options": ("Options", "Adjust mouse speed, volume or vertical aim."),
    "gameplay": ("Gameplay", "The game accepts controls at its starting location."),
}


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def slug(title):
    return re.sub(r"[^a-z0-9 -]", "", title.lower()).replace(" ", "-")


def font(name, size):
    return ImageFont.truetype(str(ART.parent / "fonts" / f"{name}.ttf"), size)


def wrap_pixels(text, face, maximum):
    lines = [""]
    for word in text.split():
        candidate = f"{lines[-1]} {word}".strip()
        if lines[-1] and face.getlength(candidate) > maximum:
            lines.append(word)
        else:
            lines[-1] = candidate
    return "\n".join(lines)


def draw_flow(folder, result, accent):
    shots = {Path(screen["file"]).stem: screen for screen in result["screens"]}
    order = list(shots)
    first = "match-search" if "match-search" in shots else next(name for name in order[1:] if name != "campaign-focus")
    action = shots["main-menu"]["items"][0].title()
    destination = SCREENS.get(first, ("Setup", ""))[0].lower()
    steps = [action, destination.title()]
    if first == "match-search":
        order = ["main-menu", "match-search", "match-lobby", "agent-select", "agent-locked", "match-loading", "gameplay", "buy-menu"]
        order.extend(name for name in shots if name.startswith("lobby-"))
        steps.extend(["Agent Select", "Arena"])
    if first == "route-map":
        steps.append("First Room")
    width, gap, margin = 1240, 20, 32
    cell_width, cell_height = (width - 2 * margin - gap) // 2, 432
    height = 165 + ((len(order) + 1) // 2) * cell_height + 16
    image = Image.new("RGB", (width, height), "#0b101a")
    draw = ImageDraw.Draw(image)
    draw.rectangle((margin, 34, margin + 66, 38), fill=accent)
    draw.text((margin, 47), result["title"], fill="#f6f1e8", font=font("russo", 42))
    route_font = font("pixelify", 26)
    path_x = margin
    for i, step in enumerate(steps):
        if i:
            draw.line(((path_x + 9, 126), (path_x + 26, 126)), fill=accent, width=2)
            draw.line(((path_x + 19, 121), (path_x + 26, 126), (path_x + 19, 131)), fill=accent, width=2)
            path_x += 36
        draw.text((path_x, 111), step, fill="#d4dcec", font=route_font)
        path_x += round(route_font.getlength(step))
    caption_font = font("pixelify", 20)
    for i, name in enumerate(order):
        x = margin + (i % 2) * (gap + cell_width)
        y = 165 + (i // 2) * cell_height
        draw.rounded_rectangle((x, y, x + cell_width, y + cell_height - gap), radius=11, fill="#151e2e")
        label, caption = SCREENS.get(name, ("Setup " + name.removeprefix("setup-"),
                                            "Choose an available option to advance. Locked choices stay on this screen."))
        draw.text((x + 16, y + 11), label.upper(), fill=accent, font=font("russo", 18))
        with Image.open(folder / shots[name]["file"]) as raw:
            frame = raw.convert("RGB").resize((414, 287), Image.Resampling.NEAREST)
        image.paste(frame, (x + (cell_width - frame.width) // 2, y + 42))
        if name == "main-menu":
            caption = ("Find Match opens the queue. Career shows your saved rank." if first == "match-search" else
                       "The coloured row shows keyboard focus. The title and background identify the game.")
        elif name == "gameplay" and "buy-menu" in shots:
            caption = "The selected agent spawns in round one. Press B during the buy phase to open the shop."
        elif name == "gameplay" and "route-map" in shots:
            caption = "The room you chose opens. The first room starts a card battle."
        draw.multiline_text((x + 16, y + 342), wrap_pixels(caption, caption_font, cell_width - 32),
                            font=caption_font, fill="#d4dcec", spacing=4)
    image.save(folder / "menu-flow.png", optimize=True)
    return [shots[name]["file"] for name in order]


def gallery(output, results):
    columns = 4
    cell_w, cell_h = 300, 234
    image = Image.new("RGB", (columns * cell_w, ((len(results) + columns - 1) // columns) * cell_h), "#0b101a")
    draw = ImageDraw.Draw(image)
    for i, (folder, data, _) in enumerate(results):
        x, y = i % columns * cell_w + 12, i // columns * cell_h + 12
        with Image.open(folder / "main-menu.png") as frame:
            image.paste(frame.convert("RGB"), (x, y))
        draw.text((x, y + 199), data["title"], fill="#f6f1e8", font=font("russo", 15))
    image.save(output / "gallery.png", optimize=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--engine", type=Path, default=ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe")
    parser.add_argument("--out", type=Path, default=ROOT / "library/refs/menus")
    parser.add_argument("--title", help="Capture only this exact authored game title.")
    parser.add_argument("--reuse", action="store_true", help="Rebuild boards from existing captures.")
    args = parser.parse_args()
    prompts = read_json(ROOT / "library/prompts.json")["game"]
    documented = (ROOT / "library/pregen/LIST.md").read_text(encoding="utf-8").split("## Games", 1)[1]
    canonical = {title: prompt for prompt, title in re.findall(r'- \*\*(.*?)\*\* "(.*?)"', documented)}
    canonical["SPANNER RUN"] = "ratchet and clank"
    artwork = {**read_json(ART / "titles.json"), **read_json(ART / "catalog.json")}
    titles = sorted({data["title"] for data in prompts.values() if data.get("title")})
    if args.title:
        titles = [title for title in titles if title == args.title]
        if not titles:
            parser.error("title is absent from the saved game list")
    output = args.out.resolve()
    output.mkdir(exist_ok=True, parents=True)
    results = []
    for title in titles:
        aliases = [prompt for prompt, data in prompts.items() if data.get("title") == title]
        preferred = canonical.get(title)
        prompt = preferred if preferred in aliases else min(aliases, key=len)
        folder = output / slug(title)
        if not args.reuse:
            subprocess.run([str(args.engine.resolve()), "--sim", "menu_pack", prompt, str(folder)], cwd=ROOT, check=True)
        result = read_json(folder / "screens.json")
        if result["title"] != title:
            raise RuntimeError(f"{prompt!r} resolved to {result['title']!r}; expected {title!r}")
        presentation = artwork.get(title, {})
        labels = presentation.get("action_labels", {})
        for screen in result["screens"]:
            if screen["file"] == "main-menu.png":
                screen["items"] = [labels.get(item, item) for item in screen["items"]]
        result["title"] = presentation.get("display_title", title)
        files = draw_flow(folder, result, presentation.get("accent", "#f7c46b"))
        results.append((folder, result, files))
    if args.title:
        return
    gallery(output, results)
    lines = ["# Ore Engine menu gallery", "",
             f"Each of the {len(results)} distinct titles saved in library/prompts.json has a main menu capture "
             "and an annotated flow image. Prompt aliases share their title's art. The gallery includes "
             "the screens the menu opens and the first gameplay frame.", "",
             "[View the saved game gallery](gallery.png)", "",
             "[View the complete title catalog](catalog/README.md)", "",
             "In Ore Engine, use Numpad + to take control from the auto-player. "
             "Click a title-menu button or move focus with the arrow keys or W/S and press Enter or Space.", "",
             "| Game | Enter in the Game box | Images |", "| --- | --- | --- |"]
    for folder, data, files in results:
        links = [f"[Main menu]({folder.name}/main-menu.png)", f"[Annotated flow]({folder.name}/menu-flow.png)"]
        links.extend(f"[{SCREENS.get(Path(file).stem, (Path(file).stem,))[0]}]({folder.name}/{file})" for file in files[1:])
        lines.append(f"| {data['title']} | {data['prompt']} | {' · '.join(links)} |")
    (output / "README.md").write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
