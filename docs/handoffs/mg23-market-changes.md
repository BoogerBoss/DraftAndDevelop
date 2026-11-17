# MG23 follow-up: trades, holdouts and a free-agent price report (2026-11-17)

Rob's decisions after the MG23 soak (see [mg23-tuning.md](mg23-tuning.md) for the league-age work).
**Build: one milestone, "MG24M: trades, holdouts, FA price report", after MG24T.** Log each as a design
decision. Numbers are starting values in data, to tune by the soak.

## 1. Trades (soak: about 14 a year)
Trades are rare because both sides value players almost the same way, so few deals clear the 105 % bar. Real
trades happen because a player is worth more to one team than another. Changes:
1. **Need and fit matter more.** Value to the receiving team rises when he fills a real hole (starter-level
   upgrade at a position of need), fits its scheme, or the team is in win-now mode; it falls when he'd be a
   backup. Replace the flat ×1.15 need bonus with a scale (about ×0.8 for a backup … ×1.35 for a starter at a
   big need), data in `trades.json`.
2. **Deadline sellers.** In the weeks before the deadline, teams out of the race (by record and the owner's
   goals) actively shop veterans 28+ and expiring contracts for picks; contenders with a need call them. The
   win-now / rebuild GM scale sets how hard each side pushes.
3. **Cap-dump trades.** Teams over or near the cap (offseason and before cut-down) try to move overpaid
   players (cap hit above value, the MG24T value-for-money measure) for little or nothing, sometimes attaching
   a late pick; teams with room take them on for a pick.
4. **Draft-day trades.** During the draft, a team trades up when a prospect high on its board falls well past
   his value (within reach of a nearby pick), and trades down when nobody it rates is left at its pick. Uses the
   pick chart; aggressive / cautious GM scale sets how often.
5. **Acceptance.** Keep the 105 % rule, but measured on each team's **own** valuation (need, fit, mode), not a
   shared one. That is what lets both sides "win" a deal.
6. **Reporting:** count player trades, pick-only trades (draft day) and cap dumps separately, per season, in
   the soak report and viewer. **Targets:** player trades about 25–50 a year, draft-day pick trades about 15–30.

## 2. Holdouts (soak: about 11 a year; target about 2–6)
Stars on rookie deals are almost always worth twice their cap hit or more, so too many trigger. Real teams
extend young stars early. Changes:
1. **AI teams extend young stars early:** from the end of a player's third season (when the rules first allow
   it), a team offers an extension to any player it rates as a core starter, before camp; the GM's loyal /
   ruthless and cap-planning ratings set how readily.
2. **Stricter trigger:** a holdout or hold-in needs **3+ accrued seasons**, plus the existing tests (market ≥ 2×
   cap hit, overall 82+, two or fewer years left, ambition 14+).
3. **Mostly hold-ins:** under the daily-fine rules most players report and refuse to practise. Hold out (stay
   away) only with very high ambition and low professionalism; otherwise hold in. Report the two separately.

## 3. Free-agent price report (report only, no tuning yet)
Rob wants to see prices over five years before anything changes. Add to the soak report and the viewer:
- per position group, over the **last 5 seasons**: number of free-agent signings, top-5 mean, top-10 mean,
  median and 90th percentile APY as % of the cap; the overall and age of the top-5 signings; how many players
  rated 85+ reached free agency (and how many were tagged or extended before it)
- the same table per season, so swings show
- a column with the market model's own value for a player of that overall (`market.json`), so the gap between
  model and outcome is visible

**Don't change `market.json` or any free-agency setting in this milestone.**

## Not decided yet (don't build)
- **Veteran ask anchoring** (a veteran's ask partly anchored on his previous contract and career honours):
  Rob wants it small or fading fast; the approach is waiting for his confirmation.
- **Pick values following class strength** (picks in a class the scouts call strong are worth more): asked
  about, not decided.
