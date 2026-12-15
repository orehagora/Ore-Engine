"""Paint the shared reference palette alongside the source GLB atlas."""
import argparse
import math
import random


COLORS = {
    "bark": (77, 55, 31), "drywood": (75, 64, 49), "leaf": (44, 71, 21),
    "leafsun": (78, 101, 28), "leafshade": (26, 48, 16), "soil": (79, 58, 36),
    "rock": (72, 70, 69), "darkrock": (43, 42, 44), "granite": (94, 87, 81),
    "pink": (205, 92, 132), "cream": (226, 203, 163), "purple": (150, 105, 190),
    "pollen": (193, 140, 42), "wood": (93, 62, 34), "deepwood": (58, 40, 23),
    "iron": (52, 47, 47), "rivet": (102, 94, 84), "brass": (151, 105, 35),
    "canvas": (116, 100, 75), "rope": (105, 65, 32), "clay": (129, 57, 28),
    "ochre": (156, 105, 53), "pottery": (136, 116, 79), "indigo": (54, 66, 100),
    "steel": (83, 83, 81), "matte": (33, 33, 31), "redcloth": (108, 32, 27),
    "sheet": (147, 146, 141), "olive": (59, 76, 42), "darkolive": (42, 56, 32),
    "blue": (48, 88, 142), "glass": (88, 114, 153), "glint": (126, 152, 175),
    "paper": (158, 142, 112), "greenbook": (50, 77, 46), "redbook": (104, 38, 32),
    "bluebook": (39, 63, 103), "yellowbook": (131, 97, 30), "leather": (64, 36, 21),
    "leatherlit": (88, 49, 24), "mane": (36, 24, 20), "horsehair": (97, 54, 27),
    "cowcream": (148, 127, 103), "cowdark": (35, 29, 28), "wool": (150, 128, 100),
    "woolsun": (163, 139, 105), "pighide": (148, 81, 67), "pigskin": (162, 92, 79),
}
COLS, CELL = 12, 16
W, H = 384, 256
PALETTE_IDS = {name: i for i, name in enumerate(COLORS)}


def uv(material, shade, s, t):
    i = PALETTE_IDS[material] * 3 + shade
    return ((192 + i % COLS * CELL + 1.5 + s * 12) / W,
            1 - (i // COLS * CELL + 1.5 + t * 12) / H)


def soft_field(u, v):
    return math.sin(17 * u + 2 * math.sin(19 * v)) * math.cos(21 * v + 3 * math.sin(11 * u))


def planet(u, v, noise):
    # A stylised geography with separate continents, coastal shelves and a deep ocean.
    u = (u + .21) % 1
    lands = [(.25, .33, .12, .17), (.36, .60, .074, .19), (.58, .36, .12, .10),
             (.61, .52, .091, .18), (.76, .27, .20, .14), (.86, .63, .079, .082),
             (.13, .20, .052, .052), (.46, .145, .055, .060)]
    coast = min((math.remainder(u - x, 1) / a) ** 2 + ((v - y) / b) ** 2 for x, y, a, b in lands)
    coast += .39 * soft_field(u * 2.7, v * 2.7) + noise * .047
    if coast < .96:
        color = (79, 123, 35) if coast < .78 else (115, 132, 44)
    elif coast < 1.06:
        color = (149, 122, 67)
    elif coast < 1.25:
        color = (34, 88, 128)
    else:
        color = (25, 56, 112)
    shade = noise * 10 + soft_field(u * 1.5, v * 1.5) * 10
    return tuple(max(0, min(255, round(c + shade))) for c in color)


def palette(globe):
    from PIL import Image

    atlas = Image.new("RGBA", (W, H), (60, 52, 43, 255))
    rng = random.Random(1205)
    if globe:
        for y in range(H):
            for x in range(192):
                color = planet(x / 192, y / H, rng.uniform(-1, 1))
                atlas.putpixel((192 + x, y), (*color, 255))
    else:
        for i, (name, color) in enumerate(COLORS.items()):
            for shade, gain in enumerate((.72, .94, 1.16)):
                tile = i * 3 + shade
                tx, ty = 192 + tile % COLS * CELL, tile // COLS * CELL
                for y in range(CELL):
                    for x in range(CELL):
                        noise = rng.gauss(0, 4.4)
                        if name in {"bark", "drywood", "wood", "deepwood"}:
                            tone = 6 * math.sin(x * .8 + math.sin(y * .24)) + 2 * math.sin(x * 2.1)
                        else:
                            tone = 12 * soft_field(x / 16, y / 16)
                        bias = (0.99, .99, .96)
                        pixel = [round(min(255, max(0, c * gain * b + tone + noise)))
                                 for c, b in zip(color, bias)]
                        atlas.putpixel((tx + x, ty + y), (*pixel, 255))
    return atlas.convert("RGB")


def paint(source, output, template):
    from PIL import Image

    original = Image.open(source).convert("RGBA").resize((192, H), Image.Resampling.NEAREST)
    atlas = Image.open(template).convert("RGBA")
    atlas.paste(original, (0, 0))
    if original.getchannel("A").getextrema() == (255, 255):
        atlas = atlas.convert("RGB")
    atlas.save(output, compress_level=1)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("source", nargs="?")
    cli.add_argument("output")
    cli.add_argument("--template")
    cli.add_argument("--globe", action="store_true")
    args = cli.parse_args()
    if args.source is None:
        palette(args.globe).save(args.output, compress_level=1)
    elif args.template:
        paint(args.source, args.output, args.template)
    else:
        cli.error("--template is required when compositing a source image")
