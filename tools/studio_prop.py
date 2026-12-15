"""Ore Studio's local single-prop job. Run in a hidden helper process."""
import hashlib
import json
import os
from pathlib import Path
import sys
import traceback

from new_model import OUTPUT, ROOT, TYPES, find_job, generate, pick, read_job, reference

sys.path.insert(0, str(ROOT / "tools/local_ai"))


def supplied_image():
    from PIL import ImageGrab
    try:
        value = ImageGrab.grabclipboard()
    except OSError:
        value = None
    if isinstance(value, list):
        if len(value) == 1 and Path(value[0]).suffix.lower() in TYPES:
            return value[0]
    elif value is not None:
        import io
        data = io.BytesIO()
        value.save(data, format="PNG")
        content = data.getvalue()
        ref = OUTPUT / "references" / (hashlib.sha256(content).hexdigest() + ".png")
        ref.parent.mkdir(parents=True, exist_ok=True)
        if not ref.exists():
            ref.write_bytes(content)
        return ref
    raise ValueError("Copy one image or image file, or select Choose a file.")


def run(task, previous, report, clipboard=False):
    if previous:
        job = read_job(OUTPUT / previous)
        src, digest = reference(job["reference"])
        if digest != job["sha256"]:
            raise ValueError("The reference changed. Start a new model.")
        if not task.strip():
            raise ValueError("Enter a correction first.")
        report("Revising the previous prop with Local Modeller...")
        return generate(src, job["task"], job["brief"], previous, task.strip())
    report("Reading the copied image..." if clipboard else "Waiting for a reference file...")
    filename = supplied_image() if clipboard else pick()
    if not filename:
        return None
    src, digest = reference(filename)
    task = task.strip() or "Model the single pictured prop at real-world scale."
    folder = find_job(task, digest)
    if folder:
        return folder
    report("Local Modeller is modeling. Blender export and Ore capture follow automatically.")
    return generate(src, task, "Match the supplied prop silhouette, material colors, openings and attachments. " + task, "", "")


def main(path):
    def report(status, job=""):
        tmp = path.with_suffix(".tmp")
        tmp.write_text(json.dumps(dict(status=status, job=job)), encoding="utf8")
        tmp.replace(path)
    try:
        request = json.loads(path.read_text(encoding="utf8"))
        folder = run(request["task"], request["previous"], report, request.get("clipboard", False))
        if folder is None:
            report("Canceled. The previous model is unchanged.")
        else:
            report("Ready. Blender source, GLB and Ore preview saved.", folder.name)
        return 0
    except Exception as exc:
        path.with_suffix(".log").write_text(traceback.format_exc(), encoding="utf8")
        report("Modeling failed. " + str(exc)[:260])
        return 1


if __name__ == "__main__":
    sys.exit(main(Path(sys.argv[1])))
