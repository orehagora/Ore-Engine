# Shell themes

A theme is one folder here. It sets the look of Ore's own menus (the play screen's frames, buttons and prompt boxes, and Ore Studio), never the games. No C++ change is needed to add one.

## Add a theme

1. Copy `_template/` to a new folder, for example `chalk/`. Folders starting with `_` are not listed.
2. Edit `chalk/theme.json` (below) and add any of the PNGs.
3. Switch to it: the **Theme** list in Ore Studio's top bar, beside the stream-mode buttons. It is saved as `"theme": "chalk"` in `library/tune.json` and used at the next start. An unknown name falls back to `jelly`.
4. Run the check: `engine/build/RelWithDebInfo/ore_tests.exe` (its `shell themes` check reads every folder here).

## theme.json

```json
{"name": "Chalk", "colors": {"canvas": "#ffffff", "...": "..."}, "style": {"frame_rounding": 5}, "font": {"file": "Inkfree.ttf", "size": 18}}
```

- `name`: the label in the Theme list.
- `colors`: `#rrggbb` only. A missing or wrong key keeps jelly's value and logs one line in `engine/run/shell_log.txt`.

| Key | Paints |
|---|---|
| `canvas` | the window behind everything |
| `panel` | windows, popups, the chat panel |
| `inset` | text boxes, child panes, scrollbar tracks, the agent court's floor |
| `raised` | plain buttons, tabs and list headers (when there is no art) |
| `edge` | borders, separators, thin rules |
| `shadow` | border shadow; the dim behind a modal (at 75 %) |
| `text` | words on `panel`, `inset` and `raised` |
| `muted` | hints, disabled words, secondary lines |
| `rail` | scrollbar grab, the focus line, hover and press tints on art buttons |
| `accent` | ticks, sliders, cursor, active outlines, status line, highlights |
| `accent_surface` | a pressed text box, selected text, the primary action without art |
| `hover_surface` | hovered buttons, tabs and headers |
| `active_surface` | pressed buttons, the selected tab under its art |
| `ready` / `warning` / `danger` | ok, waiting, failed marks; `warning` is also the repair wrench |
| `field_tint` (optional) | multiplies `button.png` behind text boxes and the auto-generation switch (`#ffffff` = as drawn) |
| `button_text` (optional) | words on `button.png`, `active.png` and `header.png` (default: `text`) |

- `style` (optional): `window_rounding`, `child_rounding`, `popup_rounding`, `frame_rounding`, `tab_rounding`, `scrollbar_rounding`, `grab_rounding`, `frame_border`, `window_border` (pixels); `frame_corner`: the corner cut of `frame.png` in its own pixels (default 52; 24 when the corners sit inside the 24 px rail band, so corners and rails are drawn at one scale and their lines meet).
- `font` (optional): `file` is looked up in `assets/fonts/`, then `%WINDIR%/Fonts`; missing, Segoe UI, then ImGui's own. `size` is pixels (default 17). Use a font that is already there; never download one.

## PNGs

Fixed names; any may be left out (that part is then drawn in code with the colours above). A PNG of the wrong size is ignored.

| File | Size | How it is cut |
|---|---|---|
| `frame.png` | 960 x 540 | 9-slice: 52 px corners (or `style.frame_corner`). The rails are sampled from the outer 24 px only, so keep the border band within 24 px of the edge; the middle is never drawn. |
| `button.png` | 360 x 80 | 3-slice: 50 px caps, the middle 260 px stretched sideways. Drawn 16 to 30 px tall. |
| `active.png` | 360 x 80 | as `button.png`: the chosen button and the selected tab |
| `header.png` | 360 x 80 | as `button.png`: title strips (Studio's top bar, modal titles, under the TV) |
| `eye.png`, `pick.png`, `refresh.png`, `person.png` | 64 x 64 | icons, drawn 16 to 35 px: watch, Open Studio, regenerate, customise streamer |

Stretched middles smear anything that is not a straight line along the stretch, so keep wobble and detail in the corners and caps. Transparent pixels show the panel colour underneath.

## The themes here

- `jelly`: the original dark pink look.
- `scribble`: black panels like the emote bodies, grainy white chalk outlines with a grey smudge, two pinks for accents, Comic Sans MS Bold. Its PNGs come from `tools/make_scribble_theme.py` (rerun it after editing). `scribble/reference/` holds the owner's drawings the look is taken from: the style source for any future theme in this look (style only; never use them as pixels).
- `ore`: the Ore Engine logo's look: charcoal panels, slate edges, hexagon-cut buttons and glowing-pink accents, Bahnschrift. Its PNGs and the window icon (`engine/shell/ore-engine.ico`) come from `tools/make_ore_theme.py`, drawn from `ore/reference/ore-engine-logo.png`.
