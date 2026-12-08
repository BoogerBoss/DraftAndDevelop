# #135 Defensive keys and run fits — proposal

_Status: **approved 2026-12-02** (Rob: Q1–Q7 yes, Q4 existing ratings), rewritten after the pro research run (Rob asked for a thorough pro pass); body updated to the answers 2026-12-03 (proposal review). Sim (the 3d
session). Research: `reports/Pro defensive keys and run fits.md` (five pro-focused passes: line, linebackers, run
fits by coverage, defensive backs, measured data) on top of `research_notes/Defensive keys and run fits/`. Grades in
the report: measured, coach or film sourced, estimate. **No public source gives key truth rates, reaction times or
safety fill times; those are estimates held to measured outcome targets.** Every number is a placeholder to tune._

## What exists today (rulebook)
- **Run recognition** by one blended timing per job; **run fits by call** (force and alley per coverage; bubbles to
  the alley player); **linebackers read the pull** on gap runs; **the end against a puller** spills or boxes half and
  half; **#98's play-action bite** for backfield readers; **#131's** four play-action line looks.
- **Missing:** what each defender keys; front gap rules; crack-replace; a cutback player; spill or box as a call;
  rush lanes, contain and a spy; a measured bite with sideways and downhill parts.

## What the pro research found (short)
- **Shell barely moves the average run:** in 2024 runs against one-high and two-high shells were equal (4.8 yards a
  carry, −0.04 expected points). **What decides a run is how many defenders win their rep:** none winning averages
  7.2 yards, two 3.2, three 2.1, six 0.5; edges win about 30 % of run reps, so being blocked is the normal case.
- **Play-action bite is measured and doesn't fade:** off-ball linebackers move about 2.3 yards sideways and 1 yard
  downhill in half a second on outside-zone fakes; the middle linebacker wastes about 7.5 yards of movement per
  play-action pass; the fastest run-flowers bite most. **Sideways and downhill bite are separate:** some linebackers
  rarely bite downhill but are pulled sideways.
- **Linebackers diagnose a lot before the snap** (a back at 5 yards means a dive; a guard's hand placement means a
  pull), then read one key: an uncovered guard in odd fronts, the triangle in even fronts, the near back for a
  simpler read.
- **Safety depth is the run defence's clock:** two-high safeties average 12.0 yards (10.3–13.4 by team); a two-high
  run fit is six box fitters plus a late seventh arriving from depth; the post safety fits last; the rotated safety is
  the most exposed to play-action; corners are the force in Cover 2, cloud and the half side of Cover 6, pass-first
  in Cover 3, quarters and man.
- **Fronts:** one-gap (penetrate), gap-and-a-half, two-gap (occupy so linebackers run free); base to sub fronts costs
  about 0.5–0.9 yards a carry.
- **Tackling:** about 13 % of tackle opportunities missed; 4.5–6.9 yards after a miss.
- **Pass rush:** pressure on 10.3 % of rushes at 2.9 s on average; get-off leaders 0.73–0.76 s; the tackle-end twist on
  13 % of plays; first moves and help rates charted.

## The design
1. **Front parameters** (Q1): each front sets a **gap rule** (one, gap-and-a-half, two), a **get-off mode** (attack:
   the ball; read: the man), and **alignment width** (a wide-9 gets pressure, gives up an off-tackle seam). Two-gap
   fronts keep linemen from climbing to the linebackers more often (estimate). Set **per defender per call**, since
   odd-front ends two-gap on some calls and one-gap on others (the report's Q2).
2. **One key per defender, a read window, and a pre-snap prior** (Q2): the key table by role (linemen the ball or the
   man; inside linebackers the uncovered guard in odd fronts, the triangle in even fronts, the near back as a simpler
   read; the apex or conflict defender run-first or pass-first by call, deciding inside the RPO throw window; the
   quarters safety #2; the Cover 2 safety #1 with three shuffle steps; the rotated safety #2 or the tight end; the post
   safety commits only after the handoff; corners #1; the spy the QB). His read window comes from his play
   recognition (about ±30 %); his **pre-snap read** (#130's identifiers and tells: the back's depth, stances, splits)
   biases the first picture before the window opens.
3. **False keys and the bite** (Q3): each run, play-action and RPO concept is tagged with the keys it fakes (estimated
   truth: the line's run or pass about 90 %, its direction 80–85 %, the back's first step 70–75 %, #2's block about 80 %;
   being left unblocked is treated as a false key). A false picture makes him bite: **sideways and downhill as two
   parts**, the baseline the measured 2.3 and 1.0 yards in half a second on outside zone, less on other concepts;
   recovery (stopping and turning) is the real cost, tuned so the middle linebacker's wasted path averages about 7.5
   yards. The bite never fades within a game. #131's play-action looks bite through the keys.
4. **Who bites, and how much** (Q4, Rob: existing ratings and tendencies; settled 2026-12-03 with #98): two parts
   measured separately. **Sideways bite** from scheme discipline. **Downhill bite** from the **aggression tendency as
   #98 uses it: when he commits** (an early committer is the one a false key pulls downhill). **Play recognition** sets
   how far he goes before he stops and recovers. No new ratings. Faster run-flow means more bite.
5. **Run-fit roles by front, coverage and call** (Q5): force, alley or second fitter, cutback, as the report's table
   (two-high: six box fitters plus a late safety, arriving earlier the shallower he plays; Cover 2: the corner forces
   and doesn't fold; one-high sky, buzz and cloud; man-free with man-to-run on a blocking tight end; zero with no
   backstop). Plus:
   - **spill or box as a call** (spill helps against gap and pull runs, slightly worse against wide zone), and a spill
     needs a defined force outside it;
   - **crack-replace:** a crack gives the force to the defender covering the cracker; a man defender trailing his
     receiver inside is taken out with him;
   - **a safety fit style** per coordinator: under control (slower, fewer play-action busts) or trigger (faster, more
     busts);
   - **the safety's key type per coverage call** (#2, the tackle or end man, the guard), so quarters variants differ in
     their RPO and play-action weakness (the report's Q1).
6. **Rush lanes, contain and a spy** (Q6): each rusher has a lane; edges contain; stunts are the only planned swap,
   drawn from charted rates by coordinator style; **contain** tightens against a mobile QB (less pressure, fewer
   scrambles); a **spy** is a called role that mirrors the QB and triggers when he crosses the line or breaks contain.
7. **Unblocked means squeeze** (as before): an unblocked lineman squeezes and looks inside; the line letting him go
   reads draw or screen and he retraces.
8. **Outcomes come from the play, checked against the measured curves** (Q7): at the handoff each fitter has won,
   been blocked or is out of position (rare, about 2–5 % of reps, estimate); runs and the explosive tail come from few
   wins plus open-field misses (space and angle first, then the tackling rating). **No outcome is forced:** the
   measured curves are checks.

## Calibration targets (checks, not rules)
Fit wins to yards (0 → 7.2 … 6 → 0.5); edge run-stop wins about 30 %; missed tackles about 13 % (4.5–6.9 yards after);
one-high and two-high runs equal within ±0.01 expected points; light boxes about 55–58 % of snaps, 8+ boxes about
22 % of carries; early-down light-box runs stopped at or behind the line 13–16 %; base to sub fronts +0.5–0.9 yards a
carry; two-high about 42 % of dropbacks and blitzed about 10 %; play-action about +0.085 expected points a play;
RPOs 8–10 % of plays, about 75 % handed off; pressure 10.3 % a rush at 2.9 s.

_Superseded by #141 and #143 (2026-12-03) where they overlap: the play-action edge (+0.085 here) is now #143's
adjusted band, the box-count shares and yards per extra box defender are #141's bands and #143's adjusted effect, and
RPO and blitz rates are #141's; see 143-situation-adjusted-effects.md and the soak register's League calibration card.
How often teams call them by situation is #147 (147-ai-calling-from-data.md). The two-high share here (about 42 % of
dropbacks) still differs from #130's figure; one figure and unit is not yet picked._

## Interactions
Rulebook run recognition, run fits (§17), the pull read · #98 play-action bite · #129 option routes · #130 pre-snap
identifiers · #131 play-action looks · #134 cut blocks · #112 coverage actions · #97 play calling · #36 scouting ·
coordinator dials · the tackling model.

## Not in scope
Option offence (suggested below); new coverages.

## Questions for Rob
- **Q1.** Front parameters (gap rule, get-off mode, width), set per defender per call? _Recommend yes._
- **Q2.** One key per defender by role, a read window by play recognition, and a pre-snap read biasing the first
  picture (#130)? _Recommend yes._
- **Q3.** False keys tagged per concept; bite in sideways and downhill parts from the measured baseline, recovery as
  the cost, never fading? _Recommend yes._
- **Q4.** _(Settled 2026-12-03: aggression is the tendency, when he commits, as #98.)_ Who bites: existing ratings (scheme discipline sideways, aggression downhill, play recognition shortening
  both) or two new ratings (sideways and downhill discipline)? _Recommend existing ratings._
- **Q5.** Run-fit roles by front, coverage and call, with spill or box as a call, crack-replace, a safety fit style and
  the safety's key per coverage call? _Recommend yes._
- **Q6.** Rush lanes, stunts by coordinator style, contain against mobile QBs, and a spy role? _Recommend yes._
- **Q7.** Outcomes from the play, the measured curves as checks only? _Recommend yes._

## Backlog suggestions
- **Option offence:** dive, QB and pitch assignments; the edge's read-option calls (squeeze, slow-play, force a safety
  onto the QB, make the give); scrape exchange.
- **Coverage checks as data** (named checks against trips, crossers and stacks), with #112.
- **Tracking-data mining** if real tracking data becomes available: safety trigger time and depth at the handoff
  against explosive runs.

## Rob's answers (2026-12-02)
- **Q1–Q7** yes as recommended (Q4: existing ratings). Backlog added from it: #138 play library and plays as data,
  #139 defensive call sheets as data, #140 option offence, #141 calibrating estimates from public tracking data.
