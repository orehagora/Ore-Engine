# Signal Cistern generation plan

Estimated prompt to verified playable game is **35 minutes**. Target for the full human achievement route is **3–5 minutes** on a first attempt.

## World decision

One fixed level. Generate the layout at build time and load the same authored result on each run. Wave Function Collapse assembles an original cistern from 8 × 8 m cells. The player crosses a dry, open-air waterworks, fetches an amber key, opens the intake gate, climbs to a relay, then reaches the release chamber. The reference is the original build and obstacle sheets for this game.

> Generate a set of rules to create a map in 'Signal Cistern' using the Ore engine map editor

The overhead is a stepped outline with a southern key bay projecting east, a relay platform projecting west, and a narrower exit at the north. Cap unused cells. Pin the entrance, key, hub, raised relay and release cells. Require the key bay to join the entrance, the intake gate to join the entrance and hub, and the release gate to join the hub and exit. Collapse the remaining cell choices with directional sockets for capped edges and walkable openings. Vary side alcoves and wall recesses where they preserve the required sequence. Validate the entire connectivity graph for gate bypasses and dead ends on the achievement route.

The entry, key bay, hub and release chamber are open-air with 2.8 m retaining walls. Floor level is 0 m in those spaces. The west relay cell rises to 1 m by a walkable ramp. The release marker stands in the far chamber with open sky above it. Aim for 3 m passages, with 2 m at the gate openings. Review the assembled seams, ramp join, clear width, and wall caps in Ore. Use dark slate flooring, teal tile accents and amber details to guide orientation.

## Puzzles, pacing and achievements

The starting instructions tell players to find the amber key and raise the relay. Touching the key collects it. Approaching the intake with the key opens the gate. Stepping within the relay lever's reach activates it. Only then does the northern gate open. Walking into the release marker wins. A replay resets the level state. Achievement progress uses Ore's persistent tracker.

| Section | Beats and 100% budget | Difficulty |
|---|---|---|
| Entry and amber key bay | 15–30 s to orient, 30–50 s to explore and collect the key, 15–25 s to return to the gate | Easy. One key and one matching gate. |
| Hub and relay | 20–35 s to locate and climb the relay approach, 20–35 s to return to the hub | Moderate. Identify the elevated branch and track a second prerequisite. |
| Release chamber | 15–25 s to cross the second gate and reach the finish, plus 45–95 s for wrong turns or a replay across the route | Easy. One exit after the prerequisite. |

| Achievement ID | Condition | Eligible location | Required slot and mechanic |
|---|---|---|---|
| `amber_current` | Collect the amber key once | Key bay | `amber_key`, Ore key pickup |
| `relay_online` | Activate the west relay once | Raised relay | `west_relay`, proximity switch |
| `cistern_released` | Enter the release zone after the northern gate opens | Release chamber | `release_marker`, goal volume |

Verify that a player cannot enter the hub without the key or reach the release without the relay. The successful route is entry → key bay → intake → relay → release. There is no failure timer or finite resource.

## Actor and obstacle plan

The first-person operator uses the existing player controller. Non-player AI, enemies, allies, neutral creatures and bespoke character assets are **NA**. Planned interactive objects are one amber key, one relay lever, two gates and one release marker. Use Ore's key, dungeon gate, lever and finish marker where suitable. Add a spare crate in the bay and one low pipe or equivalent obstacle in the hub, clear of mandatory approaches. Record the final asset IDs, tint, positions and collision footprints. Score placed assets against the obstacle sheet. Use a separate non-colliding pink X inside the visible bounds of each asset below 80.

## Generation estimate

| Activity | Elapsed minutes | Basis |
|---|---:|---|
| Reference and planning | 5 | Original cistern rules, full route and three goals |
| Coding | 7 | Seeded WFC exporter and record wiring. Ore already provides gates, keys, switches and achievements |
| Layout and Ore assembly | 8 | One level, with a raised branch, two gates and clear edge joins |
| Modelling and materials | 5 | Existing pieces, tinting, obstacle sheet, asset fit and markers if needed |
| Characters and animation | 0 | First-person controller and existing interaction animations |
| Integration and verification | 7 | Launch, route, goals, overhead and eye-level review |
| Retry allowance | 3 | Navigation, gate or elevation correction |

The timings assume a usable Ore build and include generation and export on demand.

## Build guide

Seed 47 produced five required rooms and two side alcoves. The occupied footprint is 24 × 24 m with missing
cells at the northwest and east-central edges. Walls are 0.48 m thick, with fitted posts capping edge joins.
The clear openings are 3 m at the key bay and 2 m at the gates, alcoves and ramp. Each room is 8 m across.
The shortest direct room-to-room movement follows the entrance, key bay, intake gallery, ramp and release
routes shown in the 2 m grid plan. The raised room's floor stays at +1 m across the landing. Its ramp runs
west for 2 m with the bottom set 0.1 m off the gallery floor to meet the top cleanly.

Ore's starter key-and-switch layout is a straight sequence of gates. Signal Cistern's two lateral branches
require out-and-back traversal and its raised relay is visible up a ramp. The unroofed slate and teal retaining
walls describe a waterworks with an intentionally exposed sky. The map uses original geometry and original
placement of Ore's existing props.

[Top-down build plan](signal_cistern_plan.png) · [Obstacle reference sheet](signal_cistern_obstacles.png)

| Reference | Ore placement (x, y, z), count and tint | Collision | Fit / 100 |
|---|---|---|---:|
| 01 Drain pipe | `pipe_run`, (2.50, 0, 3.56), one, blue steel with brass wheel | Against the wall, with no model collider | 74 |
| 02 Supply crate | `crate`, (9.5, 0, 10.5), one, tan timber | 0.9 m cube | 95 |
| 03 Sluice gates | `door_dungeon`, (0, 0, 4) and (0, 0, −4), amber and teal | 2 × 2.4 × 0.45 m each, moved with the panel | 95 |
| 04 Amber key | `key`, (9, 0.15, 7), one, amber | Proximity pickup, no collider | 92 |
| 05 Relay lever | `lever`, (−9, 1, 0), one, green knob and slate-metal base | 0.6 × 0.3 × 0.45 m, proximity switch | 93 |
| 06 Release pad | `sg_pad`, (0, 0, −11), one, teal and ivory | Floor marker, no collider | 92 |
| 06 Ramp | `kit_ramp_stone`, (−3, 0.1, 0), one, yaw 90°, pale slate | 2 m wide slope with a 1 m rise over 2 m | 90 |

The common crate, key, gate and lever use the matching Ore catalogue grades as their fit estimates. The
ramp, pad and pipe grades are maker assessments against this title's sheet and Ore views. The drain pipe
has three narrow tubes and an offset wheel where the reference calls for a single wide pipe and central
valve. Its marker is a separate pink X built from ghost boxes with no collision. It remains open for
visual replacement. Enemies and combat obstacles are absent by design.

## Play and verify

In Ore, enter `signal cistern` as the game prompt. Use WASD and the mouse, and press J to open achievements
in a build with the list panel. Numpad + switches between human control and the auto-player. Find the amber
key, walk into range of the west relay, and cross the open north gate to the circular release pad.

- Build the level with `python tools/generate_signal_cistern.py`. The fixed level file is
  [signal_cistern.json](../../layouts/levels/signal_cistern.json). Seed and room metadata are included in the
  export. Seed 47 is the shipped layout.
- Run `engine/build/bin/RelWithDebInfo/OreEngine.exe --sim expect "signal cistern"` to verify the finish, the
  achievement IDs and zero falls or stuck waits. Run `python tools/game_check.py "signal cistern" --exe
  engine/build/bin/RelWithDebInfo/OreEngine.exe --seconds 65` for load, both bot paces and rendered level views.
- The normal auto-player cleared in 18.2 s and earned the three achievements at 6.1, 13.1 and 17.1 s. The
  human-paced bot cleared in 35.0 s with all three earned. Those runs follow known routes. The first-time human
  estimate remains unmeasured.
- Each gate held when its prerequisite was removed from a test copy. In both cases the auto-player approached
  within 0.53 m and stayed outside. The WFC layout checks passed for 128 seeds, including matching edge sockets,
  full connectedness and no path around either progression gate.
- The editor worker accepted the generated record with all 68 items. Ore's rendered overhead and eye-level
  views were used to inspect shell joins, the ramp, the gate opening and the pipe marker.
- The normal game worker returned from editor mode, finished the level and saved all three achievements in
  an isolated profile. Prompt-to-verified-playable took about 14 minutes against the 35-minute estimate.

### Archway correction

The original 2 m rectangular wall cutout left the space around the curved frame visible at the shoulders.
Both gates now pair the `door_dungeon` frame with `signal_arch_infill`. The infill fits the original six-segment
outer arch with its 0.98 m radius and 1.45 m springline and sits behind the front and rear stone faces.
The vertical strips close the narrow edge between each jamb and the rectangular wall. The model is
visual infill and the original door collision is retained. Ore renders were checked from the closed front
and the open reverse approach. The repaired 70-item level passed all three achievement checks, with an
18.2 s bot clear, zero falls and zero stuck waits.
