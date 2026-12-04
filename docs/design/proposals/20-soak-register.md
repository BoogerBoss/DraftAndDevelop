# #20 Soak register: approved proposals' soak checks vs what the soak runs

_Written 2026-11-29. Read-only audit; nothing else changed. Sources: every approved proposal's soak section;
`docs/reports/franchise/soak.md` (10 seasons, 2026-11-25, current main code: **320 rows, 69 watch, 0 FAIL**);
`soak-20-seasons.md` (20 seasons, 2026-11-22, older code: 170 rows, 26 watch, 0 FAIL); `mgmt/src/franchise_soak.cpp`
on main and on `mgmt/group8` (not merged; its new staff / seat rows have no report yet); `tools/tune` outputs
(`docs/tuning-*.txt`) for sim-side checks._

**Status words.** **built** = a soak row measures it (row name · verdict; verdict is soak.md's, `[20s: …]` when the
20-season run differs, `g8` = only on mgmt/group8, no verdict yet). **partly** = a row covers part of it (what's
missing is said). **missing** = the system is in code but no row checks it. **no system** = the system it tests isn't
built yet, so the check can't be added yet.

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

**Counts (313 checks over 57 approved proposals, #02 and #21 in one table):** built **155** · partly **34** ·
missing **66** · no system **58**. Of the built: 124 are franchise-soak rows on main (36 of them with a watch in
soak.md; 3 are cross-references to another proposal's row), 19 exist only on mgmt/group8, 9 live in `tools/tune` outputs, 3 are unit tests; 1 (#10 injury-report
bends) is retired.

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
| health | Rostered players rated 90+ | 14.8 | 20–80 |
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
| 2 | Elite players per position | **partly**: 85+ ratio rows for CB, Edge, LB, OL, QB, RB, S, TE, WR, "Rostered 85+" and "Rostered 90+". Missing: DL ratio, K/P/LS own check, 94+ count, 32nd-best QB / RB, the per-season (5/10/20) table |
| 3 | Injury mix | **partly**: game-costing injuries, knocks, majors (17+), ACL, hamstring share, injury points, potential damage, nagging block. Missing: body-part shares vs health.json, season-ending count, IR at week 10, #33 tier shares, rate per 100 snaps by group, re-injury rate |
| 4 | Coach pool | **partly, mgmt/group8 only**: HC / coordinator changes, pool size, inflow by stream, top-ups, seats short, staff-hire picks. Missing: pool per opening by role at Black Monday, coach rating slope, entry/exit ratio, coach age bands, HC tenure |
| 5 | Champion variety and dynasties | **not built** (no champion, title or streak row) |
| 6 | Long-run AI cap health | **partly**: cap hell (room under 2 % three seasons), mean dead money, cap use, over-cap, daily legality. Missing: committed next-season cap over 100 %, teams with dead money over 20 %, starters cut for cap, cash-floor shortfalls, league cash under 95 %, rollover |

**Biggest gaps:** (1) whole proposals with **no system yet**: #14 analytics, #17 cap changes, #18 between seasons,
#23 league identity, #38 draft board, #47 situational, #48 ST units, #49 budget (new model), #55 reporters, #57
rating ranges, #63 rumours (sources), #76 draft grades, #78 facilities (new model), #83 league office, #84 other
leagues, #15's goals / labels / pushback. (2) **#21 draft outcomes**: no starter / star / bust rates by round, no bust
causes, no scouting-quality test. (3) **Champion variety / dynasties** (old §5, #18) not measured at all. (4) Missing
checks on built systems: #3 scheme learning period and variety, #26 proficiency (none of 4), #9 conditional picks and
star-trade pick slots, #11 planner calibration, #8 mentored growth edge, #87 "no single reason" and "drops explained".
(5) **#89 rating-effect test** runs (`tools/tune/impact.cpp`) but 52 of 91 rows FAIL ("moves nothing").

**Not in the tables:** approved with no soak checks: #27, #71, #82 (its soak rows exist anyway: `injuredlist`, 5 ok),
#110. Skipped (not approved): #04, #20, #22, #29, #32, #33, #35, #37, #51, #56, #60, #65, #66, #68, #73, BRIEF,
group 7 overview.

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
| Repeat breaks within 6 weeks near zero | built | escalation · ok 10.1 (row allows 0–15) |
| Good events 2–5, split by kind | partly | count ok 3.06; split by kind missing |
| Ultimatums ≤ 1 | built | escalation · ok 0.40 |
| Holdouts reaching stage 2 (a few) / stage 3 (≈ 0) | partly | "Holdouts turned public trade demands" ok 0; stage 2 count missing |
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
| Needs filled twice in a week: 0 | partly | row target relaxed to 0–10 · ok 6.8 |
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
| Pins restored after injury 100 % (unit test) | built | test_roster_mgmt "#12 an unavailable pinned starter waits" |
| Pins never changed by staff while available (unit test) | built | test_roster_mgmt "#12 pins at any rank ... staff keep it" |
| Old overrides migrate to rank-1 pins (migration test) | missing | no migration test found |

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
| 4th-and-1 go rate: unchanged at middle openness; +5–15 pts old-school → analytics | no system | department not built (only #14 B1 sim bridge) |
| 2-point tries 4–10 a team-season | missing | sim plays 2-pt tries; no row |
| Challenges 8–20, success 40–55 % | no system | no sim challenge logic |
| WP calibration ±3 points per bin | no system | |
| Win difference G = 1 vs none +0.2 to +0.6 | no system | |
| AI departments by scale band | no system | |
| Analytics spend ≤ 3 % of staff budget | no system | |

### #15 Owner model
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| GMs fired a year 2–7 | built | owner · ok 4.0 [20s 4.8] |
| GMs fired in their first season: 0 | missing | |
| Firings with no warning: 0 | built | g8 seat "Warnings before every firing (%)" |
| Mean GM tenure at firing 3–6 | partly | g8 "Mean GM tenure (terms that ended)" 4.5–8, all exits not firings |
| Firings where the worst area wasn't Winning 10–35 % | no system | #15 areas not built |
| End-of-season labels spread | no system | |
| Expectation accuracy ≤ 2.5 wins; above / in / below band 35 / 25 / 40 % | no system | |
| Pushback accepted 35–60 % | no system | |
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
| Scheme diversity (no family > 50 % for 5+ seasons, 3 families with 3+ teams) | built | schemes · largest family ok 28.1 % [20s 29.4]; 50 %+ runs ok 0; under 3 families ok 0 %; champion's family 3 seasons on **watch** −0.9 [20s −0.2] (0–15) |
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
| Spread of words: coaches by quality step (25 / 35 / 25 / 10 / 5 %), verdicts, approval, morale | partly | approval words (#41) ok; coach steps, verdicts, morale missing |
| Owner standing vs firings: time at Very low by patience | missing | |
| No leaks in the player-facing export (unit test) | built | test_export hidden-field check |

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
| 90+ players per position in range | partly | league "Rostered 90+" **watch** 8.4; per position missing |

### #28 Practice-report duty
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Own-player band, strong vs weak readers | built | reports · ok 0.90 |
| Shown-grade error by reader | built | reports · ok 1.79 |
| No team chronically overloaded | built | reports · ok 0 |

### #30 Why? scope
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Unit test: Why? payloads carry no numbers, hidden ratings, potentials or curves | partly | per-system tests (e.g. test_approval41); no test over every kind |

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
| Gap mix at draft and August matches the band table | no system | rolled-gap consensus not built |
| Consensus top 32 overlaps truth less in August than at the draft | no system | |
| Combine risers 30+ places, mostly worse | no system | |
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
| Each group uses all five words; none stuck at Neutral | built | approval · ok 3.6 / 3.2 / 3.0 of 5 (target 3–5) |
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

### #57 Rating ranges
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Nobody past his position's ceiling except the freak rate | no system | ranges not built |
| Elite share 2–3 % per position; top speed near the ceiling | no system | |
| Combine 40 means and spreads match research | no system | |
| Typical starters unchanged | no system | |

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
| Rumours a team-week 1–3 (3–6 at peaks) | missing | #10's rumours in news.cpp |
| Share true by source (overall 55–65 %) | no system | #63 sources not built |
| 40–60 % of trades rumoured first | missing | |
| Morale hits from rumours a small share | no system | |
| Caught plants | no system | planting dropped by Rob (Q5) |

### #72 Contract grades
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Most deals B–C, a few A or F | built | grades · B–C **watch** 32.7, A **watch** 35.6, D/F **watch** 31.7 |
| Media right at signing ~half to two thirds; staff better with ratings | built | grades · ok 55.0 / 0.60 |
| Big deals ending C or worse, sizeable | built | grades · **watch** 79.9 (20–60) |
| GM records spread | built | grades · ok 0.67 |

### #74 Tendencies and QB styles (tools/tune, not franchise soak)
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
| Draft-night grades spread; hindsight centred on C | no system | |
| Night grades predict hindsight weakly; good scouts beat it | no system | |
| Learned slot curve stays near the start curve | no system | |

### #78 Facilities
| Check (target) | Status | Row · verdict / note |
|---|---|---|
| Every facility word in use; no drift | no system | #78 model not built (older facilities only) |
| Poor market can hold Good in 3 of 6 | no system | |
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
