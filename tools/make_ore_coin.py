from pathlib import Path
from PIL import Image, ImageDraw

OUT = Path(__file__).resolve().parent.parent / "assets" / "menus" / "ore-coin.png"
SIZE, SS = 144, 8


def main():
    n = SIZE * SS
    k = n / 144
    im = Image.new("RGBA", (n, n), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)

    def box(x0, y0, x1, y1, r, fill):
        d.rounded_rectangle([x0 * k, y0 * k, x1 * k, y1 * k], r * k, fill=fill)

    def poly(points, fill):
        d.polygon([(x * k, y * k) for x, y in points], fill=fill)

    box(36, 6, 108, 138, 30, (58, 22, 92, 255))
    box(40, 10, 104, 134, 26, (150, 84, 214, 255))
    box(45, 15, 99, 129, 21, (104, 30, 110, 255))
    box(48, 18, 96, 126, 18, (236, 44, 150, 255))
    poly([(48, 36), (72, 18), (96, 36), (86, 46), (58, 46)], (255, 120, 196, 255))
    poly([(48, 108), (58, 98), (86, 98), (96, 108), (72, 126)], (176, 24, 112, 255))
    poly([(48, 36), (58, 46), (58, 98), (48, 108)], (214, 34, 134, 255))
    poly([(96, 36), (86, 46), (86, 98), (96, 108)], (250, 78, 172, 255))
    box(48, 18, 96, 126, 18, None)
    mask = Image.new("L", (n, n), 0)
    ImageDraw.Draw(mask).rounded_rectangle([48 * k, 18 * k, 96 * k, 126 * k], 18 * k, fill=255)
    rim = Image.new("L", (n, n), 0)
    ImageDraw.Draw(rim).rounded_rectangle([36 * k, 6 * k, 108 * k, 138 * k], 30 * k, fill=255)
    ring = Image.new("RGBA", (n, n), (0, 0, 0, 0))
    rd = ImageDraw.Draw(ring)
    for args in ((36, 6, 108, 138, 30, (58, 22, 92, 255)), (40, 10, 104, 134, 26, (150, 84, 214, 255)),
                 (45, 15, 99, 129, 21, (104, 30, 110, 255))):
        x0, y0, x1, y1, r, fill = args
        rd.rounded_rectangle([x0 * k, y0 * k, x1 * k, y1 * k], r * k, fill=fill)
    gem = Image.composite(im, Image.new("RGBA", (n, n), (0, 0, 0, 0)), mask)
    im = Image.alpha_composite(ring, gem)
    d = ImageDraw.Draw(im)
    for grow, fill in ((5, (92, 14, 70, 255)), (0, (255, 244, 226, 255))):
        box(55 - grow, 44 - grow, 66 + grow, 100 + grow, 4 + grow, fill)
        box(78 - grow, 44 - grow, 89 + grow, 100 + grow, 4 + grow, fill)
        box(60 - grow, 66 - grow, 84 + grow, 78 + grow, 3 + grow, fill)
    poly([(112, 8), (115, 19), (126, 22), (115, 25), (112, 36), (109, 25), (98, 22), (109, 19)], (255, 255, 255, 255))
    im.resize((SIZE, SIZE), Image.LANCZOS).save(OUT, optimize=True)


if __name__ == "__main__":
    main()
