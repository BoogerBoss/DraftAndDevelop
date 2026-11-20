# Position impact (DRAFT)

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). **Proposal #34 is not approved**: this run uses its recommended answers to
questions 1-7 as working assumptions (points margin as the headline, levels 60 / 90 / 99 from an even 75, fix the sim not the
overall, one value table, real WAR and pay as references judged on order, headline cells first, specialists included).
Management does not read these values until Rob approves #34._

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 2196 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| LE | rush 0 (left end) | 1.37 | -1.36 (0.32) | +3.45 (0.32) | +4.49 (0.32) | 64.9 |
| RE | rush 3 (right end) | 1.12 | -1.40 (0.32) | +2.48 (0.32) | +4.26 (0.32) | 63.8 |
| QB | QB | 1.00 | -2.45 (0.32) | +2.24 (0.31) | +3.73 (0.32) | 62.5 |
| HB | receiver 4 (the back) | 0.82 | -2.10 (0.31) | +1.65 (0.31) | +3.38 (0.32) | 60.5 |
| DT | rush 1 (tackle / nose) | 0.48 | -0.83 (0.32) | +1.17 (0.32) | +1.63 (0.31) | 56.1 |
| DT2 | rush 2 (tackle / nose) | 0.47 | -0.86 (0.32) | +1.00 (0.32) | +1.82 (0.32) | 56.9 |
| RG | line 3 (right guard) | 0.44 | -1.57 (0.32) | +1.16 (0.32) | +1.38 (0.32) | 55.3 |
| NICKEL | defender 2 (nickel) | 0.37 | -0.92 (0.31) | +0.77 (0.31) | +1.51 (0.31) | 56.0 |
| WR1 | receiver 0 (outside, boundary) | 0.35 | -0.63 (0.31) | +0.66 (0.31) | +1.52 (0.31) | 55.4 |
| S2 | defender 6 (safety, mostly box) | 0.28 | -0.52 (0.31) | +0.69 (0.31) | +0.94 (0.31) | 52.6 |
| RT | line 4 (right tackle) | 0.28 | -2.65 (0.32) | +0.71 (0.32) | +0.89 (0.32) | 53.2 |
| LG | line 1 (left guard) | 0.27 | -1.49 (0.31) | +0.68 (0.32) | +0.89 (0.32) | 52.8 |
| WR2 | receiver 3 (outside, boundary) | 0.26 | -0.33 (0.31) | +0.72 (0.30) | +0.77 (0.31) | 52.6 |
| SLOT | receiver 1 (slot WR, or the tight end's catching: 56% of his snaps are at TE) | 0.26 | -0.91 (0.32) | +0.54 (0.32) | +1.03 (0.32) | 54.2 |
| MIKE | defender 4 (Mike) | 0.26 | -1.10 (0.32) | +0.44 (0.31) | +1.18 (0.32) | 54.2 |
| LT | line 0 (left tackle) | 0.24 | -3.08 (0.32) | +0.34 (0.32) | +1.24 (0.32) | 54.1 |
| C | line 2 (centre) | 0.19 | -1.26 (0.31) | +0.52 (0.32) | +0.57 (0.32) | 52.0 |
| K | the kicker | 0.19 | -0.18 (0.21) | +0.47 (0.20) | +0.61 (0.22) | 53.0 |
| S1 | defender 5 (safety, mostly single-high) | 0.18 | -0.37 (0.29) | +0.05 (0.29) | +1.24 (0.30) | 54.7 |
| CB2 | defender 1 (outside corner) | 0.17 | -0.66 (0.29) | +0.18 (0.29) | +0.98 (0.30) | 54.0 |
| RET | the returner | 0.16 | -1.19 (0.24) | +0.34 (0.20) | +0.61 (0.22) | 53.0 |
| P | the punter | 0.10 | -0.39 (0.20) | +0.20 (0.21) | +0.44 (0.22) | 52.1 |
| CB1 | defender 0 (outside corner) | 0.08 | -1.33 (0.29) | +0.18 (0.29) | +0.26 (0.29) | 51.1 |
| TE | the tight ends' blocking (te_block) | 0.06 | -0.14 (0.28) | +0.05 (0.29) | +0.36 (0.29) | 51.6 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | 0.04 | +0.21 (0.11) | +0.15 (0.12) | +0.04 (0.13) | 50.6 |
| SAMWILL | backer 0 (Sam / Will, base package only) | 0.03 | -0.28 (0.27) | -0.15 (0.27) | +0.46 (0.27) | 51.9 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.30 points for, 20.17 against, 2.83 sacks allowed,
2.79 sacks made, 6.86 yards an attempt, 4.00 a carry, completion 66.2%, opponents 6.85 an attempt and 4.01 a carry, 1.15 turnovers, 1.19
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| LE | 21.29 | 16.67 | 2.74 | 5.32 | 6.86 | 4.02 | 66.1 | 6.93 | 3.57 | 1.17 | 1.09 |
| RE | 21.38 | 16.99 | 2.80 | 4.99 | 6.91 | 4.02 | 66.2 | 7.03 | 3.56 | 1.11 | 1.14 |
| QB | 24.08 | 20.22 | 2.45 | 2.80 | 7.81 | 4.00 | 69.4 | 6.85 | 4.04 | 1.09 | 1.16 |
| HB | 23.94 | 20.44 | 2.68 | 2.80 | 7.06 | 5.08 | 66.3 | 6.87 | 4.07 | 1.07 | 1.17 |
| DT | 20.51 | 18.76 | 2.76 | 3.08 | 6.88 | 4.00 | 66.2 | 6.87 | 3.53 | 1.20 | 1.18 |
| DT2 | 20.58 | 18.63 | 2.82 | 3.24 | 6.84 | 4.00 | 65.7 | 6.84 | 3.53 | 1.19 | 1.20 |
| RG | 21.85 | 20.35 | 2.64 | 2.82 | 6.89 | 4.38 | 66.4 | 6.86 | 4.03 | 1.18 | 1.16 |
| NICKEL | 20.77 | 19.13 | 2.77 | 2.95 | 6.87 | 4.02 | 66.0 | 6.56 | 4.00 | 1.16 | 1.24 |
| WR1 | 22.26 | 20.61 | 2.67 | 2.80 | 7.18 | 4.18 | 66.4 | 6.84 | 4.06 | 1.16 | 1.15 |
| S2 | 20.69 | 19.62 | 2.74 | 2.95 | 6.87 | 4.01 | 66.1 | 6.78 | 3.85 | 1.16 | 1.19 |
| RT | 21.40 | 20.39 | 2.54 | 2.81 | 6.81 | 4.29 | 65.9 | 6.87 | 4.07 | 1.18 | 1.15 |
| LG | 21.73 | 20.71 | 2.63 | 2.77 | 6.84 | 4.42 | 66.1 | 6.91 | 4.04 | 1.16 | 1.15 |
| WR2 | 21.41 | 20.52 | 2.72 | 2.82 | 7.06 | 4.13 | 66.4 | 6.88 | 4.01 | 1.14 | 1.19 |
| SLOT | 21.90 | 20.74 | 2.53 | 2.88 | 7.21 | 3.96 | 65.7 | 6.91 | 4.01 | 1.14 | 1.18 |
| MIKE | 20.77 | 19.47 | 2.79 | 2.84 | 6.91 | 4.02 | 66.2 | 6.70 | 3.79 | 1.17 | 1.17 |
| LT | 21.67 | 20.30 | 2.56 | 2.78 | 6.81 | 4.36 | 66.2 | 6.86 | 4.03 | 1.19 | 1.19 |
| C | 21.37 | 20.68 | 2.61 | 2.78 | 6.88 | 4.20 | 66.3 | 6.91 | 3.99 | 1.18 | 1.15 |
| K | 20.80 | 20.06 | 2.82 | 2.83 | 6.86 | 4.01 | 66.2 | 6.83 | 4.04 | 1.16 | 1.17 |
| S1 | 20.78 | 19.41 | 2.73 | 2.89 | 6.88 | 4.02 | 66.2 | 6.71 | 3.87 | 1.19 | 1.18 |
| CB2 | 20.88 | 19.77 | 2.79 | 2.87 | 6.85 | 4.03 | 66.2 | 6.72 | 4.01 | 1.14 | 1.20 |
| RET | 20.89 | 20.15 | 2.78 | 2.80 | 6.85 | 4.02 | 66.0 | 6.85 | 4.03 | 1.15 | 1.16 |
| P | 20.38 | 19.81 | 2.83 | 2.80 | 6.86 | 4.04 | 66.1 | 6.87 | 4.03 | 1.13 | 1.17 |
| CB1 | 20.33 | 19.94 | 2.81 | 2.76 | 6.84 | 4.05 | 66.1 | 6.78 | 4.00 | 1.19 | 1.25 |
| TE | 20.81 | 20.32 | 2.80 | 2.79 | 6.87 | 4.09 | 66.1 | 6.84 | 4.02 | 1.16 | 1.18 |
| FB | 20.38 | 20.21 | 2.83 | 2.79 | 6.86 | 4.03 | 66.2 | 6.85 | 4.03 | 1.17 | 1.18 |
| SAMWILL | 20.55 | 19.96 | 2.78 | 2.82 | 6.84 | 4.00 | 66.0 | 6.77 | 3.99 | 1.17 | 1.18 |

**The full engine against fast mode** (99, 3000 games a cell in fast mode):

| Slot | Full | Fast |
|---|---|---|
| QB | +3.73 (0.32) | +3.65 (0.31) |
| LT | +1.24 (0.32) | +0.71 (0.32) |
| LE | +4.49 (0.32) | +5.33 (0.32) |
| CB1 | +0.26 (0.29) | +0.73 (0.29) |
| HB | +3.38 (0.32) | +3.81 (0.32) |

**The slot-setter** (role weights from positions.json, mapped onto the sim's ratings by docs/handoffs/sim-integration-notes.md
section 2; every rating listed is set to the target, the rest stay 75):

| Slot | Role | Sim ratings set |
|---|---|---|
| QB | QB | arm, accuracy, decisions (every QB rating the sim keeps) |
| LT | LT | strength, footwork, technique, balance, anticipation, speed, power_moves (pass_block_power) |
| RT | RT | strength, footwork, technique, balance, anticipation, speed, power_moves (pass_block_power) |
| LG | LG | strength, footwork, technique, balance, anticipation, speed, power_moves (pass_block_power) |
| C | C | strength, footwork, technique, balance, anticipation, speed, power_moves (pass_block_power) |
| WR1 | Boundary | speed, hands, route_running, release, ball_tracking, ball_skills, anticipation |
| TE | Inline | strength, technique, footwork, anticipation |
| HB | HB | speed, elusiveness, balance, ball_security, break_tackle, trucking, vision, hands, anticipation, route_running |
| LE | Edge | finesse_moves, footwork (get_off), technique, speed, power_moves, strength, pursuit |
| RE | Edge | finesse_moves, footwork (get_off), technique, speed, power_moves, strength, pursuit |
| DT | DT | power_moves, strength, footwork, technique, finesse_moves, speed, anticipation, pursuit |
| MIKE | MIKE | tackling, play_recognition, block_shedding, pursuit, speed, anticipation, hit_power |
| CB1 | Outside | man_coverage, press, speed, ball_skills, anticipation, tackling |
| S1 | Single high | speed, play_recognition, anticipation, ball_skills, pursuit, tackling, man_coverage |
| K | K | power, accuracy |
| P | P | power, accuracy, hang |
| RG | RG | strength, footwork, technique, balance, anticipation, speed, power_moves (pass_block_power) |
| WR2 | Boundary | speed, hands, route_running, release, ball_tracking, ball_skills, anticipation |
| SLOT | Slot | route_running, hands, speed, anticipation, elusiveness, release, play_recognition, ball_security |
| FB | Fullback | strength, technique, footwork, anticipation |
| DT2 | DT | power_moves, strength, footwork, technique, finesse_moves, speed, anticipation, pursuit |
| SAMWILL | WILL | pursuit, tackling, speed, play_recognition, man_coverage, block_shedding |
| CB2 | Outside | man_coverage, press, speed, ball_skills, anticipation, tackling |
| NICKEL | Nickel | man_coverage, speed, anticipation, play_recognition, tackling, ball_skills |
| S2 | Box | tackling, block_shedding, pursuit, play_recognition, hit_power, speed, man_coverage |
| RET | Returner | speed, elusiveness, vision, ball_security |

<!-- findings -->
## Findings (sim session, 2026-11-20)

_Measured in the full engine on the sim at commit 851e554 (with the defensive packages, rulebook section 30), 3,000
games a cell (standard error about 0.32 points). A first run in fast mode (4,000 a cell, before the packages) gave
the same broad order; its full-engine spot checks showed fast mode understating the left tackle (+0.35 fast against
+2.28 full), which is why this run is the full engine's. Re-run the grid after any change to how a position plays
(#34 section 5)._

**The order** (value a point, QB = 1): left end 1.37, right end 1.12, **QB 1.00**, back 0.82, the defensive tackles
0.47-0.48, right guard 0.44, nickel 0.37, WR1 0.35, box safety 0.28, the tackles and left guard 0.24-0.28, the other
receivers 0.26, Mike 0.26, centre 0.19, kicker 0.19, single-high safety 0.18, CB2 0.17, returner 0.16, punter 0.10,
CB1 0.08; the tight ends' blocking, the fullback and the base linebacker about 0.

**As weak links** (a 60 instead of a 75): LT -3.1, RT -2.7, QB -2.5, back -2.1, RG -1.6, LG -1.5, right / left end
-1.4, CB1 -1.3, C -1.3, returner -1.2, Mike -1.1; everyone else under a point.

**Against the references** (real wins above replacement: QB 53, CB 27, S 25, WR 21, LB 10, Edge 7.5, OT 6, TE 5,
G 5, iDL 4, RB 3, C 2.5; real pay: QB, Edge, WR, DL, CB, OT):

| Watch item (#34 section 4) | Result |
|---|---|
| QB has the largest effect | **No**: both ends are above him (a 99 left end +4.5 a game, a 99 QB +3.7) |
| Tackles above guards and centre | **Only as weak links**: at 60 a tackle costs 2.7-3.1 points, a guard 1.5-1.6; at 99 a tackle gains 0.9-1.2, the right guard 1.4 |
| RB small but real | **No**: a 99 back is +3.4, close to the QB, playing 62% of the snaps |
| Pass rush and coverage matter | Pass rush yes (the ends first). Coverage **no**: the outside corners (0.08-0.17) are below the defensive tackles, the guards and the nickel |
| Kickers | Yes: kicker 0.19, punter 0.10, under the starting line slots except the centre |
| Fast mode matches the full engine | QB, back and the ends within about 2 standard errors; the left tackle and corner a little lower in fast mode (spot checks above; on the earlier code the tackle's gap was bigger) |

**Findings, with the likely causes** (not fixed: #34 Q3, Rob decides):
1. **The QB matters too little.** His three sim ratings (arm, accuracy, decisions) move the game less than one end.
   Likely: completions are decided mostly by separation and the catch contest, not placement (accuracy), and
   decisions mostly moves when he throws; the QB rating set is thin (pocket presence and throwing under pressure fold
   into these three).
2. **The back matters too much.** Every carrier rating at 99 makes him +3.4. Likely: the tackling model's miss and
   broken-tackle odds swing hard on the carrier's ratings, and he's the checkdown too. Real WAR puts the back near the
   bottom.
3. **Line play saturates at the top.** A tackle at 60 is a disaster, at 99 a little better than at 75: against an even
   75 rusher a 75 tackle already wins most reps, and the hand fight's counter odds cap (0.95). The ends gain the most
   from the same dice (their moves win more as they rise), so pass rush is worth more than protection.
4. **The secondary and receivers matter too little** (CB1 0.08, WR1 0.35; real WAR has CB, S, WR 2nd-4th). Likely: the
   separation model (route running against man coverage, the zone windows) moves little with ratings, and the QB
   spreads targets, so one player's rating reaches few throws. The two outside corners differ (0.08 / 0.17) inside
   their error.
5. **The tight end's blocking is worth nothing measurable**, and his catching is the slot receiver's (SLOT 0.26): the
   sim has no single tight-end player yet. The fullback and the base linebacker play too few snaps to show.
6. **The centre is low** (0.19; real C is low too) - his protection calls (pre_snap) aren't one of the sim ratings
   that move.

**The draft value table** is `data/players/position-values.json` (QB = 1; per slot `value` and the weak-link value).
With the findings above it would make edges the most expensive players in the league and corners almost free -
another reason it waits for Rob's decision on #34 and on which findings to fix first.
