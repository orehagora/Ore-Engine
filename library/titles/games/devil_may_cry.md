# Breakdown: Devil May Cry (2001, single player; the first game only)

Facts looked up: Wikipedia (Devil May Cry article), a Baidu encyclopedia page, a GameRant weapons article, and web-search summaries of a fan wiki's enemy list and of a weapons wiki. Fandom, Neoseeker and Namu were refused or not read. Anything unchecked says "(memory)". Our own facts come from `WHAT_WE_HAVE.md`.

Edition: the 2001 game only. Not in it and not to be added: the sequels' Royal Guard, Swordmaster, Gunslinger and Trickster styles, a Devil Trigger with weapon swaps, Dante's brother as a playable hero, Trish as a companion.

## 1. Core idea

A third-person stylish action game. You fight groups of demons in closed rooms inside a haunted island castle, linking sword swings, gun shots, jumps and dodges into long combos that raise a style rating. Between fights you walk, solve small key-and-door puzzles, and spend red orbs on moves and healing items. Each mission is graded D to S on time, orbs, style, items used and damage. Take away the flashy combo rating, the sword-plus-guns mix, or the closed-arena fights and it stops being this game.

## 2. Mechanics

Numbers are the original's as checked in section 10.

| # | Mechanic | How it works |
|---|---|---|
| M1 | Third-person dynamic camera | A camera that follows from behind and changes angle by room; the player does not turn it (memory). |
| M2 | Walk and run | Stick walks and runs at once; one speed set; no sprint button. |
| M3 | Jump and double jump | One jump, a second in the air; walls are used for a kick-off (memory). |
| M4 | Dodge/evade | A roll or side-step to avoid blows; no stamina. |
| M5 | Sword combo | Repeat the melee button for a 3-hit string, then a finisher; each sword has a different speed and move set. |
| M6 | Launcher and air combo | An up-swing lifts an enemy; keep hitting it in the air; guns keep it floating. |
| M7 | Guns | Two pistols with unlimited rounds, rapid fire with little damage; a shotgun (slow, spread, close range); a grenade launcher (splash damage); an underwater needle gun (burst of six). Guns are used on the move and while a sword hits. |
| M8 | Devil arms | A sword (starts as the first), a lightning sword, a fire gauntlet, a true-form final sword, plus a bouncing-bolt launcher that burns the Devil Trigger gauge as ammo. Weapons switch at once. |
| M9 | Devil Trigger | A gauge filled by hitting and taunting; when used, Dante changes form: stronger, tougher, slowly heals, and weapons gain special moves (the lightning sword lets him fly). |
| M10 | Style rating | Five levels (dull, cool, bravo, absolute, stylish); rises with variety; repeating one move stops it rising; a hit taken resets it to the bottom; taunts near enemies help. |
| M11 | Mission grade | Each mission scored D, C, B, A, S by time, orbs, style, items and damage. |
| M12 | Red orbs | Currency from enemies, smashed objects and secrets; buy items and unlock moves at statues; a sealed door can ask for orbs (45 and 200 in two examples). |
| M13 | Vitality and magic | A health bar with blue-orb fragments that extend it; a magic (Devil Trigger) bar extended by orbs. |
| M14 | Healing items | Small, medium and large health pickups (kinds, memory), a rare full-heal kind, and a revive item that is used on death. |
| M15 | Continue rules | Die: pay or use a revive, otherwise restart from the last yellow-orb save room. |
| M16 | Yellow orbs and save points | A yellow orb gives a revive; saving is at statues (memory). |
| M17 | Key items and locks | Find a key or emblem, carry it, and open a door; occasional pushing blocks and switches. |
| M18 | Closed arenas | A fight trap: doors seal until all enemies are dead (kind of "room"). |
| M19 | Secret missions | Optional hidden challenges (12) in side areas, giving a health fragment when complete; each has a rule: kill all, beat a time, stay unhurt, fight with only one move (memory on exact rules). |
| M20 | Boss fights | A set of fights with named giants; attack patterns, a weak point, and a second phase; each boss may return once (memory). |
| M21 | Difficulty modes | Normal, Easy (offered after a fail, memory), Hard unlocked after a clear; the hardest mode after that. |
| M22 | Underwater and swimming-like sections | A needle gun is used while diving (memory on exact time). |
| M23 | Platform hazards | Falling off ledges, spikes, and fire; light puzzle platforming. |
| M24 | Taunt | A button that adds style and boosts the Devil Trigger gauge. |
| M25 | Camera-locked auto-aim | Guns aim at the nearest enemy the player faces; no free aim (memory). |
| M26 | Cutscenes | Rendered and engine scenes between missions. |
| M27 | Statues and shops | A statue where red orbs buy items and moves; always at a save location. |
| M28 | Smashable props | Candles, crates and statues that burst and give orbs. |

## 3. Themes and features

- A haunted island fortress with a demon king. Gothic, stylish, dark-humour hero, a rival brother.
- Rooms with trap fights, bridges, towers, a clock tower, a sea cave, a lava passage, a hall of statues.
- Rewards for style, not only survival.
- Hard modes change enemy mix (more or tougher demons).
- Tone: cool, over the top, with heavy rock music (not copied).

## 4. Level layout and count

- **Count**: 23 main missions and 12 secret missions (Baidu; GameRant/Wikipedia do not give the total, so treat 23 as likely).
- **Style**: a single big castle explored through linked rooms; rooms are small to medium; each has 1-3 doors and often a locked one; fights happen in set rooms or open halls.
- **Order**: a linear story with backtracking inside one connected place; later missions revisit early rooms, with new enemies and doors.
- **Gates**: keys, emblem pieces and red-orb locked doors; a few are moves-gated (needs a double jump).
- **Pacing**: tutorial fight, then a boss, then a weapon pickup, then a new fight kind every 2-3 missions; a boss about every 3-4 missions.
- **Run length**: about 8-10 hours (memory).
- Never copied: a specific room plan, boss room, puzzle chain.

## 5. Everything with AI

Health class: light = 1-3 hits, medium = 4-8, heavy = 9-20, boss = long bar. All replacements are new creatures; the original's demons and bosses become different things.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Puppet-like jointed dolls (marionettes), some with blades | Walk at you, stab or spin; flinch easily; groups of 3-6 in arenas; light health. | **Rattlepuppet** [`mushroom_walker`]: a toadstool that walks with a stubby club. |
| E2 | Hooded reapers with a scythe (scissors/scythe types) | Float in, swing a big arc, teleport short hops; medium health. | **Hushveil** [`wraith`]. |
| E3 | Shadow cats (lunging black beasts) | Pounce from a crouch; dodge sideways; shrink to attack; light-medium health; come in groups. | **Dustpincer** [`scorpion`]: low flat armoured scorpion that lunges. |
| E4 | Frost beasts (cold wolf-like) | Charge, bite, and breathe a freezing spray; medium health; ice is slow. | **Brittle crab** [`crab`] recoloured blue-white. |
| E5 | Wall-crawling blade lizards | Climb, drop, cut; fast; medium health. | **Rafter spider** [`spider`]. |
| E6 | Flying fly-like pests | Hover and dive in packs; light health. | **Kindle wisp** [`fire_sprite`]. |
| E7 | Bat demons | Flap and bite; light health. | [`bat`]. |
| E8 | Phantom spiders (small and large) | Small runs and bites; large spits fire. | [`spider`] and [`spider_queen`]. |
| E9 | One-eyed centipede and other larger crawlers | Long body; slow charge; medium-heavy health. | **Cycloop worm** [`sand_worm`]. |
| E10 | Slime-like blobs that engulf | Rise from the floor; slow; medium health. | [`slime`]. |
| E11 | Ghosts and tall spirits | Float through; touch hits. | [`ghost`]. |
| E12 | Bone dragons and skeleton-like beasts | Medium-heavy; bite and tail swing. | [`wyrm`]. |
| E13 | Underwater creatures | Swim fast; touch damage. | [`jellyfish`] and [`fish`]. |
| E14 | Boss: giant fire spider | Heavy health, ground and wall attacks, fire spit, a weak spot on the back; one fight and a rematch (memory). | **Slagback** [`stone_golem`] with lava veins. |
| E15 | Boss: dark knight rival | Sword combos, a gun, a lunge, teleport steps; appears twice (memory). | New model **Cinderknight**: a black-and-bronze armoured statue with a glowing chest slot. |
| E16 | Boss: thunder bird | Flies, dives, throws bolts, electric floor; weak when it lands; returns for a rematch. | **Stormeye** [`floating_eye`] scaled up. |
| E17 | Boss: lava slime monster | Huge, rises from a pit, rockets and slams; weak spots with pipes; second phase. | **Magma pudding** [`slime`] scaled with a glowing core. |
| E18 | Final boss giant | Large form, fire waves, summons; hits like a slam; Devil Trigger needed. | [`dragon_red`] recoloured grey and scaled. |
| E19 | Friendly characters | Cutscene only. | n/a |
| E20 | Other players | None. | n/a |

Patterns covered: lunge, charge, slash arc, teleport, wall-crawl, fly pack, spit, breath cone, engulf, boss weak spot, second phase, swim, ambush from floor.

## 6. Goals and achievements

Win: clear all missions and the final boss. Lose: health at 0 and no revive.

Achievement kinds (our words):
1. Reach the top style level in a fight.
2. Clear a room without being hit.
3. Beat a boss without a healing item.
4. Score the top grade on a mission.
5. Clear a mission under a time.
6. Finish a combo of 20 hits.
7. Launch an enemy and keep it airborne for 5 hits.
8. Use all weapons in one fight.
9. Complete one secret challenge.
10. Complete all secret challenges.
11. Use the Devil Trigger form 10 times.
12. Collect 10 red orbs in a single smash.
13. Beat the game on the hardest unlock.
14. Beat the game without buying healing.
15. Earn 5000 orbs total.
16. Unlock every move.
17. Complete the underwater section unhurt.
18. Taunt 20 times.
19. Win with only the pistols in one room.
20. Retry a fight after a revive and win it.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Hero name, brother, mother, villain, the island castle | New names in the new record text |
| Weapon names (swords, gauntlet, guns) | New names; kinds stay: sword, gauntlet, pistols, shotgun, grenade launcher |
| Enemy and boss names | Section 5 replacements |
| Rooms and puzzle chain | New rooms from the level editor; counts and style only |
| Style-rating level names | Our own words for five levels |
| Music and voice | New |

Not-allowed list: no copy of the castle plan, no hero or villain names, no coat-and-hair look of the hero (new character), no real brand, no licensed rock music.

## 8. Match against what we already have

Base: neither base fits well. Combat, health and creatures live in the **block sandbox** (first person); the **walking sim** has the third-person camera and fixed levels but no combat. A third-person block sandbox with hand-built block rooms would be the route; scores below say how close each piece is inside the sandbox and cap camera pieces at 50.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | Walking sim follow camera | 50 | Move to the sandbox |
| M2 Walk and run | Mover | 80 | Speeds only |
| M3 Jump and double jump | Jump 1.25 m | 40 | Add a second jump |
| M4 Dodge | None | 5 | Roll with invulnerable timer |
| M5 Sword combo | `attack` one swing | 35 | Combo chain with timing |
| M6 Launcher and air combo | Knock back only | 5 | Lift state on creatures |
| M7 Guns | Bow | 25 | Pistol rapid fire, auto-aim |
| M8 Devil arms | Items with `dmg` | 40 | Weapon move sets |
| M9 Devil Trigger | None | 0 | A gauge and a form state |
| M10 Style rating | None | 0 | Hit tracker, five levels |
| M11 Mission grade | Achievements | 5 | End-of-mission screen |
| M12 Red orbs | Xp orbs, drops | 55 | New currency and shop |
| M13 Vitality and magic | Health, hunger bars | 60 | Add magic bar |
| M14 Healing items | Food | 60 | Health pickups |
| M15 Continue rules | Death bundle and wake | 40 | Revive item, game over |
| M16 Save points | Auto save | 40 | Statue saves |
| M17 Key items and locks | `opens` item | 30 | Doors with keys |
| M18 Closed arenas | None | 5 | Sealed room trigger |
| M19 Secret missions | None | 5 | Separate small levels with rules |
| M20 Boss fights | Dragon, boss bar | 35 | Phases, weak spots |
| M21 Difficulty modes | None | 5 | A record number scaling |
| M22 Underwater section | Flowing water only | 10 | Depth |
| M23 Platform hazards | Fall damage | 50 | Add spikes |
| M24 Taunt | None | 0 | Button and gauge fill |
| M25 Auto-aim | `Mobs::pick` | 40 | Nearest-enemy lock |
| M26 Cutscenes | None | 0 | Scripted shots |
| M27 Statues and shops | Trade list | 40 | Shop screen |
| M28 Smashable props | Block breaking | 60 | Orbs from props |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Puppets | `zombie` hostile | 75 | Tune |
| E2 Reapers | `tallerman` teleport | 50 | Teleport + arc |
| E3 Shadow cats | `wolf` | 70 | Pounce attack |
| E4 Frost beasts | `wolf` | 55 | Breath cone |
| E5 Blade lizards | `giant_beetle` climber | 75 | Drop attack |
| E6 Fly pests | None flyers | 15 | Flyer packs |
| E7 Bats | None flyers | 15 | |
| E8 Phantom spiders | `giant_beetle` | 60 | Spit |
| E9 Crawlers | Hostile | 55 | Charge |
| E10 Blobs | `slime` | 80 | Data change |
| E11 Ghosts | None | 15 | Pass walls |
| E12 Bone dragons | Hostile | 50 | Tail swing |
| E13 Underwater creatures | None | 5 | Swim AI |
| E14 Fire spider boss | Boss code unused | 35 | Weak spot |
| E15 Dark knight rival | Hostile, attacks | 30 | Combos |
| E16 Thunder bird | Dragon | 40 | Dive, ground bolts |
| E17 Lava monster | Hostile | 25 | Phases |
| E18 Final giant | Dragon | 30 | |
| E19 Friendly characters | None | 0 | |
| E20 Other players | n/a | 100 | None needed |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Castle of linked rooms | Level editor, block mode | 30 | Hand-build |
| F2 23 chained missions | `next` chain | 30 | Records |
| F3 Backtracking | None | 5 | |
| F4 Key and orb gates | Gateways (sandbox) | 30 | Door state |
| F5 Gothic look | PS1 renderer | 60 | Props exist |
| F6 Music | Two loops | 20 | New tracks |
| F7 Auto-player | Bot | 10 | Needs combo play |

Counts: mechanics 28, AI 20, features 7 = 55. At 80 or more: M2, E10, E20 (3) = 3 of 55 (5%). E20 is 100 only as nothing is needed.

## 9. To build (everything under 80)

Code:
1. **Third-person combat in the sandbox**: orbit-free chase camera, auto-aim lock, dodge roll with invulnerable frames (M1, M4, M25; unblocks everything else).
2. **Combo system**: chain timing, launcher and air juggle, guns while swinging, taunt (M5, M6, M7, M24; lifts 5 rows).
3. **Style rating, Devil Trigger gauge, mission grade** (M9, M10, M11).
4. **Closed arenas and boss phases** (M18, M20, E14-E18).
5. **Flyers and teleport reapers** (E2, E6, E7, E11, E13).
6. **Shop and statues, red-orb currency, revive item** (M12, M15, M16, M27).
7. **Key doors and secret levels** (M17, M19, F4).
8. Difficulty scalar (M21).

Model / art:
- **Cinderknight** and a gothic prop set (arches, candles, statues): new.
- picture wanted: the HUD (health, magic, style letter, orb counter).

## 10. Not verified

- Looked up: gameplay summary and the five style levels, the grading letters, Devil Trigger, secret missions and orbs (Wikipedia, Baidu); mission count 23 and 12 secret missions (Baidu); first-game weapons and weapon behaviours (GameRant, search summary of a weapons wiki); enemy roster names (search summary of a fan wiki; the page itself was not read).
- Fandom, Namu and Neoseeker were refused; I wrongly did not need them for facts but could not read them.
- From memory: camera detail, jump and wall kick, the healing item sizes, continue rules, secret mission rules, the enemy behaviours and health in section 5, boss phase details, run length, Easy mode offer.
- The first game's hero is a half-human, half-demon swordsman; the boss duo and final fight details are trademark-like and flagged for the owner.
- Our code: not opened; scores rely on `WHAT_WE_HAVE.md`.
