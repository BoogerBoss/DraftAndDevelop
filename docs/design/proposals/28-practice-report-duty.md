# #28 Practice-report accuracy as a duty — proposal

_Status: proposal for Rob's review (2026-11-18). Group 2 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today
**Docs**
- **02 F12:** your own players get **practice reports** (same format as prospect reports), written by **that side's
  coordinator and the position coach**; the **head coach's ability also influences** their accuracy. 09 6a's Reports tab
  lists "position coach · coordinator" for your players.
- **02 P9:** every staff member has the five **Scouting** ratings (athleticism, technique, mental, potential,
  character); "coaches use these for practice reports". 02 P9b lists Scouting as a secondary rating for the head coach,
  coordinators, position coaches and QC coaches.
- **04 A4:** the group sliders drive, among other things, "**practice reports** on your own players (narrows the band by
  a fixed small amount)". **Cutting game film** (load 2) "feeds game-plan quality and practice reports".
- **04 T1:** the **Evaluator** trait gives sharper practice reports. **04 #11 / P6:** seasonal bands open each year and
  shrink with practice, games and better coaches.
- **00 §7 duty table:** practice-report accuracy is **not a duty**; 00 §8 sends the question here.
- **progression.md §5d:** the **weekly practice grade** (0–100) is reported at the **Friday stop**.
- **05 L3:** film and practice reports spot loafing, which clears the fog on his mood.

**Code** (mgmt scouting.cpp, data/staff/staff.json, data/health/health.json)
- Own-player reports use the **side's coordinator's** judging skills blended with the **head coach's** at 30 %
  (`practiceReports.headCoachShare`). **Position coaches are not used**, unlike F12. Known % is 100 for veterans with the
  team, 70 + snaps for newcomers (fog.json `ownPlayers`).
- Seasonal bands (`seasonBands`) shrink by a fixed weekly rate × Evaluator trait × film facility; no staff ratings in it.
- No practice grade exists yet.

## Principles
1. **Reading your own players is real work** with a real cost: a duty with load, so a stretched coordinator reads
   worse, and a good quality-control coach is worth hiring.
2. **F12 holds by default:** the position coach and the coordinator write the reports; the head coach shapes them.
3. **Judging is the Scouting ratings, not teaching.** Group sliders add only their fixed small narrowing (04 A4).
4. **Truth drives growth; reports drive decisions.** Practice grades and bands you see are fogged; the sim and
   development read the truth (00 header).

## The design

### 1. The duty
| Duty | Load | Shared? | Rating used |
|---|---|---|---|
| **Player evaluation, offence / defence** | 2 each | Yes (up to 3) | Scouting (the five), by area |

- **Who can hold it:** any coach on staff (head coach, coordinators, position coaches, QC coaches). Not scouts (their
  work points outward; assignments, 09 5g).
- **Default holder:** the side's **coordinator** (so F12's coordinator report is his by default).
- **Uncovered:** the side's **game-plan holder** covers it at ~75 %, no extra load (the same rule as situational duties,
  04 A4).
- **Special teams players:** evaluated inside the **Special teams** duty (no extra duty).
- Real staffs hand much of this to quality-control coaches, who also cut film; this gives QC hires a job.

### 2. Who writes what
Each of your players has up to three readers:
| Reader | Weight in the summary | Rating | Plus |
|---|---|---|---|
| **Position coach** (holder of his group's duty, 04 A4) | 0.40 | his Scouting, area by area | **group-slider narrowing** for that group |
| **Evaluation duty holder** (default the coordinator) | 0.40 | his Scouting, area by area | group-slider narrowing for the player's group |
| **Head coach** | 0.20 | his Scouting | — |

- Each reader's rating goes through **workload stretch → mood (#13, if approved) → average across sharers** (04 A4 order, without the slider step,
  because sliders only pull **teaching** down).
- **Group-slider narrowing** (04 A4's "fixed small amount"): band width −1.0 at slider 20, −0.5 at 15, 0 at 10 or
  below, applied once per reader who has it.
- **Areas:** athleticism → physical ratings; technique → technical ratings and position proficiency; mental → mental
  ratings, tendencies, composure / concentration / learning notes; potential → potential band and the growth notes
  ("close to a jump", progression.md §10); character → personality reads, mood and **loafing** (05 L3).
- **Weights shift when a reader is missing:** an empty position-coach job gives his weight to the other two.
- 09 6a's Reports tab keeps two reports: **position coach** and **coordinator** — the second shows the duty holder's
  name if you moved the duty.

### 3. What accuracy does
Accuracy **A** = the weighted reader rating (1–20), per area.
| Output | Effect |
|---|---|
| **Seasonal band shrink** (04 P6, health.json `seasonBands`) | weekly shrink × (0.6 + 0.8 × A ÷ 20) × film factor × Evaluator trait (existing ×1.5) |
| **Film factor** (04 A4: film feeds practice reports) | 0.9 + 0.2 × the **Cutting game film** duty's effective rating ÷ 20 |
| **Centre error** (how far the shown value sits from the truth while the band is open) | sd = 0.5 + 2.5 × (1 − A ÷ 20) rating points |
| **Weekly practice grade shown** | true grade + N(0, sd), sd = 1 + 7 × (1 − A ÷ 20) grade points (A 20 → 1, A 10 → 4.5, A 4 → 6.6) |
| **Loafing spotted** (05 L3) | chance per loafing week = 0.3 + 0.6 × character A ÷ 20 |
| **Growth notes** ("close to a jump", "maxed out physically") | right with chance 0.5 + 0.45 × potential A ÷ 20; wrong notes possible |

- **Reps are needed:** a DNP day gives no new reads; Limited gives half (#22). Film slots add reads for the off-field
  areas (mental, tendencies).
- **Weeks with a game** count as today (games watched shrink bands too); this duty sets how much each week is worth.
- **When a rating becomes exact** is #25's call; this only sets the speed.
- **Today's 30 % head-coach share** becomes 20 % here, because the position coach now has a share as F12 says.

### 4. The Friday report
At the Friday stop (progression.md §5d), the staff's **weekly practice grade** for every player who practised, with
the **4-block confidence meter** (09 6g) from the grade's sd (fixed cut-offs: a practice-grade column to add to #25 §4); "—" for a DNP week. The true grade drives development;
the shown one drives what you and delegated staff decide (depth chart, playing time, promises).

## What you see
- **Staff chart** (09 6b): two new duty rows, "Player evaluation, offence / defence", effective rating, red when
  uncovered, "covered by the OC at 75 %" when nobody holds it. Coverage summary line ("Defensive evaluation 9.8: weak").
- **Friday stop / Team → Practice and training:** a **Practice grades** table: player, grade with meter, trend (last
  4 weeks), the coach's one-line note. Sort, filter by group.
- **Player page → Reports** (09 6a): position coach and coordinator reports as today; the confidence meter's Why? names
  the readers and their ratings ("OL coach: Technique 14, OL 20 (−1.0 band); evaluation: QC coach Reyes 11.2 (stretched)").
- **Suggestions:** "Move defensive evaluation to Reyes: the DC is stretched (his reads are at 70 %)".

## AI teams
Same duty and rules. AI staff layout gives evaluation to a QC or position coach when the coordinator is above capacity
(delegation never leaves a coordinator stretched for a duty that has an idle holder). AI decisions read their own shown
grades and bands, so a poorly staffed AI team misjudges its own players too.

## Interactions
- **04 A4 / 00 §7:** one new duty per side; the duty table and staff chart gain two rows.
- **progression.md §5d:** the reported grade is the fogged view of the true grade; #31 sets the true grade's own noise.
- **#22:** participation decides how many reads a week gives.
- **#25:** exactness timing uses these band speeds.
- **05 L3:** loafing detection.
- **#13 staff loop / #24 wording:** QC coaches gain a role; numbers for your own staff's effective ratings.

## Soak checks
- Average own-player band width by week, for teams with strong vs weak evaluation (clear gap, both narrowing).
- Mean absolute error of shown practice grades vs truth by evaluation rating.
- Coordinators' average load before and after (no team chronically overloaded because of this duty; AI moves it).

## Build notes
- **staff.json:** `practiceReports` → reader weights (0.4 / 0.4 / 0.2), slider narrowing (−1.0 at 20, from 10), the
  uncovered 75 % rule; duty `evaluation_offence`, `evaluation_defence` with load 2 in the duties data.
- **scouting.cpp:** own-player context blends position coach + duty holder + head coach; per-area skills after stretch.
- **health.cpp `season_band`:** shrink × accuracy factor × film-duty factor (keeps the Evaluator trait and film facility).
- **Practice grade:** store true and shown grade per player per week.

## Questions for Rob
1. Make it a **duty, "Player evaluation, offence / defence", load 2 each, shareable**? _Recommend yes; load 2 makes a
   play-calling coordinator choose between it and something else, which is the point._
2. **Default holder the coordinator**, uncovered → the game-plan holder at 75 %? _Recommend yes (keeps F12 by default)._
3. **Coaches only**, not scouts? _Recommend yes._
4. Reader weights **position coach 0.4 · duty holder 0.4 · head coach 0.2** (today's code uses the coordinator 0.7 and
   head coach 0.3, with no position coach)? _Recommend yes, to match F12._
5. Read 04 A4's "fixed small amount" as **up to −1 band point from a strong group slider**, with sliders never scaling
   the Scouting ratings? _Recommend yes._
6. The Friday grade is **shown with error** (sd 1–7 by accuracy) while development uses the true grade? _Recommend yes._
7. **Consistency:** one effective-rating chain for staff duties: **group slider → workload stretch → mood (#13) →
   scheme factor (#3; play-calling and game plan only, per coach) → average across sharers**; evaluation readers
   (#28) skip the slider and scheme steps. _Recommend: yes; #3 and #28 text updated to this order._
8. **Consistency:** #24 first showed the practice grade with no meter; this proposal shows it with reading error and
   a meter. #24's table now gives it the meter, and #25 §4 needs a practice-grade column of fixed cut-offs (by sd).
   _Recommend: yes._
9. **Consistency:** #25's band-narrowing "coaching" factor (0.7–1.3, "group slider and workload included") now points
   to this proposal's accuracy factor (0.6 + 0.8 × A ÷ 20; sliders only as the fixed narrowing). _Recommend: yes; one
   formula, owned here._
10. **Consistency:** which practice grade counts for a promise condition (#7) and for the depth chart: the true grade
   (#31) or the grade your staff report (#28, with reading error)? _Recommend: the shown grade: it is what he and you
   both see, and #28 already says the shown grade drives decisions._
