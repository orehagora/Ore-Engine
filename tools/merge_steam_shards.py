"""Merge per-AppID research shards into library/steam_reference_facts.json after the planner's own checks.

Usage: python -B tools/merge_steam_shards.py <shard folder> [--dry-run]
A shard is <appid>.json holding one study record. New records are appended as text so existing records keep
their hand formatting. A record this tool appended earlier is replaced when its shard has changed; any other
existing record is left untouched.
"""

import argparse
import copy
import json
from pathlib import Path

from enrich_steam_titles import OUTPUT, ROOT, read, replace_with_retry
from steam_preplanning import assess

FACTS = ROOT / "library" / "steam_reference_facts.json"


def check(appid, study, row):
    """Return a list of problems; empty means the planner accepts the record."""
    problems = [f"missing {key}" for key in ("title", "scope", "checked_on") if not study.get(key)]
    for item in study.get("aliases", []):
        if not item.get("name") or not item.get("source"):
            problems.append("alias needs name and source")
    layout = study.get("world_structure")
    if layout and not (layout.get("kind") and layout.get("source")):
        problems.append("world_structure needs kind and source")
    for item in study.get("observations", []):
        if not item.get("source"):
            problems.append("observation without source")
    try:
        assess(appid, row, copy.deepcopy(study), {})  # assess writes ore_record into its input
    except (ValueError, KeyError, TypeError) as error:
        problems.append(f"assess: {error}")
    return problems


def entry(appid, study):
    """The exact text this tool writes for one record, indented as a top-level member."""
    body = json.dumps(study, ensure_ascii=False, indent=2).replace("\n", "\n  ")
    return f"  {json.dumps(appid)}: {body}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("shards", type=Path)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()
    games = read(OUTPUT)["apps"]
    text = FACTS.read_text(encoding="utf-8")
    facts = json.loads(text)
    added, updated, rejected = [], [], {}
    for path in sorted(args.shards.glob("*.json")):
        appid = path.stem
        if appid not in games:
            rejected[appid] = ["AppID not in the Steam index"]
            continue
        try:
            study = read(path)
        except json.JSONDecodeError as error:
            rejected[appid] = [f"bad JSON: {error}"]
            continue
        if appid in facts:
            old = entry(appid, facts[appid])
            if facts[appid] == study or old not in text:
                continue  # unchanged, or a hand-formatted record this tool must not touch
        if problems := check(appid, study, games[appid]):
            rejected[appid] = problems
            continue
        if appid in facts:
            text = text.replace(old, entry(appid, study), 1)
            updated.append(appid)
        else:
            head = text.rstrip()
            assert head.endswith("}"), "facts file must end with the closing brace"
            text = head[:-1].rstrip() + ",\n" + entry(appid, study) + "\n}\n"
            added.append(appid)
        facts[appid] = study
    if (added or updated) and not args.dry_run:
        assert json.loads(text) == facts, "text merge drifted from the parsed records"
        # The collector's audit reads this file, so swap it in whole.
        temp = FACTS.with_suffix(".merge.tmp")
        with open(temp, "w", encoding="utf-8", newline="\n") as stream:
            stream.write(text)
        replace_with_retry(temp, FACTS)
    print(json.dumps({"added": added, "updated": updated, "rejected": rejected, "total_records": len(facts)},
                     ensure_ascii=False))


if __name__ == "__main__":
    main()
