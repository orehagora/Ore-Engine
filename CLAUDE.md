# Ore Engine

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.

**Planning owns the complete 1:1 handoff.** For each model, including every roster entry, supply approved full-resolution views, dimensions, camera poses, precise contours, material and UV boundaries, occluded surfaces, scale, rig and attachment points, placement, collision and verification frames. Planning resolves missing information. Modelling reproduces the package exactly, checks the blockout first, then matches pixels without making new design decisions. Return incomplete packages to planning.


The current repository workflow is in [AGENTS.md](AGENTS.md). Ore starts Astra through signed-in Picture Maker. Submit a full request with Auto Generation in Ore or run `python tools/ore_judge.py --game "<exact prompt>"` from the repository root.

## Code

Never write comments in code. This applies to every agent and every language; put explanations in the commit message or the docs instead.

## Background parts

Every waiting part is tried. A part that cannot be done through the engine API is hidden with `python tools/desk.py hide <id> --why "<reason>"`, so parts never pile up. A `--parts` session takes four jobs at a time; a job it leaves waiting twice is hidden automatically.
