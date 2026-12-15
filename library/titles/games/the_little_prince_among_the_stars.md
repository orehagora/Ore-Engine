# Breakdown: The Little Prince: Among the Stars (2026, browser 3D, single player)

**INSUFFICIENT INFORMATION.** Almost nothing about the mechanics is public in a form that can be read. This file records
what is known and what is not. The depth floor does not apply.

Facts came from the game's own landing page (littleprince.dev, text read from its page source), the entry on the
awesome-rea-games list (data only), and web-search summaries of a news article and a tutorial site (the article itself
refused automated reading). Nothing was played; the game needs WebGPU and a computer.

## 1. Core idea (known, thin)

A 3D browser game of the novel's journey from planet to planet. You walk the little prince round his own small planet
(past volcanoes and a flower), then go on to other planets in turn where the book's characters wait. The page says the
journey begins on a planet "scarcely bigger than a house". The game was built quickly (reported 16 days) with AI help
and AI-made 3D models.

## 2. Mechanics

Known only: walking a character on small spherical planets, clicking to begin, chapters per planet (the loader says
"this chapter"), several languages (English, French, Spanish, German, Portuguese, Chinese, Japanese, Korean), desktop only.
Everything else (controls, jumping, tasks, dialogue system, interactions, failure) is **not known**.

The known ones as named items (sources in section 10):
- **Walk on a small round planet (new mechanic)**: the traveller walks right round a tiny spherical world; the first one is "scarcely bigger than a house" (official page).
- **Opening cutscene (cutscenes)**: a short scene plays before the first walk (one review).
- **Chapters, one per planet (new mechanic)**: each planet is a chapter loaded on its own (the loader text; the developer says chapter files are large).
- **Planet-to-planet travel (new mechanic)**: after one planet the journey goes on to the next, where a resident waits (review).
- **Click to begin (new mechanic)**: a click starts play (official page).
- **Languages (subtitles language)**: eight languages on the official page (a tutorial site lists three; sources differ).
- **Desktop browser only (new mechanic)**: needs WebGPU, recent Chrome or Edge, no WebGL2 fallback (developer, via a tutorial site).

## 3. Themes

Storybook, starry space, small planets. Tone: gentle, reflective (from the book's premise).

## 4. Level layout and count

Not known. Reported only as a chain of planets, one per chapter; the number is not stated.

**Units in play order** (the original's own units, as far as sources tell; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The traveller's own tiny planet (outer space: a small planet among the stars) | one sphere "scarcely bigger than a house" | not stated | the opening cutscene, walking round, volcanoes, a flower |
| 2 | Further planets in turn, one per chapter (outer space planets) | number not stated | not stated | one resident from the story on each |

**Unit 1 for our build**: unit 1, the starting tiny planet in outer space, a sphere about 10 m across, about 5 minutes in our build (our own target; the original's play time is not stated anywhere).

## 5. Everything with AI

Not known. The characters of the book wait on their planets (reported); how they act is unstated. They all fall under the
must-be-redesigned list below.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The flower on the first planet | Stays in one place on the home planet (review); anything more is not known | new model: a tall glass bloom under a dome |
| E2 | A resident waiting on each later planet | Waits on its own planet for the traveller (review); talk or tasks not known | our own residents from the finished people models (`h_*`, `s_*` bodies), one a planet |

## 6. Goals and achievements

- **Goal**: travel from planet to planet and meet who waits on each (reported journey; the tasks are not known).
- **Win**: not known (presumably reaching the last planet; a guess).
- **Lose**: not known; none reported.

**Unit 1 must-complete** (each one a check can tell is done):
- Watch or skip the opening cutscene.
- Walk once right round the first planet.
- Walk past the volcanoes and stop by the flower.
- Leave the first planet for the next one.

Achievement kinds (our words; built only from the reported journey):
1. Walk once round the first planet.
2. Stop by the flower on the first planet.
3. Reach the second planet.
4. Meet the resident of a planet.
5. Finish a chapter.

## 7. What must be renamed or redesigned

| The original's own | Our replacement |
|---|---|
| The book's title and the little prince | an original small traveller with another name |
| The book's characters (the rose or flower, the fox, the king, the lamplighter and the other planet dwellers) | our own set of characters on small planets, different roles and looks (from finished people and creature models) |
| The book's story, quotes and the pilot framing | our own short story |
| The planet set and scenes taken from the book | our own planets (rules only: small spherical worlds, one resident each) |
| Key art and logo | our own |

Not-allowed list: no book characters, no book text, no key art, no planet-for-planet copy.

## 8. Match against what we already have

| Item | Closest thing we have | Score | Note |
|---|---|---|---|
| Walk on a small spherical planet | walking sim on flat ground | 15 | round-planet gravity is not there |
| Planet-to-planet travel | level chain `next` | 40 | |
| Characters waiting to be met | conversations base (`"talk"` people, walking sim) | 70 | what they say is ours to write |
| Languages | extras_a `language` (logic only, not wired) | 20 | |
| Opening cutscene | cutscenes base (`"scenes"`) | 85 | as is |
| Click to begin | main menu | 80 | as is |
| Chapters, one per planet | level chain `next` | 40 | no record uses `next` yet |
| Desktop browser only | none (our engine is a desktop program) | 0 | not needed |
| E1 The flower | a placed prop | 50 | a new model |

9 rows, 2 at 80 or more (22%) (was 4 rows, none at 80 or more, before the 30 Nov 2026 rescore).

## 9. To build

Code: spherical gravity and walking (lifts walk on a planet 15); a chapter chain with a record per planet (40); language strings (20). Model / art: planets, characters.
The owner needs to supply the actual game idea; with nothing documented, a writer would be inventing mechanics.

## 10. Not verified

- 30 Nov 2026 deepen pass: one web search (summaries of a korben.info review in several languages and an aiidelist.com tutorial) and one read of that tutorial's page (aiidelist.com): an opening cutscene, walking round the first planet past volcanoes and a flower, other residents waiting on their planets, announced 13 Oct 2026 by its developer, recent Chrome or Edge with WebGPU and no WebGL2 fallback, chapter files large; no planet count, controls, goals or play time anywhere. Added: seven named known mechanics in section 2, the unit table (2 rows) and unit 1 line (our own size and minutes, marked as ours), two numbered section 5 rows, Goal/Win/Lose, the unit 1 must-complete list and five achievement kinds built only from the reported journey, five section 8 rows; rescored one stale row (characters: the conversations base now exists). The file stays INSUFFICIENT INFORMATION.
- Read: littleprince.dev page head and language text; the list entry.
- Web-search summaries only (could not read the article: it refused): creator based in Singapore, WebGPU needed, 16-day build, planet-to-planet.
- A tutorial site calls it "Across the Stars", so the title differs by source.
- Page text addressing me: none seen.
- Not known: everything under sections 2, 4, 5, 6.
