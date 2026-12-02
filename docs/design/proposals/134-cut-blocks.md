# #134 Cut blocks on quick throws — proposal

_Status: **approved 2026-12-02** (Rob: Q1–Q4 yes with changes: a cut shape in the play; knocked over, staggered or hindered; no ban option). From #131. Sim (the 3d session) and the rules data. The real rules and rates below
are from general knowledge, to confirm in a short check before the build; every number is a placeholder to tune._

## What exists today
- **Quick-game protection (#131, approved):** aggressive sets on quick throws (strike at the line).
- **Batted balls (built, rulebook):** a rusher still on his feet near the throw's path gets his hands up; about 1.9 %
  of attempts (real about 1.5–2 %), more with high jumping reach, less with a lineman still on him.
- **The chop block foul** exists in the rules data (15 yards); the sim never throws a cut, so it never happens.
- **Missing:** a lineman going low on the quick game to get the rusher's hands down.

## The design
1. **The cut, on quick throws only, drawn in the play** (Q1, Rob 2026-12-02): on a quick drop, a lineman **cuts** his
   rusher (dives at the thighs and knees) instead of striking only when the play design shows it: **a cut shape on
   that lineman's block** in the play art (as a pull or a lead block has its own shape). The play decides who cuts,
   not the lineman.
2. **What a cut does** (Q2):
   - **the rusher's outcome, by the duel** (Rob 2026-12-02): **knocked over** (on the ground; out of the play for the
     throw), **staggered** (stumbles, hands down, a step or two lost), or **hindered** (slowed, hands still up later);
     in all three his hands come down for the throw's window (about 0.5–0.8 s) or less, so batted balls and the quick
     pressure fall;
   - **if the rusher beats it** (by his agility, balance and get-off against the lineman's footwork and power; a
     rusher who reads it hops over or shoves the lineman to the ground), the lineman is on the ground and the rusher
     is free: a quick sack or a hit if the ball isn't out;
   - a cut is only worth it when the ball comes out fast; a late throw behind a cut is the worst case.
3. **Rules, as data** (Q3):
   - legal only for **linemen inside the tackle box**, against a **defender in front of him**, while the ball is in
     the box (pro rule shape; to confirm);
   - **a chop** (one blocker high, another low on the same defender) is the 15-yard foul already in the rules data;
   - **backs and receivers cutting** outside the box are illegal (a foul, rules data);
4. **Injury risk** (Q4): a cut adds a small knee and ankle injury chance for the defender (placeholder ×1.5 a lower-
   body injury on that snap), read by the defender's injury proneness; illegal cuts more. Players and the league
   office (#83) remember a team that cuts a lot (news, the media's "dirty" talk) only through illegal ones.
5. **What you see:** the commentary and replays call it ("cut him down, ball's out"); the play art marks cut
   protections; the game report counts cuts and batted balls.

## Soak checks
- Batted balls on quick throws fall when the line cuts (about half on cut snaps); league batted balls stay about
  1.5–2 % of attempts.
- Cuts beaten a minority of the time (placeholder 15–25 %), more against agile rushers.
- Chop and illegal-cut fouls rare.

## Interactions
#131 quick-game sets · the batted-ball model · rules data (chop block, illegal cut) · #18 rule changes · health and
injury proneness · #83 league office · #110 commentary · #137 (a lineman's style).

## Questions for Rob
- **Q1.** Cuts on quick throws only, marked by the play's protection? _Recommend yes._
- **Q2.** A cut puts the rusher's hands down for the window, but a beaten cut leaves him free? _Recommend yes._
- **Q3.** The rules as data (tackle box, chop foul, illegal cuts), confirmed against the real rules before the build;
  no league option to ban cuts (it would break every playbook)? _Recommend yes._
- **Q4.** A small extra injury chance for the cut defender? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1:** shown in the play design with a cut shape. **Q2:** the rusher is knocked over, staggered or just hindered.
  **Q3** yes, but no league option to ban cuts (it would affect every playbook). **Q4** yes.
