# #20 Enhanced soak test — proposal

_Status: **approved 2026-11-29** (refresh; Rob: R-Q1 to R-Q7 yes) (the original 2026-11-18 proposal is kept below the refresh; its
questions are replaced by R-Q1 to R-Q7). Group 11. An enhancement for the management session. Every target is a
placeholder to tune. Body updated to the answers 2026-12-03 (proposal review)._


## Refresh 2026-11-29

### Where things stand
- **The register:** `proposals/20-soak-register.md` lists every approved proposal's soak checks (313 from 57
  proposals) against what the soak runs: **155 built, 34 partly, 66 missing** (the system is in code but nothing
  checks it), **58 waiting** (the system isn't built yet).
- **Two reports:** `soak.md` (10 seasons, 2026-11-25, 320 rows: **69 watch**, 0 FAIL) and `soak-20-seasons.md`
  (20 seasons, 2026-11-22, older code: **26 watch**, 0 FAIL). 19 checks exist only on the unmerged `mgmt/group8`.
- **Some targets are older than the design they check.** "Rostered players rated 90+: 20–80" was set 2026-11-17;
  the overall-potential cap of 92 came 2026-11-19 (progression.md §2), so a capped league reads as "watch" (14.8). The
  generator's "35+ players at 90+ at league start" comment is just as stale.
- **The old sections:** elite per position partly built (no DL, K/P/LS or 94+ rows); injury mix partly (no body
  part, tier or re-injury shares); coach pool partly (group8 only); champion variety and dynasties **not built**;
  AI cap health partly (no committed-over-100 %, cash-floor or rollover rows).
- **Biggest gaps:** #21 draft outcomes (starter, star and bust rates by round, bust causes, scouting quality); champion
  variety; #26 proficiency; #3 scheme learning; #89's rating-effect test lives only in the tuner, where **52 of 91 rows
  FAIL** ("moves nothing": ratings the sim doesn't read).

### R1. The register is the soak's to-do list
- `20-soak-register.md` stays as a living file: every approved proposal's checks, each **built / partly / missing /
  waiting**. Each proposal approved from now on adds its rows; each build that lands moves its rows to built.
- **Now:** add the **66 missing** checks (their systems exist) and finish the **34 partly** ones, as the management
  session's next soak pass. The 58 waiting checks are added with their systems.

### R2. Every target says where it came from
- Each check carries its source and date (proposal, research note, Rob's ruling). When a design change moves what a
  check measures, **the proposal making the change updates the target** in the register, so targets can't go stale.
- **Target review now** (before any tuning), sorting each watch item into **stale target** or **real problem**:
  | Watch item | Value | Target | Call |
  |---|---|---|---|
  | Rostered 90+ | 14.8 | 20–80 | **Stale** (set before the 92 cap): reset to about 8–20 |
  | Oldest active, 40+ players, 35+ share | 37.6 · 0 · 0.94 % | 40–43 · 1–4 · 1–2.5 % | Likely real: specialists and QBs retire early; diagnose |
  | LS mean age | 27.9 | 30–31.5 | Real (the old Q5: the roster AI's specialist valuation) |
  | A 95+ rating on a sub-75 player | 21 a class | 0.5–4 | Real; #57's per-position squeeze should fix it — re-measure after #57 |
  | 85+ share by position | 8 of 9 groups out | position-tiers.md | Re-measure after #57 (ranges) and #34 (position values) |
  | Top contract within 20 % of share | 40 % | 80–100 % | Real (market tuning), after the 85+ shares settle (old Q6) |
  | Revenue spread | 1.29 | 1.3–2.6 | Re-measure after #49 and #78 (budget, facilities) |
  | Room: Content | 95 % | 35–55 % | Real (#87 tuning) |
  | Promises | 19.6 a team-season | 0.5–6 | Real (#88 tuning) |
  | Contract grades in B–C | 33 % | 50–85 % | Real (#72 grade bands) |
  | Blockbuster trades · stars traded | 31.8 · 9 | 3–8 · 0–3 | Real (#62 tuning) |
  | Talks landing on three approaches | 76–91 % | 40–70 % | Real (#40 tuning) |
  The rest of the 69 get the same call in the first pass; each real one gets a diagnosis table before a fix (the
  original principle 2).

### R3. New checks the register shows are missing everywhere
- **Champion variety and dynasties** (old §5, and #18): different champions per decade, longest title run, repeat
  rates; watch-only (old Q3). Targets from the real league's last two 20-season windows (2006–2025: 13 different
  champions, one back-to-back; 1986–2005: about 12, four back-to-backs): **about 11–14 different champions in 20
  seasons, so 55–65 % of teams have none**; 6–9 different champions in 10 seasons; 1–4 back-to-backs in 20 seasons.
  **Worst to first in a division** (last one season, division winner the next): about one a season in the real league,
  so roughly 0.5–1.5 a season. **Bottom five to champion** the next season: almost never (a handful of times in
  decades), so rare-to-never.
- **Draft outcomes (#21):** starter, star and bust rates by round; bust causes; good scouting departments beat the
  consensus (#38) and draft-night grades predict hindsight only weakly (#76).
- **Coaching quality: does a better coach make a difference?** (Rob 2026-11-29.) The pool checks (old §4) count
  coaches; nothing measures what a good one does. A **staff-effect test** like #89's rating test: the same league,
  paired seeds, one team's coach set to poor (5) and elite (15) on his key ratings, everything else equal, over several
  seasons:
  | Coach | Measure | Target (placeholder) |
  |---|---|---|
  | Head coach (game management, influence) | wins a season | elite vs poor about +1 to +2 wins: real, not dominant |
  | Coordinators (play-calling, game preparation) | points scored / allowed a game | about +1.5 to +3 points |
  | Position coaches (teaching, group sliders) | young players' growth over 3 seasons | about +2 to +4 overall points for his group |
  | Strength and medical staff | days lost to injury; wear | about 10–20 % fewer days lost |
  | Special teams coordinator | points from special teams | about +0.5 a game (the sim's measured figure) |
  | Scouts and director | draft value against the consensus over 5 drafts | a clear edge (#38) |
  Each row fails if it moves nothing, and is a watch item if it dominates (a coach worth more than a star player).
  The sim session's game-day rows (rulebook §28) and #95's coach soak are the starting point; this adds the
  season-long management effects.
- **Ratings that move nothing (#89):** the tuner's rating-effect test joins the soak's report as a section, so a
  rating the sim doesn't read shows up beside the league checks. Fixing those rows is the sim session's.

### R4. Run settings (unchanged from the original)
3 seeds × 20 seasons, "unsettled" when seeds disagree; a 30-season run before milestones; the full engine (#46's
budgets apply to the run's speed). The group8 rows join when that branch merges.

### R5. What you see
The two reports merge into one (`soak.md` with a 20-season section), with a top table: watch and FAIL by area, stale
targets fixed this pass, and checks added since the last run.

### Refresh questions (R-Q1 to R-Q6; the original questions below are replaced)
- **R-Q1.** The register as the soak's living to-do list, with the 66 missing and 34 partly checks added in the next
  soak pass? _Recommend yes._
- **R-Q2.** Every target carries its source and date, and the proposal that changes a design updates its targets?
  _Recommend yes._
- **R-Q3.** A target review first, sorting each watch item into stale or real before any tuning (the table above as
  the start)? _Recommend yes._
- **R-Q4.** The 90+ target reset to about 8–20 a season to fit the 92 cap? _Recommend yes._
- **R-Q5.** Champion variety, draft outcomes and the rating-effect test added to the soak? _Recommend yes._
- **R-Q7.** The staff-effect test (poor vs elite coach, paired seeds, by role) with "moves nothing" and "dominates"
  limits? _Recommend yes._
- **R-Q6.** Keep the original's settled points (3 seeds, extend `franchise_soak.cpp`, champion checks watch-only,
  an injury-rate research note, the LS fix through valuation, contract tuning after the 85+ shares, ~9 first-years a
  team)? _Recommend yes._

---

## Original proposal (2026-11-18)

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
| Rostered 90+ (existing) | **about 8–20 a season** (R2, R-Q4: reset to fit the 92 cap; was 20–80); 85+ ratios stay the main check | |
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
| Different champions in 20 seasons | **about 11–14** (R3; was 10–16); 6–9 in 10 seasons |
| Most titles by one team | ≤ 4 |
| Repeat champions (back-to-back) | **1–4 in 20 seasons** (R3; was 0–2) |
| Longest run of consecutive 11+ win seasons | ≤ 8 |
| Longest playoff streak | ≤ 12 |
| Worst-to-first division turnarounds | **about 0.5–1.5 a season** (R3; was ≥ 2 in 20) |
| Bottom five to champion the next season | rare to never (R3) |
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
| Rollover carried into the next season, mean (% of cap) | 2–8 % | |
| Mean cap use at week 1 (existing) | 88–99 % | |

_Superseded by #17 (2026-11-27): the "League-wide cash below 95 %" FAIL row is removed; #17 drops the league-wide
minimum (`leagueCashFloorPercent`). The per-team cash floor stays._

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
