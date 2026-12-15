"""Find existing engine capabilities worth reviewing across multiple titles."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_GROUPED = ROOT / "engine/run/codex-title-attachments-review/grouped/requirements.jsonl"

# Each rule needs a source group and an explicit behavior signal. These rules
# produce review candidates. Parameters, actuators, and dependencies still matter.
SIGNALS = (
    ("enemy-walker-patrol", "enemies stealth", r"\bpatrol\w*\b.{0,45}\b(?:route|waypoint|path|loop|between|pace)\b|\b(?:route|waypoint|path|loop)\b.{0,45}\bpatrol\w*\b"),
    ("enemy-ranged-shooter", "enemies", r"\b(?:throws?|fires?|shoots?|launches?)\b.{0,35}\b(?:projectiles?|bullets?|arrows?|bolts?|shots?)\b"),
    ("enemy-split-on-death", "enemies", r"\b(?:splits?|divides?|breaks?)\b.{0,40}\b(?:smaller|two|three|children)\b.{0,55}\b(?:death|killed|destroyed|defeated)\b|\b(?:death|killed|destroyed|defeated)\b.{0,50}\b(?:splits?|divides?)\b"),
    ("status-effects", "status health damage combat-melee combat-ranged", r"\b(?:poisons?|burns?|bleeds?|bleeding)\b.{0,50}\b(?:damage over time|damage per|damage each|damage every|periodic damage|damage ticks?)\b|\b(?:damage over time|periodic damage)\b.{0,50}\b(?:poison|burn|bleed)\b"),
    ("equipment", "inventory progression", r"\b(?:equip(?:ment)?|gear|armou?r)\b.{0,35}\bslots?\b|\bslots?\b.{0,35}\b(?:equip(?:ment)?|gear|armou?r)\b"),
    ("shops", "economy inventory", r"\b(?:shops?|vendors?|merchants?|stores?)\b.{0,55}\b(?:buy|buys|buying|sell|sells|selling|purchase|purchases)\b|\b(?:buy|buys|sell|sells|purchase|purchases)\b.{0,45}\b(?:shops?|vendors?|merchants?|stores?)\b"),
    ("timer-hud", "ui-hud time", r"\b(?:timer|time remaining|elapsed time|countdown|clock)\b.{0,30}\b(?:hud|display|shown|screen|visible)\b|\b(?:hud|display|shows?|visible)\b.{0,30}\b(?:timer|time remaining|elapsed time|countdown|clock)\b"),
    ("periodic-autosave", "save", r"\b(?:auto[- ]?sav\w*|automatically sav\w*)\b.{0,45}\b(?:periodic\w*|regular intervals|every few minutes|intervals)\b"),
    ("milestone-autosave", "save", r"\b(?:auto[- ]?sav\w*|automatically sav\w*)\b.{0,55}\b(?:checkpoints?|milestones?|mission end|after missions?|chapter end)\b"),
    ("moving-platforms", "level-pieces world", r"\b(?:lifts?|elevators?|platforms?)\b.{0,55}\b(?:carries|carry|between floors|between levels|call button)\b"),
)


def load_rows(path):
    with path.open(encoding="utf-8") as source:
        return [json.loads(line) for line in source]


def collect(rows, catalogue):
    rules = [(module, set(groups.split()), re.compile(pattern, re.IGNORECASE)) for module, groups, pattern in SIGNALS]
    assert all(module in catalogue for module, _, _ in rules)
    for row in rows:
        requirement = row["requirement"]
        options = {}
        direct = requirement.get("catalogue_id")
        if direct in catalogue:
            options[direct] = "existing audit mapping"
        for module, groups, pattern in rules:
            if requirement.get("group") in groups and pattern.search(requirement.get("purpose") or ""):
                options.setdefault(module, "description match")
        if options:
            yield {
                "title": row["title"], "id": requirement["id"], "occurrence": row["occurrence"],
                "topology": row["topology"], "purpose": requirement.get("purpose"),
                "input": requirement.get("player_input"), "ai_uses": requirement.get("ai_uses"),
                "parameters": requirement.get("parameters"), "candidates": options,
            }


def render(rows, candidates, catalogue):
    counts = Counter(module for row in candidates for module in row["candidates"])
    direct = sum("existing audit mapping" in row["candidates"].values() for row in candidates)
    lines = [
        "# Existing mechanics to review in batches", "",
        f"The current backlog contains {len(rows):,} open requirements. This scan queued {len(candidates):,} rows "
        f"for review, including {direct:,} with an existing audit mapping and {len(candidates) - direct:,} found "
        "by matching descriptions against selected engine capabilities.", "",
        "A row can suggest several modules. Review its behavior, parameters, required inputs, and AI support before attaching it.", "",
        "| Engine module | Candidate rows | Titles | Runtime |",
        "| --- | ---: | ---: | --- |",
    ]
    for module, count in counts.most_common(24):
        titles = {row["title"] for row in candidates if module in row["candidates"]}
        runtime = catalogue[module].get("where", "").replace("|", "\\|")
        lines.append(f"| `{module}` | {count:,} | {len(titles):,} | {runtime} |")
    lines.extend([
        "", "## How to use the queue", "",
        "1. Review a sample of candidates from different game types. Identify what their current engine module already "
        "does and where an adapter or a separate rule is needed.",
        "2. Build the missing shared behavior once. For ranged enemies, share target selection and the decision to "
        "fire. Configure burst size, range, and cooldown. Give homing projectiles and turn-based line attacks their own execution rules.",
        "3. Keep each title's input, AI roles, parameters, and placement in data. Run behavior tests once per shared "
        "execution path, then run automated checks for each title's enabled and disabled profiles.",
        "4. Time the first batch by behavior review, engine work, profile setup, and verification. Use the measured rate "
        "and the observed reuse rate to estimate later batches.",
    ])
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--grouped", type=Path, default=DEFAULT_GROUPED)
    args = parser.parse_args()
    with (ROOT / "library/mechanics.json").open(encoding="utf-8") as source:
        catalogue = {entry["id"]: entry for entry in json.load(source)["mechanics"] if entry["status"] == "done"}
    rows = load_rows(args.grouped)
    candidates = list(collect(rows, catalogue))
    with args.grouped.with_name("reuse-candidates.jsonl").open("w", encoding="utf-8") as output:
        for row in candidates:
            output.write(json.dumps(row, ensure_ascii=False) + "\n")
    args.grouped.with_name("reuse-candidates.md").write_text(render(rows, candidates, catalogue), encoding="utf-8")
    print(f"Queued {len(candidates):,} of {len(rows):,} open requirements for existing runtime review.")


if __name__ == "__main__":
    main()
