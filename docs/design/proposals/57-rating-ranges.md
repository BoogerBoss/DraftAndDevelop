# #57 Rating ranges by position — proposal

_Status: **approved 2026-11-29** (Rob). Non-speed ranges added 2026-11-29 (points 8–14) for Rob's review. Group 10b. Every number is a placeholder to tune._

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
> **Speed: superseded 2026-12-06 in the Person Bible** (speed entry, Part 12 speed roll). One straight scale,
> 0.0195 s a point, 99 = 4.22; new typical / elite / ceiling per position checked against combine 40s, with tackles,
> guard/centers, LB and Edge, and specialists separate. Points 1 and 2 below are the old version.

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
   - strength: no drill sets it; the bench press is shown only, made from strength and body weight (table below);
   - jumping reach: the vertical; the broad jump is shown only, and height and arms stay out of it (point 12).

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

## The other physical ratings (Rob 2026-11-29; research: docs/research/measurables-by-position.md)
8. **Which drill sets which rating:**
   | Drill | Rating | How |
   |---|---|---|
   | 40-yard dash | Speed | sets the scale (point 1) |
   | 10-yard split | Acceleration | sets the scale: 10 points per 0.1 s, 1.53 = 90, 99 at 1.44 |
   | 3-cone | Agility | sets the scale: 3 points per 0.1 s, 6.89 = 88, 99 at 6.53 |
   | Short shuttle | Change of direction | sets the scale: about 4.8 points per 0.1 s, 4.69 = 58, 99 at 3.84 (headroom, like the vertical) |
   | Vertical jump | Jumping reach | sets the scale: 4 points per inch, 99 at 42.5 in (Rob Q5 a) |
   | Broad jump | shown only | made from **acceleration and jumping reach** (Rob), plus body and a little noise |
   | Bench press | shown only | made from **strength and body weight**; long arms cost reps (Rob Q2) |

   The combine and pro days report every drill in real units from these, with a small day-to-day wobble.
9. **Agility and change of direction centres follow the drills** (Rob Q1 a): QBs, TEs, FBs and LBs test close to
   RBs and WRs, so their centres rise. Changes from today's centres:
   - agility: QB 70→83, FB 68→77, TE 72→81, LB 76→82, S 82→87, DL 66→69, Edge 76→78, RB 88→86;
   - change of direction: QB 68→78, TE 70→76, FB 66→75, LB 74→79, DL 60→64, Edge 72→73, RB 87→80, WR 85→82, CB 89→86, S 82→84;
   - acceleration (the split's scale, Rob 2026-12-03 proposal review): QB 72→79, RB 91→87, FB 76→77, TE 79→82, DL 76→73, Edge 85→80, S 87→88 (WR, OL, LB, CB unchanged);
   - jumping reach (the vertical's scale): WR 82→75, TE 74→67, CB 82→76, Edge 70→65, DL 58→53, RB 74→71, QB 60→58, S 78→76, FB 60→64.

   **The sim reads these ratings,** so the sim session needs the new centres. Overall targets are re-tuned in the
   soak so starters keep their overall.
10. **Ranges** (time or inches, rating in brackets; "99+" = past 99 on the scale, so 99 with the ceiling odds; "~" =
    estimated, no best-ever on record; DL typical blends DT and Edge):

    **Acceleration (10-yard split; typical follows the drill's scale, Rob 2026-12-03)** · **Superseded 2026-12-06**
    by the Person Bible (acceleration entry, Part 12 acceleration roll): 0.01 s a point with 99 = 1.40, new ranges.

    | Position | Typical | Elite | Ceiling |
    |---|---|---|---|
    | QB | 1.64 (79) | 1.51 (92) | ~1.47 (96) |
    | RB | 1.56 (87) | 1.46 (97) | 1.4 (99+) |
    | FB | 1.66 (77) | 1.55 (88) | ~1.51 (92) |
    | WR | 1.54 (89) | 1.46 (97) | 1.43 (99+) |
    | TE | 1.61 (82) | 1.51 (92) | ~1.47 (96) |
    | OL | 1.77 (66) | 1.66 (77) | ~1.62 (81) |
    | DL | 1.7 (73) | 1.62 (81) | 1.59 (84) |
    | Edge | 1.63 (80) | 1.54 (89) | ~1.5 (93) |
    | LB | 1.59 (84) | 1.5 (93) | ~1.46 (97) |
    | CB | 1.53 (90) | 1.46 (97) | ~1.42 (99+) |
    | S | 1.55 (88) | 1.46 (97) | ~1.42 (99+) |

    **Agility (3-cone)** · **Superseded 2026-12-07** by the Person Bible: agility is renamed **quickness** and tied to
    the **short shuttle** (0.02 s a point, 99 = 3.81, new ranges); the 3-cone goes to change of direction.

    | Position | Typical | Elite | Ceiling |
    |---|---|---|---|
    | QB | 7.07 (83) | 6.75 (92) | 6.55 (98) |
    | RB | 6.97 (86) | 6.69 (94) | 6.5 (99+) |
    | FB | 7.24 (77) | 6.81 (90) | 6.73 (93) |
    | WR | 6.93 (87) | 6.59 (97) | 6.42 (99+) |
    | TE | 7.11 (81) | 6.81 (90) | 6.72 (93) |
    | OL | 7.75 (62) | 7.31 (75) | 7.06 (83) |
    | DL | 7.53 (69) | 7.19 (79) | 7.07 (83) |
    | Edge | 7.23 (78) | 6.88 (88) | 6.73 (93) |
    | LB | 7.09 (82) | 6.73 (93) | 6.64 (96) |
    | CB | 6.89 (88) | 6.55 (98) | 6.28 (99+) |
    | S | 6.91 (87) | 6.58 (97) | 6.47 (99+) |

    **Change of direction (short shuttle)** · **Superseded 2026-12-07** by the Person Bible: change of direction is tied
    to the **3-cone** (3 points per 0.1 s, 99 = 6.42, new ranges); the shuttle goes to quickness.

    | Position | Typical | Elite | Ceiling |
    |---|---|---|---|
    | QB | 4.28 (78) | 4.05 (89) | 3.98 (92) |
    | RB | 4.24 (80) | 4.02 (90) | 3.93 (95) |
    | FB | 4.33 (75) | 4.05 (89) | 4.03 (90) |
    | WR | 4.2 (82) | 3.94 (94) | 3.81 (99+) |
    | TE | 4.32 (76) | 4.09 (87) | 4.01 (91) |
    | OL | 4.69 (58) | 4.4 (72) | 4.14 (85) |
    | DL | 4.56 (64) | 4.27 (78) | 4.12 (86) |
    | Edge | 4.38 (73) | 4.08 (87) | 4.0 (91) |
    | LB | 4.25 (79) | 4.0 (91) | 3.96 (93) |
    | CB | 4.12 (86) | 3.89 (97) | 3.82 (99+) |
    | S | 4.15 (84) | 3.9 (96) | 3.81 (99+) |

    **Jumping reach (vertical)** · **Superseded 2026-12-07** by the Person Bible (jumping: 2 points per inch, 99 = 45 in, new ranges).

    | Position | Typical | Elite | Ceiling |
    |---|---|---|---|
    | QB | 32.2 (58) | 37.5 (79) | 40.5 (91) |
    | RB | 35.6 (71) | 41.0 (93) | 43.0 (99+) |
    | FB | 33.7 (64) | 40.0 (89) | 41.0 (93) |
    | WR | 36.6 (75) | 41.5 (95) | 45.0 (99+) |
    | TE | 34.6 (67) | 39.5 (87) | 45.5 (99+) |
    | OL | 29.0 (45) | 34.5 (67) | 38.5 (83) |
    | DL | 31.0 (53) | 35.0 (69) | 37.0 (77) |
    | Edge | 34.0 (65) | 40.0 (89) | 42.0 (97) |
    | LB | 35.3 (70) | 41.0 (93) | 43.5 (99+) |
    | CB | 36.8 (76) | 42.0 (97) | 45.0 (99+) |
    | S | 36.8 (76) | 41.5 (95) | 44.0 (99+) |
11. **No drill: strength, balance, stamina, toughness, recovery.** (**Strength superseded 2026-12-07** by the Person Bible: bench-based, rating = reps + 56; balance ruled the same day.) Ranges in rating terms only: typical = today's
    centre, **elite about +10, ceiling about +15** (never past 99 except the freak odds), tuned in the soak. Strength
    elite: OL and DL about 98, FB 92, Edge 90, TE and LB 86, RB 80, S 78, QB 75, WR 70, CB 68. Scouts read balance,
    stamina, toughness and recovery from tape and medicals.
12. **Height and arms** stay out of jumping reach (Rob Q4): jumping reach is explosiveness; the sim adds his height and
    arm length when he goes up for the ball. A note for the sim session. _Ruled 2026-12-06 in person-bible.md (height:
    top reach = 0.82 × height + arm length + his jump; jumping reach renamed jumping)._

13. **How common elite is** (Rob 2026-11-29): elite stays the **best 2.5 %** at a position. For WR speed that's
    about 5–7 at 98+, about 12 at 97+ and about 30 at 95+ league-wide at a time; 99 is a freak about every other
    season.
14. **Athleticism is only lightly tied to talent** (Rob 2026-11-29): talent lifts the physical ratings by **0.2** a
    point (`physicalPerTalent`, today 0.55). Fast players lean a little better, but about 1 in 5 of the fastest WRs is
    a below-average player and about 1 in 4 is a top-10 % one (today: 1 in 25 and 1 in 2). Speed alone still counts
    for about 10 % of a WR's overall. Elite in speed, acceleration and agility at once: about one WR every 12 seasons;
    elite in two of the three: about one at a time. The overall targets are re-tuned in the soak.
## Soak checks
- No generated or grown player is past his position's ceiling except the rare freak rate.
- Each position's elite share is about 2–3 %; the top speed at each position across 20 seasons sits near the ceiling.
- Combine 40 means and spreads by position match the research within a few hundredths.
- Starters keep their overall after the re-tuning (point 9's centres move; the overall targets follow).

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
- **Research answers (2026-11-29):** Q1 (a) raise agility and change-of-direction centres to the drills; Q2 bench
  made from strength and weight; Q3 jumping reach tied to the vertical; Q4 height and arms added by the sim; Q5 (a)
  the vertical's headroom scale; broad jump made from acceleration and jumping reach. Q7 elite stays the best 2.5 %;
  Q8 a light talent link (0.2).
- **Q5** yes, 10 higher than first proposed: arm strength outside QB about 85; kick and punt power outside K and P
  about 70.
