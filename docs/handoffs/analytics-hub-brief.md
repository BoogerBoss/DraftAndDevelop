# #14 build brief: the data hub, game-day advice and tidbits

_Written by the design session, 2026-11-25, after Rob approved #14 (e991525). Design:
`docs/design/proposals/14-analytics-department.md`, mainly **Rob's answers (2026-11-25)** and **The data hub** D1-D7,
D2b. Summary: `docs/design/00-systems.md` #14. Every number is a placeholder to tune._

**Who builds what:**
- **Part A, the 3d session (sim):** a structured per-play record.
- **Part B, Management build:** season lines, models, metrics, tidbits, advice, AI valuation.
- **Part C, the UI session:** the hub screens in the ImGui window.

**Rules (as in every brief).**
- Claude writes all C++.
- The sim stays free of Unreal and management code.
- Commit only on Rob's word in your own session, with `git commit -- <paths>`. Never commit build output. Never push.
  Don't merge into main without Rob.
- Log every choice you had to make in your session's inferences file, and leave Rob a short summary.

**Not in scope:**
- Any 3D or Unreal screen. The hub is ImGui-only for now; no 3D match work on proto/ui.
- Analytics staff beyond **one director of analytics**. His department isn't modelled as people.
- An **analytics policy** for the head coach. It's dropped: in games he runs, he makes his own calls.
- Fog or noise on numbers. Every number is exact for every team.
- **Branded stat names** (DVOA, QBR, Next Gen, PFF and the like). Use the generic names in D3.
- New ratings. The GM's analytics scale is #44's existing `analytics` scale.
- Odds that vary by the department's quality. The **director's quality changes only how insightful his tidbits are**.
- Something that seems to need one of these: note it, skip it, and ask Rob.

## The approved design in one screen
1. **Numbers are facts.** Every stat and metric is counted exactly from sim events, for every team. **WAR's range is
   fixed**, the same for everyone.
2. **The data hub: one screen with two areas.**
   - **Stats** (traditional): box scores, game logs, splits, leaders, records, team stats and ranks.
   - **Advanced:** D3's catalogue, a player card, a team dashboard, leaderboards and the Tidbits list.
   - **Shown as:** each metric's number plus a **percentile bar** (D2b). Players rank against qualified players at
     their position, teams against all 32. Red is low, grey the middle, blue high, flipped where lower is better.
     Each metric carries a band tag: Skill, Production or Luck. Style metrics use a neutral colour.
   - **The team dashboard** uses the same bars.
   - **Filling in:** in week 1 the hub opens on last season's numbers, with a toggle to this season. A metric below its
     sample threshold is greyed and unranked.
3. **Tidbits** from the director:
   - in the weekly opponent scouting report, on the opponent;
   - in your weekly practice report's Tendencies section, on you;
   - Scouting and Contract tidbits on player pages and in searches.

   They have tags (Game plan, Self-scout, Scouting, Contract, Regression) and no to-do items. His quality, which is
   his fit × the film and analytics facility, sets:
   - how many tidbits there are (about 2 to 5 a report);
   - how well they're picked;
   - how often he mistakes Luck for Skill;
   - how much context he gives.
4. **Game-day advice comes only from the director.** It covers 4th downs, 2-point tries, timeouts and challenges, and
   gives one suggestion with exact numbers: win probability for each option and the chance of converting. A setting
   turns it on or off. **No director means no advice and no tidbits**; the hub still shows every number.
5. **Public win probability and EPA** for everyone: a WP graph in the game and the recap, and key plays ordered by WP
   swing.
6. **AI GMs value players through their analytics scale.**
   - Analytics GMs weigh Skill metrics and WAR.
   - Old-school GMs weigh box-score production.
   - So a lucky season sells high and an unlucky one buys low.
   - The analytics writer (#55) publishes his own tidbits from the same public numbers.

## Where things are today
- **Per-game totals in the sim (main):**
  - `Game::player_line(team, person)` returns a `StatLine` (passing, rushing, receiving, defence, snaps, returns).
  - `kicker_line` / `punter_line` give the kicking and punting lines.
  - `Game::style(team, person)` returns the `StyleLine` (#74).
  - `TeamStats` holds team totals.
  - The rest of the 2026-11-25 work (kicks, returns) may still be uncommitted in the 3d session.
- **No per-play data in structured form.** `Game::log()` is `PlayLog{quarter, clock, offense, down, distance,
  yardline, text}`, text only. Each play's `PassReport` (passplay.h) holds everything the metrics need, but nothing
  keeps it after the play.
- **The bridge from sim to management** (`mgmt/src/sim_bridge.cpp`, `SimBoxScore`, `SimEngine::boxes`) lives only on
  **proto/ui**. Management's branches keep `StyleStats` per player-season but get games from the bridge only there.
- **No win-probability or expected-points model exists** in sim or management.
- **Order matters:** Part B needs the bridge and Part A's record on the same branch. See "Order" at the end.

## Part A: the 3d session (sim)
**A1. A structured play record.** Keep one `PlayRecord` per snap on `Game` (`Game::plays()`), filled where the
`StatLine`s are credited, so the two always agree. Fields:
- **Situation before the snap:** quarter, clock, offense, down, distance, yard line, score for each side, timeouts
  each, home/away.
- **The play:** kind (pass, designed run, scramble, sack, kneel, spike, punt, field goal, extra point, two-point try,
  kickoff), personnel and formation id, box count, rushers sent, blitz yes/no, coverage family (man/zone, shell).
- **People** (person ids, −1 if none): passer, intended receiver, ball carrier, tackler(s), the defender
  covering the target (`covered_by`), the first pressurer, sacker, interceptor, forced-fumble player, kicker,
  returner.
- **Pass detail:** air yards, time to throw, pressured, separation at the throw and at the catch, contested, dropped,
  throwaway, which read he threw on, a blind throw, completed, yards after catch.
- **Run detail:** yards before and after contact, missed tackles (by whom), bounced outside, stuffed (no gain or
  loss).
- **Line:** for each offensive lineman, whether he still held his man at 2.5 s (`rush_held_25`). For each rusher,
  whether he beat his block within 2.5 s.
- **Routes:** which eligible players ran a route this snap (needed for yards per route run).
- **Result:** yards gained, first down, touchdown, turnover, penalty (accepted, on whom), the next situation.
- **Kicks:** distance, made, the kick's net, inside the 20, touchback, the return's yards.

The record must be **compact**: ints and small floats, no strings, so a season of 272 games stays cheap. Report the
bytes per play. Add a test that, for every game, the records add up to the `StatLine`s and `TeamStats`.

**A2. Nothing else.** No models and no metrics in the sim. Management fits and computes them.

## Part B: Management build
**B1. Season lines.**
- Add up the `StatLine`s into per-player and per-team **game logs and season lines**: this season, past seasons,
  career, beside #74's `StyleStats`.
- Keep a team's **splits** from the play records: home/away, quarter, down, red zone, 3rd down by distance, by
  opponent, wins/losses.
- Keep the play records for the current season only, plus last season's (tune). Older seasons keep lines and splits.
  Report the save-size cost.

**B2. The models**, fitted offline from the sim like everything else.
- **Expected points** by down, distance, yard line (and time and score near the half's end).
- **Win probability** by score difference, time, possession, field position, timeouts and the pre-game spread.
- **Expected completion**, **expected rush yards** (from box count and the line's state), **expected YAC**, and
  **field-goal make %** by distance and weather.
- Fit them with a tool in `tools/` from a large batch of sim games, and ship the result as data
  (`data/analytics/models.json`). Rerun the fit whenever the sim is retuned, and record which sim commit each fit is
  from.
- These are **the** numbers: exact, the same for everyone, never shifted by the director's quality.

**B3. The catalogue as data** (`data/analytics/catalogue.json`). Each metric has:
- a generic name (D3) and a formula id;
- its group (Passing, Rushing, Receiving, Line, Pass rush, Run defence and coverage, Kicking, Team, Coaching, Value);
- its band (Skill, Production, Luck);
- whether higher is better, or it's a style metric (neutral);
- its sample unit and threshold;
- tidbit templates for high and low.

Code the formulas in C++ against the play records and lines. Coaching means the decision review: 4th-down and
2-point calls against the model, timeouts, and WP gained or lost by decisions. Team includes adjusted efficiency
(EPA per play adjusted for opponents faced), expected wins and the luck index.

**B4. Stabilization harness.**
- For each metric, its year-to-year and split-half correlation over a long soak.
- Report: the measured band, and the sample at which it becomes reliable (that's the threshold).
- Rob sees the table before the bands are final. This is the research's gap 1.

**B5. Percentiles.**
- Every metric for every qualified player at his position, and every team against 32.
- Recomputed weekly, and on demand for the hub.

**B6. WAR.**
- Credit each play's EPA to the players by their role on the play, plus grades for linemen and coverage (the per-play
  grading, 00 §11).
- Measure against a replacement-level player at the position, and convert to wins.
- Show it with a **fixed** range (±, from the harness's split-half spread).

**B7. Tidbits.**
- **The picker:** take candidate tidbits from metrics where a player or team is in the top or bottom ~10 % with enough
  sample, and score them by how relevant they are:
  - this week's opponent and your open decisions (contracts, trades, free agency);
  - change over the last 4 weeks;
  - surprise.
- **The director's quality** (fit × facility) sets:
  - the count (about 2 to 5);
  - how far he sorts by relevance rather than by flash;
  - the odds he reads a Luck metric as Skill (drops the caveat);
  - whether he adds context (schedule, scheme).
- **Where tidbits appear:**
  - the opponent scouting report gets a Tidbits section;
  - the practice report gets a Tendencies section;
  - player pages and free-agency and trade searches get Scouting and Contract tidbits;
  - everything goes into one Tidbits log.
- **No director:** none.

**B8. Game-day advice (exact).**
- At each 4th down, 2-point try, timeout or challenge, give one suggestion with each option's WP and the conversion
  chance, from B2.
- Only if you have a director and the setting is on.
- In games the head coach runs, nothing changes: his game management rating and lean decide (00 §11).
- Expose the advice through `GameSession` so the UI and Unreal can show it later.

**B9. AI valuation.**
- In #9's player value (trades, free agency, re-signing), blend box-score production with Skill metrics and WAR by the
  GM's `analytics` scale: 1 = box score only, 20 = Skill metrics and WAR only. Tune the blend.
- **Soak check:** analytics GMs overpay less for Luck-band seasons than old-school GMs do. Show the gap in the report.

**B10. The analytics writer (#55)** publishes 1–2 public tidbits a week from the same numbers. The hot-take host
quotes box scores.

**B11. Exports and soak rows.**
- League leaders.
- A metric table with bands and thresholds.
- Tidbit counts by director quality.
- The AI valuation gap.
- The decision review for every head coach. This also feeds #97 later.

## Part C: the UI session (ImGui window)
- **C1. Data hub screen,** its own menu entry, with **Stats** and **Advanced** tabs. League → Stats and leaders fold
  in.
- **C2. Stats:** box scores (per-player lines), game logs, splits, leaders, records, team stats and ranks. Sort,
  filter, saved views, this season / past seasons / career.
- **C3. Advanced:**
  - **The player card** (as in the mock-up shown to Rob, 2026-11-24): four blocks (Style, Efficiency, Value, Small
    sample), each metric's number, percentile bar and band tag, with a Game plan tidbit under it.
  - **The team dashboard** in the same layout: efficiency, tendencies, luck.
  - **Leaderboards** for any metric, with a minimum sample.
  - **The Tidbits list**, filterable by team, player and tag.
- **C4. Filling in:** last season's numbers in week 1 with a toggle; greyed and unranked below the threshold.
- **C5. Reports:**
  - the Tidbits section in the opponent scouting report;
  - the Tendencies section in the practice report;
  - tidbits on player pages.
- **C6. Game day:**
  - the WP graph and the key plays by WP swing in the recap;
  - the advice line ("Director: Go for it: 61 % to convert, WP 48 % → 52 %") with its on/off setting, in games you
    run;
  - the director-quality note, and "no director" states.
- **C7. Search filters** in free agency and the trade finder by any stat or metric.
- Add each screen to `ui-prototype-review.md` with how to try it.

## Order
1. **A1** (3d session, on main), then **B1–B5** (Management). B1 needs the bridge (on proto/ui) and A1 on the same
   branch: Management and UI must agree with Rob where the bridge lands. Recommended: get proto/ui's bridge into
   main (Rob's call) before B1.
2. **B6–B9**, while the UI builds **C1–C4** from B1–B5.
3. **C5–C7** with B7–B8; **B10–B11** last.
4. Each step: tests, a soak with 0 FAIL, the review and inferences files, a summary for Rob.

## Questions already answered (don't re-ask)
- Director only, exact, on/off. No policy for the head coach. A fixed WAR range. No director means no advice and no
  tidbits. Public WP and EPA. The hub as drafted, with percentile bars on both cards. AI valuation by the analytics
  scale.
