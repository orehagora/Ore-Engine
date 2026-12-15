# General tactical shooter map rules for Ore

Use these rules as a starting point for tactical shooter levels. Apply the original game's objective types, player count, movement, round structure, and setup rules to each map. The two- and three-site examples illustrate plant-and-defuse layouts.

## Baseline from the accepted Ore roster

Use the [13-map roster](TACTICAL_MAP_ROSTER.md) and its [same-scale silhouette sheet](tactical_map_shapes.png) when reviewing new Ore tactical maps.

- Write the map’s shape and visual style into the generation brief. Compare its footprint, routes, and landmarks with the closest roster maps.
- Vary hallway widths within each map. Keep uninterrupted straight runs at **40 m or less**, including end joins. Break longer routes with a real turn or a distinct room. Record the measured runs and nominal clear widths in the guide.
- Place cover while laying out the routes. Give each site and major contested room several useful positions, and add offset cover or landmarks along wide approaches. Mix low cover and standing screens, leave deliberate open fights, and judge density overhead and at player eye height. Use the roster’s **10–13 cover pieces and landmarks per map** as a reference and adjust for the map’s size and route design.
- Deliver an editable level, a named game prompt, a coordinate guide, marked overhead and perspective views, and an obstacle sheet with asset IDs, placements, and collision. In Ore, check obstacle collision, passing space, gates, rotations, and every objective in both setup and live play as applicable.

## Competitive selection

- Competitive matchmaking draws the map automatically. Put **three copies of every eligible map** into the queue's bag, shuffle them, and draw without replacement when a match is found. Refill and reshuffle when the bag is exhausted. Keep the remainder across matches and restarts. A change to the eligible map pool starts a fresh bag.
- Apply the same rule to other randomized lobby choices. Use separate bags for maps, AI characters, and AI difficulty. Filter AI characters by role and team eligibility first, and keep human picks. Draw from the rank-eligible difficulty set once at agent lock and use that difficulty for the whole match.
- Use stable option IDs and give each queue or eligible pool its own bag. In multiplayer the match host owns the draw and shares the result with the lobby. A search cancelled before a match is found spends no map draw. A direct editor or standalone level prompt opens its named map.

Ore uses this three-copy rule for local matchmaking. Riot describes its later competitive map selection in terms of the players’ recent match history. [Riot’s map diversity notes](https://playvalorant.com/en-us/news/dev/valorant-systems-health-series-map-diversity/)

## Start with the original map

Use the [map design brief](../../.claude/skills/stream-everything-ps1/levels.md#map-design-brief) for each reference. Compare the original and the new draft on their objective and route structure, first contact, rotations, sightlines, and cover. Mark the important differences on the draft, then check them again after the map is built. Use the source comparison to set gameplay goals and keep the Ore layout original.

Set the [match and achievement targets](../titles/PLAYTIME_TARGETS.md#valorant) before drawing routes. Record the round limit, setup and objective timers, overtime rule, and expected time from barrier drop to first contact, from staging to site entry, and between sites for a rotation or retake. Check both sides at the configured movement speed.

After setting the achievements, check the [actor and object roster](../titles/ACTOR_ROSTERS.md#valorant). Place starts and objective interaction space for the roles and goals that the map supports.

## What the VALORANT layouts show

This ruleset draws on the published in-game minimaps for all 13 standard plant-and-defuse maps, including maps outside the current competitive rotation. The minimaps show horizontal footprints, obstacles and connections. Use Riot's descriptions for special movement, dynamic walls and other features the top-down image cannot explain by itself. [Standard map minimaps](https://wiki.playvalorant.com/en-us/Maps#Standard) · [Riot Games map guide](https://playvalorant.com/en-us/maps/)

| Maps | What to take into an original design |
|---|---|
| Ascent, Sunset, Pearl, Corrode | The middle is territory worth contesting when it leads to another entrance, opens a rotation or creates a two-sided site hit. A plaza or a short link can do more work than a long corridor. |
| Bind, Fracture | A conventional mid is optional. If it disappears, give teams another way to change the attack direction. Draw that link as one-way on the plan if players cannot return the same way. |
| Haven, Lotus | A third plant site changes coverage and rotations. Give the middle site a distinct role, and make it possible to retake it without first clearing an entire flank site. |
| Breeze, Icebox, Split | Different sites can demand different fights. Contrast long sightlines with close cover, or a broad floor with a raised angle that has a readable escape route. |
| Abyss, Summit | A shortcut, height change or moving divider earns its place when it changes how players cross or defend a space. Test each reachable state and keep a clear ordinary route. |

## 1. Draw the routes before the walls

- **Two sites.** Start with A and B, a main entry to each, and a distinct split or flank to each. Mid is useful when controlling it opens a site-side entrance or changes rotation options. A no-mid layout needs another meaningful way to switch pressure.
- **Three sites.** Give the sites different jobs. A might offer a long entry and a tighter split. B might be a compact objective that makes mid control matter. C might offer an outside lane and a connector from mid. Trace a defender-side route to every site. A single contested doorway should never be the only way to rotate between two objectives.
- Two entries count as two options when their exit angles, sightlines or timing differ. If both arrive at the same doorway before the fight, treat them as a single entry when checking the route graph.
- Mark attacker staging, first contact, site entry, plant area and retake access on the sketch. Place the plant area within the larger site room. Give players room to get to cover after planting and defenders room to clear back onto the site.
- Give each main approach a sequence of spaces. Start at a staging area, offer a place to regroup before exposure, and then tighten the route into the first contested angle. Vary the width and turning angles so every fight does not feel like the end of the same corridor. Place the hardest angles deeper in contested territory. [Riot’s early map angle changes](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-1-02/)
- Make mid control useful in stages. A team should be able to gain enough space to turn into one link before exposing itself to every mid angle. For a three-site map, test whether reinforcing the middle objective is possible while both outside sites remain contested. [Riot’s Corrode rotation and mid changes](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-13-08/)

## 2. Divide the map in the buy phase

Use these rules when the mode has a buy or setup phase with restricted movement. For a mode without those mechanics, use the source map's spawn, opening, and access rules.

- Place red barriers across exits from attacker staging into contested routes. Place blue barriers on the attacker-facing approaches to the sites. Leave every defender approach, hold point and rear rotation open during setup.
- With barriers raised, walk from every defence spawn to every site and back. Attackers should be able to stage at their gates without entering a plant area or crossing into the defender staging network. With barriers lowered, run every entry and retake route in both directions.
- In Ore, measure barrier endpoints in X/Z and embed the ends in solid geometry. Check the finished wall faces after any diagonal cut. Check height against the walking surface and nearby climbable cover. Plan colours identify sides. The current Ore tactical renderer uses amber for runtime buy barriers.

## 3. Shape the playable space around the fights

**The grid is for measurement and placement. Finished sites, approaches and major cover must have shapes that serve their role.**

- Avoid perfect cubes as default cover and repeating axis-aligned corridors as the default route shape. Straight retaining walls, doorway jambs and foundation panels can use simple blocks. A site made solely from a rectangular room and identical square cover fails the shape check.
- Vary hallway widths for passing, regrouping and contested exits. Cap each uninterrupted straight run at **40 m**, including its end joins. Break longer routes with real bends or distinct rooms and include the measured runs and nominal clear widths in the build guide.
- Pick one structural wall thickness for the map and measure it perpendicular to each wall face, including diagonals. Overlap adjoining ends or fit a corner piece across both runs. Check that each joint still closes at the editor's displayed precision and that every remaining opening is an intended route.
- Give each site a recognisable outline or silhouette. Use a clipped corner, oblique wall, offset entrance, sloped floor or long irregular obstacle to change how a player enters, peeks or crosses the room.
- Mix approaches. For example, pair a long lane with a tapered approach, a shallow bend or an offset junction. Use a full diagonal section where it changes sightlines. A bevel that leaves movement and visibility identical is cosmetic and does not count toward the shape check.
- Vary cover by function. A low wedge conceals a crouched player. An elongated machine housing interrupts a cross-site sightline. An irregular wall return creates a short off-angle. Give each important object a reason to be where it is.
- A plant site or major contested room needs several useful cover positions. Distribute low and standing-height cover between entries and retakes. Give wide approaches offset cover or landmarks at meaningful decisions. Leave deliberate open fights, and check that the added obstacles preserve plant-circle clearance, teammate passing, gate access, and protected rotations.
- Generate an [obstacle reference sheet](../../.claude/skills/stream-everything-ps1/levels.md#obstacle-reference-sheet) that shows the intended objects. Match each reference to an existing Ore model by silhouette, dimensions, and collision. Keep the reference ID and asset placement in the guide so the object players see corresponds to the cover they use.
- After shaping, measure the narrowest clear width, walk both sides of each oblique wall, and check for pinches, snag points, stray slivers and long sightlines into staging. Confirm which cover hides a standing or crouched player at the actual controller eye heights.

### Check the objective and the retake together

For plant-and-defuse maps, use the plant checks below. For other tactical modes, apply the same sightline and reinforcement tests to the capture area, payload stop, extraction zone, or other active objective.

- Trace sightlines from the main lane, split entrance and defender retake positions to the full plant area. Give the objective space with different exposure to each angle. A player deep in a main lane should have to move or rely on a teammate for at least one credible plant position. [Riot’s Sunset post-plant changes](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-9-08/) · [Riot’s Corrode plant-zone change](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-13-08/)
- Measure the protected defender rotation from hold point to hold point, including the turns into each site. Give the hardest site to retake another usable approach angle or a nearer protected junction. Check that a single deep holding position cannot watch every retake entrance at once. [Riot’s Corrode defender-path changes](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-13-08/)
- On the preview, number the places where the map differs from its references. Pair each marker with the local problem, the geometry change, and what still needs a playtest. This keeps the comparison tied to decisions such as where the next corner opens or how far defenders have to run.

## 4. Build and test in Ore

1. Record the starting grid, origin and walking elevation. Build the slab, main floor regions and route joins first. Record all corners in Ore's `(X, Y, Z)` order with Y up.
2. Place structural walls, then shape them. For an angled footprint, give the block's bounds, final plan vertices, and the two local cut points under **Straight-line cuts → Top (Z / X)**. For a ramp, record all four top percentages in the **Vertex heights** order. Record position and yaw for rotated models.
3. Add objective markers, team spawns, buy barriers, collision cover and props. Leave enough room for teammates to pass and clear corners. Check the 3D volume as well as the overhead plan.
4. Time the opening runs from each barrier to first contact. Time defender rotations between sites and compare them to attacker pivots. Compare safe rotations with exposed shortcuts. Treat any proposed sizes or time targets as starting values until tested with Ore's controller.
5. Walk and play a round on both sides. Run the objective and its counterplay at every relevant location. Check pathfinding, height transitions, barrier seams, likely first peeks and whether each objective position has a plausible retake or contest. Adjust the route or cover that causes the problem before adding decoration.

For handoff, provide one overhead grid and a perspective view generated from the same coordinates. Include the step-by-step floor, wall, route, obstacle and barrier schedule, with the buy-phase access clear in the image.
