"""Assemble the authored Ore maps and verify them with player input or Ore's stream autoplayer."""

import argparse
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

import campaigns


ROOT = Path(__file__).resolve().parents[2]
STUDY = ROOT / "library/refs/portal_2_clean"
CATALOG = ROOT / "library/prompts.json"
ENGINE = Path(os.environ.get("ORE_ENGINE", ROOT / "engine/build/bin/RelWithDebInfo/OreEngine.exe"))


def use(name):
    global C, LEVELS, ROUTES, TITLE, LABELS
    C = campaigns.select(name)
    LEVELS, ROUTES, TITLE, LABELS = C["levels"], C["routes"], C["title"], C["labels"]


use("portal2")


def read(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")


def checksum(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def stage_list():
    stages = []
    for line in C["stage_file"].read_text(encoding="utf-8").splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        plan = [part.strip() for part in line.split("|")]
        used = {}
        stages.append(plan[0])
        for step in plan[2:]:
            kind = step.split(":", 1)[0].strip()
            used[kind] = used.get(kind, 0) + 1
            stages.append(plan[0] + "__" + kind + ("" if used[kind] == 1 else str(used[kind])))
    return stages


def sequences():
    if C["stage_file"]:
        return {"solo": stage_list()}
    result = {branch: [] for branch in LABELS}
    with (STUDY / "inventory/map-loads.csv").open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            result["solo" if row["branch"] == "Solo" else "coop"].append(row["map_id"])
    with (STUDY / "mechanics/motion-chambers.csv").open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            branch = row["branch"]
            result["motion-coop" if branch == "coop" else branch].append(row["map_id"])
    for branch, primary in result.items():
        index = ROUTES / (branch + "_index.json")
        if not index.is_file():
            continue
        expanded = read(index)
        if not isinstance(expanded, list) or len(set(expanded)) != len(expanded):
            raise ValueError(f"{index}: expected unique stage IDs")
        if [stage for stage in expanded if "__" not in stage] != primary:
            raise ValueError(f"{index}: missing or reordered primary map")
        current = ""
        for stage in expanded:
            if "__" not in stage:
                current = stage
            elif not stage.startswith(current + "__") or not re.fullmatch(r"[a-z0-9_]+", stage):
                raise ValueError(f"{index}: orphan substage {stage}")
        result[branch] = expanded
    return result


def level_path(branch, stage):
    return LEVELS / ("" if C["flat"] else "solo" if branch == "solo" else "coop") / (stage + ".json")


def key(stage):
    return TITLE if stage == C["first"] else f"{TITLE} {stage}"


def milestones(seqs):
    if "achievements" in C:
        return [dict(goal) for goal in C["achievements"]]
    with (STUDY / "inventory/map-loads.csv").open(encoding="utf-8-sig", newline="") as stream:
        chapters = {row["map_id"]: row["course_or_chapter"] for row in csv.DictReader(stream)}
    goals = []
    for branch, stages in seqs.items():
        for index, stage in enumerate(stages):
            chapter = chapters.get(stage.split("__")[0], LABELS[branch])
            if index + 1 < len(stages) and chapters.get(stages[index + 1].split("__")[0], LABELS[branch]) == chapter:
                continue
            name = LABELS[branch].title() + " Complete" if index + 1 == len(stages) else chapter + " Complete"
            goals.append({"id": "cleared_" + stage, "name": name,
                          "text": "Reach the final exit of " + chapter + ".",
                          "at": "/ev/campaign_clear/" + stage, "n": 1})
    return goals


def records(seqs, *, partial, isolated=None, include_story=True):
    from equipment import equip_projector
    if include_story:
        from story import apply_story
    games, playable = {}, {}
    chapter_goals = milestones(seqs)
    for branch, stages in seqs.items():
        sequence = []
        for index, stage in enumerate(stages):
            if isolated and stage != isolated:
                continue
            path = level_path(branch, stage)
            if not path.exists():
                if partial:
                    if isolated:
                        continue
                    break
                raise ValueError(f"Missing level: {path.relative_to(ROOT)}")
            doc = read(path)
            level = doc["level"]
            if not all(k in level for k in ("start", "goal", "items", "relay")) or not level["items"]:
                raise ValueError(f"Incomplete native level: {path.relative_to(ROOT)}")
            if stage == "sp_a1_intro1":
                sequences = [scene["steps"] for scene in level["scenes"].values()]
                sequences.extend(trigger["do"] for trigger in level["triggers"])
                for steps in sequences:
                    for step in steps:
                        if "say" in step and step.get("subtitle") is not True:
                            raise ValueError(f"Opening text must use the fitted subtitle renderer: {step['say']}")
            rec = {"prompt": key(stage), "title": TITLE, "genre": "Walking sim", "by": "local",
                   "fp": True, "start_control": "player", "cam": {"offset": [0, 1.6, 0]},
                   "mover": {"accel": 28, "gravity": 17, "jump": .85, "speed": 4.4},
                   "air_control": {"accel": 4.5, "friction": .5}, "quiet_controls": True,
                   "relay_campaign": C["relay_campaign"], "dialogue_captions": True, "campaign_stage": stage,
                   "achievement_campaign": TITLE, "achievement_toast": True, "achievement_list": {},
                   "level_file": "res://" + path.relative_to(ROOT).as_posix()}
            if "record" in C:
                rec.update(json.loads(json.dumps(C["record"])))
                rec["music"] = C["music"][doc["band"]]
                rec.update(doc.get("record", {}))
            source, first, last = story_stage(stages, index)
            if include_story:
                rec.update(apply_story(source, level, first_stage=first, last_stage=last, stage_id=stage))
            if "seats" in level and branch in {"coop","motion-coop"}:
                models = [f"res://assets/actors/portal2/{robot}/{robot}.glb" for robot in ("atlas","pbody")]
                rec["player"] = models[0]
                rec["seats"] = {**level["seats"],"models":models}
            equip_projector(rec.setdefault("relay", level["relay"]))
            rec["achievements"] = [*chapter_goals, *rec.get("achievements", level.get("achievements", []))]
            if stage == stages[-1] and "result" in C:
                rec["relay"]["result"] = C["result"]
            elif stage == stages[-1]:
                rec.setdefault("win_text", "SURFACE ACCESS" if branch == "solo" else "COURSE COMPLETE")
                rec["win_return_title"] = TITLE
            if sequence:
                games[key(sequence[-1])]["next"] = key(stage)
            games[key(stage)] = rec
            sequence.append(stage)
        if sequence:
            playable[branch] = sequence
    if TITLE in games and "result" in C:
        cells = [{"label": read(level_path(branch, stage)).get("cell", stage), "stage": key(stage),
                  "name": read(level_path(branch, stage))["title"].upper()}
                 for branch, stages in playable.items() for stage in stages if "__" not in stage]
        for rec in games.values():
            rec["chamber_select"] = cells
    elif TITLE in games:
        choices = [{"text": LABELS[branch], "level": key(stages[0])} for branch, stages in playable.items()]
        for rec in games.values():
            rec["campaign_routes"] = choices
    return games, playable


def check_resources(games):
    references = set()
    def visit(value):
        if isinstance(value, dict):
            for item in value.values():
                visit(item)
        elif isinstance(value, list):
            for item in value:
                visit(item)
        elif isinstance(value, str) and value.startswith("res://"):
            references.add(value[6:])
    for rec in games.values():
        visit(rec)
        visit(read(ROOT / rec["level_file"][6:])["level"])
    missing = sorted(path for path in references if not (ROOT / path).is_file())
    if missing:
        raise ValueError("Missing campaign resources:\n" + "\n".join(missing))
    print(f"Validated {len(references)} distinct native resources.")


def check_launch_targets(games):
    import math
    for title, game in games.items():
        relay = game.get("relay", {})
        for which in ("launch", "return_launch"):
            if which not in relay:
                continue
            pad = relay[which]
            target = pad.get("target", [])
            if (len(target) != 3 or not all(isinstance(n,(int,float)) and math.isfinite(n) for n in target)
                    or not pad.get("landmark") or not 0 < pad.get("flight_time",0) < 20
                    or pad.get("contact","floor") not in {"floor","wall","portal"}):
                raise ValueError(f"{title}: {which} needs a named physical destination and flight time")


def check_solo_projector(stages, games):
    """Verify both solution routes against the equipment earned in source order."""
    earned = 0
    for stage in stages:
        relay = games[key(stage)]["relay"]
        level = read(level_path("solo", stage))["level"]
        tier = relay.get("projector_pickup", {}).get("tier")
        if tier is not None:
            expected = C["tiers"].get(tier)
            if tier != earned + 1 or stage.split("__",1)[0] != expected:
                raise ValueError(f"{stage}: unexpected projector pickup tier {tier}")
            earned = tier
        channels = relay.get("projector_channels",2) if relay.get("projector",True) else 0
        if channels > earned:
            raise ValueError(f"{stage}: {channels} channels enabled, player has earned {earned}")
        anchors = relay.get("anchors", [])
        panels = {item["relay_surface"] for item in level["items"] if "relay_surface" in item}
        if any(a is not None and a not in panels for a in anchors):
            raise ValueError(f"{stage}: fixed portal has no matching surface")
        proof = read(ROUTES/(stage+".json"))
        for name,actions in (("autoplayer",relay.get("guide",[])),("input replay",proof["actions"])):
            shots = [a["shoot"] for a in actions if "shoot" in a and a.get("expect_placed",True)]
            if any(i not in range(channels) or (i < len(anchors) and anchors[i] is not None) for i in shots):
                raise ValueError(f"{stage}: {name} attempts to fire a locked or fixed portal")
            if shots and channels == 1 and (len(anchors)<2 or anchors[1] is None):
                raise ValueError(f"{stage}: single-channel solution is missing its fixed orange portal")
    if earned != 2:
        raise ValueError("Solo campaign did not award both projector tiers")


def check_switches(games):
    pattern = re.compile(C["scan"], re.IGNORECASE)
    problems = []
    for name, rec in games.items():
        level = read(ROOT / rec["level_file"][6:])
        relay = rec.get("relay", {})
        problems += [f"{name}: relay.{k} is switched off" for k in C["off"] if k in relay]
        problems += [f"{name}: {k} is switched off" for k in C["off_record"] if k in rec]
        problems += [f"{name}: zone mode {z.get('mode')} is switched off" for z in relay.get("zones", [])
                     if z.get("mode") in {"speed", "bounce", "pulse"}]
        route = ROUTES / (rec["campaign_stage"] + ".json")
        for where, value in ((name, rec), (rec["level_file"], level), (route.name, read(route))):
            found = pattern.search(json.dumps(value, ensure_ascii=False).replace("assets/props/portal2/", "assets/props/"))
            if found:
                problems.append(f"{where}: donor text {found.group(0)!r}")
    if problems:
        raise ValueError("Switch check failed:\n" + "\n".join(problems))
    print(f"Switch check passed for {len(games)} records.")


def install(catalog, games):
    """Replace only this campaign's members; preserve all unrelated bytes."""
    original = catalog.read_bytes()
    source = original.decode("utf-8-sig")
    found = re.search(r'(?m)^\s*"game"\s*:\s*\{', source)
    if not found:
        raise ValueError(f"{catalog}: game object not found")
    decoder = json.JSONDecoder()
    start = pos = found.end()
    keep = []
    while True:
        entry = pos
        while source[pos].isspace():
            pos += 1
        if source[pos] == "}":
            break
        name, pos = decoder.raw_decode(source, pos)
        while source[pos].isspace() or source[pos] == ":":
            pos += 1
        old, pos = decoder.raw_decode(source, pos)
        if name in games and old.get("relay_campaign") != C["relay_campaign"]:
            raise ValueError(f"Existing independent game under {name!r}; refusing to overwrite")
        if old.get("relay_campaign") != C["relay_campaign"]:
            keep.append(source[entry:pos])
        while source[pos].isspace():
            pos += 1
        if source[pos] == "}":
            break
        if source[pos] != ",":
            raise ValueError("Invalid catalog member")
        pos += 1
    generated = ["\n\t\t" + json.dumps(name) + ": " + json.dumps(rec, ensure_ascii=False)
                 for name, rec in games.items()]
    merged = source[:start] + ",".join(generated + keep) + "\n\t" + source[pos:]
    data = json.loads(source)
    expected = {k: v for k, v in data["game"].items() if v.get("relay_campaign") != C["relay_campaign"]}
    data["game"] = {**expected, **games}
    if json.loads(merged) != data:
        raise ValueError("Catalog check failed")
    with tempfile.NamedTemporaryFile(dir=catalog.parent, delete=False) as f:
        pending = Path(f.name)
        f.write(merged.encode("utf-8-sig" if original.startswith(b"\xef\xbb\xbf") else "utf-8"))
    try:
        if catalog.read_bytes() != original:
            raise ValueError("Catalog changed during assembly; retry")
        os.replace(pending, catalog)
    finally:
        pending.unlink(missing_ok=True)


def story_stage(stages, index):
    stage = stages[index]
    source = stage.split("__", 1)[0]
    last = index + 1 == len(stages) or not stages[index + 1].startswith(source + "__")
    return source, stage == source, last


def run_test(args, seqs, games, playable):
    if not args.mechanics_only:
        from story import assigned, story_actions

    branch = args.branch
    stages = playable.get(branch, [])
    if args.only:
        if args.only not in stages:
            raise ValueError(f"{args.only} is not present in the assembled route")
        stages = [args.only]
    if args.limit:
        stages = stages[:args.limit]
    if not stages:
        raise ValueError("No authored levels are available to test")
    sections = []
    for stage in stages:
        route = read(ROUTES / (stage + ".json"))
        if not route.get("actions"):
            raise ValueError(f"{stage}: missing player inputs")
        if branch != "solo" and "__" not in stage and not args.autoplay:
            route["actions"].insert(1, {"capture": "entry-" + stage})
        level = read(level_path(branch, stage))["level"]
        source, first, last = story_stage(seqs[branch], seqs[branch].index(stage))
        route.update(section=stage, prompt=key(stage), goal=level["goal"])
        if args.capture_transfers and not args.only:
            if "__" in stage:
                route["expect_transfer"] = "passage"
            elif source.startswith("mp_coop"):
                previous = sections[-1]["section"] if sections else ""
                hub = not previous or source.startswith("mp_coop_lobby") or previous.startswith("mp_coop_lobby")
                route["expect_transfer"] = "coop-hub" if hub else "coop-course"
            elif not sections:
                route["expect_transfer"] = "entry"
            else:
                route["expect_transfer"] = "solo-historical" if source.startswith("sp_a3") else "solo-modern"
        if not args.mechanics_only:
            route["actions"] = story_actions(source, route["actions"], first_stage=first, last_stage=last,
                                             stage_id=stage)
        required = [["campaign_clear", stage]]
        if not args.mechanics_only:
            required.extend(["scene_end", cue["id"]] for cue in assigned(source, first, last, stage_id=stage)
                            if cue["position"] != "aside")
        if stage == seqs[branch][-1]:
            required.append(["achievement", C.get("final_achievement", LABELS[branch].title() + " Complete")])
        route["required_events"] = [*route.get("required_events", []), *required]
        if stage == seqs[branch][-1]:
            route.update(capture_ending=True, end_caption=games[key(stage)].get("win_text", ""))
            if not args.only:
                route["return_to_title"] = TITLE
        sections.append(route)

    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    menu = {"menu_prompt": TITLE, "capture_menu": True}
    if "result" not in C:
        menu["title_choice"] = LABELS[branch]
    if args.auto_menu:
        menu["auto_title"] = True
    if args.only or TITLE not in games:
        menu = {}  # A focused room check must never claim title-to-room coverage.
    if args.check_continue:
        next_stage = games[key(stages[-1])].get("next")
        if not menu or not next_stage:
            raise ValueError("--check-continue needs a menu run cut short before the ending")
        sections[-1]["check_continue"] = next_stage
    script = output / "walkthrough.json"
    write(script, {**menu, "sections": sections})
    files = {stage: level_path(branch, stage) for stage in stages}
    hashes = {stage: checksum(path) for stage, path in files.items()}
    catalog_hash = checksum(CATALOG)
    binary_hash = checksum(ENGINE.with_name("ore_game.exe"))
    with tempfile.TemporaryDirectory(dir=output) as scratch:
        library = Path(scratch)
        if args.scratch:
            data = read(CATALOG)
            data["game"].update(games)
        else:
            data = read(CATALOG)
            required_keys = {key(stage) for stage in stages}
            if menu:
                required_keys.add(TITLE)
            if any(data["game"].get(k) != games[k] for k in required_keys):
                raise ValueError("Published records differ from authored content; publish before the production test")
        write(library / "prompts.json", data)
        env = {**os.environ, "STREAM_LIBRARY": str(library), "ORE_DATA": str(ROOT)}
        mode = "relay_autoplay" if args.autoplay else "relay_route"
        cmd = [str(ENGINE), "--sim", mode, str(script), str(output)]
        if args.only:
            cmd.append(args.only)
        # An engine exception can exit before a new route report is written.
        write(output / "route.json", [])
        write(output / "verified.json", {"passed": False})
        result = subprocess.run(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        (output / "engine.log").write_bytes(result.stdout)
        sys.stdout.buffer.write(result.stdout)
        if result.returncode:
            raise SystemExit(result.returncode)
    report = read(output / "route.json")
    if [row["id"] for row in report] != stages or not all(row["passed"] for row in report):
        raise ValueError("Native route results do not cover the requested stages")
    if args.autoplay and any(row["step"] or row["human_seconds"] or row["bot_seconds"] <= 0 for row in report):
        raise ValueError("An autoplayer stage did not run entirely under bot control")
    if checksum(CATALOG) != catalog_hash or any(checksum(path) != hashes[stage] for stage, path in files.items()):
        raise ValueError("Campaign files changed during the run; repeat this route against the final build")
    write(output / "verified.json", {
        "passed": True, "branch": branch, "production": not args.scratch, "menu": menu, "simulation": mode,
        "worker_sha256": binary_hash, "catalog_sha256": catalog_hash, "inputs_sha256": checksum(script),
        "levels_sha256": hashes,
        "passed_stages": len(report), "source_map_loads": len({s.split("__")[0] for s in stages}),
        "returned_to_title": report[-1].get("returned_to_title", False),
    })
    print(f"{len(report)}/{len(stages)} selected stages passed. {len(seqs[branch])} in complete branch.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("command", choices=["status", "publish", "test"])
    parser.add_argument("--campaign", choices=campaigns.CAMPAIGNS, default="portal2")
    parser.add_argument("--branch", choices=[b for c in campaigns.CAMPAIGNS.values() for b in c["labels"]], default="solo")
    parser.add_argument("--only", help="Debug one authored stage independently")
    parser.add_argument("--limit", type=int, help="Play the first N stages")
    parser.add_argument("--scratch", action="store_true", help="Test authored records before publishing")
    parser.add_argument("--auto-menu", action="store_true", help="Let Ore select its normal unattended menu choice")
    parser.add_argument("--autoplay", action="store_true", help="Use Ore's stream autoplayer for all gameplay input")
    parser.add_argument("--check-continue", action="store_true", help="Return to title and resume the next earned stage")
    parser.add_argument("--capture-transfers", action="store_true", help="Verify transfer style and capture the loading or continuous passage view for each stage")
    parser.add_argument("--mechanics-only", action="store_true", help="Scratch debugging without campaign story triggers")
    parser.add_argument("--output", type=Path, default=ROOT / "work/portal2-playthrough")
    args = parser.parse_args()
    use(args.campaign)
    seqs = sequences()
    if args.command == "status":
        for branch, stages in seqs.items():
            written = sum(level_path(branch, stage).is_file() for stage in stages)
            inputs = sum((ROUTES / (stage + ".json")).is_file() for stage in stages)
            print(f"{branch}: {written}/{len(stages)} level files, {inputs}/{len(stages)} input traces")
        return
    if args.mechanics_only and (args.command != "test" or not args.scratch):
        parser.error("--mechanics-only is for scratch test runs")
    games, playable = records(seqs, partial=args.command == "test" and args.scratch,
                              isolated=args.only if args.scratch else None, include_story=not args.mechanics_only)
    if not args.mechanics_only:
        from story import MISSING_VOICE
        if MISSING_VOICE:
            print("Voice files missing, captions scheduled at 3.0 s:", ", ".join(sorted(MISSING_VOICE)))
    if args.command == "publish":
        if "scan" in C:
            check_switches(games)
        check_solo_projector(seqs["solo"], games)
        check_launch_targets(games)
        check_resources(games)
        install(CATALOG, games)
        print(f"Published {len(games)} native stage records.")
    else:
        run_test(args, seqs, games, playable)


if __name__ == "__main__":
    main()
