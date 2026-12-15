"""Collect the official Siege operator index and character pages with per-operator checkpoints."""

import argparse
from datetime import datetime, timezone
from html import unescape
from pathlib import Path
import re
import time
from urllib.parse import urljoin
from urllib.request import Request, urlopen

from enrich_steam_titles import ROOT, read, write


SOURCE = "https://www.ubisoft.com/en-us/game/rainbow-six/siege/game-info/operators"
OUTPUT = ROOT / "library" / "steam_rosters" / "359550.json"
OPERATOR_LINK = re.compile(r'href="(/en-us/game/rainbow-six/siege/game-info/operators/[\w-]+)"')
ABILITY_GROUP = re.compile(
    r'Unique Ability</span></h2>\s*<div class="operator__loadout__category__items">(.+?)(?=</section>|'
    r'<h[23]\b|operator__biography|operator__loadout__category__title)', re.I | re.S
)
ABILITY_NAME = re.compile(r'class="operator__loadout__weapon"[^>]*>\s*<p>(.+?)</p>', re.S)
PLAYSTYLE = re.compile(r'UNIQUE ABILITIES AND PLAYSTYLE</h2>\s*(.+?)(?=</div>|<h2)', re.I | re.S)


def text(markup):
    return " ".join(unescape(re.sub(r"<[^>]+>", " ", markup)).split())


def request(source):
    req = Request(source, headers={"User-Agent": "Mozilla/5.0"})
    with urlopen(req, timeout=20) as response:
        return response.read().decode("utf-8", errors="replace")


def operator_record(page, source):
    name = re.search(r"<h1\b[^>]*>(.*?)</h1>", page, re.S)
    role = re.search(r'class="operator__header__side__detail (attacker|defender)"', page)
    ability = ABILITY_GROUP.search(page)
    description = PLAYSTYLE.search(page)
    if not name or not role or not description:
        raise ValueError("Publisher page is missing operator identity, side, or playstyle")
    key = source.rsplit("/", 1)[-1]
    abilities = list(dict.fromkeys(text(item) for item in ABILITY_NAME.findall(ability[1]))) if ability else []
    if not abilities and key in {"sentry", "striker"}:
        # Ubisoft documents these two as recruits with two secondary gadgets
        # in place of an operator-specific gadget.
        abilities = ["Choose two different secondary gadgets"]
    if not abilities:
        raise ValueError("Publisher page is missing a distinct gadget name")
    return {
        "id": key,
        "name": text(name[1]),
        "side": role[1],
        "abilities": [{"name": item} for item in abilities],
        "official_playstyle": text(description[1]),
        "source": source,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True)
    parser.add_argument("--index", type=Path)
    args = parser.parse_args()
    args.run.mkdir(parents=True, exist_ok=True)
    page = args.index.read_text(encoding="utf-8") if args.index else request(SOURCE)
    links = list(dict.fromkeys(OPERATOR_LINK.findall(page)))
    if not links:
        raise ValueError("No operator links found on the Ubisoft index")
    results = []
    unresolved = {}
    missing_portal = {}
    for link in links:
        source = urljoin(SOURCE, link)
        key = link.rsplit("/", 1)[-1]
        cache = args.run / f"{key}.json"
        try:
            if cache.is_file():
                record = read(cache)
            else:
                time.sleep(1.25)
                record = operator_record(request(source), source)
                write(cache, record)
            results.append(record)
        except (OSError, ValueError, KeyError) as exc:
            unresolved[key] = str(exc)
            missing_portal[key] = source
        write(args.run / "progress.json", {"indexed": len(links), "collected": len(results), "unresolved": unresolved})
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    write(OUTPUT, {
        "title": "Tom Clancy's Rainbow Six Siege", "appid": "359550",
        "scope": "Ubisoft's published Y11S4 Operator index and English gadget profiles",
        "source": SOURCE, "checked_on": datetime.now(timezone.utc).date().isoformat(),
        "indexed": len(links), "heroes": results, "unresolved": unresolved, "unresolved_sources": missing_portal,
    })
    print(f"Siege operator pages: {len(results)} / {len(links)}; unresolved: {len(unresolved)}")


if __name__ == "__main__":
    main()
