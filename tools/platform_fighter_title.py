"""Produce one transparent title wordmark for Ore's shared platform-fighter menu."""
import argparse
import hashlib
import json
from pathlib import Path
from uuid import uuid4

import numpy as np
from PIL import Image

from ore_picture import generate as render_picture

ROOT = Path(__file__).resolve().parents[1]


TITLE_ROOT = ROOT / "assets/games/smash_bros_ultimate/ui/prompt_titles"
STYLE_REFERENCE = TITLE_ROOT.parent / "approved/title/title_wordmark.png"


def write_json(path, data):
    temporary = path.with_suffix(".tmp")
    temporary.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    temporary.replace(path)


def export_wordmark(source, output):
    with Image.open(source) as image:
        rgba = image.convert("RGBA")
        if rgba.getchannel("A").getextrema()[0] == 255:
            pixels = np.asarray(rgba).copy()
            rgb = pixels[:,:,:3].astype(np.int16)
            green = rgb[:,:,1] - np.maximum(rgb[:,:,0], rgb[:,:,2])
            keyed = green > 40
            if np.mean(np.concatenate((keyed[0], keyed[-1], keyed[:,0], keyed[:,-1]))) < .75:
                raise ValueError("Picture Maker did not return the requested green isolation background")
            pixels[:,:,3] = np.clip((40 - green) * 8, 0, 255)
            rgba = Image.fromarray(pixels)
        alpha = rgba.getchannel("A")
        bounds = alpha.getbbox()
        if not bounds or alpha.getextrema()[0] != 0:
            raise ValueError("Picture Maker did not produce a visible wordmark on transparent pixels")
        rgba = rgba.crop(bounds)
        rgba.thumbnail((1024, 512), Image.Resampling.LANCZOS)
        rgba.save(output)
        return bounds


def publish_wordmark(title, attempt):
    crop = export_wordmark(attempt / "source.png", attempt / "wordmark.png")
    write_json(attempt / "manifest.json", {
        "prompt": title,
        "source": "source.png",
        "crop_xyxy": list(crop),
        "asset": "wordmark.png",
    })
    write_json(attempt.parent / "active.json", {"version": attempt.name})


def generate(request):
    title = json.loads(request.read_text(encoding="utf-8"))["prompt"]
    directory = TITLE_ROOT / hashlib.sha256(title.encode("utf-8")).hexdigest()
    if request.parent != directory.resolve():
        raise ValueError("Title request does not match its exact prompt path")
    version = uuid4().hex
    attempt = directory / version
    attempt.mkdir()
    source = attempt / "source.png"
    prompt = (
        f"An isolated arcade lettering wordmark reading exactly {json.dumps(title, ensure_ascii=False)}. "
        "Render the supplied spelling and capitalization once, across a wide horizontal composition. "
        "Use warm ivory and yellow athletic lettering with a dark outline in the style of the supplied artwork. "
        "Only the letters and their decorative outline. All margins and all holes in letters are solid "
        "pure chroma green (#00ff00), uniformly lit. Keep generous empty green margins on all four sides. "
        "The wordmark itself uses no green."
    )
    try:
        with (directory / "generation.log").open("w", encoding="utf-8") as log:
            receipt = render_picture(prompt, source, STYLE_REFERENCE, width=1024, height=448, log=log)
        write_json(attempt / "flux-job.json", receipt)
        publish_wordmark(title, attempt)
    except Exception as error:
        write_json(directory / "error.json", {"error": str(error), "version": version})
        raise


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("request", type=Path)
    generate(parser.parse_args().request.resolve())
