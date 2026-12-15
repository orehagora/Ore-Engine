# Rooms built from Picture Maker reference pictures (8 Dec 2026)

Each room prompt has a record in `library/prompts.json` under `room` (and the same record here as `<slug>.json`),
a reference picture `library/refs/room_<slug>.png`, the engine's own picture `<slug>.png` and a side-by-side
`<slug>_side.png` (the side-by-sides were taken before the keyboard and mouse were set to one size). All twelve on one sheet: `_twelve_rooms.png`; seated checks: `_seated_nine.png`, `_seated_last_three.png`.
The pass bar is 80 out of 100, judged by Judge against the reference picture; the reference's monitor is not counted
(owner, 8 Dec 2026: rooms show no monitor, only keyboard, mouse and microphone, and the keyboard and mouse keep one
relative size in every room: keyboard scale 1.5, mouse body 0.12 m wide).

| Room prompt | Slug | Judged | State | Weakest remaining difference |
|---|---|---|---|---|
| treehouse | treehouse | 80 | (done) | rug and crate hidden behind the trunk and chair |
| neon cyberpunk apartment | neon_cyberpunk_apartment | 80 | (done) | dark band between desk edge and chair seat |
| spaceship cockpit | spaceship_cockpit | 80 | (done) | microphone hard to pick out against the door |
| volcano lair | volcano_lair | 80 | (done) | keyboard dark against the dark stone desk |
| japanese tea room | japanese_tea_room | 80 | (done) | mouse stays dark blue (its tint is not taken); mic arm looks like it floats; arms stretch to reach the desk |
| castle dungeon | castle_dungeon | 76 | (not done) | mic arm reads as a flat bar; key rows faint |
| retro arcade | retro_arcade | 75 | (not done) | ceiling greyer than the reference; gumball glass pale |
| haunted attic | haunted_attic | 75 | (not done) | shelf and skull hidden behind the chair; cobwebs faint; roof apex out of frame |
| pirate ship captain's cabin | pirate_ship_captain_s_cabin | 74 | (not done) | keyboard pale; mic head cut by the right edge |
| ice cave | ice_cave | 72 | (not done) | throne back too tall, arm rests below the desk line |
| submarine control room | submarine_control_room | 71 | (not done) | hatch a pale disc with no frame ring; mic arm nearly white |
| wild west saloon | wild_west_saloon | 70 | (not done) | skull partly out of frame at the top left |

Every room had its allowed fix rounds (three or more); the "(not done)" rooms stopped under the bar and need either
the owner's hand or a new technique, not another tweak.

## Not allowed (avoided copies, and what stands in their place)

| Room | Avoided | Built instead | Where it lives |
|---|---|---|---|
| retro arcade | wall art like a classic alien-invader sprite in a red ring | our own tilted red ring round a blocky joystick | `assets/props/retro_arcade_sign/` |
| retro arcade | cabinet side panel with a lightning bolt | two sweeping bands, a ringed planet and dots; marquee without letters | `assets/props/retro_arcade_cabinet/` |
| castle dungeon | red-and-gold rampant lion crest | our own spread-wing eagle | `EAGLE_R` / `EAGLE_C` in `tools/blender/props/_castle_dungeon_common.py` (throne, banner) |
| neon cyberpunk apartment | pixel-spaceship poster; a sign on a tower | glowing crossed-bars poster; plain glowing towers with no text | record items (back wall); `assets/props/neon_cyberpunk_apartment_city/` |

## Wanted, not made (who needs it)

- Crossed swords on the wall, model ship, rope coil, real dresser: pirate ship captain's cabin.
- Real light or a soft painted glow round wall torches: castle dungeon.
- Second small table with a chair near the doorway: wild west saloon.
- Doorway on the far right with more cabinets behind it: retro arcade.
- Light shaft from the window; skull inside the shelf: haunted attic.
- Hatch with a separate darker frame ring and rivets: submarine control room.

## Tools

- `BRIEF.md`: the brief each room agent followed, with the lessons from judged rooms.
- `tools/room_fit_camera.py`: fits a room camera from reference points, or checks a record's camera.
- `tools/room_<slug>.py`: record-writing scripts for some rooms (they predate the monitor removal and the one-size
  keyboard and mouse; running one overwrites those changes in `<slug>.json`).
