# Research gaps: football categories in the game not yet researched (2026-12-11)

From Part 4 of code-read-2026-12-10.md. Covered already by the six research lists: pass concepts, coverages, run schemes, fronts/stunts/pressures, routes, protections, rush moves, blocker counters, ball-carrier moves, jukes. Everything below is not covered. Member names are the game's own, per code-read chunk, with file:line. Formations first.

## Formations and personnel

- **Formations**
  - (chunk 1) spread (with inline TE, second TE, fullback and wing spots) — `plays/formations.json:79-97`.

- **Formation slots**
  - (chunk 13) outside, slot, slot_away, outside_away, back (+ inline_te, second_te, fullback, wing) — playbook.cpp:22, 518-526

- **Offensive personnel**
  - (chunk 11) 10, 11, 12, 21, 13, 22; flexed TE; wing. `passplay.h:799-805`, `game.h:209`.

- **Personnel groups**
  - (chunk 1) 10, 11, 12, 13, 21, 22 — `plays/README.md:36`, `plays/formations.json:93-96`.
  - (chunk 3) 10, 11, 12, 13, 21, 22; under center; play action — `analytics_types.h:55`
  - (chunk 4) 10, 11, 12, 13, 21, 22 — `analytics_ingest.cpp:270-277`
  - (chunk 12) 10, 11, 12, 21, 13, 22. `game.cpp:17` (heavy = 12, 21, 13, 22, `game.cpp:33`).
  - (chunk 13) 10, 11, 12, 13, 21, 22 — playbook.cpp:70

- **Personnel and formation packages**
  - (chunk 2) base_off (11), twelve, third_down, short_yardage, goal_line_off; base_def (4-3), nickel (4-2-5), dime (4-1-6), goal_line_def, short_yardage_def; special — `roster/depth.json:18-41`

- **Defensive packages**
  - (chunk 11) Auto, Base, Nickel, Dime, BigNickel. `passplay.h:606`.
  - (chunk 12) Base, Nickel, Dime, BigNickel. `game.cpp:2240`.
  - (chunk 13) auto, base, nickel, dime, big nickel — passplay.cpp:3416

- **Depth packages**
  - (chunk 7) base_off, base_def, special — health.cpp:43; locker.cpp:29

- **Depth packages used**
  - (chunk 3) base_off, short_yardage, nickel, dime, base_def, special — `sim_team.h:473-540`; package sides offence/defence/special — `depth_types.h:16`

- **Package sides**
  - (chunk 5) offence, defence, special (packages themselves in roster/depth.json) — `depth.cpp:41-62`

- **Receiver slots**
  - (chunk 2) outside, slot, slot_away, outside_away, back (+ inline_te) — `plays/library.json:10-12`

- **Line positions**
  - (chunk 13) LT, LG, C, RG, RT — playbook.cpp:23

- **Snap roles (positions)**
  - (chunk 11) QB, HB, ThirdDownBack, GoalLineBack, Fullback, Boundary, Slot, TightEnd, LT, LG, C, RG,
  - (chunk 13) QB, HB, third-down back, goal-line back, fullback, boundary WR, slot WR, tight end, LT, LG, C, RG, RT, nose, tackle, left end, right end, edge, stand-up OLB, Mike, Sam, Will, outside corner, nickel, single-high safety, two-high safety, box safety, dime, big nickel, flex TE, kickoff coverage, kick return blocker, gunner, punt coverage, personal protector, vise, punt return blocker, kick returner, punt returner (39) — passplay.cpp:3403

- **Positions**
  - (chunk 4) LT, LG, C, RG, RT, NT, DT, K, P, Kickoff specialist — `booth_feed.cpp:207-209`, `analytics.cpp:441`

## Motion and pre-snap

- **Motion types**
  - (chunk 13) shift, jet, orbit, across, return; snap set / moving — playbook.cpp:64-65

- **Disguises / looks**
  - (chunk 12) MugLook Single, MugLook Double, press_bail, creeper, Exotic ZoneExchange, bracket. `game.cpp:2295-2351, 2367`.

- **Drops, looks, motion, protections, tags**
  - (chunk 1) `plays/README.md:40-49`:

- **Tags**
  - (chunk 4) franchise, exclusive, transition — `world.h:561`, `ai_contracts.cpp:299-301`

- **Tag kinds**
  - (chunk 3) franchise, exclusive, transition — `contracts.h:108`

- **Protection tags**
  - (chunk 13) scan, chip, hot count, sight routes, check-release — protect.cpp:211-303; pressure.cpp:351

- **Pace modes**
  - (chunk 12) hurry-up, normal (huddle), burn / milk. `game.cpp:1090-1100, 2947-2957`.

## QB drops, reads and throws

- **QB drops**
  - (chunk 2) quick, rhythm, deep — `plays/library.json:22-300`

- **Drops**
  - (chunk 11) Quick, Rhythm, Deep (gun and under center). `passplay.h:388`.
  - (chunk 13) quick, rhythm, deep — passplay.cpp:376; playbook.cpp:54

- **QB read types**
  - (chunk 13) high_low, out_in, vertical, seam, lane_dig, iso, progression, go_route — playbook.cpp:51; qbread.cpp:173-328

- **QB read types and keys**
  - (chunk 11) HighLow, OutIn, Vertical, Seam, LaneDig, Iso, Progression, GoRoute; keys Flat, Curl,

- **Read keys**
  - (chunk 13) none, flat, curl, hook, mike, cb1, post, safety_s — playbook.cpp:52

- **Read step types and keys**
  - (chunk 2) vertical, go_route, out_in, high_low, progression, seam, iso; keys post, flat, hook, curl; branches man and zone — `plays/library.json:28-307`

- **Read steps and keys**
  - (chunk 1) types high_low, out_in, vertical, seam, lane_dig, iso, progression, go_route; keys none, flat, curl, hook, mike, cb1, post, safety_s; branches both, zone, man — `plays/README.md:54-57`.

- **Read branches / sides**
  - (chunk 13) both, zone, man; look, left, right; key side read, away — playbook.cpp:56-58

- **Read reasons**
  - (chunk 7) inconsistent tape, a coaching change, limited film, played out of position or in an unusual scheme — generator.cpp:359-362

- **QB eyes**
  - (chunk 11) Auto, Left, Middle, Right. `passplay.h:506`.

- **Eyes start**
  - (chunk 13) auto, left, middle, right — passplay.cpp:4753

- **False keys**
  - (chunk 13) guard_pull, back_flow, line_high_hat, te_block, qb_eyes — playbook.cpp:69

- **Release reads**
  - (chunk 11) Unknown, Vertical, Out, Under. `passplay.h:353`.

- **Throw types**
  - (chunk 11) Bullet, Touch, Lob. `ball.h:36-40`.
  - (chunk 13) bullet, touch, lob — passplay.cpp:998-1000

- **Throw reasons**
  - (chunk 13) read, hot, pressure, clock, checkdown — passplay.cpp:399

- **Play-action looks**
  - (chunk 13) hard, soft, boot, naked — playbook.cpp:66

## Run game details (outside run schemes)

- **Option plays**
  - (chunk 13) RPO (bubble), zone read — passplay.cpp:1393-1481

- **Run checks**
  - (chunk 11) Flip, Bounce, Pass. `passplay.h:481`.
  - (chunk 13) none, flipped away, bounced outside, checked to a pass — passplay.cpp:351

- **Run fits**
  - (chunk 11) Gap, Force, Alley. `passplay.h:1266`.
  - (chunk 13) None, Gap, Force, Alley — passplay.cpp:1086-1100, 2596

- **Run options / checks**
  - (chunk 12) RPO, zone read, QB sneak; RunCheck Pass, Bounce, Flip, None. `game.cpp:2096-2097, 2489-2515`.

- **Pull kinds**
  - (chunk 13) Wrap (others in gaprun) — passplay.cpp:1250, 3331

- **Pull kinds / gap-run blocks**
  - (chunk 12) Wrap, Kick, Trap; base, down, block back, hinge, climb, log; spill / box technique. `gaprun.cpp:10-17, 64-97, 229-234, 340-361`.

- **Pullers**
  - (chunk 11) Wrap, Kick, Trap. `passplay.h:1347`.

- **Block types (data)**
  - (chunk 13) pass_set, run_scheme, pull, chip, release, cut, stalk — playbook.cpp:61

## Defender jobs and technique

- **Defender jobs**
  - (chunk 11) Man, FreeSafety, Robber, DeepThird, PostSafety, CurlFlat, Hook, DeepHalf, HardFlat, MiddleHole,

- **Coverage jobs**
  - (chunk 13) Hook, MiddleHole, TampaMike, Robber, Apex, BracketIn, Man, Blitz, HardFlat, CurlFlat, DeepHalf, QuarterSafety, PalmsSafety, DeepThird, PostSafety, FreeSafety, QuarterCorner, PalmsCorner, BracketOver — passplay.cpp:747-767, 4575

- **Man technique phases and leverages**
  - (chunk 11) Read, Pedal, Turn, Run; Cushion, UnderOutside, UnderInside, Over, Drive,

- **Rush styles**
  - (chunk 11) Power, Finesse, Balanced. `drill.h:103`.
  - (chunk 13) Balanced (edge), Power (inside) — passplay.cpp:671

- **Cover 0 calls**
  - (chunk 12) Safeties, DoubleA, NickelEdge. `game.cpp:2460`.

- **Cover 1 calls**
  - (chunk 12) Rat, Robber, plus the robber blitz (`blitz`). `game.cpp:2388, 2299`.

- **Cover 3 calls**
  - (chunk 12) Buzz, Sky, Cloud. `game.cpp:2421`.

- **Coverage calls**
  - (chunk 13) Cover 1: rat, robber; Cover 3: sky, cloud, buzz; Cover 0: safeties, double A, nickel edge; call side: weak, strong — passplay.cpp:272-295

- **Coverage styles**
  - (chunk 2) cover3, tampa2, man_press, quarters — `schemes/schemes.json:112-115`

## Tackling and contact

- **Tackle contact kinds**
  - (chunk 11) Miss, ArmTackle, Wrap. `contact.h:65`.

- **World (physics) events and postures**
  - (chunk 12) Fell, Stumbled, Recovered, GotUp, LinkBroken, LinkReleased; posture Upright, Fallen. `world.cpp:163-167, 226, 379-397`.

- **Postures**
  - (chunk 11) Upright, Stumbling, Fallen. `body.h:14-18`.

## Schemes and play-calling

- **Offensive scheme families**
  - (chunk 10) air_raid, west_coast, spread, power_run, zone_run (defensive families are in data) — `tendencies.cpp:352`

- **Offensive schemes**
  - (chunk 2) west_coast, air_raid, spread, power_run, zone_run — `schemes/schemes.json:14-63`

- **Defensive families**
  - (chunk 2) cover3, tampa2, two_high, two_gap, pressure, multiple — `schemes/schemes.json:123-128`

- **Schemes**
  - (chunk 1) air_raid, spread, power_run, zone_run, west_coast, two_gap, pressure, cover3, tampa2, two_high, multiple — `ai/philosophies.json:72-77`, `players/tendencies.json:213-224`. College schemes: pro, air_raid, spread, gap, zone — `tendencies.json:13`.

- **College schemes**
  - (chunk 3) pro, air_raid, spread, gap, zone — `player.h:171`

- **Scheme sides**
  - (chunk 3) offence, defence, coverage; defensive families = a front base + a coverage base — `scheme_types.h:19,29-31`
  - (chunk 6) offence, defence, coverage; families (data) — franchise_export.cpp:517, 551, 560
  - (chunk 9) offence, defence, coverage; defensive families (front + coverage, or "multiple") — `schemes.cpp:118-137,176-181`

- **Play kinds**
  - (chunk 4) Pass, Run, Scramble, Sack, Kneel, Spike, Punt, FieldGoal, Fake, NoPlay, Kickoff, Onside, ExtraPoint, TwoPoint — `analytics_ingest.cpp:24-29, 65, 183, 201`
  - (chunk 11) Pass, Run, Scramble, Sack, Kneel, Spike, Punt, FieldGoal, ExtraPoint, TwoPoint, Kickoff,
  - (chunk 12) pass, run, scramble, sack, kneel, spike, punt, field goal, extra point, two-point try, kickoff, onside kick, fake, no play. `game.cpp:732-733`.

- **Play kinds / situations (playbook)**
  - (chunk 3) run, pass, coverage, pressure, run_fit; any, third_short, third_medium, third_long, red_zone, goal_line, two_minute — `scheme_types.h:14-15`

- **Play kinds in playbooks**
  - (chunk 9) pass, run, pressure, coverage (and "play action", "man" by concept text) — `schemes.cpp:390-393`

- **Play-call situations**
  - (chunk 2) any, third_short, third_medium, third_long, red_zone, two_minute, goal_line — `schemes/schemes.json:19-108`

- **Situation tags**
  - (chunk 9) goal_line, two_minute, third_short, third_medium, third_long, red_zone, any — `schemes.cpp:358-366`
  - (chunk 13) any, first_down, short_yardage, third_short, third_medium, third_long, red_zone, goal_line, two_minute, backed_up — playbook.cpp:67

- **Fourth-down calls**
  - (chunk 11) Auto, Go, Punt, FieldGoal. `game.h:102`.
  - (chunk 12) Auto, Go, Punt, FieldGoal (plus fake FG and fake punt). `game.cpp:1745-1758, 1798-1816`.

- **Stock play names and kinds**
  - (chunk 2) kinds run, pass, coverage, pressure, run_fit; e.g. Spider 2 Y Banana, Toss Crack, Zone Read, RPO Glance, Cover 3 Buzz, Over Front Fire Zone, Tampa 2, Bear Front, Cover 6, 2-Man, Nickel Cat… — `schemes/schemes.json:18-108`

- **Pass plays named by the sim**
  - (chunk 13) four_verticals, slant_flat, smash, dagger, curl_flat, mesh, y_option, stick_nod, pa_cross, boot, bubble, rb_screen, outs — playbook.cpp:73

- **Concept side preferences**
  - (chunk 11) Smash, CurlFlat, Verticals. `passplay.h:408`.

## Special teams and kicking

- **Special-teams units**
  - (chunk 11) kickoff, kick return, punt (gunners, personal protector), punt return (vises), kick and
  - (chunk 12) kickoff, kick_return, punt, punt_return; kick_returner, punt_returner. `game.cpp:1287-1311`.

- **Special-teams snap roles**
  - (chunk 12) KickCover, Gunner, PersonalProtector, PuntCover, KickReturnBlock, Vise, PuntReturnBlock, PuntReturner, KickReturner. `game.cpp:1436-1441`.

- **Kick types**
  - (chunk 12) Kickoff and Punt (live); field goal and extra point (kick_field_goal); kickoff deep vs landing zone; punt distance vs pinned. `kickplay.cpp:98, 178-190`, `game.cpp:1542, 1904`.

- **Kick types and results**
  - (chunk 11) Kickoff, Punt; Touchback, Returned, ReturnTD, FairCatch, Downed, OutOfBounds, Short,

- **Kick results**
  - (chunk 12) touchback, returned, return touchdown, fair catch, downed, out of bounds, short (40), muffed / lost, blocked. `kickplay.cpp:68-82`.

- **Kick situations**
  - (chunk 1) FG (range at the 37), punts, kickoffs, returns — `commentary/60-kicks.json`.

- **Kick-play events**
  - (chunk 12) Kick, Fielded, Touchback, Touchdown, FairCatch, Downed, OutOfBounds, Blocked, Fumble, Muff, Recovery, Tackle, PlayOver. `kickplay.cpp:603-641`.

- **Kickoff styles**
  - (chunk 9) classic, modern — `rules.cpp:182`

- **Kickoff styles / missed FG spots / onside allowed**
  - (chunk 2) classic, modern; spot_of_kick, line_of_scrimmage, twenty_yard_line; any, trailing, trailing_fourth_quarter — `rules/classic-pro.json:85,92`, `rules/schema/settings.json:59`

- **Missed field goal spot**
  - (chunk 9) spot_of_kick, line_of_scrimmage, twenty_yard_line — `rules.cpp:189`

- **Kick and score types**
  - (chunk 2) kickoff, onside, punt, field goal, PAT, two-point, safety kick, defensive return of try — `rules/classic-pro.json:82-129`

## Rules: fouls, enforcement, overtime, replay

- **Fouls (live and pre-snap)**
  - (chunk 11) FalseStart, Offside, OffensiveHolding, DefensiveHolding, IllegalContact,

- **Penalties**
  - (chunk 1) false start, offside, holding, defensive holding, illegal contact, DPI, OPI — `commentary/72-referee.json:2-44`.
  - (chunk 2) 60 fouls (false_start … clock_manipulation, incl. hip_drop_tackle) — `rules/classic-pro.json:182-247`
  - (chunk 13) false start, offside, offensive holding, defensive holding, illegal contact, pass interference, offensive pass interference (+ intentional grounding, logged only) — passplay.cpp:315; pocket.cpp:182

- **Penalties / fouls**
  - (chunk 12) FalseStart, Offside (presnap); DefensivePI, OffensivePI, pass_holding_called, run_holding, opi_rub, coverage_holding, dpi; return-team holding / block in the back. `game.cpp:388-393, 2806, 2876, 2892, 1411`.

- **Penalties named**
  - (chunk 7) false_start, offside, offensive_holding, defensive_holding, offensive_pass_interference — league_timeline.cpp:177-181

- **Penalties sent to the sim**
  - (chunk 9) false_start, offside, offensive_holding, defensive_holding, offensive_pass_interference — `sim_bridge.cpp:200-204`

- **Penalty enforcement spots / ejection kinds / sides / phases**
  - (chunk 2) previous, spot, three_and_one, succeeding, end_of_kick; never, flagrant, always; offense, defense, either, kicking, receiving; pre_snap, live, dead_ball, any — `rules/classic-pro.json:175-178`

- **Spot of foul**
  - (chunk 9) pro, college — `rules.cpp:210`

- **Overtime formats**
  - (chunk 2) sudden_death, modified_first_possession, both_possess, alternating — `rules/classic-pro.json:52`
  - (chunk 9) sudden_death, modified_first_possession, both_possess, alternating — `rules.cpp:99-127,167`

- **Replay booth scope / not reviewable**
  - (chunk 2) last_two_minutes, overtime, scoring_plays, turnovers, tries, failed_fourth_downs, disqualifications, kick_recoveries (all_plays); holding, pass_interference, spot_short_of_line, clock_status, illegal_contact, ineligible_downfield — `rules/classic-pro.json:312-315`

- **Coin toss choices**
  - (chunk 2) receive, kick, defend_goal, defer — `rules/classic-pro.json:76`

- **Runoff acts**
  - (chunk 2) 7 kinds — `rules/classic-pro.json:27`

## Play results and stats

- **Pass outcomes**
  - (chunk 13) complete, incomplete, interception, coverage sack, run — passplay.cpp:423

- **Play outcomes and phases**
  - (chunk 11) Complete, Incomplete, Interception, Sack, Run; Dropback, BallInAir, AfterCatch,

- **Play events**
  - (chunk 11) Snap, PlayFake, Handoff, Keep, Pressure, Unblocked, Scramble, Throw, Throwaway, Catch,
  - (chunk 13) Snap, PlayFake, Pressure, Unblocked, Flag, Catch, Scramble, Keep, Handoff, FirstDown, Midfield, RedZone, Sack, Fumble, Recovery, Interception, Tipped, Drop, BreakUp, Incomplete, Touchdown, Slide, OutOfBounds, Tackle, PlayOver, Throw, Throwaway — passplay.cpp:1864, 3607-3741

- **Key-play types**
  - (chunk 9) touchdown, made kick ("is good"), safety, interception, fumble, muff, blocked kick — `sim_bridge.cpp:220-223`

- **Ball plays (report codes)**
  - (chunk 13) 1 first to the ball, 2 catch-point contest, 3 off his hands, 4 tipped/batted, 5 jumped throw, 6 hit knocked loose — passplay.cpp:1897-2451

- **Ball-play kinds**
  - (chunk 11) defender first, swipe, contested not made, tipped, jumped throw, zone hit. `passplay.h:621-625`.

- **Box-score lines**
  - (chunk 4) passing, rushing, receiving, defense, kicking, punting — `analytics.cpp:1168-1174`

- **Box-score stat lines**
  - (chunk 9) passing, rushing, receiving, tackles, assists, sacks, pressures, pass breakups, interceptions, missed tackles, forced fumbles, snaps, field goals by distance, extra points, punts (net, in 20, touchbacks, blocked), kick and punt returns, fair catches — `sim_bridge.cpp:77-126`
  - (chunk 11) passing, rushing, receiving, defense, kicking (FG bands 0-19 … 50+), punting, returns.

- **Player archetypes**
  - (chunk 1) `players/positions.json:29-167`:
