# Breakdown: X-COM: UFO Defense (1994 PC, single player; aliens are the AI side)

Facts came from Wikipedia and UFOpaedia pages (Alien Stats, Time Units, Morale, Difficulty Levels, Base Facilities, Terror Mission, Hiring/firing) plus web search summaries of the official manual, a fan strategy guide and a review blog.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two games joined together. In the strategic game you run a secret defence force on a spinning globe: build bases, buy craft and people, research captured alien tech, sell spoils, keep 16 nations funding you, and send fighter planes to shoot down saucers. When a saucer lands, crashes or attacks a city or your base, you send soldiers to a turn-based battle on a grid map seen from above at an angle: each soldier has a pool of time units he spends on moving, turning, kneeling and shooting, and unused units let him fire back during the alien turn. Soldiers who live get better and those who die stay dead. Cannot be removed: the two layers feeding each other, time-unit turns with reaction fire, fog of war and fear of the unknown, permanent loss of soldiers, capture-and-research as the way to get stronger, and a final assault on the alien home.

## 2. Mechanics

### Strategic layer (globe)
- **Calendar and clock**: starts 1 January 1999 (Wikipedia); real time at speeds from slow to a day per step (memory for step sizes); the game pauses on events.
- **Globe**: spinning world view with radar circles over bases; UFOs show as dots inside radar range.
- **Funding**: 16 founding nations pay monthly based on UFO activity in their territory and your performance (Wikipedia); a nation may quit if the aliens infiltrate it (Wikipedia). Starting funds: (memory).
- **Bases**: up to 8 bases (manual); each is a 6 x 6 grid of 36 cells (fan guide). Facilities: access lift (the entry), living quarters, laboratory, workshop, general stores, alien containment, hangar, small and large radar, missile, laser, plasma and fusion defences, psionic lab, hyper-wave decoder, mind shield, grav shield (UFOpaedia). Build times from 1 day (lift) to 38 days (grav shield), e.g. quarters 16, lab 26, workshop 32, stores 10, hangar 25.
- **Hiring**: soldier costs $40,000 to hire, half of it a month in salary, at most 250 soldiers (UFOpaedia).
- **Craft and interception**: fighter planes and troop carriers; fly to a UFO and fight it in a side-view duel with cannons and missiles; shoot-down leaves a crash site (memory for craft stats).
- **Research and manufacture**: labs spend scientist-days on a tech; workshops spend engineer-hours on items; captured aliens, corpses and alien parts unlock the tree (memory for counts and costs).
- **Selling**: spare items go on the black market (Wikipedia).
- **Scoring and defeat**: each month's score; a deficit two months in a row ends the game, as does losing every base or the Mars assault failing (Wikipedia).
- **Alien activity**: research missions, terror strikes on cities, building bases, base attacks, retaliation after intercepts (Wikipedia, UFOpaedia).

### Tactical layer (battle map)
- **View**: isometric, floors on levels; the player can rotate the view in four steps and move between levels (memory).
- **Time units (TU)**: each unit has a pool per turn; recruits start at 50-60 (UFOpaedia). Walking costs 4-18 TU a square by terrain, a diagonal costs 50% more; a 45-degree turn costs 1; kneeling 4, standing up 8; unloading a weapon 8, reloading 15 (UFOpaedia).
- **Percentage costs**: firing costs a share of the soldier's TU: a pistol snap 18% at 60% accuracy, aimed 30% at 78%; a heavy cannon snap 33% at 60%, aimed 80% at 90% (UFOpaedia search summary). Auto fire is a burst (memory for size).
- **Energy**: moving uses energy too; it comes back each turn at a third of starting TU (UFOpaedia).
- **Reaction fire**: spare TU lets a unit shoot at anyone who moves in view during the enemy turn; turning during reaction fire is free (UFOpaedia). Who goes first depends on the reactions stat (memory for the formula).
- **Kneeling**: raises own aimed accuracy and lowers enemy hit chance (search summary).
- **Wounds and bleeding**: a unit can fall unconscious or bleed without a medi-kit (Wikipedia).
- **Morale**: every unit starts a mission at 100; below 50 it may panic or go berserk (chance 100 minus twice the morale; guaranteed at 0); a panic or berserk gives +15 back but loses that turn's TU; a friendly death costs the survivors up to 35 (shown as (110 - bravery) / 5 base); an alien kill adds 10 to all and 20 more to the killer; officers cut losses (sergeant 10%, captain 15%, colonel 25%, commander 50%); bravery grows if a unit under 50 resists panic (UFOpaedia).
- **Explosions and cover**: grenades, rockets and blaster bombs destroy walls and floors; fire spreads (memory).
- **Line of sight and lighting**: night missions shrink sight; flares and lights (memory).
- **Psionics**: aliens attack a unit's mind: panic attack costs the target (110 - bravery) morale; mind control drops morale to 0 and flips the unit; your own psi-trained soldiers can do both (UFOpaedia Morale; skill formulas: memory).
- **Experience**: surviving soldiers improve attributes after a mission (Wikipedia); ranks from rookie to commander (memory for names and counts).
- **Mission end**: a mission ends when one side is dead or fled, or the aborts; score from losses, civilians saved, aliens killed or captured, artefacts (Wikipedia).
- **Stats on a soldier**: time units, stamina, health, bravery, reactions, firing accuracy, throwing accuracy, strength, psi strength and skill, melee (memory for ranges beyond TU 50-60).

### Difficulty
- **Five levels** (Beginner, Experienced, Veteran, Genius, Superhuman): retaliation chance per intercept 4%, 8%, 12%, 16%, 20%; alien strength 100% to 108%; TU, energy, psi 100% to 116%; reactions 100% to 124%; firing accuracy up from 106% to 124% above Beginner (Beginner's listed 50% looks like a typo in the source); alien armour halved on Beginner; alien deployments +20-40% on Veteran and Genius and +50-100% on Superhuman; score floor before the game ends -900 down to -500 (UFOpaedia).

### Saving and UI
- Many save slots, battle saving mid-mission (memory).
- Geoscape menus: bases, intercept, graphs, ufopaedia, options, funding (memory).

## 3. Themes and features

- Cold-war-style secret defence agency against an invasion from space; tone: tense and lonely, small-squad horror that turns on fear of the dark and of terror units.
- Terrain styles for battle maps built from tiles: farm, forest, desert, jungle, polar, mountain, urban, industrial (memory), plus UFO interiors, your base, an alien base and the final base.
- Mission kinds: crashed UFO, landed UFO, terror site, alien base, base defence, final assault (UFOpaedia).
- Civilians on terror missions: 0-16 spawn, usually 8-16 alive on arrival (UFOpaedia).
- Modes: one campaign; no multiplayer in the original (memory).

## 4. Level layout and count

- Battle maps are built at random from a set of fixed map blocks: each block about 10 x 10 squares, an assembled map is 4 to 7 blocks a side depending on the mission (memory). Rules: floors up to four levels, walls and doors, destructible, a drop zone for the carrier, spawn points for aliens.
- UFO interiors: a set of ship layouts by size from a small scout (a few rooms) to a battleship (a big multi-deck ship), each with a navigator room, engine, and a leader room in the large ones (memory).
- Alien base: a larger map fixed in style, many rooms, an alien-brain-like core optional (memory).
- Final assault: one hand-made base map with several levels, ends the game (Wikipedia).
- Progression: no fixed order; the aliens' activity grows over months; you advance your tech (lasers, plasma, flying suits, psi) to attack bigger ships and finally reach the final base through the discovery chain (memory for the chain; Wikipedia says the final mission follows research).
- A run: 30-80 hours a campaign (memory); a battle 5-60 minutes.
- Gates: tech needed for the final mission (memory), funding, and the survival of your bases.

## 5. Everything with AI

All aliens move and shoot like soldiers with TU, energy and health. Stats (time units / energy recovery / health / front armour) from UFOpaedia Alien Stats at the base level (the original, Experienced and above); Beginner halves armour. Ranks inside a race differ in leadership, not in how they fight (the leader and commander ranks are tougher and, for sectoids, psi users). The alien AI is not described in detail by any source we read; behaviours below beyond the stats are from memory of the game and marked.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Small grey psychic aliens (soldier, navigator, medic, engineer, leader, commander) | TU 54, energy 30, health 30, front armour 4 (leader and commander: 4); weak but psychic: the leaders and commanders do panic and mind-control attacks (memory); use plasma pistols and rifles | **Quill imps** [`imp`, retinted grey-green]: small wiry imps; a "dream-bell" mind attack (new move) |
| A2 | Floating humanoids (soldier, navigator, medic, engineer, leader, commander) | TU 50-60, energy 30, health 35-45, front armour 8-24; fly, so can hover over walls and cross levels; heavy plasma and rifles | **Glass hover-spirits** [`ice_elemental`, flyer] |
| A3 | Snake-bodied soldiers (soldier, navigator, engineer, leader, commander) | TU 40-45, energy 30, health 45-55, front armour 20-26; slow but sturdy; plasma weapons; can crawl through narrow gaps (memory) | **Spine crawlers** [`scorpion`, retinted rust] |
| A4 | Large muscular soldiers (soldier, navigator, engineer) | TU 56, energy 40, health 125, front armour 20-28; the toughest standard infantry; heavy plasma, grenades | **Slab brutes** [`orc_brute`, retinted slate] |
| A5 | Leader caste (soldier, leader, commander) | TU 68, energy 40, health 55, front armour 35-45; strong psi: panic, mind control; stays far back in ships; defeating them is the key to research and the end | **Hush lords** [`wraith`] |
| A6 | Floating squid terror unit | TU 70, energy 40, health 68, front armour 20; flies, spits an arc of acid (memory); no melee | **Tide bells** [`jellyfish`, flyer] |
| A7 | Silicon blob terror unit | TU 40, energy 40, health 114, front armour 50; slow, burns with fire melee (memory); cannot shoot (UFOpaedia search summary) | **Ash blobs** [`slime`, retinted orange] |
| A8 | Four-legged biting terror unit | TU 62, energy 34, health 148, front armour 28; sprints, attacks by pouncing (memory) | **Mudscale lurchers** [`sewer_gator`] |
| A9 | Fast clawed terror unit that turns the victim into a zombie | TU 110, energy 40, health 96, front armour 34; melee only; a killed human rises as a zombie after a delay (memory), later hatching a copy; hatched copies use core stats on any difficulty (UFOpaedia) | **Needle spiders** [`spider`, retinted dull red]; the victim rises as a **husk** [`wrapped_shambler`] |
| A10 | Zombie (turned human) | TU 40, energy 20, health 84, front armour 4; no difficulty scaling (UFOpaedia); slow melee | **Husk** [`wrapped_shambler`] |
| A11 | Big walking war machine terror unit | TU 62, energy 50, health 96, front armour 145 (very hard to hurt from the front); heavy cannon and a melee stomp (memory) | **Iron stalkers** [`mech_walker`] |
| A12 | Flying disc robot terror unit | TU 62, energy 50, health 120, front armour 34; flies, fires plasma cannon, explodes when killed (memory) | **Spin mines** [`hover_mine`] |
| A13 | Civilians | Panic and run; survive or die; one score value each (UFOpaedia: 0-16 per terror mission) | **Villagers** [`h_civilian`] |
| A14 | Alien turn engine | Turn-based; units spend TU like soldiers; try to find soldiers, use cover, use reaction fire; on higher difficulty more units and better accuracy (UFOpaedia table); terror missions field 10-16 aliens (Beginner/Experienced), 13-19 (Veteran/Genius), 18-24 (Superhuman) | **Alien director** (new code) |
| A15 | Alien strategy (missions, UFO flights, base building) | Chooses mission and race by month; UFOs fly routes, scouts, harvest, abduct, terror, supply; builds bases; retaliates (UFOpaedia difficulty table gives retaliation odds) (memory for the schedule) | **Invader schedule** (new data table) |
| A16 | Final brain | Alien commander-brain at the end; no movement; killing it ends the game (Wikipedia) | **Core heart** [`reactor_core` prop] |
| A17 | Your funding nations (16) | Pay monthly; leave on infiltration (Wikipedia) | **Sponsor table** (new code) |
| A18 | Soldiers you hire (AI for panic/berserk) | Under 50 morale panic or go berserk (chance 100 - 2 x morale), see morale rules | **Troopers** [`h_soldier`, `h_marine`, `h_rookie`, `h_survivor`] |

Count: 18 rows. Behaviour-pattern groups: shooters (A1-A5), flyer with ranged arc (A2, A6), slow tank (A7, A11), pouncer (A8), runner with infection (A9, A10), explosive flyer (A12), civilians (A13).

## 6. Goals and achievements

Goal: stop the invasion by finding and destroying the alien base on Mars; lose by two months in deficit, by losing all bases, or by a failed final assault (Wikipedia). Ends with funding, research and losses in balance.

Achievement kinds (our words):
1. Shoot down the first UFO.
2. Win the first ground fight.
3. Finish a mission with nobody lost.
4. Capture a live alien.
5. Capture an alien leader.
6. Capture an alien commander.
7. Research the first alien weapon.
8. Build a second base.
9. Survive a terror mission with most civilians alive.
10. Survive a base attack.
11. Reach a soldier rank target.
12. Kill with a reaction shot.
13. Win a mission in the dark.
14. Complete all research.
15. Survive a year.
16. Clear an alien base.
17. Resist a panic attack.
18. Use a mind-control against the enemy.
19. Win the final fight.
20. Win on the hardest setting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, X-COM name and logo, the Skyranger and Interceptor craft names | New name, e.g. "Night Sentinel", new craft names (record) |
| Every alien race, rank and name, plus each look | Section 5 replacements and our ranks (record) |
| Every weapon, armour and item name (pistol and rifle class, laser, plasma, blaster, etc. as named) | Generic words (rifle, laser, plasma allowed as plain words), our own names for each tier |
| The 16 founding nations as listed, real regions | Invented region names, sixteen of them |
| The research tree and its exact entries | Our own tree with the same shape: counts and gates as style only |
| The UFO ship names and layouts | Our own ship shapes and room sets |
| The base layout and facility names | Our own facility names; the 6 x 6 grid and role types can stay as rules |
| The final base layout and the story reveal | A new final place and new reveal |
| Music, sounds, the intro | New |
| Mars and the "Cydonia" name | Another place, e.g. a moon |

Not-allowed list for a building agent:
- alien names, ranks, silhouettes and the psi-leader reveal as written;
- the exact research list and item list;
- UFO and base map layouts;
- the nations, the final base, music, intro and story.

## 8. Match against what we already have

Base: neither. The block sandbox has real-time first-person combat; the walking sim has fixed levels and nothing turn-based. There is no turn-based mode, no isometric camera, no grid cursor play outside the sandbox screens, no lines of sight except raycasts for creatures, no globe, no research screens (WHAT_WE_HAVE 0, 6). Almost every row is low.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Globe, calendar, clock | day length in sandbox; no globe | 5 | New 2D screen |
| M2 Funding, nations, monthly report | stats counters | 5 | New economy |
| M3 Bases and 6x6 facility grid | block building in sandbox | 15 | Grid editor; screens |
| M4 Hiring, salary, stores | none | 5 | Economy data |
| M5 Interception duel | none | 0 | Small side-view sim |
| M6 Research and manufacture | recipes screen | 10 | Queues and time |
| M7 Selling items | trade list | 15 | Price list |
| M8 Isometric battle view | none | 5 | New camera |
| M9 Time-unit turns | real-time loop only | 5 | Turn manager |
| M10 Move costs by terrain | `walking sim` speed | 10 | Cost grid |
| M11 Reaction fire | none | 0 | TU-reserve rule |
| M12 Aimed and snap shots with % costs | bow draw, melee | 15 | Hit chance table |
| M13 Kneeling, turning | none | 0 | State and cost |
| M14 Line of sight and fog | creature sight through walls, no cone | 15 | Grid sight rays |
| M15 Wounds and bleeding | health only | 10 | Bleed counter |
| M16 Morale, panic, berserk | none | 0 | Per-unit morale |
| M17 Explosions that wreck walls and floors | area attack `breaks_blocks` | 45 | Block world fits wall and floor destruction |
| M18 Psionics | none | 0 | New rules |
| M19 Experience and ranks | xp levels | 20 | Per-unit stats growth |
| M20 Difficulty levels (five) | none | 10 | Multipliers table |
| M21 Capture alive and interrogate | taming (feed) | 10 | Stun and store |
| M22 Saving mid-battle | sandbox save | 30 | Turn state save |
| M23 Pause | pause menu | 80 | Works |
| M24 Scoring and monthly end | none | 5 | Score table |
| M25 Night and lights | light level 0-15, torches | 55 | Sight reduction by light |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Quill imps | `imp` model | 15 | Turn AI and psi are new |
| A2 Glass hover-spirits | `ice_elemental` flyer | 15 | Flyers in a grid |
| A3 Spine crawlers | `scorpion` | 15 | Gap crawl |
| A4 Slab brutes | `orc_brute` | 15 | Turn AI |
| A5 Hush lords | `wraith` | 15 | Psi attack |
| A6 Tide bells | `jellyfish` | 15 | Arc acid |
| A7 Ash blobs | `slime`, burns exist | 20 | Fire melee |
| A8 Mudscale lurchers | `sewer_gator` | 15 | Pounce |
| A9 Needle spiders and husks | `spider`, `wrapped_shambler` | 15 | Infection rule |
| A10 Husk | `wrapped_shambler` zombie-like | 25 | Hatch rule |
| A11 Iron stalkers | `mech_walker` | 15 | Heavy armour front |
| A12 Spin mines | `hover_mine`; explosion exists (`boomer`) | 25 | Blast on death |
| A13 Villagers | villager creatures, day and night | 30 | Panic and flee |
| A14 Alien director | hostile AI `_think` | 5 | New turn AI |
| A15 Invader schedule | spawn pool | 10 | Month table |
| A16 Core heart | `reactor_core` prop | 25 | Win condition |
| A17 Sponsor table | none | 0 | Data |
| A18 Troopers | people bodies | 40 | Models fit; AI new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Random-block maps with levels | fixed level or block world | 30 | Block world can carry multi-floor maps |
| F2 UFO interiors by size | level pieces `scifi_corridor_wall` etc. | 30 | Pieces exist |
| F3 Terrain styles (farm, forest, polar...) | six block biomes | 35 | Reuse as skin |
| F4 Base defence mission | none | 10 | Player base map |
| F5 Terror missions | villager code, village | 20 | City map from pieces |
| F6 Alien base and final base | none | 5 | Hand-made maps |
| F7 Equipment screen | inventory grid, cursor stack | 30 | Soldier-slot screen |
| F8 Research and workshop screens | crafting grid | 20 | Tree screen |
| F9 TV picture fit | 276 x 191 | 55 | Dense UI needs care |
| F10 Sound | shoot, explosion, hurt, alert | 55 | Reuse |
| F11 Achievements | data lists | 50 | New counters |
| F12 Auto-player | sandbox bot only | 0 | Not planned |
| F13 Campaign length and months | none | 5 | Calendar |

Counts: mechanics 25 + AI 18 + features 13 = 56 rows. At 80 or more: 1 of 56 (2%): M23 pause.

## 9. To build (everything under 80)

### Code
1. Turn-based tactical layer: grid, TU, move costs, kneel and turn, shot percentages, reaction fire, line of sight, morale, wounds: lifts M8-M16, M25, A14, A18 and every alien A1-A12 (each needs turn AI).
2. Isometric camera and a cursor-driven unit select: M8, F7.
3. Strategic layer: globe screen, clock, funding, bases, hiring, research, manufacture, selling, interception: M1-M7, F4, F8, F13, A15, A17.
4. Alien special rules: psionics, infection, explosion on death, capture alive: M18, M21, A5, A9, A10, A12.
5. Difficulty table and scoring: M20, M24.
6. Map builder from blocks, UFO interiors, base and final map: F1, F2, F5, F6.
7. Turn state saving: M22.

### Model / art
- Eighteen aliens' tints and small changes (all models exist but need retints).
- Isometric tile art for UFO, base, farm, city.
- Soldier clips: stand, walk, kneel, shoot, die.
- picture wanted: a battle screen mock with grid, unit bars, TU readout at 276 x 191; a globe screen mock.

## 10. Not verified

- Looked up: Wikipedia (release 1994, start date, 16 nations, geoscape and battlescape basics, final mission, defeat conditions); UFOpaedia pages Alien Stats (all alien rows), Time Units (move, turn, kneel, reload costs, recruit TU 50-60), Morale (all morale numbers), Difficulty Levels (the table), Base Facilities (build days), Terror Mission (civilian and alien counts, mission kinds), Hiring/firing (cost $40,000 and 250 cap via search summary); a search summary of the official manual (8 bases) and a fan guide (6 x 6 grid); search summary of snap and aimed costs for two weapons.
- Pages that did not load (404): UFOpaedia Aliens, Missions, Soldier Stats pages.
- Still from memory: starting funds, UFO sizes and how many, research tree, soldier stat ranges beyond TU, weapon list stats, reaction formula, psi formulas, map block sizes, run length, alien behaviours and attacks (marked), alien special abilities, ranks.
- Flag for the owner: the infecting terror unit that makes more of itself is a signature of the original; kept mechanics, new look and name.
- Scores from WHAT_WE_HAVE only.
