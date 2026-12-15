# Breakdown: Overcooked (2016, the first game: single player with an AI partner, and co-op where the other cooks are AI)

Facts came from Wikipedia (Overcooked and Overcooked 2 pages), the Steam store page, Ghost Town Games' launch press text (via search summary) and TrueAchievements search summaries. Wikis that carry exact timers refused or were not indexed, so many numbers are marked "(memory)".
Edition: the 2016 original only. Throwing ingredients, online play, portals and mid-level recipe changes belong to the sequel and are NOT in this breakdown.

## 1. Core idea

A frantic cooperative kitchen game seen from above. Orders arrive on tickets with a countdown; the team must fetch raw food, chop it, cook it, plate it, serve it and wash the dishes that come back, all before the round clock ends. Every kitchen is laid out so one person cannot do everything and the stations are far apart, so the fun is dividing jobs and shouting. Kitchens misbehave (they move, split, get crossed by traffic), which breaks plans. Cannot be removed: carry one thing at a time, hard stations (board, hob, sink, hatch), order tickets that expire, the round clock, and a second pair of hands.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Fixed overhead camera | One camera shows the whole kitchen (a few levels scroll or shift with a moving kitchen). |
| M2 | Walk | Chef moves in 8 directions on a flat floor at one fixed speed (memory); collides with counters and other chefs. |
| M3 | Dash | A button gives a short fast burst of movement with a recharge (memory); it can knock nothing over in the original. |
| M4 | Carry one item | A chef holds a single thing (ingredient, plate, pot, pan, extinguisher) in front of them. |
| M5 | Pick up and put down | One button picks up from, or puts onto, the counter or crate in front; a hungry counter takes only fitting items (pot goes on a hob, plate on any counter). |
| M6 | Ingredient crates | Endless supply of one raw food per crate. |
| M7 | Chop | Hold the action key at a board: a progress bar fills over a few seconds (memory) and the food becomes chopped; nobody else is needed. |
| M8 | Cook | Put chopped food in a pot or pan on a hob: a bar fills (soups need 3 items in the pot, confirmed); when done it must be taken off before it burns after a further window (memory). |
| M9 | Fire | Left too long the food burns; a burning pot can ignite and flames spread to touching counters; an extinguisher puts it out; fire blocks the counter (memory for exact timings). |
| M10 | Plating | Finished food is put on a clean plate; some dishes combine several parts on one plate. |
| M11 | Serve | Walk the plate to the hatch; if it matches an open ticket the order is paid; a wrong dish pays nothing and wastes time (confirmed). |
| M12 | Dirty plates | A served plate returns dirty after a delay (memory); it must be washed at a sink (hold the key, a few seconds) and stacked clean; some kitchens have no sink and plates come back clean (confirmed). |
| M13 | Order tickets | A rail of tickets at the top; each has a shrinking bar; a missed ticket costs coins (memory); a new ticket arrives on a timer, faster later in the level. |
| M14 | Coins, tips, stars | Paid orders give coins plus a speed bonus (confirmed); the round is rated on a 3-star scale from coins (confirmed). Thresholds differ per level and per player count (confirmed, sequel; memory for the original). |
| M15 | Round clock | Each round has a fixed time limit, often 2-4 minutes (memory); the last orders must be served before it hits zero. |
| M16 | Level hazards | Kitchen on two moving trucks, on an ice floe, with pedestrians crossing, kitchens that move or tilt, fiery floors in the late game (the first four confirmed). |
| M17 | Chef switch | Single player controls two chefs and swaps between them at any time (confirmed). |
| M18 | Co-op and versus | 1-4 players locally; a competitive mode for two teams of two (confirmed). |
| M19 | Campaign gating | Beat a level to unlock the next; stars unlock extra chefs and versus levels (memory). 28 kitchens plus a final boss level on Wikipedia; the press text says 30 levels. |
| M20 | Final boss level | A last kitchen where the evil food menaces the team while they cook (confirmed to exist; behaviour from memory). |

## 3. Themes and features

- Silly fantasy kingdom threatened by a food-shaped evil; chefs are cartoon animals and people in aprons.
- Kitchens set in odd places: a ship, trucks, ice, a fiery pit, a city street, a haunted house (memory).
- Cooperative panic comedy; loud, short rounds; no violence.
- Modes: campaign (1-4 players), competitive two-versus-two.
- Unlockable chef costumes.
- Short songs and shouted-out order sounds.

## 4. Level layout and count

- About 28 kitchens plus one final boss kitchen (Wikipedia); the launch text says 30 levels. Grouped into around six worlds of about five kitchens (memory).
- Each kitchen is one screen, roughly 10 x 6 tiles, a counter ring with islands (memory). More tasks than chefs, stations spread out so walking costs time (confirmed).
- Progression: each world adds an ingredient or station (soup, then pan food, then burgers, then pizza and so on; memory), then a twist (moving or split kitchen).
- A run of one level: 2-4 minutes (memory). Whole campaign: about 3-5 hours.
- Layouts are recorded as rules only; a specific kitchen is never copied.

## 5. Everything with AI

In a solo or one-human game the second to fourth chefs are AI. A bot never needs to be perfect; a 3-star run must be possible with a mix of good humans and one bot.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Partner chef (the other cook; a human in the original) | Role "prep": takes raw items, chops them, hands pots and plates to a counter near the other chef. Looks at open tickets, queues jobs, picks the nearest free task, never holds two jobs, 0.3 s reaction. | **Prep cook** [`h_critter` body, new tint; not a streamer preset] |
| E2 | Partner chef, "plating and serving" role | Collects finished food, plates it, carries to the hatch only for tickets that match; sends dirty plates to the sink job. | **Runner** [`h_mascot`] |
| E3 | Partner chef, "dishes and fire" role | Washes plates whenever more than 2 sit dirty; grabs the extinguisher on any fire and puts it out before other jobs. | **Scrubber** [`h_marine` in a bright apron tint] |
| E4 | Partner chef, "stove" role | Starts pots when the pot is free and 3 items are ready; takes food off before the burn window ends; remembers the burn timer. | **Hob keeper** [`s_robot`-style body, new model: boxy cook-bot] |
| E5 | Opposing team chefs (versus mode) | Same jobs as above but in a mirrored kitchen; goes for the plate shortcut; never blocks the other team's route in the original. | **Rival crew** (E1-E4 bodies, other tints) |
| E6 | Pedestrians crossing a kitchen | Walk across on a loop on a timer; block a lane for about 3 s so chefs must wait or go round (memory); never harmed. | **Street critter** [`goat`] |
| E7 | Moving kitchen platforms (trucks, ice floe) | The floor slides along an axis at a fixed speed so stations pass each other; chefs ride along; a gap can open. | **Sliding deck** (new model: wooden raft on tracks) |
| E8 | Final evil menace | Throws or drops objects into the kitchen on a timer or demands extra orders; kitchen layout shifts (memory); never kills. | **Pot Tyrant** (new model: giant stew-pot on stilts with a ladle arm) |
| E9 | Customers | Never seen; order tickets appear on a schedule and expire. | none; a ticket scheduler |

Skill range of the bot: a setting from "slow" (1.5 s per decision, forgets a ticket) to "sharp" (plans 3 jobs ahead), picked per level.

## 6. Goals and achievements

- Win a level: serve enough orders for at least 1 star before the clock ends. Lose: a failed star target gives no unlock, no life loss.
- Win the game: clear the final boss kitchen. Stars drive unlocks.
- Achievement kinds (our own words): serve your first order; serve 3 orders in a row without a miss; clear a level with 1, 2 and 3 stars; clear the first world; clear every world; beat the final kitchen; put out a fire; cause a fire; wash 20 plates in one level; chop 50 things in one level; serve a dish in under 30 s; clear a level with a bot partner only; clear a level in versus; finish a level without dashing; finish a moving kitchen without a dropped item; unlock every chef costume; finish with no burnt food; finish a level alone with one chef.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The game name, Onion Kingdom, Onion King, the evil food menace, every chef character name and costume | New kingdom "the Larder Lands", ruler and menace invented by the writer; chefs are our tinted bodies (section 5) |
| The exact kitchens, world themes, recipe lists and level order | Kitchens built from our rules (counter ring + islands + one hazard), invented dishes |
| The dishes' exact recipes (burger, soup, pizza etc. as combos) | Our own 6-10 recipes of 2-3 steps each; generic words (soup, chop) may stay |
| Characters' art, the music, the shouted order sounds | Our own sounds from `assets/sounds` and new music |
| Trucks, pedestrians, ice-floe gimmicks as placed in a given level | Same mechanic kinds, new placement |

Not allowed for a building agent: copying any original kitchen layout, level order, recipe set, chef design, or music; any real brand on a food box.

## 8. Match against what we already have

Base it would run on: the **walking sim** (`game.cpp`: one body, fixed level of `items`, pickups). It has no carry, no stations, no HUD bars, no timers on screen, no AI that acts on items. Every cooking mechanic would be new code; the block sandbox only offers furnace/crafting screens, which do not fit.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Overhead camera | `cam.offset` straight above | 60 | Data change; no record uses it, bounds missing |
| M2 Walk | walking sim mover (speed 4 m/s) | 80 | Speed value, flat floor |
| M3 Dash | none | 0 | New short burst with cooldown |
| M4 Carry one item | pickups are collected, not held | 10 | New held-item slot |
| M5 Pick up / put down | pickup on touch; chest lid open | 10 | Interact with a counter, put onto it |
| M6 Ingredient crates | `crate` model only | 10 | Station that gives an item on interact |
| M7 Chop | none (mining crack overlay only) | 5 | Held-key progress station |
| M8 Cook with burn | smelting timer in the sandbox (3 s smelt) | 25 | Furnace logic only in the block sandbox; needs a station in the walking sim |
| M9 Fire and extinguisher | flame glow boxes on burning creatures | 5 | New fire tiles that spread |
| M10 Plating | none | 0 | New combine rule |
| M11 Serve to hatch | goal (reach a spot) | 15 | Deliver item to a hatch, match a ticket |
| M12 Dirty plates and sink | none | 0 | New return queue and wash station |
| M13 Order tickets | none (text label only) | 0 | New schedule plus HUD rail |
| M14 Coins, tips, stars | stat tally and achievements | 20 | Score and stars need HUD; stat counters exist |
| M15 Round clock | none in the walking sim | 5 | Clock and end screen; sandbox has a day clock |
| M16 Level hazards | none (no moving pieces) | 5 | Moving platforms and crossing walkers |
| M17 Chef switch | none | 0 | New control swap |
| M18 Co-op and versus | none (one body) | 0 | Several bodies and teams |
| M19 Campaign gating | `next` chain, `levels.json` | 55 | Chain levels; stars as a gate need data |
| M20 Final boss level | none | 0 | Scripted hazard on a timer |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Prep cook bot | walking-sim bot (A*, knows nothing of items) | 15 | Needs job logic over stations |
| E2 Runner bot | same | 10 | Same |
| E3 Scrubber bot | same | 10 | Same |
| E4 Hob keeper bot | same | 10 | Same |
| E5 Rival crew | none | 5 | Bot per team |
| E6 Street critter | creatures wander 1.5 m round a spot | 25 | Needs a loop path across a lane |
| E7 Sliding deck | none | 0 | Moving floor |
| E8 Pot Tyrant | boss code only (`slam`, `volley`; not in data) | 10 | A scripted event, no fighting |
| E9 Customers | none | 0 | Ticket scheduler |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One-screen kitchens | fixed level of `items` boxes and models | 55 | Counters from crate/bench models and boxes |
| F2 About 28 levels + boss | `next` chain | 40 | Content work for each level |
| F3 Counter ring + islands layout | level editor places models | 60 | Hand-built |
| F4 Station models (board, hob, sink, hatch) | `crafting_bench`, `furnace_stone`, `trash_bin`, `mug`, `crate`, `pizza_box` | 60 | Retint; hatch is new |
| F5 Ticket rail HUD | HUD text label, no bars | 5 | New HUD widget |
| F6 Chef bodies and costumes | person bodies `h_critter`, `h_mascot`, `h_marine` | 70 | Retint for costumes |
| F7 Co-op in one room | none | 0 | See M18 |
| F8 Versus mode | none | 0 | See M18 |
| F9 Sounds | `pickup`, `chest`, `lever`, `explosion`, `hit` ids | 55 | Chop and sizzle are new sounds |
| F10 Cartoon art style and fixed light | PS1 renderer | 60 | Works |

Counts: mechanics 20 rows, AI 9 rows, features 10 rows = 39 rows. Rows at 80 or more: 1 (M2). Share: 3%.

## 9. To build (everything under 80)

Code (ordered by what it unlocks):
1. Held item and interact with stations (M4, M5, M6, M7, M8, M10, M11, M12; lifts about 8 rows from 0-25 to playable). Walking sim base.
2. Order ticket scheduler, round clock, coins and stars with a HUD rail (M13, M14, M15, F5, E9).
3. Station state machine: chop bar, cook bar, burn, fire spread, extinguisher (M7, M8, M9).
4. Several controllable bodies and chef switch (M17, M18, F7, F8).
5. Cook bots that plan jobs over stations (E1-E5; the biggest single piece).
6. Moving floors and crossing walkers (M16, E6, E7), then the boss kitchen (M20, E8).
7. Dash (M3).

Model / art:
- Station models: board, hob, sink, hatch, pot, pan, plate stack, extinguisher; picture wanted: top-down view of an invented kitchen with every station, to set the scale.
- Ingredient and dish models (6-10 foods, chopped and cooked states).
- Sliding deck, Pot Tyrant, chef aprons.

## 10. Not verified

- Looked up: Wikipedia (Overcooked, Overcooked 2), Steam store page, search summaries of Ghost Town Games' launch text and TrueAchievements; found: 1-4 local players, two-chef solo, 3-star scale, coins and speed bonuses, wrong dish wasted, soup = 3 items, hazards list, 28 kitchens + boss (Wikipedia) vs 30 levels (launch text), two DLC packs. Sequel-only: tossing, online.
- Still from memory: dash, chop time, burn window, fire spread, round length, ticket penalty, plate return delay, world count, unlock rules, final boss behaviour, versus rules, level size.
- Read in our project: only `WHAT_WE_HAVE.md`; no code opened.
- Flags for the owner: using `h_` bodies as chefs (they are the streamer kit; the brief forbids streamer presets, so confirm these two are acceptable or make new chefs).