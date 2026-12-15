# How to make a new Ore platform fighter

## Create Fighter in chat and in Ore

Use the same request for both entry points. In chat, accept the following fields with an optional attached picture. In Ore, open **Create Fighter** from **Custom Characters**. Keep the draft editable until the player chooses Review.

| Field | Rule |
|---|---|
| Character Name | A separate, single-line display name of up to 40 characters. It consumes **zero** description characters. |
| Description | 1–150 Unicode characters. Count only this field. Show a live counter and explain over-limit input without silently cutting it. |
| Reference photo | Optional local PNG, JPEG or WebP up to 20 MiB and 4096 pixels per side. Show its preview and allow replacement or removal. |
| Existing model | Optional saved actor, for example `o_ore`. Use the chosen model as the starting geometry. A photo can guide appearance. |

Treat the description and image as creative references. Preserve names, punctuation and the player's intended fantasy. When a chat prompt starts with an explicit Name field, extract it before counting the remaining description. For the same saved request, reopen the previous draft or completed fighter. Keep an approved fighter available during revisions. Keep private photos local. Do not send a photo to a remote reviewer without permission.

### Chat and local handoff

Accept a new request in chat using the two lines below, or accept an existing request ID from the game's Review action. An attached picture and a saved model are both optional.

~~~text
Character Name
Description
~~~

On a new request, use [custom_fighter.py](../tools/custom_fighter.py) to record the fields as data. Prefer `submit-json` with a UTF-8 file containing `name`, `prompt`, `actor` and `photo` when the text includes special characters. The optional photo value is a local file path. Never interpolate player input into a shell command. An example of the equivalent command with fixed text follows.

~~~text
python tools/custom_fighter.py submit "A fast shadow fighter who leaves a decoy and refuses to give up." --name Orehagora --actor o_ore
python tools/custom_fighter.py show cf_da5404d0635b01c3dd05c87f
~~~

The second command opens [the original 131-character request](../work/custom-fighters/requests/cf_da5404d0635b01c3dd05c87f/request.json). The short example on the first line would create a different request.

For a saved request, read its `request.json` and any existing proposal before starting. Use `name` as the display name, `prompt` for the creative direction, the local `photo.png` when present and `actor.glb` when supplied. Follow the next section to design and show the proposal in chat. Save a proposal link with the request. A saved draft alone does not establish approval, a finished moveset or a playable profile.

### Before production

1. Identify how the fighter wins, what the opponent can punish and the skill the player will learn. Translate absolute claims such as “must never lose” into personality or a difficult technique. Never award forced outcomes, permanent immunity, privileged inputs or CPU-only advantages.
2. Compare the mechanic with the active cast and saved customs. Name the closest overlaps, then describe a distinct decision that changes the way the player moves or attacks. A colour change alone fails this check. Compare speed, weight, jumps, damage, reach and recovery with measured roster values.
3. Create the proposed splash using the saved preset and Picture Maker, conditioned on supplied visual references when available. Show the actual saved model if one is selected, or a proposed model sheet for a new body. Identify any concept art clearly. Include all proposed gear, effects and audio, the full move list below, statistics, punish windows and competing uses for resources. Show any deviation before making it.
4. **Wait for explicit approval of the fighter proposal before modelling, rigging, coding or publishing that fighter.** New or changed menus also need approval of the complete 640 × 480 Picture Maker screen before separating UI elements or integrating it. Save both decisions separately.

### A memorable move that changes the match

Give every new fighter a signature decision that fits the prompt. Show the player what the first input sets up, what a follow-up changes, and how an opponent can read and punish it. Give another move a reason to interact with that setup. Describe a surprising play and an opponent's answer in plain language. A larger hit, recolour or faster dash alone cannot carry a kit.

For example, Orehagora can mark a platform, delay the teleport while a rival guards the landing, then decide whether to go there. On the ground, dashing across his recorded shadow turns its stored attack around. The rival can see the turn, break the shadow or bait out the replay.

In the proposal show the tell, the timing of the second decision, the fallback on a miss and the cost of cancelling. Check how it works in the air, on moving terrain, after interruption and with multiple players. Verify the CPU can use it through ordinary inputs. Pair the action with recognisable sound and movement, keep the opponent readable and make the hit, guard and miss distinguishable. Include both successful and countered attempts in native gameplay evidence.

### Roster and publication

Resolve the submitted game title and its saved links. Keep the exact submitted title on screen. Page 1 uses that game's own verified roster. Keep Brawlhalla, MultiVersus and other platform fighters in separate roster records. A shared engine or title alias does not authorize borrowing an unrelated roster. Keep missing base sets pending. Reserve **page 2** for **Custom Characters** even if page 1 has open cells. Use additional custom pages after 90 entries. Place Create Fighter outside the character cells. Keep drafts out of playable slots. The first reserved custom slot is [Orehagora](../work/custom-fighters/OREHAGORA.md).

Save a custom fighter once under a stable ID and reference it from each supported game. Keep its runtime profile ID explicit. Test prompt switching, reload, duplicate names, selection in human and CPU seats, and missing or incompatible profiles. Preserve the original base data. Never silently fall back to a duplicate fighter.

Before publication, require geometry and paint at least 8/10 each and an unrounded Astra Medium score of at least 9/10 for prompt and moveset fidelity. Review against the approved design. Verify every input, animation, asset, hit and miss in Ore. Complete a match through results and record gameplay. Test meaningful counterplay against fast, heavy and ranged opponents. Deliver the character sheet and [illustrated move list](../work/fighter-sheets/local-modeller-89/MOVE_LISTS.md) without alternate costumes. Publish only after all checks pass. Recheck after changes.

## 1. Make the splash and the fighter model

1. Check the [splash gallery](../assets/games/smash_bros_ultimate/roster_portraits/splashes/index.html) and [source records](../assets/games/smash_bros_ultimate/roster_portraits/sources.json). Reuse an existing splash for the same prompt. For a new character, run [scripts/New Fighter.cmd](../scripts/New%20Fighter.cmd). Use Picture Maker with the saved [splash preset](../assets/games/smash_bros_ultimate/roster_portraits/splash_preset.json). Inspect the face at card size. Save the source, workflow, job ID, crop and export paths.
2. Feed the actual splash pixels to Picture Maker. Request full-length front, side and back views on one baseline. Check head size, face, colors, proportions, silhouette, footwear and every companion. Record which details the splash left unseen. Compare each retry with the original, explain the proposed change first and retain the best take. The [static sheet gallery](../work/fighter-sheets/index.html) pairs the images for review.
3. Build the body as editable 3D geometry from contours and cross-sections. Use blocks only for block designs. Check two camera angles in Ore before locking the shape. Map reference surfaces, separate raised details and record inferred paint. Follow the [mesh standard](../AGENTS.md#reference-colours-on-3d-meshes). Retain the editable mesh, UV map, atlas, textured GLB and material sidecar.
4. Set scale, floor contact, pivot, skeleton, hands, attachment sockets and facing direction. Test a neutral stance, a crouch, a reach and a jump. Compare the reference with the Ore model at 640 × 480 and from a second angle. Save the captures and separate geometry and paint scores. Show the comparison before committing to move distances.

## 2. Design the moveset together

Start with one sentence describing how this fighter wins space and one explaining how an opponent can punish them. Specify weight, movement, jump count, air drift, landing behavior and recovery limits. Decide what the player should discover in the first three minutes. Give every action a distinct purpose, a readable pose and an answer for the opponent.

Fill all 26 rows. The clip names below follow the [current action file](../assets/games/smash_bros_ultimate/fighters/f01_actions.json). The three taunt names are proposals. Vary the purpose to suit the fighter.

| # | Action | Clip or proposed clip | Design question |
|---|---|---|---|
| 1 | Jab | jab_1, jab_2, jab_3 | What starts the chain, and when can the player stop or finish it? |
| 2 | Dash attack | dash_attack | How far does momentum carry a miss? |
| 3 | Up tilt | tilt_up | Which jump paths does it catch? |
| 4 | Side tilt | tilt_forward | Where is its safe spacing limit? |
| 5 | Down tilt | tilt_down | Does it poke, trip or start a follow-up? |
| 6 | Neutral air | aerial_neutral | Which side is exposed during the landing? |
| 7 | Up air | aerial_up | What stops an endless juggle? |
| 8 | Back air | aerial_back | What rewards turning away before jumping? |
| 9 | Forward air | aerial_forward | Where does the leading edge connect? |
| 10 | Down air | aerial_down | Is there a spike window, stall or landing penalty? |
| 11 | Side smash | heavy_forward | How do charge time and horizontal threat trade off? |
| 12 | Up smash | heavy_up | How much ground beside the fighter stays safe? |
| 13 | Down smash | heavy_down | Which side hits first and can both hits connect? |
| 14 | Up taunt | taunt_up | What silhouette reads clearly from above? |
| 15 | Side taunt | taunt_side | What gesture faces the rival when mirrored? |
| 16 | Down taunt | taunt_down | How does the pose return to neutral? |
| 17 | Up special | special_up | How far can it recover, and when does it reset? |
| 18 | Neutral special | special_neutral | What does tapping, holding or releasing do? |
| 19 | Side special | special_side | Can the player steer, stop or go offstage? |
| 20 | Down special | special_down | What situation rewards committing to it? |
| 21 | Grab | grab | Which targets can be caught and how can they escape? |
| 22 | Up throw | throw_up | At what damage can the target escape the follow-up? |
| 23 | Forward throw | throw_forward | How does it gain stage position? |
| 24 | Back throw | throw_back | When does facing reverse and where is the release? |
| 25 | Down throw | throw_down | Does the target bounce, slide or recover in place? |
| 26 | Final Smash | signature | What spends the meter, what can miss, and how does control return? |

Add **gimmicks** only when they change a decision. For each, define its trigger, visible tell, resource cap, spend, counterplay, expiry, interruption, stock reset, team behavior and CPU policy. Record “none” when appropriate. Include pummel, escape, defensive actions, ledge actions, movement, damage reactions, KO, return and victory in the supporting animation list.

### Copy this record for each action and variant

~~~text
Fighter / roster ID / profile ID / move / variant
Intent, risk, reward, counterplay
Input, facing, grounded or airborne, prerequisites, resource cost
Pose sequence, root motion, facing changes, attachment sockets
Startup, active intervals, recovery, total frames, charge limits, landing lag
Hitbox shape, anchor, offsets and changes by frame, re-hit rules
Hurtbox changes, invulnerability windows and reason
Damage, base knockback, growth, angle, shield response, hit-stop, stun
Hit, miss, shield, parry, interruption, cancel, ledge and landing outcomes
Model, clip, effect and audio IDs, spawn and cleanup frames
CPU decision rule, expected hit, expected miss, capture and test result
~~~

Use 60 Hz and zero-based frame indices. Write active windows as half-open intervals. For example, a 24-frame move active on [6, 9) has six startup frames, three active frames and 15 recovery frames. Record every hit of a multi-hit separately. Give a cosmetic taunt zero active frames and no damaging box. Document when it can be interrupted.

## 3. Audit dependencies before building the moves

Make a table with one line per dependency. Record the consuming moves, existing or new asset, owner, file, trigger, lifetime, cleanup and test. Share an asset only when the geometry and behavior fit every use.

- Inventory held props, weapons, projectiles, summoned actors, companions, transformations and breakable parts. Specify scale, grip or spawn socket, visibility, travel, collisions, ownership changes, expiration and interruption.
- List attacker and victim clips, transitions, mirrored poses, charge loops, air and ground variants, grab anchors and release frames. Include movement and recovery between moves.
- List trails, impact art, charge tells, sound cues, voice, meter indicators and camera beats. Use Picture Maker for new 2D artwork and retain source records. Follow the full-screen approval process for interface changes.
- Identify missing inputs, state transitions, targeting, resource logic, AI and collision support. Define each shared feature switch and its dependencies in [mechanics.json](../library/mechanics.json). Specify on and off checks and regenerate the mechanic tree after edits.

## 4. Build assets, animate and code in parallel

Agree on the skeleton, sockets, units, clip names and frame schedule first. Then run the following work together within live-play capacity.

| Work | Deliverable |
|---|---|
| Modeling | Additional 3D equipment, projectile and companion models with material sidecars, pivots and attachments |
| Animation | Keyed 3D poses, secondary motion, contact frames and transitions on the accepted rig |
| Gameplay | Input handling, move data, state logic, collisions, CPU decisions, resource and cleanup behavior |
| Effects and sound | Timed impact, movement and recovery cues with intensity variants and a quiet miss |

### Ore integration notes

- Read [Profile and Action](../engine/game/platform_fight.h), [simulation](../engine/game/platform_fight.cpp), [selection](../engine/game/platform_fight_view.cpp) and [runtime data](../assets/games/smash_bros_ultimate/runtime.json) together. A clip alone cannot change combat timing.
- The seven reach values currently cover jab, tilt, dash, heavy, neutral air, directional air and grab. Specials are ordered neutral, side, up, down. Each uses [start, active, total, reach, [damage, base, growth, angle]]. Normal attacks share timing and apply the profile tempo to startup and total. Author explicit per-move overrides where needed and verify older profiles still work.
- Existing code uses profile indices for some unique behaviors. Use stable IDs for new behaviors and check reordering. Add the three directional taunts across input bindings, action state, clip selection, controls help, CPU policy and cancellation. Verify the actions disappear cleanly when disabled.
- Store the fighter GLB, material JSON and action JSON under [fighters](../assets/games/smash_bros_ultimate/fighters/). Check every clip name and socket at load time. Add a unique runtime profile and set the card’s explicit profile field in a test copy of [roster.json](../assets/games/smash_bros_ultimate/roster.json). A matching filename or roster ID alone does not link a card.
- Run the fighter checks through `OreEngine.exe --sim`: `platform_fight_checks <record.json>`, `platform_fight_capture <record.json> <out>` or `platform_fight_saved_capture <prompt> <out>`, `fighter_launch <out>`, `fighter_feedback <out>` and the soak runs (`mario_soak`, `kong_soak`) as models for a new fighter's soak. Before marking an AGENTS.md roster fighter complete, `python work/fighter-sheets/local-modeller-89/fidelity_gate.py <fighter-id>` must PASS.
- Link the new clips, props, effects and cues to the same simulation frames. Test two players choosing the same fighter, independent meter state, CPU selection, stock loss, rematch and return to selection. Publish the verified mapping only after the final pass.

## 5. Make the fighter feel good and play fair

Use the [Guide Book](../library/titles/GUIDE_BOOK.md) chapters B, G and H. Start with readable anticipation, a clear contact pose and recovery that exposes the intended opening. Compare a light jab, a charged hit and a finisher. Let a jab use a brief sound and small spark. Reserve stronger hit-stop, trails, audio accents and short camera movement for major hits. Give misses, shields and parries distinct responses. Keep inputs responsive and shake visual only.

1. Step through startup, every active frame, the first inactive frame and recovery. Overlay offensive hitboxes, vulnerable hurtboxes and grab volumes on the posed model. Compare normal and mirrored views at 640 × 480 and inspect depth from another Ore camera.
2. Anchor vulnerable regions to the visible body. Track striking surfaces through their arcs. Document deliberate disjointed reach, armor or invulnerability. Avoid damage from decorative trails and invisible gaps between fast poses. Confirm crouching, landing and turning update hurtboxes immediately.
3. For every damaging window, record one hit just inside and one miss just outside. Test short and tall opponents, both facings, slopes or platforms, ledges, low and high damage, shielding and interruption. Vary position and timing by small amounts. Verify multi-hit limits and shield contact. Check all throws for release alignment and trapped victims.
4. Check recovery from above and below the ledge, offstage failure, resource exhaustion, repeated use, KO and respawn. Clear props, effects, camera changes and temporary immunity on every exit. Run human input and accelerated CPU matches. Capture frame numbers and failures.
5. Batch corrections before rebuilding. Run the complete checks and captures together in an isolated worker. Keep live Ore processes running. Repeat only after a failed pass. Score the fun checklist at 80% or better with no unresolved “no” in chapter B.

### Ready to select

- [ ] Splash, full-body sheet and two actual Ore model views compared and retained.
- [ ] All 26 actions, supporting states and optional gimmicks have reviewed designs, assets and working inputs.
- [ ] Every hit and miss boundary, grab release and recovery case has evidence. The longest controls help fits both supported presentations.
- [ ] The correct fighter loads through the normal card for human and CPU seats. Unlinked cards leave choices unchanged.
- [ ] Match, results, rematch, return to select and other fighters pass regression checks. Save the final profile ID, build, captures, test log and known limitations.

## Worked example for a new original fighter

This is a paper design for a wind-up acrobat. It has no assigned roster slot. The acrobat earns height by landing precise attacks and risks long recovery when chasing a finish. Opponents can step inside the wide arcs or wait for the acrobat to land.

**Gimmick — winding spring.** Landing a clean outer-edge hit with side tilt, forward air or the last jab stores one turn, up to two. Grant one per action even in a crowd. A raised tab on the pack and one click per turn communicate the count. Neutral special spends one for an extra bounce. Up special spends one for extra height. Both work when empty. Spend only at release, never on interruption before release. Clear on stock loss. The CPU saves one turn when pushed toward an edge.

These are initial design targets for playtesting. Times use the first active frame, duration and total in frames. Damage is a starting percentage. A dash means no damaging window. The stated total excludes hit-stop. Time held in a charge loop is additional.

| Input | Pose and play | First / duration / total | Damage and counterplay |
|---|---|---|---|
| Jab | Two palm taps into a heel flick | 3/2/14, 4/2/16, 6/3/24 | 2 + 2 + 4. Block the heel for an opening |
| Dash attack | Slide feet first, stop at the edge | 8/5/33 | 8. Jump over the slide |
| Up tilt | Flip one heel overhead | 6/4/26 | 6. Open beside the planted foot |
| Side tilt | Straight arm with a wrist snap | 7/3/25 | 5 inside, 7 at the glove tip |
| Down tilt | Sweep with one bent knee | 5/3/21 | 4. Low pop, misses a hop |
| Neutral air | Tuck and roll once | 5/6/30 | 6 once. Eight frames landing lag |
| Up air | Snap both boots upward | 7/3/28 | 7. Six frames landing lag, exposed flanks |
| Back air | Recoil kick behind the shoulder | 9/3/35 | 11. Twelve frames landing lag |
| Forward air | Swing one glove in a descending arc | 10/4/36 | 7 inside, 10 at tip. Ten frames landing lag |
| Down air | Stamp directly beneath the hips | 14/4/44 | 12. First two active frames spike, 17 frames landing lag |
| Side smash | Lean back, then spring into a shoulder check | 17/4/51 | 15. Step back and punish the stop |
| Up smash | Jump into a tight corkscrew | 13/5/47 | 13 once. Misses crouchers at the sides |
| Down smash | Low spin front then rear | 12/3 and 19/3, total 49 | 10 or 12, one hit per target across both windows |
| Up taunt | Balance a loose washer on a fingertip | —/0/48 | Cosmetic. Washer returns to pocket |
| Side taunt | Point at a rival and bow | —/0/42 | Cosmetic. Mirror with facing |
| Down taunt | Sit on the pack and bounce upright | —/0/54 | Cosmetic. No charge gain or invulnerability |
| Up special | Uncoil vertically, then fall helplessly | 6/5/42 | 5. One turn adds 20% height. Once per airtime |
| Neutral special | Release a rolling spool | 16/1/39 | 6 on contact. One turn buys one floor bounce |
| Side special | Cartwheel over a low approach | 11/7/41 | 8 once. Vulnerable overhead and on landing |
| Down special | Brace the pack to catch a direct strike | 5/6/38 | On success push away for 4. Loses to grabs and late hits |
| Grab | Reach with both hands | 6/2/30 | No damage. Short reach and visible miss recovery |
| Up throw | Balance opponent on palms and spring upward | 15/1/33 | 6. Opponent can drift away |
| Forward throw | Roll opponent off the shoulder | 12/1/30 | 7. Horizontal stage control |
| Back throw | Pivot under opponent and release behind | 19/1/42 | 10. Turn on frame 17, release on 19 |
| Down throw | Press opponent onto the spring pad | 18/1/39 | 5. Shallow bounce, escape to either side |
| Final Smash | Pack opens into a giant clock face, hands sweep once | 27/9/78 | 25 once. Spend full meter on commitment, clear tell and space above sweep |

**Asset audit.** Model the pack, two indicator tabs, washer, spool, pad and clock hands. Anchor the spool to a palm until frame 16, then simulate its own collision for up to 90 frames. Remove it after its first target, exhausted bounce, owner KO or match exit. Build paired throw clips and a shared release pose. Request generated art for the coil glint and sweep trail. Record three distinct cues for winding, spending and an empty release.

**Parallel work.** The modeler checks moving part clearance. The animator keys palm and boot contacts plus paired victim holds. The programmer adds the turn counter, single-award latch, projectile lifetime, counter trigger, throw release events, directional taunts and once-per-airtime recovery. Agree on contact frames before splitting work. Rejoin for one batched build.

**First fairness test.** Place a short opponent just inside the glove on frame 7 of side tilt, then just outside. Expect damage and one turn only inside. Repeat on frames 6 and 10 for two misses, then with two opponents for one turn total. Mirror the test. Interrupt the charged spool on frame 15 and check that the turn survives. On frame 16 expect one spend and one spool. Compare a quiet whiff, a crisp glove hit and a stronger clock sweep at gameplay size.
