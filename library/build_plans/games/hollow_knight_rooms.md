# hollow knight — room sequence and gate decisions

Use stable IDs below. Within each area, the default order is A → B → C. Every destination has an inspection plate on stable floor before its first threat. Areas 06, 08 and 09 branch at 05C. Walkable routes within a chamber turn after at most 40 m. Horizontal spans and rises below are fractions of standard Reach and maximum jump rise respectively. Ordinary jumps use at least 0.30 Reach run-up and 0.35 Reach clearance after landing. Spring-line and sail landings require 0.65 Reach minimum. Every encounter restart opens its entry direction and restores interactive equipment used by that encounter.

| Region | A — entry and demonstration | B — practice and route objective | C — test, feedback and exit |
|---|---|---|---|
| 01 | 01A Dispatch lip, single patched ledge. Walk, jump a 0.45 span to raised dispatch plate and read the feed lamp | 01B Collection grating, offset safety gutter. Strike the indicated vane and vacate the haul crawler lane | 01C Intake steps, three shallow terraces. Restore pressure at uphill valve on 0.55 jump. Open and light 02A |
| 02 | 02A Railhead, canopy and low rail. Survey the powered but stopped carriage | 02B Cable lip, alternating low and high catwalk. Move a brake lever and clear a crawler jam | 02C Moving cabin, sloping passage. Interact with Vale and set carriage_enabled. Local return to 01C and main exit to 03A |
| 03 | 03A Loading wedge with stationary drum and a marked safe side | 03B Swing sifter, hanging transfer planks. Step behind working drum while it settles | 03C Drum Tender arena. Defeat sweep/reverse boss, collect spring-line and pull to rail demonstrator. Unlock 04A |
| 04 | 04A Tension apron. Make an assisted 1.15 span over safety fabric to Apron Rail | 04B Crosswind cut. Pull 1.25 span from marked lip, land at Blue Anchor Rail and return via lower ramp on failure | 04C Leeward bypass. Pull 1.30 span to Needle Rail while the wind cycles. Release local shortcut to 03 and go 05A |
| 05 | 05A Gauge walk. Strike the wind index reset to show the exposed transfer gear | 05B Counterweight chamber. Bait Wind Meter onto a marked pad and strike its exposed settling gear | 05C Index junction. Collect grip clamp and practice on 0.55 rise on visible clamp rail. Open paths to 06A, 08A and 09A |
| 06 | 06A Ledger entrance with tiled shallow well. Notice the idle drain mark at left | 06B Gauge catwalk. Raise the dark survey plate, cross 0.55 span and inspect the upper reading | 06C Reading desk. Present upper reading to Neri, change survey_upper and open 07A. Reset survey plate independently |
| 07 | 07A Rib ladder. Clamp from marked near rail to far rail above a catch terrace | 07B Intake ridge. Grip rail lifts 0.70 rise, release onto the high terrace, then move the low water float without touching the pin | 07C Baffle deck. Raise bypass while float is held, register upper_ready and open local return toward 05/11. Local return ledge stays open |
| 08 | 08A Copper vestibule. Observe open/closing shutter shown by lamp and slow whistle | 08B Heat exchangers. Step between shallow windbreaks during safe shutter intervals to isolate regulator | 08C Air desk. Receive foil sail from Hollis, glide landing on marked Inspection Ramp. Open the sole 10A entry from 08C using sail |
| 09 | 09A Dry Orchard terrace. Compare open dry pipe and blocked wet pipe. Strike slip fan after sideways kick | 09B Root gallery. Pull to irrigation socket across 1.20 span, turn diverter toward roots and keep return lift dry | 09C Orchard gate. Clear irrigation turnout, earn return station and open 11A |
| 10 | 10A Lift approach. Observe drifting air ribbon and low return staircase | 10B Broken lift span. Ride sail 1.55 span to Pane Rail and traverse 0.60-rise offset. Walking stairs return missed jump to ribbon | 10C Load cradle. Fit the 10B06 spring serial at 10C05. Consume it to set lift_cleared before opening any entry into 12A |
| 11 | 11A Siphon mouth. Learn shallow current push in a concave run that returns to dry ground | 11B Silt loop. Open bypass from shore, wait for lamp, grip against return current and recover boots | 11C Wash return. Boots stabilize shallow current to reach low lever and connect 12A if lift_cleared. Release lower route to 13A from opposite side; separately open return carriage route to 07A |
| 12 | 12A Bell apron, staggered sides with warning bells at the flood markers | 12B Alternating flood. Boots permit approach to waterline plate after bell and close landing-side valve. Reset on dry raised islands | 12C Basin Latch. Bait each advance during rise, counter exposed after bell and install low_ready. Open Service Loom 13A. Only 13C authorizes 14A |
| 13 | 13A Loom intake. Observe pulse on old line and inactive neighboring line | 13B Exchange terrace. Switch paired terminals in view of connecting lamp, inspect the healed section, collect bypass fork | 13C Return rail. Install the fork with both terminal readings present. Record loom_ready, test the fork and leave return to 12A. Gate 14A on all three readiness flags |
| 14 | 14A Reservoir overlook. Inspect both gate names and current reserve reading. Hear Neri's cue while walking | 14B Split bays. Test the upper choice using clamp and sail, test lower using boots and line. Both diagnostic flags independently persist | 14C Selector. Choose provisional East or West after both diagnostic flags, then synchronize plates with fork and open 15A. Revisit changes choice until the 16A confirmation lever |
| 15 | 15A Pivot foot. Clamp to rotating rib with safe landing arc, inspect pressure ahead | 15B Side terrace. Time line pull off rotating rib and sail past the pressure front to Service Crest. Lower terrace allows retry | 15C Crown controls. Close failed automatic gate manually after observing a false-green lamp. Show repaired interlock and open 16A |
| 16 | 16A Release I. Lock in chosen route and release first staggered valve during vent cycling | 16B Release II. Use the chosen actuator lane to run to a covered release plate. Boots lane has a surge, sail lane has updraft. Persist stage after actual release | 16C Release III. Read separate lamps for moving barrier, wait in marked recess and open final vent. Light 17A and record choice outcome |
| 17 | 17A Flags entry. Traverse the settled threshold freely and view the valley change | 17B Dispatch desk. Complete the intake, passage and landing reports, then interact to save outcome | 17C Ending and credits. Reach open viewpoint at 17B edge or use desk's Continue. Display selected drainage outcome, then return to title or reload latest checkpoint |

## Contact and reset decisions

Player contacts walking surfaces and the solid backs of shutters. Axis-matched marker planes and dialogue triggers use passive overlap. Pedestrian can jump through thin safety ledges from below and land from above. Safeties use a one-way grate and dry return wedge. Machinery imposes collision only on its visible shell and damages only during the active frames for the named attack lane. Tell and recovery frames remain non-damaging unless a separate visible obstacle has its own collision. Equipment icons and line sockets have no body collision. Flood water applies current by overlap while visibly active and never displaces the last safe checkpoint. A cutscene trigger is a full-width volume or explicit interaction. No rigid-body simulation is needed for valves or shutters, which use deterministic animations. Loading a save clears transient positions, moving pressure cycles and held inputs without reverting persistent switches.

The gates at 14 and 16 are the main state traps. 14 starts with both diagnostic flags false and allows either test first. A failed test resets only its local simulation. Choose either route provisionally after both flags, then synchronize the companion terminal to open 15. The 16A confirmation lever alone locks the selected route and initializes release step zero. Release stage N requires a safe local vent plus earlier releases. A bad activation repowers its stage from the latest inspection plate while previous stages stay resolved. Entering the flags portal is gated solely on completion of stage 3, with the selected route bound to the ending.

## Route budgets and reward/relief commitments

Per-area time targets include movement and orientation, challenge and retries, and objectives including interaction time. These allocations represent the build target and get replaced by observed segment timing at verification. Each region has three named logical rooms with listed entry/recovery geometry above. A production room can consist of multiple connected screens, whose collision layout and required objective list must be budgeted separately before they are assigned. A short clear is recorded as measured. Additional content must introduce a meaningful challenge to fulfill any target increase.

| Region | Movement/orientation | Challenge/retries | Objectives | Reward and relief |
|---|---:|---:|---:|---|
| 01 | 8 | 12 | 10 | Dispatch log, protected intake bench and new route |
| 02 | 12 | 15 | 18 | Running carriage, safe cabin and 6 credits |
| 03 | 21 | 39 | 20 | Spring-line unlock, flat low-pressure practice net |
| 04 | 25 | 35 | 20 | Needle Rail shortcut, optional integrity tag, support apron |
| 05 | 24 | 46 | 30 | Clamp unlock and outlook platform with multiple clearly marked routes |
| 06 | 20 | 30 | 35 | Survey update, district sheet access, quiet reading desk |
| 07 | 32 | 39 | 29 | Upper commissioning lamp and secure side deck, line upgrade after pressure return |
| 08 | 25 | 50 | 35 | Foil sail unlock and cool air-ribbon break |
| 09 | 22 | 30 | 28 | Optional carriage stop, short dry route, two water packs |
| 10 | 27 | 52 | 31 | Lift restored, optional inspection tag, visible horizon |
| 11 | 26 | 50 | 34 | Flood boots, dry recovery wedges and return link to Upper Baffle |
| 12 | 31 | 61 | 33 | Lower commissioning and protected gate bell |
| 13 | 28 | 43 | 39 | Bypass fork and loom commissioning, quiet reconnect hall |
| 14 | 30 | 47 | 38 | Two options, together unlock the climb and disarm earlier coupling |
| 15 | 33 | 59 | 28 | Crown reopened, final optional maintenance tag and safe service crest |
| 16 | 32 | 97 | 41 | Three achieved releases, each grants protection before next stage |
| 17 | 16 | 0 | 34 | Paused machinery, dispatch record and selectable return to title |

Time orientation in one region separately from revisit. Cleared local route should cost at most a third of its initial transit time. Carriage shortcuts aim under 20 s between owned stops including boarding, and intra-room retry under 1.1 s plus loading. Allow reorienting at each plate with visible current, next objective and revisitable connections. Route optional platform rewards show a safe exit before asking the player to commit.

The district packets supply the concrete screen layouts, names and encounter placements. The technical graph uses a sole 13C-to-14A gate based on upper_ready, low_ready and loom_ready. The 14C selector records provisional preference, and the 16A lever is the only commitment. The last report requires intake_ok, passage_ok and landing_ok.
