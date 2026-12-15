"""Collect the official Dota 2 playable hero roster with resumable per-hero reads."""

import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
import time
from urllib.parse import urlencode
from urllib.request import Request, urlopen

from enrich_steam_titles import ROOT, read, write


BASE = "https://www.dota2.com/datafeed/"
ROSTER = ROOT / "library" / "steam_rosters" / "570.json"


def url(endpoint, **parameters):
    return BASE + endpoint + "?" + urlencode({"language": "english", **parameters})


def get_heroes(source):
    request = Request(source, headers={"User-Agent": "OreCatalogueResearch/1.0"})
    with urlopen(request, timeout=20) as response:
        return json.load(response)["result"]["data"]["heroes"]


def hero_record(official, roster_entry):
    if official["id"] != roster_entry["id"] or official["name"] != roster_entry["name"]:
        raise ValueError("Valve hero index and detail IDs do not agree")
    return {
        "id": official["id"],
        "key": official["name"],
        "name": official["name_loc"],
        "primary_attribute_code": official["primary_attr"],
        "role_levels_in_valve_order": official["role_levels"],
        "abilities": [
            {"id": ability["id"], "name": ability["name_loc"], "official_description": ability.get("desc_loc"),
             "innate": ability.get("ability_is_innate", False)}
            for field in ("abilities", "facet_abilities")
            for ability in official.get(field, [])
            if ability.get("name_loc")
        ],
        "source": url("herodata", hero_id=official["id"]),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True)
    args = parser.parse_args()
    args.run.mkdir(parents=True, exist_ok=True)
    source = url("herolist")
    roster = get_heroes(source)
    if not roster or len(roster) != len({row["id"] for row in roster}):
        raise ValueError("Valve returned a missing or duplicate hero index")
    complete = []
    unresolved = {}
    for hero in roster:
        cache = args.run / f'{hero["id"]}.json'
        try:
            if cache.is_file():
                record = read(cache)
                if record["key"] != hero["name"] or record["name"] != hero["name_loc"]:
                    raise ValueError("Cached hero identity changed")
            else:
                time.sleep(1.25)
                detail, = get_heroes(url("herodata", hero_id=hero["id"]))
                record = hero_record(detail, hero)
                write(cache, record)
            complete.append(record)
        except (OSError, ValueError, KeyError, TypeError) as exc:
            unresolved[str(hero["id"])] = str(exc)
        write(args.run / "progress.json", {"indexed": len(roster), "collected": len(complete), "unresolved": unresolved})
    ROSTER.parent.mkdir(parents=True, exist_ok=True)
    write(ROSTER, {"title": "Dota 2", "appid": "570", "scope": "Valve published hero roster and ability text",
                   "source": source, "checked_on": datetime.now(timezone.utc).date().isoformat(),
                   "indexed": len(roster), "heroes": complete, "unresolved": unresolved})
    print(f"Dota 2 official hero details: {len(complete)} / {len(roster)}; unresolved: {len(unresolved)}")


if __name__ == "__main__":
    main()
