# #21 Draft soak — proposal

_Status: proposal for Rob's review (2026-11-18). Group 4 of the implementation order. Not current until approved.
Every target is a placeholder to tune; the hit and bust targets in particular are starting guesses with no research
behind them yet (see Q2)._

## What exists today
- **00 backlog #21:** class quality spread, position depth by year, hit and bust rates by round, how drafted players
  develop over a career.
- **progression.md §12** asks the soak for: rookie overall by round (non-blue-chips mostly 50s–60s) · prospect age
  spread and its effect · year-1 change distribution · share reaching potential by profile (not too consistent) ·
  bust and hit rates by round, split scouting misses vs performance vs injuries · physical change by age · overall
  past potential (≤ +3) · 90+ players per position · league mean overall drift · age at peak by position. The first
  six belong here; the rest go to #20 (see #20 proposal).
- **progression.md principle 8:** busts come only from scouting, performance and injuries; hits the same in
  reverse. This soak is the proof.
- **Existing reports and code:**
  - `mgmt/src/soak.cpp` → **docs/reports/development.md**: a 10-season *development* soak on a placeholder league
    (placeholder draft, roster rebuilds). Has stat-sanity checks with pass / fail, draft-class quality per year
    (n, percentiles, max, top-32 mean, 85+ potentials), tracked medians by age, risers and fallers.
  - `mgmt/src/franchise_soak.cpp` → **docs/reports/franchise/soak.md** and **soak-20-seasons.md**: the real franchise
    run, day by day, one snapshot a season at week 1, checks with ok / watch / FAIL over the last 5 seasons, a
    talent-flow table splitting growth into natural / invested / soft ceiling / decline / cliff.
  - **docs/reports/franchise/draft.md**: class strength by position, truth vs pundits, each draft's round 1 with
    consensus, team-board and true ranks; draft-day trades.
  - **docs/reports/draft-class.md / draft-scouting.md**: one class's truth by hidden type; what teams believe.
  - `PlayerFile` already keeps draft round, first-seen age, peak age, career seasons; retirements are recorded.
- **Missing:** nothing follows a draft class through careers; no hit / bust rates; no cause split; no rookie overall
  by round; no age-effect or profile checks (profiles and curves don't exist yet: #2).

## Principles
1. **Prove "no built-in busts".** Every bust and hit must be explained by one of three causes; an unexplained share
   is a bug.
2. **Same run, own report.** The draft soak reads the franchise run that #20 already makes (no second simulation);
   it writes its own report.
3. **Same format** as the existing soak reports: a header line, a sanity-check table with ok / watch / FAIL, then
   tables season by season or class by class.
4. **Truth and belief side by side.** The soak sees the truth; it also stores what the drafting team believed at the
   pick, because that is where scouting misses live.
5. **Rates need enough classes.** Careers need years; rates need volume (see Run).

## The design

### 1. The run
- **Source:** the franchise run (`franchise_soak.cpp`), default 20 seasons; classes drafted in seasons 1–12 are
  followed to the end, so each has 8+ seasons of career (the "career" checks use them); classes 13–20 count only
  for draft-day and early-career checks.
- **Seeds:** 3 seeds by default (2027, 2028, 2029), results pooled; each check also shows the spread between seeds.
  A single 20-season seed gives ~3,000 drafted players for rates by round, but class-level checks (one value a
  class) need the extra seeds.
- **Report:** `docs/reports/franchise/draft-soak.md` (+ JSON for the viewer), written by `league.exe` like the
  others. A **30-season** option for the career tables, run before milestones.

### 2. What is recorded at the draft (per drafted or undrafted prospect)
Draft year, round, pick, team; consensus rank, the drafting team's board rank and **believed draft value**, true
rank and **true draft value**; true overall and overall potential; profile, visible group, the director's group
label, curve; draft age; junior / returned-to-school; international flag; position group; class-strength level of
his group and class.

### 3. What is recorded each season (per drafted player)
Overall (week 1 and season end), overall potential (true, can fall with injuries), snaps, mean game grade, mean
practice grade, growth by source (natural / practice / games / soft ceiling / decline / cliff: the talent-flow split,
per player), **rating points lost to injury and potential lost to injury** (from #33's tracking), weeks out, team,
status (rostered / practice squad / free agent / retired).

### 4. Outcome tiers
Using fog.json's role verdict cut-offs, on his **peak overall in his first 6 pro seasons** (true):

| Tier | Peak overall |
|---|---|
| Star | 82+ (Pro Bowl level and up) |
| Starter | 73–81 |
| Backup | 65–72 |
| Washout | under 65, or out of the league within 3 seasons |

**Expectation by round** (what the pick "should" become): round 1 = Starter; rounds 2–3 = Backup or better, with
Starter likely; rounds 4–7 and undrafted = Backup.
- **Bust:** round 1 → Backup or Washout; rounds 2–3 → Washout. Rounds 4–7 and undrafted have no bust label (most
  late picks wash out; that is normal, not a miss).
- **Hit:** rounds 1–3 → Star; rounds 4–7 and undrafted → Starter or Star.

### 5. Splitting a bust (or a hit) by cause
For each bust or hit, three gaps in overall points:

| Cause | Measured as |
|---|---|
| **Scouting miss** | The drafting team's believed draft value minus his true draft value at the draft (scaled to overall points by the league's fit of peak overall on true draft value) |
| **Poor play / development** | His true overall potential at the draft minus his peak, *excluding* injury losses, minus the league-normal shortfall for his profile and age (natural growth reaches ~80 % of the room, varied, progression.md §2) |
| **Injuries** | Rating points lost to injury not earned back by his peak, plus overall potential lost to injury |

- The **largest** gap names the cause; a second cause is listed if it is at least half the first.
- **"Other"** = none of the three reaches 2 points. Target **≤ 10 %** of busts. A larger "other" share means a
  bust shape is hiding somewhere (a curve that under-delivers, an age taper not matched by generation, a profile
  whose room is unreachable): fail the check and look at #2's generation.
- Hits split the same way in reverse: a scouting miss (team believed less than the truth, i.e. a steal), strong play
  (grades above 70 pushing invested growth), or healthy over-delivery (rare; usually play).
- The poor-play cause shows its parts as context: mean game grade, mean practice grade, snaps per season, team's
  coaching (report writer's effective rating), so a reader can see *why* he played poorly.

### 6. Sanity checks (the report's first table)
Format as soak-20-seasons.md: Area · Check · Value · Target · Verdict (ok / watch / FAIL).

| Area | Check | Target (ok) | FAIL if |
|---|---|---|---|
| classes | Top-32 mean true overall, mean over classes | 68–72 | < 64 or > 75 |
| classes | Top-32 mean true overall, sd across classes | 1.0–3.0 | < 0.5 (classes all alike, the MG15R complaint, 02) |
| classes | Prospects with potential 85+ a class | 10–35 | outside 6–40 |
| classes | Blue chips a class | 6–12 | outside 4–16 |
| classes | Group-strength levels seen: share barren / weak / normal / deep / elite | within ±3 points of data odds | |
| classes | Pundit read matches the truth (group level) | 55–80 % | |
| rookies | Blue chips' median arrival overall | 75–79 | |
| rookies | Round-1 non-blue-chip median arrival overall | 64–70 | |
| rookies | Rounds 2–3 / 4–7 / undrafted median arrival overall | 60–64 / 54–58 / 48–52 | |
| rookies | Drafted non-blue-chips arriving 50–69 | ≥ 80 % | < 70 % |
| rookies | Highest rookie overall / potential | ≤ 79 / ≤ 97 | above |
| ages | Draft-age shares 20 / 21 / 22 / 23 / 24 / 25+ | within ±4 points of #2's table | |
| ages | Juniors who returned to school a year | 15–40 | |
| ages | Share reaching 90 % of physical potential by year 5, by draft age (spread between ages) | ≤ 10 points | > 20 points (age taper not matched by generation) |
| ages | Career length, draft age 21 vs 24 | 21 longer by 0.5–2 seasons | 24 longer |
| profiles | Share reaching 90 % of overall potential by year 6, per profile | 35–75 % each | any profile < 20 % or > 90 % |
| curves | Mean natural growth over the runway, per curve, vs the all-curve mean | within ±8 % | outside ±15 % |
| curves | Year-1 overall change, Year-one leap vs Late bloomer medians | leap ≥ 2 points higher | |
| careers | Peak overall above true overall potential (max, any player) | ≤ +3 | > +3 (progression.md §2 safety rail) |
| outcomes | Reached Starter (73+ peak in 6 seasons), by round 1 / 2 / 3 / 4 / 5 / 6–7 / UDFA | 65–80 / 45–60 / 30–45 / 20–35 / 12–25 / 6–18 / 2–8 % | round 1 < 50 % |
| outcomes | Reached Star (82+), by round 1 / 2 / 3 / 4–7 / UDFA | 25–40 / 10–20 / 5–12 / 1–6 / 0–2 % | |
| outcomes | Bust rate, round 1 (= not reaching Starter) / rounds 2–3 | 20–35 / 20–35 % | round 1 > 50 % |
| causes | Busts by cause: scouting / poor play / injuries | each 15–60 % | any 0 % or > 75 % |
| causes | Busts with no cause ("other") | ≤ 10 % | > 20 % |
| causes | Hits by cause: scouting (steals) / play | scouting 40–80 % | |
| scouting | Mean abs. error, believed vs true draft value at the pick, best vs worst scouting staff | best ≥ 30 % smaller | no difference |
| scouting | User-style teams vs AI teams with equal staff: bust rate difference | ≤ 5 points | |
| league | Starters (week 1) who were drafted in rounds 1–2 / 3–7 / undrafted | 45–60 / 30–40 / 8–15 % | |

### 7. Report tables (after the checks)
1. **Class by class:** draft year · n · class level · top-32 mean · median · 90th pct · max · 85+ potentials · blue
   chips · international · juniors returned (extends development.md's draft-class table).
2. **Position depth by year:** the existing truth / pundit grid (franchise/draft.md) plus, per group, the number of
   prospects in the true top 100 and the best true rank.
3. **Rookies by round:** round · n · arrival overall p10 / median / p90 · overall potential median · draft age
   median · blue-chip share. Then the same by profile.
4. **Careers by round:** median overall by pro year 0–10 per round (and undrafted), with the share still rostered
   each year.
5. **Outcomes by round:** n · Star · Starter · Backup · Washout · hits · busts.
6. **Bust and hit causes by round:** scouting / poor play / injuries / other, with mean gap sizes.
7. **Ages:** draft-age spread; by draft age: peak overall, peak age, career length, share reaching potential.
8. **Profiles and curves:** per profile: n, arrival, potential, share reaching 90 % of potential, bust and hit
   rates; per curve: year-by-year share of natural growth delivered vs the curve's table (progression.md §4).
9. **Scouting:** per team over the run: mean believed-vs-true error at its picks, its director's judging ratings,
   group-label accuracy, busts by scouting cause.
10. **Biggest busts and biggest steals** (10 each): player, pick, believed and true value, peak, cause, one line of
    context (e.g. "graded 48 over 3 seasons; buried behind a starter").

### 8. What the checks lead to (tuning order)
1. Rookie overall and potential by round → the value-slot curve and profile tier weights (#2 §1–3).
2. Share reaching potential by profile and by age → the natural-growth share and the maturity table (progression.md
   §2, §4; #2 §5).
3. Curve totals → curve data stretching.
4. Outcome rates by round → only after 1–3 are in range; the levers are scouting noise (fog.json) and the
   slot curve, never a bust chance.
5. Cause split → if "other" is large, fix generation; if scouting is near 0 %, fog is too kind; if injuries are near
   0 %, #33 is too soft.

## What you see
This is a test report, not a game screen. It does feed two player-facing things: the **Hindsight** screen's
per-scout track records (09 5g) use the same believed-vs-true numbers, and the team's **"Built through the draft"**
identity (05 S8) can be sanity-checked against draft-built starters per team.

## AI teams
All 32 teams are AI in the soak. To compare user-style play, the run can mark 4 teams as "user-style" (they draft
by their director's board without GM philosophy) and the check compares them with AI teams of similar staff. Same
rules either way (00 §8).

## Interactions
- **#2 draft classes:** supplies profiles, curves, ages; this soak tunes them.
- **#1 progression:** reach-potential, curve and safety-rail checks; the weekly growth split per player.
- **#25 exactness and fog:** scouting-miss sizes come from beliefs at the pick.
- **#33 injuries:** the injury cause needs rating and potential losses recorded per injury.
- **#9 AI valuation:** draft-day choices by AI; scouting-cause share shows whether AI boards are sensible.
- **#20 enhanced soak:** shares the run, the snapshot machinery and the check format; #20 keeps league-wide health.

## Build notes
- New `draft_soak.cpp` (or a section of `franchise_soak.cpp`) that reads the run's `PlayerFile`s; writes
  `draft-soak.md` and JSON.
- `PlayerFile` gains: pick number, believed draft value (drafting team) and true draft value at the draft, consensus
  rank, true rank, draft age, profile / group label / curve snapshot, junior-returned flag; per season: mean game
  and practice grade, growth by source, injury rating and potential losses.
- Undrafted prospects get the same draft-time record (UDFA outcomes).
- Run 3 seeds in the soak tool; checks pool them and show the seed spread.

## Questions for Rob
1. **Outcome tiers:** use the role verdict cut-offs (Star 82+, Starter 73+, Backup 65+) on peak overall in the first
   6 seasons? _Recommend yes._
2. **Hit and bust targets:** use these as starting guesses, then check them against real draft-outcome research (a
   new docs/research note on starter and Pro Bowl rates by round) before tuning? _Recommend yes; the research is
   cheap and the targets matter._
3. **Bust definition:** round 1 → Backup or worse; rounds 2–3 → Washout; no bust label for rounds 4–7? _Recommend
   yes._
4. **"Other" cause:** fail the soak if more than 20 % of busts have no cause? _Recommend yes; it is the proof of
   "no built-in busts"._
5. **Run size:** 3 seeds × 20 seasons pooled, own report, plus a 30-season run before milestones? _Recommend yes._
6. **User-style teams:** mark 4 teams in the soak to compare against AI drafting? _Recommend yes._
