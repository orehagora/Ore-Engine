"""Import per-achievement records from public, version-scoped sources."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
from urllib.error import URLError
from urllib.request import urlopen

LIBRARY = Path(__file__).resolve().parents[1] / "library"
INDEX = LIBRARY / "source_achievements.json"
ITEMS = LIBRARY / "source_achievement_items.json"
REBIRTH = "the_binding_of_isaac_rebirth"
REBIRTH_DATA = (
    "https://raw.githubusercontent.com/reiassezbeau/isaac-completion-tracker/"
    "main/src-tauri/resources/achievements.json"
)
SCRIPT = re.compile(r"<script\b[^>]*>(.*?)</script>", re.DOTALL)
STEAM_APP = re.compile(r"https://steamcommunity\.com/(?:achievements/|stats/)(\d+)(?:/|$)")
REBIRTH_REQUIREMENTS = {
    19: (
        "Assemble Super Bandage Girl by collecting four Balls of Bandages in one run.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Unlocking_Super_Meat_Boy_%26_Super_Bandage_Girl",
    ),
    82: (
        "In order, die as Isaac to a Mulliboom in Chapter 1, as Magdalene to her own bomb "
        "in Chapter 2, as Judas to Mom, then as Azazel to Satan.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Lost",
    ),
    144: (
        "Assemble Super Meat Boy by collecting four Cubes of Meat in one run.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Unlocking_Super_Meat_Boy_%26_Super_Bandage_Girl",
    ),
    156: (
        "On Hard as The Lost, clear Boss Rush and defeat Mom's Heart or It Lives!, "
        "Isaac, ???, Satan, and The Lamb.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Completion_Marks",
    ),
    157: (
        "Unlock Eve and defeat Mom's Heart 11 times.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Challenge_4",
    ),
    164: (
        "Clear The Family Man, defeat Lokii, unlock Judas, and unlock It Lives!",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Challenge_11",
    ),
    172: (
        "Defeat Mom's Heart or It Lives! on Hard as Azazel.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Unlocks",
    ),
    173: (
        "Defeat Mom's Heart or It Lives! on Hard as Lazarus.",
        "https://bindingofisaacrebirth.wiki.gg/wiki/Unlocks",
    ),
}


def fetch(url):
    with urlopen(url, timeout=20) as response:
        return response.read().decode("utf-8")


def check_items(items):
    ids = [item["id"] for item in items]
    if not ids or len(ids) != len(set(ids)) or any(not item["name"].strip() for item in items):
        raise ValueError("Achievement rows are empty, unnamed or have duplicate IDs")


def find_steam_schema(value, app_id):
    if isinstance(value, dict):
        if value.get("appid") == app_id and isinstance(value.get("groups"), list):
            return value
        entries = value.values()
    elif isinstance(value, list):
        entries = value
    elif isinstance(value, str) and value.startswith(("{", "[")) and "internal_key" in value:
        return find_steam_schema(json.loads(value), app_id)
    else:
        return None
    for entry in entries:
        result = find_steam_schema(entry, app_id)
        if result is not None:
            return result
    return None


def steam_record(app_id):
    url = f"https://steamcommunity.com/achievements/{app_id}"
    for script in SCRIPT.findall(fetch(url)):
        if r'\"internal_key\"' not in script:
            continue
        data = find_steam_schema(json.loads(script), app_id)
        if data is None:
            continue
        items = [
            {
                "id": achievement["api_name"],
                "name": achievement["name"],
                "description": achievement.get("description") or None,
                "hidden": achievement["hidden"],
                "group": group.get("name") or None,
            }
            for group in data["groups"] if not group["archived"] and group["ispublic"]
            for achievement in group["achievements"] if not achievement["archived"]
        ]
        check_items(items)
        return {"source": url, "items": items}
    raise ValueError("No public achievement schema found")


def rebirth_record():
    guide = json.loads(fetch(REBIRTH_DATA))
    base = [row for row in guide["achievements"] if row["dlc"] == "rebirth"]
    if sorted(row["id"] for row in base) != list(range(1, 179)):
        raise ValueError("Rebirth source does not contain exactly secrets 1–178")
    items = [
        {"id": row["id"], "name": row["name"], "guide_requirement": row["unlock"]["text"]}
        for row in sorted(base, key=lambda row: row["id"])
    ]
    for item in items:
        correction = REBIRTH_REQUIREMENTS.get(item["id"])
        if correction:
            item.pop("guide_requirement")
            item["requirement"], item["requirement_source"] = correction
    check_items(items)
    return {
        "source": REBIRTH_DATA,
        "source_version": guide["meta"]["generated_at"],
        "scope": "The 178 base Rebirth IDs. Requirement fields with a separate source were checked for the base release. Other guide requirements may reflect later patches.",
        "items": items,
    }


def import_title(job):
    key, app_id, expected = job
    try:
        record = rebirth_record() if key == REBIRTH else steam_record(app_id)
        if len(record["items"]) != expected:
            return key, None, f"expected {expected} rows, source exposes {len(record['items'])}"
        return key, record, None
    except (URLError, TimeoutError, ValueError, KeyError, TypeError) as error:
        return key, None, str(error)


def publish(records):
    lines = ['{', '  "titles": {']
    blocks = []
    for key, record in sorted(records.items()):
        metadata = {field: val for field, val in record.items() if field != "items"}
        prefix = ",\n".join(
            f"      {json.dumps(field)}: {json.dumps(value, ensure_ascii=False)}"
            for field, value in metadata.items()
        )
        rows = ",\n".join(f"        {json.dumps(row, ensure_ascii=False)}" for row in record["items"])
        blocks.append(f"    {json.dumps(key)}: {{\n{prefix},\n      \"items\": [\n{rows}\n      ]\n    }}")
    lines.extend([",\n".join(blocks), "  }", "}", ""])
    ITEMS.write_bytes("\n".join(lines).encode("utf-8"))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("titles", nargs="*", help="Title slugs to import. Defaults to available public schemas.")
    args = parser.parse_args()
    catalogue = json.loads(INDEX.read_text(encoding="utf-8"))["titles"]
    jobs = []
    for key in args.titles or catalogue:
        achievements = catalogue[key]["achievements"]
        if isinstance(achievements, dict) and "count" in achievements:
            app = STEAM_APP.match(achievements["list"])
            if key == REBIRTH or app:
                jobs.append((key, int(app[1]) if app else None, achievements["count"]))
    records = json.loads(ITEMS.read_text(encoding="utf-8"))["titles"] if ITEMS.exists() else {}
    imported = 0
    with ThreadPoolExecutor(max_workers=5) as workers:
        for key, record, error in workers.map(import_title, jobs):
            if error:
                print(f"{key}: {error}")
                continue
            records[key] = record
            imported += 1
    if imported:
        publish(records)
    print(f"Imported {imported}/{len(jobs)} title lists. Saved {len(records)} lists, "
          f"{sum(len(record['items']) for record in records.values()):,} named achievements.")


if __name__ == "__main__":
    main()
