# #25 When a rating becomes exact — proposal

_Status: proposal for Rob's review (2026-11-18). Group 4 of the implementation order. Not current until approved.
All numbers are placeholders to tune._

## What exists today

**Docs**
- **00 §8 Seasonal bands** (04 #11, P6): every player reopens each year with a band (hides regression), narrowing
  through the season with practice, games and better coaches; example widths rookies ±10, 2–4 years ±6, 5+ years ±4.
  "Exact ratings still exist; when a rating becomes exact is to tune (design backlog #25)."
- **04 #11:** "You only see an exact number for experienced veterans — roughly a veteran of X years you've watched
  for about half a season (e.g. a 30-year-old might be exact by week 4). A rookie still has a wide band at year end."
- **04 P6:** starting widths as above, narrower with time on your team, shrinks weekly with practice / games,
  faster with better coaches; "**exact at 5+ yrs in league and ~half a season watched**". 04 T5: numbers tuned at
  build.
- **02 F1:** pros get number bands; "**Own veterans exact after ~half a season**". **02 F12:** practice reports on
  your own players, written by the coordinator and position coach, the head coach also influencing accuracy.
- **02 F4 / 00 §3:** potential is **always a band**; rookies have a minimum width that loosens with accrued seasons.
- **03 #8:** established players' overall band can be as tight as 80–84; misses on current ratings for scouted
  established players are small (~3 points).
- **progression.md §2 and principle 9:** every rating has a hidden potential; overall potential is derived;
  **no rating potentials on screen**; scouts show overall potential as a band, which can be wrong.
- **09 6g:** one **4-block confidence meter**: ? (no number shown) → 1 → 2 → 3 → 4 ("as sure as you can be"); the
  range and "what would raise it" in the Why? drawer. Plain facts carry no meter.
- **00 §4 / 09 6g:** numbers for skill and quality scales, words for states, personality and categories.

**Code** (`fog.cpp`, `scouting.cpp`, `fog.json`)
- Own players: % scouted = 100 if he has been with you a year or more, else 70 + snaps ÷ 50 (max +20). **Exact when
  % ≥ 95 on a practice report**, so **a veteran becomes exact the day his second year with you starts, and stays
  exact**. A first-year player can never be exact.
- Other teams' players and prospects are never exact; their bands come from % scouted (band = 11 × (1 − %) + 1.5).
- Potential band: never narrower than the age minimum (≤ 23: 24 wide, ≤ 25: 14, older: 6) minus 3 per season in the
  league, floor 6. **Added 2026-11-19 (Rob, #2 §11 projection difficulty):** the young floors scale with how hard he
  is to project (≤ 23: about 18 for the easiest to about 30 for the hardest), and the hardest narrow more slowly per
  look; the difference fades as the age floors fall. An "exact" own player's potential estimate is the truth, but the band still has the floor width.
- **Seasonal bands are not built**: nothing reopens at the league year.

**Conflicts**
- **02 F1 vs 04 P6:** 02 F1 makes *own veterans* exact after half a season; 04 P6 requires *5+ years in the league*
  and half a season watched. 04 P6 and 04 #11 are later and more specific, and 00 §8 cites them; this proposal
  follows them and asks Rob to confirm (Q3).
- **Code vs 00 §8:** today's code makes a one-year veteran exact from day one of his second year and never reopens
  the band, which hides nothing; 00 §8 wants regression hidden each year.

## Principles
1. **Exact is earned by watching, in your own building.** Only practice reports (your coaches, 02 F12) can make a
   number exact. Film and scouting get close, never exact.
2. **Exact is for what a player *is*, never what he *could be*.** Current ratings can become exact; potentials,
   rating or overall, never do (00 §3; progression.md principle 9).
3. **Exact doesn't last forever.** Every league year reopens the band (00 §8), so regression and offseason change
   stay hidden until your staff see him again.
4. **One meter, one meaning.** The 4-block meter fills from fixed band widths, so 4 blocks always means "as sure as
   anyone can be about this kind of value" (09 6g).
5. **AI teams follow the same rules** about their own players and yours (00 §8).

## The design

### 1. What can become exact

| Value | Can it be exact? | When / how |
|---|---|---|
| Current ratings (visible 0–99), **your own players** | **Yes** | Experienced players, after enough weeks watched this league year (§2) |
| Current ratings, **other teams' players and free agents** | **No** | Best band ±2 (03 #8's "80–84"); meter tops out at 3 blocks (§4) |
| Current ratings, **prospects** | **No** | Letters and bands only (02 F1) |
| Overall and role grades | Follows its key ratings | Exact when every key rating for that role is exact |
| **Rating potentials** | **Never shown** | Hidden numbers stay hidden (progression.md principle 9) |
| **Overall potential** | **Never** | Always a band; narrowest width 6 (02 F4, fog.json); 4 blocks at that floor |
| Hidden ratings, tendencies, personality | Never a number | Notes and words only (02 F6, F8) |
| Prospect profile and growth curve | Yes, as a category | In hindsight only, after his fourth pro season (#2 proposal §11) |
| Measurables, stats, contract figures | Always exact | Plain facts, no meter (09 6g) |
| Staff ratings | Out of scope | See Q8 |

### 2. When an own player's current ratings become exact
Each league year (when the new league year opens, 00 §2) every player's bands **reopen** at a width set by his
accrued seasons and time with you, then **narrow every week** he practises or plays for you.

**Opening half-width** (04 P6's widths, made one table):

| Accrued seasons | Opens at | Narrowest he can get this league year (floor) |
|---|---|---|
| 0 (rookie) | ±10 | ±3 |
| 1 | ±8 | ±2 |
| 2–4 | ±6 | ±1 |
| **5+** | ±4 | **exact (0)** |

- **New to your team** (signed, traded, claimed): opens at the wider of this table and your scouted band when he
  arrived, +2. **Each full season with you** opens him 1 narrower next year (04 P6: "narrower with time on your
  team"), never below the floor.
- **Weekly narrowing:** half-width falls by `shrink × coaching × exposure` a week, where
  - `shrink` ≈ 0.3 a week (placeholder);
  - **coaching** = #28's accuracy factor: (0.6 + 0.8 × A ÷ 20) × the film-duty factor × the Evaluator trait, where A
    is the **practice-reports duty holder's** Scouting rating for the area after workload and mood (#28, approved
    2026-11-19: one reader; group sliders no longer narrow bands). _(Consistency review: was "0.7–1.3 … group
    slider and workload included"; #28 owns this factor.)_
  - **exposure** = 1.0 for a full week (practice + game snaps), 0.6 practice only, 0.3 limited, 0 out or away.
    Offseason programme weeks at the facility count 0.5; on his own, 0.
- **Per rating:** ratings his role uses (progression.md §5c's "ratings his role uses") narrow at the full rate;
  other ratings at half rate.
- **Calibrated to 04 #11's example:** a 30-year-old, 8-year veteran on your team opens at ±3 (±4 − 1 for a season
  with you) and is **exact by about week 4** of the regular season with average coaches (camp and preseason count as
  full weeks), earlier with good ones, around mid-season with poor ones. A rookie opens ±10 and ends his first
  season at about **±3–6**, starters narrower (04 #11: "still a wide band at year end").

**Once exact**, the shown number tracks the true rating every week (weekly growth and decline, progression.md),
rounded. It stays exact until:
- the **next league year opens** (reopens per the table: offseason change is hidden until seen again), or
- a **serious injury** (backlog #33): the ratings that injury can lower reopen to ±3 and narrow again from his return
  to practice (exposure as above), so injury losses aren't shown exactly the day they happen.

### 3b. Potential: an error floor and an offset (Rob 2026-11-19)
Potential is a judgement about the future, so its midpoint must never give the truth away.
- **Error floor:** a scout's (or reader's) potential estimate keeps an error that scouting can't remove: error =
  (10 × (1 − % scouted) + **6**) × (1.45 − 0.9 × skill ÷ 20) (today's floor term 1 → 6, placeholder). Fully scouted:
  about ±4 for a skill-20 judge, ±5–6 for skill 10, ±7–8 for skill 1.
- **Offset:** the band is placed around his estimate with a random offset of up to a third of its width (a 24-wide
  band's middle can sit up to ~8 off his estimate), so the truth can be anywhere in the band.
- **The band can miss:** good judges' bands contain the truth more often (targets: about 90 %+ for skill 20, about
  75 % for a weak judge), tuned in the draft soak (#21). Busts and steals stay possible with great staff
  (progression.md §2: the band can be wrong). Current ratings keep their small error (they can become exact).

### 3. Other teams' players and free agents
- Bands come from **% scouted** as today (pro scouting, passive scouting of starters, playing against him; 03 #8),
  with the seasonal reopen added: at the league year each player's % scouted falls back by ~25 points (more for
  players who changed teams), so last year's read must be refreshed.
- **Floor ±2** for any rating, however well scouted. Never exact.
- **When he joins you**, he starts from your band (your scouts' read), widened as in §2, never from the truth.

### 4. The 4-block meter: fixed cut-offs
The meter maps band half-width to blocks with **one fixed table per kind of value**, so it means the same everywhere
(and feeds #24's wording standard):

| Blocks | Current ratings, overall, role grades | Overall potential (band width) | Letter grades (prospects) |
|---|---|---|---|
| ? | not seen (no number shown) | not seen | not seen ("?") |
| 1 | ±7 or wider | 25+ wide | confidence < 0.35 |
| 2 | ±4 to ±6 | 15–24 wide | 0.35–0.6 |
| 3 | ±1 to ±3 | 7–14 wide | 0.6–0.85 |
| **4** | **exact** | **6 wide (the floor)** | 0.85+ |

- **For current ratings, 4 blocks means exact**, and only your own players can get there.
- **For potential, 4 blocks means the narrowest band the rules allow** (a veteran's 6-wide floor; 02 F4's age and
  service minimums decide when that is reachable). It never means exact.
- Letter-grade confidence stays **the scout's own** (02 F1): a poor scout can show 4 blocks and be wrong.
- The Why? confidence part (09 6g) states it plainly: "Exact: 9 weeks of practice reports, 7 seasons in the league"
  or "±3 · exact in about 3 more weeks of full practice". Clicking the meter offers the action ("he needs snaps",
  "assign a pro scout").

### 5. What exactness never does
- It never changes a true rating; the sim always reads true ratings (00 header).
- It never reveals a potential, a hidden rating, a personality trait or a tendency as a number.
- It never carries across league years.

## What you see
- **Tables and the player page:** the plain value and the meter (09 6g). Exact values look the same as others,
  with four full blocks; no separate "exact" badge. _Note: the #24 proposal (24-wording-standard.md) says
  "exactness removes the meter, not the number". The consistency review aligned #24 with four full blocks; see Q9._
- **Why? drawer:** source, weeks watched, the writer of the practice report, "exact until the new league year".
- **Start of the league year** (new league year): one FYI to-do, rolled up: "Ratings reopened for the new league
  year: your staff will re-read every player in camp." No pop-up per player.
- **Serious injury:** the reopened ratings show 3 blocks; the Health page explains why.
- **Hindsight** (Draft profile tab): profile and curve "in hindsight" after year four (#2).

## AI teams
- AI teams get the same seasonal reopen and the same rules for their own players: their own 5+ year veterans become
  exact to them, your players never do. AI decisions (cuts, extensions, trades) read their beliefs, never the truth
  (#9 builds on this).
- Delegation never does anything stupid (09 6g): a delegated re-signing uses the staff's believed numbers, and the
  band's width shows in the suggestion ("re-sign: ±4 on his speed after his injury").

## Interactions
- **#28 practice-report accuracy as a duty:** decides who writes the report; this proposal reads that writer's
  effective rating as the coaching factor.
- **#24 wording standard:** adopts §4's fixed meter cut-offs.
- **#30 Why? scope:** the confidence part shows range, source and "what would raise it", never formulas.
- **#33 injuries:** which ratings an injury lowers decides which bands reopen.
- **#22 / #32 practice participation:** full / limited / none sets exposure.
- **#2 draft classes:** profiles and curves become known only in hindsight; prospects are never exact.
- **#9 AI valuation:** AI values from its own beliefs, wider for younger and new players.
- **progression.md:** weekly growth makes an exact number move during the season; the reopen hides the offseason.

## Soak checks
Into the enhanced soak (#20), per season:
- Share of own players with all key ratings exact by week 4, week 9 and season end, by accrued seasons (targets:
  5+ years ~60–90 % by week 4, ~100 % by season end; 2–4 years 0 %; rookies 0 %).
- Mean half-width at season end by accrued seasons (rookies ±3–6, 1 year ±2–3, 2–4 years ±1–2).
- Mean absolute error of believed overall at the league-year reopen for players who changed by 3+ points in the
  offseason (regression stays hidden: error should be ≥ 2).
- Exact potentials ever shown: must be 0.
- AI vs user teams: same rates (difference only from staff quality).

## Build notes
- **Data (`fog.json`):** replace `ownPlayers.veteranPct / newPct / exactAtPct` with a `seasonalBands` block: opening
  width and floor by accrued seasons, new-team widening, per-season-with-you narrowing, weekly shrink, coaching and
  exposure factors, role vs other rating rate, injury reopen width, the league-year % scouted fall for others, the
  ±2 floor for others, and the meter cut-off tables.
- **Code:** store a half-width per rating per team for rostered players (the knowledge layer already stores per
  team, per player, per rating, 03 code notes); a weekly update after the Friday practice report; a reopen at the
  league-year rollover and on serious injuries; `assess` reads the stored width instead of `exactAtPct`. The
  potential estimate stays a band at the floor even for own players (drop the "exact potential" path).

## Questions for Rob
1. **Potentials never exact,** overall potential's narrowest band 6 wide, rating potentials never shown?
   _Recommend yes._
2. **Only your own players can be exact;** other teams' best is ±2? _Recommend yes._
3. **02 F1 vs 04 P6:** settle on 04 P6 — exact needs 5+ accrued seasons and enough weeks watched (a 30-year-old by
   about week 4), rather than "own veterans after half a season"? _Recommend yes (and tidy 02 F1)._
4. **Meter:** fixed cut-offs, with 4 blocks = exact for current ratings and = the narrowest allowed band for
   potential? _Recommend yes._
5. **Exact lasts until the next league year opens,** then reopens per the table? _Recommend yes._
6. **A serious injury reopens the affected ratings** to ±3 until he is back practising? _Recommend yes._
7. **Other teams' players:** % scouted falls ~25 points at each league year, so last year's read needs refreshing?
   _Recommend yes._
8. **Staff ratings:** out of scope here; leave them to #24 (its proposal makes your own staff exact from the day
   they join, other clubs' staff words)? _Recommend yes._
9. **Exact ratings: four full blocks, or no meter?** The #24 proposal removes the meter from exact values. _Recommend
   four full blocks: an own player's exactness lasts only until the next league year, so the value is still part of
   the fog; table columns stay aligned; and "no meter" stays reserved for plain facts and your own staff (#24)._
10. **Consistency:** Q9 is now consistent across proposals: #24 says an exact own-player rating keeps its number with
   four full blocks. _Recommend: four full blocks._
11. **Consistency:** #33 now uses §2's injury reopen (±3, normal narrowing from his return) instead of its own +2 /
   two-week rule; §2's coaching factor now reads #28's accuracy factor. _Recommend: yes._
