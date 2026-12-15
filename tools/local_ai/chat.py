"""Project tools for local model. Generated assets live in work/local-ai/outputs."""
import os
from pathlib import Path
import socket
import subprocess
import sys


import threading
import time
import uuid

import requests
import psutil
from mcp.server.fastmcp import FastMCP

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from roles import role

LOCAL = role("local_modeller_url") or "http://127.0.0.1:1234"

ROOT = Path(__file__).resolve().parents[2]
DATA = ROOT / "work/local-ai"
COMFY = DATA / "ComfyUI"
OUT = DATA / "outputs"
OUT.mkdir(exist_ok=True, parents=True)
SERVER = FastMCP("Stream Everything Local", instructions=(
    "Delegate local coding experiments to Local Modeller via delegate_coding. "
    "Use make_prop_from_reference for local Ore prop modeling and Judge review. Local Modeller authors the geometry. "
    "Use find_saved_mesh for existing Ore models and make_image for image generation. "
    "Report the actual paths returned by the tools."
))
GPU = threading.Lock()
FLAGS = getattr(subprocess, "CREATE_NO_WINDOW", 0)
ENV = dict(os.environ, HF_HUB_OFFLINE="1", HF_HUB_CACHE=str(DATA / "cache/hub"),
           TORCH_HOME=str(DATA / "cache/torch"), PYTHONUTF8="1")
SOURCE_EXT = {".cpp", ".c", ".h", ".hpp", ".py", ".gd", ".md", ".glsl"}
SOURCE_DIRS = ("engine/core", "engine/game", "engine/shell", "engine/room", "engine/judging",
               "engine/live", "engine/tests", "engine/tools", "tools", "tests", "game")
PICTURE_FILES = {"diffusion_models": "flux3-image-klein-int8-convrot.safetensors",
              "text_encoders": "qwen3vl_4b_int8_convrot.safetensors",
              "vae": "flux2-vae.safetensors"}
BASE_PICTURE = "picture-model.safetensors"

def source_path(path):
    resolved = (ROOT / path).resolve()
    if resolved.suffix.lower() in SOURCE_EXT and any(
        resolved.is_relative_to(ROOT / folder) for folder in SOURCE_DIRS
    ):
        return resolved
    if resolved in {ROOT / "README.md", ROOT / "AGENTS.md", ROOT / "docs/PLAN_FAST_GAMES.md"}:
        return resolved
    raise ValueError("Choose a source file returned by find_source.")

@SERVER.tool()
def find_source(filename: str) -> list[str]:
    """Find up to 60 project source files by a substring of their filename."""
    results = []
    for folder in SOURCE_DIRS:
        for item in (ROOT / folder).rglob("*"):
            if item.suffix.lower() in SOURCE_EXT and filename.lower() in item.name.lower():
                results.append(source_path(item).relative_to(ROOT).as_posix())
                if len(results) == 60:
                    return results
    return results

@SERVER.tool()
def read_source(path: str, first_line: int = 1) -> str:
    """Read a page of project code or the project instructions, using a relative path."""
    lines = source_path(path).read_text(encoding="utf-8", errors="replace").splitlines()
    start = max(0, first_line - 1)
    return "\n".join(lines[start:start + 120])[:12000]

@SERVER.tool()
def save_code_draft(filename: str, content: str) -> str:
    """Save a new source file or unified diff in the local project's drafts folder for review."""
    name = Path(filename)
    if name.name != filename or name.suffix.lower() not in SOURCE_EXT | {".diff", ".patch"}:
        raise ValueError("Supply a source filename or .patch filename without directories")
    drafts = DATA / "drafts"
    drafts.mkdir(exist_ok=True)
    output = drafts / name
    with output.open("x", encoding="utf-8") as stream:
        stream.write(content)
    return str(output)

def load_worker(identifier):
    """Keep the coordinator and the requested local worker within desktop memory."""
    key = role("local_modeller")
    api = requests.get(LOCAL + "/api/v1/models", timeout=15)
    api.raise_for_status()
    active = {model["key"]: [inst["id"] for inst in model.get("loaded_instances", [])]
              for model in api.json()["models"]}
    for instance in active.get(key, []):
        if instance in {identifier, key}:
            return instance
    loaded = requests.post(LOCAL + "/api/v1/models/load",
                           json={"model": key, "context_length": 6144}, timeout=240)
    loaded.raise_for_status()
    return loaded.json()["instance_id"]


@SERVER.tool()
def delegate_coding(task: str, filename: str, source_file: str = "") -> str:
    """Assign programming to the local Local Modeller worker. Saves its answer as a new code draft and returns the path."""
    name = Path(filename)
    if filename != name.name or name.suffix.lower() not in SOURCE_EXT | {".patch", ".diff"}:
        raise ValueError("Use a single source filename")
    context = read_source(source_file) if source_file else ""
    with GPU:
        worker = load_worker("ore-local-modeller")
        result = requests.post(LOCAL + "/v1/chat/completions", json={
            "model": worker, "temperature": 0, "max_tokens": 1400,
            "messages": [{"role": "system", "content": "Write the requested file. Return only its contents, without Markdown fences."},
                         {"role": "user", "content": f"File: {filename}\nTask: {task}\nSource excerpt:\n{context}"}],
        }, timeout=300)
    result.raise_for_status()
    reply = result.json()["choices"][0]
    code = (reply["message"]["content"] or "").strip()
    if not code or reply["finish_reason"] == "length":
        raise RuntimeError("Local Modeller returned an empty or truncated draft")
    if code.startswith("```") and code.endswith("```"):
        code = "\n".join(code.splitlines()[1:-1])
    job = DATA / "drafts" / uuid.uuid4().hex
    job.mkdir(parents=True)
    output = job / name
    output.write_text(code + "\n", encoding="utf-8")
    return str(output)

@SERVER.tool()
def make_prop_from_reference(reference: str, task: str, worker: str = "local_modeller") -> dict:
    """Model a workspace reference image in Ore. Uses Local Modeller. Returns the best GLB, capture, and Judge score."""
    from reviewed_prop import reviewed_prop
    if worker != "local_modeller":
        raise ValueError("The installed local modeller is local_modeller")
    with GPU:
        return reviewed_prop(reference, task, worker)

@SERVER.tool()
def find_saved_mesh(query: str) -> list[str]:
    """Look up an existing Ore model before recreating it. Returns matching in-game GLBs, ranked by name and tags."""
    import json
    import re
    words = re.findall(r"[a-z0-9]+", query.lower())
    if not words:
        return []
    results = []
    for category in (ROOT / "assets").iterdir():
        if not category.is_dir() or category.name.startswith(("_",".")):
            continue
        for mesh in category.glob("*/*.glb"):
            if mesh.is_symlink() or not mesh.resolve().is_relative_to(ROOT / "assets"):
                continue
            record = {}
            try:
                record = json.loads(mesh.with_suffix(".json").read_text("utf-8-sig"))
            except (OSError, ValueError):
                pass
            tokens = re.findall(r"[a-z0-9]+", (mesh.stem + " " + " ".join(record.get("tags",[]))).lower())
            if all(word in tokens or word in "".join(mesh.stem.split("_")) for word in words):
                score = int(mesh.stem.replace("_"," ") == " ".join(words)) + sum(word in mesh.stem for word in words)
                results.append((-score, mesh.relative_to(ROOT).as_posix()))
    return [path for _, path in sorted(results)[:20]]


def graph(prompt, job, diffusion=None):
    diffusion = diffusion or PICTURE_FILES["diffusion_models"]
    base = diffusion == BASE_PICTURE
    def node(kind, **inputs):
        return {"class_type": kind, "inputs": inputs}
    return {
        "1": node("UNETLoader", unet_name=diffusion, weight_dtype="default"),
        "2": node("CLIPLoader", clip_name=PICTURE_FILES["text_encoders"], type="flux3", device="cpu"),
        "3": node("VAELoader", vae_name=PICTURE_FILES["vae"]),
        "4": node("CLIPTextEncode", clip=["2", 0], text=prompt),
        "5": node("CLIPTextEncode", clip=["2", 0], text=""),
        "6": node("EmptyFlux2LatentImage", width=640, height=480, batch_size=1),
        "7": node("KSampler", model=["1", 0], positive=["4", 0], negative=["5", 0],
                  latent_image=["6", 0], seed=uuid.uuid4().int % (2**53), steps=50 if base else 15, cfg=4. if base else 1.,
                  sampler_name="er_sde", scheduler="simple", denoise=1.),
        "8": node("VAEDecode", samples=["7", 0], vae=["3", 0]),
        "9": node("SaveImage", images=["8", 0], filename_prefix=job),
    }

@SERVER.tool()
def make_image(prompt: str) -> str:
    """Generate a local 640x480 PNG with Picture Maker INT8 for project experiments."""
    roots = [COMFY / "models", Path(os.environ["LOCALAPPDATA"]) / "Comfy-Desktop/ComfyUI-Shared/models",
             Path(os.environ.get("COMFY_MODELS", "models"))]
    diffusion = next((name for name in [PICTURE_FILES["diffusion_models"], BASE_PICTURE]
                      if any((p / "diffusion_models" / name).is_file() for p in roots)), None)
    if not diffusion:
        raise FileNotFoundError("Missing the Picture Maker INT8 diffusion model")
    for folder in ("text_encoders", "vae"):
        if not any((p / folder / PICTURE_FILES[folder]).is_file() for p in roots):
            raise FileNotFoundError(PICTURE_FILES[folder])
    job = uuid.uuid4().hex
    with GPU, (OUT / (job + ".log")).open("w", encoding="utf-8") as log:
        with socket.socket() as sock:
            sock.bind(("127.0.0.1", 0))
            port = sock.getsockname()[1]
        url = f"http://127.0.0.1:{port}"
        import yaml
        config = OUT / (job + ".yaml")
        config.write_text(yaml.safe_dump({f"library{i}": {"base_path": str(p), **{k:k for k in PICTURE_FILES}}
                                         for i,p in enumerate(roots) if p.is_dir()}), encoding="utf-8")
        worker = subprocess.Popen([sys.executable, "main.py", "--listen", "127.0.0.1",
            "--port", str(port), "--offline", "--lowvram", "--disable-all-custom-nodes",
            "--extra-model-paths-config", str(config), "--output-directory", str(OUT)],
            cwd=COMFY, env=ENV,
            stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT, creationflags=FLAGS)
        try:
            for _ in range(180):
                if worker.poll() is not None:
                    raise RuntimeError(f"Picture Maker startup failed. See {log.name}")
                try:
                    if requests.get(url + "/system_stats", timeout=2).ok:
                        break
                except requests.ConnectionError:
                    pass
                time.sleep(1)
            response = requests.post(url + "/prompt", json={"prompt": graph(prompt, job, diffusion)}, timeout=15)
            response.raise_for_status()
            task = response.json()["prompt_id"]
            for _ in range(900):
                if worker.poll() is not None:
                    raise RuntimeError(f"Picture Maker exited. See {log.name}")
                history = requests.get(f"{url}/history/{task}", timeout=5).json().get(task)
                if history:
                    if history["status"]["status_str"] != "success":
                        raise RuntimeError(f"Image generation failed. See {log.name}")
                    return str(OUT / history["outputs"]["9"]["images"][0]["filename"])
                time.sleep(1)
            raise TimeoutError("Image generation timed out")
        finally:
            if worker.poll() is None:
                for child in psutil.Process(worker.pid).children(recursive=True):
                    child.terminate()
            worker.terminate()
            worker.wait(timeout=30)
            config.unlink(missing_ok=True)

if __name__ == "__main__":
    SERVER.run()


