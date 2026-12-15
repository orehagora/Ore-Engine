# Asset requirements for the from-scratch Portal 2 Ore build

Use this worksheet with the [full-game build brief](portal_2_from_scratch.md) and [Portal 2 source audit](../../refs/portal_2_source/README.md#handoff-coverage-check). Author the models, rigs, materials and silhouettes for this new project. Link direct Portal 2 model captures for each source gameplay role and visible state.

## Characters and equipment

| Asset family | New project requirement | Required views and states |
| --- | --- | --- |
| First-person operator | The campaign uses first-person control. Assign an original operator body and matching first-person hands or sleeves wherever the player character is visible. | Front, side, back and three-quarter, held and empty hand, locomotion, pickup and interaction. [Source character references](../../refs/portal_2_source/PLAYABLE_ROSTER.md) |
| Two co-op roles | Build two character meshes and rigs for the roles defined in the production brief. | Selectable portraits, readable full silhouettes, held equipment, shared interactions, gestures and recovery. [Source co-op views](../../refs/portal_2_source/PLAYABLE_ROSTER.md) |
| Narrative and environmental actors | Use the per-room actor roster to establish which visible speakers, mechanical helpers and hazards need meshes and rigs. | Neutral poses, dialogue or indicator movement, mounted/carry transitions, and inactive states as applicable. |
| Handheld spatial tool | Model the held tool, its world pickup and any visible upgrade parts. | Check held and pickup views, grip and socket pivots, channel selection and firing response. [Isolated Portal 2 device references](../../refs/portal_2_source/EQUIPMENT.md) |

## Puzzle, obstacle and environment models

| Asset family | New model needs |
| --- | --- |
| Carryables and sockets | Design carryables, pressure plates and shaped receptacles for the specified puzzles. Define inactive and occupied states, and add reflective or rolling variants where the room plan calls for them. [Source item references](../../refs/portal_2_source/ITEMS.md) |
| Gates, panels and transfer lifts | Model shutters, frames, field housings and lift assemblies for the new rooms. Check pivots, clear openings and both sides in Ore. |
| Launch and puzzle effects | Design launcher housings, emitters, receivers and surface treatments around the new mechanics plan. Record active and inactive states and collision behavior per asset. |
| Factory and incidental fixtures | Doors and rails, floors and ramps, catwalks and stair kits, glass and grating, pipes and cable troughs, signs, lights, dispenser housings and receivers, plus chamber-specific scenery. Record specific placements and collision footprints in each room build guide. [Source obstacle gallery](../../refs/portal_2_source/OBSTACLES.md) |
| Hazard roles | Design hazards called for by the room plan. Include idle and active geometry, visible feedback and a collision proxy. |
| Materials, icons, menu and audio | Create the new menu art, material and decal list, interaction and achievement icons, clue and HUD states, and dialogue and audio cues tied to each route. |

Final model counts depend on the approved rooms, playable roles, mechanics and actor placements. Each assigned model needs an editable source, a runtime GLB or Ore primitive definition, size and pivot, collision and animation states, provenance, and a preview in Ore before handoff.
