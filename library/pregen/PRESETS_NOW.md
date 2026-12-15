# Presets now (25 Nov 2026)

A preset passes at 8/10 and 9/10 counts as perfect (owner, 29 Nov 2026), judged against a Picture Maker reference picture (`judge/`; `BAR` in `tools/pregen_build.gd`).
Everything under 8 gets remade from `REMAKE.md`. The counts below were taken at the earlier 9 bar. `LIST.md` and `NOT_MADE.md` date from the 7+ bar. They were not
regenerated because `tools/pregen_sheets.py` remakes the sheets from the shots and deletes other pictures in `sheets/`.

| area | answers | judged 9+ | judged under 9 | unjudged | preset records before -> after | distinct before -> after |
|---|---|---|---|---|---|---|
| streamer | 421 | 79 | 299 | 43 (count as under 9) | 672 -> 144 | 378 -> 81 |
| room | 87 | 0 | 10 | 77 (all scored under 9) | 262 -> 0 | 80 -> 2 |
| game | 76 | 0 | 6 | 70 (all scored under 9) | 215 -> 0 | 60 -> 2 |

Records = `"by": "claude"` records in `prompts.json` (prompts plus aliases). Distinct = different builds, counting
the desk and owner records. The 144 streamer records are 143 built at 9+ plus `asmongold`, which was judged under 9.
`asmongold` stays because it is the owner's current streamer, flagged `"keep": "owner's current"`.
Desk and owner records were not touched: streamer `pokimane`, room `forest`, game `minecraft` (desk), plus the
template streamer, room and game. Backup from before: `prompts_before_demote.json`.
