# #35 Traits: full review, every person — proposal

_Status: **in progress, parked 2026-11-28** (Rob: return to it later). Rob's direction below replaces the player list. Group 10b. Every number is a placeholder to tune._

## What exists today
- **Players** already carry a lot of numbers: ratings, **10 hidden traits** (consistency, injury proneness and
  severity, healing, clutch, concentration, learning, adaptability, penalty proneness, dirtiness), **9 personality
  traits**, **15 tendencies**, proficiency, schemes, development dials. They have **no special traits**.
- **Coaches** have **special traits** (`data/staff/traits.json`, 1–2 each). #95 removes four (Taskmaster, Player's
  coach, Aggressive, Conservative), which leaves eight: QB whisperer, Technician, Teacher, Motivator, Scheme guru,
  Evaluator, Innovator, Recruiter.
- **Staff ratings** (`staff.json`) cover scouting, coaching (with 9 position-group sliders), medical and front office
  (negotiation, cap management, trades, relationships, organisation).
- The backlog's rule: **a trait is something a person is that his ratings, personality and tendencies don't
  already express.**

## The finding
With that rule, **most ideas are already numbers.** "Iron man" is injury proneness, "big-game player" is clutch, and
"film junkie" is learning. For coaches, three of the eight existing traits duplicate a rating:
- **QB whisperer** is the QB position-group slider;
- **Technician** is the technical coaching rating;
- **Motivator** is influence.

So traits should be **few and rare**: most people have none, and each one does a single thing no number does.

## The design
1. **The list:**
   _Since #163 (Rob 2026-12-03) any person may hold any trait; it acts only in a job that reads it (a player can be a
   born Teacher, and it wakes when he coaches). **Asleep means no effect, not hidden** (Rob 2026-12-04): a trait his job
   doesn't read is shown like any other, with the usual fog, so you can spot a future coach while he still plays.
   "Read for" says which job uses it._

   | Read for | Trait | What it does | Born or earned |
   |---|---|---|---|
   | Players | **Hometown kid** | From the team's region: fans like him more (satisfaction, jersey sales); his home team gets a pull in free agency | Born |
   | Players | **Football family** | A father or brother played in the FLA: media interest; settles in faster (a small adaptability lift in his first season) | Born |
   | Players | **System product** | Enters about 13 in his best scheme, well below outside it (#3 §6) | Born; fades after 3 seasons in the league |
   | Players | **Fan favourite** | Long tenure plus production with one team: fan satisfaction and jersey sales; fans react badly if he's cut or traded | Earned; lost when he leaves |
   | Coaches | **Teacher** | Young players (24 and under) develop faster under him | Born, or earned from results |
   | Coaches | **Scheme guru** | His players learn the scheme faster (#3) | Born |
   | Coaches | **Evaluator** | His team's fog bands narrow faster | Born, or earned |
   | Coaches | **Innovator** | Opponents read his tendencies less well | Born |
   | Coaches | **Recruiter** | Free agents lean toward his team | Born, or earned |
   | Coaches | **Coach developer** | His assistants' ratings grow faster (#67 trees) | Earned from his tree's results |
   | Scouts, GMs, agents | **Networker** | Hears more rumours, earlier (#63); trade talks start a step warmer (GMs) | Born |
2. **Cut:** QB whisperer, Technician and Motivator, because each duplicates a rating. They migrate to a higher QB
   slider, technical rating or influence respectively.
3. **No traits read for:** medical and S&C staff, owners (#15's personality covers them), reporters (#55 covers
   them), and agents beyond Networker (#42 covers them). They may still hold any trait, asleep (#163).
4. **How many:** most people have **0**, some **1**, and at most **2**. Players: about 1 in 6 has one. Coaches: about
   half have one.
5. **Earned and lost:** earned traits come from results over seasons. A coach whose young players grow a lot can
   become a Teacher; a player who stays and produces becomes a Fan favourite. Fan favourite is lost when he leaves,
   and System product fades. The others stay for life.
6. **How you learn them:**
   - Born player traits show in the scouting report (Hometown kid and Football family are public).
   - Coaches' traits show through reputation and track record, fogged like their ratings.
   - Fan favourite is public.
7. **Display:** word chips on the person page (#71), with Why? naming the reason ("8 seasons, 3 Pro Bowls with
   Harbor").

## Soak checks
- Each trait's frequency is in its band; no trait dominates value (#69).
- Earned traits appear and go at sensible rates.

## Build notes
Remove the three duplicate coach traits and migrate saves (raise the matching rating by 1–2). Add the player traits
to the generator (#2) and the earned-trait checks to the season-end step.

## Questions for Rob
- **Q1.** Keep traits few and rare, with most people having none? _Recommend yes: most ideas are already numbers._
- **Q2.** Cut QB whisperer, Technician and Motivator as duplicates of ratings? _Recommend yes._
- **Q3.** The four player traits (Hometown kid, Football family, System product, Fan favourite)? _Recommend yes._
- **Q4.** The new coach trait Coach developer, and Networker for scouts, GMs and agents? _Recommend yes._

## Rob's direction (2026-11-28, partial)
- **Rule:** traits are only for things ratings, hidden traits, personality and tendencies can't express. Nothing
  that pushes past a rating's or tendency's limit.
- **Player traits kept so far:** **Primetime** (plays up in night and national-TV games); **Weather player** (name to
  be changed: unaffected by bad weather, or the opposite); **Rally** (plays up only when his team trails late);
  **Spark plug** (a big play raises his side of the ball's stamina and hustle by about 10 for a few plays).
- Rob's earlier dislikes: Hometown kid, Football family, System product, Fan favourite and the beyond-limit list.
- **Coaching traits stay in** (Scheme guru, Evaluator, Innovator, Recruiter, Coach developer, Teacher, the group
  gurus); to be finished when the proposal returns.
