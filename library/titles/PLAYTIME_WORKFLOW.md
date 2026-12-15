# Plan play time before layout

Use the [play-time catalogue](PLAYTIME_TARGETS.md) for the full route from the opening section to the last planned achievement. It covers the Ore title registry and the standalone tactical map roster. The editable data lives in [title_playtimes.json](../title_playtimes.json).

Start from the Pre plan's [run length](../../docs/PLAN_FAST_GAMES.md#pre-plan-run-length) for the main mode. A `skill-based, not planned` run gets no time budget.

## Set the completion target

1. Choose the original release or platform and the achievement set. Default to the base game. Identify any platform, update, unobtainable reward, or extra content that changes the scope. For older games, use the original completion requirements such as collectibles, endings and unlocks. For endless, seasonal or open-ended titles, define a finite Ore checklist around the planned content. The route ends when the checklist is earned.
2. Prefer player-reported times for all achievements on the selected release. Use community completionist times as a proxy when an equivalent achievement estimate is unavailable. If no suitable source is available, record an Ore estimate and the scope it assumes. Count active human play including expected failed attempts and return visits. Exclude calendar waits, matchmaking, idle progress and paused time.
3. List the actual levels, maps or sections in order. Give each a **minutes per pass** target for its objective and an incremental **minutes in the 100% route** budget that includes its share of required revisits and replays. For grouped units, the pass time applies to each unit and the route budget covers the whole group. For open or procedural content, use named milestones or repeatable stages. Divide a grouped budget into actual maps and encounters as they enter generation.
4. Use the [achievement plan](ACHIEVEMENT_PLANS.md) to assign each achievement to its earliest reasonable section, or to a replay, optional branch, difficulty tier or cleanup route. Count overlapping goals once. The section budgets, including cleanup, must add up to the title's 100% target.

## Set match and run targets

- **Competitive** games specify an expected match duration for the mode, including setup between rounds, usual overtime, and in-match breaks. List shorter modes separately where planned. For tactical maps, specify the format and time first contact, entry, rotation and retake independently. A 35-minute match can use the same routes repeatedly.
- **Roguelikes and roguelites** specify the duration of a successful run and its floor, act or wave targets. Include failed attempts, extra builds, difficulty clears and other achievement work in the campaign-wide budget. For a normal clear and an extended ending, record both when their timing differs.

## Carry the target into generation

Before settling geometry or generating a build sheet, copy the chosen section and mode targets into the design brief. Break the section into playable beats such as traversal, teaching, combat or puzzle time, optional objectives, and expected retries. Use the configured movement speed to estimate journey times. Give route choices and objectives time to matter.

Budget required cutscenes, scripted transport, and credits through the selected completion point. Add the time during which the scene gates progress. When dialogue continues over traversal or puzzle play, count that shared time once. Record whether a scene can be skipped and include conditional scenes in the routes that trigger them. Link the event log from the design brief. [Cutscene and voice timing workflow](PRODUCTION_PLANNING_WORKFLOW.md#4-lay-out-every-cutscene-and-dialogue-cue)

Put the same target in the generation input and finished build guide. The picture queue (`tools/picture_queue.py`) adds the first map's section and mode timing to title build-sheet and top-down requests. A later queue item can name the relevant `section_id`. For the authored tactical roster, the exporter requires the map's match target before it builds the layout and includes it in the guide.

Time the blockout at human pace and check the first clear, optional route, and a representative match or run when applicable. Record the measured pacing beside the target and adjust route lengths, objective density, encounter counts, or the budget as needed. Reconcile any budget change with the 100% route.

## Basis of the first pass

The catalogue uses edition-matched community completion data where available, plus selected player-reported achievement ranges. Original reference times and submission counts are shown where the snapshot supplies them. Its base-game targets exclude separate DLC achievement sets by default. Section timings are Ore design allocations. The numbered breakdowns, existing playable slices and explicit course counts supplied the initial pacing structure. Where future area names are still being designed, the catalogue budgets a section or group and the generation brief assigns the individual maps before drawing.

Snapshot sources for community completion times are [the filtered HowLongToBeat snapshot](https://github.com/johagan94/hltb-dataset-plugin/blob/main/dataset/hltb_dataset_filtered.csv) and [the archived HowLongToBeat snapshot](https://github.com/KasumiL5x/hltb-scraper/blob/master/all-games-processed.csv). The title entries link to individual timing references.

Run `python tools/title_playtime.py <title_slug>` to read a title's plan. After editing the JSON, run `python tools/title_playtime.py render` to update the catalogue and `python tools/title_playtime.py check` to verify coverage, totals and map timing.
