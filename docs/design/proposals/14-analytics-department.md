# #14 Analytics department — proposal

_Status: **approved by Rob 2026-11-25** (written 2026-11-18, refreshed 2026-11-24; data hub 2026-11-24; see Rob's answers). The Refresh section fits it to what's
been approved since (#9, #13, #24, #30, #44, #52 merged in, #55, #72, #74, #89, the consistency review) and
**simplifies it**; it **overrides the older sections where they differ**. Group 8. Every number is a placeholder to
tune._

## Refresh (2026-11-24)
**What's still true:** nothing of the department is built. The sim still has no win-probability or expected-points
model and **no challenge logic**; 4th downs use a fixed go grid scaled by the head coach's aggression. The GM's
**Analytics ↔ Old school** scale now lives on the person (#44) and is read for production weight, small-school trust
and trading down.

**A1. One kind of analyst (simpler).** Drop the two assignments (game / personnel) and the two qualities G and P.
The department is a **director of analytics plus 0–3 analysts**; **department quality** is their average fit for the
work, the director counting double, × the film and analytics facility. Each output reads the ratings it needs from
that same group (game-day odds: game management; tendencies: game preparation; charting and the model report:
scouting; contract value: cap management). No new ratings (Q1, unchanged).

**A2. Staff loop (#13, approved).** Analysts use staff morale, the market, clinics with odds, inflow and the ladder
(analyst → director → assistant GM). "Forced to follow the analytics chart" is a control reason for an old-school head
coach, with a short morale part and a lasting reason on his tie with you (#13 S2).

**A3. One analytics scale (#52 merged, #44).** Everything the GM's Analytics ↔ Old school scale does is one list on
#44's person: production weight and small-school trust (#9, #44, built), trading down (#44), **department size, the
club's game-day lean, the model report's weight on boards, coach hiring openness** (section 6). #9's production weight
and section 6's model-report weight are **one mechanism**: how much the AI's view trusts the model and charted data.
#18's rule-change reactions read the same scale (consistency review 28).

**A4. Numbers in game-day advice** stay numbers (consistency review 18 and 19): public-model probabilities are a #24
carve-out, and game-day advice is its own #30 kind (the estimate is the value; its factors stay + / −).

**A5. Opponent tendencies read #74.** The tendency section of the opponent report shows the opponent's game-plan dials
and play-calling habits (#74) as words, sharpened by department quality. The self-scout report shows yours.

**A6. Contract value joins #72.** Section 5's "model's fair value" is not a second number: it's the **analytics line
inside your staff's grade of an offer** (#72), so one grade, with the department sharpening it.

**A7. The analytics writer (#55)** is a reporter, not your staff: his grades are public and his own. Your department
never leaks to him.

**A8. Challenges need the sim.** The challenge advice waits for the 3d session to build challenge logic (rules hold 2
a game); everything else can be built without it. A sim request goes in `sim-integration-notes.md`.

**A9. Difficulty (section 7)** stays as written for now and is reviewed with **#51 difficulty**.

**A10. Words.** Openness and your policy are settings and words (#24), never numbers; department quality shows as the
4-block meter on its outputs.

### Questions (refreshed; these replace the old list at the end)
1. **One kind of analyst** (a director plus 0–3 analysts, one department quality), built on existing ratings?
2. **Game-day advice:** the head coach suggests by default, with a setting to switch to the director of analytics;
   only one suggestion is ever shown, with numbers (win probability and the chance of converting)?
3. **Public win probability and EPA** for everyone (a graph in game and in the recap, key plays ordered by win
   probability swing), while the matchup-specific odds behind each decision are as good as your department?
4. **Charted stats** (air yards, pressure rate, yards after contact …) for the whole league need at least one analyst;
   opponents you've played are always charted?
5. **Reports:** a self-scout report (your predictability) and a model report on prospects (production and
   measurables, blind to character), both reports, not duties or a new board?
6. **Your analytics policy** (Never · When the edge is clear · Always) for the head coach's game-day calls, with a
   morale and tie cost for an old-school head coach made to follow it?
7. **One analytics scale on the GM** holding everything (A3)?

### Rob's answers (2026-11-24)
1. **Staff: one director of analytics.** Assume he runs an analytics department under him (not modelled as people).
   Department quality = the director's fit for the work × the film and analytics facility. Overrides A1's "0–3
   analysts" and section 1's analyst roles; charted league-wide stats (Q4) then come with the director.
2. **Game-day advice: research first.** Rob asked for a research run on the analytics and advanced metrics used and
   referenced in pro football and applicable other sports before deciding.
   Research done: `docs/research/football-analytics-metrics.md`.
3. **Advanced player and team stats** (Rob, 2026-11-24): "advanced metrics for players like aDOT, WAR, DVOA etc. I want
   the analytics hub to be actually interesting and potentially useful", e.g. "this QB's average air yards is lowest in
   the league so they check down a ton". Then: a full player and team **data hub** (below, D1–D7).

### Rob's answers (2026-11-25)
- **Game-day advice (old Q2):** "only the director of analytics, no head coach, always accurate; analytics shouldn't
  be a chance department; toggleable on and off." The advice comes only from the director of analytics, never the
  head coach. Its numbers are always the true odds, whatever the department's quality. A setting turns it on or off.
  Overrides A2 and section 3's quality-dependent odds.
- **Public win probability and EPA (old Q3):** yes.
- **Data hub (Q8–12):** yes, as drafted with D2b's percentile bars.
- **AI GMs value players by their analytics scale (Q13):** yes.
- **Team dashboard:** yes, the same percentile bars as the player card (teams against all 32; style metrics neutral).
- **Analytics policy (old Q6): dropped.** "When I am simming, he will do what the head coach wants." No standing
  order to the head coach. In games he runs, his own game management rating and Aggressive / Conservative lean make
  the calls (00 §11). This matches the rest of the game: you choose who calls plays and set the game plan's focus,
  but never script his game-day decisions. Overrides A2's policy and section 3's morale and tie cost.
- **One analytics scale on the GM (old Q7): approved.** It's #44's existing analytics ↔ old school scale, not a new
  rating. Everything it does goes in one list (A3).
- **The director's quality** sets only **how insightful his tidbits are**: how many there are (about 2–5 a report),
  how well they're picked for this opponent and your decisions, how often he mistakes luck for skill, and how much
  context he gives. Game-day odds are always exact.
- **WAR's range is fixed**, the same for everyone (overrides D5's "WAR's range narrows with quality").
- **No director:** no game-day advice and no tidbits; the data hub still shows every number.
- **#14 approved 2026-11-25.**

## The data hub (draft 2026-11-24, after the research; Rob's direction)
Rob 2026-11-24: turn the analytics review into a **full player and team data hub** with **two separate areas**, one for
**stats** (the traditional ones) and one for **advanced metrics**; open to you all the time, **filling in as the season
goes**; the **weekly opponent scouting report** carries tidbits on the opponent, and **your own weekly practice report**
carries tidbits on your team, calling out tendencies.

**The data is mostly already there.** Every pass and run the sim plays fills a `PassReport` with air yards, throw depth,
time to throw, separation at the throw and at the catch, who pressured and when, each lineman's state at 1.5 s and
2.5 s, yards before contact, missed tackles by defender, box count, which read he threw on, blind throws, drops,
contested balls and more. #74's style stats already keep a few per player per season (throw depth, time to throw,
missed tackles, yards before contact). What's missing is **adding them up and saying what they mean**.

**D1. Numbers are facts; tidbits are the director's judgement.** Every stat and metric is counted exactly from sim
events, for every team, like the box score: no fog on the numbers and no staff needed to see them. The director of
analytics' quality changes **what he tells you about them** (D5). This replaces old section 4's noise on charted stats
and Q4's "needs an analyst".

**D2. The hub: one screen, two areas.** Its own place in the menu (**Data hub**, with League → Stats and leaders
folded into it; final placement with the UI build). Both areas share the shared table (6d): sort, filter, saved views,
any player or team, this season, past seasons, career.

| Area | What's in it |
|---|---|
| **Stats** (traditional) | Box-score stats for players and teams: passing, rushing, receiving, blocking (sacks allowed), defence, kicking, returns; **game logs**; **splits** (home / away, by quarter, by down, red zone, 3rd down by distance, vs each opponent, wins / losses); **leaders**; **records** (with #16's history); team stats and ranks (points, yards, turnovers, 3rd-down and red-zone rates, penalties, time of possession) |
| **Advanced** (metrics) | The catalogue in D3 with **league rank**, **band** (Skill = stable, Production = mixed, Luck = tends to even out) and a **sample bar**; **player card** (each metric as its number plus a **percentile bar** against qualified players at his position, and its band tag; see D2b); **team dashboard** (three blocks: efficiency, tendencies, luck); **leaderboards** for any metric with a minimum sample; **Tidbits** (every tidbit from both reports, filterable by team, player and tag) |

- **D2b. Percentile bars (Rob 2026-11-24, replacing the "what happened / what to expect" toggle).** Every metric on
  the player card and team dashboard shows **the number, its percentile** (players: against qualified players at his
  position; teams: against all 32) **and a short coloured bar** (red low, grey middle, blue high). Where lower is
  better (time to throw allowed, drops, pressures allowed, sacks per pressure faced) the percentile is flipped so a
  high percentile always means good. The **band tag** (Skill / Production / Luck) sits beside each bar so a luck-driven
  99th percentile is labelled as luck; the director's tidbits carry any "expect it to drop". Below the sample
  threshold: the number greyed, no percentile, no bar.
  **Style metrics** (aDOT, deep-throw rate, time to throw, scramble rate, early-down pass rate, pace, blitz rate,
  personnel use) show their percentile in a neutral colour: high or low is a style, not good or bad. Mock-up shown to
  Rob 2026-11-24: a QB card in four blocks (Style, Efficiency, Value, Small sample) with a Game plan tidbit under it.
- **Filling in as the season goes.** Week 1 opens with last season's numbers (a toggle switches to this season). A
  metric below its sample threshold shows greyed with "not enough data yet" and doesn't rank. The sample bars fill
  week by week; leaderboards gain names as players pass the minimum. In the offseason the hub shows the finished
  season, and the draft's prospects show only what college data gives (#2).
- **The same pieces** appear on the player page (Stats tab: a Stats / Advanced pill) and the team page (Season tab).
- **Search filters.** Free agency and the trade finder can filter by any stat or metric ("aDOT above 9, pass-block win
  rate above 85 %").

**D3. The advanced catalogue (generic names only; no branded stat names).** Bands and sample thresholds are
placeholders, fitted from our own sim (D7).

| Group | Metrics (band) |
|---|---|
| **Passing** | average depth of target (aDOT) (S) · time to throw (S) · throw-depth mix: short, medium, deep (S) · throws short of the sticks on 3rd down (S) · first-read rate (S) · completion % over expected (S) · sack rate and sacks per pressure faced (P) · risky throws (S) · interceptions per risky throw (L) · great throws (S) · EPA per dropback, success rate (P) · scramble rate (S) |
| **Rushing** | yards before contact (the line's) vs after contact (his) (P) · missed tackles forced (P) · rush yards over expected (P) · stuff rate (P) · explosive-run rate (L) · bounce rate (S) · light vs heavy boxes (P) |
| **Receiving** | target share (S) · yards per route run (S) · separation at the catch (S) · aDOT as a receiver (S) · yards after catch over expected (P) · contested-catch rate (L) · drop rate (L) |
| **Line** | rush win % allowed: still holding his man at 2.5 s (S) · pressures and sacks allowed (P) · stuff rate behind him (P) · line-combination splits (P) |
| **Pass rush** | rush win % (beat his block inside 2.5 s) (S) · pressure rate (S) · sacks per pressure (L) |
| **Run defence and coverage** | run stops (P) · missed-tackle rate (P) · targets and yards per coverage snap (P) · separation allowed (P) · passer rating allowed (L) |
| **Kicking** | field-goal points over expected by distance and weather (P) · net punt, punts inside the 20 (P) |
| **Team** | **adjusted efficiency**: EPA per play adjusted for opponents faced, offence, defence, special teams, pass and run (P) · success rate by down (P) · early-down pass rate, pace, blitz rate, box counts, personnel groupings (S) · **expected wins** from points for and against (P) · one-score record, fumble recovery % (L) · **luck index** (L) |
| **Coaching** | 4th-down and 2-point calls vs the model, timeout value over expected, WP gained or lost by decisions (the decision review) |
| **Value** | **wins above replacement (WAR)**: each player's share of his plays' EPA (by role on the play) plus grades for linemen and coverage, against a replacement-level player, in wins, with a range; **surplus value** (Rob 2026-12-01): his WAR in dollars (the league's market price of a win, from this season's contracts) minus his cap hit, a season and per game, for every player (your own and the league's, since both come from plays and public contracts); a team view sums a roster's surplus. Measured, not projected: the forward-looking surplus stays your staff's figure on #72's contract grade |

**D4. Tidbits in the weekly reports.** A tidbit is a short line on a player or team that stands out on a metric with
enough sample: **the number and rank**, **what it means**, and a **tag** (Game plan · Self-scout · Scouting · Contract ·
Regression).
- **Opponent scouting report** (weekly, with the coordinators' opponent report, 00 §11): a **Tidbits** section on the
  opponent. Examples: "Their QB has the league's lowest aDOT (5.2 yards): he checks down a lot, 41 % of his throws go
  to backs and tight ends, and he throws short of the sticks on 58 % of 3rd downs." · "Their QB is 31st in time to
  throw (3.1 s): four rushers can get there." · "They blitz 44 % on 3rd and long, 2nd most in the league." Replaces
  A5's separate tendency section.
- **Your practice report** (weekly): a **Tendencies** section on your own team, calling out what an opponent would see
  and what's changing. Examples: "We pass 71 % from shotgun with 11 personnel on 1st down: the 3rd most predictable in
  the league." · "Our left tackle's rush win % allowed has fallen from 91 % to 82 % over 4 weeks." · "We're 9–3 with
  6.8 expected wins and 5–0 in one-score games." Replaces Q5's separate self-scout report.
- **Elsewhere:** Scouting and Contract tidbits appear on the player page and in free-agency and trade searches ("Their
  backup RB is 2nd in yards after contact behind the 27th line in yards before contact: better than his 3.9 a
  carry." · "Our edge has 11 sacks but is 22nd in rush win % and 1st in sacks per pressure: expect about 7 next
  year.").
- Every tidbit is also kept in the hub's **Tidbits** list.
- **No to-do items.** Tidbits inform; nothing has to be answered.

**D5. What the director's quality does** (quality = his fit × the film and analytics facility, Rob's answer 1):
- **How many tidbits** (about 2 a report at low quality, about 5 at high) and **how useful**: a good one picks what
  matters for this opponent and your open decisions; a weak one picks what looks flashy.
- **Reading the band right.** A weak director sometimes reads Luck as Skill ("elite closer: 1st in sacks per
  pressure") and misses the caveat; a good one almost never does. Odds, not rules.
- **Context.** A good director adds schedule and scheme ("against the 4 weakest pass defences"); a weak one doesn't.
- **WAR's range** narrows with quality (it's his model). The numbers themselves never change.
- **Vacant job:** the hub keeps every number; the reports have no tidbits.

**D6. AI teams and the media.** AI GMs read the same numbers through their analytics scale (A3): analytics GMs weigh
Skill metrics and WAR in trades and free agency, old-school GMs weigh box-score production. So a lucky 11-sack edge is
overpaid by old-school teams and you can sell high. The analytics writer (#55) publishes his own tidbits from the same
public numbers; the hot-take host quotes box scores.

**D7. Build.** Mgmt adds the per-play data from `PassReport` (and the run and kick results) into per-player and
per-team game and season lines (extending #74's `StyleStats`); the catalogue as data (name, formula, band, sample
threshold, tidbit templates for high and low); the expected models (completion, rush yards, YAC, field goals) fitted
offline from the sim like WP and EP; adjusted efficiency; WAR; the tidbit picker. Sim asks (small): routes run per
receiver and the coverage defender per snap, if not already logged. A **stabilization harness** (research gap 1) sets
each metric's band and sample threshold from the sim's own year-to-year and split-half numbers.

### Questions on the data hub
8. **Numbers exact for every team**, with the director's quality changing only the tidbits (what he spots, whether he
   reads luck right)?
9. **Two areas in one Data hub**: Stats (traditional, with game logs, splits, leaders, records) and Advanced (D3's
   catalogue, player card, team dashboard, leaderboards, Tidbits)?
10. **Filling in:** last season's numbers in week 1 with a toggle; metrics below their sample greyed and unranked?
11. **Tidbits** in the opponent scouting report (on them) and your practice report (Tendencies, on you), replacing the
    separate tendency section and self-scout report; plus Scouting and Contract tidbits on player pages and in
    searches?
12. **The D3 catalogue**, including adjusted efficiency, expected wins, the luck index, the coaching decision review and
    WAR?
13. **AI GMs value players by their analytics scale** (Skill metrics and WAR vs box score), so you can buy low and sell
    high on luck?

### Suggested backlog items
- **Analytics in the owner's eyes:** an owner who wants (or distrusts) analytics as a goal kind, with #15.
- **"Key moments only" watching** (07 7.1): watch only the plays with big win-probability swings, once win probability
  exists.

## What exists today

**Designed (docs):**
- **Analytics as a department:** 02 #20 lists "analytics" among staff roles. 02 2c (staff roles table) and 02 #23
  say "Analytics department: later".
- **AI GMs' scale:** AI GMs have an **analytics ↔ old school** scale (03 #39, B9; 00 §13).
- **The facility:** a **film and analytics** facility, levels 1–5, for "game preparation, fog" (06 U5; 00 §14).
  Progression gives it a mental growth multiplier, ×0.95–1.08 (progression.md §5e).
- **Game-day decisions (07 V1; 09 Seg 3):** timeouts, challenges, 4th downs, 2-point tries, coin toss and onside
  kicks. In Play / Coach / Call-and-result you decide, and **the head coach shows a suggestion** (game management
  rating, Aggressive / Conservative trait); each can be set to "let the HC decide". In Sim the head coach decides
  everything.
- **Suggestions are the only staff-advice component** (09 6g). 08 X4's "2–3 dissenting views" were dropped.
- **Difficulty:** on-field difficulty means a **smarter opponent AI** (play-calling, game management, reads), in
  games you're involved in. It never touches your controls or ratings (07 V4; 00 §11).
- **Per-play grades:** every player graded each play, fogged for other teams; scouting unlocks them (07 G2, G2b, V3).
  Stats are exact but can mislead (02 F3).
- **Tendencies:** opponents read your tendencies; repeat a plan and you get read (04 P7). 04 A4 considered and
  **dropped "self-scouting" as a coaching duty**.
- **Later items:** "Key moments only" watching is later (07 7.1). Game priority suggestions are later (07 7.7).
- **Research:** the fm26 review (#57, rec 5) and genre review (11.1 win probability, 11.2 stats catalogue) both flag
  the missing department.

**Built (code):**
- **The scale:** `data/ai/philosophies.json` defines the `analytics` scale and a "Moneyball" label, but **no code
  reads the scale** (only `win_now`, `ruthless`, `aggressive`, `trades_picks`, `fa_spender`, `draft_lean` are read).
- **The facility:** `facilities.json` "film" (×0.90–1.12) multiplies fog band shrink (`health.cpp`) and install
  (`practice.cpp`).
- **The sim (`sim/src/game.cpp`):**
  - 4th downs use a fixed league "go grid" by field position and distance, its odds scaled by the head coach's
    aggression.
  - 2-point tries follow a 4th-quarter margin chart.
  - A weak game-management rating adds errors (`coach_errs`).
  - Timeouts are a simple late-game rule.
  - **There is no challenge logic**, though the rules hold 2 challenges a game.
  - There is no win-probability or expected-points model.
  - `TeamStats` carries situational counters (4th downs faced and gone for, 3rd downs by distance, 2-point tries,
    penalties by type).

**Missing:**
- Analytics staff.
- Win probability.
- An advanced-stats set.
- A use for the AI analytics scale.

## Principles
1. **Analytics informs; coaches coach.** Analysts improve **information** (decision odds, tendencies, charted stats,
   a model report). They never raise players' ratings or the game plan's quality directly; that stays with the
   coaches (04 A4).
2. **One suggestion per decision** (09 6g). Analytics sharpens the suggestion and its Why?. It never adds a second
   voice.
3. **Facts are public; judgements are fogged.**
   - A win-probability table built from game state is a public fact, like the score.
   - What a 4th-and-2 is worth **for this matchup** depends on fogged ratings, so its quality follows your analysts.
4. **Hidden numbers stay hidden.** Analysts show probabilities and stats, never true ratings.
5. **Same rules for AI teams**; the analytics scale finally does something.
6. **Difficulty never weakens your analysts.** It only changes how smart the opponent is in games you're involved in
   (07 V4).

## The design

### 1. Staff: roles and ratings (all from the 33)
| Role | Count | Primary ratings | Secondary | Paid like (#13 §4) |
|---|---|---|---|---|
| **Director of analytics** | 0–1 | Game management, Game preparation, Organisation | Scouting technique, mental, potential; Cap management | $0.25–1.2M |
| **Analyst** | 0–3 | by assignment (below) | Organisation | $0.06–0.3M |

- **No new rating.** These ratings already mean the right things:
  - **game management** (clock, 4th downs, challenges, 02 P9) = knowing the right call;
  - **game preparation** (opponent reports, reading and hiding tendencies, 02 P9) = tendency work;
  - **scouting** = judging players;
  - **cap management** = contract value;
  - **organisation** = coverage and workload (as scouts, 00 §8).
- **One pool, two assignments**, like scouts hired into college or pro roles (02 2a):
  - **Game analyst:** game management, game preparation. Covers game-day odds, tendencies and self-scout.
  - **Personnel analyst:** scouting technique, mental, potential, cap management. Covers charted stats, the
    model report and contract value.
- **The department's two ratings** (0–1, for the formulas below), each averaged over who holds that assignment:
  - **game quality G** = the director's and game analysts' fit for game work;
  - **personnel quality P** = the director's and personnel analysts' fit for personnel work.
  - Both × the **film and analytics facility** (the existing ×0.90–1.12).
  - The director counts double. Each analyst's share is reduced by workload when one analyst covers both
    assignments (×0.7).
- **Not a coaching duty.** Analysts sit in the front office (like scouts). They report to the director, and the
  director reports to you. Assignments are set on their staff page; there is no load bar.
- **Staff loop (#13):** they use mood, pricing, clinics (game clinic, scouting seminar), inflow (young entrants) and
  the career ladder (analyst → director of analytics → AGM).
- **Default team:** a director and 1 analyst. A new save generates them for every team according to its GM's
  analytics scale (§6).

### 2. Win probability and expected points (the league's models)
- **Two public tables** are generated **offline by the sim** from a calibration league run under the active rules
  preset. They are stored as data, like the grading calibration (research/per-play-grading.md):
  - **WP** (win probability): quarter and time left, score difference, possession, field position, down, distance,
    timeouts.
  - **EP** (expected points): down, distance, field position.
- **Public use:**
  - **win-probability graph** on the in-game stats (pause menu), the halftime "Our game" view and the Monday recap
    "Our game" (09 Seg 2–3);
  - the recap's **key-plays strip is ordered by WP swing**;
  - **EPA** in the stats catalogue (§4).
  A broadcast shows this, so it needs no staff.
- **Rule changes** (committee votes, #18) regenerate the tables. Until the next season's calibration, your
  department's **matchup model lags**: G sets how fast the estimates catch up (a placeholder: −30 % G for the first
  4 weeks after a big rule change).
- Later uses:
  - "Key moments only" watching (07 7.1) uses WP swing.
  - Power rankings (00 §16) may use the same model.

### 3. Game-day decision advice (when you play, coach or call)
**What is fogged:** the chance of each option working **in this matchup**. Examples: converting 4th-and-2 with your
OL against their front, a 52-yard field goal by your kicker in this wind, a challenge being won.

- **Estimate** = true chance + error, error SD = 12 points × (1 − G) (placeholder).
- **With no analytics staff**, the head coach estimates alone: error SD = 12 × (1 − his game management ÷ 20), and his
  Aggressive / Conservative trait tilts it.
- **The numbers** are the options' WP after success or failure (public table) × the estimated chance.
- **Decisions covered:**
  - **4th down** (go / punt / field goal) and **2-point tries**;
  - **challenges:** the replay booth's read of the chance a call is overturned, from G and the director's game
    management;
  - **timeouts and clock** (save or use, kneel, spike);
  - **onside kicks**;
  - **coin toss** (defer or receive).

**Who suggests (one suggestion, 09 6g):**
- **Default:** the **head coach** suggests (07 V1). His call blends his own instinct with the department's numbers,
  according to his **openness** (§5). The Why? on the suggestion shows the numbers as contributions, with the
  4-block meter for the department's confidence. Example: "Go: 47 % win probability vs punt 44 %; convert about 58 %
  (game analysts, ▮▮▮□)".
- **Setting** (Game tab, game day, 09 7a): "Game-day suggestions from: **Head coach / Director of analytics**". With
  the director chosen, the suggestion is the model's call, with the same Why?. Only one suggestion is ever shown.
- **No department:** the head coach's suggestion with his own estimate, no meter beyond "?" / 1 block.

**Decision report:**
- Every game-management decision (yours or the head coach's) is logged with the model's call.
- **Recap:** "4th-down decisions: 3 of 4 matched the model; about −2 % win probability on the punt at their 41".
- **Season:** a per-coach decision grade on the head coach's page (Duties and workload tab): "agreed with the model
  81 %, net about −0.4 wins". This uses the public tables, so it is a fact, not fogged.

### 4. The advanced-stats catalogue
A data file of stat definitions: name, source, formula and group, shown through the shared table (6d). Three
sources:

| Source | Examples | Who sees them |
|---|---|---|
| **Box score** (public, exact, 02 F3) | yards, attempts, completions, sacks, 3rd-down rate, red-zone TD %, penalties | Everyone |
| **Charted** (counted from sim events) | **passing:** air yards, YAC, time to throw, pressure rate faced, completion % over expected, EPA per dropback, success rate · **rushing:** yards before / after contact, broken tackles, rush yards over expected, explosive-run rate · **receiving:** targets, separation at catch, contested catches, drops, yards per route run · **OL:** pass-block win rate, pressures and sacks allowed, run-block win rate · **pass rush:** pass-rush win rate, pressures, hurries · **run defence:** run stops, missed tackles · **coverage:** targets, yards per coverage snap, passer rating allowed · **team:** EPA per play, success rate by down, early-down pass rate, 4th-down decisions vs the model, WP added · **special teams:** net punt, return EPA | **Your team: always.** Other teams: **opponents you've played, always** (your film); **the whole league with at least 1 personnel analyst** (charting); exact counts with a small noise by P (error ≤ 5 % at P = 0, 0 at P = 1) |
| **Grade-based** (07 G2) | grades by facet (pass block, coverage…), big-time throws and turnover-worthy plays, grade-based win rates | Your team: always. Others: **fogged as now** (07 G2b: scouting unlocks them); analysts add nothing |

- Every charted stat must come from an event the sim already logs or can log cheaply. The stat file marks each
  **built / needs sim event**. Today `TeamStats` covers the box score and some situational counters.
- **Where they show:**
  - League → **Stats and leaders**: an "Advanced" saved view (6d) and team ranks;
  - team page (6c) **Season** tab;
  - player page (6a) **Stats and history** tab, "Advanced" pill;
  - the recap's team comparison.

### 5. Fog and decisions off the field
| Output | Who | Effect |
|---|---|---|
| **Opponent tendencies** | game analysts | The coordinators' fogged opponent report (00 §11) gets a **tendency section** (formation and personnel run / pass split, blitz rate by down, favourite calls in the red zone). Accuracy follows G. It sharpens the report; plan quality stays with the game-plan holder (04 A4) |
| **Self-scout report** | game analysts | Your predictability by situation (the 04 P7 read opponents make of you), with a Suggestion ("you run 82 % from 12 personnel on 1st down"). A report, not a coaching duty (04 A4 dropped self-scouting as a duty) |
| **Pro fog** | personnel analysts | Charting adds a small weekly % scouted on league players, **capped at 60 % from data alone** (character, potential and hidden ratings need scouts). Misled by context the way stats are (02 F3: weak opponents, scheme) |
| **Model report on prospects** | personnel analysts | One more report in the player page's **Reports** tab (6a): a production-and-measurables projection (round range and comparables). Good on Production-based prospects. **Blind to character.** Overrates System products and small-school stats, as the visible profiles imply (02 2b; progression.md §3). Disagreements with the scouts are flagged (02 F11). Not a fourth board |
| **Contract value** | personnel analysts (cap management) | A "model's fair value" line in the **comparable contracts** drawer (09 Layout), with meter |
| **Facility** | film and analytics (06 U5) | Multiplies G and P (§1). Its existing effects (bands, install, mental growth) are unchanged |

### 6. In simmed games and the AI's analytics scale
**Openness** (0–1) is how much a head coach's own decision chart moves from the **conventional chart** (today's go
grid, which "already includes an average coach") toward the **model's chart** (the WP-best call with the
department's estimate):

**chart = conventional + openness × G × (model − conventional)**

- **Head coach openness** = 0.4 baseline. Adjustments:
  - Innovator +0.2, Aggressive +0.1, Conservative −0.2 (04 T1);
  - high learning +0.1 (02 #21, "keeps current");
  - plus the club's lean: on AI teams the **GM's analytics scale**, mapped to −0.2 … +0.3; on your team your policy
    (below).
  - Clamp 0–1.
  - His Aggressive / Conservative tilt still applies on top. `coach_errs` still adds game-management mistakes.
- **Your policy** (Game day settings, 09 Seg 3 "Game management" pill): **Follow the analytics chart: Never / When
  the edge is clear / Always**. These set the club lean at −0.2 / +0.1 / +0.6.
  - "Always" on a low-openness head coach gives a **control −** mood reason (#13).
  - Delegation never does anything stupid: late-game overrides (a field goal won't do when down 4+) stay.

**What the AI's analytics scale drives (1–20, 03 B9):**

| Area | Old school (1–6) | Middle (7–13) | Analytics (14–20) |
|---|---|---|---|
| Department | director only, or none | director + 1 analyst | director + 2–3 analysts; film facility upgraded sooner |
| Club lean on game day | −0.2 | 0 | +0.3 |
| Draft and pro boards | scouts only | model report weighted 10 % | model report weighted 25 % |
| Coach hiring | prefers low openness | — | prefers high openness |

- League-wide, 4th-down aggression rises as analytics GMs spread. This is a carousel and scheme trend for #18, not a
  scripted change.

### 7. Difficulty (07 V4; 08 I3)
- **On-field difficulty** applies only in games you're involved in (Play / Coach / Call-and-result). It sets a
  **floor** on the opponent's game-management chart:

  | Level | Opponent's floor |
  |---|---|
  | Easy | none (its own staff, errors as rated) |
  | Normal | its own staff |
  | Hard | at least openness 0.6, G 0.6 |
  | Brutal | the model's chart with G = 1 and no errors |

  This is the "smarter opponent game management" V4 describes.
- **Simmed AI-vs-AI games:** no difficulty effect.
- **Management difficulty** ("AI GM skill") is unchanged and adds no analytics knob.
- **Your department** is never weakened by difficulty.

## What you see
- **Game day:**
  - The suggestion box and its Why? (§3).
  - The **WP graph** in the pause menu's stats and on the halftime screen.
  - The jump-in context screen (07 G3) adds current WP.
- **Monday recap (09 Seg 2):**
  - "Our game" adds the WP graph and the **decision line** (§3).
  - The key-plays strip is ordered by WP swing.
  - The team comparison gains a few charted stats (EPA per play, success rate, pressure rate).
- **Game plan screen:** the opponent report's tendency section; a **Self-scout** pill (sub-row) with the report and
  its Suggestion.
- **Staff → People:** analysts listed with an "Analytics" filter; assignment (Game / Personnel) set on their page.
  The page uses the coach-page shape with its own rating groups and no duties tab (09 6b, as scouts).
- **League → Stats and leaders, team pages, player pages:** the Advanced views (§4). Fogged grade stats show the
  confidence meter as now.
- **Player page Reports tab:** the "Model" report (prospects and pros).
- **Comparable contracts drawer:** the model's fair value.
- **Head coach page:** decision grade (season) on the Duties and workload tab.
- **Front Office Handbook:**
  - Concepts: win probability, expected points, EPA, success rate;
  - Systems: analytics department, how game-day suggestions are formed.

## AI teams
- Every AI team has a department sized by its GM's analytics scale (§6). Same pool, same pricing (#13 §4).
- AI head coaches decide with the chart formula in §6, using their own G and openness.
- AI boards blend the model report by the scale (§6); the report carries its known blind spots, so analytics GMs
  draft more system products and old-school GMs miss more production gems.
- A GM change (#16) brings a new scale. A new analytics GM hires analysts in the next carousel.

## Interactions
- **#13 Staff loop:** pricing, mood (policy and control), clinics, inflow (young entrants), ladder.
- **#16 Your career:** the "4th-down decisions vs the model" record and the head coach decision grade can feed the
  résumé of head coaches (and owners' opinion of your hires).
- **#15 Owner model:** none directly. A meddling owner could later demand an analytics policy (a goal kind); not
  proposed now.
- **#18 Changes between seasons:** rule changes regenerate WP and EP; the 4th-down trend rises with analytics GMs.
- **#9 AI valuation:** the model report is one input to the AI's own scouted view, weighted by the scale.
- **#24 / #30:** probabilities are numbers with the meter; the analytics policy and openness are words or settings,
  never shown as a number.
- **07 7.1 "Key moments only"** and 07 7.7 game priority suggestions can later use WP.
- **03 R4 behavioural reputation:** none.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| League 4th-down go rate, 4th-and-1 in the opponent's half (calibrated today in the sim) | unchanged at middle openness; rises 5–15 points between all-old-school and all-analytics leagues |
| 2-point tries a team a season | 4–10 |
| Challenges a team a season; success rate | 8–20; 40–55 % (needs sim challenge logic) |
| WP calibration: predicted vs actual win rate per 10 % bin (calibration league) | within ±3 points |
| Win difference: department G = 1 vs none, same rosters | +0.2 to +0.6 wins a season (small: decisions are a margin) |
| AI departments by scale band | matches §6 |
| Teams' analytics spend | ≤ 3 % of the football staff budget on average |

## Build notes
- **Sim** (pure C++, no mgmt headers):
  - `CoachingContext` (sim-integration-notes §3.7) gains the head coach's **chart blend** (openness × G), the
    department's **estimate error** for go / 2-point / challenge / clock, and the opponent floor for difficulty.
  - The sim exposes WP and EP lookups (data tables) and logs the charted events in §4.
  - **Challenge logic needs building** (rules exist: `coachChallengesPerGame` = 2).
- **Offline:** a calibration run that writes `wp.json` and `ep.json` per rules preset; reran when rules change.
- **Mgmt:**
  - Roles Director of analytics and Analyst in `staff.json` (P9b-style map);
  - assignments;
  - G and P per team;
  - the stats catalogue file and its tables;
  - the model report as a new report type in fog;
  - the policy setting;
  - the AI scale read in hiring, boards and the club lean (first real read of `analytics`).
- **No player ratings change** and nothing new crosses into the sim but the context numbers.

## Questions for Rob (2026-11-18; replaced by the refreshed list at the top)
1. **Ratings:** build analysts on existing ratings (game management, game preparation, scouting, cap management,
   organisation) rather than adding an "analysis" rating? _Recommend: reuse, keeping the 33._
2. **Who suggests on game day:** the head coach by default, with a setting to switch to the director of analytics,
   so only one suggestion is ever shown? _Recommend: yes. It keeps 09 6g's single suggestion._
3. **Public WP graph and EPA** with no staff needed, with the matchup-specific odds behind decisions fogged by your
   analysts? _Recommend: yes (facts public, judgements fogged)._
4. **Charted stats for other teams** need at least one personnel analyst (opponents you've played are always
   charted)? _Recommend: yes._
5. **Self-scout as an analytics report**, given 04 A4 dropped self-scouting as a coaching duty? _Recommend: yes. It's
   a report, not a duty, and it makes 04 P7 readable._
6. **Your analytics policy** (Never / When clear / Always), with a mood cost for an old-school head coach forced to
   follow? _Recommend: yes._
7. **Department size:** a director plus up to 3 analysts, paid from the Football staff budget? _Recommend: yes._
8. **The model report** as one more report in the Reports tab (not a fourth board), with its blind spots? _Recommend:
   yes._
9. **On-field difficulty sets a floor** on the opponent's game-management chart in games you're involved in?
   _Recommend: yes. It is V4's "smarter game management" made concrete._
10. **Consistency:** the AI **analytics ↔ old school** scale is defined in three places: #9 (production vs scouts'
   eye, steeper age curves, flatter pick chart), #14 (department size, game-day lean, model-report weight on boards,
   coach-hiring openness) and #18 (rule-change value nudges at the announcement vs after a season). _Recommend: one
   list holding all of them, with #9's "production vs scouts' eye" and #14's "model-report weight" built as one
   mechanism (the weight the AI's view gives the model and charted data)._
11. **Consistency:** numbers in the suggestion: #24's likelihood rule (words, not percentages) and #30's sign-only
   rule would both forbid "47 % vs 44 %; convert about 58 %". _Recommend: keep the numbers: #24 now carves out
   public-model probabilities and #30 adds game-day advice as its own kind._
