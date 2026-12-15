# Brief for a game-breakdown writer

You write one new file per game you were given, `library/titles/games/<slug>.md`, in the repo
`.`. Touch nothing else (not `queue.json`), do not commit. If a file for a slug
already exists, skip that game.

Read first, in full: `library/titles/TEMPLATE.md` (format and binding rules) and `library/titles/WHAT_WE_HAVE.md`
(everything the project has built: use it for the match table INSTEAD of reading the project's code or catalogs).
For the expected depth, skim sections 2, 5 and 8 of `library/titles/games/bloodborne.md` once.

## Rules that matter most
- **Numbers and behaviours come from the answer key** (`library/matching/keys/<slug>.json`) and the passed matcher
  output when they exist, otherwise from your own knowledge of the game. A number the key does not settle is
  written with "(memory)" right beside it in the table or line where it appears, and again in section 10.
- Follow the [prompt title and in-game naming rules](../../docs/PLAN_FAST_GAMES.md#use-the-supplied-game-title-and-its-saved-main-menu) throughout the breakdown.
- **Replacements.** Every creature, character, unit or AI opponent keeps the original's behaviour mechanics exactly
  and becomes a different thing altogether (kind, shape, size, colour). Reuse a finished model from
  WHAT_WE_HAVE when one fits and does not resemble the original; otherwise describe a new one in one line a
  modeller could build from. Multiplayer games: the other players are AI; describe how that AI must play.
  A very large roster is grouped by behaviour pattern (at least 20 patterns, every boss pattern covered).
- **Never copied:** a specific level, map, track, puzzle chain, song chart, card or item list, story, dialogue,
  character, real brand, real person, licensed music. Record layout as style, rules and counts; record content
  lists as kinds of building blocks. Record those design changes in section 7.
- **Edition check.** Break down the named edition only. For a game in a long series, confirm each feature, enemy
  and count exists in THAT game; writers have mixed in later sequels (a boss, a move, a bigger tech tree).
- **Match table.** Score honestly from WHAT_WE_HAVE. If it does not say we have something, we do not.
- **Depth floor.** A full-sized game (anything beyond a single-screen arcade, puzzle or one-button mobile game)
  lists at least 25 mechanics and every kind of enemy, creature, unit or AI opponent it has (at least 12 behaviour
  patterns when the game has that many), each with its behaviour written out, and one match row per mechanic and
  per AI thing. If such a game's file comes out under about 200 lines you have left things out: go back and add
  them before moving to the next game. Thin files were the main fault of the last wave.
- Finish one game's file completely before starting the next. A small old game still gets all ten sections,
  just shorter. Do not pad.

## Report (under 50 words in total)
For each game: slug, rows at 80+ of total, the single biggest thing to build. Then anything not finished and why.
