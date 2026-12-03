# #148 Play-selection screen (3D game) — proposal

_Status: **proposed 2026-12-03**, written from Rob's scope answers the same day. Rob: #148 is the **3D game's
playbook for selecting a play** (not the management screens). Unreal UI (the 3d session), reading #138's plays as
data and #139's defensive calls; the "Why?" pop-up text from the play data. Every number is a placeholder._

## The screen (offence; the defence mirrors it)
Shown over the 3D field between plays. Our own look, not modelled on another game's call screen.
**Diagrams are the main element** (Rob 2026-12-03: the first mockup's were far too small): each play's diagram
takes most of its card, three across the screen in both the coordinator's calls and the browse grid, with a legend
(route, option branch dashed, block with a bar end, motion as a zigzag, ball carrier and check-release, read order
1 2 3). Text under each diagram is kept to name, formation and personnel, and the reason or sub prompt.

1. **Situation bar** (top): down and distance, field position, quarter and clock, score, the **play clock** (keeps
   running; an optional setting pauses it).
2. **Coordinator's calls** (opens by default; Rob Q1): your offensive coordinator's **suggested plays** for this
   situation (about 3, from #97's in-game reads and #147's caller table, shaped by his tendencies). Each shows:
   - the play's diagram, name, formation and personnel;
   - **why he suggests it**, one line ("They've sat in two-high on 3rd down all game") — his read, so it can be wrong
     (fog as #97);
   - **a substitution prompt** when one helps ("Slot receiver tired: sub in the backup for 3 plays") with a
     **one-button confirm** that makes the sub for that many plays and swaps back after (Rob Q3).
   Nothing else sits beside a play (Rob Q3).
3. **Browse** (one press away; Rob Q1): **by formation** (formation → its plays) or **by concept** (concept family →
   its plays across formations), plus **filters**: run, quick pass, dropback, play-action, screen, shot, RPO.
4. **Favourites / your order** (Rob Q5): a short favourites list, or your own playbook order, **set any time from the
   management side** (game planning or the playbook screen); the call screen shows it as a tab.
5. **Every play's diagram calls out every variable** (Rob Q2): routes **with their option branches**, blocks and the
   protection, motion and shifts, the play-action fake, the back's check-release; drawn from #138's play format, so
   any play added to the data draws itself.
6. **The "?" pop-up** (Rob Q2): one button on any play opens what it is, in plain words, each part with its
   **definition, positives and negatives**:
   - the **concept** (what it's built to do, what it beats, what beats it);
   - each **route** and its option branch (when it breaks which way);
   - the **blocking**: run scheme or protection (who's responsible for whom, how many rushers it handles);
   - **motion**, the fake, any RPO read.
   The text lives with the play data (written once per concept, route, block scheme and protection; plays reuse it).
7. **Coordinator calling for you** (Rob Q7): when you've handed calling to him, his pick shows briefly; you can
   override it before the snap; an **on-screen toggle** turns the brief display off so play goes straight to the next
   snap.

## Defence (Rob Q6)
The same screen for defensive calls: the **defensive coordinator's calls** first (front, coverage, pressure) with his
one-line reason and any sub prompt (a fresh pass rusher for 3 plays, a dime back on 3rd and long); browse by **front**
or by **coverage and pressure family**, with filters (man, zone, match, pressure, prevent); the diagram calls out
every variable (each player's drop or man assignment, who rushes and through which lane, the disguise shown before
the snap and the rotation after); the "?" pop-up explains the coverage, the front, the pressure, with positives and
negatives; favourites and order from the management side.

## Controls
Controller and mouse and keyboard (Rob Q5). A quick path: the first suggestion is one press; favourites one tab.

## Interactions
#138 plays as data (diagrams, branches, the pop-up text) · #139 defensive calls · #97 in-game reads (suggestions and
reasons) · #147 caller table · #95 coach tendencies · #98 checks and hot routes · substitutions and fatigue (#32) ·
game planning (favourites, order) · #149 pre-play visuals (what the field shows after the call) · #24 wording.

## Questions for Rob
- **Q1.** The layout as in the mockup: situation bar, coordinator's calls open by default (about 3), browse by
  formation or concept with filters, favourites / your order as a tab? _Recommend yes._
- **Q2.** The "?" text written once per concept, route, blocking scheme, protection and coverage in the play data,
  reused by every play? _Recommend yes._
- **Q3.** The sub prompt's "for x plays" swaps the player back automatically afterwards? _Recommend yes._
- **Q4.** The defence mirrors it: browse by front or by coverage and pressure family? _Recommend yes._
