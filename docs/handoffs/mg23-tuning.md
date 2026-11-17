# MG23 soak: why the league runs old, and what to change (2026-11-17)

Analysis of the MG23 soak (`docs/reports/franchise/soak.md` on `mgmt/topics-3-6`, seed 2027, 10 seasons) by the
design session, for Rob and the build. **The aging curves are fine** (every group's median peak is in range), so
don't touch them. The problem is the starting league, how teams value veterans, and how the checks are read.

## What the numbers show
| Season | 2027 | 2029 | 2031 | 2033 | 2035 | 2036 |
|---|---|---|---|---|---|---|
| Mean age | 25.0 | 26.0 | 26.7 | 27.2 | 27.4 | 27.3 |
| 30+ % | 6 | 11 | 17 | 24 | 28 | 28 |
| 33+ % | 0.7 | 1.9 | 3.0 | 5.7 | 8.1 | **10.8** |
| Mean overall | 69.0 | 72.1 | 73.5 | 73.9 | 72.9 | 72.3 |
| Rookies / team | 12.0 | 5.9 | 6.5 | 7.1 | 7.4 | 8.0 |

1. **The generated league starts far too young.** 2027: mean age 25.0, only 6 % aged 30+ and 0.7 % aged 33+
   (real: 26.4, about 17 % and 4–5 %). That large young cohort then ages through the run as a **wave**: it reaches
   30–33 in 2033–36, which is exactly when the 30+ and 33+ shares overshoot. The 33+ share is still rising in the
   last season, so **the run never reaches its equilibrium**, and the averaged checks (which skip only 3 seasons)
   hide that.
2. **Teams don't think about cost.** The roster value in `policy.json` is overall + headroom − an age penalty. It
   ignores salary. Real teams push veterans out mainly because a declining 31-year-old costs far more than a
   young player of similar level; that is what keeps real rosters young. Here a 31-year-old rated 76 beats a
   cheap 24-year-old rated 72 almost every time.
3. **Talent creep (mean overall 69 → 73.9) is mostly the same wave:** the generated young cohort grows into
   its prime together. It peaks in 2033 and is already falling. We can't tell how much the soft ceiling (+3)
   adds, because nothing measures it.
4. **Too few rookies stick** (6–8 a team against about 9 real; the draft gives 8 a team, so few undrafted
   players make it). Mostly a result of points 1 and 2.
5. Smaller: trades 14 a year (target 15–60); holdouts 11 (1–8); free-agent prices for top RBs (1.8 % of the cap)
   and top Edge rushers (4.2 %) look low.

## Changes, in order (build: one milestone, **MG24T: league age and talent flow**, after MG24)
1. **Generate the starting league at equilibrium.** Veterans' ages follow the real distribution (mean about
   26.4, 30+ about 17 %, 33+ 4–5 %, 35+ 1–2 %, per-group means as in `position-aging.md` §3), and each
   generated veteran's ratings already reflect his age (a generated 32-year-old has declined from his peak; his
   cliff age is rolled the same way). Starting mean overall should match where the league settles.
2. **Cost-aware roster decisions.** Keep / cut / re-sign / claim decisions compare **value for money**: the
   player's expected value over the next 1–2 seasons (using age curves, not the hidden cliff) against his cap
   hit and the cost of a replacement (a minimum-salary young player or the best cheap free agent). Veterans whose
   cap hit is well above their value get cut, or released after June 1 when that saves cap. The weights are data
   in `policy.json` and follow the GM philosophy (win now ↔ rebuild, loyal ↔ ruthless). Delegated user teams use
   the same logic.
3. **A talent-flow report.** Each season, the change in the league's total overall split into: natural growth,
   invested growth, **soft-ceiling overshoot** (how many players are above their potential, by how much), decline
   before and after the cliff, rookies in, and players out (retired, cut and unsigned). Add a viewer tab. Then
   tune the soft ceiling only if the overshoot is a real part of the creep.
4. **Read the checks at equilibrium.** Age, career and talent checks use the **last 5 seasons** of a run, plus a
   **trend check**: mean age and mean overall must change by less than about 0.1 a season over those 5 seasons.
   MG33 (20 seasons) is the real test; use `--franchise-years 20` locally when tuning.
5. **Keep the aging curves as they are.** Revisit the retirement multiplier for high-overall veterans
   (`highOverallMultiplier` 0.5) only if veterans 33+ are still above about 4–6 % after changes 1 and 2.
6. Leave trades, holdouts and free-agent prices to MG33, but list them in its review.

**Done when** a 20-season run with seed 2027 shows the last 5 seasons inside the §3 targets (mean age 26.2–26.9,
30+ 14–19 %, 33+ 3–6 %, median retirement 27–29), flat trends, and a stable mean overall; the 10-season default
run still passes its checks.
