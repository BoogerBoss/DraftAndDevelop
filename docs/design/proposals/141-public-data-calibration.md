# #141 Calibrating estimates from public data — proposal

_Status: **approved 2026-12-03** (Rob: Q1–Q6 yes). From #129–#135 (Rob 2026-12-02: replace estimates with measured numbers). Sim (the
3d session) for the checks; this session for the data work. Research:
`research_notes/Public charting rates/notes.md`. Every target is a band to tune against, not a dial._

## What changed from the backlog entry
- **FLA will be sold** (Rob 2026-12-03), so only data licensed for commercial use, and facts from published work, can
  set the game's numbers. The competition tracking data on Kaggle is licensed for non-commercial use only, so it's
  **not used** (no download, no numbers from it).
- **What we use instead** (downloaded 2026-12-03 with Rob's OK, kept in `research_data/`, never committed):
  - **FTN charting via nflverse** (CC-BY-SA 4.0): per play, motion, play-action, screen, RPO, no huddle, box count,
    backfield count, rushers, blitzers, read thrown, throw-aways, drops, interception-worthy throws, QB-fault sacks;
    2022–2026 (2026 so far), 169,257 plays.
  - **nflverse play-by-play** (repository CC-BY 4.0): down, distance, yards, result and expected points, joined to
    the charting on every play (162,079 runs and dropbacks, 100 % matched).
- **What this data can't give:** timings (reaction and read times, safety trigger depth and time), how often a key or
  tell is honest, and option-route outcomes. Those come from a published-findings pass (Q5).

## What the data says (2022–2026, raw)
**Rates** (targets for the league card):

| Measure | Measured | Our estimate today | Proposed band |
|---|---|---|---|
| Motion, before or at the snap | 48.5 % of plays; **37 % (2022) → 46 → 50 → 55 → 58 % (2026)** | about 62 % (#138), from other sources | **50–62 %** for a current-era league, by era (Q4) |
| Play-action | 21.9 % of dropbacks | about 25 % (#138) | **20–25 %** |
| Any blitzer | about 28 % of dropbacks (24 % → 31 %) | 32–34 % (#139) | **27–32 %** |
| Rushers: 3 / 4 / 5 / 6 / 7+ | 3.9 / 70.0 / 19.6 / 5.2 / 1.0 % | — | within ±3 points each |
| Sacks | 6.6 % of dropbacks | the sim's card | **6–7 %** |
| Interceptions | 2.0 % of dropbacks | the sim's card | **1.8–2.3 %** |
| Throw-aways | about 3.6 % of dropbacks | — | **3–4 %** |
| Receiver drops | about 3.2 % of dropbacks | — | **2.5–4 %** |
| Screens / RPOs / no huddle | 5.3 / 5.0 / 9.9 % of plays | — | each within ±2 points |
| Box count 5 / 6 / 7 / 8+ (all plays) | 13 / 49 / 26 / 7 % (4 or fewer 3 %) | — | each within ±4 points |
| Backfield at the snap: empty / 1 / 2 / 3 | 7 / 75 / 16 / 1 % | — | each within ±4 points |
| Throws by read: first / second / checkdown / scramble drill | 47 / 10 / 12 / 9 % of dropbacks | — | each within ±5 points (codes inferred by #144 from the data's patterns, approved by Rob 2026-12-03) |

**Effects** (raw splits; play callers choose by situation, so these mix the tactic with when it's called):
_Superseded as soak targets by #143's situation-adjusted shapes (approved 2026-12-03): play-action +0.04–0.05 with
slightly more sacks, motion no flat edge, box count about −0.3 yards for the 7th defender and −0.55 for 8+._

| Split | Measured | What the sim should show |
|---|---|---|
| Play-action vs not | **+0.096 vs +0.010** expected points a dropback; +1.2 yards; fewer sacks and picks; biggest on 1st down | a clear edge, mostly early downs |
| Blitzers 0 / 1 / 2 / 3+ | sacks **5.9 / 7.8 / 9.8 / 8.4 %**; expected points +0.037 → −0.033 | sacks climb with each blitzer; the offence's average falls a little |
| Motion vs not | dropbacks +0.039 vs +0.020; runs no difference | a small passing edge, none on runs (value through the defence's read, #130) |
| Box count on runs 5 / 6 / 7 / 8+ | **4.99 / 4.55 / 4.13 / 3.40 yards a carry** | about 0.4–0.6 yards less per extra defender |
| Screens | −0.044 expected points, almost no sacks or picks | below average, very safe |
| First vs second read | +0.235 vs +0.110; picks 2.7 vs 3.3 % | later reads gain less and are picked more |
| 3rd and long, blitz vs not | sacks 12.5 vs 9.4 %; expected points about the same | blitzing adds sacks, not stops |

## The design
1. **The data rule** (Q1): only commercially licensed data and published findings set the game's numbers; the
   licence is checked before any download (Rob's OK as now). Credits: "FTN Data via nflverse" and "nflverse".
   Only league-wide rates go into the game, never names, teams or player data.
2. **The rates become the league card's targets** (Q2), replacing our estimates where they differ: the bands above.
   The motion and blitz targets come down (motion from about 62 % to a 50–62 % band set by era; blitz from 32–34 %
   to 27–32 %); #138's and #139's checkers report against these.
3. **The effects become checks, not dials** (Q3): the season soak reports the same splits from the sim (play-action
   edge, sacks by blitzers, yards by box count, motion's edge, screens, reads), and each should land near the
   measured shape. No bonus is added to force them: if one is off, the cause is found in the system that should
   produce it (#131 play-action, #136 protection, #135 fits, #130 reads).
4. **Trends feed the eras** (Q4): motion rose about 5 points a year (37 % → 58 %), blitz about 2 points a year.
   #123's scheme eras carry these as era targets, so a league started in another era plays at its own rates.
5. **Timings from published findings** (Q5): a research pass on papers and public write-ups for reaction and read
   times, safety trigger depth and time, how honest pre-snap tells are, and option-route outcomes, to fill what the
   charting can't. Only published facts, cited; no restricted data.
6. **Repeatable** (Q6): the measuring scripts are kept with the research notes (standard library only), re-run each
   real season on the new files (Rob's OK each time), and the card's bands updated if the league moves.

## Soak checks
_All bands are gathered in 20-soak-register.md, "League calibration card" (2026-12-03)._
- The league card inside every band above (current era).
- The effects' shapes: play-action ahead, sacks rising with blitzers, yards falling with box count, motion's small
  passing edge, screens safe and below average, second reads behind first.
- An earlier-era league (#123) at its own motion and blitz rates.

## Interactions
#138 plays as data (motion, play-action and screen rates from the playbooks) · #139 defensive playbooks (blitz and
rusher mix) · #130 pre-snap reads (motion's value) · #131 play-action looks · #135 fits (box count) · #136
protection (sacks) · #89 QB reads (read distribution) · #123 eras · #20 soak register (the card) · the credits.

## Questions for Rob
- **Q1.** Only commercially licensed data and published findings set the game's numbers, licence checked before
  each download, credits to FTN Data via nflverse and nflverse? _Recommend yes._
- **Q2.** The measured rates become the league card's bands (motion 50–62 % by era, play-action 20–25 %, blitz
  27–32 %, sacks 6–7 %, picks 1.8–2.3 %, and the rest above)? _Recommend yes._
- **Q3.** The measured effects (play-action edge, sacks by blitzers, yards by box count, motion, screens, reads) are
  soak checks, not bonuses? _Recommend yes._
- **Q4.** The yearly trends (motion and blitz rising) become #123's era targets? _Recommend yes._
- **Q5.** A published-findings research pass for timings, tell honesty and option-route outcomes? _Recommend yes._
- **Q6.** The scripts kept with the notes and re-run each real season, with your OK for each download? _Recommend
  yes._

## Rob's answers (2026-12-03)
- **Q1–Q6** yes. Backlog items added: #143 situation-adjusted effects, #144 confirm the read-thrown codes.
