# #83 The league office — proposal

_Status: **approved 2026-11-27** (Rob: "approved"). Group 10. Every number is a placeholder to tune._

## What exists today
- **Design (05 L8, S5; 00 discipline):** code of conduct; league suspensions (conduct, substances); rare minor
  arrests (can be off); flagrant-foul fines.
- **Code (`culture.cpp`, `data/locker/culture.json`):** conduct suspensions of 1–3 games, the substance ladder
  (6 · 10 · 17 games), recreational fines, flagrant-foul fines after games (doubling for repeats). All are fixed rolls:
  nobody decides them and nothing can be appealed.
- **#18 (approved):** the league office drafts the ballot's proposals and takes a stance on each.
- **#17 (approved):** cap day and TV deals are league announcements.

## The idea
The league office becomes **one person, the commissioner**, whose personality shapes the rulings instead of fixed
rolls. He decides discipline and sets the ballot. No appeals, no coach or team fines, no contract disputes, no
tampering role (Rob 2026-11-27).

## The design
1. **The commissioner:** a person in the one person model (#27) with a personality and two leanings, shown as words:
   - **Strictness:** lenient ↔ strict, which sets where in each penalty's range a ruling lands;
   - **Consistency:** erratic ↔ consistent, which sets how much the same offence varies from case to case.

   He changes only when he retires or the owners vote him out at the annual meeting (#18); a new commissioner is
   news, and can bring a stricter or more lenient era.
2. **Rulings:** each offence keeps today's range (conduct 1–3 games, the substance ladder, the recreational fine).
   The commissioner picks a point in that range from his strictness, the player's history (repeat offenders get more)
   and how public it was (media heat, #55). Consistency adds noise. Rulings are final (no appeals) and are news, with
   a quote.
3. **The ballot (#18):** the commissioner picks the top 3 proposals from the triggers and gives his stance (a strict
   commissioner leans toward safety items).
4. **Where you see it:** a **League office** card in League → News: the commissioner, his two leaning words and
   recent rulings. Rulings on your players are to-dos. The almanac keeps each commissioner's era.
5. **Who gets in trouble** (Rob 2026-11-27): professionalism drives it, on a steep curve at both ends: a 20 never
   gets in trouble, a 1 about every other year.
   | Professionalism | 20 | 17 | 15 | 12 | 10 | 7 | 5 | 3 | 1 |
   |---|---|---|---|---|---|---|---|---|---|
   | Odds multiplier | ×0 | ×0.1 | ×0.4 | ×0.9 | ×1.3 | ×5 | ×10 | ×20 | ×36 |
   - Smooth between the points (data).
   - **Base rates halved** (Rob 2026-11-27): conduct 0.0125 %, recreational 0.02 %, PED 0.0075 % a player-week;
     team conduct 0.15 %.
   - **Offseason risk:** league incidents also roll in the offseason weeks at half the in-season rate. Team conduct
     fines stay in-season and in camp.
   - The same curve applies to team conduct fines and to who commits flagrant fouls.
   - Over 10 seasons per player (league incidents · team conduct fines): 20 → 0 · 0; 15 → 0.06 · 0.1;
     10 → 0.18 · 0.33; 5 → 1.4 · 2.6; 3 → 2.8 · 5.1; 1 → 5.0 · 9.2.

## AI teams
Nothing to decide: rulings are final.

## Soak checks
- Suspension lengths spread across each range; strict eras are measurably longer.
- League incidents a season in a sensible band (set with #20), given the professionalism spread.
- No player at 18+ professionalism ever has a league incident.

## Interactions
#18 ballot · #17 announcements · #27 people · #55 media heat · culture.cpp discipline.

## Not in scope
Tampering (dropped with #60); appeals; coach and team fines; contract disputes (Rob 2026-11-27). Rules in games
(officials and penalties stay in the sim). No new player ratings.

## Rob's answers (2026-11-27)
- Just a commissioner. No appeals. No small coach or team fines. No contract disputes.
- The commissioner changes only by retirement or an owners' vote (Q5 yes).
- **The owners' vote (Rob 2026-11-30):** called at the annual meeting only when the owners' approval of him is very
  low (unpopular rulings, falling revenue, a long tenure); 3/4 of owners to remove him; at most once every 3 seasons.
- Steeper on both tails: a 20 never, a 1 about every other year; base rates halved; offseason risk in.
