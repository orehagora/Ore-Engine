# C: Planning & Game Design

Source videos: 008, 009, 010, 011 (episodes C01 to C30).
This chapter is about the decisions made before anything is built: how time is measured (frames), how fast the player gets to real play, what rewards pull them forward, how the small screen is used, how few controls a game really needs, how to find the fun in an existing game and rebuild it, how tutorials, praise, button feedback, story, cutscenes and the opening should work, how characters and CPU players are made distinct and fair, and how to respect the player's time. Most rules here belong in the **game plan**; the ones about feedback, frame timing, colour and CPU behaviour also apply when **stitching**. Accuracy to the original game wins where it disagrees: when the original opens slowly or hides its rewards, copy it, and use these rules to judge everything the original does not decide for us (menus, prompts, extra modes, CPU seats, options).

---

## C01: Frame Rates
Source: video 008, 00:32 to 04:00.

**C01.1 Measure all game time in frames at a fixed rate (60 per second unless the original is 30).**
- Why: distance = time x speed, so the frame is the unit behind every speed, jump and attack. 60 fps looks and controls smoother; 30 fps is still fine and common.
- Planning: write every timing in the plan as frames at the stated rate (e.g. "attack startup 15 f, active 4 f, recovery 20 f at 60 fps"). State the target frame rate once at the top of the plan, taken from the original game.
- Stitching: speeds and timers use the fixed step, never wall-clock per draw.
- Check: Does the plan state one target frame rate and give its timings in frames?
![30 fps vs 60 fps slow-motion comparison](images/008_s00094.jpg)

**C01.2 Keep game speed independent of how often the screen is drawn.**
- Why: a variable frame rate that draws fewer frames is not slowdown; the game should still run at the intended speed. His NES/SNES games counted screen interrupts as time, so the PAL (50 Hz) versions ran at 5/6 speed and everything felt slower.
- Stitching: the simulation runs on a fixed tick; drawing may drop frames without changing how far or fast anything moves.
- Check: If the frame rate drops, does the game still play at the same speed (no slow motion)?
![NTSC vs PAL: the PAL version ran 5/6 as fast](images/008_s00209.jpg)

---

## C02: Just Let Them Play!
Source: video 008, 04:12 to 06:41.

**C02.1 Make the player understand why the game is fun within the first three minutes.**
- Why: (arcade thinking) players judge a game fast; make them wait and they put it down.
- Planning: the plan names what the player is doing at 0:30, 1:00 and 3:00 from pressing Start, and the core mechanic must be in their hands by the three-minute mark.
- Check: Is the core mechanic playable within three minutes of pressing Start?

**C02.2 Put gameplay first; save long prologues and showy movies for later.**
- Why: a game that starts slow is starting on the wrong foot; players are left asking "what is the actual game like?" Video can be done by any medium; give them the fun only games can give.
- Planning: if a prologue is needed, open on a playable slice instead: a later part of the story, or a fight played as side characters, then tell the backstory afterwards (RPGs may need a little setup, but still lay it out so play comes first).
- Check: Does the first thing after the title screen put the player in control (not a long story sequence)?
![Opening battle played as characters other than the heroes](images/008_s00356.jpg)

**C02.3 Make tutorials part of the real game, not obvious practice.**
- Planning: see C10; teach inside the first level, not a separate drill.
- Check: Is the tutorial woven into normal play rather than a separate practice mode?

---

## C03: Keeping Rewards in Sight
Source: video 008, 06:54 to 08:53.

**C03.1 Always show the player how close they are to the next reward.**
- Why: Ys shows current EXP next to the EXP needed for the next level; every kill moves the number, showing how far you have come and how far is left. A clear objective keeps people playing.
- Planning: the HUD plan lists each progress meter (EXP / next level, coins / next unlock, parts / next upgrade) and where it sits on screen.
- Stitching: the meter updates the moment the reward is earned.
- Check: Can the player see, at all times, how far they are from the next reward?
![Ys: EXP 98/100 shown on the HUD](images/008_s00460.jpg)

**C03.2 Offer a few big, costly upgrades the player can save toward.**
- Why: in Faxanadu the shops have few items, all expensive, but each one is a large boost, so the player scrounges for money while thinking about the next piece of gear. Being generous with money and gear removes that fun.
- Planning: the economy plan names the next 2 to 3 purchases and their price in "how many minutes of play", so a target is always just within reach.
- Check: Is there always a known next upgrade that is worth saving for and reachable soon?
![Faxanadu shop: few items, high prices, big boosts](images/008_s00497.jpg)

---

## C04: Making a Living Making Games
Source: video 008, 09:09 to 12:45.

**C04.1 Learn by making a whole game yourself, then let people play it and act on what they say.**
- Why: building a game shows you the real problems and how to solve them; feedback either improves this game or the next one. Copying an existing game is fine to start, but an imitation will not set you apart: find your own appeal.
- Scope: team/process (not scored)

**C04.2 Have someone else play the build and use their reactions.**
- Planning: the plan includes a playtest step where someone who did not build it plays, and the findings go back into the fix list.
- Scope: team/process (not scored)

---

## C05: A Small Window Into the World
Source: video 008, 13:00 to 15:53.

**C05.1 Treat the screen as a small window and plan how much of it gameplay uses.**
- Why: a TV covers only about 30 degrees of the player's vision, far less than real life. A wide field of view squeezed into that window shrinks everything.
- Planning: the HUD/camera plan states the camera distance and field of view, and which parts of the screen are HUD vs play area; nothing permanent covers the middle.
- Check: Does gameplay get most of the screen, with HUD kept to the edges?
![The screen fills only about 30 degrees of vision](images/008_s00811.jpg)
![Same scene at 70 and 110 degree field of view](images/008_s00819.jpg)

**C05.2 Avoid viewpoints that waste the play area (e.g. a cockpit view as the default).**
- Why: a cockpit view feels realistic but leaves only a strip of screen for the road, so most racing games default to something else.
- Planning: default camera = the one that shows the most useful play space; immersive views are options.
- Check: Does the default camera show the play space clearly rather than a frame or dashboard?
![Cockpit view: the usable play area is the red box](images/008_s00851.jpg)

**C05.3 Make the things the player must hit or read big enough on screen.**
- Why: in shooters the screen is large but the target is tiny, which lacks impact. In Kid Icarus: Uprising he made enemies several times bigger than the player to make up for it (depends on the goal).
- Planning: give target sizes on screen (e.g. an enemy at normal fight range fills at least a set fraction of screen height); scale key enemies up when the camera is far.
- Check: At normal fighting distance, are enemies and targets large enough to read and hit easily?
![Battlefield 1: big screen, tiny target](images/008_s00910.jpg)
![Kid Icarus: Uprising enemies made several times larger than Pit](images/008_s00927.jpg)

---

## C06: The Potential of One Button
Source: video 008, 16:09 to 18:17.

**C06.1 Know the four kinds of one-button play: rapid tapping, timing, reaction, alternating (hold/release).**
- Why: Kirby minigames show each: tapping contests (tiring, out of fashion), Crane Fever and Megaton Punch (press/release at the right time), Quick Draw and Samurai Kirby (react to a signal; players can fake each other out), Egg Catcher (hold to catch eggs, release to avoid bombs). Just holding a button has little game essence and is now mostly used for confirmations.
- Planning: for each mini-game or action, the plan names which of the four kinds it is.
- Check: Does each one-button action clearly belong to tapping, timing, reaction or hold/release?
![The four kinds of one-button games](images/008_s00988.jpg)
![Egg Catcher: hold to catch, release to dodge bombs](images/008_s01059.jpg)

**C06.2 Do not add controls just because you can; the simplest scheme that feels right usually plays best.**
- Planning: list each input and what it does; any input that does not change how the game feels is cut or merged.
- Check: Does every control in the plan earn its place, with no extra buttons that add nothing?

---

## C07: Deconstruct, Analyze, and Rebuild
Source: video 008, 18:30 to 21:40.

**C07.1 Deconstruct: name the single part of the genre that is fun.**
- Why: copying something fun does not make it original; first find what actually makes it fun. His racing example: drifting.
- Planning: the research section names the one or two core fun actions of the original game in a sentence each.
- Check: Does the plan name the core fun action(s) of the game in plain words?

**C07.2 Analyze: explain why that part is fun, usually as risk and reward.**
- Why: a drift is fun because you lose control with walls ahead (risk), and if you clear the curve you come out ahead (reward).
- Planning: for each core action, write its risk and its reward.
- Check: Does each core action have a stated risk and a stated reward?
![Ridge Racer: losing control with walls ahead is the risk](images/008_s01183.jpg)

**C07.3 Rebuild: pay the reward when the risk is completed, not during it.**
- Why: a score bonus is meaningless, permanent power lets good players run away with it, so give speed, and give it after the curve is cleared, not throughout the drift. Combined with "charge up power" this became Kirby Air Ride: brake to start charging, slide through the curve, release at the end for a burst. One button, reached by this process, not by wanting to look different.
- Planning: each risky action's payoff is placed at its successful end (exit boost, finisher bonus).
- Stitching: the reward fires on the completion event, not every frame of the action.
- Check: Is the reward for a risky action given when it is completed successfully?
![Speed boost given after the curve is cleared](images/008_s01226.jpg)
![Kirby Air Ride: charge while turning, release for a burst](images/008_s01253.jpg)

---

## C08: Good Errands and Bad Errands
Source: video 008, 21:56 to 25:11.

Errands (being sent back and forth across the world) were mostly disliked in older games; modern games make them better with combat and foraging along the way. A plain "fetch herbs, come back, now buy a mortar in the next town" chain is dull. His five criteria:

**C08.1 Give fitting rewards for each errand: something useful in the game, or story that moves forward.**
- Check: Does every errand pay out something useful or advance the story?

**C08.2 Put frequent moments of joy inside a single errand (finds, fights, an unexpected twist).**
- Check: Does each errand have several small pleasing moments, not just the end reward?

**C08.3 Let the player choose their own route or strategy (safe and long vs risky shortcut).**
- Why: players feel better when they chose the way forward themselves.
- Check: Does the errand offer at least two ways to reach the goal?

**C08.4 Get the player out quickly once the deed is done (e.g. return them to town).**
- Why: like travel, the way home is less exciting than the way there; let them focus on the fun part.
- Check: After completing an objective, is the trip back skipped or made short?

**C08.5 Wrap the errand in mystery that hints at what comes next.**
- Why: "go buy me some meat" is dull; the same short walk becomes "look for a girl nobody has seen, while children are going missing, at the house with strange noises." Mechanically it is the same flag-setting errand.
- Planning: each errand in the plan has a one-line hook tied to the world.
- Check: Does each errand have a hook tied to the world, not a plain chore?

---

## C09: Learn to Count Frames!
Source: video 008, 25:27 to 29:04.

**C09.1 Use reference points to judge frame counts: 60 f = 1 second, 30 f = a "one-and" half beat, 15 f = half of that.**
- Why: frames are the basis of all movement; if you cannot sense their length you cannot judge speed, distance or bugs. Count "1-and-2-and-3" to get 30 f between beats; 20 f is a little past half of 30. Examples: Smash Attack input to release about 15 f; a standard Tekken kick startup about 15 f; Street Fighter II heavy punch startup a bit under half that.
- Planning: give action timings with these anchors so they can be checked by eye (and against footage of the original, which can be stepped frame by frame).
- Stitching: compare each action's timing to the plan by stepping frames; fix data when they differ.
- Check: Do the plan's action timings match the original's timings measured in frames?
![30 frames between beats when counting "1-and"](images/008_s01632.jpg)

**C09.2 Specify animations with poses and exact frame numbers.**
- Why: he directs the team with a poseable figure and precise frame assignments per move (see category G "Assigning Animations"); this needs a working sense of frames.
- Planning: the animation list gives key poses and the frame each happens on.
- Check: Does the animation list give key poses with frame numbers for each move?
![Animation list made with a poseable figure and frame assignments](images/008_s01715.jpg)

---

## C10: Making Tutorials Feel Natural
Source: video 009, 00:15 to 02:56.

**C10.1 Teach through real challenges the player overcomes, not dummy practice stages.**
- Why: players who go straight into the game are more engaged (Pikmin 3, Captain Toad). Since the 90s games built teaching into levels; Donkey Kong Country 3 even spells buttons out with bananas (a bit hard to notice).
- Planning: the first level's layout lists each new action and the obstacle that teaches it, in order.
- Check: Is every basic action taught by an obstacle in the real level?
![Donkey Kong Country 3: bananas spell out a button](images/009_s00068.jpg)

**C10.2 Show a control prompt at the moment it is needed and let progress require doing it.**
- Why: modern side-scrollers show the button on screen and you only move on by doing it; prompts can also sit on walls or in the UI.
- Stitching: prompts use the player's current bindings; every possible button icon must exist if controls can be remapped.
- Check: Do prompts appear in context, show the player's real binding, and gate progress until done?
![Ender Lilies: in-context attack prompt](images/009_s00085.jpg)

**C10.3 For movement skills, confine the player to a small space that needs the new skill to leave.**
- Why: Portal 2 and others do this. A short movie clip next to a new skill's description also works; letting players test skills before buying is often not worth the work, especially with load times.
- Check: Is each new movement skill introduced in a small space that can only be left by using it?
![Portal 2: a small room you leave by using the new skill](images/009_s00152.jpg)

**C10.4 Tutorials must not feel like work or slow down the start.**
- Check: Can a player who already knows the controls get through the teaching parts without waiting?

---

## C11: Praise the Player!
Source: video 009, 03:09 to 05:26.

**C11.1 Praise good play directly, beyond the expected items and progress.**
- Why: items and progress are what a game is expected to give; they do not say "well done." Smash cheers on big hits, KOs, the victory screen and a gasp on a close ledge grab; Kirby Air Ride has clapping at the end of a stage; Dynasty Warriors allies compliment your kill count; Forza gives a bonus for nearly everything, even crashing. These work: do not hold back.
- Planning: list the praise events (crowd sound, announcer line, bonus pop-up) and the actions that trigger them.
- Stitching: hook each praise cue to its trigger event (big hit, KO, near miss, clean section).
- Check: Do good actions trigger praise (sound, text or effect) beyond the normal reward?
![Forza: a bonus pops up for almost everything](images/009_s00286.jpg)

**C11.2 Make praise match and heighten what the player feels, even in unusual ways.**
- Why: Smash Ultimate adds confetti to the KO explosion: odd for the loser, but a colourful pat on the back for the winner. Avoid the most obvious way of saying it.
- Check: Is praise shaped to the moment (bigger for bigger feats) rather than one generic message?
![Smash Ultimate: confetti in the KO blast](images/009_s00303.jpg)

---

## C12: Don't Be Unresponsive
Source: video 009, 05:41 to 08:00.

**C12.1 Every button press should produce some reaction.**
- Why: play is a two-way flow: hands to game, game back to eyes and ears. Players press buttons because they want something; nothing happening feels lacking. During cutscenes, a press should at least bring up a skip prompt.
- Stitching: every bound input in every state (menus, cutscenes, idle, mid-action) gives a sound, animation or prompt, even if just a "can't do that" cue.
- Check: In every game state, does pressing any used button give visible or audible feedback?
![The two-way information flow between player and game](images/009_s00385.jpg)

**C12.2 Let more than one button confirm in menus; doubling up actions is fine.**
- Why: redundant buttons are better than buttons that do nothing; it also allows one-handed play. You need not assign every button.
- Planning: within the owner's fixed key set, menus accept more than one confirm key.
- Check: Do menus accept more than one confirm button?

**C12.3 Make it unambiguous whether a press registered.**
- Check: Is every accepted input clearly acknowledged (no "did that work?" moments)?

---

## C13: Game Writing is Unique
Source: video 009, 08:14 to 11:32.

**C13.1 Start with gameplay, not story; brief the player while they play.**
- Why: story can get in the way of people who want to play; skipping makes them fear missing key beats. In Kid Icarus: Uprising Pit runs through a door and play begins; the briefing happens during play. "Longer is better" is outdated.
- Planning: no pre-mission briefing screens; objectives are told by voice/text during the first moments of play.
- Check: Does each stage start in play, with any briefing given during play?

**C13.2 Tell the story from the main character's point of view; avoid long "meanwhile" cutaways to other characters.**
- Check: Does the story stay with the player character rather than long scenes about others?

**C13.3 Do not undo the player's victory in the following cutscene.**
- Why: winning a fight and then losing it in the cutscene negates the player's achievement and causes real stress.
- Check: After the player wins a fight, does the story respect that win?

**C13.4 Be careful removing party members or their items through story.**
- Why: works in other media, but in games it breaks party balance or takes items. You may break these rules on purpose for a memorable moment, knowing some players will be upset.
- Check: If a companion leaves, is the loss of their stats and items handled fairly?

---

## C14: The Fun in Picking Sides
Source: video 009, 11:49 to 14:01.

**C14.1 When players watch a contest, give them a side to root for.**
- Why: sport is exciting when you are invested in a team. Smash's spectator mode lets you bet a few points on a stranger; the points barely matter, but picking a side makes the match exciting. Known players make it stronger.
- Planning: any spectator or AI-vs-AI moment (e.g. watching CPU fighters, a tournament bracket) lets the player pick who to support first.
- Check: When the player watches a match they are not in, can they pick a side first?

**C14.2 Turn random draws into a small meaningful choice.**
- Why: offering two or three draws to choose from, with a reason the choice matters, means more than a purely random roll.
- Check: Where randomness hands out rewards, does the player get a meaningful pick between a few options?

---

## C15: Motion Sickness in 3D Games
Source: video 009, 14:17 to 17:26.

**C15.1 Reduce mismatch between what the eyes see and what the body feels.**
- Why: sickness comes from the eyes seeing motion the inner ear does not feel (car sickness in reverse). Strong on-screen inertia, shake and swaying cause it.
- Planning: list every camera motion effect (head bob, footstep shake, vehicle sway, camera lag) in the plan, each with an off switch.
- Check: Does every camera bob, shake and sway effect have an option to turn it off?
![Eyes vs inner ear: the cause of motion sickness](images/009_s00887.jpg)

**C15.2 Offer gentler options: no vertical footstep shake, a vehicle frame locked to the screen.**
- Why: the FPS option to remove footstep shake helps a lot; a cockpit frame that stays still (no inertia) helps too. A centre marker that shows the screen is still can help but is intrusive in the middle and weak at the edges.
- Stitching: camera effects read the comfort settings.
- Check: Can the camera run with no shake and no inertial sway?
![Footstep shake toggle (Resident Evil 7)](images/009_s00985.jpg)
![Static reference marks over a driving view](images/009_s01021.jpg)

**C15.3 Accept that a camera made to avoid sickness has little flair; keep the flair but make it optional.**
- Why: the more you remove, the less exciting the game looks. People who never get sick cannot test this well.
- Check: Are comfort options available without removing the default presentation?

---

## C16: Staying Organized with Hierarchical Outlines
Source: video 009, 17:39 to 19:46.

**C16.1 Organize specs and ideas as a collapsible outline (heading, sub-heading, details).**
- Why: like folders for text: e.g. fighter, then each special move, then its specs inside. Easy to keep clean and reorder. He used it to plan his whole channel. Clean it up before sharing.
- Planning: the game plan itself is laid out as an outline: game, then mode, then mechanic, then specs.
- Scope: team/process (not scored)
![Outline: fighter, then special moves, then specs](images/009_s01118.jpg)

---

## C17: Planning Your Game's Rewards
Source: video 009, 20:01 to 24:52.

**C17.1 Decide what rewards the game gives at the planning stage.**
- Why: you cannot reward players if you have nothing to give. A game without rewards or new developments is drab.
- Planning: the plan has a reward table: what is earned, how, and roughly when.
- Check: Does the plan list the game's rewards and when each is earned?

**C17.2 Prefer rewards that make the character stronger, if the game type allows.**
- Why: the most effective in-play reward: better gear with money, levels from EXP, skills from points, strong drops, chests, crafting. Not knowing which Kirby copy ability comes next keeps you going. Losing collected things can add depth (Bomberman).
- Check: Does the player regularly get something that makes them stronger or gives new options?

**C17.3 When power growth would break the game, reward with unlocks, collectibles and goals instead.**
- Why: in a fighter, levelling makes the "real" game start only at max level. Smash uses unlockable fighters earned by fighting challengers at a steady pace, trophies (great but costly to make), stickers and spirits (cheap, so many more), coins with nothing overpowered to buy, music and movies. Do not lock away things people want from the start (Smash cut back on music unlocks).
- Check: If the game is about fair competition, are rewards things other than raw power?

**C17.4 Add a visible goal board (a challenge grid) that shows what to work toward next.**
- Why: Kirby Air Ride's Checklist (later Smash's Challenges): clearing a panel reveals the conditions of the panels next to it. It is more about giving goals than rewards; goals and rewards are two sides of one coin.
- Planning: a challenge list with conditions per mode, revealed a few at a time.
- Check: Is there a list of optional goals that reveals new goals as old ones are cleared?

---

## C18: Avoiding Comparison
Source: video 009, 25:08 to 27:58.

**C18.1 When pitching a new game, do not sell it as "like game X."**
- Why: if it is that close, people will just play the original; only sequels should point to their predecessors. Comparisons also mean different things to different generations ("Mario" can mean the NES game, Odyssey or the character). Comparisons are handy to share information, but the best answer lies outside them.
- Scope: team/process (not scored)

**C18.2 Let the final product shine in its own way.**
- Why: in the proposal and the product, aim for something people cannot describe only by comparison.
- Scope: team/process (not scored). For this repo, accuracy to the original wins; own appeal is added through the parts we own (names, characters, maps; see C22).

---

## C19: Making Sequels
Source: video 010, 00:15 to 03:56.

**C19.1 Build the system first; content can only start once the system is solid.**
- Why: films make new content each time; games first need the underlying system and tools, which is a lot of work. A sequel reuses that and can spend the time improving the system or making more content. You often find what is fun only once the game is finished.
- Planning: the plan orders work so the shared mechanics are built and proven before levels and content are made (reuse existing engine mechanics; do not rebuild them).
- Scope: team/process (not scored)
![Workload: system first, then content; a sequel starts with the system done](images/010_s00072.jpg)

**C19.2 A sequel (or new version) must be clearly more fun and bigger than the last, not the same again.**
- Why: the same thing again sells about half as well; players feel they have already played it. The first game's quality decides how the sequel sells.
- Check: Does the new version offer something clearly new or better than the version it follows?

---

## C20: It's Easier If They Already Know
Source: video 010, 04:13 to 07:09.

**C20.1 Use the genre's standard controls and skip explaining what players already know.**
- Why: Western FPS games share one control scheme, so they do not explain "fire with R2" or ammo; at most an attack icon when the first enemy appears. Using de facto standards makes the handshake between human and computer warmer. Be aware some players are new to the genre.
- Planning: map the original game's standard actions onto the owner's fixed key set in the usual genre layout; only explain actions that are unusual for the genre.
- Check: Do the controls follow the genre's standard layout, with tutorials only for unusual actions?

**C20.2 Allow remapping where possible.**
- Why: designers once thought their controls were best; players want freedom to play their way. (In this repo the owner's fixed key set applies; remapping is only within it.)
- Check: Can the player change which key does what?

**C20.3 Odd controls can be fun, but only on purpose.**
- Why: a miswired Chelnov cabinet was strangely fun; too much standardisation can lose unique fun. (Aside, not a firm rule.)
- Scope: team/process (not scored)

---

## C21: Customization Lets Your Imagination Play
Source: video 010, 07:23 to 10:34.

The work of customizing (also weapon and skill selection) is part of the appeal, so the work itself must be fun and players must see what it will get them. Five points:

**C21.1 Illustrate the effect, not just the number (e.g. show the attack range).**
- Check: Does each customization show its effect visually, not only as a stat?
![Jets'n'Guns 2: weapon range shown in a test window](images/010_s00516.jpg)

**C21.2 Make pros and cons clear and options markedly different (wide but short vs narrow but long).**
- Check: Does every option have a clear upside and downside that differs from the others?
![Armored Core: clear stat lines per part](images/010_s00540.jpg)

**C21.3 Make selection easy: sorting, categories, distinct icons, and an "equip strongest" button.**
- Check: Can the player sort items, tell icons apart, and auto-equip the best gear?
![Megaton Musashi X: auto-equip presets](images/010_s00585.jpg)

**C21.4 Let players try changes immediately, ideally on the fly.**
- Check: Can a change be tested at once without leaving the menu for long?

**C21.5 Make the designs look cool (or cute); changing looks alone can be fun.**
- Check: Do customization options visibly change how the character or vehicle looks?

---

## C22: Crafting "Similar" Games
Source: video 010, 10:50 to 12:39.

**C22.1 If you make a game like another, add many kinds of appeal the original does not have.**
- Why: people will ask "why not just play the original?" You skipped the hardest part (designing the system), so make up for it elsewhere: not one extra, lots of them. Appeal is many-sided; it is not about beating the original. Imitating is fine at the start, but by the end it should offer something players cannot get anywhere else.
- Planning: for this repo's remakes, the plan lists what our version adds that the original lacks (PS1 look, our characters, our maps, the stream framing, extra modes), while keeping its mechanics accurate.
- Check: Does the plan list several things our version offers that the original does not?

---

## C23: Presenting Scores
Source: video 010, 12:56 to 16:40.

**C23.1 Do not take scores for granted; present them as a meaningful unit.**
- Why: scores mattered most in arcade days; now progress, items and leaderboards motivate more, but striving for something is still the fun. Clever presentations: Brain Age (your score is an age), Wii Fit Age (lower is better), Tecmo's Game Deviation Value, Burnout's Crash Dollars (damage as money feels real), Smash's Global Smash Power ("in the millions!"). Each is still a unit of measurement.
- Planning: if the original has a score, keep it; for any added mode, name the unit the score is shown in.
- Check: Is the score shown in a unit that means something to the player?

**C23.2 Make the score feel good as it rises (e.g. count it up point by point).**
- Stitching: score gains tick up visibly with sound.
- Check: Does the score count up visibly when points are earned?

---

## C24: Using Parameters to Establish Characters
Source: video 010, 16:55 to 20:12.

**C24.1 Start from a usable neutral character and push others far away from it, but never into unusable.**
- Why: a ship that cannot shoot forward is pointless; within the rules there is a neutral ideal, and the trick is how far each character can deviate to create new ways to play.
- Planning: list each character's parameters against the neutral baseline (speed, weight, range, jump) and show the big differences.
- Check: Does every character differ clearly from the neutral baseline while staying playable?

**C24.2 Make each character describable in a word or two ("invincible", "boomerang", "rapid fire").**
- Why: Kirby's Gordo is invincible, cannot attack and barely moves; alone it is dull, but placed near other enemies it shapes the stage and sticks in memory. Uniqueness creates strategy.
- Planning: give each character and enemy a one or two word trait in the plan; place trait enemies (like Gordo) to make other enemies more interesting.
- Check: Can each character and enemy be summed up in one or two words?
![Gordo placed near other enemies changes the route](images/010_s01091.jpg)

**C24.3 Budget for special code: each standout character needs its own mechanic.**
- Why: Smash Ultimate DLC fighters each have a unique system (gauges, MP menus, relics, block building, form changes...). It took a lot of work, but no one has fun if everyone is the same. Emphasize differences, then iron out problems.
- Planning: each character's unique mechanic is listed as its own unit to build (written once, shared where reused).
- Check: Does each main character have at least one mechanic no one else has?

---

## C25: A World with Less Color
Source: video 010, 20:24 to 23:03.

**C25.1 Never rely on colour alone; give colour-coded things different brightness and shapes.**
- Why: Meteos was built on colour, so it had to be playable by colour-blind players. He checked it with a colour-blindness filter (now in Photoshop) and gave the confusable colours big brightness differences, and shapes per block. Power-ups and interactive objects can have the same problem.
- Stitching: run screenshots through protanopia and deuteranopia filters; fix anything that becomes indistinguishable.
- Check: Are all colour-coded items still distinguishable under a colour-blindness filter?
![Meteos blocks under a protanopia filter: shapes and brightness still differ](images/010_s01308.jpg)

**C25.2 Check art in black and white so the background never outshines the foreground.**
- Why: greyscale shows what is light and dark, what stands out and what does not; backgrounds should not be more prominent than the play layer. (Like flipping art to find mistakes.)
- Stitching: greyscale screenshot check of each level with characters in it.
- Check: In a greyscale screenshot, do characters and interactive objects stand out from the background?
![Smash stage in colour vs greyscale](images/010_s01370.jpg)

---

## C26: Computer-Controlled Players
Source: video 010, 23:20 to 28:08.

**C26.1 Build CPU decisions from data: distance and state of the opponent, and stored range and timing for every attack and move.**
- Why: the computer has no eyes; it reads positions and status, its own attack/movement ranges as reach and timing data, and the opponent's attack data, then decides.
- Planning: every character's moves have range and timing data the AI can read (one shared AI, fed by each character's data).
- Stitching: the AI reads the same attack data the hitboxes use.
- Check: Does the CPU choose moves from each move's real range and timing data?
![Attack/movement range stored as data for the CPU](images/010_s01547.jpg)

**C26.2 Give CPUs human-like limits: a reaction delay, and confusion when controls are reversed.**
- Why: reacting faster than a human feels unfair. In Smash Ultimate CPUs have a "reflex" delay, and get a bit confused by reversed controls, but adjust and do not just walk off the edge. Even dice luck for the CPU feels like cheating, so avoid anything that looks superhuman.
- Check: Does the CPU have a reaction delay and never react inhumanly fast?

**C26.3 Let behaviour change with the situation, and resolve contradictions between rules.**
- Why: CPUs can switch logic mid-match (angry at low HP, keep best distance, use speed and jump height, ease off when winning too much). Conflicting choices (attack vs evade) make them act wrongly, more so as mechanics grow.
- Planning: per character, a play style (close-range, projectile/air) and the state changes; define which rule wins when two conflict.
- Check: Does the CPU have a clear priority when two behaviours conflict (no freezing or jitter)?
![CPU set to a play style: projectiles and midair](images/010_s01582.jpg)

**C26.4 Make strong CPUs aggressive and beatable, not perfect defenders.**
- Why: players who choose high CPU levels want a strong opponent that fights; a CPU that waits or perfect-shields everything would be invincible and no fun. Smash Ultimate CPUs attack and leave openings (weak against players who sit back). The goal is fun.
- Check: At high difficulty, does the CPU attack and leave openings rather than turtling perfectly?
![Offensive CPUs: they attack and leave openings](images/010_s01664.jpg)

---

## C27: In-Game Cutscenes
Source: video 011, 00:15 to 03:01.

**C27.1 Keep cutscenes short and purposeful; use them for quiet emotional moments or as a breather.**
- Why: long, unimportant cutscenes make players impatient. Cutscenes can tell a story clearly and catch subtle moments play cannot, or give a breather in fast action (though action games also do this with enemy-free areas). As a reward they lose value since they end up online.
- Planning: each cutscene in the plan has a stated purpose and a length cap.
- Check: Does every cutscene have a clear purpose and stay short?
![Cutscene drops to 30 fps while gameplay runs at 60](images/011_s00030.jpg)

**C27.2 Every cutscene, including the credits, can be skipped; ideally also fast-forwarded.**
- Why: even on a first playthrough they may have seen it before; dialogue scenes let you tap through, most cutscenes do not. Viewers now watch video sped up.
- Stitching: a press during any cutscene shows a skip prompt (see C12.1).
- Check: Can every cutscene and the credits be skipped?

**C27.3 Use quick-time events with extreme caution.**
- Check: Does the game avoid button prompts sprung inside cutscenes (or keep them rare and fair)?

---

## C28: Start with the Climax
Source: video 011, 03:15 to 05:47.

**C28.1 Open with a climactic moment and give the player control right away; explain the background later.**
- Why: many games start slow with backstory, customs and friendships. Films often lead with the big event and go back later. Final Fantasy VII's opening could be the lead-in to a final dungeon; Kid Icarus: Uprising throws you into an air battle and introduces Medusa in under a minute, skipping explanations for speed; Phoenix Wright starts with a trial.
- Planning: the plan's opening is a playable high point; any slow daily-life start hands control to the player as soon as possible, or at least stays short.
- Check: Is the opening a playable high point rather than a slow build-up?
![Move a narrative peak to the front of the story](images/011_s00334.jpg)
![Kid Icarus: Uprising starts in an air battle](images/011_s00270.jpg)

**C28.2 Show early that the enemy means business.**
- Check: Does the opening make the main threat clear and dangerous?

---

## C29: Being Kind to Beginners
Source: video 011, 06:02 to 08:46.

**C29.1 Lower the barrier for new players from the start until they are hooked.**
- Why: his story of crushing a couple who were just trying a fighting game: there is no point playing if it is not fun. Competitive and single-player games alike should be gentle at first.
- Planning: early difficulty and CPU level are low by default; the first opponents and stages are forgiving.
- Check: Is the first stretch of the game forgiving for a new player?

**C29.2 Do not over-hold their hand; leave enough freedom to discover the game.**
- Why: being told how to play at every step makes it a drag.
- Check: After the basics, is the player left free to explore without constant instructions?

---

## C30: Be Mindful of the Time Players are Giving You
Source: video 011, 08:59 to 11:29.

**C30.1 Treat play time as a cost to the player, not a selling point.**
- Why: "300 hours of content" puts people off; they weigh it against everything else they could do, and phones offer content with a low barrier. Long play should be a result of fun, not a target.
- Planning: aim for fun per minute; avoid padding to make the game longer.
- Check: Is the game free of padding added only to make it longer?

**C30.2 Maximize the share of time the player is in control.**
- Why: he always watches how much time the player spends in control (loads, menus, waiting): the longer in control, the better (see also category D "Say No to Slow!").
- Planning: list every non-control moment (loading, transitions, menus, cutscenes) with its length and cut what can be cut; let menus run while something plays (Kid Icarus shows setup on one screen while the other is live).
- Check: Is the player in control for most of the session, with loads and waits kept short?
![Waiting with no control: "Not yet... loading"](images/011_s00673.jpg)

---

## Fun-score checklist

1. C01.1 Does the plan state one target frame rate and give its timings in frames?
2. C01.2 If the frame rate drops, does the game still play at the same speed?
3. C02.1 Is the core mechanic playable within three minutes of pressing Start?
4. C02.2 Does the first thing after the title screen put the player in control?
5. C02.3 Is the tutorial woven into normal play rather than a separate practice mode?
6. C03.1 Can the player see, at all times, how far they are from the next reward?
7. C03.2 Is there always a known next upgrade worth saving for and reachable soon?
8. C05.1 Does gameplay get most of the screen, with HUD kept to the edges?
9. C05.2 Does the default camera show the play space clearly rather than a frame or dashboard?
10. C05.3 At normal fighting distance, are enemies and targets large enough to read and hit?
11. C06.1 Does each one-button action clearly belong to tapping, timing, reaction or hold/release?
12. C06.2 Does every control earn its place, with no extra buttons that add nothing?
13. C07.1 Does the plan name the core fun action(s) of the game in plain words?
14. C07.2 Does each core action have a stated risk and a stated reward?
15. C07.3 Is the reward for a risky action given when it is completed successfully?
16. C08.1 Does every errand pay out something useful or advance the story?
17. C08.2 Does each errand have several small pleasing moments?
18. C08.3 Does the errand offer at least two ways to reach the goal?
19. C08.4 After completing an objective, is the trip back skipped or made short?
20. C08.5 Does each errand have a hook tied to the world?
21. C09.1 Do the plan's action timings match the original's timings measured in frames?
22. C09.2 Does the animation list give key poses with frame numbers for each move?
23. C10.1 Is every basic action taught by an obstacle in the real level?
24. C10.2 Do prompts appear in context, show the real binding, and gate progress until done?
25. C10.3 Is each new movement skill introduced in a small space left only by using it?
26. C10.4 Can a player who knows the controls get through teaching parts without waiting?
27. C11.1 Do good actions trigger praise beyond the normal reward?
28. C11.2 Is praise shaped to the moment rather than one generic message?
29. C12.1 In every game state, does pressing any used button give feedback?
30. C12.2 Do menus accept more than one confirm button?
31. C12.3 Is every accepted input clearly acknowledged?
32. C13.1 Does each stage start in play, with any briefing given during play?
33. C13.2 Does the story stay with the player character rather than long scenes about others?
34. C13.3 After the player wins a fight, does the story respect that win?
35. C13.4 If a companion leaves, is the loss of their stats and items handled fairly?
36. C14.1 When the player watches a match they are not in, can they pick a side first?
37. C14.2 Where randomness hands out rewards, does the player get a meaningful pick?
38. C15.1 Does every camera bob, shake and sway effect have an off option?
39. C15.2 Can the camera run with no shake and no inertial sway?
40. C15.3 Are comfort options available without removing the default presentation?
41. C17.1 Does the plan list the game's rewards and when each is earned?
42. C17.2 Does the player regularly get something that makes them stronger or gives new options?
43. C17.3 If the game is about fair competition, are rewards things other than raw power?
44. C17.4 Is there a list of optional goals that reveals new goals as old ones are cleared?
45. C19.2 Does the new version offer something clearly new or better than the one it follows?
46. C20.1 Do controls follow the genre's standard layout, with tutorials only for unusual actions?
47. C20.2 Can the player change which key does what?
48. C21.1 Does each customization show its effect visually, not only as a stat?
49. C21.2 Does every option have a clear upside and downside that differs from the others?
50. C21.3 Can the player sort items, tell icons apart, and auto-equip the best gear?
51. C21.4 Can a change be tested at once?
52. C21.5 Do customization options visibly change the look?
53. C22.1 Does the plan list several things our version offers that the original does not?
54. C23.1 Is the score shown in a unit that means something to the player?
55. C23.2 Does the score count up visibly when points are earned?
56. C24.1 Does every character differ clearly from the neutral baseline while staying playable?
57. C24.2 Can each character and enemy be summed up in one or two words?
58. C24.3 Does each main character have at least one mechanic no one else has?
59. C25.1 Are colour-coded items still distinguishable under a colour-blindness filter?
60. C25.2 In greyscale, do characters and interactive objects stand out from the background?
61. C26.1 Does the CPU choose moves from each move's real range and timing data?
62. C26.2 Does the CPU have a reaction delay and never react inhumanly fast?
63. C26.3 Does the CPU have a clear priority when two behaviours conflict?
64. C26.4 At high difficulty, does the CPU attack and leave openings rather than turtle perfectly?
65. C27.1 Does every cutscene have a clear purpose and stay short?
66. C27.2 Can every cutscene and the credits be skipped?
67. C27.3 Does the game avoid button prompts sprung inside cutscenes (or keep them rare and fair)?
68. C28.1 Is the opening a playable high point rather than a slow build-up?
69. C28.2 Does the opening make the main threat clear and dangerous?
70. C29.1 Is the first stretch of the game forgiving for a new player?
71. C29.2 After the basics, is the player left free to explore without constant instructions?
72. C30.1 Is the game free of padding added only to make it longer?
73. C30.2 Is the player in control for most of the session, with loads and waits kept short?
