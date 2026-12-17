# Matching agent: plan

Use the [timed matching and judging process](../../docs/PLAN_FAST_GAMES.md#timed-matching-and-judging)
for exact replays and to prepare nearest-game proposals. Only reviewed schedules with unchanged
evidence qualify for reuse. Keep unverified first-use dates open for Sol and Astra.
For [new parameter requests](../../docs/PLAN_FAST_GAMES.md#new-prompts-with-a-reviewed-reference)
check an independent MATCH decision before Pre plan. A source's earlier approval covers only the source.

Goal: one word in ("tetris"), one JSON out with every mechanic, level system, screen layout (code art + image prompt), 3D model and texture prompt, and fun system the game needs. Then the build agents only assemble.

**This is the required workflow for every new game** (owner, 14 Dec 2026). Every prompt first goes to **Ore Matcher**, our own local AI (`tools/ore_matcher/`, weights in `work/local-ai/ore-matcher/`, how-to in `tools/ore_matcher/README.md`). It routes the prompt as known or unseen and returns the weighted mechanic vector, the closest answer keys and the closest titles. Known titles follow the per-title loop below. Unseen prompts get the closest keys as worked examples. After each game passes, run Ore Matcher's retrain so the new key and passed output train it.

## What "training" means here

For the AI matcher we cannot change its weights, and we do not need to. Ore Matcher, our own local model, is the part whose weights are trained. For the AI matcher, the same effect comes cheaper from three things:

1. **Vectors.** Every answer is a weighted vector over fixed ids: mechanic ids from `library/mechanics.json`, and the level, screen and fun words in [vocab.json](vocab.json). Weights 3 / 2 / 1 (core / important / nice) plus a forbidden list. That makes matches exact to score and lets us measure how close two games are.
2. **Answer keys.** For each training title an answer key in `keys/<title>.json`, written by Judge from facts about the original and checked by the owner. The matcher never sees it.
3. **Scorer + lessons.** [score.py](score.py) scores a blind match against its key (weighted recall, minus forbidden and extras). **Rule: a game passes only at 100 in every section; fun is the one exception (80 is enough).** Nothing goes to the owner below 100. Each miss becomes one line in [LESSONS.md](LESSONS.md), which the matcher reads first. Keep trying until 100; after three tries that gain little, change the brief or the technique, not the wording.

**Retrieval.** Ore Matcher returns the closest keyed titles by vector; an unseen prompt hands them to the matcher as worked examples (a new falling-block game starts from Tetris's key).

## Per-title loop

1. Judge writes `keys/<title>.json` (facts from the original; the owner may correct it). During key creation, record a top-level `aliases` array of known names for that specific game from Judge’s knowledge, including established abbreviations, alternate spellings and regional titles. Keep the prompt title exact, preserve native writing systems, and use an empty array when no confident alias is known. Keep ambiguous franchise terms and names of other installments separate from same-game aliases. An owner-approved shared project can route those prompts explicitly. When a distinct game is closely related to an existing project, propose the candidate title, destination project and reason during key review. Ask the owner whether to link them before enabling the redirect, unless the owner has already authorized that group. On an approved link, keep the submitted prompt as the displayed game title and use the shared project for gameplay.
2. A fresh matcher agent gets only the word and [MATCHER.md](MATCHER.md); writes `out/<title>.json`.
3. `python library/matching/score.py <title>`; Judge also reads the free text (code art, prompts, texture sheets) since the scorer only checks structure.
4. Under 100: add lessons, rerun. At 100: owner double-checks, then next title.

## The five titles, and what each one teaches

| # | Title | Main new thing the matcher must learn | Vocab likely to grow |
|---|---|---|---|
| 1 | Tetris | Screen-mode puzzle; one reused model, many textures; menu with one button; endless run | done; built and passed by the owner 7 Dec 2026 |
| 2 | Valorant | Team FPS: rounds, buy phase, agents with abilities, plant/defuse, maps with three lanes; character roster prompts; AI teammates and enemies (second player is always AI) | key written 7 Dec 2026; blind run A scored 100 (out/valorant.json); built |
| 3 | Hollow Knight | 2D-style platformer in 3D: interconnected map, abilities that gate areas, bosses, charms, map purchase; many enemy and area prompts; area themes per region | key written 9 Dec 2026; passed at 100 after four passes; not built (see READY_TO_BUILD.md) |
| 4 | Portal | Physics puzzle chambers: portal pairs, momentum, cubes, buttons, chamber order; test-chamber layout sheets; one character never seen (first person) | key written 9 Dec 2026; passed (every section 100, fun 89) after three passes; build in progress (READY_TO_BUILD.md) |
| 5 | Smash Bros Ultimate | Platform fighter: percent damage, knockback, stocks, ledges, character roster and stage list; AI opponents | key written 9 Dec 2026, cut to the starting roster; passed at 100 after three passes; not built from this output (READY_TO_BUILD.md) |

From title 2 on, the output gains a `levels` list (one entry per map / area / chamber / stage: name, layout prompt, theme) and a `characters` list (prompts per character); keys and `score.py` score those sections. Tetris has neither.

Since 9 Dec 2026 a title's first run is blind and fresh; later passes go back to the same matcher with new general lessons only (it never sees the key), because a fresh run costs about 130k tokens. Scoring of casts without ability kits, of fighter move ids and of level features was loosened that day; the reasons are in each key's `_kit_note` and in READY_TO_BUILD.md.

## Titles keyed so far

All eight keys pass (every section 100, fun 80 or more) on 14 Dec 2026: the five above plus puyo puyo, counter-strike and celeste, which were keyed after the matcher ran on them to check that it generalises. Their build status is in [READY_TO_BUILD.md](READY_TO_BUILD.md).
