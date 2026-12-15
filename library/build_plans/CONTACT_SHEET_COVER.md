# Contact-sheet tactical cover

The active [Valorant matchmaking pool](../prompts.json) uses the 13 editable [contact-sheet layouts](../layouts/levels/contact_sheet). This pass uses the [Ore tactical map rules](TACTICAL_MAP_RULESET.md) and the density and asset examples in the [earlier 13-map roster](TACTICAL_MAP_ROSTER.md).

[Numbered overheads](contact_sheet_cover_overhead.png) · [Standing eye-height views](contact_sheet_cover_perspective.jpg) · [Example asset shapes and collision](games/cinder_exchange_obstacles.png)

Each plant site has a standing entry screen and a distinct low retake position. Six additional pieces per map break up exposed approaches and provide landmarks at splits and rotations. The narrow links retain a clear bypass. Existing terrain, walls, spawn points, plant circles, gates, and orbs serve as the placement constraints.

The footprints below enclose the rotated model and its collision in local X/Z before yaw. The sidecars provide the actual Ore collision boxes. Position is world X/Y/Z in metres, yaw is in degrees, and the floor sits at Y 0.35 throughout. IDs match the numbered overheads.

The 5v5 match uses first to 13 with a two-round lead, a 100 s round limit, a 30 s opening buy phase, 20 s subsequent buys, 4 s to plant, a 45 s fuse, and 7 s to defuse. The roster’s standard match target is 30–40 minutes. Short-format timing and match balance are outside this cover pass.

## Asset references

| Asset | Ore collision sidecar |
| --- | --- |
| `barrel_rack` | [Native dimensions and collision](../../assets/props/barrel_rack/barrel_rack.json) |
| `broken_pillar` | [Native dimensions and collision](../../assets/level/broken_pillar/broken_pillar.json) |
| `c_locker` | [Native dimensions and collision](../../assets/level/c_locker/c_locker.json) |
| `computer_console` | [Native dimensions and collision](../../assets/props/computer_console/computer_console.json) |
| `crate_stack` | [Native dimensions and collision](../../assets/props/crate_stack/crate_stack.json) |
| `dumpster` | [Native dimensions and collision](../../assets/props/dumpster/dumpster.json) |
| `shoal_case_stack` | [Native dimensions and collision](../../assets/level/shoal_case_stack/shoal_case_stack.json) |
| `shoal_crate` | [Native dimensions and collision](../../assets/level/shoal_crate/shoal_crate.json) |
| `shoal_crate_stack` | [Native dimensions and collision](../../assets/level/shoal_crate_stack/shoal_crate_stack.json) |
| `shoal_dock_fin` | [Native dimensions and collision](../../assets/level/shoal_dock_fin/shoal_dock_fin.json) |

## Layout 01

The north and south sites sit on opposite ends of a loop. Low cover in the west and southeast pockets gives players a place to recover before re-entering the middle. [Editable level](../layouts/levels/contact_sheet/layout_01.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 01-01 | A entry screen | `shoal_dock_fin` | 43, 0.35, 25 | -83° | 1 | 1.63 × 1.09 | 2.06 |
| 01-02 | A retake cover | `broken_pillar` | 50.5, 0.35, 27 | 54° | 1.28 | 2.46 × 1.41 | 1.28 |
| 01-03 | B entry screen | `c_locker` | 46.5, 0.35, 77.5 | 172° | 1.35 | 0.76 × 0.8 | 2.54 |
| 01-04 | B retake cover | `shoal_crate` | 43.5, 0.35, 88 | -30° | 1.4 | 1.65 × 1.49 | 1.25 |
| 01-05 | Mid sightline break | `dumpster` | 53, 0.35, 55.5 | -12° | 1 | 2.08 × 1.16 | 1.3 |
| 01-06 | Approach regroup cover | `shoal_dock_fin` | 27, 0.35, 50 | 32° | 1 | 1.63 × 1.09 | 2.06 |
| 01-07 | Split entry cover | `barrel_rack` | 71, 0.35, 48 | -102° | 1 | 1.3 × 0.92 | 1.3 |
| 01-08 | Rear rotation landmark | `broken_pillar` | 63.5, 0.35, 26.5 | -22° | 1.28 | 2.46 × 1.41 | 1.28 |
| 01-09 | Offset lane cover | `shoal_crate_stack` | 73, 0.35, 73 | 15° | 1.1 | 1.32 × 1.17 | 1.96 |
| 01-10 | Contested room cover | `shoal_case_stack` | 40.5, 0.35, 68 | 212° | 1.35 | 1.65 × 1.09 | 1.98 |

## Layout 02

The two sites stack on the west side. Offset cover breaks up the long east detour and gives that rotation landmarks distinct from the west spine. [Editable level](../layouts/levels/contact_sheet/layout_02.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 02-01 | A entry screen | `c_locker` | 37.5, 0.35, 30 | 0° | 1.35 | 0.76 × 0.8 | 2.54 |
| 02-02 | A retake cover | `shoal_crate` | 37.5, 0.35, 21.5 | 180° | 1.4 | 1.65 × 1.49 | 1.25 |
| 02-03 | B entry screen | `computer_console` | 34, 0.35, 73.5 | 180° | 1.25 | 1.61 × 1.5 | 2.03 |
| 02-04 | B retake cover | `barrel_rack` | 34, 0.35, 85.5 | 0° | 1 | 1.3 × 0.92 | 1.3 |
| 02-05 | Mid sightline break | `shoal_dock_fin` | 55, 0.35, 51.5 | 32° | 1 | 1.63 × 1.09 | 2.06 |
| 02-06 | Approach regroup cover | `barrel_rack` | 76.5, 0.35, 49 | 78° | 1 | 1.3 × 0.92 | 1.3 |
| 02-07 | Split entry cover | `broken_pillar` | 63, 0.35, 70.5 | -85° | 1.28 | 2.46 × 1.41 | 1.28 |
| 02-08 | Rear rotation landmark | `shoal_crate_stack` | 37.5, 0.35, 59 | -48° | 1.1 | 1.32 × 1.17 | 1.96 |
| 02-09 | Offset lane cover | `shoal_case_stack` | 57.5, 0.35, 75 | 32° | 1.35 | 1.65 × 1.09 | 1.98 |
| 02-10 | Contested room cover | `dumpster` | 40.5, 0.35, 36.5 | -12° | 1 | 2.08 × 1.16 | 1.3 |

## Layout 03

Two northern pockets sit above a split approach. The centre screen breaks up the cross-lane view, while the south loop has an offset landmark near its bend. [Editable level](../layouts/levels/contact_sheet/layout_03.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 03-01 | A entry screen | `computer_console` | 28.5, 0.35, 27 | 180° | 1.25 | 1.61 × 1.5 | 2.03 |
| 03-02 | A retake cover | `barrel_rack` | 28.5, 0.35, 39 | 0° | 1 | 1.3 × 0.92 | 1.3 |
| 03-03 | B entry screen | `shoal_crate_stack` | 72.5, 0.35, 32.5 | -167° | 1.1 | 1.32 × 1.17 | 1.96 |
| 03-04 | B retake cover | `dumpster` | 74.5, 0.35, 41 | 14° | 1 | 2.08 × 1.16 | 1.3 |
| 03-05 | Mid sightline break | `barrel_rack` | 42.5, 0.35, 51 | -12° | 1 | 1.3 × 0.92 | 1.3 |
| 03-06 | Approach regroup cover | `broken_pillar` | 20, 0.35, 61 | 23° | 1.28 | 2.46 × 1.41 | 1.28 |
| 03-07 | Split entry cover | `shoal_crate_stack` | 84.5, 0.35, 51.5 | 150° | 1.1 | 1.32 × 1.17 | 1.96 |
| 03-08 | Rear rotation landmark | `crate_stack` | 54.5, 0.35, 59 | -117° | 1.12 | 1.32 × 0.81 | 1.23 |
| 03-09 | Offset lane cover | `crate_stack` | 67.5, 0.35, 86.5 | 49° | 1.12 | 1.32 × 0.81 | 1.23 |
| 03-10 | Contested room cover | `shoal_dock_fin` | 47.5, 0.35, 22.5 | 149° | 1 | 1.63 × 1.09 | 2.06 |

## Layout 04

The west and east sites face across a broad, irregular middle. The outer north and south lanes each get a place to pause before turning back toward the sites. [Editable level](../layouts/levels/contact_sheet/layout_04.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 04-01 | A entry screen | `shoal_crate_stack` | 22.5, 0.35, 40.5 | 40° | 1.1 | 1.32 × 1.17 | 1.96 |
| 04-02 | A retake cover | `dumpster` | 17.5, 0.35, 34.5 | -140° | 1 | 2.08 × 1.16 | 1.3 |
| 04-03 | B entry screen | `shoal_dock_fin` | 80.5, 0.35, 52.5 | -75° | 1 | 1.63 × 1.09 | 2.06 |
| 04-04 | B retake cover | `broken_pillar` | 91.5, 0.35, 49.5 | 105° | 1.28 | 2.46 × 1.41 | 1.28 |
| 04-05 | Mid sightline break | `broken_pillar` | 56, 0.35, 51.5 | 158° | 1.28 | 2.46 × 1.41 | 1.28 |
| 04-06 | Approach regroup cover | `shoal_crate_stack` | 44, 0.35, 24.5 | 195° | 1.1 | 1.32 × 1.17 | 1.96 |
| 04-07 | Split entry cover | `shoal_case_stack` | 71.5, 0.35, 40 | 32° | 1.35 | 1.65 × 1.09 | 1.98 |
| 04-08 | Rear rotation landmark | `dumpster` | 49, 0.35, 81 | -12° | 1 | 2.08 × 1.16 | 1.3 |
| 04-09 | Offset lane cover | `shoal_dock_fin` | 32, 0.35, 63.5 | 136° | 1 | 1.63 × 1.09 | 2.06 |
| 04-10 | Contested room cover | `barrel_rack` | 78, 0.35, 66.5 | 142° | 1 | 1.3 × 0.92 | 1.3 |

## Layout 05

North and south sites flank an east–west middle. Outer-lane cover leaves the centre crossings open and gives the longer east approach a place to regroup. [Editable level](../layouts/levels/contact_sheet/layout_05.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 05-01 | A entry screen | `shoal_dock_fin` | 49, 0.35, 29.5 | 54° | 1 | 1.63 × 1.09 | 2.06 |
| 05-02 | A retake cover | `broken_pillar` | 42, 0.35, 24.5 | -126° | 1.28 | 2.46 × 1.41 | 1.28 |
| 05-03 | B entry screen | `c_locker` | 49, 0.35, 78 | 60° | 1.35 | 0.76 × 0.8 | 2.54 |
| 05-04 | B retake cover | `shoal_crate` | 42, 0.35, 74 | -120° | 1.4 | 1.65 × 1.49 | 1.25 |
| 05-05 | Mid sightline break | `shoal_crate_stack` | 58.5, 0.35, 55 | 195° | 1.1 | 1.32 × 1.17 | 1.96 |
| 05-06 | Approach regroup cover | `shoal_case_stack` | 21, 0.35, 54 | 32° | 1.35 | 1.65 × 1.09 | 1.98 |
| 05-07 | Split entry cover | `dumpster` | 54.5, 0.35, 29 | -155° | 1 | 2.08 × 1.16 | 1.3 |
| 05-08 | Rear rotation landmark | `shoal_dock_fin` | 69.5, 0.35, 68.5 | 5° | 1 | 1.63 × 1.09 | 2.06 |
| 05-09 | Offset lane cover | `barrel_rack` | 44, 0.35, 64 | 129° | 1 | 1.3 × 0.92 | 1.3 |
| 05-10 | Contested room cover | `broken_pillar` | 80.5, 0.35, 45 | 194° | 1.28 | 2.46 × 1.41 | 1.28 |

## Layout 06

West and east sites sit on an outer ring. The mid screen gives a short crossing, while the north arc and southern loop keep their longer fights. [Editable level](../layouts/levels/contact_sheet/layout_06.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 06-01 | A entry screen | `c_locker` | 29, 0.35, 53 | 120° | 1.35 | 0.76 × 0.8 | 2.54 |
| 06-02 | A retake cover | `shoal_crate` | 22.5, 0.35, 57.5 | -50° | 1.4 | 1.65 × 1.49 | 1.25 |
| 06-03 | B entry screen | `computer_console` | 81, 0.35, 56 | -76° | 1.25 | 1.61 × 1.5 | 2.03 |
| 06-04 | B retake cover | `barrel_rack` | 87, 0.35, 59 | 27° | 1 | 1.3 × 0.92 | 1.3 |
| 06-05 | Mid sightline break | `shoal_case_stack` | 52.5, 0.35, 54.5 | -13° | 1.35 | 1.65 × 1.09 | 1.98 |
| 06-06 | Approach regroup cover | `dumpster` | 41.5, 0.35, 28 | -12° | 1 | 2.08 × 1.16 | 1.3 |
| 06-07 | Split entry cover | `shoal_dock_fin` | 34.5, 0.35, 42.5 | -175° | 1 | 1.63 × 1.09 | 2.06 |
| 06-08 | Rear rotation landmark | `barrel_rack` | 54.5, 0.35, 79 | 15° | 1 | 1.3 × 0.92 | 1.3 |
| 06-09 | Offset lane cover | `broken_pillar` | 74, 0.35, 71 | 3° | 1.28 | 2.46 × 1.41 | 1.28 |
| 06-10 | Contested room cover | `shoal_crate_stack` | 71.5, 0.35, 39 | -174° | 1.1 | 1.32 × 1.17 | 1.96 |

## Layout 07

Three sites share a staggered north–south spine. The middle plant has its own pair of cover positions and the east lobe offers an alternate clear through the rooms. [Editable level](../layouts/levels/contact_sheet/layout_07.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 07-01 | A entry screen | `computer_console` | 44, 0.35, 32 | 0° | 1.25 | 1.61 × 1.5 | 2.03 |
| 07-02 | A retake cover | `barrel_rack` | 41.5, 0.35, 22.5 | -144° | 1 | 1.3 × 0.92 | 1.3 |
| 07-03 | B entry screen | `shoal_crate_stack` | 45.5, 0.35, 48.5 | 169° | 1.1 | 1.32 × 1.17 | 1.96 |
| 07-04 | B retake cover | `dumpster` | 43.5, 0.35, 58.5 | -11° | 1 | 2.08 × 1.16 | 1.3 |
| 07-05 | C entry screen | `shoal_dock_fin` | 43.5, 0.35, 74 | 180° | 1 | 1.63 × 1.09 | 2.06 |
| 07-06 | C retake cover | `broken_pillar` | 43.5, 0.35, 85.5 | 0° | 1.28 | 2.46 × 1.41 | 1.28 |
| 07-07 | Mid sightline break | `dumpster` | 54, 0.35, 44 | -102° | 1 | 2.08 × 1.16 | 1.3 |
| 07-08 | Approach regroup cover | `shoal_dock_fin` | 32.5, 0.35, 41.5 | -92° | 1 | 1.63 × 1.09 | 2.06 |
| 07-09 | Split entry cover | `barrel_rack` | 66.5, 0.35, 55.5 | -102° | 1 | 1.3 × 0.92 | 1.3 |
| 07-10 | Rear rotation landmark | `broken_pillar` | 69, 0.35, 78 | 54° | 1.28 | 2.46 × 1.41 | 1.28 |
| 07-11 | Offset lane cover | `shoal_crate_stack` | 38.5, 0.35, 66 | 121° | 1.1 | 1.32 × 1.17 | 1.96 |
| 07-12 | Contested room cover | `shoal_case_stack` | 58, 0.35, 23.5 | 173° | 1.35 | 1.65 × 1.09 | 1.98 |

## Layout 08

The northeast and southeast sites are joined by vertical lanes and a broad western floor. Cover on the west spur and southwest bay breaks up the long return to B. [Editable level](../layouts/levels/contact_sheet/layout_08.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 08-01 | A entry screen | `shoal_crate_stack` | 61, 0.35, 37 | 0° | 1.1 | 1.32 × 1.17 | 1.96 |
| 08-02 | A retake cover | `dumpster` | 61, 0.35, 26 | 180° | 1 | 2.08 × 1.16 | 1.3 |
| 08-03 | B entry screen | `shoal_dock_fin` | 70.5, 0.35, 73 | 180° | 1 | 1.63 × 1.09 | 2.06 |
| 08-04 | B retake cover | `broken_pillar` | 70.5, 0.35, 85 | 0° | 1.28 | 2.46 × 1.41 | 1.28 |
| 08-05 | Mid sightline break | `shoal_dock_fin` | 59, 0.35, 52 | -175° | 1 | 1.63 × 1.09 | 2.06 |
| 08-06 | Approach regroup cover | `barrel_rack` | 24, 0.35, 62 | 15° | 1 | 1.3 × 0.92 | 1.3 |
| 08-07 | Split entry cover | `broken_pillar` | 80, 0.35, 65 | -103° | 1.28 | 2.46 × 1.41 | 1.28 |
| 08-08 | Rear rotation landmark | `shoal_crate_stack` | 32, 0.35, 79.5 | -12° | 1.1 | 1.32 × 1.17 | 1.96 |
| 08-09 | Offset lane cover | `shoal_case_stack` | 51.5, 0.35, 76.5 | -175° | 1.35 | 1.65 × 1.09 | 1.98 |
| 08-10 | Contested room cover | `dumpster` | 73, 0.35, 28 | 168° | 1 | 2.08 × 1.16 | 1.3 |

## Layout 09

Three sites arc around a central void. Cover at the upper junction and on the southeast shelf gives the middle site separate reinforcement angles. [Editable level](../layouts/levels/contact_sheet/layout_09.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 09-01 | A entry screen | `shoal_dock_fin` | 23.5, 0.35, 56.5 | 0° | 1 | 1.63 × 1.09 | 2.06 |
| 09-02 | A retake cover | `broken_pillar` | 24.5, 0.35, 41 | 174° | 1.28 | 2.46 × 1.41 | 1.28 |
| 09-03 | B entry screen | `c_locker` | 51.5, 0.35, 52 | 0° | 1.35 | 0.76 × 0.8 | 2.54 |
| 09-04 | B retake cover | `shoal_crate` | 46.5, 0.35, 43 | -129° | 1.4 | 1.65 × 1.49 | 1.25 |
| 09-05 | C entry screen | `computer_console` | 81.5, 0.35, 37 | -97° | 1.25 | 1.61 × 1.5 | 2.03 |
| 09-06 | C retake cover | `barrel_rack` | 87.5, 0.35, 43.5 | 18° | 1 | 1.3 × 0.92 | 1.3 |
| 09-07 | Mid sightline break | `barrel_rack` | 67.5, 0.35, 50.5 | -12° | 1 | 1.3 × 0.92 | 1.3 |
| 09-08 | Approach regroup cover | `broken_pillar` | 74.5, 0.35, 35.5 | 37° | 1.28 | 2.46 × 1.41 | 1.28 |
| 09-09 | Split entry cover | `shoal_crate_stack` | 34, 0.35, 35.5 | 150° | 1.1 | 1.32 × 1.17 | 1.96 |
| 09-10 | Rear rotation landmark | `shoal_case_stack` | 39, 0.35, 74.5 | 32° | 1.35 | 1.65 × 1.09 | 1.98 |
| 09-11 | Offset lane cover | `dumpster` | 74, 0.35, 63.5 | 168° | 1 | 2.08 × 1.16 | 1.3 |
| 09-12 | Contested room cover | `shoal_dock_fin` | 37.5, 0.35, 56 | -85° | 1 | 1.63 × 1.09 | 2.06 |

## Layout 10

The two north-facing site pockets sit above a looping southern route. The central screen and lower cover provide distinct ways to advance and retake. [Editable level](../layouts/levels/contact_sheet/layout_10.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 10-01 | A entry screen | `c_locker` | 32.5, 0.35, 43 | 140° | 1.35 | 0.76 × 0.8 | 2.54 |
| 10-02 | A retake cover | `shoal_crate` | 27.5, 0.35, 49 | -40° | 1.4 | 1.65 × 1.49 | 1.25 |
| 10-03 | B entry screen | `computer_console` | 78.5, 0.35, 36 | -150° | 1.25 | 1.61 × 1.5 | 2.03 |
| 10-04 | B retake cover | `barrel_rack` | 83, 0.35, 43 | 36° | 1 | 1.3 × 0.92 | 1.3 |
| 10-05 | Mid sightline break | `broken_pillar` | 51.5, 0.35, 54.5 | -27° | 1.28 | 2.46 × 1.41 | 1.28 |
| 10-06 | Approach regroup cover | `shoal_crate_stack` | 68, 0.35, 28.5 | 168° | 1.1 | 1.32 × 1.17 | 1.96 |
| 10-07 | Split entry cover | `shoal_case_stack` | 84, 0.35, 53.5 | 131° | 1.35 | 1.65 × 1.09 | 1.98 |
| 10-08 | Rear rotation landmark | `dumpster` | 58, 0.35, 81 | 15° | 1 | 2.08 × 1.16 | 1.3 |
| 10-09 | Offset lane cover | `shoal_dock_fin` | 36, 0.35, 71 | 122° | 1 | 1.63 × 1.09 | 2.06 |
| 10-10 | Contested room cover | `barrel_rack` | 71, 0.35, 63.5 | 78° | 1 | 1.3 × 0.92 | 1.3 |

## Layout 11

A tall loop connects northern and southern sites. The east pocket provides a mid-route regroup point and the southeast turn breaks up the lower rotation. [Editable level](../layouts/levels/contact_sheet/layout_11.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 11-01 | A entry screen | `computer_console` | 43, 0.35, 27 | 15° | 1.25 | 1.61 × 1.5 | 2.03 |
| 11-02 | A retake cover | `barrel_rack` | 37, 0.35, 21 | -96° | 1 | 1.3 × 0.92 | 1.3 |
| 11-03 | B entry screen | `shoal_crate_stack` | 41, 0.35, 74 | 180° | 1.1 | 1.32 × 1.17 | 1.96 |
| 11-04 | B retake cover | `dumpster` | 41, 0.35, 82.5 | 0° | 1 | 2.08 × 1.16 | 1.3 |
| 11-05 | Mid sightline break | `shoal_crate_stack` | 55.5, 0.35, 42.5 | -177° | 1.1 | 1.32 × 1.17 | 1.96 |
| 11-06 | Approach regroup cover | `shoal_case_stack` | 71.5, 0.35, 40 | 17° | 1.35 | 1.65 × 1.09 | 1.98 |
| 11-07 | Split entry cover | `dumpster` | 83.5, 0.35, 56 | 15° | 1 | 2.08 × 1.16 | 1.3 |
| 11-08 | Rear rotation landmark | `shoal_dock_fin` | 63.5, 0.35, 76.5 | 122° | 1 | 1.63 × 1.09 | 2.06 |
| 11-09 | Offset lane cover | `barrel_rack` | 52.5, 0.35, 66 | -12° | 1 | 1.3 × 0.92 | 1.3 |
| 11-10 | Contested room cover | `broken_pillar` | 30.5, 0.35, 38.5 | -112° | 1.28 | 2.46 × 1.41 | 1.28 |

## Layout 12

The site pockets sit across a broad, stepped outline. B’s retake cover sits on its west split, where there is clearance to pass it, and its entry screen covers the opposite angle. [Editable level](../layouts/levels/contact_sheet/layout_12.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 12-01 | A entry screen | `shoal_crate_stack` | 24, 0.35, 34 | 166° | 1.1 | 1.32 × 1.17 | 1.96 |
| 12-02 | A retake cover | `dumpster` | 22, 0.35, 42 | -14° | 1 | 2.08 × 1.16 | 1.3 |
| 12-03 | B entry screen | `c_locker` | 79, 0.35, 49.5 | -90° | 1.15 | 0.64 × 0.68 | 2.16 |
| 12-04 | B retake cover | `broken_pillar` | 77, 0.35, 45.5 | -113° | 1.28 | 2.46 × 1.41 | 1.28 |
| 12-05 | Mid sightline break | `shoal_case_stack` | 51, 0.35, 44 | 62° | 1.35 | 1.65 × 1.09 | 1.98 |
| 12-06 | Approach regroup cover | `dumpster` | 64.5, 0.35, 41 | 15° | 1 | 2.08 × 1.16 | 1.3 |
| 12-07 | Split entry cover | `shoal_dock_fin` | 85.5, 0.35, 39.5 | 41° | 1 | 1.63 × 1.09 | 2.06 |
| 12-08 | Rear rotation landmark | `barrel_rack` | 52.5, 0.35, 81 | -12° | 1 | 1.3 × 0.92 | 1.3 |
| 12-09 | Offset lane cover | `broken_pillar` | 66.5, 0.35, 68.5 | 23° | 1.28 | 2.46 × 1.41 | 1.28 |
| 12-10 | Contested room cover | `shoal_crate_stack` | 32.5, 0.35, 52.5 | 168° | 1.1 | 1.32 × 1.17 | 1.96 |

## Layout 13

The crescent uses a southern staging neck and an upper return. Offset pieces at the east connector and southwest approach preserve the exits around the central void. [Editable level](../layouts/levels/contact_sheet/layout_13.json)

| ID | Role | Model | Position | Yaw | Scale | Footprint X × Z | Height |
| --- | --- | --- | --- | ---: | ---: | ---: | ---: |
| 13-01 | A entry screen | `shoal_dock_fin` | 22, 0.35, 45.5 | -76° | 1 | 1.63 × 1.09 | 2.06 |
| 13-02 | A retake cover | `broken_pillar` | 30.5, 0.35, 44 | 96° | 1.28 | 2.46 × 1.41 | 1.28 |
| 13-03 | B entry screen | `c_locker` | 76.5, 0.35, 47.5 | -23° | 1.35 | 0.76 × 0.8 | 2.54 |
| 13-04 | B retake cover | `shoal_crate` | 79.5, 0.35, 40 | 159° | 1.4 | 1.65 × 1.49 | 1.25 |
| 13-05 | Mid sightline break | `dumpster` | 49.5, 0.35, 51 | 15° | 1 | 2.08 × 1.16 | 1.3 |
| 13-06 | Approach regroup cover | `shoal_dock_fin` | 61, 0.35, 22.5 | 32° | 1 | 1.63 × 1.09 | 2.06 |
| 13-07 | Split entry cover | `barrel_rack` | 75.5, 0.35, 58.5 | 78° | 1 | 1.3 × 0.92 | 1.3 |
| 13-08 | Rear rotation landmark | `broken_pillar` | 54.5, 0.35, 79 | -85° | 1.28 | 2.46 × 1.41 | 1.28 |
| 13-09 | Offset lane cover | `shoal_crate_stack` | 28.5, 0.35, 63.5 | -75° | 1.1 | 1.32 × 1.17 | 1.96 |
| 13-10 | Contested room cover | `shoal_case_stack` | 65.5, 0.35, 36.5 | 167° | 1.35 | 1.65 × 1.09 | 1.98 |

## Verification

Ore’s tactical map checks load each map, check buy-phase separation and defender access, test open paths between spawns, sites and orbs, and verify movement obstruction, a blocked sightline and a reachable bypass for every cover piece. The match-flow simulator also exercises agent selection, buy, plant, defuse and side swap.

Renders show the assembled Ore levels. Human 5v5 balance and timing are unmeasured.
