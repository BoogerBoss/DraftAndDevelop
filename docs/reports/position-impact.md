# Position impact

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every watch item below passes (#34 Q8): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +6.35; the next, LE, +4.73 (half the QB: +3.17) | **no** |
| A 99 tackle above a 99 guard | tackles +1.14 / +1.50 (mean +1.32), guards +1.05 / +1.06 (mean +1.06) | yes |
| RB small but real: a 99 back below a 99 WR, above nothing | back +3.92, outside receivers +0.95 / +0.90 (mean +0.93) | **no** |
| Edge and CB above interior DL and LB | ends +4.27, outside corners +0.60; defensive tackles +2.44, Mike +1.75 (means) | **no** |
| A 99 kicker below every starting OL slot | kicker +0.64, punter +0.41; the lowest starting lineman +0.76 | yes |

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 1953 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| QB | QB | 1.00 | -7.04 (0.32) | +4.07 (0.31) | +6.35 (0.31) | 70.5 |
| LE | rush 0 (left end) | 0.82 | -1.01 (0.32) | +3.67 (0.32) | +4.73 (0.31) | 65.1 |
| RE | rush 3 (right end) | 0.60 | -0.75 (0.31) | +2.46 (0.31) | +3.80 (0.31) | 62.0 |
| HB | receiver 4 (the back) | 0.54 | -1.99 (0.32) | +1.87 (0.31) | +3.92 (0.32) | 61.3 |
| DT2 | rush 2 (tackle / nose) | 0.31 | -0.80 (0.32) | +0.92 (0.32) | +2.51 (0.31) | 58.4 |
| DT | rush 1 (tackle / nose) | 0.28 | -0.47 (0.31) | +0.80 (0.31) | +2.38 (0.32) | 58.1 |
| NICKEL | defender 2 (nickel) | 0.24 | -0.48 (0.31) | +0.96 (0.31) | +1.51 (0.31) | 54.9 |
| RT | line 4 (right tackle) | 0.22 | -2.35 (0.32) | +0.83 (0.32) | +1.50 (0.32) | 55.1 |
| MIKE | defender 4 (Mike) | 0.21 | -0.57 (0.31) | +0.58 (0.31) | +1.75 (0.31) | 55.4 |
| LT | line 0 (left tackle) | 0.17 | -2.74 (0.32) | +0.69 (0.32) | +1.14 (0.32) | 53.4 |
| WR2 | receiver 3 (outside, boundary) | 0.15 | -0.17 (0.31) | +0.65 (0.31) | +0.90 (0.31) | 53.1 |
| WR1 | receiver 0 (outside, boundary) | 0.14 | -0.71 (0.31) | +0.56 (0.32) | +0.95 (0.31) | 53.1 |
| RG | line 3 (right guard) | 0.14 | -1.30 (0.32) | +0.47 (0.32) | +1.06 (0.31) | 53.3 |
| C | line 2 (centre) | 0.13 | -1.07 (0.31) | +0.60 (0.32) | +0.76 (0.32) | 51.7 |
| S2 | defender 6 (safety, mostly box) | 0.13 | -0.83 (0.31) | +0.35 (0.31) | +1.13 (0.30) | 53.9 |
| S1 | defender 5 (safety, mostly single-high) | 0.13 | -0.80 (0.29) | +0.69 (0.28) | +0.57 (0.29) | 52.0 |
| LG | line 1 (left guard) | 0.12 | -1.36 (0.31) | +0.34 (0.32) | +1.05 (0.32) | 52.6 |
| RET | the returner | 0.12 | -1.11 (0.24) | +0.45 (0.19) | +0.82 (0.23) | 52.1 |
| SLOT | receiver 1 (slot WR, or the tight end's catching: 56% of his snaps are at TE) | 0.11 | -0.53 (0.32) | +0.56 (0.32) | +0.56 (0.32) | 52.2 |
| CB2 | defender 1 (outside corner) | 0.11 | -0.69 (0.28) | +0.54 (0.29) | +0.54 (0.29) | 51.5 |
| K | the kicker | 0.09 | -0.45 (0.21) | +0.31 (0.21) | +0.64 (0.22) | 52.6 |
| CB1 | defender 0 (outside corner) | 0.05 | -1.29 (0.29) | +0.01 (0.29) | +0.66 (0.29) | 52.7 |
| P | the punter | 0.04 | -0.49 (0.21) | +0.04 (0.21) | +0.41 (0.22) | 50.9 |
| TE | the tight ends' blocking (te_block) | 0.02 | -0.56 (0.28) | +0.17 (0.29) | -0.03 (0.30) | 50.8 |
| SAMWILL | backer 0 (Sam / Will, base package only) | 0.00 | -0.18 (0.27) | -0.01 (0.28) | +0.04 (0.28) | 50.0 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | -0.01 | -0.14 (0.11) | -0.07 (0.12) | +0.00 (0.13) | 50.3 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.23 points for, 20.18 against, 2.82 sacks allowed,
2.80 sacks made, 6.76 yards an attempt, 4.00 a carry, completion 65.5%, opponents 6.77 an attempt and 4.01 a carry, 1.22 turnovers, 1.26
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 25.79 | 19.38 | 2.03 | 2.82 | 7.98 | 3.98 | 70.0 | 6.70 | 4.09 | 0.91 | 1.24 |
| LE | 21.11 | 16.33 | 2.75 | 5.31 | 6.75 | 3.98 | 65.4 | 6.80 | 3.59 | 1.23 | 1.20 |
| RE | 21.07 | 17.22 | 2.73 | 4.90 | 6.74 | 4.01 | 65.4 | 6.88 | 3.60 | 1.27 | 1.20 |
| HB | 23.89 | 19.91 | 2.69 | 2.87 | 7.00 | 5.00 | 65.7 | 6.73 | 4.03 | 1.17 | 1.27 |
| DT2 | 20.86 | 18.30 | 2.75 | 3.23 | 6.76 | 3.99 | 65.4 | 6.74 | 3.50 | 1.27 | 1.27 |
| DT | 20.89 | 18.46 | 2.75 | 3.10 | 6.80 | 4.01 | 65.7 | 6.70 | 3.55 | 1.26 | 1.25 |
| NICKEL | 20.48 | 18.92 | 2.74 | 3.00 | 6.80 | 3.99 | 65.7 | 6.48 | 4.00 | 1.28 | 1.27 |
| RT | 21.61 | 20.06 | 2.50 | 2.83 | 6.75 | 4.29 | 65.4 | 6.70 | 4.03 | 1.25 | 1.28 |
| MIKE | 20.54 | 18.74 | 2.77 | 2.93 | 6.76 | 3.99 | 65.7 | 6.57 | 3.75 | 1.23 | 1.30 |
| LT | 21.25 | 20.05 | 2.52 | 2.75 | 6.71 | 4.34 | 65.7 | 6.77 | 4.00 | 1.27 | 1.25 |
| WR2 | 21.32 | 20.37 | 2.75 | 2.82 | 6.93 | 4.15 | 65.7 | 6.75 | 4.03 | 1.26 | 1.27 |
| WR1 | 21.50 | 20.50 | 2.77 | 2.82 | 7.04 | 4.18 | 65.6 | 6.78 | 4.03 | 1.29 | 1.23 |
| RG | 21.22 | 20.11 | 2.58 | 2.82 | 6.70 | 4.37 | 65.6 | 6.76 | 4.01 | 1.27 | 1.24 |
| C | 21.00 | 20.19 | 2.62 | 2.78 | 6.75 | 4.24 | 65.6 | 6.70 | 4.03 | 1.29 | 1.23 |
| S2 | 20.40 | 19.22 | 2.75 | 2.92 | 6.73 | 4.00 | 65.5 | 6.62 | 3.87 | 1.23 | 1.22 |
| S1 | 19.92 | 19.30 | 2.76 | 2.81 | 6.76 | 4.06 | 65.6 | 6.56 | 3.85 | 1.24 | 1.27 |
| LG | 21.10 | 20.00 | 2.66 | 2.80 | 6.68 | 4.41 | 65.3 | 6.72 | 4.07 | 1.27 | 1.23 |
| RET | 20.69 | 19.82 | 2.81 | 2.81 | 6.78 | 4.01 | 65.4 | 6.74 | 4.06 | 1.22 | 1.25 |
| SLOT | 21.21 | 20.60 | 2.61 | 2.89 | 7.00 | 3.96 | 64.8 | 6.74 | 4.01 | 1.24 | 1.26 |
| CB2 | 20.11 | 19.52 | 2.78 | 2.85 | 6.77 | 4.03 | 65.5 | 6.61 | 3.98 | 1.24 | 1.28 |
| K | 20.60 | 19.91 | 2.83 | 2.83 | 6.77 | 3.97 | 65.4 | 6.69 | 4.04 | 1.27 | 1.27 |
| CB1 | 20.30 | 19.59 | 2.78 | 2.81 | 6.79 | 4.01 | 65.6 | 6.65 | 3.97 | 1.25 | 1.30 |
| P | 20.13 | 19.67 | 2.80 | 2.80 | 6.75 | 4.01 | 65.3 | 6.72 | 4.03 | 1.21 | 1.27 |
| TE | 20.34 | 20.32 | 2.83 | 2.73 | 6.73 | 4.10 | 65.4 | 6.74 | 4.04 | 1.24 | 1.24 |
| SAMWILL | 20.02 | 19.92 | 2.78 | 2.80 | 6.75 | 3.99 | 65.5 | 6.69 | 4.00 | 1.25 | 1.24 |
| FB | 20.17 | 20.12 | 2.84 | 2.81 | 6.75 | 4.02 | 65.5 | 6.77 | 4.02 | 1.21 | 1.24 |

**The slot-setter** (role weights from positions.json, mapped onto the sim's ratings by docs/handoffs/sim-integration-notes.md
section 2; every rating listed is set to the target, the rest stay 75):

| Slot | Role | Sim ratings set |
|---|---|---|
| QB | QB | arm, accuracy, decisions, pocket (every QB rating the sim keeps) |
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
## The fix pass (#34 approved 2026-11-20; sim session)

Rob's order: the QB, then separation, then the back, then the line, the full-engine grid re-run after each step
(3,000 paired games a cell, standard error about 0.3 points). Each cell: points a game at 99 / at 60 against an even
team, and in brackets the value a rating point with QB = 1. Step 0 is the first (draft) run at commit 851e554. The
tables above this section are the latest run. What each step changed is in docs/rulebook.md section 31; the choices
are in docs/handoffs/sim-34-inferences.md.

| Slot | step 0: 99 / 60 (value) | step 1: 99 / 60 (value) |
|---|---|---|
| QB | +3.7 / -2.5 (1.00) | +6.3 / -7.0 (1.00) |
| LE | +4.5 / -1.4 (1.37) | +4.7 / -1.0 (0.82) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -0.8 (0.60) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.0 (0.54) |
| DT2 | +1.8 / -0.9 (0.47) | +2.5 / -0.8 (0.31) |
| DT | +1.6 / -0.8 (0.48) | +2.4 / -0.5 (0.28) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.5 / -0.5 (0.24) |
| RT | +0.9 / -2.6 (0.28) | +1.5 / -2.4 (0.22) |
| MIKE | +1.2 / -1.1 (0.26) | +1.8 / -0.6 (0.21) |
| LT | +1.2 / -3.1 (0.24) | +1.1 / -2.7 (0.17) |
| WR2 | +0.8 / -0.3 (0.26) | +0.9 / -0.2 (0.15) |
| WR1 | +1.5 / -0.6 (0.35) | +0.9 / -0.7 (0.14) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.3 (0.14) |
| C | +0.6 / -1.3 (0.19) | +0.8 / -1.1 (0.13) |
| S2 | +0.9 / -0.5 (0.28) | +1.1 / -0.8 (0.13) |
| S1 | +1.2 / -0.4 (0.18) | +0.6 / -0.8 (0.13) |
| LG | +0.9 / -1.5 (0.27) | +1.1 / -1.4 (0.12) |
| RET | +0.6 / -1.2 (0.16) | +0.8 / -1.1 (0.12) |
| SLOT | +1.0 / -0.9 (0.26) | +0.6 / -0.5 (0.11) |
| CB2 | +1.0 / -0.7 (0.17) | +0.5 / -0.7 (0.11) |
| K | +0.6 / -0.2 (0.19) | +0.6 / -0.5 (0.09) |
| CB1 | +0.3 / -1.3 (0.07) | +0.7 / -1.3 (0.05) |
| P | +0.4 / -0.4 (0.10) | +0.4 / -0.5 (0.04) |
| TE | +0.4 / -0.1 (0.06) | -0.0 / -0.6 (0.02) |
| SAMWILL | +0.5 / -0.3 (0.03) | +0.0 / -0.2 (0.00) |
| FB | +0.0 / +0.2 (0.04) | +0.0 / -0.1 (-0.01) |


**Step 1 (the quarterback).** Pocket presence became its own rating; decisions now cost a poor reader interceptions
(blind reads of the help defender) and judge windows worse; accuracy places the ball away from the nearest defender
and a poor passer misses by more. A 99 QB went from +3.7 to +6.3 points a game, a 60 QB from -2.5 to -7.0: he now
leads every slot. Still failing: the left end (+4.7) is above half the QB (#34: no slot within half of him); the
back (+3.9) is above WR1 (+0.9); the corners (+0.5 / +0.7) are below the defensive tackles (+2.4 / +2.5); a 99
tackle (+1.1 / +1.5) is only level with a 99 guard (+1.1); the kicker (+0.6) is level with the centre (+0.8).
League (400 games): 21.8 points a team (20.8 before).
