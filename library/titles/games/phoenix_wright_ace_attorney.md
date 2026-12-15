# Breakdown: Phoenix Wright: Ace Attorney (2001 GBA, 2005 DS; single player, the first game)

Facts come from Wikipedia's article, the Wikibooks gameplay guide for the first game, and a search summary (fan wiki text; the fan wikis themselves were not reached). Items marked (memory) were not found.
Our project facts come from `library/titles/WHAT_WE_HAVE.md` only. Edition: the first game. Psyche-Locks, the Confidence Gauge and the Magatama belong to later sequels and are left out.

## 1. Core idea

You are a defence lawyer. Each case has two kinds of day: an investigation, where you walk between places, examine things, talk to people and collect evidence, and a trial, where witnesses give testimony that you must break. In cross-examination you press a statement for more detail, or present a record item that contradicts it. Mistakes cost marks; lose them all and the client is found guilty. What cannot be removed: a testimony made of short statements, a record of evidence you can present, a small stock of mistakes, and a story where one contradiction at a time unravels the truth.

## 2. Mechanics

**View and control**
- **Investigation view (cursor picking)**: first-person still scenes with a cursor you move over the picture; the cursor shows an Examine option when something can be inspected (looked up).
- **Trial view (fixed camera)**: third-person fixed shots of the bench, the defence table and the witness stand, cut by who is speaking (looked up in outline: third person).
- **Controls (new mechanic)**: touchscreen or buttons; left/right through statements, Press and Present buttons, a button to open the record (looked up).

**Investigation commands** (looked up; no penalty, you cannot lose here)
- **Examine**: pick a spot; gives text or adds an item to the record; many spots must be examined before a day can end.
- **Move (new mechanic)**: travel between listed places; some places open only from others or only after a condition; new people and items can appear.
- **Talk (dialogue choices)**: choose a topic with a person present; covered topics get a red check; presenting items can unlock new topics.
- **Present (present evidence)**: show any record item to anyone present, with no penalty; sometimes needed to advance.
- **Day end (level clear)**: the day ends automatically once all needed steps are done and the next trial begins.

**Trial commands** (looked up)
- **Testimony**: a witness gives a list of statements; the list loops while you cross-examine.
- **Press (testimony)**: ask for more on one statement; almost no risk; some statements must be pressed to move on; pressing can add new statements.
- **Present (present evidence)**: show a record item against one statement to expose a lie; a wrong item or wrong statement costs a mark.
- **Judge and prosecutor questions (dialogue choices)**: at set points you answer by a multiple-choice menu or by presenting an item; a wrong answer costs a mark.
- **Penalty (game over)**: five exclamation marks shown at the top right; each severe mistake removes one; at zero the judge gives a guilty verdict and you restart (looked up on Wikibooks and a search summary; one fan source describes a percentage gauge, treated as unreliable).
- **Verdict (level clear)**: a trial ends with a verdict when the last contradiction falls.

**Court Record** (looked up)
- Two sections: Evidence and Profiles; eight entries a page; an entry has a short description; some can be "checked" for a closer look; openable in both modes.
- Entry cap per game: a search summary hints at a limit of eight but did not confirm it (memory).

**Structure and saving**
- **Cases (level select)**: five in the DS edition; four in the GBA original, the fifth was added for the DS (looked up). The first four are played in order, then can be replayed in any order; the fifth unlocks after the main game.
- **Day pattern (new mechanic)**: each case alternates investigation and trial days; the first case has no investigation before its first trial, so it teaches the controls (looked up).
- **Days per case, statements per testimony, record items per case**: (memory: roughly 2-3 days per case, 3-8 statements a testimony, 10-25 items).
- **DS extras (new mechanic)**: fifth case with forensic tools (luminol spray, fingerprint powder, a blow into the microphone), rotating and zooming evidence on the touch screen, voice commands to press and present (looked up).
- **Saving (save slots)**: save at any time with Start/Enter and at the end of a chapter; load a save point or the start of the chapter (looked up).
- **Sound (music ambience)**: short music themes per mood, a shouted "Objection" and similar stings, text blip per character (memory).

## 3. Themes and features

- A near-future courtroom drama with light comedy and over-the-top characters; cases begin with a short cinematic of a crime.
- Mood swings: tense on a contradiction, silly on a witness's panic.
- Mostly still pictures, big expressive portraits, bright flat colours, text-heavy.
- A cast of recurring faces: an assistant who helps in the investigation, a rival prosecutor, a judge who is easily fooled.
- Modes: story cases only; a difficulty setting is not present (memory).

## 4. Level layout and count

- Layout style: a case is a short chain of days; each investigation day is a small graph of 3-6 locations linked by a Move menu (memory), each with several examine spots and one or two people; each trial is a courtroom with a witness stand, cut into stages (testimony, press, present, judge question).
- Counts: 5 cases (DS) or 4 (GBA) (looked up); locations per case (memory: 4-8); witnesses per case (memory: 2-4); a case runs 1-3 hours (memory).
- Order and gates: cases in order 1 to 4, fifth after; inside a case, new locations and topics open when an item is found or a topic is covered.
- Never copied: any actual case, plot, victim, culprit, contradiction chain, location set or testimony.
- Our version: 3 original cases of 2 days each, with a tutorial case; every contradiction chain written fresh.

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Case 1: one trial day in a courtroom interior, no investigation | 1 trial, 1-2 witnesses (memory) | about 30-45 minutes (memory) | the text box, testimony, Press, Present, the five marks, the judge's item questions; teaches the controls |
| 2 | Case 2: investigation days at an office interior and a few other places, then trial days | 2 investigations, 2 trials (memory) | 2-4 hours (memory) | the Move menu, Examine spots, Talk topics, presenting in the investigation, the assistant's hints |
| 3 | Case 3: a working film-lot style set of places, then trial days | 2 investigations, 2 trials (memory) | 2-4 hours (memory) | more locations gated by found items, witnesses who lie to protect someone |
| 4 | Case 4: a lakeside park and a few interiors, then trial days | 3 investigations, 3 trials (memory) | 3-5 hours (memory) | longer contradiction chains, the rival's counter statements; closes the GBA game |
| 5 | Case 5 (DS only, after the main game): police and office interiors, then trial days | the longest case; about as long as cases 1-4 together (forum claim) | 5-8 hours (memory) | forensic tools: spray, powder, microphone blow, turning evidence in 3D |

**Unit 1 for our build**: the first case, one trial day in a courtroom interior with one witness and 2 testimony rounds, about 30 minutes.

## 5. Everything with AI

Health class: not applicable; characters are not harmed. The "health" here is the player's five marks.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | The defence lawyer (player) | Walks nowhere by body: moves by menu; five marks; presses and presents; speaks the outbursts. | the player avatar [`s_pupil`] seen from behind |
| W2 | The judge | Opens and closes the trial; accepts or rejects objections; asks the player to back a claim with an item (wrong item costs a mark); gives the verdict at the end or when marks run out; is easily swayed by a contradiction. | [`s_wizard`] in robe and hat |
| W3 | The rival prosecutor | Presents the case; objects to the player's items; can derail with a counter statement; at times leaves his line of attack after a strong contradiction (scripted). | [`h_agent`] |
| W4 | Witness (each case, several) | Gives a fixed list of statements; exactly one or a few can be contradicted by a record item; presses give extra statements; a hit makes them break down and add a new testimony round; some hide the truth to protect someone. | [`h_civilian`], [`h_farmer`], [`s_chef`], [`s_worker`], [`s_cowboy`] (one body per witness, new names and faces) |
| W5 | The client / defendant | Appears in investigation talk (topics), is "questioned" through the player; scripted breakdown at the verdict. | [`s_gamer`] |
| W6 | The assistant | Gives hints in the investigation and sometimes in court; points at items; a topic helper. | [`h_trainer`] |
| W7 | Informant and bystander characters | Hold a fixed topic list; each topic unlocked by a record item or another topic; some refuse until shown a certain item. | pool of [`s_granny`], [`s_balding`], [`h_civilian`], [`h_healer`] |
| W8 | The cross-examination loop | Statements shown one at a time in order; looping; each statement tagged: "can be pressed", "contradicted by item X"; a counter of wrong tries. | new data and a new UI |
| W9 | The deceased (a body in the opening cinematic) | Appears only as a cinematic prop and a record profile. | [`coffin`] or a fallen [`h_civilian`] pose (new pose) |

## 6. Goals and achievements

- **Goal**: win each trial with a not-guilty verdict; finish all cases.
- **Win**: the last contradiction of a case's final trial falls and the verdict is not guilty.
- **Lose**: five marks gone in cross-examination, then restart from the last save or day start.

**Unit 1 must-complete** (each one a check can tell is done):
- Read the opening scene and reach the first testimony.
- Press at least one statement and get its extra line.
- Present the one item that contradicts the marked statement of round 1 (flag set).
- Answer the judge's item question correctly.
- Reach the not-guilty verdict of the first case with at least one mark left.

- Achievements (our own words): finish the tutorial case; get through a trial with no mark lost; present the first correct item; press every statement in a testimony; examine every spot in a location; talk through all topics of a person; solve a case without ever using Press only; finish case two; finish case three; complete all cases; finish with all five marks; lose a single mark only once in the whole game; read every record profile; present an item to a person who shouldn't know it; use a hint from the assistant; open every location in a case; replay a finished case; unlock the bonus case; finish a trial in under 15 minutes; present an item twice in a row correctly.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, the lawyer's name and look, spiky hair and blue suit | Our title; [`s_pupil`] body with new look |
| Every named character, the prosecutor, the judge, the assistant | New names and bodies (section 5) |
| Every case, its crime, culprit, evidence list and contradiction chains | Fresh cases written for us |
| The shouted catchphrases ("Objection" and the like) and finger-point pose | Our own words and gesture |
| The evidence and profile art; the record menu look | Our own icons and layout |
| Music and the sound stings | Our own tracks |
| The exclamation-mark penalty icon | Our own tokens (e.g. five stars) |

Not-allowed list for a building agent: no original case plots, names, evidence items or jokes; no tunes; no copied catchphrases; no same hair or suit design.

## 8. Match against what we already have

Base: screen mode (ui_hud_and_screen_mode) with the conversation system's visual-novel mode (dialogue_and_choices: text box that types out, name plate, choices, flag and item conditions, placeholder portraits) and the one flag store; the pack for the record. The walking sim with the cursor base (cursor_world_picking) would carry investigation scenes if they are 3D rooms. No base has a testimony loop or a present-against-statement check.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Investigation first-person still view | visual-novel mode `bg_image` (screen mode) | 50 | A still per place; hot spots new |
| M2 Cursor examine on spots | cursor picking (hover label, click selects a thing) | 60 | Examine text on click; in screen mode spots must be written |
| M3 Move-between-locations menu | screen mode button list with `need` | 50 | A place menu; scene swap new |
| M4 Talk topics menu | conversations: `choices` with `if` conditions and flags | 80 | Topics are choices; a done mark per topic |
| M5 Present an item to a person | conversations `need item:<id>` conditions | 50 | Pick-an-item panel new |
| M6 Court Record, evidence and profiles | pack bag and key items | 50 | Pages, descriptions and profiles new |
| M7 Examine evidence in detail | none | 5 | New |
| M8 Testimony list of statements | conversation `lines` with `next` | 40 | Looping list and per-statement tags new |
| M9 Press | conversation `choices` | 40 | Press as a choice per statement |
| M10 Present against a statement, contradiction check | none (conditions read flags and items only) | 25 | Data check new |
| M11 Five-mark penalty bar and game over | HUD widgets `icons` row, results panel GAME OVER | 70 | Five icons, a `lose` at zero |
| M12 Multiple-choice question | conversation choices (keys, 1-9, mouse) | 90 | As is |
| M13 Dialogue text box, speaker name, typewriter text | conversations text box (`speed` 40/s, name plate, log) | 90 | As is; 150-letter lines |
| M14 Portraits and expression sprites | visual-novel placeholder portraits (no expressions) | 30 | Portrait faces new |
| M15 Shout flashes, screen shake, effects | hurt flash only | 10 | New effects |
| M16 Day gating by flags | one flag store; talk `if` / `do` flag effects | 80 | Day ends when the flags are set |
| M17 Save at any time or chapter end | save slots, rule `anywhere` | 60 | Case state in flags; screen-mode slot untested |
| M18 Replay finished cases | `levels.json` (no level select) | 25 | Case select |
| M19 Forensic tools (DS case 5) | none | 0 | Left out first |
| M20 Verdict screen | results panel YOU WIN | 70 | Verdict words and art |
| M21 Sounds, stings, music | 54 sound ids, two loops | 45 | Add stings |
| M22 Pause menu | pause menu | 80 | Reused |
| M23 Controls and cursor input | screen mode keys and mouse | 50 | Press / Present keys |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| W1 Player avatar | streamer presets, `s_pupil` | 40 | Backview model, no movement |
| W2 Judge | `s_wizard`; conversation person with lines | 60 | Script in `lines`; portrait new |
| W3 Prosecutor | `h_agent`; conversation person | 60 | Same |
| W4 Witness with statements | `h_civilian` etc.; conversation person | 50 | Body and lines ready, statement logic new |
| W5 Client | `s_gamer`; conversation person | 60 | Same |
| W6 Assistant | `h_trainer`; conversation person, barks | 60 | Hints as `on` events |
| W7 Informants | people bodies; conversation people with gated topics | 70 | Topics behind `need item:` |
| W8 Cross-examination loop | lines + choices + flags | 30 | Loop and mark counter new |
| W9 The deceased pose | `coffin` | 40 | Pose new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 PS1 look | renderer | 100 | Already there |
| F2 Cast bodies | 53 people kit actors | 85 | Reuse, retint |
| F3 Courtroom set pieces | `podium`, `desk`, `bench`, `door` | 80 | Reuse |
| F4 Crime-scene interiors | `house_small`, props (no inside) | 50 | Rooms from boxes |
| F5 Case content, 3 cases | none | 10 | Writing task |
| F6 Auto-player | conversation auto-player (takes the choice that leads to its goal) | 40 | A search over statements and items needed |
| F7 Text legible at 276 x 191 | TV picture limit | 60 | Test font size |
| F8 Case chain in play order (units table, 5 cases) | level chain `next` | 50 | Cases as records in a chain; tutorial case first |

Counts: mechanics 23 + AI 9 + features 8 = 40 rows; at 80 or more: 8 of 40 (20%) (M4, M12, M13, M16, M22, F1, F2, F3).

## 9. To build (everything under 80)

**Code**
1. On the conversation base: portraits with expressions, a pick-an-item panel and the court record pages (M5, M6, M14, W2-W7; the text box, choices and flags already exist).
2. Investigation scene: fixed shot, cursor, examine spots, move menu, talk topics, present item (M1-M5, M3).
3. Court record UI and evidence data (M6, M7).
4. Cross-examination state machine: testimony list, press, present, contradiction check, five marks, verdict (M8-M11, M20, W8).
5. Case data and a per-case save, cases chained in play order (M17, M18, F5, F8).
6. Effects and sound: flashes, shake, stings (M15, M21).
7. Auto-player that walks a branch graph (F6).

**Model / art**
- Portrait faces with 4-6 expressions per cast member (M14).
- Evidence icons, profile cards, mark tokens.
- Courtroom and three location sets (F4).
- picture wanted: a 276 x 191 mock of the trial screen with text box, five marks and witness portrait.

## 10. Not verified

- Looked up: Wikipedia (five cases in the DS edition, case structure, penalty marks, Court Record in outline, DS additions, platforms and years); Wikibooks gameplay guide for the first game (five marks, eight entries per page, press, present, investigation commands, saving); a search summary (penalty rules, a possible limit of eight evidence items).
- Still from memory: days per case, statements per testimony, record size per case, locations and witnesses per case, run length, sound design, no difficulty setting.
- Our project: only `WHAT_WE_HAVE.md` read.
- Owner call: the whole objection-style crossing of testimony is the game's trademark; kept as mechanics, with different words and pose. Also, the GBA release is said to have four cases and the DS five; the breakdown covers the DS content.
- A page contained no instructions aimed at us.
- Deepen pass 30 Nov 2026: one web search (summaries from Wikipedia, Gamezebo, GameSpot user reviews, a Steam forum) for case lengths: case 1 is a short tutorial, later cases 1-2 hours or more, the DS fifth case about as long as the others together (forum claim), the whole game 12-20 hours. New (memory): unit minutes (30-45 minutes, 2-4, 3-5, 5-8 hours), the kind of place of cases 2-5, investigations and trials per case. Section 2 names tagged with catalogue words. Rescored 21 rows against WHAT_WE_HAVE's conversation system, cursor picking, HUD widgets, results panel, flag store and save slots (M1-M6, M8-M14, M16, M17, M20, M23, W2-W8, F6; 10% -> 20%); added F8; section 8 base line corrected (dialogue boxes now exist).
