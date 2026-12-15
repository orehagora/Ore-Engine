"""Group every audited requirement by reusable engine capability."""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import re


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_AUDIT = ROOT / "engine/run/codex-title-attachments-review/titles.jsonl"
BASELINE_STATES = {"needs mapping", "implementation evidence needs attachment"}

# These are work queues, not assertions that every requirement in a queue is equivalent.
# The shared contract and candidate owners say where to start a runtime review.
FAMILIES = {
    "Actor movement": ("movement interaction", "Movement intent → collision-aware displacement and contacts.",
                       "game.cpp, platformer.cpp, units/ground_move.h, units/air_control.h, side.cpp"),
    "Input and camera": ("camera", "Named actions, direction mapping, camera constraints, and feedback.",
                         "game.cpp, orbit.cpp, side.cpp, camera_views.h"),
    "World and terrain": ("world level-pieces hazards", "Spatial surfaces, interactive pieces, hazards, and navigation links.",
                           "pieces.cpp, traverse.cpp, worldgen.cpp, map.cpp"),
    "Actor AI and orders": ("enemies allies npcs stealth", "Actor perception, target choice, movement orders, and response.",
                            "combat.cpp, bots.cpp, squad.cpp, rts.cpp, stealth.cpp"),
    "Boss encounters": ("bosses", "Encounter lifecycle, phase transitions, attack patterns, and completion.",
                        "boss.cpp, waves.cpp, triggers.cpp"),
    "Combat and abilities": ("weapons abilities combat-melee combat-ranged damage health status",
                             "Ability intent → targets → hit → effects, damage, or defeat.",
                             "abilities.cpp, effects.cpp, guns.cpp, melee.cpp, combat.cpp"),
    "Vehicles and flight": ("vehicles", "Mount or seat ownership, vehicle inputs, forces, and telemetry.",
                            "vehicle.cpp, flight.cpp, race.cpp"),
    "Rounds and simulation": ("match-rules time", "Start, clock, phase, scoring boundary, finish, and reset.",
                              "match.cpp, battle.cpp, sport.cpp, versus.cpp, clock.cpp"),
    "HUD and presentation": ("ui-hud ui-menus audio-feedback", "Read runtime state and render or announce it.",
                             "hud.cpp, ui_kit.cpp, units/sound_feedback.h"),
    "Progression and results": ("progression scoring meta unlockables", "Record completed objectives, rewards, unlocks, and run results.",
                                "progress.cpp, achievements.cpp, ui_kit.cpp"),
    "Economy and production": ("economy building crafting farming", "Resource costs, transactions, production, and ownership.",
                               "economy.cpp, build.cpp, factory.cpp, rts.cpp"),
    "Inventory and pickups": ("inventory pickups", "Acquire, store, equip, consume, or drop items.",
                              "pack.cpp, loot.cpp"),
    "Objectives and narrative": ("quests dialogue", "Conditions, dialogue branches, objectives, and event effects.",
                                 "quest.cpp, talk.cpp, triggers.cpp"),
    "Persistence": ("save", "Save triggers, slot selection, durable state, and restoration.",
                    "progress.cpp, game.cpp"),
    "Puzzles, boards, and cards": ("puzzles cards", "Legal actions on authored boards, grids, hands, or decks.",
                                   "gridboard.cpp, cards.cpp, deckrun.cpp, abilities.cpp"),
    "Timing and rhythm": ("rhythm", "Timed input windows, judgment, scoring, and chart results.",
                          "rhythm.cpp, ui_kit.cpp"),
}
GROUP_FAMILY = {group: family for family, (groups, _, _) in FAMILIES.items() for group in groups.split()}

# Read in order. Restrict ambiguous terms to the source groups where they describe the
# capability itself. The full requirement stays in the output even where a batch is broad.
BATCHES = [
    ("Actor movement", "Ground locomotion and plane constraints", "movement",
     r"walk|run|sprint|jog|accelerat|momentum|skid|strafe|crouch|crawl|side.scroll|plane.lock|ground.mov"),
    ("Actor movement", "Jumping, gravity, and air steering", "movement",
     r"jump|air.control|air.steer|fall.gravity|coyote|landing|gravity"),
    ("Actor movement", "Climb, ledge, and traversal contacts", "movement interaction",
     r"ladder|climb|mantle|ledge|vault|grapple|swing|rope|wall.slide|wall.run"),
    ("Actor movement", "Water and special locomotion", "movement",
     r"swim|dive|float|glide|fly|dash|dodge|slide|roll|teleport|boost"),
    ("Actor movement", "Ground locomotion and plane constraints", "camera world",
     r"side.scroll|plane.lock|side.view.mode"),
    ("Input and camera", "Action mapping and control scope", "camera movement ui-menus interaction",
     r"remap|rebind|input|control.scheme|touch.control|mouse.control|camera.relative|analog.aim"),
    ("Input and camera", "Camera view, follow, and framing", "camera",
     r"follow|orbit|zoom|view|camera|perspective|framing|shake"),
    ("World and terrain", "Moving surfaces and traversal geometry", "world level-pieces hazards movement",
     r"(mov|ris|rotat|fall|ride|loop|swing).*(plat|lift)|(plat|lift).*(mov|ris|rotat|fall|ride|loop|swing)|elevator"),
    ("World and terrain", "Doors, switches, and interactive props", "world level-pieces interaction puzzles",
     r"door|switch|lever|plate|pressure|breakable|destructible"),
    ("World and terrain", "Hazards and terrain reactions", "world level-pieces hazards",
     r"terrain|pit|hazard|lava|spike|water|flood|fall|ice|trap"),
    ("World and terrain", "World topology, discovery, and routes", "world level-pieces",
     r"room|region|dungeon|world|level|map|secret|portal|load|route|spawn"),
    ("Actor AI and orders", "Actor commands, team control, and navigation", "enemies allies npcs movement interaction",
     r"order|select.unit|multi.select|unit.command|click.to.move|point.and.click|pathfind|squad|formation|waypoint"),
    ("Actor AI and orders", "Perception, aggro, and stealth", "enemies allies npcs stealth",
     r"sight|los|vision|hear|noise|aggro|alert|suspici|patrol|chase|detect|stealth|cover|search"),
    ("Actor AI and orders", "Enemy locomotion and positioning", "enemies",
     r"rusher|fly|burrow|ambush|hover|climb|teleport|jump|dodge|retreat|flank|keep.distance"),
    ("Actor AI and orders", "Enemy attacks and defense behavior", "enemies",
     r"shoot|snip|melee|strike|projectile|attack|charge|lunge|turret|shield|block|weak"),
    ("Actor AI and orders", "Roster, waves, summons, and defeat reactions", "enemies allies npcs",
     r"wave|spawn|reinforce|summon|split|revive|death|defeat|companion|pet"),
    ("Boss encounters", "Boss phases and vulnerability", "bosses",
     r"phase|weak|armour|armor|stagger|enrage|shield|invuln"),
    ("Boss encounters", "Boss attacks, warnings, and arenas", "bosses",
     r"attack|telegraph|arena|projectile|slam|charge|shot|laser|hazard"),
    ("Combat and abilities", "Attack execution, hit detection, and targeting", "weapons abilities combat-melee combat-ranged damage",
     r"melee|projectile|hitscan|aim|target|reach|shot|shoot|combo|attack|parry|block|kick|throw|punch|grab"),
    ("Combat and abilities", "Weapon state, ammo, and cooldowns", "weapons abilities combat-ranged",
     r"reload|ammo|clip|magazine|recoil|heat|cooldown|fire.rate|charge|spread|weapon.swap"),
    ("Combat and abilities", "Effects, statuses, health, and defeat", "abilities damage health status",
     r"status|poison|burn|stun|freeze|slow|acid|armour|armor|shield|heal|health|hurt|damag|revive|defeat|dead|death|resurrect"),
    ("Vehicles and flight", "Handling, mounting, and vehicle forces", "vehicles",
     r"drive|steer|brake|throttle|drift|boost|gear|flight|takeoff|land|board|ride|handling"),
    ("Vehicles and flight", "Vehicle telemetry and instruments", "vehicles ui-hud",
     r"speedometer|airspeed|altimeter|tachometer|rev.meter|fuel.gauge|vehicle.speed"),
    ("Rounds and simulation", "Match structure, phases, and objectives", "match-rules time",
     r"round|overtime|phase|turn|set|match|win|lose|time.limit|countdown"),
    ("Rounds and simulation", "Pause, timers, and simulation rates", "match-rules time",
     r"pause|speed.control|speed.setting|fast.forward|slow.mo|clock|timer|time.scale"),
    ("HUD and presentation", "HUD values, markers, and notifications", "ui-hud",
     r"counter|hud|bar|meter|indicator|icon|marker|feed|display|readout|minimap"),
    ("HUD and presentation", "Menus, mode choice, and settings", "ui-menus",
     r"menu|select|option|setting|lobby|pause|difficulty|accessib"),
    ("HUD and presentation", "Audio, callouts, and impact feedback", "audio-feedback ui-hud",
     r"sound|audio|music|callout|announc|rumble|feedback|impact|flash"),
    ("Progression and results", "Results, score, grade, and leaderboards", "scoring progression ui-menus ui-hud meta",
     r"result|grade|leaderboard|high.score|rank|medal|score"),
    ("Progression and results", "Stage selection, routes, and unlocks", "progression meta ui-menus unlockables",
     r"level.select|stage.select|chapter|episode|campaign|unlock|ending|checkpoint"),
    ("Progression and results", "XP, upgrades, and achievements", "progression meta unlockables",
     r"experience|xp|level.up|upgrade|perk|achievement|skill"),
    ("Economy and production", "Currency, shops, and trade", "economy",
     r"currency|money|buy|sell|shop|market|trade|price|loan|reward"),
    ("Economy and production", "Gathering, building, and production", "economy building crafting farming",
     r"build|construct|farm|harvest|resource|gather|craft|train|produce|production|research"),
    ("Inventory and pickups", "Equipment slots, inventory, and loadouts", "inventory pickups weapons",
     r"slot|equip|inventory|loadout|stash|stack|carry"),
    ("Inventory and pickups", "Pickup, drops, and item use", "inventory pickups",
     r"pick.up|pickup|loot|drop|item|collect|use|consum"),
    ("Objectives and narrative", "Missions, checkpoints, and completion", "quests",
     r"mission|quest|task|objective|checkpoint|clear|complete|reward"),
    ("Objectives and narrative", "Dialogue, scripts, and cutscenes", "dialogue quests ui-menus",
     r"dialog|talk|conversation|choice|cutscene|skip|script"),
    ("Persistence", "Autosave triggers and checkpoints", "save",
     r"autosave|auto.save|checkpoint|milestone|periodic"),
    ("Persistence", "Save slots, resume, and durable progression", "save",
     r"save|load|resume|progress|persist|slot|profile"),
    ("Puzzles, boards, and cards", "Card hands, decks, and effects", "cards",
     r"card|deck|hand|draw|discard|shuffle|play"),
    ("Puzzles, boards, and cards", "Puzzle state, validation, and undo", "puzzles",
     r"board|grid|puzzle|move|undo|tile|match|solve"),
    ("Timing and rhythm", "Chart timing and judgment", "rhythm",
     r"beat|chart|rhythm|timing|judg|note"),
]
BATCH_RULES = [(family, batch, groups.split(), re.compile(pattern)) for family, batch, groups, pattern in BATCHES]

PURPOSE_RULES = [
    ("Actor AI and orders", "Perception, aggro, and stealth", "enemies allies npcs stealth",
     r"line of sight|detects? the player|wakes? .*chase|hears? .*noise|patrols? .*path|stays hidden"),
    ("Actor AI and orders", "Enemy locomotion and positioning", "enemies",
     r"pursues?|chases?|chaser|flies|keeps? .*distance|moves? toward|retreats?|teleports?|leaps? toward"),
    ("Actor AI and orders", "Enemy attacks and defense behavior", "enemies",
     r"shoots?|fires? .*projectile|throws? .*at|attacks? .*player|blocks? .*hit|reflects? .*shot|explodes? .*close"),
    ("Actor AI and orders", "Roster, waves, summons, and defeat reactions", "enemies allies npcs",
     r"appears? in waves|spawns? .*enemies|splits? into|reappears? after|calls? for help|companion stays"),
    ("Boss encounters", "Boss phases and vulnerability", "bosses",
     r"changes? phase|switches? .*pattern|health threshold|vulnerable|weak point|can only be hit"),
    ("Boss encounters", "Boss attacks, warnings, and arenas", "bosses",
     r"shoots?|throws?|spawns?|fires?|slam|charges?|explodes?|attack patterns?|floods? the arena"),
    ("Combat and abilities", "Attack execution, hit detection, and targeting", "weapons combat-melee combat-ranged abilities",
     r"hitbox|pick a target|aim at|moves? .*toward .*target|bounc.* from .*hit|pass(?:es)? through enemies|area of effect"),
    ("Combat and abilities", "Weapon state, ammo, and cooldowns", "weapons abilities combat-ranged",
     r"stamina refills|reload|rounds in the|consumes? ammo|cooldown|needs? time to charge"),
    ("Combat and abilities", "Effects, statuses, health, and defeat", "damage health status abilities",
     r"damage over time|hit points?|takes? damage|reduces? damage|heals?|temporary immunity|cannot act|drains? sanity"),
    ("Actor movement", "Ground locomotion and plane constraints", "movement",
     r"speed builds up|accelerates? .*direction|move left or right|motion along a plane|movement .*axis"),
    ("Actor movement", "Jumping, gravity, and air steering", "movement",
     r"in the air|ballistic arc|leaving the ground|stops falling|higher jump"),
    ("World and terrain", "Moving surfaces and traversal geometry", "world level-pieces movement hazards",
     r"carries? (?:the player|the avatar|whatever|what stands)|platforms? .*travel|lifts? .*moves? between"),
    ("World and terrain", "Doors, switches, and interactive props", "world level-pieces interaction puzzles",
     r"opens? .*door|presses? .*switch|put .*on .*plate|breaks? into pieces"),
    ("Inventory and pickups", "Pickup, drops, and item use", "inventory pickups",
     r"store items|picks? up|drop .*item|consume|adds? .*inventory"),
    ("Economy and production", "Gathering, building, and production", "economy building crafting farming",
     r"generates? .*resource|materials?|gather|production|harvest|buildings?|components?"),
    ("Objectives and narrative", "Dialogue, scripts, and cutscenes", "dialogue quests npcs",
     r"branching dialogue|talks? to|offers? .*dialogue|speaks? to|presents? .*evidence|conversation"),
    ("HUD and presentation", "HUD values, markers, and notifications", "ui-hud",
     r"shows? .*|displays? .*|marks? .*|warning|icon|indicator"),
    ("HUD and presentation", "Menus, mode choice, and settings", "ui-menus",
     r"select|choose|options?|screen|menu|mode"),
    ("Persistence", "Save slots, resume, and durable progression", "save",
     r"remembers?|saved|saving|continue|restores? .*progress|fresh run"),
]
PURPOSE_BATCH_RULES = [(family, batch, groups.split(), re.compile(pattern))
                       for family, batch, groups, pattern in PURPOSE_RULES]


def classify(requirement):
    group = requirement.get("group", "")
    keys = " ".join(str(requirement.get(key) or "").lower() for key in ("id", "catalogue_id"))
    if group in {"scoring", "progression", "ui-menus", "ui-hud", "meta"} and re.search(r"result|leaderboard|high.score", keys):
        return "Progression and results", "Results, score, grade, and leaderboards", "mechanic ID"
    if group in {"world", "level-pieces", "hazards", "movement"} and re.search(r"(mov|ris|rotat).*(plat|lift)|(plat|lift).*(mov|ris|rotat)|elevator", keys):
        return "World and terrain", "Moving surfaces and traversal geometry", "mechanic ID"
    for family, batch, groups, pattern in BATCH_RULES:
        if group in groups and pattern.search(keys):
            return family, batch, "mechanic ID"
    purpose = (requirement.get("purpose") or "").lower()
    for family, batch, groups, pattern in PURPOSE_BATCH_RULES:
        if group in groups and pattern.search(purpose):
            return family, batch, "behavior description"
    family = GROUP_FAMILY.get(group, "Unclassified")
    return family, f"{group or 'Unknown source group'} · review behavior", "source group"


def read_audit(path, include_configured=False):
    with path.open(encoding="utf-8") as source:
        for line in source:
            title = json.loads(line)
            seen = Counter()
            for requirement in title["mechanics"]:
                ident = requirement["id"]
                seen[ident] += 1
                if requirement.get("baseline_state") in BASELINE_STATES and (
                    include_configured or requirement["state"] != "overlay enabled"
                ):
                    yield title["title"], seen[ident], requirement


def group_requirements(path, titles):
    rows = []
    for title, occurrence, requirement in read_audit(path):
        family, batch, basis = classify(requirement)
        eq = requirement.get("catalogue_id")
        rows.append({
            "title": title, "occurrence": occurrence, "family": family, "batch": batch,
            "topology": titles.get(title, {}).get("archetype"),
            "catalogue_candidate": eq,
            "assignment_basis": basis,
            "needs_review": basis == "source group",
            "requirement": requirement,
        })
    return rows


def render(rows, audit_name, baseline_total, configured):
    families = defaultdict(list)
    batches = defaultdict(list)
    for row in rows:
        families[row["family"]].append(row)
        batches[row["family"], row["batch"]].append(row)
    lines = [
        "# Shared mechanic backlog", "",
        f"{len(rows):,} open requirements across {len({row['title'] for row in rows}):,} titles, "
        f"organized into {len(families)} engine families and {len(batches)} work batches.", "",
        f"The source audit is `{audit_name}`. The original cohort contains {baseline_total:,} requirements "
        f"and has {configured:,} configured rows. Grouping leaves every row’s audit status intact.", "",
        "Each batch is a queue for shared implementation. Compare its requirements before merging variants. "
        "Keep per-title parameters, ownership, dependencies, and checks in `requirements.jsonl`. "
        "An audit catalogue link identifies a possible runtime owner. Verify behavior in the runtime before changing a row’s status.", "",
        "## Reuse boundaries", "",
        "| Shared contract | Options and adapters | Separate behavior to verify |",
        "| --- | --- | --- |",
        "| Avatar movement resolves input, acceleration, gravity, and collisions | Unconstrained 3D movement, optional side plane, optional jump and air steering profiles | Platform-specific jumps, one-way surfaces, input directions, camera framing, and mandatory crossings |",
        "| Actors receive move, target, attack, and interact intents | One direct avatar, a party, a selected group, or many AI actors | RTS economy, construction, production, multi-selection, and objectives. Action-RPG loot, gear, and avatar interactions |",
        "| Action execution handles target selection, hit rules, damage, and status | Melee, hitscan, projectile, grid, and effect data | Strike geometry, collision rules, costs, friendly fire, and timing |",
        "| Results UI consumes a report from the active mode | Races, sports, rhythm charts, tactical battles, and strategy matches | Each mode must produce its own stats and take the player through its own finish and restart |",
        "| Save workflow accepts events and serializable state | Checkpoints, milestones, periodic saves, and manual slots | Verify exactly which state is written and restored for each trigger and mode |",
        "", "Super Mario Bros. and Super Mario 64 both have acceleration requirements. The former has a side-plane "
        "adapter and the latter has camera-relative controls. Diablo and StarCraft both use the top-down and combat "
        "infrastructure in their starters. StarCraft adds the cursor and RTS systems for selection, orders, and "
        "production. These are starting points for consolidation based on the current repository.",
        "", "Assignment evidence is kept per row. "
        + ", ".join(f"{count:,} by {basis}" for basis, count in
                    sorted(Counter(row["assignment_basis"] for row in rows).items()))
        + ". Rows grouped by source category alone are explicitly marked for behavior review.",
        "", "## Engine families", "",
        "| Family | Requirements | Titles | Batches | Behavior review |",
        "| --- | ---: | ---: | ---: | ---: |",
    ]
    for family, items in sorted(families.items(), key=lambda item: (-len(item[1]), item[0])):
        lines.append(f"| {family} | {len(items):,} | {len({r['title'] for r in items})} | "
                     f"{len({r['batch'] for r in items})} | {sum(r['needs_review'] for r in items):,} |")
    lines += ["", "## Work batches", ""]
    for family, items in sorted(families.items(), key=lambda item: (-len(item[1]), item[0])):
        _, contract, owners = FAMILIES.get(family, ("", "Review the source requirement.", "Unassigned"))
        lines += [f"### {family}", "", contract, "", f"Candidate engine files under `engine/game` include {owners}.", "",
                  "| Batch | Requirements | Titles | Most frequent IDs |", "| --- | ---: | ---: | --- |"]
        for batch in sorted({r["batch"] for r in items}, key=lambda b: (-len(batches[family, b]), b)):
            entries = batches[family, batch]
            common = Counter(r["requirement"]["id"] for r in entries)
            examples = ", ".join(f"`{ident}` ({count})" for ident, count in sorted(common.items(), key=lambda p: (-p[1], p[0]))[:3])
            lines.append(f"| {batch} | {len(entries):,} | {len({r['title'] for r in entries})} | {examples} |")
        lines.append("")
    lines += ["## Completion rule", "",
              "For a batch, verify its common contract in a focused runtime test. For each title, "
              "verify the actual adapter, parameters, human and AI paths where applicable, and the enabled and disabled behavior. "
              "Only then change that requirement’s audit state.", ""]
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--audit", type=Path, default=DEFAULT_AUDIT, help="current titles.jsonl with baseline states")
    parser.add_argument("--out", type=Path, default=DEFAULT_AUDIT.parent / "grouped", help="output directory")
    args = parser.parse_args()
    with (ROOT / "library/titles.json").open(encoding="utf-8") as source:
        titles = json.load(source)["titles"]
    rows = group_requirements(args.audit, titles)
    original = list(read_audit(args.audit, include_configured=True))
    if not original:
        parser.error("the audit does not contain the original baseline states")
    if len({(row["title"], row["requirement"]["id"], row["occurrence"]) for row in rows}) != len(rows):
        parser.error("duplicate requirement identity in the grouped audit")
    args.out.mkdir(parents=True, exist_ok=True)
    with (args.out / "requirements.jsonl").open("w", encoding="utf-8") as output:
        for row in sorted(rows, key=lambda r: (r["family"], r["batch"], r["title"], r["requirement"]["id"], r["occurrence"])):
            output.write(json.dumps(row, ensure_ascii=False) + "\n")
    report = render(rows, args.audit.name, len(original), len(original) - len(rows))
    (args.out / "work-plan.md").write_text(report, encoding="utf-8")
    print(f"Grouped {len(rows):,} open requirements from the {len(original):,}-row baseline.")


if __name__ == "__main__":
    main()
