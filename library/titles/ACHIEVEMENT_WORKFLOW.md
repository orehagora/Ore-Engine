# Plan achievements before generating a game

Look up a game's published achievement status in the [source achievement catalogue](../source_achievements.json). The [individual achievement register](../source_achievement_items.json) uses the same title slugs and lists each available name and condition or platform description. Check the edition, platform and DLC scope. Follow the source link for titles whose named rows are still missing. For an `NA` entry, `na_reason: no_achievements` records a release with no achievement system and `na_reason: unverified` records a list the answer key and the catalogue do not settle.

Use the [Ore achievement plans](ACHIEVEMENT_PLANS.md) when building an Ore game. They carry forward the Ore goals in section 6 of each title's breakdown. Each goal lists the playable sections or modes, the places where the action happens, and the mechanics needed. Standalone tactical maps use the shared match checklist. Roster-wide goals can require visits to several maps.

## Verify source achievements

- Identify the release by title, edition, platform and DLC. Record different releases separately when their achievements differ. A count for an entire platform list can include DLC. Record the base-game count separately when the source gives it.
- Take the list for that release from the catalogue and the answer key. Check that the scope and unlock conditions agree between them.
- Resolve hidden conditions or vague platform descriptions from the answer key. Save a stable ID when the catalogue has one. Validate that the saved list matches the scoped count and keep incomplete conditions visible.
- Use `NA` with `na_reason: no_achievements` when the release has no game or platform achievement system. Use `unknown` while the list is open. When the list stays unsettled, use `NA` with `na_reason: unverified` and keep the release scope and any source leads. Score, ordinary progression, and community achievements do not establish an official list.

## Existing titles

1. Read the entire list alongside the [100% play-time plan](PLAYTIME_TARGETS.md). Use the earliest section where the goal can actually be earned, including any required return visit or different mode.
2. For a goal marked **eligible**, choose the actual playable section or mode where the stated site and mechanics coexist. A collectible set, campaign clear, or cross-map achievement can have several locations. List its relevant pickup sites, prerequisite routes, and finish or evaluation point.
3. Resolve any mechanic marked for review. Add a missing title mechanic to the build plan with a real implementation path, or refine the goal to fit a mechanic in the approved scope. Resolve placeholder thresholds and split listed threshold variants into individual goals where they grant separate rewards.
4. Put the resolved goal IDs, locations and mechanics in the map brief before geometry. Use them to place the required affordances, such as a reachable side branch, crafting station, objective site, finish trigger or non-spatial mode screen. The build-sheet generator carries forward site descriptions assigned to the selected section.

## Rule for a new game prompt

Start from the player's requested loop and the mechanics available in the chosen Ore base. Identify the scope's playable areas or screens and a measurable completion condition. Write a small checklist with these roles wherever supported.

- **Introduction** awards a meaningful first use of the main loop where the player learns it.
- **Mastery** tests a distinct use, optional route, mode or objective with an observable constraint.
- **Completion** marks the actual win, finish, or finite milestone that ends the planned scope. For a sandbox or endless mode, pick an attainable stopping condition tied to its loop.

Give every goal a unique ID, a measurable condition, a **locations** list and a **mechanics** list. Each location contains a section ID and a site or interface. Separate where the actions occur from where the result is evaluated when those differ. Cite the actual mechanic IDs for prerequisites and the action. Remove redundant goals, use known flags or counters where their scope fits, and keep goals genuinely reachable after retry, replay, or save/load. Every required action must be available on any route that claims to support it.

Ore's local planner (`engine/core/mechanics.cpp`) seeds this checklist from [achievement rules](../achievement_rules.json). The rules select from the mechanics in the new prompt's plan and respect explicit removals. Replace the default `area1` placeholder with real sections or modes. Compare counts and goal types with same-scope titles and finalize the entire checklist before drawing levels.

## Bind and verify

Follow the [actor roster workflow](ACTOR_ROSTER_WORKFLOW.md) after this list is set. Bind an achievement that refers to an enemy, ally, neutral NPC, rival or interactive object to a roster slot before drawing its section.

Budget the first earn and any required revisits in the 100% route. Use attempt-specific state for conditions such as a no-hit run and persistent progress for conditions such as visits to multiple maps. Map each goal to the event, stat or result that proves it. Test a qualifying attempt, a near miss, and reload behavior. Publish a goal to the in-game tracker after the location and all required mechanics can be exercised in Ore.

Read one title with `python tools/game_plan.py achievements <title_or_map_slug>`. Regenerate the catalogue (`library/title_achievements.json` and this folder's ACHIEVEMENT_PLANS.md) with `python tools/build_title_achievements.py` and verify it with `python tools/build_title_achievements.py --check`.
