# Report JSON — the viewer contract (schema version 1)

The report tool (`tools/league`) writes these files to `docs/reports/json/`. The viewer
(`docs/reports/index.html`) reads only these. Later, an interactive tool and the Unreal UI may read
them too, so **keys are stable**: add fields freely, but renaming or removing one means bumping
`schemaVersion` and updating the viewer.

The C++ report tool (`league.exe`, `mgmt/src/export.cpp`) writes the real files (`"sample": false`);
`tools/league/viewer/sample/make_sample.py` still writes **sample** files in the same shape for viewer
work. `tools/league/viewer/check_contract.py` checks any set of files against this document (CTest runs
it on both league configurations).

## Rules for every file
- UTF-8 JSON, no wall-clock values (dates are league dates), so the same seed gives **byte-identical
  files**.
- Ids are short strings: teams `NY`, players `P00001`, staff `S0001`, games `G001`. Every id that a
  file refers to exists in the file that owns it.
- Rating scales: player ratings **0–99**; hidden traits **1–20** (#27; potential left the list); personality traits, preference
  importance and staff ratings **1–20**; proficiency **1–100**.
- **Truth and fog never share a file.** `players.json` and `staff.json` hold the truth;
  `knowledge/<team>.json` holds only what that team believes. The viewer puts them side by side.

Each file starts with a `meta` block:

| Field | Meaning |
|---|---|
| `schemaVersion` | `2` (v2, MG15: compact `preferences` and `players.json` → `preferenceDefs`; staff gained `preferences`) |
| `kind` | `league`, `schedule`, `season`, `players`, `knowledge`, `boards`, `development` or `staff` |
| `sample` | `true` for sample data, `false` for the real generator |
| `seed` | the seed used |
| `config` | the league configuration name, e.g. `default-32` or `stage4-8` |
| `league`, `season`, `phase` | league name, season year, calendar phase when written |
| `note` | optional plain-English note (shown in the viewer) |

## league.json
- `conferences[]`: `id`, `name`, `divisions[]` (`id`, `name`, `teams[]` = team ids in order).
- `teams[]`: `id`, `city`, `name`, `fullName`, `abbrev`, `colours {primary, secondary}` (hex),
  `cityId`, `conferenceId`, `divisionId`, `founded`, `identity`, `rivalId`,
  `stadium {name, naming: local|sponsor, roof: open|canopy|retractable|dome, surface, capacity}`.
- `cities[]`: `id`, `name`, `country`, `lat`, `lon`, `utcOffset` (hours, winter), `altitudeM`,
  `climate`, `market` (1 small – 5 huge), `tax` (low | medium | high).
- `travelTiers[]`: `id`, `name`, `maxKm` (`null` = no upper limit).

## schedule.json
- `weeks`: number of regular-season weeks.
- `games[]`: `id`, `week`, `home`, `away`, `neutral`, `travelKm` (for the away team), `travelTier`,
  `transatlantic` (the trip crosses the Atlantic), `kind`, `slot` (#132: thursday | holiday | saturday | sunday_early |
  sunday_late | sunday_night | monday), `flexed`.
- `fairness` (#132): league spread (`sosMean`, `sosSd`, `milesMean`, `milesSd`, `restDiffMin/Max`, `shortWeeksMax`,
  `primetimeMin/Max`, `thursdayMax`, `flagged`) and `teams[]` (`team`, `sos`, `restDiff`, `shortWeeks`, `primetime`,
  `thursday`, `miles`, `trips`, `toughFrom`, `toughTo`, `toughSos`, `flags`).
- `byes`: team id → bye week.

## season.json
- `results[]`: `gameId`, `homeScore`, `awayScore` (placeholder results until the 11v11 sim exists).
- `standings[]`: `teamId`, `w`, `l`, `t`, `pf`, `pa`, `divRecord`, `divRank`; playoff teams also have
  `seed` and `seedReason` (plain English, naming the tiebreaker step that decided it).
- `teamStrength`: team id → the number that drove placeholder results.
- `playoffs`: `rounds[]` (`round`, `conference` or `null`, `games[]` with `home`, `away`,
  `homeScore`, `awayScore`, `neutral`, `winner`, optional `site`) and `champion`.

## players.json (truth)
- `ratingDefs[]`: `key`, `label`, `group`, `groupLabel`, `scale`; derived ratings (juke, pass block,
  run block) have `derived: true` and `from[]`.
- `hiddenDefs[]`, `tendencyDefs[]` (`key`, `label`, `low`, `high` = what each end means),
  `traitDefs[]`.
- `groups`: group → `roles[]`, `archetypes[]`, `defaultAges {peak, regression}`.
- `players[]`:

| Field | Meaning |
|---|---|
| `id`, `name`, `age`, `hometown`, `country`, `college` | identity |
| `teamId` | team id, or `null` for draft prospects and free agents |
| `status` | `roster`, `practice_squad`, `draft_prospect`, `free_agent` |
| `group`, `position` | position group and primary role |
| `body` | `heightIn`, `weightLb`, `armIn`, `handIn` |
| `ratings` | every visible rating key → 0–99 |
| `derived` | `juke`, `pass_block`, `run_block` |
| `hidden` | every hidden trait key → 1–20 (#27: composure is now `clutch`; no `potential`) |
| `tendencies` | tendency key → 0–99 (0 = the `low` end) |
| `proficiency` | role → 1–100 |
| `roleOverall`, `bestRole`, `overall` | overall per role; headline = best role |
| `draftRole` | prospects only (MG22B): `role` he is valued at on draft boards (best role after role shifts), `shift` (group + role), `adj` (added to the group-only value) |
| `archetype`, `personalityArchetype` | derived labels |
| `personality` | trait → 1–20 |
| `preferences` | object: preference key → importance 1–20, **negative** when the player leans the second way of a two-way preference (`dirLabels["-1"]`, e.g. climate −16 = cold, 16/20). Every player has the full list (Topic 5 S1); labels in `players.json` → `preferenceDefs.players` |
| `ages` | growth columns `size`, `speed`, `technical`, `mental` → `{peak, end}` (progression.md §6: the position's base ages bent by his dials) |
| `cliffAge` | hidden: the age steep decline starts (MG22A; 0 = none) |
| `development` | hidden rolls (#2): `talent`, `room`, `overallPotential` (derived from the rating potentials), `dials` (`timing` 0–2, `peakStart` / `peakLength` years, `decline` ×), `potentials` (rating key → its potential), `hindsight` (his rolls in words) |
| `background` | #2 §6 facts: `draftAge`, `school`, `convert`, `convertFrom`, `twoSport`, `newToGame`, `junior`, `readability` (0–1 projection difficulty), `readReason` |

## knowledge/&lt;teamId&gt;.json (one team's fog)
- `teamId`, `detail`: `full` (every rating) or `summary` (verdicts and bands only — written for all
  teams; `full` only for the teams chosen with `--fog-teams`, default 3).
- `players[]`, one per player that team knows about:

| Field | Meaning |
|---|---|
| `playerId`, `pctScouted` (0–100), `source` (`scouting` or `practice`), `scoutId` | |
| `verdict` | word verdict (`null` under 25 % scouted): draft terms for prospects, role terms for pros |
| `verdictHistory[]` | `atPct`, `verdict` — how the verdict narrowed |
| `archetypeGuess`, `personalityGuess` | staff's best guess (absent / `null` when unknown) |
| `areaGrades` | `athleticism`, `technical`, `mental` → letter |
| `overallBand` | `[lo, hi]` or `null` |
| `potentialBand` | `[lo, hi]`; `[1, 99]` when unscouted (0 %, shown as "?"); never narrower than the #25 floor (6; 4 for own veterans from their 4th league year) |
| `potentialLetters` | FS9 (#36): for a player not on this team, overall potential as a letter range ("B to A-"; one letter at the floor). Per-rating `letters` (with the scout's confidence) are given to everyone not on this team; own players get number `bands` |
| `letters` (full, prospects) | rating key → `{grade: F…A+, confidence: 0–1}`; missing key = "?" |
| `bands` (full, pros) | rating key → `[lo, hi]`; missing key = "???" |
| `notes[]` (full) | `text`, `source` (`scout` / `medical` / `coach`), `staffId` |
| `trend` (full, pros) | Rising fast · Rising · Steady · Stalled · Declining |

## boards.json
- `consensus[]`: `rank`, `playerId` — the public board.
- `directors`: team id → `[{rank, playerId}]` — that team's director's board.

## development.json
- `seasons[]`: the soak seasons.
- `tracked[]`: `playerId`, `name`, `group`, `developmentArchetype` (since the progression rebuild: his rolls in hindsight words), `guardrail` (true for the
  99-acceleration test player), `years[]` (`season`, `age`, `overall`, `physical`, `technical`,
  `mental`, `snaps`, optional `acceleration`).
- `sanity[]`: `check`, `value`, `min`, `max`, `pass`.

## staff.json (truth)
- `ratingDefs[]`: the 24 ratings with `group` (scouting / coaching / medical / business).
- `roles`: role → `{primary[], secondary[]}` (the P9b map).
- `staff[]`: `id`, `name`, `teamId`, `role`, `age`, `ratings`, `roleFit` (role → 1–20), `personality`,
  `ages {peak, end}`, `scoutGrade`, `positionExpertise[]`, `bias` (hidden, scouts only).
- `assignments[]`: `scoutId`, `teamId`, `playerId`, `weeks`.

## Keys added by the C++ export (schema version 1 — additions only, nothing renamed)
| File | Added keys |
|---|---|
| every file | `meta.note` is set where it helps; knowledge files also carry `meta.teamId`, `meta.detail` |
| `league.json` | `teams[].logoConcept`, `teams[].rivalFromData` (false = the data rival is not in this league; a division mate stands in); `cities[].marketSize` (L / M / S from the design; `market` stays 1–5), `region` (north_america / europe), `cold`, `decemberHighC`; `travelTiers[].homeEdgePoints`; `rules` (`preset`, `name`, `description`, `seasonGames`, `playoffTeams`, `playoffByes`) |
| `schedule.json` | `method` (rotation / balanced); `games[].kind` (division, conference_rotation, interconference_rotation, same_place, balanced); `byeWeeks` (team → every bye week; `byes` keeps the first) |
| `season.json` | `standings[].divRankReason` (how a tie for that place was broken), `standings[].confRecord`; `teamStrength` is now roster strength (mean starter overall − 75) |
| `players.json` | `ratingDefs[].area` (physical / technical / mental); `groups[g].label`, `extraRoles`, `areaAges` (the 6 ages used: `physical/technical/mental` → `{peak, end}`); **`letterScale[]`** (`grade`, `min`: a value at or above `min` gets that grade — the viewer reads this instead of a constant); `draftClass` (`draftYear`, `size`, `guardrails[]` = `check`, `value`, `min`, `max`, `pass`); per player `international`, `smallSchool`, `yearsPro`, `draftYear`, `prevOverall` (last season's overall or null), `snapsLastSeason`, `personalityRecipe` (the archetype used to generate him; the label shown is `personalityArchetype`) |
| `knowledge/<team>.json` | `players[]` for own players have `source: "practice"` and the coordinator who wrote the report as `scoutId`; `letters` is present (maybe empty) for every prospect in a full file; `bands` only when at least one rating is known |
| `boards.json` | `directors` holds every team's board, full-fog teams first |
| `development.json` | `tracked[].startStatus`; `years[].retired` (true after a player retires: rating values are then `null`); `perSeason[]` (`season`, `champion`, `meanOverall`, `meanAge`, `players`, `elite`, `retirements`, `drafted`, `released`) |
| `staff.json` | `roles[r].primary / secondary` entries may read `"offence|defence"` (= the better of the two); `staff[].biases[]` (the hidden biases; `bias` joins them with " + "), `potential` (1–20), `side` (offence / defence for head coaches), `personalityArchetype` |

**Size at default settings (32 teams, 3 full-fog teams):** about 14.5 MB of JSON, `players.json` half of it.
## Changes in schema v2 (MG15 catch-up, 2026-11-17)
- `players.json` → `preferenceDefs`: `{ players: [...], coaches: [...] }`, each `{ key, label, low, high, dirLabels: {"1": ..., "-1": ...}, twoWay }`.
- `players[].preferences` and `staff[].preferences`: object `key → signed importance` (was a list of `{key, direction, importance}` with 3–5 entries). Full lists: 13 player preferences, 8 coach preferences.
- Ratings: `hand_fighting` (receiving) and `route_squeeze` (coverage) added; 79 ratings.
## Franchise files (Topics 3–6, from MG16)
Written when `league.exe` runs with `--franchise-years N` (default 10 since MG23). Same meta keys as above plus
`years`, `firstSeason`, `date` (the export date, ISO). Rows are arrays to keep the files small; each
file names its columns.

### `franchise.json` (MG16)
| Key | Contents |
|---|---|
| `people` | player id → `[name, group, position, age, overall, teamId, status]` (`peopleColumns`); everyone on a team, a free agent, on waivers, or named in the log |
| `teams[]` | `id`, `active` (ids), `practiceSquad` (`[id, protected, internationalSlot]`), `reserve` (`[id, list, designatedForReturn]`), `irReturnsUsed`, `cutdownDesignationsUsed`, `depth` (package → slot → `[[id, trueGrade, staffGrade], …]`, best first, MG17), `depthOverrides` (`"package/slot"` → id), `brokenPromises` |
| `packages[]` | `id`, `label`, `side`, `share`, `slots` (`[slotId, role]`) (MG17) |
| `tagDefs[]`, `tags` | tag definitions (`id`, `label`, `promise`, `ask`, `offerRate`, `mood`); `tags`: player id → tag id (public) (MG17) |
| `transactions` | `[date, teamId, kind, playerId, detail, otherTeamId, reason, decider, lean, line]` (`transactionColumns`), every move of the run in order. AV8 (#10 §3): `reason` is a code from data/ai/reasons.json (`unknown` for entries from before it), `decider` the deciding GM's staff id, `lean` the philosophy label that tipped it ("" if none), `line` the public line in words ("" for routine entries) |
| `seasons[]` | `season`, `champion`, `standings` (`[teamId, w, l, t, seed]`) |
| `service` | player id → `[accrued, credited]` seasons |
### `franchise-cap.json` (MG18)
| Key | Contents |
|---|---|
| `capSeason`, `capModel`, `leagueCap` (season → cap), `minimumSalary` | the league's numbers |
| `teams[]` | `id`, `books` (season → `cap`, `rollover`, `dead`, `adjustments`, `used`, `cash`), `dead` (`[season, date, playerId, reason, amount]`), `cashBySeason`, `top51` |
| `contracts` | player id → `id`, `teamId`, `kind`, `signed`, `signedSeason`, `value` (remaining real years), `apy`, `guaranteedTotal`, `bonuses` (`[kind, amount, firstSeason, years]`), `accelerated`, `vetBenefit`, `draftRound`, `draftPick`, `fifthYearOption`, `ppeLevel`, `tagCount`, `years` (`contractYearColumns`), `public` (`years`: `[season, capHit as others see it]`, `guaranteedHeadline`) |
### `franchise-draft.json` (MG19)
| Key | Contents |
|---|---|
| `drafts[]` | `year`, `picks` (`pickColumns`: number, round, team, original, playerId, consensusRank, boardRank, trueRank, note) |
| `trades[]` | draft-day trades: `date`, `year`, `from`, `to` (moved up), `gave`, `got` (pick ids), `valueGiven`, `valueGot`, `note` |
| `scouting` | FS5-FS7 (#36): one team's scouting page (`team`): `jobs[]` (`id`, `type` players / list / roster / search / region / draft_part / gems, `focus` label, `scout`, `label`, `players`, `done`, `total`, `finished`, `automatic`, `created` day), `scouts[]` (`id`, `name`, `role`, `capacity` players a week, `gain` % a covered player, `queued`, `etaWeeks`, `overloadWeeks`, `expertise[]`), `report[]` (this week: `scout`, `player` ("" = a team or sweep week), `job`, `football` / `character` / `medical` gains, `unlocked[]` notes found), `reportDay`, `recommended[]` (`reason`, `filters`), `teamIntel` (team → day its roster was scouted), `interviewsUsed`, `visitsUsed`, `proDaysAttended`, `prospects` (`prospectColumns`: id, name, group, consensusRank, football %, footballNext ("50 %: …" or the 100 % mark), character, characterNext, medical, medicalNext, notes[] found — this team's knowledge, never the truth), `coverage` (team → `deep` 75 %+, `fundamental` 50-75, `light` 25-50, `floor` under 25, `character50`, `medical50`, `interviews`, `visits`), `plan` (Answers 3: the director's standing plan — `on`, `edited`, `tiers[]` (`name`, `from`/`to` board places, `aimPct`, `focus` label, `mix` slots), `sweepEvery` (0 = none), `sweepRanks` [from, to], `sweepFocus`; Answers 1: `fundedCollege`, `fundedPro` scouts the budget funds), `likelihood` (Answers 5, this team's read, each reading `{chance` 0-1, `word` ladder E, `meter` 1-4, `why}`: `own[]` its players whose deals end within a year — `id`, `name`, `pos`, `age`, `yearsLeft`, `ask` (APY, null = won't talk), `leave` (risk of leaving), `offers[]` (`offerPctOfAsk`, `apy`, `chance`, `word`: the contract screen's word by offer); `market[]` other teams' players in the last year of their deals — `id`, `name`, `team`, `pos`, `age`, `overallRead`, `market` (chance of reaching free agency); `declare[]` underclassmen before the declare date — `id`, `name`, `pos`, `publicRank`, `declare`) |
| `picks[]` | every unused pick: `id`, `year`, `round`, `original`, `owner`, `comp`, `reason`, `value`, `condition` |
| `classStrength` | draft year → `class` level, `truth` (group → level), `pundits` (group → level), `drafted` |
| `philosophies` | team → `scales` (6 × 1–20), `labels` |
### `franchise.json` additions (MG20)
`frontOffice` (team → `tags`, `credibility`, `patterns` season → pattern → count), `promises`
(`[team, playerId, kind, made, dueSeason, resolved, kept]`), `reputationDefs`.

### `franchise-fa.json` (MG21)
| Key | Contents |
|---|---|
| `signings` | `signingColumns`: date, playerId, team, apy, years, how (verbal agreement / free agency), considering (other teams with offers in), lastTeam |
| `offerSheets[]` | `date`, `playerId`, `newTeam`, `oldTeam`, `apy`, `years`, `tender`, `decided`, `matched` |
| `leagueYears[]` | `season`, `start` |
### `franchise-trades.json` (MG22)
`trades[]` (`date`, `from`, `to`, `fromPlayers`, `toPlayers`, `fromPicks`, `toPicks`, each side's give / get in pick-chart points), `scoutReports` (team → `[kind, team, playerId, note, estimate]`).

### `franchise-soak.json` (MG23)
- Progression rebuild: `classReports{year}` (each class at its draft: `bands` r1 / r2-3 / r4-7 / undrafted / all → `n`, `overallMedian`, `potentialMedian`, `outcomesPct` (goodNow, goodLater, flat, lateBloomer, earlyFade, longShelf); `rareOnLow`, `bodyBreaks`, `internationalPct`, `juniorsPct`, `draftAgePct`, `classZ`, `classLabel`, `classMean`, `groupZ`, `groupLabel`, `groupMean`); each season snapshot gains `progression` (`starShare` by group, `bestByGroup`, `stars85`, `abovePotentialPlus3`, `owedPlayers`, `owedMeanPoints`, `reachedPotentialPct27`, `potentialLosses`, `schemes` {offenceMean, defenceMean, sidesBelowCompetent, expertPct}, `positionTrend`, `outliersSoFar`).
- `seasons[]`: one snapshot per season at week 1 — `season`, `date`, `age` (`mean`, `startersMean`, `share30/33/35` %, `n40`, `oldest`, `rookiesPerTeam`, `byGroup` incl. K / P / LS), `active`, `meanOverall`, `n90`, `cap` (`usePctMean/Min/Max`, `overCap`, `deadPctMean/Max`, `deadTotalM`), `shortTeams`, `churn` (counts by transaction kind since the last snapshot, `trades`, `transactions`), `faPrices` (position → `n`, `top5Pct`, `medianPct`: APY as % of the cap), `retired` (`n`, `medianAge`, `medianCareer`, `meanCareer`).
- `checks[]`: `group`, `check`, `value`, `target`, `verdict` (ok / watch / FAIL).
- `retirements[]` with `retirementColumns` (`season`, `id`, `group`, `position`, `age`, `careerSeasons`, `peakAge`, `peakOverall`, `overall`).
- `invariants`: `daysChecked`, `daysWithViolation`, `samples[]`.

### `franchise-schemes.json` (MG24)
- `schemes[]`: `id`, `label`, `side` (offence / defence / coverage), `packages` (package → share), `roleOverrides` ("package/slot" → role), `tendencies`, `manRate`, `playbook[]` (`playColumns`: name, concept, kind, package, situations).
- `teams{id}`: `offence`, `defence`, `coverage`, `roleSnaps` (role → share of its side's snaps), `predictability` (0–1), `fit[]` (`fitColumns`: id, overall, scheme fit, `scheme` = his effective knowledge of the side's scheme 1–20, `schemeWord`), `family` (#3 defensive family), `knowledge` (`offence` / `defence` team proficiency and words), `staffKnowledge[]` (`staffKnowledgeColumns`: id, name, role, offence, defence); top level `families[]` (`id`, `label`, `front`, `coverage`), `plans[]` (`planColumns`: season, week, opponent, pass %, play-action %, blitz %, man %, tilt %, target (their pass D − run D), read of us %, edge, featured ids).
- `franchise.json` teams gain `packages` (the team's own, schemes applied) and `schemes`.

### MG24T / MG24M additions
- `franchise-soak.json` `seasons[].talentFlow`: `meanChange`, `perPlayer` (natural, invested, softCeiling, decline, cliff, stayersOther, rookiesIn, othersIn, retiredOut, othersOut, sizeEffect), `counts`, `means`, `abovePotential {n, meanBy}`; `churn` gains `playerTrades`, `deadlineDeals`, `capDumps`, `pickTrades`, `core_extension`, `room_extension` (room-rich teams extending early), `cash_floor` / `league_cash_floor` (shortfall payments at a block's end); top-level `market` (`seasons`, `lastSeasons` / `perSeason`: position → `n`, `top5Pct`, `top10Pct`, `medianPct`, `p90Pct`, `top5Overall`, `top5Age`, `modelTop5Pct`; `stars85`: season → `reachedFa`, `tagged`, `extendedLastYear`, and where the free agents went (#185): `agreedEarly` (negotiating window), `reSigned` (old team), `moved`, `unsigned`, `aged29OrUnder`; `veterans30`: season → `n`, `anchorMeanPct`, `phases`).
- `franchise-trades.json` `trades[]` gain `kind` (player / deadline / cap_dump / picks) and `pickValues` (`[pick id, value as from saw it, as to saw it]`).
- `franchise-draft.json` gains `classTiersNow` (year → `tiers` (tier → `truth`, `public`, `teams`), `missPct`), `classTiersAtDraft` (year → tier → `truth`, `public`, `teams`), `tierModel` (`levels`, `pickValueAdj`, `nextYearFactor`).

### `franchise-practice.json` (MG25; #22, #32)
- Progression rebuild: `teams{id}.development[]` (`developmentColumns`: id, `label` (Room to grow · Nearing his ceiling · In his prime · Starting to decline · Declining · Recovering from injury), `sources` (this season's sources by sign only, e.g. "Snaps ++ · Age −"), `hindsight` (after his fourth season), `owedPoints` (injury points still owed)).
`levels`, `focuses`, `repPlans` (id → label), `limits` (`seasonFullPads`, `earlyWeeks`, `earlyWeeksFullPads`, `fullPadsPerWeek`, `fullPadsPerDay`, `doubleFullPadsWeeks`, `fieldMinutesPerDay`, `extraWorkMinutes`, `campPaddedPerDay`, `byeDaysOff`), `teams{id}`: `fullPadsUsed`, `fullPadsEarly`, `doubleWeeksUsed`, `campProgramme`, `outOfShapeCamp`, `limitsLine` (the limits bar as text), `installEdge`, `rustPenalty`, `weeks[]` (week 0 = camp; `season`, `week`, `kind` (preset), `repPlan`, `days` [[block 1, block 2, block 3]] where a block is `level:focus` or `off` / `extra` / `game` / `post_game` / `travel`, `install`, `meanFatigue`, `meanRust`, `meanWear`, `meanGrade`, `injuries`, `fullPads`, `maxFieldMinutes`, `full`, `limited`, `dnp`, `rested` (player-days), `extraDays`, `extraStayed`), `players[]` (rostered and practice squad; `playerColumns`: id, fatigue word, fatigue %, wear word, wear %, rust word, rust %, practice group (first / second / scout), last weekly grade (null = DNP week), days Full / Limited / DNP, individual focus (a rating group), retrain role, extra-work days, days stayed, extra-work benefit %, offseason focus, adherence %, offseason gain, practice quality %, training quality %, out of shape (`little` / `out` / ""), peak wear %, shown grade (#28: the reader's view; null = no note)).
- FS1 (04 A4 coaching duties): teams gain `staffChart` (`duties[]` (`id`, `label`, `load`, `shareable`, `holders[]` (`id`, `name`, `role`), `rating` (effective 1-20; -1 = nobody), `coveredBy` (the duty whose holder covers it, or "")), `coaches[]` (`id`, `name`, `role`, `load`, `capacity`, `effectivenessPct`, `loadWord` Light / Full / Stretched / Overloaded, `duties[]` ids), `coaching` (the game-day record the sim's CoachingContext reads: `hcCallsOffence`, `hcCallsDefence`, `effectHc` / `effectOc` / `effectDc` 0-1, `schemeOff` / `schemeDef`, `planOff` / `planDef`, `situationalOff` / `situationalDef` (-1 = nobody), `influenceHc` / `influenceOff` / `influenceDef`, `offCaller` / `defCaller` / `headCoach` (`staffId`, `playCalling`, `consistency`, `concentration`, `clutch`, `resilience`), `hcGameManagement`, `hcPlayCalling`; staff scale 1-20)).
- #28 / #19: `jointLimits` (`partnersMax`, `daysPerPartner`, `hostMax`, `maxTravelTier`); teams gain `reports` (`duty` (offence / defence → `holders[]` (`id`, `name`, `role`, `load`, `capacity`, `effectivenessPct`), `covering`, `reader`, `judging` 1-20, `evaluator`), `week` (the latest notes' week; 0 = camp), `notes[]` (`player`, `grade` (shown), `meter` 1-4, `participation`, `note`, `news[]`, `notable`), `evaluations` (player → `kind` (camp / bye / season_end / request), `date`, `verdict`, `letters` (athleticism / technique / mental / potential), `strengths[]`, `weaknesses[]`, `roleFit`, `outlook`, `comparison`)) and `joint[]` (`partner`, `host`, `campDays` (1 = camp opening), `scuffles`, `brawls`, `injuries`, `scouted`).

### `franchise-health.json` (MG26)
`traitDefs[]` (`id`, `label`), `facilityTypes` (type → `label`, `effect`), `teams{id}`: `reports[]` (`season`, `week`, `bent`, `fined`, `lines` [[playerId, bodyPart, truth, reported, Wed, Thu, Fri, type, tier, call]] (participation: Full / Limited / DNP; #33: injury type id, tier Minor / Moderate / Serious / Severe / Major, the playing-hurt call play / limited / sit or "")), `players[]` (`playerColumns`: id, gamesOut, bodyPart, severity, rangeLo, rangeHi, playingThrough, wear %, band centre, band half-width, overall, prevOverall, injuryType (label), tier, hurtLimited, hurtWish (wants_to_play / would_rather_sit / "")), `hurtPolicy` (team → default / never_moderate / must_win / always_sit), `coaches[]` (`id`, `name`, `role`, `traits`), `facilities` (type → `level`, `condition` %, `building`, `ready`, `spentM`).

### `franchise-locker.json` (MG27; MG28 adds the locker room)
`levels[]` (`id`, `label`, `min` score, `rating` change), `reasonLabels` (kind → label), `teams{id}`: `moraleStrength`, `players[]` (`playerColumns`: id, level (truth), score, coachLevel (from the coaches' estimates), ratingDelta, loaf %, reasons [[kind, sign, coachEstimate, trueSize, date, cause]]).
- MG28: `franchise-locker.json` teams gain `room`: `tiers` (player → leader / highly / influential / other), `groups[]` (`leader`, `members`), `loners`, `captains`, `chemistry`, `buyIn`, `atmosphere`, `duo` (`qb`, `wr`, `seasons`), `olGames`, `bonded`, `tradeRequests`, `chemistryStrength`.

### `franchise-club.json` (MG29)
`identityDefs[]` (`id`, `label`), `teams{id}`: `approval` (owner / staff / players / fans / media → `label`, `trend`, `value`), `identity` (id → intensity 0–100), `identityLabel`, `identityStrength` (emerging / established / defining), `campTone`, `incidentsThisSeason`, `discipline[]` ([date, kind, playerId, detail], last 60), `exitInterviews[]` ([date, playerId, said], last 40); `rivalries[]` ([teamA, teamB, intensity]).

### `franchise-story.json` (MG30)
`events[]` (`eventColumns`: date, team, kind, major, cause, people, card, choice), `eventLabels`, `pressConferences[]` (`date`, `team`, `moment`, `tone`, `player`, `opponent`, `questions`), `news[]` ([date, team, kind, playerId, headline, tier, why] (`newsColumns`), last 400; AV8 (#10 §4): `tier` headline | feed, judged on public profile, never ratings; `why` the move's public line; kind `rollup` is one line for a day's small moves), `rumours[]` ([date, team, otherTeam, playerId, kind, word, text] (`rumourColumns`), last 200; #10 §6: `word` the likelihood word), `powerRankings[]` (`season`, `week`, `rows` [rank, previous, team, blurb] (`powerRankingColumns`); #10 §7, this season), `recaps[]` (`season`, `week`, `lines`; this and last season), `cast` (player ids), `settings` (personality, pacing, ...).

### `franchise-owner.json` (MG31)
`scaleLabels` (scale → [low label, high label]), `teams{id}`: `scales` (truth, 1–20), `seen` (the GM's fogged read), `seasonsKnown`, `standing` (0–100), `standingLabel`, `trend` (up / down / steady), `goals[]` (`tier` primary / secondary / stretch / condition, `label`, `met` 1 / 0 / -1 open), `vision` (`id` and `kind` from owner.json `visions`, `label`, `mode` any / count / every / average / end, `deadline` season, `met`, `progress` (seasons passed, or counted), `need` (count mode), `since` season), `gmSeasons`, `talksThisSeason`, `log[]` ([date, kind, detail]: reviews, meetings, talks, firings); `firings[]` ([season, date, team, role, reason]).

- FS10 (#25, #36): `franchise-soak.json` gains `fogReports` (season → `draft` (draft day: `classSize`, `teams` → `deep` / `fundamental` / `light` / `floor` / `interviews` / `visits`, `r1` and `day3` mean [football, character, medical] %, `strongNotesFoundPct`, `wrongNotesPct`), `week4` / `week9` / `seasonEnd` (own players with a season+ on the team by accrued seasons 0-3+: `exactPct[]`, `halfWidth[]`; `rookieHalfWidth`), `reopen` (camp opening: `changedBy3`, `meanError`, `narrowestPotential`)); checks in the `fog` group. Answers (Rob 2026-11-20): `seasonEnd` also carries `gmAggressive` (team → the GM's aggressive scale that season); each season can carry `likelihoodPred` (week 9: `market` [[player, team, chance]] for every expiring player read by the next team, `declare` [[player, chance]] for the underclassmen), `marketOutcome` [[chance, 1 = reached free agency]] (written at the next league year) and `declareOutcome` [[chance, 1 = declared]] (at the declare deadline); each season snapshot's `progression` gains `earlyCliffCases[]` (`id`, `path` retired | dropped, `age`, `peak`, `overall`, `status`, `group`, and for retirements `injuryGames`, `season`). FS9 (#24): `franchise-business.json` teams gain `fansWord` and `homeFieldWord` (ladder C words for fan confidence and the stadium's atmosphere, shown as "Fans" and "Home-field advantage").

### `franchise-business.json` (MG32)
`layer` (off / delegate / full; "light" before Topic 9 7a), `areas` (id → `label`, `min`, `max` in 2027 $M), `capBySeason[]` ([season, $M]), `teams{id}`: `priority`, `levers` (`ticketPrice`: the last regular-season game's price × the market reference, `seasonPrice`: the price set before the season, `concessionPrice`, `merchPrice`, `suiteShare`), `totalBudget`, `ownerShare` (%), `budget` (area → $M), `fanBaseK`, `mix` (fan type → %), `satisfaction` (fan type → 0–100), `confidence`, `atmosphere`, `capacity`, `books` and `history[]` (`season`, `tickets`, `suites`, `concessions`, `merch`, `tv`, `playoffs`, `revenue`, `playerCash`, `operations`, `result`, `fill` %, `confidence`, `atmosphere`), `gates[]` ([date, opponent, playoff, price, attendance, capacity, gate $M, atmosphere]), `curve[]` ([price, fill %, gate $M]), `staff[]` (`role`, `id`, `name`, `fit`, `trait` {`label`, `strength`, `drawback`}).
