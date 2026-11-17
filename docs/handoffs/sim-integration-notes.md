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
| `penalties[]` | per penalty `enabled`, `frequency`, `yards`, `autoFirstDown`, `lossOfDown` | Penalty model (later) |
| `playerSafety` | roughing strictness, helmet contact, targeting ejections | Penalty model (later) |
| `replay` | challenges, booth review | Presentation / game flow |
| `roster` | `gameDayActives`, `emergencyThirdQuarterback` | Who can play |
| `sliders` | `injuries`, `injuryFrequency`, `fatigue`, `fatigueRate`, `weather`, `gameplay[skill].user/cpu` | Realism sliders — kept apart from rules |

Today the sim hard-codes several of these (field size, 4 downs, 10 yards, hash marks). Replacing those
constants with `GameRules` fields is the integration step.

## 2. Ratings (`mgmt/include/footballmgmt/player.h`, definitions in `data/players/`)
The full model: body (height, weight, arm, hand), **77 visible ratings 0–99** in 10 groups
(`data/players/ratings.json`), composites (juke = average of spin, dead leg, jump cut, hurdle, stop and
go; pass block; run block), **11 hidden ratings 1–99**, **15 tendencies 0–99**, proficiency per role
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
| `SkillRatings.route_running` | `short_routes` / `medium_routes` / `deep_routes` by route depth; `release` against press |
| `SkillRatings.hands` | `catching`; contested: `catch_in_traffic`; off-target: `spectacular_catch` |
| `SkillRatings.awareness` | receivers `finding_space` (zone) + `anticipation`; defenders `play_recognition` |
| `SkillRatings.ball_skills` | receivers `ball_tracking`, `spectacular_catch`; defenders `interceptions`, `pass_breakups`; coverage itself: `man_coverage`, `zone_coverage`, `press`, `coverage_footwork`, `flip_hips` |
| `SkillRatings.elusiveness / break_tackle / ball_security / tackling / hit_power` | as the carrier / tackler rows |
| `QbRatings.arm` | `arm_strength`; `release_speed` for the time to throw |
| `QbRatings.accuracy` | `short_accuracy` / `medium_accuracy` / `deep_accuracy` by throw depth, `throw_on_run` when moving, `throw_under_pressure` when hit |
| `QbRatings.decisions` | `progressions`, `anticipation`, `pocket_presence`; tendencies `throws_deep`, `throw_away`, `scramble` |

Hidden ratings the sim should also read: `consistency` (play-to-play variance), `composure` (late /
big moments), `concentration` (lapses: drops, busts), `penalty_proneness` / `dirtiness` (penalty
model), `injury_proneness` / `injury_severity` / `healing` (injury model, later). Out of position, the
technical ratings and `pre_snap` / `scheme_discipline` / `play_recognition` are scaled by the player's
proficiency in that role (`fmgmt::role_overall` shows the rule) — the sim should apply the same
scaling when a player lines up out of position.