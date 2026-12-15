# M: Grab Bag (part 1, M01-M17)

Source videos: 031, 032, 033 (episodes M01 to M17).
Grab Bag is his catch-all category of lighter talks. Many episodes are about his own life and work (game awards, exercise, his cat, his company, remote work, concerts, his childhood) and give no game-design advice; those are summarised briefly and tagged as not scored. The episodes that matter most for building games are M01 (input lag ruins controls), M10 (a new game must offer something fresh), M13 (what made the Famicom feel like a dream machine) and especially M14, the development secrets of the original Kirby: reusing art to save memory, big forgiving bosses, hand-made enemy paths, a camera that stops when you are knocked away, and embracing mystery.

## M01: Down with Lag!
Source: video 031, 00:35 to 05:13.

**M01.1 The game must react on the very frame the button is pressed; treat any added input delay as a bug.**
- Why: even a game with great response is ruined by lag. At the E3 2018 Treehouse event the setup had so much lag it ruined the controls, yet the crew that tested it never noticed. Many people do not recognise lag when they see it, so someone has to check for it on purpose.
- Planning: the plan states that jump, attack and other main actions start on the frame of the press (or the original game's exact startup frames), with no extra buffering delay added by the engine.
- Stitching: after linking input to actions, test press-to-motion on a simple, instant action (a jump) and count frames.
- Check: does the main action (jump/attack) visibly start on the frame of the press, or within the original game's own startup frames?
- Examples: at 60 fps, one frame is 16.67 ms. His test: play an NES game (Kirby) and see whether the jump comes the instant you press.
![No lag vs with lag: the same jump press](images/031_s00155.jpg)

**M01.2 Test the feel on a low-latency display setup (game mode on, picture processing off), and check sound delay too.**
- Why: TV post-processing adds display latency; game/low-latency mode bypasses it. Home theatre systems can make hit sounds arrive late; analog audio or low-latency settings fix it. Display time is listed in milliseconds; lower is better.
- Planning: the feel check (fun-and-clean-up phase) is done on a low-latency screen with sound in sync, so lag from the setup is not mistaken for lag in the game.
- Check: was the game's feel judged on a setup with no display or audio delay, with hit sounds landing on the hit frame?
![At 60 fps, 16.67 ms is one frame](images/031_s00296.jpg)

## M02: Game Awards
Source: video 031, 05:29 to 08:43.

No game-design rules. His view: the game you like best is number one; games are too varied to rank against each other. Awards are best as a way for creators and fans to celebrate, not a race. He chairs the Japan Game Awards' Game Designers Award, voted by directors of unique games, which rewards originality over sales.

**M02.1 Value originality, not just popularity, when judging a game.**
- Why: user-voted awards mostly follow sales; directors who know the struggle judge on ingenuity.
- Scope: team/process (not scored)

## M03: Exercise While You Game!
Source: video 031, 08:54 to 11:33.

Personal habit, no game-design rules: he rides an exercise bike while playing (racing games make it easy, stealth games make you slow down), sometimes for two hours, and warns not to overdo it.

**M03.1 Exercise a little; people who exercise are more productive.**
- Scope: team/process (not scored)

## M04: The Price of Games
Source: video 031, 11:47 to 14:32.

No game-design rules. He thinks games are cheap: dozens of hours of fun for around 70 dollars at most, smaller games for about 10, free-to-play for nothing, even though games are tens or hundreds of times bigger than before (Ocarina of Time vs Breath of the Wild) at the same price. Subscription services cover production costs but make new games compete with old ones. A game's price means little if nobody plays it.

**M04.1 Support creators by buying or playing the games you want.**
- Scope: team/process (not scored)

## M05: My Feline Friend, Fukurashi
Source: video 031, 14:33 to 16:45.

Not about games: photos and clips of his cat Fukurashi. No rules.

## M06: That Was Then, This Is Now
Source: video 031, 17:04 to 20:10.

Aimed at players who say old games were better. Fun is relative: the year you play, your situation, trends and technology all change how fun a game feels. Old games have their own charm and had more room to experiment, but for total fun and breadth he does not think they match today's refined, larger games. Childhood games leave a deep mark, which is why people over-rate them.

**M06.1 Do not take nostalgia as the measure of fun; old games have charm, but players today expect refined, broad play.**
- Why: memories of childhood games are powerful but are not a fair standard; trying new things makes the present more fun.
- Planning (for this repo, which makes PS1-style versions of existing games): keep the original's look and rules, but do not copy old roughness that only nostalgia excuses; the result should still feel good to a player today. Accuracy to the original still wins where they clash.
- Check: apart from the deliberate retro look, does the game avoid rough edges (clumsy controls, unclear feedback) that a player today would find annoying?

## M07: Sora Ltd.
Source: video 031, 20:23 to 23:26.

About his one-person company. He formed Sora Ltd. to contract with other companies as a "wandering director", hires no game staff, works one project at a time on site, and is paid only from sales after release (nothing if the project is cancelled), to share risk with the publisher. No game-design rules.

**M07.1 Focus on one project at a time and stay out of management that takes time from creating.**
- Scope: team/process (not scored)

## M08: Team Digital or Team Physical?
Source: video 031, 23:43 to 26:07.

His preference: digital (instant, never out of stock, no shelf space), though physical copies last and are collectible. He values the experience of playing over packaging. His main wish as a player is a way to sort purchased games into folders. No game-design rules.

## M09: Sora's Work-From-Home Strategies
Source: video 031, 26:21 to 30:30.

During COVID-19, Smash Ultimate's team went remote in April 2020. A survey found: no desk and chair, no reference monitor, slow or unreliable internet (partly from encryption), playtesters unable to test battles in person, and too little contact. Many problems were solved by buying equipment; Sora Ltd. paid for desks, chairs, monitors, webcams, headsets and more, delivered to staff with no returns. He estimates productivity fell about 30%.

**M09.1 Give every team member a reference screen that matches what players will see.**
- Why: without a standard reference TV, people cannot judge colour, size and feel correctly.
- Scope: team/process (not scored)

**M09.2 When conditions change, solve problems fast (for example, buy the needed equipment) and stay flexible.**
- Scope: team/process (not scored)

## M10: Competing with the Past
Source: video 032, 00:15 to 03:11.

**M10.1 Offer something fresh that the player cannot find elsewhere.**
- Why: with subscriptions, every new title competes with everything ever made, and time spent on something old is worth the same to a viewer as time on something new. Games suffer less than films because old graphics and controls do not satisfy many players today, but to stand out you need something new.
- Planning: the plan names what this version adds that the player cannot get from the original (for this repo: the PS1 style, the stream framing, the owner's characters), while keeping the original's mechanics.
- Check: does the plan state at least one fresh thing this version offers that the original does not?

**M10.2 Know that new work competes with old work, and keep a broad view of the market.**
- Scope: team/process (not scored)

## M11: Games and Eye Strain
Source: video 032, 03:13 to 05:42.

Personal: small handheld and phone screens tire his eyes, so he plays Switch in TV mode and keeps at least one meter from his monitor (with a bigger monitor). Ways to reduce strain: match screen brightness to the room, blue-light glasses, eye drops, supplements; changing your work setup works best.

**M11.1 Set up your workspace so the screen is far enough away and matches room brightness.**
- Scope: team/process (not scored)

## M12: Mastering Up
Source: video 032, 05:58 to 08:08.

Finishing and submitting a game ("mastering up", going gold) often feels less like closure than a wound, after cutting content, and online updates mean the work never quite ends. In NES and Game Boy days someone carried the ROM by bullet train from Tokyo to Nintendo in Kyoto. He thanks the staff and plays others' games with gratitude.

**M12.1 Expect to cut content to finish, and thank the team that got through it.**
- Scope: team/process (not scored)

## M13: The Family Computer (and the NES)
Source: video 032, 08:33 to 13:58.

Mostly history: the Famicom (Japan, 15 July 1983, 14,800 yen) and the NES (1985). He lists why it was a dream machine and shows how fast craft improved in two years.

**M13.1 Aim for every quality that made the Famicom a dream machine at once: good-looking graphics, memorable music and sound effects, smooth and fast motion, an easy controller, and above all fun.**
- Why: other games of the time had one-colour blobs that jumped between frames as they walked; the Famicom's smooth, colourful, well-sounding, easy-to-control games felt like a fresh breath, and "best of all, the games were fun".
- Planning: the plan covers each of these: art style, a music and sound-effect list, a stable frame rate with smooth animation, simple controls.
- Stitching: animations must play smoothly between poses, not jump between frames, unless the original does.
- Check: does the build have smooth motion at a steady frame rate, distinctive music and sound effects, and controls a newcomer can pick up?

**M13.2 Use limited memory cleverly; a small size can still hold a lot more game.**
- Why: Mario Bros. was 24 KB and Super Mario Bros. 40 KB, yet the second is a huge leap in content; custom chips and bigger ROMs later made the console almost a different machine.
- Planning: in a PS1-style budget, plan reuse of art and data (see M14.1) to fit more content.
- Check: does the plan fit the original's full content into the PS1-style budget by reusing data rather than cutting content?
![Mario Bros. (1983) beside Super Mario Bros. (1985): a big leap in two years](images/032_s00651.jpg)

## M14: Development Secrets of the Original Kirby
Source: video 032, 14:19 to 31:18.

His 2017 concert presentation. Kirby's Dream Land (Game Boy, 1992), concept from May 1990 when he was 19, made in under a year, finishable in 20 minutes, over 5 million sold. Its goal was to show newcomers how fun games can be. It was designed for 512 kilobits (64 KB) of ROM, shipped at 2 megabits, and developed on a Twin Famicom with a home-made trackball tool.

**M14.1 Save memory by reusing and mirroring art: share body parts between similar characters and flip sprites to animate.**
- Why: he wanted two characters for the space of 1.5, so Waddle Dee and Waddle Doo share their back half. Gordo is one image flipped vertically and mirrored horizontally to look like it moves. Poppy Bros. Sr. has only three leg patterns and two heads. Kracko's body is flipped pieces and its eye is reused for Kracko Jr. The Maxim Tomato got its "M" because an M is easy to make with a horizontal flip.
- Planning: in the asset list, mark which characters share parts (heads, bodies, limbs) and which animations can be made by mirroring or flipping, so the PS1-style budget buys more variety.
- Stitching: when linking animations, reuse shared parts and mirrored clips instead of making new ones.
- Check: does the asset plan reuse shared parts or mirrored/flipped art where it does not hurt the look?
![Waddle Dee and Waddle Doo share one back half](images/032_s01139.jpg)
![Gordo: one image, flipped and mirrored to animate](images/032_s01149.jpg)
![Poppy Bros. Sr.: three leg patterns and two heads](images/032_s01162.jpg)

**M14.2 For a game meant for newcomers, make bosses big so slightly off-target attacks still hit.**
- Why: Kirby was for newcomers, so even near-misses should land. Whispy Woods is one small piece of art mirrored and placed three times on the background, which gave a big boss for little memory; the design came from the limits.
- Planning: list each boss's hit area; for beginner-friendly games make it generous, and consider building a large boss into the background.
- Check: are bosses large enough that slightly off-target attacks still hit (if the original is beginner-friendly)?
![Whispy Woods: a big boss built from mirrored pieces on the background](images/032_s01190.jpg)

**M14.3 Spend the art budget where the screen has room: a boss alone on screen can have the richest art.**
- Why: no other enemies appear while King Dedede is on screen, so his art is the most lavish. Each stage's art sheet splits into Kirby's moves, "permanent fixtures" used all game, and parts for that stage only.
- Planning: plan art and memory per area: shared always-loaded set, then per-level set; give the boss fight the freed budget.
- Check: does the boss fight get more detailed art or animation than ordinary enemies, using budget freed by having fewer enemies on screen?
![King Dedede's art sheet: lavish, since no other enemies share the screen](images/032_s01313.jpg)

**M14.4 Simple enemies can follow hand-made movement paths fitted to the level instead of real terrain collision, to save processing and keep their animation lively.**
- Why: in the original Kirby, enemies have no terrain collision. Coner crawls, falls off a cliff and slows in water only because he hand-entered its movement and lined it up with the background to the pixel. It was light on processing, a big help on Game Boy, and Cappy would not have been so bouncy and fun with a heavy load. He calls it wasteful today but it had real merits.
- Planning: for enemies that only patrol a fixed spot, consider authored paths (keyframed motion) placed in the level rather than full physics; keep physics where the player can push enemies around.
- Stitching: line authored enemy paths up with the level geometry so they look like they react to the terrain.
- Check: do patrolling enemies move in a way that looks natural against the terrain (falling off ledges, slowing in water) with smooth, lively animation?
![Coner falls off a ledge into water without terrain collision](images/032_s01380.jpg)
![Its path was authored separately and lined up with the background](images/032_s01386.jpg)

**M14.5 Keep the camera centred on the player, but when the player is knocked flying, stop scrolling, then glide back to centre once they land.**
- Why: from his 1990 Kirby design document. The same document has the player's health decide how far a hit sends them, being sent fully off-screen loses a life, and crouching or a full mouth increases resistance. These are the Smash rules; he had forgotten he wrote them.
- Planning: if the original has a follow camera and knockback, plan a camera that holds still during a knockback and recentres gently, not one that snaps.
- Stitching: link the camera to the hit-stun/knockback state of the player.
- Check: when the player is knocked back, does the camera pause and then recentre smoothly instead of jerking?
![1990 design document: the screen stops scrolling when you are sent flying](images/032_s01497.jpg)
![Health decides how far you fly; crouching resists](images/032_s01532.jpg)

**M14.6 Embrace mystery: strange, unexplained images and events make a world memorable.**
- Why: Kirby is full of things that do not explain themselves: "bourbons" on screen, Kirby splitting into three after a level, the Warp Star, being shot out of a whale's blowhole, Kirby-like creatures that clear the path at Dedede's castle, the stage intro text scrolling away, Kirby growing giant to carry the castle home. It doesn't have to make sense.
- Planning: keep the original's odd, unexplained moments; do not "fix" them into logic.
- Check: does the game keep the original's surprising or unexplained moments instead of rationalising them away?
![Kirby-like creatures clear the path ahead: it doesn't have to make sense](images/032_s01620.jpg)

**M14.7 Visualise the design concretely early: draw the real sprites and test them in motion before full production.**
- Why: he drew Kirby's pixel art first and used the dev tool to see the game in motion; Kirby's art barely changed after that. Waiting for SNES tools, he mocked up Kirby Super Star's abilities on the Famicom tool, and the Fighter moveset and Final Cutter combo stayed the same to release. Concrete visuals let the team move forward with confidence.
- Planning: in planning, make a moving mock-up of the main character and key moves before the full build; the moveset in the plan should be the moveset shipped.
- Check: was the main character's moveset shown in motion early, and does the final build match it?
![Fighter ability moveset mapped out early on the Famicom tool](images/032_s01842.jpg)

**M14.8 Redesign a character's details to fit the company it keeps, and reconsider the design each game.**
- Why: Meta Knight's mask slit has three versions: pointed pixel art (Kirby's Adventure), squared V (Return to Dream Land, anime), and a concave curve in Smash to look cooler next to realistic fighters. Details like the M on his shoulder later went back into Kirby games.
- Planning: when an owner character or borrowed design sits in a world with a different style, adjust details so it fits that world, keeping it recognisable.
- Check: do characters placed in this game's world look like they belong in its style while staying recognisable?
![Meta Knight's mask: rounder Kirby version beside the sharper Smash version](images/032_s01729.jpg)

## M15: Canceled Games
Source: video 033, 00:20 to 03:13.

Many games are cancelled, often before announcement. The company takes the loss; cancellation usually comes from weighing future costs against expected revenue. Costs are highest near the end (testing, marketing, most people), so if it cannot be finished it is best to stop early.

**M15.1 Do not assume finishing your own tasks finishes the game; everyone should know what the whole game still needs.**
- Why: the more each member understands what is needed to finish, the better the chance the game gets finished.
- Planning (for this repo): every agent or worker knows the six-phase goal and the current gap to a completed game, not only its own job.
- Scope: team/process (not scored)

**M15.2 Decide early whether a project can be finished; costs peak at the end.**
- Scope: team/process (not scored)

## M16: PRESS START
Source: video 033, 03:37 to 21:32.

He ran the PRESS START game-music concerts for ten years from 2006 (Tokyo, other Japanese cities, Shanghai, Paris) with Taizo Takemoto, Nobuo Uematsu, Shogo Sakai and Kazushige Nojima. He picked the songs (14 to 16 pieces, about 60 songs counting medleys), arrangers orchestrated them, and they kept game footage to a minimum so it would not distract from the playing. From 08:38 to 21:32 the video is concert footage (Zelda by Yuzo Koshiro, then a Xenoblade Chronicles medley); the subtitles there are only song titles and the OCR is unreadable, so there is nothing more to extract.

**M16.1 Live music can bring out emotions nothing else can.**
- Scope: team/process (not scored)

## M17: Games During My Childhood
Source: video 033, 22:09 to 27:27.

Personal memories: Pong-style dial games, the 1978 Space Invaders boom, spending 200 yen on four arcade games at a supermarket each Sunday, store game tournaments where he won armfuls of prizes, seeing Nihon Falcom's office inside a PC shop, and the Famicom's 1983 launch amid many other machines. A 2019 CoroCoro survey found video games the top hobby for kids and Smash Ultimate the top game.

**M17.1 Direct control and bright, lively screens are what first grab a player.**
- Why: his first memory is turning a dial and seeing the paddle move directly on screen, and the bright, flashy screens made a lasting impression. What we love as children shapes our tastes as adults.
- Planning: the first moments of the game should give the player direct, visible control right away on a lively screen.
- Check: within the first moments of play, does the player control something directly with a clear, lively response on screen?

## Fun-score checklist

1. M01.1 Does the main action (jump/attack) visibly start on the frame of the press, or within the original game's own startup frames?
2. M01.2 Was the game's feel judged on a setup with no display or audio delay, with hit sounds landing on the hit frame?
3. M06.1 Apart from the deliberate retro look, does the game avoid rough edges (clumsy controls, unclear feedback) that a player today would find annoying?
4. M10.1 Does the plan state at least one fresh thing this version offers that the original does not?
5. M13.1 Does the build have smooth motion at a steady frame rate, distinctive music and sound effects, and controls a newcomer can pick up?
6. M13.2 Does the plan fit the original's full content into the PS1-style budget by reusing data rather than cutting content?
7. M14.1 Does the asset plan reuse shared parts or mirrored/flipped art where it does not hurt the look?
8. M14.2 Are bosses large enough that slightly off-target attacks still hit (if the original is beginner-friendly)?
9. M14.3 Does the boss fight get more detailed art or animation than ordinary enemies, using budget freed by having fewer enemies on screen?
10. M14.4 Do patrolling enemies move in a way that looks natural against the terrain (falling off ledges, slowing in water) with smooth, lively animation?
11. M14.5 When the player is knocked back, does the camera pause and then recentre smoothly instead of jerking?
12. M14.6 Does the game keep the original's surprising or unexplained moments instead of rationalising them away?
13. M14.7 Was the main character's moveset shown in motion early, and does the final build match it?
14. M14.8 Do characters placed in this game's world look like they belong in its style while staying recognisable?
15. M17.1 Within the first moments of play, does the player control something directly with a clear, lively response on screen?
