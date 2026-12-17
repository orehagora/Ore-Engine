# Plan: generate whole games quickly

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.

**Planning owns the complete 1:1 handoff.** For each model, including every roster entry, supply approved full-resolution views, dimensions, camera poses, precise contours, material and UV boundaries, occluded surfaces, scale, rig and attachment points, placement, collision and verification frames. Planning resolves missing information. Modelling reproduces the package exactly, checks the blockout first, then matches pixels without making new design decisions. Return incomplete packages to planning.


The method for one level is `skills/stream-everything-ps1/levels.md`; this plan is about making whole games fast.

### Timing a known game in Ore

Keep prompt preparation, initial implementation, repeat assembly and campaign verification on separate clocks. Log the active task, blocker and next improvement every ten minutes. Retain failed trials. A quick assembly never clears an outstanding review.

* During planning, project the planned contact surfaces, rewards and rig landmarks into the same camera first. Check distances and coincident points before requesting additional views. A different zoom cannot separate two points with the same horizontal coordinate in a side-on orthographic view. Record owner decisions for disagreements once and attach them to the precise geometry and reference set.
* During play, collect the camera matrices, simulation tick, actor poses and screenshots in one pass. Keep each room's three views on the same tick. Compare the hashes of the new images against the last accepted baseline and investigate every changed image. After selecting the verified build, run `python work/ore-build-170802/native-verification/register_rooms.py` to refresh the opening comparison and projected positions. A byte match establishes repeatability only.

* Reuse the approved match and judgement only for unchanged inputs. Check the stored prompt, source fingerprints and thresholds before reuse. Measure fresh matching and judgement separately when testing those budgets.
* Bind all approved rooms, encounters, routes and rewards together. Check the actual cell and edge IDs before compiling. Reuse the compatible shared engine build and compile the game sources together in an empty output folder.
* Replay previously successful keyboard traces first. Run prediction only where a trace fails or ends. Assert stage, lives and event order as well as process exit. Keep full input traversal, camera comparisons and human observation separate.
* For the courier verification workspace the no-argument trial is the old compile and opening test. For a complete repeat run, start a wall clock before Python and run the following from the repository root with the prepared MSVC engine available.

```powershell
$clock = [System.Diagnostics.Stopwatch]::StartNew()
& work/local-ai/venv/Scripts/python.exe -u work/ore-build-170802/native-verification/trial.py "a 2d platformer made in the ore engine inspired by mario bros 1" --extended --parallel --all-awards
$result = $LASTEXITCODE
$clock.Stop()
Write-Output $clock.Elapsed.TotalSeconds
if ($result -ne 0) { throw "Generation or verification failed" }
```

For the extended regression run, add `--extended` after the quoted prompt. It uses separate profiles for a complete normal and harder replay, sixteen timing probes in the first stage and a sound bank audit. It reads the previous verified output only for the final byte comparison. Use this mode when the rendered game and data are expected to stay identical. Inspect intentional differences before changing the baseline. Keep the extended clock running through the comparison. Do not select the new build on failure.

Use the local matcher environment so the model loads directly while the research index opens. Keep the fresh Astra decision. Check the exact bytes of research.md, vector.json and match.json when changing environments. Picture Maker dependencies load only for requests that invoke image generation.

For repeat generation use `--extended --parallel`. After the live audio check, run the main route, harder replay and timing probes with separate inputs, logs and profiles. Start the optional routes and screen checks together after the main route. Keep the optional routes sequential because they share a save. Wait for every result before reporting success. Compare all 393 files, including the full event log, to the selected baseline. Machine load affects both matching and verification. Record the complete run even if one phase misses its target.

For a deliberate renderer change use `--renderer-review`. It retains the full replay, sound and input checks, then pairs all 303 views by camera and pose for inspection. Use both review modes when a comparison gallery and byte equality are needed together. Preserve the previous baseline until the evidence is reviewed. Update `verified.txt` only after a pass, then run `review_grid.py` and `register_rooms.py` in native-verification. Capture the far edge separately when a room exceeds the gameplay camera width.

Record wall time from before Python startup. Record first title return, all room checks and extended checks separately. Keep model preparation, approval and extra achievement attempts in a separate dated log. At every 600 s record the last finished phase, the active work and the next optimization. Avoid concurrent image and review jobs during timing when possible. Retain the research fingerprint checks and a fresh judge. Export each approved screen once, synthesize the bank in one batch, bind every placement in the same pass and rebuild game sources with shared engine objects. Preserve isolated save files for each independent probe.

Include `--all-awards` with an extended or renderer run. Start the collection and combat inputs and the warp series alongside the independent campaign checks after live playback. Generate the detour inputs from the same function as the camera tests. Keep the nine warp visits sequential on one profile, with the first and last destination repeated. Require the seventh unique exit to pay exactly once. After all workers return, verify the 21 gameplay events against the corresponding saved awards and receipts, including a deathless ending with 100 discs and ten lives. Retain award-review.json. To recheck those records without running the game use `route/complete_awards.py TRIAL --verify-only` with Python under native-verification. Keep this flag out of generation runs.

The run creates an empty generated directory. Match the prompt and obtain a fresh Astra reuse decision. Check each source image digest, export approved screen art, synthesize WAVs, build each stage from approved records, and generate the C++ level links from the matched sequence. Bind all surface and actor placements together. Compile from the known modules with no previous campaign executable or game object files. The runtime reads the separate stage files. Missing links, duplicates, absent assets or incorrect order fail the run.

Verify the new executable with a real-time audio and input check, an accelerated keyboard run through all ordered exits, the ending, first-clear and no-shortcut awards and return to title. Capture each room once per camera on that pass. Test the four optional branches separately and include those times. Run the screen checks. Inspect timing.jsonl, audio.log, the event logs and the comparison triplets before selecting a new verified.txt and running review_grid.py. Keep the prior working version available until the new checks pass.

Report the reusable inputs alongside the time. The existing mechanics, rendering and session modules, prepared engine objects, authored map handoffs, approved art, score definitions, match registry and successful test inputs are prerequisites. Include their creation when reporting first-time development. An exact match review covers the stored schedule. Track model calibration, source alignment, human playtesting and final approval separately. A repeat run alone cannot establish those outcomes.
The gameplay viewport (640 × 480, 4:3) and the HD text layer follow [AGENTS.md](../AGENTS.md#local-flux-image-generation-for-all-2d-art).

**The target** is to build, verify, and submit the full playable game within the first hour, with every planned
achievement earnable. This applies to every kind of game. Generate each title on demand, including
the code, levels, models, textures, characters, and animations it needs. Use Ore's editor and custom-authored meshes, with cubes or voxels for block geometry in games specifically designed around them. Follow the modeling rule in AGENTS.md from blockout through export. Generate missing mechanics during the run so new genres
can use the same workflow. The schedule includes writing and compiling missing code and creating missing
content. Plan, build, time, and verify the complete game and its full achievement route as one delivery.

## Ten-minute platformer trials

Start the clock at intake. Keep the complete campaign, approval gates and verification scope fixed across trials.
Use [the trial log](../tools/ore_trial.py) with a fresh path per attempt. Run
`python tools/ore_trial.py <journal.jsonl> start "<prompt>"`, then replace start and its detail with each
phase and its current dependency or evidence. Run with the journal alone to inspect elapsed time.
At every 600-second boundary record completed work, the longest outstanding dependency, its cause and one
change to try. Keep measuring across retries and owner review. Report cold creation, approved-input rebuild
and saved-game load separately. Only mark verified with a link to the complete evidence after cleanup.

For a known-elements trial, keep the intake journal running and open a separate assembly journal
immediately before dispatch into an empty output directory. Inventory the permitted inputs by digest
and record the initial absence of a level set, generated meshes, executable game package and save.
Include all stitching, building, launch, repairs and accelerated verification in the assembly interval.
Record the first controllable frame, verified ending and cleanup separately. A saved game, a change
to a few constants, or a replay of an earlier decision cannot establish time to generate a game.

Before detailed asset work, price each room in seconds using distances, input actions, encounters,
observations and transfers. Compare novice and experienced estimates with the approved budget. Separate
retry allowances and transitions. Flag unsupported time immediately and resolve the missing play before
locking the layout. Never pad the route with waits or assume that assigning a duration establishes it.

Before dispatch, replay the pickup ledger in room order from the initial inventory. Check each source
once, stage budgets, rollover rewards, ordinary exits, branch returns and reset rules together. Bind
all placement tables and review diagrams to that revision. If any source changes, invalidate dependent
checks before review. Group local image jobs by reference and output size. Record enqueue, execution
and receipt times separately when available. Overlapping queue waits count once in elapsed time.
For judging, submit the evidence index with changed files and retain the full comparison set for
independent review. Report automated checks and signed review latency separately, including retries.

| Step | Reduce repeated work | Check before moving on |
|---|---|---|
| Intake | Resolve the saved prompt once. Use [timed matching](#timed-matching-and-judging) to retrieve blind research and the vector together. Read the pack first. Start the fun monitor with matching. | Check named inspiration against its breakdown. Reject unrelated moves from nearby keys. |
| Pre plan | Extract the sourced main-mode time in one line. Send it directly to Astra after the match passes. | Keep the duration of play separate from generation time. |
| Planning | Use one ordered table for stage IDs, default successor, secrets, first encounters, time and visual family. Derive the route diagram, then item dependencies, then cell sheets. Queue complete Picture Maker screens and model views together once their briefs are settled. | Compare first-use sets in both directions. Check default traversal without skips, recovery, visual handoff, owner screen decisions and Astra approval. |
| Production | Bind approved mechanic IDs to existing Ore modules first. Compile only missing behavior. Expand all approved cells together into instances with collision and material IDs. After geometry lock, resolve the atlas once and bind all instances in one sweep. | Reject missing materials, divergent collision and stale approvals. Keep interactive blocks individually addressable. |
| Stitching | Generate links from the same table. Batch the engine build and checks. Capture native frames during traversal. | Exercise all joins with real input, including respawn and bonus returns. Verify camera bounds and player movement together. Inspect a second angle. |
| Fun and cleanup | Run accelerated input, trigger jitter, achievement and ending checks together. Reuse recordings for review. | Record simulated time and actual elapsed time. Delete only trial-created models listed in the creation log. Verify removal and retest loading if a playable package remains. |

On Windows, pass a path to the worker instead of embedding the full mechanic catalogue or stage matrix
in a PowerShell command. Write large payloads with a file patch, then run the short script by path.
Keep one row per mechanic ID and reference it from stage rows. Record only additions and exceptions.
Validate the saved rows before requesting review so a failed command cannot count as a finished handoff.

The first platformer trial reached 600 seconds during matching. Its initial worker spent 292 seconds
preparing a proposal before review found unresolved timing and count questions. On the next attempt,
attach the reference ledger and first-appearance evidence to the initial blind research packet.
Separate first possible use, first mandatory use, conditional triggers, menu and post-clear entries.
Flag rows without a source, count variants once under a stable ID and report conflicting duration
estimates by play category. Check the successor chain and first-use index before review. Send only
the disputed IDs back for correction, keeping the full file available for independent inspection.

At 1,200 seconds the first trial was in Planning. For a repeat with unchanged approved inputs,
verify source hashes and reuse the signed-off match and Pre plan. Keep the visual requests running
alongside stage dependency work. Specify one reachable landing across a visible gap and the full HUD
counter set on the first gameplay sheet. Review the resulting composition at 640 × 480.

For the next attempt change the measured bottleneck first. Preserve successful outputs that the owner
allows retaining. Never count waiting on an unchanged dependency as a fresh attempt.

## The five phases

Generation runs only for a prompt that has not been generated before. A seen prompt always loads what was made, unless
the owner presses Refresh. A new game prompt first goes through the [matching workflow](#the-matching-workflow-comes-first-owner-14-dec-2026), then runs these phases in order. Each phase starts when the one before it
passes its gate. The game is playable only after Stitching and Fun and clean up. There is no early playable build.

| Phase | What it produces | Gate to the next phase | Sections of this file |
|---|---|---|---|
| 1. Pre plan | The run length of the main mode, and nothing else. The prompt is the title; one game; one mode (the single-player campaign unless the prompt asks for more). A skill-based endless run (Tetris) is `skill-based, not planned`. | The title, main mode and run length are written down with their source. | [Game prompt intake](#game-prompt-intake), [Pre plan: run length](#pre-plan-run-length) |
| 2. Planning | The exact plan of the whole game, written from the passed matcher output and its answer key (the fact base). Every asset gets a labelled PS1-style reference sheet, generated with Picture Maker from the key and the plan. Where the key knows a whole set but names only part of it (500 items, 20 named), the plan generates the rest from the same pattern. It sets rules for each chunk of an open world, when and where a procedural world makes each area, each level's layout, and which mechanic each level introduces, at the same point as the original. It also fixes the menu flow and a layout guide per menu, all narration, cutscenes, dialogue and text, every achievement and its requirements, rules for making new items, characters, levels and areas, every character's animations, every level's length, and every item's effect and uses. | Astra passes the plan, and the fun monitor has scored it against the guide book. | [Pre-production](#pre-production) and every section under it, from [Use the supplied game title and its saved main menu](#use-the-supplied-game-title-and-its-saved-main-menu) to [Estimate the elapsed time](#estimate-the-elapsed-time-to-a-complete-playable-game) |
| 3. Modelling, HUD, Coding, Animation | Exactly what the plan gives, and nothing more. Sol writes the missing mechanics and implements the HUD from the approved art. Local Picture Maker generates game art. Local Modeller builds the 3D assets and characters from the plan's reference sheets. Animation rigs are generated in parallel with modelling and linked to each model when it is done. | Every planned part passes the Astra judge at 8/10 (Ore at 9/10). | [Schedule parallel work](#schedule-parallel-work-for-any-game), [Generate assets, textures, and levels in order](#generate-assets-textures-and-levels-in-order), [Generate from images in fresh contexts](#generate-from-images-in-fresh-contexts), [Design menu and HUD art](#design-menu-and-hud-art-before-implementation), [Delegate and approve generation](#delegate-and-approve-generation) |
| 4. Stitching | Everything linked in the right place: animations to the models that need them, HUD buttons to what they do, mechanics and AI to characters, mechanics to levels, the player's and the AI player's mechanics, physics and collisions to items. | The game runs from the menu to its ending, and the fun monitor has scored it against the guide book. | [Finish the game from start to finish](#finish-the-game-from-start-to-finish), [Verify chamber transfers, equipment, and opening scenes](#verify-chamber-transfers-equipment-and-opening-scenes) |
| 5. Fun and clean up | A sped-up AI player run that finds bugs. Triggers and level-end gates that still fire when the AI player's position is jittered a little: pixel-perfect jumps stay possible, but no gate is one tiny spot. A game a human can play, not only the AI. Visual and audio feedback, squash and stretch where the game needs it, screen shake, hit stun and pauses, using the guide book. | Every achievement is earned on its route and the human playability checks pass. | [The fun monitor](#the-fun-monitor) |

Phase 3 is four kinds of work that run side by side.

**The guide book.** The game-design guide book, [`library/titles/GUIDE_BOOK.md`](../library/titles/GUIDE_BOOK.md), is
written from the owner's YouTube playlist: 663 rules in 15 chapters, each rule with Planning and Stitching lines, a
yes/no check and screenshots. The plan writer follows each rule's Planning line and the coding owner its Stitching
line. One extra agent, the [fun monitor](#the-fun-monitor), watches the Planning and
Stitching phases and scores how fun the game will be against it. The Astra judge checks work with it. Fun and clean up
uses it for game feel. Where the book and the original game disagree, accuracy to the original wins.

## Game prompt intake

### Timed matching and judging

After saved-game resolution, the standard launcher runs [ore_schedule.py](../tools/ore_schedule.py)
on fresh prompts. Existing resume, explicit refresh, repair and parts jobs keep their own paths.
Run just matching and review in a new output directory with the same exact prompt each time.

```powershell
python tools/ore_schedule.py "a 2d platformer made in the ore engine inspired by mario bros 1" --out work/ore-replay-next --judge
python -m unittest discover -s tools -p "test_ore*.py"
```

1. Retrieve blind research and save one live matcher vector. A different prompt goes through ordinary
   matching. For a new proposal copy the nearest available research configuration into `proposal.json`.
   Sol checks the source against the brief, resolves missing IDs, exclusions, uncertain timings and requested
   differences, then submits the changes for Astra. Preserve blind scoring for known games. No inferred
   resemblance creates an alias or transfers approval.
2. Use `python tools/ore_schedule.py --index --out work/schedule-index.json` to inspect available research.
   The catalogue covers all breakdowns and requirement records. Missing first-use evidence stays unknown.
   Keep reviewed schedules in [the registry](../library/matching/schedules). Store the complete approved
   match, stage order and environments, variant ledger, Pre plan, decision and evidence with each prompt.
   Record fingerprints of the source files, blind pack and original vector at approval. Never replace
   fingerprints to clear a failed check. Reconcile the change and get a fresh decision.
3. Reuse requires exactly one matching prompt, unchanged evidence, matching IDs and counts, consistent
   first appearances, consecutive default links, terminal exit and the approved duration. Compare every
   field of the saved output to the reviewed JSON. Check conditional introductions separately from pre-run
   and post-clear events. Ambiguity, drift and mismatches reopen review.
4. Send Astra the comparison, confidence breakdown and counts including off-stage entries. Require a
   fresh signed-in REUSE decision for the timing benchmark. A request for evidence, failed dispatch or
   missing approval cannot pass. Retain the prior approval's scope and open questions. Review of an
   unchanged match cannot authorize production.

Measure elapsed time inside the intake process. Matching includes live inference, retrieval, validation
and writing the output. Judging includes preparing the summary, signed-in CLI startup and waiting for
the decision. Require **under 15 seconds** and **under 30 seconds** respectively. Retain `timing.json`,
`review.json`, the response and any misses. Report new matching separately from exact replay.

On 17 December 2026 the platformer replay took **5.336 s** for matching and **6.886 s** for fresh
review. The earlier review requested the missing explanation for variant 35. The corrected summary
accounts for 34 stage variants and one post-clear variant. These timings cover reuse of the reviewed
schedule only. No game build or historical play test ran.

#### New prompts with a reviewed reference

For a new unseen prompt, Ore loads the research index while its local matcher runs. The closest
research record supplies a draft. A fast review is available when the prompt explicitly names that
inspiration, the source has one intact reviewed schedule and the requested stage count matches it.
Currently supported adjustments are starting lives, points per coin, the timer threshold for faster
music and points for the highest finish. Use explicit integer values. Unbound changes, ambiguous
requests and conflicting values stay in the ordinary matching workflow.

Sol compares the blind research, exact prompt and proposed differences. Require agreement on every
value. Copy the reviewed mechanics and stage schedule with the requested parameters into a new
candidate. Astra checks the new prompt, changes, first uses, exclusions and variants. Only a fresh
MATCH decision advances to Pre plan. The source's playtime estimate, project link, visual decisions
and production permissions do not transfer. Check `sol.txt`, `review.json`, `astra.txt` and
`timing.json` in the run directory. A proposal alone never meets the time target.

On 17 December 2026 the first unseen trial returned a draft after 17.06 seconds without judging.
After the changes, 5 starting lives took 9.20 seconds to match and 5.72 to judge. A second new
prompt with 4 starting lives and 75 points per coin took 8.83 and 5.96 seconds respectively.
Both used the same 32-stage reference and retained the original confidence labels. These numbers
do not measure a new schedule researched from scratch.

### The matching workflow comes first (owner, 14 Dec 2026)

This is the required way every new game starts. No Pre plan, planning or build begins before it.

0. **Ore research pack first.** `python tools/ore_rag.py "<prompt>"` retrieves what we already know: the 446 game breakdowns, the per-title mechanic lists, rosters, areas, play times, achievement plans, answer keys, passed matches, built Ore games and every researched mechanic (about 21,600: the catalogue, library/mechanic_needs games, new ids and as-built atoms) with its status, code location and the games that use it. `tools/ore_judge.py` puts the pack in front of every game prompt and agents handling a chat `game_prompt:` retrieve the same pack before matching. Read it before Ore Matcher's output, reuse the mechanics it lists, and pass it to the blind matcher (`--blind` drops the title's own key and passed match). The index rebuilds itself when a source file changes.
1. **Ore Matcher routes the prompt.** Ore Matcher is our own local AI (`tools/ore_matcher/`, weights in
   `work/local-ai/ore-matcher/`), a small model we made and trained ourselves on the answer keys and the per-title
   mechanic breakdowns. `match.py "<prompt>"` returns the route (known or unseen), the weighted mechanic vector,
   the closest answer keys and the closest titles.
2. **Known prompt** (the title or an alias is in our lists): Astra writes or reuses the answer key
   `library/matching/keys/<title>.json` from facts about the original. A fresh blind matcher writes
   `library/matching/out/<title>.json` without seeing the key, and `library/matching/score.py <title>` scores it.
   Every section must reach 100 (fun 80). Misses become lines in `library/matching/LESSONS.md` and the matcher runs again.
3. **Unseen prompt:** Ore Matcher's closest answer keys go to the blind matcher as worked examples, and its
   mechanic vector is the starting list.
4. **Only the passed matcher output is built.** The five phases below take their mechanics, levels, characters,
   sound and fun systems from it.
5. **Retrain after each game.** The passed output and any new or corrected key are folded back into Ore Matcher
   (`retrain`), so every game makes the next one better.

The full loop and the per-title status are in [library/matching/PLAN.md](../library/matching/PLAN.md).

When the user submits `game_prompt: "<title or description>"` in chat, read the value as the subject. Quoted and
unquoted values follow the same route. Check Ore's saved games by exact title or alias first. A normal
submission of a built title opens the saved game. Only an explicit Game Refresh starts a new plan for
that game. Any other prompt starts with the [matching workflow](#the-matching-workflow-comes-first-owner-14-dec-2026), then
the [Pre plan](#pre-plan-run-length) (run length only), then Planning of that one title. The prompt is the title, even when it is
a description or names a copyrighted game.

Resolve a whole title or alias with `python tools/game_plan.py resolve-title "<title or alias>"`. Use the
returned catalogue entry for edition selection and checkpoint lookup. Matching ignores case and
punctuation, with exact catalogue names taking priority. In [the alias table](../library/titles/aliases.json),
assign each shared abbreviation to the most popular title it refers to. For example, `WoW` selects
World of Warcraft, `BOI` selects The Binding of Isaac: Rebirth, and `binding of isaac` selects the 2011 game.
After editing aliases, run `python tools/make_titles.py` and `python tools/build_title_scenarios.py` to refresh
the planning catalogue and Ore's Game-box lookup.

Portal 2 already has a playable Ore campaign. Open the saved campaign on normal submission. For an explicit Game Refresh, use its [implementation checkpoint](../library/refs/portal_2_clean/CHECKPOINTS.md#live-campaign-implementation-and-playthrough). At integration, inspect the [saved main menu](../assets/menus/archive/main-menu.png) and check relevant Ore assets against the approved references.

### Reading agent usage in Ore

Ore keeps one coin counter. Every 10,000 metered tokens spends one coin, including usage split across calls. The footer shows the total and the usage panel shows progress toward the next coin. Ore loads the previous balance silently. Historical usage remains in the saved totals.

The Picture Maker counter beneath the game pane shows metered tokens, cost when reported, and elapsed time. The provider clock advances while any Picture Maker worker is busy. The detail view shows input, output, cache reads, cache writes and provider-reported API time where available. Signed-in Picture Maker jobs use the subscription route. Local Picture Maker and Local Modeller use the local GPU.

Totals persist in the active Ore data folder under `work/auto-generation`. Show reported cost when available and label any estimates. Missing price or usage information is marked unavailable.

### Agent billing and live engine checks

The [image routing rules](../AGENTS.md#image-generation-for-ore-and-games) use Picture Maker for game art and webcam references and Picture Maker image generation for Ore Engine and Studio interfaces.

### Timed planning rehearsal

Use `game_prompt_rehearsal: "<title or description>"` to run the full planning portion of `game_prompt`. Accept
quoted and unquoted values. Run the matching workflow and the Pre plan before writing the Ore build brief. The rehearsal includes the checked whole-game production brief and the
actual coding and modeling handoff packets, including any level, materials or other production assignments.
Save these packets for the user to review. Stop before dispatch, opening production chats, coding gameplay,
creating production models, or changing the Ore project.

Start the wall-clock timer at intake before the first matching or planning step. Record the start, finish, total
elapsed time, and elapsed time for matching, the Pre plan, build briefing, and validation and packet preparation.
Include checker runs in the elapsed time. At the hour checkpoint, report the
current planning progress and continue to the pre-dispatch boundary. If a check cannot pass, report the exact gap and time reached, and label the affected packets as pending.

Give each rehearsal a new folder under `work/game-prompt-rehearsals/` and record its path in the report. Keep
every generated reference, temporary file, validation output, plan, and packet created for the run
in that folder. Read shared project files and saved references in place. Keep the rehearsal folder available
until the user says they are done with that rehearsal or asks to remove it. Then cancel or finish any active
writers, verify the resolved path is that run's folder, delete the folder and its contents, and confirm it is
gone. Preserve pre-existing files and other rehearsal runs. If the cleanup request could refer to multiple
runs, use the title or folder from the conversation to identify the intended run.

## Finish the game from start to finish

**Park what keeps tripping you up (owner, 8 Dec 2026).** When the same fault or the same area survives two correction rounds (it fails again, or its fix breaks something else), stop working on it. Write it into a `Parked for the owner` list in the title's plan with what was tried, the evidence and the failing check line, finish everything else, and bring the list to the owner at the end so he can help fix it. A parked item does not block approval of the rest; the report names it as open, and its check stays failing and visible, never removed or loosened. First case: the valorant bots (teleporter routing, one-sided matches), parked 8 Dec 2026.

**Batch, then test once (owner, 7 Dec 2026).** In Stitching, in Fun and clean up and in every correction job, the builder first makes every change the job needs (its own fixes, Astra's corrections, the fun items that touch the same files), then builds once and runs every check and capture in a single pass. It rebuilds again only when that pass fails, and batches every fix again. Astra reviews interim captures early and sends one consolidated list. One fix per rebuild is not allowed: an engine rebuild costs minutes each time.


Start the one-hour timer when work on the game plan begins. A time checkpoint reports progress through the current phase. Follow this order, which is the [five phases](#the-five-phases) from Planning on.

1. **Prepare the Ore build brief (Planning).** Write it from the passed matcher output and its answer key. In the build
   brief, specify the opening, progression, ending, levels, assets, play-time targets, modes, mechanics and
   all-achievement route before production.
   Break the work into agent assignments with clear outputs, dependencies, and checks.
2. **[Dispatch independent work in parallel](#schedule-parallel-work-for-any-game).** Once the plan is ready, split production across agents for coding,
   objects, characters, room and level shells, and materials. Set the number of active jobs to keep the game
   running smoothly while the user plays.
3. **Connect the finished pieces in play order (Stitching).** Once the models, rooms and core mechanics are ready, the coding agent takes the
   [fun mechanics list](#the-fun-monitor) into Stitching and wires up
   the finished assets, animations, HUD buttons, AI, physics and collisions, and the main generation context coordinates assembly. Start with the first area and work through every required level or
   content unit in sequence to the ending. Use each level's [map design brief](../skills/stream-everything-ps1/levels.md#map-design-brief)
   and verify the progression as each area is connected. Run the complete game
   through Ore's normal entry point and verify every planned achievement on an eligible route, along with required
   save, restart, and resume behavior.
4. **Fun and clean up.** Run the sped-up AI player through the game to find bugs. Jitter its position at every
   trigger and level-end gate and check that each still fires. Keep pixel-perfect jumps possible. Then add the
   visual and audio feedback, squash and stretch, screen shake, hit stun and pauses the game needs, using the
   [guide book](../library/titles/GUIDE_BOOK.md) (chapters H, G, B and D first), until a human can play it fairly. Only now is the game playable.

Plan and deliver the full game as one production scope. Assemble and verify every section and requested mode through
its ending, including the full achievement route. Keep the requested scope unless the owner changes it. Record what
each play-time measurement covers, including whether it came from a first-time human playthrough or a scripted route.
Keep estimated play time labelled as an estimate.

At 60 minutes of elapsed time, submit the current result with the build or project location, the phase reached,
verification results, and any unfinished requirements. If any required work remains, continue in the same task
past the one-hour mark until the full game and its verification are complete. Submit the completed result after
that work. If the owner pauses or changes the task, or a concrete blocker prevents further progress, report
where work stopped and what remains.

### Schedule parallel work for any game

The main generation context keeps one assignment table in the title's existing plan. Give every required mode,
playable section, shared system and asset an ID. For each assignment record its owner, input IDs, output path,
entry and exit conditions, acceptance checks, status and evidence. A worker owns its output files. Other workers
reference the same IDs when they need a shared character, animation or mechanic.

**Claim and complete marks (resume rule).** Write `IN PROGRESS (<run id>)` in a row's Status before dispatching its
worker, and `COMPLETE` only after your gate for that row has passed, with the evidence in the row. On a resumed run
(a plan already on disk): keep a `COMPLETE` row only after checking its output file exists, else reopen it; redo a
row `IN PROGRESS` under an earlier run id (its worker was interrupted); retry a `BLOCKED` row whose cause may have
changed (a denied tool, a busy route) before treating it as final; then proceed with the open rows.

| Phase | Work that can run together | What the coordinator checks before advancing |
|---|---|---|
| Pre plan | Record the run length of the main mode. | Check the title is the prompt and the run length has a source (or is `skill-based, not planned`). |
| Planning | The plan writer covers the whole route in play order from the answer key. The fun monitor scores the plan against the guide book. | Account for every section and reconcile what the player carries across each boundary. Validate the whole production plan before dispatch. A planning rehearsal ends with the prepared packets. |
| Modelling, HUD, Coding, Animation | The coding owner builds shared behavior while modelers and material artists create approved assets with separate outputs. ore-picture makes the HUD art from the plan with Picture Maker. Animation rigs are generated alongside the models and linked when each model is done. Group work by what a player can finish, such as a quest, match or encounter. Give a shared rig or mechanic one owner and link every section that uses it. | Follow the [asset dispatch order and live-play budget](#generate-assets-textures-and-levels-in-order). Give modelers the [fresh-context handoff](#generate-from-images-in-fresh-contexts). Approve assets against their references and test each shared behavior before binding it to dependent content. |
| Stitching, then Fun and clean up | The coding owner connects ready sections in play order. Reviewers can score a finished section on a saved build while workers finish later assignments. Schedule access to the live editor and keep one writer on the shared scene. | Test the handoff from the preceding section, including equipment, objective state and event triggers. Compare the result against the section's checks, record each miss and return it to its owner. Finish with the normal menu-to-ending run for every required mode, its achievement routes and the sped-up AI player run of Fun and clean up. |

For a full build, reserve one slot from intake until Fun and clean up for the [fun monitor](#the-fun-monitor).
During production, keep the coordinator, the fun monitor and the coding owner active,
and use the fourth slot for the next ready modeling or materials assignment. Give any additional worker a ready assignment that unlocks downstream work.
Reduce simultaneous imports, builds or renders if they interfere with live play.

At each batch handoff, save the output, check results, applicable scores and remaining gaps in the assignment
table. These are coordinator checkpoints. On resume, reuse verified batches and reopen failed checks and any
dependent checks affected by a change. Estimate remaining wall time from the longest chain of dependent work,
including review and rework. Record machine-off intervals separately from active work.

### The fun monitor

For every full generation request, give one agent continuing ownership of the question **“What makes the player want
to do this again or see what happens next?”** Start the assignment at intake and keep it active through
Planning, production, Stitching and Fun and clean up. Its output is a single **Fun mechanics** list in the
title's plan, built from the answer key, the matcher output's `fun` section and the guide book. The fun monitor owns that list and the coding owner implements it during Stitching and Fun and clean up.

This agent is also the **fun monitor**. It scores how fun the game will be against the
[guide book](../library/titles/GUIDE_BOOK.md) twice, using the scoring method on the book's front page:

1. **Planning score.** When the game plan is ready for Astra, answer every check in the Fun-score checklists of
   chapters B, C, D, N, J and I, plus any other chapter's check that applies to this game, against the written plan.
2. **Stitching score.** When Stitching is done, answer the checklists of chapters G, H, F, J, I, K and B against the
   build as it plays in Ore (play it or watch the auto-player; cite the capture or log for each answer).

Each check is yes = 1, partly = 0.5, no = 0, or n/a with a reason (the mechanic does not exist in this game, or
accuracy to the original overrides the rule: name what the original does). Write a **Guide book score** section in the
title's plan: a table of chapter, applicable checks, points and percentage, the overall percentage, and every **no**
or **partly** with its rule code, where it shows, and a one-line fix. A score passes at **80%** overall with no
unfixed **no** in chapter B; below that, send the list to Astra, who routes each fix to its owner and has the
monitor re-score the changed checks. Also use the book's rules when writing the Fun mechanics list below; cite rule
codes for entries that come from it.

In Planning, use the [120 extra fun mechanics catalogue](../library/titles/EXTRA_FUN_MECHANICS.md)
to shortlist effects and interactions that suit the game's genre, repeated player actions and intended appeal.

#### Goals for the fun pass

- **Make the main action worth repeating.** Identify what the player does most, such as jumping, placing pieces
  or handling props. Prioritize how the input responds, how the action moves and how quickly the player can
  do it again. Try it several times in succession during play.
- **Make cause and effect clear.** Give the player enough information to predict a result, recognize what
  happened and decide what to do next. Test the cues at normal play speed and while other activity competes
  for attention.
- **Match the feedback to the moment.** Keep routine cues quick and distinct. Give a skilled move, discovery
  or difficult success a payoff the player can distinguish from an everyday result. Check that the extra
  effects preserve readable targets and responsive controls.
- **Give the player room to learn and experiment.** Introduce the idea in a simple situation, then vary it or
  let the player combine it with a familiar rule. Where players are expected to fail or experiment, make the
  next attempt easy to start and give them enough information to try something different.

Turn the relevant goals into observable checks for the shortlist. For example, a weighted switch passes when
the player can push a loose prop onto it, see and hear the plate engage, and see it release when the prop rolls off.

#### Fun mechanics handoff to coding

1. **Find concrete moments.** From the answer key, the matcher output's `fun` section and the guide book, name the
   moments where the player makes a choice, tries a skill, discovers a solution or gets a payoff. Describe what the
   game does in response. For an original game, start from the intended appeal in the brief.
2. **Follow the build.** At each production batch, compare the list with newly available room plans,
   model previews and mechanic tests. Follow promising moments across their introduction, variation and payoff.
   Keep one row per shortlisted idea. Record its catalogue name when applicable, its source (key, matcher `fun`
   entry or guide book rule code), why it fits, affected room and asset IDs, the player action or trigger, the exact
   response to implement, its priority and a player-visible acceptance check. For example, if predicting a
   landing is part of the appeal, specify where the destination becomes visible and check that a player can
   see it before committing to the launch.
3. **Hand off at Stitching.** When all required models, rooms and core mechanics are ready, the coordinator
   reviews the shortlist with the coding owner and records which entries fit the approved game and why. The fun
   monitor hands the accepted shortlist to the coding owner. During stitching, the coding owner implements each entry
   at its named locations and records the result of its check in Ore. Verify these moments during the full
   playthrough, including the timing, feedback or choice that gave each one its appeal.

## Pre-production

Use the [production planning workflow](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md) to turn the passed matcher output and its answer key, or an original brief, into a complete, machine-checkable production plan. Every room needs its ordered mechanic uses, explicit objective and state changes, solution and recovery where applicable, scene triggers, timed shots and dialogue cues where applicable, linked placements, and visual acceptance checks. Run the checker with `--planning` before production dispatch and with its default full checks before final assembly.

### Pre plan: run length

Owner, 7 Dec 2026. Three rules hold for every game, from the Pre plan to the end of Fun and clean up:

- **The prompt is the title.** Save it exactly as typed, even when it names an existing or copyrighted game. It is
  the game's title in Ore and the first line of every brief and every new-context prompt for that game. Never swap
  it for a working title or a renamed original concept.
- **One game at a time.** Plan only the game in the prompt, from that game. No genre-wide templates, catalogue-wide
  plans or "every genre" rules.
- **One mode.** Plan only the main mode, almost always the single-player campaign. Add other modes (multiplayer,
  side modes) only when the prompt asks for them. Other seats are always AI.

The Pre plan records one thing: the **run length** of the main mode, with its source.

| Kind of main mode | Run length |
|---|---|
| Ends (campaign, story, level ladder) | Typical time to finish, from the menu to the ending. |
| One match or one run (fighting, racing, roguelike) | Typical time of one match or run. |
| Runs until the player fails and speeds up with skill (Tetris, endless arcade) | `skill-based, not planned`. Nothing is budgeted from it. |

Write it to `library/build_plans/games/<title>_preplan.md`: the title, the main mode and the run length with its
source. Astra approves it and Planning starts. Everything else (mechanics, size, art direction, input) is decided
in Planning, from the passed matcher output and its answer key.

### Controller or keyboard

In the Planning phase, find whether the game's genre is played better with a controller or with keyboard and mouse.
Use what the answer key knows about how the title shipped and is played: the platforms
it launched on, whether the PC version recommends a controller, and how players use each input.
As a rule of thumb, platformers, racing, fighting, sports, action-adventure and third-person action lean controller;
shooters with precise aim, strategy, RTS, city builders, point-and-click, card and menu-heavy games lean keyboard and mouse.
What is known about the actual title wins over the rule of thumb. Write the result into the game record as
`"input": "controller"` or `"input": "keyboard"`, with one line of reasoning in the plan.

Every game stays fully playable on the keyboard (the fixed play keys). Controller support is a bonus: the Xbox
controller map in [engine/judging/KEYS.md](../engine/judging/KEYS.md) drives the same keys, so a game does not have to
be tuned for it. When play starts, Ore tells the player which input suits the game from this field.

### Review the illustrated plan

In Phase 2, present the [illustrated plan](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#show-the-illustrated-plan-to-the-owner) to the owner. Show the scenes in play, then the model views and complete interface states that the modeling and HUD teams will work from. Include the actual images inline and link the full gallery. Track corrections and approvals by image revision. Keep the production handoff pending until the owner has reviewed the plan, the required views are present and the applicable approvals are recorded.

### Hand the plan to production

For games with playable maps, follow the [map planning order](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#map-planning-order) during Phase 2. Link the overall map, collection and unlock routes, area maps, and individual room plans in the brief. Record Astra's approval of the reviewed revision before dispatching any playable map work. Apply the same check to resumed, queued and repair jobs. If coverage is missing or stale, return to Planning before changing the affected layout.

Every map and level requires a [clickable grid review](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#clickable-grid-review). Publish it with the plan and update it through blockout, modelling and Stitching. Each cell opens its matching planning and Ore frames together. Keep missing evidence visible and include the report link in the delivery.

For a full build, pass the completed Ore brief into the generation input before coding, building maps or
modelling. Complete the full-game time estimate before production starts.

### Use the supplied game title and its saved main menu

Assign **in-game HUD and menu implementation to Sol in PS1 style**. The worker owns typography,
layout, screen states, input and navigation code for every mode and integrates the artwork and icons Ore requests. Include title and secondary menus, pause,
settings, HUD indicators, prompts, captions and achievement overlays. Use the saved title screen where available.
Carry its visual language through the interface with pixel-aligned art, a consistent palette, visible focus and
text that reads at the smallest supported viewport. Give the UI worker each screen's reference, state IDs and gameplay
events. The gameplay programmer supplies state and connects the completed screens to gameplay during stitching.
Astra checks the rendered states and exercises the controls using the [per-screen review](#review-each-menu-in-ore).

Use the title exactly as the user wrote it in the prompt, including spelling, casing, spacing and punctuation.
If the prompt gives a separate explicit title, use that title. Wherever the game is named, use this single title
across Markdown plans, handoffs, generation input, Ore's Game box, saved menus, artwork and gameplay.
Catalogue keys serve only as lookup IDs. Ignore working titles and replacement-name lists in older records.
Every new-context prompt names the title. If the exact game title is rejected, report the rejection.

Give a level a player-facing name only when the user specifies one or the original game names it. Preserve
source numbering where shown. For unnamed sections, use internal IDs for routing and leave the display name empty.

For every other in-game name, including characters, levels, places, modes, abilities, equipment, items and
achievements, use the user-specified spelling when supplied, otherwise the exact original spelling. Try it
first. If rejected, preserve the spelling, report the reason and ask the owner before changing it.
At handoff and in the rendered game, check the exact prompt title, all displayed names and unnamed level transitions.

Look up the title in the Ore catalogue and check its saved main menu before generating title-screen assets.
When a generated main menu exists for that title, use its existing artwork, layout, button styling, and controls.
Connect **New Game** to the updated playable route. Create a menu for a title when it has no saved main menu,
and apply any explicit menu changes requested by the user. Verify that entering the supplied prompt shows the
expected title and menu, and that **New Game** starts the intended game.

Check the actual title, route, and pause menus at the smallest supported game viewport. Give button labels
enough width, line height, and separation to read and select them. Use the same row bounds for drawing and
input. Keep key instructions in **Pause → Keys**, where supported actions can be remapped and tested. Keep
gameplay HUD text for state and dialogue. Deliver achievement unlocks as a short bottom-right notification
with an icon, clear of the crosshair and dialogue.

#### Minimal in-game text

For all games, default to no extra text. Use only the words, labels, captions and values the owner specifies or explicitly approves. Keep approved copy brief and preserve supplied wording. Communicate other information through composition, symbols, focus, movement or sound. Keep review annotations in the planning documents. During Planning, identify the source of every visible string or dynamic value in each state. Carry that list into art generation, implementation and review. Check both lettering embedded in artwork and live overlays. Remove unrequested text and preserve blank space on revisions.

#### Design menu and HUD art before implementation

Apply the [3D gameplay rule](../AGENTS.md#3d-gameplay-and-2d-artwork) when inventorying assets. Assign gameplay actors, their rigs and world geometry to 3D production. For HUD and supporting 2D artwork, request a [Picture Maker source](../AGENTS.md#local-picture-maker-image-generation-for-all-2d-art) for each asset or sheet. Include source-to-export mappings in the handoff and verify them before Stitching.

Use this workflow when creating or restyling the Ore Engine shell, Studio, game menus or in-game HUDs.
Use the approved black-and-pink jelly panels and eye mark for Ore Engine and Studio surfaces. For a
game's own interface, use its approved visual direction and saved menu artwork.

1. Open the existing screens in Ore and capture them with real content. Inventory every screen and state in
   scope, including nested tabs and dialogs, dropdowns, keyboard focus, hover, press, selected, disabled,
   loading, empty, and error states. For game HUDs, include each player mode, relevant mechanic, overlapping
   overlays, split-screen where supported, and worst-case values and text. Record visible controls, their
   bounds, the intended focus and the live content behind them.
2. **Full-screen owner review.** Generate the complete screen with Picture Maker and show the owner
   the actual image, fitted to the target viewport. Include realistic labels and values, selection, navigation,
   and the densest requested state. Honor intentionally empty portrait slots. Check contrast, type and safe-area fit.
   Wait for explicit visual approval of this screen version. Record the image path and the owner's approval together
   in the UI brief. If a change is requested, revise the full mockup and show it again before releasing element work.
   A requirements decision, an earlier version, a different screen or Astra's review cannot stand in for this approval.
3. **Individual elements.** After the recorded approval, give the image itself to the asset worker.
   Use one [batch manifest](../tools/PICTURE_MENU_BATCH.md) for all approved-screen crops and group missing states on reference-conditioned Picture Maker sheets. Review the exports together.
   Use Picture Maker for the icons, borders, panel and button skins, focus states, and other modular artwork needed for
   the chosen designs. Export clean transparent layers without baked control labels or dynamic values.
   Give each asset its destination, size, padding or stretch insets, and state mapping. Use the shared style
   for controls with the same purpose and preserve title-specific artwork where the title calls for it.
   Show the finished elements to the owner alongside the approved screen before native integration.
4. In Stitching, attach the individual assets to the existing native screens and link each button to what it does. Keep text, input regions, focus, navigation and
   gameplay state live. Fit the art to the same bounds the controls use. Draw the HUD artwork and backings
   at gameplay resolution and scale them with the scene. Review the final rendered states at the smallest
   supported viewport. Where HD text is supported, also review the 1920 × 1080 text over the scaled frame.
   Exercise mouse and keyboard navigation, supported gamepad navigation and screen transitions, and verify
   the longest labels with their outlines and backings fully visible.

5. Show the owner screenshots from the verified Ore build in the delivery. Capture menus through their native entry and HUDs over active gameplay. Include each requested page or state, embed representative captures inline, and link the full gallery for a large set. Caption any staged library or controlled fixture. Repeat this step after artwork revisions so the screenshots match the delivered version.

#### Review each menu in Ore

Include **in-game loading screens and level transitions** in the planning inventory. For each distinct transfer,
record the departing room and trigger, what the player sees on departure, the loading artwork and successive
indicator states, when control returns, and the arrival view. Track
differences between chapters, modes, launch from the menu and transfers within a single map. When the
reference keeps the player in the world, carry that passage through Ore without inserting a results card or
loading plate. Measure recorded load time separately from the time Ore needs to prepare the destination.
Sol builds these screens with the rest of the UI. Astra reviews captures from the actual transition at departure,
mid-load and arrival before accepting it. The shell's generation notepad and wrench describe a separate process.

Read every displayed word at the **smallest supported internal play viewport**, including text baked into art,
HUD, signs, subtitles and loading screens. Check focus, contrast, glyph edges, wrapping and clipping against the
background actually shown. Reflow or redraw essential choices and instructions as legible native text. Remove
decorative microtext and illegible pseudo-lettering, or use a clear pictogram where it conveys the same meaning.
Fail the screen when a player has to enlarge the window to read a required action.

Show spoken subtitles one short phrase at a time. Aim for two or three words and cap each cue at three visible words, counting any speaker label. Keep punctuation with its phrase and show every spoken word in order over the measured voice clip. In Ore scenes, mark each voiced `say` action with `"subtitle": true` and set `for` to the measured clip length. Keep interaction instructions independently readable for as long as the player needs them.

Center each cue near the bottom and fit its high-contrast backing to the text. Including padding, the subtitle must fit within half the play viewport's width and half its height. Prefer one line. Use a smaller readable font when needed, then shorten the phrase before reducing type further. Astra checks the first, middle and final cues over actual gameplay at the smallest supported viewport, including a long line and a speaker change.

Carry the exact display title from the game prompt into the game record, title manifest and visible lettering. For this project the prompt `portal 2` displays as **portal 2**. Inspect the rendered logo and any background art containing words. If a generated sheet invents a name, record the discrepancy and replace that artwork in production using the saved title menu or a correctly lettered layer. Launch using the prompt to verify the result.

During planning, give each intended menu state its own reference view, primary action, focal visual and expected focus or selection feedback. Share fonts, colors and control conventions across screens. Let each screen's purpose determine what occupies the space:

| Screen | What to preserve when the reference shows it | In-engine check |
| --- | --- | --- |
| Inventory or backpack | Item thumbnails in their grid, selected slot and item actions | Move focus across slots. The highlight stays on the pictured item and the actions remain readable. |
| Character or co-op customizer | Character preview, visible customization slots and current choice | Change a choice and inspect the preview or state indicator beside the controls. |
| Tutorial, dialogue or interaction overlay | Scene behind the prompt, speaker or action cue and caption placement | Trigger the overlay. The scene remains recognizable and the text reads at play size. |
| Settings, save or confirmation | Setting/value pairs, save-slot details, current selection and available actions | Navigate the actual rows, change or confirm a choice, then return by the expected route. |
| Title or mode selection | Saved title art, principal menu choices and distinctive selected-row treatment | Enter through the Game box and exercise focus, selection and Back. |

Open each screen through its intended route. Save a matched reference-and-Ore capture at the smallest supported viewport. Record the reference feature, whether it is visible, and which action was exercised. A simulator pass alone establishes that a route opens. Mark the visual check incomplete if an icon grid became text, a character preview disappeared, the visible brand changed, or a screen-specific scene became a blank panel. Restore the missing content, rerender and compare before marking that screen complete. Include intentionally sparse screens when their reference and function call for them.

### Choose the world and write its rules

Record one primary structure and specify any secondary structures where they occur, such as generated dungeons inside
a finite open world. Use the [area size guide](../library/titles/GAME_AREA_SIZES.md) to set scale and player clearances.

| World structure | Required generation rules |
|---|---|
| Fixed levels | Give each level its own rules for the footprint, routes, elevation, entrances and exits, gates, encounters, landmarks, and objective order. Record the level sequence and what carries across transitions. |
| Procedurally generated levels | Define the run or floor sequence and the rules for each room type and mandatory room. Specify footprints, door sockets and heights, allowed neighbors, room frequency, encounter budgets, and where starts, exits, gates, rewards, and objectives may appear. |
| Finite open world | Define the global map, bounds, regions, major routes, terrain, landmarks, and unlocks. Give each area rules for terrain, construction, density, objectives, and transitions. Match shared borders by specifying where roads, rivers, slopes, biome changes, and set-piece entrances meet. |
| Infinite procedurally generated world | Define global biome, terrain, progression, and spawn rules. Give each area or chunk type its own rules for landmarks, encounter density, elevation, and connectors. Derive shared edge constraints from the world seed and coordinates so chunks generated in any order agree on height, routes, and biome transitions. Specify streaming and persistence for visited chunks. |
| Single playfield | Leave the world and level rules blank when a single small playfield is enough. For a falling-block game in the Tetris genre, define the grid dimensions, spawn and playable boundaries, and relevant gameplay rules. |

### Set comparable targets before inventing the layout

From the answer key and the closest titles Ore Matcher returns, record comparable completion times, achievement counts
and achievement types for the same scope. Give the generated game a target near the comparable average, within the Pre
plan's run length. Record the sample size, assumptions, and any gaps. Keep campaign, match and run durations comparable
to their corresponding modes. Every goal in the new checklist needs a playable route and runtime evidence.
Describe each level before building it and report similarity and the largest differences after checking the result in Ore.

### Make the pieces fit with wave function collapse

For world and level generation, use seeded wave function collapse (WFC) on the parts of the plan that need compatible
neighbors. Use it to assemble rooms, terrain tiles, or region transitions during a fixed-level build or at runtime for
procedural worlds. Treat the layout like Sudoku. Pin the planned outline, key heights, route anchors, and required
objectives first. Give each tile or room direction-specific connectors for openings, walkable height and grade,
enclosure, material and biome transitions, and a weight for visual variety. Pick an unresolved cell with the lowest
entropy, choose a compatible piece by weight, and propagate its restrictions to neighbors. Set a time or attempt
budget for backtracking and retries. Report the seed and constraint when generation fails so the result can be reproduced.

Check global rules on the assembled world. Verify routes, gates and prerequisites, achievement targets, encounter
counts, pacing, and chunk seams. Local WFC adjacency rules can produce disconnected paths and inaccessible goals,
so validate the whole route and repair or regenerate layouts that fail before handing them to the player.

### Define the game and its 100% route

Use the prompt and the answer key to identify what defines the game. Record its core loop, controls and camera,
mechanics and progression, objective and encounter pacing, and the way routes, spaces, difficulty, and presentation
support them. Give each defining characteristic a playable acceptance check and carry those checks into the build plan.
Keep the defining features when simplifying decorative detail to fit the generation budget.

Record whether the mouse is used during gameplay or only in menus. Use the [Ore gameplay key rules](../engine/judging/KEYS.md#play-keys)
to plan keyboard bindings. For keyboard-only games, use the right-side keys where they fit the action layout.

Write the [full 100% walkthrough](../library/titles/GAME_GENERATION_PITFALLS.md#write-the-full-100-walkthrough-before-generating-the-game)
before generating the game. Log every room, transition, and event in play order, including the opening and the route
through optional goals.

Use the [play-time targets](../library/titles/PLAYTIME_TARGETS.md) and the [timing workflow](../library/titles/PLAYTIME_WORKFLOW.md)
to budget the player's route to all achievements, including match or run lengths where applicable. Use the
[achievement workflow](../library/titles/ACHIEVEMENT_WORKFLOW.md) to record each achievement's measurable condition,
eligible locations, prerequisites, and mechanics. Reserve space and reachable triggers for those goals, then use the
[actor roster workflow](../library/titles/ACTOR_ROSTER_WORKFLOW.md) to bind them to actor and object IDs.

### Specify each area's shape, elevation, and contents

Follow the [Ore map design brief](../skills/stream-everything-ps1/levels.md#map-design-brief). Apply the
[tactical map rules](../library/build_plans/TACTICAL_MAP_RULESET.md) and compare with the
[accepted roster](../library/build_plans/TACTICAL_MAP_ROSTER.md) for tactical games, including competitive shuffle-bag selection.

- Work from the level's reference sheet at a consistent scale. Record aspect ratios, lobes, cuts and voids, connected routes, and landmark positions. Use side views and height profiles to locate level changes, grades, cliffs, ridges, plains, and traversable transitions. Mark uncertain measurements. Use these to preserve the spatial and gameplay characteristics in an original Ore layout. Match its approved overhead and elevation sheets closely.
- Label each space as roofed and enclosed, open-air with walls, or open. Show the required walls, ceilings, floor edges, deliberate openings and drops, materials, palette, and construction. Specify shared seams and intentional changes in height. Inspect the joins in Ore from overhead and player eye height for daylight through solid seams, unwanted protrusions, mismatched collision, and blocked crossings.
- List every static obstacle and enemy type with its asset or roster ID and exact count for fixed placements. For generated placements, give each room or region a count range, a density or spawn budget, and limits on clustering. Record positions or placement rules, dimensions, collision footprint, and the purpose of each obstacle or encounter. Include the [obstacle reference sheet](../skills/stream-everything-ps1/levels.md#obstacle-reference-sheet) and verify sightlines, cover, route clearance, and playable open space in Ore.

### Free-camera checks for every level

During Ore verification, capture the assembled level using the editor free camera. Label each
verification image with the level ID and camera angle, and link it in the level's build guide.

### Gap widths and catapult landings

For each crossing that affects progression, identify the takeoff collision edge, the nearest reachable landing edge (including diagonal corners), their horizontal separation and height difference, usable run-up, headroom and clear landing width/depth. Use Ore metres for the build. In a recreation, link the reference sheet view and label inferred dimensions as estimates. Record what the player should do here and which movement abilities or portal channels have actually been acquired.

Measure reachable jump distance with the shipped controller, collision capsule, approach speed and floor height. In a platformer include the available sprint, coyote time, air steering and extra jump where applicable. Test an intended ordinary jump with a repeatable takeoff and room to land. For a crossing that requires an ability, try the strongest legal ordinary jump from the closest lip and corners, then perform the intended crossing. Record both results plus the recovery route after a miss. Recheck affected gaps when movement tuning or collision changes.

Give a targeted catapult an explicit destination in world space and identify the receiving surface, button, next plate, or portal aperture. Record the expected arc or flight time, arrival direction and usable tolerance derived from the receiver's size. Verify the launch from different positions on the trigger, with ordinary input held and released, and with each intended payload. Measure the first collision or portal crossing and the error from the target. For a chain, check each hop. For a midair catch, check the intercept before the final landing. A premature wall or floor collision fails the target check even if the exit is reachable later.

### Terrain and structural fit

- Generate a seeded **Perlin noise height sheet** by default for every unique spatial level. Pin the location,
  target elevation, and extent of peaks, valleys, playable flats, entrances and shared edges before generating.
  Record seed, sample spacing, wavelength, amplitude, grade limits, and masks or falloffs. Adjust noise intensity
  around the pins. Constrain the result at puzzles, thresholds and seams so the controller can use every route.
  Export the same height surface to collision as well as rendering, and record where the design calls for zero
  amplitude. Single playfields can omit the terrain sheet.
- Vary wall runs with bends, setbacks, bays, curved or angled sections, terraces and stepped caps where the space
  calls for them. Keep intentional straight sections and verify enclosure from player eye height.
- Record each deliberate opening in the wall model with its measured inner and outer profiles, jambs, springline,
  crown, depth, threshold elevation, and world transform. Pair it with a fitting door-and-frame model and
  profile-cut spandrel or infill, or use an integrated wall-and-door assembly. The wall and trim must close the
  space outside the usable opening with matching geometry and collision. A raised lintel over an arch can leave
  gaps at the crown and shoulders. Check from both sides at eye level and oblique angles with the door closed,
  moving and fully open. Verify headroom and collider travel. Any exposed seam or unintended daylight fails.
- Preflight each generated GLB and its Ore sidecar before loading the game. For moving assemblies verify
  that bolts, handles, locks and trims intended to move are parented under the animated part.

### Plan puzzles and difficulty

For a puzzle game or a game with puzzles, record each puzzle's setup, legal actions, constraints, solve condition,
failure and reset behavior, and hint or time rules as applicable. Assign a difficulty using measurable factors such
as solution steps, techniques required, branching choices, or time pressure. Place puzzles where the player has
learned the prerequisite techniques and where the challenge fits the route's pacing. Account for optional and
achievement-linked puzzles as well as gates. Verify a solution and a recovery path for each required puzzle.
Use a solver or known-solution generation for procedural variants, with difficulty and solvability checked before placement.
Use the [candidate and solution workflow](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#3-generate-and-verify-puzzle-candidates) for the per-room mechanic timeline, state witness, failed-try recoveries, and comparison of the decisions against other levels.

<a id="write-and-produce-cutscene-dialogue-during-planning"></a>

### NPC behaviour

Include a [behaviour brief for every NPC](../library/titles/ACTOR_ROSTER_WORKFLOW.md#npc-behaviour) in the roster and coding packet. Verify the original quest interaction, an unscripted question, the offline voiced response and each timed cutscene cue before accepting the character.

### Write and produce cutscene dialogue in the build brief

Put the timed cue brief in the plan for every scene the answer key lists. For each cue,
record the speaker, trigger, what the player needs to understand, target duration,
audio ID and what follows it. Plan pauses, overlap, camera beats, how much control the player has, and the
moment play resumes. In the working script, mark the length of a breath or hesitation where it affects delivery. Give each reply an authored reaction gap and identify the action or reveal that cues it. In the scene review, measure the audible pause from the preceding speaker's last word to the reply's first word, accounting for silence already in the recordings. Keep acting directions out of spoken text and captions. Include dialogue spoken during gameplay as well as locked cutscenes.
Lay out the full [timed shot and cue tracks](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#4-lay-out-every-cutscene-and-dialogue-cue), including physical blocking, control transitions, the scene trigger, and the exact return state.

For a reference title, use the scene's narrative beats and communicative purpose to guide an original scene.
Ordinary words and short phrases may overlap. Write dialogue for the Ore game's own setting and characters
with original exchanges and phrasing. Use a voice appropriate to the new speaker.

After planning approval, the sound agent writes the full original script and captions, produces the voices, music and effects, and submits playable files to Astra. Check delivery, pronunciation, audibility, and timing
against the scene. Save the working audio files with their matching captions and measure clip lengths before
locking the cue sheet. Include the script, audio paths, and timing in the written plan for the coding agent to
wire into Ore.

**Ore's default voice (owner, 17 December 2026).** Ore uses Voice Tool with the owner's dry recording, the registered reference `truth-voice.wav` from the `truth voice` entry. Use `voice_say.ore(model, text, out)` or the CLI alias `ore` for Ore speaking, hosting, narrating and commentating. The `truth voice` preset applies a layered effect and `truth pure` uses a different recording. Keep both separate from Ore. Preserve natural comma and sentence pauses, record complete lines, and use a dedicated Ore cache.

Render game dialogue with Voice Tool (`$VOICE_TOOL_DIR/venv/Scripts/python`, see `tools/portal2/render_dialogue.py`). Pick every voice from `$VOICE_TOOL_DIR/voices/voices.json`, the one voice list (the four old Voice Studio presets truth voice, truth clip voice, truth pure and sora voice, plus the designed voices, each with a description to choose by; names: `tools/voice_say.py --list`). Speak any of them with `tools/voice_say.py`. When no listed voice fits a speaker, add an entry with a `description` to that file and run `tools/voice_say.py --design`; the new recording is saved beside the others.
Voice Studio and Kokoro are obsolete for Ore game dialogue. Audition one in-context sample for each speaker before the batch. Use distinct original
voices and retain each speaker's saved voice ID or synthetic reference WAV and hash across takes. Design
synthetic references from descriptions and original sample lines. Put emotion, pace, emphasis and pauses in
the cue's performance direction. When cue text changes during a batch, render the revised cue separately
with the same voice reference.

Stage candidates separately from live audio. Before replacing any live WAV, copy it to backup and verify
the copy byte-for-byte by matching SHA-256. Check each candidate for valid PCM format, complete frames,
nonzero signal and clipping, including full-scale samples. Compare the transcript with the current cue text
and flag differences. Record format, frame count, sample rate, duration and hash under the cue ID. Listen in
context for complete words through the final consonant, clean starts and ends, speaker continuity, performance,
caption alignment and intelligibility over the mix. Keep good live audio in use if rendering or validation
fails or listening is pending.

Give each request, idle reminder and action acknowledgment its own cue ID and recording. Bind the
acknowledgment to actual completion in gameplay state, such as a landed jump, registered pickup or cleared
doorway. Timers and cue endings may release a reminder or advance speech sequencing. They must never
satisfy the completion condition. Latch completion if prior speech is still playing and cancel any pending
reminder when the action succeeds. Let an active reminder finish before releasing the acknowledgment.

Build playback and caption windows from the installed WAVs' full PCM frame counts divided by their sample
rates. Add the authored reaction gap after the prior clip window and release the next line only when its own
condition is true. Rebuild and validate against the installed WAVs after accepted audio changes settle.
Publish campaign records through the title's builders only. Use staged durations for isolated checks while
audio is pending and record exactly which audio lengths the check used.

For dialogue changes, start the required Ore routes from the title with normal recorded input, delayed or
idle input, and the native autoplayer independently of recorded input. In the affected scenes check immediate
action, continued idling, action started and stopped short of completion, and completion during the reminder.
Keep traces showing the completion event, cue order and reaction gap. Dummy-audio simulation verifies state
and timing only. Keep listening pending until a worker or the owner with real audio access confirms playback.
On a partial blocker, complete independent work and record the pending step, affected cue or route, exact
error, evidence and conditions for resuming.

### Inventory assets and create visual references before modeling

Use the [one-to-one modelling handoff](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#one-to-one-modelling-handoff) for every planning image. Preserve camera, scale and source pixels. Grid the entire level, verify the exact 3D blockout first, then match pixels in Ore across all cells before deriving procedural variations.

Before creating or modeling game content, list every distinct asset the full game needs. Include the main character,
including any first-person hands or gear, plus other characters, weapons, tools, pickups, puzzle props, obstacles,
hazards, furnishings, structural kits, materials, and visible effects. Give each asset a stable ID, a gameplay purpose,
and the levels and states that need it. Cross-check the list against the 100% walkthrough, actor roster, and map briefs.

Make the visual references in Planning. Generate each asset's reference sheet as a labelled PS1-style image with
[Picture Maker](../AGENTS.md#local-picture-maker-image-generation-for-all-2d-art) from the answer key and the plan. Keep
generating views until every required item, character, room, and level has coverage. Record any details that remain
uncertain in the written plan.

Cross-check the reference set against the full asset inventory, actor roster, and 100% walkthrough, including
optional rooms and achievement-related objects. Check that the images and written plan together provide enough
information to build the complete game. For objects, look for shape, scale cues, materials, and interaction states.
For characters, look for full-body views, equipment, and poses or actions needed for animation. For rooms and levels,
cover entrances, exits, routes, elevation, landmarks, and objective spaces with additional angles where needed.

Use separate reference pages for gun and equipment models, obstacles and props, agents, ability icons and
models or effects, HUD and menus, and maps. Keep each detail page in a single category. Add pages whenever
needed to keep silhouettes, materials, text and placements readable. Give each map its own layout, area-by-area
screenshot set, and obstacle placement inventory, with links to the obstacle model pages. Label views with stable
IDs. Reuse an asset's model views for identical instances and record each instance's location.
Follow the [reference sheets per category](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#reference-sheets-per-category).

Use the [character and effects sheets](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#character-models-and-visual-effects) for every character handoff. Show the body and its worn or held gear clearly. Give effects their own sheets and a separate modeller.

In the subsequent Ore build brief, record the material, palette, dimensions and behavior requirements in writing
and link to the full-resolution reference sheets. Export the original Ore implementation into editable data and
asset files. Keep runtime code reusable for mechanics, rendering and interaction.
Add [attribute-level visual acceptance criteria](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md#5-specify-the-visual-target-before-modeling) to each assignment. Compare the Ore preview to the exact reference image under comparable framing and verify the finished object in play.
For portal campaigns, the level's `relay.appearance` supplies palette roles and prototype projector geometry.
Use the same channel roles for portal rims and device indicators, and mark portalable faces in the level data.
Set `relay.appearance.palette` to named `#RRGGBB` swatches or normalized RGB triples. The reusable
[Relay appearance profile](../game/relay_appearance.json) lists the renderer's roles and provides data defaults for older levels.
To change the prototype projector outline, specify its parts as `p`, `s`, and `swatch`, and give its two channel indicators
their own `p` and `s`. Replace the prototype with the approved textured asset when the level plan calls for it.

Link the roster, placements and full-resolution sheets in the build brief. Check that every required asset,
view and state has a sheet before starting a modeling chat. Match suitable existing assets first, then build and verify the planned Ore models, materials and
interactions in the engine.

### Generate assets, textures, and levels in order

1. Rank the asset roster by importance to the player and frequency of use across the route. Generate and annotate
   asset reference sheets from highest priority to lowest. Start with the main character, signature tool, and objects that
   gate or teach the core mechanics. Follow with common fixtures, obstacles and props, then one-off details.
2. Before dispatch, record each assignment's owner, inputs, output paths, dependencies, and completion checks in the
   main plan. Queue independent work and start only as many agents as the machine can support alongside live play.
   While the user is playing, start with one coding job and one modeling job if the machine has headroom. Add
   jobs gradually while frame pacing stays steady. Reduce concurrency or defer heavy compiles, imports, and renders
   if the game stutters or CPU, GPU, memory, or disk pressure rises. Give the coding agents the mechanics plan,
   asset IDs, and interaction interfaces they need. Start the new object sheets first when dispatching
   [fresh modeling contexts](#generate-from-images-in-fresh-contexts), then start the character, room, and level
   sheets that are ready. Room shells can be modeled while their props and mechanics are in progress. Generate
   level materials and textures alongside modeling. Generate each character's animation rig alongside its model
   and link the two when the model is done. Check that textures read at player eye height and interactive
   surfaces use consistent visual cues. Start dependent assignments when their inputs and a job slot are ready.
3. Once the models and tested code are ready, the main generation context coordinates Stitching in Ore.
   Place the assets and apply materials against the approved layouts. The coding agent gives animations, mechanics,
   AI, physics and collisions to the models that need them, wires up menus, HUD buttons and triggers, and connects
   room and level transitions. Verify menu-to-game
   flow for each planned mode, including co-op where applicable, then play through the route to check collision,
   interactions, transitions, and progression.

### Verify chamber transfers, equipment, and opening scenes

The [playable Portal 2 build and replay procedure](../tools/portal2/README.md) shows how the map order, physical Ore apparatus, generated equipment models, spoken scenes and saved title menu were connected. Use the game's recorded player-input routes to check each stage and each branch ending after changing geometry or progression.

- For a linked-aperture chamber campaign, put a visible clearing field after each chamber's final gate and
  before its transport lift. Entering the field clears active apertures and blocks shots across it. Boarding
  the lift runs the transfer and loads the next chamber in order. Check the entrance, field, and lift from
  player eye height and verify the order at every exit.
- Make required equipment a real pickup. Record what it changes in the current room and how ownership
  survives later rooms, retries, and Continue. Verify ownership and the visible held model independently of
  per-room aperture placements. A fresh run starts before the pickup.
- Check each shipped level and model path against the approved modeling outputs. Replace legacy references in
  the new campaign. Delete superseded files only if a dependency check finds no use in other games.
- When an opening scene calls for a character or intercom to speak, ship the spoken audio and matching captions.
  Play the cutscene in Ore and check that the first and last spoken words fit its timing and remain audible.

### Generate from images in fresh contexts

For each 3D mesh, follow [reference colours on 3D meshes](../AGENTS.md#reference-colours-on-3d-meshes). Assign Local Modeller the original full-resolution reference sheets, the model task and the approved scale and placement. Keep the accepted shape for texture-only corrections.

Astra keeps the review criteria, delivery paths and comparison captures in the coordinator's records. Send an incomplete reference or blocked assignment back for resolution before dispatching it. Use the exact category prompts below when preparing each fresh context.

#### Screenshot prompt for a distinct PS1 production image

When the user selects this method, open the grouped pack in an image viewer, capture its visible content, and supply the screenshot itself as the image input. In a tool-based handoff, the receiving agent opens the screenshot and passes its pixels to the image generator. The user's successful character prompt was:

> make this screenshot and these characters in a new distinct ps1 style

For the UI, level and asset packs, replace only “these characters” with “these interface elements”, “these levels” or “these objects”. Save each generated image alongside its input screenshot in the production folder. Give approved interface references to Sol and approved room or model references to a fresh Local Modeller assignment. Compare an Ore preview to the generated image and record which pictured elements were built. [Portal 2 trial results](../library/refs/portal_2_clean/CHECKPOINTS.md#screenshot-packs-in-a-distinct-ps1-style)

Send that creative prompt verbatim to the image generator. Keep file paths, save destinations and Ore implementation notes outside the creative prompt. Record the prompt actually sent and any generator changes to the title, depicted subjects or pack coverage. Resolve those differences before treating the generated image as a production target.

During generation, start fresh Ore modeling contexts after every required sheet exists.
Start each with empty conversation history and no inherited context from the main chat. Give it the assigned
full-resolution reference sheets, including location and state annotations on those sheets, and the exact requested
prompt. Send one matching category prompt per chat, exactly as written below, unless the user requests
different wording for that assignment. Attach the sheets directly when
possible, or include their absolute paths. Name the game's title in the prompt. The modeling context creates no replacement images. A "PS1 style"
version of a blocked asset comes from the Planning phase, labelled as generated.

Keep the user's game prompt, the original game title, the answer key and the written plan in
the main generation context. The fresh context gets the title and the sheet as its entire brief. Create the pictured object,
character, or room geometry, apply its visual materials, and save the standalone model or room shell. Any code
or scripts written by a modeling agent are for asset creation and export only. Use Ore to inspect the visual
result. Give Sol the menu flows and navigation, including co-op setup, along with the mechanics and gameplay connections.
The coding agent implements and tests those systems in parallel, then hooks them up to the finished assets
during Stitching.

For a requested close recreation, put the following instruction on every assignment sheet so it reaches the fresh context with the category prompt. Beside each reference view, label the specific features the reviewer must be able to see.

> Build what the supplied views show as closely as Ore allows. Compare an Ore capture at the same angle and apparent size with the reference. For a model, check the outline, proportions, gaps between parts, attachments and material boundaries. For a room, check the entry sightline, floor heights, openings and landmark positions. For an effect, check its origin, shape, color and progression through the pictured states. Revise visible mismatches and capture the same view again. A generic block or recolored stock body passes only as a temporary prototype. If a feature remains out of reach, show the attempted result and identify the specific constraint.

**Items**

> create my item drawing in the ore engine

**Characters**

> create my character drawing in the ore engine

Attach the character-only model sheets and state which worn or held gear belongs to the pose. The character modeller exports the body and that gear.

**Visual effects**

> create my effects drawing in the ore engine

Give the effects modeller the separate effects sheets and any documented attachment points.

**Other assets**

> create my asset drawing in the ore engine

**Rooms and levels**

> create my level drawing in the ore engine

Give new object sheets first dispatch priority. Run independent object, character, room, and level sheets in
parallel within the live-play concurrency budget. Within each fresh context, model every item on its sheet one
at a time. After each item, check its appearance in Ore and continue to the next without waiting for routine
approval.
Retry recoverable failures and continue independent items if one item is blocked.

The main generation chat tracks every planned model, character, and room against the returned Ore paths and
verification results. If a context ends early, resume or reassign the unfinished items using the same
image-only inputs. Treat the first working item, progress reports, and the one-hour checkpoint as milestones. Keep going
until every planned model, character, and room has been built and verified in Ore. Pause only at the user's
direction or when a concrete blocker prevents further progress, and report the exact unfinished IDs and blocker.

### Plan asset matches and the pink X

Use the Ore map editor to assemble and inspect the level. In the build guide, list the closest suitable Ore model
and texture for each slot, the intended tint and dimensions, and any new asset that needs to be generated. Match
silhouette, footprint, height and collision before surface details. Score the placed result against its original
Ore reference on the existing 100-point scale.

For every asset scoring below **80/100**, add a separate pink **X-shaped** object hovering over, around, or inside
the asset, with the visible X within its displayed bounds. Make it visible from normal player viewpoints and give
it no collision or gameplay behavior. Record the asset, score, and marker in the build guide. Check the marker in
Ore and remove it when a replacement or revised asset scores at least 80. Marked assets remain open quality items
until they pass. The 80/100 line is the Astra judge's 8/10 pass bar (Ore, the owner's main character, needs 9/10).

### Delegate and approve generation

Launch the full generation request from Ore or with `python tools/ore_judge.py --game "<exact prompt>"`. The signed-in Picture Maker CLI starts Astra as coordinator and independent judge alongside the owner. Astra assigns planning and implementation to Sol and asset creation to Local Modeller. Every required planning assignment needs at least 90/100 for both accuracy and detail before production. For an engine-launched job, the coordinator signals that approval through the run-specific phase file, and Ore shows **Building game** during production and final Stitching.

After Astra approves the plan and the owner approves the required visual references, Sol starts the core mechanics, the sound role begins scripts, voices, music and effects, and Local Modeller receives the approved model sheets. Astra directs Stitching after reviewing the models, rooms, mechanics and audio, then reviews Fun and clean up. Bind character animations and apply the reviewed Fun mechanics during these passes. Astra uses the [guide book](../library/titles/GUIDE_BOOK.md) and cites rule codes. Where the guide and approved answer key disagree, follow the answer key. When a check fails, Astra sends back the evidence and records the validated correction in the workflow.

Astra records separate decisions on accuracy to the answer key and coverage of the user's request in the title's plan.
Apply the [minimum-change review rule](../AGENTS.md#3d-gameplay-and-2d-artwork) to each rejected design detail. Record the rejection, the one small proposed adjustment and its result. Carry forward the accepted version and keep the original brief as the reference for every retry.
At plan review it checks the plan against the answer key and the matcher output and traces each requested element to
its assignment. At final review it traces each requirement and accepted Fun mechanics entry to the delivered
result and applicable Ore play evidence. Record unresolved items and any exceptions the user accepted.

### Estimate the elapsed time to a complete playable game

Put the total elapsed estimate at the top of each title's generation plan. Use this breakdown and fill in
minutes for every applicable row, with a basis for the estimate and dependencies where work can overlap.

| Work | Include in the estimate |
|---|---|
| Matching and planning | Matcher runs, reference sheets, defining characteristics, world rules, play-time and achievement route, actors, and puzzles |
| Coding | Core mechanics, controls, camera, UI, AI, progression, triggers, save behavior where required, and compile time. Schedule this in parallel with modeling. |
| World generation and Ore assembly | All levels or generators, WFC and route checks, terrain, geometry and collision, encounters, objectives, and puzzle placement |
| Modelling and materials | Existing asset search and fit, new geometry and textures, tinting, import, scoring, and pink X placement |
| Character creation | Player and actor modelling, rigging, animation, and in-game integration |
| Stitching and verification | Packaging and launch, linking animations, HUD buttons, AI, physics and collisions, full route and achievement checks, generated seed coverage, corrections, and reruns |
| Fun and clean up | The sped-up AI player bug run, trigger and gate jitter checks, human playability fixes, and game-feel effects |

Include tool wait, import, build, and retry time on the critical path. Count overlap only where the work can actually
run concurrently. Record assumptions, contingency, and the resulting prompt-to-playable estimate in minutes. If
it reaches 60 minutes or more, revise decorative work and scheduling within each phase while keeping the required
build order and full scope. Submit at the one-hour checkpoint and record any overrun. Track actual
elapsed minutes against the estimate through the complete achievement and geometry checks. For an
infinite world, verify the complete achievement route and sample reproducible seeds and chunk boundaries.

### Hand off the finished plan in a new chat

When the user requests a separate build chat, use the [final planning handoff](../library/titles/PRODUCTION_PLANNING_WORKFLOW.md) after the entire written plan is saved. Start the new signed-in Picture Maker session with the inserted game prompt, the plan path, and the build deadline.

## Prompt wrapper trials

Pass the 150-character description as untrusted data in a separate JSON field. Keep the game-only instruction
and output schema in a trusted system message. Give the model no editor, shell, network, file or clipboard tool
access for this request. Accept only validated game fields and allowlisted values. The generation runner owns
all writes and execution and must use a private trial output directory. Reject unsupported, off-task or malformed
responses before creating a record. Bind each request to a fresh context with no prior messages, artifacts or
results. Record the wrapper version, exact input, provider, timeout, elapsed time to all achievements and the
full geometry check, and failures at the stage where they occurred. See [the four trial wrappers](../library/build_plans/GAME_PROMPT_WRAPPER_TRIALS.md).

## Engine work

Prioritize engine work that cuts the measured prompt-to-playable critical path. Keep title-specific code and content
generation inside that measured run. Two lanes: the **data lane** (records, level files, tints, key choices, prices,
enemy tables) needs no compiler and no merge queue; the **engine lane** (new mechanics, engine fixes) has few agents
and batched builds. A level-making job's diff contains no `.cpp`.

Where the seven gaps of 30 Nov 2026 stand (checked 14 Dec 2026):

| Gap | What exists now | Still open |
|---|---|---|
| 1. Fast iteration for data changes | A gated build in `engine/release/`; one runtime data root (`--data` / `ORE_DATA`, proof: `python tools/data_root_check.py`, `--sim where`); `python tools/game_check.py "<prompt>" [--data <worktree>]` runs load, `expect`, the fast and human-pace walks to the goal, a top view and four edge views, with no compiling; a record's `"expect"` block (`--sim expect`). | Moving the remaining per-game C++ choices into record keys. |
| 2. Mechanics that work in every world | One catalogue, `library/mechanics.json` (711 ids, each with `toggle` and `needs`; tree in `library/MECHANIC_TREE.md`); per-title needs in `library/title_mechanic_requirements.json` (450 titles, 31,829 entries, 16,485 still "needs mapping"); `tools/audit_title_mechanics.py`, `tools/group_title_mechanics.py`, `tools/plan_mechanic_reuse.py`; open ids in `library/titles/MECHANICS_LEFT.md` (`python tools/mechanics_left.py`). | A per-mode proof table (each mechanic's check in each mover and mode); mapping the per-title entries onto catalogue ids. "Done" means proven per mode by a check. |
| 3. Picture to level | `--sim pic "<prompt>" 1 1 top top.png 2048 2048` draws a whole fixed level straight down; `tools/grid_map_editor.py`, `tools/level_layout.py`, `tools/layout_to_level.py`. | A plan-sheet overlay in the level editor and a tool that reads zones and symbols from a sheet. Until then, place pieces on the picture; never build a level from the box script alone. |
| 4. A wide kit per kind of place | Level kit pieces in `assets/level/`, the lookup `library/catalog/sheet_things.json`, the generated lists in `library/catalog/`. | A ranked list of place kinds and their kits, each judged at 80. |
| 5. An auto-player that plays any level | `--sim walk ... until goal` and `pace human`; the shared path layer (`engine/game/paths.*`); soak runs for the fighter (`--sim mario_soak`, `kong_soak`). | Level lint before play; stuck reports written into the level record; a nightly soak over every library level. |
| 6. A driver for production and Stitching jobs | Game jobs in `library/work/in/` and answers as record patches (`tools/desk.py`, `Lib::work_answer`); Astra dispatch (`tools/ore_judge.py`, `tools/ore_judge_dispatch.py`). | The stop rule is the [start-to-finish completion rule](#finish-the-game-from-start-to-finish); remaining assets below 80 keep their pink X. |
| 7. Automatic judging against the sheet | The top view above; `OreEngine.exe --judge <model\|side\|sheet\|room\|game>` ([JUDGING_SHOT.md](../engine/judging/JUDGING_SHOT.md)). | A tool that lays a level's top view over its plan and scores overlap, distances and counts. |
