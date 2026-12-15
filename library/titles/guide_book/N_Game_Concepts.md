# N: Game Concepts

Source videos: 037, 038, 039 (episodes N01 to N12).
In this category he explains the core concept behind each game he directed, in release order: Kirby's Dream Land, Kirby's Adventure, Kirby Super Star, Super Smash Bros., Melee, Kirby Air Ride, Meteos, Sodatete! Kouchuu Ouja Mushiking, Brawl, Kid Icarus: Uprising, Smash for 3DS / Wii U and Smash Ultimate. The common thread: each concept starts from a problem (beginners locked out, combos that remove interplay, two players on one scrolling screen, a stale genre, a tiny screen) and the design solves it. Much of each episode is company history; those parts are tagged as team/process. The design lessons below are what a planner can use when deciding what the heart of a PS1 version must keep.

## N01: Kirby's Dream Land
Source: video 037, 00:50 to 05:21.

**N01.1 Let the player use the enemies, so each enemy is both a threat and a resource.**
- Why: his first concept was that it is fun to use enemies; he explains it as risk and reward plus the dual purpose enemies serve. Kirby inhales foes and spits them out as attacks. This differs from Mega Man's boss weapons, which are a reward for beating them, not use of the enemy itself.
- Planning: note in research whether the original's enemies can be used (grabbed, thrown, ridden, copied) and keep that mechanic central.
- Stitching: the enemy, its "captured" state and the player's use-it action must be one linked mechanic.
- Check: If the original lets players use enemies, can they do so with one simple input?

**N01.2 Soften harsh penalties for small mistakes when the target audience is beginners.**
- Why: he thought losing a life just for missing a jump was too harsh, so Kirby can fly over pits. Falling still costs a life, but flight lets players avoid it. Inhaling and flying both lower risk on purpose, because the first Kirby was made as an entry point for new players.
- Planning: state the target player (beginner or expert) and match the penalty for mistakes to it; for PS1 versions, keep the original's leniency.
- Check: Does the size of the penalty for each mistake suit the game's intended audience?
![Kirby flies over a gap instead of losing a life](images/037_s00132.jpg)

**N01.3 Make an easy game worth replaying through feel, music and polish.**
- Why: NES games were often hard to stretch limited content; Kirby was easy, yet people kept replaying it because it felt good. Love went into the music too: each stage begins right after the intro jingle ends, and Kirby has a signature victory dance. It became the best-selling game in the series.
- Stitching: sync stage start to the end of the intro music; give the player a memorable victory animation.
- Check: Does each stage start and end with a short music cue and a clear celebration?

## N02: Kirby's Adventure
Source: video 037, 05:22 to 11:15.

**N02.1 Serve beginners and veterans at once: a simple core path plus optional depth.**
- Why: on a mature NES market he expected few beginners, so he needed something both groups enjoy. Copy abilities: a beginner can finish just by inhaling and spitting; experts dig into abilities, tricks and more fun routes.
- Planning: write down the minimum mechanic needed to finish the game and the optional depth layered on top.
- Check: Can the game be finished with only the basic mechanic, while optional mechanics add depth?
![Copy ability pages from his design document](images/037_s00480.jpg)

**N02.2 Give every enemy meaning.**
- Why: with copy abilities, each enemy offers something, so players look forward to each encounter, and watching Kirby transform is fun in itself. It also boosted Kirby's appeal.
- Planning: each enemy type has a reason to exist beyond being in the way (what it drops, grants or teaches).
- Check: Does each enemy type give the player something distinct (ability, item, lesson)?

**N02.3 When a mechanic makes the game too easy, limit its use instead of removing it.**
- Why: on the bigger NES screen, flight could skip nearly everything. Instead of cutting flight, he enlarged the bottom information panel (less vertical space, bigger-looking characters, room for ability art), kept mid-boss fights to one screen, and slowed flight.
- Planning: list each strong mechanic and how levels or HUD keep it in check (arena size, screen space, speed).
- Check: Are overpowered mechanics kept in check by level design or tuning rather than cut?
![Kirby's Adventure: the enlarged information panel](images/037_s00570.jpg)

**N02.4 Keep extra modes optional and simple.**
- Why: three one-button minigames gave novices all the fun with none of the complex controls; their doors on the world map could be skipped.
- Planning: optional side modes are entered from the map and never block progress.
- Check: Are side games optional and easy to pick up?

**N02.5 Watch character size when moving to a new screen resolution.**
- Why: Kirby had the same pixel count on Game Boy and NES, so he looked smaller and wider on the NES's bigger screen with different aspect ratio.
- Stitching: for PS1 versions, check the hero's on-screen size at the target resolution against the original.
- Check: Does the main character occupy a similar share of the screen as in the original?

## N03: Kirby Super Star
Source: video 037, 11:17 to 18:51.

**N03.1 For two characters on one scrolling screen, give the camera to one lead and let the helper catch up.**
- Why: in side-scrollers players drag each other around, and copy abilities move at very different speeds. His Helper system: the camera follows the lead only; the helper may go off screen, slowly loses health there, and if too far off it "space jumps" back.
- Planning: any second character (in this repo always an AI helper) follows a defined leash rule: camera on the player, helper warps back when off screen too long.
- Stitching: helper AI gets an off-screen timer and a teleport-to-player action.
- Check: With a helper, does the camera stay on the player and the helper always return when left behind?
![Original design document: the screen follows Kirby; the Helper off screen loses health](images/037_s00815.jpg)

**N03.2 Combine mechanics so one system feeds another.**
- Why: he joined the Helper idea with the copy ability: an enemy becomes a playable helper. This boosted fun and personality at once, though it meant giving nearly every ability its own traits.
- Planning: look for where two mechanics can share data (copied enemy = helper character).
- Check: Do the game's main mechanics connect to each other rather than sit side by side?
![Enemies become playable Helpers](images/037_s00851.jpg)

**N03.3 Give each ability several moves, and toughen basic enemies to match.**
- Why: Adventure gave one move per ability; Super Star added repeat presses, directional inputs and command moves. To let strong moves stand out, standard enemies took a few hits instead of one, and the 6-block health bar became an analog gauge.
- Planning: if abilities have move sets, enemy health must allow the differences in move strength to show.
- Check: Do enemy health values let weaker and stronger moves feel different?

**N03.4 Offer several short, complete games instead of one long one.**
- Why: games were getting huge and slow to finish. The "omnibus" format put several quick scenarios on a cork board, each with its own theme and style (a food race, a story game), giving lots of content without tiring the player of one style.
- Planning: if the original is an omnibus, keep each mode's distinct rules and keep each short.
- Check: (omnibus games) Is each mode short and distinct in its rules?

**N03.5 Use a new production technique only if the team and the game suit it.**
- Why: CG backgrounds were in fashion (Donkey Kong Country), but the staff did not know the format and it fit Kirby's pieced-together terrain poorly; he was unhappy with the result. Still, learning new skills feeds future work.
- Scope: team/process (not scored).

## N04: Super Smash Bros.
Source: video 037, 18:53 to 27:20.

**N04.1 Build a prototype that already has the final rules.**
- Why: his prototype "Dragon King: The Fighting Game" had no specials, dodges or items, but already had the Smash rules: smash attacks, mid-air jumps, shields, dashes, five-direction aerials and a Battlefield layout. Both his prototypes were praised and one became Smash.
- Planning: the first playable build tests the core rules, not content.
- Scope: team/process (not scored).
![His original proposal: four-player free-for-all fighting game with no health bars](images/037_s01185.jpg)

**N04.2 Leave room for interplay: avoid systems where one side just watches.**
- Why: he sees no push and pull in combos: once the first hit lands, the outcome depends on the attacker's inputs and the opponent's skill is irrelevant; newcomers just stare while being beaten. Smash's answer was accumulated damage: hits make the target fly further each time, and you lose by being knocked off screen, so reactions differ every time and improvisation matters.
- Planning: check that the defending side always has something to do; if the original has combos, keep them but note how the victim can escape.
- Check: Does the side being attacked always have a meaningful action available?
![Accumulated damage: knocked off screen loses, whatever the percentage](images/037_s01391.jpg)

**N04.3 Keep controls to stick direction plus one button, with flicks for strong moves.**
- Why: by 1996 fighting game commands were very complex. Smash uses a direction and a button that anyone can pick up, plus the flick (smash) input for stronger attacks or jumps (see D11).
- Planning: map each move to a direction plus a button where the original allows; avoid long command inputs not in the original.
- Check: Can every move be done with a direction plus one button (or the original's simple scheme)?

**N04.4 Give players characters they already care about.**
- Why: fighting games throw 8 to 12 unknown "main characters" at players at once, and it is hard to make anyone care. Arcades solved it by watching others play; Smash borrowed Nintendo's popular characters.
- Planning: for original casts, introduce characters gradually or give each a strong, readable identity; for PS1 versions this means keeping each character's recognisable traits (with our own names and designs).
- Check: Does each playable character have an instantly readable identity?

**N04.5 Let players pick how chaotic the match is.**
- Why: Smash lets you play a 4-player item-filled battle on random stages or a tense 1-on-1 with items off. "Play what you want, how you want" started here.
- Planning: list the rule options (items on/off, stage, stock/time) the original offers and keep them.
- Check: Can players set the rules (items, stages, match type) as the original allows?

**N04.6 Bridge the gap for players with wrong expectations.**
- Why: people expecting a traditional fighter struggled; he added teaching material (Smash Bros. DOJO!!) to explain the different strategy.
- Check: Does the game explain how it differs from what players of its genre expect?

## N05: Super Smash Bros. Melee
Source: video 037, 27:22 to 31:36.

**N05.1 A sequel concept can be "power up everything."**
- Why: Melee had no problem to solve; the concept was to improve fighters, stages, graphics, effects, animation, sound, content, feel, items and extras by leaps and bounds. Smash 64 fighters were about 300 polygons (about 200 with three or more fighters) with 64x64 or 32x32 textures.
- Planning: useful reference for PS1 budgets: low-poly fighters of a few hundred polygons with small textures can still read well.
- Check: Is every area of the build (characters, stages, effects, sound) at the same level of polish?

**N05.2 Add collectibles that carry fan-service information.**
- Why: Trophies brought in characters that could not be fighters and gave background info about each.
- Planning: if the original has a collection mode, keep it with our own content.
- Check: (if the original has one) Is the collection mode present and rewarding to browse?

**N05.3 Make the work stand out from the crowd.**
- Why: most creative works must do what they can to set themselves apart; he worked to make the game feel extra special.
- Check: Does the build have at least one feature or moment that feels special?

## N06: Kirby Air Ride
Source: video 038, 00:08 to 06:37.

**N06.1 Find the core fun and its risk and reward, then amplify it with "squeeze and release."**
- Why: he started from "drifting is fun": grip turning is faster, but losing control with walls ahead is thrilling and getting through feels great (risk and reward). Simply making drifts faster would not add fun; charging up during a brake-drift and releasing it added squeeze and release.
- Planning: name the core fun of the original and the build-up/release mechanic that feeds it.
- Check: Does the core action have a build-up and a satisfying release?

**N06.2 Design for many play styles, not one perfect line.**
- Why: shaving tenths off a lap has its appeal, but he wanted players not to converge on one method. City Trial's sandbox with random power-ups and events made each run different.
- Planning: list the different ways a player can succeed.
- Check: Is there more than one viable way to win or progress?

**N06.3 Reward casual play with a visible checklist of goals.**
- Why: Air Ride introduced a Checklist (before console trophies): completing a goal reveals the conditions of neighbouring squares, giving a sense of achievement even in casual play.
- Planning: if the original has a checklist or achievements grid, keep it.
- Check: (if the original has one) Do players get regular visible goals and rewards?
![Kirby Air Ride's Checklist grid](images/038_s00195.jpg)

**N06.4 Make vehicles or characters feel totally different through parameters on one shared behaviour.**
- Why: each Air Ride machine feels completely different, yet all share the same underlying behavior (only star vs bike types differ); everything else is parameters. The rebuilt code let characteristics change by tweaking a few numbers.
- Planning: one movement system, many parameter sets; never a separate code path per vehicle.
- Stitching: vehicle or character differences live in data files.
- Check: Do variants feel clearly different while running on one shared system with different numbers?

**N06.5 When development stalls, rebuild from clear specs.**
- Why: after a year of delegated work not even a Warp Star moved properly; he returned as director, wrote new specs and rebuilt it in three and a half months (assets were mostly ready).
- Scope: team/process (not scored).

## N07: Meteos
Source: video 038, 06:39 to 15:08.

**N07.1 Understand a genre's essence by its risk and reward, even if you are bad at it.**
- Why: he is poor at falling-block puzzles but found the principle: the stacked blocks are the risk; the higher they stack, the greater the risk; careful planning turns that risk into a big reward all at once.
- Planning: for each game, write the risk/reward loop in one sentence before planning mechanics.
- Check: Can the game's risk/reward loop be stated in one sentence, and is it in the build?
![Falling-block puzzles: the stack is the risk](images/038_s00754.jpg)

**N07.2 Change the core verb, not just the wording.**
- Why: "vaporise" vs "demolish" is the same idea. Meteos changed the concept: matched blocks blast off into the sky, enabling tricks like secondary ignitions and stacking in the air, and it was absurd enough to stand out.
- Check: Is the main action presented with a clear, readable effect that shows what it does?

**N07.3 Make each stage or character change the rules, not only the look.**
- Why: in most puzzle games characters only change art or skills. Each Meteos planet has its own block shapes, field width, launch behaviour, music and sound: Geolyte is laid back, Boggob gives more height per launch, Megadom keeps blocks floating longer, Mekks flies at set speeds, Forte has strong vertical ignitions, Hevendor removes blocks at once, Jeljel caps launches, Brabbit is slow. Players form favourites.
- Planning: if the original's stages differ by rules, the plan lists each stage's rule differences as parameters.
- Check: Do stages or characters differ in rules or physics, not only in art?
![Meteos: Hevendor, where blocks vanish the moment they match](images/038_s00778.jpg)

**N07.4 Lock in processing speed before final balance.**
- Why: a late processing speed change made Meteos harder than tuned (see D10.1).
- Check: Was balance tuned after the final performance settings were fixed?

## N08: Sodatete! Kouchuu Ouja Mushiking
Source: video 038, 15:11 to 24:24.

**N08.1 Build battles on readable push and pull.**
- Why: the Mushiking arcade game battles by rock-paper-scissors; each insect is strong in one shape, so you choose between your strong throw and a surprise. It is about reading the opponent. In the handheld, strong parameters show as a double ring and a "!" marks when a skill is usable.
- Planning: if the original has a guessing system, show the player the information needed to read the opponent.
- Check: Does the player get enough visible information to make a read in battles?

**N08.2 Do not let growth stages create walls the player cannot pass.**
- Why: in pet games, some growth stages are weaker; they took care that players do not hit a wall in battles.
- Check: Can the player progress at every growth stage without a hard wall?

**N08.3 Show care in small animations to sell the fantasy.**
- Why: instead of eating instantly, the Mushi grazes on its food, which gives the "pet" feeling. Many small systems (affection, likes, illness, training timing that tightens, fatigue, mutations, farewells after 6 to 10 days that leave an egg with inherited traits, sleep schedules that adapt) add depth to a tiny device.
- Stitching: give everyday actions (eating, resting) their own short animations rather than instant results.
- Check: Do routine actions have their own animations that support the game's fantasy?

**N08.4 Test timers on the real device.**
- Why: tuned only on a dev board, the Mushi got hungry too fast on the real handheld, putting unintended stress on players (see D10.1).
- Check: Were time-based needs (hunger, timers) checked on the real target build?

## N09: Super Smash Bros. Brawl
Source: video 038, 24:26 to 31:54.

**N09.1 Set the game's speed and input demands for the audience and platform.**
- Why: Melee was so fast that it was hard to master, harsh on casual players and even gave some players tendinitis. Brawl's Wii audience was casual, it had to work on a sideways Wii Remote, and dense inputs showed frame skips in online play, so it was slowed a little and tuned toward casual play.
- Planning: state target speed relative to the original; for PS1 versions match the original's speed unless the owner says otherwise.
- Check: Does the game speed match the intended audience (and the original)?
![Melee vs Brawl pace](images/038_s01826.jpg)

**N09.2 Re-tune movement parameters when a character moves into a different mode.**
- Why: dropping versus-mode fighters into the Subspace Emissary platforming mode did not work; every fighter needed a second set of jump and movement parameters.
- Planning: if a mode has different level geometry (platforming vs arena), plan per-mode parameter sets for the same mechanic.
- Stitching: one movement mechanic, with a parameter set per mode, not a second copy of the code.
- Check: Does each mode use parameters tuned for that mode on the same shared mechanic?
![Versus Mode vs Subspace Emissary: same fighters, different needs](images/038_s01680.jpg)

**N09.3 Give each character a unique signature move rather than a generic power-up.**
- Why: Final Smashes could have been a simple "stronger attack" item, but each fighter got its own move to boost individuality.
- Check: Does each playable character have at least one move unique to them?

**N09.4 Make summoned helpers part of the push and pull.**
- Why: Assist Trophies (like Poké Balls) bring in other characters; summoning them on the spot is part of the game's push and pull.
- Check: (if the original has summons) Can opponents see and respond to a summon?

**N09.5 Let players control how often music tracks play.**
- Why: each generation calls a different game its own; one song per world was wasteful, so My Music allowed many tracks per stage with adjustable frequency.
- Check: (if the original has it) Can players pick or weight stage music?

**N09.6 Bring in play testers to balance, even a few.**
- Why: Brawl was the first Smash with play testers (four in total).
- Scope: team/process (not scored).

## N10: Kid Icarus: Uprising
Source: video 039, 00:09 to 13:01.

**N10.1 Ease players in with a simpler mode before the full controls.**
- Why: starting with the third-person shooting would require dodging, aiming and firing at once, too much for beginners. Each chapter starts with an on-rails air battle (quick scenery changes, simple shooting), then a land battle with full controls.
- Planning: the first segment of each level uses a subset of the controls; full controls come after.
- Check: Does each level start with a simpler segment before demanding all the controls?
![Rail-shooter air battle](images/039_s00245.jpg)

**N10.2 When a segment's length is fixed, time the music to its beats.**
- Why: air battles last a known time, so music could be matched exactly to each scene's beats and mood. Story dialogue also had to line up with gameplay, so he wrote the scenario on the dev side.
- Stitching: for scripted, fixed-length segments, sync music cues and dialogue to set points.
- Check: In fixed-length segments, do music cues line up with the action?

**N10.3 Scale targets for the screen: make enemies big on small screens.**
- Why: aiming at distant targets on a handheld screen strains the eye, so standard enemies are four or five times Pit's size.
- Planning: check enemy size against the PS1 resolution; enlarge targets if they would be a few pixels.
- Check: Are enemies large enough on screen to aim at comfortably?
![Standard enemies are several times Pit's size](images/039_s00331.jpg)

**N10.4 Combine a few simple inputs into many outcomes.**
- Why: flick to dash or dodge (from Smash), combined with normal, charged and rapid-fire attacks, makes many shot types. A last-moment dodge adds risk and reward. One attack button picks shooting or melee by weapon and distance.
- Planning: design moves as combinations (movement state x attack button) rather than extra buttons.
- Check: Do a small number of inputs combine into many distinct moves?
![Side dash + rapid-fire attack](images/039_s00360.jpg)

**N10.5 Tell the story during play, and let players turn it off.**
- Why: almost no briefings or full cutscenes; story is dialogue during play, like a radio show, and can be switched off. The tone stayed light because the original was light; big moments were still kept.
- Planning: match the original's tone; prefer in-play dialogue to stopping the game.
- Check: Is story delivered mostly during play, in the original's tone?

**N10.6 Treat weapons (or loadouts) as characters with real trade-offs.**
- Why: 108 weapons in nine types, each changing melee, range and even Pit's speed, with varied strength as collectibles. Without balance patches, multiplayer still did not converge on one weapon.
- Check: Do weapon or loadout choices change how the character plays, with no single best pick?

**N10.7 Use a team-life rule that turns the last player into a target worth defending.**
- Why: in Light vs. Dark, stronger weapons drain more team life when their holder falls; when the gauge empties, the last one defeated becomes a powerful angel; beat the enemy angel to win. Angels act like moving bases, creating intense defend/attack back-and-forth.
- Planning: if the original has a team mode like this, keep its rules; AI teammates must understand defending the angel.
- Check: (if the original has it) Does the team mode create a defend-and-attack swing at the end?
![Light vs. Dark: the team life gauge](images/039_s00666.jpg)

**N10.8 Mixed teams need agreed ways of working.**
- Why: a team pulled from many places argued and even obvious tasks stalled.
- Scope: team/process (not scored).

## N11: Super Smash Bros. for Nintendo 3DS / Wii U
Source: video 039, 13:04 to 23:58.

**N11.1 Build two versions on shared mechanics, animation and balance.**
- Why: he made both at once because mechanics, animations and balance could be shared, so it would not be double the work; each version then got platform-specific stages and modes.
- Planning: one mechanic set reused across modes or versions; only content differs.
- Check: Do different modes or versions reuse the same mechanics rather than copies?

**N11.2 Keep the game readable on the smallest target screen.**
- Why: on the 3DS's small LCD, fighters flying off screen too fast were hard to follow, so knockback speed was reduced.
- Planning: for PS1-resolution builds, check that fast actions stay readable at low resolution.
- Check: Can fast-moving characters and projectiles be followed at the target resolution?

**N11.3 Variable character strength enables party modes.**
- Why: Smash Run (collect power-ups for five minutes, then a showdown, taken from City Trial), Smash Tour (board game), custom specials, equipment and amiibo training all come from one framework: changeable character stats. Fun for party play, not for strict level-field matches.
- Planning: if the original has stat-boost modes, build them on one stat-modifier system shared with the main game.
- Check: (if the original has them) Do power-up modes use one shared stat-modifier system?
![Smash Run: stat boosts collected over five minutes](images/039_s01013.jpg)
![Variable strength: stats changed by power-ups](images/039_s01167.jpg)

**N11.4 Hold 60 frames per second as a must and cut until it is met.**
- Why: 3DS Smash ran four players, stereoscopic 3D and all items at a steady 60 FPS, where many 3DS games ran at 30 or dropped 3D. He treated 60 FPS as an absolute and pared things down until it held.
- Planning: set a frame-rate target in the plan and a budget for characters, effects and stage.
- Check: Does the build hold its target frame rate in the busiest scene?

**N11.5 Hand parameter tuning to a small dedicated team of planners with play testers.**
- Why: he used to enter all parameters himself, which was wrong given his other work; from this game a small team of planners tuned parameters with more play testers.
- Scope: team/process (not scored).

## N12: Super Smash Bros. Ultimate
Source: video 039, 24:00 to 36:14.

**N12.1 State the concept in one short phrase.**
- Why: Ultimate's concept was "Everyone is here!": every past fighter returns. Keeping the same team and tools from the previous game made it possible.
- Planning: each game plan opens with a one-line concept.
- Check: Does the plan state the game's concept in one short phrase?

**N12.2 Re-tune parameters when the game's tempo changes.**
- Why: Ultimate's tempo was raised above Smash for 3DS / Wii U but kept below Melee, to excite veterans yet welcome newcomers. Jumps and knockback were sped up too. Raising tempo meant no previous parameters could be reused.
- Planning: decide tempo first; then set all movement and knockback values to it.
- Check: Were movement and timing values tuned to the game's chosen tempo, not reused from another speed?

**N12.3 List every needed change per character before production.**
- Why: he listed 70 to 100 possible changes per fighter (mechanics, specs, graphics, audio, moves, animation). The proposal ran over 200 pages.
- Planning: per-character change list in the plan covering mechanics, animation, sound and visuals.
- Check: Does the plan list per-character needs across mechanics, animation, sound and look?

**N12.4 Make collectibles usable, earned through themed fights.**
- Why: Spirits replaced Trophies: you win them in battles that recreate their source game's situation using existing characters, stages, music and rules, and they power you up and level up. World of Light wraps these battles in a story so it is more than a string of fights.
- Planning: if the original has collectibles, give them a use and earn them through play.
- Check: Do collectibles have a gameplay use and come from play?

**N12.5 Let power-ups act as a difficulty setting, but reduce rewards for overpowering.**
- Why: Spirits can brute-force World of Light, which is the player's choice like a difficulty setting, but being too strong gives fewer rewards.
- Check: Can players use power to ease difficulty, with rewards scaled so challenge still pays more?

**N12.6 Fit content to the storage and labour budget; compress before cutting.**
- Why: the cartridge allowed about 16 GB (less in practice), half of the Wii U's disc; a new codec squeezed the music to about a quarter of the space. Trophies and a Subspace-style mode were cut for labour cost; fewer new stages were made.
- Scope: team/process (not scored).

## Fun-score checklist
1. N01.1 If the original lets players use enemies, can they do so with one simple input?
2. N01.2 Does the size of the penalty for each mistake suit the game's intended audience?
3. N01.3 Does each stage start and end with a short music cue and a clear celebration?
4. N02.1 Can the game be finished with only the basic mechanic, while optional mechanics add depth?
5. N02.2 Does each enemy type give the player something distinct (ability, item, lesson)?
6. N02.3 Are overpowered mechanics kept in check by level design or tuning rather than cut?
7. N02.4 Are side games optional and easy to pick up?
8. N02.5 Does the main character occupy a similar share of the screen as in the original?
9. N03.1 With a helper, does the camera stay on the player and the helper always return when left behind?
10. N03.2 Do the game's main mechanics connect to each other rather than sit side by side?
11. N03.3 Do enemy health values let weaker and stronger moves feel different?
12. N03.4 (omnibus games) Is each mode short and distinct in its rules?
13. N04.2 Does the side being attacked always have a meaningful action available?
14. N04.3 Can every move be done with a direction plus one button (or the original's simple scheme)?
15. N04.4 Does each playable character have an instantly readable identity?
16. N04.5 Can players set the rules (items, stages, match type) as the original allows?
17. N04.6 Does the game explain how it differs from what players of its genre expect?
18. N05.1 Is every area of the build (characters, stages, effects, sound) at the same level of polish?
19. N05.2 (if the original has one) Is the collection mode present and rewarding to browse?
20. N05.3 Does the build have at least one feature or moment that feels special?
21. N06.1 Does the core action have a build-up and a satisfying release?
22. N06.2 Is there more than one viable way to win or progress?
23. N06.3 (if the original has one) Do players get regular visible goals and rewards?
24. N06.4 Do variants feel clearly different while running on one shared system with different numbers?
25. N07.1 Can the game's risk/reward loop be stated in one sentence, and is it in the build?
26. N07.2 Is the main action presented with a clear, readable effect that shows what it does?
27. N07.3 Do stages or characters differ in rules or physics, not only in art?
28. N07.4 Was balance tuned after the final performance settings were fixed?
29. N08.1 Does the player get enough visible information to make a read in battles?
30. N08.2 Can the player progress at every growth stage without a hard wall?
31. N08.3 Do routine actions have their own animations that support the game's fantasy?
32. N08.4 Were time-based needs (hunger, timers) checked on the real target build?
33. N09.1 Does the game speed match the intended audience (and the original)?
34. N09.2 Does each mode use parameters tuned for that mode on the same shared mechanic?
35. N09.3 Does each playable character have at least one move unique to them?
36. N09.4 (if the original has summons) Can opponents see and respond to a summon?
37. N09.5 (if the original has it) Can players pick or weight stage music?
38. N10.1 Does each level start with a simpler segment before demanding all the controls?
39. N10.2 In fixed-length segments, do music cues line up with the action?
40. N10.3 Are enemies large enough on screen to aim at comfortably?
41. N10.4 Do a small number of inputs combine into many distinct moves?
42. N10.5 Is story delivered mostly during play, in the original's tone?
43. N10.6 Do weapon or loadout choices change how the character plays, with no single best pick?
44. N10.7 (if the original has it) Does the team mode create a defend-and-attack swing at the end?
45. N11.1 Do different modes or versions reuse the same mechanics rather than copies?
46. N11.2 Can fast-moving characters and projectiles be followed at the target resolution?
47. N11.3 (if the original has them) Do power-up modes use one shared stat-modifier system?
48. N11.4 Does the build hold its target frame rate in the busiest scene?
49. N12.1 Does the plan state the game's concept in one short phrase?
50. N12.2 Were movement and timing values tuned to the game's chosen tempo, not reused from another speed?
51. N12.3 Does the plan list per-character needs across mechanics, animation, sound and look?
52. N12.4 Do collectibles have a gameplay use and come from play?
53. N12.5 Can players use power to ease difficulty, with rewards scaled so challenge still pays more?
