# Breakdown template

One file per game: `library/titles/games/<slug>.md` (slug from `library/titles/queue.json`). Models for depth:
`games/bloodborne.md` and `games/ark_survival_evolved.md`. Read `library/titles/WHAT_WE_HAVE.md` instead of the catalogs and
the code; open code only to settle a doubt it names, and say so in section 10. For one title's audited mechanic needs,
run `python tools/game_plan.py requirements <slug>` (from `library/title_mechanic_requirements.json`).

First line: `# Breakdown: <Title> (<year>, <mode breakdown covers>)`, then two lines on where facts came from.

## The ten sections

1. **Core idea**: one paragraph: the loop, the feel, and what cannot be removed without it stopping being this game.
2. **Mechanics**: grouped bullets (camera and view; movement; combat; resources and crafting; world rules; survival
   and time; saving and UI), each `**name**: what it does with its looked-up numbers`.
3. **Themes and features**: places, biomes, tone, modes. Give each one a bullet and follow the [prompt title and in-game naming rules](../../docs/PLAN_FAST_GAMES.md#use-the-supplied-game-title-and-its-saved-main-menu) throughout the record.
4. **Level layout and count**: layout style, rules and counts (how many levels/areas/maps, sizes, how they connect,
   pacing, the order of progression and its gates, run length). Never a copy of one level or map.
5. **Everything with AI**: a table `| In the original | Behaviour mechanics | Our replacement |` for every enemy,
   boss, ally, merchant, animal and (in multiplayer games) the other players; group look-alike enemies; numbers in
   the middle column; the replacement names a model from WHAT_WE_HAVE in brackets or says "new model".
6. **Goals and achievements**: what the player works towards, win and lose conditions, then 15-20 achievement kinds
   in our own words.
7. **What must be redesigned**: a table `| The original's own | Our replacement (where it lives) |`, then
   the not-allowed list for a building agent.
8. **Match against what we already have**: three tables (Mechanics; AI things; Features and layout), columns
   `| Item | Closest thing we have | Score | How we would use or adapt it |`, every section 2, 4 and 5 item once;
   start with the base it would run on (WHAT_WE_HAVE section 0). End with the counts and the share at 80+.
9. **To build (everything under 80)**: "Code" then "Model / art", ordered by how much of the game each unblocks,
   each line naming the rows and scores it lifts; `picture wanted: ...` lines where a picture would help.
10. **Not verified**: what the answer key does not settle, what is still from memory, what
    was read in our project, what is unsure in our code.

## Scoring scale (section 8)

| Score | Means |
|---|---|
| 100 | Behaves the same already, in the base the game would use. |
| 80 | Small tuning or a data change (`game/sandbox/creatures.json`, `game/sandbox/items.json`, a record, `library/tune.json`). |
| 50 | Related code exists, but the behaviour must be written (or moved from the other base). |
| 0 | Nothing. |

Use the numbers between for "nearer one end". A mechanic built only in the block sandbox scores at most 50 for a
game that cannot run as a block sandbox. Score from WHAT_WE_HAVE's limits column, not from a mechanic's name.

## The replacement rule (owner, 28 Nov 2026)

- A creature or character keeps the original's **behaviour mechanics exactly** (senses, moves, attacks, timings,
  health and damage class, drops, when and where it appears) and becomes **a different thing altogether**: another
  kind of creature, another shape, size and colour.
- Reuse a finished model from WHAT_WE_HAVE ("Finished creature and prop models by kind") when one fits the role and
  does not resemble the original; otherwise write "new model" with a five-word look. Never reuse `boomer`,
  `tallerman` or a streamer preset as a replacement.
- **Multiplayer games**: AI takes the place of every other player (teammates and opponents), listed in section 5
  with the behaviour a bot needs (roles, aims, how it plays a round).
- **Level layouts** are recorded as style, rules and counts, never as a copy of a specific level, map or arena.
- **Characters, story, art, music and the exact item, recipe and card lists** of the original go on the
  section 7 list, each with our replacement. Generic words (strength, poison, block, sword, fire) may stay.
- Where the original's behaviour is itself its trademark (a signature monster, a unique boss gimmick), keep the
  mechanics, change the look, and flag it in section 10 for the owner to decide.

## Facts

- **Every number about the original comes from the answer key** (`library/matching/keys/<slug>.json`) and the passed
  matcher output when they exist, otherwise from your own knowledge of the game. A number the key does not settle is marked "(memory)" where it is used and listed in section 10.
- Prefer the current version of the game; say which version when numbers differ between versions.
- Write every line in your own words; at most a few words quoted, never a list or table.
- No pictures in the file: write `picture wanted: <what, and what it is for>` instead.
- Our own project facts come from WHAT_WE_HAVE; if it is wrong or silent, check the code and name the file in
  section 10.

## Style

- Use plain short sentences, metric units and seconds.
- Put file names and internal keys in backticks (`creatures.json` `zombie`).
- Numbered rows in sections 5 and 8 (E1, B1, F1 or 1, 2, 3) so section 9 can refer to them.
- Length: as long as the game needs; a big game is 400-550 lines, a small arcade game 120-200.

## The report a writer returns

```
path: library/titles/<slug>.md
lines: <n>
rows in section 8: <mechanics n> + <AI n> + <features n> = <total>
at 80 or more: <n> of <total> (<share>%)
numbers from the answer key: <n>; still from memory: <n>
three biggest things to build: 1. <name> (lifts <rows>) 2. ... 3. ...
doubts: <one line each: rule conflicts, unsure scores, WHAT_WE_HAVE errors found>
```

Then set the game's `status` in `library/titles/queue.json` to `"done"` (and nothing else in that file).
