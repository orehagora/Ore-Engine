"""Local Picture Maker image production and approved-menu sheet extraction."""
import argparse
from contextlib import closing, nullcontext
import hashlib
import io
import json
from pathlib import Path
import shutil
import sys
import tempfile
import time
from uuid import uuid4

from PIL import Image
import requests
import websocket

from roles import role

URL = role("picture_maker_url") or "http://127.0.0.1:8188"
MODEL = role("picture_maker")


def node(kind, **inputs):
    return {"class_type": kind, "inputs": inputs}


def generate(prompt, output, reference=None, *, width=960, height=640, log=None,
             native_references=()):
    output = Path(output)
    if not prompt.strip() or any(n < 16 or n % 16 for n in (width, height)):
        raise ValueError("Provide a prompt and dimensions in multiples of 16.")
    if reference and native_references:
        raise ValueError("Choose either a single reference or native reference crops.")
    references = (reference,) if reference else tuple(native_references)
    ident = uuid4()
    graph = {
        "1": node("UNETLoader", unet_name=MODEL, weight_dtype="default"),
        "2": node("CLIPLoader", clip_name="qwen3vl_4b_int8_convrot.safetensors", type="flux3", device="default"),
        "3": node("VAELoader", vae_name="flux2-vae.safetensors"),
        "4": node("CLIPTextEncode", clip=["2", 0], text=prompt),
        "5": node("CLIPTextEncode", clip=["2", 0], text=""),
        "6": node("EmptyFlux2LatentImage", width=width, height=height, batch_size=1),
        "7": node("KSampler", model=["1", 0], positive=["4", 0], negative=["5", 0], latent_image=["6", 0],
                  seed=ident.int % (2**53), steps=30, cfg=3.5, sampler_name="euler", scheduler="simple", denoise=1.0),
        "8": node("VAEDecode", samples=["7", 0], vae=["3", 0]),
        "9": node("SaveImageWebsocket", images=["8", 0]),
    }
    # Desktop Picture Maker can run with custom nodes disabled. Use a unique, disposable
    # output in its configured local output directory when websocket saving is absent.
    capabilities = requests.get(URL + "/object_info/SaveImageWebsocket", timeout=10)
    capabilities.raise_for_status()
    disk = "SaveImageWebsocket" not in capabilities.json()
    folder = nullcontext()
    if references or disk:
        stats = requests.get(URL + "/system_stats", timeout=10)
        stats.raise_for_status()
        argv = stats.json()["system"]["argv"]
    if disk:
        if "--output-directory" not in argv:
            raise RuntimeError("Local Picture Maker needs a configured output directory or SaveImageWebsocket.")
        spool = Path(argv[argv.index("--output-directory") + 1])
        prefix = "ore_" + ident.hex
        graph["9"] = node("SaveImage", images=["8", 0], filename_prefix=prefix)
    if references:
        if "--input-directory" not in argv:
            raise RuntimeError("Local Picture Maker must expose its input directory for reference jobs.")
        folder = tempfile.TemporaryDirectory(prefix="ore-flux-", dir=argv[argv.index("--input-directory") + 1])
    with folder as temp:
        for index, source in enumerate(references):
            ref = Path(temp) / ("reference.png" if reference else f"reference-{index + 1}.png")
            with Image.open(source) as image:
                if reference:
                    image.thumbnail((960, 960), Image.Resampling.LANCZOS)
                image.convert("RGB").save(ref)
            load, encode, positive, negative = (str(10 + index * 4 + offset) for offset in range(4))
            graph[load] = node("LoadImage", image=f"{ref.parent.name}/{ref.name}")
            graph[encode] = node("VAEEncode", pixels=[load, 0], vae=["3", 0])
            for number, kind in ((positive, "positive"), (negative, "negative")):
                graph[number] = node("ReferenceLatent", conditioning=graph["7"]["inputs"][kind], latent=[encode, 0])
                graph["7"]["inputs"][kind] = [number, 0]
        with closing(websocket.create_connection(URL.replace("http:", "ws:") + "/ws?clientId=" + ident.hex,
                                                 timeout=15, suppress_origin=True)) as sock:
            response = requests.post(URL + "/prompt", json={"prompt": graph, "client_id": ident.hex}, timeout=30)
            if not response.ok:
                raise RuntimeError("Local Picture Maker rejected the workflow: " + response.text[:1200])
            job = response.json()["prompt_id"]
            print(f"Local Picture Maker {MODEL}, job {job}", file=log or sys.stderr, flush=True)
            png = None
            output_node = False
            deadline = time.monotonic() + 1800
            while time.monotonic() < deadline:
                try:
                    event = sock.recv()
                except websocket.WebSocketTimeoutException:
                    continue
                if isinstance(event, bytes):
                    if output_node and event[8:16] == bytes.fromhex("89504e470d0a1a0a"):
                        png = event[8:]
                    continue
                if not event:
                    raise RuntimeError("Local Picture Maker closed the connection.")
                message = json.loads(event)
                data = message.get("data", {})
                if data.get("prompt_id") != job:
                    continue
                if message["type"] in ("execution_error", "execution_interrupted"):
                    raise RuntimeError(f"Picture Maker {job}: {data.get('exception_message', message['type'])}")
                if message["type"] == "executing":
                    output_node = data.get("node") == "9"
                    if data.get("node") is None:
                        break
            else:
                raise TimeoutError(f"Picture Maker job {job} exceeded 30 minutes")
            if disk:
                saved, = spool.glob(prefix + "_*.png")
                try:
                    png = saved.read_bytes()
                finally:
                    saved.unlink()
    if png is None:
        raise RuntimeError(f"Picture Maker job {job} returned no output image.")
    with Image.open(io.BytesIO(png)) as check:
        check.verify()
    output.parent.mkdir(parents=True, exist_ok=True)
    staged = output.with_name(output.name + "." + ident.hex + ".tmp")
    try:
        staged.write_bytes(png)
        staged.replace(output)
    finally:
        staged.unlink(missing_ok=True)
    return {"model": MODEL, "prompt_id": job, "prompt": prompt, "seed": graph["7"]["inputs"]["seed"]}


def extract_batch(manifest, destination):
    manifest, destination = Path(manifest), Path(destination)
    spec = json.loads(manifest.read_text(encoding="utf-8-sig"))
    approved = (manifest.parent / spec["approved_screen"]).resolve(strict=True)
    if destination.exists():
        raise FileExistsError("Use a new output directory for this menu revision.")
    destination.parent.mkdir(parents=True, exist_ok=True)
    exports, jobs = {}, []
    with tempfile.TemporaryDirectory(dir=destination.parent) as scratch:
        batch = Path(scratch) / "batch"
        batch.mkdir()
        shutil.copyfile(approved, batch / "approved.png")
        groups = [spec.get("crops", {})] + [s["crops"] for s in spec.get("sheets", [])]
        names = [name for group in groups for name in group]
        if not names or len(set(n.casefold() for n in names)) != len(names):
            raise ValueError("Provide unique crop filenames across the batch.")
        for name in names:
            if Path(name).name != name or not name.lower().endswith(".png") or name.casefold() == "approved.png" or name.lower().startswith("sheet-"):
                raise ValueError(f"Invalid crop filename: {name}")
        for index, crops in enumerate(groups):
            source = batch / "approved.png"
            if index:
                sheet = spec["sheets"][index-1]
                source = batch / f"sheet-{index}.png"
                width, height = sheet["size"]
                instructions = (
                    "Create an isolated UI asset sheet. Use the reference for shape, palette and finish. "
                    "Leave every label area blank for live text. Exclude all letters, numbers, words, "
                    "logos, captions, and copies of the reference screen. Keep each element fully inside "
                    "its assigned cell with clear space around its silhouette."
                )
                prompt = sheet["prompt"] + "\n" + instructions
                jobs.append(generate(prompt, source, approved, width=width, height=height))
            with Image.open(source) as art:
                for name, bounds in crops.items():
                    x, y, right, bottom = bounds
                    if not (all(type(v) is int for v in bounds) and 0 <= x < right <= art.width and 0 <= y < bottom <= art.height):
                        raise ValueError(f"{name} lies outside {source.name}")
                    art.crop(bounds).save(batch / name)
                    exports[name] = {"source": source.name, "crop_xyxy": bounds}
        receipt = {"approved_screen": str(approved), "sha256": hashlib.sha256(approved.read_bytes()).hexdigest(),
                   "exports": exports, "generated_sheets": jobs}
        (batch / "manifest.json").write_text(json.dumps(receipt, indent=2), encoding="utf-8")
        batch.rename(destination)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    subs = cli.add_subparsers(dest="command", required=True)
    one = subs.add_parser("image")
    one.add_argument("--out", required=True, type=Path)
    one.add_argument("--reference", type=Path)
    one.add_argument("--width", type=int, default=960)
    one.add_argument("--height", type=int, default=640)
    batch = subs.add_parser("batch")
    batch.add_argument("manifest", type=Path)
    batch.add_argument("destination", type=Path)
    args = cli.parse_args()
    if args.command == "batch":
        extract_batch(args.manifest, args.destination)
    else:
        generate(sys.stdin.read(), args.out, args.reference, width=args.width, height=args.height)
