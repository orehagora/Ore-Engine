"""Render static turnaround references using the Picture Maker splash preset."""
import hashlib, json, shutil, sys, time
from pathlib import Path
import requests
from PIL import Image

root = Path(__file__).resolve().parents[1]
art = root / "assets/games/smash_bros_ultimate/roster_portraits"
out = root / "work/fighter-sheets"
url = "http://127.0.0.1:8189"
sources = json.loads((art / "sources.json").read_text(encoding="utf8"))

def save(file, job):
    tmp = file.with_suffix(".tmp")
    tmp.write_text(json.dumps(job, indent=2), encoding="utf8")
    tmp.replace(file)

def render(item):
    key, name = item["id"], item["name"]
    file = out / (key + ".json")
    src = root / item["splash"]
    digest = hashlib.sha256(src.read_bytes()).hexdigest()
    if file.exists():
        job = json.loads(file.read_text(encoding="utf8"))
        if job["sha256"] != digest:
            raise ValueError("Changed reference: " + key)
        if "sheet" in job:
            with Image.open(root / job["sheet"]) as im:
                im.verify()
            return
    else:
        graph = json.loads((art / "splash_preset.json").read_text(encoding="utf8"))
        graph["6"]["inputs"].update(width=960, height=512)
        graph["10"] = dict(class_type="LoadImage", inputs={})
        graph["11"] = dict(class_type="VAEEncode", inputs=dict(pixels=["10", 0], vae=["3", 0]))
        for node, kind in (("12", "positive"), ("13", "negative")):
            sampler = graph["7"]["inputs"]
            graph[node] = dict(class_type="ReferenceLatent",
                               inputs=dict(conditioning=sampler[kind], latent=["11", 0]))
            sampler[kind] = [node, 0]
        shutil.copyfile(src, out / "input" / src.name)
        graph["10"]["inputs"]["image"] = src.name
        graph["9"]["inputs"]["filename_prefix"] = key
        graph["7"]["inputs"]["seed"] = int(digest[:12],16)
        graph["4"]["inputs"]["text"] = (
            name + ". Full body PS1 low-poly turnaround sheet. Front, right side and back, "
            "three evenly spaced views of the same subject in a relaxed neutral stance, feet on one baseline, "
            "all three shown head to toe with space around. Preserve face, shape, colors and outfit from "
            "reference. Include all signature details. Neutral light grey background, matte vertex shading. No text.")
        r = requests.post(url + "/prompt",json={"prompt":graph},timeout=60)
        r.raise_for_status()
        pid = r.json()["prompt_id"]
        job = dict(reference=item["splash"],sha256=digest,prompt_id=pid,workflow=graph)
        save(file,job)
    pid = job["prompt_id"]
    print(key,name,pid,flush=True)
    for _ in range(900):
        h = requests.get(url + "/history/" + pid,timeout=30).json().get(pid)
        if h:
            if not h["status"]["completed"]:
                raise RuntimeError(str(h["status"])[:1000])
            image = h["outputs"]["9"]["images"][0]
            target = out / "output" / image["subfolder"] / image["filename"]
            with Image.open(target) as im:
                assert im.size == (960,512)
                im.verify()
            job["sheet"] = target.relative_to(root).as_posix()
            save(file,job)
            return
        time.sleep(2)
    raise TimeoutError(pid)

if __name__ == "__main__":
    args = requests.get(url + "/system_stats",timeout=10).json()["system"]["argv"]
    assert Path(args[args.index("--input-directory")+1]) == out / "input"
    for item in sources:
        if len(sys.argv) == 1 or item["id"] in sys.argv[1:]:
            render(item)
