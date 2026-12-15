"""List each named title's mechanics, parameter evidence, and saved overlay selections."""
import argparse
from collections import Counter
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LIB = ROOT / "library"


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


REVIEWED_ALIASES = {
    "camera-view-toggle": "camera-view-toggle",
    "camera-first-third-toggle": "camera-view-toggle",
    "air-control": "air-control",
    "hud-timer": "timer-hud",
    "timer-hud": "timer-hud",
    "achievements-list": "achievements-list",
    "jump": "jumping",
    "run": "ground-running",
    "currency": "currency",
    "hud-currency-counter": "hud-currency-counter",
    "ammo-clip-reload": "ammo-clip-reload",
    "ammo-magazine-reload": "ammo-clip-reload",
    "ammo-infinite-primary": "ammo-unlimited",
    "pistol-unlimited-ammo": "ammo-unlimited",
    "sidearm-infinite-ammo": "ammo-unlimited",
    "reload-manual": "ammo-clip-reload",
    "enemy-contact-damage": "contact-damage",
    "damage-on-contact": "contact-damage",
    "reload-fast-timed": "reload-timing",
    "reload-active-timing": "reload-timing",
    "reload-perfect-timing": "reload-timing",
    "crossbow-reload": "ammo-clip-reload",
    "boss-health-bar": "boss-health-bar",
    "boss-arena-lock": "boss-arena-lock",
    "boss-arena-locked": "boss-arena-lock",
    "hud-boss-health-bar": "boss-health-bar",
    "quest-log": "quest-log",
    "cutscene-skip": "cutscene-skip",
    "ladder-climb": "ladder-climb",
    "jump-double": "double-jump",
}


RESULT_PROFILE_TITLES = {
    "dance_dance_revolution", "dynasty_warriors_2", "pro_evolution_soccer_6", "ridge_racer",
    "sonic_unleashed", "soulcalibur", "star_fox_64", "starcraft", "starsiege_tribes", "steep",
    "tom_clancy_s_the_division", "trackmania_nations_forever",
}

MENU_RESULT_PROFILE_TITLES = {
    "midnight_club_street_racing", "nba_jam", "nba_street", "need_for_speed_most_wanted", "osu", "overwatch",
}

RANGED_ENEMY_IDS = {"enemy-ranged-keep-distance", "enemy-ranged-shooter"}
RANGED_VARIANT_TITLES = {
    "elden_ring", "zone_of_the_enders", "deus_ex", "sly_cooper_and_the_thievius_raccoonus",
    "smash_tv", "space_invaders", "spelunky", "star_fox_64", "streets_of_rage_2",
    "subnautica", "super_mario_64", "super_mario_galaxy", "super_metroid",
}

FIXED_PRICE_SHOP_TITLES = {
    "cuphead", "dead_rising_2_case_zero", "elden_ring", "pokemon_red_and_blue", "saints_row",
}

PERIODIC_AUTOSAVE_TITLES = {
    "cyberpunk_2077", "euro_truck_simulator_2", "farming_simulator_22", "frostpunk",
    "minecraft", "satisfactory", "the_witness", "wild_hearts",
}


def resolve_catalogue_id(atom, catalogue, slug):
    reviewed = REVIEWED_ALIASES.get(atom["id"])
    if atom["id"] == "lift-call-ride" and slug in {"dark_souls", "elden_ring"}:
        reviewed = "moving-platforms"
    if slug == "into_the_breach" and atom["id"] in {"board-8x8", "move-then-act", "turn-limit-battle", "move-path-blockers", "emerge-tiles-telegraph", "push-one-tile", "terrain-mountain-block", "status-fire-burn", "status-acid-double", "status-smoke-cancel",
        "status-shield", "status-frozen", "status-web-hold", "unit-health-small", "mission-objectives-bonus",
        "reputation-reward", "shop-after-island", "weapon-upgrade-power", "pilot-xp-levels", "unit-disabled-not-dead", "pilot-carry-time-travel", "player-phase-any-order",
    }:
        reviewed = atom["id"]
    if slug == "into_the_breach" and atom["id"] == "weapon-slots-two":
        reviewed = "grid-weapon-slots"
    if slug == "into_the_breach" and atom["id"] == "status-armour":
        reviewed = "status-armour"
    if atom["id"] == "scoreboard-hud" and slug == "nba_2k11":
        reviewed = "sport-scoreboard-hud"
    if atom["id"] == "results-screen" and slug in RESULT_PROFILE_TITLES:
        reviewed = "results-screen"
    if atom["id"] == "menu-results-screen" and slug in MENU_RESULT_PROFILE_TITLES:
        reviewed = "results-screen"
    if atom["id"] in RANGED_ENEMY_IDS and slug not in RANGED_VARIANT_TITLES:
        reviewed = atom["id"]
    if atom["id"] == "shop-buy-with-currency" and slug in FIXED_PRICE_SHOP_TITLES:
        reviewed = "shops"
    if atom["id"] in {"autosave", "save-autosave"} and slug in PERIODIC_AUTOSAVE_TITLES:
        reviewed = "periodic-autosave"
    if (slug, atom["id"]) in {
        ("grand_theft_auto_v", "autosave-on-mission-pass"),
        ("monster_hunter_world", "save-autosave"),
        ("saints_row", "autosave"),
    }:
        reviewed = "milestone-autosave"
    if slug == "factorio" and atom["id"] == "autosave":
        reviewed = "rotating-autosave"
    if slug == "valheim" and atom["id"] == "autosave-timer":
        reviewed = "periodic-autosave"
    if slug == "stranded_deep" and atom["id"] == "no-autosave":
        reviewed = "manual-save-only"
    for ident, source in ((reviewed, "reviewed mapping"),
                          (atom.get("existing_id"), "breakdown"),
                          (atom["id"], "exact ID")):
        if ident in catalogue:
            return ident, source
    return None, None


def load_implementation_evidence():
    evidence = {}
    for path in sorted((LIB / "mechanic_needs/asbuilt").glob("*.json")):
        unit = read(path)
        for atom in unit["atoms"]:
            evidence.setdefault(atom["id"], []).append({
                "file": unit["file"],
                "record_keys": atom.get("record_keys", []),
                "modes": atom.get("modes", {}),
                "checked_by": atom.get("checked_by", []),
            })
    return evidence


def needs_for(slug, title):
    path = LIB / "mechanic_needs/games" / (slug + ".json")
    if path.is_file():
        return "per-game breakdown", read(path)["atoms"]
    return "title tags", [{"id": name, "existing_id": name} for name in title.get("mechanics", [])]


def title_report(slug, title, games, catalogue, rollout, implementation):
    keys = list(dict.fromkeys([*title.get("keys", []), slug.replace("_", " ")]))
    prompt = next((key for key in keys if key in games), None)
    starter = rollout.get("scenarios", {}).get(slug)
    game = games.get(prompt) or starter or {}
    pending = rollout.get("pending", {}).get(slug, {})
    native = set(rollout.get("native", {}).get(slug, []))
    overlays = {choice["id"]: choice for choice in game.get("mechanic_overlays", [])}
    source, atoms = needs_for(slug, title)
    mechanics = []
    for atom in atoms:
        name = atom["id"]
        mapped, mapping_source = resolve_catalogue_id(atom, catalogue, slug)
        evidence = [entry for ident in dict.fromkeys((name, mapped)) for entry in implementation.get(ident, [])]
        choice = overlays.get(mapped)
        if choice:
            state = "overlay enabled" if choice.get("enabled", True) else "overlay disabled"
        elif mapped in native:
            state = "engine-provided"
        elif mapped in pending:
            state = pending[mapped]
        elif not mapped:
            state = "implementation evidence needs attachment" if evidence else "needs mapping"
        elif not game:
            state = "needs saved scenario"
        else:
            state = "needs attachment review"
        mechanics.append({
            "id": name, "catalogue_id": mapped, "mapping_source": mapping_source, "state": state,
            "implementation_evidence": evidence,
            "group": atom.get("group"), "player_input": atom.get("input"),
            "ai_uses": atom.get("ai_uses"), "parameters": atom.get("numbers", {}),
            "purpose": atom.get("what"), "needs": atom.get("needs", []),
            "preset_names": list(catalogue.get(mapped, {}).get("record", {})),
        })
    return {
        "title": slug, "keys": keys, "saved_prompt": prompt,
        "starter_prompt": starter["prompt"] if starter and not prompt else None,
        "source": source, "overlays": list(overlays.values()), "mechanics": mechanics,
    }


TARGET_STATES = {"needs mapping", "implementation evidence needs attachment"}


def requirement_keys(mechanics):
    seen = Counter()
    for row in mechanics:
        name = row["id"]
        seen[name] += 1
        yield name, seen[name]


def load_baseline(path, titles):
    result = {}
    with path.open(encoding="utf-8") as source:
        for line in source:
            title = json.loads(line)
            if title["title"] not in titles:
                continue
            mechanics = title["mechanics"]
            for key, row in zip(requirement_keys(mechanics), mechanics):
                if row["state"] in TARGET_STATES:
                    result[(title["title"], *key)] = row["state"]
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, required=True, help="directory for summary and per-title JSONL")
    parser.add_argument("--title", action="append", help="optional title slug, repeat to select multiple titles")
    parser.add_argument("--baseline", type=Path, help="track unresolved rows from a previous titles.jsonl")
    args = parser.parse_args()
    titles = read(LIB / "titles.json")["titles"]
    games = read(LIB / "prompts.json")["game"]
    catalogue = {m["id"]: m for m in read(LIB / "mechanics.json")["mechanics"]}
    implementation = load_implementation_evidence()
    rollout_path = LIB / "catalog/scenario_fixtures.json"
    rollout = read(rollout_path) if rollout_path.is_file() else {}
    unknown = set(args.title or ()) - titles.keys()
    if unknown:
        parser.error("unknown titles: " + ", ".join(sorted(unknown)))

    args.out.mkdir(parents=True, exist_ok=True)
    counts = Counter()
    baseline = load_baseline(args.baseline, set(args.title or titles)) if args.baseline else {}
    progress = {state: Counter() for state in sorted(TARGET_STATES)}
    with (args.out / "titles.jsonl").open("w", encoding="utf-8") as details:
        for slug in args.title or titles:
            report = title_report(slug, titles[slug], games, catalogue, rollout, implementation)
            counts.update({
                "titles": 1, report["source"]: 1,
                "titles with a saved scenario": int(report["saved_prompt"] is not None),
                "titles with a starter scenario": int(report["starter_prompt"] is not None),
                "titles with overlays": int(bool(report["overlays"])),
                "requirements": len(report["mechanics"]),
            })
            for key, row in zip(requirement_keys(report["mechanics"]), report["mechanics"]):
                counts[row["state"]] += 1
                previous = baseline.pop((slug, *key), None)
                if previous:
                    row["baseline_state"] = previous
                    progress[previous][row["state"]] += 1
            details.write(json.dumps(report, ensure_ascii=False) + "\n")
    summary = dict(counts)
    if args.baseline:
        for previous in baseline.values():
            progress[previous]["missing from current audit"] += 1
        summary["baseline progress"] = {state: dict(rows) for state, rows in progress.items()}
    (args.out / "summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(summary, indent=2))


if __name__ == "__main__":
    main()
