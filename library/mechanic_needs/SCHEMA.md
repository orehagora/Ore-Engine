# Mechanic needs: what every game needs, atom by atom

Started 30 Nov 2026 on the owner's order: "First find out what each game really needs in terms of every single
mechanic down to even the tiniest detail. Then ... create a plan to make the code as simple and as little overlap as
possible allowing for the plug in plug out style of play." All mechanics must be toggleable in any game and must not
overlap.

## An atom

The smallest behaviour that could be switched on or off by itself and still make sense. "Jump" is an atom. So are
"double jump", "variable jump height (hold longer, jump higher)", "coyote time", "air control", "fall damage". If two
things can exist one without the other in some game, they are two atoms. An atom never names a game, a character or a
brand. Write its id in lower-case words joined by hyphens, verb or noun first, generic: `jump`, `jump-double`,
`jump-variable-height`, `ledge-grab`, `ammo-reserve`, `ammo-clip-reload`, `health-regen-out-of-combat`,
`shop-buy-with-currency`, `door-key-coloured`, `enemy-wake-on-noise`. Reuse an id from `library/mechanics.json` when
it means exactly this atom; otherwise make a new one by the same pattern, more specific words last.

## One file per game: `library/mechanic_needs/games/<breakdown file stem>.json`

```
{
 "key": "<stem>",
 "world": "fixed levels | endless world | large map | block world | tactical arena | screen or cards | side view | top-down | other: <what>",
 "camera": ["first person" | "third person follow" | "third person orbit" | "side" | "top-down" | "fixed" | "screen"],
 "unit": "<planet | level | act | map | region | ...>",
 "atoms": [
  {
   "id": "jump-double",
   "group": "movement | camera | combat-melee | combat-ranged | weapons | health | damage | status | economy | inventory | pickups | progression | abilities | world | level-pieces | hazards | interaction | enemies | bosses | allies | vehicles | building | crafting | time | stealth | dialogue | quests | puzzles | cards | scoring | match-rules | ui-hud | ui-menus | save | meta | audio-feedback",
   "what": "one sentence: exactly what happens, as a rule",
   "input": "what the player does to cause it ('' if automatic)",
   "numbers": {"<name>": "<value with unit, or 'unknown'>"},
   "feedback": "what the player sees or hears when it happens (HUD element, effect, sound, animation)",
   "needs": ["<atom ids this one cannot work without>"],
   "excludes": ["<atom ids that cannot be on at the same time>"],
   "first_unit": 1,
   "ai_uses": "yes | no | n/a (does an enemy, ally or the auto-player also do this?)",
   "existing_id": "<id in library/mechanics.json that covers it, or ''>",
   "source": "breakdown | memory",
   "sure": "high | medium | low"
  }
 ],
 "unit1_atoms": ["<ids needed for the first unit to be playable>"],
 "not_sure": ["<questions the breakdown and your knowledge could not settle>"]
}
```

Rules: be complete rather than short (a typical action game has 80 to 200 atoms: movement details, camera details,
each weapon behaviour, each enemy behaviour kind, every pickup, every HUD element, every menu screen, save rules,
death rules, scoring). Describe behaviour only, in our own words: no names, characters, story text, level maps or
numbers copied as a table from a guide; numbers are single plain facts with units, marked "unknown" when not known.
What you take from memory rather than the breakdown is marked `"source": "memory"`. Valid json, UTF-8, no comments.

## As-built: `library/mechanic_needs/asbuilt/<file stem>.json`

What the engine's code actually implements today, one file per engine source file (see the as-built brief).
