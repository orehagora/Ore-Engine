# smash bros ultimate roster portraits

Follow [How to make a new Ore platform fighter](../../../../docs/NEW_PLATFORM_FIGHTER.md) for the model, 26 actions, asset audit, integration and fairness checks.

Start a new fighter by opening [scripts/New Fighter.cmd](../../../../scripts/New%20Fighter.cmd)
and entering a name or description. The launcher opens the finished splash
and reuses the saved image when the same fighter is requested again. For
example, enter “a silver-haired sky pirate with amber goggles and a teal coat.”

In Picture Maker, open **New Fighter Splash**, edit **Fighter name or description**
and choose **Run**. The final node shows the generated image. The local
[workflow](New%20Fighter%20Splash.json) also opens by dragging it onto the
Picture Maker canvas. Use the instance with Picture Maker installed (currently port
8189). The [preset](splash_preset.json) produces a 640 × 400 landscape splash
with low-poly geometry, smooth vertex shading, soft face lighting and a
cobalt-and-indigo striped background. [Mario](splashes/f01.png) is the approved
style reference. Use the splash for the fighter's modeling handoff.

The [splash gallery](splashes/index.html) opens each full-size image. The
144 × 156 portrait and labeled roster card use the stable catalog ID from
[roster.json](../roster.json), for example `f01.png` for Mario.

Open Versus, lock an arena, and view the Fighters screen. For the full-tile
layout, Ore loads `cards/<id>.png` with the face, background and outlined
fighter name composed at the tile's native dimensions. On focus, the card
sits inside the selection border. Slots with only a portrait use the small
portrait well, and slots awaiting artwork retain their roster names.
The game worker caches image reads, so open a fresh game worker after adding or
replacing PNGs.
The original starter portraits in the sibling `portraits` folder are separate
from this catalog.

The grid and its blank wells come from the approved [Fighter Select assets](../ui/approved/manifest.json).
The owner approved the [full-tile preview](../../../../work/roster-thumbnail-review/full-bleed-layout.png)
with “yeah i approve that layout.” [Source records](sources.json) link each
export to its Picture Maker source, sampling workflow, crop and Picture Maker job ID.
