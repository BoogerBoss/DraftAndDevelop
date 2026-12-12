# Commentary lines (#110)

The booth's rules and lines. Design: `docs/design/proposals/110-play-events-and-calls.md` (part C). Engine:
`commentary/` (`rules.h` picks a line, `booth.cpp` builds the facts and tokens). Every `*.json` here is loaded in
name order; `footballcall_tests` loads them all and fails on any problem (unknown fact, unknown token, a token the
rule can't guarantee, a duplicate id).

## A rule

```json
{ "id": "pass.complete.deep",          // unique
  "event": "PlayCall",                  // when it can speak (below)
  "speaker": "pbp",                     // pbp (play-by-play), analyst or referee
  "when": { "completed": 1,             // conditions: a number (exact), true/false, [lo, hi], {"min": x} / {"max": x}
            "air_yards": {"min": 20} },
  "lines": ["{qb} lets it fly... caught, {catcher}!", "..."],
  "chance": 100,          // % it speaks when it wins (below 100: sometimes silence)   [optional]
  "once_per_game": false, // [optional]
  "max_per_game": 0,      // 0 = no cap                                                  [optional]
  "topic": "rookie",      // a topic rests `cooldown` snaps after any rule on it speaks  [optional]
  "rests": ["streak_won"], // more topics the line covers: they rest from its snap, but don't hold it back  [optional]
  "cooldown": 0,          //                                                             [optional]
  "priority": 0,          // added to the score (use sparingly)                         [optional]
  "set": {"said_x": [1, 10]}, // memory: value, and snaps it lasts (0 or a bare value: the rest of the game)
  "then": "Follow",       // a follow-up event, looked up when this line ends (often the other speaker)
  "says": ["turnovers"],  // the line link: subjects this line leaves on the table                 [optional]
  "after": {"turnovers": ["..."]}, // variants that pick a subject up, said instead of `lines` [optional]
  "fit": {"team_week": {"ideal": 17, "span": 10}}, // a story's ideal state: ranks rules tied on score [optional]
  "survives_snap": false, // an optional line the 3D ticker still shows after the next snap   [optional]
  "dormant": "never fires: ... Wakes with ..." // a rule kept although nothing produces its moment yet [optional]
}
```

**Fit** (booth plan 6a, after SCoReS). `fit` gives a rule's ideal state, one fact at a time: a number (span 8) or
`{"ideal": x, "span": s}`. Each fact's closeness is 1 - |value - ideal| / span (at least 0); the rule's fit is the mean.
Fit only ranks rules tied on score, and only when one of them has a fit; a rule without one counts 0.5. A winner on an
optional event whose fit is below 0.25 stays quiet (6b). The decision log shows each candidate's fit (`[id, score,
fit]`). In use: `story.season.race` (fits better the later the week), `ranks.scoring` and `ranks.power` (the better
the rank, the better the fit).

**Dormant rules** (booth plan 2, Rob 2026-12-11). A rule whose moment the sim or management never produces yet is
kept, with `dormant` saying why it never fires and what would wake it (the AI throwing a lob, the sim recording contact
on catches, a head coach being replaced). The loader ignores the field; `tools/commentary/coverage.py` reports such a
rule as dormant instead of dead, so the dead list stays the rules that need a look.

**Stale lines in 3D** (booth plan 7). The 3D ticker queues lines to their moments; when the next snap starts, an
optional line still waiting (`optional_line`: the analyst, angles, stories, notes, tallies, momentum, sifted
stories) is dropped unless its rule has `survives_snap`, so a line about one play never starts after the next
snap. A dropped story that names one of the two teams comes back at the next set-up with time to talk (not a hurry-up,
the two-minute drill or fourth down), within 6 snaps: event `Resume` (facts `quarter`, `clock`, `margin`,
`late_close`, `blowout`, `cut_pbp`: the play-by-play man was telling it; token `{cut_line}`: the story as it was
written), told by the same speaker. Headless games never cut a line, so nothing here changes them.

**The line link** (voice bible, 2026-12-04: a line answers the line before it). A rule's `says` names the subjects
its line leaves on the table. The next line on the same snap sees each as the fact `after_<subject>` = 1. A rule with
`after` variants for one of those subjects scores one more than its equals, and says one of those variants (each
picks the subject up by naming it). If the line before was cut, or a play has happened since, the plain `lines`
play, so a rule still stands on its own. A rule may also require a link in `when` (`"after_stadium": 0` steps a rule
aside when the welcome already named the stadium). Subjects so far: `stadium` (the welcome named it), `records`
(the records and what they mean), `missing` (a starter out, or his replacement), and the head coach's interview:
`run_game`, `passing`, `pass_rush`, `losing_streak`, `winning_streak`, `new_coach`. `tune --booth-why` shows
"picks up X" on a linked line. The spreadsheet export keeps `says` / `after` in its settings column; edit them in
the JSON.

**The same snap** (`snap_<subject>`): every `says` subject of a line said earlier on this snap, not only the line just before. Harmon's box reads (`read.box8`, `read.third.short`) say `box_read`; after the play `cb.read.box.*` call back to them (`snap_box_read: 1`).

**Setups and payoffs** (voice bible: pay off what was set up). A rule's `"setup": {"kind": K, "who": TOKEN}` opens a
setup when its line is said, about the man or team that token names. The booth then watches every play: `tested` (a
replacement the other side will go after: payoff facts `payoff_tested` = his plays so far when he makes a stop, a
sack, a pick or a breakup; `payoff_beaten` when he gives up a catch of 10+ yards), `hurt` (a man on the injury
report: `payoff_hurt` on a run of 10+), `crowd` (the home crowd: `payoff_crowd` on the visitors' false start). The
token `{payoff_who}` is the man's surname. A payoff rule (`77-payoffs.json`) carries `"pays": K`; a setup pays off
twice at most. Setups so far: `missing.sub*` and `injuf.sub` (tested), `ang.roster.hurt` (hurt),
`preview.so_what.worse` (crowd).

**What the call already said**: the Result event gets `call_first` (the live call gave the first down) and
`call_change` (it gave the change of possession), so the result says only the spot, or nothing.

**How a line is chosen:** of the rules for the event whose conditions all hold, the one with the most conditions
wins (plus `priority`); ties go to the least recently used, then a seeded roll. Its variants play in a shuffled
order, each once before any repeats. A fact nobody set counts as 0. **Write general rules, then exceptions**: a
plain `completed: 1` rule, then `completed: 1, down: 3`, then `completed: 1, down: 3, first_down: 1` ...

**Silence is fine**: no rule fitting the analyst's slot means he says nothing. Analyst rules should be specific.

**Topic `angle:<name>`** marks a line as using an angle; it is then spent for this snap.

## Writing rules (Rob 2026-11-29)
- **Sound like people** (Rob 2026-12-02: the open was "inhuman"). Full, warm sentences that carry their meaning
  ("so you know the Founders have had this date circled"), each one making sense on its own. Teams take "the": "the
  Freedom are", "If I'm the Founders" - except where crews drop it: "Touchdown Freedom", "First down Freedom",
  "Timeout, Founders", "Freedom ball", a score call, or as an adjective ("a Freedom lineman"). The line checker's `the`
  check holds it.
- **The open is one segment, in order**: the welcome, the place, the headline (the records and what they mean:
  unbeaten first), the history between them, who's missing and what it changes, then `OpenHandoff` (the play-by-play
  hands to the analyst by first name, `{analyst_first}`) and his key to the game with a reason.
- **Play-by-play**: clipped present tense, name first, result-led ("Okafor, up the middle, about three."). Live
  calls in beats with "...". **Analyst**: full sentences with a cause.
- **The spot is a fact** (Rob 2026-12-01: "spot as fact"; it was "spotted, not measured"). `{gain}` is the whole
  yards once he's down: "seven yards", "a yard", "no gain", "a loss of three yards"; `{gain_said}` is its own sentence
  the way the crews say it: "A gain of seven." / "Picks up seven." / "A catch for seven yards." / "A loss of three." /
  "Down for a loss of eight" on a sack. Only near the line to gain is it hedged: `{hedge}` ("about five, maybe six
  yards") with `near_line: 1`. The result line gives where he went down, not the next down again (the set-up says the
  down): `{spot_down}` ("the thirty-four" when the play stayed on one side of midfield, "the Blizzard thirty-eight"
  when it crossed, "midfield"; `spot_play: 1`). Third and fourth down results still give the down, for emphasis. An
  incompletion has no result line, and after an accepted flag the flag's own line gives the new spot (`spot_play`
  is 0). The next set-up knows the spot was just said (`spot_said: 1`): a set-up rule with `{spot}` lines needs
  `spot_said: 0`, and its other lines are copied to `<id>.after_spot` with `spot_said: 1`. When the result's words gave the next down and distance ("Third and one for the Skyline"), the set-up has `dd_said: 1` and says what the down means instead (`pre.third.said.*`, `pre.fourth.go.said`, `pre.goal.said`). Returns (`{ret}`) are spotted ("just over ten yards"). Field goal distances are
  exact (`{distance}`).
- **Every line says why** (Rob 2026-12-01: "more context across the board, more why"). An opinion carries its reason
  from the facts ("I want to see which quarterback settles in first. {careless_qb} has thrown {careless_int}
  interceptions..."), a record carries its story (the streak, who they beat last, this season's and last season's
  meetings), and a line that could be said in any game ("should be a great one", "we're about ready to go") is not
  written. With no fact to give, say nothing: silence beats filler. A test keeps the analyst's first word unsaid when
  nothing is known.
- **The analyst says his football opinion straight, and only as sure as the facts** (Rob 2026-12-03, 2026-12-04;
  a factor that might matter is said as might): "The Skyline have to respect the run now", not
  "I think the Skyline have to respect the run now". "I think" is for a prediction ("I think one stop could decide
  it") or a guess at what isn't confirmed yet (who the flag is on, a spot, what the quarterback saw). A game plan
  still sounds like one: "If I'm the {dog}, I try to make it ugly early".
- **A set-up isn't robotic** (Rob 2026-12-03): "Third and four, so Halsley needs a throw past the sticks" says what
  everyone knows. Keep the thought, but tie it to this game: how they've fared on third down today ("Halsley needs
  somebody past the sticks. That hasn't come easy today: oh for three"), what they're looking for ("They'll be looking
  to get to third and manageable"), what a stop would mean ("A stop here and the Founders get off to a great start").
  Or say the down plainly, or give it the crowd, the drive, the score.
- **Names** (Rob 2026-12-03): a man in the game action is his surname. Off the field (an introduction, a story, an
  injury, an interview, a coach) it's about half and half: the full name the first time the game hears of him, then
  either; never both in one line.
- **A team's own half is "their own"**: every line goes through `own_side`, so "Statesmen at the Statesmen
  twenty-four" is said "Statesmen at their own twenty-four" (when the team is named earlier in the sentence).
- **The crew say who they are at the open**: by name, inside the welcome (`voice-bible.md`, "Introductions are a
  name, not a résumé"). `{pbp_bio}` / `{analyst_bio}` still exist but the open doesn't use them; Harmon's playing days
  come out in his own lines, where they explain something.
- **`voice-bible.md` rules every line** (2026-12-04): where an older note in this README disagrees with it, the bible
  wins.
- **The league has a name**: `{league}` ("Football League of America", from `data/league/league.json`) works in every
  event; say "the {league}" where a crew would name it, "the league" for rankings ("third in the league").
- **A flag is three voices** (P9-P12, Tier 3): the play-by-play sees it and guesses who (`Flag` / `Penalty`: "Flag down,
  back at the line. Looks like it's on the {flagged} line"; no yards, no down), the referee announces it (`Referee` /
  `PenaltyRef`, speaker `referee`: `{ref_head}. {ref_call}` = "Holding, offense. Ten-yard penalty. Repeat second
  down."), the analyst judges it (`Verdict` / `PenaltyVerdict`: a repeat, the crowd noise, what it cost). A play the
  flag took away gets `FlagResult` (the down it leaves) instead of a result, and no other analyst take. The sim
  doesn't record which player, so no name or number.
- **Check every change against the broadcast phrasebook**: `py tools/commentary/lint_lines.py` (P1-P22 in
  `docs/research/broadcast-transcripts.md`). Every count stays at zero: `ithink`, `nobody`, `record`, `bare`,
  `filler`, `flag`, `nameless`, `clock` (`{clock}` already ends in "left": never "{clock} left", "{clock} to go" or
  "at {clock}"). `--game FILE` checks a called game.
- **Variety** (Rob 2026-12-03: "a variable feel and sound"): a rule heard many times a game needs many ways of
  saying it, the same thought paraphrased ("They'll be looking to get to third and manageable" / "A few yards here
  and third down gets a lot easier"). `tune --booth 40` prints the repetition: the share of lines that repeat a
  wording already said that game (target under 10%) and the most-used wording's uses a game (no more than 4);
  `--booth-rules` lists the most-heard rules, the first place to add variants. Fact `down_again`: the same down
  as the last snap (a flag), so "the first third down of the day" isn't said on a replay.
- **A long line (14+ words) is said once a game**: when a rule's long variants are used up it steps aside for the next
  rule (short lines repeat freely). Detail lines about the tackle (`call.*.down.*`) are capped at two a game.
- **No take on a play a flag wiped out**: an accepted flag on the play means no analyst line about the play.
- Never claim more than the conditions guarantee. Never a rating, potential, personality or hidden trait.
- **What the booth may know** (Rob 2026-12-03): what a real crew could. Public facts (age, seasons, teams, the draft,
  college, the box scores, the injury report). A player's style only as the film shows it (`rep_*`, from the season's
  visible style stats, never his tendency numbers). His personality only through what he says in an interview
  (`iv_voice`), never the label ("a diva", "a hothead") and never a number. Hidden traits stay hidden either way.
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
| td_result | what a touchdown and the extra point would do now, for the offense: `lead` 1 (down 1-6), `tie` 2 (down 7), `not_enough` 3 (down 8 or more), `none` 0 (not behind). On kick events too, for the kicking team |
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
| run_crossed, run_side, run_gap | a run or scramble that crossed the line: where (side 1 left, -1 right, 0 middle; gap 0 up the middle, 1 off a guard, 2 off tackle, 3 around end, 4 out wide; -1 none) |
| run_scheme, run_design_side, cutback | the designed run (scheme 1 inside zone, 2 outside zone, 3 dive, 4 power, 5 counter, 6 trap; 0 none); the side it was drawn to; 1 when he crossed on the other side |
| foul_yards, foul_first_down | an accepted flag's yards (half the distance included; 0 none or offsetting); it gave a first down |
| tied_before | the score was level before the snap |
| drive_count, drive_gained, drive_secs | the drive before this snap: plays, yards from its start, seconds (0 on its first snap) |
| off_third_att, off_third_conv | the offense's third downs today before this snap (token `{off_third}` "two of five", "oh for three") |
| fg_range_now, fg_range_if | in field-goal range (the opponent's 37 or closer) now; not yet, but a conversion gets there |
| tackle_how, has_assist | how he went down on a run or a catch: 1 wrapped up, 2 a crowd (an assist; token `{assister}`), 3 a big hit that stopped him dead, 4 dragged down by an arm tackle, 5 driven back (the spot gives him his forward progress), 6 falling forward for more; 0 none (a touchdown, out of bounds) |
| roll, roll2 | two seeded rolls for the snap, 0-99 (the same for its set-up and its play): `"roll": [0, 39]` gives a detail line 40% of the snaps and leaves the plainer lines the rest (a `chance` would leave silence) |

Tokens: `{off} {def} {off_city} {def_city} {qb} {carrier} {catcher} {target} {tackler} {sacker} {interceptor}
{breaker} {coverer} {misser} {gain} {gain_said} {hedge} {air} {route} {zone} {side} {spot} {spot_end} {down_distance}
{next_down_distance} {play} {coverage} {move} {lead_score} {leader} {trailer} {clock} {quarter} {pbp} {analyst}
{foul_words} {flagged} {star} {star_line} {hot_streak} {cold_streak} {drive_plays} {drive_yards} {drive_time}
{sacks_count} {angle_team} {angle_other} {run_side} {run_gap} {run_scheme} {foul_yards} {margin_words} {score_before}
{leader_before} {trailer_before} {drive_count} {drive_gained} {drive_clock}`. People are named by surname in the game action
(Rob 2026-12-01); off the field (story, segment, note, angle, injury, interview) the full name the first time, then
about half the time (Rob 2026-12-03); `{coach}` and `{out_name}` go half and half with their surnames too. At the open
(`GameOpen`) `{pbp}` / `{analyst}` are the crew's full names ("Quinn Marlow", "Dale Harmon"); after it, the short ones.
`{gain_size}`: a gain by size, no number ("a short gain", "a decent gain", "a nice gain", "a big gain", "a huge gain",
"no gain", "a loss"); `{throw_where}` (completions): the throw's depth and side ("deep down the left sideline",
"over the middle", "out to the right"). The line writer's (#110): `{run_gap}` "off left tackle", "up the middle"; `{run_side}` "the left";
`{run_scheme}` "power", "the counter"; `{foul_yards}` "fifteen yards"; `{margin_words}` the offense's "up four",
"down ten", "level"; `{score_before}` "fourteen to ten" (the leader first); `{drive_count}` "seven plays";
`{drive_gained}` "about forty-five yards"; `{drive_clock}` "nearly five minutes". The drive set-ups set `said_drive` for 8 snaps.

Tokens that need a condition (the rule must require it): catcher `completed: 1` · carrier `has_carrier: 1` · target,
air, zone `has_target: 1` · route `has_route: 1` · tackler `has_tackler: 1` · sacker `sacked: 1` · interceptor
`intercepted: 1` · breaker `has_breakup: 1` · coverer `has_coverer: 1` · misser `missed: {min: 1}` · hedge
`near_line: 1` · move `moves: {min: 1}` · leader, trailer `tied_now: 0` · foul_words, flagged `foul: {min: 1}` ·
star, star_line `angle_big_day: {min: 1}` (6: a hundred-yard day, two picks, three sacks ...; 7: two hundred yards rushing, `ang.huge_day`) · hot_streak `angle_qb_hot` · cold_streak `angle_qb_cold` · drive_*
`angle_drive` · sacks_count `angle_sacks_allowed` · angle_team, angle_other `angle_top: {min: 1}` · run_side, run_gap
`run_crossed: 1` · run_scheme `run_scheme: [1, 6]` · foul_yards `foul_yards: {min: 1}` · leader_before,
trailer_before `tied_before: 0` · drive_count, drive_gained, drive_clock `drive_count` / `drive_gained` /
`drive_secs: {min: 1}`. Kick events carry foul_yards, foul_first_down, tied_before, roll and roll2 too, with the same
score tokens. Lines: `22-details.json`. off_third `off_third_att: {min: 1}` · assister `has_assist: 1`.

**Say something concrete (Rob 2026-11-30).** "Both teams know what's at stake" says nothing; say what is at stake:
their third downs today, field-goal range, the score and the time, who gets the ball if they're stopped. A live call
can describe the play before the yards ("Handoff to Redfield, up the middle, wrestled to the ground by Norwell. Looks
like he picked up about five."), and a record needs its "so what" (below).

**The analyst's breakdown (research: `docs/research/broadcast-transcripts.md`).** On a real broadcast the analyst
has about half the words and explains the play from the replay in two to four sentences: the coverage, the man who
won or lost, why, and what the coach will do about it. Lines: `42-breakdowns.json` (ids `bd.*`, priority 3-5 over
the one-line `an.*` reads, topic `breakdown`). Facts:

| Fact | Meaning |
|---|---|
| sack_lane | where a sack or the pressure came from: 1 off the edge, 2 up the middle (the rusher's spot in the four-man line; 0 a blitzer or none). Token `{lane_words}` "off the edge" / "up the middle" |
| fooled, press_bail, mugged | before the snap: a disguise fooled the QB; the corners showed press and bailed; A-gap pressure shown (1 single, 2 double) |
| box, align_errors | defenders in the box at the snap; defenders lined up wrong |
| pump_bit | defenders who bit on the QB's pump fake (0 no pump) |
| ttt, blockers, chipped | time to throw (s; on a sack, time to the sack; -1 none); who blocked (the line plus anyone kept in); the back's chip landed |
| coverer_pos_group, breaker_pos_group | (managed games) the man in coverage's / the breakup man's position: 1 cornerback, 2 safety, 3 linebacker, 4 defensive lineman; tokens `{coverer_pos_words}`, `{breaker_pos_words}` (need `<role>_known: 1`). Every role has `_pos_group` and `{_pos_words}` |

Memory: `said_def_cov3` (the first cover-three breakdown in a game says what cover three is; later ones don't).

**Today's numbers (the result line).** "That's the fifth catch of the day for Wadman", "Redfield has fifty-two yards
on fourteen carries", "Halsley has hit eight different receivers today". Lines: `32-today.json` (ids `res.today.*`;
never on fourth down, where the decision is the story). The tallies hold this play; a play wiped out by a flag says
none.

| Fact | Meaning |
|---|---|
| today_catches, today_rec_yds, today_rec_cross | the catcher today; `_cross` the mark this catch passed (50, 100, 150; 0 none). Tokens `{today_catch_ord}` "fifth" (`today_catches: {min: 1}`), `{today_rec_yds_words}` "sixty-two yards" (`today_rec_yds: {min: 1}`) |
| today_rush, today_rush_yds, today_rush_cross | the carrier today (a scramble: the QB). Tokens `{today_carries}` "fourteen" (`today_rush: {min: 1}`), `{today_rush_words}` "fifty-two yards" (`today_rush_yds: {min: 1}`) |
| qb_today_comp, qb_today_att, qb_today_yds, qb_today_cross | the passer today (a pass play); `_cross` 200, 300, 400. Tokens `{qb_today_line}` "fourteen of twenty for one hundred and eighty yards" (`qb_today_att: {min: 1}`), `{qb_today_yds_words}` (`qb_today_yds: {min: 1}`) |
| qb_receivers, qb_receiver_new | different receivers he has completed a pass to today; this catch was a new one. Token `{qb_receivers_words}` (`qb_receivers: {min: 1}`) |
| tackler_today_tackles, sacker_today_sacks | tackles (with assists) and sacks today. Tokens `{tackles_words}` "six tackles", `{sacks_today_words}` "two sacks" |

**Kick events** - `Kickoff`, `Onside`, `Punt`, `FieldGoal`, `ExtraPoint`, `TwoPoint`, `Fake`, `Kneel`, `Penalty`
(a pre-snap flag), `KickFollow`. Facts: quarter, clock, margin, wp, two_minute, late_close, blowout, early, playoff,
overtime, kick_result, touchback, fair_catch, returned, return_td, kick_out, downed, muffed, blocked, made, short,
kick_distance, net, inside20, return_yards, big_return, first_down, td, turnover, points, tied_now, lead_change,
lead_taken, foul, foul_on_offense, kind_kickoff, kind_punt, kind_fg, kind_xp, kind_two, kind_onside, angle_top, angle_drive,
angle_three_out, td_result. A try (extra point or two) leaves room for the analyst's `KickFollow` (the post-score window: the
touchdown's lines no longer use up the break). Tokens: `{kicking} {receiving} {kicker}
{returner} {distance} {ret} {spot_next} {next_down_distance} {lead_score} {leader} {trailer} {foul_words} {flagged}
{pbp} {analyst} {angle_team} {angle_other} {drive_plays} {drive_yards} {drive_time}` (returner and ret need
`returned: 1`).

**Segments** - `GameOpen`, `QuarterEnd`, `Halftime`, `TwoMinute`, `GameEnd`, `SegmentFollow`. Facts: quarter,
clock (seconds left in the quarter: 900 at the open, 120 at the two-minute warning, 0 at a quarter's end and the final), tied_now, margin_abs, playoff, overtime, late_close, blowout, points_total, has_pass_leader, has_rush_leader,
has_rec_leader. At `GameEnd` / `SegmentFollow` after the final: `pass_leader_yds`, `rush_leader_yds`, `rec_leader_yds`,
`rec_leader_catches` (the leaders' numbers), `to_margin` (the winner's takeaways less its giveaways; 0 in a tie) and
`open_take` (the analyst's pregame take: `qbs` 1 and `playoff` 2 are turnovers; `streaks` 3, `gap` 4, `shootout` 5,
`defences` 6, `opener` 7; 0 none). Tokens: `{home} {away} {home_city} {away_city} {pbp} {analyst} {leader} {trailer} {lead_score}
{quarter} {pass_leader} {pass_line} {rush_leader} {rush_line} {rec_leader} {rec_line} {key_play}`.

## People (management's background; #110 C3/C8)
In a managed game (management fills `BoothInfo::background`; tuning games have none) each person on a snap carries
his public background, per role (`qb`, `carrier`, `catcher`, `target`, `tackler`, `sacker`, `interceptor`, `coverer`,
`breaker`): facts `<role>_known` (1 when there is any), `<role>_pos_group` (1 CB, 2 S, 3 LB, 4 DL; token
`{<role>_pos_words}`), `<role>_rookie`, `_years_pro`, `_draft_round` (0 undrafted),
`_pro_bowls`, `_contract_year`, `_revenge` (he played for the other team in the last three seasons), `_career_td`,
`_career_pass_td` (before this game; -1 unknown), `_rep_deep_thrower`, `_rep_scrambler`, `_rep_ball_hawk`,
`_rep_checkdown` (a QB whose throws are in the league's shortest fifth, this season and last, 120+ throws),
`_rep_bouncer` (a back in the league's top fifth for runs bounced outside, 60+ carries) (his reputation from visible
play, #74 style stats); his age and career (Rob's note 2026-12-03): `_age`, `_season_nth` (his season in the league,
this one counted), `_years_team` (his season with this team), `_one_team` (four years or more, all with this team),
`_voice` (interviews only: see below), `_height_in`, `_weight_lb` (his listed size, management's `Player::body`),
`_size_kind` (1 big / 2 small for his position: height and weight in standard deviations against the league's
rostered players at his position, averaged, +1.2 or more / -1.2 or less); tokens `{<role>_college}`, `{<role>_hometown}`, `{<role>_draft_words}`
("a third-round pick", "undrafted"), `{<role>_age_words}` ("thirty-three"), `{<role>_season_words}` ("eleventh"),
`{<role>_team_years_words}`, `{<role>_height_words}` ("six-five", "six-foot"), `{<role>_weight_words}` ("two-fifty",
"two thirty-eight", "two-oh-five"), `{<role>_size_words}` ("six-five, two-fifty"), each needing `<role>_known: 1`. Never a rating, potential or hidden trait.

Storylines from them (event `Angle`): `angle_rookie_first` (a rookie's first career touchdown; once a season),
`angle_revenge` (a big play against his old team; once a game), `angle_contract_year` (a big play in his contract
year; once a season), `angle_reputation` with `rep_kind` 1 deep thrower / 2 scrambler / 3 ball hawk / 4 check-down
passer (a throw under 5 yards in the air that converts a third down) / 5 a back who bounces it (a run bounced outside
for 10+ yards) (once a game), `angle_career` with `career_kind` 1 32 or older / 2 six seasons or more, all with this team
/ 3 a ninth season or later / 4 22 or younger, not a rookie (tokens `{career_age}`, `{career_season}`,
`{career_team_years}`; once a season, in place of the background line), `angle_size` with `size_kind` (1 big / 2 small)
and `size_side` (0 offense / 1 defense) (tokens `{size_body}` "six-five, two-fifty", `{size_height}`; once a season,
after a career line, in place of the background line; about half the background lines add his size too),
`angle_background` (his first notable play: `{background_line}`, "a third-round pick out of Ohio Central"; once a
season). Each angle has tokens `{<angle>_player}`, `{<angle>_team}` and `{<angle>_other}` (for revenge, `_other` is
his old team). "Once a season" is the season memory management keeps (`World::boothSaid`).

## Stories (away from the field; #110 C3 stories)

**Records mean something (Rob 2026-11-30: "three and one... so what?").** Team facts behind the preview
(`56-records.json`; `team_` and `other_`): `point_diff`, `diff_abs` (token `{diff_words}` "forty-one points"),
`games_over` (wins minus losses), `home_wins`, `home_losses`, `home_games` (`{home_record}`), `road_wins`,
`road_losses`, `road_games` (`{road_record}`), `close_wins`, `close_losses`, `close_games` (one-score games, 8 or
fewer; `{close_record}`), `prev_result` (the game before the last), `last_season_losses`, `last_season_games`
(`{last_season_record}`); and `rec_gap` (how many games apart the records are, + this team ahead). The preview says
the records with what they mean (the division race, the .500 line, a point margin the record hides, one-score games,
last season, home and road); a plain preview gets the analyst's "so what" (`StoryFollow`).
In a managed game management also hands the booth each team's season so far, the matchup and every player's season
line (`BoothInfo::season`, `::matchup`; tuning games have none, so they tell no stories). The booth decides when a
story fits and raises event `Story` (follow-up `StoryFollow`) with fact `story` saying which:

| `story` | when | about |
|---|---|---|
| 7 preview | before kickoff, when the matchup has nothing to say | both teams' records |
| 2 matchup | before kickoff | a rivalry, a division game, a rematch, who has won the series lately |
| 3 qb | before a team's first snap | its quarterback's season (or last season, or a rookie's debut) |
| 1 season | before a team's second drive (quarters 1-3) | its record, streak, division place, playoff seed |
| 6 meeting | a later drive start (quarters 1-3), unless the pregame told it | the last time these two met |
| 5 last week | a later drive start (quarters 1-3) | its last game |
| 4 stakes | a fourth-quarter drive start inside ten minutes | what a win would mean for the team in front |

None in a hurry-up, the two-minute drill or overtime. Lines go before the set-up (16 s before the snap).

Facts, for the story's team (`team_`) and the other (`other_`): `wins`, `losses`, `ties`, `games`, `streak` (+ won
N straight, - lost N), `last_result` (1 won, -1 lost, 0.5 tied, 0 none), `last_margin`, `last_home`, `div_rank`,
`games_back`, `seed` (if the season ended today; 0 out), `week`, `last_season_wins`, `last_season_playoff`,
`champion` (won it all last season). The matchup from the story team's side: `match_division`, `match_rival`,
`match_rivalry` (0-100), `match_meetings`, `match_wins`, `match_losses` (the last three seasons and this one),
`match_last` (they have met), `match_last_won`, `match_last_lost`, `match_last_tied`, `match_last_margin`,
`match_last_ago` (seasons ago), `match_last_playoff`, `match_streak` (+ the story team won the last N),
`match_season_meetings` (met already this season), `match_ls_meetings`, `match_ls_wins`, `match_ls_losses` (last
season's meetings from the story team's side). Also
`story_home`, `quarter`, `clock`, `margin`, `wp`, `late_close`, `blowout`, `playoff`, `overtime`, `two_minute`,
`early`, and the quarterback's background as `qb_*` (below).

Tokens: `{team} {other} {team_city} {other_city} {pbp} {analyst} {qb} {lead_score}`; `{record}`, `{record_if_win}`,
`{record_if_loss}` ("six and two", "nine and oh"; need `team_games` >= 1), `{other_record}` (`other_games` >= 1),
`{win_streak}` (`team_streak` >= 2), `{loss_streak}` (`team_streak` <= -2), `{last_opponent}`, `{last_score}`
(`team_games` >= 1), `{seed_words}` ("fifth"; `team_seed` >= 1), `{div_place}` (`team_div_rank` >= 1),
`{games_back}` ("half a game"; `team_games_back` >= 0.5), `{meeting_score}`, `{meeting_when}` ("earlier this
season", "in last season's playoffs"; `match_last: 1`), `{series_streak}` (`match_streak` >= 2),
`{qb_season_line}` ("over eighteen hundred yards, twelve touchdowns and four interceptions"; `qb_season_games` >= 1),
`{qb_last_line}` (last season's; `qb_last_games` >= 1), `{ls_series_words}` ("they beat the Statesmen twice last
season", "they split two meetings last season", "the Statesmen won the only meeting last season"; `match_ls_meetings`
>= 1).

The record (story 1, Rob 2026-12-01) is never said alone: `story.season.won_last` / `won_streak` / `lost_last` /
`lost_streak` / `tied_last` give the record with the streak and the last game (`.after_preview`: the records were
given before kickoff, so the streak and the last game alone; either way the separate last-game story is skipped for
that team), then `StoryFollow` gives the series: met already this season (won or lost, the score), else
the first meeting this year with last season's series, else a series streak of 3+. Said once (`said_meeting`; the
matchup lines before kickoff set it too).

The open (`GameOpen`, then the analyst's `SegmentFollow`): facts `home_games`, `away_games`, `home_streak`,
`away_streak`, `home_last_result`, `away_last_result`, `home_ls_games`, `away_ls_games`, and the analyst's reason, one
of: `open_careless` (3+ games each; one quarterback has 6+ interceptions and 4+ more than the other; tokens
`{careless_qb} {careless_int} {careful_qb} {careful_int}`), `open_streaks` (one team has won 3+ straight, the other lost
2+; `{hot_team} {hot_n} {cold_team} {cold_n}`), `open_gap` (4+ games each, records 3+ games apart; `{fav} {fav_record}
{dog} {dog_record}`), `open_shootout` / `open_defences` (both top six in scoring / scoring defense; `{home_scoring_nth}`
...), `open_opener` (week one, last season's records `{home_ls_record} {away_ls_record}`). Tokens also `{home_record}
{away_record} {home_last_opponent} {away_last_opponent} {home_last_score} {away_last_score}` (`home_games` >= 1 ...).
No reason, no analyst line. The crew introduce themselves by full name; players introduced in a story, segment, note,
angle or follow-up are named in full the first time.

A player's season (every role, as `<role>_season_games`, `_season_att`, `_season_comp`, `_season_pass_yds`,
`_season_pass_td`, `_season_int`, `_season_rush`, `_season_rush_yds`, `_season_rush_td`, `_season_rec`,
`_season_rec_yds`, `_season_rec_td`, `_season_sacks`, `_season_picks`, `_season_tackles`; last season
`_last_games`, `_last_pass_yds`, `_last_pass_td`, `_last_int`, `_last_rush_yds`, `_last_rec`, `_last_rec_yds`,
`_last_sacks`) comes from the sim's box scores. Season yards are said rounded down ("over six hundred yards").
Angle `angle_season_form` (event `Angle`): the first time a back, receiver or defender touches the ball or makes a
play this game, if his season stands out (3+ games and 65+ rushing yards a game, 55+ receiving yards a game, 4+
sacks, or 3+ interceptions); `form_kind` 1 rushing / 2 receiving / 3 sacks / 4 interceptions, token
`{season_line}` ("forty-two catches for over six hundred yards"), `{season_form_player}`. Once a game a player.

## The game's numbers (#110 group 1; every game)
The booth keeps each team's numbers as the game goes (a broadcast's graphics): third downs, red-zone trips (a drive
that reaches the 20) and what came of them, giveaways and the points scored off the other side's, accepted flags,
rushing and passing yards, time of possession (the clock its snaps used), field goals, and the current scoring run.

**Notes** (event `Note`, follow-up `NoteFollow`, slot `note`): at a drive start with no story to tell (not in a
hurry-up, the two-minute drill or overtime), the most notable number not yet told, 16 s before the snap. Fact `note`:
6 a scoring run (14+ unanswered points), 3 turnovers (10+ points off them, or the other side has 3+ giveaways),
2 the red zone (2+ trips, all touchdowns or none), 1 third downs (5+ tries, a quarter or less converted, or 60% or
more; once a half), 5 possession (8+ minutes more than the other side, from the second quarter; once a half),
7 rushing (150+ yards, or 40 or fewer from the third quarter), 4 flags (6+, again at 9+). Each is told once (a
bigger number can be told again). Facts for the note's team: `third_att`, `third_conv`, `third_rate` (percent),
`red_trips`, `red_td`, `red_fg`, `giveaways`, `other_giveaways`, `pts_off_to`, `flags`, `top`, `top_other` (s),
`rush_yds`, `pass_yds`, `run_pts`, `run_team_gave_it_away` (the team on the scoring run gave the ball away on the
drive that just ended; the run note itself is skipped then), `note_offense`, `note_home`, `quarter`, `clock`, `margin`, `late_close`, `blowout`,
`playoff`. Tokens: `{team} {other} {third_conv} {third_att} {red_trips} {red_td} {red_fg} {pts_off_to}
{giveaways}` (the other side's) `{flags} {flags_nth} {top_words} {top_other_words}` ("nearly twenty minutes")
`{rush_words}` (spotted: "over a hundred and fifty yards") `{run_pts} {lead_score} {pbp} {analyst}`.

**Timeouts** (event `ClockNote`, slot `clock`): after the set-up in the two-minute drill or a hurry-up, with the snap
facts plus `timeouts_off`, `timeouts_def`; tokens `{timeouts_off_words}`, `{timeouts_def_words}` ("two timeouts",
"no timeouts"). Use a topic with a cooldown: it can speak on every late snap.

**The kicker before a field goal** (event `KickSetup`, before the kick's line): the kick facts plus
`kicker_game_fg_att`, `kicker_game_fg_made` (this game, before this kick), `kicker_known` and his season from
management (`kicker_season_fg_att`, `_fg_made`, `_fg_long`, `_fg50_att`, `_fg50_made`), `kicker_beyond_long` (longer
than his best this season). Tokens `{kicker_game}` ("two for two"), `{kicker_season_fg}` ("eighteen of twenty"),
`{kicker_season_long}`, `{kicker_fifty}` ("four of five"), each needing its count >= 1.

**At the breaks** (event `SegmentStats`, after the end of the first and third quarters and halftime): the segment
facts plus `home_yards`, `away_yards`, `yards_diff`, `home_third_att`, `home_third_conv`, `away_...`,
`home_giveaways`, `away_giveaways`, `home_top`, `away_top`, `top_diff` (s), `home_rush_yds`, `away_rush_yds`,
`home_flags`, `away_flags`, `home_leads`. Tokens `{home_yards_words} {away_yards_words}` (spotted; need 20+),
`{home_third} {away_third}` ("three of seven"), `{more_yards} {fewer_yards} {more_yards_words} {fewer_yards_words}`
(need `yards_diff` >= 1), `{top_team} {top_words}` (need `top_diff` >= 120).

Team names are plural or collective ("Harbormasters"): never write `{team}'s`.

## Injuries and roster firsts (#110 group 2; league games)
Public only: the week's injury report (the designation, the body part, the public timeline), games played and started,
transactions, the draft. Never a player's real chance to play. Lines: `58-roster.json`.

**Who's missing** (event `Story`, `story` 8, slot `story`): each team's notable players on this week's report who
aren't playing today, most notable first, at most three. Notable: a team leader in his group's stat (150+ rushing or
receiving yards, 300+ passing, 2+ sacks or interceptions), a Pro Bowler, or a regular starter (half his team's games
started; last season 8+ in week 1). Not told after he has missed 3 weeks in a row (old news). The first is told
before kickoff for each team; a second key one (a leader or Pro Bowler) at that team's 4th drive start or later. No
reports in the playoffs. Facts: `out_rank` (2 leader or Pro Bowler, 1 starter), `out_group` (1 QB, 2 RB, 3 WR, 4 TE,
5 OL, 6 DL or edge, 7 LB, 8 CB, 9 S, 10 K/P), `out_leader`, `out_pro_bowl`, `out_timeline` (0 none given, 1 week to
week, 2 some weeks, 3 season-ending), `out_weeks` (games missed in a row before today), `out_nth` (0 the first told,
1 the second). Tokens: `{out_name} {out_last} {out_pos}` ("left tackle") `{out_role}` ("their leading receiver",
"their starting cornerback") `{out_injury}` ("an ankle injury") `{out_timeline_words}`, all needing `story` 8.
Who starts in his place (review 2026-12-02, "who replaces him?"): `has_out_sub` (a man in today's starting slots from
his group who isn't a regular starter; the same position first, then the fewest starts), `out_sub_first` (his first
start in the league); token `{out_sub}` (needs `has_out_sub`).
Every story also has `team_missing_qb` / `other_missing_qb` and `team_missing` (how many), and the token
`{missing_qb}` (the missing quarterback's name): the backup's introduction (`story` 3).

**His background** (people facts, per role: `qb_`, `carrier_` ...): `debut` (no game yet in his career),
`first_start` (no start yet, and today he plays half the snaps or more), `new_team` (his first game for this team:
1 traded here, 2 signed or claimed; token `{old_team}`), `inj_status` (1 questionable, 2 doubtful on this week's
report, and playing; token `{inj_injury}` "a hamstring injury"), `new_deal` (an extension in the last 10 days),
`draft_pick` (a first-round pick this year or last: his overall number; `draft_ago` 0 or 1; token `{pick_words}`
"the third overall pick in this year's draft"), `back_games` (out on the public reports of the weeks just before this
one, in a row; token `{back_words}` "after missing two games with a knee injury"). His game log (the season's
earlier box scores): `games_logged`, `best_rush_yds`, `best_rec_yds`, `best_pass_yds`, `best_sacks`, `best_catches`
(his best game in each). Quarterbacks get these in their introduction (`story` 3, with
`qb_known` 1 for the tokens).

**The roster angle** (event `Angle`, angle `roster`, priority 4): on a player's first touch or first big play (not
the quarterback), once a game. `roster_kind`: 1 debut, 2 first start, 3 new team (`roster_via` 1 trade, 2 signed),
4 playing hurt (`roster_status` 1 questionable, 2 doubtful), 5 a new deal, 6 a high draft pick, 7 back from an injury
(`roster_back_games`: games missed; token `{roster_back}`). Tokens `{roster_player} {roster_team} {roster_old_team}
{roster_injury} {roster_pick} {roster_back}`. Season memory: a new team, a new deal and the draft once a season each,
counted once said. A roster first goes before the analyst's line on that snap; one the play left no time for comes
back on his next touch.

## The league around the game (#110 groups 3-5; league games)
Lines: `59-league.json`. All public: results, box scores, the media's power rankings, the staff list, the schedule,
stadiums and cities, careers.

**Team facts** (every story, `team_` and `other_`): the league's ranks from this season's box scores (3+ games):
`rank_scoring`, `rank_scoring_def`, `rank_rush`, `rank_rush_def`, `rank_pass`, `rank_pass_def`, `rank_sacks`,
`rank_takeaways` (1 the best) and `low_...` the same counted from the bottom (1 the worst; use these, not a number
like 30, so lines work in any size of league), `team_count`, the values `ppg`, `papg`, `rush_pg`, `rush_def_pg`,
`pass_pg`, `pass_def_pg`, `sacks`, `takeaways`; `power_rank`, `power_prev`, `power_move` (+ climbed); the head coach:
`coach_known`, `coach_new` (in his first full season), `coach_side` (1 offence, 2 defence); `off_bye` (no game last
week); the race, each certain whatever else happens (ties in the standings and tiebreakers leave a case out, never
in): `div_clinched`, `berth_clinched`, `div_out`, `clinch_div_if_win`, `clinch_berth_if_win`, `elim_div_if_loss`.
Tokens (with `other_` too, each needing its fact): `{rank_rush_nth}` ("third") and the same for every rank,
`{rush_pg_words}` ("about a hundred and forty yards a game"), `{ppg_words}`, `{papg_words}`, `{rush_def_pg_words}`,
`{pass_pg_words}`, `{pass_def_pg_words}`, `{sacks_words}`, `{takeaways_words}`, `{power_nth}`, `{coach}`,
`{coach_last}`.

**The place** (`place_` facts in every story): `roof` (1 open, 2 dome, 3 retractable, 4 canopy), `surface` (1 grass,
2 turf, 3 hybrid), `capacity`, `sellout` (the home games so far were full), `altitude`, `high_altitude`, `neutral`,
`travel_km`, `tz_diff`, `transatlantic`, `named`; tokens `{stadium}` (needs `place_named`), `{surface_words}`,
`{tz_words}` ("three time zones").

**New stories** (`story`): 9 the ranks and the power rankings (a drive start, the 4th or later), 11 the head coach
(the 5th drive start or later), 12 the place (before kickoff, the home side), 13 the trip and rest (before kickoff,
the visitors; `other_off_bye` for the home side), 14 the analyst's key to the game (before kickoff; fact `key_kind`:
1 run the ball, 2 stop the run, 3 get after the quarterback, 4 take the ball away; the booth picks the matchup that
stands out most from the ranks), 10 the final word (after the game: the winner, then the loser; fact `result` 1 / -1
/ 0, tokens `{record_after}` "ten and two", `{final_score}`). The quarterback's introduction also has
`qb_milestone_near` (1 yards, 2 touchdown passes) with `{qb_to_go}` ("a hundred and twenty yards from four thousand on
the season") and his league ranks `qb_lg_rank_pass_yds` etc.

**The key, checked** (event `KeyCheck`, slot `segment`, at the half and after the third quarter): `key_kind`,
`key_good` (going to plan), `key_stat`, `key_home`, `quarter`, `margin`; tokens `{key_team} {key_other}
{key_stat_words}` ("over a hundred yards", "two sacks", "no takeaways").

**Scores from elsewhere** (event `Elsewhere`, slot `segment`, one at each break, a division rival's first): the
day's other games (the 3D game and the league samples: the engine's scoreboard). The day's games kick off together,
so at our breaks a game is told **in progress** (`final` 0: its score through the same quarter, from its points by
quarter; tokens `{leader} {trailer} {score_now}` ("ten to seven", "tied at ten"), `{at_point}` "at the end of the
first" / "at the half" / "after three quarters"; fact `scoreless`), and after our game the **finals** (`final` 1,
two at most; tokens `{winner} {loser} {final_score}`). Each game at most twice (once in progress, once final). Facts
`rival_side` (0 the home team's division, 1 the visitors', -1 neither), `rival_lost` (in progress: the division
team is behind), `margin`, `tie`, `same_conf`, `quarter`, `clock` (0: said at a quarter's end); tokens `{rival_team}` (needs `rival_side` 0 or 1),
`{home_team} {away_team}`.

**The half's first kickoff** (event `KickoffSet`, slot `segment`, Rob 2026-12-03: the open never said who kicks off):
before the call of the game's first kickoff, the second half's and overtime's. Facts `kick_set` (1 the opening, 2 the
second half, 3 overtime), `kick_home`, `margin` (the kicking team's), `tied_now`, `playoff`; tokens `{kicking}
{receiving} {kicker}`. The toss isn't simulated beyond who receives: "won the toss and deferred" is said of the
kicking team (the receiver of the first half kicks to start the second, as after a deferral).

**Momentum** (#90; event `Momentum`, slot `note`, before a snap; follow-up `MomentumFollow`): what the sim's momentum
level shows, never the meter. `mom_kind` 1 a team got rolling (its level 3 or more; `mom_swung` 1 when it had been the
other side's, now or with their run ended in the last 15 plays), 2 the run is over (back to even; `{mom_team}` is the side that stopped it); `mom_level` (the team's
level), `mom_home` (the team is at home: the crowd), `mom_margin`, `blowout`, `late`, `quarter`, `clock` (as the line is said), `playoff`; tokens
`{mom_team} {mom_other} {home_city}`. `mom_cause` (A5) is what `{mom_team}` did last since the previous note: `score` 1,
`takeaway` 2, `stop` 3 (a punt, downs or a missed field goal forced), `big_play` 4 (20 yards or more), `none` 0;
`mom_cause_ago` the plays since (a touchdown's kickoff is 2; 99 with no cause). Read after the play (the next record's level) and said before the next snap;
a caller that gives no level after the play (the 3D game today) gets it from each record's own level, a play later.
Each momentum rule at most twice a game. A timeout called while the other side is rolling: `caller_against` on
`Timeout` / `TimeoutFollow` (`to.momentum`, once a game).

**Milestones** (event `Milestone`, slot `story`, before the snap after the play that reached it): fact
`milestone_kind` (1 rushing yards 1,000 / 1,500 / 2,000; 2 receiving 1,000 / 1,500; 3 passing 3,000 / 4,000 / 5,000;
4 sacks 10 / 15 / 20; 5 touchdown passes 20 / 30 / 40 in a season; 6 career touchdown passes every 25; 7 career
touchdowns every 25; careers only when the league has seen all of it; season highs, from his game log with 3+ games
logged, once a stat: 8 rushing yards (his best 60+), 9 receiving yards (60+), 10 passing yards (200+), 11 sacks (2+)),
tokens `{milestone_player} {milestone_words}` ("a thousand yards rushing on the season", "his fiftieth career
touchdown pass", "his most rushing yards in a game this season").

**Season form, more** (angle `season_form`): `form_league_rank` (his place in the league in that stat; 1 leads it),
`form_near` with `{form_to_go}` ("forty yards from a thousand on the season", counting his game so far).

**Ties** (angle `ties`, a player's first touch or play, once a game): `ties_kind` 1 a hometown game (once a season),
2 former teammates across the field (the last three seasons, another team; `ties_ago` 1 last season), 3 college
teammates (drafted within three years); tokens `{ties_player} {ties_name} {ties_place}` (the city, the team or the
college). Each pair is told once, from one side. People facts behind it: `hometown_game`, `tie_kind`, `tie_ago`;
tokens `{tie_name} {tie_team} {tie_college}`; league leaders `lg_rank_pass_yds`, `lg_rank_pass_td`,
`lg_rank_rush_yds`, `lg_rank_rec_yds`, `lg_rank_sacks`, `lg_rank_picks` (3+ games).

Not here: a coach against his old team or another coach's record (coaches don't move between teams yet, and no
tenure is kept), franchise records (no history per team kept), weather (none in the sim), award races (the league
gives no MVP or player-of-the-year awards, and the Pro Bowl's picks use a hidden placeholder score).

## Tier 3: flags, game management, reads, callbacks (reviews 2026-12-01)

Snap events, with the snap facts and tokens above:
- `Flag` (play-by-play sees it), `Referee` (speaker `referee`), `Verdict` (the analyst on it), `FlagResult` (the down a
  wiped-out play leaves; tokens `{next_down_distance}`, `{spot_next}`).
- `Decision`: the analyst before a fourth-down try (`going_for_it`), with a reason (the distance, field position,
  the score and clock, `off_rush_today` / `{off_rush_words}`).
- `Read`: the analyst before the snap on what the defense **shows** (fog: its look, never its call): `box` /
  `{box_words}`, `personnel`, `heavy` (12, 13, 21, 22), `shown_shell` (0 nobody deep, 1 single-high, 2 two-high, -1
  disguised: don't say it), `mugged`, the down and distance. Only pre-snap facts in a `Read` rule's conditions: it
  can't know the play.

Kick events (`Punt`, `FieldGoal`, `Kneel`, `Penalty`, ...) add: `down`, `distance`, `yardline`, `to_goal`,
`fg_range_now`, `timeouts_off`, `timeouts_def`, `ends_game` (this snap ends the game), `kneel_first` (not after a
kneel), tokens `{qb}`, `{clock}`, `{spot}`, `{down_distance}`, `{timeouts_off_words}`, `{timeouts_def_words}`.
- `PenaltyRef`, `PenaltyVerdict`: the referee and the analyst on a flag before the snap.
- `KickDecision`: the analyst as a punt or a field goal team comes on, on fourth down (a punt in going-for-it country,
  a field goal down late): the second guess.

Flag facts (snap and kick events): `offsetting`; `flag_again` (a flag before the snap right after another one on the same team: "another one"); `foul_repeat` (this foul by this team today, this one included;
`{foul_nth}` "third"); `flag_count_team` (its accepted flags today; `{flag_nth}`); `flagged_home`; `next_first` (the
flag gave a first down); snap only: `wiped_td`, `wiped_pick` (the flag took a touchdown or an interception away),
`wiped_gain` (an offensive flag took 15+ yards away), `wiped_stop` (a defensive flag undid a stop). Referee tokens:
`{ref_head}` ("Holding, offense" / "Defensive holding"), `{ref_call}` ("Ten-yard penalty. Repeat second down." / "Spot
of the foul. Automatic first down." / "The penalty is declined. Third down." / "Replay second down."), `{ref_foul}`,
`{ref_foul_lower}`, `{ref_side}`, `{ref_side_cap}`. The man flagged, when the sim knows him: `has_fouler` / `{fouler}`,
`has_fouler_pos` / `{fouler_pos}` ("left tackle"), `has_fouler_number` / `{fouler_number}` ("number seventy-four": the
jersey management deals him from the league's ranges, `mgmt/.../jersey.h`; the referee's `{ref_head}` uses it, else
the position), `fouler_nth` / `{fouler_nth}` (his flags today, this one included:
"third").

`Tally` (play-by-play, slot `tally`; snap facts and tokens): on a snap the analyst let go by (no analyst, angle or
interview line, and the result didn't already give a running total), a man's running line or the score or the
drive so far, in the dead time (`today_*`, `qb_today_*`, `tackler_today_tackles`, `drive_count`, `drive_gained`,
`tied_now`). Keep each rule's `max_per_game` low: these are the lines that repeat.

`AnalystMore` (the analyst, slot `analyst`; snap facts and tokens): his second beat, straight on from an `Analyst` line
when there's room - what the play means next (the down it leaves: `next_down`, `next_distance`,
`{next_down_distance}`), the man's day, the drive, third downs today (`off_third_*`), the game late. Always his
opinion or plan; topic `more`, a low `max_per_game`.

`Timeout` / `TimeoutFollow`: a timeout taken since the last snap (a team's count dropped within the half), said before
the next snap. Facts `caller_off` (the team about to snap called it), `caller_margin`, `caller_left`, `kick_next` (a
field goal is next: icing), `quarter`, `clock`, `two_minute`, `late_close`, `down`, `distance`, `to_goal`; tokens
`{caller}`, `{other}`, `{caller_left_words}` ("They have one left" / "That's their last one"), `{caller_nth}`
("second", of the half), `{clock}`, `{down_distance}`.

`TimeoutsLeft` (the analyst, review 2026-12-02: "the timeouts Freedom never used"): after the halftime line, the team
with the ball when the half ran out, if it scored less than a touchdown in the last two minutes and kept two or more;
after the final whistle, the loser by eight or fewer with any left. Facts `tl_end` (0 the half, 1 the game),
`tl_left`, `tl_had_ball` (it had the ball in the last two minutes), `tl_points` (its points in them), `tl_margin`,
`tl_fg_range` (the half ran out with its ball inside the 38 and no points: review 2026-12-03, `tl.half.range`);
tokens `{tl_team}`, `{tl_other}`, `{tl_left_words}` ("two timeouts").

`Personnel` (play-by-play, slot `personnel`, review 2026-12-02: personnel never named): after the set-up, when the
offense's personnel changed from its last snap. Snap facts `personnel_new`, `personnel`, `heavy`; token
`{personnel_words}` ("three receivers", "two tight ends", "two backs and two tight ends"; needs `personnel_new`).

Callbacks (snap facts, for `Analyst` rules, once a game each): `cb_careless` (the quarterback the open's take called
careless throws an interception), `cb_turnover` (a turnover after the open said a turnover could decide it),
`cb_upset` (the open's underdog or cold team takes the lead in the second half), `cb_key` (the key to the game
happening: 1 a 10+ run by the team that should run, 2 a stuffed run by the defense that should stop it, 3 a sack, 4 a
takeaway), `cb_giveaways` (a team a note called out for its giveaways gives it away again).

## In-game injuries (P21; #93, 2026-12-02)

The game's injuries come with each record (`After::injuries`, from `injuries_of(game)`; a feeder that leaves them out
gets no injury talk). `Injury` (play-by-play, slot `injury`): the man down on his snap, after the play's lines (then
`InjuryFollow`, the analyst). `InjuryUpdate`: before a later snap, the news (back in, ruled out, hurt again; then
`InjuryUpdateFollow`, what it means). Facts: `inj_group` (1 QB, 2 RB, 3 WR, 4 TE, 5 OL, 6 DL, 7 LB, 8 DB, 9 other),
`inj_qb`, `inj_severity` (0 minor, 1 moderate, 2 serious, 3 concussion), `inj_head`, `inj_contact`, `inj_on_ball` (he
had the ball, was thrown to, or made the stop; 0: hurt away from it, in a block or the traffic), `inj_status` (0
being looked at, 1 back in, 2 out, 3 out after aggravating it), `inj_home`, `inj_off` (his team has the ball),
`inj_margin`, `inj_backup_qb` (the starting quarterback: `{backup_qb}` is the man coming in), `inj_team_qb_other` (not
the quarterback: `{inj_team_qb}` is his team's), his background `hurt_*` (`hurt_pro_bowls` ...). Tokens
`{inj_player} {inj_team} {inj_other} {inj_pos}` ("their tight end") `{inj_area}` ("knee"), `{inj_area_that}` ("those ribs"), `{inj_area_injury}` ("an ankle injury"). Once he's ruled out (`inj_status` 2 or 3, not the quarterback): `has_inj_sub`,
token `{inj_sub}`, the man going in for him (the sim's next man for his spot: his group's bench man, then the next
group's or the special-teams core; review 2026-12-02); `inj_sub_seen` (he has made a play today already: not "cold
off the bench"; review 2026-12-03). `blowout` (21 or more either way) is an injury fact too.

## The week's interviews (P20; 2026-12-02)

`Interview` (slot `interview`): what a player told the crew this week, on his first touch today (the catch, the
carry, the sack, the pick), from his background (`iv_*`: `iv_back_games` / `{iv_back_words}`, `iv_inj_status` /
`{iv_inj_injury}`, `iv_revenge`, `iv_new_team`, `iv_first_start`, `iv_contract_year`, `iv_rookie`, `iv_pro_bowls`,
`iv_age` / `{iv_age_words}`, `iv_voice`;
tokens `{iv_player} {iv_team} {iv_other}`). At most three a game; each man once a season (season memory topic
`interview`). `CoachInterview`: the head coach's plan as his team first takes the ball, from the team's season facts
and public ranks (`coach_known`, `coach_new`, `streak`, `rank_*` with `{rank_*_nth}`, `team_count`; tokens `{coach}`
`{coach_last}` `{team}` `{other}` `{team_qb}`). Coach lines use no pronouns. The quotes are written as the crew's
paraphrase of what was said; they never claim a rating or a hidden trait. `iv_voice` is how he talks to the media, from
his shown personality label, for a man in his third season or later: 1 the leader (Captain), 2 the worker (Professional,
Grinder), 3 the competitor, 4 the mentor, 5 the showman (Diva, Free spirit), 6 the fiery one (Hothead); 0 for the rest
(Steady, Mercenary, Coaster, Locker-room cancer: nothing a camera would catch). Its lines say what he told the crew,
never the label. The quarterback's story at his first drive hands off (`StoryFollow`) to his age and career
(`story.qb.old`, `.one_team`, `.young`), his height (`.tall` 6-5 and up, `.short` 6-0 and under) or his Pro Bowls.

## The look before the snap in a live game

The 3D game passes the formation's look (`PreSnapLook`: box, personnel, the shell shown, a mug look; `look_of(setup,
report)`) to `presnap()`, so `Read` rules speak there too. When you call the offense yourself the look isn't passed
(your call can change the personnel after it).

## Memory facts
Rules may test and `set` any `said_*` or `mem_*` fact (0 until set).

`self.games_since_heard` (booth plan 4b): the weeks since this rule last aired, this season (99 if it hasn't). A rule
with a `topic` shares the memory with the topic's other rules, so a callback can follow another line on the topic:
`res.safety.again` (`"self.games_since_heard": 1`, topic `safety`) says "a safety for the second week in a row" when
last week's game had one. Only league games keep it (management's season memory); `tune --booth` games never have it.

Each Story family (its rules with one `story` value) should keep a rule that can come back: not `once_per_game`, no
`max_per_game`, and not held back by a `said_` mark it sets itself. The loader warns (`no_repeatable_story`) when
every rule in a family is limited (booth plan 4c, Hades' pattern: most lines once, a repeatable pool for the gaps).

## Story sifting (booth plan 5)
Stories that take several plays come from patterns in `data/commentary/patterns/*.json` (their own folder; the
loader checks them with the line files). The booth writes a chronicle of small events as the game goes; each pattern
watches it.

| Event | Numbers |
| --- | --- |
| `pass` | `team`, `completed`, `throwaway` (a counted pass) |
| `carry` | `team`, `who`, `drive`, `gain` (a designed run) |
| `turnover` | `team` (who gave it away), `other` |
| `possession` | `team` (who has it now), `other`, `turnover` (it came off a takeaway) |
| `drive_end` | `team`, `three_out` (a punt after three snaps or fewer; 0 for any other drive end) |
| `red_trip` | `team`, `other`, `td` (a drive that reached the 20, when it ends) |
| `score` | `team`, `other`, `points`, `td` |
| `margin` | `team`, `other`, `margin` (from `team`'s side; both sides after every score) |
| `td_catch` | `team`, `who` (the catcher), `who_cover` (the man covering him) |
| `interception` | `team` (the defense), `who` (the interceptor), `who_target` (the man it was meant for) |

Teams are 0 home, 1 away; a person (`who...`) is team * 100 + his index in the game.

```
{"id": "answer_drive",
 "stages": [{"bind": "first", "type": "score", "when": {"td": 1}, "vars": {"team": "?other"}},
            {"bind": "answer", "type": "score", "when": {"td": 1}, "vars": {"team": "?team", "other": "?other"}}],
 "unless_between": [{"from": "first", "to": "answer", "type": "possession", "vars": {"team": "?other"}}],
 "max_plays": 14}
```

A stage is one event (`type`, `when` like a rule's, `vars`: `"?v"` binds the variable the first time and must
match after, `"!?v"` must differ); `repeat` N needs N such events. Events between stages are ignored unless an
`unless_between` clause catches one (`from` / `to` stage names; left out: from the start / to the end), which kills
the match. `max_plays`: a match older than that many records dies. A match counts once: a new one starts only when no
live match holds the same bindings, and a finished match whose pattern has an `unless` with no `to` stays (spent)
until that breaks it, so "five straight" fires once a streak. `each`: a spent match fires again on every further
event that fits its last stage. `brewing_at` N: N stages done reports the story early. `hand_off` `"angle"`: the
booth's own code takes it (the ported QB streaks and three-and-outs, `10-ported.json`).

Every other finished, brewing or dead-while-brewing match raises event `Sifted` (slot `angle`), with `sift_kind`
(1 finished, 2 brewing, 3 called wrong), `now.<id>` (this raise's story), `quarter`, `clock`, `margin`, `late_close`,
`playoff`, and tokens `story_<variable>` (a team for `team...`/`other`, a person for `who...`: `{story_team.s}`,
`{story_player}`). Every query also carries `story.<id>` (the record it finished on and the next), `brewing.<id>`
(while it brews) and `called_wrong.<id>` (the rest of the game, after a brewing match died: the analyst can own the
miss). `tune --booth N --booth-sift` prints game 1's matches play by play and, per pattern, the games it finished in
and the furthest stage it reached.

## Editing in a spreadsheet
`py tools/commentary/lines_csv.py export` writes `data/commentary/lines.csv` (one row a line); edit it in Excel and
`py tools/commentary/lines_csv.py import` writes the JSON back.

## Said once in a stretch (review 2026-12-03)

Memory facts shared by rules that say the same thing in different places: `said_third_rec` (the third-down record:
`pre.third.record*`, `more.third.struggle/good`, `note.third.low/high`; 8 snaps), `said_drive` (the drive's length:
`pre.drive*`, `tally.drive`), `said_contract` (a contract: `iv.contract`, `ang.contract_year`; the game), `said_meeting`
(the last meeting's score), `said_qb_line` (a quarterback's line today: `res.today.qb.line*`, `res.today.qb.cross*`,
`tally.qb`, `ang.big_day`, `more.qb.day`; 10 snaps), `said_rush_line` (a back's carries: `tally.rush*`, `res.today.rush`; 10 snaps; the breaks' rush follows wait for it),
`said_score` (the score recap `tally.score`; 24 snaps, cleared by any score). A man's numbers in the result (`res.today.*`) give way to the angle saying them
(`angle_big_day: 0`), and on a first down the `.first` twin says the first down with them.

## Rests, restating, and team names (review 2026-12-08)

**Phrase families** (`00-families.json`, any file may add a `"families"` list): `{"id", "pattern", "rest"}`. The
pattern is a regex over a line's text; once a line matching it is said, every line matching it rests `rest` snaps. A
rule whose every line rests drops out while another fits; a variant that rests is passed over for one that doesn't.
If nothing fresh is left, the analyst, an angle, a story, a note, a tally or a momentum line stays silent; a call the
snap needs (the live call, the result, the flag, an answer to a hand-off: a `...Follow` event) is still said. Families
so far: `if_im` 15, `watch_open` 12, `flag_presnap` 6, `breakup_idea` 40, `college_ties` 25, `draft_angle` 400 (one a
game), `standings` 65 (about one a team a half), `third_said` 1, `after_contact` 1, `shot_down` 2, `surge` 2,
`injury_holding` 20.

**Restating** (a line must not say what the line before just said): a rule's `"restates": "X"` steps it aside when the
line before it, or any earlier line on the same snap, carried X. A line carries its rule's `restates`, or its
`"carries": "X"` (a line that says X without being a restatement itself: the referee's yards carry `penalty_cost`).

**Team names by their place in the sentence** (4a): `{off.s}` is "the Forge" as a subject whose verb agrees with a
plural ("the Forge have"), `.v` a subject whose verb is the same either way ("the Forge will", "the Forge won"), `.o`
an object ("against the Forge"), `.t` a tag or a fragment ("Advantage, the Forge."), `.a` attributive ("the Forge
quarterback"), `.p` possessive, `.d` a call's tag with no article that may be left out ("Touchdown {off.d}!"). A capital base starts the sentence: `{Off.s}` is "The Forge". The booth rotates them: the nickname, the city (every fifth mention or so; never in `.s`, so never "Pittsburgh have") and they / them / their (only right after the same team was the subject, with no other team named since; never in `.t`, `.a`, `.d`), never the same form twice in a row for a team when another is allowed. Any team token takes
them (`off def home away leader trailer flagged ...`). Write "the {off}" for a name that must stay the nickname.
`py tools/commentary/team_forms.py` placed the old "the {team}"s (`--report`: the ones it left for review,
`docs/reports/team-forms-review.txt`).

**Payoffs added** (77-payoffs.json): `pa_call` (Harmon said play-action on a short down: `payoff_pa` 1 it worked, 2
it came and the defense held), `punt_call` (he had it down as a punt: `payoff_went` when they went for it),
`stop_call` (he warned about going for it early: `payoff_stop` when they were stopped), `plan_run` / `plan_pass` (the
coach's plan in the interview: `payoff_plan_off` 1 three straight passes, 2 three straight runs), and a quiet day for
a tested man (`payoff_quiet` after 30 snaps untested), `want_sneak` (Harmon wanted a quarterback sneak on fourth
and one: `payoff_sneak` 1 on that snap; the rules test `sneak`, `kind_pass` and `first_down`). `{payoff_team}` names the team the setup is about.

**New facts**: `open_stakes` (the opening's stakes line: 1 both teams in a playoff spot, 2 one in and the other alive,
3 both out but alive; tokens `{stakes_in}` / `{stakes_out}`), `week`, `place_sellout`, `def_blitzes`,
`today_rush_moved` / `today_rec_moved` (yards since the man's running total was last said: say it again at 15+). Memory: `said_stadium` (the open named the stadium: the place story says the surface without naming it again).
