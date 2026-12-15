"""Remap an existing model's embedded texture without moving its UV islands."""

import argparse
import math
import random

from PIL import Image


def repaint(source, destination, profile):
    image = Image.open(source).convert("RGBA")
    gain = profile[:3]
    contrast, saturation, grain = profile[3:]
    rng = random.Random(184)
    result = []
    for index, (*rgb, alpha) in enumerate(image.getdata()):
        x, y = index % image.width, index // image.width
        value = sum(c * w for c, w in zip(rgb, (.2126, .7152, .0722)))
        noise = grain * (rng.uniform(-.64, .64) + .36 * math.sin(x * 1.8 + 1.6 * math.sin(y * .85)))
        # Scale the luminance of each texel so painted rivets, markings and seams survive.
        tone = (max(.001, value / 255) ** contrast) * 255 / max(1, value)
        channels = [round(min(255, max(0, (value + (c - value) * saturation) * tone * factor + noise)))
                    for c, factor in zip(rgb, gain)]
        result.append((*channels, alpha))
    image.putdata(result)
    if all(pixel[3] == 255 for pixel in result):
        image = image.convert("RGB")
    image.save(destination)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source")
    parser.add_argument("destination")
    parser.add_argument("profile", nargs=6, type=float)
    args = parser.parse_args()
    repaint(args.source, args.destination, args.profile)
