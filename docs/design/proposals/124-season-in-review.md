# #124 Season in review — proposal

_Status: **approved 2026-12-02** (Rob: a tabbed page, not an article; team picker on the first tab; Q2–Q5 yes). Group 13b (from #123; Rob 2026-12-01 picked the sections). Nothing new is
simulated: it reads what the season already recorded. Every number is a placeholder to tune._

## What exists today
- **News (#10, #118):** headlines, a weekly recap, weekly awards, power rankings, the transaction log with each move's
  why line.
- **Reporters (#55, approved):** a beat writer per team and six national voices, with bylines and track records; the
  three graders (analytics writer, old-school columnist, hot-take host) and their consensus ranking.
- **Grades:** #72 contract grades and hindsight; #76 draft grades (re-graded after three seasons).
- **Awards** at season end; #16's front-office awards (executive of the year, voted by the media).
- **Records and the almanac** (08 8.7–8.8): stats, records, history, career pages, the Hall of Fame (#119), eras and
  era indexes (#123).
- **Win probability** for every play (#14), so swings and comebacks can be measured.
- **Rule changes** (#18): a ballot each offseason.
- **Missing:** nothing pulls the season together into one piece you'd read; the season's story lives in a hundred
  headlines.

## The design
1. **A Year in review page with tabs, not an article** (Rob 2026-12-02; Q1): it opens the day after the awards
   (09's offseason order: season end, awards, then the review) and stays in the almanac on that season's page. You
   flip through it tab by tab; **your team is the first tab**. Each tab is cards and tables with links (players,
   games, moves, staff), each card with a one- or two-line blurb.
2. **The tabs** (Q2):

   | Tab | Holds |
   |---|---|
   | **Your team** (first) | your season, below |
   | The season | the champion's story, stand-out teams, the game of the year, the highest-scoring game, biggest upsets |
   | Players | stand-out players, breakouts and disappointments, the rookie class |
   | Coaches and front offices | stand-out coaches, the best hire at each major staff position, best and worst moves |
   | Records and milestones | records set, milestones reached |
   | Farewells | retirements of note, the Hall of Fame class |
   | Trends | stand-out schemes, scheme shares and eras, the style numbers, next year's rule ballot |
   | Predictions | the media's preseason picks, graded |

   A section with nothing notable is left out ("no records fell this season").
3. **The blurbs carry the national voices' bylines** (Q3): the analytics writer on schemes and breakouts, the
   old-school columnist on coaching and the champion, the hot-take host on disappointments and worst moves. Their
   leans colour the wording, never the facts: who's on a card is picked by the rules below.
4. **Rob's sections, with how each is picked** (Q4):

   | Section | Picked by |
   |---|---|
   | Stand-out players | the season's top players by WAR (#14), at least one per side of the ball, plus the award winners |
   | Stand-out coaches | head coach and coordinators whose units beat their preseason expectation by the most |
   | Stand-out teams | biggest win total against preseason expectation, the champion, the best unit by EPA |
   | Stand-out schemes | the scheme families with the best success this season (#18 §7's measure) and any that rose or fell |
   | The highest-scoring game | most combined points |
   | Records set | league, team and notable career records broken this season |
   | The game of the year | the largest total win-probability swing, playoffs weighted up |
   | Biggest upsets | the lowest pre-game win chance that won (3) |
   | Breakouts and disappointments | the biggest rises and falls in value against last season and expectation (3 each) |
   | The rookie class | the top rookies by value, a re-look at draft night (#76) |
   | Best and worst moves | #72's season grades: the biggest steals and the costliest misses (trades, signings, cuts) |
   | Best hire at each major staff position | head coach, offensive and defensive coordinator, GM: the new hire whose first season beat expectation by the most |
   | Milestones | career marks reached (yards, sacks, wins, games) |
   | Farewells | retirements of note and the Hall of Fame class (#119) |
   | The champion's story | their season in a few beats: record, turning point, playoff run, the final |
   | Trends | scheme shares and eras (#123), the style numbers, next year's rule ballot (#18) |
   | The predictions, graded | each voice's preseason picks against what happened (#55's track records) |
   | Your team | below |

5. **The Your team tab** (Q5): your record and finish against preseason expectation, your stand-outs,
   breakouts and disappointments, your best and worst moves (#72), your rookies, records and milestones, and your
   beat writer's verdict, written from public information only (fog: your record, your moves' why lines, stats,
   public grades), so it's the outside world's view, fair and occasionally wrong. It ends with "the questions for
   next season" (your expiring stars, cap, the draft spot).
6. **A team picker on the first tab** (Rob 2026-12-02, Q6): the first tab opens on your team, with a team picker
   to read any other team's season the same way (their beat writer's verdict, their questions for next season).
   The almanac keeps every team's tab, so it tells every team's story over the years.
7. **Where it shows:** the season-end stop opens it; a headline in the news (#118's Results and awards group)
   links to it; the almanac's season page keeps it.

## AI teams
Nothing new: their tabs are built the same way.

## Soak checks
- Every card's picks traceable to the recorded data; no picks from true ratings (fog).
- Every season produces a review; sections left out only when empty.
- Over 20 seasons, stand-out lists spread across many teams (not the same 3 every year unless results say so).

## Interactions
#55 reporters · #10 and #118 news · #14 WAR, EPA and win probability · #72 contract grades · #76 draft grades ·
#16 front-office awards · #18 trends and rule ballot · #119 Hall of Fame · #123 eras · 08 records and almanac · 09
offseason order.

## Not in scope
New stats or awards; a mid-season review (see the suggestions).

## Rob's answers (2026-12-02)
- Not an article: a page with tabs to flip through, your team first (the design above is revised to it).
- **Q6:** the team picker sits on the first tab, so you can view other teams from it.
- **Q2–Q5** yes.

## Questions for Rob
- **Q1.** A Year in review page with tabs, opening the day after the awards and kept on the almanac's season page?
  _Done (Rob 2026-12-02)._
- **Q2.** The eight tabs as listed, Your team first? _Recommend yes; edit any._
- **Q3.** Card blurbs bylined by the national voices, their lean in the wording but never in who's picked?
  _Recommend yes._
- **Q4.** The sections and how each is picked, as in the table? _Recommend yes; edit any._
- **Q5.** The Your team tab: your season in the same sections plus your beat writer's verdict from public
  information, ending with next season's questions? _Recommend yes._
- **Q6.** Every team's tab kept in the almanac (a team picker)? _Done: the picker is on the first tab (Rob
  2026-12-02)._

## Backlog suggestions
- **Mid-season review:** the same piece at the trade deadline, shorter (stand-outs, surprises, the race, deadline
  needs).
- **Decade in review:** every ten seasons, the decade's team, players and moments, read from ten reviews and #123's
  eras.
