# #94 Injury report rework — proposal

_Status: **proposal for Rob's review (2026-11-24).** Starts from Rob's rule **"there are no injury report lies"**
(2026-11-24). Replaces #10 §2's bending and drops #53. Every number is a placeholder to tune. Built on 04 P3 (the report
days), #33 7c (playing hurt), #82 (injured-list choices and the doctor's readiness odds), #32 (rust and fatigue), #12
(the Saturday stop), #10 (news)._

## Where things stand
- **Built (`health.cpp health_week`):** each Wednesday, every team lists its hurt players. The status follows his
  games out: **Out** if 2+ games, **Doubtful** if 1, **Questionable** if he's playing through (#33 7c: your call, or the
  head coach's policy). So a status is **certain**: a Doubtful player always misses.
- **Bending (to remove):** AI teams list about 1 in 10 hurt players a step better than the truth (more for a ruthless
  GM, a playoff race or a starter); 15 % of bent reports are "caught", which only lowers that team's bending for a
  year. Player reactions are logged when the listing differs from the truth.
- **Designed but not built:** Wednesday's report is yours, Thursday and Friday delegated (04 P3); statuses publish at
  the Saturday stop (#12); the doctor shows readiness odds (#82).

## The problem
With bending gone, the report has no uncertainty at all: every status says exactly who plays. Real reports are
honest but still uncertain, because **the body is uncertain**: a Questionable player's ankle might or might not hold
up on Sunday.

## Principles
- **Every report is honest:** each team lists its doctor's true read. No bending, no "caught", no fines (#53 dropped).
- **The uncertainty is real, not invented:** it comes from his game-day readiness (odds) and from how good the doctor
  is (his Diagnosis rating), never from anyone lying.
- **No new chores:** the report runs itself from the doctor's read; your one decision is how hurt players practise,
  and the trainer suggests it.

## Part A: statuses are odds bands
| Status | Meaning | Chance he plays (placeholder) |
|---|---|---|
| **Out** | won't play | 0 % |
| **Doubtful** | unlikely | about 25 % |
| **Questionable** | could go either way, usually plays | about 65–75 % |
| (none) | expected to play | — |
- **His real chance to play** comes from his injury's days left against game day, his healing, the week's treatment
  roll (built), how he practised (Part B), and his will to play hurt (#33 7c; later **toughness**, #89 and #93).
- **The doctor's read:** the status is the doctor's estimate of that chance, with an honest error from his
  **Diagnosis** rating. A good doctor's Questionable is a real Questionable; a poor one's is sometimes a step off.
- **Game day:** Doubtful and Questionable players get a **readiness roll** before inactives (built). If he's not ready,
  he's inactive. If he is, #33 7c's playing-hurt call applies as built (yours, or the head coach's policy).

## Part B: the week
| Day | What happens | Who decides |
|---|---|---|
| **Wednesday** | **practice participation** for each hurt player: **Did not practise · Limited · Full** | **you** (04 P3), with the trainer's suggestion as the default |
| **Thursday, Friday** | participation again, updated as he heals | delegated (head athletic trainer), as 04 P3 |
| **Saturday** | the **game status** (Out · Doubtful · Questionable) publishes with the week's stop (#12) | the doctor's read |
| **Game day** | readiness roll, then inactives (built) | — |
- **Participation is a real trade-off:** rest heals faster; limited work keeps him sharp (rust, #32) and raises his
  chance to play Sunday a little but adds a little re-injury risk; full work raises both more.
- Participation is **public** and honest: it's what he actually did.

## Part C: what's public and what's yours
| Public (every team, the league, the news) | Private (your staff only) |
|---|---|
| status, body part, each day's participation | your doctor's weeks-out range (built) and his read of the chance to play as a likelihood word (#82) |
| a timeline word when he's out longer: "Week to week" · "Out 4–6 weeks" · "Season-ending" · IR | the injury's type and tier |
- Other teams' reports are read the same way: honest, but only as good as **their** doctor, and their players still
  roll on game day. That's why an opponent's Questionable star is a real question.

## Part D: who reads it
- **News and recaps** (#10): upcoming opponents' statuses first, as designed.
- **AI GMs:** waiver claims, trades and in-season signings read the public report like you do.
- **Players' reactions** (#17a, built): the "left off the report" and "listed X (truth Y)" reactions go (nothing differs
  from the truth any more); "sat while he wanted to play hurt" and "played hurt when he'd rather have sat" stay (#33 7c).

## Part E: what's removed
#10 §2's bending (odds, stakes, the ruthless GM's bend line, two-step bends), the "caught" mark and its log line,
the "fines if caught misleading" note in 04 P3, and backlog #53. Queue item 24 becomes this item's build.

## Soak checks (placeholders)
- Questionable players who play: about 65–75 %. Doubtful: about 20–30 %. Out: 0 %.
- A poor doctor's status a step off the true band about 15–20 % of the time; a good one's under 5 %.
- Re-injury rate of players who practised Full on a short week vs rested: a visible but small difference.
- No extra stops: the week's stops stay as designed (Saturday, game day).

## Build notes
- `health_week`: remove bending and caught; compute each hurt player's chance to play; status from the doctor's
  read with Diagnosis error; Wednesday to Friday participation (yours on Wednesday, delegated after, the trainer's
  suggestion by default) feeding healing, rust and re-injury.
- A readiness roll before inactives for Doubtful and Questionable players.
- Public timeline words for longer injuries; exports for the Injuries screen (#82's tabs) and news.
- Data: status bands, participation effects, Diagnosis error, timeline words.

## Questions for Rob
1. **Honest reports** for every team, with the uncertainty from the body (game-day readiness odds) and the doctor's
   Diagnosis, and no bending, "caught" or fines?
2. **Statuses as odds bands:** Out never plays, Doubtful about 1 in 4, Questionable about 2 in 3 to 3 in 4, with a
   readiness roll on game day?
3. **Practice participation** (Did not practise · Limited · Full) published Wednesday to Friday as the honest record;
   your decision on Wednesday (the trainer suggests), delegated Thursday and Friday; rest heals, practice keeps him
   sharp with a little re-injury risk?
4. **Public vs private:** the public sees status, body part, participation and a timeline word; your doctor's range
   and his read of the odds stay yours?
5. **Player reactions:** drop the reactions tied to bending; keep the playing-hurt reactions (#33 7c)?

## Suggested backlog items
- **Game plans that react to injuries:** opponents' coordinators adjust when your star is Out or Questionable (and
  yours do too), with #74's dials.
- **Durability reputation:** a public "injury-prone" label earned from his record (labels describe), read by fans,
  media and AI valuation, with #70.
