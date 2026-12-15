# 120 extra fun mechanics and game-feel effects

Use this catalogue to find effects and interactions that fit a game's repeated actions, genre, and intended appeal. Each entry describes what the player experiences and where it fits. Record the selected ideas and their play checks in the title's [Fun mechanics shortlist](../../docs/PLAN_FAST_GAMES.md#the-fun-monitor). Before planning one as new code, look it up in `library/mechanics.json` and `library/MECHANIC_TREE.md`: many are already built, and a new one follows the [mechanic toggle rules](../../AGENTS.md#mechanic-toggles-and-the-mechanic-tree).

## Hits and impact

1. **Distinct hit feedback.** Give a precision hit a tight spark and a sharp, squishy snap. Give ordinary hits and blocks their own responses. Use in shooters and fighters where players need to know what landed. [Riot’s hit-feedback breakdown](https://playvalorant.com/en-us/news/dev/the-state-of-hit-registration/)
2. **Hit-stop.** Hold the impact pose for an instant before the motion continues. Use for a heavy punch, a perfect parry, or a boss part breaking. [Impact feedback study](https://arxiv.org/abs/2208.06155)
3. **Directional flinch and stagger.** Make a target recoil in the direction of the hit. A tap gets a twitch and a heavy blow gets a stumble. Use when attacks should feel different in weight.
4. **Guard break.** Show a shield buckling or a stance collapsing when a defender runs out of guard. Use when breaking through creates a brief opening.
5. **Perfect-timing cue.** Give a precisely timed dodge, catch, or parry its own clean sound and visual accent. Use when players are learning a narrow timing window.
6. **Charge and release.** Build up tension with a tightening pose or rising hum, then release it with a snap. Use for bows, magic, pinball launchers, and charged jumps.
7. **Breakable outer layers.** Knock off armor or crack a shell to expose what’s underneath. Use for bosses and tough enemies where damage should visibly change the fight.
8. **Finishing-hit accent.** Give the last hit a distinct collapse, sound, or brief pause. Use when defeating a tough opponent should feel different from taking off another chunk of health.

## Touchable props and physics

1. **Push, roll, and tumble.** Let a ball roll away and a crate tip after a shove. Use in physics puzzles, workshops, and rooms where players can experiment. [Nintendo’s talk on physics-based play](https://www.gdcvault.com/play/1034667/Tunes-of-the-Kingdom-Evolving)
2. **Different shapes and weights.** A barrel rolls, a flat crate slides, and a heavy chest takes effort to shift. Use when players can learn what an object will do by looking at it.
3. **Carry sway.** Let a carried object swing a little on turns and bump narrow doorways. Use in hauling games where handling the object is part of the challenge.
4. **Stackable clutter.** Let players pile boxes, knock the stack down, or stand on it. Use in sandboxes and puzzles where making your own route is fun.
5. **Different bounces.** Rubber springs back, metal rattles, and a sack lands flat. Use for toys, sports equipment, and props players throw or drop often.
6. **A physical latch.** Give a part a small snap and clack when it seats correctly. Use for batteries, sockets, machine parts, and puzzle pieces.
7. **Weighted switches.** Let the plate sink, stay down under weight, and spring back up when released. Use when the player needs to understand that a connection is temporary.
8. **Recoverable puzzle props.** Let players retrieve or reset a ball that rolled out of reach. Use when experimentation is fun and getting an object back should be quick.

## Health bars, HUD, and menus

1. **Delayed damage trail.** Flash on impact, update current HP immediately, then let a grey chunk linger and drain away. Use in fighters and boss fights so players can see how much the last exchange cost.
2. **Recoverable health.** Show a distinct segment for health the player can win back through an action. Use when there’s a reason to re-engage after taking damage. [Tekken 8’s recoverable gauge](https://tk8.tekken-official.jp/en/battle/system.php)
3. **Breaking pips.** Crack a shield pip or pop an armor segment when it’s spent. Use when crossing a threshold matters more than the exact number.
4. **Cooldown-ready cue.** Give the icon a small pulse or click the moment an ability returns. Use when the player’s eyes are usually on the action.
5. **Pickups fly to their destination.** Send a coin toward the wallet or a card into the hand. Use when items arrive quickly and players need to see where they went.
6. **Buttons that feel pressed.** Make the button depress, click, and spring back. Use in menus and inventories players operate repeatedly.
7. **Hold progress at the action.** Fill a ring around the object being unlocked or the teammate being revived. Use when players need to judge whether they can finish in time.
8. **Specific rejection feedback.** Give a blocked placement a clear outline or give an unaffordable purchase a shake on the price. Use when the player can fix the problem and try again.

## Animation and visual effects

1. **Squash and stretch.** Compress a body on landing and stretch it as it springs up. Use for bouncy characters, elastic props, and anything that should feel soft. [John Lasseter’s animation paper](https://users.cs.northwestern.edu/~animation/Lasseter_1987.pdf)
2. **Anticipation pose.** Pull back before a swing or crouch before a leap. Use when a powerful move needs a readable wind-up.
3. **Follow-through.** Let hair, a scarf, or a hanging tool keep moving after the character stops. Use to give turns, stops, and landings more life.
4. **Overshoot and settle.** Let a lid, switch, or panel travel a little past its resting point and spring back. Use when you want a small movement to feel elastic.
5. **Motion smear or afterimage.** Leave a brief shape along a fast move’s path. Use for dashes and swings whose direction would otherwise be hard to see.
6. **Contact particles.** Put the puff, splash, or spark exactly where the surfaces meet. Use to show both contact and material, like gravel scattering under a skid.
7. **Progressive cracks.** Spread chips and cracks as an object weakens. Use for mining, breakable platforms, and destructible props where players benefit from seeing progress.
8. **Shockwaves that show reach.** Match an expanding ring to the actual area affected. Use for ground pounds, area abilities, and bosses whose attacks need clear boundaries. [Riot’s VFX clarity principles](https://www.leagueoflegends.com/en-us/news/dev/clarity-in-league/)

## Controls and timing

1. **Coyote time.** Accept a jump briefly after the player steps off an edge. Use when a slightly late press looks like it should have worked. [Celeste & Forgiveness](https://www.mattmakesgames.com/articles/celeste_and_forgiveness/index.html)
2. **Input buffering.** Remember a jump pressed just before landing or a follow-up pressed just before it becomes available. Use in fast sequences where good rhythm matters.
3. **Corner correction.** Nudge a character past a ledge corner they nearly cleared. Use where a tiny collision can spoil an otherwise good jump.
4. **Ledge catch.** Let hands catch the lip when the body just misses the landing. Use in climbing and adventure games where a near miss can turn into a save.
5. **Tap or hold to change jump height.** A tap gives a hop and a hold gives a leap. Use when players need quick hops and longer jumps on the same button.
6. **A little hang at the top of a jump.** Give the player a moment near the peak to adjust their landing. Use in aerial platforming where steering matters.
7. **Cancel into another action.** Let a player interrupt an eligible recovery with a dodge, turn, or next move. Use when changing your mind is part of the skill.
8. **Fast retry.** Reset the jump, puzzle attempt, or score challenge with one quick action. Use where players commonly fail and immediately want another go.

## Speed, riding, and racing

1. **Weight through acceleration and braking.** Let a light vehicle snap into motion and a heavy one build speed and take room to stop. Use when vehicles should feel like different choices.
2. **Traction by surface.** Make ice glide, gravel slide, and firm ground grip. Use where choosing a line or adapting your speed is part of the fun.
3. **Speed cues around the player.** Raise the wind, kick up dust, or make nearby scenery streak as speed rises. Use in racing, skating, and fast traversal.
4. **Carry momentum into the next move.** Transfer speed from a swing, slope, or moving platform into a jump. Use when players can invent faster or longer routes.
5. **Air steering.** Give the player some control over where they’ll land after leaving the ground. Use for arcade vehicles and platformers built around repeated jumps.
6. **Predictable bank shots.** Let players learn how a ball rebounds off a wall or ramp. Use in sports, pinball, and puzzles that reward lining up a shot.
7. **Drift into a boost.** Let a controlled slide build power the player releases on exit. Use when cornering should be something players enjoy mastering. [Nintendo’s Mario Kart techniques](https://www.nintendo.com/jp/ichikara/aabpa/02_en.html)
8. **Link tricks together.** Let a clean landing flow into the next grind, flip, or move. Use in skating and score-attack games where a route becomes a performance. [Roll7’s OlliOlli World tips](https://blog.playstation.com/?p=360511)

## Sound and music

1. **Material-specific sounds.** Let metal ring, gravel crunch, and cloth land with a muffled flap. Use for footsteps, tools, inventory items, and dropped props.
2. **Layered contact sound.** Combine a sharp initial sound with a heavier thump or short rattle. Use when one contact needs to feel crisp and weighty. [Game audio designers on juicy sound](https://eprints.staffs.ac.uk/8527/)
3. **Small sound variations.** Rotate among related chops, footsteps, or pickup sounds. Use for actions the player will hear hundreds of times.
4. **Rising notes for a streak.** Raise the pitch as successive tiles clear or pickups land. Use where the player should hear a chain building.
5. **Sound with a location.** Let the player hear which direction a teammate, machine, or threat is in. Use when looking for the source is part of play.
6. **Important sounds come forward.** Briefly lower busy background audio so a warning, voice line, or skill cue is audible. Use when many things can happen at once. [Overwatch’s play-by-sound talk](https://www.gdcvault.com/play/1023317/Overwatch-The-Elusive-GoalPlay)
7. **Music adds layers as you act.** Bring in strings when the player glides or percussion when a race heats up. Use when movement or intensity should change the mood. [A Short Hike’s dynamic soundtrack](https://blog.playstation.com/2021/08/05/crafting-a-tiny-open-world-a-look-behind-the-scenes-at-the-creation-of-a-short-hike/)
8. **The world moves on the beat.** Sync platforms, lights, enemies, or machinery to the music. Use in rhythm games and musical levels where the scenery can help teach timing. [Hi-Fi Rush’s design talk](https://gdcvault.com/play/1034256/Developing-Hi-Fi-RUSH-Backwards)

## Camera and controller feedback

1. **Camera look-ahead.** Show more space in the direction the player is moving. Use in fast side-scrollers and racing games where hazards need to become visible early. [Itay Keren’s camera talk](https://www.gdcvault.com/play/1022244/Scroll-Back-The-Theory-and)
2. **Frame the landing.** Let the camera reveal the platform below during a long fall. Use when the destination matters more than seeing the height already travelled.
3. **Ground shadow or landing marker.** Show a clear mark directly below an airborne player or ball. Use when 3D depth makes the landing hard to judge.
4. **Brief camera thump.** Give the view a small, quick nudge on a crash or heavy landing. Use for rare impacts and give players a way to reduce the motion. [Xbox motion accessibility guidance](https://learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/117)
5. **Local kick.** Make the held tool, hands, or dashboard jump at impact. Use when you want force to read while the player keeps a stable view.
6. **Textured vibration.** Make gravel feel rough, rain feel like taps, and a latch feel like one sharp click. Use where controller feedback can give a surface its own character. [Team Asobi on Astro’s Playroom](https://blog.playstation.com/2020/11/11/unleash-the-power-of-the-dualsense-wireless-controller-with-astros-playroom/)
7. **Trigger resistance.** On supported controllers, build resistance as a spring tightens or a fishing line strains. Use when pressure is part of the action.
8. **Frame both players.** Widen or shift the view to keep both partners visible during a shared move. Use in couch co-op and local competitive games.

## Puzzles and systems that interact

1. **Visible connections.** Send a light along a cable or turn a row of gears toward the door they open. Use when a switch changes something across the room.
2. **Chain reactions.** Let a ball tip a plank, which knocks another ball loose. Use in contraption puzzles and sandboxes where one action can set off several.
3. **Props with several uses.** A crate can hold a switch, become a step, or block a rolling object. Use when players should improvise with what’s nearby.
4. **Rules that combine.** Water floats a crate and the crate becomes a bridge. Use when understanding two simple rules should lead to a new solution. [Nintendo on interacting systems in Breath of the Wild](https://www.gdcvault.com/play/1024562/Change-and-Constant-Breaking-Conventions-with-The-Legend-of-Zelda-Breath-of-the-Wild)
5. **Redirect a flow.** Let players bend a beam, lead water down a new channel, or angle wind toward a sail. Use when adjusting something and seeing it respond is the puzzle.
6. **Reversible mechanisms.** Let players roll back a moving part or reverse a mechanism they set in motion. Use when exploring different timings is part of solving it. [Nintendo on Recall and Ultrahand](https://www.nintendo.com/us/whatsnew/get-to-know-links-four-new-abilities-in-the-legend-of-zelda-tears-of-the-kingdom/)
7. **Trace the last attempt.** Show the path a ball, beam, or moving piece just took. Use when learning from a miss is more enjoyable if players can see where it went wrong.
8. **Preview a landing point.** Give a rough destination while aiming a launcher. Use when aiming is a means to solving the puzzle and players benefit from being able to plan.

## Building, crafting, and simulation

1. **Visible work progress.** Dirt clears where you spray, wood chips away where you cut, or paint fills in under the brush. Use when a task takes several passes.
2. **A small completion sound.** Give each finished window, crop bed, or machine part a ding. Use when a big job is made of many little jobs. [FuturLab on PowerWash Simulator](https://www.futurlab.co.uk/news/stardingstar-powerwash-simulator-is-out-now)
3. **Ghost placement.** Show a transparent preview of the building at its real size and angle. Use when positioning is a meaningful decision.
4. **Grid and surface snaps.** Let walls align, roads join, and furniture settle flush. Use when players want clean alignment without fiddling over tiny distances. [Cities: Skylines II road tools](https://www.paradoxinteractive.com/games/cities-skylines-ii/features/road-tools)
5. **Drag to repeat.** Let the player paint tiles, plant a row, or lay a run of belts in one gesture. Use when repeating the same decision should feel smooth.
6. **Watch goods move.** Show boxes travelling or liquid filling a tank. Use in management games where the player wants to see that their design is working.
7. **Machine sounds match moving parts.** Put the clank at the moment the piston hits and the hiss when the valve opens. Use when watching machinery run is part of the reward. [Factorio’s sound design diary](https://factorio.com/blog/post/fff-396)
8. **Undo placement.** Let the player pull back a just-placed piece and try another layout. Use when experimentation is a central pleasure of building.

## Cards, tactics, and turn-based play

1. **Show enemy intent.** Mark the tile or target an enemy plans to hit next. Use when the fun comes from finding a clever response to a known threat. [Into the Breach](https://subsetgames.com/itb.html)
2. **Preview consequences.** Show which units will move, what will be damaged, or how much a heal will restore. Use when planning a move is a meaningful part of play.
3. **Highlight legal targets.** Give valid destinations or card targets a clear shape or outline. Use when the player’s attention belongs on the choice.
4. **Resolve a chain in order.** Play each meaningful step in a readable sequence, then offer a fast mode for familiar chains. Use for card combos, cascades, and linked abilities.
5. **Show where a bonus came from.** Pulse the card, building, or ally that contributed when the bonus triggers. Use when players are learning why their setup works.
6. **Acknowledge an order.** Give a unit a short reply, path marker, or stance change when it receives an order. Use in strategy games where the player needs to know a command went through.
7. **Review the last turn.** Let the player inspect what happened after a busy resolution. Use when a complex result should teach them something about their next turn.
8. **Bank a spare action.** Let a limited amount of unused energy carry into the next turn. Use when saving up for a bigger play creates a choice.

## Rewards, practice, and mastery

1. **Build to a score payoff.** Show the points and multipliers arriving, then give the final total a distinct finish. Use when seeing how the score was built is part of the fun. [LocalThunk on Balatro’s flaming score](https://localthunk.com/blog/balatro-timeline-3aarh)
2. **Rare reward reveal.** Give an unusual find a short opening animation or musical accent. Use for first-time discoveries and rewards worth pausing over.
3. **Show how close you came.** Reveal the time gap, landing mark, or last target missed. Use when a near miss gives the player a specific reason to try again.
4. **Race your own ghost.** Show a previous run alongside the current one. Use where players can feel improvement turn by turn.
5. **Practise one action.** Reset the same shot, jump, or obstacle on demand. Use when repeating the hard part teaches more than replaying the whole sequence. [Rocket League’s training controls](https://www.rocketleague.com/news/season-7-changes-coming-to-custom-training/)
6. **Optional harder rule.** Offer a challenge like clearing a room without touching the floor or finishing a route without braking. Use when players already know the basic route.
7. **Show progress in the world.** A restored workshop fills with tools or a settlement lights up as it grows. Use when a progression bar would miss the pleasure of seeing what changed.
8. **Replay the good bit.** Give the player a short, skippable replay of a clean goal, improbable shot, or narrow win. Use when the action happened too fast to appreciate live.

## Exploration and cozy play

1. **Little toys with no objective.** Let players ring a bell, skip stones, or play a few notes. Use in hubs, quiet routes, and co-op waiting spaces.
2. **Small reactions to passing contact.** Grass parts, a sign swings, or birds scatter. Use where moving through the world should feel like touching it.
3. **Traces of where you’ve been.** Leave tracks in snow, bent grass, or a muddy trail. Use when retracing a route or seeing your effect on a place is satisfying.
4. **Reward an odd detour.** Put a view, character, or tiny activity down the route that looks optional. Use when exploration depends on indulging curiosity. [A Short Hike’s exploration design](https://blog.playstation.com/2021/08/05/crafting-a-tiny-open-world-a-look-behind-the-scenes-at-the-creation-of-a-short-hike/)
5. **Places change with time.** Let shops light up at dusk or a park fill with different activity by season. Use in places players revisit.
6. **Dialogue remembers what happened.** Let an NPC mention an unusual win, equipment choice, or previous encounter. Use when reactions can make repeat visits feel personal. [Supergiant’s Hades dialogue talk](https://gdcvault.com/play/1027149/Breathing-Life-into-Greek-Myth)
7. **Quiet background movement.** Let lanterns sway, distant birds circle, or reflections ripple. Use in places where the player is likely to stop and look around. [Study of decorative visuals and player experience](https://eprints.staffs.ac.uk/8847/)
8. **Collect things you can display.** Put the fish in a tank, the photo on a wall, or the found object on a shelf. Use when collecting should make a home or hub feel personal.

## Co-op and comedy

In Ore the partner is always an AI seat; there is no second human player.

1. **Contextual pings.** Point at an object, route, or threat and send a callout that fits. Use when friends need to coordinate quickly without stopping to type. [Apex Legends’ ping controls](https://help.ea.com/en/articles/apex-legends/how-to-play/)
2. **Two roles that combine.** One player makes a platform and the other moves or powers it. Use when cooperation can create something neither player can do alone.
3. **Pass and catch.** Let players throw tools, ingredients, or a ball to each other. Use when delivering an object can become a skill or a funny mistake.
4. **Carry something together.** Make both players steer a long or awkward prop through a tight space. Use when coordination is the challenge. [Moving Out’s physics-based co-op](https://www.team17.com/games/moving-out)
5. **Save a teammate in motion.** Let someone grab a partner slipping off a ledge or pull them back onto a platform. Use when a near failure can turn into a shared story.
6. **Join a shared rhythm or celebration.** Let another player add an instrument, emote, or response to an action that’s already happening. Use during downtime and after wins. [Sea of Thieves’ musical instruments](https://www.seaofthieves.com/pirate-academy/guide/musical-instruments)
7. **Give a mishap a comic beat.** Let the character pause and look at the mess before reacting. Use in party games where the accident is part of the entertainment.
8. **Give partners different information.** One player sees the map and the other sees the controls. Use when describing, listening, and trusting each other should be part of play.

## Horror, stealth, and tension

1. **Hear something before you see it.** Put a scrape, footfall, or movement cue around a corner. Use when deciding whether to investigate is part of the tension.
2. **Walls change the sound.** Muffle movement behind a door and make it clearer as the door opens. Use when listening tells the player about the space.
3. **Breathing follows exertion.** Let breath quicken after a sprint and settle during rest. Use when players should feel the character recovering.
4. **Light signals a change.** Let a lamp dip, a warning strip flicker, or an illuminated route shut down as danger rises. Use when the environment can tell the player something is happening.
5. **A short hush.** Pull back the ambience for a moment, then let it return as the threat passes. Use when quiet can mark a change in tension.
6. **A cue can have several outcomes.** A rattling vent might lead to danger, a glimpse, or a quiet pause. Use when players should stay curious after learning the basic cues. [Motive’s Dead Space Intensity Director](https://www.ea.com/able/news/inside-dead-space-4-the-intensity-director)
7. **Open a door a little at a time.** Let the player control the opening speed, stop, and listen through the gap. Use when entering a room should be a decision.
8. **Make relief tangible.** Close the safe-room door with a firm latch, soften the light, and let breathing settle. Use after a stretch of sustained tension.

## What the research suggests about how much to add

In a 3,018-player action-RPG experiment, medium and high amounts of effects fared better than either extreme on measures including play time and player experience. In a separate 1,699-player experiment, tying feedback more clearly to successful actions improved reported competence, while the tested amplification reduced it. The authors suggested that overlapping effects may have made it harder to see which action caused which result. [Kao’s action-RPG study](https://experts.illinois.edu/en/publications/the-effects-of-juiciness-in-an-action-rpg/) · [CHI study on how juicy feedback motivates](https://people.csail.mit.edu/dkao/pdf/3613904.3642656.pdf)

Pick an action players repeat often and give it a satisfying response they can read immediately. Give exceptional outcomes their own response. An ordinary jump gets a readable landing. A clean trick landing gets a sharper snap. A personal best gets the flourish.
