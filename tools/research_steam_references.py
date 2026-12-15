"""Collect source evidence for missing Steam reference fields in review-count order."""

import argparse
from datetime import datetime, timezone
from html.parser import HTMLParser
import json
import math
from pathlib import Path
import re
import subprocess
import sys
import time
from urllib.error import HTTPError, URLError
from urllib.parse import urlencode
from urllib.request import Request, urlopen

from enrich_steam_titles import OUTPUT, read, write
from import_source_achievements import SCRIPT, find_steam_schema


COUNT_CLAIM = re.compile(
    r"\b(?:over |up to |at least |more than )?\d[\d,]*\s+(?:different |playable |unique )?"
    r"(?:levels|chapters|maps|missions|campaigns|bosses|characters|heroes|class(?:es)?|hours|players)\b",
    re.I,
)
GUIDES_URL = re.compile(r"https://steamcommunity\.com/sharedfiles/filedetails/\?id=\d+")
MIN_REQUEST_INTERVAL = 2.5


class TextAndLinks(HTMLParser):
    def __init__(self):
        super().__init__()
        self.text = []
        self.guides = []

    def handle_data(self, data):
        self.text.append(data)

    def handle_starttag(self, tag, attrs):
        value = dict(attrs).get("href")
        if tag == "a" and value:
            match = GUIDES_URL.match(value)
            if match and match[0] not in self.guides:
                self.guides.append(match[0])


class ResearchWindowClosed(Exception):
    pass


class Research:
    def __init__(self, deadline):
        self.deadline = deadline
        self.last_request = {}

    def get(self, url):
        host = url.split("/")[2]
        for attempt in range(3):
            delay = self.last_request.get(host, 0) + MIN_REQUEST_INTERVAL - time.monotonic()
            if delay > 0:
                time.sleep(delay)
            seconds_left = self.deadline - time.time()
            if seconds_left <= 0:
                raise ResearchWindowClosed
            self.last_request[host] = time.monotonic()
            try:
                request = Request(url, headers={"User-Agent": "OreCatalogueResearch/1.0"})
                with urlopen(request, timeout=min(15, seconds_left)) as response:
                    return response.read().decode("utf-8")
            except HTTPError as exc:
                if exc.code not in {429, 500, 502, 503, 504} or attempt == 2:
                    raise
                wait = exc.headers.get("Retry-After", "")
                delay = int(wait) if wait.isdecimal() else 15 * (attempt + 1)
                if time.time() + delay >= self.deadline:
                    raise ResearchWindowClosed from exc
                time.sleep(delay)
            except (URLError, TimeoutError):
                if attempt == 2:
                    raise
        raise AssertionError("Unreachable")


def store_evidence(research, appid):
    url = "https://store.steampowered.com/api/appdetails?" + urlencode({
        "appids": appid, "cc": "au", "l": "english",
    })
    reply = json.loads(research.get(url)).get(appid, {})
    if not reply.get("success"):
        return {"source": url, "status": "unavailable"}
    data = reply["data"]
    markup = TextAndLinks()
    markup.feed(data.get("about_the_game") or data.get("short_description") or "")
    matches = list(dict.fromkeys(COUNT_CLAIM.findall(" ".join(markup.text))))
    excerpts = []
    words_left = 25
    for phrase in matches:
        length = len(phrase.split())
        if length <= words_left:
            excerpts.append(phrase)
            words_left -= length
    return {
        "source": url,
        "status": "checked",
        "achievement_count": data.get("achievements", {}).get("total"),
        "player_modes": [row["description"] for row in data.get("categories", [])],
        "numeric_claims_to_verify": excerpts,
    }


def achievement_evidence(research, appid):
    url = f"https://steamcommunity.com/achievements/{appid}"
    for script in SCRIPT.findall(research.get(url)):
        if r'\"internal_key\"' not in script:
            continue
        schema = find_steam_schema(json.loads(script), int(appid))
        if not schema:
            continue
        groups = []
        hidden = []
        items = []
        for group in schema["groups"]:
            if group["archived"] or not group["ispublic"]:
                continue
            ids = [item["api_name"] for item in group["achievements"] if not item["archived"]]
            groups.append({"dlc_appid": group.get("dlc_appid"), "name": group.get("name"), "achievement_ids": ids})
            for item in group["achievements"]:
                if item["archived"]:
                    continue
                identity = {"id": item["api_name"], "name": item["name"],
                            "has_public_description": bool(item.get("description"))}
                is_hidden = bool(item.get("hidden"))
                items.append({**identity, "hidden": is_hidden, "dlc_appid": group.get("dlc_appid"),
                              "platform_description": item.get("description") or None})
                if is_hidden:
                    hidden.append(identity)
        return {"source": url, "status": "checked", "groups": groups, "hidden": hidden, "inventory_version": 2,
                "items": items, "count": len({item["id"] for item in items})}
    return {"source": url, "status": "no_public_schema"}


def guide_evidence(research, appid):
    url = f"https://steamcommunity.com/app/{appid}/guides/?browsefilter=toprated&requiredtags[]=english"
    page = TextAndLinks()
    page.feed(research.get(url))
    return {"source": url, "status": "checked", "guide_links_to_verify": page.guides[:10]}


def timestamp():
    return datetime.now(timezone.utc).isoformat()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--until", help="ISO 8601 UTC deadline. Omit to run the queue to exhaustion.")
    parser.add_argument("--run", required=True, type=Path, help="Research output directory")
    parser.add_argument("--all-titles", action="store_true", help="Include indexed titles that already have an Ore plan")
    parser.add_argument("--after-progress", type=Path, help="Wait for an earlier collector before reading the shared evidence")
    parser.add_argument("--progress-name", default="progress.json")
    parser.add_argument("--refresh-audit", action="store_true", help="Reconcile field coverage after completed batches")
    args = parser.parse_args()
    deadline = datetime.fromisoformat(args.until) if args.until else None
    if deadline and deadline.tzinfo is None:
        parser.error("--until requires a time zone")
    research = Research(deadline.timestamp() if deadline else math.inf)
    args.run.mkdir(parents=True, exist_ok=True)
    records = args.run / "evidence"
    records.mkdir(exist_ok=True)
    games = read(OUTPUT)["apps"]
    queue = sorted(
        ((appid, row) for appid, row in games.items() if args.all_titles or row["unverified_planning_fields"]),
        key=lambda entry: (-entry[1]["reviews"], int(entry[0])),
    )
    progress = {"started_at": timestamp(), "deadline": deadline.isoformat() if deadline else None, "status": "running",
                "ranked_titles": len(queue), "checked": 0}
    status_file = args.run / args.progress_name
    def refresh_audit():
        if args.refresh_audit:
            subprocess.run([sys.executable, "-B", str(Path(__file__).with_name("audit_steam_references.py")),
                            "--run", str(args.run)], check=True)

    if args.after_progress:
        if args.after_progress.resolve() == status_file.resolve():
            parser.error("--after-progress must differ from the new progress file")
        last_audit = -250
        while read(args.after_progress)["status"] in ("running", "retrying_source_errors"):
            inherited = read(args.after_progress)
            write(status_file, {**progress, "status": "waiting_for_existing_collector",
                                "already_collected": inherited["checked"], "updated_at": timestamp()})
            if inherited["checked"] - last_audit >= 250:
                refresh_audit()
                last_audit = inherited["checked"]
            time.sleep(30)
    write(status_file, progress)
    try:
        for rank, (appid, row) in enumerate(queue, 1):
            if time.time() >= research.deadline:
                raise ResearchWindowClosed
            dest = records / f"{appid}.json"
            if dest.is_file():
                evidence = read(dest)
                achievements = evidence["sources"].get("achievements", {})
                if args.all_titles and (
                    not achievements or achievements.get("status") == "checked" and achievements.get("inventory_version") != 2
                ):
                    # Older records omitted the per-goal inventory and sometimes hidden flags.
                    # Preserve its evidence if Steam's schema is temporarily unavailable.
                    try:
                        update = achievement_evidence(research, appid)
                        if update["status"] == "checked" or not achievements:
                            evidence["sources"]["achievements"] = update
                        else:
                            achievements["hidden_flag_lookup"] = update["status"]
                    except (OSError, ValueError, KeyError) as exc:
                        source = evidence["sources"].setdefault("achievements", {"status": "error"})
                        source["hidden_flag_lookup_error"] = str(exc)
                    write(dest, evidence)
                progress.update(checked=rank, last_appid=appid, last_title=row["name"], updated_at=timestamp())
                if rank % 250 == 0:
                    write(status_file, progress)
                    refresh_audit()
                continue
            fields = row["unverified_planning_fields"]
            partial = records / f"{appid}.partial.json"
            evidence = read(partial) if partial.is_file() else {"appid": appid, "title": row["name"], "sources": {}}
            evidence.update(rank=rank, reviews=row["reviews"], open_planning_fields=fields, checked_at=timestamp())
            operations = [("store", store_evidence), ("guides", guide_evidence)]
            if args.all_titles or ("achievement_plan" in fields and "steam_achievements" in row):
                operations.insert(1, ("achievements", achievement_evidence))
            try:
                for key, operation in operations:
                    if evidence["sources"].get(key, {}).get("status") not in (None, "error"):
                        continue
                    try:
                        evidence["sources"][key] = operation(research, appid)
                    except (OSError, ValueError, KeyError) as exc:
                        evidence["sources"][key] = {"status": "error", "reason": str(exc)}
            except ResearchWindowClosed:
                write(partial, evidence)
                raise
            write(dest, evidence)
            progress.update(checked=rank, last_appid=appid, last_title=row["name"], updated_at=timestamp())
            write(status_file, progress)
            if rank % 250 == 0:
                refresh_audit()
        progress["status"] = "retrying_source_errors"
        write(status_file, progress)
        for appid, _ in queue:
            dest = records / f"{appid}.json"
            evidence = read(dest)
            for key, operation in (("store", store_evidence), ("guides", guide_evidence), ("achievements", achievement_evidence)):
                source = evidence["sources"].get(key, {})
                if source.get("status") != "error" and "hidden_flag_lookup_error" not in source:
                    continue
                try:
                    update = operation(research, appid)
                    if source.get("status") == "checked" and update["status"] != "checked":
                        source["hidden_flag_lookup"] = update["status"]
                    else:
                        evidence["sources"][key] = update
                except (OSError, ValueError, KeyError) as exc:
                    source["retry_error"] = str(exc)
                write(dest, evidence)
        progress["status"] = "queue_exhausted"
        refresh_audit()
    except ResearchWindowClosed:
        progress["status"] = "window_closed"
    except BaseException:
        progress["status"] = "interrupted"
        raise
    finally:
        progress["updated_at"] = timestamp()
        write(status_file, progress)


if __name__ == "__main__":
    main()
