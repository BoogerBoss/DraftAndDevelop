# MG23 follow-up: trades, holdouts and a free-agent price report (2026-11-17)

Rob's decisions after the MG23 soak (see [mg23-tuning.md](mg23-tuning.md) for the league-age work).
**Build: one milestone, "MG24M: trades, holdouts, FA price report, veteran anchoring, pick values", after MG24T.** Log each as a design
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
   the soak report and viewer. **Targets (corrected 2026-11-17 from real data, `docs/research/trade-patterns.md`):**
   player trades **40–70 a year (centre about 55)**; draft-weekend pick trades **25–40 (centre about 33)**, about 5–6
   on round-1 night; cap dumps with a pick attached **2–6**; all trades together about 85–110 a year.
   Timing of player trades: about 30 % March–April, 33 % around the cut-down, 32 % in season (6–10 on deadline
   day), the rest at the draft and in May–July. **Most player trades are small:** about 55–60 % return only a
   5th–7th-round or conditional pick; a player is traded for a 1st about 2–6 times a year; elite stars aged 25–27
   cost two 1sts.
7. **Pick chart and future picks:** price picks on a Johnson-shaped chart; teams trading up pay a **5–25 %
   premium** (up to 40 % for a QB). Future picks: **× 0.60 in draft-day pick trades, × 0.85 in player trades**;
   two years out × 0.55 / × 0.80; the GM's win-now / rebuild scale moves these by ± 0.10. A team that sees this
   year's class as weak prefers moving its pick into next year (works with section 5).
8. **Team spread:** the most active teams make about 4× as many draft trades as the least active, and deadline
   activity varies about 10×. GMs lean (some mostly trade down, some only up): an aggressive / cautious and a
   trade-up / trade-down lean on the GM, data.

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

## 4. Veteran ask anchoring (Rob, 2026-11-17)
A veteran's ask is partly anchored on his previous contract and career, then the anchor fades as he sits
unsigned. Most veterans sign in free agency; really stubborn ones sign early in the season, when they get
desperate or injuries create a need. **Teams' offers are untouched** (value to them, MG24T value for money).
1. **Size:** anchor = up to **20 %** of the gap between his previous APY and his current market value (only when
   the previous APY is higher). Example: paid $20M, now worth $10M → asks up to $12M at the start of free agency.
2. **Who:** personality sets the share of that 20 %: ambitious, proud, low-flexibility players get all of it;
   loyal and professional players close to none. Career honours (Pro Bowls, All-League) push toward the top,
   inside the 20 %.
3. **Fade (eased):** the anchor shrinks smoothly from free agency opening and is **mostly gone by the cut-down
   to 53 (about 80–90 % faded)**; the **last 10–20 % fades through weeks 1–4 of the regular season**, and is zero
   after week 4. Use an easing curve, not steps (e.g. exponential with a half-life of about 8–9 weeks up to the
   cut-down, then linear to zero by week 4). All values in data.
4. **Unsigned veterans in season:** they stay in the free-agent pool; the in-season signing logic (injuries,
   short rosters) considers them, and a team with an injury at his position raises its offer through the need
   scale (section 1). Still unsigned after week 4: weekly chance to retire, by age and personality (data).
5. **Report:** how many veterans 30+ signed in each phase (first FA week, rest of FA, camp, cut-down, weeks 1–4,
   never), and the size of their anchors.

## 5. Pick values follow class quality, by tier (Rob, 2026-11-17)
1. **True level per pick tier:** each class has a true quality level for **round 1** (first-round talent),
   **rounds 2–3** (day-2 depth) and **rounds 4–7** (late depth), on the same five steps as the position groups:
   barren / weak / normal / deep / elite. Derived from the class's real make-up (position-group rolls +
   whole-class roll); thresholds in data.
2. **Each team's view = the true level or one step either side, never more.** The chance of being a step off
   follows the team's director of player personnel, its scouts' judging skills and % of the class scouted. Next
   year's class: same one-step limit, higher chance of a miss. Picks 2+ years out: no view.
3. **Pick value in trades (the team's own view):**

   | Level | Round 1 | Rounds 2–3 | Rounds 4–7 |
   |---|---|---|---|
   | Barren | −15 % | −10 % | −6 % |
   | Weak | −8 % | −5 % | −3 % |
   | Normal | 0 | 0 | 0 |
   | Deep | +8 % | +5 % | +3 % |
   | Elite | +15 % | +10 % | +6 % |

   Next year's picks: half these. 2+ years out: none. All data.
4. Two teams can see the same class one step apart, so both can believe they won a pick trade; the draft shows
   who read it right. Pundits report their own (public) view the same way.
5. **Viewer:** each team's view per tier vs the truth, and the pick values used in its trades.

## Not decided yet (don't build)
- Nothing left here.
