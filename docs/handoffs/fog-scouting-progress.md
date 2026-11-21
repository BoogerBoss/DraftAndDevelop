# Fog and scouting rebuild, plus coaching duties — progress

Brief: `docs/handoffs/fog-scouting-implementation.md` (design session, 2026-11-20). Branch `mgmt/fog-scouting` from
main 516d1a5. Sources: #25 exact ratings, #36 scouting reveals, #24 wording standard, #28 practice-report duty,
sim-integration-notes §3.7 / rulebook §28. Inferences: `fog-scouting-inferences.md` (F1, F2…). A commit closes each
milestone on this branch; nothing is pushed or merged.

## Summary (2026-11-20, late: the cap check)
Rob asked whether rollover really carries forever. It does (CBA Art. 13); the 3-year rule is the cash floor. Built:
- cash-floor blocks now repeat every 4 years (the code had stopped at 2031), and the 95 % league floor is settled;
- the AI budgets re-signings and extensions against the cap plus its carryover;
- room-rich teams extend early and front-load.

Results: 10 seasons 94.3 % cap use (was 90.7), 20 seasons 82.3 % (was 78); 238 of 238 tests pass. The rest of the
20-season drift needs market prices to follow the money available (F72; with #9's AV4).

## Summary (2026-11-20, evening: Rob's answers built)
Rob's five answers (`fog-scouting-answers.md`, main 9d966a5) are built on this branch:
- scouts funded by the scouting budget (up to 6 + 2 plus the director);
- the AI's read at its GM's risk quantile (cautious 10th · balanced 15th · aggressive 22nd), replacing the flat discount;
- the director's editable standing scouting plan, with your own jobs first;
- calling plays as one duty per side for any coach, with your pick kept;
- likelihood words (risk of leaving, reaching the market, will he declare) in the export, the Free agency tab and the Scouting tab.

The watch items:
- early cliffs fixed: 5 per 10 seasons (was 19), by young starters retiring less;
- week-1 cap use fixed for 10 seasons: 90.7 % (was 84), by front-loading after the cut-down too and room-driven FA bids;
- a roster bug fixed: cap-room releases now respect group minimums.

Results:
- 10 seasons: 0 FAIL, 21 watch.
- 20 seasons: 0 FAIL, 22 watch (cap use still drifts to 78 %).
- 236 of 236 tests pass.

Details: the "Answers built" section of `fog-scouting-review.md`; choices F58–F68.

## Summary (2026-11-20, end of the overnight run)
FS0–FS10 are built and committed on `mgmt/fog-scouting` (8 commits; nothing pushed or merged). Coaching duties fill a per-team
record in the sim's CoachingContext shape; every team stores three %s per player; own players carry #25's seasonal bands;
scouting runs on jobs and queues with #36's sources and unlocks; AI teams decide from their own beliefs (discounting what they
haven't seen); #24's ladders drive the words. 10 seasons: 0 FAIL, 21 watch, no violations; 20 seasons: 0 FAIL, 26 watch; every
fog check in range. 229/229 tests. Review: `fog-scouting-review.md`.

## Status by milestone

| Milestone | What | Status |
|---|---|---|
| FS0 | Gap check | Done (below) |
| FS1 | Coaching duties and the per-team coaching record | Done: `duties.h` (every 04 A4 duty, loads, sharing, stretch, AI layout, who calls each side), `coaching_record` in the sim's CoachingContext shape, staff chart on the Practice tab; 10 seasons 0 FAIL, 0 violations |
| FS2 | Knowledge layer: three track % per team per player; seasonal band data; migration | Done: `knowledge.h` (`World::know`, public floors by player type, gains on top, joins with your physical and the arrival band, league-year falls, `migrate_knowledge`); fog.json `seasonalBands` and `tracks` replace the old % fields; `assess` reads three tracks; potential bands use #25's yearly step and S-curve margin; 10 seasons 0 FAIL, 0 violations |
| FS3 | Own players' bands (#25) | Done: opening table 10 / 6 / 6 / 4 with floors 3 / 2 / 1 / exact, one step after a season with you, new arrivals from your read + 2, shrink 0.2, offseason programme weeks at 0.5, serious injuries reopen their ratings to ±3, own %s rising through the year, potential never exact (floor 4 for own year-4+); an 8-year veteran with average staff is exact about week 3; 10 seasons 0 FAIL, 0 violations |
| FS4 | Other teams' players and prospects: scouting margin, public floors, league-year falls | Done (rules built in FS2-FS3; FS4 adds their tests): others never exact (floor ±2, 3 blocks at best), the S-curve margin, public floors, falls, joins from your read |
| FS5 | Three tracks and unlocks (#36 §1–2) | Done with FS6-FS7 (one commit: the code shares one module): notes on their track from their %, a weekly chance roll, one wrong-note roll each (~3 % of shown notes wrong), 100 % finds everything, medical capped at 90 without your physical |
| FS6 | Sources and gains (#36 §3) | Done: focus splits, access factors, all-star week, combine medicals and 45 interviews, pro days, 30 visits, games against him, free-agent talks, joint practices, own-player gains |
| FS7 | Scouting jobs (#36 §3b) | Done: `scoutjobs.h` (players, lists, rosters with team knowledge, filter searches, regions, parts of the draft, hidden gems; scout options and Auto-assign; queues; weekly report; overload; recommended searches); AI college and pro scouting; the Scouting tab in the viewer; 10 seasons 0 FAIL, 0 violations |
| FS8 | AI teams read their own fogged knowledge | Done: `believed` (own players at their band centre, others at the truth plus the report's error by %, fixed for the league year); `World::value` and trade values read it, with a discount for uncertain reads (the winner's curse); AI scouting uses the same jobs and caps; the class-year bug in scouting fixed |
| FS9 | Wording (#24) | Done: `data/display/ladders.json` + `label_for`; owner standing and approval read it; owner goals in words; scout grades as letters; letters for everyone not on your team and potential as a letter range; Fans and Home-field advantage; the 02 D1 trend words gone. 10 seasons: 0 violations, 2 FAIL (coverage breadth, tuned in FS10) |
| FS10 | Soaks and tuning | Done: 23 fog checks (#25, #36) in the soak; tuned (F50–F57). 10 seasons 0 FAIL / 21 watch, 20 seasons 0 FAIL / 26 watch, every fog check in range |

## FS0: gap list (code on main 516d1a5 against the sources)

**Knowledge layer.** There is no stored knowledge layer. `build_team_knowledge` (scouting.cpp) rebuilds a team's view
on demand from a season's worth of `make_assignments` (weeks per scout per player, rolled once a year) and `assess`
(fog.cpp) turns one % into everything. Used only for the director's draft boards (draft.cpp `build_boards`, no
per-rating detail) and the static export (export.cpp). The franchise viewer reads `assess` at a fixed 60 % with an
average scout (franchise_export.cpp) and own-player bands from `season_band`. Gap: three stored %s per team per player
(#36 build notes), weekly gains, no rebuild from assignments.

**fog.json.** One % for everything: `prospectBase` (combine 10 + director 3 + prestige), `proBase` (4 a year pro, max
36), `ownPlayers` (veteran 100, new 70, exact at 95), `weeklyCoverage` (4 + 0.35 × Organisation), `personalityGuessAtPct`
50, notes at % × (0.5 + skill ÷ 40), 3 % false notes, reveal share = % × 1.35, `trend` (02 D1 words). Gap: `seasonalBands`
and `tracks` blocks; drop the old pct fields and the trend words (#24 build notes).

**Own players (#25 §2).** Today (reports.cpp `band_open_width` / `band_narrowing`, health.json `seasonBands`): one
half-width on his overall, opening 10 / 6 / 4 by years pro (rookie / 1–4 / 5+), −0.5 per season with the team, +2 when
new; narrows 0.3 × accuracy × film × Evaluator × exposure a week (in-season Friday stops and camp weeks only); reopens at
the league year; no floor (anyone can reach exact). Separately `assess` makes an own player exact at 95 % (one year with
the team) and his potential estimate exact. Gaps: per-rating half-widths, the 10 / 6 / 6 / 4 opening table with floors
3 / 2 / 1 / 0, the new-team rule (wider of table and the scouted band, +2), one −1 step after a full season, shrink
0.2, offseason programme weeks at 0.5, serious injury reopens affected ratings to ±3, drop the exact path.

**Potential (#25 §3b, §4).** Today: minimum width from an age table (≤ 23: 24, ≤ 25: 14, else 6) − 3 per accrued season,
× projection difficulty (0.75–1.25) for prospects, plus `potentialBandBase` 60 × (1 − %) + 4. Error floor 6 and offset
are built. Gaps: the yearly step (start 18 / 24 / 30 by difficulty, −4 / −5 / −6 a league year, floor 6, own year 4+
floor 4), the S-curve margin 16 × (1 − S(p)), 0 % = "?", +6 while an injury that can cost potential is unhealed.

**Others' players (#25 §3, #36 §4).** Today: pros 4 % a year pro (max 36) + pro-scout weeks; never exact; no fall at the
league year; band floor 1.5. Gaps: public floors by player type per track, own scouting on top, league-year falls
(football −25, character −10, medical −25), floor ±2, a joining player starts from your %.

**Tracks and unlocks (#36 §1–2).** One % reveals everything at fixed shares. Gaps: football / character / medical,
unlock ladders in data with the weekly chance roll, false notes, the 100 % payoffs and marks, medical capped at 90 %
without your physical, "Projection" for the scout's potential judging (staff.json label "Potential").

**Sources (#36 §3).** Built: scout weeks (yearly assignments), joint-practice scouting (`jointScouted`), the combine as
a flat 10. Missing: focus split, access factors, interviews (45), visits (30), combine medicals, all-star week, pro days,
games against him, TV, free-agent talks, physicals, own-player gains, staff who worked with him.

**Scouting jobs (#36 §3b).** Today: `make_assignments` gives each scout a weighted random list of players for the year.
Missing: job types (players, lists, rosters with team knowledge, filter searches, regions, parts of the draft, hidden
gems), queues per scout, weekly results, overload, staff-recommended searches.

**Staff.** Team staff: head coach, OC, DC, ST coordinator, 2 position coaches (offence, defence), S&C, GM, director of
player personnel, 2 college scouts, 1 pro scout, doctor, trainer, business staff. No QC coaches. #36 §3c assumes about 8
college scouts; 00 says 3 college + 3 pro (to tune).

**Coaching duties (04 A4, §3.7).** Built: the practice-reports duty only (`reportDuty` per side, capacity 10 ± 0.2 ×
(Organisation − 10), load = an implied load by role + the report duties, effectiveness = capacity ÷ load; AI layout moves
a stretched side to a position coach). Missing: the other duties (HC base, calling plays ×2, game plan ×2, situational
×2, practice ×2, special teams, film, scout team, position groups, S&C), sharing rules for each, who calls each side's
plays, the per-team coaching record the sim reads (`CoachingContext`). Staff have no resilience mind trait (the sim's
coaches read one).

**AI reads the truth.** `World::value` (every cut, signing, waiver claim, re-sign and depth decision goes through it),
trade values and depth charts read true overall and potential. Draft boards already read fogged knowledge.

**Wording (#24).** Labels scattered: owner.json standing labels, culture.json approval labels, staff.json `scoutGrades`,
fog.json `roleVerdicts` / `letterScale` / `trend`, room.json atmosphere, draft.json levels. Owner goal texts show numbers
("player approval 58+"). Fan confidence and fans approval are separate numbers. No likelihood words; interest has no
"None". No `ladders.json` or `label_for`.

## Plan
FS1 builds the duty table on the reports duty code (generalised), FS2 adds `knowledge.h/.cpp` (a stored layer in
`World`), FS3–FS4 move the band maths there, FS5–FS7 replace `make_assignments` with jobs and weekly gains, FS8 routes
`World::value` and trade values through beliefs, FS9 adds `data/display/ladders.json`, FS10 tunes against the targets.
