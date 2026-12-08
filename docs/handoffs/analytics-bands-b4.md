# Analytics bands: the B4 decision (#14)

_Rob, 2026-12-02. Management build session, branch `mgmt/group9-10`. Data: `data/analytics/catalogue.json`._

The catalogue's Skill / Production / Luck bands were placeholders until Rob saw the stability table
(`docs/reports/analytics/analytics-stability.md`; `anfit --soak 8`, seed 2027, sim c253db3). 40 of 71 metrics measured
in a different band (year-to-year r: 0.40+ Skill, 0.20-0.40 Production, under 0.20 Luck). Rob chose the middle pass:

1. **Clear and agrees with real football** (the research, `docs/research/football-analytics-metrics.md`): switch.
2. **Contradicts real football**: keep the placeholder and log it as a sim issue (below).
3. **Within one standard error of a band line**: a second seed (2028) decides. Same band on both seeds: switch;
   otherwise keep the placeholder.

## Switched (19)

| Metric | Was | Now | r (2027 / 2028) |
|---|---|---|---|
| Sack rate | Production | Skill | 0.60 |
| Sacks per pressure faced (QB) | Production | Skill | 0.64 |
| EPA per dropback | Production | Skill | 0.48 (real 0.45-0.60) |
| Yards before contact | Production | Luck | 0.09 |
| Beaten before 2.5 s | Production | Skill | 0.67 |
| Runs stuffed behind him | Production | Luck | 0.14 |
| Run stops per snap | Production | Skill | 0.70 |
| Missed-tackle rate | Production | Skill | 0.67 |
| Targets per coverage snap | Production | Skill | 0.68 |
| Separation allowed | Production | Skill | 0.54 |
| Wins above replacement | Production | Skill | 0.58 |
| Special-teams EPA a game | Production | Luck | 0.09 |
| 3rd-down success rate | Production | Luck | 0.11 |
| Short throws (under 10 yards) | Skill | Production | 0.38 / 0.33 |
| First-read throws | Skill | Production | 0.37 / 0.40 |
| Dropback success rate | Production | Skill | 0.42 / 0.59 |
| Yards after contact | Production | Skill | 0.46 / 0.51 |
| Explosive runs (12+ yards) | Luck | Production | 0.26 / 0.38 |
| Field-goal points over expected | Production | Luck | 0.18 / 0.16 |

The first 13 also went onto `mgmt/group8` for its merge into main. The last 6 (settled by the second seed) follow with
groups 9-10.

## Kept: the seeds disagree (5)

Missed tackles forced per carry (0.19 / 0.27), stuff rate (0.18 / 0.39), yards after catch over expected (0.17 / 0.23),
EPA a run allowed (0.41 / 0.35), 1st-down success rate (0.16 / 0.35): all stay Production.

## Kept: sim issues (16)

The measurement contradicts real football, so the band stays and the gap is the sim's. For the 3d session:

- **Pass rusher's sacks per pressure** measures Skill (0.61); in real football the conversion isn't repeatable. The
  sim turns pressure into sacks too much by the rusher. Stays Luck.
- **Yards per coverage snap** measures 0.48; real coverage barely repeats (about 8 % of next year explained). Stays
  Production.
- **EPA per carry** measures Skill (0.42); real rushing EPA is "virtually negligible" year to year. Stays Production.
- **Contested-catch rate** measures 0.22; real is about 0. Stays Luck.
- **Great throws** measured Production on both seeds (0.22 / 0.36), but Rob's call (2026-12-02): a great throw is
  the quarterback's own act, so it stays Skill and the sim should make it repeat more for the same passer.
- **Quarterback style:** deep-throw rate (0.19) and 3rd-down throws short of the sticks (0.09) barely repeat; real
  ones are stable styles. Stay Skill.
- **Team and play-caller identity:** early-down pass rate (0.32), plays a game (0.02), defenders in the box (0.27),
  11 and 12 personnel share (-0.01, -0.11), play-action rate (0.10), 4th-down go rate (0.24), 4th-down calls the model
  agrees with (0.08), win probability lost by decisions (-0.02). Real teams keep these under the same play-caller;
  the sim's teams don't carry a style from season to season. Stay Skill.
  - **Partly fixed (2026-12-02):** management never sent the play-callers' run <-> pass and tempo to the sim
    (only aggression), so every caller played 10. Sent now: early-down pass rate 0.32 -> 0.44, plays a game
    0.02 -> 0.29, defenders in the box 0.27 -> 0.43 (year to year). Personnel, play-action and 4th-down rates
    have no coach input in the sim (the 3d session's).

## Also from the group 8 merge's refit (sim 096e5bd)

Points of margin per win rose from 35.3 to 43.0 (real football: mid-to-high 30s) after main's momentum and in-game
injuries. Games swing more, so a season's margin buys fewer wins and every WAR is a little smaller. A sim matter.
