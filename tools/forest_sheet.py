"""Labelled contact sheet of the forest pictures from tools/forest_shots.gd: the map (biome blend and hill shading,
numbered spots, legend) beside every shot.   py -3.9 tools/forest_sheet.py  ->  library/pregen/sheets/forest_overview.png"""
import json, os
from PIL import Image, ImageDraw

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
SHEETS = os.path.join(ROOT, "library", "pregen", "sheets")
MAP_COLOURS = ["#3f7a3a", "#1f4a2a", "#8acb5a", "#e0902a", "#e8eef4", "#8a7a6a", "#a05ab8", "#5a8ad0", "#d04a4a"]  # as forest_shots.gd
TW, TH = 400, 225

lib = json.load(open(os.path.join(ROOT, "library", "prompts.json"), encoding="utf-8"))
biomes = [b["name"] for b in lib["game"][lib["current"]["game"]]["world"]["biomes"]]
spots = json.load(open(os.path.join(SHEETS, "forest_spots.json")))
cols = 3
rows = (len(spots) + cols - 1) // cols
sheet = Image.new("RGB", (620 + cols * (TW + 10), max(640 + 20 * len(biomes), rows * (TH + 30)) + 20), "#202024")
d = ImageDraw.Draw(sheet)
m = Image.open(os.path.join(SHEETS, "forest_map.png"))
sheet.paste(m, (10, 30))
d.text((10, 10), "600 x 600 m from the noise fields: colour = forest-type blend, shading = height, blue = ponds", fill="white")
for i, s in enumerate(spots):
    x, y = 10 + s["map"][0], 30 + s["map"][1]
    d.ellipse((x - 7, y - 7, x + 7, y + 7), outline="black", fill="white")
    d.text((x - 3, y - 6), str(i + 1), fill="black")
for i, name in enumerate(biomes):
    y = 640 + i * 20
    d.rectangle((10, y, 26, y + 14), fill=MAP_COLOURS[i % len(MAP_COLOURS)], outline="black")
    d.text((34, y + 2), name, fill="white")
for i, s in enumerate(spots):
    x, y = 620 + (i % cols) * (TW + 10), 10 + (i // cols) * (TH + 30)
    sheet.paste(Image.open(os.path.join(SHEETS, s["file"])).convert("RGB").resize((TW, TH)), (x, y + 20))
    d.text((x, y + 4), "%d. %s" % (i + 1, s["name"]), fill="white")
out = os.path.join(SHEETS, "forest_overview.png")
sheet.save(out)
print("wrote", out, sheet.size)
