"""Fetch Steam store facts by AppID and identify gaps in Ore planning coverage."""

import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import csv
from datetime import date, datetime, timezone
import json
from pathlib import Path
import re
from tempfile import NamedTemporaryFile
import time
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode
from urllib.request import urlopen

from fetch_steam_titles import OUTPUT as INDEX, ROOT, title_key


STORE = "https://api.steampowered.com/IStoreBrowseService/GetItems/v1/"
TAGS = "https://store.steampowered.com/tagdata/populartags/english"
ARCHIVE = "https://huggingface.co/datasets/frankjc2022/steam-dataset"
ACHIEVEMENT_SNAPSHOT = "https://huggingface.co/datasets/Z02Z/steam-games-dataset"
OUTPUT = ROOT / "library" / "steam_title_details.json"
BATCH_SIZE = 125
OPEN_FIELDS = ("mechanics", "layout_and_progression", "actor_roster", "achievement_plan", "playtime_targets")
MECHANIC_TAGS = {
    "Base Building": "base-building",
    "Crafting": "crafting",
    "Deckbuilding": "deck-building",
    "Farming Sim": "farming",
    "First-Person": "first-person",
    "Fishing": "fishing",
    "Isometric": "isometric",
    "Match 3": "match-3",
    "Open World": "open-world",
    "Side Scroller": "side-scroller",
    "Stealth": "stealth",
    "Third Person": "third-person",
    "Top-Down": "top-down",
    "Turn-Based Tactics": "grid-tactics",
}
PLATFORMS = {"windows": "Windows", "mac": "macOS", "steamos_linux": "SteamOS / Linux"}
MODES = {
    1: "Multi-player", 2: "Single-player", 9: "Co-op", 36: "Online PvP",
    37: "Shared/Split Screen PvP", 38: "Online Co-op", 39: "Shared/Split Screen Co-op",
    49: "PvP",
}
GENRE_TAGS = {
    "Action", "Adventure", "Arcade", "Casual", "Fighting", "Horror", "Platformer",
    "Puzzle", "RPG", "Racing", "Rhythm", "Simulation", "Sports", "Strategy",
    "Visual Novel",
}


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def replace_with_retry(temp, target):
    for attempt in range(10):
        try:
            temp.replace(target)
            return
        except PermissionError:
            if attempt == 9:
                raise
            time.sleep(0.025 * (attempt + 1))


def write(path, data):
    with NamedTemporaryFile(mode="w", prefix=path.stem + ".", suffix=".tmp", dir=path.parent,
                            encoding="utf-8", newline="\n", delete=False) as stream:
        temp = Path(stream.name)
        try:
            json.dump(data, stream, ensure_ascii=False, separators=(",", ":"))
            stream.write("\n")
        except BaseException:
            stream.close()
            temp.unlink(missing_ok=True)
            raise
    try:
        replace_with_retry(temp, path)
    finally:
        temp.unlink(missing_ok=True)


def request(url):
    for attempt in range(4):
        try:
            with urlopen(url, timeout=30) as response:
                return json.load(response)
        except HTTPError as exc:
            if exc.code not in {429, 500, 502, 503, 504} or attempt == 3:
                raise
            delay = exc.headers.get("Retry-After", "")
            time.sleep(int(delay) if delay.isdecimal() else 2 ** (attempt + 2))
        except (URLError, TimeoutError):
            if attempt == 3:
                raise
            time.sleep(2 ** attempt)


def names(rows):
    return list(dict.fromkeys(row["name"] for row in rows if row.get("name")))


def steam_date(timestamp):
    return datetime.fromtimestamp(timestamp, timezone.utc).date().isoformat() if timestamp else None


def store_facts(item):
    result = {"store_status": "available" if item.get("success") == 1 else "unavailable"}
    if item.get("success") != 1:
        return result
    basic = item.get("basic_info", {})
    release = item.get("release", {})
    categories = item.get("categories", {})
    modes = categories.get("supported_player_categoryids", [])
    result.update({
        "store_name": item.get("name"),
        "steam_release_date": steam_date(release.get("steam_release_date")),
        "original_release_date": steam_date(release.get("original_release_date")),
        "developers": names(basic.get("developers", [])),
        "publishers": names(basic.get("publishers", [])),
        "franchises": names(basic.get("franchises", [])),
        "platforms": [label for key, label in PLATFORMS.items() if item.get("platforms", {}).get(key)],
        "modes": [MODES[mode] for mode in modes if mode in MODES],
        "mode_ids": modes,
        "feature_ids": categories.get("feature_categoryids", []),
        "tag_ids": item.get("tagids", []),
        "early_access": bool(item.get("is_early_access") or release.get("is_early_access")),
    })
    return result


def fetch_batch(appids, cache):
    path = cache / f"{appids[0]}-{appids[-1]}.json"
    if path.exists():
        cached = read(path)
        if list(cached) == appids:
            return cached
    payload = {
        "ids": [{"appid": int(appid)} for appid in appids],
        "context": {"language": "english", "country_code": "AU", "steam_realm": 1},
        "data_request": {"include_basic_info": True, "include_release": True,
                         "include_platforms": True, "include_tag_count": 20},
    }
    url = STORE + "?" + urlencode({"input_json": json.dumps(payload, separators=(",", ":"))})
    items = request(url)["response"].get("store_items", [])
    if not items:
        raise ValueError(f"Steam returned no records for batch {appids[0]}–{appids[-1]}")
    returned = {str(item.get("appid") or item["id"]): store_facts(item) for item in items}
    facts = {appid: returned.get(appid, {"store_status": "unavailable"}) for appid in appids}
    write(path, facts)
    return facts


def authored_sources(root, apps):
    """Link existing studies by cited Steam AppID or unique full name and release year."""
    library = root / "library"
    queue = read(library / "titles" / "queue.json")
    title_roots = [library / "titles" / folder for folder in ("games", "review")]
    registry = read(library / "titles.json")["titles"]
    by_appid, by_name, sources = {}, {}, {}
    for slug in registry:
        path = next((folder / f"{slug}.md" for folder in title_roots if (folder / f"{slug}.md").is_file()), None)
        if path is None:
            continue
        sources[slug] = path.relative_to(root).as_posix()
        for appid in re.findall(r"https?://store\.steampowered\.com/app/(\d+)", path.read_text(encoding="utf-8")):
            by_appid.setdefault(appid, set()).add(slug)
    achievements = read(library / "source_achievements.json")["titles"]
    achievement_sources = {}
    for slug, record in achievements.items():
        release = record.get("steam_achievements", record.get("achievements"))
        if not isinstance(release, dict):
            continue
        url = release.get("list", "")
        app = re.match(r"https://steamcommunity\.com/(?:achievements|stats)/(\d+)(?:/|$)", url)
        if app and slug in sources:
            by_appid.setdefault(app[1], set()).add(slug)
            achievement_sources[app[1]] = {"source": url, "count": release.get("count")}
    for entry in queue:
        if entry["slug"] in registry and entry.get("year"):
            key = (title_key(entry["title"]), str(entry["year"]))
            by_name.setdefault(key, set()).add(entry["slug"])
    keys = Counter(title_key(name) for name in apps.values())
    return by_appid, by_name, keys, sources, achievement_sources


def apply_fallback(facts, path):
    if not path.is_file():
        return
    for appid, item in read(path).items():
        if not item or item.get("type") != "game" or facts.get(appid, {}).get("store_status") != "unavailable":
            continue
        categories = item.get("categories", [])
        mode_ids = [category["id"] for category in categories if category["id"] in MODES]
        facts[appid] = {
            "store_status": "available",
            "store_source": "https://store.steampowered.com/api/appdetails",
            "store_name": item.get("name"),
            "store_release_text": item.get("release_date", {}).get("date"),
            "developers": item.get("developers", []),
            "publishers": item.get("publishers", []),
            "platforms": [label for key, label in PLATFORMS.items()
                          if item.get("platforms", {}).get("linux" if key == "steamos_linux" else key)],
            "modes": [MODES[mode] for mode in mode_ids],
            "mode_ids": mode_ids,
            "feature_ids": [category["id"] for category in categories if category["id"] not in MODES],
            "genres": [genre["description"] for genre in item.get("genres", [])],
        }
        if item.get("achievements", {}).get("total") is not None:
            facts[appid]["store_achievement_count"] = item["achievements"]["total"]


def compile_index(root, index, facts, reviews_csv, tags, snapshot, archive, game_snapshot):
    with reviews_csv.open(encoding="utf-8-sig", newline="") as stream:
        reviews = {row["app_id"]: row for row in csv.DictReader(stream)}
    apps = index["apps"]
    by_appid, by_name, keys, sources, achievement_sources = authored_sources(root, apps)
    library = root / "library"
    catalogue = {row["id"] for row in read(library / "mechanics.json")["mechanics"]}
    if not set(MECHANIC_TAGS.values()) <= catalogue:
        raise ValueError("Steam tag mapping refers to an unrecognised Ore mechanic")
    plans = {
        "actor_roster": read(library / "title_actor_rosters.json")["titles"],
        "achievement_plan": read(library / "title_achievements.json")["titles"],
        "playtime_targets": read(library / "title_playtimes.json")["titles"],
    }
    rows = {}
    for appid, name in apps.items():
        row = dict(facts.get(appid, {"store_status": "unavailable"}))
        snapshot_row = reviews[appid]
        row.update({
            "name": name,
            "store_url": f"https://store.steampowered.com/app/{appid}/",
            "census_release_date": snapshot_row["release_date"] or None,
            "free_to_play": {"true": True, "false": False}.get(snapshot_row["is_free"]),
            "reviews": index["reviews"][appid],
            "positive_reviews": int(snapshot_row["total_positive"] or 0),
            "negative_reviews": int(snapshot_row["total_negative"] or 0),
        })
        # Community tags are research leads. They must never enable mechanic overlays.
        labels = [tags.get(str(tag)) for tag in row.get("tag_ids", ())]
        genre_tags = [label for label in labels if label in GENRE_TAGS]
        if genre_tags:
            row["steam_genre_tags"] = genre_tags
        historical = archive.get(appid, {})
        earlier = game_snapshot.get(appid, {})
        if historical:
            fields = []
            for field in ("developers", "publishers", "platforms", "genres"):
                if not row.get(field) and historical.get(field):
                    row[field] = historical[field]
                    fields.append(field)
            if fields:
                row["archive_fields"] = fields
        if not row.get("genres") and earlier.get("genres"):
            row["genres"] = earlier["genres"]
            row["genre_from_game_snapshot"] = True
        row["mechanic_research_leads"] = [
            {"steam_tag": label, "ore_mechanic": MECHANIC_TAGS[label]}
            for label in labels if label in MECHANIC_TAGS
        ]
        if 22 in row.get("feature_ids", ()) or appid in achievement_sources:
            row["steam_achievements"] = achievement_sources.get(appid, {
                "source": f"https://steamcommunity.com/achievements/{appid}/",
                "count": row.get("store_achievement_count"),
            })
        if earlier.get("achievements"):
            row["historical_achievement_count"] = earlier["achievements"]
        key = title_key(name)
        years = {date[:4] for date in (
            row.get("original_release_date"), row.get("steam_release_date"), row["census_release_date"],
        ) if date}
        named = {slug for year in years for slug in by_name.get((key, year), ())} if keys[key] == 1 else set()
        cited = by_appid.get(appid, set())
        if appid in achievement_sources and len(cited) == 1:
            match = cited
        else:
            match = cited & named if cited and named else named
        if len(match) == 1:
            slug = next(iter(match))
            recorded = {
                field for field, path in (
                    ("mechanics", library / "mechanic_needs" / "games" / f"{slug}.json"),
                    ("layout_and_progression", library / "build_plans" / "games" / f"{slug}.md"),
                ) if path.is_file()
            }
            recorded.update(field for field, entries in plans.items() if slug in entries)
            row["ore_title"] = slug
            row["ore_breakdown"] = sources[slug]
        else:
            recorded = set()
        row["unverified_planning_fields"] = [field for field in OPEN_FIELDS if field not in recorded]
        rows[appid] = row
    coverage = {
        "store": sum(row["store_status"] == "available" for row in rows.values()),
        "linked_ore_studies": sum("ore_title" in row for row in rows.values()),
        "store_genres": sum(bool(row.get("genres")) for row in rows.values()),
        "genre_tags": sum(bool(row.get("steam_genre_tags")) for row in rows.values()),
        "achievement_counts": sum(row.get("steam_achievements", {}).get("count") is not None
                                  or "historical_achievement_count" in row for row in rows.values()),
        "existing_planning_coverage": {field: sum(field not in row["unverified_planning_fields"]
                                                   for row in rows.values()) for field in OPEN_FIELDS},
    }
    return {"date": snapshot, "store_source": STORE, "tag_source": TAGS, "archive_source": ARCHIVE,
            "game_snapshot_source": ACHIEVEMENT_SNAPSHOT,
            "review_source": index["review_source"], "review_credit": index["review_credit"],
            "review_license": index["review_license"], "tag_names": tags, "coverage": coverage, "apps": rows}


def publish(data):
    temp = OUTPUT.with_suffix(".tmp")
    header = {key: value for key, value in data.items() if key != "apps"}
    with temp.open("w", encoding="utf-8", newline="\n") as stream:
        stream.write(json.dumps(header, ensure_ascii=False, indent=2)[:-2] + ',\n  "apps": {\n')
        stream.write(",\n".join(f'    "{appid}": ' + json.dumps(row, ensure_ascii=False, separators=(",", ":"))
                               for appid, row in data["apps"].items()))
        stream.write("\n  }\n}\n")
    temp.replace(OUTPUT)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("review_csv", type=Path)
    parser.add_argument("--date", type=date.fromisoformat, default=date.today())
    parser.add_argument("--offline", action="store_true", help="Recompile from previously downloaded facts")
    args = parser.parse_args()
    cache = ROOT / "library" / "titles" / "raw" / f"steam_store_{args.date}"
    cache.mkdir(parents=True, exist_ok=True)
    index = read(INDEX)
    appids = list(index["apps"])
    batches = [appids[start:start + BATCH_SIZE] for start in range(0, len(appids), BATCH_SIZE)]
    tags_file = cache / "tags.json"
    if args.offline:
        tags, facts = read(tags_file), {}
        for appids in batches:
            facts.update(read(cache / f"{appids[0]}-{appids[-1]}.json"))
    else:
        tag_rows = request(TAGS)
        tags = {str(row["tagid"]): row["name"] for row in tag_rows}
        write(tags_file, tags)
        facts = {}
        print(f"Fetching {len(appids):,} Steam game records in {len(batches)} batches.", flush=True)
        with ThreadPoolExecutor(max_workers=4) as pool:
            for number, result in enumerate(pool.map(lambda ids: fetch_batch(ids, cache), batches), 1):
                facts.update(result)
                if number % 25 == 0:
                    print(f"{number}/{len(batches)} batches verified.", flush=True)
    if set(facts) != set(index["apps"]):
        raise ValueError("Cached Steam store records differ from the AppID index")
    apply_fallback(facts, cache / "appdetails_fallback.json")
    archive_path = cache / "archive_metadata.json"
    archive = read(archive_path) if archive_path.is_file() else {}
    snapshot_path = cache / "archive_game_details.json"
    game_snapshot = read(snapshot_path) if snapshot_path.is_file() else {}
    data = compile_index(ROOT, index, facts, args.review_csv, tags, str(args.date), archive, game_snapshot)
    publish(data)
    statuses = Counter(row["store_status"] for row in data["apps"].values())
    linked = sum("ore_title" in row for row in data["apps"].values())
    complete = sum(not row["unverified_planning_fields"] for row in data["apps"].values())
    print(f"Published {len(data['apps']):,} records. Steam status: {dict(statuses)}. "
          f"{linked} linked to Ore studies, {complete} with all five planning sections present.")


if __name__ == "__main__":
    main()
