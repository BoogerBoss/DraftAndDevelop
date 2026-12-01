# #37 Confirm archetypes — proposal

_Status: **parked 2026-11-28; play styles settled by #108 (approved 2026-11-30**: QB five kept, RB Pass-catching back and Between the tackles, LB Green dot, safety four styles, Edge keeps Outside linebacker; see 108-roles-review.md). Rob 2026-11-30: Q1 no (DL and Edge both keep Power rusher); Q3 already decided (types derived from the rolled traits, Balanced when none is close); Q4 yes (staff get the same personality types). **Done with #108.** Group 10b. Answers so far are below._

## What exists today
- **Play-style archetypes** (`positions.json`): "how he plays", the closest match of his ratings and tendencies,
  recalculated as he changes.
  | Group | Archetypes |
  |---|---|
  | QB | Pocket passer, Field general, Gunslinger, Scrambler, Dual threat |
  | RB | Power back, Elusive back, Receiving back, Workhorse back, Speed back (+ Every down back, Rob 2026-11-28) |
  | FB | Lead blocker, Receiving fullback, Short-yardage runner |
  | WR | Deep threat, Possession receiver, Route runner, Big body, YAC threat |
  | TE | Traditional TE, Pass catcher, Move TE |
  | OL | Road grader, Pass protector, Zone mover, Technician |
  | DL | Run stuffer, Penetrator, Power rusher |
  | Edge | Speed rusher, Power rusher, Edge setter, Outside linebacker |
  | LB | Run stopper, Coverage backer, Sideline chaser, Blitzer, Field general |
  | CB | Press man, Zone corner, Playmaker, Speed corner |
  | S | Centre fielder, Box safety, Big nickel, Split safety, Robber, Playmaker |
  | Specialists | Big leg, Accurate, Long snapper |
- **Personality archetypes** (`personality.json`): 12 labels from the 9 traits: Captain, Professional, Grinder,
  Competitor, Mentor, Mercenary, Diva, Hothead, Free spirit, Coaster, Locker-room cancer, Steady (the neutral one).
  **Today each is a generation recipe:** a new player draws an archetype first by weight, his traits are rolled
  around its profile, and the label is then recalculated from his traits.

## The design
1. **Each name used once.** Three play-style names are shared by two groups:
   | Shared name | Keep | Rename |
   |---|---|---|
   | Field general | QB | LB → **Signal caller** |
   | Playmaker | CB | S → **Takeaway artist** |
   | Power rusher | Edge | DL → **Bull rusher** |
2. **Names that aren't styles:**
   - Edge **Outside linebacker** stays (Rob 2026-11-28).
   - Specialists: **Accurate** becomes **Precision kicker**. **Long snapper** is a position, so it gets no
     archetype; add **Directional punter** (placement over distance).
3. **Personality archetypes are derived, never a recipe** (the backlog's rule):
   - The generator rolls the 9 traits directly (#2's stacked rolls), with the mild links between traits from #27
     (for example, work ethic and professionalism tend to go together).
   - The label is always the closest profile to his current traits, or Steady when none is close.
   - How often each label appears then **emerges** from the rolls. The soak checks that it stays near today's mix,
     and the generator's links get tuned, not the labels.
4. **Coaches and everyone else (#27):** staff carry the same 9 traits, so they get the **same 12 labels**, derived
   the same way. A retired player keeps his label into coaching.
5. **Display:** both labels sit on the person page (#71): the play style under the position, the personality word in
   the header. Why? names the traits behind the label.

## Soak checks
- Every play-style archetype appears in each group; no group has one archetype above about 50 %.
- The personality label mix stays within a few points of today's weights. About 10 % are Steady; Locker-room
  cancer stays rare (about 2 %).

## Build notes
Rename the five labels in `positions.json`; drop the long-snapper archetype; add Directional punter. Remove
`weight` and the draw-first step from `personality.json` (profiles stay as label targets); add the trait links to
the generator. Migrate saves (labels are recalculated anyway).

## Questions for Rob
- **Q1.** The renames: LB Signal caller, S Takeaway artist, DL Bull rusher? _Recommend yes._
- ~~Q2~~ settled: Big leg and Accurate for kickers and punters (Rob 2026-11-28).
- **Q3.** Personality labels derived from the rolled traits, with no recipe? _Recommend yes: it's the backlog's
  rule._
- **Q4.** The same 12 personality labels for coaches and staff? _Recommend yes._

## Rob's answers (2026-11-28, partial)
- **Average players stay Steady:** keep the 0.55 threshold; balanced players are not fitted into archetypes.
- **Personality renames:** Captain → **Natural leader**; Hothead → **Wildcard**; Locker-room cancer → **Me first**.
- **Named "personality types"** (not archetypes). Anyone close to no type is **Balanced** (was Steady).
- **Seven new types, all in:** Loyalist (loyalty 18, financial ambition 6) · Showman (media 17, competitiveness 15,
  coachability 12) · Stubborn (coachability 4, professionalism 14, work ethic 14) · **Hungry** (was "Chip on his
  shoulder", renamed: competitiveness 17, resilience 17, ego 6) · Student (coachability 18, professionalism 14,
  ego 6) · Sensitive (resilience 4, coachability 14, ego 6) · Private (media 3, ego 5). 18 types plus Balanced.
- **Display:** on his card, placement to be decided; likely **above the personality ratings** as a quick overview.
- "Aggressive" stays a tendency, not a personality type.
- **Play-style changes (Rob 2026-11-28):**
  - QB **Scrambler → Extender:** leaves the pocket to make throws (throw on the run 3, agility 2, *scramble* 2,
    anticipation 2, speed 1). **Dual threat** leaves it to run (speed 3, acceleration 2, vision 2, break tackle 1,
    *scramble* 3, throw on the run 1).
  - WR **Possession receiver → Possession**; **Big body → Contested catch**.
  - Edge **Outside linebacker stays** (not Hybrid edge).
  - LB **Blitzer removed**.
  - RB **Every down back added:** solid at everything (elusiveness, power, stamina, pass catching), with no one area
    standing out. He matches when the four areas sit close together; how high they sit sets his overall, so the
    low end is a balanced back and the high end a well-rounded stud. Power, Elusive, Receiving, Workhorse and
    Speed back stay for the backs who lean one way.
  - **Play styles sit alongside roles** (not a replacement): the role is his job and grade (#26); the play style is
    a display label for how he does it.
  - CB **replaced** by five coverage styles (no new ratings; each is a different mix of the coverage group, body and
    mind):
    | Style | Weights |
    |---|---|
    | **Press man corner** | press 3, man coverage 3, flip hips 2, route squeeze 2, strength 1 |
    | **Off man corner** | man coverage 3, coverage footwork 3, anticipation 2, flip hips −2, press −1 (plays off because he can't flip his hips) |
    | **Cover 2 corner** | zone coverage 3, press 2, tackling 2, play recognition 2, flip hips −1 (jams, sits in the flat, supports the run) |
    | **Cover 3 corner** | zone coverage 3, anticipation 2, route squeeze 2, jumping reach 2, pass breakups 2, press −1 (plays off with hips open, reads and squeezes routes in the deep third, wins the ball in the air; no speed, Rob) |
    | **Cover 4 corner** | zone coverage 3, man coverage 2, anticipation 2, play recognition 2 (quarters: reads and matches routes) |
    Zone corner, Playmaker and Speed corner go.
  - S **Playmaker stays** (no Takeaway artist): CB no longer uses the name, so it's unique.
  - Specialists: **Big leg** and **Accurate** only, for both kickers and punters. No Precision kicker, no Directional
    punter, no long-snapper style.
