# Breakdown: Bayonetta (2009, single-player third-person stylish action; the first game only)

Facts looked up: Wikipedia (release, platforms, mechanics, weapons, enemies, difficulty, camera, QTE) and web-search summaries of fan-wiki pages (angel kind names). Fandom and trueachievements refused or returned 403. Our side from `library/titles/WHAT_WE_HAVE.md`.
"(memory)" marks numbers not confirmed. Edition: the 2009 game; the sequels' moves and enemies are left out.

## 1. Core idea

A fast, flashy hack-and-shoot. A witch fights waves of angels with four guns (two on hands, two on feet), hair-summoned demons and torture finishers. Combos are chained button strings; a last-second dodge triggers a slow-motion window for free hits. Each fight is graded for time, combos and damage. Cannot be removed: the dodge-into-slow-time loop, long button combos with guns and melee, giant enemies finished by a summon, chapter grading by fights and the camera behind the heroine.

## 2. Mechanics

### Camera and view
- **Third-person rotatable camera** (verified); critics faulted it for framing the heroine and the wall rather than enemies (verified). Lock-on to a target (verified).

### Movement
- **Run, double jump, backflip dodges** (verified: double jump, evasive backflips); an air dash and walking on walls and ceilings in set pieces (memory).
- **Transformations**: unlockable forms like a panther for fast run (verified: panther).

### Combat
- **Wicked Weave**: combination attacks; a long button string makes a summoned limb strike (verified).
- **Four handguns** (verified: four, by name), used with the feet and hands at once while attacking (memory), switching weapon sets (verified).
- **Witch Time**: a well-timed dodge slows enemies while you stay fast (verified); duration about 2 seconds or more with an accessory (memory).
- **Torture Attacks**: a finisher summoning a device on a staggered enemy (verified: chainsaws, iron maidens); uses the magic gauge (memory).
- **Summons**: hair summons a demon limb or a full demon to finish big foes (verified).
- **Enemy weapons** can be picked up and used (verified).
- **Lollipops**: heal, refill magic, give a short strength or invincibility (verified); use lowers the chapter score (verified).
- **Climax**: a gauge-filling big attack (memory).

### Resources and progression
- **Halos**: dropped by enemies and objects; spent on items, techniques and weapon upgrades in a shop (verified).
- **Ranking**: each fight scored on time, combo points and damage, then summed per chapter into a medal (verified in outline); medal ranks pure platinum to stone (memory).
- **Difficulty**: five modes (verified): very easy, easy, normal, hard and an infinite-climax mode; an automatic combo option on easy levels (verified).

### World rules
- **Arena fights**: the screen locks into verses until all enemies are beaten (memory).
- **Quick time events** on set pieces (verified exist; disliked).
- **Hidden challenge portals** per chapter (memory).

### Saving and UI
- Auto save at checkpoints (memory); a HUD with health bar, magic gauge, halo count (memory).

## 3. Themes and features

- Tone: camp occult glamour, heaven-and-hell war, high-speed spectacle.
- Places: a gothic city, cathedral and hanging tower, cemetery, sky arenas, a final space battle (memory).
- Modes: story, training, a challenge portal, a hard extra-mode.

## 4. Level layout and count

- **Layout style**: linear chapter, a short path with 2-4 arena fights called verses, a set-piece boss, a few optional portals.
- **Counts**: a prologue and 16 chapters (memory), each with about 3-5 verses (memory); 5 difficulty levels (verified).
- **Progression and gates**: chapters in order; replay chapters on a map to chase medals (memory).
- **Run length**: about 10-12 hours first time; 20-30 minutes a chapter (memory).
- **Pacing**: low angels first, then tougher kinds each chapter; a big boss every few chapters.

## 5. Everything with AI

### Enemies (grouped)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Affinity, Applaud, Ardor (low melee angels, in large groups, verified) | Run at you, short melee string with a windup; low health; Ardor stronger and faster, no wings (verified). | `goblin` (packs) |
| E2 | Flying angel kinds | Hover, swoop and strike, retreat. | `bat` |
| E3 | Angels with ranged weapons | Keep distance and fire a bolt every 2-3 s (memory). | `skeleton_warrior` |
| E4 | Shield-carrying angels | Block front hits; break by dodge-counter. | `haunted_armour` |
| E5 | Beloved (large; weak spot, verified) | Slow big strikes; weak spot opens after Witch Time hit. | `armoured_ogre` |
| E6 | Fortitudo-rank angels (stronger, lead the lower angels, verified) | Heavy melee and special; health high; can be summoned-down. | `stone_golem` |
| E7 | Beasts and crawlers (memory) | Low fast charger. | `shadow_hound` |
| E8 | Gargoyle-like statue foes (memory) | Wake from stone, jump, slam. | `gargoyle` |
| E9 | Large floating head or mass foes (memory) | Slow, absorb shots, spit bolts. | `floating_eye` |
| E10 | Foes with a staggered-for-finisher state | After a staggered meter fills, a torture finisher kills at once. | any with `stagger` data |

### Bosses (all first-game; each pattern covered)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Rival witch (fought twice, verified) | Fast melee and guns, vanishes and reappears, copies Witch Time (memory). | new model: red-clad masked duelist |
| B2 | Main antagonist atop the tower (verified: Balder) | Multi-phase: guns, melee, a giant form (memory). | new model: pale tall brute |
| B3 | Final boss (verified: Jubileus) | Huge multi-stage with giant summoned limbs. | new model: huge armoured idol |
| B4 | Large angel bosses of each sphere (names memory: Temperantia, Fortitudo-class, Sapientia, Iustitia) | Big arena boss; a unique gimmick each; weak points. | `wyrm`, `spider_queen`, `stone_golem` |
| B5 | Giant summoned demons (Gomorrah, Madama Butterfly-type) | Player-summoned in a finisher, huge scale attack. | new model: giant stack-head demon |

### Allies

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Shopkeeper bartender | Static, trades halos for items. | new model: tall pale barkeep |
| A2 | Child ally (follows in some chapters) | Follows within 3 m, may be knocked down. | new model: small girl |

## 6. Goals and achievements

- **Goal**: clear all chapters and defeat the last boss; chase top medals. **Lose**: health 0: retry from the last checkpoint or use a revive item (memory).
- **Achievement kinds**: 1. finish the prologue; 2. first Witch Time; 3. first torture finisher; 4. summon a demon; 5. buy an item; 6. unlock a form; 7. finish a chapter without damage; 8. get a top medal; 9. beat each boss; 10. chain a long combo; 11. finish on each difficulty; 12. use enemy weapons; 13. find hidden portals; 14. clear a portal; 15. finish with no lollipops; 16. all gun types used; 17. finish the hard mode; 18. complete the game in set time.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, heroine, her gun names (herb names) and outfit | Our own heroine and four guns named in our words |
| Angels, hierarchy names, Paradiso, Inferno, all boss names | Section 5 replacements; our own names |
| Story, characters, dialogue, the final reveal | Our own story |
| Chapter layouts, set pieces, portals | Our own chapters as style, rules and counts |
| Music (including the licensed pop song) | `sounds.json`; our music |
| Item, weapon, accessory lists | Our own `items.json` |

Not-allowed list for a building agent: no copy of any named enemy, boss, weapon, accessory list, chapter, music or story; keep the mechanics (dodge into slow time, combos, finishers, medal grading).

## 8. Match against what we already have

Base it would run on: the **block sandbox** for combat, health and creature AI, but it is first person; the third-person camera exists only in the walking sim. WHAT_WE_HAVE: no orbit camera, no lock-on, no dodge, no combos, no combat clips.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Rotatable third-person camera | fixed follow camera | 15 | Orbit, wall pushback |
| M2 Lock-on | none | 5 | Target logic |
| M3 Double jump, backflip dodge | walk and jump | 20 | New moves |
| M4 Combos | one swing | 15 | Combo graph |
| M5 Four guns | bow, bolts | 25 | Rapid fire |
| M6 Witch Time | none | 0 | Time scale on enemies |
| M7 Torture finisher | none | 0 | Scripted kill |
| M8 Hair summons | none | 0 | Summon attack |
| M9 Climax gauge | none | 0 | Gauge |
| M10 Transformations | none | 0 | Form swap |
| M11 Lollipop items | food | 45 | Item buffs |
| M12 Halo currency, shop | trading | 25 | Currency |
| M13 Medal ranking | none | 5 | Timer, combo, damage score |
| M14 Five difficulties | creature traits | 40 | Data multipliers |
| M15 Pick up enemy weapons | item pickup | 30 | Dropped item |
| M16 Quick-time events | none | 0 | Prompt overlay |
| M17 Arena lock per verse | none | 5 | Triggers |
| M18 Health and checkpoints | health, bed | 40 | Checkpoint |
| M19 Save | sandbox save | 45 | Chapter data |
| M20 Achievements | `achievements.cpp` | 65 | Data |
| M21 Pause | `pause_menu` | 85 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Melee packs | hostile `goblin` | 60 | Windup via data |
| E2 Flyers | `bat` | 40 | Swoop (only the dragon flies) |
| E3 Ranged | `skeleton_warrior` | 80 | Tune |
| E4 Shield | `haunted_armour` | 25 | Guard |
| E5 Large with weak spot | `armoured_ogre` | 35 | Weak spot damage |
| E6 Strong lead angel | `stone_golem` | 50 | Data attacks |
| E7 Charger | `shadow_hound` | 65 | Tune |
| E8 Awakening statue | `gargoyle` | 35 | Dormant state |
| E9 Floating mass | `floating_eye` | 40 | Bolts |
| E10 Stagger meter | none | 5 | Meter |
| B1-B5 Bosses | `_boss` and dragon | 30 | Phases |
| A1-A2 Shop, child | villager | 25 | Dialogue |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 17 chapters | level records | 30 | Many records |
| F2 3-5 verses per chapter | none | 5 | Wave triggers |
| F3 Boss per few chapters | `_boss` | 35 | Arena |
| F4 Glam gothic look | PS1 | 30 | Palette |
| F5 Replay by medal | level chain | 30 | Map |
| F6 Music | sound ids | 40 | New |

Counts: mechanics 21, AI 12, features 6 = 39 rows. At 80 or more: 3 of 39 (8%).

## 9. To build (everything under 80)

### Code
1. Third-person orbit camera with lock-on (M1, M2).
2. Dodge and Witch Time: time scale on enemies, timing check (M3, M6).
3. Combo graph with hand and foot guns (M4, M5).
4. Stagger meter and finisher scripts (M7, E10).
5. Enemy windups, shields, weak spots, flyers (E2, E4, E5, E8).
6. Boss phase system (B1-B5, F3).
7. Verse arenas with screen lock and medal scoring (M13, M17, F2).
8. Halo shop, lollipop items (M11, M12).
9. Summon and Climax gauge, transformation (M8-M10).
10. Prompt overlay for quick-time events (M16).

### Model / art
- Heroine model with guns on hands and feet, 3 boss models, a barkeep and a child, giant demon.
- picture wanted: heroine in mid-dodge with a trailing after-image, for the slow-time effect.

## 10. Not verified

- Looked up: Wikipedia (dates, mechanics list, difficulty, camera, QTE criticism); search summaries (angel kind names).
- From memory: chapter count (16 plus prologue), verses per chapter, Witch Time length, medal ranks, Climax, boss names beyond three, enemy numbers, run length.
- Not found: Witch Time seconds and chapter list.
- Our project: `WHAT_WE_HAVE.md` only.
