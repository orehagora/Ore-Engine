"""Build a Steam game index gated by at least 100 Steam reviews.

Pass steam-appdb's game.json and The Game Census's games-index.csv.
"""
import argparse
import csv
from datetime import date
import hashlib
import io
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "library" / "steam_titles.json"
REFERENCE_FACTS = ROOT / "library" / "steam_reference_facts.json"
SOURCE = "https://github.com/Austrum-lab/steam-appdb/blob/master/data/game.json"
REVIEW_SOURCE = "https://thegamecensus.com/data/games-index.csv"
REVIEW_MINIMUM = 100
TITLE_MARKS = str.maketrans("", "", "™®©")


def title_key(name):
    text = name[:150].translate(TITLE_MARKS)
    text = "".join(" " if ord(c) < 32 or c == "\u00a0" else c.lower()[0] for c in text)
    return " ".join(part for part in text.split(" ") if part)


def build_title_keys(apps, reviews):
    indexes = {}
    for appid, name in apps.items():
        indexes.setdefault(title_key(name), []).append(appid)
    exact_keys = set(indexes)
    # Allow subtitle separators to be omitted without taking a real title's key.
    for appid, name in apps.items():
        if ":" in name:
            key = title_key(name.replace(":", " "))
            if key and key not in exact_keys:
                indexes.setdefault(key, []).append(appid)
    if REFERENCE_FACTS.is_file():
        studies = json.loads(REFERENCE_FACTS.read_text(encoding="utf-8"))
        for appid, study in studies.items():
            if appid not in apps:
                continue
            for alias in study.get("aliases", ()):
                key = title_key(alias["name"])
                if not key or not alias["source"].startswith("https://"):
                    raise ValueError(f"Invalid Steam alias evidence for {appid}: {alias!r}")
                if key not in exact_keys and appid not in indexes.setdefault(key, []):
                    indexes[key].append(appid)
    return {key: sorted(ids, key=lambda appid: (-reviews[appid], int(appid)))
            for key, ids in sorted(indexes.items())}


def build(source, review_source, snapshot_date):
    raw = source.read_bytes()
    review_data = review_source.read_bytes()
    counts = {}
    for row in csv.DictReader(io.StringIO(review_data.decode("utf-8-sig"), newline="")):
        appid = int(row["app_id"])
        total = int(row["total_positive"] or 0) + int(row["total_negative"] or 0)
        if total >= REVIEW_MINIMUM:
            counts[appid] = total
    if not counts:
        raise ValueError("Review snapshot contains no qualifying Steam games")
    apps = {}
    for row in json.loads(raw):
        appid = row["appid"]
        if appid not in counts:
            continue
        name = row["name"].strip()
        key = title_key(name)
        if type(appid) is not int or appid <= 0 or appid in apps:
            raise ValueError(f"Invalid or duplicate Steam record: {row!r}")
        if not key:
            continue
        apps[appid] = name
    if not apps:
        raise ValueError("Steam snapshot contains no games")
    names = {str(appid): apps[appid] for appid in sorted(apps)}
    reviews = {str(appid): counts[appid] for appid in sorted(apps)}
    return {
        "source": SOURCE,
        "snapshot_date": snapshot_date,
        "source_sha256": hashlib.sha256(raw).hexdigest(),
        "review_source": REVIEW_SOURCE,
        "review_credit": "The Game Census (thegamecensus.com), CC BY 4.0",
        "review_license": "https://creativecommons.org/licenses/by/4.0/",
        "review_source_sha256": hashlib.sha256(review_data).hexdigest(),
        "review_minimum": REVIEW_MINIMUM,
        "app_count": len(apps),
        "apps": names,
        "reviews": reviews,
        "titles": build_title_keys(names, reviews),
    }


def publish(data, target):
    temp = target.with_suffix(target.suffix + ".tmp")
    tables = ("apps", "reviews", "titles")
    fields = {key: value for key, value in data.items() if key not in tables}
    with temp.open("w", encoding="utf-8", newline="\n") as stream:
        stream.write(json.dumps(fields, ensure_ascii=False, indent=2)[:-2])
        for field in tables:
            stream.write(f',\n  "{field}": {{\n')
            stream.write(",\n".join(
                "    " + json.dumps(key, ensure_ascii=False) + ": " + json.dumps(value, ensure_ascii=False)
                for key, value in data[field].items()
            ))
            stream.write("\n  }")
        stream.write("\n}\n")
    temp.replace(target)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, nargs="?")
    parser.add_argument("reviews", type=Path, nargs="?")
    parser.add_argument("--refresh-aliases", action="store_true", help="Rebuild title lookups from the published Steam snapshot")
    parser.add_argument("--date", type=date.fromisoformat, default=date.today())
    args = parser.parse_args()
    if args.refresh_aliases:
        if args.source or args.reviews:
            parser.error("--refresh-aliases uses the published index without input files")
        data = json.loads(OUTPUT.read_text(encoding="utf-8"))
        data["titles"] = build_title_keys(data["apps"], data["reviews"])
    else:
        if not args.source or not args.reviews:
            parser.error("source and reviews snapshots are required")
        data = build(args.source, args.reviews, str(args.date))
    publish(data, OUTPUT)
    ambiguous = sum(len(apps) > 1 for apps in data["titles"].values())
    print(f"Imported {data['app_count']:,} Steam games, {len(data['titles']):,} title keys, {ambiguous:,} shared names.")


if __name__ == "__main__":
    main()
