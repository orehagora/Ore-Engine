# Breakdown: L.A. Noire (2011, single player; covers the interrogation and case system only)

Facts from Wikipedia (release, platforms, interrogation options, intuition, desks, star ratings, street crimes, chases) and web-search summaries of reviews and guides (Gamasutra/Game Developer article, Engadget, GamesRadar, Digital Trends). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the 2011 original (console 17 May 2011, Windows 8 Nov 2011); the 2017 re-release and VR Case Files are not covered. The story, the cases and the real city are NOT part of this breakdown: only the way a case is played.

## 1. Core idea

A third-person detective game. Each case is a chain: look over a scene for clues, walk to people, question them, decide who is lying, chase or arrest, close the case. The heart is the interview: you read a face and hear a statement, then answer Truth, Doubt or Lie; Lie needs a piece of evidence that contradicts what was said. Good answers open more questions; bad ones lose the thread. It stops being this game without: the clue-search at a scene with a notebook, the three-answer interview where evidence backs a Lie, and faces that show the tell.

## 2. Mechanics

**Camera and view**
- **Third person**: follow camera behind the detective; a close-up camera on the face during questions (Wikipedia, memory for the exact framing).
- **Notebook screen**: lists evidence, places and people; reopened at any time (Wikipedia).

**Movement**
- **Walk and run on foot**, climb and jump set pieces in chases (memory).
- **Driving**: a car in a big open city; siren clears traffic; travel can be skipped and the partner can drive (Wikipedia).
- **Chases**: foot and car chases after a suspect; a warning shot in some; the partner sometimes shoots at the suspect car; after three failed tries an action scene can be skipped (Wikipedia).

**Combat**
- **Gunplay**: cover shooting in set action scenes, optional street crimes and some case endings (memory; exact numbers not looked up).
- **Fistfights**: short scripted brawls (memory).

**Investigation**
- **Scene search**: walk the scene; the controller buzzes near clues; pick up and turn an object to read it; some items show more when manipulated; the investigation music stops when all key clues are found (Wikipedia; buzz is memory).
- **Questions**: ask each person a list of topics (people, places, evidence) from the notebook (memory).
- **Interview answers**: three choices per question, believe (Truth), doubt, or accuse of lying (Lie); an accusation needs evidence from the notebook (Wikipedia, Engadget).
- **Reading the face**: the answer is meant to be judged from the face and voice (eye contact, fidgeting, glances away); the original made this its selling point (Game Developer article; the exact tell list is memory).
- **Intuition points**: spend one to remove a wrong answer, show the clues, or see what other players chose; earned by raising rank; a review says a pool of up to five (summary); one point per rank, top rank 20 (Wikipedia). The sources disagree on the pool size; the table below uses five.
- **Branching**: a wrong answer can close a topic or lose a witness; the case still goes on with less (memory).

**World rules**
- **Open city**: one big drivable city with street crimes (short optional scenes with set aims) and collectibles: golden film reels, vehicles, novels, golden records (Wikipedia).
- **Desks**: the game moves through police desks in order: Patrol, Traffic, Homicide, Vice, Arson (and a short Burglary stint in the story) (Wikipedia). Cases per desk is memory.
- **Wrong suspect**: charging the wrong person lowers the case rating and changes the story path (Wikipedia, memory).

**Survival and time**
- **No health bar worth naming**: getting shot fails the scene and you retry nearby (search summary; exact health model is memory).

**Saving and UI**
- **Case rating**: each case ends with one to five stars from investigation, interviews and driving (Wikipedia: five-star rating based on those three; the star effect on play is cosmetic per one review).
- **Rank**: experience rises with cases and street crimes; rank gives intuition points (Wikipedia; per-level numbers memory).
- **Save**: checkpoint plus manual save (memory).

## 3. Themes and features

- **Tone**: moody, slow, grown-up crime drama; our version: a quiet harbour town with a lamp-lit look and plain mysteries (a missing cargo, a stolen painting, a collapse that was no accident).
- **Procedure first**: you are an inspector, not an action hero; most of the play is talking and looking.
- **Faces as the interface**: every witness has a readable face; the hard art problem, see section 9.
- **Optional side work**: short street incidents between cases; collectibles.
- **Re-playable interviews**: the same case played again with different answers.

## 4. Level layout and count

- **Shape**: a hub city (very large, open, drivable) and many small authored scene sites (a flat, a street, a yard, an office); each case is 3-6 sites in a fixed order with free choice of order inside the middle of the chain (memory).
- **Count of cases**: the shipped game has several dozen story cases over about five desks (exact count not looked up, memory); eleven cases were cut in development and five came as DLC (Wikipedia).
- **Pacing**: scene search, questions, a lead, a second scene, a chase or tail, a final interview and an arrest; run length about 20-60 minutes a case (memory).
- **Gates**: the next desk opens when the last case of the desk is closed; an interview reached only with the right clue.
- **Our build**: a small town of 1-2 km with 4-6 scene sites per case; no real map layout is recorded.

## 5. Everything with AI

All replacements keep the interview behaviour exactly: a person has a fixed set of statements; each statement is true, shaky or false, and each answer from the detective is graded against that; the face shows a tell on shaky or false statements.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Truthful witnesses | Answer each question truly; on "Doubt" or "Lie" they get upset and may stop talking for a topic; no tell on honest lines. | Townsfolk bodies (`h_civilian`, `h_farmer`, `s_granny`, `s_worker`): same data, no tell. |
| A2 | Withholding witnesses | Say less than they know; a shaky line shows a tell (looks away, hesitates); Doubt makes them add a detail; Lie with evidence makes them confess. | `h_explorer`, `s_cosy`, `s_gent`: tell is an eye-shift and a frown. |
| A3 | Lying suspects | Give false lines; Truth lets the lie stand; Doubt gets a retreat; Lie with the right evidence breaks it; the wrong evidence loses a little trust. | `s_pirate`, `s_punk`, `h_agent`: tell is a smile held too long and a blink. |
| A4 | Guilty suspect (case end) | Interview ends with a confession when enough lines were broken; otherwise they get away and the case drops a star. | `s_gamer`, `s_balding`, `s_biker`. |
| A5 | Partner (ally) | Follows on foot, comments on clues, drives on request, shoots at suspect cars in some chases. | `h_rookie` (young officer). |
| A6 | Fleeing suspects (chase) | Run away on foot through a fixed route, vault and climb, pause at corners; car versions weave through traffic; caught by touch or by ramming. | `s_skater` and `h_boarder` running; a `car_sedan` fleeing. |
| A7 | Street-crime criminals | Armed pairs or groups at a fixed incident; shoot from cover; some surrender; die in 1-3 hits (memory). | `h_hunter`, `h_soldier` with a plain stick-gun (new prop). |
| A8 | City pedestrians and traffic | Walk set loops; stop for the siren; no memory. | `h_civilian` loops; `car_taxi`, `van_delivery`. |

## 6. Goals and achievements

Win: close every case of a desk with enough proof; lose: fail to name the culprit (case still ends, with a lower rating).

Achievement kinds (our words):
1. Find every clue at a scene.
2. Finish a case with the top rating.
3. Break a lie with the right evidence.
4. Never lose a witness in a whole case.
5. Spend no intuition points in a case.
6. Make a correct arrest on the first try.
7. Win a foot chase without losing sight of the suspect.
8. Win a car chase without hitting anything.
9. Clear every street incident of one district.
10. Find all hidden collectibles of one kind.
11. Reach the top rank.
12. Reach the top rating in a whole desk.
13. Drive a set distance.
14. Replay a case and change the outcome.
15. Interview someone who has been silent twice, in a row.
16. Finish a case with the partner never complaining.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name, protagonist, partners, all case stories and suspects | New town, new detective (our own name list), new cases built from kinds of crime (section 3). |
| The real city, its streets and landmarks | An invented harbour town; `library/` level pieces. |
| Truth / Doubt / Lie button names | Generic words may stay; our labels: Agree, Doubt, Accuse. |
| The case rating five stars and desk names | Generic; our desk names: Roads, Deaths, Vice-light, Fire, Thefts. |
| Collectible lists (film reels, vehicles, novels, records) | Kinds of building blocks: lost items of five kinds, our own names. |
| Period songs and radio | Our own tracks; none licensed. |
| Face-capture look | Our PS1 faces with a simple tell set (section 9). |

Not allowed for a building agent: any case or scene copied, the real city's map, real brands and period cars by name, the licensed music, the original dialogue.

## 8. Match against what we already have

Base: walking sim (walk, pick up, open things, goal). No dialogue boxes, no inventory, no evidence list; only block-sandbox screens use a cursor.

**Mechanics**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| M1 | Third-person camera | Fixed follow camera | 70 | Works; add a close-up camera. |
| M2 | Walk and run | Walking sim body | 70 | Add run (clips exist). |
| M3 | Driving | None | 5 | Vehicles are 0-10 per the digest. |
| M4 | Foot chase | Walking sim bot A* | 30 | Needs a fleeing AI. |
| M5 | Gunplay and fistfights | Sandbox bow and melee | 15 | First person only. |
| M6 | Scene search with pickup | Walking sim pickups | 50 | Add evidence list. |
| M7 | Notebook | Sandbox bag screen (cursor) | 25 | Needs a list screen in the walking sim. |
| M8 | Question list | None | 5 | Needs a dialogue screen. |
| M9 | Three-answer interview | None | 0 | Needs a state machine plus evidence use. |
| M10 | Face tells | Looking head on actors | 20 | Add eye and brow poses. |
| M11 | Intuition points | Sandbox xp counter | 20 | Reuse a counter. |
| M12 | Case rating and rank | Achievements counters | 40 | Data plus a star screen. |
| M13 | Street crimes | None | 0 | Needs triggers and enemies in a level. |
| M14 | Collectibles | Walking-sim pickups | 80 | Data only. |
| M15 | Open city | Endless chunk world | 20 | No towns or roads. |

**AI things**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| A1 | Truthful witnesses | Wandering creatures | 10 | Needs dialogue data. |
| A2 | Withholding witnesses | None | 0 | Same engine as A3. |
| A3 | Lying suspects | None | 0 | New interview engine. |
| A4 | Guilty suspect | None | 0 | Part of A3. |
| A5 | Partner | Sandbox pet follow | 40 | Reuse follow. |
| A6 | Fleeing suspects | Passive flee 2.2x | 50 | Needs routes and caught check. |
| A7 | Street-crime criminals | Ranged creature | 40 | Sandbox only. |
| A8 | City pedestrians and traffic | Villager stroll | 30 | Walking sim creatures only wander. |

**Features and layout**

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| F1 | Case chain of sites | `next` level chain | 55 | Loads levels in order. |
| F2 | Desk progression | Level chain | 40 | Data plus a gate rule. |
| F3 | Hub town | Endless world | 20 | Needs a built town. |
| F4 | Scene sites with props | Fixed level items | 80 | Props exist (`desk`, `filing_cabinet`, `bed`). |
| F5 | Dialogue and menus UI | One text label | 10 | New UI. |
| F6 | Music and ambience | Two loops | 50 | Add moody loop. |
| F7 | Save and rating | Level reached only | 30 | Add case results. |

Counts: mechanics 15, AI 8, features 7 = 30. At 80 or more: 2 of 30 (7%).

## 9. To build (everything under 80)

Code
1. **Interview engine** (lifts M8, M9, M10, M11, A1-A4): statements with truth state, three answers, evidence-backed accusation, intuition points, tell flags.
2. **Dialogue and notebook screens** (M7, M8, F5): text box, answer buttons, evidence list, cursor input.
3. **Evidence pickup and clue buzz** (M6, F1).
4. **Fleeing AI with routes** (M4, A6).
5. **Case chain, rating and save** (F1, F2, M12, F7).
6. **Vehicle driving** (M3) and street-crime triggers (M13, A7): large; cut for a first version.

Model / art
- Face poses for tells (M10); town set (F3); evidence props (notebook, letter, key).
- picture wanted: a close-up face showing three tells, to check readability at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia L.A. Noire (release, desks, intuition one per rank to 20, star ratings, chases, collectibles, case counts of cut and DLC cases); a web-search summary of reviews and guides (answer names, evidence for Lie, pool of up to five points). Giant Bomb was not read.
- Still from memory: foot and shooting numbers, health model, scene-search buzz, case count per desk, case length, save model, branching consequences, exact tell list (all marked above).
- Sources disagree on the intuition pool; five was used.
- Our side from `WHAT_WE_HAVE.md` only; no code opened.
- Owner decision: the face-reading idea is the game's trademark; we kept the mechanic and changed the look and names.
