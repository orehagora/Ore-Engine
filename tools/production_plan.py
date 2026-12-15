"""Check the playthrough and asset handoff for a complete Ore production plan."""

import argparse
import json
from collections import Counter
from pathlib import Path


def named(value):
    return isinstance(value, str) and bool(value.strip()) and value.strip().lower() not in {
        "unknown", "tbd", "todo", "placeholder",
    }


def ids(value):
    return isinstance(value, list) and all(named(item) for item in value)


def natural(value):
    return type(value) is int and value >= 0


def state_map(value):
    return isinstance(value, dict) and all(named(key) and type(item) in (bool, int, str)
                                           for key, item in value.items())


def replay(start, steps):
    """Replay an ordered solution or a recovery in the finite planning model."""
    current = dict(start)
    for number, step in enumerate(steps, 1):
        if any(key not in current or type(current[key]) is not type(value) or current[key] != value
               for key, value in step["requires"].items()):
            return current, f"step {number} has unmet prerequisites"
        current.update(step["sets"])
    return current, None


def check(plan, directory, planning=False):
    if not isinstance(plan, dict):
        return ["plan must be a JSON object"]
    problems = []

    def complain(where, message):
        problems.append(f"{where}: {message}")

    def registry(owner, field, where, required=False):
        value = owner.get(field)
        if not isinstance(value, list) or (required and not value):
            complain(where, f"{field} needs {'a nonempty array' if required else 'an explicit array'}")
            return {}
        result = {}
        for item in value:
            key = item.get("id") if isinstance(item, dict) else None
            if not named(key) or key in result:
                complain(where, f"{field} needs distinct record IDs")
                continue
            result[key] = item
        return result

    def strings(row, fields, where):
        for field in fields:
            if not named(row.get(field)):
                complain(where, f"describe {field}")

    def crosscheck(value, known, where, field, required=False):
        if not ids(value) or (required and not value):
            complain(where, f"{field} needs {'one or more IDs' if required else 'an explicit ID array'}")
            return []
        for key in value:
            if key not in known:
                complain(where, f"{field} has unknown ID {key}")
        if len(set(value)) != len(value):
            complain(where, f"{field} has duplicate IDs")
        return value

    def path_exists(value):
        return named(value) and (directory / value).is_file()

    strings(plan, ("title", "menu_entry", "source_review"), "plan")
    modes = registry(plan, "modes", "plan", required=True)
    levels = registry(plan, "levels", "plan", required=True)
    mechanics = registry(plan, "mechanics", "plan", required=True)
    assets = registry(plan, "assets", "plan", required=True)
    scenes = registry(plan, "scenes", "plan")
    goals = registry(plan, "achievements", "plan")

    used_levels = Counter()
    for key, mode in modes.items():
        where = f"mode {key}"
        strings(mode, ("start", "ending"), where)
        route = crosscheck(mode.get("route"), levels, where, "route", required=True)
        used_levels.update(route)
        if mode.get("level_count") != len(route) or not natural(mode.get("level_count")):
            complain(where, "route length does not match level_count")
        for field in ("clear_minutes", "completion_minutes"):
            value = mode.get(field)
            total = sum(levels[level][field] for level in route if level in levels and
                        natural(levels[level].get(field)))
            if not natural(value) or value != total:
                complain(where, f"{field} must equal the room total of {total}")

    for key, row in mechanics.items():
        strings(row, ("input", "rule", "feedback", "failure", "persistence", "implementation"),
                f"mechanic {key}")

    for key, asset in assets.items():
        where = f"asset {key}"
        strings(asset, ("purpose", "fit", "palette", "silhouette", "output", "preview",
                        "must_preserve", "reject_if"), where)
        if not ids(asset.get("states")) or not asset["states"]:
            complain(where, "describe the visible states")
        references = asset.get("references")
        if not ids(references) or not references or not all(map(path_exists, references)):
            complain(where, "link existing local reference images")

    used_assets, used_scenes, used_goals, used_mechanics = set(), set(), set(), set()
    puzzle_patterns = {}
    occurrences = {}
    for key, level in levels.items():
        where = f"level {key}"
        if used_levels[key] != 1:
            complain(where, "assign this level to exactly one mode route")
        strings(level, ("entry", "exit", "shape", "palette", "difficulty", "scene_plan"), where)
        for field in ("clear_minutes", "completion_minutes"):
            if not natural(level.get(field)) or level[field] == 0:
                complain(where, f"{field} needs positive minutes")
        if all(natural(level.get(f)) for f in ("clear_minutes", "completion_minutes")):
            if level["completion_minutes"] < level["clear_minutes"]:
                complain(where, "completion time cannot be shorter than first clear")
        if not path_exists(level.get("layout")):
            complain(where, "link an existing layout brief or layout file")

        timeline = registry(level, "mechanic_timeline", where, required=True)
        placements = registry(level, "placements", where, required=True)
        gameplay = {}
        for beat, event in timeline.items():
            location = f"{where} beat {beat}"
            strings(event, ("trigger", "use"), location)
            mechanic = event.get("mechanic")
            if not named(mechanic) or mechanic not in mechanics:
                complain(location, "link a known mechanic")
                continue
            if event.get("phase") not in ("demonstrate", "practice", "require", "combine", "optional"):
                complain(location, "identify the mechanic phase")
            gameplay[beat] = mechanic
            used_mechanics.add(mechanic)
        occurrences[key] = list(timeline.values())

        for placement, row in placements.items():
            location = f"{where} placement {placement}"
            strings(row, ("site", "orientation", "collision"), location)
            if not named(row.get("asset")) or row["asset"] not in assets:
                complain(location, "link a known asset")
            else:
                used_assets.add(row["asset"])

        puzzle_rows = registry(level, "puzzles", where)
        puzzle_beats = set()
        for puzzle_id, puzzle in puzzle_rows.items():
            spot = f"{where} puzzle {puzzle_id}"
            strings(puzzle, ("insight", "decision_group", "variation", "recovery"), spot)
            initial, goal = puzzle.get("initial_state"), puzzle.get("goal_state")
            steps = registry(puzzle, "solution", spot, required=True)
            states_valid = state_map(initial) and state_map(goal) and bool(goal)
            if not states_valid:
                complain(spot, "supply a finite initial state and nonempty goal state")
            valid_steps = True
            for step_id, step in steps.items():
                strings(step, ("actor", "action", "feedback"), f"{spot} step {step_id}")
                if not named(step.get("beat")) or step["beat"] not in gameplay:
                    complain(f"{spot} step {step_id}", "link a mechanic beat in this level")
                else:
                    puzzle_beats.add(step["beat"])
                if not state_map(step.get("requires")) or not state_map(step.get("sets")):
                    complain(f"{spot} step {step_id}", "supply requires and sets objects")
                    valid_steps = False
            if states_valid and valid_steps:
                _, already_solved = replay(initial, [{"requires": goal, "sets": {}}])
                if already_solved is None:
                    complain(spot, "goal is already true at entry")
                current, error = replay(initial, steps.values())
                if error:
                    complain(spot, error)
                else:
                    _, unmet = replay(current, [{"requires": goal, "sets": {}}])
                    if unmet:
                        complain(spot, "solution never reaches its goal")
                trials = registry(puzzle, "failure_trials", spot, required=True)
                for trial_id, trial in trials.items():
                    failed, reset = trial.get("failed_state"), trial.get("reset_sets")
                    if not state_map(failed) or not failed or not state_map(reset) or not reset:
                        complain(f"{spot} failure {trial_id}", "describe a failed state and reset changes")
                        continue
                    recovered = dict(initial)
                    recovered.update(failed)
                    recovered.update(reset)
                    current, error = replay(recovered, steps.values())
                    _, unmet = replay(current, [{"requires": goal, "sets": {}}])
                    if error or unmet:
                        complain(f"{spot} failure {trial_id}", "reset leaves the intended solution blocked")
            signature = (str(puzzle.get("decision_group")), tuple(
                gameplay.get(step["beat"]) if named(step.get("beat")) else None for step in steps.values()
            ))
            if signature in puzzle_patterns and not named(puzzle.get("repeat_reason")):
                complain(spot, f"decision and mechanic sequence repeat {puzzle_patterns[signature]}; explain the rehearsal or change the decision")
            puzzle_patterns.setdefault(signature, spot)
        required_beats = {event for event, value in timeline.items() if value.get("phase") in ("require", "combine")}
        for event in sorted(required_beats - puzzle_beats) if puzzle_rows else []:
            complain(where, f"required beat {event} does not appear in a puzzle solution")

        scene_ids = crosscheck(level.get("scene_ids"), scenes, where, "scene_ids")
        used_scenes.update(scene_ids)
        used_goals.update(crosscheck(level.get("achievement_ids"), goals, where, "achievement_ids"))
        for scene_id in set(scene_ids) & scenes.keys():
            scene = scenes[scene_id]
            if scene.get("level") != key:
                complain(where, f"scene {scene_id} belongs to another level")
            if not named(scene.get("beat")) or scene["beat"] not in timeline:
                complain(where, f"scene {scene_id} needs a trigger beat in this level")

    for mode_id, mode in modes.items():
        seen = set()
        for level in mode.get("route", []) if ids(mode.get("route")) else []:
            for beat in occurrences.get(level, []):
                mechanic = beat.get("mechanic")
                if not named(mechanic):
                    continue
                phase = beat.get("phase")
                if phase in ("require", "combine") and mechanic not in seen:
                    complain(f"mode {mode_id}, level {level}", f"{mechanic} is required before demonstration or practice")
                if phase in ("demonstrate", "practice"):
                    seen.add(mechanic)

    for key, scene in scenes.items():
        where = f"scene {key}"
        strings(scene, ("trigger", "camera", "blocking", "control", "skip", "resume"), where)
        length = scene.get("duration_ms")
        if not natural(length) or length == 0:
            complain(where, "supply positive duration_ms")
        shots = registry(scene, "shots", where, required=True)
        end = 0
        for shot_id, shot in shots.items():
            location = f"{where} shot {shot_id}"
            strings(shot, ("camera", "subject", "action"), location)
            start, finish = shot.get("start_ms"), shot.get("end_ms")
            if not natural(start) or not natural(finish) or start != end or finish <= start:
                complain(location, "place shots consecutively from 0 ms with positive duration")
            if natural(finish):
                end = finish
        if natural(length) and end != length:
            complain(where, "shot timeline does not reach the scene end")
        cues = registry(scene, "cues", where)
        for cue_id, cue in cues.items():
            location = f"{where} cue {cue_id}"
            duration_field = "measured_ms"
            if planning and "target_ms" in cue:
                strings(cue, ("speaker", "purpose"), location)
                duration_field = "target_ms"
            else:
                strings(cue, ("speaker", "line", "caption"), location)
                if not path_exists(cue.get("audio")):
                    complain(location, "link the produced audio file")
            start, duration = cue.get("start_ms"), cue.get(duration_field)
            if not natural(start) or not natural(duration) or duration == 0:
                complain(location, f"supply start_ms and positive {duration_field}")
            elif natural(length) and start + duration > length:
                complain(location, "cue ends after its scene")

    for field, registry_entries, used in (("asset", assets, used_assets), ("scene", scenes, used_scenes),
                                           ("achievement", goals, used_goals), ("mechanic", mechanics, used_mechanics)):
        for key in sorted(registry_entries.keys() - used):
            complain(f"{field} {key}", "no level uses this record")
    for key, row in goals.items():
        strings(row, ("condition", "verification"), f"achievement {key}")
    return problems


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("plan", type=Path)
    parser.add_argument("--json", action="store_true", help="emit machine-readable results")
    parser.add_argument("--planning", action="store_true", help="accept timed cue briefs before sound production")
    args = parser.parse_args()
    try:
        plan = json.loads(args.plan.read_text(encoding="utf-8-sig"))
        problems = check(plan, args.plan.parent, planning=args.planning)
    except (OSError, ValueError) as exc:
        problems = [f"cannot read production plan: {exc}"]
    if args.json:
        print(json.dumps({"passed": not problems, "problems": problems}, indent=2))
    else:
        print("\n".join(problems) if problems else "Production plan checks passed.")
    return int(bool(problems))


if __name__ == "__main__":
    raise SystemExit(main())
