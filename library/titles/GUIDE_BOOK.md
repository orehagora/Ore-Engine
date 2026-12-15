# Guide book

The game-design rule book for Ore Engine games, taken from the owner's playlist of 39 videos by Masahiro Sakurai ("Masahiro Sakurai on Creating Games", category compilations A to N, 254 episodes). Treat it as close to a bible: every game plan and every stitch should follow it. **Accuracy to the original game wins** where the two disagree, especially for less successful games; when a rule is set aside for accuracy, write down which rule and why.

663 rules in 15 chapter files under [guide_book/](guide_book/), with 470 screenshots from the videos in [guide_book/images/](guide_book/images/).

## Who uses it, and when

| Phase / role | What to do with the book | Chapters to read first |
|---|---|---|
| **Planning** (writing the game plan) | Follow each rule's **Planning** line. The plan must name its risk/reward per main action, reward table, difficulty curve, first three minutes, every non-control moment, timings in frames, HUD contents and sound priorities. | B, C, D, N, then J, I |
| **Stitching** (linking animations, HUD, mechanics, AI, physics) | Follow each rule's **Stitching** line: hit-stop, shake, effects, animation timing, camera, UI feedback, sound order. | G, H, F, J, I, K (K06 knockback), B |
| **Fun and clean up** | Game feel pass: hit stop, screen shake, squash and stretch, effects, sound, quick retries. | H, G, B, D |
| **Fun monitor** | Score the plan (Planning phase) and the stitched build (Stitching phase) with the checklists, as below. | All scored checklists |
| **Fable (judge)** | Check each piece of work against the rules for its area and cite rule codes in judgements (e.g. "fails H04.2"). | The chapter for the work being judged |

## How the fun monitor scores

Each chapter ends with a **Fun-score checklist**: one yes/no question per scored rule, with its rule code.

1. For the plan or build being scored, answer every check: **yes = 1, partly = 0.5, no = 0**. Mark a check **n/a** when it cannot apply to this game (no combat, no music, etc.) or when accuracy to the original overrides it; give the reason.
2. Chapter score = points / applicable checks, as a percentage. Overall score = all points / all applicable checks.
3. Report the overall score, each chapter score, and every **no** with its rule code and a one-line fix, in a **Guide book score** section of the title's plan. Fixes for B (Game Essence) and H/G (effects and animation feel) come first.
4. **Pass mark: 80% overall and no unfixed no in chapter B**, at both the Planning and the Stitching gate. Below that, Fable routes each failed check to its owner and the monitor re-scores those checks. Full procedure: [docs/PLAN_FAST_GAMES.md](../../docs/PLAN_FAST_GAMES.md#the-fun-monitor).
5. Rules tagged `Scope: team/process (not scored)` are left out of the checklists: they are how to work, not how the game plays.

## Chapters

| Chapter | Videos | Episodes | Rules | Scored checks | What it covers |
|---|---|---|---|---|---|
| [A: Work Ethic](guide_book/A_Work_Ethic.md) | 001–003 | 23 | 30 | 10 | Player first, one clear concept, keep testing fun; mostly process |
| [B: Game Essence](guide_book/B_Game_Essence.md) | 004–007 | 29 | 65 | 62 | **Core chapter.** Risk and reward, push and pull, stress and release, difficulty peaks and valleys, quick retries, balance |
| [C: Planning & Game Design](guide_book/C_Planning_and_Game_Design.md) | 008–011 | 30 | 80 | 73 | Specs in frames, rewards and reward tables, first three minutes, character traits, CPU AI, accessibility |
| [D: Design Specifics](guide_book/D_Design_Specifics.md) | 012–013 | 18 | 64 | 61 | Hit stop (8 techniques), controls, camera, concrete feel details |
| [E: Team Management](guide_book/E_Team_Management.md) | 014–015 | 15 | 22 | 10 | Bug testing, balance from many matches, watching new players; mostly process |
| [F: Graphics](guide_book/F_Graphics.md) | 016–018 | 20 | 64 | 60 | Readability, sense of scale, colour, silhouettes, each area its own look |
| [G: Animation](guide_book/G_Animation.md) | 019–020 | 18 | 52 | 51 | Attack frame timings (startup/recovery table), overshoot, snappy interpolation, damage poses |
| [H: Effects](guide_book/H_Effects.md) | 021–022 | 11 | 48 | 48 | Hit marks, explosions in stages, screen shake sizes, effects during hit stop |
| [I: Audio](guide_book/I_Audio.md) | 023–024 | 14 | 34 | 29 | Sound priority order, battle music tempo, hit sounds vs hit stop, voice |
| [J: UI](guide_book/J_UI.md) | 025–026 | 15 | 47 | 47 | Menus, HUD readability, loading screens, text and fonts |
| [K: Programming & Tech](guide_book/K_Programming_and_Tech.md) | 027–028 | 9 | 28 | 16 | Knockback parameters (K06), tuning values outside the code, debug modes |
| [L: Marketing](guide_book/L_Marketing.md) | 029–030 | 9 | 14 | 6 | First impressions match play, demos that show every move |
| [M: Grab Bag, part 1](guide_book/M_Grab_Bag_1.md) | 031–033 | 17 | 27 | 15 | Input lag, offering something fresh, Famicom and original Kirby lessons |
| [M: Grab Bag, part 2](guide_book/M_Grab_Bag_2.md) | 034–036 | 14 | 28 | 19 | Game & Watch, playing blind, CRT-era presentation |
| [N: Game Concepts](guide_book/N_Game_Concepts.md) | 037–039 | 12 | 60 | 53 | How his own games' concepts were built (Kirby, Smash, Kid Icarus and more) |
| **Total** | 39 | 254 | **663** | **560** | |

## Rule format

Rule codes are `<episode>.<n>`, e.g. **B01.1** = episode B01, first rule. Each rule has: **Why**, **Planning**, **Stitching** (when it applies), **Check**, his examples and numbers, and screenshots where a picture is needed to understand it. A few rules are the chapter writer's application of his advice to this repo (the auto-player, AI-only second seat, PS1 presentation); those say so in the rule.

## How it was made

Videos downloaded at 360p; the English subtitles are burned into the picture, so one frame per second was read by OCR into timestamped transcripts, and 8 writers each read every line of their videos, opened the frames wherever the talk referred to a picture, and wrote the rules in their own words. Working files (videos, frames, transcripts, tools) are in `work/guide_book/` (not committed). Known gaps: wordless montage stretches (Smash stage reel in F06, effects slow-motion in video 021, concert footage in M16 and M28) give no rules beyond what the narration says.
