# Ore platform fighter stage catalog

The saved `smash bros ultimate` record supplies ten selectable stages to the stock platform fighter. The genre's shared-game entry points to that record. This catalog uses the runtime collision data for layout and the arena sidecars for visual landmarks. Existing stages all have a continuous main floor with two outer recovery ledges. [Saved records](../prompts.json) · [Genre routing](../genres.json) · [Runtime roster and collision data](../../assets/games/smash_bros_ultimate/runtime.json) · [Arena loader](../../engine/game/platform_fight.cpp)

## Selectable stages

Coordinates are in Ore world units. Each shelf is given as `[left, right] @ height` in the gameplay side view. The blast figures are horizontal extent from center, upper Y, and lower Y. The final column records extra behavior with stage hazards enabled.

| ID and stage | Main floor and fixed shelf arrangement | Theme and landmark | Blast | Optional behavior |
|---|---|---|---|---|
| [a01 Tidemark Foundry](../../assets/games/smash_bros_ultimate/arenas/a01.json) | Flat from −9 to 9. Two staggered shelves, left `[-7,-3] @ 1.8` and middle-right `[0,5] @ 3.6`. | Tidal works with water, gates and a pressure bell. | 23 / 16 / −10 | None |
| [a02 Slate Sluice](../../assets/games/smash_bros_ultimate/arenas/a02.json) | Floor from −8 to 8, flat to x=1 and rising to 0.9 at the right lip. One shelf `[-3,1] @ 2.1`. | Split shale and sluice lights. | 21 / 15 / −9 | Carrier moves horizontally at y=2.4. |
| [a03 Manyglass](../../assets/games/smash_bros_ultimate/arenas/a03.json) | Floor from −10 to 10 with a central trough 0.6 below the lips. Two outer shelves `[-8,-4] @ 1.8` and `[4,8] @ 2.5`, open center. | Glass bays with lead inlays. | 25 / 18 / −11 | None |
| [a04 Understrut Exchange](../../assets/games/smash_bros_ultimate/arenas/a04.json) | Floor from −7.5 to 7.5, rising to a central plateau at y=1 and sloping back down at both ends. Zero shelves. | Bronze ribs and rivets beneath the deck. | 20 / 14 / −9 | None |
| [a05 Mirror Orchard](../../assets/games/smash_bros_ultimate/arenas/a05.json) | Flat from −9 to 9. Three shelves, climbing from left `[-7,-3] @ 2` through right `[3,7] @ 2.8` to near-center `[-2,1] @ 4.1`. | Silver-leaf orchard with reflective trunks. | 23 / 18 / −10 | Periodic gust. |
| [a06 High Commutator](../../assets/games/smash_bros_ultimate/arenas/a06.json) | Floor from −10.5 to 10.5 with sloping ends and a broad plateau at y=0.8. Two unequal fixed shelves `[-6,-2] @ 2.4` and `[2,7] @ 3.5`. | Turbine housing and vanes. | 27 / 20 / −12 | Two lifts rise and fall in opposition. |
| [a07 Quoin Market](../../assets/games/smash_bros_ultimate/arenas/a07.json) | Flat from −8 to 8. Two outer shelves with the left higher, `[-7,-3] @ 2.1` and `[2,7] @ 1.3`. | Market roofs and cloth canopies. | 22 / 16 / −10 | None |
| [a08 Rain Drum](../../assets/games/smash_bros_ultimate/arenas/a08.json) | Floor from −9 to 9, with level outer strips and a raised center at y=0.6 reached via ramps. One centered shelf `[-2,2] @ 2.5`. | Crescent drain, rain glass and gutters. | 24 / 17 / −11 | One shelf moves horizontally at y=2.8. |
| [a09 West Loom](../../assets/games/smash_bros_ultimate/arenas/a09.json) | Flat from −10 to 10. Same-height lower pair `[-8,-5] @ 2` and `[3,7] @ 2`, upper middle shelf `[-3,1] @ 3.5`. Closest playable example of the symmetric stack, even with offsets and unequal spans. | Loom arch and threads. | 25 / 18 / −10 | Left-to-right floor sweep. |
| [a10 Funnel Light](../../assets/games/smash_bros_ultimate/arenas/a10.json) | Flat from −9 to 9. Three offset shelves at distinct heights, left `[-7,-4] @ 1.8`, middle-right `[0,4] @ 2.8`, and right edge `[6,9] @ 1.2`. | Stacked beacon lights. | 26 / 19 / −12 | None |

Ore loads each stage's matching GLB for the scene and displays its PNG in arena selection. Collision, moving shelves, gusts, and the floor sweep come from the runtime data and rules. [Renderer and arena selection](../../engine/game/platform_fight_view.cpp) · [Stage rules](../../engine/game/platform_fight.cpp)

## Observatory and earlier material

- **Observatory, pending review.** The concept preserves a broad, flat floating deck, a mirrored lower shelf pair, and one centered higher shelf. Its visual signature is the ivy-covered turquoise and gold observatory ruin, with a dome and armillary on the left, a telescope and arch on the right, and an orrery below the deck. The image establishes apparent geometry and landmarks. Collision coordinates, hazard behavior, and runtime registration are pending. Preserve this requested layout for the recreation and count its layout as already used for future generation. [Observatory concept](../../assets/games/smash_bros_ultimate/stage_preview/concept.png)
- **Earlier two-stage plan.** The initial `platform fighter` ledger proposed a three-soft-platform stage and a flat stage from a shared floating-island kit. These are historical plan entries with no separate IDs in the current runtime roster. [Generation ledger](games/platform_fighter_generation_plan.md)
- **Stage card and loading artwork.** The crossover work folder includes alternate stage names on card and loading artwork. These files supply presentation studies and have no additional arena IDs or collision entries in the runtime roster. [Art manifest](../../work/smash_bros_ultimate/crossover_2d_art/stages/manifest.json)

## Compare before generating

1. Draw a collision-only side elevation at a common scale. Include the main floor profile, gaps, ledges, each shelf's span and elevation, and any platform travel with hazards on and off. Compare the candidate with the closest catalog entries and name the ground approaches, aerial routes, and recovery options it adds or removes.
2. Treat a flat deck with two lower lateral shelves at the same height and a higher middle shelf as an already-used layout. Reject this arrangement for a new stage even when the setting, materials, props, dimensions, small offsets, or optional hazards differ. Retain it when recreating this specific observatory or making an explicitly requested variant.
3. When a new candidate reads like an existing stage, change the playable geometry so the approach, contest, or recovery route actually changes. A different shelf count, a gap in the main floor, a pronounced rise, or moving access to an edge can change the route. Show the difference in the elevation and name the affected player action before sending the brief to production.
4. Add each new approved stage to this catalog with its actual runtime name, collision layout, hazard behavior, theme landmarks, and evidence links. Keep concepts marked as pending until review and runtime registration are confirmed.
