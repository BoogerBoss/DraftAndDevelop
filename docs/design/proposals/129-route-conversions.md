# #129 Option routes by coverage technique — proposal

_Status: **approved 2026-12-02** (all questions), rewritten the same day (Rob: **a route only converts when the play design draws it
as an option route**; nothing converts on its own); body updated to the answers 2026-12-03 (proposal review). Sim (the 3d session). Research: `reports/Route conversions by
coverage technique.md` (notes in `research_notes/Route conversions by coverage technique/`). **Every rate here is an
estimate held to measured envelopes: needs testing** (the #20 test tiers, #116's paired test). No league trademarks._

## What exists today (rulebook §14, built)
- **Automatic adjustments on ordinary routes:** each receiver reads man or zone (by **coverage recognition**);
  curls, hitches and drags settle in zone windows; digs sit against two-high; seams bend or split by the safeties;
  corners flatten or push by one-high / two-high; routes stretch to the sticks on 3rd and 4th down. They run on every
  play today, drawn or not. **This changes** (Rob, Q5): settling in zone windows and stretching to the sticks stay as
  technique on every route; the seam, corner and dig adjustments become drawn option routes (the table below) and no
  longer fire on ordinary routes.
- **One drawn option route:** the Y-option (break away from a man defender's leverage, sit against zone).
- **The hot throw** against a blitzer; the QB's approved ratings for reading (#89): **pre-snap**, **coverage
  recognition** (what he sees after the snap: man or zone, the shell, who's where), **progressions** (how well he works
  through his reads), **anticipation** (throwing before the break). The sim's internal "decisions" is not a rating:
  the bridge builds it as the average of progressions, anticipation, coverage recognition and pre-snap.
- **#89 (approved): chemistry moves coverage recognition** (a QB and catcher reading it the same way).
- **Chemistry (00 §12):** pairs' time together; QB–WR duos.
- **Missing:** option routes that read the corner's technique (press, off, bail, squat or cloud, trail, cushion,
  leverage); the QB and receiver disagreeing; a play saying which branches a route has.

## The rule (Rob 2026-12-02)
**Every option is drawn in the play.** A route converts only if the play design marks it as an option route and
lists its branches and what triggers each one ("Hitch, fade vs press or cloud"). Ordinary routes run as drawn. You
always know, from the play art, which routes can change and how. There's no system-wide freedom setting.

## The design
1. **Option route types** (Q1): the play designer picks one per option route, and the play art shows the branches.
   Each branch fires **only when its trigger is seen** at the read step (situational, never absolute; and the read
   can be wrong, below):

   | Option route type | Trigger seen | Branch |
   |---|---|---|
   | **Hitch / fade** (also stop or quick out) | off corner, cushion ≥ 4 yd | hitch as drawn |
   | | press, or squat / cloud corner | fade or comeback, **set per play** (Q4) |
   | **Choice** | cushion ≤ 3 yd, defender outside | skinny post |
   | | ≤ 3 yd, inside technique, or even with him | go |
   | | 3–5 yd | speed out at 10–12 |
   | | ≥ 5 yd | out, or comeback at ~15 |
   | | blitz (step 1–3) | slant against off, fade against press |
   | **Short option** (slot, tight end, back; today's Y-option) | zone | sit in the void |
   | | man, inside / outside leverage | out / in (in-and-sit if walled) |
   | **Go / hook** | cushion not broken by 8–10, defender high | hook |
   | | one-high, no separation by ~15 | comeback |
   | **Seam read** | safety rotates away / stays middle / rotates to him | seam / hook at 15–18 / across his face |
   | **Corner read** (Q5, from today's automatic corner adjustment) | two-high / one-high / man or zero | **flatten** (to about 16 yd, caught 15–18 under the half safety) / **push** (to about 24 yd, past the curl-flat) / as drawn: the built adjustment (rulebook §14) |
   | **Dig read** (Q5, from today's automatic dig adjustment) | two-high zone | sit in the window (17 yd across, nobody within 4 yd) |
   | | one-high or man | run as drawn (the built adjustment, rulebook §14) |
   | **Hot** | blitzer in his area, steps 1–3 | replace the blitzer, break inside the next defender |

   Against trail, press-bail and squat corners the research has no written rules; the estimates are folded in:
   press-bail reads as the cushion it shows by step 5; trail with help over the top reads as "not broken" (hook or
   comeback); squat reads as hard (the fade side). Depths are coaching values scaled about +1–2 yd for the pro game.
   Timing in the receiver's own steps: known by step 5, break on step 7 (blitz on step 1 or 3).
2. **Two reads of the same defender** (Q2):
   - the receiver by his **coverage recognition** (built; no new rating);
   - the QB by his **coverage recognition** too (#89: his post-snap read; play recognition no longer does a QB job);
   - both helped by their **pair chemistry**, as #89 already approved (a new pair misreads more, a veteran pair
     rarely);
   - both hurt by **disguise**: when the key defender's technique or the shell changes between the snap and the read
     (+5–10 points of misread), **less for a reader with high pre-snap and coverage recognition** (Rob 2026-12-02:
     a sharp QB or receiver sees through it; the penalty scales down toward none at the top of both);
   - a wrong read picks the next most likely branch, never a random one.
3. **How the QB commits** (Q3, **approved**): **Anticipate** (throws on the break to the branch he read; if they
   disagree the ball goes to an empty spot, incomplete or intercepted, with a **progressions**-rated chance to re-aim
   before release), **Confirm** (waits to see the receiver's choice: no misread, a smaller window), **Progress** (no
   read by his 3rd drop step, moves on). Which one he uses: his anticipation (Anticipate) and progressions (Progress), and the play's own
   marking (a play can say "confirm vs man").
4. **A trust bar:** the QB won't throw an option route to a receiver whose coverage recognition × chemistry with him
   is below a bar (a rookie's option route reads as a locked route until he earns it); your play-calling sees it as
   "not trusted yet".
5. **Starting rates, all to test** (Q6):
   - how often a play has a live option route comes from **your playbook**, not a system setting;
   - disagreement per live option: about 6 % (veteran pair 2–3 %, first-year pair 12–15 %);
   - an Anticipate disagreement intercepted about 15 % of the time;
   - **envelopes:** the league's route mix after options within ±2 points of the measured mix; disagreement
     interceptions about 5–15 % of all interceptions (0.1–0.35 % of attempts); a disguised cloud or trap corner
     raises out-branch interceptions.
6. **Defence needs nothing new:** trap and cloud corners, pattern-match and post-snap rotation (#112, the man and zone
   reports) feed the disguise penalty and the existing break-on-the-ball rules.
7. **What you see** (Q7): the play art shows each option route's branches; replays and the commentary name the branch
   taken ("converted to the fade vs press") and a miscommunication; scouting notes read "reads coverage well" or "on
   a different page with his QB" (#36, fogged); the pair's chemistry on the depth chart.

## Scenario tests
A hitch / fade against an off corner runs the hitch; against press, the fade, completing at go-route rates; a choice
against an inside-leveraged corner runs the out; a trap corner against a speed-out branch raises interceptions; a
first-year pair misreads more than a veteran pair on the same play; a plain hitch (not drawn as an option) never
converts.

## Interactions
Rulebook §14 conversions and the read engine · #98 option routes and sight adjustments · #112 coverage actions · the
man coverage and zone reports · 00 §12 chemistry · play design and the playbook (#97) · #110 commentary · #36 scouting
· #116 paired test · #130 pre-snap reads review.

## Not in scope
New defensive behaviour; play-calling (#97); scheme-wide receiver freedom (dropped by Rob).

## Questions for Rob
- **Q1.** The option route types as listed, each branch firing only when its trigger is seen? _Recommend yes._
- **Q2.** The two reads, both by **coverage recognition** (receiver's and QB's), both helped by chemistry (as #89)
  and hurt by disguise? _Recommend yes._
- **Q3.** _Approved (Rob 2026-12-02)._
- **Q4.** On a hitch / fade, the play sets the hard-corner branch (fade by default, comeback as the alternative)?
  _Recommend yes._
- **Q5.** The automatic adjustments built today on ordinary routes (seam bend or split, corner flatten or push, dig
  sit against two-high, drag and curl settling, stretching to the sticks): **keep** them as technique (how a route
  is run against zone), or **move** the ones that change the route (seam, corner, dig) into drawn option routes too?
  _Recommend: keep settling and the sticks as technique; move seam, corner and dig into drawn options, so the rule
  "every option is drawn" holds._
- **Q6.** The starting rates as estimates held to the envelopes, set by testing? _Recommend yes._
- **Q7.** Shown in play art, replays, commentary and scouting notes? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q3** yes.
- **Q4 (old):** no scheme-wide freedom; **options only when drawn in the play design, always** (rewritten to it).
- **Q2** yes; disguise is seen through by high pre-snap and coverage recognition.
- **Q4:** play-specific (each play sets the hard-corner branch).
- **Q5** yes: settling and the sticks stay technique; seam, corner and dig adjustments become drawn option routes.
- **Q6, Q7** yes.
- **Q1** yes. The receiver reads every trigger with his coverage recognition (the QB the same with his); what's
  really there (cushion, leverage, technique, getting on top) comes from the play's movement.
