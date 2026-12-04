# #115 AI sense audit — proposal

_Status: **approved 2026-12-01** (Rob: yes to all; Q5 tuning goes to Rob first; Q6 download yes); body updated to the answers 2026-12-03 (proposal review). Group 13b (from #109). Every number is a placeholder to tune.
Research: `docs/research/ai-sense-front-office.md` (areas 1–8) and `docs/research/ai-sense-play-calling.md` (areas
9–10), building on trade-patterns, fa-contract-prices, football-analytics-metrics and football-philosophy. Same method
as #109 (draft) and #114 (cuts): measure first, then fix the decision where it goes wrong._

## The idea
One pass that checks every kind of AI decision reads as sensible to a fan. For each area:
1. **A report** in the soak (3 seeds × 20 seasons) with the real numbers beside the league's.
2. **An odd-moves list:** decisions real teams almost never make, each flagged with the team's own reason.
3. **Team spread:** AI teams should differ as much as real ones (not all the same, not wildly apart).
4. **A fix where it fails,** in the system that made the decision (as odds, never a hard ban; #109 and #114's rule),
   and the reason shown to you in the transactions list, news or game log.

## The areas, their targets and odd moves (first pass; the research files hold the sources)
| # | Area | Targets (league; team spread) | Almost never (real rate) |
|---|---|---|---|
| 1 | **Free agency** | new FA money ~19 % of cap a team (most 15–26 %); 10–24 signings (median 13); cap room at the season's start ~6–9 % (3–4 teams under 2 %); no team over the cap at week 1 | starter money for a second QB behind a young starter (none found 2015–26) |
| 2 | **Re-signings, tags, extensions** | tags 2–9 a year; fifth-year options ~57 % (picks 1–10 ~75 %, 26–32 ~25 %, RBs lowest); a drafted star extended after year 3 (QBs mostly then); few stars reach the open market | a team letting a young top-5 player at his position walk with cap room to keep him |
| 3 | **Player trades between AI teams** | in-season trades ~25 a year; sellers at the deadline mostly at .300 or worse, buyers .600 or better | a .600+ team trading a healthy starter for picks alone (none found 2022–25) |
| 4 | **Depth charts and starters** | top-3 rookie QBs start week 1 ~70 %, picks 4–12 ~17 %; 5–7 week-1 QBs benched for play a season; the best player at a position usually starts | a clearly better healthy player sitting all season without a reason (development, a promise, a fit) |
| 5 | **Cap health** | dead money median ~15 % of cap (6–9 teams above 25 %); styles stay stable per team (about 3× apart) and differ across teams | a team stuck over the cap year after year; every team drifting to one cap style |
| 6 | **Rebuild or contend** | 4+ new playoff teams a season; ~1 worst-to-first division a year; direction follows record and roster (#80) | a 2–9 team buying veterans at the deadline; a contender selling |
| 7 | **In-season replacements** | practice-squad elevations and street signings fill an injured starter's spot the same week; IR use and churn in #114's ranges | a group left below its minimum on game day |
| 8 | **Staff hires and firings** | ~6 head coach firings a season (4–8, as #13; Rob 2026-12-03); ~25 % within two seasons; ~1 one-and-done a year; 2–3 interims (~1 in 9 keep the job); ~4 GM firings; about half the coordinator jobs change a year; hires about a third each former head coaches, offensive and defensive coordinators | firing a coach after a winning season with goals met; hiring a coach whose schemes clash with the roster for no reason |
| 9 | **Play-calling** (#97) | the 32 measures in the research: pass rate by down, distance, score and time (trailing late passes ~70–80 %, leading late runs ~65–75 %); 4th-down go rates by the decision model (definite go ~76 %+, 4th-and-1 ~70 %, in plus territory ~88 %); two-point tries ~10 % of touchdowns; blitz 17–70 % by team; man ~23 %; two-high ~40 %+; play-action, shotgun, motion and tempo spreads | kneeling while trailing late; punting on 4th-and-1 in plus territory; going for it when the model says "definitely kick"; prevent while trailing |
| 10 | **Game planning** (#97) | plans answer the opponent: fewer blitzes against an elite QB, a weak corner targeted more (~20–24 % vs 15 %), help against an elite rusher, more runs against a weak run defence; coverage mix moves week to week; no exploit from repeating calls beyond what tells give away | the same plan every week whatever the opponent |

**Run-pass mix by exact down and distance:** counted 2026-12-01 from public play-by-play (2021–25, 167,618 plays);
the down × distance, field zone, score and clock tables are in ai-sense-play-calling.md and are area 9's targets
(e.g. neutral 1st-and-10 49 % pass, 3rd-and-4–6 93 %, 4th quarter trailing 9+ 81 %).

_Superseded in part by #141, #143 and #147 (2026-12-03): area 9's blitz, two-high, play-action, motion and other
tactic rates, and how much teams spread on them (blitz 17–70 % here), are replaced by #141's league bands, #143's
adjusted effects and #147's caller table and 10th–90th team spreads; see 143-situation-adjusted-effects.md,
147-ai-calling-from-data.md and the soak register's League calibration card. The run-pass mix above stays area 9's
target, checked against #147's dropback rates._

## How it's built
- **One sense report** beside #109's draft report and #114's cuts report, one section per area, run in the soak;
  each target a row in #20's soak register.
- **Odd moves are logged with the decision's reason** (the code that made it states why), so the report reads as
  "who did it and why", and the same reason line shows in the game.
- **Order** (most visible to you first): 9 play-calling and 10 game planning (every game), 4 depth charts, 1 free
  agency and 2 re-signings, 3 trades and 6 direction, 8 staff, 5 cap health, 7 replacements.
- **Fixes** go to the owning system's design (#97 play-calling, #12 depth charts, #40 and #45 contracts and FA, #80
  direction, #13 and #16 staff, #81 churn), as small proposals if a fix changes a design; tuning-only fixes come to
  Rob first (the report's numbers and the proposed tune), then to the build session.

## Soak checks
Every target above within its range over 3 seeds × 20 seasons; the odd-moves list short and every entry explained;
team spreads inside the real ones.

## Interactions
#109 draft and #114 cuts (same report style) · #20 soak register · #97 play-calling and game plans · #12 depth charts ·
#40, #45 contracts and FA · #9 valuation · #44 GM philosophy · #80 direction · #13, #16 staff and career · #81 in-season
churn · #85 exploit pass (attacks on you; this is AI vs AI sense).

## Not in scope
New systems. Your own decisions. Exploits against the AI (#85).

## Rob's answers (2026-12-01)
- **Q1–Q4** yes.
- **Q5** yes, but tuning-only fixes come to Rob first before the build session.
- **Q6** yes: download the public play-by-play once and count the run-pass mix by down and distance.

## Questions for Rob
- **Q1.** One sense report per area (real numbers beside the league's, an odd-moves list with reasons, team spreads),
  fixed in the owning system by odds? _Recommend yes._
- **Q2.** The first-pass targets and odd moves in the table? _Recommend yes; edit any._
- **Q3.** The order: play-calling and game planning first, then depth charts, FA and re-signings, trades and
  direction, staff, cap health, replacements? _Recommend yes._
- **Q4.** Every AI decision that the report flags carries a reason you can see in the game (transactions, news, game
  log)? _Recommend yes._
- **Q5.** Fixes that change a design come back as small proposals; tuning-only fixes go straight to the build?
  _Recommend yes._
- **Q6.** Download the free public play-by-play data (nflverse, several hundred MB) once, to count the run-pass mix
  by down and distance? _Your call; without it those targets stay estimates._
