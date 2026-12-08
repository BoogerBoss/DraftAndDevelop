# #131 Drops and offensive line sets — proposal

_Status: **approved 2026-12-02** (Rob: Q1–Q5 yes with no bonuses: twists, pressure by drop and play-action's value all come from the play itself); body updated to the answers 2026-12-03 (proposal review). Sim (the 3d session). Research: `research_notes/Drops and line sets/notes.md` (on top
of `reports/NFL pass play timing.md`). Set depths, set shares and pull shares have **no public measurements**; those
numbers are coaching values or estimates, held to measured envelopes. **Every number to test.** Generic names; no
league trademarks._

## What exists today (built)
- **QB drops (rulebook §14):** quick, rhythm and deep drops (3 / 5 / 7-step under centre, the shotgun equivalents),
  sets at about 6 / 7.5 / 9.8 yd, timed to the coaching releases (1.2–1.6 / 1.8–2.5 / 2.6–3.0 s); he brakes into his
  spot; a hitch (a yard up, 0.25 s) before the first read on rhythm and deep drops and between reads; under centre on
  17.5 % of dropbacks and 48 % of play-action; a play fake shortens the drop after it.
- **Protections:** Jet (the half slide plus the back), half slide, Seven and Max; the centre's count and Mike ID;
  stunts (Tex, E-T) and the pass-off.
- **Blockers' ratings (#89 D):** a pass set (pass block footwork, technique, power) and a run set (run block footwork,
  technique, power).
- **Runs with pullers:** power and counter (the pull, kick or log), zone runs.
- **Batted balls at the line** (built today), the ineligible-downfield foul in the rules data (1 yd pro, 3 yd college).
- **Approved, not built:** hard vs soft play-action (#98 Q1c: the line's sell, sell against protection).
- **Missing:** one kind of pass set for every drop (no aggressive, angle or vertical sets); nothing ties the line's
  set to the QB's drop; play-action is one look, and no lineman pulls on a pass; the ineligible-downfield rule isn't
  checked in the sim.

## What the research found (short)
- **Three pass sets,** chosen by the drop and the rusher:
  - **aggressive (jump, quick)**: step flat or forward and strike at the line; quick throws only; wins the speed rush
    and gets hands down (fewer batted passes when cut); gives up a short corner if the rusher survives, fails if the
    ball is late, and splits the line onto two levels (twists beat it);
  - **angle (45)**: the base for rhythm drops; wins power and inside moves, a wider pocket; weaker against twists
    without slide help;
  - **vertical (kick-slide)**: deep drops and wide-9 edges; wins the wide speed rush and stunts; loses inside moves
    and late power.
- **Set to the launch point:** the wider the rusher the deeper the set; the QB's set depth quick 4–6, rhythm 7–8,
  deep 9+ yd; the tackle about 0 / 1.5–2.5 / 2.5–4 yd (estimate).
- **Pressure by drop (measured, 2018–19):** under centre 15 / 30 / 40 / 43 % (0–1 / 3 / 5 / 7 steps), shotgun 21 / 38 /
  46 / 45 %. Five-man protection on 70 %+ of dropbacks, pressured about 40 %.
- **Play-action (measured):** about 25 % of dropbacks (2024–25; a team high 38 %); 86 % of under-centre dropbacks
  are play-action (12.5 % from the gun); worth about +0.05 EPA a play, **only on throws of 8+ air yards**; boots
  about 2 a game for most teams (sack 3.5 %, interception 0.9 %). _Superseded by #141 and #143 (2026-12-03): the
  play-action share and edge targets are now #141's band and #143's adjusted effect (an edge with slightly **more**
  sacks than a straight dropback, not fewer); see 143-situation-adjusted-effects.md and the soak register's League
  calibration card. How often each team calls it by situation is #147 (147-ai-calling-from-data.md)._
- **Play-action line looks:** **hard** (the line fires out 2–3 steps and holds at the line: the biggest linebacker
  pull, weaker against delayed blitzes and twists, the throw about 0.4 s later); **soft** (pass sets, a backfield
  fake only); **boot / naked** (the line zone-steps away, the QB rolls back); **pull** (a guard, a tackle or even the
  centre pulls to block the edge: linebackers key the guards, so a puller pulls them hard; the vacated gap must be
  covered and the puller needs about a second to reach the edge). Pull share isn't public (estimate 15–25 % of
  play-action, more for gap and wide-zone teams).
- **Ineligible downfield:** pro linemen at most 1 yd past the line at the throw (college 3), so pro play-action
  linemen must stop at the line; college linemen can climb, which is why college play-action and RPOs gain more.

## The design
1. **The line's set follows the drop** (Q1): each lineman's set type comes from the drop family, the protection and
   his rusher's alignment: quick → aggressive; rhythm → angle; deep → vertical (a wide-9 or a wide rusher → vertical
   on any drop past quick). Set depth goes to the launch point (the tackle's about 0.35–0.45 of the QB's set depth,
   estimate). Each set has its own strengths and weaknesses in the rush duel (the list above), read through the
   blocker's pass-set ratings. **No twist bonus** (Rob 2026-12-02): when linemen set on different levels the space
   between them is real in the sim, so twists win more through that space by themselves.
2. **Drops stay as built** (Q2), the play's drop matched to its routes' depths (about 5–6, 10–12 and 15+ yd
   breaks). **Pressure isn't a property of the drop** (Rob 2026-12-02): deeper drops go with longer routes and
   longer-developing plays, so the ball is held longer and pressure rises as a result of the whole play's design. The
   measured pressure-by-drop table is an outcome check on whole plays, never a rule.
3. **Play-action has four line looks, drawn in the play** (Q3): **hard**, **soft**, **boot / naked** and **pull**
   (with who pulls: a guard, a tackle or the centre, and his landmark). Each trades linebacker pull (#98's bite)
   against protection:

   | Look | Linebacker pull | Protection | Throw |
   |---|---|---|---|
   | Hard | most | weakest (late blitz and twists) | about 0.4 s later |
   | Soft | least | normal pass sets | normal |
   | Boot / naked | moves the second level away | the QB on the move; the backside end free on a naked | on the run |
   | Pull | strong on the linebackers who key the guards | a lineman on the edge; the vacated gap covered by the centre or tackle; early edge rush and twists beat a slow puller | normal |

   **No play-action bonus** (Rob 2026-12-02): play-action's value comes only from the bite (#98: who's fooled, by how
   much) and the windows it opens. The research's finding (its edge only on throws of 8+ air yards, short
   play-action throws completing a little less) is an **outcome check**, not a rule.
4. **The ineligible-downfield rule in the sim** (Q4): at the throw, any lineman past the rules' limit (1 yd pro, 3 yd
   college, already in the rules data) is the foul. Pro play-action linemen stop at the line (the hard look's fire-out
   is capped by it); a college rules setting lets them climb, and its play-action plays stronger.
5. **The run blocking families** stay as built; play-action reuses their first steps (zone steps for zone-action and
   boots, the pull for gap play-action).

## Targets to test (Q5)
Pressure by drop within a few points of the measured table (an outcome of whole plays); play-action's share of
dropbacks with fuller playbooks (Rob: playbook-dependent, like motion, not tuned until then; the band is #141's, and
#147 for the spread by team and situation); its edge as #143 sets it (from longer completions, slightly more sacks),
showing mostly past 8 air yards (an outcome, no rule); boots'
sack rate low (about 3–4 %); ineligible-downfield fouls rare; every pass-set rating showing an effect in the paired
test.

## Interactions
Rulebook §§10–17 (protection, rush, runs), §14 drops · #89 D pass and run sets · #98 play-action bite and the line's
sell (folds Q1c in) · #120 play-action concepts · #130 pre-snap (protection calls) · the rules data (ineligible
downfield) · #116 paired test · data/plays (play-action looks drawn in the play).

## Not in scope
New protections (per-front protection calls), cut blocks, linebackers reading guards on runs (suggested below).

## Questions for Rob
- **Q1.** The line's set follows the drop (aggressive for quick, angle for rhythm, vertical for deep or wide
  rushers), set to the launch point, each set with its own strengths, a twist bonus when the line splits levels?
  _Recommend yes._
- **Q2.** Drops stay as built, checked against the measured pressure-by-drop table? _Recommend yes._
- **Q3.** Four play-action line looks drawn in the play (hard, soft, boot / naked, pull with who pulls), no bonus,
  value only from the bite? _Recommend yes._
- **Q4.** The ineligible-downfield rule checked in the sim (1 yd pro, 3 yd college)? _Recommend yes._
- **Q5.** The targets, with play-action rates left to fuller playbooks? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1** yes, no twist bonus (the space does it). **Q2** yes: pressure comes from the longer play, not the drop.
  **Q3** yes: four looks drawn in the play, no play-action bonus; the 8+ air-yard edge is an outcome check. **Q4, Q5** yes. The three backlog items
  added (#134–#136).

## Backlog suggestions (added as #134–#136)
- **Cut blocks on quick throws** (rushers' hands down, fewer batted balls; the defender's injury risk).
- **Linebackers reading the guards** on runs and play-action (a pulling guard pulls the linebackers; a real run key).
- **Per-front protection calls** (the slide toward the threat, man when the centre and guards are covered).
