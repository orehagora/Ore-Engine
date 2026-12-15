# Breakdown: Dogz (1995, single-player; the original desktop virtual-pet dog for Windows and Mac)

Facts come from Wikipedia (Dogz and Catz article: 1995, five breeds, try-before-adopting, name and paint, call/feed/water/play/discipline, mood and personality, screensaver guard, sales, no punishment for mistakes) and two readable pages that describe the product (a fan page about pet behaviour: treats and a water squirt, begging, rolling over and back flips, fetch, tug-of-war, keep-away, petting and picking up). No readable manual gave numbers on hunger, ageing or toys, so those are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A dog lives in a window on your computer. You choose one of five breeds after playing with each, name it and choose its colours. Then you call it, pet and pick it up, feed and water it, throw toys, play games and scold or reward it. How you treat it changes its mood and, over a long time, its personality; it learns tricks you reward. It is a gentle pet, not a punishing one: the makers chose not to penalise mistakes. It can also guard the desktop as a screensaver and bark at an intruder. Cannot be removed: one dog that reacts to hands-on actions (pet, pick up, call, feed, play, scold), a mood and personality that drift with how you act, trick learning by reward, and the dog living on screen all the time.

## 2. Mechanics

**View and control**
1. **Pet window view**: one dog on a room backdrop in a window, seen from the side with a little depth; no scrolling (looked up in part, view angle is memory).
2. **Hand cursor (cursor only)**: the mouse is a hand that pets (move over the dog), picks up (hold and drag), points to call (click away from the dog), and drops (looked up for petting and lifting, the rest memory).
3. **Toolbar of items (new mechanic)**: choose a bowl, a water bowl, a ball, a toy, a treat, a water bottle and a brush to hold in the hand (looked up for bowls, toys, treat and water squirt; brush is memory).

**Adoption**
4. **Five breeds (new mechanic)**: bulldog, terrier, Scottie, setter, chihuahua, each with its own size and starting temperament (looked up for the list, temperament is memory).
5. **Try before adopting (new mechanic)**: you may play with each breed before choosing (looked up).
6. **Name and paint (new mechanic)**: give the dog a name and choose its colour pattern (looked up).

**Care**
7. **Feeding (feed the pet)**: put food in the bowl; the dog walks over and eats; hunger fades the food (rates memory).
8. **Drinking (drink water)**: a water bowl satisfies thirst (looked up that water is given; rate memory).
9. **Hunger and thirst meters**: hidden or shown meters drop over time and make the dog restless or sad (memory).
10. **Tiredness and sleep**: the dog lies down and sleeps when tired, more at night (memory).
11. **Petting and picking up (pet care)**: stroking raises happiness; a held dog dangles and wriggles (looked up).
12. **Calling (new mechanic)**: clicking a spot calls the dog to come, and it learns to answer (looked up for calling, learning is memory).
13. **Dirt and bathroom (new mechanic)**: whether the dog needs cleaning or relieves itself (memory; the product avoids punishing).
14. **Health and ageing (new mechanic)**: the dog ages from puppy to adult; whether it can fall ill or die was not found (the fan page only says healthy while happy); we treat death as not in the original.

**Play**
15. **Fetch (new mechanic)**: you throw a ball; the dog runs, grabs and may or may not bring it back (looked up).
16. **Tug-of-war (new mechanic)**: the dog grips a rope or toy and pulls against the hand (looked up).
17. **Keep-away (new mechanic)**: you hold a toy and the dog chases it (looked up).
18. **Toy interaction (new mechanic)**: the dog nudges, carries and chews toys on its own (memory).
19. **Dog-object physics (new mechanic)**: balls roll and bounce; the dog is built from linked round parts and wobbles with the hand's motion (looked up that the technology was sphere-based; physics numbers memory).

**Training and mind**
20. **Treat reward (new mechanic)**: a treat after a behaviour teaches the dog to repeat it (looked up).
21. **Water squirt (new mechanic)**: a squirt after bad behaviour teaches the dog to stop it (looked up).
22. **Tricks**: begging, rolling over, back flips, taught by reward (looked up).
23. **Mood (new mechanic)**: a visible state that shifts with every action (happy, sad, angry, sleepy; the full list is memory).
24. **Personality drift (new mechanic)**: traits (playful, lazy, bold, shy, obedient; trait names are memory) change slowly from how you act (looked up that it develops).
25. **Free behaviour (new mechanic)**: when not touched the dog wanders, sniffs, barks, scratches, lies down (memory).
26. **Learning from repeated actions (new mechanic)**: the dog starts to do what was rewarded without being asked (looked up in general).

**Extras**
27. **Screensaver guard (new mechanic)**: the program can run as a screensaver with an optional password and the dog barks at someone trying to get in (looked up).
28. **Photos and add-on kits (take photos)**: a photo feature and extra items sold from the maker's site (looked up for the photo feature; add-ons are not copied, not built).
29. **Sound (new mechanic)**: barks, whines, breathing and a short tune (memory).
30. **Saving (new mechanic)**: the dog and its personality are saved between sessions (memory).

## 3. Themes and features

- Tone: warm, friendly, forgiving; a pet that is on screen with you all day.
- Place: a cosy room backdrop on the desktop; no outdoors.
- Modes: normal care and play; guard-the-desktop screensaver.
- Look: soft round characters built from linked spheres (the engine came from the maker's earlier fighting game), simple shading.
- Feel: no game over and no score; a relationship that builds.

## 4. Level layout and count

- **Count**: one room, one dog; no levels and no progression gates.
- **Layout style**: a fixed backdrop with a floor strip, a bowl spot and a toy spot (placement is memory).
- **Pacing**: the dog's life runs in real time with a long age curve (weeks, memory); a session is a few minutes of play.
- **Run length**: open-ended; no ending.

**Units in play order** (the original's own units; sources in section 10). Dogz has no levels: one room, one dog. The rows are the stages a new owner goes through, in play order:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Adoption (a cosy home interior, one room) | 5 breeds to try | 5-10 minutes (memory) | playing with each breed, choosing one, naming and colouring it |
| 2 | First care session (same room) | bowls, toys, hand | 10-20 minutes (memory) | feeding, water, petting, picking up, calling, free behaviour |
| 3 | Play and first training (same room) | ball, rope, treat, squirt | 20-40 minutes over a few sessions (memory) | fetch, tug-of-war, keep-away, treat reward and squirt, the first trick (begging) |
| 4 | Harder tricks and habits (same room) | rolling over, back flips | a few hours over many sessions (memory) | the dog repeats rewarded behaviour by itself; mood and personality drift show |
| 5 | Growing up (same room) | puppy to adult | days to weeks of real time (memory; no source gave the curve) | adult size and calmer habits |
| 6 | Desktop guard (screensaver) | the screen | whenever the PC is idle | barking at someone trying to get in |

**Unit 1 for our build**: adoption and the first care session in the one home room, about 15-30 minutes.

## 5. Everything with AI

| In the original | Behaviour mechanics | Our replacement |
|---|---|---|
| E1 The pet dog (five breeds) | One creature with mood and personality; reacts to hand actions; wanders, sleeps, begs, fetches; trained by treat and squirt; breeds differ in size and temperament; ageing puppy to adult (numbers memory) | One new model per breed: `rat`-style is not wanted; use `boar` (stout, bulldog role), `wolf` (setter role), `goat` (terrier role), `snow_slider` (chihuahua role), `woolly` (Scottie role); all re-shaped as new "pup" bodies; names new |
| E2 Puppy form | Smaller scale, more playful, sleeps more (memory) | Same models at about 0.6 scale |
| E3 Guard behaviour | When a screensaver is disturbed the dog barks and stands in front of the screen (looked up) | Same animation set; bark sound |
| E4 Other pets or players | None; single pet and single owner | none |

No multiplayer, no other player AI.

## 6. Goals and achievements

- **Goal**: raise a dog that is happy, trained and attached to you.
- **Win**: none; there is no ending.
- **Lose**: none; the maker chose not to punish mistakes.

**Unit 1 must-complete** (each one a check can tell is done):
- Try at least two breeds, then adopt one.
- Give the dog a name and a colour pattern.
- Fill the food bowl and see the dog eat; fill the water bowl and see it drink.
- Pet the dog until its mood shows happy.
- Call the dog and see it come to the clicked spot.

- **Achievement kinds (our words)**:
1. Adopt a dog. 2. Name it. 3. Try every breed before choosing. 4. Feed it. 5. Give it water. 6. Pet it for a full minute. 7. Pick it up. 8. Play fetch. 9. Win a tug-of-war. 10. Get it to beg. 11. Teach it to roll over. 12. Teach it a back flip. 13. Use the squirt once on a bad habit. 14. Keep it happy for a day. 15. See it sleep. 16. Reach adulthood. 17. Make it answer a call. 18. Let it guard the screen.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Dogz" and the maker's brand and logo | Our own record title (`library/prompts.json`) |
| The five breed look-alikes as drawn | Five new dog-like bodies from section 5, new names |
| The sphere-built pet art and room art | New models and a new room from level pieces (`cottage_round`, `rug`, `bed`) |
| Toolbar item art (bowls, ball, bottle) | `food_bowl`, `mug`, `bomb` (ball), new bottle prop |
| The barks, tunes and screensaver text | New short sounds in `assets/sounds` |
| The add-on kit packs | Not built |

**Not-allowed list for a building agent**: no original title, breed names, art, sounds or toolbar icons. Report each to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: walking sim (one room as a fixed level, a creature wandering), with the third-person camera. WHAT_WE_HAVE says creatures there only wander 1.5 m round their spot, there is no cursor play outside the sandbox screens, no inventory, no HUD bars and no physics; sandbox taming exists as follow and fight only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Pet window view | fixed `cam.offset` | 65 | Fixed camera on a room |
| 2 Hand cursor | cursor only in sandbox screens | 15 | Pointer over the 3D scene |
| 3 Toolbar of items | hotbar (sandbox) | 25 | Row of tools |
| 4 Five breeds | creature data, models | 45 | Five data entries |
| 5 Try before adopting | none | 10 | Choice screen |
| 6 Name and paint | per-part tints | 40 | Name entry and tint pick |
| 7 Feeding | food items, sandbox | 20 | Bowl and eat rule |
| 8 Drinking | none | 10 | Second bowl |
| 9 Hunger and thirst meters | survival hunger (player only) | 20 | Pet meters |
| 10 Tiredness and sleep | bed and sleep (player) | 20 | Pet sleep state |
| 11 Petting and picking up | none | 5 | Touch and carry |
| 12 Calling | none | 5 | Call and walk-to |
| 13 Dirt and bathroom | none | 0 | Skipped, not in the product's core |
| 14 Health and ageing | none | 10 | Age counter |
| 15 Fetch | none | 5 | Throwable ball (needs physics) |
| 16 Tug-of-war | none | 0 | Pull rule |
| 17 Keep-away | creature chase | 20 | Chase a held toy |
| 18 Toy interaction | none | 5 | Idle behaviour |
| 19 Dog-object physics | no physics | 5 | New |
| 20 Treat reward | none | 5 | Reward counter |
| 21 Water squirt | none | 5 | Scold counter |
| 22 Tricks | motion sets only | 10 | Clip per trick |
| 23 Mood | none | 10 | Mood state |
| 24 Personality drift | none | 5 | Trait values |
| 25 Free behaviour | wander, stand 45% of legs | 50 | Add sniff, bark, scratch |
| 26 Learning | none | 5 | Habit weights |
| 27 Screensaver guard | none | 0 | Not planned |
| 28 Photos and add-ons | none | 0 | Not planned |
| 29 Sound | 54 sounds | 55 | Bark, whine, pant sounds |
| 30 Saving | sandbox save, `levels.json` | 40 | Pet save file |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pet dog | `wolf`, tamed pet follow | 35 | Pet with moods |
| E2 Puppy form | model scale | 40 | Scale by age |
| E3 Guard behaviour | `hostile` bark stance | 15 | Pose and sound |
| E4 Other pets | none needed | 100 | Matches |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One room, one dog | fixed level | 70 | One room record |
| F2 No levels or score | none needed | 100 | Matches |
| F3 Soft room look | PS1 renderer, `rug`, `sofa`, `bed` | 70 | Furnish the room |
| F4 Real-time life | no walking-sim clock | 15 | Wall clock with catch-up |
| F5 Auto-player | walking-sim bot | 0 | Care bot |
| F6 Achievements | `achievements.cpp` | 70 | New list; counters need code |
| F7 Title and loading | menu and loading screen | 90 | Data |
| F8 Owner stages in play order (adopt, care, play, tricks, grow up) | none | 10 | Stage flags read by the care and training code |

**Counts**: mechanics 30 + AI things 4 + features 8 = 42 rows. At 80 or more: 3 (E4, F2, F7) of 42 (7%).

## 9. To build (everything under 80)

**Code**
1. **Hand interaction** (rows 2, 3, 11, 12, 15-17): a pointer over the room, pet, carry, call, throw, tug.
2. **Mood, meters and personality** (rows 7-10, 14, 20-26; E1): meters, mood state, reward and scold counters, trait drift, tricks.
3. **Real-time life and save** (rows 14, 30; F4): a wall clock with catch-up, a pet file.
4. **Toy physics** (rows 15, 19): a rolling ball.
5. **Care bot** (F5), achievement counters (F6) and the stage flags (F8).

**Model / art**
1. Five pet bodies and a puppy scale, trick and idle clips (sit, beg, roll, flip, sleep, bark).
2. Bowl, ball, rope, treat and bottle props (`food_bowl`, `bomb` reuse).
picture wanted: a pet on a rug with a bowl and a hand pointer, in our PS1 style.

## 10. Not verified

- **Looked up**: Wikipedia (1995, five breeds, try and adopt, name and paint, call/feed/water/play/discipline, mood and personality, screensaver guard, sales, sphere-built art, no penalty); a fan page (treats and squirt, begging, rolling over, back flips, fetch, tug-of-war, keep-away, petting, picking up, five breeds list).
- **Still from memory**: all meters and their rates, tiredness, dirt, ageing curve and whether it can die (none was found), mood and trait lists, toolbar contents beyond bowls, toys, treat and squirt, view angle, sound, save.
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` only.
- **Trademark behaviours for the owner to decide**: the forgiving no-punishment design and the sphere-built dog that learns by reward are the product; mechanics kept, look and name changed.
- **Deepen pass (30 Nov 2026)**: one web search for the ageing curve; summaries (Wikipedia, Guinness World Records, a virtual-pet article) gave none. New (memory): every minute range in the unit table, the order of the training stage, the growing-up time.
