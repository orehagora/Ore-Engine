# Breakdown: Paperboy (1985, arcade, one player)

Facts came from Wikipedia (game page), a C64-wiki page (a conversion, used only for the obstacle list), and web-search summaries. Anything marked "(memory)" is not confirmed.
A small arcade game, so the file is short; every obstacle kind found is listed. Compared against `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You ride a bicycle down a street that scrolls toward the screen in a slanted three-quarter view, throwing newspapers sideways at the doors and mailboxes of subscriber houses while swerving round traffic and pedestrians. After the route comes a short stunt course. The week runs Monday to Sunday and each day is harder. Take away the forced forward ride, the throw-to-the-side aiming and the house-by-house subscriber check and it stops being this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Slanted forward scroll (new mechanic) | The view is isometric-like; the bike always moves toward the bottom-right/forward; the world scrolls past (memory for exact angle). |
| 2 | Steering (new mechanic) | Handlebar left/right sets lane; steering changes lane across road, sidewalk and lawns (memory). |
| 3 | Speed control (new mechanic) | Push forward to speed up, pull back to brake; you can never stop riding (Wikipedia: forward accelerates, back brakes). |
| 4 | Sideways paper throw (new mechanic) | A button on each side of the handlebar throws a rolled paper left or right (Wikipedia). Arc length depends on speed (memory). |
| 5 | Limited papers (ammo counter) | The count is finite; refill bundles lie on the ground and are picked up by riding into them (Wikipedia). Start count: 8 in the C64 conversion; arcade (memory: 10). |
| 6 | Sunday heavy paper (new mechanic) | On the Sunday level papers are heavier and fly shorter (Wikipedia). |
| 7 | Subscriber houses (deliveries) | 20 houses on the street, 10 are subscribers; a paper that lands on the porch or in the mailbox counts as delivered (Wikipedia). |
| 8 | Non-subscriber vandalism (breakable props) | Breaking windows or knocking tombstones of non-subscribers scores bonus points (Wikipedia; amounts memory). |
| 9 | Subscriber penalty (new mechanic) | A subscriber whose paper missed or whose house is damaged cancels (Wikipedia). |
| 10 | Perfect delivery | Delivering to every subscriber doubles the bonus and adds one subscriber, maximum 10 (Wikipedia). |
| 11 | Mailbox score | 250 points for a paper delivered to a mailbox (web-search summary, arcade). |
| 12 | Lives | Crashing on the route costs a life; crashing in the training course ends the course with no life lost but no bonus (Wikipedia). Starting lives (memory: 3; C64 has two reserve lives). |
| 13 | Game over | Ends when all lives are gone or all subscriptions cancelled, or on completing Sunday's course (Wikipedia). |
| 14 | Day structure (new mechanic) | Seven levels Monday to Sunday; later days add more obstacles (Wikipedia, C64 wiki). |
| 15 | Difficulty select | Three streets: Easy Street, Middle Road, Hard Way; Middle doubles points and Hard triples (Wikipedia). |
| 16 | Hit-for-points (new mechanic) | Hitting certain obstacles with a paper gives points (Wikipedia). |
| 17 | Training course (bonus stage) | After each route a stunt course with unlimited papers: targets, ramps over walls, ditches and holes score points (Wikipedia). C64 notes an 80 second time limit (conversion; arcade memory). |
| 18 | Bonus and remaining-life bonus (level bonus) | Completing Sunday's course gives a bonus per remaining life (Wikipedia). |
| 19 | Idle bees (new mechanic) | If the player slows too long, bees appear (arcade only, web-search summary). |
| 20 | Damage on crash (new mechanic) | Crashing against obstacles, fences, kerbs or manholes costs a life; fixed recovery then restart a short way back (memory). |

## 3. Themes and features

- Suburban street, cheerful and slapstick; day names; neighbours and traffic.
- Our theme: a young courier cycling through a hillside village delivering "post scrolls" (no newspapers, no real brands).
- Bonus stunt course after each route; three difficulty streets.

## 4. Level layout and count

- Style: one straight street with a row of 20 houses (both sides), a road crossing sometimes, obstacles placed by day.
- Count: 7 days, each one street plus one stunt course; the 3 street choices change the layout set (memory).
- Connection: Monday to Sunday in order; no branching. Gate: lose all subscribers and the game ends. Run: about 5-8 minutes a day (memory).

**Units in play order** (the original's own units; sources in section 10). The unit is one day: one suburban street of 20 houses, then a stunt course:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Monday (suburban street, 20 houses, then the stunt course) | 20 houses, 10 subscribers | 5-8 minutes (memory) | riding, throwing to both sides, bundles, mailbox and porch scoring, cars, dogs, static hazards |
| 2 | Tuesday-Wednesday (same kind of street) | 20 houses each | 5-8 minutes each (memory) | more road users: skateboarders, rolling tyres, mowers, toy cars (which day adds which: memory) |
| 3 | Thursday-Saturday (same kind of street) | 20 houses each | 5-8 minutes each (memory) | denser traffic, workers, fast road users, brawlers; the late-day chaser (memory for the day) |
| 4 | Sunday (same kind of street) | 20 houses | 6-10 minutes (memory) | heavy papers that fly shorter; the final stunt course and the remaining-life bonus |

The three street choices (easy, middle, hard) run the same seven days with more obstacles and 2x or 3x points. A full week is about 40-60 minutes (memory).

**Unit 1 for our build**: Monday on the easy street: one suburban street of 20 houses with 10 subscribers, then the stunt course, about 5-8 minutes.

## 5. Everything with AI

Health class: obstacles are all one-hit hazards to the rider; they move on simple fixed tracks (memory for exact speeds).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Cars | Drive along the road, sometimes turn across your lane; collision costs a life (memory). | **Hay-cart** [`hay_wagon` moving, no resemblance to a car]: wagon pulled by oxen. |
| E2 | Skateboarders | Weave into your path, can be hit with a paper for points (Wikipedia). | **Sled-kid** [`h_trainer` on `sled`]: child sliding on a sled across the road. |
| E3 | Rolling tires | Roll across the road at fixed speed (C64 wiki, Wikipedia). | **Rolling barrel** [`barrel`]: a barrel rolling down the slope. |
| E4 | Dogs | Chase the bike or run across; slow you only if you collide (C64 wiki). | **Goat** [`goat`]: runs across the lane. |
| E5 | Lawnmowers | Pushed into the lane near houses (C64 wiki). | **Rake cart** [`cart`] pushed by a farmer. |
| E6 | Remote-controlled toy cars | Dart across the sidewalk (C64 wiki). | **Windup toy** [`robot_guard` shrunk and retinted]. |
| E7 | Kids in soapbox cars | Roll down a driveway into the road (C64 wiki). | [`go_kart` with a plush rider]. |
| E8 | Construction workers | Stand or walk on the road edge, hazard (C64 wiki). | **Mason** [`s_worker`] with a barrow. |
| E9 | Limousine snobs / Harley riders | Fast road users that cut across (C64 wiki). | **Merchant carriage** [`van_delivery`, retinted] and **rider** [`motorbike` retinted to a donkey-cart look]. |
| E10 | Grim Reaper | Appears as a late-day obstacle that chases or crosses (C64 wiki; behaviour memory). | **Mist wraith** [`wraith`]. |
| E11 | Brawlers and breakdancers | Stay on the sidewalk; paper gives bonus points (search summary). | **Brawling villagers** [`h_fighter`, `s_strong`]. |
| E12 | Tornado | Moves across the street and knocks the bike (search summary, which implies a version; arcade (memory)). | **Dust devil** (new model): spinning dust column. |
| E13 | Hydrants, fences, kerbs, manholes (fixed) | Static; crash if hit (C64 wiki). | [`fire_hydrant`, `fence_segment`, `track_kerb`] reuse. |
| E14 | Subscriber houses | Targets with a mailbox and a window; cancel if damaged. | [`house_small`, `cottage_round`, `mailbox`]. |
| E15 | Refill bundle | A pick-up on the road. | [`item_crate`] scroll bundle. |

## 6. Goals and achievements

- **Goal**: keep subscribers, deliver to every subscriber on the route, survive the week, finish each stunt course.
- **Win**: finish Sunday's stunt course; the game ends there with a bonus per remaining life.
- **Lose**: all lives gone, or every subscriber cancelled.

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the end of Monday's street with at least one life left.
- Deliver to at least 6 of the 10 subscriber houses (memory as a fair bar).
- Pick up at least one refill bundle.
- Finish the stunt course (crash or not) and see the day's tally.

Achievement kinds: first delivery; perfect delivery; perfect delivery three days running; 10 subscribers at once; break a window; hit a skateboarder; clear Monday; reach Wednesday; clear Sunday; stunt course finished without a crash; stunt course finished in time; use a ramp jump; hit a stunt target; ride a day without braking; deliver to a mailbox from a distance; pick up 5 bundles in one day; lose no subscriber for a day; finish on each of the three streets; score 100,000; finish with all lives.

## 7. What must be renamed or redesigned

| The original's own | Our replacement |
|---|---|
| The title, the paperboy hero, the newspaper | **Courier** (new model: young rider with satchel), "post scroll", title "Scroll Route" |
| Houses, street plans, obstacle layouts of any day | Our own streets from rules in section 4 |
| Grim Reaper gag, tornado, named bonus course | Mist wraith, dust devil, our own stunt course |
| Tune and sounds | Our own `music_walk` loop |

Not-allowed list for a building agent: the title, the hero, any specific house or street layout, any tune.

## 8. Match against what we already have

Base: walking sim (third person, fixed levels, smooth ground). No bike, no vehicle, no throwing physics (WHAT_WE_HAVE section 1).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Slanted forward scroll | third person follow camera | 40 | Camera offset set diagonal; auto-forward movement |
| 2 Steering | walking sim `_move` | 45 | Lateral input only; keep forward speed |
| 3 Speed control | walking speed 4 m/s | 30 | Continuous speed variable, never zero |
| 4 Sideways paper throw | none (no throwing) | 10 | Projectile with an arc to either side |
| 5 Limited papers | none | 5 | Counter, refill pick-up |
| 6 Sunday heavy paper | none | 0 | Parameter change |
| 7 Subscriber houses | gates / items placed in fixed level | 30 | Target flags on houses |
| 8 Non-subscriber vandalism | none | 5 | Window-break event with points |
| 9 Subscriber penalty | none | 5 | Cancel counter |
| 10 Perfect delivery | none | 0 | Rule |
| 11 Mailbox score | none | 0 | Score and hit zone |
| 12 Lives | none | 5 | Lives counter |
| 13 Game over | `game_over` sound only | 15 | Screen and reset |
| 14 Day structure | `next` chain | 45 | Seven records with rising obstacle counts |
| 15 Difficulty select | none | 10 | Menu choice |
| 16 Hit-for-points | none | 5 | Score events |
| 17 Training course | fixed level with ramps (`skate_ramp` model) | 30 | Ramp jump needs a jump physics tweak |
| 18 Remaining-life bonus | none | 0 | Rule |
| 19 Idle bees | none | 5 | Timer hazard |
| 20 Crash cost | knock-back on player (6 m/s) | 40 | Reuse the shove |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Cars | none (creatures walk) | 15 | Fixed-track movers |
| E2 Skateboarders | wander | 25 | Cross-lane track |
| E3 Rolling tires | none | 10 | Roll along a line |
| E4 Dogs | hostile chase | 50 | Chase code exists in sandbox only |
| E5 Lawnmowers | wander | 25 | Pushed track |
| E6 Toy cars | none | 15 | Fast sidewalk dart |
| E7 Soapbox kids | none | 10 | Roll on a slope |
| E8 Workers | wander, static | 50 | Stand and walk |
| E9 Limousines/riders | none | 10 | Fast track |
| E10 Grim Reaper | `wraith` model, chase AI | 45 | Chase in sandbox only |
| E11 Brawlers | wander | 40 | Idle animation |
| E12 Tornado | none | 5 | Moving hazard |
| E13 Static hazards | solid boxes | 75 | Reuse props |
| E14 Subscriber houses | `house_small` model | 60 | Add flags |
| E15 Refill bundle | pickups (coin, ammo box) | 70 | Pick-up exists in the walking sim |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Street of 20 houses | fixed level items | 55 | Placement by hand in the level editor |
| F2 Seven days | `next` chain | 45 | Seven records |
| F3 Three difficulties | none | 10 | Choice at start |
| F4 Training course | fixed level with ramps | 35 | Time and targets |
| F5 HUD (score, papers, lives) | one text label | 15 | New counters |
| F6 Houses and traffic art | many props and level pieces | 85 | Reuse models |
| F7 Auto-player | walking-sim bot | 20 | Needs targets and hazards |
| F8 Achievements | achievements.cpp | 70 | New list, new counters |
| F9 Days in play order with obstacle sets per day | `next` chain | 40 | Seven records, each naming its road users |

Counts: mechanics 20, AI 15, features 9 = 44. At 80 or more: 2 of 44 (5%).

## 9. To build (everything under 80)

Code:
1. Auto-forward bike mover with diagonal camera and brake/speed (lifts 1, 2, 3, 20).
2. Throwing projectile with arc and house hit zones (lifts 4, 7, 8, 9, 10, 11, 16).
3. Counters and HUD: papers, lives, score, subscribers (lifts 5, 12, 13, F5).
4. Fixed-track movers: cars, rollers, chasers (lifts E1-E12).
5. Day chain and difficulty (lifts 6, 14, 15, F2, F3, F9).
6. Stunt course ramps (lifts 17, F4).

Model / art: Courier hero, Dust devil; retints for the carts. picture wanted: a diagonal street with houses showing mailbox and window zones.

## 10. Not verified

- Looked up: Wikipedia (controls, 20 houses and 10 subscribers, difficulty names and multipliers, 7 days, training course rules, Sunday paper, game-over rules), C64-wiki (obstacle names, 8 starting papers, 80 second course), web-search summaries (250 points, bees, tornado).
- Still from memory: arcade start papers, starting lives, obstacle speeds and tracks, Grim Reaper and tornado behaviour, vandalism amounts, view angle.
- Unsure: C64-wiki is a conversion; some obstacles may differ from the arcade.
- Read in our project: only WHAT_WE_HAVE.
- Owner decision flag: the Grim Reaper gag is a trademark moment; mechanics kept, look changed.
- Deepen pass (30 Nov 2026): no new lookup; the unit table uses the Wikipedia facts above (7 days, 20 houses, 10 subscribers, Sunday paper, three streets). New (memory): which day adds which obstacle, minutes per day and per week, the unit 1 delivery bar.
