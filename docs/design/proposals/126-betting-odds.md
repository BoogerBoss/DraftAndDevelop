# #126 Betting odds — proposal

_Status: **approved 2026-12-02** (Rob: Q1–Q5, Q7, Q8 yes; Q6 no). Group 13b (Rob 2026-12-02). The world's read on every game: nothing in the game
bets, and nothing on the field changes. Every number is a placeholder to tune._

## What exists today
- **Public numbers (#14, approved):** win probability and expected points for everyone, in game and in the recap.
  The commentary booth (#110) runs a stand-in win probability until #14's model is built.
- **Media power rankings (#10):** from results, the public roster view, form and a fading preseason expectation.
- **Injury reports (04 P3):** Wednesday to Friday; teams bend theirs, so they can't be fully trusted.
- **Weather (01 C13):** climate drives weather, which affects traction and ball handling.
- **Fans (06 O7, #121):** seven fan types with their own moods and voices.
- **#124 Season in review:** "biggest upsets" by the lowest pre-game win chance.
- **Missing:** nobody says who's favoured before a game, by how much, or how that moved.

## The design
1. **A fictional sportsbook, the league's one market** (Q1): an invented name (no real operator), the only line in
   the world. It sets lines from **public information only** (fog): results, a points-based team rating, the public
   roster view, the published injury reports (bent ones included), home field, rest and travel, the weather
   forecast. Never true ratings, so it can be wrong for the same reasons the media are.
2. **The lines for every game** (Q2):
   - **spread** (favourite −6.5), **total** (over/under 44.5), **moneyline** (−250 / +210);
   - **the opener** on Monday after the week's games, **moves** through the week, **the closing line** at kick-off;
   - **what moves it** (Q3): the injury report (a starting QB out moves it most), weather, late news (a suspension,
     #107 benchings when public), and **public money**: popular teams, big markets and hot streaks draw lopsided
     betting, so the book shades the line a half point or so their way. Each move has a one-line why ("Moved from
     −3 to −4.5: their QB listed questionable");
   - **live odds in game** from the public win probability (#14), shown as a moneyline.
3. **Futures, beside the experts** (Q4, Rob 2026-12-02): preseason win totals for every team, odds to win the title,
   each division and the main awards, moved through the season by results and news. **Shown alongside the media's
   preseason predictions** (#55's voices' picks): one table, the market's number and each expert's pick side by side,
   both graded at season's end.
4. **Where you see it** (Q5):
   - **on any upcoming game, the way real coverage shows it** (Rob 2026-12-02): the matchup card on the schedule,
     the game preview and the week's slate carry the line under the teams, e.g. "Harbormasters −3.5 · O/U 44.5 ·
     ML −175 / +150", with the opener and the move ("opened −2.5") and the why on hover; the favourite marked; the
     closing line kept on the result afterwards;
   - the scoreboard, the broadcast (the booth mentions the line,
     #110: "the 7-point underdogs lead at the half"), a futures page under League;
   - news and voices: reporters quote it (#55), fans react to it (#121: "Underdogs at home again?");
   - records: each team's record against the spread and over/under in its season stats; #124's "biggest upsets"
     uses the closing line's win chance.
5. **No effect on anything** (Q7): odds never change ratings, morale, the sim or AI decisions. Being a big underdog
   can be a line in a press conference or a post, never a buff.
6. **A setting** (Q8): betting lines on or off at league setup (on by default); off hides lines, futures and every
   mention, and #124 reads upsets from #14's pre-game win chance instead.

## Soak checks
- Closing spreads against results: the average miss about 10–11 points (real markets about 10), sd about 13.
- Favourites win about two thirds of games; against the spread about 50 % either way, no team far off over a decade
  except by luck.
- Lines move a few points at most in a week except for a starting QB.
- Preseason win totals miss by about 2–3 wins on average.

## Interactions
#14 win probability · #10 power rankings · 04 P3 injury reports · 01 C13 weather · #55 reporters ·
#121 fans · #110 commentary · #124 season in review · #107 discipline news · 09 League screens.

## Not in scope
Betting by you, players or staff; gambling violations (see the suggestions).

## Questions for Rob
- **Q1.** One fictional sportsbook, lines from public information only, so it can be wrong? _Recommend yes._
- **Q2.** Spread, total and moneyline for every game: opener Monday, moves through the week, closing line, live odds
  in game? _Recommend yes._
- **Q3.** Moves from injuries, weather, late news and public money (popular teams shaded), each with a why line?
  _Recommend yes._
- **Q4.** Futures: preseason win totals, title, divisions and awards? _Yes, beside the experts' preseason
  predictions (Rob 2026-12-02)._
- **Q5.** Shown on previews, the scoreboard, the broadcast, a futures page, news and fans, with records against the
  spread? _Recommend yes._
- **Q6.** Your analytics department's projection shown beside the market's? _No (Rob 2026-12-02)._
- **Q7.** No effect on ratings, morale, the sim or AI? _Recommend yes._
- **Q8.** A league setting to turn lines off (on by default)? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q4** yes, the futures shown alongside the experts' preseason predictions.
- **Q5:** the line shown on any upcoming game the way real coverage shows it.
- **Q6** no.
- **Q1–Q3, Q7, Q8** yes.
- No new backlog item (gambling violations declined).
