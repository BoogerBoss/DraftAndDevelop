# #28 Practice reports as a duty — proposal (approved)

_Status: approved by Rob 2026-11-19 after review in chat (one reader: the duty holder; the report itself designed;
group-slider narrowing dropped; uncovered → the practice runner). Group 2 of the implementation order. Folded into
00 §7–8, 02 F12, 04 A4 and 09 6a. Every number is a placeholder to tune._

## What existed
- **02 F12:** own players get practice reports, "same format as prospect reports", written by the coordinator and the
  position coach, the head coach influencing accuracy. 09 6a's Reports tab listed "position coach · coordinator".
- **04 A4:** group sliders narrowed practice-report bands "by a fixed small amount"; cutting game film feeds reports.
- **Code** (scouting.cpp, staff.json, health.json): the coordinator's judging skills blended with the head coach's at
  30 %; position coaches unused; seasonal bands shrink at a fixed weekly rate (0.07) × Evaluator × film facility.
- What a practice report says, and when, was designed nowhere.

## Principles
1. **Reading your own players is real work:** a duty with load, so a stretched coach reads worse and a good
   quality-control coach is worth hiring.
2. **One reader per side:** the duty holder writes every practice report on that side (Rob 2026-11-19).
3. **Judging is the Scouting ratings**, never teaching; group sliders don't touch it.
4. **Truth drives growth; reports drive decisions.**
5. **No chores:** a weekly note only when something is new; a full evaluation at three checkpoints.

## 1. The duty
| Duty | Load | Shared? | Rating used |
|---|---|---|---|
| **Practice reports, offence / defence** | 2 each | Yes (up to 3) | Scouting (the five), by area |

- **Any coach** can hold it (head coach, coordinators, position coaches, QC coaches); **not scouts**.
- **Default holder:** the side's coordinator.
- **Uncovered:** the coach running that side's practice (#22) covers it at ~75 %, no extra load.
- Special-teams players are read within the Special teams duty.
- **Effective rating chain** (consistency, agreed): workload stretch → mood (#13) → average across sharers (readers
  skip the group-slider and scheme steps).

## 2. Accuracy
**A** = the duty holder's effective Scouting rating for the area (1–20): athleticism → physical ratings; technique →
technical ratings and proficiency; mental → mental ratings, tendencies, hidden-trait notes; potential → potential band
and growth notes; character → personality, mood, loafing (05 L3).

| Output | Formula (placeholders) |
|---|---|
| **Weekly band narrowing** (own players' current ratings; #25 §2) | 0.2 (Rob 2026-12-03, #25's value) × **accuracy** (0.6 + 0.8 × A ÷ 20) × **film** (0.9 + 0.2 × the Cutting game film duty ÷ 20) × **Evaluator trait** ×1.5 × exposure (full week 1 · practice only 0.6 · Limited 0.3 · out 0). Every rating at the same rate (Rob 2026-11-20, #25). **One formula for own-player bands, owned here** (#25 uses it) |
| **Centre error** on current ratings while the band is open | sd = 0.5 + 2.5 × (1 − A ÷ 20) |
| **Weekly practice grade shown** | true grade + N(0, sd), sd = 1 + 7 × (1 − A ÷ 20) (A 20 → 1, A 10 → 4.5, A 4 → 6.6), with the 4-block meter (cut-offs in #25 §4) |
| **Loafing spotted** | 0.3 + 0.6 × character A ÷ 20 per loafing week |
| **Growth notes right** | 0.5 + 0.45 × potential A ÷ 20; wrong notes possible |

- **No reps, no reads:** DNP adds nothing; Limited half; classroom sessions add reads on mental ratings and tendencies.
- **Potential** keeps its error floor and band offset (#25 §3b): reading his own players well never pins potential.
- **Worked shapes:** #25's scenarios (calculated with shrink 0.2, offseason programme weeks counting 0.5) are the
  shapes. _Superseded (Rob 2026-12-03, proposal review clash 1): the 2026-11-19 shapes here were worked with 0.3 and
  no offseason weeks (8-year vet exact by week 1–2, March signing exact by week 9)._
- **Group sliders no longer narrow bands** (Rob 2026-11-19): 04 A4's "fixed small amount" is removed.
- **Build note:** today's shrink 0.07 a week is too slow for these shapes; **0.2** is the placeholder (Rob 2026-12-03; was 0.3).

## 3. The practice report (designed 2026-11-19)
| Kind | When | Contents |
|---|---|---|
| **Weekly note** | Every Saturday stop, each player who practised | Practice grade with meter · a one-line note in football terms ("sharp in pass protection, hands were loose") · participation (Full / Limited / DNP) · anything new: a rating the coach saw move (+ / −, "footwork looks quicker"), a development note ("close to a jump", "nearing his ceiling"), effort ("coasting this week"), readiness ("ready for more snaps") |
| **Full evaluation** | End of camp, the bye week, season end; or on request (a small one-off load) | The Profile tab refreshed (09 6a): staff verdict, letter grades (athleticism, technique, mental, potential), 3 strengths and 3 weaknesses, role fit and best position, development outlook, comparison with his position-room rivals |

- **The Saturday stop** shows the weekly notes as a table; only players with something new are flagged ("4 notable
  reports"), so you never read 53 notes a week.
- **Every line** comes from the duty holder's Scouting ratings: a weak reader writes vaguer and sometimes wrong notes.
- **Reports tab** (09 6a): the latest full evaluation on top, the weekly notes under it, so you see how the read
  changed over the season; the draft profile stays as its own sub-view.
- **Decisions read the shown grade:** promises (#7), the depth chart and delegated staff use what your staff report,
  as you and the player see it. Development uses the true grade.

## What you see
- **Staff chart** (09 6b): two duty rows, "Practice reports, offence / defence", effective rating; "covered by the
  practice coach at 75 %" when nobody holds it.
- **Saturday stop / Practice and training:** the practice-grades table (grade, meter, 4-week trend, the note), notable
  reports flagged.
- **Player page → Reports:** full evaluation + weekly notes; the meter's Why? names the reader and his rating ("QC
  coach Reyes, Technique 13.4 (stretched)").
- **Suggestions:** "Move defensive reports to Reyes: the DC is stretched".

## AI teams
Same duty and rules; AI staff layout gives it to a QC or position coach when the coordinator is over capacity; AI
decisions read their own shown grades and bands, so a poorly staffed AI team misjudges its own players too.

## Interactions
04 A4 and 00 §7 (two duty rows; slider narrowing removed) · progression.md §5d (shown grade is the fogged view; #31
sets the true grade's noise) · #22 (participation and classroom reads; the practice runner covers it) · #25 (band
widths, meter cut-offs, potential error floor) · 05 L3 (loafing) · #13 (QC coaches gain a role; mood step) · #7
(promises read the shown grade).

## Soak checks
Own-player band width by week for strong vs weak readers (clear gap, both narrowing); mean error of shown practice
grades by reader rating; no team chronically overloaded by the duty (AI moves it).

## Build notes
staff.json: duty `reports_offence` / `reports_defence` (load 2), uncovered → practice runner at 75 %; drop
`practiceReports.headCoachShare` and the slider narrowing. scouting.cpp: own-player context from the duty holder only,
per-area skills after stretch and mood. health.cpp `season_band`: shrink 0.2 × accuracy × film × Evaluator ×
exposure. Store true and shown practice grade per player per week; weekly notes and full evaluations as report records.

## Questions for Rob (answered 2026-11-19)
1. Duty name "Practice reports, offence / defence", load 2, shareable: **yes.** 2. Uncovered: **the coach running that
side's practice at 75 %.** 3. Coaches only: **yes.** 4. **Only the duty holder reads** (02 F12 changed). 5. Group-slider
narrowing: **dropped.** 6. Shown grade with error, true grade for growth: **yes.** 7. Effective-rating chain: **yes.**
8. Practice grade with the meter: **yes.** 9. One own-player band formula, owned here: **yes.** 10. Promises and the
depth chart read the shown grade: **yes.** Plus: the report design (§3), and potential's error floor and band offset
(#25 §3b).
