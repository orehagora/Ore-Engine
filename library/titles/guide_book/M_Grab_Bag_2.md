# M: Grab Bag (part 2, M18-M31)

Source videos: 034, 035, 036 (episodes M18 to M31).
The second half of the Grab Bag is mostly stories: how the Brawl team was formed, his rare belongings, his game storage, a live orchestra playthrough and a farewell to Satoru Iwata. Mixed in are some rules that matter for making games: keep a game's core rules the same from version to version and follow the genre's standard conventions (the Tetris guidelines); mix borrowed elements into one coherent whole; put secrets in, but never make them required; turn any game into a race with a shared start and a clear goal; remember that old games were drawn for CRT screens (safe area, dithering, no lag); and fix broken code before tuning numbers. Several episodes are only about his work habits or history; they are tagged or noted as such.

## M18: The Team Behind Smash Bros. Brawl
Source: video 034, 00:17 to 06:31.

**M18.1 A new version must bring new content, not the old content plus one new feature.**
- Why: Iwata's fallback plan was Melee's 26 fighters untouched with online play added. Sakurai's reaction: that did not sound like a new title.
- Planning: list what is new in the content (characters, stages, modes), not only the new features. If the only change is one added system, the plan is a port, so call it a port.
- Check: Does the plan add new content, rather than only one new system on top of the old content?
- Note: in this repo, accuracy to the original game wins. This rule applies to modes and extras we add, not to changing what the original had.

**M18.2 When you put elements from many games together, keep the whole thing coherent and fun.**
- Why: Zelda producer Eiji Aonuma said Smash works because Sakurai packs in elements from many games and still makes the result coherent and fun. He said a Smash without that spirit was not worth making.
- Planning: when a prompt combines sources ("A in B"), write down the single set of rules, controls and look that everything borrowed must follow. Note anything borrowed that breaks it.
- Stitching: borrowed characters, items and stages use the same physics, hit rules, HUD and art style as the host game. Nothing keeps its own separate logic.
- Check: Do all borrowed elements follow one shared rule set and visual style?

**M18.3 Have the director write the design documents and get the original owners to agree to each borrowed character before the team starts.**
- Scope: team/process (not scored)
- Why: between E3 and the October start he wrote the design documents and pitched each character to its original creator. The team of over 100 people then started from a finished plan.

## M19: Guidelines
Source: video 034, 06:54 to 09:30.

**M19.1 Keep a game's core rules and controls the same in every version.**
- Why: old Tetris games each had their own controls and rotation rules, so each one felt a bit different. Changing the rules in every new game makes it harder to play.
- Planning: for a series or a game with several modes, keep one control scheme and one set of core rules. Each mode changes only its goal or setup.
- Check: Do controls and core rules stay the same across all modes and versions of the game?
![Older Tetris games each had their own rules](images/034_s00473.jpg)

**M19.2 Follow the standard conventions of the genre so players can rely on them.**
- Why: the Tetris guidelines (first published in 2002) are the same all over the world. They fix the 7 shapes and their colours, the number of pieces in the Next queue, each piece's rotation point, the ghost piece that shows where the piece will land, and a limit on lock delay.
- Planning: in the research phase, list the genre's standard conventions (preview, landing shadow, colour coding, timing limits) and how the original game handles each one. Follow the original first, then the convention.
- Stitching: make the HUD previews and landing shadows show exactly what will happen. The Next queue shows at least 2 and no more than 6 pieces, and the ghost piece sits exactly where the piece will land.
- Check: Does the game include the standard conventions of its genre (as the original uses them), shown correctly on screen?
- Examples: "Infinity": rotating or sliding a piece after it touches down resets the lock delay. In some versions you could stall forever; current guidelines limit how long you can keep doing this.
![Infinity: lock delay reset by rotating or sliding, now limited](images/034_s00444.jpg)
![Next queue: at least 2, no more than 6](images/034_s00483.jpg)
![Ghost piece shows where the block will land](images/034_s00490.jpg)

**M19.3 Check platform, age-rating and storefront rules early, so you do not have to cut a planned visual or feature late.**
- Scope: team/process (not scored)
- Why: rating, platform, online-service and company rules can block something you meant to include. Players then blame the creator, because they do not know your hands were tied.
- He also says rules should allow some leniency, because the goal is to make something good. Even Tetris allows exceptions for arcade games where making money is harder.

## M20: Show and Tell: Some Rare Belongings
Source: video 034, 09:49 to 14:08.

No game-design rules. He shows one-of-a-kind items: a Wii Remote engraved with his Mii, a 3D-printed Pit and Palutena figure made as a reference for a festival float, signed games and artwork, an Xbox 360 faceplate with his name on it, and his Sega Associate Planner Certificate No. 004. He won the certificate in the late 1980s with a proposal for something like an action-based Active Time Battle system. He also mentions Sega keeping an After Burner cabinet working by 3D-printing new parts.

## M21: Game & Watch Designs
Source: video 034, 14:28 to 18:32.

**M21.1 When you recreate an original game's look, work from its real source material.**
- Why: for Mr. Game & Watch and Flat Zone X, the Smash team was given the original LCD pattern sheets to use as reference.
- Planning: for each screen or character you recreate, list the reference images (original sprites, sheets, screenshots) it will be built from.
- Check: Does every recreated character and screen in the plan name the original reference it is built from?
- What the sheets show (seen in the frames, not something he says): an LCD game is one sheet where every possible pose of every character sits in its own fixed slot and never overlaps another. Movement is a jump from slot to slot. Games shown: Fire, Ball, Flagman, Manhole, Helmet, Chef, Oil Panic, Donkey Kong, Green House, Lifeboat, Pinball, Mario's Cement Factory and Mario's Bombs Away. He says they are fun just to look at and show the ingenuity of that era.
![Lifeboat LCD pattern: every pose in a fixed slot](images/034_s01060.jpg)

## M22: Creators Change, Too
Source: video 034, 18:50 to 20:56.

No game-design rules. Many developers leave the game industry partway through their careers, and many go on to succeed in other fields. He asks fans not to call them washed up, since everyone has the right to choose their own path. He points out that he started this YouTube channel himself.

## M23: Long Ago, Numbers Were Used to Draw Pixel Art
Source: video 034, 21:19 to 25:03.

**M23.1 Draw sprites on a grid first, then turn them into data.**
- Scope: team/process (not scored)
- Why: on early-1980s microcomputers there were no graphics tools. You drew on graph paper, then counted out the values. One hex digit holds 4 pixels (0 = empty, F = all filled), so two digits make one 8-pixel row and eight rows make an 8x8 sprite. His example sprite is 18, 7E, 5E, FF, FF, 7E, 7E, 18.
![An 8x8 sprite written as hex values](images/034_s01419.jpg)

**M23.2 In a sprite with a tiny palette, keep one colour index for transparency.**
- Why: stacking two 1-bit layers gives four combinations per pixel. On the NES that meant three colours plus transparent, with index 00 as transparent.
- Planning: for PS1-style indexed textures and sprites, reserve index 0 for transparency and plan the art around the colours left.
- Check: Do the low-colour sprites use one reserved transparent index, not a colour that happens to match the background?
![Two layers give 3 colours plus transparent](images/034_s01473.jpg)

**M23.3 Compress runs of repeated data.**
- Scope: team/process (not scored)
- Why: writing "0x8" is shorter than writing 00000000 (run-length compression). He adds that entering data is much easier today, but modern graphics are far more demanding, so there is no comparison.

## M24: Turning Gift-Giving into a Game
Source: video 034, 25:20 to 27:14.

**M24.1 Turn team giveaways into small competitions with changing rules.**
- Scope: team/process (not scored)
- Why: he gave spare games, hardware and merchandise to the team by lottery. People signed up on the daily report page. Winners were decided by rock-paper-scissors, by fighting in the Smash game they were making, by Samurai Kirby, or by whoever pulled off a hard trick first. Sometimes the winner was whoever posted closest to 0 seconds past the minute, with the rule kept secret. It broke the ice, and anyone who had fun counted as a winner. He sees birthday gifts from the team as proof of a good relationship between director and team.

## M25: A World Without Footprints
Source: video 035, 00:20 to 02:43.

**M25.1 When you study another game, play it with no outside information first and read other people's opinions afterwards.**
- Scope: team/process (not scored)
- Why: he plays games like walking on fresh snow. He avoids spoilers, trailers, strategy sites and Let's Plays, so his impressions are his own. He calls this the best way to study someone else's work.
- Planning (research phase): write your own first impressions of the original before reading guides, wikis or reviews. Keep the two apart in the research notes.

**M25.2 Make sure a first-time player can finish the game without a strategy guide.**
- Why: he plays blind and opens a strategy site only when he is truly stuck, as a last resort. The game itself has to get a blind player through. (This is drawn from his playing habits, not stated as a design rule.)
- Planning: for each progress gate, write down how a player who knows nothing learns what to do (on screen, a hint, level layout).
- Check: Can every gate be passed using only information the game itself gives?

## M26: 1986: The Year of Legend
Source: video 035, 02:59 to 07:33.

**M26.1 Put hidden things in the game for players to discover.**
- Why: in 1986 hidden characters and secret codes were very popular. They added to the surprise and joy of discovering the unknown.
- Planning: list a few secrets (a hidden item, a hidden route, a code) and where each one is. If the original has secrets, keep them all.
- Check: Does the game contain secrets that reward exploring?
- Examples: Castlevania's hidden items and the Konami Code in Gradius.
![Gradius: the Konami Code](images/035_s00405.jpg)

**M26.2 Keep secrets optional, and do not make the main path harsh for players who are not in the know.**
- Why: he says it must have been tough if you did not know the secrets. Games were also growing bigger and harder, and he remembers first-hand how harsh that felt (Atlantis no Nazo, Takeshi no Chousenjou).
- Planning: mark every secret as a bonus or a shortcut. Nothing needed to finish the game may depend on a code or a hidden trick.
- Check: Can the game be finished without knowing any secret?

**M26.3 Study the games that came before you, then make your own path.**
- Scope: team/process (not scored)
- Why: 1986 started The Legend of Zelda, Dragon Quest, Metroid, Castlevania, Kid Icarus, Bubble Bobble, Kunio-kun, Ganbare Goemon!, Valkyrie no Bōken, R.B.I. Baseball and more, and almost all of them later appeared in Smash in some form. Bigger storage (the Famicom Disk System, megabit ROMs) and fierce competition between console, arcade and PC games drove that rush of hits. In his words, our predecessors carved the path we walk, and now we must make a new one of our own.

## M27: Storage Tips
Source: video 035, 07:52 to 17:03.

**M27.1 Keep reference hardware and original games organised, labelled and ready to play.**
- Scope: team/process (not scored)
- Why: he stores cartridges in cassette cases, discs in non-woven fabric sleeves and cables labelled with a label printer. Two custom cabinets hold the current consoles behind one HDMI selector, with a power switch for each console. Old hardware he still uses at work, for example to capture footage for the channel. During Ultimate, models of the fighters were kept on display for the artists to use as reference.
- Applies here: keep captured reference footage and screenshots of each original game stored and labelled by game, so planners and judges can find them quickly.

## M28: Gameplay as Part of a Live Performance
Source: video 035, 17:23 to 24:12.

**M28.1 When a game is played in front of an audience, real risk of failure is what makes it thrilling.**
- Why: at PRESS START 2012 he played the Chapter 12 Air Battle of Kid Icarus: Uprising live with an orchestra. He used max Intensity 9.0, a weapon with average attack power and zero defence. A Game Over would stop the performance with no restart. The audience found it a real thrill, and he says the event was special because it happened live, once.
- Planning: for anything shown to viewers (the fake stream's auto-player), plan so the player can really fail, and so a failure is shown as it happens, not hidden or retried off screen.
- Check: Can the played run visibly fail, with real stakes, while viewers watch?
![Playing live while the orchestra performs](images/035_s01069.jpg)

**M28.2 In a section timed to music, make the part with variable length the sync point.**
- Why: Air Battles last a fixed five minutes, but this stage has a mid-boss, and the clear time depends on how fast it dies. The orchestra had to time their playing to the moment he beat it.
- Planning: when a stage is scripted to a music track, mark which parts have variable length (bosses, fights). Plan for the music to wait or change at those points.
- Stitching: tie the music cue to the "boss defeated" event, not to a fixed time.
- Check: Do music changes in timed sections follow the events that vary in length, rather than a fixed clock?

## M29: Turning Anything Into a Competitive Game
Source: video 036, 00:19 to 02:24.

**M29.1 Any single-player game can become a race: same game, same start, one clear win rule.**
- Why: he and his guests ran the same game on two screens, started at the same moment, and the first to fail lost, or the higher score won. This suits arcade games, where one mistake can end the run. In other games, set a goal, for example the first to beat three slimes in Dragon Quest.
- Planning: for a race or versus mode, state the shared start, the win rule (first to fail, high score, or first to reach a goal) and the round length. In this repo the other seat is always an AI.
- Check: Does the versus mode have a shared start and one clear, stated win rule?
![Same game, same start: first to fail loses](images/036_s00059.jpg)

**M29.2 Show each player how far the opponent has got.**
- Why: it sounds simple, but things get heated when you can see how far your opponent has got.
- Stitching: show the AI opponent's progress on screen at the same time as yours (a second view, a progress bar or a live score).
- Check: Can the player see the opponent's progress live during a race?
![Seeing your rival's progress makes it heated](images/036_s00099.jpg)

**M29.3 Keep rounds short, and move straight to the next one when a round is decided.**
- Why: once someone makes a mistake or wins, they jump straight into the next game, even if one player wants to keep going. You end up playing dozens of games. Nintendo World Championships: NES Edition does this in one package.
- Check: Does a round end as soon as it is decided, and lead straight into the next round?

## M30: CRT Displays
Source: video 036, 02:45 to 07:12.

**M30.1 Keep the HUD inside the title-safe area and the action inside the action-safe area.**
- Why: a CRT never shows the whole picture, so developers used a "safe area". Action stayed within 90% of the screen and text within 80%. The hidden edge sometimes showed scrambled characters or wrong colours, which did not matter at the time.
- Planning: lay out the HUD inside the central 80% and keep important action inside 90%.
- Stitching: a modern screen shows the whole frame, so the edge a CRT hid is now visible. Do not leave garbage at the edges; clean or mask the border. (This is our application, not his words.)
- Check: Is all HUD text inside the 80% title-safe area, with the frame edges clean?
![Action safe 90%, title safe 80%](images/036_s00378.jpg)
![Wrong colours at the edge, once hidden by the CRT](images/036_s00407.jpg)

**M30.2 Judge old-style pixel art and dithering the way it was meant to be seen, on a CRT.**
- Why: old games were made only with CRTs in mind, so they feel different on modern screens. A checkered pattern of pixels takes on a completely different texture on a CRT. CRTs are also brighter, and halation at high brightness is a look he loves.
- Planning: when the PS1 look uses dithering or checker patterns, check them through the engine's CRT-style output (or a CRT reference image), not only on raw pixels.
- Check: Have dithered textures been checked in a CRT-style view and found to blend as intended?
![Custom Robo V2: the same image on a CRT and on a flat screen](images/036_s00429.jpg)

**M30.3 Keep input lag as low as on a CRT: no extra buffering between the game and the screen.**
- Why: a CRT needs no buffer or image processor, so it responds fast. Score-chasers for classic games go out of their way to use CRTs. Game hardware also drew different pictures on the odd and even fields to get 60 fps instead of 30.
- Stitching: do not add frame queues or post-processing that delay the image. Keep the game's update rate the same as the original's.
- Check: Does a button press show on screen with no added frames of delay?
- Note: NES light guns worked like a camera. When the trigger was pulled, the screen went black and a white box was drawn over each target for 1/60 s. If the gun saw white, it counted as a hit. This is why light guns need a sensor bar on modern TVs.

## M31: Memories of Mr. Iwata
Source: video 036, 07:34 to 16:57.

**M31.1 Fix bugs in the code before tuning numbers; tuning cannot save broken code.**
- Why: late in Melee there were many bugs. Even with the parameters set correctly, mistakes in the code meant almost no amount of adjustment could make things turn out right, and Sakurai, who did the adjusting, was losing a lot of time. Iwata stepped in, worked through the other programmers' code with them and found the problems. Without that, Melee would probably not have come out in 2001.
- Stitching: when a mechanic feels wrong, first check that its code does what was meant (state, timing, collisions). Only then tune speeds, frame counts and damage.
- Check: Were a mechanic's known bugs fixed before its feel numbers were tuned?
![Bugs and crashes: no tuning fixes broken code](images/036_s00728.jpg)

**M31.2 Choose names and words that set the tone you want.**
- Why: Iwata picked "Brothers" for Super Smash Bros. The fighters are not brothers, but the word adds the nuance that they are friends settling a little disagreement, not simply fighting.
- Planning: check that the title, mode names and menu text give the tone the game should have (friendly, grim, silly).
- Check: Do the game's name and key wording match the tone the plan intends?
![Bros.: friends settling a little disagreement](images/036_s00700.jpg)

**M31.3 Leaders should trust the director with content, step in to help when problems come up, and talk to people one to one.**
- Scope: team/process (not scored)
- Why: Iwata never told him how to make his game content. He stepped in to help teams when problems came up, stayed calm and analytical instead of getting angry, valued one-on-one talks with staff, and sent invitations himself. Iwata also wrote code for the prototype that became Smash (Dragon King: The Fighting Game). The rest of the episode is personal memories: HAL's rebuilding after its near-bankruptcy, Kirby's Adventure, Iwata Asks, Nintendo Directs and his last meeting with Iwata in January 2015.

## Fun-score checklist
1. M18.1 Does the plan add new content, rather than only one new system on top of the old content?
2. M18.2 Do all borrowed elements follow one shared rule set and visual style?
3. M19.1 Do controls and core rules stay the same across all modes and versions of the game?
4. M19.2 Does the game include the standard conventions of its genre (as the original uses them), shown correctly on screen?
5. M21.1 Does every recreated character and screen in the plan name the original reference it is built from?
6. M23.2 Do the low-colour sprites use one reserved transparent index, not a colour that happens to match the background?
7. M25.2 Can every gate be passed using only information the game itself gives?
8. M26.1 Does the game contain secrets that reward exploring?
9. M26.2 Can the game be finished without knowing any secret?
10. M28.1 Can the played run visibly fail, with real stakes, while viewers watch?
11. M28.2 Do music changes in timed sections follow the events that vary in length, rather than a fixed clock?
12. M29.1 Does the versus mode have a shared start and one clear, stated win rule?
13. M29.2 Can the player see the opponent's progress live during a race?
14. M29.3 Does a round end as soon as it is decided, and lead straight into the next round?
15. M30.1 Is all HUD text inside the 80% title-safe area, with the frame edges clean?
16. M30.2 Have dithered textures been checked in a CRT-style view and found to blend as intended?
17. M30.3 Does a button press show on screen with no added frames of delay?
18. M31.1 Were a mechanic's known bugs fixed before its feel numbers were tuned?
19. M31.2 Do the game's name and key wording match the tone the plan intends?
