# a 2d platformer made in the ore engine inspired by mario bros 1

## Reference audit

[Stage and first-use worksheet](reference.csv) uses the original 1985 single-player route. Read rows in order without shortcuts. Empty cells mean no additional candidate recorded yet. Postclear is outside the timed campaign. The worksheet contains research, with no playable layout or coordinates.

* [Ore breakdown](../../../titles/games/super_mario_bros.md) defines M1–M26. M25 and M26 concern presentation and audio. E rows are behaviors, some overlapping M rows. For example, E18 and M21 both describe lifts. Count unique M IDs separately from changes to enemy behavior. E16 and E17 need reconciliation because the breakdown duplicates the rescue role. No universal mechanic count is assumed.
* [World list, enemy and obstacle debut tables](https://www.mariowiki.com/Super_Mario_Bros.) establish the 32 environments and first enemy encounters. [1-2](https://www.mariowiki.com/World_1-2_(Super_Mario_Bros.)) and [1-3](https://www.mariowiki.com/World_1-3_(Super_Mario_Bros.)) distinguish the early lift patterns.
* [2-1](https://www.mariowiki.com/World_2-1_(Super_Mario_Bros.)) includes the spring and climbing route. [2-3](https://www.mariowiki.com/World_2-3_(Super_Mario_Bros.)) introduces airborne attacks from the water. [3-3](https://www.mariowiki.com/World_3-3_(Super_Mario_Bros.)) includes weighted and paired platforms. [4-4](https://www.mariowiki.com/World_4-4_(Super_Mario_Bros.)) has route repetition. [6-4](https://www.mariowiki.com/World_6-4_(Super_Mario_Bros.)) adds boss arcs.
* The local playtime table labels 2.28 hours as completionist. Main-story estimates vary from [108 minutes](https://canontrails.com/series/super-mario/super-mario-bros) to [120 minutes](https://www.kompeter.com/game/358-super-mario-bros). Report the chosen benchmark and test actual elapsed play separately from deathless traversal.

## Intake verification

[Dropping platform inventory](https://www.mariowiki.com/Flimsy_Lift) places the first weight-triggered drop at 3-3. One appears there, four at 6-3 and two at 7-4. The platform stops descending on dismount. Distinguish this from the loop lift at 1-2 and from linked counterweights.

The initial [route check](../../../../work/ore-sprint-221800/check_route.py) found 31 consecutive links, seven world finales and a campaign ending. 69 of 83 candidate records had explicit stage assignments. Three were outside the first run and eleven lacked a stage. Record event rules separately where introduction is conditional, such as taking damage or letting time fall below the warning threshold.

Combined blind retrieval and vector export took 5.09 seconds on the warm index. Both outputs matched the earlier independent calls. Verified all 32 ordered stage IDs and coverage of M1–M26 in the worksheet. Fixture timestamps at 599, 600 and 1201 seconds tested the strict deadline and repeated boundaries. None of these tests exercises gameplay.
