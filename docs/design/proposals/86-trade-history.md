# #86 Trade history between teams — proposal

_Status: **approved 2026-12-01** (Rob: Transactions tab and filters on the existing log instead of a trades tab; Q2, Q3 yes). Group 13 in the order (from #62). Built on #72's grades and Deals tab and #63's
ties with other GMs; nothing new is measured. Every number is a placeholder to tune._

## What exists today
- **#72:** every trade gets three signing grades (staff, media, fans), season grades and a whole-deal hindsight grade
  per side; a **Deals tab** on each GM's person page lists every deal he made.
- **#63 / #71:** **your ties with other GMs** (Hostile · Wary · Neutral · Good · Close), seeded from the GM's
  Relationships rating; GM tips are read through that tie.
- **The Transaction log** (Transactions section) lists every move league-wide on the shared table; the team page
  (09 6c) has no transactions tab.
- Nothing shows the trades between two clubs, and a lopsided trade doesn't change anything between the GMs.

## The design
1. **A Transactions tab on every team page** (Rob 2026-12-01, replacing a trades-only tab): **the existing
   Transaction log** (Transactions section, 09; one shared table, each row already holding its kind and other team,
   #10) **opened on that club**, not a new list. Every move the club made, newest first, **filtered by type** (trades, signings, re-signings and extensions, tags, releases, waiver
   claims, practice-squad moves, IR, staff hires and firings) **and by the other team, where there is one** (trades,
   waiver claims, players signed from or lost to a club).
   - Trade rows: the date, what each side gave, the GMs who made it (yours or a predecessor's, theirs), the signing
     grades, and the **hindsight grade per side** with the winner picked out (running until the deal is over);
     contract rows carry #72's grades the same way.
   - **Filtered to trades with one team, a summary line:** trades made, who came out ahead (by hindsight), and the
     record against **their current GM** ("4 trades with Dale Ruiz: he's won 3").
   - Also filters by GM, by season, and picks only.
2. **The same history in the trade screen:** when you open talks with a team, one line under their name: "3 trades
   with this GM, you won 1, he won 2", linked to the tab, so you see it where you decide.
3. **It feeds your tie with that GM (#63), by odds:**
   - When a trade turns **clearly lopsided** in hindsight (about two letter grades apart once settled), the GM who
     lost it is likelier to drop a step with you (Good → Neutral), and asks a little more in your next talks ("not
     again"); it fades over about three seasons.
   - The GM who won it gets nothing extra; even trades that work for both nudge the tie up a little.
   - **AI GMs read their history with each other the same way**, so a GM who keeps getting fleeced by one rival
     trades with him less.
   - Your own feelings are yours: the game never stops you trading with someone who fleeced you.
4. **The Transaction log itself** (Rob 2026-12-01: it already exists) gains the same **type** and **other-team**
   filters, a second team picker so any pair of clubs shows its history, and the summary line when it's filtered to
   trades between two clubs. No new screen; it ties in with following a team (#101).

## AI teams
They use their history with each GM as in point 3, through ties they already have. Nothing else changes.

## Fog
The hindsight grades are #72's (exact, public); the signing grades show as #72 shows them. Ties are seen as #63 and
#71 show them.

## Soak checks
- Lopsided trades (two grades apart) are a minority of trades (placeholder: under 20 %).
- Ties dropped by trades stay a small share of all tie changes, so trading doesn't sour the whole league.
- No pair of AI GMs stops trading entirely because of one deal.

## Interactions
#72 grades and Deals tab · #63 rumours and GM ties · #71 person page · #40 trade screen and engine · #9 AI valuation
(the "not again" ask) · #101 follow a team · #10 league moves.

## Not in scope
New grades; the trade engine itself (#40).

## Rob's answers (2026-12-01)
- **Q1, Q4** changed: the existing Transaction log, opened on a club as its team page tab, with type and other-team
  filters (points 1 and 4).
- **Q2, Q3** yes.

## Questions for Rob
- **Q1.** ~~A "Trades with us" tab~~ **Rob: a Transactions tab** filtered by type and other team (point 1).
- **Q2.** The same one-line history in the trade screen? _Recommend yes._
- **Q3.** Lopsided trades (by hindsight) can cost a step with that GM and a slightly higher ask, fading over about
  three seasons, the same for AI GMs? _Recommend yes._
- **Q4.** **Rob: the same filters on the existing Transaction log** (point 4); the team tab is that log opened on
  the club.
