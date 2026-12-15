# Dragon's Lair PS1 menu

The three original layers were generated in separate built-in ImageGen calls. The wordmark and button were cropped and resized with their alpha channels intact.

## Four prompts

1. Dragon's Lair ps1 main menu background image. Original late-1990s low-poly fantasy console game splash scene, landscape around 3:2. A faceted slate-violet dragon crouches on a ruined castle bridge above an amber-lit cavern, its horned head and spread wing on the right, distant violet moon and crag silhouettes. Keep the left 46 percent subdued and dark with broad low-detail stone and fog shapes, especially the middle and bottom, for live menu controls. Keep the top quarter subdued for a separate title. Use chunky polygonal faces, very low-resolution hand-painted texture, subtle color dithering and sharp shadows. Full bleed scene only: no text, UI, borders, logos or existing game artwork.
2. Dragon's Lair ps1 title logo. Exact lettering 'Dragon’s Lair' (capital D and L, a clearly visible apostrophe, words in the correct order). Original custom fantasy wordmark, one horizontal line, old-gold beveled lettering with dark plum outline and restrained amber highlights. Square-cut medieval terminals, chunky enough to read at roughly 160 pixels wide and 35 pixels tall. Compact wide 4:1 silhouette. Asset only with genuine transparent RGBA outside and between letters, minimal tight padding, no backdrop, subtitle, emblems or existing franchise art.
3. Dragon's Lair ps1 main menu button without text. One isolated original reusable game UI sprite. Wide low-profile 5:1 blank rectangular plaque with clipped corners, dark plum inset face and a restrained old-brass bevel. Tiny hammered texture on the border, almost flat dark middle for live light-colored labels and all corners visible. Retro late-1990s PlayStation fantasy UI, clean silhouette designed to read at 100 pixels wide and 20 pixels high. No text, icons, focus arrows, glow or ground shadow. Genuine transparent RGBA around the button, no background.
4. combine these to make the Dragon's Lair main menu with buttons that work in the same way that Dragon's Lair does it

The Dragon's Lair 20th Anniversary menu uses directional selection and confirmation. Ore assembles the layers for its Copper Ridge scenario and draws the live label and focus marker. The fresh-scenario menu has one action, **New Game**, which opens gameplay directly. [Dragon's Lair 20th Anniversary manual](https://mocagh.org/miscgame/dragonslair20th-manual.pdf#page=2)

## Verified menu flow

| Viewport | Input and result |
| --- | --- |
| 276 × 191 | [Main menu](../../../engine/build/dragon-s-lair-menu-pack/tv/main-menu.png) → [Copper Ridge gameplay](../../../engine/build/dragon-s-lair-menu-pack/tv/gameplay.png). `menu_pack` rejected clicks outside the row and activated **New Game** with a center click. |
| 426 × 240 | [Main menu](../../../engine/build/dragon-s-lair-menu-pack/wide/dragon_s_lair.png). The title-only catalog check confirmed the button fit within the viewport and opened gameplay with a center click. |

Both captures show the three layers, the live label, and the focus marker. The tests exercised mouse input.
