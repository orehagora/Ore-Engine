# E: Team Management

Source videos: 014, 015 (episodes E01 to E15).
This category is about running a development team: share information so nobody works blind, explain feedback to everyone at once, decide on the spot, answer reviews the same day, and keep information accurate. It also covers testing: where bugs cluster, how bugs are ranked and tracked, why every fix needs re-testing, how play testers tune balance, and why watching fresh players is so valuable. The testing and balance rules affect the finished game and are scored; the people-management rules are not.

## E01: Sharing Info Within a Team
Source: video 014, 00:15 to 03:19.

**E01.1 Make sure every team member can see the whole game they are contributing to.**
- Why: working like a worker making a single screw, never seeing the car, is stressful. He uses three tools: a Daily Report page (news, thoughts, comments), a Screenshot of the Day, and Project Presentations every few months where each team (graphics, sound, animation, effects, UI) shows its work.
- Scope: team/process (not scored)

## E02: Jobs in Game Development
Source: video 014, 03:33 to 10:18.

**E02.1 Know the roles and what each owns.**
- Why: a summary of the jobs on his teams. Director (one per team; ideas and final decisions; supervises everything). Planners (turn ideas into spec documents; balance, testing, scripts). Programmers (turn specs into working code; pull all assets together). Modelers (3D objects). Artists (2D art). Animators (motion with exaggeration, variety, smart posing; riggers build skeletons). Effect designers (dash clouds, hit effects, trails, flames, built for impact and believability). Sound (music, effects, voices). UI designers (menus). Technical operations (servers, tools). Managers (schedule, holdups, staffing). Play testers (tuning feedback). Bug testers (reproducible bug reports). Footage specialists (capture for reveals). Sub-teams such as "fighter team" mix all of these, with the director in every one.
- Scope: team/process (not scored)

## E03: Don't Wait to Speak Your Mind
Source: video 014, 10:36 to 13:56.

**E03.1 Raise a concern the moment you have it, and bring a proposed solution with the problem.**
- Why: saying it after the project only feeds your ego. Players can only complain; a team member can fix it. Problem plus solution as one package keeps the discussion constructive. He runs an "opinions board" for this. Listeners should stay flexible.
- Scope: team/process (not scored)

## E04: Ten People Can Produce Seven People's Work
Source: video 014, 14:13 to 16:39.

**E04.1 Budget for management overhead: ten people produce roughly seven people's output.**
- Why: someone must manage workloads, talk to outside parties and supervise quality; skilled people who become leads stop producing at full rate. The bigger the team, the longer it takes to align on creative goals, tools, security and rules. Sub-team presentations help everyone see the whole and remember they make it for others.
- Scope: team/process (not scored)

## E05: Explain Ideas to Everyone at Once
Source: video 014, 16:57 to 20:18.

**E05.1 Give feedback to everyone involved in a feature at the same time, not through one go-between.**
- Why: on Kid Icarus: Uprising, instructions passed director to planner to programmer and came back the opposite of what he wanted. From Smash for 3DS/Wii U on, all roles on a feature (planners, programmers, modelers, animators, effects, sound and leads; 30 to 50 people) listened together on a big screen, with questions at the end. Seeing others' feedback also teaches everyone. Keep these meetings fast.
![Inkling's special moves were reviewed with every role present](images/014_s01080.jpg)
- Planning: in this repo, a feature brief goes to every agent that touches the feature (model, animation, code, sound) in the same words, rather than being retold.
- Scope: team/process (not scored)

## E06: Daily Report Suggestions
Source: video 014, 20:31 to 24:36.

**E06.1 Post a short daily report with a screenshot of the day, three to five topics, and room for comments.**
- Why: it lets the team know the director, spreads information more reliably than email (announcing Sephiroth there crashed the internal server), keeps the director productive, motivates the team with variety, and shows overall progress. Team members posting "what I made today" builds an open atmosphere.
- Scope: team/process (not scored)

## E07: Bug Testing Never Ends
Source: video 014, 24:48 to 28:54.

**E07.1 Test the places where systems force control of another object first: grabs, throws, cutscene-style supers, odd terrain, and stat or skill systems.**
- Why: complete testing is impossible because combinations multiply (89 fighters x 89, times moves, timing, items, 2 to 8 players, stages, 1,297 spirits). Bugs cluster where one actor takes control of another (grabbing someone mid-special), where a super changes scene (restrain, release, and nothing leaking between scenes), on extreme terrain (V-shaped floors break collision), and in systems with parameters, growth or unlocks.
![The combination count that makes full testing impossible](images/014_s01561.jpg)
![Grabs and throws: forced control of another fighter causes contradictions](images/014_s01605.jpg)
![V-shaped terrain is a classic collision trouble spot](images/014_s01636.jpg)
- Stitching: after wiring grabs, throws, supers with scene changes, or stat modifiers, run targeted tests of each against every other action state (mid-attack, mid-air, mid-special, hit-stun), and walk characters into concave corners and V-shaped floors.
- Check: Have grabs/throws, scene-changing supers, concave or V-shaped terrain and stat/skill modifiers each been tested against the other action states without breaking?

**E07.2 Re-test after every fix; fixing one bug can create another.**
- Why: this "enbugging" is why a patch cannot ship straight away; every fix needs the surrounding checks run again.
![A confirmed fix can break something else](images/014_s01686.jpg)
- Stitching: after each bug fix, rerun the existing test and auto-player runs for every mode the fixed mechanic is used in, not just the bug's own case.
- Check: After each fix, were the tests for every mode using that mechanic rerun and passed?

**E07.3 Accept that a big game will never be bug-free; aim the testing at the risky areas.**
- Why: testing a game of dozens of hours fully could take thousands to tens of thousands of hours. Demanding zero bugs would mean no game ships.
- Scope: team/process (not scored)

## E08: Making Games as Part of a Company
Source: video 015, 00:15 to 03:35.

**E08.1 In a company, cooperate: everyone is in the same boat.**
- Why: salaries are steady and sales failures are the company's risk, not one person's; the company also covers offices, tools, licences and localisation, and moves money from hits to new projects. Friction is natural, but support each other and follow the partner company's rules.
- Scope: team/process (not scored)

## E09: Finish Everything Within the Day
Source: video 015, 03:50 to 06:34.

**E09.1 Answer every review request the same day, first come first served.**
- Why: a slow reply keeps people waiting, can stall a key member's whole team, and makes second and third review rounds harder. Putting it off only makes tomorrow worse. Requests come by email titled "Review Request"; changes are explained to everyone involved. Set a fixed block (e.g. mornings) for your own work so reviews do not shred your day.
- Scope: team/process (not scored)

**E09.2 Supervise by concrete, visual retouches.**
- Why: he reviews nearly everything and asks for many changes, often by showing a retouched picture (background colour and contrast pulled together, lava stage toned down) or marking the change on the frame ("raise the blade a little").
![Retouch request: a frame with the requested change drawn on it](images/015_s00245.jpg)
- Planning: in this repo, judge feedback on a model or animation is given as a marked-up picture or a precise numeric change, not a vague comment.
- Scope: team/process (not scored)

**E09.3 For stab attacks, make the tip of the blade the strongest part.**
- Why: shown on screen as one of his review notes (a stab's hitbox strength bar marked Weak near the body, Strong at the tip). The player is rewarded for spacing the attack correctly. Note: this comes from an on-screen example, not spoken advice.
![Review note: Weak near the body, Strong at the tip for stab attacks](images/015_s00244.jpg)
- Planning: thrusting attacks in the move list define a sweet spot at the tip with higher damage and knockback than the base, unless the original game does otherwise.
- Stitching: the hitboxes are laid out so the tip box has the higher values and takes priority when both connect.
- Check: Do stab/thrust attacks deal more at the tip than near the body (unless the original game differs)?

## E10: Don't Put Decisions Off
Source: video 015, 06:51 to 09:04.

**E10.1 Make decisions on the spot; "later" is too late.**
- Why: every minute of waiting leaves the issue open, and each decision forks a long production path. The team should supply accurate information to make fast decisions possible. Stay flexible: if a decision was wrong, correct it with frequent small adjustments.
- Scope: team/process (not scored)

## E11: Bug Testing Systems
Source: video 015, 09:19 to 13:21.

**E11.1 Everyone tests the latest build.**
- Why: bugs found on an old version are useless and cause confusion.
- Stitching: test runs and judge screenshots always come from the current build; record the build used.
- Check: Were all reported test results taken on the current build?

**E11.2 Track every bug as a ticket with a severity class and an owner; fix crashes and progress blocks before release.**
- Why: Class S is hangs, crashes and save corruption; Class A is anything that blocks progress or freezes; lower classes may be waived. The right person fixes it (a broken animation goes to the animator, not the programmer). Fixed tickets go back to the tester, are confirmed in several setups, then marked resolved (kept, in case it returns). Related tickets are linked; overloaded people get help. Visible tasks are the point.
![Bug classes: S for hangs and crashes, A for progress blocks and freezes](images/015_s00666.jpg)
- Stitching: every bug found during stitching is logged with class, owner and repro steps; no Class S or A bug may remain open when the game is called playable.
- Check: Are there zero open Class S (crash, hang, save loss) and Class A (progress block, freeze) bugs?

**E11.3 Use the computer to test what humans cannot cover: run AI-versus-AI matches overnight.**
- Why: in Smash, CPU battles ran all night to find bugs; open-world games are similarly too big for humans alone. Testers are separate from programmers so fixers are not lost to playing. Near the end, run large global test rounds.
- Stitching: run the auto-player across every mode and level for long unattended sessions, logging crashes, stuck states and soft-locks.
- Check: Has the auto-player run long unattended sessions in every mode without crashes, hangs or stuck states?

## E12: Play Testing Keeps Going
Source: video 015, 13:36 to 16:50.

**E12.1 Tune balance from many matches by dedicated play testers, not from the director's gut alone.**
- Why: up to Melee and Kirby Air Ride he set all parameters himself from games against staff. Brawl added four testers (one for each player slot); Ultimate had a larger, more skilled team plus online tournament data. He trusts their analysis because they play all day.
- Stitching: balance numbers are adjusted from logged results of many auto-player matches, not single impressions.
- Check: Were balance values set from the results of many recorded matches?

**E12.2 Keep each character highly distinct; aim for every one to have a real shot rather than for sameness.**
- Why: divided opinions about which character is best are part of the fun. A part may look unfair in isolation, but individuality is worth it. In Ultimate, win rates sat between about 47% and 51% across all fighters. Some characters are better in multiplayer and that is fine. He steps in mostly when a character's individuality is threatened.
![Win rates across all fighters, from 47.18% to 51.43%](images/015_s00967.jpg)
- Planning: each character's plan lists what makes it unique; tuning may not remove those traits.
- Stitching: when tuning, change numbers around a character's signature traits, not the traits themselves.
- Check: Does every playable character keep a distinct signature strength while all stay within a narrow win-rate band?

## E13: Directors and Producers
Source: video 015, 17:05 to 20:51.

**E13.1 Keep one director with the final say on content; the producer runs money, staffing and marketing.**
- Why: one director avoids split opinions and unclear goals; if the role is shared, define who decides. The director should also own the concept. Producers balance cost against sales, may run several projects, and handle publicity because directors are busy. The roles can overlap (his fighter reveal videos are marketing).
- Scope: team/process (not scored)

## E14: Elementary School Play Testers
Source: video 015, 21:05 to 22:59.

**E14.1 Watch fresh, young players play without asking them questions.**
- Why: children give honest reactions: what they love, where the controls trip them up, what bores them. Standing back and watching tells more than asking. A child testing the first Smash shouted with delight at how far Falcon Punch launched someone. Today such sessions need permission and care for confidentiality and children's welfare.
![A child reacting to how far a Falcon Punch launched someone](images/015_s01360.jpg)
- Stitching: before calling a build done, have someone new to it play while you only observe, and note what delights, confuses and bores them.
- Check: Has a player new to the build played it while observed, with their delights, control troubles and boredom points written down and acted on?

## E15: A Director's Job Is to Trim
Source: video 015, 23:13 to 25:20.

**E15.1 The director trims excess to keep the project on course, acting early on accurate information.**
- Why: limits, delays and workload always strike; the director anticipates the damage and drops the heavy cargo. It is faster when the director spots and fixes problems than when producer and director fight over it. The worst case is someone struggling silently and saying "I couldn't do it" at the deadline.
- Planning: the plan marks which features are core and which can be dropped if time runs short.
- Check: Does the plan rank features so that the core can ship if lower ones are cut?
- Scope note: the "say you are stuck early" half is team/process.

## Fun-score checklist
1. E07.1: Have grabs/throws, scene-changing supers, concave or V-shaped terrain and stat/skill modifiers each been tested against the other action states without breaking?
2. E07.2: After each fix, were the tests for every mode using that mechanic rerun and passed?
3. E09.3: Do stab/thrust attacks deal more at the tip than near the body (unless the original game differs)?
4. E11.1: Were all reported test results taken on the current build?
5. E11.2: Are there zero open Class S (crash, hang, save loss) and Class A (progress block, freeze) bugs?
6. E11.3: Has the auto-player run long unattended sessions in every mode without crashes, hangs or stuck states?
7. E12.1: Were balance values set from the results of many recorded matches?
8. E12.2: Does every playable character keep a distinct signature strength while all stay within a narrow win-rate band?
9. E14.1: Has a player new to the build played it while observed, with their delights, control troubles and boredom points written down and acted on?
10. E15.1: Does the plan rank features so that the core can ship if lower ones are cut?
