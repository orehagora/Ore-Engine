# hollow knight — original Ore campaign plan

## Scope and design

**Owner's theme correction.** The districts form an underground insect kingdom. Reed, the speaking inhabitants, enemies and bosses are insects with recognizable anatomy, movement and silhouettes. Interpret the existing hydraulic puzzles as structures built or inhabited by the colony, using chitin, silk, roots and stone. The earlier industrial design description below records the route and repair mechanics. Preserve the bug theme in every visual handoff and check it in the live gameplay view.

Build the floodworks as a 3D world viewed from the side. Reed, the speaking cast, regular threats and bosses require animated 3D models. Author platforms, mechanisms, equipment and district architecture as depth-bearing geometry with matching collision. Use generated 2D paintings and portraits for interface illustrations, references and material work. Follow the [3D gameplay acceptance check](../../../AGENTS.md#3d-gameplay-and-2d-artwork).

A side-view action exploration campaign set inside the suspended floodworks of an arid plateau. Water has collected in the wrong side of the structure as it tilts. The player is Reed, a municipal courier who carries a hand crank and wears an asymmetric yellow rain cape. Reed must find out which route can safely drain the hanging reservoir and then carry out the chosen release while the apparatus is moving. The hub is a moving inspection carriage. Each major repair changes where it can stop. Pressure, lift, and drainage are physical systems players can observe and use across the world. Original plot, art, room graph, actors, and encounter choreography.

Single-player main mode. Target from approved preplan is 27 hours for a first main-story completion, subject to normal-input timing. Keep optional completion time separate. The budgets below are design targets, and only blind input runs will establish whether the rooms support them. Initial implementation plan is one title record and existing Ore systems for movement, graph, traversal, shared combat, dialogue, stages and saves, with constrained extensions to bridge verified gaps.

## Progression and section budget

Every right-hand route entry is a two-way connection once opened, except specified passages that retain a local return lever. The carriage becomes a fast-travel endpoint when Reed traverses the connecting service route, and respawn always returns to a lit inspection plate in the same region with persistent milestones retained. The main circuit has five equipment milestones, two exploration branches, three order-independent commissioning objectives after equipping, and a final multi-stage release.

| ID | Region and exterior silhouette | Main objective and next links | Minutes |
|---|---|---|---:|
| 01 | Receiving Deck, exposed zigzag gantry with high fins | Deliver dispatch, learn movement and crank strike. Unlock 02 via pressure test | 30 |
| 02 | Carriage Spine, diagonal inclined rail under canvas | Restore the carriage, meet dispatcher Vale. Reconnect 01 and open 03 | 45 |
| 03 | Sorting Drums, staggered horizontal shells with sloped walkways | Learn how to read motor tells. Clear the loaded drum and take the spring-line. Opens 04 | 80 |
| 04 | Tension Terrace, stair-step roof against open sky | Spring-line across long cuts. Use the leeward bypass to head for 05 | 80 |
| 05 | Wind Index, narrow tower with fans at offset heights | Reposition counterweights, earn a grip clamp. Open the junction to 06, 08 and 09 | 100 |
| 06 | Blue Ledger, floor wells between tiled gauges | Move route plates and observe flood elevations. Gives the survey direction and opens 07 | 85 |
| 07 | Upper Baffle, stepped ridgeline with braced teeth | Reach the intake float and raise the bypass. Open the Baffle local return | 100 |
| 08 | Thermal Gallery, low switchback shell of copper veins | Redirect hot air with safe shutter cycles. Retrieve foil sail. Return to 05 or enter 10A solely from 08C with sail | 110 |
| 09 | Dry Orchard, a broad indoor terrace of bent pipe trunks | Restore water to drought beds, unlock the side route to 11 and replenish supplies | 80 |
| 10 | Glass Lift, long broken incline crossed by two elevator runs | Foil-sail on moving air, install 10B06 spring serial at 10C05 and set lift_cleared to unlock 12 | 110 |
| 11 | Lower Siphon, deep alternating wall alcoves | Drain low galleries and recover flood boots. Connect 13 and unlock access to 12 only once lift_cleared | 110 |
| 12 | Bell Basin, broad hollow fan crossed by stepped lock islands | Traverse alternating flood states and supply the first release route. Connect 13. Access to 14 remains solely through 13C | 125 |
| 13 | Service Loom, horizontal split trench threaded with return rails | Rewire the line exchange and obtain the bypass fork. Rejoin 12 and unlock 14 | 110 |
| 14 | Split Reservoir, two sloped bays with dissimilar gate controls | Route choice via safety tests, then synchronize discharge plates. Unlock 15 | 115 |
| 15 | Pivot Crown, unequal terraces hung on rotating ribs | Use clamp/line/sail under load, shut the failed automatic gate and open 16 | 120 |
| 16 | Dropwork Court, descending switchbacks returning toward the sky | Survive a three-stage release, with checkpoints between stages. Unlock 17 | 170 |
| 17 | Field of Flags, stepped outside platform facing the changed valley | Confirm the selected release, close dispatch, ending and credits | 50 |
| | | Total route and objective time | 1620 |

The upper and lower branches can be explored in parallel after 05. Early equipment cues echo in later challenges. Main-story objectives flow through both branches, with each milestone valuable independent of route order. Optional loops return to existing carriage stops and yield time savings, integrity tags, optional loadout modules, or repair log entries. The choice at 14C is provisional until the explicit confirmation lever at 16A. The two release choices alter the final encounter lane and ending vista. They share character continuity and credit flow.

## Movement and route checks

Use shared side-view movement first. Tune against normalized Reach, defined as measured collision-edge-to-edge level-ground jump distance at full speed. Ordinary required gaps target 0.50–0.70 Reach, with at least 0.30 Reach of run-up and 0.35 Reach of landing. A higher landing reduces the required gap by the measured reach reduction. Use author-defined contours for geometry and collision. Hallways turn or open into distinct rooms within 40 m. Detailed rooms must record clear widths and vertical rises.

| Feature | Teach, test, recovery |
|---|---|
| Jump and strike | 01 gives solid ground and one short jump. First enemy sweeps after a raised-arm tell. The player can disengage backward until ready. Buffer starts at 0.12 s, coyote starts at 0.10 s. |
| Spring-line | 03 grants a single lateral pull toward tagged brass sockets. Practice over a safety net. Test with 1.25 Reach spans in 04, named landing rail at 2 Reach class. Verify loss of a socket cannot consume a line opportunity. |
| Grip clamp | Grip marked rails and kick free. Teach on two alternating wall rails in 05. Test at 07 and 15. Every early rail chamber has a lower recovery ledge. |
| Foil sail | Hold jump to ride visible air ribbons with the sail raised. Teach over an adjacent return ramp in 08. Test crossing the broken lift at 10. Air ribbon can be re-entered on a safe platform below. |
| Flood boots | Hold ground under moving shallow water without losing traction. Use in 12 and 14 to access drain levers. Unbooted entry runs out onto a ramp, outside flooded lock gates. |
| Bypass fork | Swap the route state at reachable paired terminals. Teach with a visible return before enabling the 14 route. A terminal reset clears transient gates and retains installed milestones. |
| Final route | After route choice, use a readiness lever at 14, advance 15 through timed interlocks and carry out three releases at 16. Terminal lamps distinguish active, ready and failed. Re-enter the latest checkpoint after a failed cycle. Walking into 17 triggers the ending on completion flags. |

## Roster and state

- Reed. Courier conducting an inspection and eventually taking responsibility for the release. Animate coat drag, idle, locomotion, jump/fall/landing, crank attack and recovery, pull, clamp, glide, pressure-braced walk, hit and defeat.
- Vale. Dispatch operator at 02 and 17, keeps route notes and gives short stateful reminders. Resting, writing, speaking and alert gestures. Mission condition checks select saved fallback replies.
- Hollis. Airflow foreperson in 08, first demonstrates sail movement across a safe opening. Idle, show, glide, land, record. Provides an optional regulator task after main handoff.
- Daro. Orchard flow scout in 09A04. Points to the two trial flow cards, compares dry and wet signals on request, and clears the staging space when the cards are recorded. Idle, point, walk and acknowledge. No combat AI.
- Neri. Hydrologist at 06 and 14. Guides survey without making the final choice, then observes the result at 17. Idle, annotate, point, speak, acknowledge.
- Haul crawler, skid fan, ring warden, lock beetle, and flash jack are original enemies built from mechanical profiles. Patrol and tell, active attack, recovery, then disengagement. Haul crawler rolls only after a double flash, skid fan kicks sideways in a predictable lane, ring warden swings one gated arc, lock beetle dives from a fixed rail, flash jack mines one marked floor tile. Each enemy has idle, travel, tell, attack, hit and failure states.
- Drum Tender at 03 alternates sweep and reverse after committing to a lane. Wind Meter at 05 shifts load among two arms, allowing an exposed gear to be struck during settling. Basin Latch at 12 advances only while water rises and becomes vulnerable after each waterline bell. The final release at 16 combines moving machinery and the selected lane. Every actuator announces separately, the safe area is readable before follow-up, and there is no invulnerability time during scripted idle.
- Inspection plates, route plates, relay sockets, vents, route flags and discharge stations use authored states and deterministic triggers. NPC AI applies only to the demonstration and repositioning scenes. Static triggers have NA for AI.

## Feel, controls and scope of shared mechanics

WASD or arrows where supported, Space jump, X spring-line, F crank, E interact and Escape pause. Build on shared side-scroller, movement, jumping, variable jump, coyote time, buffer, wall slide, wall jump, checkpoints, hazards, room graph, scripted triggers, saves, melee, contact damage, boss phases, map, dialogue and achievements where their current entry points support the campaign.

Enable clamp, sail, boots and fork with the saved capability and record switch for each. Enable spring-line only with its own switch, a valid socket, and the installed capability. Use the shared data-switch dependency tree. Proposed additional switches are separate for carriage fast travel, discharge route choice and ability-gated map hints. Shared locomotion systems for sprint, ground pound, triple jump, slide, stomp, ledge grab and free dash are off. Multiplayer, open-world procedural generation, status magic, external narrator, ranked and weapon systems are off. Expand to an implementation-exact switch audit before production assigns shared code changes.

Risk/reward. Close crank range rewards reading a tell, then stepping safely behind an attack lane. Spring-line shortcuts save travel at the cost of aiming and committing. An optional inspection tag requires a harder jump or detour and gives route notes or a checkpoint upgrade. Regain pressure by successful eligible strikes. Contacting a checkpoint restores normal integrity. The encounter table sets each tell, impact and recovery at a fixed 60 Hz. Start at 3 frames of impact freeze on strong hits, retaining player movement input buffer, and small optional camera shake. The sound priority is alarm, speech, machinery contact, UI acknowledgement, footsteps, then ambient music. Let recharge occur if the player is stuck in a reset room.

## Onboarding and ending cues

- First 30 seconds. Establish control and a dispatch plate in the same visible frame as the first short ledge. Optional spoken cue from Vale after reaching the plate explains the mission.
- 30–90 seconds. Show a strikeable indicator and one harmless deposit. A correct strike flashes its repair light. Give the first enemy a long tell in an open lane.
- 90–180 seconds. Give a safe short gap, introduce a checkpoint and show a distant moving carriage above the route. Preserve control during approach and arrival.
- Dialogue calls and acknowledgements are separate. Each check moves from Requested to Completed through gameplay state, latches during speech, and cancels stale reminders. Timings below are targets pending measured installed narration.
- Opening dispatch at plate 01, Vale asks Reed to check the carriage feed, target 3–4 s then 0.5 s reaction. After the feed is fixed and the carriage becomes reachable, Vale confirms power recovery, target 2–3 s.
- 08, Hollis asks the player to look at the air ribbon. Optional 2–3 s prompt, then teach on safe floor. Picking up and deploying the sail completes the handoff.
- 14, Neri states the tradeoff between sending water toward the agricultural terrace or retaining a reserve. Name the two gates in clear interaction text, maintain full control during speech. Confirm only after the first actual route flag changes.
- 17, arrive on foot at the flags, frame the changing valley for 3 s, then show ending choice and credits over 8 s with continue/skip. Credits allow return to title or continue from the last saved inspection plate.

## Visual and UI acceptance

Use original 2.5D side-on compositions. The wind-facing surfaces are alabaster and deep cobalt, hazard strobes are vermilion. Reed's yellow diagonal silhouette and cobalt backgrounds remain legible. Silhouettes across zones are made from drafted contours and ribbed seams. Each major mechanism gets a clear profile, exposed moving joint, marked walkable face and warning state. Functional art assets include one hero silhouette and all states above, four NPCs, five enemy silhouettes, three boss shells and release actuator set, seven zone material families, vent/rail/lever/loading overlays, five equipment icons, map route states, checkpoint lamp, hazard signals, and ending panoramas for both outcomes. Source reference images are physical floodworks and original art direction. Production art needs its own review.

Native frame 640×480 with all essential copy wrapped and outlines inside the safe area. Title starts Continue/New Game and settings. Pause provides Map, Journal, Keys and Settings. HUD shows pressure charge, integrity and current equipment only while usable. Announcements have bottom-right icon toasts with native backing. Map distinguishes observed doors, traversed paths and unresolved objectives using glyphs as well as color. Review each menu with keyboard, mouse and supported 1080p text backing.

## Achievements and delivery verification

- First Dispatch, 01, interact with and resolve the first pressure test.
- Crossing Ledger, 04/07/10, use line, clamp and sail on separately eligible triggers across the route.
- Local Service, 05/09/12, restore three optional carriage returns and ride at least one.
- Dry Feet, 12, clear one alternating flood segment with no hits.
- Clean Release, 16, complete all release stages without resetting a stage.
- Field Report, 17, trigger either ending event and return to title. Give each outcome a persistent story flag.

Coverage gates before dispatch. Attach precise room graph/layouts, measured traversal and recovery table, input acceptance, silhouettes or refs for each art category and timing for every dialogue cue. Review Guide Book checklist with the fun monitor. Build phase is gated by parent/Fable review. Final evidence comes from normal menu entry, player-input run through release and credits, a native independent autoplayer run if requested, save reload around the route choice, switch-on/off checks and native/widescreen captures. The unpublished runtime must pass both Stitching and Fun and clean up. Batch all corrections before the next private build.

[Room sequence, transitions and recovery](hollow_knight_rooms.md)

## Provisional status and feasibility

Fable approved functional source research. The independent fun review passed. This production proposal awaits the Planning gate. Existing Ore code supports side-plane camera bounds and room framing, jump and wall movement, one-way ledges, wind zones, fixtures, checkpoint saves, persistent flags, stage routing and melee. The source headers for Side, Plat, Progress and ClimbParts document these entry points. Retain them for the shared behavior they cover. The branch traversal, capability-unlock handoff, moving flags, release outcome and title routing still require normal-entry integration proof. The engine can represent the room graph and its state. Delivering the target of 1,620 minutes with 51 outlined rooms requires an average of 31.8 minutes per room including exploration, encounters, arrival, return trips, story and retries. A room table alone offers no evidence for that amount of authored play. The owner reaffirmed the 27-hour target. The screen packets retain 17 districts, with actual-play measurements separate from the authored time budgets.

## Normal-entry acceptance

| Check | Procedure and pass condition |
|---|---|
| Saved prompt and menu | Start Ore in normal UI, type exact saved key, submit and make a clean New Game save in an isolated profile. Enter 01A from title and observe intended 640×480 menu and gameplay. Exit, submit saved key again and reopen the same record by Continue. |
| Checkpoint and equipment | For each grant in 03C, 05C, 07C05, 08C, 11B and 13B, check the move is unavailable before pickup. Collect via normal input. Cross one outbound and one inbound room edge. Die, then check equipment use and HUD on respawn. Return to title, quit/reopen the private worker and Continue. Check move functions and pickup stays consumed. New Game in a different slot starts clean. |
| Branched traversal | Play 06/07 before 08 in one save and 08 before 06/07 in another. Visit 09/11 in either order and compare retained discovery, route switches and carriage stops. Confirm 14C cannot commit a route when either diagnostic is missing. Open intended shortcuts from both directions. |
| Dialogue state | Use normal input to cover V01, V02, V06, V08, V12, V14, V16 and V17. Perform objective while speech plays, then repeat with delayed input. Acknowledgement fires once after true completion. Pending idle reminders cancel, played cues finish cleanly. Capture audible words, caption and on-screen objective. Continue from before and after a handoff to confirm requests and acknowledgements follow persisted completion. |
| Both endings | Save before the 14C provisional choice and exercise each branch in separate slots. Exit to title and Continue at the start of 16, after each release and after the final credits. Confirm route flag, previous release flags, final variant and ending achievement persist. Choose return to title and verify normal menu responds to mouse and keyboard. |
| Failure and sequence breaks | Attempt every gate before the appropriate ability or flag, then complete normally. Test hazards and a missed moving platform at the actual placements. Each failure recovers at the intended safe location. Jitter entry within reachable viewport positions and exercise fast and slow departures across room triggers. |
| Time and clarity | Record from menu to ending with real input and no developer jump commands. Time per region and revisit, and measure pause/dialogue only once. Review both resolutions, independent native autoplayer when requested and verified switch-on/off behavior. |

[Controller, balance, progression systems and Fable acceptance](hollow_knight_acceptance.md)

[Interface states, animation, audio and cutscene cues](hollow_knight_presentation.md)

## Structured planning record

[Structured campaign plan](hollow_knight_production_plan.json) contains 51 ordered room records, first encounter beats, objective/recovery states, timed planning cue targets and achievement bindings. The [original authoring schematic](hollow_knight_planning/visual_targets.png) shows planned material families and preliminary viewpoints. It is a design reference. Production mesh, finished UI art, and sound verification still require the approval and review workflow. Machine validation with `python tools/production_plan.py library/build_plans/games/hollow_knight_production_plan.json --planning --json` passed. This validates structured route, planned states and cue shape. Native timing, collision performance and full campaign duration remain open until normal Ore runs.

[Independent Guide book score, 86.5% overall and zero B failures](../../../work/hollow_knight/research/planning_fun_score.md#rescore-of-the-updated-plan)

[Regions 01–08, screen layouts and 630-minute assignment](hollow_knight_planning/route_01_08.md)

[Regions 09–17, screen layouts and 990-minute assignment](hollow_knight_screens_09_17.md)

[Reproducible mandatory-route and time-budget checker](hollow_knight_planning/verify_critical_path.py) checks screen assignment, the 27-hour budget, every commissioning order paired with both ending selections, and attempted skips of each 10A–10C room. Run it with Python from this directory or from the repository root. The abstract checks pass. Physical access and timing still require native Ore input.
