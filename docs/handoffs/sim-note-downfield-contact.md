# Sim note — downfield contact on vertical routes (route squeeze vs hand fighting)

_From the design session, 2026-11-16, for the session that owns `sim/`. Design only — no code was
changed. Ratings defined in [design/02-people.md](../design/02-people.md) (Coverage: **route squeeze**;
Receiving: **hand fighting**)._

## The football
A physical corner who gets his hands on a faster receiver and stays "in phase" (on his hip) through a go /
9 route can squeeze him toward the sideline. The receiver can't use his top-speed edge: he's being
pinned to the boundary and slowed by contact, and the throw has to fit a tight window against the
sideline. Today the sim only checks press vs release at the line (`press` / `release` in the rating
structs), so after the jam a faster receiver always runs away.

## Proposed model
1. **Only when in phase.** The contest exists only while the CB is within ~1 yd laterally and at or
   ahead of the receiver's hip on a vertical stem (go, fade, seam outside the numbers). If the receiver
   won the release cleanly or the CB was slow to turn (flip hips), he's out of phase and no route squeeze
   happens — so existing ratings decide whether it starts.
2. **Contact contest every ~0.5 s** while in phase: CB **route squeeze + strength + arm length / size** vs WR **hand
   fighting + strength + balance** (weights as data).
3. **CB wins:** the receiver's lateral room shrinks (his path is pushed toward the boundary, keeping him
   within N yards of the sideline), and his **top speed is capped at the CB's top speed (or the CB's speed rating − 1)
   while the CB is winning** (Rob, 2026-11-16) — a faster receiver can't pull away, and at −1 the CB
   gains a little. Which of the two (0 or −1) is a data setting; tune both. The pass window closes toward the sideline.
4. **WR wins:** he breaks contact or gets **on top** (stacked in front of the CB) at full speed; a speed
   edge then plays out normally. A large speed gap or several lost contests in a row should let him
   escape — physical corners neutralise speed often, not always.
5. **Flags as the cost.** Each won contest beyond 5 yards carries a small flag chance: **illegal contact or
   defensive holding** before the throw, **pass interference** once the ball is in the air; **set only by the CB's penalty proneness** (hidden rating; Rob, 2026-11-16 — aggression plays no part). Mutual hand fighting is let go. Use the rules-data penalty
   tables and the official-error setting.
6. **Same contest covers red-zone fades.**
6b. **Aggression at the press (impulsiveness tendency, see 02-people):** an aggressive CB goes all-out
   at the jam — a win is a bigger reroute (receiver's timing wrecked, CB in phase), a loss is a whiff
   (CB beaten off the line, out of phase, no route squeeze). Whether he wins still comes from press vs
   release; aggression only widens the outcomes.
7. **Grading hooks (Topic 7 G2):** a won route squeeze is a positive CB action, a won hand fight a positive WR
   action, weighted by depth and down.

## Data, not code
Contest interval, weights, speed-cap size, sideline pinning distance and flag chances should live in
data so they can be tuned with the tuning tools.
