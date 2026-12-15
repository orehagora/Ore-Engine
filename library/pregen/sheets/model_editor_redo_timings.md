# Model Editor batch timings

The clock measures the final scripted import, mesh edit, texture pass, and GLB and Blender file saves for each model.
Shared recipe authoring, earlier passes, validation, engine renders, and layout work are outside those timings.

**Like-for-like speed test.** Preparing the shared palettes once cut the 31-model edit-and-save subtotal from 14.223 s to 9.247 s including palette preparation (35.0% less time).
The test preceded the last visual refinements. The same recipes were run both ways and the atlas pixels and triangle counts matched for every asset.

| Source | Variant folder | Edit and save (seconds) | Triangles |
|---|---|---:|---:|
| na_tree_round | [na_tree_round_reference](../../../assets/level/na_tree_round_reference) | 0.697 | 464 |
| na_tree_dead | [na_tree_dead_reference](../../../assets/level/na_tree_dead_reference) | 0.219 | 298 |
| na_rock_small | [na_rock_small_reference](../../../assets/level/na_rock_small_reference) | 0.207 | 66 |
| na_rock_large | [na_rock_large_reference](../../../assets/level/na_rock_large_reference) | 0.202 | 76 |
| na_rock_flat | [na_rock_flat_reference](../../../assets/level/na_rock_flat_reference) | 0.235 | 86 |
| na_bush | [na_bush_reference](../../../assets/level/na_bush_reference) | 0.226 | 466 |
| na_flowers | [na_flowers_reference](../../../assets/level/na_flowers_reference) | 0.230 | 408 |
| na_cliff | [na_cliff_reference](../../../assets/level/na_cliff_reference) | 0.219 | 106 |
| na_island | [na_island_reference](../../../assets/level/na_island_reference) | 0.251 | 618 |
| na_planet | [na_planet_reference](../../../assets/level/na_planet_reference) | 0.214 | 528 |
| horse | [horse_reference](../../../assets/enemies/horse_reference) | 0.267 | 926 |
| cow | [cow_reference](../../../assets/enemies/cow_reference) | 0.286 | 881 |
| sheep | [sheep_reference](../../../assets/enemies/sheep_reference) | 0.282 | 1172 |
| pig | [pig_reference](../../../assets/enemies/pig_reference) | 0.306 | 686 |
| c_chest | [c_chest_reference](../../../assets/level/c_chest_reference) | 0.231 | 542 |
| c_crate | [c_crate_reference](../../../assets/level/c_crate_reference) | 0.249 | 648 |
| c_barrel | [c_barrel_reference](../../../assets/level/c_barrel_reference) | 0.228 | 704 |
| c_sack | [c_sack_reference](../../../assets/level/c_sack_reference) | 0.223 | 784 |
| c_jar | [c_jar_reference](../../../assets/level/c_jar_reference) | 0.228 | 528 |
| c_vase | [c_vase_reference](../../../assets/level/c_vase_reference) | 0.238 | 496 |
| c_locker | [c_locker_reference](../../../assets/level/c_locker_reference) | 0.217 | 308 |
| fu_bed | [fu_bed_reference](../../../assets/props/fu_bed_reference) | 0.221 | 584 |
| fu_table | [fu_table_reference](../../../assets/props/fu_table_reference) | 0.201 | 156 |
| fu_chair | [fu_chair_reference](../../../assets/props/fu_chair_reference) | 0.218 | 160 |
| fu_sofa | [fu_sofa_reference](../../../assets/props/fu_sofa_reference) | 0.226 | 576 |
| fu_bookshelf | [fu_bookshelf_reference](../../../assets/props/fu_bookshelf_reference) | 0.228 | 960 |
| fu_desk | [fu_desk_reference](../../../assets/props/fu_desk_reference) | 0.213 | 168 |
| fu_floor_lamp | [fu_floor_lamp_reference](../../../assets/props/fu_floor_lamp_reference) | 0.293 | 224 |
| fu_door | [fu_door_reference](../../../assets/props/fu_door_reference) | 0.293 | 340 |
| fu_window | [fu_window_reference](../../../assets/props/fu_window_reference) | 0.209 | 128 |
| fu_clock | [fu_clock_reference](../../../assets/props/fu_clock_reference) | 0.236 | 250 |
