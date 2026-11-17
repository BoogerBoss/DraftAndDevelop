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

## 2. Ratings
_Filled in at MG8 (player model) — see section 2 below once written._
