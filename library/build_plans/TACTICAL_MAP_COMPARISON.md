# VALORANT layout comparison and Ore revisions

This page records the original pilot designs. The redesigned Freight Junction and Foundry Row have their own shape descriptions and comparisons in the [current roster](TACTICAL_MAP_ROSTER.md).

The comparisons below use the published standard plant-and-defuse minimaps and Riot's explanations of its map changes. The two-site comparison focuses on Corrode, Pearl and Sunset. The three-site comparison focuses on Haven and Lotus. The numbered rows correspond to the gold marks on the updated Ore previews. [Standard map minimaps](https://wiki.playvalorant.com/en-us/Maps#Standard) · [Riot’s map guide](https://playvalorant.com/en-us/maps/)

## Freight Junction and VALORANT three-site maps

Haven places a plant site directly on the central contest, with links on either side. Lotus also has three sites and uses doors to change some movement options. Freight Junction keeps a forward middle objective and outside routes and uses a fixed industrial transfer yard as its choice point. [Haven minimap](https://wiki.playvalorant.com/en-us/File:Haven_minimap.png) · [Lotus minimap](https://wiki.playvalorant.com/en-us/File:Lotus_minimap.png) · [Riot’s map guide](https://playvalorant.com/en-us/maps/)

| Mark | Difference in the earlier Ore draft | Regenerated layout |
|---|---|---|
| 1. Mid approach | The approach stayed a tube until the transfer-yard fork. Players had little room to choose a different first peek. Riot opened Haven's A Lobby and adjusted several other entrances to make angle clearing more predictable. [Riot patch 1.02](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-1-02/) | The mid approach opens into a broader marshalling apron with offset cover before B's entrance and the splits. B remains the most direct objective from the yard. |
| 2. B retake | Freight's B had one protected defender-side doorway. A single hold on that mouth could predict every safe defender re-entry. Haven's middle objective has connections on either flank. [Haven minimap](https://wiki.playvalorant.com/en-us/File:Haven_minimap.png) | A new south return connects the rear corridor to B separately from its east doorway. Both approaches are available during setup and neither crosses the attacker-side yard. |
| 3. C plant | C's original plant centre sat close to the outside lane's direct line. Riot has changed plant areas to reduce the strength of distant link positions. [Riot patch 13.08](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-13-08/) | The plant circle shifts deeper and an inner screen blocks the tested line from the outside entrance to the centre. The inside spur still reaches the plant without crossing the screen. |

## Foundry Row and VALORANT two-site maps

Foundry Row uses a two-site, three-lane layout in the same broad family as Pearl and Corrode. The press room and loading court are asymmetric. The centre plaza offers a short split either way. Bind and Fracture show how different a two-site route graph can be, so the plaza is a choice for this map. [Riot’s map guide](https://playvalorant.com/en-us/maps/) · [Riot’s design notes for Fracture](https://playvalorant.com/en-gb/news/dev/controlled-ruptures-making-valorant-s-fracture/)

| Mark | Difference in the earlier Ore draft | Regenerated layout |
|---|---|---|
| 1. Mid staging | The mid lane went straight from the opening barrier into the plaza. Riot's Corrode update describes the drawbacks of forcing attackers into one tightly held opening and adds room to reach a link under less exposure. [Riot patch 13.08](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-13-08/) | A waiting bay opens immediately off the main approach. Players can gather off the centreline and choose when to step into the plaza. Both site splits still depend on taking mid space. |
| 2. Defender rotation | The only protected A-to-B connection went around the outer back edge. Riot shortened Corrode's safe defender routes so players could reach retakes sooner. [Riot patch 13.08](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-13-08/) | The new inner back hall gives defenders a second protected connection. The marked site-centre route is about 85 m, compared with about 123 m on the prior route. These are waypoint distances. |
| 3. B post-plant | B Main faced the plant centre directly. Riot changed Sunset B's cover to make B Main less dominant during post-plant and create more ways to hold and retake from the site. [Riot patch 9.08](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-9-08/) | B's new plant area sits beyond a freight screen. The long approach still reaches B, but the tested line from Loading Lane to the plant centre crosses the screen. Mid and rear entries have their own approaches. |

## Verification and playtest targets

- The coordinate checks cover 2 m wall runs, rounded joint overlaps, route clearance, buy-phase isolation and defender reachability to every site. The two marked plant screens block the chosen line to the centre at a sample height of Y `2.65`.
- In Ore, compare actual opening times and hold-point rotations. Test sightlines to the edges of each circle from crouched and standing positions, team clearance through the waiting bay and apron, and whether either B retake becomes the default. Round balance still needs playtesting.
