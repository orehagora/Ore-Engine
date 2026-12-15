# Spillway Yard Ore construction guide

**Reference title and map** — VALORANT, Haven. Riot describes Haven as a three-site map that gives both teams more territory to contest. Spillway Yard uses that gameplay premise in an original municipal waterworks with opposing side spawns, two routes around a central filter bank, and an elevated third site. [Riot Games map guide](https://playvalorant.com/en-us/maps/)

![Overhead Ore grid showing walls, route junctions, cover, props, three objectives and four colour-coded buy barriers](valorant_spillway_yard_grid.png)

## Play-time target

Target 30–40 min for a standard match and 12–15 min for the short format. This map contributes to the 20 h Ore achievement route.
[Match and achievement timing](../../titles/PLAYTIME_TARGETS.md#valorant)

## 1. Set the grid and lay the ground

1. Open a scratch level in **F2 → Level**. Under **Block grid**, enable the grid and set **Grid size X / Y / Z (m)** to `120 / 16 / 100`. Set **Cell size (m)** to `1` and switch to **Top** view. X increases east, Z increases south, and Y increases up. The northwest corner of the canvas is `(0, 0, 0)`.
2. Every block row below gives two opposite corners, **Min** and **Max**, in metres and in Ore's `(X, Y, Z)` order. Use **Small block** to start placement, enter `Max − Min` in **Block size X / Y / Z (m)** and use **Layer Y** for the underside when placing against the grid. In the object properties, verify **position** is `(Min + Max) / 2`. A click on an existing face may change the attachment point.
3. Set **Layer Y** to `0` and place G01. Its four upper vertices are `(4, 1, 4)`, `(116, 1, 4)`, `(116, 1, 96)`, `(4, 1, 96)`. The lower vertices have the same X and Z at Y `0`. In Ore, enter **size** `(112, 1, 92)` and **position** `(60, 0.5, 50)` to create all eight vertices in one operation.
4. Add G02 to G05 on top. Keep the wall ends flush. Inside the perimeter, the ordinary walking surface is at Y `1`.

| ID | Piece | Min `(X, Y, Z)` | Max `(X, Y, Z)` |
|---|---|---|---|
| G01 | Concrete foundation | `(4, 0, 4)` | `(116, 1, 96)` |
| G02 | North retaining wall | `(4, 1, 4)` | `(116, 7, 6)` |
| G03 | South retaining wall | `(4, 1, 94)` | `(116, 7, 96)` |
| G04 | West retaining wall | `(4, 1, 6)` | `(6, 7, 94)` |
| G05 | East retaining wall | `(114, 1, 6)` | `(116, 7, 94)` |

## 2. Place the big route dividers

1. Place M01 and M02. Together they leave a **10 m** east–west passage between Z `52` and `62`, with a second route south of M02. Add the west splitter M03 and east approach screen M06.
2. Add the spawn divider blocks M04 and M05. Add M07–M10 at right angles to the dividers. The return walls meet the outer retaining walls and leave two **3 m** entrances per spawn. Those four gaps receive the temporary barriers in step 7. Use `concrete` for all these pieces.

| ID | Piece | Min `(X, Y, Z)` | Max `(X, Y, Z)` |
|---|---|---|---|
| M01 | Filter bank | `(40, 1, 35)` | `(70, 9, 52)` |
| M02 | Pump house | `(47, 1, 62)` | `(63, 8, 79)` |
| M03 | West route splitter | `(30, 1, 48)` | `(32, 5, 65)` |
| M04 | Attack spawn divider | `(23, 1, 43)` | `(25, 6, 58)` |
| M05 | Defence spawn divider | `(102, 1, 44)` | `(104, 6, 56)` |
| M06 | East approach screen | `(79, 1, 50)` | `(89, 5, 52)` |
| M07 | Attack spawn north return | `(6, 1, 38)` | `(25, 6, 40)` |
| M08 | Attack spawn south return | `(6, 1, 61)` | `(25, 6, 63)` |
| M09 | Defence spawn north return | `(102, 1, 39)` | `(114, 6, 41)` |
| M10 | Defence spawn south return | `(102, 1, 59)` | `(114, 6, 61)` |

## 3. Frame the two ground-level sites

1. Assemble **A Basin** in the northwest. Leave the south opening at X `18–25`, Z `30–32` and the east opening at X `36–38`, Z `18–25`.
2. Assemble **B Loading Bay** in the southeast. Leave the west opening at X `74–76`, Z `72–80`, the north opening at X `84–92`, Z `63–65`, and the east opening at X `104–106`, Z `75–84`.
3. Put up the four canopy posts in B before setting its roof. The roof underside is Y `4`, giving **3 m** of clearance over the slab. Use `brick` for A01–A04 and `concrete` for B01–B10. Use `metal_plate` for the roof.

| ID | Piece | Min `(X, Y, Z)` | Max `(X, Y, Z)` |
|---|---|---|---|
| A01 | South wall, west piece | `(6, 1, 30)` | `(18, 6, 32)` |
| A02 | South wall, east piece | `(25, 1, 30)` | `(38, 6, 32)` |
| A03 | East wall, north piece | `(36, 1, 6)` | `(38, 6, 18)` |
| A04 | East wall, south piece | `(36, 1, 25)` | `(38, 6, 30)` |
| B01 | West wall, north piece | `(74, 1, 65)` | `(76, 6, 72)` |
| B02 | West wall, south piece | `(74, 1, 80)` | `(76, 6, 94)` |
| B03 | North wall, west piece | `(74, 1, 63)` | `(84, 6, 65)` |
| B04 | North wall, east piece | `(92, 1, 63)` | `(106, 6, 65)` |
| B05 | East wall, north piece | `(104, 1, 65)` | `(106, 6, 75)` |
| B06 | East wall, south piece | `(104, 1, 84)` | `(106, 6, 94)` |
| B07 | Canopy post NW | `(79, 1, 84)` | `(80, 4, 85)` |
| B08 | Canopy post NE | `(100, 1, 84)` | `(101, 4, 85)` |
| B09 | Canopy post SW | `(79, 1, 89)` | `(80, 4, 90)` |
| B10 | Canopy post SE | `(100, 1, 89)` | `(101, 4, 90)` |
| B11 | Canopy roof | `(79, 4, 84)` | `(101, 5, 90)` |

## 4. Build the raised Spillway Deck

1. Place C01. Its top is Y `3`, two metres above the yard.
2. Place C02 and C03 at the sizes below. Expand **Vertex heights** and leave the four bottom values at `0%`. Enter the top values in the order `X− Z−`, `X+ Z−`, `X− Z+`, `X+ Z+`. The low ends meet the ground at Y `1`. The high ends meet the deck at Y `3`. The ramp blocks extend into the foundation to keep the foot of each ramp level with the walking surface.
3. Place C04–C09 along the exposed deck edges and C10–C13 along the ramp sides. Use `concrete` for the deck and walls and `metal_plate` for both ramp surfaces.

| ID | Piece | Min `(X, Y, Z)` | Max `(X, Y, Z)` | Top vertex heights |
|---|---|---|---|---|
| C01 | Deck slab | `(82, 1, 15)` | `(105, 3, 34)` | Default |
| C02 | West ramp, rises east | `(70, 0, 22)` | `(82, 3, 29)` | `33.333%, 100%, 33.333%, 100%` |
| C03 | South ramp, rises north | `(91, 0, 34)` | `(98, 3, 46)` | `100%, 100%, 33.333%, 33.333%` |
| C04 | North deck wall | `(82, 3, 15)` | `(105, 5, 16)` | Default |
| C05 | East deck wall | `(104, 3, 16)` | `(105, 5, 33)` | Default |
| C06 | West deck wall, north piece | `(82, 3, 16)` | `(83, 5, 22)` | Default |
| C07 | West deck wall, south piece | `(82, 3, 29)` | `(83, 5, 33)` | Default |
| C08 | South deck wall, west piece | `(82, 3, 33)` | `(91, 5, 34)` | Default |
| C09 | South deck wall, east piece | `(98, 3, 33)` | `(105, 5, 34)` | Default |
| C10 | West ramp north guard | `(70, 1, 21)` | `(82, 5, 22)` | Default |
| C11 | West ramp south guard | `(70, 1, 29)` | `(82, 5, 30)` | Default |
| C12 | South ramp west guard | `(90, 1, 34)` | `(91, 5, 46)` | Default |
| C13 | South ramp east guard | `(98, 1, 34)` | `(99, 5, 46)` | Default |

## 5. Fit the cover blocks

Add each block separately. Use `concrete` for K01, K02, K05 and K06. Use `metal_plate` for K03, K04, K07, K08 and K09. K02, K04 and K05 are metre-high cover. Check them both standing and crouched with the tactical controller.

| ID | Piece | Min `(X, Y, Z)` | Max `(X, Y, Z)` |
|---|---|---|---|
| K01 | Basin machinery | `(23, 1, 14)` | `(28, 3.5, 20)` |
| K02 | Basin low curb | `(10, 1, 22)` | `(14, 2, 26)` |
| K03 | Loading Bay cargo block | `(94, 1, 75)` | `(99, 3.5, 81)` |
| K04 | Loading Bay low pallet | `(79, 1, 76)` | `(82, 2, 80)` |
| K05 | Loading Bay canopy bench | `(84, 1, 87)` | `(93, 2, 89)` |
| K06 | Deck equipment cabinet | `(99, 3, 19)` | `(102, 5.5, 23)` |
| K07 | Deck service enclosure | `(85, 3, 29)` | `(88, 5, 31)` |
| K08 | North bypass cargo block | `(52, 1, 25)` | `(57, 3.5, 29)` |
| K09 | Lower bypass cargo block | `(56, 1, 84)` | `(60, 3.5, 87)` |

## 6. Add each model and rock

Pick each asset by ID in the Level editor palette. After placing it, enter the listed **position**, **turn (yaw)** and **scale**. The Y value is the model's floor anchor. These models ship with the Ore project and their collision extents come from their asset metadata.

| ID | Model asset | Position `(X, Y, Z)` | Yaw | Scale |
|---|---|---|---|---|
| P01 | `notice_board` | `(12, 1, 41)` | `0°` | `1` |
| P02 | `oil_drum` | `(22, 1, 44)` | `0°` | `1` |
| P03 | `oil_drum` | `(22, 1, 46)` | `0°` | `1` |
| P04 | `boulder_round` | `(9, 1, 10)` | `25°` | `1` |
| P05 | `boulder_round` | `(11, 1, 8)` | `75°` | `0.75` |
| P06 | `crate_stack` | `(33, 1, 10)` | `0°` | `1.5` |
| P07 | `oil_drum` | `(66, 1, 54)` | `0°` | `1` |
| P08 | `crate_stack` | `(80, 1, 69)` | `90°` | `1.5` |
| P09 | `oil_drum` | `(96, 1, 88)` | `0°` | `1` |
| P10 | `oil_drum` | `(97, 1, 89)` | `0°` | `1` |
| P11 | `crate_stack` | `(101, 3, 29)` | `90°` | `1.5` |
| P12 | `oil_drum` | `(101, 3, 31)` | `0°` | `1` |
| P13 | `notice_board` | `(110, 1, 43)` | `180°` | `1` |
| P14 | `boulder_round` | `(11, 1, 88)` | `40°` | `1.25` |

## 7. Set the objectives, spawns and buy barriers

Use the following `sites` entries when configuring the new arena under `tactical.maps`. `at` is the floor centre of each objective. `hold` gives the defending bots their initial position. The radius is in metres and is measured on X/Z. Save the assembled blocks and prop items into that map entry's `items`. Keep `edit_grid` on the parent record for editor access. The tactical loader uses the selected map's `items`, `spawns` and `sites` to populate the running match.

| Site name | `at` `(X, Y, Z)` | `radius` | `hold` `(X, Y, Z)` |
|---|---|---|---|
| A Basin | `(18, 1, 17)` | `4` | `(23, 1, 24)` |
| B Loading Bay | `(89, 1, 78)` | `4` | `(90, 1, 70)` |
| C Spillway Deck | `(93, 3, 24)` | `4` | `(89, 3, 21)` |

For `spawns`, use two arrays of five triples in this order. For a standalone editor walk, also use the first attacker point as the player start.

| Team | Slot 1 | Slot 2 | Slot 3 | Slot 4 | Slot 5 |
|---|---|---|---|---|---|
| Attack | `(15, 1, 49)` | `(12, 1, 46)` | `(18, 1, 46)` | `(12, 1, 53)` | `(18, 1, 53)` |
| Defence | `(108, 1, 50)` | `(105, 1, 47)` | `(111, 1, 47)` | `(105, 1, 53)` | `(111, 1, 53)` |

Enter one segment per row in the map's `barriers` array. Each end extends `0.25 m` into a wall. The guide uses red and blue to show which spawn each segment closes. Ore currently renders all four barriers amber during the buy phase. Its default barrier is 5 m tall from Y `0`, so it rises 4 m above this level's slab.

| ID | Plan colour | Opening | `a` `[X, Z]` | `b` `[X, Z]` |
|---|---|---|---|---|
| R1 | Red | Attack north, between M07 and M04 | `[24, 39.75]` | `[24, 43.25]` |
| R2 | Red | Attack south, between M04 and M08 | `[24, 57.75]` | `[24, 61.25]` |
| D1 | Blue | Defence north, between M09 and M05 | `[103, 40.75]` | `[103, 44.25]` |
| D2 | Blue | Defence south, between M05 and M10 | `[103, 55.75]` | `[103, 59.25]` |

```json
{
  "barriers": [
    {"a": [24, 39.75], "b": [24, 43.25]},
    {"a": [24, 57.75], "b": [24, 61.25]},
    {"a": [103, 40.75], "b": [103, 44.25]},
    {"a": [103, 55.75], "b": [103, 59.25]}
  ]
}
```

## 8. Walk every route on the grid

Follow each row left to right using floor coordinates `(X, Y, Z)`. The wall and obstacle tables form the corridors. Use these points as centreline marks when assembling or testing the level. After the buy phase, each row can be walked in reverse. Switch between rows at any shared waypoint.

| Route | Ordered waypoints `(X, Y, Z)` |
|---|---|
| Attack spawn to Basin A through R1 | `(15, 1, 49)` → `(18, 1, 41.5)` → `(24, 1, 41.5)` → `(27, 1, 41.5)` → `(27, 1, 36)` → `(21, 1, 36)` → `(21, 1, 31)` → `(21, 1, 23)` → `(18, 1, 17)` |
| Attack spawn to central junction through R2 | `(15, 1, 49)` → `(20, 1, 59.5)` → `(24, 1, 59.5)` → `(27, 1, 59.5)` → `(27, 1, 67)` → `(36, 1, 67)` → `(36, 1, 57)` |
| Central junction to Loading Bay B north entrance | `(36, 1, 57)` → `(88, 1, 57)` → `(88, 1, 64)` → `(88, 1, 70)` → `(89, 1, 78)` |
| South bypass to Loading Bay B west entrance | `(36, 1, 67)` → `(36, 1, 89)` → `(68, 1, 89)` → `(68, 1, 74)` → `(75, 1, 74)` → `(84, 1, 74)` → `(89, 1, 78)` |
| Basin A east entrance to Spillway Deck C west ramp | `(18, 1, 17)` → `(18, 1, 22)` → `(37, 1, 22)` → `(62, 1, 22)` → `(65, 1, 25.5)` → `(70, 1, 25.5)` → `(76, 2, 25.5)` → `(82, 3, 25.5)` → `(93, 3, 24)` |
| Defence spawn to Spillway Deck C south ramp through D1 | `(108, 1, 50)` → `(107, 1, 42.5)` → `(103, 1, 42.5)` → `(100.5, 1, 42.5)` → `(100.5, 1, 48)` → `(94.5, 1, 48)` → `(94.5, 1, 46)` → `(94.5, 2, 40)` → `(94.5, 3, 34)` → `(93, 3, 24)` |
| Defence spawn to east junction through D2 | `(108, 1, 50)` → `(107, 1, 57.5)` → `(103, 1, 57.5)` → `(100, 1, 57.5)` |
| East junction to Loading Bay B east entrance | `(100, 1, 57.5)` → `(100, 1, 62)` → `(110, 1, 62)` → `(110, 1, 79.5)` → `(105, 1, 79.5)` → `(101, 1, 79.5)` → `(101, 1, 73)` → `(90, 1, 73)` → `(89, 1, 78)` |
| East junction to central passage | `(100, 1, 57.5)` → `(88, 1, 57)` |
| Central junction to Basin A south entrance | `(36, 1, 57)` → `(36, 1, 36)` → `(21, 1, 36)` → `(21, 1, 31)` → `(21, 1, 23)` → `(18, 1, 17)` |
| Loading Bay B north approach to Spillway Deck C | `(88, 1, 57)` → `(94.5, 1, 57)` → `(94.5, 1, 48)` |
| Loading Bay B canopy access | `(89, 1, 78)` → `(89, 1, 85.5)` → `(94.5, 1, 85.5)` |

## 9. Check the assembled level

1. During buy time, walk up to both marked exits from each spawn. After the timer, walk through both openings. Check the wall joints for gaps and confirm that neither spawn can reach a site with its two barriers closed.
2. Follow the route waypoints with the cover and models in place. Check the ramp seams at Y `1` and Y `3`, the headroom under the canopy, and sightlines past the low blocks while crouched.
3. In a tactical match, plant and defuse at all three objectives. Check that bots can reach the deck by both ramps and that both teams can rotate between sites during a round.

