# Breakdown: Dishonored (2012, single-player campaign)

Looked up 28 Nov 2026 on Wikipedia (the game page: gameplay, development) and web-search summaries (chaos, rune and charm counts, tallboys, weepers). Fandom, Giant Bomb, StrategyWiki and the Prima guide refuse automated reads. Anything marked (memory) is listed in section 10.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`. Edition: the 2012 original only; the two story add-ons and the sequels (clockwork soldiers, new powers, bone-charm crafting) are not used.

## 1. Core idea

A first-person stealth-action game about killing or sparing a list of targets in a plague-ridden, industrial city. You choose between sneaking (silent takedowns, hiding bodies, staying out of light) and fighting (sword, pistol, crossbow, grenades), and mix in supernatural powers that cost mana. A hidden chaos tally judges how violent you were and changes the city, the enemy mix and the ending. What cannot be removed: stealth with visible alertness states, sword plus power in two hands, a violence tally that shapes the world, and non-lethal options for every target.

## 2. Mechanics

### Camera and view
- **M1 First person**: sword (or gun) in the right hand, power in the left (memory).
- **M2 HUD**: health bar and mana bar, a lit tell of an enemy's alert state, a compass or objective marker (memory for layout).
- **M3 Lean and keyhole**: lean around cover and look through keyholes (Wikipedia).

### Movement
- **M4 Walk, run, crouch, jump** (memory); climb ledges (memory).
- **M5 Blink**: a short teleport to a point you aim at (Wikipedia names the power; range memory).

### Combat
- **M6 Sword**: a melee blade (Wikipedia); block and parry (memory).
- **M7 Ranged gear**: pistols, crossbow with kinds of bolt, grenades (Wikipedia: sword, grenades, crossbow, pistols).
- **M8 Silent takedown**: subdue or kill from behind without noise (Wikipedia: subdue from behind).
- **M9 Body hiding**: drag and hide bodies (Wikipedia).
- **M10 Powers**: 6 active (Wikipedia list: dark vision, blink, possession, devouring swarm, bend time, wind blast; shadow kill is listed separately by the same article, so the count is unsure) and 4 passive (Wikipedia).
- **M11 Mana**: powers cost it; it partly regenerates; potions refill (Wikipedia).
- **M12 Power upgrades**: each power can be upgraded with runes (Wikipedia).
- **M13 Runes and bone charms**: runes buy powers; 40 charms give perks, 3 active charm slots rising to 6 (Wikipedia); 39 runes in one run at most (search summary).
- **M14 Coins and gear upgrades**: coins buy weapon and gadget upgrades (Wikipedia).
- **M15 Health potions**: restore health; regeneration only on the easiest setting (Wikipedia).
- **M16 Heart device**: shows runes and charms nearby (search summary: it detects them).

### Stealth and world rules
- **M17 Vision and light**: seen by cone and by light; hiding behind objects and in shadow (Wikipedia).
- **M18 Alert states**: guards go through several levels and call allies (Wikipedia).
- **M19 Chaos**: a hidden tally of kills, friendly fire and violence, not good-or-evil; shifts dialogue, rat and plague presence, story events and the ending (Wikipedia; search summary).
- **M20 Two endings**: set by chaos and by who lived (Wikipedia).
- **M21 Four difficulty levels**: change potion strength, enemy awareness, damage and reaction (Wikipedia).
- **M22 Save**: any time except in combat, plus checkpoints (Wikipedia).
- **M23 Missions with several routes**: each target can be killed or dealt with without killing (memory), each map has 3-5 routes (memory).
- **M24 Collectibles**: runes, charms, art pieces, audio recordings and books (memory).
- **M25 Hub between missions**: a safe base where you talk, shop and listen (memory).
- **M26 Plague**: rats and infected citizens grow as chaos grows (Wikipedia).

## 3. Themes and features

- A grim whaling-and-steam city under plague, a martial-law government, rats and fog.
- Tone: revenge, moral ambiguity, an eerie otherworld patron.
- Modes: single-player story.

## 4. Level layout and count

- **F1 Missions**: about 9 (memory; Wikipedia gave no count).
- **F2 Mission rule**: one large vertical district per mission with a main target, streets, rooftops, interiors, sewers, and a sealed objective building (memory).
- **F3 Vertical routes**: every area must have a high route, a low route and an indoor route (memory), with blink-ready ledges.
- **F4 Order**: fixed; a hub visit between missions.
- **F5 Gates**: locked doors open by key, safe code, power or a route (memory); powers open shortcuts.
- **F6 Pacing**: arrive quiet, reach target, exit; alternating busy streets and quiet interiors (memory).
- **F7 Run length**: about 10-15 hours (memory).

picture wanted: a cross-section sketch of one mission district showing roof, street, interior and sewer routes.

## 5. Everything with AI

Health and damage numbers were not found (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | City watch guards | Patrol, sight cone and light, alert stages, call allies (Wikipedia); sword or pistol | **Bone gunman** [`skeleton_warrior`], **lamp-bearer** [`haunted_armour`] |
| E2 | Elite officers | Tougher, better blocking sword users (memory) | **Pale rider** [`knight_enemy`] |
| E3 | Armoured stilt officers (tallboys) | Armoured on mechanical legs, patrol set areas, high health, ranged arrow shots (Wikipedia; search summary: patrol areas) | **Stilt walker** [`wraith`] re-coloured, or new model: tall armoured walker |
| E4 | Plague citizens (weepers) | Infected, wander, attack up close, slow; more with high chaos (Wikipedia; search summary) | **Sunk shambler** [`wrapped_shambler`] |
| E5 | Rats | Swarm near corpses, gnaw living things; more with chaos (Wikipedia: rats and chaos) | **Rat** [`rat`] |
| E6 | Rival assassins | Fast, teleporting, blade fighters, hard to stun (Wikipedia mentions assassins; powers memory) | **Flicker wisp** [`fire_sprite`] with teleport on hit |
| E7 | Hounds (dogs, in some missions) | Sniff and bite, notice sound (memory; not in the Wikipedia text) | **Kiln hound** [`shadow_hound`] |
| E8 | Alarm devices (wall lights, walls of light) | Kill on touch; hackable or bypassed (memory) | **Wall gun** [`turret`] and a fence prop |
| E9 | Target bosses | Eight fixed targets with their own guards (memory) | **Hulk captain** [`stone_golem`], new faces from hero bodies |
| E10 | Civilians and nobles | Wander, flee, call the watch (memory) | **Villager** [`h_farmer`], [`s_gent`] |
| E11 | Fish and sea life (underwater swarm) | Devour on possession of a swarm (power) | **Rat** swarm |
| E12 | Allies at the hub | Give missions and supply (memory) | **Villager** [`s_wizard`] |
| E13 | Patron spirit | Gives powers; no combat (memory) | Voice-only |
| E14 | Player | Silent, masked assassin | our player body |

## 6. Goals and achievements

- **Goal**: kill or spare the list of targets and reach the final mission; ending set by chaos and fates (Wikipedia).
- **Lose**: health zero; reload.

Achievement kinds (our words):
1. Finish the game.
2. Finish at low chaos.
3. Finish at high chaos.
4. Finish without being seen.
5. Finish without killing.
6. Complete a mission on each difficulty.
7. Use every power.
8. Get all runes.
9. Get all charms.
10. Possess a target kind.
11. Kill a patrol with a trap.
12. Finish with no powers.
13. Fully upgrade a power.
14. Fill all charm slots.
15. Hide every body in a mission.
16. Spare every target.
17. Kill several guards with one blast.
18. Use a bend-time slow kill chain.
19. Open a safe without a key.
20. Find every audio recording.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, city, characters, targets, patron, voice | New names and city |
| Power names and looks; bone charm names | Our own set, similar roles, plain names |
| Specific missions and districts | Our own, from section 4 rules |
| Creature designs: tall officers, plague citizens, watchers | Section 5 stand-ins |
| Mask and uniform design, music, art | Ours |
| The hub scenes and story | Ours |

Not allowed: no copy of a mission, map, character, power name, mask, plot or soundtrack.

## 8. Match against what we already have

Base it would run on: the **block sandbox** for first person, combat, health and creatures. It lacks stealth cones, powers, mana, guns and any fixed multi-route level (walking sim has no combat).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | eye 1.6 m, hand | 70 | Two-hand HUD |
| M2 HUD | hearts, hunger bar | 40 | Mana bar |
| M3 Lean and keyhole | none | 0 | New |
| M4 Movement | jump, no crouch | 50 | Crouch, climb |
| M5 Blink | teleport (creature) | 35 | Player teleport |
| M6 Sword | melee 4-7 dmg | 70 | Parry is new |
| M7 Ranged gear | bow | 45 | Pistol, grenade |
| M8 Silent takedown | none | 10 | New |
| M9 Hide bodies | none | 5 | New |
| M10 Powers | none | 10 | Powers system |
| M11 Mana | hunger bar | 25 | Mana |
| M12 Power upgrades | none | 5 | New |
| M13 Runes and charms | experience | 15 | Charm slots |
| M14 Coins and upgrades | repair, trade | 25 | Currency |
| M15 Potions | food heals | 60 | Potion item |
| M16 Heart device | compass | 15 | Pickup finder |
| M17 Vision and light | light level 0-15 | 35 | Sight cone |
| M18 Alert states | neutral, hostile 20 s | 30 | Alert levels |
| M19 Chaos | kill stats | 25 | Tally |
| M20 Two endings | none | 5 | Flags |
| M21 Difficulty | none | 10 | Multipliers |
| M22 Save | sandbox save | 70 | No-combat rule |
| M23 Multi-route missions | none | 10 | Level data |
| M24 Collectibles | none | 10 | Pickups |
| M25 Hub | bed, home | 20 | Safe level |
| M26 Plague by chaos | spawn pools | 40 | Chaos-spawn link |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Guards | ranged and hostile | 45 | Sight and alert |
| E2 Elites | hostile data | 55 | Parry |
| E3 Stilt officers | hostile, high health | 50 | New model |
| E4 Plague citizens | `zombie` | 75 | Data |
| E5 Rats | `rat` model, hostile data | 80 | Data |
| E6 Assassins | teleport `when` hit | 70 | Data |
| E7 Hounds | `shadow_hound` | 80 | Data |
| E8 Light walls | hazard block | 25 | Trigger beam |
| E9 Targets | boss code | 25 | Data |
| E10 Civilians | villager | 55 | Flee and call |
| E11 Swarm | none | 5 | New |
| E12 Hub allies | villager trade | 40 | NPC |
| E13 Patron | none | 5 | Voice |
| E14 Player | player actor | 70 | Our body |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Nine missions | `next` chain | 30 | Level set |
| F2 Mission district | fixed level of boxes | 25 | Authoring |
| F3 Vertical routes | none | 10 | Level design |
| F4 Fixed order | `next` chain | 55 | Chain |
| F5 Gates | gateways need items | 40 | Reuse |
| F6 Pacing | none | 10 | Design |
| F7 Run length | minutes per game | 5 | More content |

Counts: mechanics 26 + ai things 14 + features and layout 7 = 47 rows. At 80 or more: 2 of 47 (4%). Mechanics 0/26, AI things 2/14 (E5, E7), features 0/7.

## 9. To build (everything under 80)

Code
1. Stealth: sight cones, light and shadow, alert states and ally calls (M17, M18, E1, E2, E10).
2. Silent takedown, body hiding and leaning (M8, M9, M3).
3. Powers system with mana, upgrades and charm slots (M10-M13, M5, E6, E11).
4. Chaos tally driving spawns and endings (M19, M20, M26).
5. Fixed multi-route mission levels with keys and gates (F1-F5, M23).
6. Ranged gear and parry (M7, M6); crouch and climb (M4).
7. Light-wall hazards, currency and hub (E8, M14, M25).

Model / art
- Stilt walker officer (E3), light-wall prop (E8), mask and uniform prop set.
- picture wanted: a mana bar and alert-state indicator for the HUD.

## 10. Not verified

- Looked up: Wikipedia Dishonored (powers listed, mana, weapons, stealth, alert states, chaos, enemies kinds, 4 difficulty levels, saving rule, 40 charms and 3 to 6 active slots, 2 endings); web-search summaries (39 runes, weepers rising with chaos, tallboys patrol areas).
- Still from memory: mission count 9 and run length, route counts, health and damage numbers, hound enemies (not found on the Wikipedia page), assassin behaviour, civilians, hub, HUD, blink range, coins, collectibles, power count (listed 6 active plus shadow kill, count unsure).
- Edition: only the 2012 game; E11 swarm and E6 assassin details might owe something to the add-ons.
- Read in our project: only `WHAT_WE_HAVE.md`.
- For the owner to decide: the chaos system is the signature; mechanic kept, names and looks changed.
