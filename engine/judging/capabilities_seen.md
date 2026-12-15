
**MUST HAVES**
- During gameplay outside of menus it must always reach a targeted 90fps never dipping below 60fps.
- It should have the ability to live compile and live load new features as it gets introduced and built. 

**Workflows**

This will be only if we havent generated the prompt before, otherwise we always generate what has been made before unless we hit the refresh button.

**Room/Streamer**
We will generate once a ps1 style version of the prompt given to us. I gave the exact prompts already before. We will then use the ore engine to model or find models that fit each asset that we need to make our character. 

**Game**

**Matching workflow (required for every new game, 14 Dec 2026)**
Every full game starts from the matching system in `library/matching/`. No game is planned or built without it.
1. The prompt goes to Ore Matcher, our own local AI (`tools/ore_matcher/`, weights in `work/local-ai/ore-matcher/`). It is a small model we made and trained ourselves on the answer keys and the per-title mechanic breakdowns. It decides the route and returns the weighted mechanic vector, the closest answer keys and the closest titles.
2. Known prompt (the title or one of its aliases is in our lists): Judge writes or reuses the answer key from facts about the original, a fresh blind matcher writes its output without seeing the key, and `library/matching/score.py` scores it. Every section must reach 100, fun at least 80. Misses become lessons in `LESSONS.md` and the matcher runs again.
3. Unseen prompt (never heard of): the closest answer keys from Ore Matcher are handed to the blind matcher as worked examples, and its mechanic vector is the starting list.
4. The build uses only the passed matcher output. Coding, modelling, sound and stitching follow it.
5. After each game, the passed output and any new or corrected key are folded back into Ore Matcher's training (`retrain`), so it gets better with every game.

**Pre plan phase**
This is where we get a broad understanding of what the game is. If the prompt is already matching to an existing game it will take the facts for all the pre-requisites from its answer key. If it isn't a matching prompt to the game list then it will see which games from the game list closely relate to this prompt, using Ore Matcher's closest answer keys and titles (see the matching workflow above). We will then determine game size, length, mechanics genre's, art direction, and anything else that needs to be established as a base for that genre.

**Training an matching**
This phase is the matching workflow above. There is no research phase: everything about a known game is already known by the LLM, so no web research, videos or screenshots are gathered. Judge writes the answer key from that knowledge, and this is where the core game loop is understood. Understanding the key characteristics about the game. This is about pure factual information on the game. Understanding its game descriptions. Knowing about every level, every cutscene, every dialogue, every item, every piece of gear, everything. Starting from a broad understanding all the way down to the per item level. This will be understanding the mechanics in every area, level, or run. This will be knowing which npcs, assets and characters go where and say what. This will be a broad understanding of the game as a whole. These facts become the game's answer key, and the blind matcher must reach the key (100, fun 80) before planning starts. The passed result then trains Ore Matcher.

**Planning phase**
Here is where we take the passed matcher output and its answer key and make an exact plan on how the games and levels will look. This is where we generate a "ps1 style" reference image for every asset. This is where we generate all the missing information the answer key does not name. If the key says 500 items but only names 20 we generate the rest knowing the exact ways and patterns in the key. This is where we break open worlds down into small chunks and defining rules for every chunk, we define procedural worlds to understand what and where each area or location is generated when, or define the layout and mechanics introduced in each level. This is where we understand the entire ruleset of the game and start generating the rest of the game that is missing. Where we need the mechanics to be inline with the original mechanics as much as possible and are introduced at the same time as possible. This is where we decide the flow between menus and create guides on how each menu will be laid out. This is where we understand all the narration, cutscenes, dialogue, and any text needed. The planning phase is where we layout all the achievements and requirements for all these achievements if its not already been established. This is where we get rules for how to generate new items, characters, levels, areas if we want to expand the game in any way. This is where we use the rules in the answer key to create and generate near exact replicas of areas that play nearly exactly as if its found in the original game. Its not about copying but rather being able to expand upon the knowledge that we know. This is where we determine the animations for every character, the length of every level, the effect and uses for every item.

**Modelling, HUD, Coding, Animation Phase**
This will be the phases where all we are interested in is purely copying what the planning phase is giving us. For the coding we will just code up all the missing mechanics needed. For the animation phase this is where we start generating the animation rigs for each character and just linking them when the model is complete. This is where we start using codex for HUD generation using the plan to create all the items needed for the HUD. This is where we use the reference sheets the planning phase gave us to model all the assets, characters, and layouts needed to make all the 3d models in the game. 

**Stitching phase**
This phase is in charge of hooking everything up together. Giving all the animations to the models that need them. Linking the buttons in the huds to do what they are needed to do. Giving the characters the mechanics and ai they need to function. Giving the level the mechanics they need to work and giving the player and player ai the mechanics they need to play the game. This is all about just linking and matching everything to the right place. Giving physics to items that need them, and collisions to items.

**Fun and clean up phase**
This is where we do a run through sped up by the ai player character to find any bugs. This is making sure that trigger boxes are not infinitely small by having small alterations and using the ai player to make slight alterations to positioning and still being able to trigger things. This is making sure the game is actually made playable for a  human not just an ai. This is about making sure pixel perfect jumps are still possible to the pixel but not having all the triggers and end of level gates be one tiny position you need to stand on. This is also about giving visual and audio effects to make the game look nicer and more alive. Adding in squash and stretch to games that require it and making the game feel more alive with more interactive and visual feedback. This is also the stage where we use the guide book to understand what makes things feel more interesting. adding screen shake when relevant, hit stuns and pauses. Everything needed to make a game feel responsive and fair. This is mostly about making the game as human playable as possible without ruining the core fun of the game.

**AI PLAYER**

The AI Player should be fully capable of earning every achievement in the game however the AI wishes to do so. This does not mean testing if the AI can do everything but rather improving the AI agent if it gets stuck or cannot progress. If there has been no progress on its given target achievement meaning that its not getting closer at all within 5 minutes then we will have to rethink how the AI is working to go towards its goal. Progress doesn't necessarily mean getting closer to the achievement for example if its a rare drop it needs to collect but haven't collected it in 5 minutes its still making progress by killing the mob that drops this. It's only not making progress if its stuck in a wall and cannot move or isn't killing the mob at all and doing other things non related. Its fine if it thinks we should gear up in order to beat that unit. It should just be clear what its trying to do to achieve that goal and if its completely unrelated then we should be able to change it. You will always display the goal the AI is working towards and how it plans to achieve that goal in every moment. 

The AI player should automatically take control if the user has not interacted with the game in over 5 minutes. The only exception is during cutscenes or times when its obvious the user is still playing but maybe thinking or planning. You will at least give a 1 minute warning to let the user know and then a 20 second countdown, so at least the player can move the mouse or do an action to prevent this. You can change this 5 minute rule depending on the game.

**User**

The user should be able to make corrections in all aspects of creating the game, streamer, or room.

GAME EDITING

LEVEL
There should be a list of levels/maps/puzzles that are categorised per prompt as well as a general section that are just general premade level layouts and states which games use those premade level or map layouts. I'd like in the engine to be able to edit these around similar to how I edit the room area around. When editing it should show me the reference images for the level layout and show me the highest scoring assets related to making the level in that order.


**GUIDE BOOK**

https://www.youtube.com/watch?v=ZTK6RJWQd6k&list=PLgKCjZ2WsVLRTyQdpuEsCm0Lde5bO2WUv this is a collection of videos that is from a highly respected game developer. He posted videos about game design feel and everything that makes the game much better. I want you to go through and download all the videos in this playlist. Then watch each video one by one transcribing and understanding everything he is saying with visual reference images for you. You need to write down these rules in a guidebook md where you will use this when coming up with the game plans as well as when stitching the games together. I want during these 2 processes to have one extra agent monitoring the plan as well as the stitching phases to score on how much fun the game will be using this guidebook. I want the fable agent in charge of judging to constantly be checking and judging your work with the help of this guide so at the very least everything will be interesting. Have this book as somewhat of a bible but obviously since our goal is to make every game as accurately as possible there will always be exceptions especially on games that are not really successful.