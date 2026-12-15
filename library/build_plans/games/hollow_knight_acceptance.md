# hollow knight — production mechanics, balance and acceptance

This is the authored Ore brief for Reed's floodworks campaign. All numerical values are initial production tuning targets. Fixed-step witnesses are required before accepting collision, controls, or play-time budgets.

## Experience and test profiles

Explore a tilted installation, read its visible machinery, take a short controlled risk, and install a repair that makes the next traversal easier. The tension curve runs low at arrival, medium in practice and high at a local release, with the next arrival supplying visual and mechanical relief. Spatial vertigo comes from crossing over visible valley depth with a legible landing. Imitation comes from playing a practical courier whose repair actions change the apparatus. Competition is self-comparison in optional route and retry goals. Chance is absent from critical rooms, restart timings, loot and attack choices. A failed state always identifies the hazard, shows the available recovery and restores the player promptly.

| Profile | Target | Witness |
|---|---|---|
| New to precision movement | Complete the first lesson within three tries and each required unassisted introductory traversal within five. Standard goal is 75% first-entry ordinary jumps with some missed optional shortcuts | Observer records shots, damage, retries and time, then completes all required zones with optional assist where needed |
| Regular genre player | Read the major enemy response within two attack cycles and clear at least 80% of standard required platform crossings on the first or second attempt | Blind play from title through credits with normal inputs |
| Expert | Attempt riskier service paths and no-reset goals. Targets include completing three movement route goals and one clean final release without aid | Compare safe lane and expert lane with measured travel and recovery |

After three failures in one segment show an optional Pause → Assist action. Choices are increased warning lead time, reduced hazard cycle speed and a wider line socket snap. Supply an explicit preview and reversible changes. Preserve assist state on reload. All main objectives and endings remain reachable with assist, including with motion shake and stereo disabled. Optional combined-movement speed badges keep timing targets and display assist state. Standard, relaxed, and expert difficulty settings change tell lead and enemy pause lengths in written ranges. The novice or one-hand-constrained tester must finish the campaign. If regular players miss progress opportunities deliberately, check clarity and tuning before extending content.

## Controller and hit metrics

Test 60 fixed updates per second with a 30, 60 and 120 rendered frame comparison. Use metres on the shared mover. Run target is 7.2 m/s with a 0.09 s acceleration target and 0.10 s stopping target. Jump target is 2.00 m at apex 0.34 s. Start at 11.76 m/s vertical launch and 34.6 m/s² rising gravity. Fall gravity starts at 52 m/s² with an 18 m/s cap. Full jump on level ground targets about 4.5 m before edge and capsule corrections. Tap cuts ascending velocity to 45%. Coyote window is six fixed frames. Buffer is seven fixed frames. Air movement keeps drift at low velocity with 31 m/s² directional acceleration. Confirm actual collision-edge reach in a measured gap course. Update the placed geometry against that result. Movement feel requires identical rules at reduced render rates.

Player capsule diameter target 0.64 m, height 1.36 m, foot contact half span 0.28 m. At gameplay scale aim for a player of 37–49 px and smallest enemy silhouette of 18–24 px at 640×480. Camera starts with horizontal dead-zone 1.0 m, vertical 0.8 m, follow lead 1.35 m, clamped to chamber bounds. Camera eases to a grounded frame before the next jump and no lead hides a required landing from the marked launch position. Repeated panel switches retain action focus, inputs clear on death/scene pause, and the held jump state cannot leak into respawn.

| Encounter | Enemy body width × height | Threat reach | Standard tell / active / recovery in frames | Clear response and safe place |
|---|---|---|---|---|
| Haul crawler | 0.85 × 0.55 m | 2.0 m roll corridor | 24 / 14 / 28 | Two flashes, then crouched roll. Retreat 1.2 m past marked safe line or jump behind |
| Skid fan | 0.95 × 0.90 m | 1.45 m arc | 24 / 7 / 22 | Blade tilt marks side kick. Step away from tilt, then attack the brief off-balance side |
| Ring warden | 1.25 × 1.75 m | 2.0 m front arc | 29 / 9 / 25 | Raised bearing telegraphs direction. Cross underneath only during pause |
| Lock beetle | 0.90 × 0.70 m | 2.9 m projected dive lane | 30 / 10 / 27 | Rail lamp shows projected lane. Step into marked dry notch and strike after landing |
| Flash jack | 0.70 × 1.05 m | 1.15 m trigger patch | 30 / 10 / 32 | Telltale triangular shape plus fade-in sound. Clear patch, use sink-side shelf |
| Drum Tender | 2.00 × 2.50 m | 3.0 m sweep | 32 / 12 / 27 | Sweeping weight exposes yellow rear rim. First phase keeps sweeps one-sided, second alternates side and stutters once before returning |
| Wind Meter | 2.30 × 2.60 m | 2.85 m arm | 32 / 10 / 30 | Twin arm lamps mark load transfer. Step onto protected footplate or move around to the uncovered notch |
| Basin Latch | 2.55 × 2.20 m | 3.50 m waterline | 36 / 12 / 32 | Bell and hatch ripple signal depth. Move to a dry island and strike exposed pivot after its advance |
| Release actuators | 2.10 × 2.75 m | 2.50–3.40 m marked lane | 36 / 12 / 36 | Distinct lever, vent and alarm tell. Player controls when to begin final stage and can recover on last isolated shelf |

On relaxed difficulty add 8 tell and 8 recovery frames. Expert reduces tell 4 and recovery 3 frames. Reduce ordinary enemy reach 10% if the novice test continues to fail with full warnings. Preserve hitbox relative to animations across settings. Targets are tuneable per encounter.
Crank reaches 1.25 m horizontally, 0.95 m upward, and 1.00 m downward, measured from the player collider edge in simplified side plane. Close-range contact within 0.48 m with sound and bright two-prong flash deals 2 integrity damage and grants 9 charge. Outside that, a crank hit deals 1 and grants 5. Projectile options deal at most 1 ordinary integrity damage per spend. Normal small enemies need 2–3 points, heavy targets 4–6, encounter pivots 8–12 per phase. Backing away is viable but lengthens the fight. Attacking early incurs a cooldown, with a short wind sound and no false hit feedback. Directional input takes priority on initiation and freezes through the attack's 6-frame tell and 5-frame active set, with 14 recovery frames. A downward contact bounces only on tagged flexible tread and two marked enemy types. Static spike alternatives use the spring grating asset, contact footprint visible, with a 1.35 Reach optional crossing. Crank pushback affects the player for 6 frames from a heavy impact. Hit stun begins at 7 frames and damage immunity lasts 45 frames. Use shaded flash plus brief rumble where supported and camera displacement under 0.14 m, decaying within 0.16 s. Strong hits freeze visual actors for 3 frames and still accept input into the buffer. Keep UI, collision simulation state, and menus coherent. Death gets a distinct 0.82 s sequence with 0.18 s fade, 0.40 s pressure burst, and 0.24 s focus return. After collision has cleared, allow retry at aim point within 1.1 s excluding level I/O. Boss defeat carries a marked 0.65 s settle without an attack zone hanging in the air.

## Resource and exploration systems

- Pressure meter starts at 0 of 60 and refills by contact rewards. Hold V for 0.9 s to patch one integrity unit using 18 pressure. Damage or intentional locomotion interrupts before commit, with pressure unchanged. Tap Q to launch a rivet wind pulse, with up or down directing the nozzle. All directions spend the same 18 pressure. Forward causes narrow knockback, up shoves suspended blinds, and down cracks marked service seals. Effects use cyan pipe mist and distinct silhouettes and sounds for each direction. Attack-focused recovery and safer waiting cost different time.
- Integrity begins at five segments. Three maintenance tags raise maximum by one, up to eight. Water packs add up to two temporary integrity units. Healing does not restore the extra units. Nine persistent tags reward the optional paths in the ledger below. Main checkpoints replenish regular integrity, set the rewind location, reset ordinary enemies outside the rest pad room and retain defeated encounter flags. Loadout can change at a plate. A room transfer alone never moves the save/respawn point.
- After a defeat, a jammed salvage spool appears near the point of failure on reachable safe ground and carries the loose credits. Its movement is a static hazard twitch. Crack it with a normal crank hit to retrieve money and unlock reserve capacity. A second death supersedes the spool and drops its contents unless recovered. Ensure a boss-lane spool can be reached before starting combat or by a side ledge. Immediate resource penalty is lower pressure capacity until recovery, with no progression item loss.
- Apply route signals and diagrams to the local map, using glyphs and lines instead of text alone. Dispatcher sells district plan sheets for service credits. Rest records acquired survey strips onto currently owned district sheets. A balance vane loadout module occupies one point and draws position. Tap Tab opens quick map; pause Map retains orientation and inputs. Advance the orientation test by entering each newly connected district and re-routing to the previous inspection plate using only visible cues.
- Service credits pay plan fees, carriage unlock fees when relevant and two optional safe-equipment bundles. Vendor interaction shows inventory and price. A completed purchase is an atomic inventory and credit update and recorded in save. Small wins include 4–8 credits from repair triggers, 10–16 from side valves and one district annex shortcut. Goal tradeoffs are opening guidance or buying a safety upgrade. Player can finish with no paid loadout. Credits continue to have useful stock through the final decision, and unneeded surplus supports optional transport.
- Recovery assistance, controller settings and route text persist independently of reset. Mandatory gates read capability and progression flags as well as current room. Water currents reposition through visible channels only.

## Source-functional acceptance in original mechanics

The equip chain expands within the five gear grants rather than cloning the source power sequence. Spring-line provides socket dash at 03C and, after line_charge at 07C05, a charged pull to full-extension sockets, with its safe test at 07C06. Grip clamp provides wall cling/jump at 05C. Hold movement toward the marked surface when airborne to grip, tap Space while holding to kick away. The sail grants a distinct upward tuck on air-ribbon contact at 08C, plus sustain lift while held. Boots grant stable traversal in current at 11B. Fork gates terminal re-routing at 13B and allows a phase passage during a 14B airlock tell. Safe test immediately after each grant or enhancement. Each ability opens a previously visible marker. When phase passage is used against the airlock, it travels through the curtain and cannot bypass surrounding solid machinery.
Three original readiness orders are independently solvable once the necessary equipment has been earned. Upper float (07C), low release (12C), and loom junction (13C) set separate commissioning flags. Add return link 11C to 07A after the carriage is reconnected so objectives can be finished in any order after equipment. 13C junction certification can occur using the local reference brief, with certification recorded as loom_ready. Only the 13C-to-14A gate checks all three commissioning flags. 14C selects a provisional route against its two diagnostic flags. The 16A confirmation lever locks that route. Ship both outcomes. Unlike the repair prerequisite chain, scheduling the evidence holds no mandated sort order.

| Judge ID | Expected Ore witness |
|---|---|
| F1–F3 | 01A tap/hold apex comparison, 01B side/up/down hit directions, 04B optional bounce path with deliberate wrong contact. Measure acceleration, apex and impulse at fixed step |
| F4–F5 | Acquire charge with distinct crank ranges. Hold interrupted heal, complete heal, cast three direction taps all changing same pool, collect permanent tag and verify temporary integrity exclusion |
| F6–F7 | Safe test and earlier gate for each gear state, including separate line_charge at 07C05 and its demonstration at 07C06. Save at plate, transition without touching next plate, die and observe saved destination, regular enemies reset and bosses stay cleared. Check changing loadout before leaving |
| F8–F11 | Get plan from vendor, reveal map with rest and recorder, compare slot position and quick map; recover spool after loss, check second loss; unlock connected carriage stops; quit between two purchases and confirm inventory and money persisted |
| F12–F13 | Score every attack tell and recovery from normal capture. Defeat each boss, leave, reload and retain reward/gate. Walk all optional paths and measure the saved travel or cost |
| F14–F16 | From a save with all equipment, complete commissioning in forward/reverse order and test a middle-first order. Complete both late outcomes in separate slots, each through credits and hand control back at title. Cycle every normal menu path and onboarding prompt in both viewports |
| F17 | Record original visual IDs and sounds and audit each source-family analogue. Compare planning/layout art separately from research captures |
| P1–P5 | Before later regions are built, time 01–03 with blind normal input and report shortfalls to the owner. For final clean input traversals to both endings, time mandatory screens against their budgets and optional screens separately, no sequence softlocks, death/runback at each boss, independent lost-player re-route and a seven-loop gameplay witness list from appeal.md |

## Native implementation handoff and switch audit

Use the ordinary saved Ore game record with side-plane views, shared movement and persistent progress. Author a single connected `chain` across authored region data. Native `Game::load_record` clears current flags before setting up Progress. Region record transfer must explicitly restore the slot's persistent milestones and entry history; prove it with completed release flags, unlocks and stock state. Prefer one record with camera-room data and a small region transition action if it performs acceptably. If size requires level streaming, pass state using existing Progress parts and preserve chain, selected slot and safe respawn. Do not use `platformer.room_respawn` for long-term death recovery because its snapshot is room-entry based. Delete no save state during routine branch traversal.

| Feature and proposed record path | Depends on | On witness | Off witness |
|---|---|---|---|
| Side-plane `side` | Native walker | 640×480 camera follows along gameplay plane | Standard native walk works without side framing |
| Locomotion `platformer` | Native walker | Jump buffer, coyote and variable rise witnesses | Legacy walk and collision remain accessible |
| Wall clamp `circuit.clamp` | Locomotion and marked grapple rail | Post-grant grippable contact and jump | No latch button/help, no wall lift, ordinary jumps work |
| Line `circuit.line` | Locomotion and socket registry | Safe latch and measured charged pull | No socket interaction, no aim marker, clamp retains its own control |
| Sail `circuit.sail` | Locomotion and exposed air ribbons | Air catch and release at Pane Rail | Ambient visual ribbon remains harmless, safe walking remains |
| Flood boots `circuit.boots` | Locomotion and water volumes | Wet floor remains walkable in active current | No boots benefit or prompt; independent safe exit works |
| Fork `circuit.fork` | Switches, flag gates, locomotion for phase passage | Route exchange and occlusion pass after grant | No fork input or toolbar slot; standard switches function |
| Lock commission `circuit.commission` | Room graph, progress flags and route actions | All service flags needed, every order works | Commissioning prompts absent and record has explicit ungated exit |
| Release `circuit.release` | Route choice and Progress | Stages, variant, previous-stage persistence | No actuator release UI and only configured plain ending |
| Pressure `combat.pressure` | Shared melee and integrity | Hits add capacity-limited resource | Meter and resource reward absent, melee works |
| Patch `combat.patch` | Pressure and health | Hold heals or get interrupted by damage | No patch bind and no healing on held input; charge cast remains usable |
| Nozzle `combat.pressure_cast` | Pressure and directional input | Three effects use one pool | Cast animation, HUD and action absent; charge and patch work |
| Down contact `combat.down_contact` | Airborne movement and melee | Marked target bounce and optional route | Contact acts as ordinary hazard/target and melee remains |
| Hit callback `combat.hit_recovery` | Melee and integrity | Recovery prevents successive damage during window | No flicker or reprieve; regular damage works |
| Vendor `circuit.supply` | Currency and Progress | Spend and read finite stock after loading | No vendor focus/browse, currency remains useful on transit |
| District map `circuit.survey_map` | Room graph and Progress | Purchase, rest-based recording and quick toggle | No map tab, compass position or prompt; Journal still opens |
| Carriage `circuit.transit` | Room graph and optional supplies | Unlock transfer to known stop | No transit actions or unreachable fast-travel entries; path retains return |
| Spool recovery `circuit.spool` | Progress and pressure | Defeat, retrieve, replace, restore | Death normal, no currency drop or pressure reduction |
| Assist `circuit.assist` | Controller and failure counts | Third failure offers safe reversible assist | No prompt/assist tab; presets still work |

Use existing switches where registered and verify actual paths before adding entries. Keep title features under the owning system entry. Data-filter menu tabs and smart control aliases based on enabled features. Register dependency IDs in the mechanic tree, regenerate it, then prove each path with both check lines and no dummy state. At runtime player save readiness and feature availability both gate a capability. Native autoplayer should navigate the same doors, interact with fixtures and execute controller inputs. Use read-only state inspection to prove stages, with bot plan pauses accepted only where the authored wait is a user-visible time window. On shared code, favor existing extensible contact, fixture and save hooks over title conditionals.

## Persistent reward IDs

TAG01 04O01, TAG02 04O02, TAG03 07O01, TAG04 08O01, TAG05 10O01, TAG06 11O01, TAG07 12O01, TAG08 13O01, TAG09 15O01. Local Service tracks the High Index 05O01, Orchard 09C02, and Standby Bell 12O02, plus one confirmed ride via any known stop. Loadout modules are Balance Vane (one slot, marker), Impact Liner (two, flinch protection), Soft-Tread Pads (one, current drag), Reserve Gauge (two, more pressure), and Focus Lens (one, accent glyph). No module opens a mandatory gate.

F14 also proves that 10A cannot be entered from 07 and that both incoming 12A routes fail before lift_cleared. Pick up the serial at 10B06, save/reload to verify possession, then install at 10C05 and verify consumption and retained lift_cleared before entering 12A. F15 explicitly checks the required 14C choice, confirmed at 16A, as an original deviation from the source game.

## Loadout availability

| Module | Stock location and unlock | Cost | Native fit cue |
|---|---|---:|---|
| Balance Vane | Vale's cabin service drawer at 02C03 after first carriage restoration | 12 | White outline and one empty slot marker, map dot preview |
| Impact Liner | Guard stall after Drum Tender 03C | 18 | Two panel cells illuminate, recovery gauge preview adds six frames |
| Soft-Tread Pads | Daro's orchard supply at 09A04 after two trial cards are read | 15 | One cell and current drift ribbon before/after preview |
| Reserve Gauge | Lower Siphon protected stock at 11C06, after opening dry return | 24 | Two cells and max pressure number preview, current spent pressure unchanged |
| Focus Lens | Loom spare module at 13B04 after test passed | 14 | One cell. Preview the nearest available tell in strong contrast with shape still distinguishable |

Inventory keeps empty and full slots visually distinct at native resolution, marks the active indication independently of color, and writes the module and credit state atomically. No repeated action acquires more than the available stock. A user can examine unowned items before purchasing and regular locomotion can solve all required routes without modules.
