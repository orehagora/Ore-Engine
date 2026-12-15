# Breakdown: Tamagotchi (1996, single-player; the original handheld virtual pet, as a game on a screen)

Facts come from Wikipedia (buttons, meters, stages, death, six adult forms), a fan forum guide (weight and discipline numbers, six characters, seven icons) and web-search summaries (four hearts, care mistakes). The fan wiki (Fandom) was not readable. Day counts, sleep times and sickness timing were not found in a readable source, so they are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A tiny egg-shaped device with a small low-resolution screen and three buttons holds one pet at a time. The pet hatches, grows through stages, and calls out when it needs food, play, a clean-up, medicine, scolding or sleep. You answer in time; if you neglect it, it gets sick and dies. The feel is guilt and routine on a clock that runs in real time, even while you are away. Cannot be removed: a real-time clock that keeps running, two hearts meters (hunger, happy), droppings, sickness, a discipline call, growth stages with one adult form depending on care, and permanent death.

## 2. Mechanics

**View and controls**
1. **Fixed single screen**: one pet in a small monochrome box; no camera (verified: grey LCD).
2. **Three buttons (new mechanic)**: A moves along an icon row, B picks, C cancels or shows the clock/age (verified: three buttons, C shows age at death).
3. **Icon menu (new mechanic)**: seven main icons (verified: seven, plus a flashing alert indicator): feed, light, play, medicine, toilet, health check, discipline.
4. **Attention call (virtual pet)**: beeping and the indicator flash when the pet needs something (verified).

**Care actions**
5. **Meal (feed the pet)**: fills a hunger heart, +1 weight unit (verified: +1 lb).
6. **Snack (feed the pet)**: fills happiness, +2 weight units (verified: +2 lb); too many snacks cause sickness (verified).
7. **Play (guessing game) (new mechanic)**: guess whether a hidden direction is left or right (higher/lower in some units, verified: A guesses higher, B lower); a win gives +1 happy heart and -1 weight (verified); several rounds per play (memory: five).
8. **Toilet / clean (cleaning up)**: cleans droppings; uncleaned droppings make the pet sick (verified).
9. **Medicine (healing items)**: cures sickness (skull icon); may need more than one press (verified).
10. **Discipline (new mechanic)**: a scold fills about a quarter of the discipline bar (verified: 25%); it counts only when the pet called for it (verified: refusing to eat while hungry, beeping when full and happy, refusing play); scolding without a call costs one happy heart (verified, "most releases").
11. **Lights (sleep)**: lights off at sleep; the original's rule on a sleeping pet with the light on is not confirmed for the first release (verified only for later releases).
12. **Health check (stats)**: shows age, weight, discipline, hunger, happy (verified).

**Meters and growth**
13. **Hunger and happy hearts**: four hearts each (verified: four); they drop over time (about one heart per 3-4 hours, memory).
14. **Discipline bar (new mechanic)**: fills in steps, carries over, drops at evolution (verified example: 100% falls to 50% at the next stage).
15. **Weight and age (stats)**: weight unit grows with food, age in days, both shown on the health screen (verified).
16. **Poop (cleaning up)**: droppings appear from time to time; pet flags a stink animation before going if you press toilet (verified); count and timing (memory: up to four).
17. **Sickness (status effects)**: skull icon, causes are droppings left and snacks overdone (verified); random sickness too (memory).
18. **Care mistakes (new mechanic)**: a missed call (about 15 minutes, memory) counts as one and carries across stages in the original (verified: carries over); decides which adult form hatches (verified in principle).
19. **Stages (evolve)**: egg (hatches in about 5 minutes, verified), baby, child, teen, adult, plus special forms; the original has two teen forms and six adult forms (verified).
20. **Death (permadeath)**: from poor care, sickness or old age (verified); the first two releases could die in under half a day without care (verified); after death a gravestone and the age shown, a new egg (verified).
21. **Real-time clock**: set at the start; the only pause is the clock-setting mode (verified).
22. **Sleep**: the pet sleeps at night hours and cannot be fed (memory: about 8-10 hours).

**Saving and UI**
23. **Persistence (offline progress)**: the device keeps the one pet running all the time; no save slots (memory).
24. **Sound (music ambience)**: a few beeps and short tunes (memory).

## 3. Themes and features

- **Tone**: cute, tiny, a little guilty; a pocket-sized pet that needs you.
- **Look**: black pixels on a grey screen, tiny round blobby animals.
- **Modes**: one single-player pet; no multiplayer in the first release (memory).
- **Setting**: a bare screen with a ground line; no places.
- **No story, no levels.**

## 4. Level layout and count

No levels or maps. One screen, one pet, one egg to start. Progress is a pet's life: egg (about 5 minutes) then four or five stages over about a week to ten days of real time (memory). Replay value comes from the care path leading to different adult forms (six adults, verified).

**Units in play order** (the original's own units; sources in section 10). There are no levels: the units are the pet's life stages, in play order, all on one bare screen with a ground line (no kind of place):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Egg, bare screen | one screen | about 5 minutes (verified) | the clock, the wobble, the hatch |
| 2 | Baby | one screen | about 60 minutes (memory; one article says up to 24 hours) | hearts dropping fast, droppings, the first calls, the first nap (memory) |
| 3 | Child | one screen | about 1-2 days of real time (memory) | discipline calls, the guessing game matters, care mistakes start to count |
| 4 | Teen (one of two forms) | one screen | about 2-3 days (memory) | the form is chosen by care so far; sickness from neglect |
| 5 | Adult (one of six forms, or the special form) | one screen | several days until old age (memory) | the end form; lifespan depends on care |
| 6 | Death and a new egg | one screen | under 1 minute | gravestone, age shown, start again |

**Unit 1 for our build**: the egg and the baby stage on one bare screen (no kind of place), about 65 minutes of real time (memory), or a sped-up clock for a stream.

## 5. Everything with AI

The pet is the only AI. It idles, walks left and right, sleeps, plays small animations and calls for the player. Droppings and the sick state are timers, not AI.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The egg | Wobbles for about 5 minutes (verified), then hatches into the baby | **Spotted egg** new model: speckled round egg |
| E2 | Baby and child pets | Idle walk left/right, need hearts; fixed call timers (memory); stage changes by age | **Round sprout critter** [`snow_slider`] and **little furball** [`plush_toy`] |
| E3 | Teen forms (two, verified) | Same calls; the form depends on care mistakes (memory) | **Teen hopper** [`spore_puff`], **teen sulker** [`mushroom_walker`] |
| E4 | Six adult forms (verified) | Idle, call, play; best form needs few mistakes and good discipline (verified in principle) | six reuses: [`bird`], [`fish`], [`slime`], [`goat`], [`mushroom_walker`], [`jellyfish`] on the screen |
| E5 | The special / bad-care form | Hatches after a lot of neglect (memory) | **Grumpy lump** [`rat`] |
| E6 | Droppings | Appear on a timer; make the pet sick if left (verified) | **Muddy heap** [new model, small brown pile] |
| E7 | Sickness (skull) | Appears after neglect or snacks (verified); medicine cures; repeated sickness kills | **Fever mark**: a drawn icon, no model |
| E8 | Gravestone | Shown at death with age (verified) | [`grave_stone`] |

**Players in multiplayer**: none (single-player in the first release, memory).

## 6. Goals and achievements

- **Goal**: keep the pet alive and grow it into the best adult you can.
- **Win**: none; the game never ends.
- **Lose**: the pet dies; start a new egg.

**Unit 1 must-complete** (each one a check can tell is done):
- hatch the egg;
- feed one meal and play one round of the guessing game;
- clean one dropping;
- reach the child stage with no care mistakes.

Achievement kinds:
1. Hatch your first pet.
2. Reach the child stage.
3. Reach the teen stage.
4. Reach an adult form.
5. Reach the best adult form.
6. Reach the special form.
7. Clean ten droppings.
8. Cure a sickness.
9. Win a play round three times in a row.
10. Win ten play rounds in total.
11. Scold when the pet called and fill discipline.
12. Fill all hunger hearts.
13. Fill all happy hearts.
14. Keep a pet alive two days.
15. Keep a pet alive a week.
16. Answer every call for a day.
17. Lights off at bedtime.
18. Survive an old-age death.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| "Tamagotchi" name, logo, egg-shaped case | Our own record title and screen frame |
| Every named pet form (the first-stage names, the teen and adult names) | Section 5 replacements, our own names |
| The exact pixel art of the pets, icons and droppings | New pixel sprites drawn as 2D marks in `hud.cpp` style |
| The beep tunes | New sounds in `assets/sounds` |
| The exact icon set and order | Our own icon row (feed, play, clean, medicine, scold, light, check) |

**Not-allowed list for a building agent**: no named pet (the first-stage and adult names), no egg-shaped keychain look, no original icon art, no original beep tunes. Report each to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: neither base fits. A fixed screen with icons and real-time timers is a 2D-drawn game; the closest is the 2D drawing in `hud.cpp` plus the walking-sim record loop. WHAT_WE_HAVE says no cursor-only or turn-based play outside the sandbox screens, no animated sprites, and a day clock only in the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Fixed single screen | 276 x 191 TV picture, fixed `cam.offset` | 60 | Draw the pet screen inside the TV |
| 2 Three buttons | keyboard keys | 60 | Map three keys |
| 3 Icon menu | 2D rectangles and item icons in `hud.cpp` | 40 | A row of icons with a cursor |
| 4 Attention call | alert sound, short messages | 40 | Flashing icon and beep |
| 5 Meal | food items (sandbox) | 15 | Weight counter |
| 6 Snack | none | 10 | Same |
| 7 Guessing game | none | 5 | Two-key mini game |
| 8 Toilet | none | 5 | Clean action |
| 9 Medicine | none | 5 | Cure flag |
| 10 Discipline | none | 5 | Call-gated bar |
| 11 Lights | none | 10 | Sleep toggle |
| 12 Health check | HUD text | 40 | Text page |
| 13 Hearts meters | sandbox hearts and hunger pips | 40 | Four-heart bars on a screen |
| 14 Discipline bar | none | 10 | New bar |
| 15 Weight and age | none | 5 | Counters |
| 16 Poop | none | 5 | Timer spawn |
| 17 Sickness | none | 5 | Flag with timer |
| 18 Care mistakes | none | 5 | Missed-call counter |
| 19 Stages | none | 10 | Age table |
| 20 Death | sandbox KNOCKED OUT; no permadeath | 30 | Permanent death and new egg |
| 21 Real-time clock | `sandbox.day` s | 35 | Wall clock timers with catch-up |
| 22 Sleep | sandbox bed and night | 25 | Sleep window |
| 23 Persistence | sandbox save JSON | 50 | Pet save |
| 24 Sound | 54 sounds, beep ids | 70 | Beep variants |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Egg | none | 5 | Hatch timer |
| E2 Baby and child | creature models, wander 1.5 m | 35 | Left-right idle walk |
| E3 Teen forms | models | 25 | Form table |
| E4 Six adults | models | 30 | Six models and form choice |
| E5 Special form | model | 25 | Same |
| E6 Droppings | none | 5 | Model and timer |
| E7 Sickness | none | 5 | Icon |
| E8 Gravestone | `grave_stone` | 70 | Show at death |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One-screen layout | TV picture | 60 | Fill with the pet screen |
| F2 No levels | none needed | 100 | Matches |
| F3 Look: low-res grey pixels | PS1 renderer, 2D marks | 40 | Draw flat 2D |
| F4 Sound and beeps | sounds | 70 | A few new beeps |
| F5 Auto-player | walking-sim bot | 5 | Needs a care bot |
| F6 Achievements | `achievements.cpp` | 75 | A new list; new counters need code |
| F7 Title and loading | menu and loading screen | 90 | Data |
| F8 Units in play order (life stages and their timers) | none | 10 | Age table drives stage changes |

**Counts**: mechanics 24 + AI 8 + features 8 = 40 rows. At 80 or more: 2 (F2, F7) = 2 of 40 (5%).

## 9. To build (everything under 80)

**Code**
1. **Pet screen game loop** (rows 1-4, 12, 13, 21, 23; F1, F3): a 2D screen with an icon row, three keys, a wall-clock simulation with catch-up and a save.
2. **Care systems** (rows 5-11, 14-20, 22; E6, E7): meals, snacks, play game, toilet, medicine, discipline, droppings, sickness, care mistakes, stages, death.
3. **Pet forms** (E1-E5, F8): hatch, growth stages and their timers, form choice by care.
4. **Care bot** (F5) and new achievement counters (F6).

**Model / art**
1. Six adult sprites, two teen, baby, child and special; egg, muddy heap, icons. Several can reuse listed models drawn flat.
picture wanted: a four-heart meters screen with the icon row, in our pixel style.

## 10. Not verified

- **Looked up**: Wikipedia (three buttons, meters, stages, six adult and two teen forms, death in under half a day, 5-minute hatch, pause rule); a fan forum guide (six characters, seven icons, +1 and +2 weight, play win -1 weight and +1 happy, discipline +25%, guess direction keys); search summaries (four hearts, care mistake carryover, discipline halving at evolution, scold-without-call penalty).
- **Still from memory**: stage durations, heart decay rate, poop count, sleep hours, care-mistake window, lifespan in days, rounds per play, sickness chance, light rule in the first release, sound, multiplayer absence.
- **Deepen pass 30 Nov 2026**: one web search (Wikipedia mirrors, a magazine article, TV Tropes summaries) for stage timings; none confirmed. One unreferenced article puts the baby stage at up to 24 hours. New (memory): baby about 60 minutes, child 1-2 days, teen 2-3 days, adult several days.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` only.
- **Trademark behaviours for the owner to decide**: the attention-call loop and the care-mistake-decides-the-form rule are the product; mechanics kept, look and name changed.
