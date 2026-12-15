"""Join conservative title and release matches from the published HLTB snapshot."""

import argparse
import csv
import hashlib
import math
import re
from collections import Counter, defaultdict
from pathlib import Path

from enrich_steam_titles import OUTPUT, ROOT, read, write
from fetch_steam_titles import title_key

SNAPSHOT = "https://github.com/johagan94/hltb-dataset-plugin/blob/main/dataset/hltb_dataset_filtered.csv"
TIMING_OUTPUT = ROOT / "library" / "steam_timing_evidence.json"
PROFILES = {
    "main_story": ("first_clear", "Player-reported main story"),
    "completionist": ("completion_times", "Player-reported completionist"),
    "co_op": ("mode_match_run_pacing", "Player-reported co-op session or campaign timing"),
}
COMPANY_SUFFIX = re.compile(r"(?:,?\s+(?:inc\.?|incorporated|corp\.?|corporation|llc\.?|ltd\.?|limited))+$")
STUDIO_SEPARATOR = re.compile(r",(?!\s*(?:inc\.?|incorporated|corp\.?|corporation|llc\.?|ltd\.?|limited)\s*(?:,|$))")


def developer_keys(name):
    """Normalize legal company endings without equating distinct studio or publisher names."""
    lowered = title_key(name)
    whole = COMPANY_SUFFIX.sub("", lowered)
    # Archive credits may contain several comma-separated studios. A comma before
    # a legal suffix belongs to the preceding studio.
    studios = {COMPANY_SUFFIX.sub("", part.strip()) for part in STUDIO_SEPARATOR.split(lowered)}
    studios.add(whole)
    studios.discard("")
    return studios


def timing_records(record):
    results = []
    for column, (field, label) in PROFILES.items():
        try:
            hours = float(record[column])
            submissions = int(record[f"{column}_polled"])
        except (ValueError, TypeError):
            continue
        if not math.isfinite(hours) or hours <= 0 or submissions <= 0:
            continue
        results.append({
            "field": field, "scope": label, "typical_hours": hours, "submissions": submissions,
            "method": "HowLongToBeat archive aggregate across submissions; platform and exact route may vary.",
            "source": "https://howlongtobeat.com/game/" + record["id"],
        })
    return results


def compile_timings(indexed, snapshot):
    source_titles = defaultdict(list)
    steam_names = Counter(title_key(row["name"]) for row in indexed.values())
    with snapshot.open(encoding="utf-8-sig", newline="") as stream:
        for row in csv.DictReader(stream):
            platforms = {name.strip().casefold() for name in row["platform"].split(",")}
            if row["type"] == "game" and "pc" in platforms:
                source_titles[title_key(row["name"])].append(row)
    matches = {}
    for appid, app in indexed.items():
        key = title_key(app["name"])
        if steam_names[key] != 1:
            continue
        developers = {COMPANY_SUFFIX.sub("", title_key(name)) for name in app.get("developers", [])}
        developers.discard("")
        years = {date[:4] for date in (app.get("original_release_date"), app.get("steam_release_date"),
                                     app.get("census_release_date")) if date}
        candidates = [
            row for row in source_titles.get(key, [])
            if row["release_year"] in years and developer_keys(row["developer"]) & developers
        ]
        if len(candidates) != 1:
            continue
        record = candidates[0]
        times = timing_records(record)
        if times:
            matches[appid] = {"identity": {"title": record["name"], "release_year": record["release_year"],
                                           "developer": record["developer"], "platforms": record["platform"]},
                              "completion_times": times}
    return matches


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("snapshot", type=Path)
    args = parser.parse_args()
    records = compile_timings(read(OUTPUT)["apps"], args.snapshot)
    write(TIMING_OUTPUT, {
        "source": SNAPSHOT,
        "sha256": hashlib.sha256(args.snapshot.read_bytes()).hexdigest(),
        "identity": "Unique exact title plus matching developer with legal company endings normalized, listed PC release and matching release year.",
        "apps": records,
    })
    counts = Counter(timing["field"] for record in records.values() for timing in record["completion_times"])
    print(f"{len(records):,} title matches: {dict(counts)}")


if __name__ == "__main__":
    main()
