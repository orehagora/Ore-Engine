"""Generate or reopen step one of an Ore fighter: its PS1 splash portrait."""
import argparse
from contextlib import contextmanager
import hashlib
import json
import msvcrt
import os
import time
from pathlib import Path

import requests
from PIL import Image


ROOT = Path(__file__).resolve().parents[1]
PRESET = ROOT / "assets/games/smash_bros_ultimate/roster_portraits/splash_preset.json"
SAVE = ROOT / "work/fighter-splashes"


@contextmanager
def prompt_lock(directory):
    with (directory / "generation.lock").open("a+b") as handle:
        handle.seek(0)
        while True:
            try:
                msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
                break
            except OSError:
                time.sleep(1)
        try:
            yield
        finally:
            handle.seek(0)
            msvcrt.locking(handle.fileno(), msvcrt.LK_UNLCK, 1)


def generate(prompt, endpoint="http://127.0.0.1:8189"):
    prompt = prompt.strip()
    if not prompt:
        raise ValueError("Enter a fighter name or description.")
    graph = json.loads(PRESET.read_text(encoding="utf-8"))
    template = graph["4"]["inputs"]["text"]
    graph["4"]["inputs"]["text"] = template.replace("{fighter}", prompt)
    key = hashlib.sha256(json.dumps(graph, sort_keys=True).encode()).hexdigest()
    directory = SAVE / key
    directory.mkdir(parents=True, exist_ok=True)
    with prompt_lock(directory):
        return render(directory, graph, prompt, endpoint)


def render(directory, graph, prompt, endpoint):
    target = directory / "splash.png"
    record = directory / "request.json"
    if target.is_file():
        with Image.open(target) as im:
            im.verify()
        return target
    endpoint = endpoint.rstrip("/")
    if record.is_file():
        job = json.loads(record.read_text(encoding="utf-8"))
    else:
        response = requests.post(endpoint + "/prompt", json={"prompt": graph}, timeout=30)
        response.raise_for_status()
        job = {"fighter_prompt": prompt, "workflow": graph, "prompt_id": response.json()["prompt_id"]}
        staged = directory / "request.partial.json"
        staged.write_text(json.dumps(job, indent=2), encoding="utf-8")
        staged.replace(record)
    job_id = job["prompt_id"]
    while True:
        response = requests.get(f"{endpoint}/history/{job_id}", timeout=30)
        response.raise_for_status()
        history = response.json().get(job_id)
        if history:
            break
        queue = requests.get(endpoint + "/queue", timeout=30)
        queue.raise_for_status()
        if not any(item[1] == job_id for group in queue.json().values() for item in group):
            # History can appear between the two requests.
            check = requests.get(f"{endpoint}/history/{job_id}", timeout=30)
            check.raise_for_status()
            history = check.json().get(job_id)
            if history:
                break
            record.rename(directory / (job_id + ".interrupted.json"))
            raise RuntimeError("Picture Maker lost this queued job. Run again to resubmit.")
        time.sleep(2)
    outputs = history.get("outputs", {}).get("9", {}).get("images", [])
    if not outputs:
        record.rename(directory / (job_id + ".failed.json"))
        raise RuntimeError(str(history.get("status", "Picture Maker produced no image."))[-2000:])
    result = requests.get(endpoint + "/view", params=outputs[0], timeout=30)
    result.raise_for_status()
    staged = directory / "splash.partial.png"
    staged.write_bytes(result.content)
    with Image.open(staged) as im:
        im.verify()
    staged.replace(target)
    return target


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("prompt", nargs="?", help="Any fighter name or visual description")
    parser.add_argument("--endpoint", default="http://127.0.0.1:8189")
    parser.add_argument("--show", action="store_true", help="Open the finished portrait")
    args = parser.parse_args()
    prompt = args.prompt or input("Fighter name or description: ")
    registry = PRESET.parent / "sources.json"
    published = json.loads(registry.read_text(encoding="utf-8")) if registry.is_file() else []
    path = next((ROOT / r["splash"] for r in published
                 if r["name"] == prompt.strip() and "splash" in r and (ROOT / r["splash"]).is_file()), None)
    if path is None:
        try:
            path = generate(prompt, args.endpoint)
        except (requests.RequestException, ValueError, RuntimeError) as exc:
            parser.exit(1, f"Fighter splash could not finish using {args.endpoint}: {exc}\n")
    print(path)
    if args.show or args.prompt is None:
        os.startfile(path)
