# #111 Scouting staff review — proposal

_Status: **approved 2026-12-01** (Rob set the scope: your own scouts, pro scouts too, a season-end review with the
director's advice, records that move pay and the market). Group 13b (from #76). Every number is a placeholder to tune._

## What exists today
- **Scouts** (#36, 00 §6): five judging ratings, 1–2 small hidden biases each (at most half a letter or half a
  round), position expertise; up to 6 college and 2 pro scouts from one pool.
- **#76's hindsight report:** each scout's reads on players who went on to play, against what they became, by
  position; over seasons it exposes his biases ("overrates small-school receivers"). One scout at a time.
- Nothing puts the staff side by side, and a scout's record changes nothing about him.

## The design
1. **The review table: your own scouts** (Rob Q1), on the shared table (09 6d), one row a scout:
   - **hit rate:** his reads that came true within a step, against the league's scouts on the same players
     (a percentile);
   - **accuracy by position group** (where he's sharp, where he isn't);
   - **biases exposed so far** (#76's lines, only once hindsight has shown them);
   - **his big calls:** best and worst reads (a steal he pushed, a bust he loved);
   - pay, contract end, age, college or pro.
   Each row opens his #76 hindsight report.
2. **Pro scouts too** (Rob Q2): their reads on pros you looked at for trades, free agency and waivers, against what
   those players did for the next season or two (#72's measured value). Same columns.
3. **The season-end scouting review** (Rob Q3): after the draft's 3-year grades lock and the season's pro reads
   settle (at the end of the season), a to-do item opens the table with **your director of scouting's advice** for
   each scout: keep, let go, extend, or move from college to pro (or back). His advice is as good as his own ratings;
   with no director, the table alone. You decide; nothing happens without you (delegation can hand it to him).
4. **The record does something** (Rob Q4):
   - **Pay:** a scout with a strong record asks for more when his deal is up (#13's staff loop: pay from ratings and
     results); a weak one, less.
   - **The market:** other clubs read a scout's record through his reputation; a strong one draws offers (#13's
     poaching, odds), a weak one's reputation drops in the hiring market.
   - **Hiring:** a scout on the market shows his reputation word and the draft record of the clubs he worked for,
     not his private hit rates (other clubs' reads aren't public).
5. **AI teams** run the same review on their own scouts at season end: keep the sharp, let go the poor, by their
   GM's philosophy (#44: an analytics GM leans on hit rates more).

## Fog
Hit rates come from hindsight, so they're exact for your own scouts but thin early (a first-year scout has few
reads that have played out: the table says "too early" until about 15 reads have settled). Biases show only as
#76 exposes them.

## Soak checks
- Scout turnover per club in a believable range (placeholder: 0–2 scouts changed a year).
- Hit rates track scout ratings (a better judge has a better record over 3+ seasons), with luck in single seasons.
- Strong-record scouts earn more and move more often than weak ones.

## Interactions
#36 scouts and biases · #76 hindsight report and draft grades · #72 measured value · #13 staff loop (pay, poaching,
morale) · #16 hiring market · #44 GM philosophy · 09 6d tables · #102 compare staff.

## Not in scope
Scout ratings and biases themselves (#36); coaches' and executives' reviews (their records show on their pages).

## Rob's answers (2026-12-01)
- **Q1** your own scouts; the market shows reputation and club draft records only. **Q2** pro scouts too.
  **Q3** a season-end review with the director's advice. **Q4** the record moves pay and the market.

## As built (2026-12-11, worktree agent-a014; measured at batch end)
- **Code:** `mgmt/src/scout_review.cpp` (`scout_review.h`); settings `data/staff/scout_review.json` (all placeholder
  (#111)). **The scout cap is unchanged** (#159 open).
- **Reads:** college reads come from #76 at the draft. Pro reads come at every trade or claim (`record_acquisition`);
  free-agent signings don't record one. The pro step is |log ratio| <= .35 of expected to measured value (M26 open).
- **The table:** hit rate, a league percentile among scouts with 15+ settled reads ("too early" below that), college
  and pro percentiles, groups, biases, best and worst calls, pay and contract.
- **Season end:** your director advises keep, let go (25th percentile or below), extend (70th or above, last year),
  or move college <-> pro (a 30-point gap). His read errs by (20 - judging) x 2. Yours is a to-do (accept, delegate, or
  answer per scout). AI clubs let go by the odds .6 x (0.5 + analytics / 20), at most 2. A record moves reputation
  (.5 a season) and pay (x0.8 to x1.25 by percentile).
