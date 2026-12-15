# Breakdown: BioShock (2007, single-player campaign)

Looked up 28 Nov 2026 on Wikipedia (the game page gameplay section; the Big Daddy page; the series characters page) and web-search summaries (ADAM payouts, splicer kinds, tonic groups, Vita-Chambers, ammo types). Fandom, Giant Bomb, StrategyWiki and the Prima guide refuse automated reads or came back as summaries only. Anything marked (memory) is listed in section 10.
Our side comes only from `library/titles/WHAT_WE_HAVE.md`. Edition: the 2007 original only; the sequel's brute splicer and its drill-diver hunter are not used.

## 1. Core idea

A first-person shooter set in a ruined underwater city: you carry guns in one hand and magical gene powers (plasmids) in the other, fight mutated citizens, and hack the city's own machines (cameras, turrets, bots, vending machines) to fight for you. Armoured guardians walk beside small gatherers; you must beat the guardian to reach the child, and then choose between saving her (less reward) and harvesting her (more reward, a darker ending). Death costs almost nothing because a revive chamber stands nearby. What cannot be removed: gun plus power in two hands, the hack-the-environment layer, the guardian-and-gatherer pair, the harvest-or-rescue choice, and the revive-at-a-chamber rule.

## 2. Mechanics

### Camera and view
- **M1 First person**: eye-level camera, weapon in right hand and plasmid hand on the left (Wikipedia: guns and powers together; hand layout memory).
- **M2 HUD**: health bar, EVE (mana) bar, ammo count, current weapon and plasmid icons, a compass arrow to the next goal (memory).
- **M3 Research camera**: a camera item; photographing enemies builds knowledge on that kind and grants bonuses against it (Wikipedia).

### Movement
- **M4 Walk, run, jump, crouch** (memory); some underwater crossing is by short tunnels, not swimming (memory).
- **M5 Fall damage and water damage**: memory; electricity through water is lethal (memory).

### Combat
- **M6 Melee wrench**: a starting melee tool (Wikipedia).
- **M7 Firearms**: a pistol, machine gun, shotgun, chemical thrower, crossbow and grenade launcher (memory; Wikipedia says firearms and a wrench only).
- **M8 Ammo variants**: each gun has several ammo types suited to different targets, such as armour-piercing rounds and electric buckshot (Wikipedia; search summary).
- **M9 Weapon upgrade stations**: better range, less recoil and other boosts (Wikipedia).
- **M10 Plasmids**: magic-like powers such as fire and electric attacks, powered by EVE; some also open puzzles, like melting ice or tripping an electric lock (Wikipedia). Named kinds in the first game, not looked up: electric bolt, fire burst, telekinesis, ice, swarm of insects, enrage, sonic boom and others (memory).
- **M11 EVE and hypos**: EVE restores from hypo syringes or certain food and drink (Wikipedia).
- **M12 Tonics**: passive upgrades that boost traits such as strength, EVE efficiency and damage resistance; three groups: combat, engineering, physical (Wikipedia; search summary). Only a limited number of plasmids and tonics can be active; swap them at gene banks (Wikipedia; search summary; slot counts memory).
- **M13 Combining powers with tactics**: lure enemies into traps, set them against each other, or sneak past security and turrets (Wikipedia).
- **M14 Health items**: food and medical packs restore health (Wikipedia).
- **M15 Revive chambers**: on death you wake at a nearby chamber at half health (Wikipedia: "half health" from the page's earlier summary; search summary: at no cost); enemies stay hurt; a later patch lets you switch them off (Wikipedia).
- **M16 Hacking**: a pipe-connecting minigame with a time limit; failure costs health and can sound alarms (Wikipedia); you can hack vending machines for lower prices, and safes, doors, cameras, turrets and bots (memory for the list).
- **M17 Security cameras, turrets, bots**: cameras raise an alarm that brings bots; turrets shoot; you can hack all three to turn them to your side (memory).
- **M18 Crafting**: combine found items into ammo, traps, hacking devices and some tonics (search summary).

### World and rules
- **M19 Vending machines and money**: they sell ammo, health, EVE and other items; hacking lowers prices (Wikipedia). Money is picked up and spent (memory).
- **M20 Harvest-or-rescue**: harvesting a child gives 160 ADAM; rescuing gives 80, plus later gifts from the rescuer (search summary: 160 and 80; one critic: rescuing costs only 10% of the possible reward on Wikipedia). Adopted gatherer collects 40 per corpse, 60 with an upgrade (search summary).
- **M21 ADAM is the currency** for new plasmids and tonics (Wikipedia).
- **M22 Two endings**: depend on whether any child was harvested or all were rescued (Wikipedia).
- **M23 Difficulty**: easy to hardest; a hardest-setting achievement (Wikipedia); the first game had no checkpoints besides the chambers.
- **M24 Audio diary tapes**: recorded voices tell the story (memory).
- **M25 Level structure**: a set of connected district-levels joined by a transit tube (memory; count not confirmed, about 13 areas in memory).
- **M26 Backtracking**: you may return to earlier districts; most items respawn as you restock (memory).
- **M27 Saving**: any time, with checkpoint saves on entering areas (memory).

## 3. Themes and features

- A collapsed utopian underwater city, art-deco carving, leaks and flooded halls, neon and posters.
- Tone: dread, a moral choice, gradual reveal of a dictatorial founder; strong voice-over.
- Places: a lighthouse arrival, a shopping arcade, a hospital, a farm and garden, a theatre-like arts quarter, a research lab, the founder's tower (memory).
- Modes: single-player only.

## 4. Level layout and count

- **F1 Districts**: about 13 levels (memory, not confirmed).
- **F2 Hub-and-spoke**: most districts hang off a central transit line and can be revisited; each has 1-3 gatherers and 1-2 guardians (memory).
- **F3 Hallway fights**: wide halls with side alcoves for ambush, vents, upper walkways; a hackable turret or camera at most corners (memory).
- **F4 Progression**: a plot-driven order; powers and items from one district unlock the next (memory).
- **F5 Gates**: a locked door or drained passage that needs a plasmid or a hack (Wikipedia: melt ice, trip electric lock).
- **F6 Pacing**: quiet tape-listening between ambushes; a guardian fight at the end of most districts (memory).
- **F7 Run length**: about 10-15 hours (memory).

picture wanted: a section sketch of one hub-and-spoke district with transit stop, two halls, a vent shortcut and a locked vault.

## 5. Everything with AI

Replacements keep behaviour; health and damage numbers were not found (memory where stated).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Brawler mutants (thuggish) | Melee with pipes and wrenches; run straight at you; common; one of five kinds listed (search summary) | **Hollow brawler** [`zombie`] |
| E2 | Gunner mutants (leadhead) | Use firearms from range and take cover; may be on balconies (search summary; rest memory) | **Bone gunman** [`skeleton_warrior`] |
| E3 | Explosive thrower mutants (nitro) | Throw grenades and explosive bottles; keep range (search summary; rest memory) | **Pot lobber** [`imp`] |
| E4 | Teleporting mutants (houdini) | Vanish and appear nearby, throw fireballs, flee when hurt (search summary; rest memory) | **Flicker wisp** [`fire_sprite`] with teleport on hit |
| E5 | Climbing mutants (spider) | Run up walls and ceilings, drop on you, hang and leap (search summary; rest memory) | **Wall crawler** [`giant_beetle`] |
| E6 | Armoured guardians (Rosie: rivet gun; Bouncer: heavy drill; plus elite versions) | Passive unless you or another enemy gets near their child or hurt them; then they hunt you until one dies; helmet light colour tells mood (yellow calm, red enraged; green when hypnotised); elite ones in later levels have much more health and damage (Wikipedia; search summary); fights between guardians are rare (Wikipedia) | **Deep guard** [`armoured_ogre`] with a drill arm, **ranged guard** [`mech_walker`] with a rivet launcher |
| E7 | Small gatherers (little sisters) | Walk the level with a guardian; draw ADAM from corpses; can be rescued or harvested once the guardian is dead; she keeps gathering as an adopted gatherer (Wikipedia; search summary) | **Gatherer sprite** [`h_critter`], small |
| E8 | Security cameras | Watch a cone; on sighting you, raise an alarm that calls bots; hackable (memory) | new model: ceiling camera on a swivel |
| E9 | Turrets | Fixed guns that fire on sight; hackable to your side (memory) | **Wall gun** [`turret`] |
| E10 | Security bots | Fly in on alarm, shoot and hover; hackable (memory) | **Sweeper drone** [`security_drone`] |
| E11 | Boss enemies | A named plot boss with weak points in a closed arena; the last one is a transformed founder (memory) | **Hulk captain** [`stone_golem`] ; last boss [`armoured_ogre`] with changed colours |
| E12 | Vending machines and gene banks | Static shops and swap stations (Wikipedia) | **Vending machine** [`vending_machine`] and **bank pedestal** [`treasure_pedestal`] |
| A1 | Radio guide voice | A radio voice that gives orders and hints; later turns out to be false (memory) | **Voice guide**: voice lines only |
| A2 | Doctor ally | A scientist who offers aid in exchange for sparing the children (memory) | **Lab keeper** [`s_gent`] |
| A3 | Player character | Silent survivor (memory) | our player body |

## 6. Goals and achievements

- **Goal**: reach the founder's tower and end the fight; the ending depends on how many children you spared (Wikipedia).
- **Lose**: health zero; you wake at a chamber; if chambers are off, reload a save.

Achievement kinds (our words):
1. Finish each district.
2. Finish on each difficulty.
3. Rescue every child.
4. Harvest every child.
5. Finish without using a chamber.
6. Photograph each enemy kind.
7. Finish with only the wrench.
8. Hack 50 machines.
9. Win hacking with no alarms.
10. Kill 10 enemies with one tonic or power.
11. Kill a guardian with only traps and hacks.
12. Turn a turret or bot on its owners.
13. Max out a gun.
14. Own 10 powers.
15. Find all tapes.
16. Kill an enemy with electricity in water.
17. Craft 10 items.
18. Lure two enemies to fight each other.
19. Finish without buying anything.
20. Beat the final fight.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, studio, the city, the founder, the doctor, the voice guide, all characters | New names and a new place, section 5 stand-ins |
| Plasmids, tonics, EVE and ADAM as names; gene bank, vending machine looks | Generic: powers, gifts, mana, essence |
| Guardian and gatherer designs and names | Section 5 replacements; keep the pair mechanic |
| Splicer kinds and names | Section 5 replacements |
| Weapon names and looks; ammo kind names | Plain: pipe wrench, pistol, scattergun, flame thrower, bolt gun |
| All districts and layouts | Our own, from section 4 rules |
| Tapes, music, voices, art-deco branding | Our own |
| The harvest-or-rescue choice as such | Kept as a rule, our own scene |

Not allowed: no copy of any district, tower, theatre or hospital; no character names; no weapon or power names; no soundtrack; no voice lines.

## 8. Match against what we already have

Base it would run on: the **block sandbox** for first person, health, creatures, bow and loot; the walking sim for a fixed smooth level. Neither has plasmids, hacking, mana, ranged guns, cameras or turrets with alarm.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | eye 1.6 m, hand | 75 | Two-hand HUD |
| M2 HUD bars | hearts, hunger, armour | 40 | Add EVE bar |
| M3 Research camera | none | 0 | New |
| M4 Walk run jump | no sprint | 55 | Add crouch |
| M5 Fall and electric water | fall damage | 35 | Water shock |
| M6 Wrench | melee 0.45 s | 70 | Item |
| M7 Firearms | bow only | 25 | Hitscan guns |
| M8 Ammo variants | arrows only | 15 | Ammo kinds |
| M9 Weapon upgrades | none | 0 | New |
| M10 Plasmids | none | 10 | Powers system |
| M11 EVE and hypos | hunger/food | 25 | Mana |
| M12 Tonics | none | 5 | Passive gifts |
| M13 Lure and trap tactics | none | 10 | Enemy-versus-enemy |
| M14 Health items | food heals | 60 | Packs |
| M15 Revive chambers | death bundle and bed | 35 | Chamber rule |
| M16 Hacking | none | 0 | Minigame |
| M17 Cameras, turrets, bots | ranged creature, `turret` model | 25 | Sight cone and alarm |
| M18 Crafting | 2x2 and 3x3 grid | 55 | Recipes |
| M19 Vending machines | villager trading | 45 | Buy with money |
| M20 Harvest-or-rescue | none | 5 | Choice and outcome |
| M21 Currency | experience | 25 | ADAM-like points |
| M22 Two endings | none | 5 | Flags |
| M23 Difficulty | none | 10 | Multipliers |
| M24 Tapes | none | 10 | Voice item |
| M25 Level structure | `next` chain | 30 | Records |
| M26 Backtracking | none | 20 | Level chain |
| M27 Saving | sandbox save | 70 | Checkpoints |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Brawlers | hostile `zombie` 16/4 | 70 | Data |
| E2 Gunners | ranged creature | 55 | Cover |
| E3 Lobbers | area attack | 40 | Lob |
| E4 Teleporters | teleport `when` hit | 80 | Data, fire thrown |
| E5 Wall crawlers | `climb` giant_beetle | 80 | Ceiling drop is new |
| E6 Guardians | neutral until hit, 20 s anger | 60 | Pair link |
| E7 Gatherers | villager, pet | 20 | New |
| E8 Cameras | none | 5 | New |
| E9 Turrets | ranged static | 55 | Hack |
| E10 Bots | none | 10 | Flyer |
| E11 Bosses | boss code | 25 | Data |
| E12 Shops and banks | trade list | 40 | Station |
| A1 Radio voice | none | 5 | Voice |
| A2 Doctor | villager | 25 | NPC |
| A3 Player | player actor | 70 | Our body |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 13 districts | `next` chain | 30 | Level set |
| F2 Hub and spoke | none | 15 | Level data |
| F3 Hall fights | fixed level | 30 | Design |
| F4 Progression | none | 15 | Gate flags |
| F5 Ability-gated doors | gateways need items | 40 | Reuse |
| F6 Pacing | none | 10 | Design |
| F7 Run length | minutes per game | 5 | More content |

Counts: mechanics 27 + ai things 15 + features and layout 7 = 49 rows. At 80 or more: 2 of 49 (4%). Mechanics 0/27, AI things 2/15, features 0/7.

## 9. To build (everything under 80)

Code (ordered by how much of the game each unblocks):
1. **Powers and mana**: M10-M13, M11 (about 4 rows): a power slot, EVE-like bar, a handful of data-driven powers.
2. **Ranged weapons and ammo kinds**: M7, M8, M9.
3. **Hacking and machine allies**: M16, M17, E8-E10 (cameras, alarms, flying bots, hackable turrets).
4. **Guardian-and-gatherer pair and the choice**: E6, E7, M20-M22.
5. **Revive chambers, shops, crafting, checkpoints**: M15, M19, M27.
6. **Level structure**: F1-F6.
7. **Voice guide and tapes**: A1, M24.

Model / art:
- New models: ceiling camera, vending machine variants of deco style, drill arm for the guard.
- picture wanted: a stylised deco-corridor kit (floor, ribbed wall, arched door).

## 10. Not verified

- Looked up: Wikipedia (game page: weapons and wrench, ammo variants, plasmids and EVE, health and chambers, tonics, ADAM, vending and hacking, research camera, Big Daddy page: Rosie and Bouncer, provocation, helmet light colours, series characters page: how splicers appear); web-search summaries for ADAM numbers (160 harvest, 80 rescue, 40 and 60 adopted), five splicer kinds, three tonic groups, weapon price table of ammo kinds, vending hack.
- Still from memory: every enemy's health, speeds and damage, plasmid names, slot counts, number and names of districts (about 13), weapon list, security cameras and bot behaviour, bosses, hacking details, run length, controls.
- The chamber revive "half health" came from the earlier Wikipedia summary; a later pass said no cost; unsure.
- Not read: the last 86,080 characters of the Wikipedia page.
- Our side: only WHAT_WE_HAVE.
- Flag for the owner: the guardian-and-gatherer pair and the harvest-or-rescue choice are this game's signature; mechanics kept, look and names changed. The gatherer is a child; please decide if a child-sized body is acceptable or use a small creature.
