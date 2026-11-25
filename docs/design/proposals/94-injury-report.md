# #94 Injury report rework — proposal (simplified)

_Status: **approved by Rob 2026-11-24** (all four, with a toggle for this week's opponent's report; see "Rob's answers"). Rob's rules: **"there are no injury report lies"**,
and **make it less interactive**: the injury report becomes part of the **practice report after each practice**, where
the doctor tells you each hurt player's designation and practice participation. This replaces the first draft (f01b1fa),
which had a Wednesday practice-plan decision. Replaces #10 §2's bending and drops #53. Every number is a placeholder to
tune._

## Where things stand
- **Built (`health.cpp health_week`):** a Wednesday report; the status follows games out (Out 2+, Doubtful 1,
  Questionable if playing through), so a Doubtful player always misses. AI teams bend about 1 in 10 listings a step
  better, with a "caught" mark.
- **Designed:** Wednesday yours and Thursday and Friday delegated (04 P3); the practice report after each practice
  (#28, #22).

## The idea
**No injury report to manage.** After each practice the doctor adds an **Injuries** section to the practice report.
The medical staff decide how each hurt player practises; the league publishes what the doctor reports. Nothing to set,
nothing to approve.

## 1. Honest, for every team
Every team's report is its doctor's true read. No bending, no "caught", no fines; #53 is dropped.

## 2. The doctor's section in the practice report
After each practice (Wednesday to Friday in season), one line per hurt player:
> **R. Okafor (CB) · ankle · Limited · Questionable**
- **Participation:** Did not practise · Limited · Full: what he actually did. **The medical staff choose it** from his
  injury (the head athletic trainer, as today's delegation); it heals faster with rest and keeps him sharper with work.
- **Designation:** Out · Doubtful · Questionable (or none): the doctor's read of his chance to play Sunday. It can
  change through the week as he heals; the Friday one is final.
- A short note when it matters ("Moving better today", "Setback: held out").
- **Your doctor's extras** (yours only, as built): his weeks-out range and a likelihood word for Sunday.

## 3. Designations are chances, not certainties
| Designation | Chance he plays (placeholder) |
|---|---|
| Out | 0 % |
| Doubtful | about 25 % |
| Questionable | about 65–75 % |
- His real chance comes from his days left, his healing and how he practised. The designation is the doctor's read of it,
  with an honest error from his **Diagnosis** rating (a poor doctor is sometimes a step off).
- **Game day:** Doubtful and Questionable players get a readiness roll before inactives (built). If he's ready,
  playing hurt works as built (#33 7c: your call if you've made one, else the head coach's policy).

## 4. What the league sees
Every team's practice-report injury lines are published: name, body part, participation, designation, and a timeline
word for longer injuries ("Week to week", "Out 4–6 weeks", "Season-ending", IR). Your doctor's range and odds stay
yours. An opponent's Questionable star is a real question: his doctor can be off, and the game-day roll is real.

## 5. What's removed
- #10 §2's bending, the "caught" mark and its log line, 04 P3's fines note, backlog #53.
- 04 P3's Wednesday report decision (now the doctor's, in the practice report).
- The player reactions tied to bending ("left off the report", "listed X, truth Y"). The playing-hurt reactions stay.
- Queue item 24 becomes this item's build.

## Soak checks (placeholders)
- Questionable players who play: about 65–75 %; Doubtful about 20–30 %; Out never.
- A poor doctor a step off about 15–20 % of the time; a good one under 5 %.
- No new stops or to-do items.

## Build notes
- `health_week` → a per-practice medical pass: participation chosen by the trainer, the chance to play, the doctor's
  designation with Diagnosis error, lines added to the practice report export; bending and caught removed.
- A readiness roll before inactives for Doubtful and Questionable players.
- The league view of every team's lines; timeline words in data.

## Questions for Rob
1. **The doctor's section in each practice report** (participation and designation per hurt player), with nothing for
   you to set?
2. **The medical staff choose participation**, published honestly?
3. **Designations as chances** (Doubtful about 1 in 4, Questionable about 2 in 3 to 3 in 4) from the doctor's read,
   with a readiness roll on game day?
4. **Published league-wide** with a timeline word for longer injuries; your doctor's range and odds stay yours?

## Suggested backlog items
- **Game plans that react to injuries:** coordinators adjust when a star is Out or Questionable, with #74's dials.
- **Durability reputation:** a public "injury-prone" label earned from his record, with #70.

## Rob's answers (2026-11-24)
1. **Yes, with a toggle:** the practice report's Injuries section has a toggle to show **this week's opponent's**
   injury lines (the same public lines the league sees) beside yours.
2. **Yes:** the medical staff choose participation, published honestly.
3. **Yes.** How it ties to the lower ratings and toughness (#33 7c, approved, unchanged):
   - **Two separate questions.** The designation and game-day roll answer **whether his body is ready**: days left,
     healing, how he practised. **Toughness doesn't change that.**
   - **Playing hurt answers how well he plays:** a ready Questionable or Doubtful player isn't healed, so he plays
     with #33 7c's **temporary dip** on the injury's ratings (Minor −4, Moderate −8, secondary half), which
     **toughness softens** (a very tough player loses about half), and an **aggravation** chance each game.
   - **Toughness also feeds his willingness** to play hurt (with resilience and competitiveness, built), and the
     playing-hurt call stays as approved: yours at the Saturday stop if you make one, else the head coach's policy.
   - **Eligibility stays:** Minor freely, Moderate only when the doctor clears him to play limited, Serious never
     (so a Serious injury is always Out).
   - **Later:** toughness's on-field half (playing through an in-game knock without the usual drop) comes with #93.
4. **Yes:** published league-wide with a timeline word; your doctor's range and odds stay yours.

