# HUD and menu picture sheets (Picture Maker)

This guide covers the icon workflow for each game variation and the shared icon sheets in the picture queue.

## HUD creation stage for a game

Start a fresh context for each game or variation. Replace the literal `insert prompt here` in both prompts with the same exact Game box prompt, including any variation words. Bring in the current game record, its HUD and input code or a live capture, and the current main-menu reference or art. Run the two prompts in order in that context so the image uses the inventory from the first prompt.

1. `For my current insert prompt here game variation, get what HUD icons I need.`
2. `For all these icons, generate one image in the PS1 insert prompt here style, showing them in the main menu.`

For prompt 1, identify what the current variation displays in its HUD and which of those slots need art. List the shared icons and the distinct ability, item, or state icons shown there. Record the icon's stable ID, display label, role, and relevant game state or slot. Group related icons and record the total. Read names, controls, and mechanics from the current record and renderer. Keep live content such as changing numbers, key labels, map data, progress bars, and moving reticles in the engine.

For prompt 2, use ImageGen to make a single main-menu reference with the game's own title and established PS1 art direction. Place the full inventory in a readable menu panel, with one visibly distinct original icon per inventory entry. Group and label the slots using the game's own terminology. Use the existing menu art as a reference when available. Save the concept to `library/refs/menus/<game-slug>/hud-icon-index.png`. Count the icons and check every label and glyph against the inventory before approving it.

Use the approved menu image as the visual reference when making the individual icons. Generate each needed new icon separately as a transparent PNG and reuse suitable existing icons. Save new sprites under `assets/menus/<game-slug>/hud/` using the stable IDs. Check transparency, padding, silhouette, and readability at HUD size. Keep labels and values live when wiring sprites into the HUD. Review an in-game capture before marking the HUD creation stage done.

## Prompt used for shared icon sheets

Track shared sheets in `library/pregen/PICTURE_QUEUE.json`. Set a sheet to IN PROGRESS with the date before starting it and set it to DONE when saved to `library/refs/hud_<id>_ref.png`. Pick a TODO sheet when starting new work. Each shared sheet is a reference for reusable shapes. Existing 16 × 16 shapes are in `game/sandbox/items.json` under `shapes` and drawn by `Ui::icon` in `engine/game/ui_kit.cpp`.

Already in the game as shapes: arrow, axe, bow, bread, cloth, fibre, fruit, gem, heap, heart, hide, hoe, ingot, meat, pail, pail_full, pick, pip, plate, seeds, shovel, stick, sword, vest, wheat, wool.

> A sprite sheet of game interface icons in a late-1990s 32-bit console style: chunky low-resolution pixel art,
> hard pixel edges, no anti-aliasing, a limited palette, each icon with a 1-pixel dark outline and simple two-tone
> shading. A strict grid of N columns by M rows, equal square cells, one icon centred in each cell, the same size,
> lots of empty margin, on a flat solid magenta (#FF00FF) background. No text, no letters, no numbers, no labels,
> no logos, no watermark. Original designs only. The icons, row by row, left to right: <list>.

## Sheets

| id | Status | File | Grid | Icons, row by row | Needed by |
|---|---|---|---|---|---|
| vitals | IN PROGRESS 29 Nov 2026 (main session, Picture Maker) | hud_vitals_ref.png | 5 x 4 | full heart, half heart, empty heart, armour shield, broken shield; stamina lightning bolt, hunger drumstick, thirst water drop, air bubble, thermometer; poison drop, flame, snowflake, stun stars, bleeding drop; skull, extra-life head, energy crystal, sleep moon, healing cross | health bar, lives, status-effects, damage-types, temperature, survival (hunger, thirst, air), death group |
| combat | TODO | hud_combat_ref.png | 5 x 4 | pistol, rifle, shotgun, bullet, ammo box; grenade, bomb, sword, bow, arrow; round shield, fist, cross crosshair, dot crosshair, circle crosshair; hit marker, reload arrows, target lock brackets, double-damage power-up, boss skull with horns | ammo counter, guns, aiming, power-ups, boss bar, combat group (61 mechanics) |
| menu | TODO | hud_menu_ref.png | 5 x 5 | play triangle, pause bars, settings cog, save disk, load folder; bin, exit door, back arrow, confirm tick, cancel cross; speaker, muted speaker, music note, globe, subtitles speech box; gamepad, keyboard, mouse, padlock, open padlock; info mark, warning triangle, question mark, new-game sparkle, continue arrow | title menu, main menu, pause menu, settings menu, save slots, subtitles and language, character customiser |
| map | TODO | hud_map_ref.png | 5 x 4 | compass, folded map, map pin, objective diamond, quest exclamation mark; up arrow, right arrow, down arrow, left arrow, home house; checkpoint flag, player dot arrow, enemy red dot, friend green dot, door; stairs, teleport swirl, treasure chest, camp fire, security camera | goal and plan line, realms, teleport, security cameras, checkpoints, world group |
| progress | TODO | hud_progress_ref.png | 5 x 4 | trophy, medal, level-up arrow, experience star, skill point gem; upgrade spanner, crown, clock, stopwatch, hourglass; score coin stack, combo flame, multiplier cross, dice, playing card; lap chequered flag, rank chevron, achievement ribbon, locked achievement, day and night sun-moon | score counter, upgrades, achievements, dice, day-night, timer, progression group, card-board group |
| items | TODO | hud_items_ref.png | 5 x 4 | coin, gem, key, star, orb; potion, token, badge, bag, chest; wood log, stone, metal ingot, cloth roll, rope; food bowl, water bottle, torch, lantern, crafting hammer | pickups, inventory bag, crafting, trading, housing |
| drive_sport | TODO | hud_drive_sport_ref.png | 5 x 4 | speedometer, fuel can, boost flame, gear stick, steering wheel; tyre, wing (flight), anchor, engine, position podium; football, goal net, whistle, basketball, stopwatch; speech bubble, handshake (trade), two heads (team), vote thumb, summon paw | vehicles, boost, flight-only, flying, sports, social, trading, summons |
| prompts | TODO | hud_prompts_ref.png | 5 x 4 | blank key cap, wide key cap (space), tall key cap (enter), escape key cap, numpad key cap; mouse left click, mouse right click, mouse wheel, mouse move, arrow keys cluster; gamepad face button, gamepad stick, gamepad trigger, gamepad d-pad, hold ring; press down hand, plus sign, minus sign, loading spinner, cursor pointer | control hints (Esc, E, numpad + and -), settings menu, "you are playing" line |
| frames | TODO | hud_frames_ref.png | 4 x 4 | square panel frame, wide button, pressed button, highlighted button; empty item slot, selected item slot, empty bar frame, bar fill strip; checkbox off, checkbox on, slider track with knob, scroll bar; dialogue box with tail, tooltip box, title banner, tab | every menu and panel (hud.cpp theme, ui_kit panel, bar, menu, text_box) |

## Log

- 29 Nov 2026: list written. docs/KNOWN_ISSUES.md says the Picture Maker free picture limit was reached 29 Nov 2026 and returns 30 Nov 2026 19:17.
- 29 Nov 2026: vitals prompt sent in the built-in browser (chatgpt.com, signed in); Picture Maker answered "You're out of images". No sheet made. Start again at vitals after 30 Nov 2026 19:17.
- 30 Nov 2026: these 9 sheets are now items of `library/pregen/PICTURE_QUEUE.json` (stage 3: hud_vitals ... hud_frames; stage 4: hud_menu), made by `tools/picture_queue.py run`. Status is kept there, not in the table above. hud_vitals_ref.png was on disk (Picture Maker, 29 Nov), so the queue marks it DONE.
