"""Stage Portal 2 dialogue with VelvetVoice (run with $VELVETVOICE_DIR/venv/Scripts/python).
Each speaker's reference is a VelvetVoice designed voice (description) saying its sample; cues are cloned from it."""

import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import shutil
import sys
import wave

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
WORK = ROOT / "work/portal2-speech-repair"


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def save_json(path, value):
    temporary = path.with_suffix(".json.part")
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    temporary.replace(path)


def audio_metrics(path):
    from array import array

    with wave.open(str(path), "rb") as clip:
        channels, width, rate, frames = clip.getparams()[:4]
        if width != 2 or rate <= 0 or frames <= 0:
            raise ValueError(f"Expected nonempty 16-bit PCM: {path}")
        samples = array("h", clip.readframes(frames))
    if sys.byteorder != "little":
        samples.byteswap()
    if len(samples) != frames * channels:
        raise ValueError(f"Truncated PCM data: {path}")
    peak = max(abs(min(samples)), abs(max(samples)))
    return {
        "seconds": round(frames / rate, 6),
        "frames": frames,
        "rate": rate,
        "channels": channels,
        "peak_pcm16": peak,
        "clipped_samples": sum(sample in (-32768, 32767) for sample in samples),
        "sha256": hashlib.sha256(path.read_bytes()).hexdigest(),
    }


def render(velvet, target, request):
    import time, velvet_say
    import torch; torch.manual_seed(request.get("seed", 0))  # same seed, same take
    start = time.time()
    temporary = target.with_suffix(".part.wav")
    try:
        voice = request["ref_audio"] if "ref_audio" in request else velvet.generate_voice(description=request["description"], save_path=str(target.with_suffix(".voice.wav")))
        velvet_say.gen(velvet, request["text"], voice, temporary)
        metrics = audio_metrics(temporary)
        if metrics["channels"] != 1:
            raise ValueError("Expected mono VelvetVoice WAV")
        if metrics["clipped_samples"] or metrics["peak_pcm16"] < 100:
            raise ValueError("VelvetVoice returned clipped or silent PCM")
        temporary.replace(target)
    finally:
        temporary.unlink(missing_ok=True)
    return {**metrics, "render_seconds": round(time.time() - start, 3)}

def read_cues():
    with (HERE / "dialogue.tsv").open(encoding="utf-8-sig", newline="") as stream:
        rows = list(csv.DictReader(stream, delimiter="\t"))
    ids = [row["id"].upper() for row in rows]
    if len(set(ids)) != len(ids) or any(not re.fullmatch(r"(SP|MP|AT)-\d{2}[A-Z]?", cue) for cue in ids):
        raise ValueError("Unexpected or duplicate dialogue cue ID")
    return rows


def run(args):
    work = args.work.resolve()
    references = work / "references"
    candidates = work / "candidates"
    voices = read_json(HERE / "dialogue_voices.json")
    rows = read_cues()
    cue_ids = {row["id"] for row in rows}
    unknown = set(args.cue) - {cue.upper() for cue in cue_ids}
    if unknown:
        raise ValueError(f"Unknown cue IDs: {', '.join(sorted(unknown))}")
    if args.cue:
        rows = [row for row in rows if row["id"].upper() in args.cue]
    directions = {} if args.references_only else read_json(HERE / "dialogue_performance.json")
    if not args.references_only and set(directions) != cue_ids:
        raise ValueError("Performance directions must match the dialogue TSV cue IDs")

    for directory in (references, candidates):
        directory.mkdir(parents=True, exist_ok=True)
    manifest_path = work / "render-manifest.json"
    manifest = read_json(manifest_path) if manifest_path.exists() else {
        "engine": "VelvetVoice", "references": {}, "cues": {}
    }
    if args.cast_from:
        original = args.cast_from.resolve()
        previous = read_json(original / "render-manifest.json")
        for speaker in voices:
            record = previous["references"][speaker]
            source = original / "references" / f"{speaker}.wav"
            target = references / source.name
            if audio_metrics(source)["sha256"] != record["sha256"]:
                raise ValueError(f"Source cast reference has changed: {source}")
            if target.exists() and audio_metrics(target)["sha256"] != record["sha256"]:
                raise ValueError(f"Staged cast reference differs from source: {target}")
            if not target.exists():
                copy = target.with_suffix(".part.wav")
                shutil.copyfile(source, copy)
                copy.replace(target)
            manifest["references"][speaker] = record
        save_json(manifest_path, manifest)

    def take(section, key, target, request):
        print(f"Rendering {key}", flush=True)
        context = {**request}
        if "ref_audio" in context:
            context["reference_sha256"] = audio_metrics(Path(context.pop("ref_audio")))["sha256"]
        existing = manifest[section].get(key, {})
        if target.exists():
            if existing.get("request") == context and existing.get("sha256") == audio_metrics(target)["sha256"]:
                return
            raise ValueError(f"Candidate already exists with a different identity: {target}. Use a fresh --work directory.")
        try:
            record = render(velvet, target, request)
        except Exception as exc:
            manifest[section][key] = {"request": context, "error": f"{type(exc).__name__}: {exc}"}
            save_json(manifest_path, manifest)
            raise RuntimeError(f"{key}: {type(exc).__name__}: {exc}") from exc
        manifest[section][key] = {"request": context, "file": str(target.relative_to(work)), **record}
        save_json(manifest_path, manifest)
        print(f"{key}: {record['seconds']:.3f} s", flush=True)

    sys.path.insert(0, str(HERE.parent))
    import velvet_say
    velvet = velvet_say.load("voice_gen")
    for speaker, voice in voices.items():
        take("references", speaker, references / f"{speaker}.wav",
             {"text": voice["sample"], "description": voice["description"],
              "seed": voice["seed"], "num_step": 10, "guidance_scale": 2.2})
    if args.references_only:
        return
    for row in rows:
        cue, speaker = row["id"], row["speaker"]
        voice = voices[speaker]
        seed = voice["seed"] + int(hashlib.sha256(cue.encode()).hexdigest()[:6], 16) + args.seed_offset
        take("cues", cue, candidates / f"{cue.lower()}.wav",
             {"text": row["line"], "ref_audio": str(references / f"{speaker}.wav"),
              "instruct": voice["baseline"] + " " + directions[cue],
              "seed": seed, "num_step": 8, "guidance_scale": 2.0})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--work", type=Path, default=WORK, help="Separate staging directory")
    parser.add_argument("--references-only", action="store_true")
    parser.add_argument("--cue", type=str.upper, action="append", default=[], help="Stage only this cue (repeatable)")
    parser.add_argument("--seed-offset", type=int, default=0,
                        help="Change the delivery draw without changing the cast references")
    parser.add_argument("--cast-from", type=Path,
                        help="Reuse hash-verified cast WAVs from another staging directory")
    args = parser.parse_args()
    if (args.work.resolve() == (ROOT / "assets").resolve()
            or (ROOT / "assets").resolve() in args.work.resolve().parents):
        parser.error("--work must be outside the live assets directory")
    try:
        run(args)
    except Exception as exc:
        parser.exit(1, f"{type(exc).__name__}: {exc}\n")


if __name__ == "__main__":
    main()
