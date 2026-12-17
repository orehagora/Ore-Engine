"""Build a webcam preset from a disposable Picture Maker image. Ore commits the finished record."""
import argparse
from contextlib import contextmanager
import ctypes
import json
import math
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import time
from uuid import uuid4

from PIL import Image
import chatters
from ore_picture import generate
from ore_worker import dispatch
from roles import role

ROOT = Path(__file__).resolve().parents[1]
ENGINE = ROOT/"engine/build/bin/RelWithDebInfo/OreEngine.exe"
ROOM_REFERENCE_PROMPT = """Room description: insert prompt here

Create a single 4:3 reference image for building the streaming room described above. Use the room description to determine the setting, architecture or terrain, materials, colors, and lighting. Make the room’s layout and the placement of the streaming equipment easy to reproduce in 3D.

Show the exact view from the streamer's facecam, positioned at seated eye level near the front-left edge of the desk and aimed diagonally at the empty seat. Center the seat, show the room or environment behind it, and keep the top of the desk visible across the lower foreground. The streamer and the facecam are out of frame.

Show exactly three peripherals on the desk and no computer monitor or screen. Put a full-size keyboard with distinct rows of keys across the lower center and a separate wired two-button mouse on the seated person's right (the left side of the webcam image). Aim both peripherals away from the chair toward the camera. The keyboard's long spacebar and the mouse's rounded palm rest are closest to the chair. The function-key row and the mouse buttons, scroll wheel and cable exit are closest to the camera, along the bottom of the image. The key legends read upright from the chair and upside down from the camera. The numeric keypad is on the same side as the mouse. Add a small microphone on a boom arm near the edge of the shot.

Build the desk, chair, keyboard, mouse, and microphone arm from materials and shapes that belong in the described setting. Keep each piece recognizable. Preserve enough visible floor, walls or terrain, and background landmarks to guide the room build from this camera angle.

Render the entire scene as a direct capture from a late-1990s PlayStation 1 game. Use a 320×240 look with nearest-neighbor scaling, low-poly geometry, jagged silhouettes, low-resolution textures, subtle affine texture distortion, 15-bit color dithering, and simple vertex lighting. Apply the same PS1 treatment to the room and every object. No people, hands, HUD, text overlays, or modern post-processing."""

# The judge's rubric: SKILL.md "Scoring" and scoring-lessons.md (8 Dec 2026), in short.
RUBRIC = ("Score out of 10 how well the right half (the Ore Engine model) matches the left half (the reference) for the "
          "prompt {subject}. Shape first, colour never: colours are free and never cost points. For a streamer measure "
          "head size and face width against the picture (a head wider than the picture's is wrong), then hairstyle "
          "silhouette, facial hair, body build, costume silhouette, accessories. For a room: outline from the camera 40, "
          "proportions 25, the pieces that stick out 20, furniture count 15. The pass bar is {bar} out of 10. You did not "
          "build this model; judge it honestly. Answer with one raw JSON object only: "
          '{{"score": 0-10, "verdict": "approved" or "denied", "wrong": ["each exact part that differs, shape first, '
          'colour never"]}}.')


@contextmanager
def reference_directory(job):
    folder = Path(tempfile.mkdtemp(prefix="reference-",dir=job))
    try:
        yield folder
    finally:
        # A retiring Worker process can still hold its Windows working directory.
        # Remove files first; an open handle to the empty folder needn't lose the preset.
        for attempt in range(10):
            try:
                shutil.rmtree(folder)
                break
            except FileNotFoundError:
                break
            except PermissionError:
                if not any(folder.iterdir()):
                    break
                if attempt == 9:
                    raise
                time.sleep(.25)


def worker(mode, prompt, reference, *, directory=ROOT, output=None, on_thread=None, **rest):
    """Picture Maker generates references. Astra matches and judges appearances."""
    if mode == "local_modeller":
        task = json.loads(prompt)
        return model_new(task["area"],task["title"],reference,task["fixes"],directory,output)
    if mode == "fable":
        from local_ai.prop_review import consult
        result = consult(prompt,[("Ore comparison",reference)])["result"]
        Path(output).write_text(result[result.index("{"):result.rindex("}")+1],encoding="utf8")
        return 0
    if mode == "image":
        generate(prompt, Path(directory)/"reference.png", reference, width=768, height=576 if prompt.startswith("Room description:") else 512)
        return 0
    if mode != "research":
        raise ValueError(f"Unknown webcam assignment: {mode}")
    return dispatch("review", prompt, reference, role("judge"), directory=directory,
                    output=output, on_thread=on_thread, timeout=900)


def colour(value):
    if not isinstance(value, str) or not re.fullmatch(r"#[0-9a-fA-F]{6}", value):
        raise ValueError("Expected a six-digit colour")
    return value


def colours(values):
    if not isinstance(values, dict):
        raise ValueError("Part colours must be an object")
    return {key: colour(value) for key, value in values.items()}


def number(value, low, high):
    if type(value) not in (float, int) or not math.isfinite(value) or not low <= value <= high:
        raise ValueError("Invalid model dimensions or placement")
    return value


def vector(value, low=-100, high=100):
    if not isinstance(value, list) or len(value) != 3:
        raise ValueError("Expected three coordinates")
    return [number(x, low, high) for x in value]


def appearance(area, visual, assets):
    known = {a["path"] for a in assets if "path" in a}
    if area == "streamer":
        if visual["actor"] not in known:
            raise ValueError("Unknown streamer body")
        swap = {}
        for slot, donor in visual.get("swap", {}).items():
            if slot == "scale":
                swap[slot] = vector(donor, .5, 2)
            elif slot == "glow" and isinstance(donor, bool):
                swap[slot] = donor
            elif donor == "none" and slot in ("hair", "hat"):
                swap[slot] = donor
            # an indexed part of that slot, or any indexed body that has a part of that name (collar, hips, a hair strand)
            elif any((a.get("part") == slot and a.get("from") == donor)
                     or (a.get("path") == donor and slot in (a.get("parts") or {})) for a in assets):
                swap[slot] = donor
            else:
                raise ValueError("Unknown " + slot + " donor")
        return {"actor":visual["actor"], "swap":swap, "tints":colours(visual["tints"])}
    items = []
    if not isinstance(visual["items"], list) or not 1 <= len(visual["items"]) <= 250:
        raise ValueError("Invalid room item count")
    for item in visual["items"]:
        row = {"p":vector(item["p"])}
        if "glb" in item:
            if item["glb"] not in known:
                continue
            row.update(glb=item["glb"], scale=number(item.get("scale",1),.01,30),
                       yaw=number(item.get("yaw",0),-360,360), c=colours(item.get("c",{})))
        else:
            row.update(s=vector(item["s"],.001,120), c=colour(item["c"]))
            if item.get("glow"):
                row["glow"] = 1
        items.append(row)
    if not items:
        raise ValueError("Unknown room prop")
    return {"items":items, "ambient":colour(visual["ambient"]), "sky":colour(visual["sky"])}


def judge_bar(request):
    try:
        bar = json.loads((Path(request["library"])/"tune.json").read_text(encoding="utf-8-sig")).get("judge_bar", 8)
    except (KeyError, OSError, ValueError):
        bar = 8
    return max(bar, 9) if request.get("key") == "ore" else bar  # Ore, the owner's main character, passes only at 9


def judging_shot(reference, record, folder):
    """The Ore judging shot: the reference left, the candidate drawn by the engine right. None when it cannot be made."""
    candidate, out = folder/"candidate.json", folder/"judging.png"
    candidate.write_text(json.dumps(record,ensure_ascii=False),encoding="utf-8")
    try:
        done = subprocess.run([str(ENGINE),"--judge","side",str(reference),str(candidate),"--out",str(out)],
                              cwd=ROOT/"engine", env={**os.environ,"SDL_AUDIO_DRIVER":"dummy"}, capture_output=True,
                              timeout=300, creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
    except (OSError, subprocess.TimeoutExpired):
        return None
    return out if done.returncode == 0 and out.is_file() else None


def read_verdict(text, bar):
    """The judge's answer as approved / denied, or not_assessed when it is not the verdict JSON."""
    text = text.strip()
    if text.startswith("```"):
        text = text.strip("`").removeprefix("json").strip()
    try:
        answer = json.loads(text)
    except ValueError:
        answer = None
    ok = (isinstance(answer,dict) and type(answer.get("score")) in (int,float) and math.isfinite(answer["score"])
          and 0 <= answer["score"] <= 10 and answer.get("verdict") in ("approved","denied")
          and isinstance(answer.get("wrong"),list) and all(isinstance(w,str) for w in answer["wrong"]))
    if not ok:
        return {"verdict":"not_assessed","reason":"the judge did not answer with the verdict JSON"}
    score = math.floor(answer["score"])  # the bar is ours, whatever the judge's own word was
    return {"verdict":"approved" if answer["score"] >= bar else "denied","score":score,"wrong":answer["wrong"][:12]}


ROOM_RUBRIC = ("Score out of 10 the right half (the Ore Engine room) for the room prompt {subject}. The left half is a mood "
               "reference only: never take points off because objects, layout, camera or details differ from it. "
               "Requirements, 5 points, one each: a chair, a desk, a keyboard, a mouse and a microphone are present, "
               "recognisable and sensibly placed at the streamer's desk. Theme, 5 points: how clearly the walls, props, "
               "colours and lighting read as {subject}. A computer monitor on the desk loses a point. The pass bar is {bar} "
               "out of 10. You did not build this room; judge it honestly. Answer with one raw JSON object only: "
               '{{"score": 0-10, "verdict": "approved" or "denied", "wrong": ["each missing or unrecognisable required item, '
               'and each thing that breaks the theme"]}}.')


def judge(subject, picture, bar, folder, assign, remember, rubric=RUBRIC, mode="research"):
    """A judge in a fresh context (a new ephemeral Worker session, never the one that built it) scores the side-by-side.
    ORE_JUDGE_FAKE holds a canned answer for automated runs ("timeout" acts as a timed-out call)."""
    if picture is None:
        return {"verdict":"not_assessed","reason":"no judging picture"}
    fake = os.environ.get("ORE_JUDGE_FAKE")
    if fake == "timeout":
        return {"verdict":"not_assessed","reason":"the judge timed out"}
    if fake is not None:
        return read_verdict(fake, bar)
    answer = folder/"verdict_answer.json"
    try:
        if assign(mode,rubric.format(subject=subject,bar=bar),picture,directory=folder,output=answer,on_thread=remember):
            return {"verdict":"not_assessed","reason":"the judge call failed"}
        raw = answer.read_text(encoding="utf-8-sig")
        if mode=="fable":
            scores = json.loads(raw)
            scores["score"] = min(number(scores.get(k),0,10) for k in ("shape","texture","score"))
            return {**read_verdict(json.dumps(scores),bar),"shape":scores["shape"],"texture":scores["texture"]}
        return read_verdict(raw, bar)
    except subprocess.TimeoutExpired:
        return {"verdict":"not_assessed","reason":"the judge timed out"}
    except (OSError, RuntimeError, ValueError) as error:
        return {"verdict":"not_assessed","reason":"the judge call failed: " + str(error)[:120]}



def resolve_request(request, table=None):
    """Match Lib::resolve's exact, space-insensitive and approved streamer nickname keys."""
    area, key = request["area"], request["key"]
    root = Path(request["library"])
    if table is None:
        table = json.loads((root/"prompts.json").read_text("utf-8-sig"))[area]
    if table.get(key) != request["original"]:
        raise RuntimeError("The preset changed during refresh. Your latest edit was kept.")
    if table.get(key) is not None:
        return key
    squeezed = key.replace(" ","")
    matches = {k for k,v in table.items() if v is not None and k.replace(" ","")==squeezed}
    aliases = root/"nicknames.json"
    if area=="streamer" and aliases.exists():
        yes = json.loads(aliases.read_text("utf-8-sig")).get("yes",{})
        if squeezed in yes:
            target = yes[squeezed]
            if not isinstance(target,str) or not isinstance(table.get(target),dict):
                raise RuntimeError("Broken streamer prompt link. Resolve the nickname first.")
            matches.add(target)
    if len(matches)>1:
        raise RuntimeError("Ambiguous webcam prompt link. Resolve the saved presets first.")
    return next(iter(matches),None)


def model_new(area, title, reference, fixes, directory, output):
    from webcam_brief import brief
    job = directory.parent
    python = ROOT/"work/local-ai/venv/Scripts/python.exe"
    if not python.is_file():
        raise RuntimeError("Missing local-ai Python environment for Local Modeller")
    (job/"phase.txt").write_text("Astra is measuring the reference",encoding="utf8")
    data = brief(area,title,reference,fixes)
    previous = job/"retry.json"
    if previous.is_file():
        data["previous"] = json.loads(previous.read_text("utf8"))["parts"]
    folder = ROOT/"assets"/("actors" if area=="streamer" else "props")/("webcam_"+uuid4().hex)
    folder.mkdir(parents=True)
    try:
        (folder/"brief.json").write_text(json.dumps(data),encoding="utf8")
        (job/"phase.txt").write_text("Local Modeller is modelling and texturing",encoding="utf8")
        env = {k:v for k,v in os.environ.items() if not k.startswith("ANTHROPIC_") and k!="CLAUDE_CODE_OAUTH_TOKEN"}
        done = subprocess.run([str(python),str(ROOT/"tools/local_ai/webcam_model.py"),str(reference),str(folder)],
                              cwd=ROOT,env=env,capture_output=True,timeout=3400,creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
        if done.returncode:
            raise RuntimeError("Local Modeller failed: "+done.stderr.decode("utf8","replace").strip()[-480:])
        shutil.copyfile(folder/"preset.json",output)
        shutil.copyfile(folder/"source.json",previous)
        (directory/"asset.txt").write_text(str(folder),encoding="utf8")
    except BaseException:
        shutil.rmtree(folder,ignore_errors=True)
        raise
    return 0


def new_preset(request, job, assign, shoot, temp, ref, subject, fixes):
    area,title = request["area"],request["prompt"]
    output = temp/"appearance.json"
    task = json.dumps(dict(area=area,title=title,fixes=fixes,
                           notes="The judge found these wrong: "+"; ".join(fixes) if fixes else ""))
    if assign("local_modeller",task,ref,directory=temp,output=output,on_thread=lambda _:None):
        raise RuntimeError("Local Modeller could not model the reference")
    visual = json.loads(output.read_text("utf-8-sig"))
    carry = ("persona","voice") if area=="streamer" else ("look_chat",)
    rec = {k:v for k,v in request["base"].items() if k in carry}
    rec.update(visual,by="local_modeller",customised=True,prompt=title)
    asset_file = temp/"asset.txt"
    folder = Path(asset_file.read_text("utf8")) if asset_file.exists() else None
    if folder:
        solid = json.loads(json.dumps(rec).replace("/model.glb","/solid.glb"))
        shot = shoot(ref,solid,temp)
        if shot:
            shutil.copyfile(shot,folder/"solid.png")
            Path(shot).unlink()
    (job/"judging").write_text("handed in",encoding="utf8")
    shot = shoot(ref,rec,temp)
    if shot:
        shutil.copyfile(shot,job/"judged.png")
        if folder:
            shutil.copyfile(shot,folder/"comparison.png")
    rubric = ("Review this new "+area+" for {subject}. Compare the left reference and right Ore render. "
              "Score shape and texture separately for each visible part, including silhouette, materials, "
              "pixel detail, proportions and placement. Use the lowest part score as score. "
              "Check the keyboard spacebar and mouse palm end are nearest the chair for a room. "
              "Pass at {bar}/10. Return raw JSON only: "
              '{{"score":8,"shape":8,"texture":8,"verdict":"approved","wrong":["specific corrections"]}}.')
    verdict = judge(subject,shot,max(8,judge_bar(request)),temp,assign,lambda _:None,
                    rubric+lessons(request["library"]),mode="fable")
    if folder:
        (folder/"verdict.json").write_text(json.dumps(verdict),encoding="utf8")
    retry = ((verdict["verdict"]=="denied" and request.get("remakes",2)<2) or
             (verdict["verdict"]=="not_assessed" and request.get("retries",1)<1))
    if retry:
        shutil.copyfile(ref,job/"retry.png")
    return rec,verdict


def build(request, job, assign=worker, shoot=judging_shot):
    area, title, base = (request[k] for k in ("area","prompt","base"))
    if area not in ("streamer","room"):
        raise ValueError("Unknown preview area")
    target = resolve_request(request)
    if target and request.get("queued"):
        raise RuntimeError("Already linked to saved preset: "+target)
    if target and target!=request["key"]:
        # Explicit Refresh operates on the canonical preset, leaving the alias intact.
        table = json.loads((Path(request["library"])/"prompts.json").read_text("utf-8-sig"))[area]
        if resolve_request(request,table)!=target:
            raise RuntimeError("Prompt link changed during refresh")
        base = table[target]
        title = base.get("prompt") or target
        request.update(key=target,prompt=title,base=base,original=base)
    framing = "A seated streamer, face and hairstyle clearly visible, hands and upper body in frame."
    def remember(_session):
        pass  # Compatibility with injected assignment transports.

    with reference_directory(job) as temp:
        ref = temp/"reference.png"
        subject = json.dumps(title, ensure_ascii=False)
        prompt = f"PS1-style 3D webcam reference for {subject}. {framing} No captions."
        if area == "room":
            prompt = ROOM_REFERENCE_PROMPT.replace("insert prompt here", title)
        # A streamer prompt that names a chatter is guided by that viewer's profile picture.
        guide = chatters.guide(title) if area == "streamer" else None
        if guide:
            prompt += " " + chatters.GUIDE_TEXT
        fixes = [w for w in request.get("corrections") or [] if isinstance(w,str)]
        kept = Path(request["library"])/"refs"/(area + "_" + re.sub(r"[^a-z0-9]+","_",title.lower()).strip("_") + ".png")
        last = kept.with_suffix(".try.json")
        if not target:
            kept = job/"retry.png"
        remake = kept.is_file() and (not target or bool(fixes))
        if remake:
            shutil.copyfile(kept, ref)
            if not target:
                kept.unlink()
        elif assign("image",prompt,guide,directory=temp,on_thread=remember):
            raise RuntimeError("Local Picture Maker image generation failed")
        if not ref.is_file():
            raise RuntimeError("Local Picture Maker returned no reference image")
        with Image.open(ref) as picture:
            picture.verify()
        if not target:
            try:
                return new_preset(request,job,assign,shoot,temp,ref,subject,fixes)
            finally:
                if not (job/"retry.png").exists():
                    (job/"retry.json").unlink(missing_ok=True)
        kinds = ("actor","streamer_part") if area == "streamer" else ("prop",)
        assets = [{k:v for k,v in a.items() if k in ("name","kind","path","from","part","describe","tags","parts","size")}
                  for a in json.loads((ROOT/"assets/index.json").read_text(encoding="utf-8")) if a["kind"] in kinds]
        if not remake:
            kept.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ref, kept)
        (temp/"assets.json").write_text(json.dumps(assets,ensure_ascii=False),encoding="utf-8")
        (temp/"base.json").write_text(json.dumps(base,ensure_ascii=False),encoding="utf-8")
        output = temp/"appearance.json"
        (job/"phase.txt").write_text("Matching the reference",encoding="utf-8")
        fields = ("Return actor (indexed path), tints (part to #RRGGBB) and swap (slot to matching indexed from path). "
                  "Match facial structure, facial hair, hairstyle, costume silhouette and colours."
                  if area == "streamer" else
                  "Return items, ambient and sky. Keep the base seat, camera and functional desk framing. "
                  "Use an indexed GLB prop from assets.json for every object the picture shows (chair, keyboard, mouse, "
                  "microphone arm, shelves, windows, doors, lights, landmarks), picking the closest in shape and scaling it "
                  "to the picture; use boxes only for walls, floor, ceiling and shapes no prop covers. "
                  "Place the background landmarks, architecture, furniture and lighting to match the reference. "
                  "Use the native box and GLB item formats in base.json, including position, scale, yaw and part colours.")
        match = f"Study the attached generated reference for {subject}. Read assets.json and base.json. Use the available Ore assets to match the visible reference as closely as possible. {fields} Output a single raw JSON object."
        if fixes:  # the judge's "wrong" list from the denied try
            match += " A judge compared your last try with the reference and found these wrong; fix each one: " + "; ".join(fixes)
            if remake and last.is_file():
                shutil.copyfile(last, temp/"last_try.json")
                match += " Your last try is last_try.json: read it and change what was wrong, keeping what was right."
        if assign("research",match,ref,directory=temp,output=output,on_thread=remember):
            raise RuntimeError("the AI could not match the reference")
        visual = json.loads(output.read_text(encoding="utf-8-sig"))
        rec = {**base, **appearance(area,visual,assets), "by":"codex","customised":True,"prompt":title}
        for key in ("ref","match","match_est","seen","missed","rewrite"):
            rec.pop(key,None)
        last.write_text(json.dumps(rec,ensure_ascii=False),encoding="utf-8")
        # Handed in: the engine's court carries the model to the throne until verdict.json says what Judge scored.
        (job/"judging").write_text("handed in",encoding="utf-8")
        shot = shoot(ref,rec,temp)
        if shot and Path(shot).is_file():
            shutil.copyfile(shot, job/"judged.png")
        return rec, judge(subject, shot, judge_bar(request), temp, assign, remember,
                          (ROOM_RUBRIC if area == "room" else RUBRIC) + lessons(request["library"]))


LESSONS = "king-lessons.md"


def lessons(library):
    """The owner's last corrections of the judge, added to the rubric so the next verdict follows them."""
    path = Path(library)/LESSONS
    lines = [l[2:] for l in path.read_text(encoding="utf-8").splitlines() if l.startswith("- ")] if path.is_file() else []
    if not lines:
        return ""
    text = " The owner reviewed your earlier verdicts; judge the way these show: " + " | ".join(lines[-20:])
    return text.replace("{","{{").replace("}","}}")


def keep_verdict(request, record, verdict, job):
    """One folder per judged model in library/verdicts: the judging picture, the model and the verdict, for the owner's review."""
    if verdict.get("verdict") not in ("approved","denied"):
        return
    folder = Path(request["library"])/"verdicts"/f"{time.strftime('%Y%m%d-%H%M%S')}-{request['area']}"
    folder.mkdir(parents=True, exist_ok=True)
    if (job/"judged.png").is_file():
        shutil.copyfile(job/"judged.png", folder/"judging.png")
    entry = {"area":request["area"], "key":request["key"], "prompt":request["prompt"], "time":time.strftime("%Y-%m-%d %H:%M"),
             "score":verdict.get("score"), "verdict":verdict["verdict"], "wrong":verdict.get("wrong") or [],
             "library":request["library"], "original":request["original"], "record":record, "before":request.get("current") or ""}
    (folder/"entry.json").write_text(json.dumps(entry,ensure_ascii=False),encoding="utf-8")


def owner_says(folder, say):
    """agree: the owner backs the verdict. undo: the owner reverses it (a denied model is saved, an approved one removed).
    Either way one line goes into king-lessons.md, which the judge reads before every verdict."""
    path = Path(folder)/"entry.json"
    entry = json.loads(path.read_text(encoding="utf-8"))
    if entry.get("owner"):
        return 0
    was, about = entry["verdict"], f'{entry["time"][:10]} {entry["area"]} "{entry["prompt"]}", scored {entry["score"]}/10'
    faults = "; ".join(entry["wrong"][:6]) or "none listed"
    if say == "undo":
        approve = was == "denied"
        publish(entry, entry["record"] if approve else entry["original"], force=True)
        entry["verdict"] = "approved" if approve else "denied"
        line = (f"{about}: you denied it and the owner APPROVED it. These faults did not matter to him: {faults}" if approve else
                f"{about}: you approved it and the owner DENIED it. Be stricter on rooms and streamers like this one")
    else:
        line = f"{about}: you {was} it and the owner agreed" + (f". Faults he agreed with: {faults}" if was == "denied" else "")
    entry["owner"] = "overruled" if say == "undo" else "agreed"
    book = Path(entry["library"])/LESSONS
    if not book.is_file():
        book.write_text("# What the owner taught the king\n\nOne line per verdict the owner reviewed in the Studio. "
                        "The judge reads the last twenty before every verdict.\n\n", encoding="utf-8")
    with book.open("a", encoding="utf-8") as out:
        out.write("- " + line.replace("\n"," ") + "\n")
    path.write_text(json.dumps(entry,ensure_ascii=False),encoding="utf-8")
    return 0


def main(assign=worker, shoot=judging_shot):
    """Exit 0: approved and saved; 3: denied; 4: not assessed (verdict.json says which and why); 1: failed."""
    parser = argparse.ArgumentParser()
    parser.add_argument("job",type=Path)
    parser.add_argument("--owner",choices=("agree","undo"))
    given = parser.parse_args()
    job = given.job.resolve()
    if given.owner:
        return owner_says(job, given.owner)
    try:
        request = json.loads((job/"request.json").read_text(encoding="utf-8"))
        record, verdict = build(request,job,assign,shoot)
        (job/"verdict.json").write_text(json.dumps(verdict,ensure_ascii=False),encoding="utf-8")
        keep_verdict(request, record, verdict, job)
        if verdict["verdict"] != "approved":
            return 3 if verdict["verdict"] == "denied" else 4
        publish(request, record)
    except Exception as error:
        (job/"error.txt").write_text(str(error),encoding="utf-8")
        return 1
    return 0


def publish(request, record, *, select=False, force=False):
    # Use the same named mutex as Lib::update_prompts, including when Ore closes mid-job.
    from ctypes import wintypes
    kernel = ctypes.WinDLL("kernel32",use_last_error=True)
    kernel.CreateMutexW.argtypes = (ctypes.c_void_p,wintypes.BOOL,wintypes.LPCWSTR)
    kernel.CreateMutexW.restype = wintypes.HANDLE
    kernel.WaitForSingleObject.argtypes = (wintypes.HANDLE,wintypes.DWORD)
    kernel.ReleaseMutex.argtypes = kernel.CloseHandle.argtypes = (wintypes.HANDLE,)
    mutex = kernel.CreateMutexW(None,False,r"Local\OrePromptLibraryWrite")
    if not mutex:
        raise OSError(ctypes.get_last_error(),"Could not lock the preset library")
    held = False
    try:
        held = kernel.WaitForSingleObject(mutex,10000) in (0,128)
        if not held:
            raise RuntimeError("The preset library is busy")
        path = Path(request["library"])/"prompts.json"
        library = json.loads(path.read_text(encoding="utf-8-sig"))
        table = library[request["area"]]
        if not force and table.get(request["key"]) != request["original"]:
            raise RuntimeError("The preset was edited during refresh. Your latest edit was kept.")
        if not force and request["original"] is None and resolve_request(request,table):
            raise RuntimeError("A saved prompt link was added during refresh. Kept the link.")
        if record is None:
            table.pop(request["key"], None)
        else:
            table[request["key"]] = record
        if select:
            library["current"][request["area"]] = request["key"]
        with tempfile.NamedTemporaryFile(mode="w",encoding="utf-8",dir=path.parent,delete=False) as out:
            temp = Path(out.name)
            try:
                json.dump(library,out,ensure_ascii=False,indent="\t",allow_nan=False)
                out.flush()
                os.fsync(out.fileno())
            except BaseException:
                out.close()
                temp.unlink(missing_ok=True)
                raise
        try:
            os.replace(temp,path)
        finally:
            temp.unlink(missing_ok=True)
    finally:
        if held:
            kernel.ReleaseMutex(mutex)
        kernel.CloseHandle(mutex)


if __name__ == "__main__":
    raise SystemExit(main())
