"""Collect published Apex class lists and current Legend abilities."""

import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
import re
import time

from enrich_steam_titles import ROOT, read, write
from import_siege_roster import request, text

SOURCE = "https://www.ea.com/games/apex-legends/apex-legends/characters-hub"
OUTPUT = ROOT / "library" / "steam_rosters" / "1172470.json"
CLASSES = ("assault", "controller", "recon", "skirmisher", "support")
LINK = re.compile(r'/games/apex-legends/apex-legends/characters-hub/([a-z0-9-]+)')
PROPERTIES = re.compile(r'"properties":\s*(\[\s*\{)')
NAME = re.compile(r"<title\b[^>]*>(.*?)</title>", re.S)
DESCRIPTION = re.compile(r"^(tactical|passive|ultimate) ability:\s*", re.I)


def legend_record(page, source, role):
    title = NAME.search(page)
    if not title:
        raise ValueError("EA page has no Legend title")
    name = re.split(r"\s+(?:�|–|—|\||-)\s+", text(title[1]), maxsplit=1)[0]
    for match in PROPERTIES.finditer(page):
        try:
            options, _ = json.JSONDecoder().raw_decode(page, match.start(1))
        except ValueError:
            continue
        abilities = []
        for item in options:
            official = item.get("description") or ""
            tag = DESCRIPTION.match(official)
            if tag and item.get("name"):
                abilities.append({"name": item["name"], "kind": tag[1].lower(),
                                  "official_description": official[tag.end():].strip()})
        if {item["kind"] for item in abilities} == {"passive", "tactical", "ultimate"}:
            return {"id": source.rsplit("/", 1)[-1], "name": name, "class": role, "abilities": abilities, "source": source}
    raise ValueError("EA page has no complete passive, tactical and ultimate set")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True)
    parser.add_argument("--class-pages", type=Path, required=True)
    args = parser.parse_args()
    args.run.mkdir(parents=True, exist_ok=True)
    roster = {}
    for role in CLASSES:
        page = (args.class_pages / f"apex-{role}-hub.html").read_text(encoding="utf-8")
        links = {item for item in LINK.findall(page.split("<footer", 1)[0]) if not item.endswith("-hub")}
        if not links or links.intersection(roster):
            raise ValueError(f"EA class index is missing or ambiguous for {role}")
        roster.update({slug: role for slug in sorted(links)})
    records = []
    unresolved = {}
    for slug, role in roster.items():
        cache = args.run / f"{slug}.json"
        source = f"{SOURCE}/{slug}"
        try:
            if cache.is_file():
                record = read(cache)
                if record["class"] != role:
                    raise ValueError("EA class index differs from the saved class")
            else:
                time.sleep(1.25)
                record = legend_record(request(source), source, role)
                write(cache, record)
            records.append(record)
        except (OSError, ValueError, KeyError, TypeError) as exc:
            unresolved[slug] = str(exc)
        write(args.run / "progress.json", {"indexed": len(roster), "collected": len(records), "unresolved": unresolved})
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    write(OUTPUT, {
        "title": "Apex Legends", "appid": "1172470", "scope": "EA English class pages and Legend ability profiles",
        "source": SOURCE, "checked_on": datetime.now(timezone.utc).date().isoformat(),
        "indexed": len(roster), "heroes": records, "unresolved": unresolved,
    })
    print(f"Apex Legend profiles: {len(records)} / {len(roster)}; unresolved: {len(unresolved)}")


if __name__ == "__main__":
    main()
