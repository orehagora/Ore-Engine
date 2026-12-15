# Brief for tagging game breakdowns with bases

Work in `.`. Write exactly one new file, `library/titles/tags/part_<K>.json`,
where K is the number you were given. Touch nothing else; do not commit.

1. Read `"bases"` in `library/genres.json` in full (the entries without `"genre"`): 60 engine "bases", each with `id`, `includes`, `not`, `depends_on`, `state`.
2. Your games are the entries of `library/titles/queue.json` whose position in the list (counting from 0) leaves
   remainder K when divided by 6. A game's file is `library/titles/games/<slug>.md`. Five queue entries have no
   file (`minecraft`, `rocket_league`, `slay_the_spire`, `counter_strike`, `dark_souls`): give them `"needs": []`,
   `"biggest": ""`, `"own": []`, `"built": [0, 0]`.
3. For each game, read its section 9 ("To build") and the heading line of the file; use grep/sed to pull only
   that section (from the line starting `## 9` to the line starting `## 10`). Do not read whole files.
4. Tag the game with every base it needs: a base is needed when section 9 asks for something that base's
   `includes` covers. Follow each base's `not` line when two look alike. Do not tag a base only because nearly
   every game mentions it in passing (an auto-player for its own mode, HUD counters): tag
   `ui_hud_and_screen_mode` only when the game needs a screen mode the engine lacks. Do not add a base's
   `depends_on` unless the game itself needs it.
5. Record for each game: `"needs"` (list of base ids), `"biggest"` (the one base id that unlocks most of the game;
   it must be in `needs`), `"own"` (0 to 3 short phrases for central things the game needs that no base covers),
   and `"built"` (the file's own closing share, as two numbers `[rows at 80+, total rows]`; take it from the last
   line of section 9 or wherever the file states it; `[0, 0]` if it states none). A file marked
   "insufficient information" gets `"needs": []`, `"biggest": ""`.
6. Output: one JSON object `{ "<slug>": {"needs": [...], "biggest": "...", "own": [...], "built": [n, m]}, ... }`
   with every one of your games present. Validate with Python before finishing: valid JSON, every id exists in
   that list, every `biggest` is in its `needs`, and the number of games equals the number of your queue entries.

## Report (under 40 words)
Games tagged, the three bases you used most, and any game you could not tag.
