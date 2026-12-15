# What to avoid when generating games

These notes capture deviations flagged during game generation for use on future builds.

## Write the full 100% walkthrough before generating the game

Before generating any rooms, assets, or gameplay, write a room-by-room walkthrough from New Game through 100% completion. Give each room or playable area a stable ID and describe what the player sees there, where they enter and leave, what they do, and what makes the next area reachable. Include opening scenes, transitions, and endings, along with puzzle and combat spaces.

Log each event in play order. Record the room, trigger or prerequisite, what the player sees or hears, what changes in the game state, and where the player goes next. Include scripted sequences, environmental changes, checkpoints, and any actions the player must take to advance.

Before creating or modeling assets, inventory the full route and attach a visual reference to each distinct item and character, including the player character. For a known title, generate each reference as a labelled PS1-style image with local ComfyUI FLUX from the answer key and the plan. Group repeated assets on shared sheets and carry the inventory into the Ore build. [Asset reference workflow](../../docs/PLAN_FAST_GAMES.md#inventory-assets-and-create-visual-references-before-modeling)

Include each cutscene and scripted voice cue in the pre-generation walkthrough. Record who speaks, what triggers the line, what the player sees and hears, whether they can still act, and how the scene ends. Write original dialogue for the new setting that serves the scene's purpose. After planning approval, review VelvetVoice takes, save matching captions and time the cue sheet from the installed WAVs through the builders. Count overlapping dialogue and gameplay once in the play-time estimate. [Cutscene planning workflow](PRODUCTION_PLANNING_WORKFLOW.md#4-lay-out-every-cutscene-and-dialogue-cue)

Follow every branch needed for 100% completion, including optional rooms, collectibles, achievements, alternate endings, revisits, and required replays. Record the exact unlock or completion condition, any irreversible choices, and the route that earns everything in scope. Before generation, check that every goal has a reachable location, a trigger or interaction, and a place in the walkthrough. After generation, replay that route from a fresh save and record any differences.

## Keep the playable opening before the first puzzle

Avoid dropping the player into the first core challenge when the reference game opens with a playable scene that establishes an ordinary setting and leads into that challenge through a sequence of events.

For future builds, outline the opening beats before laying out the first challenge. Record where the player starts, what they can do there, what events change the situation, how those events lead to a new location, and when the first puzzle begins. Use original room geometry, props, and events. Verify the sequence by playing from New Game through to the first puzzle.

In a chamber-based campaign, verify the clearing field and lift at every exit. Test with placed apertures to confirm that the field clears them, and carry the acquired tool through the lift, a retry, and Continue. For voiced scenes, check the audio and captions together in Ore.

Before calling the build ready, check active level and model paths against the new campaign's approved exports, and run `python tools/game_check.py "<prompt>"` (load, auto-player time to the goal at human pace, top-down and edge views). Read the menus at the smallest playable viewport, and check the Pause → Keys page and the bottom-right achievement toast while playing. [Generation and verification checks](../../docs/PLAN_FAST_GAMES.md#verify-chamber-transfers-equipment-and-opening-scenes)

## Check that the visual references change the game

Reference sheets should lead to visible decisions in the build. Before expanding the route, write a visual brief from the reference sheets for the opening, first puzzle, and at least one later environment. Define each area's overall shape, dominant surfaces, lighting, weathering, and recognizable equipment. Build original examples in Ore and compare eye-height captures side by side with the reference sheets and the previous build. Record which differences are visible in the layout, wall materials, silhouettes, and lighting.

When the task calls for a new look, reuse the portal mechanics, controller, menu, and other requested systems where they fit. Audit reused stage shells and models individually. Renaming rooms and changing their color palette can leave room proportions, equipment forms, and sightlines looking familiar. Carry the verified art direction through the campaign and flag inherited geometry or stand-ins in the comparison report.

Put colours, texture assignments, model silhouettes, and level layouts in the approved plan sheets and the editable Ore data they drive. Give every asset a palette and a silhouette guide before modeling. Map mechanic states to named visual roles in the engine so a plan can change their appearance.
