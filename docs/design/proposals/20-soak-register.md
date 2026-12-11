# #20 Soak register: approved proposals' soak checks vs what the soak runs

_Written 2026-11-29; updated 2026-12-03 to every approved proposal's soak section as of 2026-12-03 (the sections
added that day are listed from the proposals, not audited against the code; see "not audited"). Read-only audit;
nothing else changed. Sources: every approved proposal's soak section;
`docs/reports/franchise/soak.md` (10 seasons, 2026-11-25, current main code: **320 rows, 69 watch, 0 FAIL**);
`soak-20-seasons.md` (20 seasons, 2026-11-22, older code: 170 rows, 26 watch, 0 FAIL); `mgmt/src/franchise_soak.cpp`
on main and on `mgmt/group8` (not merged; its new staff / seat rows have no report yet); `tools/tune` outputs
(`docs/tuning-*.txt`) for sim-side checks._

**Status words.** **built** = a soak row measures it (row name · verdict; verdict is soak.md's, `[20s: …]` when the
20-season run differs, `g8` = only on mgmt/group8, no verdict yet). **partly** = a row covers part of it (what's
missing is said). **missing** = the system is in code but no row checks it. **no system** = the system it tests isn't
built yet, so the check can't be added yet. **not audited** = listed from the proposal 2026-12-03; not yet checked
against the code (built, partly, missing or no system still to be settled). **watch (target loosened in the
register, not in the proposal)** = the soak row passes only because its target is looser than the proposal's; the
proposal's target stands until a proposal changes it (#20 R2).

## Test tiers (Rob 2026-12-02; applies to every build session)
Long runs happen at batch ends, merges and milestones, never after every step. Today's costs (management build, run
alone): unit tests about 38 min, 10-season league about 1 h, analytics soak about 37 min, 20-season soak about
2 h 46 min; sim tests 16–23 min, full rating-effect card about 33 min, paired card about 14 min.

| Tier | When | Sim (3d session) | Management |
|---|---|---|---|
| **1. Every step** (minutes) | each change | build; the fast tests (`[slow]` excluded, replay and hash tests kept); commentary tests; a short fast-mode run on the numbers the step touches | build; the fast tests (`[slow]` excluded); a 2–3 season soak printing only the step's areas (a `--rows` flag; any FAIL anywhere still shows), `--no-daily-checks` where the step doesn't touch the day loop |
| **2. Batch or group end** | once per proposal's wiring list or mgmt group | the `[slow]` tests; the full tuning card; rulebook "Measured" numbers filled in for the batch | the `[slow]` tests; the full check, with the 20-season soak replaced by **4 seeds × 5 seasons in parallel**; also **every group milestone** (M1, M2 …; Rob 2026-12-03) |
| **3. Merge into main or a milestone** | the gate | the long soaks and the full rating-effect card, overnight or in the background | the full check with **one 20-season soak** (long-run drift), at the merge into main only; 30+ season saves only before major milestones |

**Rules:**
1. Long runs go in the background and never block the next step unless they fail.
2. **Straight to the full check** when a step changes a shared core (the day loop or calendar, the cap engine,
   valuation, the save format; the sim's contact, physics, read engine or RNG order) or a short-run number leaves its
   target band.
3. **The rulebook's "Measured" numbers** are filled in at the batch end; a step's entry says "measured at batch end".
4. **Visual captures** (debug view, Unreal shots) only when feel changes: movement, animation, camera, UI.
5. **The management full check** (Rob 2026-12-03) is the tests, the soak (4 × 5 or 20 seasons) and the analytics soak.
   The separate 10-season league run is dropped: it repeated the 20-season soak's first 10 seasons, row for row, and
   only took cores from it.
6. **The fast-vs-full mode check** (`--fastcheck`) runs only when a change touches fast mode, physics or the read
   engine.
7. **Soak rows carry their area** (committee, schemes, timeline …), so step soaks print only their own; long-run rows
   (decade drift, eras, careers) run only in tier 3.
8. **One-off speed-up (#46, 2026-12-03):** the day loop has a step timer (`FMGMT_PROFILE=1 league.exe ...` prints
   each step's share and, for functions given a `prof::Site`, their time). The league soak plays no sim games, so a
   season is all bookkeeping: agents shopping free agents 31 %, the free-agent market 19 % + 7 % late, the locker room
   10 %. Three exact fixes (outputs identical file for file): a team's season weighting kept while its inputs are
   unchanged, the agents' loop working out each team's need, room and agent standing once a day, and a player's
   locker standing reading only his own ties. 3 seasons: 664 s -> 364 s (1.8x). Next in line: projections rebuilt
   daily (a player's contract ask inside them) and the depth-chart snap shares.

## Summary

**Counts (audited, 311 checks over 57 approved proposals, #02 and #21 in one table):** built **155** · partly **34** ·
missing **66** · no system **56**. Of the built: 124 are franchise-soak rows on main (38 of them with a watch: 36 in
soak.md, plus #06 repeat breaks and #41 word spread marked "watch (target loosened)" 2026-12-03; 3 are
cross-references to another proposal's row), 19 exist only on mgmt/group8, 9 live in `tools/tune` outputs, 3 are unit
tests; 1 (#10 injury-report bends) is retired. 2026-12-03 changes to these counts: two no-system rows removed because
their proposals dropped them (#63 caught plants, #14 AI departments by scale band), so 313 → 311; #10 "needs filled
twice" (partly) is also marked watch (target loosened); #26's "Rostered 90+" 8.4 is in band under R-Q4's 8–20.

**Added 2026-12-03, not audited (not in the counts above):** 43 sections, **163 checks**, listed from the proposals
(#04's review, #56, #65, #69, #70, #85, #86, #90–#93, #97–#99, #101, #104, #107, #109, #111–#117, #119, #121,
#123–#137, #140; the parked #138 / #139 and the proposed #148 are left out); a few more rows point to the calibration card instead of repeating
it. #129, #130, #131 and #135 have no soak heading; their scenario tests or target lists are used.

**Re-checked 2026-12-03 against the proposals rewritten that day** (#03, #06, #08, #10–#17, #19, #20, #23–#26, #28,
#30, #40–#42, #49, #55, #57, #63, #74, #78, #87, #89, #95): targets changed in #06, #12, #14, #15, #20 (§2, §5, §6),
#24, #30, #57, #63, #78, each marked "(target changed 2026-12-03 …)" where a verdict exists; the rest match. #37, #71,
#82 and #108 have no soak section; #70, #125 and #135 are among the new sections.

**Added 2026-12-03 (not in the counts above):** the league calibration card (#141 / #143 / #147, last section),
26 checks: partly 8 · missing 18 · built 0. Flags today: throw-aways 5.3 % against 3–4 %; box count about 0.6–1
defender below real (definition to check first).

**Watch items in soak-20-seasons.md** (no FAIL rows; FAIL lines are set but none tripped):

| Area | Check | Value | Target |
|---|---|---|---|
| ages | Share aged 35+ (%) | 0.94 | 1–2.5 |
| ages | Oldest active | 37.6 | 40–43 |
| ages | Players aged 40+ | 0 | 1–4 |
| ages | LS mean age | 27.92 | 30–31.5 |
| cap | Positions whose top contract is within 20 % of its share | 40 | 80–100 |
| churn | Holdouts and hold-ins a year | 1.8 | 2–6 |
| business | Revenue spread, best / worst team | 1.29 | 1.3–2.6 |
| wear | RB peak wear, full-time starters | 0.64 | 0.65–0.95 |
| wear | WR peak wear, full-time starters | 0.29 | 0.3–0.5 |
| fog | Own year-4+ players exact by week 4 (%) | 90.93 | 60–90 |
| ai | Top-3 % players traded for a package under half of him | 1.00 | 0–0 |
| health | Rostered players rated 90+ | 14.8 | 8–20 (#20 R-Q4; was 20–80): **in band now**, the report's watch is against the old target |
| development | Arrives within 6 of potential (% of a class) | 27.13 | 15–25 |
| development | A 95+ rating on a sub-75 overall, a class | 21.15 | 0.5–4 |
| stars | 85+ share / roster share: CB · Edge · LB · OL | 0.70 · 0.20 · 0.34 · 1.46 | 0.8–1.2 · 0.8–1.2 · 0.5–0.9 · 0.8–1.2 |
| stars | 85+ share / roster share: QB · RB · S · WR | 1.86 · 0.32 · 1.23 · 0.77 | 1.2–1.5 · 1.2–1.5 · 0.65–1.05 · 1.1–1.4 |
| outliers | Elite (88+) into his mid-30s, non-QB, per 10 seasons | 1.5 | 2–4 |
| outliers | Bloomer from nowhere, per 10 seasons | 12 | 3–6 |

The 20-season report predates most group 6b/7 rows; the newer 10-season soak.md has 69 watch items; the
largest new clusters: room level shares (Happy 4 % / Content 95 % vs 15–35 / 35–55), promises (19.6 a team-season vs
0.5–6; credibility piled at 90–100), contract grades (A 36 %, D/F 32 %, B–C 33 % vs 50–85), #62 trade volume
(blockbusters 31.8 vs 3–8, stars traded 9 vs 0–3, deadline deals 16.8 vs 6–12), talks landing too often
(explain / challenge / promise 76–91 % vs 40–70), team direction mix (3.4 directions in use; deadline flow 35 % vs
50–100).

**Old #20 sections 2–6:**

| § | Topic | Built? |
|---|---|---|
| 2 | Elite players per position | **partly**: 85+ ratio rows for CB, Edge, LB, OL, QB, RB, S, TE, WR, "Rostered 85+" and "Rostered 90+" (target **about 8–20 a season**, R-Q4; was 20–80). Missing: DL ratio, K/P/LS own check, 94+ count, 32nd-best QB / RB, the per-season (5/10/20) table |
| 3 | Injury mix | **partly**: game-costing injuries, knocks, majors (17+), ACL, hamstring share, injury points, potential damage, nagging block. Missing: body-part shares vs health.json, season-ending count, IR at week 10, #33 tier shares, rate per 100 snaps by group, re-injury rate |
| 4 | Coach pool | **partly, mgmt/group8 only**: HC / coordinator changes, pool size, inflow by stream, top-ups, seats short, staff-hire picks. Missing: pool per opening by role at Black Monday, coach rating slope, entry/exit ratio, coach age bands, HC tenure |
| 5 | Champion variety and dynasties | **not built** (no champion, title or streak row). Targets (R3, watch only; target changed 2026-12-03): different champions about 11–14 in 20 seasons (6–9 in 10); most titles by one team ≤ 4; back-to-backs 1–4 in 20; longest 11+ win run ≤ 8; longest playoff streak ≤ 12; worst-to-first divisions about 0.5–1.5 a season; bottom five to champion next season rare to never; teams with no playoff trip in 20 ≤ 3; sd of 20-season win % 0.06–0.12 |
| 6 | Long-run AI cap health | **partly**: cap hell (room under 2 % three seasons), mean dead money, cap use, over-cap, daily legality. Missing: committed next-season cap over 100 %, teams with dead money over 20 %, starters cut for cap, cash-floor shortfalls, rollover. (The "league cash under 95 %" FAIL row is removed: superseded by #17, which drops the league-wide minimum) |

**Biggest gaps:** (1) whole proposals with **no system yet**: #14 analytics, #17 cap changes, #18 between seasons,
#23 league identity, #38 draft board, #47 situational, #48 ST units, #49 budget (new model), #55 reporters, #57
rating ranges, #63 rumours (sources), #76 draft grades, #78 facilities (new model), #83 league office, #84 other
leagues, #15's goals / labels / goal swaps. (2) **#21 draft outcomes**: no starter / star / bust rates by round, no bust
causes, no scouting-quality test. (3) **Champion variety / dynasties** (old §5, #18) not measured at all. (4) Missing
checks on built systems: #3 scheme learning period and variety, #26 proficiency (none of 4), #9 conditional picks and
star-trade pick slots, #11 planner calibration, #8 mentored growth edge, #87 "no single reason" and "drops explained".
(5) **#89 rating-effect test** runs (`tools/tune/impact.cpp`) but 52 of 91 rows FAIL ("moves nothing").

**Not in the tables** (checked against each status line 2026-12-03): approved with no soak checks: #27, #71, #82
(its soak rows exist anyway: `injuredlist`, 5 ok), #108, #110 (its commentary checks are tests, not soak rows), #118.
**No approval recorded:** #22, #32, #33 (each "revised after Rob's review"; #22 is relied on as approved by #26 and
#127, review H5). **Superseded, replaced, dropped or closed:** #04's old draft (superseded by the approved #4 review,
which is in the tables as #04), #29 (replaced by #49 B7), #60 and #66 (dropped), #68 (closed, folded into #27), #73
(dropped, merged into #45). **Parked:** #35, #37 (play styles settled by #108), #138, #139. **To be scoped:** #51.
**Proposed:** #148. **Not proposals:** BRIEF, group 7 overview. (#30's status says "reviewed by Rob … and revised",
not "approved"; it stays in the tables as before, review M14.)

## Register

### #02 / #21 Draft classes and draft soak
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Rookie overall by round: R1 ~69 (60–79), R1 potential ~84, R2–3 ~62, R4–7 ~56, UDFA ~50 | built | draft: 5 rookie rows · ok |
| Development measures (within 6 ~20 %, room 15+ ~25 %, ≤3 ~5 %, late growth ~10 %, peak early / late ~10 %) | built | development: 6 rows · within-6 **watch** 26.5 [20s watch 27.1]; rest ok |
| Same measures within each round band (±5 points) | partly | only peak early / late for R1 and R4–7 (ok); the other four measures by band missing |
| Outliers per 10 seasons: elite mid-30s 2–4, elite by 22 3–5, bloomer 3–6, early cliff 3–5 | built | outliers · bloomer **watch** 7 [20s 12]; mid-30s ok 2 [20s **watch** 1.5]; others ok |
| 95+ rating on a sub-75 player ~1–2 a class | built | development · **watch** 20.9 |
| Extreme-tail dials ~2 % of a class | missing | |
| Class level sd ±1–2; group level sd larger (±3–5) | partly | "Group talent spread ... over the class-to-class spread" ok 2.85; class sd alone missing |
| Every group sees a weak and a deep year in 20; volume drifts within ±25 % and returns | missing | |
| Pundit read matches group label 55–80 % | missing | (draft.md shows the table, no check) |
| Prospects with potential 85+ 10–35 a class; highest potential ≤ 92 | partly | draft-class.md guardrail "potential above the cap" pass; counts missing |
| Body limits never broken | built | draft · ok 0 |
| Draft-age shares ±4 of #2 §6; juniors returned 15–40 a year | partly | "Juniors, % of a class" ok 26.5; age shares and returners missing |
| International share | built | draft · ok 4.23 |
| Growth by timing third within ±8 %; peak vs base by dial | missing | |
| 90 % of physical potential by year 5 by draft age; career length age 21 vs 24 | missing | |
| Peak above potential ≤ +3 | built | stars "above potential + 3 (never)" · ok 0 |
| Reached Starter / Star by round; bust rate R1 / R2–4 20–35 % | missing | (draft.md lists steals / busts, no check) |
| Busts and hits by cause; "other" ≤ 10 %; week-1 starters by round 45–60 / 30–40 / 8–15 % | missing | |
| Scouting: best staff MAE ≥ 30 % smaller; hard-to-read more busts and steals; readability flips ~1 in 10; leaning shift small; user-style vs AI ≤ 5 pts | missing | |
| Scout leaning effects (#2) | missing | |

### #03 Scheme knowledge
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Learning period after play-caller change (~half a season to Competent, unrelated) | missing | |
| Win effect of a scheme change (−0.5 to −1.5 wins) | missing | |
| Team proficiency spread; Expert players rare | built | schemes: offence 12.46, defence 11.76 (9–16), Expert 2.52 % (1–20) · ok |
| Assignment errors per game by proficiency | no system | the sim doesn't read scheme proficiency for errors yet |
| Scheme variety over 20 seasons (no convergence) | missing | |

### #04 Tendencies review (04-tendencies-review.md, approved 2026-12-03; supersedes 04-coachable-tendencies.md)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every tendency's league spread stable over 20 seasons (no drift to one end); coaches too | not audited | overlaps #137's "spread stays wide" |
| AI tendency work picked only for mismatches, rare (a few players a team a season) | not audited | |

### #05 Player relationships
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Practice fights 3–6 a team-season; escalations ≤ ~1 | built | relations · ok 3.58 / 0.44 |
| Notable ties 1.5–3 good, 0.3–1 bad; Hostile pairs 0–3 | built | relations · ok 1.78 / 0.43 / 0.57 |
| Free agents passing on a team over a Hostile teammate ~2 % | missing | system in negotiation.cpp ("friends" factor) |
| Agents' ties near Neutral | built | relations "Agents' ties ... mean strength" · ok 0.56 |
| Hostile pairs sharing a social group near zero | built | relations · **watch** 0.37 (0–0.3) |

### #06 Locker-room escalation
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Breaks by tier: Minor 4–8, Major 1–3, Extreme ≤ 0.5 | built | escalation · ok 5.19 / 1.74 / 0.17 |
| Repeat breaks within 6 weeks near zero (except on new grievances) | built | escalation · **watch (target loosened in the register, not in the proposal)**: 10.1 passes only because the row allows 0–15 |
| Good events 2–5, split by kind | partly | count ok 3.06; split by kind missing |
| Ultimatums ≤ 1 | built | escalation · ok 0.40 |
| Holdouts reaching stage 2 (a few a league-season) / stage 3 (rare) | partly | "Holdouts turned public trade demands" ok 0; stage 2 count missing (target changed 2026-12-03: stage 3 was ≈ 0; verdict is against the old target) |
| Permission-to-seek trades a season (a handful) | missing | |
| Buy-in and atmosphere vs team results | missing | |

### #07 Conditional promises
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Promises by kind and status | partly | "Promises made" **watch** 19.6 (0.5–6), "Kept" ok 86 %; by kind and missed / void missing |
| Broken after met ≤ 5 % | built | promises · **watch** 7.94 |
| Credibility spread at 10 and 20 seasons, no collapse or pile-up | built | lowest **watch** 90 (15–70), highest **watch** 100 (50–99): piling up |
| Conditional promises met 40–60 % | built | promises · **watch** 22.2 |

### #08 Mentoring
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Young players with a mentor (AI) 40–70 % | built | mentoring · **watch** 14.8 |
| Personality drift by age within the cap; no drift to extremes | partly | "Trait drifts past their season limit" ok 0, "Season drift used" ok 17.8; by age missing |
| League work ethic / professionalism flat over 20 seasons | built | mentoring · ok 0.15 / 0.09 |
| Mental growth, mentored vs not (edge ≤ ~10 %) | missing | |

### #09 AI valuation
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Player trades a year 40–70 | built | churn · ok 64.8; by window missing |
| Draft-weekend pick-only trades 25–40 | built | churn "Pick trades a year" · ok 32.2 |
| Top-3 % player for a package under half of him: 0 | built | ai · ok 0 [20s **watch** 1] |
| Scripted hauls accepted by most (near half) | built | ai · ok 0.58 |
| Philosophy scales: top vs bottom fifth differ | partly | FA spend fifths ok 27.3, trades fifths ok 1.44, haul gap **watch** 7.9 (10–70); trade-up and cut-sooner scales missing |
| Uncertainty fifths: claims ~230, trades ~90, aggressive more fliers and misses | built | fog · ok 232 / 104.5 / 6.69 / 12.67 |
| Deadline sellers under 10 % odds: most sell | built | ai · ok 97 % |
| FA spend share of room ~20 / 50 / 85 % by spends ↔ thrifty | partly | only the gap (ok); the three levels and year-to-year variety missing |
| Conditional picks: met vs priced P within ±10 | missing | conditional picks in trades.cpp |
| Picks traded with a star: projected vs actual slot bias < 3 | missing | |
| FA signings at or near the minimum 25–35 % | built | ai · **watch** 20.6 [20s ok 26.1] |
| Veterans' asks after 3 weeks down 20–40 % | built | ai · ok 33.3 |
| Top-10 QB / WR / CB / Edge / LT reaching FA 0–5 % | built | ai · all ok 3.8; QB **watch** 6, Edge **watch** 7 [20s all ok] |
| Negotiation harness: withdraw / lowball loops never beat a fair offer | partly | unit test "lowballs refused"; scripted loop harness missing |
| AI value vs truth rank correlation 0.6–1 | built | ai · ok 0.66 |

### #10 League moves and news
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Player trades by window (pre-draft ~30 %, cut-down ~33 %, in-season ~32 %) | partly | yearly total ok; window split missing |
| Deadline-day trades 6–10 | built | league · **watch** 15.9 [20s ok 9.95] |
| AI in-season signings and claims 8–20 | built | league · ok 12.8 |
| Injuries by severity | built | injuries rows · ok |
| Moves with a reason code 100 % | built | league · ok 100 |
| Headlines a week 6–10 (≤ 15 deadline day) | partly | weekly mean ok 9.07; deadline-day cap missing |
| No headline on a low-profile player without reason | built | league · ok 0 |
| Volume by team and window | partly | league totals only |
| Injury-report bends ~10 % | built (retired) | 20s row ok 10.6; bends dropped by Rob 2026-11-24, replaced by #94's rows |
| Needs filled twice in a week by the same team: 0 | partly | **watch (target loosened in the register, not in the proposal)**: the row's target was relaxed to 0–10, so 6.8 reads ok; against #10's 0 it doesn't |
| Sim time a season with audit on, within 08 X7 budget | missing | |

### #11 Succession planner
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Calibration: actual overall a year later inside the shown range 75–85 % | missing | projection engine built (AV1) |
| Narrower ranges for better staff, same hit rate | missing | |
| AI starting-slot holes on opening day ≤ 1 a team | partly | depth "Starting slots empty at the season's end" ok 0; opening day missing |
| Flags per screen ≤ 8 | no system | planner flags not built |
| Hole / Weak starter rates by the starter bar | no system | |

### #12 Saved depth charts
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Auto starter changes, no injury ≤ 3 | built | depth · **watch** 3.38 |
| Starting slots empty at kickoff: 0 | built | depth "at the season's end" · ok 0 |
| Players back at their own number after returning from injury 100 % (unit test) | built | test_roster_mgmt "#12 an unavailable pinned starter waits" |
| **Locked** entries changed by staff, any mode: 0; **Set** entries changed by staff in a mode that doesn't allow it (Me): 0 (unit tests) | built | test_roster_mgmt "#12 pins at any rank ... staff keep it" (target changed 2026-12-03: was one "pins never changed by staff" rule; verdict is against the old target, the Locked / Set split is not checked) |
| Saves with old overrides load each as a rank-1 "until further notice" entry 100 % (migration test) | missing | no migration test found |

### #13 Staff loop (mgmt/group8)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Head coach changes 4–8; coordinator changes 15–30 | built | g8 staff rows |
| Mean HC age 50–56; first-time HC 42–48 | built | g8 |
| HCs who were pro players 20–40 % | built | g8 |
| Role fit drift a season ±0.05 | built | g8 |
| Pool per opening at Black Monday ≥ 3 / 2.5 / 2 | partly | g8 "People in the staff pool (mean)" 60–250; per opening by role missing |
| Pool top-ups ≤ 10 | built | g8 |
| Inflow by stream 10–20 / 25–35 / 25–35 | built | g8 |
| Raise requests 1–4; release requests ≤ 0.5 | missing | g8 staff_requests.cpp |
| Staff leaving through mood 10–30 | missing | g8 staff_morale.cpp |
| Clinics 1–5 (AI) | missing | g8 |
| Mean salary vs table ±20 % | built | g8 |
| Teams over staff budget 0; required roles unfilled 0 | built | g8 "Clubs over the football staff budget", "Seats short of a club's staff list" |
| Staff-hire picks 2–8 | built | g8 |

### #14 Analytics department
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| League 4th-down go rate, 4th-and-1 in the opponent's half: unchanged at middle aggression (10) | no system | department not built (only #14 B1 sim bridge) (target changed 2026-12-03: was "unchanged at middle openness; +5–15 pts old-school → analytics"; verdict is against the old target) |
| 2-point tries 4–10 a team-season | missing | sim plays 2-pt tries; no row |
| Challenges 8–20, success 40–55 % | no system | no sim challenge logic |
| WP calibration ±3 points per bin | no system | |
| Win difference in simmed games, a director vs none, same rosters: about 0 (he advises you; the head coach calls simmed games) | no system | (target changed 2026-12-03: was "G = 1 vs none +0.2 to +0.6"; verdict is against the old target) |
| Analytics spend ≤ 3 % of staff budget | no system | |

### #15 Owner model
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| GMs fired a year 2–7 | built | owner · ok 4.0 [20s 4.8] |
| GMs fired in their first season: rare, well below the year-3-on rate (firing allowed in any year since 2026-11-25) | missing | (target changed 2026-12-03: was 0) |
| Firings with no warning: 0 | built | g8 seat "Warnings before every firing (%)" |
| Mean GM tenure at firing 3–6 | partly | g8 "Mean GM tenure (terms that ended)" 4.5–8, all exits not firings |
| Firings where the worst area wasn't Winning 10–35 % | no system | #15 areas not built. (#15 now drops the worst-area rule: overall is the weighted mean, Winning weighing more than the other four combined; the check is kept as the proposal writes it) |
| End-of-season overall labels: Very high 5–15 % · High 20–35 % · Neutral 30–45 % · Low 10–20 % · Very low 3–10 % | no system | (target changed 2026-12-03: was "labels spread") |
| Expectation accuracy ≤ 2.5 wins; above / in / below band 35 / 25 / 40 % | no system | |
| Goal swaps: share accepted 35–60 % | no system | (target changed 2026-12-03: was "pushback accepted"; the swap replaces §5's pushback) |
| Culture goals met 40–65 % | no system | |
| Emergency meetings 4–10 a season | missing | g8 owner.cpp logs them |

### #16 Your career (mgmt/group8)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| GMs fired 2–7 (hard 12) | built | owner · ok 4.0 |
| Seats opened 3–9 | built | g8 |
| Retreads 20–45 %; promoted from AGM / director 40–70 % | built | g8 |
| Mean GM tenure 4.5–8 | built | g8 |
| Fired GMs rehired within 2 cycles 25–50 % | built | g8 |
| Interim past the combine: 0 | built | g8 |
| Warnings before every firing 100 % | built | g8 |
| User proxy interviewed ≥ 95 % / hired within 2 cycles 100 % | built | g8 |
| GM style carried: old and new clubs' trade / draft behaviour correlate | partly | g8 "A moved GM's club runs his philosophy" (inputs, not behaviour) |

### #17 Cap changes
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Cap growth 5–7 %, sd 3–5, flat 10–20 %, big 15–25 %, never falls, no repeats | built | cap "Model: …" rows (50 seasons × 20 seeds): mean 6.24 ok; sd **watch** 5.15; flat 13.1 ok; big 18.1 ok; 3rd in a row 1.0 % ok; never falls ok; repeats 1.0 % of pairs ok. League: 5.27 % ok, never fell ok |
| TV deals every 5–11 seasons, spread of jump sizes | built | Model: mean 8.1 seasons ok, none outside 5–11 ok, all 4 sizes ok; League: deals 0.15 a season ok |
| Over the cap after compliance: 0 | built | cap "Teams over the cap at week 1" ok 0; invariants ok 0 |
| Floor shortfall ≤ 2 teams a block | built | cap "League: teams short of the cash floor, a 4-season block" ok 1.0 [10s 1.2] |
| Dead money in band through flat years; no cap-hell spiral | partly | "Mean dead money" **watch** 13.4 [20s ok 11.9]; cap hell ok 0; dead money by flat vs other years missing |
| Top-5 FA APY share of cap ±15 % across jumps | missing | jumps exist (#17 M2); no row |
| More extensions before a jump, front-loading before flat years | partly | core extensions before / after a jump ok 2.17 [20s ok 1.37]; the front-load row needs a flat year read ahead and a normal one in the run (not shown in either run) |

### #18 Between seasons
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Proposals 2–4 a year, 3–8 passed a decade, rare flip-backs | built | committee · drafted **watch** 1.8 [20s 1.6] (ratchets shrink the list); passed ok 6.0 [20s 5.5]; meetings with none ok 56 %; flip-backs ok 0 [20s **watch** 1.5: one, the punt touchback back after exactly 5 seasons] (group 10 M4) |
| Scoring stays in band over 30 seasons | built | committee · ok 22.0 [20s 23.0]; seasons outside 20–26 ok 0 % (placeholder engine: era drift + each change's estimate) |
| Return rate moves with the kickoff rule | no system | kickoffs aren't read by the engine; no kickoff item to vote on |
| Scheme diversity (no family > 50 % for more than about 10 seasons, Rob 2026-12-03 as #123; 3 families with 3+ teams) | built | schemes · largest family ok 28.1 % [20s 29.4]; 50 %+ runs ok 0; under 3 families ok 0 %; champion's family 3 seasons on **watch** −0.9 [20s −0.2] (0–15) |
| Dynasties: longest title run, titles by top team | built | dynasty · longest run ok 2 [20s 2]; top club ok 20 % [20s 15] |
| International / extra games never break travel rules | built | committee · ok 0 [20s 0]; international games 1.4 a season [20s 1.7] |
| League days on the timeline once a season (annual meeting, December projection, cap day, Black Monday) | built | timeline · ok 1.00 each (group 10 M1) |
| New league years with voted rule changes in force | built | timeline · ok 0.40 a season [20s 0.40] (M4's votes; 0–1) |

### #19 Joint practices
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| AI teams holding joint practices 40–60 % | built | joint · ok 45.6 |
| Camp injuries with vs without (small gap) | missing | |
| Scuffles a few; brawls 0–2 | built | scuffles **watch** 0.60 (1–8) [20s ok 2.0]; brawls ok 0 |
| Bubble-cut accuracy, holders slightly better | missing | |

### #23 League identity
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Rebrand in year 3: history continuous, fans recover in 2–3 seasons, merch bump | built | brand · 20 seasons: continuous, 0 name fails, dip -12 then +6 (watch), merch x1.20 |
| Every shipped and AI name passes the name check | built | brand · ok 0 (also a test) |

### #24 Wording standard
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Spread of words and letters: coaches per quality letter (target shares open until the 13-letter cut points are set), pro verdicts, approval and owner-standing steps, morale | partly | approval words (#41) ok; coach letters, verdicts, morale missing (target changed 2026-12-03: was five quality words 25 / 35 / 25 / 10 / 5 %; verdict is against the old target) |
| Owner standing vs firings: time at Very low by patience | missing | |
| No leaks in the player-facing export: no numeric rating for another club's staff, no hidden rating, no approval or standing number (unit test) | built | test_export hidden-field check |

### #25 Exact ratings
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Year 4+ exact by week 4 60–90 %, ~100 % by season end; years 1–3 0 % | built | fog · ok 84.8 [20s **watch** 90.9] / ok 92.1 / ok 0 |
| Exact by week 9 | missing | |
| Half-width at season end: rookies ±3–8, Y2 ±2–3, Y3 ±1–2 | built | fog · ok 4.87 / 2.00 / 1.02 |
| Belief error after a 3+ change ≥ 2 | built | fog · ok 3.24 |
| Exact potentials shown: 0 | built | fog "Narrowest own potential band" · ok 4 |
| AI vs user teams same rates | missing | |

### #26 Proficiency by position
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Starting snaps below 90 proficiency < ~5 % | missing | proficiency in code |
| Position changes a team-season and share reaching 90+ | missing | |
| New position + new scheme: never below ~60 % of mental ratings | missing | |
| 90+ players per position in range | partly | league "Rostered 90+" ok 8.4 against #20 R-Q4's 8–20 (soak.md marks it watch against the old 20–80); per position missing |

### #28 Practice-report duty
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Own-player band, strong vs weak readers | built | reports · ok 0.90 |
| Shown-grade error by reader | built | reports · ok 1.79 |
| No team chronically overloaded | built | reports · ok 0 |

### #30 Why? scope
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Unit test: for every kind, Why? payloads carry no numeric field except the two exceptions; no hidden rating, potential, profile or curve; a word-shown value never carries its number | partly | per-system tests (e.g. test_approval41); no test over every kind (target changed 2026-12-03: worded more exactly; verdict is against the old wording) |

### #31 Consistency
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Off days per player by consistency band | missing | |
| Mean weekly practice grade ≈ 60 | built | practice · ok 58.5 |
| League mean overall flat | built | trend · **watch** −0.21 [20s ok −0.03] |
| Same seed + decisions → identical season, extended to 11v11 | partly | mgmt determinism tests; sim extension not checked |
| Team injury counts vs a Poisson spread | missing | |

### #34 Position impact
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Top contract per position tracks measured value | built | cap · **watch** 46.7 (80–100) [20s 40] |

### #36 Scouting reveals
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Coverage by draft day ~50 / 120 / 140 / 75, by budget | partly | 4 rows ok; by budget missing |
| Football / character / medical % at draft (R1 ~80 / 50 / 70; Day 3 ~40 / 15 / 50) | built | fog · all ok; at season end missing |
| Strong notes found ~90 % by 75 % | built | fog · ok 89.0 |
| Interviews / visits used (45 / 30) | built | fog · ok 45 / 30 |
| False notes ~3 %, more for weak judges | partly | "Wrong notes" ok 3.53; by judge missing |

### #38 Draft board
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Gap mix at draft and August matches the band table | built, not run | consensus · draft-day within 2 (14-26), 41+ off (3-9), August within 2 (5-11) |
| Consensus top 32 overlaps truth less in August than at the draft | built, not run | consensus · top-32 overlap, draft minus August (> 0) |
| Combine risers 30+ places, mostly worse | built, not run | consensus · combine risers worse than their new rank (50-100 %) |
| Stronger scouts beat consensus over 5 drafts | missing | consensus and scouting exist today |
| Every pick made; AI trade-ups a few a round | partly | pick trades ok 32.2, draft-day share ok 100; trade-ups per round missing |

### #40 Trades, contracts, FA
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Teams over the cap after week 1: 0 | built | invariants daily legality · ok 0 |
| Cap hell rare | built | cap · ok 0 |
| Restructures about the pro rate | built | cap · ok 1.07 |
| AI June-1 designations a handful | built | cap · **watch** 0.20 (1–15) |
| Top-10 at 5 positions reaching FA 0–5 % | built | see #9 |
| FA deals one year ~78 % | missing | |
| Player trades 40–70 | built | churn · ok 64.8 |
| Verbal agreements falling through a few % | built | fa · ok 4.48 |
| Undrafted bonus budgets mostly used | built | fa · ok 0.69 |
| Holdouts into the season 0–2 | built | churn · ok 0.60 |
| No-trade clauses waived (most, good destinations) | partly | "No-trade clauses in force" ok 7.6; waived share missing |

### #41 Approval groups
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Each group spreads across all five words over 20 seasons; none stuck at Neutral | built | approval · **watch (target loosened in the register, not in the proposal)**: 3.6 / 3.2 / 3.0 of 5 pass the row's 3–5, not #41's all five |
| Players word differs from buy-in on ~25 % of teams | built | approval · ok 32.5 |
| Staff Very low loses more coaches; candidates prefer High | missing | needs g8 staff loop |
| Media: liar reaches Low in a season; quiet winner drifts up | missing | |

### #42 Agents as people
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Stars at big agencies ~half+ | built | agents · ok 70 |
| Clients per agent a few to ~25, big agencies more | built | agents · ok 58.4 (row 15–60), ratio ok 1.39 |
| Opening inflation by style in bands | built | agents · ok ×3 |
| Relationships mostly Neutral, a few Close / Hostile | built | agents · ok 78.6 / 0.21 / 0 |
| Holdouts by hardline agents more, still rare | built | agents · ok 6.67 |
| Accurate leaks, honest agents most | built | agents · ok 63.2 / 26.1 |

### #44 GM philosophy
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| "Balanced" ~20 % | built | gm · ok 25 |
| No label above 25 % | built | gm · **watch** 27.5 |
| Group cap share higher where the slider is high | built | gm · ok 1.65 |
| League positional pay near #34's baseline | partly | cap top-contract row **watch**; slider-neutral check missing |
| HC hires match strong scheme preference | built | gm · ok 100 |
| Character-risk picks fewer for high professionalism | built | gm · ok 0.93 |
| Drift small; labels change for a few a year | built | gm · ok 3.2 |

### #45 Contract structure
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Guaranteed at signing: QB 75–85, premium 60–70, others 45–55 % | built | contracts · QB **watch** 86.7; premium ok 69.1; others ok 47.1 |
| Market resets a handful; top deal holds its cap share | partly | resets ok 5.6; cap share by position = the #34 watch row |
| Asks by standing above peers | missing | |
| FA deals one year ~78 % | missing | |
| Deals at the minimum ~29 % | built | ai "FA signings at or near the minimum" · **watch** 20.6 |
| Deals with incentives | built | contracts · ok 3.69 |
| Escalators / incentives earned | built | contracts · ok 15.4 |
| Role terms broken a handful | built | contracts · ok 7.8 |
| High-tax teams pay slightly more | built | contracts · **watch** 1.08 (1–1.06) |
| PS players poached | built | churn · ok 19.4 |

### #46 Fast mode
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Budgets measured as the engine grows | partly | tools/tune fastcheck: MATCHES, 0 failed (tuning-fastmode.txt, 2026-11-22); time budgets not tracked per change |
| Full engine everywhere: #34 impact and results from one engine | no system | full engine everywhere not built |

### #47 Situational football
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Short yardage + goal line 8–12 % of snaps | missing | packages exist (depth.md: 4 % + 4 %); no row |
| Trick plays one per 2–3 games, unseen better / repeated worse | no system | sim tendency exists, nothing reads it |
| 3rd-and-1 and goal-line TD rates in real ranges | no system | #47 not built |

### #48 Special teams units
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Core ~8 and 4–6 aces; aces stay on rosters | no system | |
| Returns, touchbacks, blocks, fakes in real ranges | missing | sim plays them; no row |
| Great unit worth a modest edge | no system | |

### #49 Budget and finance
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Big FA bonuses ≤ ~4 a team, mean 1–2 | no system | #49 model not built (older MG31 budgets only) |
| Elite coaches ≤ half a team's roles | no system | |
| Budget after title +8 % / losing −5 %, then back | no system | |
| Richest vs poorest spread doesn't widen > 10 % | partly | "Revenue spread" **watch** 1.23 (1.3–2.6) [20s 1.29]; trend over time missing |
| No team stuck under a floor | no system | |
| Downward loops recover in ~4 seasons; none below ~70 % | no system | |
| Hoarding funds ≤ one big project | no system | |
| Players' cash meets the league floor | built | #17 removed the league-wide floor; each team's floor: cap "teams short of the cash floor" ok 1.0 |

### #54 Plan mode
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Plan vs reality: same cap effect | built | plan · ok 0 |
| Comp-pick forecast matches awards | built | plan · ok 80.1 / 100 |
| Delegated lines within limits, with reasons | built | plan · ok 0 / 0 |

### #55 Reporters
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Rumours true: insiders 75–85, beat 60–75, hot take 35–50 % | no system | |
| Insiders break ~half of big trades early | no system | |
| Graders differ by a letter or two; none right most often | no system | |

### #56 Players' posts
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Posts a team-week about 2–5; share negative about 10–20 % | built (2026-12-11, not yet run) | posts · "Posts a team-week in season", "Negative or cryptic posts (% of in-season posts)" |
| Every negative post traceable to a reason (a break, a benching, a friend cut) | built (2026-12-11, not yet run) | posts · "Negative posts with no traceable reason" (0) |
| Fan-confidence movement from posts a small share of the total | built (2026-12-11, not yet run) | posts · "Fan-confidence movement from posts (% of all movement)"; "small" read as 0–15 %, placeholder (#56) |

### #57 Rating ranges
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Nobody past his position's ceiling except the freak rate | no system | ranges not built |
| Elite share 2–3 % per position; top speed near the ceiling | no system | |
| Combine 40 means and spreads match research | no system | |
| Starters keep their overall after the re-tuning (point 9's centres move; the overall targets follow) | no system | (target changed 2026-12-03: was "typical starters unchanged") |

### #58 Poaching and roster games
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| PS players poached (a few dozen) | built | churn · ok 19.4; roster offers ok 42.5 |
| Original team keeps a minority, mostly by promotion | built | "stayed" **watch** 53.9 (10–45); by promotion ok 75.6 |
| Cut-down claims mostly by top-order teams with needs | built | roster · ok 62.0 |
| Stashed players mostly return | built | roster · ok 67.6 |
| Blocking claims rare | built | roster · ok 1.75 |

### #61 Multi-team trades
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Three-team deals 0–3 | built | trades3 · ok 2.75 |
| Nearly all salary or asset mismatches | built | trades3 · ok 100 |
| Positive value for all three | built | trades3 · ok 0 at a loss |

### #62 Trade logic (Part D)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Player trades 40–70, steady | built | churn ok 64.8; trades62 CV ok 0.06 |
| All trades ~90 | built | churn · ok 105.2 (85–110) |
| Pick-only trades vary, mostly draft day | built | trades62 · ok 0.16 / 100 |
| Deadline-week trades 6–12 | built | trades62 · **watch** 16.8 |
| Blockbusters 3–8 | built | trades62 · **watch** 31.8 |
| Stars traded 0–3 | built | trades62 · **watch** 9.0 |
| Player vs pick-only share | missing | target to source |
| Sub-10 % teams that sell 50–90 % | built | trades62 · **watch** 100 |
| Division trades rarer than chance | built | trades62 · **watch** 1.28 |
| Three-team 0–3 | built | see #61 |
| Directions / deadline flow | built | see #80 |
| AI offers to you 1–2 a week | missing | |
| Lopsided trades rare, explained by fog | partly | top-3 % package row ok 0; general lopsided measure missing |

### #63 Rumours
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Rumours a team-week 1–3 in season (3–6 around the deadline and in the offseason) | missing | #10's rumours in news.cpp |
| Share True by source: good scouts and Close GMs 70–85 %, Hostile GMs and loose agents 30–50 %; overall 55–65 % | no system | #63 sources not built |
| 40–60 % of trades rumoured first | missing | |
| Morale hits from rumours a small share | no system | |

The "caught plants" row is removed (2026-12-03): #63 has no planting or testing (Rob Q4, Q5).

### #65 Agency business
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| First-round picks signed by big agencies about 70 % | built, not run | agency · "First-round picks signed by big agencies (%)" 60–80 (2026-12-11) |
| Players switching agents about 4–6 % a season, most before a big contract | built, not run | agency · "Players switching agents a season (%)" 4–6; "Agent switches before a big contract (%)" 50–100 |
| Big agencies over 20 seasons about 4–6, none holding most of the league | built, not run | agency · "Agencies running (big agencies)" 4–6; "Clients held by the biggest agency (%)" 0–40, fail over 50 |
| Clients per agent a few to ~25, big-agency agents more | built | same target as #42's row (agents · clients per agent, most; big over independent) |
| Bundles uncommon (a few a season league-wide), most discounts, few leverage | built, not run | agency · "Packages offered a season, league-wide" 1–10; "Packages that are discounts (%)" 60–100; "Leverage packages a season" 0–3 |
| Statement deals: switched players' first asks slightly above similar players' | built, not run | agency · "Statement deals: switched players' opening asks over similar players' (points)" 0.5–6 (same style) |

### #69 Player valuation review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Price parity within ±15 % across prospect, pro and pick of equal expected worth | not audited | |
| Top contract per position tracking #34 (80–100); value against truth 0.66+ | not audited | same measures as #34's top-contract row and #9's "AI value vs truth" row |
| Draft starter, bust and surplus rates by round in the real-league bands (Q7) | not audited | overlaps #21's by-round rates (missing) |
| #62's exploit probes all failing as intended; no position systematically under- or overpaid | not audited | |

### #70 Labels and names
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Play styles still spread with tendencies added (no style empty or above about half its group) | not audited | #113's check, see #113 |
| The no-clash test passes (each word in one family) | not audited | |

### #72 Contract grades
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Most deals B–C, a few A or F | built | grades · B–C **watch** 32.7, A **watch** 35.6, D/F **watch** 31.7 |
| Media right at signing ~half to two thirds; staff better with ratings | built | grades · ok 55.0 / 0.60 |
| Big deals ending C or worse, sizeable | built | grades · **watch** 79.9 (20–60) |
| GM records spread | built | grades · ok 0.67 |

### #74 Tendencies and QB styles (tools/tune, not franchise soak)
Re-checked 2026-12-03: #74's soak rows are unchanged. Its style label is now #108's play style (#70 Q1) and its drift
(A4) is replaced by #137; drift and spread checks live under #04 (the tendencies review) and #137 below, not here.
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| QB average throw depth ~6.5–9.5 yd | built | tuning-tendencies.txt: 10th–90th pct 6.5–8.3, median 7.4 |
| Interceptions by style (gunslingers up, managers down) | built | 2.10 → 2.56 % by quartile |
| Scramble rate by style | built | 2.65 → 6.28 % by quartile |
| Ball hawks: more INTs and big plays allowed | built | INTs flat 2.46–2.47 % (doesn't move); big plays 8.81 → 9.21 % |
| Hitters vs wrappers: forced fumbles and misses | missing | |
| Same ratings, different tendencies: different lines, similar points | partly | points margin by ball hawk flat; no per-profile stat-line check |
| Against type ~1 in 4 | built | tuning-tendencies-mgmt.txt: 29.2 % |
| Plan followed; low-coachability freelance a little | missing | |

### #76 Draft grades
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Draft-night grades spread; hindsight centred on C | built, not run | draft grades · night letters in use (6+); locked 3-year grades, steps from C (-1..1) |
| Night grades predict hindsight weakly; good scouts beat it | missing | data kept (pickGrades night + grade3, scoutReads); no row yet |
| Learned slot curve stays near the start curve | missing | the learned factor is built (after 10 locked drafts); no row yet |

### #78 Facilities
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every facility word in use; no drift | no system | #78 model not built (older facilities only) |
| Poor market can hold Good or better in a fair share of its parts (share open, now that six facilities became four groups of about 33 parts) | no system | (target changed 2026-12-03: was "Good in 3 of 6") |
| Best vs worst facilities on wins < a good staff | no system | |
| AI going broke on projects: none | no system | |

### #80 Team direction
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Mix: 0–3 Win now, 0–3 Blow it up, rest spread | built | direction · ok 3 / 0; "in use" **watch** 3.4 (3.5–5) |
| Deadline trades from Rebuild / Blow it up to Win now / Contending | built | direction · **watch** 34.7 |
| Rebuilds keep young players; Blow it up sells starters | missing | |
| Win now trades most future firsts | built | direction · **watch** 0.64 |
| Rebuild snaps for youth; most improve in 3–4 seasons | missing | |
| Flip-flops rare | built | direction · ok 0 / 0.4 changes |

### #81 In-season free agents
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| In-season signings per team | built | fapool · ok 5.45 |
| Tryouts 0–4 a week, more after injuries | built | fapool · ok 2.49 / 2.92 |
| Rust visible early, gone in a few games | built | fapool · ok 0.41 / 0.03 |
| Veterans retiring unsigned, mostly 31+ | built | fapool · **watch** 82.8 (3–80); 31+ **watch** 59.8 (60–100) |
| Emergency signings vs PS promotions both common | built | fapool · ok 41.4 / 95.3 |

### #83 League office
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Suspension lengths spread; strict eras longer | built | office · model strict/lenient ok 1.85, least-used length ok 18.4; eras ok 1.26; this run's least-used **watch** 4.1 (10-60) |
| League incidents a season in band | built | office · ok 68.3 (30-110); vs curve ok 1.01; offseason ok 51.2 % |
| No incident at 18+ professionalism | built | office · ok 0 |

### #84 Other leagues
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| A few return from the spring league; a few start within 3 seasons | built | spring · returns ok 84-88 a season (20-100); new starters ok 6.6-7.5 a season (0.5-8); 8-season soaks |
| Late bloomers from these leagues, a handful a decade | built | spring · bloomers (24+ at the spring) 8.8 ok / 11.3 **watch** a decade (2-10) |

### #85 Exploit and weakness pass
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every area's referee groups: fog and logic averaging within ±5 % | not audited | |
| Every strategy bot within its designed edge of the honest baseline over 20 seasons (3 seeds) | not audited | |
| You-vs-AI splits: no gap | not audited | |
| #62's bad-contract dump probe failing as intended | not audited | |

### #86 Trade history
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Lopsided trades (two grades apart) a minority, under about 20 % | built 2026-12-11, not run | trades: "Lopsided settled trades, share" (World::tradeHistory; overlaps #62's "lopsided trades rare") |
| Ties dropped by trades a small share of all tie changes | built 2026-12-11, not run | trades: "Tie reasons from lopsided trades, share of all" (placeholder under 2 %) |
| No pair of AI GMs stops trading entirely because of one deal | missing | the ask fades over 3 seasons and needs the same two men in the seats; no row yet |

### #87 Room measures (F5)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Level shares ~25 / 45 / 18 / 9 / 3 % | built | room · all five **watch**: 4.4 / 95.1 / 0.5 / 0.0 / 0.0 |
| No single reason drives most unhappiness | missing | |
| Every level drop explained by visible reasons | missing | |
| Team budget test (Part E) | missing | |

### #88 Talks and meetings
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Talks 1–3 a week, never a flood | built | talks · ok 2.31; meetings ok 3.67 |
| Each approach lands 40–70 % | built | reassure ok 66.5, praise ok 64.7; explain **watch** 75.7, challenge **watch** 90.9, promise **watch** 83.2 |
| No approach always best (always-Reassure / Praise loses to a mix) | missing | |
| Good-communicator HCs steadier rooms | missing | |

### #89 Ratings review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Rating-effect test (+20 on one player moves its outcome), standing soak check | built | tools/tune impact.cpp, tuning-ratingeffect.txt: **39 of 91 move, 52 FAIL** ("moves nothing"); not in the franchise soak |

### #90 Momentum
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Home win rate 53–56 %; home margin about 1.5–2 points; playoff and rivalry games a little higher | not audited | |
| After a swing, the next drive's scoring rate changes only a few points; comebacks from 14+ down at half in real ranges | not audited | |
| Teams with strong leaders lose fewer games after big swings against them, by a small margin | not audited | |
| A loud stadium with a good team measurably helps; an empty one doesn't | not audited | |

### #91 Hidden traits review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Off days, lapses and big moments at today's rates; flags per team-game at the real counts with the new fouls in | not audited | |
| Proneness 1 vs 20 at about a fifth vs two and a half times the average flags; dirty players draw most personal fouls | not audited | |
| Clutch players better in big moments, no more than the ±5 allows | not audited | |
| Gassed players lapse and hold more; tired teams' flags rise late in games, a little | not audited | |

### #92 Overall formula review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Overall's spread unchanged (league average, starters, top 5 %) | not audited | |
| Pay by position and overall inside the contract research's ranges | not audited | |
| #109's draft report and #114's cuts report unchanged in shape | not audited | |
| Every rating in the report has a bin; none left "Weight off" without Rob's decision | not audited | |

### #93 In-game injuries
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Injuries per team-game and the type, tier and body-part mix where #33 and the research set them | not audited | #33 is not approved (see "Not in the tables") |
| Contact-heavy positions hurt more in-game than today's weighting alone; specialists rarely | not audited | |
| Players returning hurt aggravate at #33's rates; win-now coaches send players back more often | not audited | |
| Concussions always out for the game | not audited | |

### #94 Injury report
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Questionable play 65–75 %, Doubtful 20–30 %, Out never | built | league · ok 65.7 / 24.9 / 0 |
| Poor doctor a step off 15–20 %, good under 5 % | built | league · ok 16.0 / 1.62 |
| No new stops or to-do items | missing | not measurable as a row; review item |

### #95 Coaching style
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| League 4th-down go rate within 5 % | built | tools/tune coachsoak: PASS (tuning-coachtendencies.txt) |
| Practice fatigue within 1 % | built | g8 league "Practice fatigue from coaching" |
| Coaches at each end ~1 in 6 | built | coachsoak PASS; g8 staff "low / high end" rows |
| Players' aggression no drift after 10 seasons | built | g8 league "Players' mean aggression, last minus first" |

### #97 Play-calling intelligence
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| A higher play-calling caller beats a lower one by a modest margin (about +1.5 to +3 points a game for coordinators) | not audited | same target as the #20 staff-effect test's coordinator row |
| Second-half scoring shifts after halftime adjustments (the better preparer gains a little) | not audited | |
| A very predictable team gets punished more as the game goes on | not audited | |
| Patient callers stay with the run longer, impatient ones drop it sooner (run shares by quarter) | not audited | |

### #98 Player intelligence
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Rates: screens about 11 % of dropbacks; RPOs 8–10 % of plays; play-action 20–25 % of dropbacks; simulated pressures 15–20 % of early downs; offside about 1 a game | not audited | play-action: see the calibration card (same band). Screens and RPOs: the card's #141 bands are 5.3 % and 5.0 % of plays (±2); #98 has no superseded note, so which governs is open |
| Every deception helps the trickster on average, more against a low-reading victim; none dominates | not audited | |
| Play-action about +1 yard an attempt, mostly on 8+ air yards, little on 3rd and long, no fade with repetition; a trick play repeated or on film loses most of its effect; a simulated pressure after real blitzes from the same look works best | not audited | play-action's edge: see the calibration card (#143) |
| A defender's "bites" rate in scouting matches his fooled rate in games | not audited | |

### #99 Just hired and legacy (#99, #100)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Just hired: over many starts, the opening count 3+, always an offer in the first cycle, offered seats skew to weaker teams | not audited | counters built (group 13b): `franchise_sanity` "just hired" rows from seatSoak jhStarts / jhOpenings / jhInterviews / jhOffered / jhOffers / jhOffersWeaker; not run |
| Legacy: the all-time table and Hall of Fame votes sensible over long saves (not every long-serving GM inducted) | not audited | see #119 |

### #101 Small extras
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| News counts per season inside the ranges (budget 3–6, ribbon-cuttings 3–8) | built 2026-12-11, not run | news: "Owner budget news a season (#103)", "Ribbon-cutting news a season (#106)" |
| No alert fires for something that wasn't public | built 2026-12-11 as a test | follow alerts read only follow.json's public kinds, the feed, rumours, the media's direction read and the interview lists (test_follow101); soaks play every club as AI, so no follows to measure |

### #104 Stadium and season tickets
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| New stadiums about one every 2–3 seasons league-wide; relocations a few in a long save, never your team | built 2026-12-11, not run | stadium: "New stadiums announced a decade", "Relocations this run", "Your team moved by its owner" |
| Season-ticket renewals by fan type sensible (Hardcore 90 %+ in a bad year, Fair-weather well below) | built 2026-12-11, not run | tickets: renewal league mean; in a bad year hardcore, fair-weather, the gap; clubs with a waiting list |
| Budgets during builds tighter, not crippling (rosters still above the cap floor, #17) | built 2026-12-11, not run | stadium: every ceiling's cut during builds; the Players ceiling's room over its floor |

### #107 Team discipline
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Infractions per team a handful a season, mostly low-professionalism players | built (not run) | discipline · "Team-code infractions a team a season" (2–8, "a handful" read as placeholder (#107)) and "Infractions by low-professionalism players (8 or less, %)" (50+) |
| Benchings of starters rare (0–3 per team a season) | built (not run) | discipline · "Starter benchings (team discipline) a team a season" (0–3; quarter benchings count though they aren't served yet) |
| A consistent code-follower's buy-in ends a season level or higher; a double-standard pattern's lower | built (not run) | discipline · "Buy-in change over a season, code-followers" (0+) and "…, double-standard patterns" (below 0); each shows once 3+ such team-seasons exist |

### #109 AI draft logic (3 seeds × 20 seasons)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Draft report: first-round mix within about ±1 a position of the research; need hit rate ~80–85 %; QB successors about one every 3 drafts, no QBs onto a young starter otherwise; specialists in rounds 5–7; doubling up ~20–30 % of teams; ~80 % of picks matching the consensus board | built, not run | draft AI · need hit, doubling, consensus match, QBs onto a starter, QB successors; mix and specialist rounds kept in `draftReports` (no row) |
| #21's hit and bust rates unchanged or better | not audited | see #02 / #21 (by-round rates missing) |
| Mock accuracy (about 22–28 of 32 first-rounders right, 8–14 exact); reporters' track records spread | built, not run | draft AI · mock right, mock exact (three outlets stand in for #55's reporters) |
| The "odd picks" list short, every entry explainable by its reason | built, not run | draft AI · odd picks a draft (0-5); the list with reasons in `draftReports` |

### #111 Scouting staff review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Scout turnover per club 0–2 scouts a year | built, not run | scouting · let go a club a season |
| Hit rates track scout ratings over 3+ seasons, with luck in single seasons | built, not run | scouting · hit rate against judging, correlation (0.2-1) |
| Strong-record scouts earn more and move more often than weak ones | partly | scouting · pay, top quarter over bottom (> 1); moves not counted |

### #112 Coverage actions
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Stacks, bunches and rubs no longer beat man for free; still win sometimes (busts at real rates) | not audited | |
| Crossers against Cover 1 handed off; their completion rate falls toward real levels | not audited | |
| Motion moves the coverage on most snaps; man defenders travel with it | not audited | |
| No rule dominates; coverage mix near the research (zone ~72–76 %, man ~24 %) | not audited | |

### #113 Style and role spread (20 leagues and 20 classes; careers over 3 seeds × 10 seasons)
Runs once #108's roles and play styles are built (#113's status line).
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every style at least about 8 % of its group, none above about 50 % (all players and starters) | not audited | |
| Clear labels: few near-ties between the top two styles | not audited | |
| Role depth 1.3–1.6× the league's need at starter level (75+) | not audited | |
| Two-role players about 15–30 % of a group, fewer at QB and specialists | not audited | |
| Draft classes swing in style shares but never empty three years running | not audited | |
| Careers: style changes a few per cent a season, mostly at the age turns; the spread holds after 10 seasons | not audited | |

### #114 AI roster cuts (3 seeds × 20 seasons)
The cuts report built 2026-12-11 (`mgmt/src/sense_soak.cpp`; `league --rows cuts`, `franchise/cuts.md`); #114 points 2-7 (ranges, pick protection, special-teams tiebreak, cut-down trades, veteran timing, stash tuning) not built.

| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Roster shape: QB about 2.4 (no team with 1, about 1 a year with 4), OL about 9, WR about 6, offence and defence about 25 and 25 | built, measured at batch end | cuts · QBs on the 53; Teams with 1 QB / 4+ QBs; OL, WR, Offence, Defence on the 53; every group's team spread in franchise/cuts.md |
| Draft picks cut at final cuts: rounds 1–4 almost never, round 6 about 15 %, round 7 about 25 %; about 15–25 a year, over half the teams none | built, measured at batch end | cuts · Picks cut, rounds 1-4 / round 6 / round 7 (%); Picks cut a season; Teams cutting none (%); Recent round 1-3 picks cut (3-6, #114 point 3); by round in cuts.md |
| Undrafted rookies on the 53 about 1.5–2 a team | built, measured at batch end | cuts · Undrafted rookies on the 53 per team |
| Cut-down claims about 25–35, most by top-of-order teams; practice squads filled with own cuts about 70–85 % | built, measured at batch end | cuts · Claims at the cut-down; by the top quarter of the order (%); Most claims by one team (3-6); Stashes lost (%); Practice squads filled with own cuts (%). Overlaps #58's cut-down claims row |
| In season: players used about 60–75 a team; roster kept into next year ~70 % | built, measured at batch end | cuts · Players used per team; Elevations and IR placements per team (measured, no target in #114); Week-1 53 kept into next year (%) |
| No team at the cut-down with 1 QB or 2 kickers (unless one's hurt) | built, measured at batch end | cuts · Teams with 1 QB; Teams with two healthy kickers |
| #21's draft hit rates unchanged; the odd-moves list short, every entry explained | partly (built, measured at batch end) | cuts · Odd moves a season (each listed in cuts.md with the cut's logged reason); #21's hit rates: see #02 / #21 |

### #115 AI sense audit (3 seeds × 20 seasons; the research files hold the sources)
Areas 1-8 built 2026-12-11 (`mgmt/src/sense_soak.cpp`; `league --rows sense`, `franchise/sense.md`); areas 9-10 are sim work, still open.

| Check (target) | Status | Row · verdict / note |
|---|---|---|
| 1 Free agency: new FA money ~19 % of cap a team (most 15–26 %); 10–24 signings (median 13); cap room at season start ~6–9 % (3–4 teams under 2 %); no team over the cap at week 1 | built, measured at batch end | sense · #115 1 rows: new FA money % of cap, signings (medians), cap room at week 1 (median), teams under 2 %, over the cap; odd: starter money for a backup QB behind a young starter |
| 2 Re-signings: tags 2–9 a year; fifth-year options ~57 % (picks 1–10 ~75 %, 26–32 ~25 %, RBs lowest); drafted stars extended after year 3; few stars reach the open market | built, measured at batch end | sense · #115 2 rows: tags a year; fifth-year options all / picks 1-10 / 26-32 / RBs; own picks extended after year 3 (all, QBs); odd: a young top-5 player let walk with room (room read at week 1). Few stars reaching the market: ai · Top-10 … reaching free agency |
| 3 AI–AI trades: in-season ~25 a year; deadline sellers mostly .300 or worse, buyers .600 or better | built, measured at batch end | sense · #115 3 rows: in-season player trades a year; sellers at .300 or worse (%), buyers at .600 or better (%), by record on the trade day |
| 4 Depth charts: top-3 rookie QBs start week 1 ~70 %, picks 4–12 ~17 %; 5–7 week-1 QBs benched for play a season; the best player usually starts | built, measured at batch end | sense · #115 4 rows: rookie QBs picked 1-3 / 4-12 starting week 1; week-1 QBs benched (healthy, still there); clearly better players who sat all season (odd list) |
| 5 Cap health: dead money median ~15 % of cap (6–9 teams above 25 %); cap styles stable per team, different across teams | built, measured at batch end | sense · #115 5 rows: dead money median at week 1, teams above 25 %, styles differ (90th / 10th), styles stable (r); odd: over the cap two week-1s running |
| 6 Rebuild or contend: 4+ new playoff teams a season; ~1 worst-to-first division a year; direction follows record and roster | built, measured at batch end | sense · #115 6 rows: new playoff teams, worst-to-first; direction follows record: direction rows; odd: .600+ team selling a starter for picks, .300 team buying a veteran (worst-to-first: #20 R3 has 0.5–1.5 a season) |
| 7 In-season replacements: an injured starter's spot filled the same week; IR use and churn in #114's ranges | built, measured at batch end | sense · #115 7 rows: team game days with a group below its minimum (odd list), base starting slots with no healthy player; IR and churn: cuts rows |
| 8 Staff: ~6 HC firings a season (4–8, as #13; Rob 2026-12-03), ~25 % within two seasons, ~1 one-and-done, 2–3 interims (~1 in 9 keep the job), ~4 GM firings, about half the coordinator jobs change; hires a third each former HCs, OCs, DCs | partly (built, measured at batch end) | sense · #115 8 rows: HC firings, GM firings, in-season HC firings (interims), fired within two seasons, one-and-done, hire backgrounds (former HC / OC / DC), coordinator jobs changing; odd: firing after a winning record. Interims keeping the job and scheme clashes not measured (matches #13 (Rob 2026-12-03)) |
| 9 Play-calling: run-pass mix by down, distance, score and clock (e.g. neutral 1st-and-10 49 % pass, 3rd-and-4–6 93 %, trailing 9+ in the 4th 81 %); 4th-down go rates by the decision model (4th-and-1 ~70 %, plus territory ~88 %); two-point tries ~10 % of touchdowns | not audited | tactic rates and team spreads (blitz, two-high, play-action, motion) are superseded: see the calibration card (#141 / #147); the run-pass mix is checked against #147's dropback rates |
| 10 Game planning: plans answer the opponent (fewer blitzes against an elite QB, a weak corner targeted ~20–24 % vs 15 %, help against an elite rusher); coverage mix moves week to week | not audited | |
| Odd-moves list short, every entry explained; team spreads inside the real ones | partly (built, measured at batch end) | sense · Odd moves a season, areas 1-8 (listed in franchise/sense.md with reasons); team spreads in sense.md (no target rows yet) |

### #116 Faster rating-effect test (the tool itself)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Agrees with the slow test: rows that read clearly at 4,000 games give the same direction and size (within error) | not audited | see #89 |
| No fake effects: a rating the sim never reads gives exactly zero | not audited | |
| Stable: two runs with different libraries give the same verdicts | not audited | |

### #117 Scheme supply check (20 leagues × every scheme × three mixes)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Cover ratio: starter-level supply at least 1.2× demand per role under a popular scheme (about a third of the league) | not audited | |
| Fit cost: no more than about 2 grade points in the scheme's special roles after a normal offseason | not audited | |
| Price premium for those roles under about 25 % | not audited | |
| Draft flow: never zero starter-level players of a needed role two years running | not audited | |
| Man corners: the same cover ratio under a popular Press man | not audited | |

### #119 Hall of Fame
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| 0–4 inducted a season, about 2 on average; only era-defining careers (about 1 in 200 long-career players) | not audited | counters built (group 13b): `hall_soak_report` (per-year mean/min/max, long careers per inductee); not run |
| Not every long-serving GM inducted; titles and awards dominate the contributors | not audited | counters built (group 13b): long-serving GMs inducted %, contributors' titles+awards in vs out; not run |
| No position shut out over 30 seasons | not audited | counters built (group 13b): players inducted by group, checked once 30+ votes; not run |

### #121 Fans' voice and community
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Fan lines a team-week a few; every line traceable to a mood move | built (2026-12-11, not yet run) | fans · "Fan lines a team-week" ("a few" read as 1–4, placeholder (#121)), "Fan lines with no notable mood move" (0) |
| Community events per team about 2–6 a season; "Community club" identity held by a handful of teams | built (2026-12-11, not yet run) | fans · "Community events per team a season", "Teams holding the Community club identity" ("a handful" read as 1–6, placeholder (#121)) |
| Goodwill never more than a small share of a fan-confidence drop | built (2026-12-11, not yet run) | fans · "Goodwill (% of fan-confidence drops)" ("small" read as 0–10 %, placeholder (#121)) |

### #123 Scheme eras (long saves)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Eras last about 5–15 seasons; about 3+ in 50 seasons | built | season soak "eras": "Eras a 50 seasons (save's own)" (3+; fails under 1 only at 50+ seasons) and "Era length, seasons (ended eras)" (5–15) (built 2026-12-11); measured at batch end |
| No scheme family above about 50 % of the league for more than about 10 seasons | built | eras · "Longest run of one family above 50 % of the clubs" (0–10, offence or defence; built 2026-12-11). #18's row "past its 5th straight season" still counts from 5, not 10 |
| Era indexes centre on 100 in every era | built | eras · "Era index: largest gap of an era's mean from 100" (0–5; 100 by construction, a check on the code; sim stats only); built 2026-12-11 |

### #124 Season in review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every card's picks traceable to recorded data; none from true ratings (fog) | not audited |page built 2026-12-11 (rulebook 71; season_review.h); no soak row yet |
| Every season produces a review; sections left out only when empty | not audited |page built 2026-12-11 (rulebook 71; season_review.h); no soak row yet |
| Over 20 seasons, stand-out lists spread across many teams | not audited |page built 2026-12-11 (rulebook 71; season_review.h); no soak row yet |

### #125 GM hot seat
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| GMs on the hot seat at any time: a handful league-wide | not audited | |
| Of those: All in about a third, most hold steady, a few play it safe, the reset rare | not audited | |
| All-in teams: more deadline buys, fewer future picks held; next-season records worse on average than steady ones | not audited | |
| No team stripped of its whole future | not audited | |

### #126 Betting odds
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Closing spreads vs results: average miss about 10–11 points, sd about 13 | built | odds · not run yet (measured at batch end) |
| Favourites win about two thirds; against the spread about 50 % either way, no team far off over a decade except by luck | built | odds · not run yet (measured at batch end) |
| Lines move a few points at most in a week except for a starting QB | built | odds · not run yet (measured at batch end) |
| Preseason win totals miss by about 2–3 wins on average | built | odds · not run yet (measured at batch end) |

### #127 Training camp focuses
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every theme picked by some AI teams each year; none above about 30 % | not audited | season soak rows "Camp theme: the most-picked theme's share of teams" and "Camp themes no team picked" (built 2026-12-11); measured at batch end |
| A +5 theme's weeks 1–4 effect about +0.5 to +1 points a game on its measure; no theme worth over about half a win a season | not audited | |
| Conditioning: injuries in weeks 1–4 about 15 % lower than average | not audited | |

### #128 Offseason plans
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Plans met about 55–65 %, partly about 25 %, missed about 10–20 %, by personality | not audited | |
| Most players' weight never changes; weight goals mostly 3 lb; "a lot of size" mostly linemen and position changes | not audited | |
| Out of shape at camp about 1–3 players a team | not audited | #32's target; #32 has no approval recorded |
| No player outside his position's weight limits | not audited | |

### #129 Route conversions (its "Scenario tests"; no soak heading)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Hitch / fade: off corner runs the hitch, press the fade (completing at go-route rates); a choice route vs an inside-leveraged corner runs the out | not audited | |
| A trap corner against a speed-out branch raises interceptions; a first-year pair misreads more than a veteran pair | not audited | |
| A plain hitch (not drawn as an option) never converts | not audited | |

### #130 Pre-snap reads review (design 5, "Targets to test", Q7; no soak heading)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Disguise about 30 % of snaps | not audited | |
| False starts about 2 a game league-wide; delay of game and illegal formation rare | not audited | |
| Every pre-snap rating (QB, centre, Mike, safeties) shows a clear effect in the paired test | not audited | see #116 |
| On hold (Rob 2026-12-02): motion rates, the pre-snap hot rate (50–70 %), Cover 0 free-rusher rate (35–55 %) wait for fuller playbooks | not audited | motion band: see the calibration card (#141) |

### #131 Drops and line sets (its "Targets to test", Q5; no soak heading)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Pressure by drop within a few points of the measured table | not audited | |
| Play-action share and edge | — | see the calibration card (#141 band, #143 edge, #147 spread); playbook-dependent, not tuned until fuller playbooks |
| Boots' sack rate about 3–4 % | not audited | |
| Ineligible-downfield fouls rare | not audited | |
| Every pass-set rating shows an effect in the paired test | not audited | see #116 |

### #132 Schedule review
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Division twice a season; cycles complete over 3 and 4 years; home and away 9 / 8 alternating | built 2026-12-11, measured at batch end | schedule: "Teams not playing a division rival twice", "Teams off the home split", "Teams missing an own-conference division over 3 seasons", "...other-conference division over 4 seasons" (all 0) |
| Thursday games at most one a team; no road Thursday after a road Sunday; primetime capped | built 2026-12-11, measured at batch end | schedule: "Thursday games, most a team plays" (<= 1), "Second Thursdays or road Thursdays after a road game" (0), "Primetime games over the cap" (0), most / fewest a team (placeholder bands) |
| Rest differentials and strength of schedule within the expected spread; weeks 1-2 and the last two weeks all division games (Rob: always) | built 2026-12-11, measured at batch end | schedule: rest differential spread, strength of schedule spread, short weeks, flagged teams (placeholder bands); "Teams without a division game in weeks 1-2 or the last two" (0); also road blocks (0), flex moves, solver shortfall (0 %) |

### #133 Individual training
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| A focused rating grows clearly faster than unfocused (smaller groups more per rating); hard potentials never passed | not audited | |
| Weight changes only in the offseason; maintenance veterans decline a little slower | not audited | |

### #134 Cut blocks
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Batted balls on quick throws fall when the line cuts (about half on cut snaps); league batted balls about 1.5–2 % of attempts | not audited | |
| Cuts beaten 15–25 % of the time, more against agile rushers | not audited | |
| Chop and illegal-cut fouls rare | not audited | |

### #135 Linebacker keys (its "Calibration targets", checks not rules; no soak heading)
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Fit wins to yards (0 → 7.2 … 6 → 0.5); edge run-stop wins about 30 %; missed tackles about 13 % (4.5–6.9 yards after) | not audited | |
| One-high and two-high runs equal within ±0.01 expected points | not audited | |
| Early-down light-box runs stopped at or behind the line 13–16 %; base to sub fronts +0.5–0.9 yards a carry | not audited | |
| Two-high about 42 % of dropbacks | not audited | differs from #130's figure; no figure or unit picked yet (#135's note) |
| RPOs about 75 % handed off; pressure 10.3 % a rush at 2.9 s | not audited | pressure: same as #136 |
| Play-action edge, box shares, yards per extra box defender, RPO and blitz rates | — | superseded by #141 / #143: see the calibration card |

### #136 Protection calls
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Unblocked A / B-gap rushers mostly from miscalls, blown blocks and stunts, rarely a correct call | not audited | |
| The hot thrown on most snaps where both of the back's men come (20 % today toward 50–70 %, by the play, not a dial) | not audited | same rate as #130's on-hold pre-snap hot |
| Man protection on most snaps against bear fronts, rarely otherwise; twists beat it more than slides | not audited | |
| Sacks and pressure by front within the league's range (pressure 10.3 % of rushes) | not audited | sacks: see the calibration card (#141, 6–7 % of dropbacks) |

### #137 Tendency drift
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Tendency changes a year about 1 point either way at most for the young, less for veterans except body tendencies late | not audited | |
| Older players: scramble and bounce fall with speed, contact tendencies with wear; judgement tendencies edge toward disciplined | not audited | |
| Natural drift about 2–4 points over a typical career; the league's tendency spread stays wide | not audited | see #04 |
| Tendency work: a willing young player about 0.6 a year (about 1.4 with drift and coaching the same way); a 33-year-old about 0.1; a full career about 4.9 | not audited | |

### #140 Option offence
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Option plays gain more against defences without an option rule called, less against exchanges | not audited | |
| A strong-running QB draws the end and frees the back; a weak runner's give is crashed | not audited | |
| QBs who carry more take more hits and injuries, as any carrier; league-wide QB runs within a pro league's range | not audited | |

### #20 Staff-effect test (coach quality; added 2026-12-01, Rob)
One team's coach at 5 vs 15 on his key ratings, same league, paired seeds, several seasons (20-enhanced-soak.md R3).
A row fails if it moves nothing; a watch item if a coach is worth more than a star player.
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Head coach (game management, influence): about +1 to +2 wins a season | missing | to build (management session) |
| Coordinators (play-calling, game preparation): about +1.5 to +3 points a game | missing | to build; play-calling can also be read per play with #116 when built |
| Position coaches (teaching, group sliders): about +2 to +4 overall for his group's young players over 3 seasons | missing | to build (group8 staff) |
| Strength and medical staff: about 10–20 % fewer days lost | missing | to build |
| Special teams coordinator: about +0.5 points a game | missing | to build |
| Scouts and director: a clear edge over the consensus over 5 drafts (#38) | missing | to build |
| No coach worth more than a star player | missing | to build |

### #141 / #143 / #147 League calibration card (sim, tools/tune; added 2026-12-03)
Bands measured from open data (FTN Data via nflverse, CC-BY-SA 4.0; nflverse play-by-play, CC-BY 4.0), 2022–2026,
current era. Sources: `research_notes/Public charting rates/notes.md`, proposals 141, 143, 147. **Measure the sim the
same way:** rates per dropback or per play as stated; effects by situation cells (down, distance, field zone, win
probability, last two minutes), not raw. Earlier eras use #123's era targets. The status column reads today's
`tools/tune` outputs; most rows need the league-season card that #141 asks for. Thin effects (marked *direction*) are
checked for sign only.

**Rates (#141)**
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Motion 50–62 % of plays (current era) | missing | needs #138's plays as data |
| Play-action 20–25 % of dropbacks | missing | |
| Any blitzer 27–32 % of dropbacks | missing | |
| Rushers 3 / 4 / 5 / 6 / 7+: 4 / 70 / 20 / 5 / 1 % (±3 each) | missing | |
| Sacks 6–7 % of dropbacks | partly | tuning-qbrealism.txt: average QB 7.09 % (its own band 6–8 OK); **just above** this band |
| Interceptions 1.8–2.3 % of dropbacks | partly | tuning-qbrealism.txt: 2.16 % of attempts (per attempt, not dropback) |
| Throw-aways 3–4 % of dropbacks | partly | tuning-qbrealism.txt: 5.26 % **OFF** (its own band 3–5 also flags it) |
| Receiver drops 2.5–4 % of dropbacks | partly | tuning-passing.txt: 2.2 % of targets (different base) |
| Screens 5.3 / RPO 5.0 / no huddle 9.9 % of plays (±2 each) | missing | hurry-up share by tempo in tuning-coachtendencies.txt counts snaps, not this |
| Box 5 / 6 / 7 / 8+: 13 / 49 / 26 / 7 % of plays (±4); mean about 6.2 | partly | tuning-running.txt: 5.10 average (x ≤ 7 yd, \|y\| ≤ 5.1); tuning-coachtendencies.txt 5.49–5.58. **About 0.6–1 below real; check the box definition before tuning** |
| Backfield empty / 1 / 2 / 3: 7 / 75 / 16 / 1 % (±4) | missing | |
| Reads thrown: first 47 / second 10 / checkdown 12 / scramble drill 9 % of dropbacks (±5) | missing | codes as #144 |

**Effects, situation-adjusted (#143)**
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Play-action +0.04 to +0.05 EPA a dropback, about +1 yard, sacks +0.7 to +1.2 points | partly | tuning-pacheck.txt reports yards lift by alignment (raw drill, not situation cells); #120 parked |
| Motion: league average within ±0.02 EPA (passes and runs); positive only against poor pre-snap discipline | missing | |
| Box on runs vs 6: 7th defender −0.28 yards (success −2.5 points), 8+ −0.55 (−5 to −6 points), 5 +0.37 | missing | |
| Each blitzer +1.5 to +2 sack points, offence −0.02 to −0.03 EPA; 3+ *direction* | missing | |
| 5 / 6 rushers vs 4: sacks +1.7 / +3.3 points; 7+ *direction* | missing | |
| Screens −0.07 to −0.09 EPA, sacks about 6.6 points lower, picks −1.4 | missing | |
| Second read vs first −0.12 EPA, picks +0.6 points; checkdown −0.26 EPA, 3 yards shorter, picks −2.2 | missing | needs #89's read logging |

**Calling by situation (#147)**: the full table is in the notes; each cell within ±5 points (±3 where under 10 %).
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Dropback rate by down and distance (27 % on 1st & 1–2 … 94 % on 3rd & 7–10) | partly | tuning-coachtendencies.txt: neutral run share by caller type only |
| Play-action by situation (52 % of 1st & 1–2 dropbacks; 1–3 % on 3rd & 3+) | missing | needs the caller table |
| Screens by situation (about 15 % on 1st and 3rd & 11+; 3–5 % on 3rd & short and medium) | missing | |
| Blitz by situation (40 % on 3rd & 7–10, 55 % on 1st & 1–2, 20 % on 3rd & 11+) | missing | |
| 8+ box by situation (53 % on 1st & 1–2, 30 % on 4th & 1–2, 2–4 % on long downs) | missing | |
| Score and clock: trailing 9+ in the 4th 81 % dropbacks, 28 % no huddle; leading 9+ 34 % dropbacks; last 2 min of half 77 % | partly | section 13 overrides exist; not reported by these cells |
| AI teams' spread near real 10th–90th (play-action 16–27 %, screens 5–12 %, blitz 19–37 %, 5+ rushers 17–35 %, no huddle 3–17 %, shotgun 54–82 %, empty 6–18 %) | missing | |
