"""Create or revise a standalone prop from an original or supplied reference.
Run without arguments for the interactive picker. Use --help for unattended use.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
PYTHON = ROOT / "work/local-ai/venv/Scripts/python.exe"
OUTPUT = ROOT / "work/local-ai/outputs/props"
FILES = ("model.blend", "model.glb", "model.json", "ore.png", "parts.json")
TYPES = {".png", ".jpg", ".jpeg", ".webp"}


def pick():
    from tkinter import Tk, filedialog
    window = Tk()
    window.withdraw()
    try:
        return filedialog.askopenfilename(parent=window, title="Choose a prop reference",
            filetypes=[("Reference images", "*.png *.jpg *.jpeg *.webp")])
    finally:
        window.destroy()


def reference(filename):
    from PIL import Image
    src = Path(filename).expanduser().resolve(strict=True)
    if not src.is_file() or src.suffix.lower() not in TYPES:
        raise ValueError("Choose a PNG, JPEG or WebP file.")
    with Image.open(src) as im:
        im.verify()
    digest = hashlib.sha256(src.read_bytes()).hexdigest()
    if not src.is_relative_to(ROOT):
        dest = OUTPUT / "references" / (digest + src.suffix.lower())
        dest.parent.mkdir(parents=True, exist_ok=True)
        if not dest.exists():
            shutil.copyfile(src, dest)
        if hashlib.sha256(dest.read_bytes()).hexdigest() != digest:
            raise ValueError("Reference copy failed verification.")
        src = dest
    return src, digest


def completed(folder):
    return all((folder / name).is_file() and (folder / name).stat().st_size for name in FILES)


def read_job(folder):
    if folder.resolve().parent != OUTPUT.resolve() or not folder.name.startswith("local-modeller-"):
        raise ValueError("Expected a Local Modeller job folder inside " + str(OUTPUT))
    data = json.loads((folder / "assignment.json").read_text(encoding="utf8"))
    if data["worker"] != "local_modeller" or not completed(folder):
        raise ValueError("This job is incomplete.")
    return data


def find_job(task, digest):
    for folder in sorted(OUTPUT.glob("local-modeller-*"), key=lambda p:p.stat().st_mtime, reverse=True):
        try:
            job = read_job(folder)
        except (ValueError, OSError, KeyError):
            continue
        if job["task"] == task and job["sha256"] == digest:
            return folder


def generate(src, task, brief, previous, correction):
    os.environ["ORE_STUDIO_PROP"] = "1"
    from model_prop import API, MODELS, model_prop
    import requests
    with requests.Session() as session:
        session.trust_env = False
        try:
            response = session.get(API + "/api/v1/models", timeout=8)
            response.raise_for_status()
        except requests.RequestException as exc:
            raise RuntimeError("Start the local model local server on port 1234.") from exc
        if not any(m["key"] == MODELS["local_modeller"] for m in response.json()["models"]):
            raise RuntimeError("local model cannot find " + MODELS["local_modeller"])
    if not shutil.which(os.getenv("ORE_BLENDER") or "blender") and not Path("blender").is_file():
        raise RuntimeError("Set ORE_BLENDER to the Blender executable.")
    if not (ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe").is_file():
        raise RuntimeError("OreEngine.exe is missing from the RelWithDebInfo build.")
    print("Modeling with local Local Modeller, exporting in Blender and capturing in Ore...", flush=True)
    result = Path(model_prop(str(src), task, brief, "local_modeller", previous, correction))
    if not completed(result):
        raise RuntimeError("Incomplete export in " + str(result))
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("image", nargs="?", help="Reference PNG, JPEG or WebP")
    p.add_argument("description", nargs="?", help="Original prop description and size in metres")
    p.add_argument("--revise", metavar="JOB", help="Previous Local Modeller job ID or output folder")
    p.add_argument("--correction", help="Describe the change for --revise")
    p.add_argument("--refresh", action="store_true", help="Make a new version of an existing prompt")
    p.add_argument("--preview", action="store_true", help="Open the Ore capture after export")
    args = p.parse_args()
    if args.revise and (args.image or args.description or args.refresh):
        p.error("--revise uses the previous job's reference and description")
    if args.correction and not args.revise:
        p.error("--correction requires --revise")
    sys.path.insert(0, str(ROOT / "tools/local_ai"))
    interactive = not args.description and not args.correction
    previous = correction = ""
    folder = None
    if args.revise:
        folder = (OUTPUT / args.revise).resolve()
        data = read_job(folder)
        src, digest = reference(data["reference"])
        if digest != data["sha256"]:
            raise ValueError("The reference changed. Restore the original before revising.")
        task, brief = data["task"], data["brief"]
        previous = folder.name
        correction = (args.correction or input("Correction: ")).strip()
        if not correction:
            return
        folder = None
    else:
        image = args.image or pick()
        if not image:
            return
        src, digest = reference(image)
        task = (args.description or input("Describe the prop and its size in metres: ")).strip()
        if not task:
            raise ValueError("A description is required.")
        brief = "Match the supplied prop silhouette, material colors, openings and attachments. " + task
        if not args.refresh:
            folder = find_job(task, digest)
            if folder:
                print("Reusing saved model.")
                brief = read_job(folder)["brief"]
    while True:
        if folder is None:
            folder = generate(src, task, brief, previous, correction)
        print("Job:", folder.name, "\nOutput:", folder, flush=True)
        if interactive or args.preview:
            try:
                os.startfile(str(folder / "ore.png"))
            except OSError:
                print("Preview:", folder / "ore.png")
        if not interactive:
            return
        correction = input("Enter a revision, or press Enter to finish: ").strip()
        if not correction:
            return
        previous, folder = folder.name, None


if __name__ == "__main__":
    if PYTHON.exists() and Path(sys.executable).resolve() != PYTHON.resolve():
        sys.exit(subprocess.call([str(PYTHON), str(Path(__file__).resolve()), *sys.argv[1:]]))
    try:
        main()
    except KeyboardInterrupt:
        sys.exit(130)
    except Exception as exc:
        print("Modeling failed:", exc, file=sys.stderr)
        sys.exit(1)
