# Position impact

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every watch item below passes (#34 Q8): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +5.17; the next, HB, +2.44 (half the QB: +2.59) | yes |
| A 99 tackle above a 99 guard | tackles +0.99 / +0.36 (mean +0.67), guards +0.57 / +0.46 (mean +0.52) | yes |
| RB small but real: a 99 back below a 99 WR, above nothing | back +2.44, outside receivers +0.98 / -0.40 (mean +0.29) | **no** |
| Edge and CB above interior DL and LB | ends +1.17, outside corners +0.47; defensive tackles +0.83, Mike +1.25 (means) | **no** |
| A 99 kicker below every starting OL slot | kicker +0.05, punter +0.02; the lowest starting lineman -0.01 | **no** |
| A 99 TE clearly beats a 60 TE | tight end +1.41 at 99, -0.85 at 60 (gap 2.26) | yes |

Also reported (not judged): Sam / Will (base package) +0.40 at 99, -0.14 at 60; fullback -0.27 at 99, +0.08 at 60.

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 1936 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| QB | QB | 1.00 | -7.23 (0.32) | +3.24 (0.32) | +5.17 (0.32) | 67.4 |
| HB | receiver 4 (the back) | 0.38 | -1.49 (0.31) | +0.94 (0.32) | +2.44 (0.33) | 58.5 |
| LE | rush 0 (left end) | 0.30 | -1.75 (0.31) | +0.86 (0.32) | +1.73 (0.32) | 57.5 |
| WR1 | receiver 0 (outside, boundary) | 0.29 | -1.12 (0.31) | +1.25 (0.32) | +0.98 (0.31) | 54.5 |
| TE | the tight end (Team::tight_end, and te_block for his blocking) | 0.25 | -0.85 (0.31) | +0.74 (0.32) | +1.41 (0.32) | 56.5 |
| NICKEL | defender 2 (nickel) | 0.24 | -1.61 (0.31) | +1.00 (0.31) | +0.85 (0.30) | 54.4 |
| MIKE | defender 4 (Mike) | 0.23 | -1.43 (0.30) | +0.71 (0.31) | +1.25 (0.32) | 55.6 |
| LT | line 0 (left tackle) | 0.19 | -1.91 (0.32) | +0.61 (0.32) | +0.99 (0.32) | 54.1 |
| DT2 | rush 2 (tackle / nose) | 0.16 | -1.16 (0.32) | +0.41 (0.31) | +0.95 (0.31) | 54.8 |
| S1 | defender 5 (safety, mostly single-high) | 0.14 | -0.83 (0.29) | +0.38 (0.29) | +0.86 (0.29) | 53.6 |
| CB1 | defender 0 (outside corner) | 0.13 | -1.08 (0.30) | +0.43 (0.29) | +0.69 (0.29) | 53.7 |
| S2 | defender 6 (safety, mostly box) | 0.13 | -1.32 (0.30) | +0.36 (0.31) | +0.76 (0.30) | 53.4 |
| DT | rush 1 (tackle / nose) | 0.12 | -0.90 (0.32) | +0.34 (0.32) | +0.70 (0.31) | 53.6 |
| RT | line 4 (right tackle) | 0.09 | -1.11 (0.31) | +0.38 (0.32) | +0.36 (0.32) | 51.3 |
| RG | line 3 (right guard) | 0.09 | -0.96 (0.32) | +0.31 (0.32) | +0.46 (0.32) | 51.8 |
| LG | line 1 (left guard) | 0.08 | -0.97 (0.32) | +0.19 (0.33) | +0.57 (0.31) | 52.7 |
| RE | rush 3 (right end) | 0.07 | -0.77 (0.31) | +0.06 (0.32) | +0.61 (0.32) | 53.6 |
| SLOT | receiver 1 (the left slot receiver; the tight end takes his spot when he lines up left) | 0.07 | -0.14 (0.32) | -0.08 (0.31) | +0.82 (0.31) | 53.6 |
| CB2 | defender 1 (outside corner) | 0.06 | -0.83 (0.30) | +0.22 (0.29) | +0.25 (0.30) | 52.0 |
| SAMWILL | backer 0 (Sam / Will, base package only) | 0.03 | -0.14 (0.26) | -0.05 (0.28) | +0.40 (0.28) | 52.5 |
| P | the punter | 0.01 | -1.04 (0.21) | +0.06 (0.21) | +0.02 (0.22) | 51.2 |
| WR2 | receiver 3 (outside, boundary) | 0.01 | -0.46 (0.31) | +0.29 (0.31) | -0.40 (0.32) | 49.9 |
| K | the kicker | -0.03 | -0.69 (0.20) | -0.24 (0.20) | +0.05 (0.22) | 51.7 |
| C | line 2 (centre) | -0.04 | -0.76 (0.31) | -0.25 (0.31) | -0.01 (0.32) | 51.0 |
| RET | the returner | -0.04 | -0.66 (0.23) | -0.30 (0.19) | +0.04 (0.22) | 51.0 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | -0.05 | +0.08 (0.10) | -0.14 (0.12) | -0.27 (0.13) | 50.6 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.41 points for, 20.03 against, 3.08 sacks allowed,
3.05 sacks made, 7.04 yards an attempt, 3.93 a carry, completion 66.9%, opponents 6.96 an attempt and 3.93 a carry, 1.22 turnovers, 1.22
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 25.11 | 19.56 | 2.20 | 3.16 | 7.94 | 3.90 | 70.8 | 6.95 | 4.00 | 0.94 | 1.26 |
| HB | 22.81 | 20.00 | 2.99 | 3.07 | 7.11 | 4.62 | 66.8 | 6.95 | 3.94 | 1.13 | 1.28 |
| LE | 20.66 | 18.56 | 3.11 | 4.31 | 7.01 | 3.96 | 66.6 | 7.09 | 3.72 | 1.24 | 1.18 |
| WR1 | 21.98 | 20.62 | 3.02 | 3.07 | 7.35 | 4.08 | 66.5 | 6.96 | 3.96 | 1.26 | 1.23 |
| TE | 22.47 | 20.69 | 2.79 | 3.06 | 7.46 | 4.04 | 66.9 | 6.98 | 3.96 | 1.24 | 1.26 |
| NICKEL | 20.35 | 19.12 | 3.11 | 3.35 | 7.01 | 3.89 | 66.6 | 6.75 | 3.96 | 1.25 | 1.26 |
| MIKE | 20.38 | 18.76 | 3.07 | 3.13 | 7.01 | 3.92 | 66.6 | 6.76 | 3.69 | 1.25 | 1.20 |
| LT | 21.68 | 20.32 | 3.14 | 3.09 | 7.17 | 4.12 | 67.1 | 6.98 | 3.97 | 1.20 | 1.25 |
| DT2 | 20.63 | 19.30 | 3.04 | 3.25 | 6.97 | 3.95 | 66.4 | 6.93 | 3.67 | 1.23 | 1.24 |
| S1 | 20.45 | 19.22 | 3.00 | 3.12 | 6.96 | 3.97 | 66.6 | 6.82 | 3.79 | 1.21 | 1.24 |
| CB1 | 20.52 | 19.46 | 3.06 | 3.10 | 7.01 | 3.95 | 66.5 | 6.79 | 3.91 | 1.27 | 1.30 |
| S2 | 20.44 | 19.30 | 3.06 | 3.17 | 6.99 | 3.93 | 66.4 | 6.91 | 3.77 | 1.21 | 1.31 |
| DT | 20.49 | 19.41 | 3.06 | 3.23 | 7.00 | 3.95 | 66.6 | 6.97 | 3.68 | 1.22 | 1.22 |
| RT | 21.23 | 20.49 | 3.28 | 3.12 | 7.09 | 4.14 | 66.2 | 6.98 | 3.97 | 1.24 | 1.26 |
| RG | 20.95 | 20.12 | 2.98 | 3.05 | 6.94 | 4.17 | 66.6 | 6.97 | 3.96 | 1.24 | 1.21 |
| LG | 21.03 | 20.09 | 3.01 | 3.09 | 6.96 | 4.18 | 66.2 | 6.91 | 3.97 | 1.25 | 1.22 |
| RE | 20.24 | 19.25 | 3.11 | 3.94 | 6.93 | 3.96 | 66.4 | 7.21 | 3.70 | 1.22 | 1.19 |
| SLOT | 21.32 | 20.13 | 2.90 | 3.16 | 7.23 | 3.91 | 65.9 | 6.93 | 3.95 | 1.24 | 1.24 |
| CB2 | 20.27 | 19.65 | 3.10 | 3.06 | 6.99 | 3.97 | 66.3 | 6.83 | 3.92 | 1.23 | 1.27 |
| SAMWILL | 20.55 | 19.78 | 3.14 | 3.15 | 6.99 | 3.99 | 66.5 | 6.90 | 3.90 | 1.21 | 1.23 |
| P | 20.20 | 19.80 | 3.05 | 3.10 | 7.01 | 3.96 | 66.7 | 7.01 | 3.92 | 1.23 | 1.22 |
| WR2 | 20.50 | 20.52 | 3.11 | 3.07 | 6.99 | 4.06 | 66.7 | 6.93 | 3.98 | 1.23 | 1.25 |
| K | 20.83 | 20.40 | 3.04 | 3.05 | 7.03 | 3.94 | 66.6 | 6.98 | 3.93 | 1.23 | 1.21 |
| C | 20.76 | 20.40 | 2.95 | 3.08 | 6.99 | 4.08 | 66.6 | 6.93 | 3.99 | 1.22 | 1.19 |
| RET | 20.64 | 20.23 | 3.11 | 3.03 | 6.98 | 3.97 | 66.7 | 7.01 | 3.90 | 1.22 | 1.22 |
| FB | 20.26 | 20.15 | 3.07 | 3.05 | 7.02 | 3.92 | 66.6 | 6.97 | 3.91 | 1.23 | 1.23 |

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
| TE | Inline | route_running, hands, speed, release, ball_skills, anticipation; blocking strength, technique, footwork, anticipation |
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

| Slot | step 0: 99 / 60 (value) | step 1: 99 / 60 (value) | step 2: 99 / 60 (value) | step 2b: 99 / 60 (value) | step 3: 99 / 60 (value) | step 4: 99 / 60 (value) |
|---|---|---|---|---|---|---|
| QB | +3.7 / -2.5 (1.00) | +6.3 / -7.0 (1.00) | +6.3 / -7.1 (1.00) | +4.9 / -6.6 (1.00) | +5.1 / -6.6 (1.00) | +5.2 / -7.2 (1.00) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.0 (0.54) | +3.6 / -2.1 (0.49) | +3.9 / -2.4 (0.71) | +2.2 / -1.8 (0.42) | +2.4 / -1.5 (0.38) |
| LE | +4.5 / -1.4 (1.37) | +4.7 / -1.0 (0.82) | +5.0 / -0.8 (0.85) | +4.8 / -1.3 (1.06) | +4.7 / -1.2 (0.96) | +1.7 / -1.8 (0.30) |
| WR1 | +1.5 / -0.6 (0.35) | +0.9 / -0.7 (0.14) | +1.8 / -0.9 (0.24) | +1.4 / -0.9 (0.42) | +1.4 / -0.8 (0.41) | +1.0 / -1.1 (0.29) |
| TE | +0.4 / -0.1 (0.06) | -0.0 / -0.6 (0.02) | -0.1 / +0.1 (-0.02) | +1.6 / -0.8 (0.32) | +1.8 / -0.5 (0.35) | +1.4 / -0.8 (0.25) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.5 / -0.5 (0.24) | +1.4 / -1.0 (0.18) | +1.4 / -1.9 (0.28) | +1.1 / -1.4 (0.25) | +0.8 / -1.6 (0.24) |
| MIKE | +1.2 / -1.1 (0.26) | +1.8 / -0.6 (0.21) | +2.0 / -1.1 (0.29) | +1.4 / -1.1 (0.31) | +1.5 / -1.1 (0.24) | +1.2 / -1.4 (0.23) |
| LT | +1.2 / -3.1 (0.24) | +1.1 / -2.7 (0.17) | +1.2 / -2.8 (0.18) | +1.5 / -2.5 (0.30) | +1.3 / -2.6 (0.21) | +1.0 / -1.9 (0.19) |
| DT2 | +1.8 / -0.9 (0.47) | +2.5 / -0.8 (0.31) | +2.5 / -0.7 (0.30) | +2.2 / -1.2 (0.50) | +2.1 / -0.9 (0.41) | +0.9 / -1.2 (0.16) |
| S1 | +1.2 / -0.4 (0.18) | +0.6 / -0.8 (0.13) | +0.9 / -0.9 (0.14) | +1.0 / -0.4 (0.19) | +0.9 / -0.6 (0.12) | +0.9 / -0.8 (0.14) |
| CB1 | +0.3 / -1.3 (0.07) | +0.7 / -1.3 (0.05) | +0.4 / -1.0 (0.07) | +0.6 / -0.9 (0.13) | +0.6 / -1.0 (0.11) | +0.7 / -1.1 (0.13) |
| S2 | +0.9 / -0.5 (0.28) | +1.1 / -0.8 (0.13) | +1.0 / -0.8 (0.15) | +1.8 / -0.9 (0.29) | +1.0 / -1.2 (0.14) | +0.8 / -1.3 (0.13) |
| DT | +1.6 / -0.8 (0.48) | +2.4 / -0.5 (0.28) | +2.1 / -0.9 (0.29) | +1.8 / -0.7 (0.40) | +2.2 / -1.2 (0.32) | +0.7 / -0.9 (0.12) |
| RT | +0.9 / -2.6 (0.28) | +1.5 / -2.4 (0.22) | +1.4 / -2.9 (0.22) | +0.7 / -2.6 (0.14) | +0.3 / -2.1 (0.14) | +0.4 / -1.1 (0.09) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.3 (0.14) | +1.3 / -1.4 (0.16) | +1.1 / -1.4 (0.26) | +1.3 / -1.4 (0.28) | +0.5 / -1.0 (0.09) |
| LG | +0.9 / -1.5 (0.27) | +1.1 / -1.4 (0.12) | +1.2 / -1.1 (0.20) | +0.9 / -1.2 (0.22) | +1.0 / -1.6 (0.19) | +0.6 / -1.0 (0.08) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -0.8 (0.60) | +4.1 / -0.9 (0.59) | +3.8 / -1.1 (0.71) | +3.9 / -1.2 (0.76) | +0.6 / -0.8 (0.07) |
| SLOT | +1.0 / -0.9 (0.26) | +0.6 / -0.5 (0.11) | +1.1 / -0.7 (0.18) | +1.0 / -0.2 (0.20) | +1.0 / -0.1 (0.16) | +0.8 / -0.1 (0.07) |
| CB2 | +1.0 / -0.7 (0.17) | +0.5 / -0.7 (0.11) | +0.6 / -0.5 (0.05) | +0.9 / -1.1 (0.17) | +0.5 / -0.8 (0.11) | +0.2 / -0.8 (0.06) |
| SAMWILL | +0.5 / -0.3 (0.03) | +0.0 / -0.2 (0.00) | +0.3 / -0.2 (0.02) | -0.2 / -0.7 (-0.04) | +0.1 / -0.6 (-0.03) | +0.4 / -0.1 (0.03) |
| P | +0.4 / -0.4 (0.10) | +0.4 / -0.5 (0.04) | +0.2 / -0.4 (0.02) | +0.2 / -0.4 (0.04) | +0.3 / -0.4 (0.06) | +0.0 / -1.0 (0.01) |
| WR2 | +0.8 / -0.3 (0.26) | +0.9 / -0.2 (0.15) | +1.1 / -0.3 (0.12) | -0.6 / -0.4 (0.06) | +0.1 / -0.3 (0.10) | -0.4 / -0.5 (0.01) |
| K | +0.6 / -0.2 (0.19) | +0.6 / -0.5 (0.09) | +0.4 / -0.1 (0.09) | +0.4 / -0.3 (0.10) | +0.4 / -0.4 (0.08) | +0.1 / -0.7 (-0.03) |
| C | +0.6 / -1.3 (0.19) | +0.8 / -1.1 (0.13) | +0.9 / -0.9 (0.15) | +0.7 / -0.7 (0.14) | +0.8 / -1.3 (0.14) | -0.0 / -0.8 (-0.04) |
| RET | +0.6 / -1.2 (0.16) | +0.8 / -1.1 (0.12) | +0.5 / -0.8 (0.04) | +0.5 / -0.5 (0.09) | +0.2 / -0.9 (0.02) | +0.0 / -0.7 (-0.04) |
| FB | +0.0 / +0.2 (0.04) | +0.0 / -0.1 (-0.01) | +0.2 / -0.1 (0.02) | -0.2 / -0.1 (-0.07) | -0.1 / +0.1 (-0.04) | -0.3 / +0.1 (-0.05) |


**Step 1 (the quarterback).** Pocket presence became its own rating; decisions now cost a poor reader interceptions
(blind reads of the help defender) and judge windows worse; accuracy places the ball away from the nearest defender
and a poor passer misses by more. A 99 QB went from +3.7 to +6.3 points a game, a 60 QB from -2.5 to -7.0: he now
leads every slot. Still failing: the left end (+4.7) is above half the QB (#34: no slot within half of him); the
back (+3.9) is above WR1 (+0.9); the corners (+0.5 / +0.7) are below the defensive tackles (+2.4 / +2.5); a 99
tackle (+1.1 / +1.5) is only level with a 99 guard (+1.1); the kicker (+0.6) is level with the centre (+0.8).
League (400 games): 21.8 points a team (20.8 before).

**Step 2 (separation).** The QB leans his read to his best receiver and gives him a tighter window; the receiver's
ball skills fight the defender's in contested catches; route running and release beat man and press more; the cover
man's hip turn, break reaction and reaction lag spread wider with his ratings. A 99 WR1 went from +0.9 to +1.8. The
corners didn't move (+0.4 / +0.6): per throw a 99 corner holds his man to 6.5 yards a target (8.5 at 60), but he is
the nearest man on only ~7% of throws because the sim's concepts throw mostly to the slots and the back (outside
receivers ~22% of targets, NFL ~40%). Rob approved retuning the reads for that (step 2b). Watch items unchanged:
QB lead, back below WR and edge/corner above DT/LB fail. League (400 games): 21.4 points a team.

**Step 2b (where the passes go; Rob approved 2026-11-20).** The nickel's linebacker now lines up over the tight end
(he was always on the right, so the QB read right 60-70% of the time); a new concept, outs, and a call mix that
favours the concepts read first to the outside receivers; the checkdown waits 1.5 s; **the tight end became a
player** (`Team::tight_end`), so the TE cell now sets his receiving and his blocking. Targets: outside receivers 34%
(NFL ~36%; was 22%), slots and tight ends 44% (~45%), the back 22% (~19%); a 99 WR1 draws 23% (top NFL WR1s
23-30%). The tight end now passes his new watch item (+1.6 at 99, -0.8 at 60). The QB fell from +6.3 to +4.9: with
fewer deep throws in the mix, accuracy is worth less (+2.3 at 99, was +3.5) while decisions gained (+2.3). WR1
+1.4; WR2 is flat (-0.6 at 99, inside two standard errors of zero: his targets rise from 18% to 22% but his yards a
target barely move). Corners +0.6 / +0.9. Still failing: the QB lead (the left end +4.8 against the QB's +4.9), the
back below WR, the edge and corners above DT and LB. League (400 games): 21.1 points.

**Step 3 (the back).** Measured first: a 99 back's +4.0 came from his power ratings (+2.0), speed (+1.3) and
elusiveness (+0.5). In the tackling model every carrier term is now x0.4 and every tackler term x1.3, both around 75
(even ratings play the same). A 99 back +2.2 (was +3.9; 4.7 a carry, was 5.0), a 60 back -1.8; most of what's left
is his speed. He's still above the outside receivers' mean (+0.7: WR1 +1.4, WR2 +0.1). The right tackle came in at
+0.3 (2b: +0.7, inside the noise of 0.3), which turns "tackle above guard" and "kicker below every lineman" to
failing - both are the line's, step 4. League (400 games): 22.0 points, 4.07 a carry.

**Step 4 (the line).** The counter weighs technique and the move's skill equally; line play reads its ratings at
75 + 0.6 x (rating - 75) and strength's force spread is halved (the one-on-one was a cliff: one rating tier took an
average blocker from losing 25% of reps to 70%); chips and slides follow each edge's mismatch over his tackle. The
QB's slip chance went 0.15 -> 0.19 to hold sacks at 2.76. The left end went from +4.7 to +1.7, the right end from
+3.9 to +0.6, the defensive tackles from ~+2.1 to ~+0.8; the left tackle +1.0, right tackle +0.4, guards +0.5 / +0.6,
the centre about 0 (a 60 tackle now costs 1.9 / 1.1, was 2.6 / 2.1). League (400 games): 21.9 points.

**Where the watch items stand after step 4** (the table at the top of this report): the QB leads with nobody within
half of him (passes; the back is next at +2.4), a 99 tackle beats a 99 guard (passes), a 99 tight end clearly beats a
60 one (passes). Failing: the back above the outside receivers (+2.4 against WR1 +1.0 and a flat WR2), the ends and
corners above the interior line and linebackers (ends +1.2, corners +0.5, the Mike +1.2), and the kicker below every
starting lineman (both about 0 - Rob: leave it, report it). The right end (+0.6) sits well under the left (+1.7):
the help now follows the mismatch, and the right side draws more of it in the base protections. The values file stays
**pending**; management keeps today's values.
