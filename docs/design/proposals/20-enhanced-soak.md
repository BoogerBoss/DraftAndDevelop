# #20 Enhanced soak test — proposal

_Status: proposal for Rob's review (2026-11-18). Group 11 of the implementation order. Not current until approved.
An enhancement for the management session, not a new system. Every target is a placeholder to tune._

## What exists today
- **00 backlog #20:** add to the existing 20-season soak: elite players per position, injury mix, coach pool size and
  quality, champion variety and dynasty length, long-run AI cap health; work through the current "watch" items.
- **Where the soak lives.** 00 #20 says "mgmt soak.cpp", but the 20-season league-health soak is
  **`franchise_soak.cpp`** (snapshots, `franchise_sanity`), writing **docs/reports/franchise/soak.md** (10 seasons)
  and **soak-20-seasons.md** (20 seasons). `soak.cpp` is the older 10-season *development* soak on a placeholder league
  (docs/reports/development.md). This proposal extends `franchise_soak.cpp`; the development soak stays as a fast
  growth-only test.
- **What the 20-season soak checks now** (soak-20-seasons.md, last 5 seasons averaged, ok / watch / FAIL): ages (mean,
  starters, 30+ / 33+ / 35+, oldest, 40+, RB and LS mean, rookies per team), careers (retirement age, career length),
  peak ages by group, rosters, cap (over cap, cap use, top contract vs share, dead money), churn (trades, cap dumps,
  signings, holdouts), owner (GMs fired), business (revenue spread, attendance), health (mean overall, 90+ count),
  trend slopes, daily legality. Tables: season by season, trades, FA prices by position, stars at FA, veterans' signing
  timing, talent flow, mean age by group.
- **Current watch items** (soak-20-seasons.md, seed 2027):

| Check | Value | Target |
|---|---|---|
| League mean age | 26.15 | 26.2–26.9 |
| Oldest active | 39.2 | 40–43 |
| Players aged 40+ | 0.4 | 1–4 |
| LS mean age | 27.79 | 30–31.5 |
| Revenue spread, best / worst team | 1.27 | 1.3–2.6 |
| Positions whose top contract is within 20 % of its share | 60 % | 80–100 % |

- **Research asks:** genre-systems-review.md H9 and its §3 recommendation (league rating distribution, age
  pyramid, injury mix, coach inflow, AI cap health, 90+ per position, share of rookies who get snaps);
  position-aging.md §3 (the age targets above). progression.md §12 lists checks for #20 and #21.
- **Missing:** no per-position elite counts, no injury mix, nothing on coaches, champions or multi-year cap health;
  one seed only, so a watch item can be noise.

## Principles
1. **Add checks, not a new soak.** Same run, same snapshot, same check format, same report (00 #20).
2. **A watch item gets a diagnosis before a fix.** Each watch item gets a breakdown table that says *why*, and the
   fix is made in the system that causes it, never by bending the target.
3. **Seeds before conclusions.** A check that is "watch" on one seed but ok on others is noise.
4. **Every group adds its own checks as it lands** (00-implementation-order.md, Group 11).
5. **Targets are placeholders.** Where a real-league figure would help and none is in docs/research yet, the
   proposal says so.

## The design

### 1. Run settings
- **3 seeds × 20 seasons** (2027, 2028, 2029) by default; checks read the last 5 seasons pooled across seeds, and
  the report shows the seed spread per check. A check whose seeds disagree on ok / watch is marked "unsettled".
- **A 30-season run** before milestones (management-feature-gaps.md lists 30+ season soak tests as a gap). Speed
  target as 08 X7 (a league season in about a minute).
- The draft soak (#21) reads the same run and writes its own report.

### 2. Elite players per position
Per season at week 1: rostered players rated **90+** and **85+** by position group (true overall, best role).
Revised 2026-11-19 after the position review (docs/research/position-tiers.md; #2 §9b). **Watch items, not
guardrails (Rob):** a band outside its range flags something to look at; nothing in the game pushes a position back.
The measure is the **ratio**: a group's share of all 85+ players ÷ its share of roster spots, at seasons 5, 10 and 20,
over the three seeds. Kickers, punters and long snappers are left out of the ratios and checked on their own.

| Group | 85+ ratio (ok) | Also |
|---|---|---|
| QB | ×1.2–1.5 | 32nd-best QB about 66–74 (a long tail of bad starters) |
| RB | ×1.2–1.5 | 32nd-best RB about 76–82 (a deep pool); 90+ RBs most seasons |
| WR | ×1.1–1.4 | |
| TE | ×0.5–0.9 | |
| OL | ×0.8–1.2 | No steady rise from season 5 to 20 |
| DL | ×0.8–1.1 | |
| Edge | ×0.85–1.2 | |
| LB | ×0.55–0.9 | |
| CB | ×0.8–1.2 | |
| S | ×0.7–1.0 | |
| FB | report only | |
| K / P / LS | own check: median about 72–78, 2–4 at 85+ league-wide, 90+ in at most 1 season in 5 | |
| 85+ total | 90–200 | |
| Rostered 90+ (existing) | 20–80, **to re-base** under the overall cap (progression.md §2: generated potential ~92; best at a position ~90–93, 94+ rare); 85+ ratios stay the main check | |
| 94+ players | rare: under about one a decade per position league-wide | |

Table: group × season (90+ / 85+), plus the top 3 overall per group in the last season. This also tells the
"top contract by position" watch item whether a position has stars to pay (§7f).

### 3. Injury mix
Per season, from the injury log (00 §9; health.json body parts knee 18 %, ankle 20 %, hamstring 20 %, shoulder
15 %, back 10 %, concussion 17 %):

| Check | Target (ok) |
|---|---|
| Body-part shares vs health.json weights | each within ±4 points |
| Injuries a team a season (any games missed) | placeholder 25–45 |
| Season-ending injuries a team a season | placeholder 3–8 |
| Players on IR at week 10, per team | placeholder 3–9 |
| Share of injuries by #33's tiers: Minor (0–1 games) · Moderate (2–3) · Serious (4–8) · Severe (9–16) · Major (17+) | placeholder, set with #33 (was 40 / 30 / 15 / 15 % on 1 · 2–4 · 5–8 · 9+ games) |
| Injury rate per 100 snaps by position group | no group above 2× the league rate |
| Re-injuries within the re-injury window | 5–15 % of returns |
| Until #33 lands: permanent rating losses a season (health.json `permanentFrom`; #33 makes current losses recoverable) | placeholder 10–40 league-wide |
| After #33: rating points and potential lost to injury, a season | targets set with #33 |

The targets need a research note on real injury rates by body part and severity (none in docs/research yet); the
genre review (§3, H9) asks for exactly this. Recommend writing it before tuning.

### 4. Coach pool size and quality
At Black Monday, at the start of camp and at week 1 (00 §7 market; 09 5h carousel):

| Check | Target (ok) | FAIL if |
|---|---|---|
| Unemployed coaches per opening, by role (HC, coordinator, position coach) at Black Monday | ≥ 3 / ≥ 2.5 / ≥ 2 (#13's targets) | < 1 |
| Roles unfilled at week 1 | 0 | > 0 |
| Head-coach firings a year | 4–8 | > 12 |
| Mean key rating of head coaches / coordinators, slope a season | −0.1 to +0.1 | ±0.3 |
| Coaches entering the pool a year (generated + retired players becoming staff, 02 #23) vs leaving (retired) | ratio 0.9–1.1 | < 0.7 |
| Coach age: share under 40 / 40–60 / over 60 (career curve, 00 §7) | placeholder 30 / 55 / 15 % | |
| Median head-coach tenure (seasons) | 3–5 | |
| Staff-hire picks awarded a year (03 B7) | 2–8 (#13's target) | |

Table: season × (openings, pool size, hires, firings, retirements, entries, mean HC rating, mean coordinator
rating). Feeds #13 (staff loop: coach inflow in long saves).

### 5. Champion variety and dynasty length
Over the whole run (per seed):

| Check | Target (ok) |
|---|---|
| Different champions in 20 seasons | 10–16 |
| Most titles by one team | ≤ 4 |
| Repeat champions (back-to-back) | 0–2 |
| Longest run of consecutive 11+ win seasons | ≤ 8 |
| Longest playoff streak | ≤ 12 |
| Worst-to-first division turnarounds | ≥ 2 |
| Teams with no playoff trip in 20 seasons | ≤ 3 |
| Spread of 20-season win totals (sd of team win %) | placeholder 0.06–0.12 |

These are "watch" checks only (no FAIL): the league should feel varied without being a coin flip. Ratings-spread
intent (Rob: extreme rating mismatches should dominate) means a well-built team *can* run a dynasty; the check only
flags one that never ends.

### 6. Long-run AI cap health
Per team per season (00 §13; 03 B1, B5):

| Check | Target (ok) | FAIL if |
|---|---|---|
| Teams whose committed cap for next season is over 100 % at season end ("cap hell") | 0–3 a season | > 6 |
| Teams in cap hell two seasons running | 0–1 a season | |
| Teams with dead money above 20 % of the cap | 0–2 a season | |
| Starters cut for cap reasons at the new league year | placeholder 5–20 league-wide | |
| Cash-floor shortfalls at a block end (90 % per team, 03 B1) | 0–2 teams a block | |
| League-wide cash below 95 % | never | ever |
| Rollover carried into the next season, mean (% of cap) | 2–8 % | |
| Mean cap use at week 1 (existing) | 88–99 % | |

Table: team × season heat map of cap use and dead money (for one seed), plus the worst 5 team-seasons with why.

### 7. The watch items: a plan for each
Each gets a **breakdown table** in the report first, then the fix in the owning system.

**a. League mean age 26.15 (target 26.2–26.9).** Starters are in range (26.86); the gap is depth.
- Breakdown: mean age by roster role (starters / backups / depth / practice squad); rookies and first-year players
  per team (10.18, near the top of 7–11; position-aging.md §3 says about 9).
- Plan: tune the roster AI to keep about 9 rookies and first-year players a team (fewer UDFAs kept over cheap
  veterans). Re-measure after #2 lands: its older draft-age spread (22 % at 23, 8 % at 24+) may lift the mean by
  0.1–0.2 on its own. Don't touch aging curves (position-aging.md §3's advice).

**b. Oldest active 39.2 (40–43) and c. Players aged 40+ 0.4 (1–4).** Real 40+ players are kickers, punters and the
odd QB.
- Breakdown: age distribution of K / P / LS and QBs; retirements of 36+ by reason (age, decline, unsigned).
- Plan: once progression's per-column ages are in (00 §5), give K / P a late cliff (about 39–42) and make
  specialists' retirement chance read decline, not age alone (02 #13). Re-check; the 2026-11-18 change to a 2.0
  specialist group-age shift (generator.json) only fixed the start, not the long run.

**d. LS mean age 27.79 (30–31.5).**
- Breakdown: LS by age, contract (minimum vs more), and why each LS left (cut, retired, unsigned).
- Likely cause: the roster AI prefers the cheapest LS, and a rookie minimum ($0.93M) is below a veteran minimum
  ($1.345M, 03 B2). Plan: the AI values a long snapper on long-snap accuracy with a small experience bonus, so a
  proven veteran beats a rookie of similar skill; long snap is a technical rating, which peaks late (progression.md
  §1, §6). Proposed as a roster-AI fix, not an age change.

**e. Revenue spread 1.27 (1.3–2.6).**
- Breakdown: revenue per team by stream (tickets, suites, concessions, merchandise, shared TV, playoffs; 06 O5) and
  by market size (L / M / S) and stadium capacity.
- Plan: if the shared TV deal dominates (likely), widen the local streams by market size and capacity (ticket demand,
  suites, merchandise from stars) rather than cutting the shared share; the owner model (#15) and sponsors (#29)
  add spread too, so re-check after Group 9. Keep the fail line (below 1.05).

**f. Top contract by position 60 % (80–100 %).**
- Breakdown: per position, the top contract in force (% of cap) vs its target share, the top player's overall and
  age, and whether he was extended, tagged or signed in free agency.
- Plan: first make sure every position has stars to pay (§2's 90+ by group); a position with no 88+ player can't
  produce a top contract at its share. Then tune per-position values in market.json (and the extension logic that
  anchors early deals) only for positions that still miss. The FA-prices table already shows CB (5.4 vs model 6.1)
  and TE (4.6 vs 5.7) under.

### 8. Progression.md §12 checks: where each goes

| progression.md §12 check | Goes to | Notes |
|---|---|---|
| Rookie overall by round (non-blue-chips mostly 50s–60s) | #21 draft soak | |
| Prospect age spread and its effect | #21 | |
| Year-1 change distribution | #21 (by curve) and #20 (league-wide, by age) | |
| Share reaching potential by profile (not too consistent) | #21 | |
| Bust and hit rates by round; scouting vs performance vs injuries | #21 | |
| Physical change by age | **#20** | Median yearly change in each column by age, all players (the development soak's "tracked medians by age", league-wide) |
| Overall past potential (≤ +3) | **#20** (whole league, max and count) and #21 (drafted players) | The talent-flow table already counts "above potential" |
| 90+ players per position | **#20** §2 | |
| League mean overall drift | **#20** (existing trend check, slope ±0.1) | |
| Age at peak by position (keep current targets) | **#20** (existing peak checks) | |

**Also from progression.md** (added to #20 once the weekly step is built): offseason share of a year's growth
(placeholder 30–50 %; principle 1: no boost, just more opportunity), physical share higher in the offseason;
weekly practice grade mean ~60 and sd 8–15 (60 = factor 1.0, §5f); share of 90+ players stays in range with the
soft ceiling (02 soft-ceiling note).

### 9. Hooks for later groups
Each group adds its checks when it lands (00-implementation-order.md, Group 11): Group 2 (injuries per padded
practice, rust and wear levels at week 10), Group 3 (mean scheme proficiency of starters), Group 4 (#21; #25's
exactness rates), Group 6 (AI–AI trades and their news), Group 7 (story events a season by category, 05 L7), Group 8
(coach-pool checks above), Group 9 (owner firings, sponsor revenue), Group 10 (cap growth by year type, rule changes a
decade). Group 1 (#30 Why?) has a unit test instead (no Why? payload leaks); Group 5 (#24) its word-spread check.

## What you see
A developer report: new sections in soak-20-seasons.md after "Sanity checks": **Elite players by position**,
**Injuries**, **Coaches**, **Champions and dynasties**, **Cap health**, **Watch items (breakdowns)**. The sanity table
gains the new checks and an "unsettled" verdict for seed disagreement. The viewer reads the JSON as today.

## AI teams
All teams in the soak are AI. Checks never treat AI and user differently; where useful (cap health, drafting) the
report can mark a few "user-style" teams for comparison, as #21 does.

## Interactions
- **#21 draft soak:** shares the run; takes the draft-specific §12 checks.
- **#1 progression:** physical change by age, safety rail, offseason share, practice grade.
- **#33 / #32:** injury losses and wear feed §3.
- **#13 staff loop:** coach-pool targets in §4.
- **#15 owner model, #29 sponsors:** revenue spread.
- **#17 cap changes:** cap-health checks must hold through flat and big cap years.
- **#25:** exactness rates (see the #25 proposal's soak checks).

## Build notes
- `franchise_soak.cpp`: `take_season_snapshot` adds per-group 90+ / 85+ counts, injury counts by body part,
  severity and group, coach-pool numbers at Black Monday / camp / week 1, champion and standings history,
  committed-next-season cap per team, rollover, cash-floor status, revenue by stream; `franchise_sanity` adds the
  checks above; seeds loop and pooled checks in the soak tool.
- Report writer: the new sections and breakdown tables (§7).
- No game-data changes from this proposal itself; fixes for the watch items land in their owning systems (roster
  AI, retirement, market.json, business data).

## Questions for Rob
1. **Seeds:** 3 seeds × 20 seasons by default, with an "unsettled" verdict when seeds disagree? _Recommend yes._
2. **Where:** extend `franchise_soak.cpp` (the real 20-season soak), keep `soak.cpp` as the fast development test,
   and fix 00 #20's "soak.cpp" wording? _Recommend yes._
3. **Champion checks:** watch-only, never FAIL? _Recommend yes._
4. **Injury targets:** commission a short research note on real injury rates by body part and severity before
   tuning? _Recommend yes._
5. **LS fix:** solve the LS age through the roster AI's specialist valuation (experience bonus), not by changing
   ages? _Recommend yes._
6. **Top-contract item:** hold market.json tuning until 90+ by position is in range? _Recommend yes._
7. **Mean age:** aim the roster AI at ~9 rookies and first-year players a team and re-measure after #2's age spread
   lands? _Recommend yes._
