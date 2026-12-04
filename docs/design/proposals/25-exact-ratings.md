# #25 When a rating becomes exact — proposal

_Status: **approved by Rob 2026-11-20** (tighter opening bands, a 4-wide potential floor for own veterans, every
rating at the same rate, potential's yearly step, the S-curve scouting margin, bands for overall and potential on
screen, public floors; all recommended yeses). Group 4 of the implementation order. Folded into 00. All numbers are
placeholders to tune. Body updated to the answers 2026-12-03 (proposal review)._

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
- **Seasonal bands, partly built (management session, with #28):** at the new league year every own player's band
  reopens (`reports_new_league_year`) and narrows weekly by the practice-reports reader × film × Evaluator × exposure
  (`band_narrowing`, 0.3 a week); opening width by years pro (rookie / 1–4 / 5+), narrower by 0.5 per season with the
  team, +2 when new (`band_open_width`, `seasonBands` in the health data). It is **one band per player on his
  overall**, with **no per-year floor** (anyone can reach exact), no per-rating widths, no injury reopen and no
  league-year fall for other teams' players. This proposal's §2–§3 replace those numbers and add the rest.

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
| Current ratings, **other teams' players and free agents** | **No** | Letters F → A+ with the meter, never numbers (#36, Rob 2026-11-20). _Superseded by #36: the old "best band ±2" is now the tightest letter._ |
| Current ratings, **prospects** | **No** | Letters and bands only (02 F1) |
| Overall and role grades | Follows its key ratings | Exact when every key rating for that role is exact |
| **Rating potentials** | **Never shown** | Hidden numbers stay hidden (progression.md principle 9) |
| **Overall potential** | **Never** | Always a band. Narrowest width **6**, or **4 for your own veterans in their 4th
league year or later** (Rob 2026-11-20); 4 blocks at the floor |
| Hidden ratings, tendencies, personality | Never a number | Notes and words only (02 F6, F8) |
| How he developed (his rolls as words: "late bloomer, long prime") | Yes, in hindsight | After his fourth pro season, on the Draft profile tab (#2) |
| Measurables, stats, contract figures | Always exact | Plain facts, no meter (09 6g) |
| Staff ratings | Out of scope | See Q8 |

### 2. When an own player's current ratings become exact
Each league year (when the new league year opens, 00 §2) every player's bands **reopen** at a width set by his
accrued seasons and time with you, then **narrow every week** he practises or plays for you.

**Opening half-width** (tightened by Rob 2026-11-20: years 2 and 3 open ±6, year 4 on ±4):

| Year in the league | Accrued seasons | Opens at | Narrowest he can get this league year (floor) |
|---|---|---|---|
| 1 (rookie) | 0 | ±10 | ±3 |
| 2 | 1 | ±6 | ±2 |
| 3 | 2 | ±6 | ±1 |
| **4+** | **3+** | ±4 | **exact (0)** |

- **New to your team** (signed, traded, claimed): opens at the wider of this table and your scouted band when he
  arrived, +2. **After a full season with you** he opens 1 narrower (one step, not one per season, or the ±4 veterans
  would open almost exact), never below the floor.
- **Weekly narrowing:** half-width falls by `shrink × coaching × exposure` a week, where
  - `shrink` ≈ 0.2 a week (placeholder; 0.3 in today's code, lowered because offseason programme weeks now count; **confirmed by Rob 2026-12-03**, and #28's formula uses it);
  - **coaching** = #28's accuracy factor: (0.6 + 0.8 × A ÷ 20) × the film-duty factor × the Evaluator trait, where A
    is the **practice-reports duty holder's** Scouting rating for the area after workload and mood (#28, approved
    2026-11-19: one reader; group sliders no longer narrow bands). _(Consistency review: was "0.7–1.3 … group
    slider and workload included"; #28 owns this factor.)_
  - **exposure** = 1.0 for a full week (practice + game snaps), 0.6 practice only, 0.3 limited, 0 out or away.
    Offseason programme weeks at the facility count 0.5; on his own, 0.
- **Per rating:** every rating narrows at the same rate, whether his role uses it or not (Rob 2026-11-20), so a
  player's ratings lock in together.
- **Calibrated to 04 #11's example:** a 30-year-old, 8-year veteran on your team opens at ±3 (±4 − 1 for time with
  you) and is **exact by about week 4** of the regular season with average coaches (offseason programme weeks count
  0.5, camp and preseason full), by week 1 with great ones, around season end with poor ones. A rookie opens ±10 and
  ends his first season at about **±3–8**: starters narrower, backups wider (04 #11: "still a wide band at year
  end"). §4 shows the full set of cases.

**Once exact**, the shown number tracks the true rating every week (weekly growth and decline, progression.md),
rounded. It stays exact until:
- the **next league year opens** (reopens per the table: offseason change is hidden until seen again), or
- a **serious injury** (backlog #33): the ratings that injury can lower reopen to ±3 and narrow again from his return
  to practice (exposure as above), so injury losses aren't shown exactly the day they happen.

### 3b. Potential: an error floor and an offset (Rob 2026-11-19)
Potential is a judgement about the future, so its midpoint must never give the truth away.
- **Width comes first from the player:** #2's projection difficulty (his rolls and facts plus the readability
  roll) sets how wide a young player's band starts (about 18 for the easiest at 21, about 30 for the hardest) and how
  slowly it narrows; the age and service minimums then shrink it toward the floor (6; 4 for own veterans in year 4+).
- **Error floor:** a scout's (or reader's) potential estimate keeps an error that scouting can't remove: error =
  (10 × (1 − % scouted) + **6**) × (1.45 − 0.9 × skill ÷ 20) (today's floor term 1 → 6, placeholder). Fully scouted:
  about ±4 for a skill-20 judge, ±5–6 for skill 10, ±7–8 for skill 1.
- **Offset:** the band is placed around his estimate with a random offset of up to a third of its width (a 24-wide
  band's middle can sit up to ~8 off his estimate), so the truth can be anywhere in the band.
- **The band can miss:** good judges' bands contain the truth more often (targets: about 90 %+ for skill 20, about
  75 % for a weak judge), tuned in the draft soak (#21). Busts and steals stay possible with great staff
  (progression.md §2: the band can be wrong). Current ratings keep their small error (they can become exact).

### 3. Other teams' players and free agents
_Superseded by #36 (2026-11-20): everyone not on your team shows **letters F → A+** with the meter, and overall
potential as a **letter range** ("B to A−"), not number bands. The "±2 floor" below is now the tightest letter. The
% scouted rules (seasonal fall, public floors) still apply and set how tight the letters are; the number-band
wording in this section is kept as the record._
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
| **4** | **exact** | **4–6 wide (the floor)** | 0.85+ |

#### What moves the meter (Rob 2026-11-20: the table alone was too simple)
The cut-offs are fixed; what changes is how wide the band is, and that comes from these factors:

| Factor | Current ratings | Overall potential |
|---|---|---|
| Whose player | Own: can reach exact. Others and prospects: letters only (#36), tightest letter at best | Own vets in year 4+: floor 4. Everyone else: floor 6 (others shown as a letter range, #36) |
| Year in the league | Opening width and this year's floor (§2 table) | Age and service minimums (−3 a season) |
| Time with you | New: +2. After a full season with you: −1 | — |
| Staff reading him | Reader's Scouting rating, film duty, Evaluator: about ×0.6 (poor) to ×2.0 (great with Evaluator) | The judge's skill: error ±4 (best) to ±7–8 (worst), and how often the band misses |
| How much he plays | Full week 1.0, practice only 0.6, limited 0.3, out 0; offseason programme 0.5 | Snaps and practice reports count as looks |
| How hard he is to project | — | #2 projection difficulty + readability roll: starts ~18–30 wide at 21, hard ones narrow slower |
| Events | Serious injury: affected ratings back to ±3. New league year: reopen | An injury that can cost potential widens the band until he's back playing. New league year: own players take their yearly step |
| Scouting others | % scouted (pro scouts, playing him, passive reads of starters); falls ~25 at the league year | Same |

#### Scenarios: current ratings (calculated with the placeholders: shrink 0.2, offseason programme 8 weeks, camp 3,
preseason 4, regular season 17)
Each cell is the band and the blocks it shows.

| Player | League year opens | Camp opens | Week 1 | Week 4 | Week 9 | Season end |
|---|---|---|---|---|---|---|
| 8-year vet, 3 seasons with you, average staff | ±3 (3) | ±3 (3) | ±1 (3) | **exact (4)** | exact (4) | exact (4) |
| Same vet, poor staff | ±3 (3) | ±3 (3) | ±2 (3) | ±2 (3) | ±1 (3) | **exact (4)** |
| Same vet, great staff with an Evaluator | ±3 (3) | ±2 (3) | **exact (4)** | exact (4) | exact (4) | exact (4) |
| Same vet, serious injury week 6, back week 10 | ±3 (3) | ±3 (3) | ±1 (3) | exact (4) | ±3 (3) | ±2 (3) |
| 6-year vet, signed in free agency | ±6 (2) | ±6 (2) | ±4 (2) | ±3 (3) | ±2 (3) | ±1 (3) |
| 6-year vet, traded in at week 6 (from your scouts' ±4, +2) | — | — | — | — | ±6 (2) | ±4 (2) |
| Year 3, starter, average staff | ±5 (2) | ±5 (2) | ±3 (3) | ±2 (3) | ±1 (3) | ±1 (3, his floor) |
| Year 2, backup (practice only), average staff | ±5 (2) | ±5 (2) | ±3 (3) | ±3 (3) | ±2 (3) | ±2 (3, his floor) |
| Rookie starter, average staff | ±10 (1) | ±10 (1) | ±9 (1) | ±8 (1) | ±7 (1) | ±5 (2) |
| Rookie starter, great staff with an Evaluator | ±10 (1) | ±9 (1) | ±7 (1) | ±5 (2) | ±3 (3) | ±3 (3, his floor) |
| Rookie backup, average staff | ±10 (1) | ±10 (1) | ±9 (1) | ±8 (1) | ±8 (1) | ±7 (1) |
| Rookie backup, poor staff | ±10 (1) | ±10 (1) | ±9 (1) | ±9 (1) | ±9 (1) | ±8 (1) |
| Rival starter, pro scout on him all year and played twice | ±3 (3) | | | | | ±2 (3, others' floor) |
| Free agent from another team, barely scouted | ±7 (1) | | | | | |

_Superseded by #36 for the rival-starter and free-agent rows: they show letters, not ± bands (the ±2 floor is now
the tightest letter)._
| Top prospect, fully scouted | letters, 3–4 blocks on the scout's own confidence | | | | | |

#### Overall potential: how the band narrows over a career
**Width means how sure; the judge's skill means how right.** The band's width comes from how hard he is to project,
his years in the league and (for players who aren't yours) how much you've scouted him. The judge's skill doesn't
change the width; it decides how far off the estimate can be and how often the band misses the truth:

| Judge's skill | Error when fully scouted | Band contains the truth |
|---|---|---|
| 20 | about ±4 | about 90 % |
| 10 | about ±5–6 | about 82 % |
| 1 | about ±7–8 | about 75 % |

**The yearly step (proposed 2026-11-20, replacing today's age table).** Today the minimum width is 24 up to age 23,
14 at 24–25 and 6 after, minus 3 a season, so a player can jump from 18 wide to 6 wide on one birthday. Proposed
instead: he starts at the width #2's projection difficulty gives him (about 18 easiest to 30 hardest at 21; older
prospects start narrower) and loses a fixed step each league year, bigger for easier players, down to the floor
(6; 4 for your own players from year 4):

| Projection difficulty | Starts at | Step each year |
|---|---|---|
| Easy | ~18 | −4 |
| Average | ~24 | −5 |
| Hard | ~30 | −6 |

**Scouting adds a margin on top (Rob 2026-11-20):** width = his year width + **16** × (1 − S(% scouted)), where S is
an S-curve, S(p) = 3p² − 2p³. The first looks (0–25 %) close only 16 % of the margin (the absolute essentials), the
fundamental evaluation (25–75 %) closes 68 %, and 75–100 % is fine tuning (16 %). **0 % scouted shows "?"**, no band.
_The margin 16 and the curve are placeholders to tune._ Own players start at **the % you had on him when he joined**
(no floor: a player you never scouted arrives at the public floor, #36); your practice reports then raise it every
week he's with you, fast in camp, and he reaches 100 % after a year with you (Rob 2026-11-20). How much % each kind of scouting gives, the public floors (other teams'
drafted rookies, starters, veterans) and what each % reveals belong to backlog #36.
**Public floors (Rob 2026-11-20; placeholders, #36 sets the final numbers):** the % scouted every team gets for free
from what the whole league sees (TV, stats, the combine, college tape, the draft slot, the media consensus board).
Every team, AI included, starts there; your scouting adds on top; nothing, including the league-year fall, takes a
player below it. A player who joins you starts at the higher of the floor and your own %.

| Player | Public floor |
|---|---|
| Prospects: projected round 1 / rounds 2–4 / late-round or small school / international or unknown | ~40 / ~25 / ~10 / ~5 % |
| After the draft: round 1 / rounds 2–3 / rounds 4–7 / undrafted | ~60 / ~50 / ~40 / ~25 % |
| Pros: backups and depth | ~40 % |
| Pros: starters | ~50 % at the league year, rising to ~75 % by season end |
| Established starters (year 4+) / stars | ~80 / ~90 % |

The yearly step follows his years in the league, not your history with him: a 4-year pro you scout for the first
time reaches the year-4 width once you've fully scouted him (his tape exists whether you watched it or not); until
then the margin keeps him wider (Rob's question 2026-11-20).

| % scouted (average difficulty) | Rookie | Year 2 | Year 3 | Year 4 | Year 5+ |
|---|---|---|---|---|---|
| 0 | ? | ? | ? | ? | ? |
| 10 | 40 (1) | 35 (1) | 30 (1) | 25 (1) | 22 (2) |
| 25 | 38 (1) | 33 (1) | 28 (1) | 23 (2) | 20 (2) |
| 50 | 32 (1) | 27 (1) | 22 (2) | 17 (2) | 14 (3) |
| 75 | 27 (1) | 22 (2) | 17 (2) | 12 (3) | 9 (3) |
| 100 | 24 (2) | 19 (2) | 14 (3) | 9 (3) | 6 (4; own 4) |

**Scenarios** (band width and blocks: 1 = 25+, 2 = 15–24, 3 = 7–14, 4 = 4–6):

| Player | Draft day | Year 2 | Year 3 | Year 4 | Year 5 | Year 6 |
|---|---|---|---|---|---|---|
| Yours, easy to project | 18 (2) | 14 (3) | 10 (3) | 6 (4) | 4 (4) | 4 (4) |
| Yours, average | 24 (2) | 19 (2) | 14 (3) | 9 (3) | 4 (4) | 4 (4) |
| Yours, hard to project | 30 (1) | 24 (2) | 18 (2) | 12 (3) | 6 (4) | 4 (4) |
| Yours, drafted at 24, easy | 14 (3) | 10 (3) | 6 (4) | 4 (4) | 4 (4) | 4 (4) |
| Yours, hard, injury that can cost potential in year 3 (+6 until back playing) | 30 (1) | 24 (2) | 24 (2) → 18 (2) | 12 (3) | 6 (4) | 4 (4) |
| Prospect, average, half scouted | 32 (1) | | | | | |
| Prospect, average, 80 % scouted | 26 (1) | | | | | |
| Another team's player, average, fully scouted every year | 24 (2) | 19 (2) | 14 (3) | 9 (3) | 6 (4) | 6 (4) |
| Same, but you stop scouting after year 4 (% scouted falls 25 a year) | | | | 9 (3) | 9 (3) | 14 (3) |
| Another team's vet traded to you in year 6 | | | | | | 6 (4) → 4 (4) next year |

_Superseded by #36 for other teams' players: their overall potential shows as a letter range ("B to A−"), not a
number band; the widths in the "Another team's player" rows say how tight that range can get._

Rookies' bands also narrow during the draft process (more looks, combine, interviews) until draft day; after that
the step comes at each new league year.

- **For current ratings, 4 blocks means exact**, and only your own players can get there.
- **For potential, 4 blocks means the narrowest band the rules allow** (4 wide for your own veterans in year 4+,
  6 for everyone else; 02 F4's age and service minimums decide when that is reachable). It never means exact.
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
  with four full blocks; no separate "exact" badge (#24 agrees, Q9). Other teams' players show letters (#36).
- **Bands on screen (Rob 2026-11-20):** the scouting report and the player page show **overall and overall
  potential as bands** ("78–84", "72–89") beside the meter. Every other rating shows the number with the meter, too
  many to show as bands. A **display option** ("Ratings: number and meter / bands") switches every fogged rating to its
  band, for players who want it everywhere (#24 adopts it).
- **Why? drawer:** source, weeks watched, the writer of the practice report, "exact until the new league year".
- **Start of the league year** (new league year): one FYI to-do, rolled up: "Ratings reopened for the new league
  year: your staff will re-read every player in camp." No pop-up per player.
- **Serious injury:** the reopened ratings show 3 blocks; the Health page explains why.
- **Hindsight** (Draft profile tab): his rolls as words ("late bloomer, long prime") after year four (#2).

## AI teams
- AI teams get the same seasonal reopen and the same rules for their own players: their own veterans in year 4+ become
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
- **#2 draft classes:** projection difficulty and the readability roll set potential band widths; how he developed
  becomes known only in hindsight; prospects are never exact.
- **#9 AI valuation:** AI values from its own beliefs, wider for younger and new players.
- **progression.md:** weekly growth makes an exact number move during the season; the reopen hides the offseason.

## Soak checks
Into the enhanced soak (#20), per season:
- Share of own players with all key ratings exact by week 4, week 9 and season end, by accrued seasons (targets:
  year 4+ ~60–90 % by week 4, ~100 % by season end; years 1–3 0 %).
- Mean half-width at season end by year (rookies ±3–8, year 2 ±2–3, year 3 ±1–2).
- Mean absolute error of believed overall at the league-year reopen for players who changed by 3+ points in the
  offseason (regression stays hidden: error should be ≥ 2).
- Exact potentials ever shown: must be 0.
- AI vs user teams: same rates (difference only from staff quality).

## Build notes
- **Data (`fog.json`):** replace `ownPlayers.veteranPct / newPct / exactAtPct` with a `seasonalBands` block: opening
  width and floor by accrued seasons, new-team widening, per-season-with-you narrowing, weekly shrink, coaching and
  exposure factors, role vs other rating rate, injury reopen width, the league-year % scouted fall for others, the
  ±2 floor for others (shown as the tightest letter, #36), and the meter cut-off tables.
- **Code:** store a half-width per rating per team for rostered players (the knowledge layer already stores per
  team, per player, per rating, 03 code notes); a weekly update after the Friday practice report; a reopen at the
  league-year rollover and on serious injuries; `assess` reads the stored width instead of `exactAtPct`. The
  potential estimate stays a band at the floor even for own players (drop the "exact potential" path).

## Questions for Rob
**All answered 2026-11-20:** Q2–Q12 and Q15 yes as recommended; Q13, Q14 and Q16 yes; public floors approved.
**Earlier the same day:** Q1 changed (veterans' potential floor 4); opening widths tightened (years 2–3 ±6, year 4+
±4); Q4's meter kept with the factor list and scenarios added; all ratings narrow at the same rate; 13 and 14 yes.
New questions 12, 15 and 16. Scouting margin: S-curve, 16, tune (Rob 2026-11-20); % specifics → backlog #36.

1. **Potentials never exact,** overall potential's narrowest band 6 wide, **4 for veterans (Rob 2026-11-20)**, rating
   potentials never shown? **Answered.**
2. **Only your own players can be exact;** other teams' best is ±2? _Recommend yes._ _Superseded by #36: other
   teams' players show letters; ±2 is now the tightest letter._
3. **02 F1 vs 04 P6:** exact needs **year 4+ in the league** (Rob's tighter table) and enough weeks watched (a
   30-year-old by about week 4), rather than "own veterans after half a season"? _Recommend yes (and tidy 02 F1 and
   04 P6)._
4. **Meter:** fixed cut-offs, with 4 blocks = exact for current ratings and = the narrowest allowed band for
   potential? _Recommend yes._
5. **Exact lasts until the next league year opens,** then reopens per the table? _Recommend yes._
6. **A serious injury reopens the affected ratings** to ±3 until he is back practising? _Recommend yes._
7. **Other teams' players:** % scouted falls ~25 points at each league year, so last year's read needs refreshing?
   _Recommend yes._
8. **Staff ratings:** out of scope here; leave them to #24 (its proposal makes your own staff exact from the day
   they join, other clubs' staff words)? _Recommend yes._ _Later: other clubs' staff show letters (#24 Q1, #36)._
9. **Exact ratings: four full blocks, or no meter?** The #24 proposal removes the meter from exact values. _Recommend
   four full blocks: an own player's exactness lasts only until the next league year, so the value is still part of
   the fog; table columns stay aligned; and "no meter" stays reserved for plain facts and your own staff (#24)._
10. **Consistency:** Q9 is now consistent across proposals: #24 says an exact own-player rating keeps its number with
   four full blocks. _Recommend: four full blocks._
11. **Consistency:** #33 now uses §2's injury reopen (±3, normal narrowing from his return) instead of its own +2 /
   two-week rule; §2's coaching factor now reads #28's accuracy factor. _Recommend: yes._
12. **Floors in years 2 and 3:** year 2 can get to ±2, year 3 to ±1, only year 4+ can be exact? _Recommend yes._
13. **Time with you:** one step (−1) after a full season with you, rather than −1 per season? **Yes (Rob
    2026-11-20).**
14. **The 4-wide potential floor:** only your own veterans in year 4+; other teams' veterans stay at 6? **Yes (Rob
    2026-11-20).**
15. **Potential's yearly step** (start from projection difficulty, −4 / −5 / −6 a year to the floor) replaces today's
    age table, which can jump from 18 wide to 6 on a birthday? _Recommend yes._
16. **An injury that can cost potential** (#33's tiers) widens the potential band by about 6 until he's back playing?
    **Yes (Rob 2026-11-20).**
