# Commentary lines (#110)

The booth's rules and lines. Design: `docs/design/proposals/110-play-events-and-calls.md` (part C). Engine:
`commentary/` (`rules.h` picks a line, `booth.cpp` builds the facts and tokens). Every `*.json` here is loaded in
name order; `footballcall_tests` loads them all and fails on any problem (unknown fact, unknown token, a token the
rule can't guarantee, a duplicate id).

## A rule

```json
{ "id": "pass.complete.deep",          // unique
  "event": "PlayCall",                  // when it can speak (below)
  "speaker": "pbp",                     // pbp (play-by-play) or analyst
  "when": { "completed": 1,             // conditions: a number (exact), true/false, [lo, hi], {"min": x} / {"max": x}
            "air_yards": {"min": 20} },
  "lines": ["{qb} lets it fly... caught, {catcher}!", "..."],
  "chance": 100,          // % it speaks when it wins (below 100: sometimes silence)   [optional]
  "once_per_game": false, // [optional]
  "max_per_game": 0,      // 0 = no cap                                                  [optional]
  "topic": "rookie",      // a topic rests `cooldown` snaps after any rule on it speaks  [optional]
  "cooldown": 0,          //                                                             [optional]
  "priority": 0,          // added to the score (use sparingly)                         [optional]
  "set": {"said_x": [1, 10]}, // memory: value, and snaps it lasts (0 or a bare value: the rest of the game)
  "then": "Follow"        // a follow-up event, looked up when this line ends (often the other speaker)
}
```

**How a line is chosen:** of the rules for the event whose conditions all hold, the one with the most conditions
wins (plus `priority`); ties go to the least recently used, then a seeded roll. Its variants play in a shuffled
order, each once before any repeats. A fact nobody set counts as 0. **Write general rules, then exceptions**: a
plain `completed: 1` rule, then `completed: 1, down: 3`, then `completed: 1, down: 3, first_down: 1` ...

**Silence is fine**: no rule fitting the analyst's slot means he says nothing. Analyst rules should be specific.

**Topic `angle:<name>`** marks a line as using an angle; it is then spent for this snap.

## Writing rules (Rob 2026-11-29)
- **Play-by-play**: clipped present tense, name first, result-led ("Okafor, up the middle, about three."). Live
  calls in beats with "...". **Analyst**: full sentences with a cause.
- **Yardage is spotted** (`{gain}`: "about seven", "nearly forty"); near the line to gain use `{hedge}` ("about a
  yard, maybe two") with `near_line: 1`. Field goal distances are exact (`{distance}`).
- Never claim more than the conditions guarantee. Never a rating, potential, personality or hidden trait.
- Left / right are the offense's. Short sentences (a line can be cut at a sentence end). At most about 40 words.
- No real broadcasters' catchphrases or phrasing; no NFL names.

## Events and their facts

**Snap events** - `PreSnap` (set-up, before the snap), `PlayCall` (the live call), `Result` (after the whistle),
`Flag` (a flag on the snap), `Analyst`, `Angle` (a storyline), `Follow` (follow-ups). Facts:

| Fact | Meaning |
|---|---|
| quarter, clock | 1-4 (5 overtime); seconds left in the quarter |
| down, distance, yardline, to_goal | before the snap; yardline from the offense's own goal (1-99) |
| red_zone, goal_to_go, two_minute, hurry, late_close, blowout, early, overtime, playoff | 0/1 |
| margin, wp | the offense's lead before the snap; its win probability (0-1) |
| going_for_it, home_offense | 4th down and not kicking; the home team has it |
| kind_pass, kind_run, kind_scramble, kind_sack | what the snap was |
| thrown, has_target, completed, incomplete, intercepted, sacked, dropped, throwaway, contested, tipped | pass result |
| has_breakup, has_coverer, has_carrier, has_tackler | who's known (needed for the person tokens) |
| pressured, blitz, rushers, man, coverage, shell, play_action, under_center, screen | the look (coverage: 0 Cover 1, 1 Cover 2, 2 Cover 3, 3 Cover 3 match, 4 Tampa 2, 5 quarters, 6 two-read, 7 two-man, 8 Cover 0, 9 fire zone, 10 Cover 6; shell 0 none deep, 1 single-high, 2 two-high) |
| air_yards, yac, gain | yards (exact; say them through the spotted tokens) |
| first_down, short_of_line, near_line | made the line to gain; yards short of it; within a yard of it either way (use `{hedge}`) |
| td, turnover, fumble, fumble_lost, safety, out_of_bounds, slid | |
| route, has_route, route_depth, quick, throw_type, throw_reason | route: 0 go, 1 slant, 2 out, 3 dig, 4 post, 5 corner, 6 curl, 7 hitch, 8 flat, 9 seam, 10 drag, 11 shallow, 12 deep dig, 13 option, 14 stick-nod, 15 bubble, 16 stalk, 17 screen, 18 swing; depth 0 short, 1 medium, 2 deep; throw_type 0 bullet, 1 touch, 2 lob; throw_reason 1 read, 2 hot, 3 pressure, 4 clock, 5 checkdown |
| zone, side | where it was caught or came down: zone 0 between the hashes, 1 hash to numbers, 2 outside the numbers; side 1 left, -1 right, 0 middle |
| big_play | 20+ passing or scrambling, 10+ on a designed run |
| missed, broken, moves, move_won | missed tackles; grips he tore out of; his moves and how many won |
| run, sneak, qb_keep, bounced, stuffed, before_contact, after_contact | runs |
| read_step, blind, disguised, unblocked, picks, busted, stuff_cause, pressure_source, sep_catch, caught_by_other | the why (stuff_cause 1 penetration playside, 2 backside, 3 unblocked, 4 edge spill, 5 linebacker fill, 6 the back's error; pressure_source 1 line win, 2 unblocked blitz, 3 blitz beat the pickup; sep_catch yards, -1 none) |
| foul, foul_on_offense, foul_accepted | foul: 1 false start, 2 offside, 3 offensive holding, 4 defensive holding, 5 illegal contact, 6 defensive PI, 7 offensive PI |
| excite | 1 calm, 2 lively, 3 big, 4 huge |
| wp_after, wp_swing, wp_swing_abs, lead_change, lead_taken, tied_now, margin_after, points, possession_change, next_down, next_distance | after the play (the offense's view) |
| angle_top, angle_lead_change, angle_tied, angle_comeback, angle_big_swing, angle_big_day, angle_qb_hot, angle_qb_cold, angle_drops, angle_stuffed, angle_sacks_allowed, angle_drive, angle_turnover_points, angle_three_out | storylines live this snap (their priority, 0 none) |

Tokens: `{off} {def} {off_city} {def_city} {qb} {carrier} {catcher} {target} {tackler} {sacker} {interceptor}
{breaker} {coverer} {misser} {gain} {hedge} {air} {route} {zone} {side} {spot} {spot_end} {down_distance}
{next_down_distance} {play} {coverage} {move} {lead_score} {leader} {trailer} {clock} {quarter} {pbp} {analyst}
{foul_words} {flagged} {star} {star_line} {hot_streak} {cold_streak} {drive_plays} {drive_yards} {drive_time}
{sacks_count} {angle_team} {angle_other}`. People are named in full the first time, by surname after.

Tokens that need a condition (the rule must require it): catcher `completed: 1` · carrier `has_carrier: 1` · target,
air, zone `has_target: 1` · route `has_route: 1` · tackler `has_tackler: 1` · sacker `sacked: 1` · interceptor
`intercepted: 1` · breaker `has_breakup: 1` · coverer `has_coverer: 1` · misser `missed: {min: 1}` · hedge
`near_line: 1` · move `moves: {min: 1}` · leader, trailer `tied_now: 0` · foul_words, flagged `foul: {min: 1}` ·
star, star_line `angle_big_day: {min: 1}` · hot_streak `angle_qb_hot` · cold_streak `angle_qb_cold` · drive_*
`angle_drive` · sacks_count `angle_sacks_allowed` · angle_team, angle_other `angle_top: {min: 1}`.

**Kick events** - `Kickoff`, `Onside`, `Punt`, `FieldGoal`, `ExtraPoint`, `TwoPoint`, `Fake`, `Kneel`, `Penalty`
(a pre-snap flag), `KickFollow`. Facts: quarter, clock, margin, wp, two_minute, late_close, blowout, early, playoff,
overtime, kick_result, touchback, fair_catch, returned, return_td, kick_out, downed, muffed, blocked, made, short,
kick_distance, net, inside20, return_yards, big_return, first_down, td, turnover, points, tied_now, lead_change,
lead_taken, foul, foul_on_offense, kind_kickoff, kind_punt, kind_fg, kind_xp, kind_two, kind_onside, angle_top, angle_drive,
angle_three_out. Tokens: `{kicking} {receiving} {kicker}
{returner} {distance} {ret} {spot_next} {next_down_distance} {lead_score} {leader} {trailer} {foul_words} {flagged}
{pbp} {analyst} {angle_team} {angle_other} {drive_plays} {drive_yards} {drive_time}` (returner and ret need
`returned: 1`).

**Segments** - `GameOpen`, `QuarterEnd`, `Halftime`, `TwoMinute`, `GameEnd`, `SegmentFollow`. Facts: quarter,
tied_now, margin_abs, playoff, overtime, late_close, blowout, points_total, has_pass_leader, has_rush_leader,
has_rec_leader. Tokens: `{home} {away} {home_city} {away_city} {pbp} {analyst} {leader} {trailer} {lead_score}
{quarter} {pass_leader} {pass_line} {rush_leader} {rush_line} {rec_leader} {rec_line} {key_play}`.

## People (management's background; #110 C3/C8)
In a managed game (management fills `BoothInfo::background`; tuning games have none) each person on a snap carries
his public background, per role (`qb`, `carrier`, `catcher`, `target`, `tackler`, `sacker`, `interceptor`):
facts `<role>_known` (1 when there is any), `<role>_rookie`, `_years_pro`, `_draft_round` (0 undrafted),
`_pro_bowls`, `_contract_year`, `_revenge` (he played for the other team in the last three seasons), `_career_td`,
`_career_pass_td` (before this game; -1 unknown), `_rep_deep_thrower`, `_rep_scrambler`, `_rep_ball_hawk` (his
reputation from visible play, #74 style stats); tokens `{<role>_college}`, `{<role>_hometown}`, `{<role>_draft_words}`
("a third-round pick", "undrafted"), each needing `<role>_known: 1`. Never a rating, potential or hidden trait.

Storylines from them (event `Angle`): `angle_rookie_first` (a rookie's first career touchdown; once a season),
`angle_revenge` (a big play against his old team; once a game), `angle_contract_year` (a big play in his contract
year; once a season), `angle_reputation` with `rep_kind` 1 deep thrower / 2 scrambler / 3 ball hawk (once a game),
`angle_background` (his first notable play: `{background_line}`, "a third-round pick out of Ohio Central"; once a
season). Each angle has tokens `{<angle>_player}`, `{<angle>_team}` and `{<angle>_other}` (for revenge, `_other` is
his old team). "Once a season" is the season memory management keeps (`World::boothSaid`).

## Memory facts
Rules may test and `set` any `said_*` or `mem_*` fact (0 until set).

## Editing in a spreadsheet
`py tools/commentary/lines_csv.py export` writes `data/commentary/lines.csv` (one row a line); edit it in Excel and
`py tools/commentary/lines_csv.py import` writes the JSON back.
