"""Model a standalone reference prop with Local Modeller and capture it in native Ore."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import uuid

from filelock import FileLock
from PIL import Image
import requests
import trimesh

import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from roles import role

from contour_mesh import reference_map
from prop_sections import FORMAT, GUIDE, convert, arr, pt, entry

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OUTPUT = ROOT / "work/local-ai/outputs/props"
MODELS = {"local_modeller": role("local_modeller")}
API = role("local_modeller_url") or "http://127.0.0.1:1234"
FLAGS = getattr(subprocess, "CREATE_NO_WINDOW", 0)

# A revision may move, resize or recolor an existing contour without regenerating its geometry.
edit_fields = {"name": {"type": "string"}, "size": pt(3), "centers": arr(pt(3), 0, 12),
               "color": {"type": "string", "pattern": "^[0-9a-fA-F]{6}$"}}
edit = {"type": "object", "properties": edit_fields, "required": list(edit_fields), "additionalProperties": False}
changes = {"remove": arr({"type": "string"}, 0, 24), "edits": arr(edit, 0, 24), "parts": arr(entry, 0, 14)}
REVISION_FORMAT = {"type": "json_schema", "json_schema": {"name": "changes", "strict": True, "schema": {
    "type": "object", "properties": changes, "required": list(changes), "additionalProperties": False}}}

def worker_environment():
    return {key: value for key, value in os.environ.items()
            if not key.startswith("ANTHROPIC_") and key != "CLAUDE_CODE_OAUTH_TOKEN"}


def run_worker(session, worker, messages, schema):
    model = MODELS[worker]
    inventory = session.get(API + "/api/v1/models", timeout=10)
    inventory.raise_for_status()
    entry = next(m for m in inventory.json()["models"] if m["key"] == model)
    active = next((i["id"] for i in entry["loaded_instances"] if i.get("config", {}).get("context_length", 0) >= 8192), None)
    # Short Studio prop briefs can fit the preloaded chat instance. Keep the
    # normal 8192 load for long briefs and revisions with two pixel maps.
    if not active and os.getenv("ORE_STUDIO_PROP") == "1" and sum(len(m["content"].encode()) for m in messages) <= 3000:
        active = next((i["id"] for i in entry["loaded_instances"] if i.get("config", {}).get("context_length", 0) >= 6144), None)
    owned = active is None
    if owned:
        cli = Path.home() / ".lmstudio/bin/lms.exe"
        active = "ore-prop-" + uuid.uuid4().hex[:10]
        subprocess.run([str(cli), "load", model, "--identifier", active, "--context-length", "8192",
                        "--parallel", "1", "--gpu", "0.62", "-y"],
                       check=True, capture_output=True, timeout=240, env=worker_environment(), creationflags=FLAGS)
    try:
        payload = dict(model=active, temperature=0.1, messages=messages, response_format=schema, max_tokens=3900)
        response = session.post(API + "/v1/chat/completions", json=payload, timeout=900)
        if not response.ok:
            raise RuntimeError(response.text[:700])
        return json.loads(response.json()["choices"][0]["message"]["content"])
    finally:
        if owned:
            subprocess.run([str(cli), "unload", active], check=True, capture_output=True, timeout=90, env=worker_environment(), creationflags=FLAGS)

def export(folder, name, task):
    blender = os.getenv("ORE_BLENDER") or shutil.which("blender") or role("blender_path") or "blender"
    with (folder / "export.log").open("wb") as log:
        subprocess.run([blender, "-b", "--factory-startup", "--disable-autoexec", "--python-exit-code", "1", "-P",
                        str(HERE / "export_contours.py"), "--", str(folder)], check=True, stdout=log, stderr=subprocess.STDOUT, env=worker_environment(), timeout=120)
    mesh = trimesh.load(folder / "model.glb", force="scene").to_geometry()
    data = folder / "ore-data"
    rel = Path("assets/props") / name / "model.glb"
    dest = data / rel
    dest.parent.mkdir(parents=True,exist_ok=True)
    shutil.copyfile(folder / "model.glb", dest)
    record = dict(name=name, kind="prop", describe=task, path="res://" + rel.as_posix(), size=mesh.extents.tolist(),
                  triangles=len(mesh.faces), parts=json.loads((folder / "node-colors.json").read_text()))
    for path in (folder / "model.json", dest.with_suffix(".json")):
        path.write_text(json.dumps(record, indent=2), encoding="utf-8")
    (data / "assets/index.json").write_text(json.dumps([record]))
    (data / "library").mkdir(exist_ok=True)
    (data / "game/sandbox").mkdir(parents=True,exist_ok=True)
    (data / "game/sandbox/creatures.json").write_text("{}")
    with (folder / "ore.log").open("wb") as log:
        subprocess.run([str(ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe"), "--data", str(data), "--judge", "model",
                        name, "--out", str(folder / "ore.png")], check=True, stdout=log, stderr=subprocess.STDOUT, env=worker_environment(), timeout=100)
    with Image.open(folder / "ore.png") as sheet:
        sheet.verify()

def model_prop(reference, task, brief, worker="local_modeller", previous="", correction=""):
    ref = (ROOT / reference).resolve()
    if not ref.is_relative_to(ROOT) or ref.suffix.lower() not in {".png", ".jpg", ".jpeg", ".webp"}:
        raise ValueError("Supply a workspace reference image")
    folder = OUTPUT / (worker + "-" + uuid.uuid4().hex[:12])
    folder.mkdir(parents=True)
    import hashlib
    digest = hashlib.sha256(ref.read_bytes()).hexdigest()
    job = dict(worker=worker, reference=str(ref), sha256=digest, task=task, brief=brief, previous=previous, correction=correction)
    (folder / "assignment.json").write_text(json.dumps(job, indent=2), encoding="utf-8")
    text = task + "\nFable reference observations:\n" + brief + "\nTranslate any reference axis convention into the editor axes: +Z faces viewer, +X viewer right. Use hand-authored contours only, including slab profiles. Preserve material breakup as individually colored fitted wood boards or inlays where seen. Never bake lighting into geometry."
    prior = {}
    views = [ref]
    if previous:
        source = (OUTPUT / previous).resolve()
        if source.parent != OUTPUT or json.loads((source / "assignment.json").read_text("utf-8"))["sha256"] != digest:
            raise ValueError("Revision requires the same prop reference and a valid previous job")
        prior = {p["name"]: p for p in json.loads((source / "parts.json").read_text())["parts"]}
        text = (task + "\nUse +X toward viewer right, +Y up, +Z toward viewer. You are editing an existing asset."
                "\nExisting part names: " + ", ".join(prior) +
                "\nThe reference image is the TARGET. The second image is the OLD version. "
                "Follow Judge's matching-view review below. Use edits for changed dimensions, locations and colors, "
                "remove for obsolete parts, and parts for newly constructed details. Parts omitted are retained. "
                "Use measured target values in the review.\n" + correction)
        views.append(source / "ore.png")
    content = text + "\nTARGET pixels:\n" + reference_map(ref)
    if previous:
        content += "\nPrior submission (for identifying defects only, ignore the backdrop):\n" + reference_map(views[-1])
    content += "\nApply the reviewer corrections to the actual numeric sizes and centers first. Use target image colors."
    guide = GUIDE
    if previous:
        guide += (" You are in revision mode. In edits, use an existing exact part name, its new total size [width,height,depth], the "
                  "new list of centers and an sRGB hex color. Unchanged parts may be omitted. List the exact names of obsolete mesh parts in remove. "
                  "The parts list is solely for NEW parts or replacement outlines. Prioritize the reviewer's numeric values.")
    with FileLock(str(OUTPUT / "local-model.lock"), timeout=1800), requests.Session() as session:
        session.trust_env = False
        authored = run_worker(session, worker, [{"role": "system", "content": guide}, {"role": "user", "content": content}],
                              REVISION_FORMAT if previous else FORMAT)
    (folder / "response.json").write_text(json.dumps(authored))
    prior.update((part["name"], part) for part in authored["parts"])
    for edit in authored.get("edits", []):
        name = edit["name"]
        if name not in prior:
            continue
        if edit["centers"]:
            prior[name].update(edit)
        else:
            del prior[name]
    for obsolete in authored.get("remove", []):
        prior.pop(obsolete, None)
    spec = {"parts": list(prior.values())}
    (folder / "parts.json").write_text(json.dumps(spec))
    (folder / "contours.json").write_text(json.dumps(convert(spec)))
    export(folder, folder.name, task)
    return str(folder)

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("reference")
    parser.add_argument("task")
    parser.add_argument("--brief", type=Path, required=True, help="Judge brief JSON returned by prop_review.py")
    parser.add_argument("--worker", choices=MODELS, default="local_modeller")
    parser.add_argument("--previous", default="")
    parser.add_argument("--correction", default="")
    args = parser.parse_args()
    print(model_prop(args.reference, args.task, json.loads(args.brief.read_text("utf-8"))["result"], args.worker, args.previous, args.correction))
