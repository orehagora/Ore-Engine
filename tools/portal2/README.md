# Portal 2 in Ore

Start **scripts/Start Ore Engine.cmd**, type `portal 2` in the Game box and pick a route. **Single Player** starts with the two awakenings in the relaxation vault. The co-operative routes have a physical AI partner. Motion routes use keyboard and mouse. Press Esc for the normal Ore pause menu and controls.

## What the build covers

The campaign follows the study's 62 solo, 50 co-op and 19 motion map loads. An Ore map may contain consecutive puzzle stages. The stage files specify where the player can stand, which surfaces accept a portal, which props move, how devices react, and what the exit requires. Repeated apparatus rooms condense the source layouts. Particularly complex turret, gel and moving-platform sequences use simpler constructions. A successful input run verifies that these Ore solutions work; the chapter visual review separately compares their appearance with the references.

## Edit or rebuild

Portal 2 draws its 4:3 world and UI artwork at 640 × 480 in both views. Numpad minus switches from the embedded view to the 1920 × 1080 game-only presentation. Ore scales the native image with nearest-neighbour sampling, centers it between side bars, and draws text and its outlines at the presentation resolution. The relaxation vault presents each action as a brief lower-screen cue. The opening replay saves `bedside-native.png` and `bedside-1080p.png` for comparison.

Portal 2's voiced lines use compact timed subtitles. Each cue shows up to three words, counting the speaker name when it appears. The text and its backing fit inside half the game viewport in both dimensions. To check the opening, run `python tools/portal2/campaign.py test --branch solo --limit 1 --output work/portal2-subtitles`. Inspect `caption-first.png`, `caption-middle.png`, `caption-last.png` and `caption-visitor.png` at 640 × 480, and inspect `bedside-small.png` for the 276 × 191 compatibility check.

1. Match each source map ID in the [study](../../library/refs/portal_2_clean/inventory/MAPS.md) to its puzzle stages in `solo_chambers.txt` or `coop_chambers.txt`. Give each stage a start, meaningful player actions and gated exit. Keep the normal campaign progression separate from its verification inputs.
2. Update the geometry, operative props and inputs in the corresponding builder. The shipped meshes are ready to play. To regenerate the standalone assets after editing their sources, run the Python scripts in `tools/portal2` named `chamber_views.py`, `early_chambers.py`, `midgame_views.py`, `lift.py`, `robots.py` and `coop_facility.py`. Run `python tools/portal2/build_solo.py` and `python tools/portal2/build_coop.py` to assemble levels and ordinary input routes. Run `python tools/portal2/equipment.py` to rebuild the device's held model. The source image pack and standalone generated model pack are available for matched-view checks.
3. Edit spoken text in `dialogue.tsv` and read directions in `dialogue_performance.json`. Render with VelvetVoice from PowerShell at the workspace root.

   ```powershell
   & $VELVETVOICE_DIR/venv/Scripts/python.exe -B tools/portal2/render_dialogue.py
   ```

   The renderer saves synthetic cast references, candidate WAVs and the sample-measured `render-manifest.json`
   in `work/portal2-speech-repair/`. Use `--references-only` for cast auditions and repeat `--cue <id>` for
   selected lines. Use a fresh `--work` folder when changing the identity or direction of an existing take.
   For a retake, use `--cast-from <original staging folder>` to reuse the same hash-verified reference WAVs.
   Add `--seed-offset` to draw an alternate delivery.
   Audition each candidate against the cue sheet and verify its hash before backing up and replacing its matching
   WAV in `assets/sounds/portal2_dialogue/`. Coordinate with the campaign owner before running the timing builders
   or publishing. The finale uses its own camera sets, gallery music and a daylight view for the ending.
4. Run `python tools/portal2/campaign.py status`, then `python tools/portal2/campaign.py publish`. The publisher assembles records by stage index, assigns the live title menu choices, merges scene triggers into the native puzzles, validates referenced assets and updates the campaign's entries in `library/prompts.json`.
5. From the workspace root, replay every published branch and build its score ledger. The test reads production records and writes progress in a scratch library to protect player saves.

```powershell
foreach ($routeName in 'solo','coop','standard','advanced','motion-coop') {
    python tools/portal2/campaign.py test --branch $routeName --output "work/portal2-playthrough/$routeName"
    if ($LASTEXITCODE -ne 0) { throw "Playthrough failed for $routeName" }
}
python tools/portal2/review_maps.py
```

6. Verify unattended play separately. On a fresh profile Ore picks Single Player. For the other four branches the test chooses the requested menu entry and hands gameplay to the stream autoplayer. Each bot follows the chamber's authored waypoints and uses its portal device, cube interactions and physical movement. Each stage report requires positive bot time, zero human time and zero replay actions.

```powershell
foreach ($routeName in 'solo','coop','standard','advanced','motion-coop') {
    $menuArgs = @()
    if ($routeName -eq 'solo') { $menuArgs = @('--auto-menu') }
    python tools/portal2/campaign.py test --autoplay @menuArgs --branch $routeName --output "work/portal2-autoplay/$routeName"
    if ($LASTEXITCODE -ne 0) { throw "Autoplayer failed for $routeName" }
}
python tools/portal2/score.py
python tools/portal2/check_shortcuts.py
python tools/portal2/check_landings.py
python tools/portal2/score_solo_flow.py
```

If the bot resets during a closing conversation, check whether the guide has exhausted its inputs while a required scene is still playing. If the bot misses a lift landing that succeeds with human input, compare continuous movement with the normal settling time after a waypoint. Confirm the actual cube, receiver or traversal event after correcting its movement.

## Checking a reported puzzle shortcut

The [opening chamber guide](OPENING_FLOW.md) records the fixed portal locations, jump gaps, cube switches and tests for acquiring each firing channel.

Run `python tools/portal2/check_shortcuts.py` against the published build. It tries walking directly to each interactive solo exit and then tries a series of running jumps with no shooting or object interaction. The report preserves the closest approach, airborne frames, events and win state. Add a separate jump from the nearest usable lip for a gap report. A failed direct approach covers only the tested path.

For single-channel chambers, verify that the orange endpoint is present before the first shot. Fire orange while aiming at an eligible surface and check for a rejected placement. Then fire blue, traverse, and cross the exit field. Check the HUD, the placement event with its surface ID, and the fixed endpoint after scrubbing. An already-placed gate previously made an unsuccessful shot look successful in the input trace.

For a cube switch, test whether the player can unlatch the door by standing on it without the cube. For a timed catch, verify the ordered dispenser, impact or airborne pickup, loaded launch, and plate events in the sections that use them. Inspect early adjacent rooms together so that a fresh map load does not disguise a repeated puzzle.

Run `python tools/portal2/check_first_device.py` to replay the early gap, equipment and recovery checks. Run `python tools/portal2/check_landings.py` to test the outbound, return and loaded catapult flights with offset takeoffs and sideways steering. In Catapult Intro the gap measures 5.08 m between the launch deck's inner edge at z = 1.90 and the island's inner edge at z = −3.18. The outbound plate targets the island at (0, 0, −5.35). The return plate targets the launch deck at (2.30, 0, 4.58), passing the airborne cube along the way. The flight trace records the first physical contact and its distance from the authored point. [Opening chamber measurements](OPENING_FLOW.md)

## What to review

Use `python tools/portal2/campaign.py test --branch solo --limit 4 --capture-transfers` to check the opening from the title, two passages within the first source map and the first elevator map load. The same option on the co-op branch checks shared transfer artwork. An Ore substage with the same source map keeps the room view while its geometry changes. Separate source maps use the applicable [campaign loading plates](../../assets/menus/portal2-transitions/README.md). Compare the transfer captures with the source departure, loading state and arrival. Check readable selection, captions and HUD at the 640 × 480 game viewport.

For Bomb Flings, PotatOS, Ceiling Button, Wall Button, Stop the Box, Laser Platform and Finale 2, repeat the native [late chamber solution and omission checks](../../work/portal2-solution-checks/SOLUTION_REVIEW.md). Each device omission preserves the earlier inputs and checks that the missing action blocks the dependent event. Compare the source still with the idle player view, then verify the ordered events during play. When pre-opening a portal changes the initial field, test the feeder with its waiting cube in place. A live reversed funnel previously pulled a waiting cube over the target panel before the player could shoot it.

Open [the per-map scores](../../work/portal2-playthrough/SCORES.md), [source and Ore map comparisons](../../work/portal2-playthrough/visual-review/maps.html), [chapter visual scorecard](../../work/portal2-playthrough/visual-review/README.md) and [unattended results](../../work/portal2-autoplay/AUTOPLAY.md). A positive playthrough must start at the title, solve the puzzle gates, reach each exit, finish assigned scene cues, unlock the ending milestone and return to the title. The [co-op checks](../../work/portal2-playthrough/coop/COOP_SCORE.md) also document a failed attempt to bypass a partner handoff.

Check the model in its actual use. The held projector initially rendered as a block because it lacked a mounted model. The bedroom mural initially appeared blank because its painted node colours were absent from the Ore prop sidecar. Give each painted part its native tint and compare a live capture after mounting. The [source transfer lift](../../library/refs/portal_2_clean/inventory/model-views/originals/test-lift.png) guides the cylindrical cabin in the early solo chambers. Run `python tools/portal2/lift.py` to rebuild the asset. Check the camera again after the last cutscene releases to the win screen.
