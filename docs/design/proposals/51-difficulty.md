# #51 Difficulty, full review — proposal

_Status: **parked 2026-11-29: the last item** (Rob: build one base version first; adjust for difficulty when
everything else is done). Was group 10d. Every number is a placeholder to tune._

## What exists today (decided in pieces)
- **Two pickers at setup** (08 X1, 09 setup): **on-field** (opponent AI level) and **management** (Easy, Normal,
  Hard, Brutal or Custom).
- **On-field** (07 V4, #14 §7): never your controls or ratings; a smarter opponent only in games you're involved in
  (Play, Coach, Call and result). #14 set a **floor on the opponent's game management** by level (Easy: none; Normal:
  its own staff; Hard: at least openness 0.6, G 0.6; Brutal: the model's chart, no errors). Simmed AI-vs-AI games: no
  effect. Fallback if levels don't separate: flat rating modifiers on the opponent.
- **Management** (08 I3): AI GM skill, fog strength, owner patience, negotiation toughness. #9: difficulty shifts
  the **AI GMs' and AI scouts' rating distributions**, never their access to the truth.
- **Already ruled out of difficulty:** your analytics department (#14), the job market (#16: the same at every
  level), a "smarter trade AI" toggle (03 #38: one trade AI), luck (#31). **Realism sliders** (injuries, penalties,
  fatigue, rust, official errors) are separate from difficulty (08 X2). Gameplay sliders touch only Play-level snaps.
- **Everything locks at setup** (09, Rob 2026-11-18); rules change only through committee votes or Commissioner mode.

## The idea
Difficulty makes **the other 31 teams and your owner** better or worse at their jobs. It never touches your players,
your staff, your controls or the truth. Each preset is a set of dials you can also set yourself (Custom).

## The design
1. **Management dials** (each a Custom slider; presets below):
   - **AI GM skill:** shifts AI GMs' business ratings (trades, negotiation, cap management), so they read trades
     better and waste less cap.
   - **AI scouting:** shifts AI scouts' judging ratings, so AI teams' fog is narrower and they draft better. Never the
     truth.
   - **Your scouting speed:** how fast your % scouted rises (fog strength for you).
   - **Owner patience:** #15's area pace, firing spells and pushback.
   - **Negotiation toughness:** agents' opening asks and how far asks fall in talks (#40, #42); player acceptance.
     Trades have no leniency dial (one trade AI); AI GM skill already covers how well they read you.
2. **The presets:**
   | Dial | Easy | Normal | Hard | Brutal |
   |---|---|---|---|---|
   | AI GM skill (ratings, 1–20) | −3 | 0 | +2 | +4 |
   | AI scouting (ratings) | −3 | 0 | +2 | +4 |
   | Your scouting speed | ×1.25 | ×1 | ×0.9 | ×0.8 |
   | Owner patience | ×1.5 | ×1 | ×0.8 | ×0.6 |
   | Negotiation toughness (agents' asks) | −5 % | 0 | +3 % | +6 % |

   Shifts move each AI person's rating, capped at 1–20, so AI departments still differ; Brutal makes the league
   sharper, not identical.
3. **On-field difficulty** (one picker, Easy to Brutal), in games you're involved in only:
   - the opponent's game-management floor (#14 §7);
   - **reading your tendencies faster** (04 P7): Easy ×0.7, Normal ×1, Hard ×1.3, Brutal ×1.6;
   - **adjustments:** a Brutal opponent's halftime and in-game adjustments use his coordinator's best call, not a
     rated roll;
   - **rating modifiers only as the fallback** (07 V4), if the soak shows the levels don't separate.
4. **Never touched by difficulty:** your players, staff and analytics; your controls; the truth (AI never sees true
   ratings); player growth, injuries and aging (realism sliders, separate); the money, cap and revenue; the job market;
   the trade AI's logic; luck (there is none, #31).
5. **Mid-save:** difficulty **locks at setup** like the rest of the League tab. Commissioner mode can change it, and the
   save is marked from then on.
6. **Records and your career:** each save carries its difficulty (and a mark if it changed). Your career page and the
   records show it beside your achievements ("3 titles, Hard"); the hall of fame for executives (#16) notes it.
7. **What you see at setup:** each preset with a one-line description of each dial; Custom shows the sliders.

## AI teams
They're what difficulty changes. Their GMs and scouts are still people with their own ratings; difficulty moves the
whole distribution.

## Soak checks (each preset)
- A "delegate everything" user team (staff run it all) should show clear steps by preset; placeholder playoff rate:
  Easy about 55 %, Normal about 35 %, Hard about 25 %, Brutal about 15 %.
- AI teams' draft value and cap efficiency rise with the preset; league parity stays realistic at every level.
- Owner firings of the user team follow patience (Easy rare, Brutal common after bad seasons).
- On-field: the user's win rate against an even opponent falls by preset in Coach and Call games.

## Interactions
#9 AI valuation · #14 analytics and the game-management floor · #15 owner · #16 job market · #40 and #42 negotiation ·
#36 scouting · 04 P7 tendency reads · 07 V4 · 08 I3, X1, X2 · 09 setup · #20 soak.

## Not in scope
Realism sliders (separate). Gameplay sliders (Play level only). Achievements as a system (not designed).

## Questions for Rob
- **Q1.** The five management dials and the preset table? _Recommend yes, numbers to tune in the soak._
- **Q2.** Kept out of difficulty: your players, staff and analytics, the truth, growth and injuries, money and cap,
  the job market, the trade AI's logic? _Recommend yes._
- **Q3.** On-field: the game-management floor, faster tendency reads and best-call adjustments; rating modifiers only
  as a fallback? _Recommend yes._
- **Q4.** Difficulty locks at setup; only Commissioner mode changes it, marking the save? _Recommend yes._
- **Q5.** The save's difficulty shown on your career page, records and executive hall of fame? _Recommend yes._
