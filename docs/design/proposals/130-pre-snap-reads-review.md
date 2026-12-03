# #130 Pre-snap reads review — proposal

_Status: **approved 2026-12-02** (Rob: Q2–Q6 and Q8–Q12 yes; the off-target pieces and motion-rate targets left for now); body updated to the answers 2026-12-03 (proposal review). A review (Rob: "make sure we didn't miss anything"). Two passes: a research
catalogue of everything before the snap in pro football (`research_notes/Pre-snap reads catalogue/catalogue.md`, 31
sources), and an inventory of what we've built and approved (rulebook, 00, #47, #48, #89, #97, #98, #110, #112). Sim
work for the 3d session. Every number is a placeholder to tune._

## Where we stand
- **Built:** the QB's shell read and disguise spotting, the press alert, the read side, the run check (box count),
  3rd-down looks; the centre's count, Mike ID and slide (errors by pre-snap); the hot count and the pre-snap hot; sight
  routes vs a blitzing key; a short slot motion (tells the QB man or zone); personnel groupings and defensive package
  matching; tempo; shown shells, mugs, press-bail, timed blitzes, stunts and exchanges; the Mike's and safeties' calls
  (misalignments below 75); the human picking his eyes or his defender; false starts; onside and fake roll-ups.
- **Approved, not built:** audibles and checks at the line (#98), the zero-check alert, jet / orbit / shift motion and
  defenders adjusting (#47), motion rules lock / bump / spin and the named coverage rules (#112), simulated pressures
  and disguised blitzes, hard counts, the line's play-action sell, players noticing tells, belief tallies (#98),
  in-game tendency reading (#97), a real play clock (#98 Q4), punt safe / block and real fakes (#48), coverage tags.
- **Built but off target** (rulebook §20): the pre-snap hot thrown on about 20 % of the snaps the QB expected it
  (target 50–70 %); Cover 0 lets a rusher come free 83 % of the time (target 35–55 %); the QB's pre-snap rating moves
  results by about nothing (with the 3d session's finding that coverage recognition, anticipation and progressions
  barely matter either).
- **Stale text:** the rulebook's §20 still lists motion, the run-to-pass check and the press alert as not built; one
  line says disguise quality is fixed at average while §28 derives it from the game plan.

## What the research says pro football does (the numbers)
- **Motion or a shift on about 62–64 % of plays** (2024–25; 38 % in 2015), more early in games (72 % of 1st-quarter
  plays), over 75 % of screens; **motion at the snap about 22 %** of plays; completions 64.9 % with motion vs 59.7 %
  without; the median time from motion to snap 1.7 s, and QBs whose snap timing varies less face more havoc.
- **Defences disguise about 30 % of snaps;** two-high shells on 63 % of passes (2024); blitz about a third of dropbacks.
- **On motion plays defences play zone about 75 %;** corners follow the motion man in man, safeties switch.
- **No-huddle about 10–12 %** of plays; false starts about 654 a season league-wide.
- **Coach-to-player radio** to one player a side, cut at 15 s on the play clock.
- **No public rate** for audibles, protection checks or check-with-me plays (estimates only).

_Superseded by #141 and #143 (2026-12-03): the motion, blitz and play-action rates above are replaced by #141's
measured bands and #143's adjusted effects (see 143-situation-adjusted-effects.md and the soak register's League
calibration card); how they vary by team and situation is #147 (147-ai-calling-from-data.md)._

## The review: what's missing entirely (not built, not designed)
| # | Gap | Who | What it would change |
|---|---|---|---|
| G1 | **Motion volume and motion at the snap:** our motion is a short slot motion on half of 10/11 dropbacks; pro football motions on about 62 % of plays and 22 % at the snap | offence | #47's motion types exist on paper; this sets the rate targets by scheme and adds motion **at the snap** (a defender caught moving) |
| G2 | **Defensive checks against formation:** trips checks, checks against heavy personnel, unbalanced lines, and **blitz check-outs against empty** | Mike, safeties | the call changes when the offence shows trips or empty; a missed check is a bust (the Mike's and safeties' pre-snap) |
| G3 | **Two-play calls ("kill" calls):** the play comes in with two plays, the QB picks one by the look (run vs pass by the box, or side by leverage) | QB | a cleaner version of today's run check, by the play design |
| G4 | **Free plays:** a defender jumps offside, the QB knows the play is free and throws deep | QB | uses the hard count (#98) and the offside the sim already calls |
| G5 | **The radio cutoff and a play delivered late:** the play comes in by radio until 15 s; a slow call (a long sideline debate, a new caller) means a rushed line, no check time, or a timeout | play caller, QB | ties to #98's play clock and the delay-of-game foul (data only today) |
| G6 | **Timeouts to escape a bad look:** a coach (or a veteran QB) burns a timeout when the defence shows the perfect counter or the play clock is about to run out | head coach, QB | a real use of timeouts, rated by game management and pre-snap |
| G7 | **The defence reading the snap count:** using motion as a timing cue (motion at a fixed time before the snap) to time blitzes and jumps; a QB who varies his timing beats it | blitzers, DL | the research's havoc finding; makes the QB's cadence matter |
| G8 | **A concrete tells list:** OL stance and weight (run vs pass), back depth and offset, receiver splits (where the route goes), the QB's eyes; safety depth and tilt, linebacker creep, corner eyes | everyone | gives #98's "players noticing tells" something specific to notice, and scouting notes their content |
| G9 | **Pre-snap penalties beyond the false start:** illegal formation, motion and shift, delay of game, encroachment, neutral-zone infraction, illegal substitution | either side | in the rules data, not in the sim |
| G10 | **Onside rules by league setting:** the newer pro rule (the trailing team declares an onside kick; no surprise onsides) as a rules option | special teams | rules data (#18's rule changes can vote it in) |

## The design
1. **On hold** (Q1, Rob 2026-12-02: left for now): the off-target built pieces (the pre-snap hot rate, the Cover 0
   free-rusher rate, the QB's pre-snap rating) depend on what the playbooks carry, so there is no tuning until the
   playbooks have more plays (motion, Cover 0, blitz protection; #138). Then they are checked again before any fix.
2. **Clean the rulebook's stale text** (Q2): §20's not-built list and the disguise-quality line.
3. **Keep the approved items in their order** (Q3): #112's motion rules and named coverage rules, #47's motion, #98's
   audibles, alerts, hard counts, simulated pressures and tells, #97's tendency reading, the play clock, #48's punt
   modes.
4. **Add the gaps** (Q4–Q6):
   - into existing approved items where they fit: G1 → more motion plays in the playbook (#47's motion types, #138's plays; motion at the snap as a play tag, design
     6), not a rate dial; G2 →
     #112 (formation checks and empty check-outs, as named coverage rules); G4 and G7 → #98 (with the hard count); G8 →
     #98 point 5 (the tells list); G5 and G6 → #98 Q4's play clock; G9 → the rules (built to the rules data);
   - **two new pieces:** G3 two-play calls (a play-design feature: a play can carry a second play and its trigger),
     and G10 onside rules as a league option (#18).
5. **Targets to test** (Q7): disguise about 30 % of snaps; false starts about 2 a game league-wide; delay of game
   and illegal formation rare; every pre-snap rating (QB pre-snap, the centre's, the Mike's, the safeties') showing a
   clear effect in the paired test. **On hold** (Rob: left for now, with Q1): the motion rates, the pre-snap hot rate
   and the Cover 0 free-rusher rate wait for fuller playbooks. When they return, the motion band is #141's (50–62 % by
   era, in the soak register's League calibration card), not this file's old 55–65 %.

6. **From the research pass** (Rob 2026-12-02; `reports/Pre snap triggers and motion.md`), Q8–Q12:
   - **Identifiers with honesty rates** (Q8): one table of what each side reads, each with how often it tells the
     truth. Only the safety shell is measured (honest about 70 %: about 30 % disguise and rotation); the rest are
     estimates scaled by the other side's disguise or discipline. Offensive tells are rare but strong when real
     (one tackle's hand position matched pass 90 % and run 78 %); receiver splits **rule out route families**, they
     never name one route. Every tell and disguise is a tendency the other side can scout.
   - **A read order and confidence** (Q9): shell, man or zone, the box, pressure, leverage, mismatch. A read below
     about 0.6 confidence only shades the play, 0.6–0.8 picks the side or concept, above 0.8 changes the call
     (checks, protection, the hot). Read by pre-snap and coverage recognition (#89), against the defence's disguise.
   - **Motion as a playbook tag** (Q10, G1 as Rob said): a play carries an optional motion or shift tag: the type
     (jet, orbit, across, return, fly, shift, trade, stack, into or out of the backfield), who moves, and whether the
     ball is snapped **after he sets or while he's moving**. The fix for low motion is **more plays drawn with motion**
     (#47's types, data/plays), at scheme rates: wide-zone and play-action about 70–85 %, West Coast and
     Erhardt-Perkins about 55–65 %, spread about 50–60 %, tempo and Air Raid about 40–50 % (estimates; _superseded by
     #141's league band and #147's team spread, motion 33–66 % 10th–90th percentile (2026-12-03)_); more on
     screens and play-action, less in the two-minute drill and no-huddle. The gain comes from **motion at the
     snap**; motion that sets is worth almost nothing, and the value isn't a flat bonus: it comes from the defence's
     answers (#143 confirms: no flat edge league-wide, value only against poor pre-snap discipline). Cover 0 is checked the same way (how many Cover 0 calls and blitz-protection plays the call sheets
     carry) before any tuning.
   - **The defence's answers to motion** (Q11, into #112): lock (follows: shows man), switch or bump (disguises man,
     costs communication, beaten by return motion), slide, spin (safety rotation), fake lock, check. The QB's man or
     zone read from motion: right about 87 % (est); a defender travelling means man about 80 %, none means zone about
     90 %, moved by the defence's disguise. A QB who snaps at the same point after motion every time gives the
     defence a timing cue (G7: blitzers and linemen time the snap).
   - **Formation checks** (Q12, G2 into #112): a check table by formation class (trips, 3×1 and 2×2, empty, heavy,
     unbalanced, bunch and stack), each defence with a strength rule and a menu size; using one check on more than
     about 80 % of a formation's snaps gives the offence's scouts an **exploit** tag ("they always play the same check
     against unbalanced").
   - **The measure for motion** (part of Q7, on hold): "any shift or motion" is the headline (62–64 % league-wide);
     motion only is about 0.86 of it (about 53 %), motion at the snap about 0.39 (about 22 %). _The rate itself is
     superseded by #141's 50–62 % band by era._

## Who builds it
The 3d session, after the QB mental ratings investigation, and folded into each item's own build (#112, #47, #98,
#97); the rules pieces with the rules data.

## Interactions
#47 situational football and motion · #48 special teams · #89 ratings (pre-snap, coverage recognition) · #92 and #116
rating effects · #97 play calling · #98 player intelligence · #110 commentary · #112 coverage actions · #129 option
routes · #18 rule changes · rulebook §§14, 17, 20, 22, 28, 35.

## Not in scope
Post-snap reads (#98, #112, #129); play-calling logic (#97).

## Questions for Rob
- **Q1.** Fix the off-target built pieces first (pre-snap hot, Cover 0, the QB pre-snap rating), with the QB mental
  ratings investigation? _Recommend yes._
- **Q2.** Clean the rulebook's stale pre-snap text? _Recommend yes (the 3d session's file)._
- **Q3.** Keep the approved items in their order? _Recommend yes._
- **Q4.** Fold G1, G2, G4, G5–G9 into the approved items they belong to (#47, #112, #98, the rules)? _Recommend yes._
- **Q5.** G3 two-play calls as a play-design feature? _Recommend yes._
- **Q6.** G10 the declared-onside rule as a league rules option? _Recommend yes; small._
- **Q7.** The targets as listed, checked by the paired test and the tuning card? _Recommend yes._
- **Q8.** Identifiers with honesty rates (the shell measured at about 70 %, the rest estimates scaled by disguise and
  discipline), splits ruling out route families, every tell scoutable? _Recommend yes._
- **Q9.** The read order and confidence bands (shade under 0.6, pick 0.6–0.8, change the call over 0.8)? _Recommend
  yes._
- **Q10.** Motion as a playbook tag, more plays drawn with motion at scheme rates, value from motion at the snap?
  _Recommend yes._
- **Q11.** The defence's motion answers (lock, switch or bump, slide, spin, fake lock, check) and the snap-timing cue,
  in #112? _Recommend yes._
- **Q12.** Formation checks by class with a strength rule and menu size, and an exploit tag for one-check defences?
  _Recommend yes._

## Rob's answers (2026-12-02)
- **G1 is a playbook volume issue:** we have very few plays that use motion, so motion is naturally rare; the fix is
  more motion plays in the playbook (with #47's motion types), not a rate dial. **Cover 0 is probably the same**
  (to check: how many Cover 0 calls and blitz-protection plays the call sheets carry).
- **Q2–Q6** yes.
- **Before going further:** a thorough research pass on pre-snap triggers, identifiers and motion: done
  (`reports/Pre snap triggers and motion.md`); its findings are design 6 and Q8–Q12.
- **Q8–Q12** yes.
- **Q1 and the motion-rate part of Q7: left for now** (Rob 2026-12-02). The off-target pieces (the pre-snap hot rate,
  Cover 0's free rusher, the QB pre-snap rating) and the motion rates depend on what the play calls and playbooks
  carry, so they wait until the playbooks have more plays (motion, Cover 0, blitz protection); no tuning until then.
  The other Q7 targets (disguise about 30 %, pre-snap ratings showing an effect) stand as checks.
