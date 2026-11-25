# Sim integration notes — what the sim should read from management

_For the session that owns `sim/`. Management (`mgmt/`) never changes the sim; this note says what the
sim should read once it is ready, so no rule or rating stays a constant in sim code (HANDOFF decision
22, Topic 1 #20, Topic 2 "same ratings everywhere")._

## 1. Rules (`mgmt/include/footballmgmt/rules.h`)
`fmgmt::Rules` is one plain struct per league, loaded from `data/rules/<preset>.json` (Classic pro =
default, Modern pro). Suggested hand-off: the sim gets a **copy of a small `fsim::GameRules` struct**
filled from `fmgmt::Rules` at game start (the sim must not include mgmt headers or nlohmann/json, so the
copy keeps the sim dependency-free). Fields the sim needs, by group:

| Group | Fields the sim reads | Used for |
|---|---|---|
| `timing` | `quarterMinutes`, `playClockSeconds`, `playClockAfterStoppageSeconds`, `twoMinuteWarning`, `timeoutsPerHalf`, `clockStopsOnFirstDown`, `firstDownStopLastMinutesOfHalf`, `tenSecondRunoff`, `acceleratedClockSeconds` | Game clock |
| `overtime` | `regularSeasonFormat` / `playoffFormat` (sudden death, modified first possession, both possess, alternating), `lengthMinutes`, `playoffLengthMinutes`, `tiesAllowedRegularSeason`, alternating-format fields | Overtime |
| `kicking` | `kickoffYardLine`, `kickoffTouchbackYardLine`, `kickoffStyle` (classic / modern set-up), `kickoffFairCatchIsTouchback`, onside settings, `alternativeFourthDownPlay`, `patSnapYardLine`, `missedFieldGoalSpot` | Kicks |
| `scoring` | points per score, `twoPointYardLine`, `defensiveReturnOfTry`, `defensiveReturnPoints` | Scoring |
| `downsAndField` | `downs`, `yardsToGain`, touchback spots, `spotOfFoul`, **`hashMarkWidthFeet`** (field geometry: ball spot after a play out of the hashes), `fieldLengthYards`, `endZoneYards`, `fieldWidthYards` | Field and downs — **stage 1** |
| `catchAndPassing` | `feetInBounds` (1 or 2), **`downByContactRequired`** (stage 1), grounding strictness, PI spot foul / cap, illegal contact distance | Catch and tackle rules |
| `penalties{}` | the foul catalogue (~65 fouls, our own names): per foul `enabled`, `frequency`, `yards`, `side`, `phase`, `spot` (enforcement), `autoFirstDown`, `lossOfDown`, `personalFoul`, `ejection` | Penalty model (later) |
| `penaltyEnforcement` | Rule 14 model: auto first down default + exceptions, the 7 loss-of-down fouls, three-and-one, multiple / double fouls, carry to try / kickoff, half the distance | Penalty enforcement |
| `clock` | 2026 clock triggers: runoff from the two-minute warning, play-clock reset table, out-of-bounds restart windows, restart after fouls, kickoff clock start, FG max 5 s, injury after the two-minute warning, untimed down, switch ends, substitution hold | Game clock (end-game management) |
| `overtimeDetail`, `coinToss` | hard cap, OT timeouts / two-minute warning, chance to possess on kicking plays only, playoff periods; toss choices incl. defer | Overtime, toss |
| `kickDetail` | modern kickoff touchback spots (35 / 20 / 25 from the kick spot), landing zone, set-up counts, fair catch on kickoffs (on: dead at the spot), onside alignment and when it is allowed, safety kick, gunners, first touching, blocked kicks | Kicks |
| `scoringDetail`, `fieldDetail`, `passingDetail` | 1-point safety on a try, try fouls; impetus, momentum exception, fumble rule (two-minute / 4th down / tries), out-of-bounds spot; catch order, throwing motion, ineligible downfield 1 yd, illegal contact only while the QB holds the ball in the pocket | Rules the sim must resolve |
| `safetyDetail`, `officiating` | defenseless players, two-foul ejection categories, league-office ejections; official error rates per play (missed / phantom fouls, bad spots) | Ejections, officiating (the error-rate slider only lowers them) |
| `replayDetail` | clear-and-obvious standard, booth scope, replay assist list, not reviewable, reversal outcomes | Replay |
| `roster.jerseyRanges` | 2026 number ranges by position; eligible numbers | Who may report eligible |
| `playerSafety` | roughing strictness, helmet contact, targeting ejections | Penalty model (later) |
| `replay` | challenges per game, `extraChallengeAfterSuccesses` (Classic 2, Modern 1), `maxChallenges` 3, a lost challenge costs a timeout, booth review | Presentation / game flow |
| `roster` | `gameDayActives` 48 (`gameDayActivesWithoutEightOffensiveLinemen` 47), `emergencyThirdQuarterback`, `elevationsPerGame` | Who can play |
| `sliders` | league sliders (Topic 8 X2): `injuryRate`, `penaltyRate`, `fatigueRate`, `rustStrength` (0–3, 1 = realistic), `officialErrorRate` (0–1: can only be lowered), `injuries`, `fatigue`, `weather` on/off. The old per-skill user/cpu gameplay sliders were removed (Topic 8 X1: on-field difficulty is the opponent AI level) | Realism sliders — kept apart from rules |

Today the sim hard-codes several of these (field size, 4 downs, 10 yards, hash marks). Replacing those
constants with `GameRules` fields is the integration step.

## 2. Ratings (`mgmt/include/footballmgmt/player.h`, definitions in `data/players/`)
The full model: body (height, weight, arm, hand), **79 visible ratings 0–99** in 10 groups
(`data/players/ratings.json`), composites (juke = average of spin, dead leg, jump cut, hurdle, stop and
go; pass block; run block), **10 hidden traits 1–20** (#27, 2026-11-19: potential left the list; composure is now **clutch**), **15 tendencies 0–99**, proficiency per role
1–100. The sim reads **true** values (`fmgmt::Player::ratings`, `hidden`, `tendencies`, `body`) —
never the fog layer. Suggested hand-off: at game start, fill the sim's per-body rating structs from the
player (a small adapter outside `sim/`), so `sim/` keeps no dependency on management.

How the sim's current per-drill structs map onto the full model:

| Sim struct field | Full model source |
|---|---|
| `CarrierRatings.elusiveness` | juke composite (spin, dead leg, jump cut, hurdle, stop and go) — better: let each `CarrierMove` read its own part (Spin → `spin`, Juke → `jump_cut` / `dead_leg`, Truck → `trucking`, StiffArm → `stiff_arm`), blended with `agility` / `change_of_direction` |
| `CarrierRatings.break_tackle` | `break_tackle` (plus `trucking`, `stiff_arm` per move, `balance`) |
| `CarrierRatings.ball_security` | `ball_security` (wet / cold: also `handIn`); tendency `reach_for_it` raises fumble risk |
| `TacklerRatings.tackling / pursuit / hit_power` | `tackling` / `pursuit` / `hit_power`; tendencies `hit_or_wrap`, `willingness` choose the tackle style |
| `LinemanRatings.strength` | `strength` (rushers: also `power_rush`; anchors: `anchor`) |
| `LinemanRatings.footwork` | blockers `pass_block_footwork` (pass) / `run_block_footwork` (run); rushers `get_off` |
| `LinemanRatings.technique` | blockers `pass_block_technique` / `run_block_technique`; rushers `technique_rush` |
| `LinemanRatings.balance` | `balance` |
| `LinemanRatings.awareness` | blockers `anticipation` + `pre_snap` (protection calls); rushers `play_recognition` |
| `LinemanRatings.speed` | `speed` (+ `acceleration` for the first steps) |
| `LinemanRatings.power_moves` | `power_rush` (blockers' counter: `pass_block_power`, `anchor`) |
| `LinemanRatings.finesse_moves` | `speed_rush` and `technique_rush` (spin / swim / rip) |
| `LinemanRatings.discipline` | 99 − hidden `penalty_proneness` (holding when beaten); `dirtiness` picks the kind of foul |
| `LinemanRatings.weight` / `SkillRatings.weight` / `QbRatings.weight` | `body.weightLb` × 0.4536 (kg) |
| `SkillRatings.speed` | `speed`, `acceleration` |
| `SkillRatings.route_running` | `short_routes` / `medium_routes` / `deep_routes` by route depth; `release` against press; **`hand_fighting`** against downfield contact (counters route squeeze) |
| `SkillRatings.hands` | `catching`; contested: `catch_in_traffic`; off-target: `spectacular_catch` |
| `SkillRatings.awareness` | receivers `finding_space` (zone) + `anticipation`; defenders `play_recognition` |
| `SkillRatings.ball_tracking` | receivers `ball_tracking` (own sim field since 6b83e89) |
| `SkillRatings.block_shedding` | defenders `block_shedding` (own sim field since 1e04c30; replaced `tackling` as the stand-in for shedding blocks) |
| `SkillRatings.ball_skills` | receivers `spectacular_catch`; defenders `interceptions`, `pass_breakups`; coverage itself: `man_coverage`, `zone_coverage`, `press`, `coverage_footwork`, `flip_hips`, **`route_squeeze`** (downfield contact; while the CB wins, the receiver's top speed is capped — see `docs/handoffs/sim-note-downfield-contact.md`) |
| `SkillRatings.elusiveness / break_tackle / ball_security / tackling / hit_power` | as the carrier / tackler rows |
| `QbRatings.arm` | `arm_strength`; `release_speed` for the time to throw |
| `QbRatings.accuracy` | `short_accuracy` / `medium_accuracy` / `deep_accuracy` by throw depth, `throw_on_run` when moving, `throw_under_pressure` when hit |
| `QbRatings.decisions` | `progressions`, `anticipation`; tendencies `throws_deep`, `throw_away`, `scramble` |
| `QbRatings.pocket` | `pocket_presence` (its own sim rating since the #34 fix pass, 2026-11-20: sacks, throwing under pressure, stepping up) |

Hidden traits the sim should also read (1–20 since the progression rebuild; old saves were ÷ 5): `consistency` (off days),
`clutch` (was `composure`; two-sided in big moments, #31), `concentration` (lapses: drops, busts), `penalty_proneness` / `dirtiness` (penalty
model), `injury_proneness` / `injury_severity` / `healing` (injury model, later). Out of position, the
technical ratings and `pre_snap` / `scheme_discipline` / `play_recognition` are scaled by the player's
proficiency in that role (`fmgmt::role_overall` shows the rule) — the sim should apply the same
scaling when a player lines up out of position.
### 2a. Progression rebuild hand-offs (2026-11-19 overnight; docs/handoffs/progression-rebuild-inferences.md)
- **Hidden traits are 1–20** and composure is renamed **clutch** in management's data (`ratings.json`). The adapter
  converts nothing any more; if the sim keeps 1–99 internally, multiply by 5.
- **Scheme knowledge (#3, approved).** Every player has a 1–20 proficiency per scheme family
  (`Player::schemes`, effective value from `fmgmt::effective_scheme(w, p.schemes, fmgmt::team_scheme(w, team, offence))`).
  The sim has no field for it yet, so management applies it only in its placeholder results. Wanted on the sim side:
  the **mental offset** on pre-snap, play recognition, anticipation and scheme discipline from
  `fmgmt::scheme_mental_offset(P)` (P − 14 below 14, at most −12; 0 from 14 to 16; (P − 16) ÷ 2 above), and the
  **assignment-error multiplier** × (1 + 0.15 × (14 − P)) below 14, × (1 − 0.05 × (P − 16)) above 16, on top of the
  concentration base rate. Order: true rating → position proficiency → scheme offset → rust → morale.
- **Coaches' mind traits** (learning, adaptability, consistency, concentration, clutch, `Staff::mind`): play-calling
  off games, clutch in big games and the rare game-management blunder are the sim's (#27 §2).
- **Snaps per role**: management estimates them from the depth chart (`fmgmt::role_snap_shares`); when the sim reports
  snaps per package slot, development reads those instead (#26 §5).
- **Game grades**: development multiplies game growth by a grade factor (progression §5f); it reads 1.0 until the sim
  reports per-play grades.
- **Trucking → leg drive** (progression §1 renames it): not renamed in management because the sim reads `trucking`.
## 3. Topics 3–6 hooks (management → sim)

The management layer runs on placeholder game results until the 11v11 sim takes over. Each hook below
has a clear interface and a placeholder; the sim replaces the placeholder, not the interface.

### 3.1 Depth charts and packages (MG17, MG24) — `depth.h`, `schemes.h`
- `team_packages(w, team)`: the formation packages a team uses, each with `share` (how often on the field
  for its side) and slots with the **role** each slot asks for (schemes override roles, e.g. a 3-4 puts
  OLBs where a 4-3 has a SAM and a tackle). `w.teams[team].depth.chart[package][slot]` = players best
  first. The sim picks the package from the play call and lines up the chart's players.
- `snap_shares(w, team)` is the placeholder for who plays how much; the sim should report real snaps
  back into `SeasonLine.snaps` (development and service read it).

### 3.2 Game plan and play calls (MG24) — `schemes.h`
- `GamePlan` per team per game (`w.teams[team].plans.back()`): pass rate, play-action rate, blitz rate,
  man rate, featured players, and **rotation per position group** (keep_fresh / normal / grind) for
  automated substitutions.
- `recommend_play(w, team, side, PlaySituation, rng)` → a `Play` from the team's stock playbook (name,
  concept, kind, package, situations), weighted by the plan. The sim's coordinator AI calls it in simmed
  games and shows it as the suggestion in played games. `situation_tag()` maps down / distance / field
  position / clock to the playbook's situation tags.
- Tendencies (P7): `predictability(w, team)` and `tendency_read(w, reader, team)` say how readable a
  team's recent plans are. Placeholder effect: `game_plan_edge()` adds up to about ±1 strength point in
  the placeholder result. In the sim, a defence that reads an offence should get earlier keys / better
  play recognition against its favourite calls (not scripted outcomes).

### 3.3 Practice, rust and fatigue (MG25) — `practice.h`
- **Rust** is a ratings-only effect: `rusted_rating(w, player, ratingIndex)` gives a technical or mental rating
  less the player's rust (up to −4 technical, −3 mental). The sim should read ratings through it; no scripted
  outcomes. Real game snaps should call `rust_after_game` with the actual snap shares.
- **Fatigue** (`PlayerFile.fatigue`, 0–1) is the season's carried load from practice and games. The sim's
  in-game fatigue should start from it (a tired player tires faster); MG26 turns it into season wear.
- **Install**: `install_edge(w, team)` is the placeholder for how well the week installed the game plan; in the
  sim, better install should mean fewer busts on the plan's calls.

### 3.4 Injuries, wear and travel (MG26) — `health.h`
- **Injuries from contact:** the sim calls `inflict_injury(w, team, playerId, source, rng, bodyPart)` when a
  contact event hurts a player (choose the body part from the contact; leave it empty to draw one). Until then
  `injuries_after_game` draws a placeholder count per game, weighted to the tired / worn / playing hurt.
  Severity, the fogged recovery range, re-injury windows and permanent loss all follow from that call.
- **Playing hurt:** `PlayerFile.playingThrough` players are available; the sim should lower their physical
  ratings a little and raise their in-game injury chance.
- **Wear** (`PlayerFile.wear`) and **rotation** (`GamePlan.rotation`): the sim's in-game fatigue should start
  higher for worn players; rotation "keep fresh" means earlier substitutions.
- **Travel:** `travel_penalty(w, home, away)` is the placeholder; in the sim it should become a small fatigue
  load at kickoff for the travelling team.

### 3.5 Morale on the field (MG27) — `mood.h`
- `morale_rating_delta(w, player)`: points to add to his key ratings (+1 happy … −10 or worse checked out,
  limited by professionalism). Ratings only.
- `loaf_chance(w, player)` and `freelance_chance(w, player)`: per-play chances of not sprinting on backside
  plays and of not following the play call (never for professionalism ≥ 14). Film and practice reports should
  log loafing; that clears the fog on his mood (L3).

### 3.6 Home crowd and atmosphere (MG32) — `business.h`
- `atmosphere_edge(w, homeTeam)`: strength points the placeholder result gives the home side, from the last
  home crowd's atmosphere (0–100: fill rate, the loud fan types, fan confidence, less the premium seats'
  quiet). In the sim it should become a match-context value: crowd noise on the visitors' snap count
  (false starts, silent counts), not a flat rating boost. 0 with the business layer off.

### 3.7 Coaching on game day (design Topic 4 A4, Topic 2 P9; added 2026-11-18)
Coaches never change a player's ratings on game day; their own ratings shape **the calls, the plan and the
decisions**. Staff ratings (1–20) live in `staff.h` today; **duties, sharing and workload are not built yet** (a later
management milestone). Until then, read each effect from the coach in that role (OC / DC / ST coordinator, HC).
The sim should take one small `CoachingContext` per team at kickoff (filled outside `sim/`), never mgmt headers.

| Effect | Who and which rating | What it should do in the sim |
|---|---|---|
| **Play calling** (AI calls in simmed games, and the coordinator's suggestion in played games) | Each side's play-caller: **Play-calling** | Better callers pick calls that fit the situation and the opponent's weaknesses more often, and self-scout (less predictable). Feeds `recommend_play` weighting; no scripted outcomes |
| **Game plan and install** | The game-plan holder per side: **Offence / Defence + Game preparation** | Plan quality and install: fewer busts and better pre-snap reads on the plan's calls (replaces the `install_edge` placeholder) |
| **Situational plan** (short yardage, goal line, red zone, third down) | The **situational offence / defence** duty holder: **Offence / Defence**. **Nobody assigned: the game-plan holder covers it at about 75 %** (tune) | The same plan-quality effect, applied only in those situations |
| **Game management** (always the head coach's) | HC: **Game management** | Clock, timeouts, 4th-down and 2-point decisions, challenges, onside calls when the user delegates them (Segment 3 pre-game settings). Weak HCs make the mistakes real coaches make (late timeouts, poor challenges, conservative or reckless 4th downs) |
| **Workload stretch** | Any overloaded coach | Every effect above uses the coach's **effective** rating: `rating × (0.6 + 0.4 × effectiveness)`, effectiveness = capacity ÷ load, never below 60 % (tune) |
| **Shared duties** | Up to 3 coaches on one duty (not play calling, not HC game management) | The duty's rating is the **average** of their effective ratings |
| **Influence** (discipline and culture) | HC most, position coaches for their groups: **Influence** | Slightly fewer penalties (scales players' penalty proneness) and less loafing / freelancing (on top of `loaf_chance` / `freelance_chance`) |

Development effects (position-group sliders, growth, scheme learning) are off-field and stay in management.

**Management side built (FS1, 2026-11-20; `mgmt/include/footballmgmt/duties.h`).** Every 04 A4 duty has holders
(`TeamFile::duties`), loads, sharing and the stretch; `fmgmt::coaching_record(w, team)` fills one record per team in
the shape of the sim's `CoachingContext` (game.h), on management's 1–20 scale, so the adapter multiplies by 5:
- `hcCallsOffence` / `hcCallsDefence`: calling plays is one duty per side, held by **any coach on staff** (Rob
  2026-11-20): the user picks; an AI staff gives each side to its best caller (Play-calling, less 2 for a coach not of
  that side) and the head coach takes a side only when 3+ better than that caller (one side at most).
- `effectHc` / `effectOc` / `effectDc`: capacity ÷ load, at most 1 (the sim stretches play calling and game
  management with them). `effectOc` / `effectDc` are the side's **caller's** when another coach (not the head coach)
  calls it, else the coordinator's.
- `schemeOff` / `schemeDef`: the actual callers' scheme knowledge in the team's schemes.
- `planOff` / `planDef`: the game-plan duty's effective rating ((Offence | Defence + Game preparation) ÷ 2,
  stretched, averaged across sharers). `situationalOff` / `situationalDef`: the situational duty's effective Offence /
  Defence, or −1 when nobody holds it (the sim's own 75 % cover applies).
- `influenceHc`, `influenceOff`, `influenceDef`: effective Influence of the head coach and of each side's position-group
  coaches (the side's coordinator when it has none).
- `offCaller`, `defCaller`, `headCoach`: play-calling and the mind traits (consistency, concentration, clutch) unstretched;
  **resilience** is the coach's personality trait of that name (staff carry the players' nine traits).
- Not built on the sim side yet: nothing reads `TeamFile::duties` outside management; the adapter that copies this
  record into `CoachingContext` is the sim session's.

**The adapter (built 2026-11-20, sim session; `mgmt/include/footballmgmt/sim_coaching.h`).**
`fmgmt::apply_coaching(coaching_record(w, team), simTeam)` fills `fsim::Team::coaching`, `hc`, `oc` and `dc` from the
record: duty ratings x5 onto 0-100 (plan, situational - -1 stays -1 - influence), scheme knowledge kept on 1-20, the
effects as they are, the head coach's game management and play calling x5, each side's caller's play calling x5 into
`oc` / `dc` with the mind traits (1-20). Not in the record, left as set on the team: the head coach's aggression, the
defensive coordinator's call dials. `st_coach` is the special-teams duty's rating x5 (queue 1; 50 when nobody holds
it). Header-only and on the management side, so the sim stays free of management code; `fill_sim_team` (3.11a)
calls it. Test: `mgmt/tests/test_sim_coaching.cpp` (built when the sim is in the
build).

### 3.8 Fast mode for league games (sim → management; added 2026-11-20, rulebook section 29)
Games nobody watches (other teams' games each week, preseason, generated history) should run in **fast mode**; any
game the user watches or plays runs the full engine (the default).

- **How:** set `GameSetup::fast.on = true` before constructing the `Game`; leave the other `FastMode` fields at their
  defaults (they are the calibrated values). Everything else is the same call: `Game game(setup); game.play_all();`
  then read `stats()`, `state()`, the energy loads, injuries and snap roles exactly as for a full game.
- **Determinism:** a fast game is deterministic from its seed like a full one, but it is a *different* game from the
  full engine's game on the same seed (the step changes every roll after the snap). Pick the mode when the game is
  scheduled and keep it: replaying a fast game in full mode will not reproduce it.
- **Speed:** about 17 games a second on one core, 190 on 32 cores (each `Game` is self-contained, so a week's games can
  run on parallel threads, one game per thread, results gathered by game). A 272-game regular season takes under 2 s on
  this machine; the full engine about 10 games a second per core.
- **How close it is:** league averages and their spread match the full engine within the noise of 400 games on 4 of 5
  independent samples; what's left is a small lean - the passing game about 1.5% better (about +0.1 yards an attempt,
  +1 point of 3rd-down rate). See `docs/tuning-fastmode.txt` and rulebook section 29. If league-wide numbers are
  compared with watched games, expect that lean.
- **Known limit:** fast mode may blunt the offensive line's ratings - a 99 left tackle was worth +0.4 points a game in
  fast mode against +2.3 in the full engine on one code version, +0.7 against +1.2 on the current one (rulebook section
  29). League-wide averages match; don't derive positional or player value from fast-mode games.
- **Checking it again** after sim changes: `tune.exe --fastcheck 400 --reps 20 --seeds N` (5-10 s).

### 3.9 Defensive packages and the flexed tight end (sim → management; added 2026-11-20, rulebook section 30)
- **Who fills which slot:** `Team::defenders[2]` is the nickel corner; `Team::defenders[3]` is the **sixth defensive
  back** - he plays the dime, and the big nickel's third safety (then the nickel corner sits); `Team::backers[0]` and
  `[1]` are the base linebackers, and **backer 1 is the nickel's second linebacker** (with the Mike). Fill them from the
  depth chart's base / nickel / dime / big-nickel packages.
- **Snap roles** (`SnapRole`, `kSnapRoleCount` is now 30): new `Dime`, `BigNickel` and `FlexTE` (appended after `Box`;
  the old values keep their numbers). Sam and Will now also come from the nickel's linebacker.
- **Package rates** are data in `Rules::package_mix` (by offensive personnel), with the dime's 3rd-and-long and two-minute
  multipliers and the big nickel's against a flexed tight end; the flexed tight end's rates in `Rules::te_flex_rate*`. A
  coordinator dial (small ball / big on big) can later scale them per team.
- **Counts:** `TeamStats::def_packages` (snaps in each package, counted for the defence), `def_packages_long` (on 3rd and
  4th and 7+) and `te_flex_snaps`.

### 3.10 The tight end is a player (sim → management; added 2026-11-20, #34 step 2b, rulebook section 31)
- **New:** `Team::tight_end` (`SkillRatings`: his receiving, carrying and stamina / consistency / resilience) and person
  `kPersonTE` (appended after `kPersonBenchOL`; the older person numbers don't move, `kPeople` is one more). Fill it
  with the depth chart's TE1. `Team::te_block` stays his blocking ratings (the `LinemanRatings` map in section 2) and
  the second tight end's in 12 personnel.
- **Where he plays:** the tight end's slot - receiver 1 when he lines up left (`te_side` +1), receiver 2 right - in
  every personnel with a tight end (11, 12, 13, 21, 22). In 10 personnel he's off the field. The man he replaces
  (receivers 1 / 2) is the slot receiver; in 12 personnel the other of them is the second tight end. Snaps, energy,
  form and resilience dips count on `kPersonTE`; there's no bench tight end yet (he doesn't rotate).
- **Ratings that matter for him:** route running, release, speed, hands, ball skills, ball tracking, anticipation,
  the carrying ratings, and `te_block` for blocking. `tight_end_ratings()` is the default (speed 70, 114 kg).

### 3.11 Special-teams units (sim → management; added 2026-11-20, backlog #48, rulebook section 24)
- **Removed:** `Team::st_coverage` and `Team::st_blockers` (the generic unit ratings). Every man on a unit now plays with
  his own ratings.
- **New players:** `Team::st_core` (8 `SkillRatings`, persons `kPersonST0` + k: the special-teams core - backup
  linebackers, safeties, receivers who play mostly on the units) and the returner as a person, `kPersonRET`
  (`Team::returner`). `kPeople` grows by 9; the older person numbers don't move. Fill the core from the roster's
  backups; fatigue / wear arrays are indexed by the new persons too.
- **The depth chart:** `Team::st_depth` (`SpecialTeamsDepth`): `kickoff`, `kick_return`, `punt`, `punt_return` - ten
  Person numbers each (punt: [0], [1] the gunners, [9] the personal protector; punt return: [0], [1] the vises) - and
  `kick_returner`, `punt_returner`. Any skill player may be listed (receivers, the tight end, defenders, backers, the
  bench, the core, the returner); not linemen or the QB. `set = false` and the sim fills it (`default_st_depth`,
  rulebook 24: by each slot's needs, at most `Rules::st_starters` = 2 starters a unit) - management can call
  `default_st_depth` and edit it.
- **Snaps:** each kick is a snap for every man on the units in his role - nine new `SnapRole`s (kickoff coverage, kick
  return blocker, gunner, punt coverage, personal protector, vise, punt return blocker, kick returner, punt returner;
  `kSnapRoleCount` is now 39) in `PlayerLoad::role_snaps`; kicks cost energy (`Rules::st_effort_cover`,
  `st_effort_block`); `TeamStats::st_snaps` counts kicks.
- **The special teams coordinator:** `CoachingContext::st_coach` (0-100, 50 average) - fill it from the coaching
  record's special-teams duty when the coaching adapter is built.
- **New stats:** `TeamStats::fakes`, `fakes_made`, `st_fouls`.

### 3.11a Built on the management side (mgmt queue 1, 2026-11-22)
`mgmt/include/footballmgmt/sim_team.h` (header-only, like the coaching adapter) fills a sim `Team` from a management
team: `fill_sim_team(world, team, simTeam)` returns which player is each sim person; `league_game_setup(world, home,
away, seed, watched)` builds a `GameSetup` with fast mode on when nobody watches (3.8). What it fills:
- **The QB** from the base chart, with `pocket` (pocket presence) and the realism split (`presnap`, `recognition`,
  `progressions`, `anticipation`, `acc_short` / `acc_medium` / `acc_deep`) read from his ratings.
- **The tight end** (3.10): TE1 as `kPersonTE` (`tight_end` his receiving, `te_block` his blocking); the fullback's
  blocking from the short-yardage chart's FB into `fb_block`.
- **The packages** (3.9): nickel CB1, CB2 and nickel corner, the dime's sixth back in defender 3, the nickel's Mike,
  FS and SS, the base Sam in backer 0 and the nickel's Will in backer 1.
- **Special teams** (3.11): K, P, the kick returner as `kPersonRET`, the core from the gunners first then the best
  backup linebackers, backs and receivers on a coverage score; `st_depth` from `default_st_depth` with management's
  gunners and returners placed, `set = true`.
- **Fatigue and wear** per person, and the coaching record (3.7) with the special-teams coach.
- Injured players are skipped (the next on the chart plays); practice-squad players only when elevated; nobody fills
  two persons. (Game-day inactives don't exist in management yet - queue 5.)
Not yet: game rules from the league's rule set (the sim's defaults are used), snaps / loads written back to
management, the backs' usage (3.12, left at -1: the sim decides), out-of-position and rust effects. Nothing calls it
from the league's week yet (league games are still management's own results); it's ready for that hand-off. Test:
`mgmt/tests/test_sim_team.cpp`.

### 3.12 The backs' usage (sim → management; added 2026-11-21, #34 the back, rulebook section 2)
- **The depth chart:** `Team::rb_share` - the starting back's planned share of the back's snaps in percent; -1 (the
  default) takes it from his stamina (62% at 75, +1.2 points a stamina point, 35-95%: a high-stamina bell cow takes
  nearly every carry). `Team::third_down_back` - who plays 3rd and 5+: -1 the better pass-down back (0.4 hands + 0.3
  route running + 0.3 blocking; the bench back if he's 3+ better), 0 the starter, 1 the bench back.
- **Touches:** `PlayerLoad::carries` (designed runs he carried) and `catches` per man. Management's wear and injury odds
  (#32) can weigh a back's touches: more carries, more wear - odds, not a cap.

## 4. Group 7 (#87): the room's measures (`mgmt/include/footballmgmt/room.h`)

Management functions for the bridge (the 3d session adds the line in `sim_team.h`; management doesn't edit it).
All take the World and a player (or team):

| Function | Returns | Moves in the sim |
|---|---|---|
| `freelance_odds(w, p)` | % a play (0 changes nothing) | freelancing: ignoring the call. From **buy-in**: 0 until his buy-in falls below Wary, up to about 3 % at the floor. |
| `loaf_odds(w, p)` | % a play (0 changes nothing) | loafing. From **morale** (Unhappy 4 %, Checked out 12 %); always 0 at professionalism 14+. |
| `chemistry_rating_delta(w, team, p)` | rating points, about −5 (all new) to +3 (gelled) | anticipation, play recognition, pre-snap, and his group's teamwork ratings: the line's pass and run block technique, the receivers' short and medium routes, the secondary's zone coverage |
| `buy_in_rating_delta(w, p)` | rating points, about −4 to +2 | scheme discipline, hustle, toughness |
| `morale_rating_delta(w, p)` (mood.h, as built) | rating points | his key technical ratings, **minus** the teamwork ratings above (so no rating is moved twice) |

`freelance_chance` / `loaf_chance` (mood.h) are kept as fractions (0–1) of the same odds. Freelancing now comes from
buy-in, not morale. Until the sim reads these, the management games use their team-level equivalent: the
placeholder result's `room_strength`.
