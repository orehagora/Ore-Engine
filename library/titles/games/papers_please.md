# Breakdown: Papers, Please (2013, single-player document-inspection job sim, story mode plus endless modes)

Facts looked up: Wikipedia article (release, awards, features, endings, endless modes, consequences) and web-search result summaries of the game's fan wiki, which refuses automated reads. Our side from `library/titles/WHAT_WE_HAVE.md`.
"(memory)" marks numbers I could not confirm. Many exact rule values (document lists per day, pay and rent tables) are not confirmed, so the rule structure is described rather than the numbers.

## 1. Core idea

You are a border-checkpoint inspector in a fictional drab dictatorship in 1982. Each in-game day a queue of travellers hands you papers; a rule sheet, which grows longer every few days, tells you what a valid person must have. You compare the papers against the rules and against each other (names, dates, photo, stamps, fingerprints, scanner) and stamp APPROVED or DENIED, or order an arrest. Each correct person earns a little money; mistakes earn warnings and then fines. At night you spend your pay on rent, food and heat for your family, and sickness costs extra, and debt ends the game. Moral pressure comes from the gap between the rule and the person in front of you (a desperate spouse, a bribe, a terrorist). What cannot be removed: the desk with a stack of papers and a rule book, the time limit per day, the rising rule list, and the family budget that makes mistakes hurt.

## 2. Mechanics

### Camera and view
- **A fixed desk view**: first the booth window with a queue outside, then a desk with the traveller's papers; you drag papers across the desk. No camera movement.
- **Day screen**: a summary of the day, then a budget screen at night.

### Movement
- None. All play is by mouse: drag documents, click stamps and tools.

### Combat
- None. There are armed guards who may shoot a terrorist, and you can order an arrest; the guard's response is scripted. A bomb attack can happen at the checkpoint (a scripted event; memory: it injures a number of guards and queue people).

### Resources and crafting
- **Money per person**: each correctly processed traveller earns 5 credits (from a search summary; confirm in memory: pay may differ by version).
- **Citations**: protocol violations get a citation faxed after the traveller leaves; the first two in a day are warnings and unpaid-for; afterwards each is fined (example seen: 5 credits).
- **Bribes**: some travellers offer money to let them through, or inform on others; accepting risks prison.
- **Rent, food, heat, medicine**: each evening you choose what to pay for; food and heat are optional but going without causes family illness, and medicine costs extra; debt ends the game (the exact prices are not confirmed: memory).
- **Family**: spouse, child, uncle, mother-in-law (memory: five dependants) who each have needs and can get sick or die; their count changes the budget.
- **Tools on the desk**: rule book, bulletin, interrogation (ask questions), request missing papers, fingerprint comparison, a full-body scanner (shows weapons or contraband), stamps (approved/denied), and a booth drawer for the papers. A later update adds a transcript tool (memory).
- **Documents** (memory, not confirmed in detail): passport; entry permit; work pass; identity supplement; identity card; diplomatic authorization; vaccination or health certificate; asylum grant; access permit; ticket or other travel paper; each has a seal, name, photo, issuing city, number, expiry date.
- **Rule growth**: day by day: first only the home country's passports; then entry permits from other countries; then work passes, identity cards, diplomatic papers, vaccination, fingerprints, scans; new rules also deny a nationality for certain days.
- **Discrepancy kinds** (memory-based list of what you check): wrong name, wrong date of birth, wrong gender, wrong height or weight, wrong city, wrong issuing city, expired date, wrong seal, wrong photo, missing document, wrong country, mismatched number, forged stamp, contraband on the scanner.

### World rules
- **Day length**: the workday is limited by real time (memory: about 6-8 real minutes of clock per day), and the number of people you can process depends on how fast you work.
- **Story**: 31 days of story mode (from several fan sources via search; one source claims 32), with twenty endings that depend on your choices, including aiding or betraying a rebel group (the EZIC), arrests, bribes and fleeing to a neighbouring country.
- **Scripted characters**: a fixed cast appears on certain days (a smuggler, a husband/wife pair, a foreigner who needs a pass, a rebel contact, a spy, inspector, guards).
- **Endless modes**: unlocked by finishing one of the endings (a code shared by all copies is quoted by a fan source); three game types (Timed, Perfection, Endurance, each with its own scoring) times four rule sets = 12 combinations (from a search summary).

### Saving and UI
- **Saving**: automatic at each day's start (memory); you can restart the day (memory).
- **Platforms and dates**: Windows and OS X August 8 2013; Linux February 2014; iPad December 2014; Vita December 2017; Android and iPhone August 2022.
- **Scores**: Metacritic 85 (PC) and 92 (iOS); sales 5 million by its tenth anniversary.

## 3. Themes and features

- **Tone**: bureaucratic dread, grey and olive 1980s-eastern-bloc look, dark satire; small human moments.
- **Moral choices**: obeying a rule against what is humane; the family budget forces trade-offs.
- **Rule discovery**: each new rule is a mini puzzle.
- **Story branches**: rebels, the state, an escape route.
- **Endless play** after the story.
- **Many travellers as one kind of pattern**: see section 5.

## 4. Level layout and count

- **Layout style**: a single border booth and its desk throughout; the "levels" are days, not places. Each day changes the rule sheet and which characters turn up.
- **Counts**: 31 days (story), 20 endings, 7 countries (the home country and 6 neighbours: memory, confirmed in part: Kolechia, Obristan, Antegria, Impor appear in the search results), 3 endless game types x 4 rule sets = 12 endless modes.
- **Progression and gates**: days unlock more document types and checks; the day number gates the scripted storylines (a rebel contact appears at a set point, the ending is decided on the last days).
- **Run length**: a story run is about 6-8 hours; one day about 8 minutes of play (memory).
- **Pacing**: day 1 easy; a new rule or tool roughly every 2-4 days; the last days are crowded with consequences.

## 5. Everything with AI

There are no enemies. The "AI" is a stream of travellers, a few scripted people and the guard. Replacements: every character is a new person-model built for us (not the streamer presets, not our creatures), with a five-word look; behaviours below are the mechanics the queue must keep. Entrants are grouped by what is wrong with them.

### Regular entrants (patterns)

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Honest traveller, all papers right | Walks up, presents papers, waits, leaves on APPROVED; protests politely if denied; pays 5 credits on correct handling. | **Pass-holder** (new model: plain coat, neat hat). |
| E2 | Honest but missing a document | When asked, goes away and returns with the paper or says he does not have it; may argue. | **Pass-holder, forgetful** (new model: bag under arm). |
| E3 | Wrong detail: name, birthday, gender, height, weight, city | Presents a paper with one differing field; denies it is wrong if asked; correct action is deny and cite the field. | **Slip** (new model: nervous, collar high). |
| E4 | Expired paper | Presents a paper past its date; sometimes pleads. | **Late-comer** (new model: carries a clock). |
| E5 | Forged or wrong seal or stamp | Looks normal; seal differs from the rule book image; deny. | **Forger** (new model: ink-stained fingers). |
| E6 | Wrong photo (face does not match) | The face differs from the passport photo; deny. | **Mask** (new model: fedora, tilted). |
| E7 | Stolen identity | Passport is real but the person is not; fingerprints or face fail. | **Double** (new model: twin of a pass-holder). |
| E8 | Wrong country or banned nationality | Honest but from a country banned today; denies, or pleads with a story; rule changes by day. | **Foreign-bound** (new model: foreign coat colours). |
| E9 | Contraband smuggler | Looks normal; the full-body scan shows a hidden item; the correct reaction is to deny or arrest. | **Hidden-pack** (new model: bulky layered coat). |
| E10 | Terrorist or attacker | Appears in the queue; may run, throw something, or shoot; the guard responds; some days a bomb ends the day. | **Spark-thrower** (new model: all black, hooded). |
| E11 | Wanted person on a bulletin | Name or face matches a wanted notice; correct action is to detain; can run. | **Fugitive** (new model: torn sleeve). |
| E12 | Asylum seeker or refugee | Has no valid papers but a story; you may let them through at a risk (a citation), or not. | **Plea** (new model: worn blanket cloak). |
| E13 | Bribe-giver | Slides money across the counter; accepting gives credits and a risk; the behaviour is to wait for a response. | **Slipper** (new model: smiling, hand under hat). |
| E14 | Informer / rebel contact | Gives you a message or a code word (the rebel group); may become an ending branch. | **Whisperer** (new model: scarf over face). |
| E15 | Diplomat / official with special papers | Has diplomatic papers; may be impatient; failing them gets a citation. | **Envoy** (new model: sash, medal). |
| E16 | Travelling couple, family, mother-with-child | Two or three in a row sharing papers; a husband and wife may be separated by rules. | **Pair** (new model: two coats, one umbrella). |
| E17 | Sick or injured traveller | Needs vaccination or health papers; may collapse. | **Cough** (new model: bandaged hand). |
| E18 | Performer, merchant, worker | Work-pass checks; reason for visit matters; length of stay check. | **Trader** (new model: pack on back). |
| E19 | Pushy or panicking traveller | Presses forward, may leave the line, may reach for the booth; a guard intervenes. | **Barger** (new model: wide-armed, loud). |
| E20 | Special event guests (a prize, a lottery winner, a celebrity) | Scripted day-specific entrants with hand-written rules. | **Guest** (new model: bright ribbon). |

### Fixed staff and scripted cast

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| S1 | Border guard (armed) | Stands outside; reacts to arrest orders; shoots a runner; can be wounded; a guard can be hurt or killed by an attack. | **Gate keeper** (new model: long coat, rifle on shoulder). |
| S2 | Superior inspector / supervisor | Appears in some days to praise, scold or make an offer; story-linked. | **Chief clerk** (new model: tall, grey, clipboard). |
| S3 | Family members (the player's) | Passive; their health and needs shift with each evening's budget; may die; endings use their state. | **Household** (new models: four small figures in the home room). |
| S4 | The rebel organisation messenger | A set character on set days; gives a task; can be betrayed. | **Whisperer** (see E14). |
| S5 | Radio / newspaper / ministry notices | Text only; set the day's rules. | Text only. |

## 6. Goals and achievements

- **Goal**: get through the days without being fined into debt, keep the family alive, choose an ending. **Lose**: debt, the family all dying, arrest or being killed. **Win**: one of 20 endings; "best" ones depend on helping the rebels and rescuing your family.
- **Achievement kinds** (our wording): 1. finish your first day; 2. process a full queue; 3. never get a citation in a day; 4. survive each week; 5. take a bribe; 6. refuse a bribe; 7. detain a wanted person; 8. let a refugee through; 9. catch a smuggler with the scanner; 10. catch a double with fingerprints; 11. stop an attack; 12. keep your family healthy; 13. finish with every ending kind (twenty); 14. help the rebels; 15. betray the rebels; 16. escape the country; 17. finish endless in each type; 18. finish a perfect run; 19. beat a timed day; 20. unlock the hidden mode.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Papers, Please", the booth, the stamp graphics | Our own title; our own booth and stamp art |
| The country names, the capital and cities, the flag, all fictional place names | Our own made-up places in `library/` |
| The rebel group and its name, the state's name | Our own organisation names |
| Specific characters (named scripted people, the player's family, the inspector, the guard) and their dialogue | New characters; our own lines |
| Story days, event sequences and the 20 endings text | Our own story shape and a different number of endings |
| The exact document designs, rule sheets, day-by-day rules, penalty and rent tables | Our own documents, our own rule tables in data |
| Music and the sounds | `sounds.json` |
| The 1980s-bloc visual theme | Our PS1 palette |

Not-allowed list for a building agent: no copy of the country list, document layouts, day rules, character cast, dialogue, endings, music, art; keep the mechanics (compare papers to a rule list, a clock, a budget).

## 8. Match against what we already have

Base it would run on: none. Nearest is the **block sandbox's cursor screens** (bag and crafting grid with a cursor stack, trade list; `hud.cpp`, `crafting.cpp click`), the only cursor play in the project. The walking sim has none. WHAT_WE_HAVE says card, board, strategy, puzzle and point-and-click games score low everywhere.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Fixed desk view and mouse | sandbox screens (cursor) | 20 | A full-screen cursor mode with no world |
| 2 Drag papers on a desk | cursor stack in crafting grid | 30 | Free drag and snap-back |
| 3 Rule sheet that grows by day | none | 5 | Data per day |
| 4 Document rendering with fields | text and 2D drawing (`hud.cpp`) | 25 | Generate a paper image from a record |
| 5 Compare-and-decide loop with stamps | none | 5 | Approve/deny buttons and a result checker |
| 6 Time limit per day | none (no timer in HUD) | 10 | Clock and end-of-day |
| 7 Payment and citations | stats only | 10 | Counters and money |
| 8 Evening budget (rent, food, heat, medicine) | hunger and heal logic | 15 | A screen of choices; debt check |
| 9 Family with health | none | 5 | Characters with simple state |
| 10 Interrogation | `trade list` text screen | 15 | Question list + answer lines |
| 11 Fingerprint and scan tools | none | 0 | Overlay panels |
| 12 Bribes and moral events | none | 0 | Event scripts |
| 13 Scripted story days and endings | `next` chain, achievements | 15 | Day data with branching flags |
| 14 Endless modes and scoring | none | 5 | Random day generator |
| 15 Arrest and guard response | none | 5 | Scripted cutscene |
| 16 Explosion or attack event | boomer area attack (sandbox) | 10 | Scripted screen event |
| 17 Save per day | sandbox save | 45 | Per-day JSON |
| 18 Achievements and endings list | `achievements.cpp` | 55 | Data for stats |
| 19 Pause and options | `pause_menu` | 85 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E2 Honest travellers | villager walk AI (3D) | 15 | Queue walker and a 2D figure |
| E3-E7 Wrong-detail / forged / mismatched | none | 5 | Generator that corrupts a field of a valid record |
| E8 Banned nationality | none | 5 | Rule flag |
| E9 Smuggler (scan) | none | 5 | Hidden-item flag |
| E10 Attacker | boomer lethal blast | 10 | Scripted |
| E11 Wanted person | none | 5 | Bulletin match |
| E12 Asylum seeker | none | 5 | |
| E13 Bribe | trading swaps | 10 | |
| E14 Rebel contact | none | 5 | |
| E15 Diplomat | none | 5 | |
| E16-E18 Couple, sick, worker | none | 5 | |
| E19 Pushy traveller | none | 5 | |
| E20 Special guests | none | 5 | |
| S1 Border guard | hostile creature AI, not scripted | 10 | |
| S2 Superior | none | 5 | |
| S3 Family | villager / pets | 10 | |
| S4-S5 Messenger and notices | HUD message | 20 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 31 days with rising rules | level chain `next` | 10 | |
| F2 Single booth scene | fixed level with a goal | 20 | |
| F3 Twenty endings | `achievements.cpp` | 15 | |
| F4 Seven countries and document sets | none | 0 | |
| F5 Twelve endless modes | none | 0 | |
| F6 Moral tone / satire | none | 0 | Writing |

Counts: mechanics 19 + AI 18 + features 6 = 43 rows. At 80 or more: 1 (pause/options, row 19); share about 2%.

## 9. To build (everything under 80)

Code:
1. **Cursor-only desk mode**: full-screen mouse game with drag, snap, stamp buttons, tool panels (lifts mechanics 1, 2, 5, 10, 11).
2. **Document model and generator**: a record per traveller with fields, a rule-checker that knows what is wrong, and a corruptor that plants one error (mechanics 3-5, E3-E9).
3. **Day clock, pay, citations, evening budget, debt end** (6-9).
4. **Rule schedule data per day** and a day-loader (3, F1).
5. **Scripted events**: arrest, attack, scripted characters, branching story flags, endings (12, 13, 15, 16, E10-E14, F3).
6. **Endless random-day generator and scoring** (14, F5).
7. **Per-day save** and day restart (17).

Model / art: new queue people (about 20 looks, varied by head and coat swap), a **Gate keeper**, a **Chief clerk**, a family set, a booth, desk, stamps; picture wanted: one desk layout at 276 x 191 showing three documents and two tool buttons so text can be read.
Note: text at the TV size must stay readable; the documents may need a zoom button.

## 10. Not verified

- Looked up: Wikipedia (release, awards, sales, features, tools, endings, endless modes, day limit by real time); web-search summaries of gameplay sites for payment per entrant (5 credits), the two free citations, rent/food/heat and medicine, the 31 days with 20 endings, and the 12 endless combinations.
- Not reachable (refused): the fan wiki on Fandom; speedrun.com; Giant Bomb. So the exact rule tables, document lists, rent prices, number of family members, the seven countries' complete list, the day-length in minutes, the guard and attack details, and the unlock code are from memory or search snippets only.
- Edition: the 2013 release; later updates (a transcript tool, more endless) are named only in passing.
- Our side from WHAT_WE_HAVE only; no code opened.
- Flag for owner: the whole game is a morally charged satire; the replacement keeps mechanics but changes the setting and names.
