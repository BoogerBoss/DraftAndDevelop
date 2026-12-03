# #139 Defensive playbooks as data — proposal

_Status: **parked 2026-12-03** (Rob: needs visual tuning, not applicable yet); was **approved 2026-12-02** (Rob: Q1–Q3 yes); #141/#143/#147 notes added 2026-12-03 (proposal review). From #130, #135, #138 (Rob: **one playbook per side, no call sheets; about 100
defensive calls per scheme**). Sim (the 3d session) and data, in #138's format. Research:
`research_notes/Playbook size and mix/notes.md`. Every number is a placeholder to tune._

## What exists today
- **The sim's defensive call sheet (rulebook §12, built, in C++):** a fixed base mix over 11 calls (Cover 1 .21, Cover 3
  .18, Cover 4 .11, fire zone .11 …), adjusted by situation (3rd and medium, short yardage, 3rd and long, red zone,
  two-minute), by **coordinator dials** (aggression, man lean, disguise, bracket, odd front, slant) and by the
  offence's personnel; Cover 1 variants (robber, lurk), the robber blitz, brackets; fronts, mugs, stunts and
  disguise as their own rolls.
- **Management's defensive "playbook"** (data/schemes/schemes.json): a few named coverages per defensive scheme
  ("Cover 3 Buzz", "Cover 1 Lurk") and a blitz rate, not linked to the sim's calls.
- **Missing:** a defence's identity as a playbook it calls from; fronts, coverage variants and pressures as parts of
  one call; #135's gap rules, spill or box and safety fit style per call; #130's formation checks.

## What the research found (short)
League coverage mix (2024): Cover 3 about a third, Cover 1 about 22 %, quarters 16 %, Cover 2 11–13 %, Cover 6 8 %;
about 71 % zone. Blitz about 32–34 % of dropbacks (one team 75 %); Cover 0 about 2.5–6 %. Defences concentrate: one
2024 defence had only three coverages above 10 % of snaps. No public count of calls on a defensive call sheet.
_Superseded by #141, #143 and #147 (2026-12-03): the blitz rate and its spread are replaced by #141's band, #143's
adjusted pressure effects and #147's caller table and 10th–90th team spread; see 143-situation-adjusted-effects.md,
147-ai-calling-from-data.md and the soak register's League calibration card._

## The design
1. **A call is three parts** (Q1): **a front** (with #135's gap rules, get-off mode and width, and the spill or box
   call), **a coverage variant** (the family plus match or spot drop, the rotation: sky, buzz, cloud, robber, lurk;
   the disguise shell shown; check rules against trips, empty, crossers and stacks, #130), and **a pressure** (none,
   or a pressure package: who rushes, who drops, the stunt; a fire zone carries its three-under-three-deep, a Cover 1
   pressure its man behind it, Cover 0 nothing). Plus the safety fit style (#135) and a disguise tag.
2. **The parts are data, shared:** about **25–30 base parts per scheme** (4–6 fronts, 8–10 coverage families with
   their variants, 12–18 pressures), most of them shared across schemes.
3. **A defensive playbook of about 100 calls per scheme** (Q2): each defensive scheme family lists the combinations it
   actually plays, tagged by situation (base downs, 3rd and medium, 3rd and long, short yardage, red zone, goal line,
   two-minute) and by the offence's personnel or formation (nickel against 11, base against 12 and 21, dime against
   10). The scheme's identity is in its book: a two-high team's book is mostly quarters, Cover 6 and Cover 2
   variants with few pressures; a pressure team's book is heavy with fire zones and Cover 1 and 0 pressures.
4. **The coordinator calls from his playbook** (Q3): by situation and the offence's look, weighted by his **dials**
   (aggression, man lean, disguise, bracket and the rest, as built), which now lean his choices inside his own book
   instead of adjusting a league-wide mix. The built base mix and situation multipliers become **checks**: league
   coverage, blitz and Cover 0 rates come from what's in the books and how coordinators lean.
5. **Built behaviour kept:** the Cover 1 variants, robber blitz, brackets, mugs, stunts and disguise rolls move into
   the call's parts; port the built call sheet exactly first (#138's rule: same test hashes), then grow the books.
6. **Formation checks** (#130): a call carries its checks against trips, empty, heavy and bunch, so a coordinator's
   book also decides how he answers formations (and the scouting exploit tag when one check covers more than about
   80 % of a formation's snaps).
7. **Same checker as #138:** every call valid (eleven assigned, gap rules complete, the coverage's deep zones
   filled), and each book's rates (coverage mix, blitz, Cover 0, man share) reported against the scheme's targets.

## Soak checks
- League coverage mix near the measured one (Cover 3 about a third, Cover 1 about 22 %, quarters 16 %, Cover 2
  11–13 %, Cover 6 8 %); zone about 71 %; blitz inside #141's band (superseding the old about 32–34 %); Cover 0
  about 2.5–6 %.
- Coordinators spread as #147 sets it (10th–90th percentile of teams), superseding the old "conservative about
  20–25 % up to aggressive 45–55 % (a rare 65–75 %)".
- After the port: the replay and hash tests unchanged.

## Interactions
Rulebook §3 coverage calls, §12 call sheet, §35 pre-snap calls · #135 fronts, gap rules, fits · #130 checks and
disguise · #112 coverage actions · #136 protection (what pressures attack) · #138 the format and checker · #97 play
calling · coordinator dials (#13) · data/schemes.

## Questions for Rob
- **Q1.** A defensive call is a front + a coverage variant + a pressure (plus fit style and disguise), from shared
  parts? _Recommend yes._
- **Q2.** About 100 calls per defensive scheme, tagged by situation and the offence's personnel and formation, the
  scheme's identity in its book? _Recommend yes._
- **Q3.** The coordinator calls from his book, his dials leaning his choices; the built league mix becomes a check?
  _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1–Q3** yes.
