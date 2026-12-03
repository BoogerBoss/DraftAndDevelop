# #147 AI play-calling tendencies from the data — proposal

_Status: **approved 2026-12-03** (Rob: Q1–Q7 yes). From #143 (Rob 2026-12-03): how often real teams call each tactic by situation,
as targets for the AI's calling. Sim (the 3d session) for the calling; this session for the data. Research:
`research_notes/Public charting rates/notes.md` (section #147), script `calling.py`. Every number is a band to tune
against, not a dial._

## What exists today
- The sim's callers (rulebook §28, #97) pick **run or pass** by situation (section 13's score-and-clock overrides)
  and coach tendencies move it: run ↔ pass, tempo, aggression, the defence's lean (measured in the coach soak).
- **#138 and #139** set league-wide rates for motion, play-action, screens and blitz, but **not by situation**.
- **#97** callers read the opponent's tendencies in a game and break their own; it needs a sensible starting point
  for "what a normal caller does here".

## What the data says (2022–2026, open data as #141)
The full table is in the notes (dropback, play-action, screen, motion, no huddle, shotgun, empty, RPO, blitz, 5+
rushers, 8+ box and light box, by down and distance, field zone, score and the last two minutes). The patterns:
- **Play-action lives on early downs and short yardage:** 52 % of 1st & 1–2 dropbacks, 37–38 % of 1st & 3–10, about
  1–3 % on 3rd and 4th & 3+.
- **Screens answer long yardage:** 15 % of dropbacks on 1st & 11+, 14 % on 3rd & 11+, 3–5 % on 3rd & short and medium.
- **Blitzes peak on 3rd & 7–10 (40 %) and on the goal line / short yardage (55 % on 1st & 1–2)**; on 3rd & 11+ they
  drop to 20 % and defences go light (half the plays with 5 or fewer in the box).
- **Heavy boxes follow short yardage:** 8+ in the box on 53 % of 1st & 1–2, 30 % of 4th & 1–2, 2–4 % on long downs.
- **Score and clock:** trailing by 9+ in the 4th, 81 % dropbacks and 28 % no huddle; leading by 9+ in the 4th, 34 %
  dropbacks, more play-action (28 %) and more blitzing (37 %). The last two minutes of a half: 77 % dropbacks, 5 %
  play-action.
- **How much teams differ** (10th to 90th percentile of team-seasons): play-action 16–27 %, screens 5–12 %, blitz
  19–37 %, 5+ rushers 17–35 %, no huddle 3–17 %, shotgun 54–82 %, empty 6–18 %, motion 33–66 % (partly the era rise).

## The design
1. **A league caller table** (Q1): the rates by situation go into data (`data/plays/calling.json`, with //
   comments) as the **average caller's starting point** for the calls the sim doesn't yet choose by situation:
   play-action, screens, motion, empty, RPO, no huddle on offence; blitz, extra rushers and box weight on defence.
   Run or pass stays with §28 and section 13 as built, checked against the table's dropback rates. Down and distance
   (12 cells), field zone, score and the last two minutes, combined as the table's rows lean on each other (the
   sim's side works out the exact blend).
2. **Callers differ by their tendencies** (Q2): each coach's tendencies move him off the table, sized so the
   league's AI callers spread **about as real teams do** (the 10th–90th ranges above): run ↔ pass and tempo as
   built; aggression adds play-action and shots; a defensive coordinator's pressure lean moves blitz and extra
   rushers. No new tendencies: #95's existing ones carry it. A scheme's playbook (#138, #139) also shapes what's
   available (an air raid has fewer heavy sets).
3. **#97 moves from there** (Q3): in a game, callers start at their own rates and #97's reads and tendency-breaking
   move them, as approved.
4. **Soak checks, not forcing** (Q4): the season soak reports the league's call rates by the same situations, each
   **within ±5 points** of the table (±3 where the table is under 10 %), and the spread across AI teams near the
   real 10th–90th ranges. The table is where callers start; if the league drifts off it, the cause is found in the
   calling logic, not patched with a bonus.
5. **Eras** (Q5): #123's eras shift the table (motion, shotgun, blitz and RPO rose over 2022–2026; #141's yearly
   trends), so an earlier-era league calls like its era.
6. **Your own team** (Q6): you call your own plays freely; the table drives AI teams, your delegated coordinator and
   the "ask the coordinator" suggestion. The data hub's opponent tendencies (#97) show the league average beside each
   team's rate, so a tendency reads as "blitzes 38 % on 3rd down (league 31 %)".
7. **Repeatable** (Q7): `calling.py` re-runs with #141's scripts each real season (your OK per download).

## Soak checks
_All bands are gathered in 20-soak-register.md, "League calibration card" (2026-12-03)._
- League call rates by situation within ±5 points of the table (±3 under 10 %).
- AI teams' spread near the real 10th–90th ranges (play-action 16–27 %, blitz 19–37 %, and the rest).
- Late-game rows: trailing teams pass and hurry, leading teams run, use play-action and blitz more.
- An earlier-era league at its own era's rates.

## Interactions
#97 in-game play-calling · #95 coach tendencies · §28 / section 13 run-pass calling · #138 plays as data · #139
defensive playbooks · #141 and #143 (rates and effects) · #123 eras · #14 data hub · #20 soak register · delegation.

## Questions for Rob
- **Q1.** A league caller table by situation in data as the average caller's starting point (play-action, screens,
  motion, empty, RPO, no huddle, blitz, rushers, box); run or pass stays as built, checked against it? _Recommend
  yes._
- **Q2.** Coaches' existing tendencies move each caller off the table, sized so AI teams spread as real teams do;
  no new tendencies? _Recommend yes._
- **Q3.** #97's in-game reads move callers from their own starting rates? _Recommend yes._
- **Q4.** Soak checks within ±5 points (±3 under 10 %) and the real spread; no forcing bonus? _Recommend yes._
- **Q5.** #123's eras shift the table by the measured trends? _Recommend yes._
- **Q6.** The table drives AI teams, your delegated coordinator and suggestions; the data hub shows league averages
  beside each team's tendencies? _Recommend yes._
- **Q7.** `calling.py` re-run each real season with #141's scripts? _Recommend yes._

## Rob's answers (2026-12-03)
- **Q1–Q7** yes.
