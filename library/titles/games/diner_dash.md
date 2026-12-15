# Breakdown: Diner Dash (2004, single player, the first game)

Facts came from Wikipedia's Diner Dash article (loop, chain, hearts, stars, modes) and, for number-shaped facts, a fan guide to the THIRD game (Flo on the Go). The first game's own numbers could not be reached (the guide sites that cover it refused or returned nothing), so they are marked "(memory)" or "(later game)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A one-screen time-management game. Customers arrive in a queue; you seat them, take orders, carry orders to a kitchen hatch, carry food out, bring the check, and clear the table, all by pointing at where a single waiter should walk next. Every customer has a patience meter shown as hearts that drain while they wait. Doing the same kind of action several times in a row builds a chain bonus, so the game is about planning a route, not speed alone. Remove the patience hearts, the single-waiter walking queue or the table cycle (seat, order, serve, pay, clear) and it stops being this game.

## 2. Mechanics

Camera and view
- **Fixed one-screen view**: a flat top-down floor with a waiting area, tables and a kitchen hatch; no scrolling.
- **Point-to-act control**: click a customer, then a table; click a table, then the hatch. The waiter walks there by herself.

Movement
- **One waiter walks a queue of clicks**: she goes to the last clicked place; later clicks queue up; she cannot pass through furniture.
- **Walk speed**: fixed, a few seconds across the room (memory); upgrades make her faster.
- **Carrying**: she holds a limited load; plates for one table can be stacked (memory).

Core loop
- **Seating**: a waiting customer is put on a free table; a group must fit the table size.
- **Reading and ordering**: seated customers read the menu a few seconds, then wave; she takes the order.
- **Kitchen hatch**: the order goes to the cook; fixed cook time; she collects it when ready.
- **Serving**: delivering food starts the eating timer.
- **Check and tip**: after eating they ask for the check; she brings it and they pay plus a tip that depends on hearts left.
- **Clearing**: dishes stay on the table until cleared; only then can a new group sit (Wikipedia).
- **Drinks and talking**: serving a drink or chatting restores hearts to waiting customers (Wikipedia).

Patience and mood
- **Hearts**: each customer shows hearts that drop with time; at zero they leave and you lose points (Wikipedia). Later games use 5 hearts (later game).
- **Customer types**: each kind has its own patience and tip size (Wikipedia).

Scoring
- **Score per action**: every successful step scores points (Wikipedia).
- **Chain bonus**: repeating the same action type in a row raises the points; a different action breaks it (Wikipedia). Later-game values: checks 50, 100, 150..., orders 20, 40, 60... (later game).
- **Level goal and expert goal**: each level has a money target and a higher expert target (Wikipedia). Later game goals run $500 to $40,000 over 50 levels (later game).
- **Stars**: missing the goal costs one star; no stars left ends the run (Wikipedia).

Progression
- **Restaurants**: four settings in order: a run-down diner, then three built afterwards (Wikipedia).
- **Levels per restaurant**: about ten (memory).
- **Upgrades**: money buys faster walking, more tables, nicer decor that raises tips (memory).
- **Endless Shift**: a survival mode that lasts until you lose (Wikipedia).
- **Saving**: progress saved per profile (memory).

UI
- **HUD**: score, goal line, chain, stars.
- **Menu**: level select by restaurant; shop for upgrades.

## 3. Themes and features

- Cheerful cartoon restaurant job, a worker who leaves an office for a diner dream.
- Four themed dining rooms of rising size and table count.
- Upbeat looping music, a small sound for every action.
- Endless survival mode with stars.

## 4. Level layout and count

- One floor plan per restaurant: door and waiting area, about 4 to 12 tables, a hatch on one wall. Style only; no copied room.
- Four restaurants (Wikipedia); about ten levels each (memory), about 40 levels, then Endless Shift.
- Each level raises customer count, arrival rate and goal; later levels add fussy kinds and 4-seat tables.
- Gate: reach the money goal; expert goals optional.
- Run length: one level is a short fixed timer, about 2 to 3 minutes (memory).

## 5. Everything with AI

All customers are walking AI; the waiter is the player. Replacements are creatures, not people.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| C1 | Ordinary single customer | Arrives on a timer, queues at the door, loses hearts steadily, reads menu, orders, eats at medium speed, tips by hearts left; leaves angry at zero hearts | **Wobble slime** [`slime`] on a stool |
| C2 | Hurried business-type customer (memory) | Short patience, fast eating, good tip if quick | **Spark sprite** [`fire_sprite`] hovering at the table |
| C3 | Slow senior-type customer (memory) | Very long patience, slow eating, small tip | **Child-sized moss golem** [`stone_golem`] |
| C4 | Couple at a two-top (memory) | Arrive as two, need a 2-seat table, eat slowly | **Two puffballs** [`spore_puff`] |
| C5 | Large party (memory) | Needs a 4-seat table, high bill and tip, all members served before paying | **Beetle family** [`giant_beetle`] |
| C6 | Fussy later customer (memory) | Hearts fall faster, tip smaller if chain is broken | **Little grump** [`goblin`] |
| C7 | The cook | Fixed time per dish; ready dish waits at the hatch | **Pot-bellied cook** [`imp`] behind the hatch |
| C8 | The door queue | Customers join in arrival order; extras past a maximum walk away | system rule, no model |

Patterns: 6 customer patterns plus the cook (a small game, below the 12 floor).

## 6. Goals and achievements

Win: clear every level of every restaurant. Lose: run out of stars. Endless: last as long as possible.

Achievement kinds: first level cleared; first expert goal; ten customers in a row with no one leaving; longest chain; a level with no angry customer; a restaurant fully upgraded; best money in one level; most customers in one level; survive 5 / 10 minutes in Endless; serve a full party; clear with no star lost; clear with the fewest tables; buy the first upgrade; buy every upgrade; clear a restaurant with all expert goals; biggest tip from one table; finish the story.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Diner Dash" and logo | Our prompt name (game record) |
| The waitress character and her story | New waiter `h_critter` mascot with our own name (record) |
| The four restaurant settings and decor | Our four rooms: cafe, fish bar, noodle stall, rooftop (new level pieces) |
| Customer art and names | The creature customers in section 5 |
| Music and sounds | Our own loops in `assets/sounds` |
| Exact level goals and floor plans | Our own numbers and plans (record) |

Not allowed for a building agent: the original's character and restaurant names, the first-level floor plan, copied music or art, the exact goal numbers.

## 8. Match against what we already have

Base: neither base fits. The walking sim has one text label and no clicks; the sandbox has cursor screens but no click-to-walk. Both run in real time.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed one-screen view | `cam.offset` with `mover.lock` | 40 | A fixed camera over a small fixed level; nothing pins it |
| M2 Point-to-act control | Sandbox cursor screens only | 10 | A world cursor and pick ray for the walking sim |
| M3 Waiter walks a click queue | Bot A* in `game.cpp _point_path` | 50 | Reuse the planner for the player; target queue is new |
| M4 Walk speed | Record `mover` speed | 100 | Data |
| M5 Carrying plates | Sandbox held item | 25 | One held item exists; plates over the body are new |
| M6 Seating | Nothing | 0 | New table slots |
| M7 Reading and ordering | Nothing | 0 | New state per table |
| M8 Kitchen hatch | Furnace timer `crafting.cpp tick` | 30 | A timed machine exists in the sandbox |
| M9 Serving | Nothing | 0 | New |
| M10 Check and tip | Nothing | 0 | Needs a money counter |
| M11 Clearing | Nothing | 0 | New |
| M12 Drinks and talk | Nothing | 0 | New |
| M13 Hearts | Sandbox hearts HUD (player only) | 25 | Hearts over many heads are new |
| M14 Customer kinds | `creatures.json` per-kind traits | 40 | Data-shaped, needs new fields |
| M15 Score per action | `achievements.cpp` tallies | 30 | No score counter |
| M16 Chain bonus | Nothing | 0 | New |
| M17 Level and expert goal | Goal reaching | 20 | Money goal differs |
| M18 Stars | Nothing | 0 | New |
| M19 Restaurant chain | Record `next` chain | 70 | Works; no record uses it yet |
| M20 Upgrade shop | Sandbox recipes | 10 | Needs a shop screen |
| M21 Endless Shift | Nothing | 0 | New |
| M22 Saving | `levels.json` level reached | 60 | Money and upgrades not saved |
| M23 HUD | One text label | 15 | Needs bars and counters |
| M24 Menu | Main menu | 80 | Data change |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| C1 Ordinary customer | Passive wander | 15 | Queue and sit scripts new |
| C2 Hurried customer | Same | 15 | Data on top of C1 |
| C3 Slow customer | Same | 15 | Same |
| C4 Two-top | Nothing | 0 | Group spawn |
| C5 Party | Group spawn [min,max] | 30 | Seating missing |
| C6 Fussy customer | Same | 15 | Same |
| C7 Cook | Furnace | 20 | Visible cook is new |
| C8 Door queue | Nothing | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Four rooms | Fixed level of record `items` | 60 | Models like `crafting_bench`, `bench` exist |
| F2 About 40 levels | Level chain | 50 | Data work |
| F3 Level timer | Nothing | 0 | New |
| F4 Music | Two loops | 50 | Needs a new loop |
| F5 Achievements | `achievements.cpp` | 60 | Data plus new counters |

Counts: mechanics 24, AI 8, features 5 = 37 rows. At 80 or more: 2 (M4, M24) = 5%.

## 9. To build (everything under 80)

Code
1. **Order cycle on tables** (seat, order, serve, pay, clear): M6, M7, M9, M10, M11, C1-C6.
2. **World cursor and click-to-walk queue**: M2, M3.
3. **Hearts, score, chain, money, stars HUD**: M13, M15, M16, M18, M23.
4. **Kitchen hatch with ticket timer**: M8, C7.
5. **Customer queue and groups**: C4, C5, C8.
6. **Endless mode and level timer**: M21, F3.

Model / art
- Tables, stools, hatch counter, dish prop (new). picture wanted: one small diner floor in our PS1 style with a hatch and four tables.

## 10. Not verified

- Looked up: Wikipedia Diner Dash article (loop, hearts, chain, stars, modes, four restaurants); a fan guide to the third game (all "(later game)" numbers).
- From memory: walk speed, plate stacking, levels per restaurant, level timer, the first game's customer kind list, upgrade list, saving. Not confirmed from a first-game source.
- Our project: WHAT_WE_HAVE only; no code opened.
- Owner decision flag: hearts over seated customers is the trademark; mechanic kept, look changed.
