# Ore Matcher

Our own small model, trained from scratch in PyTorch, that turns a game prompt into a weighted mechanic vector and the closest answer keys. It is not a downloaded LLM, not a LoRA and not an API call. It replaces the lexical TF-IDF shortcut in `tools/mechanic_vectors.py` as the first step of the matching workflow (`library/matching/`).

## Commands

Use the project venv (torch + CUDA): `work/local-ai/venv/Scripts/python.exe`.

| Step | Command | What it does |
|---|---|---|
| prepare | `python tools/ore_matcher/prepare.py` | Builds `work/local-ai/ore-matcher/data.json` from the library files |
| train | `python tools/ore_matcher/train.py` | Trains on everything, writes `model.pt` (about 2 min on the RTX 3060) |
| evaluate | `python tools/ore_matcher/train.py --holdout` | Trains with 10% of titles and 3 keys held out, writes `model_holdout.pt` and `eval.json`; `--eval` reruns only the scoring |
| match | `python tools/ore_matcher/match.py "<prompt>"` | Prints the JSON below |
| retrain | `python tools/ore_matcher/train.py --retrain` | Runs prepare, then train. Do this after every game: new or changed keys in `library/matching/keys/` and passed outputs `library/matching/out/*_pass.json` are folded in |
| check | `python tools/ore_matcher/check.py` | Asserts on output shape, a known case, a typo case and an unseen case |

`--epochs N` changes the epoch count (default 150).

## Output of match.py

- `known`, `known_as`, `known_title`: the prompt matches a key title or alias, a title in `title_mechanic_requirements.json`, a Steam title or a Steam alias. Matching ignores case and punctuation and allows one character changed, added, dropped or two neighbours swapped (names of 4+ characters).
- `route`: `known` (Judge's own knowledge of the game is used and the passed result later trains the keys) or `unseen` (vector route).
- `closest_keys`: top 3 keyed titles by embedding cosine, with scores. These are the worked examples to hand the matcher.
- `mechanics`: weighted ids. Weight 3/2/1 from the probability bands 0.5/0.25/0.1, with at least 28 catalogue ids (rank 1-10 at least 3, 11-20 at least 2). Ids not in `library/mechanics.json` are written `new:<id>`, as the matcher does. Up to 40 catalogue and 15 new ids.
- `groups`: the top 8 mechanic groups with probabilities.
- `closest_titles`: top 5 of all trained titles.

## Model

`model.py`, about 13.1 million parameters (53 MB checkpoint):

- Input: hashed features of the text. Words, word pairs and character 3-5 grams of each word, CRC32-hashed into 65,536 buckets. The character grams make it tolerant of spelling.
- `EmbeddingBag(65536, 192, mean)`, then LayerNorm, a 512-unit GELU layer, a 256-d embedding and LayerNorm. Dropout is 0.2.
- Heads: a multi-label mechanic head over 1,244 labels and a group head over 57 groups. The normalised embedding is used for the closest_keys and closest_titles cosine.
- Loss: weighted BCE on both heads, plus an InfoNCE contrastive loss between two random views of the same title, plus BCE on single-mechanic "atoms" (a mechanic's purpose or catalogue words mapped to its id). The mechanic head bias starts at the label frequency prior.
- Training views per title, picked at random: the name alone, the name plus Steam tags, tags plus world kind, 1-8 mechanic purpose sentences, or the name plus purposes. The goal is that short descriptions such as "tactical hero shooter" land near the right titles.

## Data

- `library/title_mechanic_requirements.json`: 450 titles. A label is the `catalogue_id` where one is present, otherwise the id. The label space is all 711 catalogue ids, plus ids seen in 3+ titles, plus every id named in a key or a pass output (1,244 labels).
- `library/steam_title_details.json`: Steam names, tags, genres and modes for the 148 titles linked by `ore_title`. All 32k Steam names are used for known detection. There are no store descriptions in the file.
- `library/steam_reference_facts.json`: aliases and the world-structure kind, linked by app id or title.
- `library/matching/keys/*.json`: the 8 keys are gold examples, upweighted 5x, with weight 3/2/1 as targets 1.0/0.7/0.45. Key aliases count as names.
- `library/matching/out/*_pass.json`: passed outputs are gold when no key exists for the title.
- `library/mechanics.json`: catalogue names and words are training atoms.

Weights and data are in `work/local-ai/ore-matcher/` (`data.json`, `model.pt`, `model_holdout.pt`, `eval.json`, logs).

## Evaluation (held-out run, 14 Dec 2026)

The held-out set is 45 random titles plus the keys tetris, hollow_knight and valorant. Their purposes and atoms are removed from training. The model trains in 115 s.

Held-out titles, against the requirement ids:

| input | recall@10 | recall@20 | precision@20 | recall@40 | precision@40 |
|---|---|---|---|---|---|
| name + aliases + Steam tags | 0.449 | 0.416 | 0.402 | 0.406 | 0.328 |
| name only | 0.380 | 0.352 | 0.339 | 0.354 | 0.281 |
| frequency prior (same list for every title) | 0.502 | 0.415 | 0.402 | 0.371 | 0.297 |

Held-out keys, mechanics section of `library/matching/score.py` (exact weights, forbidden -3, extra -0.5). The figures in brackets are key ids found / key size:

| key | prompt | Ore Matcher | old TF-IDF |
|---|---|---|---|
| tetris | "tetris" | 0 (4/31) | 30.6 (only because of its hand-written EXPAND entry) |
| tetris | "falling block puzzle" | 0 (3/31) | 0 |
| hollow_knight | "hollow knight" | 0 (9/41) | 0 |
| hollow_knight | name + Steam tags | 37.2 (22/41) | 0 |
| hollow_knight | "metroidvania with a bug knight" | 28.3 (19/41) | 0 |
| valorant | "valorant" | 0 (12/53) | 0 |
| valorant | "tactical hero shooter" | 44.6 (31/53) | 0 |

The frequency prior scores 0 on all three keys.

Unseen prompts on the full model (closest_keys):

- "falling gem puzzle": puyo_puyo 0.56, tetris 0.50, celeste 0.46
- "tactical hero shooter": valorant 0.56, counter_strike 0.52, smash_bros_ultimate 0.30
- "metroidvania with a bug knight": hollow_knight 0.93, celeste 0.42, smash_bros_ultimate 0.27
- "platform fighter with items": smash_bros_ultimate 0.58, puyo_puyo 0.37, celeste 0.37
- "first person portal gun puzzles": portal 0.86, valorant 0.49, counter_strike 0.46
- "cats that build castles": smash_bros_ultimate 0.19, puyo_puyo 0.19, portal 0.13 (no key fits; the closest titles are age_of_empires_ii, command_and_conquer and advance_wars)

## Known limits

- A bare game name the model never saw ("valorant", "tetris" when held out) carries no information. A from-scratch model cannot know that game, so those prompts score near 0. That is why such prompts go down the `known` route.
- The mechanic vector is far from the 100 pass bar. It reaches 28-45 only when the prompt carries descriptive words. Use it as a starting draft and a retrieval aid, not as the match.
- For titles without tags, it does not beat the frequency prior at recall@10. It does beat the prior at recall@40 and at precision@40.
- Only 148 of 450 titles have Steam tags, and there are no store descriptions. Most titles train from their name and mechanic purpose sentences only.
- Weights 3/2/1 come from probability and rank bands. They are not calibrated against keys (8 keys are too few), so weight mismatches cost points even when the id is right.
- Similarity values are relative. "cats that build castles" still returns three keys with low scores.
- With 8 keys, closest_keys can only pick among those 8. Every passed game added with `--retrain` widens it.
