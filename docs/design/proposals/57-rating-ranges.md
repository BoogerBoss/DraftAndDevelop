# #57 Rating ranges by position — proposal

_Status: **approved 2026-11-29** (Rob). **Open:** the ranges for the non-speed physical ratings (Q4's research
pass), to be added here for Rob's review before they're built. Group 10b. Every number is a placeholder to tune._

## What exists today
- **Every rating has the same ceiling at every position.** The generator puts each physical rating on the position's
  bell curve (`positions.json` `physical`: a starter's centre, e.g. speed CB 91, TE 78, OL 55), moves it by talent
  and body, adds noise (sd 8, with 5 % standouts at double), squeezes anything above **90** by half, and clamps to
  **1–99**. Potentials can reach 99 too. Nothing stops a tight end's speed reaching 99.
- **The ratings have no real-world scale.** Speed isn't tied to a 40 time, so "a 99 tight end ran at speed 99" can't
  be checked against anything. The combine reports no times today, although #38 now uses measurables as news.
- **The centres already imply a scale.** Matching them to real starters' 40s (CB ~4.45 at 91, OL ~5.15 at 55, TE ~4.70
  at 78, RB ~4.50 at 89) gives about **5 speed points per 0.1 seconds**.
- The research for speed exists (`docs/research/position-profiles-and-pressure.md`: combine 40s by position, means
  and spreads). The other measurables don't have a research pass yet.

## The idea
Give the physical ratings **one real scale** (a 40 time for speed, and so on), then set **each position's range on
that scale** from real measurables: a typical starter, an elite (the best few at the position) and a freak ceiling.
Above elite, odds get steeply smaller; past the ceiling, almost never. A 99 tight end becomes a great tight end, not
a tight end with a cornerback's legs.

## The design
1. **One scale for speed** (from today's centres, so nothing shifts):

   | Speed | 99 | 95 | 90 | 85 | 80 | 75 | 70 | 65 | 60 | 55 | 50 |
   |---|---|---|---|---|---|---|---|---|---|---|---|
   | 40 time | 4.29 or faster | 4.37 | 4.47 | 4.57 | 4.67 | 4.76 | 4.86 | 4.96 | 5.06 | 5.16 | 5.25 |

   The combine and pro days report his 40 from this scale, with a small day-to-day wobble (±0.03), so "4.38 at the
   combine" means something and matches his rating.
2. **Speed range by position** (elite = about the best 2–3 % at the position; ceiling = the fastest ever, rounded):
   | Position | Typical starter | Elite | Ceiling |
   |---|---|---|---|
   | QB | 4.90 (68) | 4.50 (89) | 4.34 (97) |
   | RB | 4.50 (89) | 4.35 (96) | 4.24 (99) |
   | FB | 4.70 (78) | 4.55 (86) | 4.45 (91) |
   | WR | 4.45 (91) | 4.32 (98) | 4.22 (99) |
   | TE | 4.70 (78) | 4.50 (89) | 4.39 (94) |
   | OL | 5.15 (55) | 4.90 (68) | 4.72 (77) |
   | DL | 4.95 (65) | 4.75 (76) | 4.62 (82) |
   | Edge | 4.65 (81) | 4.48 (89) | 4.39 (94) |
   | LB | 4.65 (81) | 4.50 (89) | 4.38 (95) |
   | CB | 4.45 (91) | 4.32 (98) | 4.22 (99) |
   | S | 4.52 (87) | 4.38 (95) | 4.28 (99) |

   So the best tight end's speed is about 89–94, the best guard's about 68–77.
3. **Odds, not walls** (the backlog's rule):
   - The generator's squeeze starts at **the position's elite**, not at 90 for everyone.
   - Between elite and the ceiling, a rating is rare: about 1 in 50 players at the position.
   - Past the ceiling: about 1 in 1,000, and by no more than 3 points (a true freak).
   - **Potentials follow the same rule**, so growth can't carry a player far past his position's range.
4. **The other physical ratings, the same method** (each gets its real measurable and a range by position):
   - acceleration: the 10-yard split;
   - agility and change of direction: the 3-cone and short shuttle;
   - strength: the bench press reps and play strength;
   - jumping reach: vertical and broad jump, with his height and arms.

   Balance, stamina, toughness and recovery have no combine number; they get a typical, elite and ceiling by
   position, set from the soak rather than from real measurables.
5. **Skill ratings:** no new walls. Off-position skills already sit low (they're generated around 34); only a few
   that make no sense off position get a ceiling (Rob 2026-11-29): **arm strength outside QB about 85** (a former
   college quarterback playing receiver); **kick and punt power outside K and P about 70** (an emergency kicker, not
   a real one). Past them, the same odds as point 3. This stops a "99 everything" player without touching normal
   players.
6. **Where it's used:**
   - player generation (#2) and growth caps (potentials);
   - the editors (a slider shows the position's typical, elite and ceiling marks);
   - #34's grid, which raises a slot only to its position's elite profile;
   - scouting reports: measurables shown in real units (40, splits, jumps, bench).
7. **Players who change position** keep their ratings. A safety moved to linebacker is simply fast for a
   linebacker; the ranges only limit how ratings are generated and grow.

## Soak checks
- No generated or grown player is past his position's ceiling except the rare freak rate.
- Each position's elite share is about 2–3 %; the top speed at each position across 20 seasons sits near the ceiling.
- Combine 40 means and spreads by position match the research within a few hundredths.
- No change to today's typical starters (the centres don't move).

## Interactions
#2 generation · progression caps · #34 grid · #38 combine news · #36 scouting reports · editors · the sim's speed
(`sprint_speed`), which reads the same rating.

## Not in scope
Changing the sim's movement model. One note for the sim: it turns speed into sprint speed as 7.8 + 0.02 × speed m/s
(9.8 m/s at 99, 8.9 m/s at 55), a narrower spread than real players (about 10 m/s for the fastest, 8 m/s for
linemen). Once the scale is set, the sim session can decide whether to widen it.

## Build notes
Add the speed scale and the per-position typical, elite and ceiling for each physical rating to `positions.json`;
replace the global `highSqueeze.from` 90 with the position's elite, and add the ceiling odds to generation and
potentials. Add the measurables (40, splits, jumps, bench) to the combine and pro-day sources. A research pass for the
non-speed measurables by position.

## Questions for Rob
- **Q1** yes: one speed scale, 99 at 4.29 or faster, from today's centres.
- **Q2** yes: the speed ranges by position, to tune in the soak.
- **Q3** yes: about 1 in 50 past elite; about 1 in 1,000 past the ceiling, by at most 3.
- **Q4** yes: a research pass for the other measurables.
- **Q5** yes, 10 higher than first proposed: arm strength outside QB about 85; kick and punt power outside K and P
  about 70.
