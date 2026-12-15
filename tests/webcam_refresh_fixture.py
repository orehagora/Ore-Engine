"""Offline Worker transport for the hidden webcam button integration test."""
import json
import os
from pathlib import Path
import sys
from uuid import uuid4

from PIL import Image

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"tools"))
from refresh_webcam import main


def shoot(reference, record, folder):
    """The judging shot without the engine: a plain picture, or none when ORE_JUDGE_SHOT=missing."""
    if os.environ.get("ORE_JUDGE_SHOT") == "missing":
        return None
    Image.new("RGB",(240,82),"#446688").save(folder/"judging.png")
    return folder/"judging.png"


def assign(mode, prompt, reference, *, directory, on_thread, output=None):
    if mode == "local_modeller":
        task = json.loads(prompt)
        base = {"actor":"res://fixture/new.glb","tints":{},"swap":{}} if task["area"]=="streamer" else {"items":[{"glb":"res://fixture/new.glb"}]}
        (directory/"base.json").write_text(json.dumps(base),encoding="utf8")
    runs = os.environ.get("ORE_JUDGE_RUNS")  # a log of each matching pass and the corrections it was given
    if runs and mode != "image":
        with open(runs,"a",encoding="utf-8") as log:
            log.write(json.dumps({"area":"streamer" if "actor" in json.loads((directory/"base.json").read_text(encoding="utf-8")) else "room",
                                  "fixes":"found these wrong" in prompt})+"\n")
    session = str(uuid4())
    on_thread(session)
    if mode == "image":
        Image.new("RGB",(120,82),"#446688").save(directory/"reference.png")
    else:
        with Image.open(reference) as ref:
            assert ref.getpixel((0,0)) == (68,102,136)
        base = json.loads((directory/"base.json").read_text(encoding="utf-8"))
        if "actor" in base:
            base["tints"]["torso"] = "#446688"
        else:
            base["ambient"] = "#446688"
        output.write_text(json.dumps(base),encoding="utf-8")
    return 0


if __name__ == "__main__":
    import tempfile
    with tempfile.TemporaryDirectory() as isolated_home:
        os.environ["CODEX_HOME"] = isolated_home
        # No judge is ever called from an automated run: a canned answer (approved unless the run sets its own).
        os.environ.setdefault("ORE_JUDGE_FAKE",json.dumps({"score":9,"verdict":"approved","wrong":[]}))
        result = main(assign, shoot)
        assert not list(Path(isolated_home).rglob("*.png"))
        raise SystemExit(result)
