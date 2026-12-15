"""Coverage criteria for edition-specific Steam reference research."""

import re

CHECKLIST = {
    "release_scope": ("Title, release, edition, platform, version, and DLC", "template; achievement workflow"),
    "aliases": ("Common names, abbreviations, and edition ambiguity", "catalogue intake"),
    "core_loop_and_appeal": ("Player role, repeated actions, feedback, feel, and defining appeal", "template 1; preplanning"),
    "mechanics": ("Camera, controls, movement, combat, economy, time, saving, and UI with values and exceptions", "template 2; production plan"),
    "modes_features_and_themes": ("Modes and rules, player counts, notable features, theme, places, and tone", "template 3; preplanning"),
    "world_structure": ("World classification, connections, verticality, and authored or generated elements", "template 4; preplanning"),
    "levels_and_scale": ("Scoped level counts, order, dimensions, traversal, and objective density", "template 4; preplanning"),
    "progression_and_recovery": ("Gates, difficulty, unlock order, checkpoints, retries, and failure recovery", "template 4; production plan"),
    "goals_and_outcomes": ("Win, loss, ending, and finite completion conditions by mode", "template 6; preplanning"),
    "first_clear": ("Typical human first-clear duration or finite milestone, source and sample where available", "playtime workflow"),
    "completion_times": ("100% or all-achievement duration with distinct platform, edition, DLC and method", "playtime workflow"),
    "mode_match_run_pacing": ("Mode, match, round and successful or extended run durations as applicable", "playtime workflow"),
    "section_pacing": ("Section and milestone times, required revisits, retries, transitions and scenes", "playtime workflow"),
    "achievement_sets": ("Platform, edition, version and DLC lists with reconciled counts", "achievement workflow"),
    "achievement_conditions": ("Every published goal and measurable unlock condition", "achievement workflow"),
    "hidden_achievements": ("All hidden goal IDs and verified unlock conditions", "achievement workflow"),
    "achievement_dependencies": ("Each goal's prerequisites, eligible sites and modes, mechanics, target slots and result event", "achievement and actor-roster workflows"),
    "playable_roster": ("Playable characters or roles with controls, skills, states and motions", "actor-roster and reference workflows"),
    "npc_and_object_roster": ("Enemies, bosses, NPCs, rivals and objects with behavior, spawn, states, abilities and motions", "template 5; actor-roster workflow"),
    "menu_hud_and_source_visuals": ("Menu-to-game, HUD, direct visual references, asset states and source timestamps", "reference and production workflows"),
    "puzzles_and_scenes": ("Applicable puzzle interactions, outcomes and recovery, plus scene triggers, timing and controls", "production workflow"),
    "ore_original_design": ("Items and assets needing original Ore designs", "template 7"),
    "ore_capability_matches": ("Engine base and scored mechanic, actor, feature and layout matches with evidence", "template 8; preplanning"),
    "ore_code_and_art_needs": ("Prioritized code, models, art, motions and needed references tied to the gaps", "template 9"),
    "ore_timing_budget": ("Ore per-pass and completion-route allocations, including replays and cleanup", "playtime workflow"),
    "evidence_and_uncertainty": ("Versioned sources, methods, evidence gaps and unresolved scope or code questions", "template 10; reference workflow"),
}
STATES = ("verified", "partial", "unknown", "inapplicable")


def ore_records(slug, open_fields):
    if not slug:
        return {}
    candidates = {
        "mechanics": ("mechanics", f"mechanic_needs/games/{slug}.json"),
        "world_structure": ("layout_and_progression", f"build_plans/games/{slug}.md"),
        "levels_and_scale": ("layout_and_progression", f"build_plans/games/{slug}.md"),
        "npc_and_object_roster": ("actor_roster", f"title_actor_rosters.json#{slug}"),
        "achievement_dependencies": ("achievement_plan", f"title_achievements.json#{slug}"),
        "ore_timing_budget": ("playtime_targets", f"title_playtimes.json#{slug}"),
        "ore_original_design": ("layout_and_progression", f"build_plans/games/{slug}.md"),
        "ore_capability_matches": ("mechanics", f"mechanic_needs/games/{slug}.json"),
        "ore_code_and_art_needs": ("layout_and_progression", f"build_plans/games/{slug}.md"),
    }
    return {key: path for key, (section, path) in candidates.items() if section not in open_fields}


def field(status, reason, **evidence):
    return {"status": status, "reason": reason, **evidence}


def urls(records):
    return list(dict.fromkeys(row["source"] for row in records if row.get("source")))


def published_steam_records(records):
    result = {}
    for slug, record in records.items():
        match = re.fullmatch(r"https://steamcommunity\.com/achievements/(\d+)/?", record.get("source", ""))
        if match:
            result[match[1]] = {"ore_title": slug, **record}
    return result


def goal_coverage(schema, study, published=None):
    reviewed = study.get("achievements", []) + study.get("hidden_achievements", [])
    by_id = {row["id"]: row for row in reviewed if row.get("id")}
    by_name = {row["name"].casefold(): row for row in reviewed}
    hidden = {row["id"]: {**row, "hidden": True} for row in schema.get("hidden", [])}
    published = published or {}
    group_names_by_id = {}
    for group in schema.get("groups", []):
        if group.get("name"):
            for key in group.get("achievement_ids", []):
                group_names_by_id.setdefault(key, []).append(group["name"])
    platform_items = {row["id"]: row for row in published.get("items", [])}
    if "items" in schema:
        items = schema["items"]
    elif not schema.get("groups"):
        items = [{key: row[key] for key in ("id", "name", "hidden") if key in row}
                 for row in platform_items.values()]
    else:
        items = [
            {**hidden.get(key, {"id": key}), "dlc_appid": group.get("dlc_appid")}
            for group in schema.get("groups", []) for key in group["achievement_ids"]
        ]
    coverage = []
    for item in items:
        published_item = platform_items.get(item["id"], {})
        name = item.get("name") or published_item.get("name", "")
        matched = by_id.get(item["id"]) or by_name.get(name.casefold()) or {}
        requirement = matched.get("requirement")
        reviewed_condition = requirement and matched.get("source") and "unverified" not in matched.get("status", "")
        condition = field("verified", "A sourced unlock condition matches this goal.",
                          requirement=requirement, sources=[matched["source"]]) if reviewed_condition else field(
                              "unknown", "This published goal needs a scope-matched unlock condition.",
                              sources=[schema.get("source") or published["source"]])
        description = item.get("platform_description") or published_item.get("description")
        if not reviewed_condition and requirement and matched.get("source"):
            evidence = {"reported_requirement": requirement, "sources": [matched["source"]]}
            if description:
                evidence["platform_description"] = description
            condition = field("partial", matched.get("uncertainty") or matched.get("status")
                              or "An unlock route is reported and needs verification.", **evidence)
        elif description and not reviewed_condition:
            condition = field("partial", "The platform description is available. Confirm the actual trigger requirements.",
                              platform_description=description, sources=[schema.get("source") or published["source"]])
        dependencies = {
            key: matched[key] if key in matched else field("unknown", f"Review {key.replace('_', ' ')} for this goal.")
            for key in ("prerequisites", "eligible_locations", "eligible_modes", "mechanics", "target_actors_or_objects",
                        "result_event")
        }
        goal = {**item, **({"name": name} if name else {}), "condition": condition, "dependencies": dependencies}
        if group_names := group_names_by_id.get(item["id"]):
            goal["steam_group_names"] = list(dict.fromkeys(group_names))
        if content_scope := matched.get("content_scope"):
            goal["reviewed_content_scope"] = content_scope
        coverage.append(goal)
    return coverage


def scoped_archived_timing(archive, study):
    exclusions = study.get("excluded_archived_timing_scopes", {})
    if not archive or not exclusions:
        return archive
    return {**archive, "completion_times": [
        record for record in archive.get("completion_times", [])
        if record.get("scope") not in exclusions
    ]}


def timing(fields, records, source):
    buckets = {key: [] for key in ("first_clear", "completion_times", "mode_match_run_pacing", "section_pacing")}
    for record in records:
        key = record.get("field")
        scope = record.get("scope", "").lower()
        if key is None:  # Preserve the meaning of scoped notes written before the full checklist.
            if any(word in scope for word in ("all ", "100%", "achievement", "completionist")):
                key = "completion_times"
            elif any(word in scope for word in ("match", "round", "run", "session", "loop", "sandbox")):
                key = "mode_match_run_pacing"
        if key in buckets:
            buckets[key].append(record)
    for key, values in buckets.items():
        if values:
            fields[key] = field("partial", "Scoped timing evidence exists. Check the measured endpoint and remaining modes.",
                                scopes=[v["scope"] for v in values], sources=urls(values))
        elif records:
            fields[key]["sources"] = [source]
            fields[key]["reason"] = "Other timing scopes are on file. This endpoint still needs its own evidence."


def assess(appid, row, study, evidence, linked=None, published=None, archived_timing=None, published_roster=None):
    store_url = row.get("store_url") or f"https://store.steampowered.com/app/{appid}/"
    source = f"steam_reference_facts.json#{appid}"
    raw = evidence.get("sources", {})
    store = raw.get("store", {})
    schema = raw.get("achievements", {})
    published = published or {}
    fields = {key: field("unknown", f"Evidence needed for {description[0].lower()}.")
              for key, description in CHECKLIST.items()}
    if published_roster and published_roster.get("actor_kind") != "companion":
        fields["playable_roster"] = field(
            "partial", "Publisher roster and ability records are available. Check mode restrictions and release-specific behavior.",
            indexed=published_roster["indexed"], sourced_characters=len(published_roster["heroes"]),
            unresolved_profiles=len(published_roster.get("unresolved", {})),
            sources=[published_roster["source"]],
        )
        if appid == "570":
            fields["playable_roster"]["sourced_heroes"] = len(published_roster["heroes"])
    fields["release_scope"] = field("partial", "Steam AppID and release metadata are indexed. Reconcile other editions and platforms.",
                                    sources=[store_url])
    if row.get("feature_ids") or store.get("player_modes"):
        fields["modes_features_and_themes"] = field("partial", "Steam lists modes or features. Rules, variants and themes need review.",
                                                  sources=[store_url])
    if store.get("numeric_claims_to_verify"):
        fields["levels_and_scale"]["leads"] = store["numeric_claims_to_verify"]
        fields["levels_and_scale"]["sources"] = [store["source"]]
    fields["mechanics"]["lead_count"] = len(row.get("mechanic_research_leads", ()))
    if study.get("aliases"):
        fields["aliases"] = field("partial", "Some aliases have sources. Common forms and conflicts still need review.",
                                  forms=[item["name"] for item in study["aliases"]], sources=urls(study["aliases"]))
    if study.get("observations"):
        fields["mechanics"] = field("partial", "Sourced observations exist. Review the full mechanic inventory and rules.",
                                    records=len(study["observations"]), sources=urls(study["observations"]))
    if layout := study.get("world_structure"):
        fields["world_structure"] = field("partial", "The stated scope has a sourced classification. Level relationships and variants need review.",
                                         kind=layout["kind"], sources=urls([layout]))
    scoped_archive = scoped_archived_timing(archived_timing, study) or {}
    timing(fields, study.get("completion_times", []) + scoped_archive.get("completion_times", []), source)
    notes = study.get("achievement_notes", {})
    schema_url = schema.get("source") or notes.get("source") or f"https://steamcommunity.com/achievements/{appid}"
    count = schema.get("count", notes.get("steam_total", row.get("steam_achievements", {}).get("count")))
    published_items = published.get("items", [])
    if count is not None:
        fields["achievement_sets"] = field("partial", "A Steam count is available. Reconcile its platform, edition and add-on groups.",
                                            steam_count=count, sources=[schema_url])
        if groups := schema.get("groups"):
            fields["achievement_sets"]["steam_published_groups"] = [
                {"name": group.get("name"), "dlc_appid": group.get("dlc_appid"),
                 "achievement_count": len(set(group.get("achievement_ids", [])))}
                for group in groups
            ]
        if published_items:
            fields["achievement_sets"]["published_steam_rows"] = len(published_items)
            fields["achievement_sets"]["count_matches_published_rows"] = count == len(published_items)
    if schema.get("groups") or published_items or study.get("hidden_achievements") or study.get("achievements"):
        fields["achievement_conditions"] = field("partial", "Some achievement IDs or source conditions are available. A complete reviewed list is pending.",
                                                  sources=[schema_url])
        if schema.get("inventory_version") == 2:
            fields["achievement_conditions"]["platform_descriptions"] = sum(
                bool(item.get("platform_description")) for item in schema["items"]
            )
        elif published_items:
            fields["achievement_conditions"]["platform_descriptions"] = sum(bool(item.get("description")) for item in published_items)
        if (study.get("achievements") or study.get("hidden_achievements")) and schema.get("status") == "checked":
            goals = goal_coverage(schema, study, published)
            checked_ids = {goal["id"] for goal in goals if goal["condition"]["status"] == "verified"}
            fields["achievement_conditions"]["reviewed_conditions"] = len(checked_ids)
            if count and len(checked_ids) == count == len({goal["id"] for goal in goals}):
                fields["achievement_conditions"] = field(
                    "verified", "Every ID in the scoped Steam inventory has a source-checked unlock condition.",
                    reviewed_conditions=len(checked_ids),
                    sources=[schema_url, *urls(study.get("achievements", []) + study.get("hidden_achievements", []))],
                )
    hidden = study.get("hidden_achievements", [])
    goals_with_dependencies = [
        goal for goal in study.get("achievements", []) + hidden
        if any(key in goal for key in ("prerequisites", "eligible_locations", "eligible_modes", "mechanics",
                                      "target_actors_or_objects", "result_event"))
    ]
    if goals_with_dependencies:
        fields["achievement_dependencies"] = field("partial", "Some goal dependencies are recorded. Check all goal, mode, site and roster bindings.",
                                                    goals=len(goals_with_dependencies), sources=urls(goals_with_dependencies))
    hidden_count = notes.get("steam_hidden_count")
    names = None
    if schema.get("status") == "checked" and "hidden" in schema:
        names = {item["name"].casefold() for item in schema["hidden"]}
        hidden_count = len(names)
    checked = {item["name"].casefold() for item in hidden if item.get("requirement") and item.get("source")
               and "unverified" not in item.get("status", "")}
    if hidden_count == 0 or (hidden_count == len(checked) and (names is None or names == checked)):
        fields["hidden_achievements"] = field("verified", "Hidden unlock coverage is complete for the checked Steam list.",
                                             steam_count=hidden_count, sources=[schema_url, *urls(hidden)])
    elif hidden_count is not None or hidden:
        fields["hidden_achievements"] = field("partial", "Steam flags or some conditions are on file. Remaining conditions need review.",
                                              steam_count=hidden_count, reviewed=len(checked), sources=[schema_url, *urls(hidden)])
    elif schema.get("status") == "no_public_schema" or notes.get("steam_schema_status") == "no_public_schema":
        fields["hidden_achievements"] = field("unknown", "A public Steam schema was unavailable. Consult release-specific sources.",
                                              sources=[schema_url])
    if study:
        fields["evidence_and_uncertainty"] = field("partial", "The research record has a scope, date and source evidence.",
                                                  sources=[source], open=study.get("open", []))
    for name, record in study.get("preplanning", {}).items():
        if name not in fields or name.startswith("ore_") or record["status"] not in STATES:
            raise ValueError(f"Invalid source field {name} for Steam AppID {appid}")
        if not record.get("sources") or not record.get("reason"):
            raise ValueError(f"Steam AppID {appid} field {name} needs evidence and a reason")
        if name == "achievement_sets" and "steam_published_groups" in fields[name]:
            fields[name] = {"steam_published_groups": fields[name]["steam_published_groups"], **record}
        else:
            fields[name] = record
    if published_roster and published_roster.get("actor_kind") == "companion":
        companions = fields["npc_and_object_roster"].copy()
        if companions["status"] == "unknown":
            companions.update(status="partial", reason="A sourced companion roster is available. Check exact behavior and mode eligibility.")
        companions["companion_roster"] = {
            "sourced_companions": len(published_roster["heroes"]),
            "source": published_roster["source"],
            "scope": published_roster["scope"],
        }
        fields["npc_and_object_roster"] = companions
    for name, path in ore_records(row.get("ore_title"), row.get("unverified_planning_fields", ())).items():
        fields[name]["ore_record"] = path
        if name.startswith("ore_"):
            fields[name].update(status="partial", reason="An edition-linked Ore planning record exists. Validate its coverage.")
    for name, record in (linked or {}).items():
        if name not in fields or not name.startswith("ore_") or record["status"] not in STATES:
            raise ValueError(f"Invalid Ore field {name} for Steam AppID {appid}")
        if not record.get("sources") or not record.get("reason"):
            raise ValueError(f"Steam AppID {appid} field {name} needs evidence and a reason")
        fields[name] = record
    return fields
