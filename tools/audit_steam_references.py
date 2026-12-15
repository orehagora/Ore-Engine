"""Reconcile the complete indexed Steam catalogue with collected and reviewed evidence."""

import argparse
from collections import Counter
import json
from pathlib import Path
from tempfile import NamedTemporaryFile

from enrich_steam_titles import OUTPUT, ROOT, read, replace_with_retry, write
from fetch_steam_titles import OUTPUT as TITLE_INDEX
from research_steam_references import timestamp
from steam_preplanning import CHECKLIST, assess, field, published_steam_records


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", required=True, type=Path)
    args = parser.parse_args()
    games = read(OUTPUT)["apps"]
    index = read(TITLE_INDEX)
    if set(games) != set(index["apps"]):
        raise ValueError("Steam metadata and AppID indexes differ")
    studies = read(ROOT / "library" / "steam_reference_facts.json")
    published = published_steam_records(read(ROOT / "library" / "source_achievement_items.json")["titles"])
    ore_path = ROOT / "library" / "steam_ore_preplanning.json"
    ore_plans = read(ore_path) if ore_path.is_file() else {}
    timing_path = ROOT / "library" / "steam_timing_evidence.json"
    timings = read(timing_path)["apps"] if timing_path.is_file() else {}
    rosters = {path.stem: read(path) for path in (ROOT / "library" / "steam_rosters").glob("*.json")}
    reference = ROOT / "library" / "titles" / "aliases.json"
    authored_aliases = read(reference)
    by_slug = {}
    for alias, slug in authored_aliases.items():
        by_slug.setdefault(slug, []).append(alias)
    counts = {name: Counter() for name in CHECKLIST}
    source_counts = Counter()
    collected = 0
    partial_collections = 0
    reviewed = 0
    complete = 0
    evidence_dir = args.run / "evidence"
    target = args.run / "catalogue_audit.jsonl"
    ranked = sorted(games.items(), key=lambda item: (-item[1]["reviews"], int(item[0])))
    with NamedTemporaryFile(mode="w", prefix=target.stem + ".", suffix=".tmp", dir=target.parent,
                            encoding="utf-8", newline="\n", delete=False) as stream:
        temp = Path(stream.name)
        for rank, (appid, row) in enumerate(ranked, 1):
            path = evidence_dir / f"{appid}.json"
            partial = evidence_dir / f"{appid}.partial.json"
            evidence = {}
            if path.is_file():
                evidence = read(path)
                collected += 1
            elif partial.is_file():
                evidence = read(partial)
                partial_collections += 1
            for name, source in evidence.get("sources", {}).items():
                source_counts[(name, source["status"])] += 1
            study = studies.get(appid, {})
            if study:
                reviewed += 1
            fields = assess(appid, row, study, evidence, ore_plans.get(appid), published.get(appid),
                            timings.get(appid), rosters.get(appid))
            if fields["aliases"]["status"] == "unknown" and row.get("ore_title") in by_slug:
                fields["aliases"] = field("partial", "Aliases are recorded for the edition-linked Ore title.",
                                          forms=by_slug[row["ore_title"]], sources=["titles/aliases.json"])
            complete += all(decision["status"] in {"verified", "inapplicable"} for decision in fields.values())
            for name, decision in fields.items():
                counts[name][decision["status"]] += 1
            entry = {"rank": rank, "appid": appid, "title": row["name"], "fields": fields}
            if study:
                entry["review_scope"] = study["scope"]
                entry["reviewed_on"] = study["checked_on"]
                entry["remaining_research"] = study.get("open", [])
            stream.write(json.dumps(entry, ensure_ascii=False, separators=(",", ":")) + "\n")
    replace_with_retry(temp, target)
    totals = {"updated_at": timestamp(), "indexed": len(games), "collected": collected,
              "partial_collections": partial_collections, "manually_reviewed_titles": reviewed,
              "archived_timing_matches": len(set(games) & timings.keys()),
              "complete_titles": complete, "checklist": CHECKLIST,
              "coverage": {name: dict(counter) for name, counter in counts.items()},
              "collected_sources": {f"{name}/{state}": count for (name, state), count in sorted(source_counts.items())}}
    write(args.run / "audit_summary.json", totals)
    print(json.dumps(totals, ensure_ascii=False))


if __name__ == "__main__":
    main()
