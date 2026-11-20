# #21 Draft soak — proposal

_Status: **approved by Rob 2026-11-19** (rewritten for #2's generator; league-relative tiers; hits and busts as
answered; all recommended yeses). Group 4 of the implementation order. Folded into 00's backlog. Every target is a placeholder to tune; the hit and bust targets are starting guesses until the
research in Q2 is done._

## What exists today
- **00 backlog #21:** class quality spread, position depth by year, hit and bust rates by round, how drafted players
  develop over a career.
- **progression.md §12** asks the soak for: rookie overall by round · prospect age spread and its effect · year-1
  change distribution · share reaching potential by room and timing · outlier watch · bust and hit rates by round,
  split by cause · physical change by age · overall past potential (≤ +3). League-wide checks (90+ players per
  position, league mean overall drift, age at peak by position) belong to #20.
- **progression.md principle 8 and #2 principle 1:** busts come only from scouting, performance and injuries; hits
  the same in reverse. **This soak is the proof.**
- **#2 (approved 2026-11-19)** sets the watch items this soak checks: round targets (§8), development measures and the
  outlier watch (§5), position volume trends and class levels (§2), body limits (§3), projection difficulty and the
  readability roll (§9), position shape (§11).
- **Existing reports and code:**
  - `mgmt/src/soak.cpp` → docs/reports/development.md: a 10-season development soak on a placeholder league.
  - `mgmt/src/franchise_soak.cpp` → docs/reports/franchise/soak.md and soak-20-seasons.md: the real franchise run,
    checks with ok / watch / FAIL, a talent-flow table (natural / invested / soft ceiling / decline / cliff).
  - docs/reports/franchise/draft.md: class strength by position, truth vs pundits, round 1 with consensus, team-board
    and true ranks; draft-day trades.
  - `PlayerFile` already keeps draft round, first-seen age, peak age, career seasons; retirements are recorded.
- **Missing:** nothing follows a draft class through careers; no hit / bust rates; no cause split; no checks on the
  new generator's rolls, dials or outliers.

## Principles
1. **Prove "no built-in busts".** Every bust and hit is explained by scouting, play or injuries; an unexplained
   share is a bug in generation or development.
2. **Prove the generator does what #2 says:** talent and development stay unlinked, outliers appear, classes differ
   the way #2 intends.
3. **Same run, own report.** Reads the franchise run #20 makes; writes its own report in the same format (header,
   ok / watch / FAIL table, then tables).
4. **Truth and belief side by side.** The soak sees the truth and stores what the drafting team believed at the pick.
5. **Odds, not rules.** Every target is a watch item for tuning; nothing in the game pushes results toward them.

## The design

### 1. The run
- **Source:** the franchise run, 20 seasons. Classes drafted in seasons 1–12 are followed to the end (8+ seasons of
  career) for career checks; classes 13–20 count for draft-day and early-career checks.
- **Seeds:** 3 (2027, 2028, 2029), pooled; each check shows the spread between seeds.
- **Report:** `docs/reports/franchise/draft-soak.md` + JSON for the viewer, written by `league.exe`. A **30-season**
  option for the career and outlier tables, run before milestones.

### 2. Recorded at the draft (every prospect, drafted or not)
- **Draft:** year, round, pick, team; consensus rank, the drafting team's board rank and **believed draft value**,
  true rank and **true draft value**.
- **Truth:** overall and overall potential; **talent and room rolls**; **the four dials** (growth timing, peak
  start, peak length, decline rate) and which ones landed in a wide or extreme tail; standout ratings (any rating
  15+ above his level); body (height, weight now, settled weight, arms).
- **Facts:** draft age, school level, international, convert, two-sport, new to the game, junior / returned,
  college injury.
- **Reading him:** projection difficulty, readability roll and its visible reason, the drafting team's potential
  band width at the pick, scout leanings that touched him.
- **Class:** class level and his position group's level (as measured), position volume that year.

### 3. Recorded each season (drafted and undrafted players who make a roster)
Overall (week 1 and season end), overall potential (true; can fall with injuries), snaps, mean game grade, mean
practice grade, growth by source (natural / practice / games / soft ceiling / decline / cliff), rating points and
potential lost to injury (#33), weeks out, team, status (rostered / practice squad / free agent / retired).

### 4. Outcome tiers, hits and busts
**Relative to the league, not fixed numbers (Rob 2026-11-19).** Each season every rostered player is ranked by true
overall **at his position**; a player's tier is the best rank he reaches in his **first 6 pro seasons**:

| Tier | Best rank at his position in a season (placeholders) |
|---|---|
| Star | Top 5 % of the league at his position (about the top 5 QBs, top 10 corners) |
| Starter | Inside the league's starting jobs at his position (32 × starters per team: top 32 QBs, top 64 corners, top 160 offensive linemen) |
| Backup | On a roster, below that |
| Washout | Out of the league within 3 seasons, or never more than a practice-squad or fringe player |

Because the tiers are ranks, they can't inflate or deflate with the league's rating level: there are always about
as many stars and starters as the league has room for, and the soak measures **where they come from**.

- **Bust (Rob 2026-11-19):** round 1 → Backup or Washout; **rounds 2–4 → Washout**. Rounds 5–7 and undrafted carry no
  bust label.
- **Hit (Rob 2026-11-19):** round 1 → Star; **round 2 onward** (and undrafted) → Starter or Star.
- **Late developers:** a player whose peak comes after year 6 (late growth timing, long runway) is also scored on
  his career peak, so a true late bloomer counts as a hit later, not a bust now. The report shows both.

### 5. Splitting a bust or a hit by cause
Three gaps, in overall points:

| Cause | Measured as |
|---|---|
| **Scouting** | The drafting team's believed draft value minus his true draft value at the draft (scaled to overall points by the league's fit of peak overall on true draft value) |
| **Play and development** | His true overall potential at the draft minus his peak, excluding injury losses, minus the league-normal shortfall for his room, growth timing and draft age |
| **Injuries** | Rating points lost to injury not earned back by his peak, plus overall potential lost to injury |

- The largest gap names the cause; a second is listed if it is at least half the first.
- **"Other"** = none reaches 2 points. Target ≤ 10 % of busts; **FAIL above 20 %**: a bust shape is hiding in
  generation or development (a dial setting that under-delivers, an age taper not matched by generation, room that
  can't be reached).
- **Dials are not causes.** A late bloomer who hasn't bloomed by year 6 isn't a bust caused by his dial; §4's career
  peak handles him. An early-peak-and-fade player who peaked early and declined is normal, not a bust, as long as
  his peak met the tier.
- Hits split the same way in reverse: scouting (a steal), strong play, or healthy over-delivery.
- The play cause shows context: mean game and practice grade, snaps, the team's coaching.

### 6. Sanity checks (the report's first table)
Area · Check · Value · Target · Verdict.

**Class shape (#2 §2, §8, §11)**
| Check | Target (ok) | FAIL if |
|---|---|---|
| Class level (mean true draft value of the top 32), sd across classes | modest: about ±1–2 | < 0.5 (classes all alike) |
| Position-group level, sd across classes | clearly larger than the class sd (about ±3–5) | not larger than the class sd |
| Group labels seen (barren / weak / normal / deep / elite) | every group sees at least one weak-or-barren and one deep-or-elite year in 20 | a group never swings |
| Position volume: share per group drifts and returns | stays within its cap (±25 %), mean near normal over 20 seasons | a group stuck at a cap for 8+ seasons |
| Pundit read matches the measured group label | 55–80 % | |
| Prospects with overall potential 85+ a class | 10–35 | outside 6–40 |
| Highest overall potential generated | ≤ 92 | above |
| Body limits | never broken | any |
| Body mismatch converts a class | small (watch) | |

**Rookies by round (#2 §8)**
| Check | Target (ok) |
|---|---|
| Round 1 arrival overall, p10–p90 / median | 60–79 / ~69 |
| Round 1 overall potential median | ~84 |
| Rounds 2–3 / 4–7 / undrafted median arrival | ~62 / ~56 / ~50 |
| Draft-age shares 20 / 21 / 22 / 23 / 24 / 25+ | within ±4 points of #2 §6 |
| Juniors who returned to school a year | 15–40 |

**Talent and development unlinked (#2 §5)**
| Check | Target (ok) | FAIL if |
|---|---|---|
| **Development measures** in the class (Rob 2026-11-19: test measures only, named by what they measure, never labels on players): arrives within 6 of potential ~20 % · room 15+ ~25 % · room 3 or less ~5 % · most growth after year 3 ~10 % · peak ends 2+ years early ~10 % · peak ends 2+ years late ~10 % | as listed | any off by more than half its target |
| The same measures **within each round band** | within ±5 points of the class share | any off by more than 10 points (talent and development are linked somewhere) |
| Dials deliver: mean natural growth over the runway by growth-timing third (early / even / late) | within ±8 % of each other | outside ±15 % (timing changes how much, not only when) |
| Peak start and peak end vs the position base, by dial | matches the rolled dial on average | |
| Share reaching 90 % of physical potential by year 5, by draft age | spread ≤ 10 points | > 20 points (age taper not matched by generation) |
| Career length, draft age 21 vs 24 | 21 longer by 0.5–2 seasons | 24 longer |
| Peak overall above true overall potential (any player) | ≤ +3 | > +3 |

**Outliers (#2 §5) — per 10 seasons, pooled seeds; watch if none appear**
| Check | Target |
|---|---|
| Elite into his mid-30s at a non-QB position | 2–4 |
| Elite by 22 | 3–5 |
| Bloomer from nowhere (undrafted or late pick → top 10 at his position) | 3–6 |
| Early cliff (a starter finished by 27) | 3–5 |
| A 95+ rating on a player under 75 overall | ~1–2 a class |
| Players with any dial in the extreme tail | ~2 % of a class (4 dials × 0.5 %) |

**Outcomes and causes**
| Check | Target (ok) | FAIL if |
|---|---|---|
| Reached Starter (rank) by round 1 / 2 / 3 / 4 / 5 / 6–7 / UDFA | 65–80 / 45–60 / 30–45 / 20–35 / 12–25 / 6–18 / 2–8 % | round 1 < 50 % |
| Reached Star (rank) by round 1 / 2 / 3 / 4–7 / UDFA | 25–40 / 10–20 / 5–12 / 1–6 / 0–2 % (to be set from Q2's research) | |
| Bust rate, round 1 / rounds 2–4 | 20–35 / 20–35 % | round 1 > 50 % |
| Busts by cause: scouting / play / injuries | each 15–60 % | any 0 % or > 75 % |
| Busts with no cause ("other") | ≤ 10 % | > 20 % |
| Hits by cause: scouting (steals) / play | scouting 40–80 % | |
| Starters (week 1) drafted in rounds 1–2 / 3–7 / undrafted | 45–60 / 30–40 / 8–15 % | |

**Scouting (#2 §9)**
| Check | Target (ok) | FAIL if |
|---|---|---|
| Mean abs. error, believed vs true draft value at the pick, best vs worst scouting staff | best ≥ 30 % smaller | no difference |
| Hard-to-read prospects (top third by projection difficulty) vs easy (bottom third): share of busts **and** steals | both higher for hard-to-read | no difference (the readability work does nothing) |
| "Easy" prospects that ended up hard to read, and the reverse | about 1 in 10 each way | none (the readability roll isn't working) |
| Scout leanings: mean band shift on prospects a leaning touched | small, in the leaning's direction | none, or larger than #2's ±2 / ±3 |
| User-style teams vs AI teams with equal staff: bust rate difference | ≤ 5 points | |

### 7. Report tables (after the checks)
1. **Class by class:** year · n · class level · each group's measured label · top-32 mean · median · 90th pct · max ·
   85+ potentials · international · juniors returned · extreme-tail players.
2. **Position volume over time:** each group's share per class, against its normal share and cap.
3. **Rookies by round:** arrival p10 / median / p90 · potential median · draft-age median · development-measure mix.
4. **Careers by round:** median overall by pro year 0–10 (and undrafted), share still rostered each year.
5. **Outcomes by round:** n · Star · Starter · Backup · Washout · hits · busts · late hits (after year 6).
6. **Causes by round:** scouting / play / injuries / other, with mean gap sizes.
7. **Development dials:** by growth-timing third and by peak-length third: year-by-year natural growth, peak age,
   peak overall, career length.
8. **Ages:** by draft age: peak overall, peak age, career length, share reaching potential.
9. **Scouting:** per team: mean believed-vs-true error at its picks, its director's judging ratings, busts and steals
   by projection difficulty, the readability reasons seen.
10. **Outlier gallery:** every outlier from §6 with his rolls, facts, draft slot and career line.
11. **Biggest busts and biggest steals** (10 each): player, pick, believed and true value, peak, cause, one line of
    context ("graded 48 over 3 seasons; buried behind a starter"; "limited film at a small school").

### 8. What the checks lead to (tuning order)
The levers are #2's spreads, never a bust chance:
1. Rookie levels by round → talent spread and position bell-curve centres (#2 §4).
2. Class and group swings → class-level and position-in-class spreads; volume trends → drift, reversion and cap.
3. Development measures → room spread, growth-timing spread and the dial spreads (#2 §5); shares by round band → look for
   a hidden link between talent and development.
4. Outliers → tail shares and widths.
5. Reaching potential by age → the body-maturity table and natural-growth share (progression.md §2).
6. Outcome rates by round → only after 1–5 are in range: scouting accuracy (fog.json), projection difficulty and the
   readability split.
7. Cause split → large "other": fix generation or development; scouting near 0 %: fog too kind; injuries near 0 %:
   #33 too soft.

## What you see
A test report, not a game screen. It feeds the **Hindsight** screen's per-scout track records (09 5g: the same
believed-vs-true numbers) and sanity-checks the team identity "Built through the draft" (05 S8).

## AI teams
All 32 teams are AI in the soak. **Four are marked user-style** (they draft by their director's board without GM
philosophy) and compared with AI teams of similar staff. Same rules either way (00 §8).

## Interactions
- **#2:** supplies every roll, dial, fact and label; this soak tunes them.
- **progression.md:** reaching potential, dial delivery, the +3 safety rail, growth by source per player.
- **#25 exactness and fog:** scouting-miss sizes come from beliefs at the pick; readability and leanings.
- **#33 injuries:** rating and potential losses per injury.
- **#9 AI valuation:** AI draft choices; the scouting-cause share shows whether AI boards are sensible.
- **#20 enhanced soak:** shares the run, snapshots and check format; #20 keeps league-wide health.

## Build notes
- New `draft_soak.cpp` (or a section of `franchise_soak.cpp`) reading the run's `PlayerFile`s; writes
  `draft-soak.md` and JSON.
- `PlayerFile` gains a **draft snapshot**: pick, believed and true draft value, consensus and true rank, talent,
  room, dials and tail flags, standout ratings, body, facts, projection difficulty, readability and reason, band
  width, leanings touched, class and group level; per season: mean game and practice grade, growth by source,
  injury rating and potential losses.
- Undrafted prospects get the same snapshot (UDFA outcomes).
- 3 seeds in the soak tool; checks pool them and show the spread.

## Questions for Rob
**All answered 2026-11-19:** Q1 and Q3 as written below; Q2, Q4, Q5, Q6, Q7 yes as recommended.
1. **Outcome tiers:** ~~fixed cut-offs~~ **relative to the league by position (Rob 2026-11-19):** Star top 5 % at his
   position, Starter inside the league's starting jobs, on his best rank in the first 6 seasons, plus a career-peak
   score so late bloomers can become hits later. **Answered.**
2. **Hit and bust targets:** starting guesses (the round-1 Star share and the round-1 potential median are
   set together from this research), checked against real draft-outcome research (starter and Pro Bowl
   rates by round; a new docs/research note) before tuning? _Recommend yes._
3. **Bust definition (Rob 2026-11-19):** round 1 → Backup or worse; **rounds 2–4 → Washout**; no bust label for
   rounds 5–7 or undrafted. **Hit:** round 1 → Star; round 2 onward → Starter or Star. **Answered.**
4. **"Other" cause:** fail the soak above 20 % of busts with no cause? _Recommend yes; it's the proof of "no built-in
   busts"._
5. **Run size:** 3 seeds × 20 seasons pooled, own report, plus a 30-season run before milestones? _Recommend yes._
6. **User-style teams:** mark 4 teams to compare against AI drafting? _Recommend yes._
7. **Readability proof:** require hard-to-read prospects to produce more busts **and** more steals than easy ones?
   _Recommend yes; it shows the readability work matters without making anyone a built-in bust._
