# Approved menu batches

Start from the exact approved screen. Describe all visible pieces in one manifest using pixel bounds (left, top, right exclusive, bottom exclusive). Run the batch once and review its exports together.

```json
{
  "approved_screen": "approved.png",
  "crops": {
    "play-selected.png": [40, 200, 242, 248],
    "back.png": [12, 430, 104, 468]
  },
  "sheets": [
    {
      "size": [640, 256],
      "prompt": "Match the supplied approved menu. Produce one 2-column by 1-row atlas. Left half: the Play control when pressed. Right half: the same control disabled. Each control fills its half.",
      "crops": {
        "play-pressed.png": [0, 0, 320, 256],
        "play-disabled.png": [320, 0, 640, 256]
      }
    }
  ]
}
```

Run `python tools/ore_picture.py batch manifest.json new-output-folder`. Each sheet uses a single Picture Maker request with the approved screen as its visual reference. Omit `sheets` when the approved PNG contains every element. The output directory appears after all crops succeed and includes each source, export and its source coordinates. Inspect generated sheet placement before integrating the batch. Use a new directory for a revision.

Generate text-free component skins. Ore supplies button labels at runtime. Use the approved reference for shape, material and color. Inspect the actual silhouettes before export, trim empty borders, preserve transparent corners, and reject stray reference artwork or generated lettering. Show the complete set beside the approved screen.
