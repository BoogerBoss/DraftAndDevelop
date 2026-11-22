# #72 Contract grades and hindsight — proposal

_Status: **approved by Rob 2026-11-22**, all eight (Q4: a grade each season plus a whole-deal grade that locks at
the end). Trades graded here
(Q1). GM page gets a Deals tab (Rob). Written 2026-11-22. Every number is a placeholder to tune._

## Where things stand
- **Deals are priced, never judged.** #9 values players in each team's own view, #40 prices moves on the 4-season
  cap planner, #45 values each part of a contract; nothing looks back at whether a deal was good.
- **Reputation exists but has no deal record:** behavioural reputation (03 R4: letting stars walk, cutting injured
  players, kept promises) and #44's GM drift "by results against expectations, his own bets" both need one.
- **Who would grade:** your staff (business and scouting ratings), the media (#55 as people, not designed yet; one
  league voice today), fans (seven fan types, one "Fans" value, #15).
- **Display rule (#24):** letters for evaluations of anyone not on your team; numbers for your own staff's views.
- **Waiting on this:** #65's "signed below his market" switch reason, #44's GM drift, #16's job market.

## Principles
1. **A grade is value against cost**, from the grader's own view, so graders can disagree.
2. **Hindsight is measured, not opinion:** what he actually produced, against what he cost.
3. **Grades describe, they don't act directly.** They feed reputation, news, fans and GM drift through those systems'
   own rules (labels describe, numbers act).
4. **Nothing to do.** Grades appear on screens you already use.

## Part A: the engine

### A1. What gets graded
- **Every contract:** signings, extensions, reworks, restructures, tags and tenders, rookie deals (graded against the
  slot, so a 1st-round bust is a bad pick, not a bad contract), and practice-squad call-ups only if notable.
- **Trades:** graded the same way (value in against value out, cap included). _Q1: grade trades here, or leave them
  to #62's trade pass?_
- **Cuts and releases:** the dead money a cut left, as part of the original contract's hindsight grade.

### A2. The grade at signing
- **Each grader's sum:** his value of the player over the deal (#9's value in that grader's view, fogged) against its
  cost (cap share each season with the cap's growth, guarantees, the dead-money risk if he's cut), compared with
  **similar recent deals** (position, age, value band).
- **Context counts a little:** a contender paying up for its missing piece, or a team with room front-loading, grades
  slightly better than the same deal elsewhere (placeholder ±1 step).
- **Letters A+ to F** (#24), with a one-line reason ("paid like a top-5 edge, plays like a top-12").

### A3. Who grades, and how they differ
| Grader | Reads | Leans |
|---|---|---|
| **Your staff** (GM / AGM business, pro scouts) | their own fogged view; their accuracy is their ratings | honest about other teams' deals; about your own, by the GM's ego (a proud GM grades his own deals up) |
| **The media** (one voice until #55; then each reporter) | public value only (stats, letters, reputation) | big names and recency; the analytics writer weighs age curves; the hot-take host swings to the ends |
| **Fans** (by type, #15) | star power and results | hardcore and core: value; casual and family: star names; fair-weather: win now |

Your own staff show their view as a number (the surplus value in dollars a season) beside the letter; outsiders show
the letter.

### A4. Hindsight
- **Each season's actual value:** what his season would have cost on that year's open market (#9's market price for
  his actual production and availability: games, snaps, role, grade), minus what he cost on the cap.
- **Shown by year (open, Q4):** every season of the deal gets its own **season grade** (that season's value against
  that season's cap cost), plus a **whole-deal grade** that updates after each season and **locks as the final grade**
  when the deal ends (dead money included). A 5-year deal shows five season grades and one whole-deal grade:

  | | Year 1 | Year 2 | Year 3 | Year 4 | Year 5 | Whole deal |
  |---|---|---|---|---|---|---|
  | After year 3 | B+ | A | C− | — | — | B (running) |
  | At the end (cut after year 4, dead money in year 5) | B+ | A | C− | F | F (dead money) | C− (final) |

  The signing grades (staff, media, fans) never change; they stay beside the hindsight so you can see who was right.
- Re-graded by measured value only, the same for every grader, so hindsight settles arguments: the media's take at
  signing can turn out wrong, and the track record shows it.
- **Injuries count** (a deal ruined by injury grades badly), but the note says why, so it reads as bad luck, not a
  bad decision.

### A5. Lists and records
- **Best and worst contracts:** league-wide, by position and your own; this season's value and the whole deal's.
- **Contract records:** biggest surplus, worst dead money, best extension of an undrafted player, and so on, in the
  league's records (Presentation).
- **A GM's deal record: a Deals tab on the GM person page** (Rob 2026-11-22; #71's GM job tabs become Philosophy ·
  Deals), yours included: every deal he made (contracts and trades), with the three signing grades (staff, media,
  fans), the season grades and the whole-deal grade, sortable and filterable (by season, position, type, best and
  worst), and a summary line (his average final grade, his hit rate on big deals).

### A6. What grades feed
- **GM reputation and the job market (#16):** a GM's final grades are part of his track record; owners hiring look
  at it; your own record moves your standing a little (#15's owner reviews cite big misses).
- **GM drift (#44):** "his own bets" = his deals' hindsight against his signing view; a GM who keeps losing on old
  veterans drifts younger.
- **News and media:** big signings come with media grades; a story when a deal turns (a bargain breaks out, a big deal
  becomes dead money).
- **Fans:** a big signing's fan grade moves fan confidence a little (placeholder ±1 step, short-lived).
- **The player:** a deal he signed below his market feeds his mood ("underpaid", already in #40 as holdout odds) and
  #65's agent switch, read from the same hindsight.

### A7. Fog
- Your staff's grade is only as good as their ratings; the media are often wrong at signing; hindsight is exact.
- Hidden ratings never leak: the media grade only what's public.

## Part B: screens
- **Negotiation and the deal summary:** your staff's grade of the offer before you send it (with the reason), so you
  see a bad deal coming.
- **League → Contracts (#40's All contracts tab):** a grade column (signing and running), sortable; best and worst
  lists as filters.
- **Player page, contract tab:** the deal's grades (staff, media, fans at signing; running hindsight).
- **News:** media grades on signings and trades; "deal turned" stories.
- **GM person page (#71), Deals tab:** every deal with its three signing grades, season grades and whole-deal grade.
- **Season review:** your best and worst deals of the season.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Signing grades spread | most deals B–C, a few A or F each season |
| Hindsight vs signing | media at signing right about half to two thirds of the time; staff better with high ratings |
| Big deals ending badly | a sizeable share of top-10-at-position deals grade C or worse by the end (to source) |
| GM records | spread wide enough to tell good GMs from bad ones over 5 seasons |

## Build notes
- Grade at signing from #9's value and #40's cap planner; one grader function with each grader's view and lean.
- Hindsight from season stats and #9's market price each off-season; final grade at contract end.
- Export: grades with reasons per deal, lists, GM records. Headless first.

## Questions for Rob
1. **Grade trades here too**, or leave trades to #62? _Recommend here: one grading system for every deal._
2. **Letters A+ to F** for grades (#24), with your staff's surplus number beside theirs? _Recommend yes._
3. **Three graders** (your staff, the media, fans), each with their own view and leans? _Recommend yes._
4. **Hindsight measured** (actual production at market price minus cap cost), re-graded each season, final at the
   end? _Recommend yes._
5. **Injuries count** in hindsight, with the note saying it was injury? _Recommend yes._
6. **Feeds** GM reputation and the job market, GM drift, news, fans and the player's mood, through their own rules?
   _Recommend yes._
7. **Your staff grade your offer before you send it**? _Recommend yes._
8. **Best and worst lists, contract records and a GM deal record**? _Recommend yes._

## Suggested backlog items (added 2026-11-22 as #76 and #77)
- **Draft grades and hindsight:** the same idea for draft picks (media grades on draft night, re-graded after three
  seasons), feeding GM records and #69's valuation review.
- **Awards for front offices:** an executive of the year and similar, voted from records and grades (#55 media,
  #16 job market).
