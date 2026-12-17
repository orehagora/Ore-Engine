"""Execute the reference, author, Ore capture and Astra correction loop for one local prop."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import shutil
import uuid

from model_prop import HERE, ROOT, OUTPUT, MODELS, model_prop, export
from prop_paint import bake
from paint_feedback import calibrate

def ask_astra(reference, task, destination, render=None, map_paint=False, texture_only=False, previous_paint=None):
    # Project Python supplies Astra's normal launcher dependencies.
    command = [os.getenv("ORE_JUDGE_PYTHON", "py"), "-3"] if not os.getenv("ORE_JUDGE_PYTHON") else [os.environ["ORE_JUDGE_PYTHON"]]
    command += [str(HERE / "prop_review.py"), str(reference), str(destination), "--task", task]
    if render:
        command += ["--render", str(render)]
    if map_paint:
        command.append("--map-paint")
    if texture_only:
        command.append("--texture-only")
    if previous_paint:
        command.extend(["--previous-paint", str(previous_paint)])
    subprocess.run(command, check=True, cwd=ROOT)
    return json.loads(destination.read_text("utf-8"))

def reviewed_prop(reference, task, worker="local_modeller", brief_file=None, first_job=None, resume=None):
    ref = (ROOT / reference).resolve()
    if not ref.is_relative_to(ROOT) or not ref.is_file():
        raise ValueError("Choose a reference image inside the Ore workspace")
    book = OUTPUT / ("review-" + uuid.uuid4().hex[:12])
    book.mkdir(parents=True)
    brief = json.loads(Path(brief_file).read_text("utf-8")) if brief_file else ask_astra(ref, task, book / "brief.json")
    (book / "brief.json").write_text(json.dumps(brief, indent=2), encoding="utf-8")
    history = []
    best = None
    stale = 0
    if resume:
        last = json.loads(Path(resume).read_text("utf-8"))
        if last["worker"] != worker or Path(last["reference"]) != ref:
            raise ValueError("Review belongs to a different assignment")
        best = max(last["history"], key=lambda item: (item["score"], item["marks"][2]))
        assignment = json.loads((OUTPUT / best["job"] / "assignment.json").read_text("utf-8"))
        if assignment["task"] != task or assignment["brief"] != brief["result"]:
            raise ValueError("Original task and brief are required to resume")
        history = last["history"]
    while True:
        if first_job and not history:
            folder = OUTPUT / first_job
            assignment = json.loads((folder / "assignment.json").read_text("utf-8"))
            if assignment["worker"] != worker or Path(assignment["reference"]) != ref or assignment["task"] != task or assignment["brief"] != brief["result"]:
                raise ValueError("First candidate belongs to a different assignment")
        else:
            correction = best["feedback"] if best else ""
            if best and history[-1]["job"] != best["job"]:
                correction += "\nAlso address unresolved issues from the last attempt; preserve the retained geometry where already correct: " + history[-1]["feedback"]
            folder = Path(model_prop(str(ref), task, brief["result"], worker,
                                     best["job"] if best else "", correction))
        verdict = ask_astra(ref, task, folder / "judge.json", folder / "ore.png")
        candidate = dict(job=folder.name, **verdict)
        history.append(candidate)
        if not best or candidate["score"] > best["score"]:
            best = candidate
            stale = 0
        else:
            if candidate["score"] == best["score"] and candidate["marks"][2] > best["marks"][2]:
                best = candidate
            stale += 1
        summary = dict(worker=worker, reference=str(ref), best=best, history=history,
                       passed=best["score"] > 8, plateau=stale >= 2)
        (book / "results.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
        if summary["passed"] or summary["plateau"]:
            break
    return paint_retained_prop(ref, task, book, best, summary)


def paint_retained_prop(ref, task, book, best, summary):
    """Keep the accepted geometry fixed through all reference-paint corrections."""
    solid = OUTPUT / best["job"]
    progress = book / "results.json"
    if progress.exists():
        saved = json.loads(progress.read_text("utf-8"))
        if saved.get("geometry", {}).get("job") == best["job"]:
            summary = saved
    summary["geometry"] = best
    history = summary.setdefault("paint_history", [])
    best_paint = max(history, key=lambda p: p["score"]) if history else None
    stale = 0
    names = {part["name"] for part in json.loads((solid / "parts.json").read_text())["parts"]}
    while True:
        job = summary.get("pending_paint") or ("local-modeller-paint-" + uuid.uuid4().hex[:12])
        painted = OUTPUT / job
        painted.mkdir(exist_ok=True)
        summary["pending_paint"] = job
        progress.write_text(json.dumps(summary, indent=2), encoding="utf-8")
        for filename in ("contours.json", "parts.json", "assignment.json"):
            shutil.copyfile(solid / filename, painted / filename)
        if not (painted / "ore.png").exists():
            brief_file = painted / "paint-brief.json"
            plan = (json.loads(brief_file.read_text("utf-8")) if brief_file.exists() else
                    ask_astra(ref, task, brief_file, solid / "ore.png", map_paint=True,
                              previous_paint=OUTPUT / best_paint["job"] if best_paint else None))
            if set(plan["patches"]) != names:
                raise ValueError(f"Paint plan must cover the retained mesh parts. Saved solid model in {solid}")
            bake(painted, ref, plan["patches"], plan.get("detail_gain"))
            export(painted, painted.name, task)
        if not (painted / "calibration-complete.json").exists():
            if not (painted / "before-calibration.png").exists():
                shutil.copyfile(painted / "ore.png", painted / "before-calibration.png")
            else:
                # Restore the sampled pixels before retrying a partially completed feedback pass.
                for atlas in (painted / "source-texels").glob("material-*.png"):
                    shutil.copyfile(atlas, painted / atlas.name)
                export(painted, painted.name, task)
            adjusted = calibrate(painted, painted.name)
            if adjusted:
                export(painted, painted.name, task)
            (painted / "calibration-complete.json").write_text(json.dumps({"measured_regions":len(adjusted)}))
        verdict = ask_astra(ref, task, painted / "judge.json", painted / "ore.png", texture_only=True)
        candidate = dict(job=painted.name, **verdict)
        summary.pop("pending_paint", None)
        summary["paint_history"].append(candidate)
        if not best_paint or verdict["score"] > best_paint["score"]:
            best_paint, stale = candidate, 0
        else:
            stale += 1
        summary.update(best=best_paint, passed=best_paint["score"] > 8 and best["score"] > 8,
                       texture_plateau=stale >= 2)
        (book / "results.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")
        if best_paint["score"] > 8 or stale >= 2:
            break
    chosen = OUTPUT / best_paint["job"]
    return dict(results=str(book / "results.json"), model=str(chosen / "model.glb"), capture=str(chosen / "ore.png"),
                score=best_paint["score"], geometry_score=best["score"], solid=str(solid / "model.glb"))


if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("reference")
    p.add_argument("task")
    p.add_argument("--worker", choices=MODELS, default="local_modeller")
    p.add_argument("--brief", type=Path)
    p.add_argument("--first-job")
    p.add_argument("--resume", type=Path, help="Resume the best candidate after a worker improvement")
    p.add_argument("--result-file", type=Path)
    args = p.parse_args()
    result = reviewed_prop(args.reference, args.task, args.worker, args.brief, args.first_job, args.resume)
    if args.result_file:
        args.result_file.write_text(json.dumps(result), encoding="utf-8")
    print(json.dumps(result))
