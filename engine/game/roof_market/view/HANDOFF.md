# Roof Market native presentation

IN PROGRESS (171215-171226) — Sol, host `worker_dispatched` `5cc6cae2a1d64630ab3a8a971666aaac` at 2026-12-17T01:31:31 UTC in `work/auto-generation/171215-171226.events.jsonl`.

## Host integration

- `NativeScene::draw(spec, snapshot, camera)` renders into the caller's bound framebuffer using the Ore PS1 renderer. Instantiate and destroy it on the active GL thread. It sets a 640 × 480 viewport. `view_camera` produces gameplay, stored matched side, or stored oblique matrices. `animate_pose` samples rigid joint angles from the active tick and published velocity and phase.
- `NativeInterface::draw` takes the bottom-up RGBA scene. `draw_hd_text` takes the already expanded bottom-up 1920 × 1080 frame. `missing_resources` reports absent or incorrectly sized screen resources. The title artwork contains the exact requested title. Live labels measure the glyphs and outline against their screen bounds.
- `view_targets` declares the available menu targets at native top-left coordinates. Use the filtered snapshot targets with `view_hit_target` after `view_pointer` has removed the pillarbox. Integration owns focus, input edges, and screen transitions. Provide `UiPresentation::pressed` for the held visual response and add only separately approved button images through the two optional artwork maps.
- `present_sound` routes accepted cue IDs and desired music/paused state to host callbacks when event audio is enabled. Provide a batch once per accepted dispatch. The original campaign sources and loop markers are pending.

## Model and screen coverage

Room offsets, corrected support contours, width, thickness, wet sleeves, heat bounds and declared attachment points come from `CampaignSpec`. Dynamic roots use `ViewSnapshot`. The authored C++ geometry covers the courier in base, grown, ranged and crouched proportions, walking, airborne, swimming and climbing poses, the original walker, armoured and immune shells, wing carriers, independent winged snail and corridor dart, spiked pod and walker, dropper, jar threat, thrower, three swimmer types and eight kiln guardians. The rigs use explicit pivots for body, limb, fan, tail, scarf, lantern, jaw and bell transforms. Stage content also has discs and available power forms, block and checkpoint bindings, movers, jars, vines, springs, roof tiles, finials, towers, bronze details, arches, and all eight area palettes. All geometry in this directory is render-only.

Seven byte-preserved image exports are installed under `assets/games/roof_market_verification/`. Its `provenance.json` records Picture Maker sources, jobs, receipts, hashes, reference bindings and HUD crop rectangles. Title, Continue and Ending use their approved full art. HUD uses its 44-row approved strip and live counters. Pause uses the clean full frame with that strip. Keys uses the clean full frame and approved labels. Loading uses the full-height courier with the HUD flag and hearts and live values. The state-specific title exports and additional state or outcome art remain pending element review. Default button art receives transient focus/press brightness feedback using existing pixels. No new 2D art was generated.

## Native evidence pending

The implementation matches the public presentation calls in the host's native entry by source inspection. Native compilation, render captures, actual text fit, all 32 stage playthroughs, selected alternate artwork, audio playback and final Local Modeller sign-off remain pending. The snapshot interface accepts per-placement visibility and phase through poses. For full state coverage, publish hidden/paid discs, broken/spent blocks, released bridge state, active rotating-bar beads and explicit courier effect state. The renderer has a visual hub for rotating bars, and will need those bead positions to put the hazard art on its actual phase. A bridge or reward whose state is absent from the snapshot renders in its authored default. Stage-end lighting is provisional and uses the published response, relight and dawn phases.

The presentation operation encountered no permission rejection. These are the isolated host commands for a later authorized verification pass, from the repository root. The host's VS 2022 x64 generator is reflected below.

```powershell
cmake -S engine -B work/ore-build-170802/native-verification/build -G "Visual Studio 17 2022" -A x64 -DORE_ROOF_MARKET_VERIFY=ON
cmake --build work/ore-build-170802/native-verification/build --config RelWithDebInfo --target ore_roof_market_verify
& ./work/ore-build-170802/native-verification/bin/RelWithDebInfo/ore_roof_market_verify.exe
```

The native entry accepts `--camera follow|match|inspect` and `--hd-text`. With `--ticks` set, `--capture` accepts a path inside the native verification directory.
