"""Fable-only reference briefing and matched-view review for standalone local props."""
import argparse
import base64
import io
import json
import os
from pathlib import Path
import subprocess
import sys

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from roles import model_flag
from ore_judge import clean_claude_environment, local_claude_environment, ClaudeSubscriptionUnavailable

def consult(prompt, images):
    cli = str(ROOT / "engine/build/ore-agent-tools/node_modules/@anthropic-ai/claude-code/bin/claude.exe")
    content = [{"type": "text", "text": prompt}]
    for label, path in images:
        with Image.open(path) as im:
            im.thumbnail((1600, 650))
            buf = io.BytesIO()
            im.convert("RGB").save(buf, "JPEG", quality=95)
        content.extend([{"type": "text", "text": label}, {"type": "image", "source": {
            "type": "base64", "media_type": "image/jpeg", "data": base64.b64encode(buf.getvalue()).decode()}}])
    for route in ("Claude Code", "Fable API"):
        flags = []
        if route == "Claude Code":
            try:
                env = local_claude_environment(cli, os.environ)
            except ClaudeSubscriptionUnavailable:
                continue
        else:
            env = clean_claude_environment(os.environ)
            env["ANTHROPIC_API_KEY"] = os.getenv("ANTHROPIC_API_KEY") or (ROOT / "library/claude_key.txt").read_text("utf-8-sig").strip()
            flags = ["--bare"]
        args = [cli, *flags, "--setting-sources", "", "--strict-mcp-config", "--tools", "", *model_flag("judge"),
                "--effort", "low", "--no-session-persistence", "--print", "--input-format", "stream-json", "--output-format", "stream-json", "--verbose"]
        proc = subprocess.run(args, cwd=ROOT, env=env, capture_output=True, text=True, encoding="utf-8", timeout=240,
                              input=json.dumps({"type": "user", "message": {"role": "user", "content": content}}) + "\n")
        event = {}
        for line in proc.stdout.splitlines():
            event = json.loads(line) if line.startswith("{") else {}
            if event.get("type") == "result" and not event.get("is_error") and proc.returncode == 0:
                return {"route": route, "result": event["result"]}
        if route == "Fable API":
            raise RuntimeError(event.get("result") or "Fable unavailable")
        
if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("reference", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--render", type=Path)
    parser.add_argument("--task", default="Model the pictured prop")
    parser.add_argument("--map-paint", action="store_true")
    parser.add_argument("--texture-only", action="store_true")
    parser.add_argument("--previous-paint", type=Path)
    args = parser.parse_args()
    images = [("Reference", args.reference)]
    prompt = ("You are Ore Fable. Assign this standalone prop to the owner's local modelling worker, Mellum. "
              "Read the actual reference. Describe proportions, materials including sampled base colors, landmark positions, openings and depth. "
              "Give one common precise concise brief. Use Y up, +Z toward the viewer, +X viewer right. Supply estimated dimensions and center coordinates in this convention. Require reference-fitted contours for all mesh parts. No code. Task: " + args.task)
    if args.render:
        images.append(("Native Ore front, three-quarter and side views of submission", args.render))
        prompt = ("Independently score this prop against the reference. Task: " + args.task +
                  ". Judge silhouette, proportions, completeness, materials/colors, clean construction, equally weighted at 0-2 each. "
                  "Consider shape and material breakup at prop scale; allow for differences in lighting and camera. Return only JSON "
                  '{"marks":[n,n,n,n,n],"feedback":"specific corrections for the local model; preserve accepted features"}.')
        parts = args.render.parent / "parts.json"
        if parts.exists():
            measures = [{k: part[k] for k in ("name", "size", "centers", "color")} for part in json.loads(parts.read_text())["parts"]]
            prompt += (" These authored dimensions and centers are in metres, +X viewer right, +Y up, +Z front. "
                       "Use actual part names and specify corrected numerical size [w,h,d] and center [x,y,z] for misplaced pieces. "
                       "Give concrete target hex colors when needed. " + json.dumps(measures))
    if args.render and not args.map_paint:
        if args.texture_only:
            prompt = ("Act as Ore Fable. Rate only the mesh surface painting against the reference. Geometry is accepted. "
                      "Use five 0-2 marks for registered markings, preservation of the reference grain at gameplay scale, "
                      "material boundaries, palette, and continuity on inferred surfaces. Look at the original irregular light/dark "
                      "pixel clusters. Return exactly a JSON object with marks as an array of five NUMBERS in the given order, each in [0,2], and feedback as a string naming surfaces and source patches to revise. Format: {\"marks\":[0,0,0,0,0],\"feedback\":\"...\"}.")
        else:
            prompt += (" This is the solid-colour geometry stage. Replace the materials/colours criterion with "
                       "openings and negative space. Assess the five geometry criteria independent of texture. "
                       "Texture detail will be judged in a separate pass after geometry is locked.")
    if args.map_paint:
        with Image.open(args.reference) as ref:
            width,height=ref.size
        prompt = (f"Act as Ore Fable. Identify clean reference surface patches on the FIRST image, original size {width}x{height}. "
                  "Pixel coordinates start at the upper left. Match these mesh names: "+json.dumps([p["name"] for p in measures])+
                  ". Return only JSON with patches mapping each mesh name to an object with any visible x (side), y (top), "
                  "z (front) keys. Each key has four pixel-coordinate pairs in TL,TR,BR,BL order along the actual face boundary. "
                  "Use inset corners to exclude the background; avoid sampling a separate attached object twice. Give each part at "
                  "least one clean patch. Use another same-material patch for an occluded part. Include an inferred list describing "
                  "hidden surfaces and the material evidence you used. No code.")
        if args.previous_paint:
            prior=args.previous_paint
            previous=json.loads((prior/"surface-map.json").read_text("utf-8"))
            feedback=json.loads((prior/"judge.json").read_text("utf-8"))["feedback"]
            prompt += (" Revise the poor surface mappings while keeping accepted regions. Output all mappings including unchanged "
                       "ones. Optional detail_gain maps mesh names to a small 0..0.5 local contrast boost on the sampled grain. "
                       "Previous mapping and texture-only review: " + json.dumps(previous) + " " + feedback)
            images.append(("Previous painted submission to correct", prior/"ore.png"))
    reply = consult(prompt, images)
    args.output.with_suffix(".raw.json").write_text(json.dumps(reply, indent=2), encoding="utf-8")
    if args.map_paint:
        raw=reply.pop("result")
        reply.update(json.loads(raw[raw.index("{"):raw.rindex("}")+1]))
    elif args.render:
        data = reply.pop("result")
        reply.update(json.loads(data[data.index("{"):data.rindex("}") + 1]))
        marks = reply["marks"]
        if len(marks) != 5 or not all(0 <= x <= 2 for x in marks):
            raise ValueError("Invalid marks")
        reply["score"] = round(sum(marks), 2)
    args.output.write_text(json.dumps(reply, indent=2), encoding="utf-8")
    print(json.dumps(reply, ensure_ascii=True))
