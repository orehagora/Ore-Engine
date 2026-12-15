# B: Game Essence

Source videos: 004, 005, 006, 007 (episodes B01 to B29).
"Game essence" is his name for the push and pull of a game: the player takes a risk to get a reward, and the two sit right next to each other. Strategy is how the player manages that risk to get the reward. The category shows the idea in shooters, platformers, fighters, puzzlers, RPGs, strategy games and action games; it adds stress and release, growth and progress, rewards that come first in design, peaks and valleys in difficulty, quick retries, fair consequences for good and bad play, and balance that keeps every option's strengths and weaknesses sharp. It is also honest about limits: more essence means less broad appeal, some games are fun without it, and a player who cannot finish the game gets nothing from it. This is the core chapter for the fun monitor.

## B01: Risk and Reward
Source: video 004, 00:15 to 10:03.

**B01.1 Put the reward where the risk is: the player should only be able to win by getting into danger.**
- Why: Push and pull is the core of a game's fun. In Space Invaders the cannon and the invaders both fire straight up or down, so when they are far apart there is no risk and no reward; moving under an invader raises the risk and at the same moment makes the kill possible. Mario can only beat a Koopa by jumping at it, which is the moment of highest risk.
- Planning: For every main verb (shoot, stomp, slash, grab), write down the danger the player must step into to use it, and confirm the reward is only reachable from inside that danger.
- Stitching: Set the player's attack reach and the enemy's threat zone so they overlap; if the player can hit from a spot the enemy cannot reach, that spot is a hole in the design.
- Check: Does every main way to beat an enemy require the player to enter that enemy's danger zone?
![Space Invaders: risk and reward both rise as the cannon closes in](images/004_s00105.jpg)
![Even closer: now the enemy can hit you and you can hit it](images/004_s00141.jpg)
![Mario: the stomp only works at the point of highest risk](images/004_s00476.jpg)

**B01.2 Treat strategy as the player's way of managing risk, and design so a smart way exists.**
- Why: Game essence is the fun of managing risk to get rewards (a property of the mechanics); strategy is how the player does it (a property of the player). Good mechanics let skill show as a better way, like intercepting invaders instead of chasing them: invaders move sideways, so their real attack range is diagonal; chasing from behind puts you in danger with no shot, meeting them head-on gives the same danger with a clear shot.
- Planning: For each enemy or hazard, write one "smart way" (a position, timing or approach) that gives the same reward for less risk, and one naive way that gives risk for nothing.
- Check: Does each main enemy or hazard have at least one learnable approach that is clearly safer for the same reward?
![Strategy = how you manage risks to get rewards](images/004_s00168.jpg)
![The invaders' true attack range is diagonal because they keep moving](images/004_s00203.jpg)
![Chasing from behind: in danger, but out of reach](images/004_s00238.jpg)
![Don't pursue, intercept](images/004_s00262.jpg)

**B01.3 Treat sizes, reaches and safe spots as balance values, not just looks.**
- Why: The width of the Space Invaders cannon sets how close it must get to hit, so it sets the risk; a different size would change how deep the game is. Mechanics that change risk, like hiding halfway under a bunker, also add essence.
- Planning: List the hitbox sizes, attack reaches and cover objects of player and enemies in the plan as tuning values with a reason, not as art.
- Stitching: When fitting collision shapes to models, keep the planned hitbox numbers; do not let the mesh size silently change the risk.
- Check: Are player and enemy hitbox and reach sizes written in the plan as tuned values, and kept when models are linked?
![The cannon's width decides the risk](images/004_s00279.jpg)
![Cover that lets you vary your risk is part of game essence](images/004_s00290.jpg)

**B01.4 Do not give the player a power that removes the risk without a matching cost.**
- Why: A three-way laser in Space Invaders might look cool but would wreck the push and pull. It could work only if something pushed back, such as enemies that also fire diagonally or limited ammo.
- Planning: For every power-up or upgrade, name what it costs or what new threat balances it.
- Check: Does every power-up that makes attacking safer come with a cost or a matching new threat?

**B01.5 Look for "ultimate risk, ultimate reward" moments and keep them.**
- Why: In Space Invaders' "Wall of Death", invaders at the bottom row mean Game Over if one gets past, yet their shots start below the cannon and cannot hit it. Extreme danger plus total safety for the cannon is thrilling (he suspects it was a bug, but loves it).
- Planning: Note any moment in the original where risk and reward peak together (last-second saves, point-blank hits) and keep its exact rules.
- Check: Does the plan keep the original game's highest-tension risk-and-reward moments with their exact rules?
![Wall of Death: ultimate risk, ultimate reward](images/004_s00350.jpg)

**B01.6 Chain a new reward with a new risk after each success.**
- Why: After the stomp, Mario can kick the shell and chase it for points or a 1-UP, but the shell can bounce back and hurt him. Each reward opens the next push and pull. Risk and reward must be close together and in the right amounts.
- Planning: For the main kill or success, write what the player can do next with the result (a shell, a drop, a combo) and what danger that brings.
- Check: Does the main success action open a follow-up chance that carries its own risk?

**B01.7 Expect more essence to cost broad appeal (see B17).**
- Why: He kept the first Kirby simpler on purpose so more people could play it.
- Check: covered by B17.1.
![More game essence, less broad appeal (Kirby's Dream Land)](images/004_s00585.jpg)

## B02: Squeeze and Release
Source: video 004, 10:12 to 12:40.

**B02.1 Squeeze the player with stress, then release it.**
- Why: Stress alone is not fun, but heavy pressure followed by sudden freedom feels great. A game with no stress at all would not be much fun. Stress can be an enemy, an obstacle or a puzzle; it only has to block progress.
- Planning: For each section, name the stressor and the moment of release (enemy down, door open, puzzle solved).
- Check: Does each section of the plan have a clear stressor and a clear release moment?
![Squeeze, then set them free](images/004_s00639.jpg)

**B02.2 After a release, give the player a new, better way to relieve the next stress.**
- Why: Experience, new skills, money for stronger weapons, or simply progress prepare the player for stronger foes. Giving the player a choice in how they get stronger boosts the essence further.
- Planning: Write the flow "apply stress, release, prepare for what's next" and list the reward after each challenge, including at least one choice.
- Check: Does beating a challenge give the player something that helps against the next one, with at least some choice involved?
![Reward the player with new ways to relieve stress](images/004_s00702.jpg)

**B02.3 Copy the reason a mechanic works, not just the mechanic.**
- Why: Copying what other games do without asking why gives nothing new; asking why leads to fresh ideas.
- Planning: For each mechanic taken from the original, write one line saying what push and pull or stress and release it creates.
- Check: Does every mechanic in the plan have a one-line reason for why it is fun?

## B03: Game Essence in Role-Playing Games
Source: video 004, 12:50 to 15:14.

**B03.1 Make exploration a "press your luck or get out" choice.**
- Why: RPGs need an adventure into danger: the deeper you go, the stronger the enemies and the bigger the reward. Falling in battle loses the spoils, so pushing on is a real gamble. Games that let you leave dungeons at will or skip resource worries are more casual, but can keep tension by making single battles harder.
- Planning: State what the player loses on defeat and what they gain by going deeper; if exits are free, raise single-battle difficulty instead.
- Check: Does going deeper carry a real loss on failure, or, if not, are single battles hard enough to keep tension?
![Press your luck, or get out while you can](images/004_s00796.jpg)

**B03.2 Let enemies show their weaknesses, and reward the player for reading them.**
- Why: The player sizes up an enemy by its look and behavior ("it might burn"), tries it, and gains player experience when it works. Persona rewards exploiting weaknesses with extra turns, which adds rhythm and pushes players to use them. Keep it simpler for casual games.
- Planning: Give enemies visual hints of their weakness and a clear bonus for using it.
- Stitching: Link the weakness hint to the model or animation (color, element effect) so the player can read it.
- Check: Can the player guess an enemy's weakness from how it looks or acts, and is exploiting it clearly rewarded?
![Reading the enemy and trying fire: "Fire worked!"](images/004_s00853.jpg)

## B04: Fun Beyond Game Essence
Source: video 004, 15:23 to 22:01.

**B04.1 Know which other source of fun a game leans on, and add risk and reward where it fits.**
- Why: Push and pull is only one part of fun. His seven kinds that do not rely on it purely: games fun to control (needs fine tuning of feel), adventure games and visual novels (story built on interactivity), cinematic and story games (story pushes players on to face risks), licensed games (fan experience first), real-life simulations (a few sounds make players imagine a whole world), building and crafting (risk added by falls, defense, dangerous gathering), and rhythm games (strict timing, as in beatmania, adds risk; a loose window would be boring). Sports already have push and pull built in.
- Planning: Name the game's main source of fun from this list (or game essence), and where the original adds risk to it (fall damage, strict timing windows), keep it.
- Check: Does the plan name the game's main source of fun, and keep the original's risk elements around it (fall damage, strict timing, dangerous gathering)?

**B04.2 In real-life games, use small sensory details so the player imagines the world beyond the screen.**
- Why: In a train simulator a few simple sounds (doors clattering, feet shuffling) make the player feel people boarding.
- Planning: List the few small sounds and details that suggest the world off-screen.
- Stitching: Hook those sounds to their events (doors, footsteps) so they play at the right moment.
- Check: Do key world events have small sounds or details that suggest life beyond what is shown?

## B05: The Fiend's Cauldron
Source: video 004, 22:10 to 26:50.

**B05.1 Let the player bet on difficulty: higher risk pays a higher reward.**
- Why: In Kid Icarus: Uprising the player pours hearts (currency) into the cauldron to raise Intensity from the default 2.0 up to 9.0. Enemies grow tougher, but the player earns more hearts and better weapons. Failing spills some hearts and drops the Intensity; spending hearts can lower it to 0.0, which is close to invincible. Big risk, big reward, and the player rarely gets stuck.
- Planning: If the game has a difficulty choice, tie a reward to it, and let failure lower the difficulty with a small cost instead of a "switch to Easy?" prompt.
- Check: If the game has selectable difficulty, does a harder choice pay a bigger reward, and does failure ease the difficulty without humiliating the player?
![Default Intensity 2.0, set by betting hearts](images/004_s01364.jpg)
![Intensity 2.0 vs 9.0](images/004_s01379.jpg)
![Failing spills hearts from the cauldron](images/004_s01404.jpg)

**B05.2 Make the way to make the game easier very clear to beginners.**
- Why: He suspects it was not clear enough that going below 2.0 lowered the difficulty, and newcomers needed that most. The constant pressure also made the game feel too hardcore, and big stages with no respawn where you died did not mesh with it.
- Planning: The easier option must be named and explained in plain words on screen.
- Check: Is the way to lower difficulty clearly labeled and easy for a beginner to find?
![The easy end of the scale ("Effortless") was not obvious enough](images/004_s01531.jpg)

**B05.3 If difficulty can be changed freely, still find a way to reward strong play.**
- Why: Changing difficulty at any time is right and necessary, but he still wishes strong play could be rewarded.
- Check: If difficulty can be changed at any time, does playing on harder still earn something extra?

## B06: Let Players Cheat the System
Source: video 004, 26:59 to 29:36.

**B06.1 Leave a few in-game exploits where players gain without risk.**
- Why: Strategy is cutting losses and raising gains, sometimes taking a bigger loss for a bigger gain. Games are complex enough that players find ways to gain without loss: luring enemies off ledges in Dark Souls, farming metal slimes in Dragon Quest, resetting until they get the result they want. These stick in memory and are fun. Just following the set path is not. This does not cover letting players edit game values.
- Planning: When the original has known farming spots or tricks, keep them; do not "fix" them during debugging.
- Check: Does the plan keep the original's known in-game exploits and farming spots instead of removing them?

## B07: Falling Sells the Feeling of Flight
Source: video 005, 00:15 to 02:36.

**B07.1 Give every freedom an opposing force.**
- Why: Flying only feels complete when falling is possible; high speed needs things that slow you down. A sky with nothing to crash into has no tension, which is why space flight games are harder to get right than ones near the ground, and high-altitude dogfights come together more slowly than stages with terrain and obstacles. Instead of a penalty, a requirement to fly works too. Player attacks and enemy attacks come as a set.
- Planning: For every movement power (fly, dash, glide, high speed), write its opposing element: falling, crashing, a speed limit, or a requirement to use it.
- Check: Does every movement power in the plan have a stated opposing force or requirement?

**B07.2 Place "thread the needle" spots near the ground and obstacles.**
- Why: Flying under a long bridge in Ace Combat feels great because hitting the bridge or water ends you. The fun is in just scraping by.
- Planning: Put tight gaps and obstacles near fast or flying movement so the player is tempted to risk them.
- Stitching: Make the collision of those gaps exact and fatal or costly, as in the original.
- Check: Does the level offer optional tight passages that tempt a skilled player and punish a miss?
![Flying under the bridge in Ace Combat](images/005_s00064.jpg)

**B07.3 Mix movement that can and cannot do the powerful thing.**
- Why: In Kirby Air Ride, finding launch spots is fun, and some machines can fly while others cannot; both make flight more enjoyable. Superhuman movement feels good only if its contact with the surroundings is spot-on.
- Check: Is the powerful movement limited to certain spots, characters or vehicles, so it feels special?

## B08: Do We Really Need Enemies?
Source: video 005, 02:46 to 05:52.

**B08.1 Build the loop stress, relief, growth, progress.**
- Why: An obstacle (stress) is removed (relief); the player gets stronger (growth), which makes the next obstacle easier and lets them go further (progress). Relief, growth and progress are the fun, but they need stress first. Undertale can be finished without killing, yet still has plenty of stress, and the extra stress of the pacifist route makes relief feel better.
- Planning: Map the four steps for the main loop and check none is missing.
- Check: Does the main loop contain all four of stress, relief, growth and progress?
![Stress, relief, growth, progress](images/005_s00263.jpg)

**B08.2 Stress can come from story peril or costs, not only enemies.**
- Why: Heroes in danger is stress; paying for things is stress and relief: an expensive item gives something to save toward. A mining game with endless resources and nothing to spend them on would be pointless.
- Check: Does every resource the player collects have a use, and is at least one valuable item expensive enough to save toward?

## B09: Consider Rewards First
Source: video 005, 06:01 to 08:32.

**B09.1 Design the rewards as soon as the game's bones exist.**
- Why: Rewards are where the player's investment comes from. A score alone is not enough now; power-ups, money, experience and skill points are expected. Progress is a reward, but not enough on its own. In Smash Ultimate, Spirits unlocked from the start would have had no joy.
- Planning: Have a reward section in the plan: what each enemy, mission and boss gives.
- Check: Does the plan list what every enemy, mission and boss rewards the player with?

**B09.2 Pair every saved-up reward with something worth spending it on.**
- Why: Money and points need a way to spend them, and what they buy must be appealing. Materials work well when the crafted result feels like profit and a must-have.
- Planning: For each currency or material, list what it buys and why the player wants it.
- Check: Does every currency or material have desirable things to spend it on?
![Earn rewards, spend rewards](images/005_s00418.jpg)
![Crafting must feel like profit, with a must-have result](images/005_s00440.jpg)

**B09.3 Do not let collecting become the only thing the player does.**
- Why: Gathering can be fun but turns into a chore when collecting is all there is.
- Check: Is collecting mixed with other activity, rather than being the whole game?

## B10: Do Competitive Games Have to Be Complex?
Source: video 005, 08:41 to 12:31.

**B10.1 Add moves until there is push and pull, and give each move a role and a weakness.**
- Why: A fighter with no walking and one punch is just button mashing. Walking adds range; a kick with longer recovery than the punch, so a miss can be punished, adds push and pull; jumping, guarding and throwing add depth. Karate Champ (1984) had over 20 moves; Street Fighter (1987) had moves too hard to use; Street Fighter II gave each move a clear role. Games meant for hundreds of matches need some complexity; casual games need less.
- Planning: For each move, write its role and its punishable weakness (recovery, range, startup).
- Check: Does each player move have a clear role and a weakness the opponent (or AI) can punish?
![A kick with longer recovery than the punch can be countered](images/005_s00572.jpg)

**B10.2 Question every inherited rule; drop ones that add no push and pull.**
- Why: Long-running genres pile up complex rules that add nothing. He re-examined mechanics each project, so every Smash game has slightly different jump mechanics.
- Planning: List the original's rules and mark any that add complexity without push and pull (accuracy to the original still wins).
- Check: Has every rule in the plan been checked for whether it adds push and pull?

## B11: Game Essence in Puzzle Games
Source: video 005, 12:40 to 15:16.

**B11.1 In puzzles, make the danger grow and let big clears need big risk.**
- Why: Pentomino (where Tetris came from) has no game essence, like a jigsaw. Tetris does: the risk is blocks piling up, the higher the stack the less time to think, clearing lowers risk, and clearing many lines at once needs you to stack high. Speeding up over time raises the risk. Later ports let you slide and rotate pieces after landing, which invites even more risk.
- Planning: Name what piles up (the risk), how the player removes it, and why bigger clears need more risk; add a pace that speeds up.
- Check: Does a bigger clear or score require the player to let the danger build up first?
![Risk in falling-block games is the stack itself](images/005_s00813.jpg)
![Great risk is needed to clear a lot at once](images/005_s00823.jpg)
![Slide and rotate after landing: clinging to life invites more risk](images/005_s00841.jpg)

**B11.2 Start from why the action is fun, not from the action.**
- Why: Do not start with "blocks must disappear"; ask why making them disappear is fun. Because he understood the genre's essence, the core of Meteos took five minutes even though he is bad at such games.
- Check: covered by B02.3.

## B12: Dying Comes as a Relief?
Source: video 005, 15:25 to 17:40.

**B12.1 Make defeat a release of stress: restart fast and keep it impersonal.**
- Why: A study found competitive shooter players feel anxiety after a kill and relief when they die. Reasons: players do not empathize with the character, so death is not sad; rules (a running clock, a quick rematch) sweep away the disappointment if restarts are fast; and a kill is not the win, so it is not yet time to relax. "I lost, but next time!" is part of the fun.
- Planning: In competitive or wave modes, set short respawn or rematch times and plan what makes the player want to try again.
- Stitching: Wire the respawn/rematch to start quickly after a death.
- Check: After a defeat in a competitive or arena mode, does the player get back into play quickly with a reason to try again?
![Rules sweep away disappointment](images/005_s00986.jpg)

## B13: Mountain Climbing Is More Than Just Climbing
Source: video 005, 17:49 to 20:15.

**B13.1 Shape difficulty as peaks and valleys, not a steady slope.**
- Why: Keeping player and enemy strength in direct proportion is like climbing a steady slope with the same scenery and only rest stops: just work. Real climbs have peaks, plains and valleys.
- Planning: Draw the difficulty curve of the game: mark hard peaks, easy flats and dips, not a straight or smooth line.
- Check: Does the plan's difficulty curve have clear peaks and dips rather than a steady rise?
![A straight line or a smooth curve is not the goal](images/005_s01091.jpg)
![Peaks and valleys, with bosses at the peaks](images/005_s01141.jpg)

**B13.2 Make bosses demand a strategy, and reward beating them.**
- Why: Bosses should not just be stronger normal enemies; they should force the player to form a plan, and pay off well.
- Planning: For each boss, write the strategy it asks for and its reward.
- Check: Does each boss require a strategy that normal enemies do not, and give a clear reward?

**B13.3 Add flat stretches: unexpected empty spaces and places to rack up gains.**
- Why: In games full of enemies, a sudden empty area is a valley; spots where players can farm gains make exploring more fun.
- Check: Does the level plan include calm stretches and at least one place to gather extra gains?

**B13.4 Do not scale enemies with the player.**
- Why: Enemies that level with the player remove the reason to get ahead. Whatever fix is used should leave room for strategy.
- Check: Does getting stronger give the player a real advantage (enemies do not simply level up to match)?
![Enemies that level with you remove the incentive to get ahead](images/005_s01203.jpg)

## B14: Make Retries Quick
Source: video 005, 20:24 to 23:07.

**B14.1 Hand control back fast after a failure.**
- Why: Interest cools quickly between "Ugh, I blew it!" and getting control back; the longer the wait, the more players give up. Quick retries raise tolerance for difficulty. Tighten presentation and keep load times short. Being in control matters: even pressing a button to advance text is better than watching.
- Planning: Set a target time from failure to regained control and list every screen in between.
- Stitching: Measure that time in the build; cut unskippable sequences on retry.
- Check: Is the time from failure to the player having control again short (a few seconds), with no long unskippable waits?
![Make 'em quick!](images/005_s01267.jpg)
![Minimize the lack of control](images/005_s01312.jpg)

**B14.2 Make the failure effect felt but short, about a second.**
- Why: When the player loses they should feel it: flashy and impactful, but over fast. About a second, depending on genre.
- Stitching: Death/defeat animation plus effect lasts about one second before the retry flow.
- Check: Is the failure effect strong but about a second long?

**B14.3 Do not make retries free and mindless, and do not respawn the player into danger.**
- Why: Endless respawns where you died make the game feel mindless; find the middle ground. Players must not be hit the moment they respawn, losing without touching the controller.
- Stitching: Give a respawn a safe moment (enemies cleared from the spawn or a short guard).
- Check: Is the player safe for a moment after respawning, and does failure still cost something?

## B15: Is Your Game Appealing Enough to Start Over?
Source: video 005, 23:16 to 27:27.

**B15.1 If failure sends players back, give them something to look forward to.**
- Why: Permadeath and roguelikes (Rogue, Mystery Dungeon; roguelites like Hades and Dead Cells) suit small teams because content repeats, but most players will not repeat the same content forever. They need motivation: wanting to see what comes next. Variety (random items and events) helps. Souls players push on partly out of trust in the maker; a copy will not get that for free.
- Planning: List what the player sees or gets that is new on each repeat, and what tease of what comes next is shown.
- Check: When the player has to repeat content, is there something new or a visible goal ahead that makes them want to continue?
![Motivation = something to look forward to](images/005_s01545.jpg)

**B15.2 Check what a stuck player keeps seeing.**
- Why: High difficulty means low progress; if more players than expected hit a wall, they look at the same scenery again and again. Think about how players feel repeating one area.
- Planning: For the hardest walls, note what the player repeats and how long the repeat is.
- Check: At the hardest points, is the section a stuck player must repeat short and not tiring to replay?
![A difficulty wall: what scenery do stuck players see?](images/005_s01571.jpg)

## B16: Game Essence in Shooting Games
Source: video 006, 00:15 to 02:43.

**B16.1 Reward getting close with more damage output.**
- Why: In Darius only a few shots can be on screen, so from the back you run out; up front you fire far more, and bombs drop faster near enemies and terrain. Against bosses, hanging back is safe but slow; hugging the boss kills it fast.
- Planning: Give close range a damage-rate advantage the player can feel.
- Check: Does fighting closer give a clearly higher damage rate than fighting from safety?
![Darius: close to the boss, high risk, many hits](images/006_s00091.jpg)

**B16.2 Place rewards and enemies next to hazards, and give weapons trade-offs.**
- Why: In Gradius terrain kills you, so enemies on terrain are a risk; power-ups sit by terrain. Each weapon has pros and cons: the double cannon hits enemies above but fires only two shots and is worse than the laser straight ahead. "What downsides will you accept for what upsides?" works in any game. Wiping every enemy easily feels good briefly but has no push and pull.
- Planning: For each weapon, list a strength and a weakness; place some pickups next to hazards.
- Check: Does each weapon or loadout have a clear weakness as well as a strength?
![Gradius: double cannon vs laser](images/006_s00121.jpg)

**B16.3 Do not chase essence so far that the game loses flair or feels like a chore.**
- Check: covered by B17.1.

## B17: More Game Essence Means Less Broad Appeal
Source: video 006, 02:52 to 06:41.

**B17.1 Pick the target audience, then set the amount of risk to match.**
- Why: Too much essence and too many rules make a game hard to grasp. Kirby's Dream Land lets Kirby neutralize enemies early by inhaling, spit them back with even longer range, take six hits, and fly over pits. Smaller inhale range, one-hit deaths, no flight or more slippery control would raise the essence but cut the appeal. It is less thrilling than Mario, but it did what it set out to do.
- Planning: State the target player (beginner, casual, hardcore) and list the knobs used: hit points, reach, recovery tools, control inertia. For a port, match the original's settings.
- Check: Does the plan state the target audience, and do health, reach, recovery tools and control slipperiness match it?
![Kirby inhales enemies before the risk gets high, then spits them with more reach](images/006_s00255.jpg)

**B17.2 Scale the reward with the risk.**
- Why: Balanced well, risk and reward scale in near-perfect proportion: big risk, big joy; low risk, low reward.
- Planning: For each risky action, check its payoff is as big as its danger, and small safe actions pay little.
- Check: Do riskier actions always pay more than safe ones?
![High risk earns the armor of legend](images/006_s00300.jpg)

**B17.3 Remember beginners feel risk far more strongly.**
- Why: A small risk to an experienced player can be a brick wall to a beginner. Be kind to beginners.
- Check: Has the plan rated the main challenges from a beginner's view as well as an expert's?
![The same risk looks small to one player and huge to another](images/006_s00331.jpg)

## B18: The Shoryuken Command
Source: video 006, 06:50 to 11:34.

**B18.1 Make the input itself pass through danger before the payoff.**
- Why: The shoryuken command is forward, down, down-forward, attack. Forward walks toward the enemy and drops your guard; down leaves you open from above; down-forward drops all defenses. Then the press turns that worst position into an invincible anti-air. The risk is built into the input.
- Planning: For special moves, check whether the input or windup leaves the player exposed in proportion to the move's power (keep the original's inputs).
- Check: Are strong special moves preceded by a moment of exposure (input or windup) that matches their power?
![Down-forward: all your defenses are down](images/006_s00523.jpg)

**B18.2 Make the move strongest when used at the riskiest moment.**
- Why: In Street Fighter II an early hit deals more damage and the start is invincible, so the closer the opponent, the better it works, but being close means more danger if you miss.
- Stitching: Set the damage and invincible frames on the early part of the move.
- Check: Do counter-type moves reward closer or later timing with more damage?
![Early impact = high damage, later impact = low damage](images/006_s00554.jpg)

**B18.3 Balance input difficulty, input time, the opponent's speed and the cost of missing together.**
- Why: The shoryuken balances these four very well. The light, medium and heavy versions differ in height and strength (he would have made heavy stronger). A high-risk move should deliver a big reward.
- Planning: For each special move, note input difficulty, input time, enemy speed it answers, and what happens on a miss.
- Check: Is each special move's miss punishment matched by a payoff of the same size?
![The four factors the shoryuken balances](images/006_s00595.jpg)
![Low risk vs high risk versions](images/006_s00613.jpg)

**B18.4 If a simple input exists, give the full input a bigger reward, but not so big it splits players.**
- Why: In Smash, Ryu's one-button shoryuken is weaker than the command version, which has more power and invincibility. Making the command essential would have split players who can and cannot do it.
- Check: Where a move has an easy and a hard input, is the hard one rewarded without being required?
![One-button vs command input in Smash](images/006_s00638.jpg)

## B19: The Pros and Cons of Leaderboards
Source: video 006, 11:43 to 14:47.

**B19.1 Show ranking in a way that feels like success, not endless losing.**
- Why: Rankings give a purpose and a reason to aim higher, but 400th or 10,000th place saps motivation, and seeing the top player shows how far away you are. Smash's Global Smash Power counts upward against the total player count, so a higher number is better; it hides the world's top player and filters cheaters. Elite Smash gives the best players a group of their own.
- Planning: If the game has a score table, present ranks so a typical player sees a number they can feel good about.
- Check: If the game ranks players, does a typical player see their result as progress rather than a distant place?
![Traditional leaderboard vs Global Smash Power](images/006_s00814.jpg)
![Seeing 100,000th makes players give up](images/006_s00845.jpg)

**B19.2 Match opponents by skill but keep the range wide enough to find a match.**
- Why: Too narrow and nobody is found; too broad and skill levels clash. For this repo, opponents are AI, so this applies to picking AI strength.
- Check: Is the AI opponent's strength matched to the player's skill?

## B20: What Is "Play"?
Source: video 006, 14:56 to 18:34.

**B20.1 Name which of the four kinds of play the game uses: competition, chance, imitation, vertigo.**
- Why: Roger Caillois' Man, Play and Games (1958) splits play into agon (competition), alea (chance, such as random items), mimicry (imitation, such as simulators) and ilinx (vertigo, such as roller coasters and fast scrolling). Game essence is mostly agon, where clever play decides the winner. His games mix all four.
- Planning: Write which of the four the game uses and how.
- Check: Does the plan state how the game uses competition, chance, imitation and vertigo?
![The four elements of play](images/006_s00983.jpg)

**B20.2 Use imitation of reality to make feedback rich: hard floors, powerful windups, painful hits.**
- Why: Things should look and sound like they would in reality so the game reads at once. Vertigo is the gut feeling, like knocking an enemy back after a struggle or the fear of falling.
- Stitching: Give floors, windups and hits matching look, sound and reaction (big windup for a big attack, painful hit sound for a heavy hit).
- Check: Do big attacks have readable windups, and do heavy hits look and sound painful?
![A powerful windup reads as powerful](images/006_s01017.jpg)

## B21: Faithfulness Comes First in Licensed Games
Source: video 006, 18:43 to 22:19.

**B21.1 For a game based on another work, be faithful first, then find the fun.**
- Why: Licensed games are hard to make fun because the source limits the design and the story is already known. Fans want faithfulness and to feel the love for the work; product value comes before push and pull. Sometimes the setting itself is perfect for a game (Megami Tensei's computer-summoned demons; demon fusion came from the game makers). Characters with little to copy give more freedom: Captain Falcon's Falcon Punch exists because he did little in his own game.
- Planning: For a recreation (this repo's work), match the original's mechanics and feel first (as the brief says); invent only where the original gives nothing.
- Check: Is every invented mechanic in a place where the original gives nothing to copy?

## B22: Game Essence in Action Games
Source: video 006, 22:29 to 25:16.

**B22.1 Give every action verb a built-in risk next to its reward.**
- Why: His list: jumping (closer to the ledge clears more but risks falling); dashing (faster, but harder to control, costs stamina, runs you into hazards); melee (only from up close, where you can be hit); firearms (attack from safety but use ammo; longer range weapons have less ammo; the enemy can shoot back; finding a firing spot); dodging (avoids a hit but makes other actions harder for a moment); parrying (waiting till the last moment turns massive risk into massive reward); hiding (safe but cannot attack; waiting for enemies to come near is a risk).
- Planning: Make a table of the player's verbs with the reward and the risk of each.
- Stitching: Implement the costs as well as the benefits: dash stamina, ammo, dodge recovery, parry window.
- Check: Does every player verb in the plan have both a reward and a risk listed, and are the risks implemented?

## B23: Making "Work" Games Fun
Source: video 006, 25:25 to 28:49.

**B23.1 For games without push and pull, build the work, earn, upgrade loop.**
- Why: Car Mechanic Simulator, Cookie Clicker, House Flipper and PowerWash Simulator have little risk but are hard to stop. They share real-world inspiration (the mind fills in detail and the wanted result drives the work), profit (work, earn money, buy tools or skills that make work easier; the first thing to design), getting sucked in, and a feeling of wasting time. Without a clear ending, put the goal so far away players cannot see it.
- Planning: For a work-style game, write the loop of work, money, tools and the far-off goal.
- Check: For a game with little risk, does the plan have a working loop where earnings buy tools that make the work faster?
![Work, earn money, buy tools or skills](images/006_s01640.jpg)

## B24: Better Than Not Being Able to Beat the Game
Source: video 007, 00:15 to 02:51.

**B24.1 Make sure every player can reach the end, even if help weakens the challenge.**
- Why: Catharsis is strongest on the line between victory and defeat, but a game a player cannot beat is worthless to them, worst of all a wall at the very end. RPGs let you grind; action games do not. Suggesting lower difficulty after repeated failure (Metal Gear Solid V) or letting players skip a stage (GTA V) is better than being stuck. Games that make you restart to change difficulty have a basic flaw. Letting players change difficulty any time, without humiliating them, makes a big difference. Hardcore games are valid but not every player wants that.
- Planning: Write the help offered to a stuck player (difficulty change at any time, skip, assist) and make sure no late spike lacks it.
- Check: Can a player who fails repeatedly get help (difficulty change, skip or assist) without restarting the game?
![Difficulty and fun](images/007_s00022.jpg)
![Skip the mission as if you had won](images/007_s00080.jpg)

## B25: Mandatory Strategies and Strategic Balance
Source: video 007, 03:00 to 04:57.

**B25.1 Choose on purpose between set strategies and strategic freedom.**
- Why: Nintendo bosses often have one crafted answer (hit the eye with the slingshot, then slash): well made but close to a tutorial. Castlevania lets you fight any way you like, which can feel flavorless and weaker in push and pull. Persona has an ideal strategy found by trial; Monster Hunter lets players pick weapons by skill or foe; Breath of the Wild feels less mandatory. Both ways are valid; pick one for your game, do not just copy.
- Planning: For each boss, write whether it has a set solution or open solutions, matching the original.
- Check: Does the plan say for each boss whether it uses a set strategy or open freedom, and does that match the original?
![Set strategy vs strategic freedom](images/007_s00237.jpg)

## B26: Game Essence in Strategy Games
Source: video 007, 05:06 to 07:49.

**B26.1 Start from a fair draw, then give units clear strengths, weaknesses and costs.**
- Why: Two identical armies must draw, or the game is unfair. Rock, paper, scissors against an identical team is a draw; changing your mix to win big is the core. Depth comes from differences: cheaper rocks, paper with double attack, scissors that leap. Infantry loses to tanks, tanks to helicopters, helicopters to anti-air, anti-air to infantry. Strengths, weaknesses and costs must be set with care.
- Planning: For each unit, list what it beats, what beats it, and its cost; check no unit beats everything.
- Check: Does every unit have a counter, and is every unit's cost in line with its strength?
![Rock, paper, scissors against an identical team is a draw](images/007_s00347.jpg)

**B26.2 Use position and range for push and pull, and be careful with random misses.**
- Why: Random dodge chances keep players alert but can feel unfair, and games work without them. In chess and shogi, and map-weapon games, the push and pull is attack range and holding good positions. The more there is to think about, the deeper the game, but the traits must be allocated wisely.
- Check: Do random hit/miss rolls, if used, avoid deciding big outcomes on luck alone?
![Random misses: "Phew!" for one side, "What?!" for the other](images/007_s00409.jpg)

## B27: How Good Were the Player's Actions?
Source: video 007, 07:58 to 10:26.

**B27.1 Set rewards and penalties by how good or bad the player's action really was.**
- Why: Base difficulty, rewards and penalties on the quality of the action, not just the story. A big penalty for a really bad act (stealing from the shop in Link's Awakening) can be fun, but ask whether and how the player can make up for it. Success and failure should each get fitting results. Smash's smash attack is slow and leaves you open, so landing it earns more damage and knockback than the quick neutral attack. Score games give more points for tougher enemies; damage can change with where you hit; breaking a monster's tail stops tail attacks and raises rewards.
- Planning: For each action, rate its difficulty or risk, and set its reward to match; for each penalty, write how the player can recover.
- Stitching: Set damage, knockback and score values so slower, riskier attacks pay more.
- Check: Do harder or riskier actions earn proportionally more, and can players recover from big penalties?
![Neutral attack vs smash attack: low risk low reward, high risk high reward](images/007_s00557.jpg)
![Break the tail to stop tail attacks and boost rewards](images/007_s00576.jpg)

**B27.2 Keep some surprise: a rare, rich, hard-to-catch target.**
- Why: Push fairness too far and the game is predictable. An unusually lucrative enemy that is hard to beat (high HP or flees, like the metal slime) becomes a special goal.
- Check: Is there at least one rare, high-value target that is hard to get?

## B28: Amplify Both Strengths and Weaknesses
Source: video 007, 10:35 to 13:15.

**B28.1 When something is too strong, do not flatten it: keep its peak and add a cost elsewhere.**
- Why: The obvious fix (cut the strength, ease the weakness) makes characters alike and the game bland. Keep peaks and valleys so players argue "A is better!" "No, B!" and settle it in a match. Character variety is the game's lifeblood. A move has many parts: power, speed, duration, windup, follow-through, range, hitbox size, animation speed, knockback, combo ability, shield damage. To adjust, keep the signature power and, for example, lengthen the follow-through or shrink the hitbox. This applies to non-competitive games too.
- Planning: For each character, weapon or vehicle, list its standout strength and its clear weakness.
- Stitching: When tuning, change follow-through, hitbox or windup before cutting a signature strength.
- Check: Does every playable character, weapon or vehicle keep a standout strength and a clear weakness?
![The "obvious" fix shaves off both strength and weakness](images/007_s00660.jpg)

## B29: Give Yourself a Handicap When Balancing Your Game
Source: video 007, 13:24 to 15:45.

**B29.1 Tune difficulty well below what feels right to the team.**
- Why: The team knows the game; if they barely scrape by, buyers will not finish. Tuning to the best player is impossible for others; even the average team member is too skilled. Fresh testers help but get used to it and lack time. He plays one-handed, or with half health or one life, to simulate a new player. Make it easier than you think, and it will be right. Hard-game joy is real, but the dev team is not the standard.
- Planning: Plan a playtest with a handicap (one hand, half health, one life) or a fresh tester; for this repo, run the auto-player at a reduced skill setting.
- Check: Has the difficulty been tested with a handicapped or new player, and can that player finish?
![The team's skill makes them a bad measure of difficulty](images/007_s00869.jpg)
![Handicaps: play one-handed, start with half health, one life](images/007_s00913.jpg)

## Fun-score checklist

1. B01.1 Does every main way to beat an enemy require the player to enter that enemy's danger zone?
2. B01.2 Does each main enemy or hazard have at least one learnable approach that is clearly safer for the same reward?
3. B01.3 Are player and enemy hitbox and reach sizes written in the plan as tuned values, and kept when models are linked?
4. B01.4 Does every power-up that makes attacking safer come with a cost or a matching new threat?
5. B01.5 Does the plan keep the original game's highest-tension risk-and-reward moments with their exact rules?
6. B01.6 Does the main success action open a follow-up chance that carries its own risk?
7. B02.1 Does each section of the plan have a clear stressor and a clear release moment?
8. B02.2 Does beating a challenge give the player something that helps against the next one, with at least some choice involved?
9. B02.3 Does every mechanic in the plan have a one-line reason for why it is fun?
10. B03.1 Does going deeper carry a real loss on failure, or, if not, are single battles hard enough to keep tension?
11. B03.2 Can the player guess an enemy's weakness from how it looks or acts, and is exploiting it clearly rewarded?
12. B04.1 Does the plan name the game's main source of fun, and keep the original's risk elements around it?
13. B04.2 Do key world events have small sounds or details that suggest life beyond what is shown?
14. B05.1 If the game has selectable difficulty, does a harder choice pay a bigger reward, and does failure ease the difficulty without humiliating the player?
15. B05.2 Is the way to lower difficulty clearly labeled and easy for a beginner to find?
16. B05.3 If difficulty can be changed at any time, does playing on harder still earn something extra?
17. B06.1 Does the plan keep the original's known in-game exploits and farming spots instead of removing them?
18. B07.1 Does every movement power in the plan have a stated opposing force or requirement?
19. B07.2 Does the level offer optional tight passages that tempt a skilled player and punish a miss?
20. B07.3 Is the powerful movement limited to certain spots, characters or vehicles, so it feels special?
21. B08.1 Does the main loop contain all four of stress, relief, growth and progress?
22. B08.2 Does every resource the player collects have a use, and is at least one valuable item expensive enough to save toward?
23. B09.1 Does the plan list what every enemy, mission and boss rewards the player with?
24. B09.2 Does every currency or material have desirable things to spend it on?
25. B09.3 Is collecting mixed with other activity, rather than being the whole game?
26. B10.1 Does each player move have a clear role and a weakness the opponent (or AI) can punish?
27. B10.2 Has every rule in the plan been checked for whether it adds push and pull?
28. B11.1 Does a bigger clear or score require the player to let the danger build up first?
29. B12.1 After a defeat in a competitive or arena mode, does the player get back into play quickly with a reason to try again?
30. B13.1 Does the plan's difficulty curve have clear peaks and dips rather than a steady rise?
31. B13.2 Does each boss require a strategy that normal enemies do not, and give a clear reward?
32. B13.3 Does the level plan include calm stretches and at least one place to gather extra gains?
33. B13.4 Does getting stronger give the player a real advantage (enemies do not simply level up to match)?
34. B14.1 Is the time from failure to the player having control again short (a few seconds), with no long unskippable waits?
35. B14.2 Is the failure effect strong but about a second long?
36. B14.3 Is the player safe for a moment after respawning, and does failure still cost something?
37. B15.1 When the player has to repeat content, is there something new or a visible goal ahead that makes them want to continue?
38. B15.2 At the hardest points, is the section a stuck player must repeat short and not tiring to replay?
39. B16.1 Does fighting closer give a clearly higher damage rate than fighting from safety?
40. B16.2 Does each weapon or loadout have a clear weakness as well as a strength?
41. B17.1 Does the plan state the target audience, and do health, reach, recovery tools and control slipperiness match it?
42. B17.2 Do riskier actions always pay more than safe ones?
43. B17.3 Has the plan rated the main challenges from a beginner's view as well as an expert's?
44. B18.1 Are strong special moves preceded by a moment of exposure (input or windup) that matches their power?
45. B18.2 Do counter-type moves reward closer or later timing with more damage?
46. B18.3 Is each special move's miss punishment matched by a payoff of the same size?
47. B18.4 Where a move has an easy and a hard input, is the hard one rewarded without being required?
48. B19.1 If the game ranks players, does a typical player see their result as progress rather than a distant place?
49. B19.2 Is the AI opponent's strength matched to the player's skill?
50. B20.1 Does the plan state how the game uses competition, chance, imitation and vertigo?
51. B20.2 Do big attacks have readable windups, and do heavy hits look and sound painful?
52. B21.1 Is every invented mechanic in a place where the original gives nothing to copy?
53. B22.1 Does every player verb in the plan have both a reward and a risk listed, and are the risks implemented?
54. B23.1 For a game with little risk, does the plan have a working loop where earnings buy tools that make the work faster?
55. B24.1 Can a player who fails repeatedly get help (difficulty change, skip or assist) without restarting the game?
56. B25.1 Does the plan say for each boss whether it uses a set strategy or open freedom, and does that match the original?
57. B26.1 Does every unit have a counter, and is every unit's cost in line with its strength?
58. B26.2 Do random hit/miss rolls, if used, avoid deciding big outcomes on luck alone?
59. B27.1 Do harder or riskier actions earn proportionally more, and can players recover from big penalties?
60. B27.2 Is there at least one rare, high-value target that is hard to get?
61. B28.1 Does every playable character, weapon or vehicle keep a standout strength and a clear weakness?
62. B29.1 Has the difficulty been tested with a handicapped or new player, and can that player finish?
