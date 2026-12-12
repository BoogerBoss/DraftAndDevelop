# Booth bug report: week 14 review (Forge at Skyline)

Read-only investigation, 2026-12-09. Nothing was fixed. The transcript reviewed is the 10:35 run saved in the working
tree as `docs/sample-booth-league-game.txt` (there is no `docs/review/` folder; every quoted line is in that file).

## Method

- **Replay.** `leaguesim --booth 13 --booth-why --out <scratch>` on the current build (commit 73819ba), then a scratch copy of
  leaguesim's `call_game` that also logs every booth query through `BoothInfo::query_log` (event plus every fact), every
  `PlayRecord` (yards, `counted`, foul, kind, momentum level, meter), and the names. Its lines are identical to leaguesim's.
- **Today vs the reviewed run.** Only 12 lines differ: scores from elsewhere and a few team-name forms ("the Forge" vs
  "Pittsburgh"), as the Phase 0.3 note predicts. Every reviewed line below still occurs at the same moment with the same
  rule, so **every item was traced from today's replay**, not reconstructed from rule text.
- **Candidates.** Rules whose conditions hold on the logged facts, scored as `choose()` does (conditions + priority);
  resting, cooldown and `max_per_game` are not modelled, so a top candidate can still be passed over.

## Part A: Bugs

### A1. Q4 14:17, Harmon: "The Skyline are down four with the fourth quarter running out..."

- **Rule:** `more.late.trail`, `data/commentary/41-analyst-more.json` (event AnalystMore, variant 0).
- **Facts matched:** `possession_change=0 points=0 late_close=1 margin=-4 first_down=1 two_minute=0` (also `quarter=4
  clock=857.8`, `wp=0.35`).
- **Root cause: rule conditions.** `late_close` is `quarter >= 4 && |margin| <= 8` (`booth.cpp:1034`, and the same at
  1666, 3479, 3581), with no clock term. So it is 1 from the first snap of the fourth quarter. The rule adds only
  `two_minute: 0`, so it fires anywhere from 15:00 down to 2:00. Its text ("the fourth quarter running out", "save the
  timeouts for the end") assumes the last few minutes.
- **Evidence:** the query at Q4 14:17 has `late_close=1` with 857.8 s left. The same rule was the top candidate again at
  Q4 8:02 (it was resting).
- **Fix:** add a clock condition to the rules whose words say time is short, e.g. `"clock": {"max": 360}`, rather than
  redefining `late_close`.
  - 34 rules test `late_close: 1`. In the golden set they produce 169 lines in the fourth quarter with more than five
    minutes left, most of them fine ("down four with just under thirteen minutes left" states the clock).
  - The ones that imply the end without a clock include `more.late.trail`/`more.late.lead` (15 golden lines),
    `an.late.first.leading`, `an.late.stop.trailing`, `an.int.late`, `an.sack.late`, `kf.fg.late`, `kf.fg.miss.late`,
    `ang.tied.late` and `ang.lead_change.late`.
  - Redefining `late_close` itself would move all 169.
- **Phase:** standalone fix (data). Phase 2c's why-not and the 2b report would find others like it.

### A2. Q4 3:39, Harmon: "Two three-and-outs in a row means it has barely sat down."

- **Rule:** `kf.three_out`, `data/commentary/60-kicks.json` (KickFollow, variant 2), on `angle_three_out >= 1`.
- **Facts matched:** `angle_three_out=4` (angle `three_out`, team Skyline).
- **Detector** (`booth.cpp:3197-3201`, in the kick handler):
  ```
  if (rec.kind == Punt) {
      three_out = drive_.team == kicking && drive_.snaps <= 3;
      three_outs_[k] = three_out ? three_outs_[k] + 1 : 0;
      if (three_outs_[k] >= 2) angle "three_out";
  }
  ```
  `drive_.snaps` counts only counted scrimmage snaps (`drive_snap`: pass, run, scramble or sack with `counted`), so
  flags and no-plays are skipped.
- **What it counts:** **consecutive punts** with three snaps or fewer, not consecutive drives. The counter changes only on
  a punt; a drive that ends in a touchdown, field goal, turnover, downs or the half never resets it.
- **Root cause: hand-coded detector.**
- **Skyline drives** (booth snap count, then the counter after the drive):

  | Start | Snaps | Result | Counter |
  |---|---|---|---|
  | Q1 15:00 | 5 | punt | 0 |
  | Q1 10:30 | 3 | punt | 1 |
  | Q1 7:03 | 3 | TD | 1 |
  | Q1 3:20 | 4 | FG good | 1 |
  | Q2 14:55 | 9 | FG good | 1 |
  | Q2 6:06 | 6 | punt | 0 |
  | Q2 0:07 | 1 | end of half | 0 |
  | Q3 11:30 | 3 | punt | 1 |
  | Q3 6:20 | 3 | punt | **2** (fires; correct) |
  | Q3 0:59 | 7 | **TD** (to Q4 12:10) | 2 (not reset) |
  | Q4 4:30 | 3 | punt | **3** (fires; wrong) |
  | Q4 1:50 | 4 | downs / end | 3 |

- **The same flaw elsewhere:**
  - The Forge's counter reached 2 at their Q3 9:15 punt. Their previous three-and-out was in Q1, with two touchdowns,
    two missed field goals and a turnover in between.
  - The muffed punt at Q4 2:43 also counted as a Forge three-and-out (`angle_three_out=4` on that punt's query), though
    the Forge kept the ball.
- **Fix:**
  - Reset `three_outs_[t]` at the end of every drive by team t that isn't a three-and-out punt (a score, a turnover,
    downs, the half), and at a muff the kickers recover.
  - Ideally, track it in the drive-change code (`update_angles`), not the punt handler.
  - Golden impact: 8 `kf.three_out` lines in the golden set; some are correct and stay, the false ones go.
- **Phase:** 5e (port the hand-coded detectors to patterns: three-and-out is named there). It is small enough to fix
  standalone first; the 5e port would then reproduce the fixed behaviour.

### A3. Q4 4:30, Quinn: "his 40th touchdown pass of the season"

- **Rule:** `ang.milestone.career`, `data/commentary/59-league.json` (Milestone, `milestone_kind: [5, 7]`), token
  `{milestone_words}`.
- **Path:** `booth.cpp:3021` builds "his " + `big_ordinal(mk)` + " touchdown pass of the season" for the season marks
  20 / 30 / 40.
  - `big_ordinal` (`booth.cpp:273-281`) returns `ordinal_words(n)` for n < 40.
  - Otherwise it looks n up in a table holding only 50, 75, 100, 125, 150, 175, 200, 225 and 250, and falls back to
    `std::to_string(n) + "th"`.
  - 40 isn't in the table, so it prints "40th".
- **Root cause: token formatting.**
- **Every ordinal path:**
  - `big_ordinal`:
    - season TD passes 20/30/40: **40 broken**;
    - career TD passes every 25 to 250: all in the table;
    - career TDs 25-150: all in the table.
  - `ordinal_words` (`words.cpp:28`): words for 1-39, then **bare digits with no suffix** for 40+ ("the 87 overall
    pick"). Its callers today:
    - quarter, down;
    - `foul_nth`, `flag_nth`, `flags_nth`, `fouler_nth`, `caller_nth`, `today_catch_ord`;
    - `seed_words`, `div_place`;
    - `booth_feed.cpp`: `rank_*_nth`, `power_nth` (1-32), `season_words`, `team_years_words`, `pick_words`.
  - None reaches 40 today: `pick_words` is first-round only (1-32), and the ranks stop at 32. So 40 is the only live
    case, but any future caller above 39 prints bare digits.
- **Fix:**
  - Make `ordinal_words` complete: every number to 99, then hundreds, as `number_words` does.
  - Let `big_ordinal` fall back to it.
  - Golden impact: 1 `ang.milestone.career` line in the golden set (it may not be a 40); this game's line changes.
- **Phase:** standalone fix.

### A4. Q3 11:30, Quinn: "Fourteen unanswered points for Pittsburgh."

- **Rule:** `note.run`, `data/commentary/57-numbers.json` (Note, `note: 6`).
- **Facts matched:** `note=6 run_pts=14 giveaways=2 margin=1` (the Forge's numbers, raised at the Skyline's first snap
  after the fumble).
- **Fact computation:**
  - `run_pts_` and `run_team_` are updated in the play handler (`booth.cpp:2117-2125`), only when a team's score goes
    up: same team adds, other team restarts.
  - A turnover, a punt or a stop never touches it, so a run lasts until the other side scores, which is correct
    arithmetic.
  - `note()` (`booth.cpp:3441`) offers `kRun` for either team at any drive start ("the most notable number not yet
    told"). Nothing in its facts says what just happened: the Note event carries team totals only, with no
    `turnover`/`possession_change`/last-play fact.
- **Root cause: rule conditions plus a missing fact.** The note is true but tone-deaf: it praises the Forge's run one
  snap after the Forge fumbled it away. The detector can't see the context.
- **Fix (either):**
  - in `note()`, skip `kRun` for team t when the drive that just ended was t's and ended in a giveaway;
  - or pass a fact (e.g. `run_team_gave_it_away`) so a variant can reframe it ("Fourteen straight for Pittsburgh, but
    that fumble gives the Skyline a way back in").
  - Golden impact: up to 11 `note.run` lines; only those right after the run team's turnover change.
- **Phase:** standalone fix. It is also a natural Phase 5 pattern (5e "short-field gift" family).

### A5. Q2 6:06, Harmon (note): "That stops the Skyline cold, and the Forge needed it."

- **Rule:** `mom.over`, `data/commentary/79-momentum.json` (Momentum, `mom_kind: 2, blowout: 0`, variant 0).
- **Facts matched:** `mom_kind=2 mom_margin=-6 quarter=2`. The momentum event carries no clock (the log shows none).
- **Trigger:**
  - `momentum_note` (`booth.cpp:1951-1990`): kind 2 when the rolling side's level drops to 0 or below.
  - Called after a play with that play's level (`after.momentum`), it is held as pending and said before the next
    snap (`momentum_flush`).
- **Momentum level before each snap, from the play records:**

  | Snap | Level |
  |---|---|
  | Forge's first snap after the Skyline field goal | +3 (Skyline rolling) |
  | The 47-yard touchdown | +1 |
  | Extra point | +1 |
  | Kickoff | +1 |
  | Skyline's first snap | 0 |

  The meter went 17 to −7 across the kickoff record, so the level reached 0 only with the kickoff. The note was then
  said after the return call.
- **What it was meant for:** the Forge touchdown (Paige, 47 yards, Q2 6:11) that cut it to 13-6 and ended the
  Skyline's 13-0 start. "Stops the Skyline cold" reads like a defensive stop, and here it lands on a routine return.
- **Root cause: hand-coded detector.**
  - The note's timing follows the sim's meter, one record late.
  - Its lines are keyed only to `mom_kind`, with no cause.
- **Fix:**
  - Give momentum notes a cause fact: what moved the meter (a score, a takeaway, a defensive stop, a big play), from the
    play records since the run began.
  - Condition the "stops them cold" lines on a stop.
  - When the swing follows a score, say it with the score (flush before the try and kickoff).
  - Golden impact: 24 `mom.over` lines.
- **Phase:** 5e (momentum is one of the detectors to port), with the cause fact added there; or standalone if wanted
  sooner.

### A6. Q1 14:12, Quinn: "McKenzie catches it over Thackham! No gain."

- **Rule:** `call.pass.contested.cov`, `data/commentary/20-pass.json` (PlayCall, priority 2), variant 3: "{catcher}
  catches it over {coverer}! {gain_said}."
- **Facts matched:** `completed=1 contested=1 has_coverer=1`. On this snap `gain=0.05`, `excite=1` (calm), `route=8`
  (flat).
- **Root cause: rule conditions.** No yards or excitement condition. With priority 2 it outscores every plainer
  completion rule whenever a catch is contested, so a flat caught at the line gets the exclamation.
- **Fix:** add a gain floor (e.g. `gain: {min: 5}`) or `excite: {min: 2}` to the contested rule. Let short contested
  catches fall to the plain completion rules, or give them a calm sibling ("Thackham was right there, but McKenzie
  holds on. No gain."). Golden impact: 8 of the 83 `call.pass.contested.cov` lines are on gains of three yards or less.
- **Phase:** standalone fix (data).

### A7. Rushing and receiving on wiped-out plays

**Evans' carries** (play records; `counted` false means an accepted flag took the play away):

| Play | Time | Yards | Counted |
|---|---|---|---|
| run | Q1 10:28 | 0 | yes |
| run | Q1 3:20 | 12 | yes |
| run | Q2 14:55 | 5 | yes |
| run | Q2 12:04 | 3 | yes |
| run | Q2 10:21 | 4 | yes |
| run | Q2 8:59 | 1 | yes |
| run | Q2 6:06 | 4 | yes |
| run | Q2 4:01 | 0 | yes |
| run | Q2 3:21 | -1 | yes |
| run | Q2 0:07 | 6 | yes |
| run | Q3 10:47 | 6 | **no** (offensive holding, accepted) |
| run | Q3 10:03 | 7 | yes |
| run | Q3 6:15 | 2 | yes |
| run | Q3 0:17 | 1 | yes |
| run | Q4 13:32 | 11 | yes |
| run | Q4 1:50 | 2 | yes |

Counted: 15 carries, 57 yards. The sim's box score agrees.

- **The Q3 10:03 line:** "forty-one yards on eleven carries" is said in the analyst slot **after** the 7-yard carry on
  that same snap. 10 counted carries for 34 yards before it, plus this one, gives 11 for 41. The holding-wiped 6 is
  **not** in it. Your 35-on-10 count took the line as coming before the 10:03 run.
- **The −4 at Q4 3:56:** a **pass**: Deanbrook threw for Fuentes and Evans ended up with it, a catch for −4
  (`kind=pass`, `intended=Fuentes`, `target=Evans`). It is in Evans' receiving, never his rushing. "Fifty-seven on
  fifteen" is correct.
- **Goldmont:** his 18-yard catch at Q2 14:15 was wiped out by offensive holding (`counted=0`). So at Q4 12:52 he had
  no counted catch, and "a new name for Deanbrook" is correct.
- **Where credited:**
  - The sim: `game.cpp:2590-2595`; when a live foul is accepted, the play is marked `counted = false` and returns
    before `credit_players`.
  - The booth: `today_facts` (`booth.cpp:2583`) returns on `!rec.counted`; the tallies and drive snaps use the same
    test.
  - Rushing and receiving are treated **the same**.
- **Root cause: none.** Neither a sim bug nor a booth bug: all three numbers are right. The only gap is that the
  carry total arrives in the analyst slot after the play it includes.
- **Fix:** none needed. Optionally, a line that says "with that run" when the total includes this snap.
- **Phase:** n/a.

### A8. Q2 6:06, Quinn: "head coach Ted Dalward"; the Skyline also have Keante Dalward

- **Rule:** `coach.record`, `data/commentary/59-league.json` (Story).
- **People:**
  - Ted Dalward, staff `S0001`, the Skyline's head coach, 51.
  - Keante Dalward, player `P00016`, Skyline tight end, 23, from Beaumont TX (Sabine River State).
- **No relationship:** the data model has no family link of any kind: no relative, parent or family field on `Player`
  or `Staff`.
- **How they collided:**
  - Player names (`generator.cpp:236-257`) are drawn from 4,890 surnames, skipping a blocklist, famous surnames at the
    same position, and **sound-alikes of the team's other players' surnames** (`teamNames_`).
  - Staff names (`staff.cpp:173-174`) are a plain `rng.pick(gd.last)`, with no check against the team's players or
    other staff.
  - In this league, **9 of 800 team staff share a surname with a player on their own team; of 32 head coaches, only
    this one does.**
- **Root cause: data/names.**
- **Fix:** run staff names through the same team sound-alike check (players and staff in one `teamNames_` list per
  team). Or, if a shared name is kept, make it a story: a family tie would need a field and booth facts. Golden impact:
  names change wherever a regenerated staff member is named; league generation changes, so every league-based output
  moves.
- **Phase:** standalone fix (management generator, not the booth).

## Part B: Missed moments

### B1. Q4 2:43: the muffed punt the Forge recovered

- **Events fired:** Timeout, TimeoutFollow, KickDecision, Punt. No KickFollow, Analyst or Angle followed; the next
  query is the Forge's PreSnap.
- **Punt candidates:** `punt.muff` (score 1) and `punt.any` (score 0, `then: KickFollow`). `punt.muff` wins and has
  **no `then`**. Of the kick rules, 17 hand off to KickFollow; the muff doesn't. No KickFollow rule tests `muffed`
  either.
- **Why silent:** no analyst event is ever raised after the muff call. (`angle_three_out=4` was live on that query,
  from the flaw in A2, but went unused for the same reason.)
- **Needed:** a data-only fix with existing facts.
  - Add `"then": "KickFollow"` to `punt.muff`.
  - Add a `kf.punt.muff` rule on `muffed: 1` (with `late_close`, `margin`, `kind_punt`, `turnover` for the late, close
    version).

### B2. Q4 4:34: the missed extra point (23-20); later 26-20

- **Events fired:** ExtraPoint only (`xp.miss`, score 1, no `then`); then the Kickoff.
- **Why silent:** `xp.miss` and `xp.good` have no `then`, so no analyst follow-up is asked after any try.
- **What a touchdown would do:** no fact names it.
  - The ExtraPoint query has `margin=3` (the kickers' lead) and `late_close`; snap events have `margin`, `margin_after`,
    `late_close`, `two_minute`.
  - A rule could infer "a touchdown wins it" from `margin` in [−6, −1] on the trailing side's snaps, but none does: no
    line in the data says a touchdown wins, ties or takes the lead.
  - On the final drive (down 26-20, 1:50 left) the set-ups said "down six" and "No choice for New York", never that a
    touchdown wins it.
- **Needed:**
  - `"then": "KickFollow"` on `xp.miss` plus a `kf.xp.miss` rule (existing facts: `made`, `margin`, `late_close`).
  - A **new fact** for what a touchdown does now, from the offense's view (e.g. `td_result`: 1 takes the lead / wins,
    2 ties, 3 not enough). The rule could test `margin` directly, but the fact is clearer, typed (an enum, Phase 1a),
    and usable on every snap and kick event.
  - New lines using it.

### B3. Q4 8:02: "On fourth and one, I'd want a quarterback sneak"; then "Right call from Pittsburgh"

- **Events fired:** Decision (`dec.short.own`, score 4, variant 1 states the sneak preference), PlayCall, Result,
  Analyst (`an.fourth.go.made`, score 10, top), AnalystMore.
- **Memory:** `dec.short.own` writes **no** memory (no `set`, no `setup`). The payoff mechanism (`setup` kind / `pays`)
  exists and is used eight ways (`pa_call`, `punt_call`, `stop_call`, `plan_run`, ...), but not here.
- **Two snags:**
  - `set` and `setup` belong to the rule, not the variant, and only variant 1 states a preference. So the rule would
    have to be split, which this session couldn't do.
  - The payoff needs to know what was called: `sneak`, `qb_keep`, `kind_pass` and `kind_run` already exist on the
    Analyst event.
- **Needed:**
  - Split the preference variant into its own rule with `"setup": {"kind": "want_sneak", "who": "off"}`.
  - Add payoff rules (`"pays": "want_sneak"`) on `going_for_it: 1` with `kind_pass: 1` / `sneak: 1` and `first_down`
    ("Not the sneak I wanted, but they got it"; "There's your sneak").
  - Existing facts suffice; no new fact or event.

### B4. Postgame: no turnover callback, no player of the game

- **Postgame events:** GameEnd (`seg.end.*`, then SegmentFollow), SegmentFollow (`seg.end.analyst.*`), Story (`final.*`,
  each team's season), Elsewhere.
- **Facts on GameEnd/SegmentFollow:** `has_pass_leader`, `has_rush_leader`, `has_rec_leader`, `margin_abs`,
  `points_total`, `quarter`, `tied_now`/`overtime`, plus tokens for each leader's name and line (`rec_leader`,
  `rec_line`, ...).
  - **No** leader yards as facts.
  - **No** turnover margin; the booth tallies giveaways per team, but they reach only Note.
  - **No** fact for the pregame analyst's take: the booth keeps it as `open_take_` and uses it only in-game (`cb_turnover`,
    `cb_careless`; `cb.careless` did fire at Q1 3:25).
- **Why nothing specific:**
  - At SegmentFollow, `seg.end.analyst.pass`, `.rec` and `.rush2` all score 2.
  - The pick is least-recently-used, then a seeded roll, blind to size: Evans' 57 rushing yards beat Jimenez's
    **16 catches for 218 yards**.
  - Nothing could call back to "Turnovers", because no postgame fact carries the take or the turnover margin. The
    Skyline won it 2-1: the Forge threw an interception and lost a fumble; the Skyline muffed a punt.
- **Needed:**
  - **New facts** on GameEnd and SegmentFollow: each leader's yards (`pass_leader_yds`, `rec_leader_yds`,
    `rush_leader_yds`, and catches), the turnover margin and who won it, and the pregame take (`open_take`, an enum:
    turnovers, defences, ...).
  - Possibly a new **`PlayerOfGame`** event, or a `star_*` fact set naming the game's best performer by a public score.
  - New rules: "the turnover battle went the Skyline's way and they still lost"; "Jimenez, sixteen catches, two hundred
    and eighteen yards".

## Other bugs noticed along the way

1. **The three-out detector counts a muffed punt the kickers recover** (Forge, Q4 2:43) as the punting team's
   three-and-out. After the muff the drive isn't reset either (`drive_.team` unchanged), so the next Forge drive
   continues its snap count. See A2.
2. **`ordinal_words` prints bare digits with no suffix from 40 up** (latent; see A3).
3. **Q3 0:59, "Quick to Evans toward the left sideline":**
   - The ball was thrown to Goldmont and caught by Evans (`caught_by_other=1`).
   - `call.pass.quick_side` doesn't exclude `caught_by_other`, so it calls a throw to the wrong man; the analyst then
     treats it as a contested catch.
   - `call.pass.caught_by_other` exists, but this rule won.
4. **Caught by another, three times for one back:** three of the Skyline's 17 completions were caught by someone other
   than the intended receiver (Q3 0:59, Q4 4:14, Q4 3:56, all by Evans). This may be normal for the sim's tips and
   deflections, but it looks high enough to check the frequency in a tuning run.
5. **Momentum, GameEnd, SegmentFollow and Elsewhere queries carry no `clock` fact,** so a rule can't use the time there
   (e.g. a momentum line that means something different with ten minutes left than with two).
6. **`more.late.trail` was again the top candidate at Q4 8:02** (resting then). Once A1's clock condition is added,
   check `max_per_game: 2` still leaves it room late.

## Summary tables

### Part A

| Item | Rule id | Root-cause class | Proposed fix (one line) | Phase |
|---|---|---|---|---|
| A1 Q4 14:17 "fourth quarter running out" | more.late.trail | rule conditions | Add a clock limit (e.g. 6:00) to rules whose words mean the end; leave `late_close` as is | standalone |
| A2 "two three-and-outs in a row" | kf.three_out (detector booth.cpp:3197) | hand-coded detector | Reset the count on every drive that isn't a three-and-out punt, and on a recovered muff | 5e (or standalone first) |
| A3 "his 40th touchdown pass" | ang.milestone.career (`big_ordinal`) | token formatting | Make `ordinal_words` complete past 39 and let `big_ordinal` fall back to it | standalone |
| A4 "Fourteen unanswered" after the fumble | note.run (`note()` booth.cpp:3441) | rule conditions (+ missing fact) | Skip or reframe the run note when the run team just gave the ball away | standalone |
| A5 "stops the Skyline cold" on a return | mom.over | hand-coded detector | Add a cause fact; key "stops cold" to a stop; say a score's swing with the score | 5e |
| A6 "catches it over Thackham! No gain." | call.pass.contested.cov v3 | rule conditions | Gain or excitement floor; a calm sibling for short contested catches | standalone |
| A7 Evans' rushing on wiped plays | res/analyst tallies (`today_facts`) | other: not a bug | None: wiped plays count for no one; the −4 was a catch; 41-on-11 includes that snap | n/a |
| A8 "head coach Ted Dalward" | coach.record | data/names | Put staff through the team's surname sound-alike check | standalone (management) |

### Part B

| Moment | Why silent | What's needed |
|---|---|---|
| B1 Q4 2:43 muffed punt | `punt.muff` outscores `punt.any` and has no `then`, so KickFollow is never raised; no rule tests `muffed` | New rule with existing facts (`muffed`, `late_close`, `margin`) + `then` on `punt.muff` |
| B2 Q4 4:34 missed extra point; 26-20 later | Try rules have no `then`; no line or fact says what a touchdown does now | Rule with existing facts for the miss; a **new fact** (`td_result`: lead/win, tie, not enough) and lines for the late snaps |
| B3 Q4 8:02 Harmon's sneak preference | `dec.short.own` writes no memory; `set`/`setup` are per rule, not per variant | Split the variant into its own rule with a `setup`; payoff rules on existing facts (`sneak`, `kind_pass`, `first_down`) |
| B4 Postgame thesis and player of the game | GameEnd/SegmentFollow carry no leader yards, turnover margin or pregame take; the three leader rules tie and a roll picks | **New facts** (leader yards, turnover margin, `open_take`), perhaps a new PlayerOfGame event, and rules |

## Files

Only this report was written in the repo. The replay outputs, the scratch tool and its logs are outside the repo (the
session scratch folder).

## Fixed since (quick data fixes, 2026-12-09)

Data only, no code. Booth tests pass (52 cases). The golden set was updated with these fixes in 55fc705 (20 of 21 games
changed, 3,309 of 11,871 lines; most of that is knock-on: once one line changes, the rotation and rolls after it change
too).

- **A1:** a clock cap went on the 14 `late_close` rules whose words mean the end of the game: six minutes for the
  analyst, angle, kick and timeout lines, and eight minutes for the two third-down set-ups. Each also got priority -1,
  so its score is unchanged. Across the golden games these rules said 67 lines before and 24 after. Before, 44 of
  those 67 came with more than the cap left; now none do. Week 14's Q4 14:17 line is now `more.qb.day`.
- **A6:** both contested-catch calls now need a gain of at least 4 yards (83 golden lines before, 74 after). Week 14
  Q1 14:12 is now "Quick to McKenzie on the flat. No gain."
- **B1:** `punt.muff` now hands off to the analyst. There are two new rules: `kf.punt.muff`, and `kf.punt.muff.late`
  for six minutes or less in a close game. Both fire in the golden set, week 14 Q4 2:43 being the late one.
- **B2, not done:** a missed-try follow-up can't play with data alone. The analyst only gets a follow-up when it fits
  in the time left before the next snap (`booth.cpp:1015`). The touchdown's own lines carry into the try and use that
  time up: none of 4 misses had room. Rules were written and then removed (only lines that play are kept). This needs
  a timing change in the kick handler plus the `td_result` fact.

## Fixed since (Session B1: detectors, ordinals, notes, small data fixes, 2026-12-09)

Booth tests pass (54 cases, two of them new). The golden set is **not updated**: it waits for Rob's go-ahead. 21 of 21
games change, 6,353 of 11,804 lines. Phase 1d (seeds per draw) isn't in yet, so every change moves the random draws
after it, even when the line itself is the same.

- **A2, three-and-out count:** it now counts drives in a row. The punt counts as before; any other drive end resets
  the team's count (`end_drive()`, called whenever the offense changes or a kickoff comes): a score, a turnover, downs
  or the half. A muff the kickers recover resets it and starts a new drive. New test "the three-and-out count"
  replays the report's Skyline drives: fires at Q3 6:20, not at Q4 4:30, not on the Forge's muff. Week 14 Q4 3:39 is
  now a plain punt call.
- **A3, ordinals:** `ordinal_words` is words for every number to 999 ("fortieth", "eighty-seventh", "two hundred and
  fiftieth"; 100-199 without the "one", as the old table had it: "hundredth", "hundred and twenty-fifth"), digits with
  the right suffix past that. `big_ordinal` uses it. New test covers 1-120, 40, 87, 250. Week 14: "his fortieth
  touchdown pass of the season".
- **A4, run note after a giveaway:** `note()` skips the scoring-run note when the team on the run gave the ball away
  on the drive that just ended. New Note fact `run_team_gave_it_away` (bool) for a later reframing line; no lines use
  it yet. Week 14 Q3 11:30: no run note.
- **Other bugs 3, caught by someone else:** 15 completion calls now need `caught_by_other: 0` (priority -1): in
  20-pass.json `call.pass.quick_side`, `.short.quick`, `.checkdown`, `.short.yac`, `.screen.route`, `.short.loss`,
  `.near.short`, `.near.first`, `.loss`, `.short.tackled`, `.third.conv.short`, `.third.conv.medium`; in 22-details.json
  `call.catch.down.forward`, `.hit`, `.crowd`. These are the calls whose lines throw to the catcher ("Quick to
  {catcher}", "{qb} to {catcher}", "{catcher} on {route}") and could win over `call.pass.caught_by_other`. Left alone:
  the touchdown, fumble and fourth-down calls (`caught_by_other` can't say a touchdown or a turnover), catch-only
  calls (`call.pass.missed`, `.contested.cov`), and calls with a lower score, which never beat it. The call now
  takes most of these catches (28 golden lines before, 79 after), and with 4 wordings a game with 5 or 6 of them
  repeated one, so it got 4 more. Week 14 Q3 0:59: "Deanbrook throws for Goldmont... Evans grabs it instead."
- **Other bugs 5, clock facts:** `clock` (seconds left in the quarter) on Momentum, GameEnd, SegmentFollow and
  Elsewhere. It's also set on the other events that share the segment facts: QuarterEnd, Halftime, SegmentStats 0,
  TwoMinute 120, GameOpen and OpenStakes 900. No line uses it yet.
- **Other bugs 6, `more.late.trail`'s limit:** in the golden set it said one line in the last six minutes (week 14 Q4
  5:59), and no game reached its `max_per_game: 2`. Unchanged.
- **B3, the sneak preference:** the line is its own rule, `dec.short.own.sneak`, with a `want_sneak` setup. It needs
  fourth and one (the loader refuses two rules with the same conditions) and has priority 2, so on fourth and one the
  more specific rule wins. Code: the `want_sneak` setup gives `payoff_sneak` on that fourth-down snap. Payoffs
  (77-payoffs.json): `payoff.sneak.ran` (a sneak for the first down) and `payoff.sneak.threw` (a pass for the first
  down). Week 14 Q4 8:02: "I'd want a quarterback sneak", then "Not the sneak I wanted, but the Forge got it. Birchland
  threw it on fourth and one, and the chains move." (the final replay draws the other wording: "I'd have run the
  sneak. The Forge threw it instead, and it worked.")

## Fixed since (Session B2: momentum cause, the post-score window, postgame facts, 2026-12-10)

Booth tests pass (56 cases). Built on Phase 1d/1e (seeds per draw, commit only what plays), so the golden diff is
small; see the last point for the numbers after the full-name coin fix. The golden set is updated with B2.

- **A5, momentum cause:** new Momentum facts `mom_cause` (what the side the note names did last since the previous
  note: a score, a takeaway, a stop forced (a punt, downs or a missed field goal), a big play of 20+ yards) and
  `mom_cause_ago` (plays since). `mom.over` is split: `mom.over.stop` ("stops them cold", a stop or a takeaway in the
  last two plays), `mom.over.score` (a score in the last two plays: the touchdown, the try, the kickoff), and the
  generic `mom.over` keeps the two lines that fit any cause. In the 20 tune games: 4 stop lines, 2 score lines, and 18
  generic notes (no stop, takeaway or score in the last two plays). The note's timing (one record late, the sim's meter) is
  unchanged. Week 14's Q2 6:06 note no longer fires since 1d (its chance roll), so there is no before/after there.
- **B2, the missed extra point:** the post-score window: on a try, the analyst's room runs 40 s past the try's line,
  so the touchdown's lines no longer use it up. `xp.miss` hands off to `KickFollow`, with `kf.xp.miss`,
  `kf.xp.miss.late` (six minutes or less, close), `kf.xp.miss.three` (now up three: a field goal ties) and
  `kf.xp.miss.short` (still down one). New fact `td_result` on every snap and kick event: what a touchdown and the
  kick would do for the offense (lead, tie, not enough). Four two-minute `ClockNote` rules use it, once a game each:
  `clock.td.wins` (down 4-5), `clock.td.six`, `clock.td.ties` (down 7), `clock.td.short` (down 8). Week 14: Q4 4:34
  "Think about what that does. The Skyline only need a field goal to tie it now, not a touchdown."; on the last drive
  "They need a touchdown. Get it, make the kick, and they're ahead."
- **B4, postgame:** new GameEnd / SegmentFollow facts `pass_leader_yds`, `rush_leader_yds`, `rec_leader_yds`,
  `rec_leader_catches`, `to_margin` (the winner's) and `open_take`. Seven rules: big days (`seg.end.analyst.pass.big`
  350+, `.rush.big` 130+, `.rec.big` 150+), the turnover battle (`.to.won` by 2+, `.to.lost`), and the pregame
  turnovers take proved right or wrong (`.take.right`, `.take.wrong`; not heard in the golden games). Week 14: "The
  Skyline won the turnover battle and still lost. You don't see that very often." Only one postgame analyst line
  plays, so Jimenez's 218 yards still go unsaid there; no PlayerOfGame event was added.
- **The full-name coin (fixed after B2, Rob 2026-12-11):** off the field a man is named in full about half the time
  by `coin()`, which hashed the game's running line count, so any line added or dropped earlier flipped later coins
  (the 5 far-off changes, up to 71 plays away). It is now a draw keyed like the city turn: the record, the event, the
  follow-up depth, the man and his place among the names drawn on the line. On its own it changed 108 golden lines,
  each a full name for a surname or back. With it, B2's diff is 50 lines: 44 the new rules' own and 6 the next line's
  team name form. The golden set is updated with both (152 lines in 21 games).

## Fixed since (week 10 review, Sol at Skyline, 2026-12-12)
Rob's review of `docs/booth-scripts/latest-game-w10.txt` (from another session), fixed on his word:
- **Downs at the goal line (the sim, a bug fix):** a 6-yard run on second and goal at the 6 stopped at the 1 and was
  given a first down. The game counted the yards past the 1 toward the line to gain; now only a touchdown makes it in
  goal to go (rulebook 19). This changes how games go from the first time it happens, so the golden games and the
  week 10 game play out differently after it (week 10 is now Skyline 19, Sol 17).
- **"They" across a play or after both teams:** a pronoun now needs the line it points back to on the same play and
  naming only that team ("They lead seven to three" on the kick after a line about the other side; "a lineman for
  them" after "Miami made them pay"). "{qb} and {off.s}" is now "{qb} and the {off}" (no "Lockton and they"); the
  kickoff set-up names the team ("The Sol deferred at the toss").
- **A man who's out:** the quarter-end follow-ups skip a leader who's been ruled out (`pass/rush/rec_leader_out`).
- **Wrong or misleading lines:** "no timeouts, so they can run it and still stop the clock" (that line now needs a
  timeout: `clock.off_timeouts.run`); "Punt it" on fourth and goal in field-goal range (`dec.long.late.punt`, not in
  range); "no time to take a sack" after a catch for a loss (reworded); "First and goal at their own fourteen" (the
  goal-line set-up's defense clause is its own sentence, so the own-side rewrite no longer reads the defense as the
  owner); short catches that read as runs ("lunges", "fights forward", "stretches": now "makes the catch and ...");
  "Down at the Sol forty" twice in a row (the catch-and-run calls give the gain, the result gives the spot).
- **Tone:** "still moving" only after a first down, once a game (`tally.drive.moving`); no "everything is going their
  way" when two scores down in the last two minutes (`mom_decided`); a season high in the first half says the second
  half is still to come, not "a quarter or more" (`ang.season_high.an.half`).
- **Not the booth, not fixed:** the Sol ran a play with 18 seconds left, up 11 with the Skyline out of timeouts,
  instead of kneeling (the sim's clock management); the Skyline head coach Ted Dalward shares a surname with their
  receiver Keante Dalward (management's name generator).
