# Position impact

_Generated 2026-11-21 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every judged watch item below passes (#34 Q8; the kicker and the corners are reported only, Rob 2026-11-21): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +5.48; the next, TE, +2.81 (half the QB: +2.74) | **no** |
| A 99 tackle above a 99 guard | tackles +0.70 / +0.18 (mean +0.44), guards +0.55 / +0.96 (mean +0.76) | **no** |
| RB small in the middle, big at the top: well below the QB, average near replacement, 99 clearly more | back +2.37 at 99 (half the QB +2.74); an average back over the bench back (skills 68, speed 63) +1.37; outside receivers' mean +1.22 | **no** |
| Edge above interior DL and LB | ends +2.50; defensive tackles +1.41, Mike +1.21 (means) | yes |
| CB above interior DL and LB (reported: Rob accepted the miss against the Mike) | outside corners +0.78; defensive tackles +1.41, Mike +1.21 (means) | **no** |
| A 99 kicker below every starting OL slot (reported: Rob, leave it) | kicker +0.43, punter +0.55; the lowest starting lineman +0.18 | **no** |
| A 99 TE clearly beats a 60 TE | tight end +2.81 at 99, -0.62 at 60 (gap 3.43) | yes |

Also reported (not judged): Sam / Will (base package) +1.38 at 99, -0.02 at 60; fullback +0.14 at 99, +0.13 at 60.

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 2432 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| QB | QB | 1.00 | -6.89 (0.32) | +3.74 (0.31) | +5.48 (0.31) | 66.7 |
| TE | the tight end (Team::tight_end, and te_block for his blocking) | 0.47 | -0.62 (0.31) | +1.59 (0.31) | +2.81 (0.32) | 59.2 |
| RE | rush 3 (right end) | 0.44 | -0.50 (0.32) | +1.63 (0.32) | +2.45 (0.32) | 56.0 |
| LE | rush 0 (left end) | 0.44 | -0.80 (0.32) | +1.54 (0.31) | +2.55 (0.32) | 58.0 |
| HB | receiver 4 (the back) | 0.36 | -1.59 (0.32) | +1.08 (0.32) | +2.37 (0.32) | 56.4 |
| NICKEL | defender 2 (nickel) | 0.35 | -1.00 (0.32) | +1.29 (0.31) | +1.93 (0.31) | 55.0 |
| MIKE | defender 4 (Mike) | 0.30 | -0.88 (0.31) | +1.40 (0.31) | +1.21 (0.31) | 53.6 |
| CB2 | defender 1 (outside corner) | 0.26 | +0.11 (0.29) | +1.33 (0.31) | +0.82 (0.31) | 52.4 |
| STC | the special teams coordinator (CoachingContext::st_coach) | 0.25 | -0.13 (0.27) | +0.88 (0.26) | +1.46 (0.28) | 54.2 |
| SAMWILL | backer 0 (Sam / Will, base package only) | 0.25 | -0.02 (0.28) | +0.93 (0.32) | +1.38 (0.31) | 53.6 |
| STBLK | special teams 2 (a return blocker's ratings) | 0.22 | +0.39 (0.23) | +0.70 (0.23) | +1.45 (0.25) | 54.6 |
| S2 | defender 6 (safety, mostly box) | 0.22 | -0.47 (0.30) | +0.90 (0.32) | +1.12 (0.32) | 54.1 |
| DT | rush 1 (tackle / nose) | 0.22 | -0.85 (0.32) | +0.53 (0.32) | +1.72 (0.31) | 55.4 |
| DT2 | rush 2 (tackle / nose) | 0.22 | -0.51 (0.32) | +0.86 (0.31) | +1.11 (0.31) | 53.0 |
| WR1 | receiver 0 (outside, boundary) | 0.22 | -0.19 (0.31) | +0.68 (0.32) | +1.39 (0.32) | 53.9 |
| WR2 | receiver 3 (outside, boundary) | 0.21 | +0.25 (0.31) | +0.83 (0.32) | +1.05 (0.32) | 52.4 |
| S1 | defender 5 (safety, mostly single-high) | 0.20 | -0.31 (0.30) | +0.74 (0.31) | +1.16 (0.30) | 52.7 |
| GUNNER | special teams 0 (a gunner's ratings) | 0.19 | -0.14 (0.25) | +0.68 (0.22) | +1.13 (0.24) | 54.0 |
| SLOT | receiver 1 (the left slot receiver; the tight end takes his spot when he lines up left) | 0.18 | -0.13 (0.31) | +0.68 (0.32) | +0.98 (0.31) | 52.2 |
| LT | line 0 (left tackle) | 0.18 | -2.00 (0.32) | +0.85 (0.32) | +0.70 (0.32) | 52.1 |
| STCOV | special teams 1 (a coverer's ratings) | 0.18 | -0.13 (0.25) | +0.51 (0.22) | +1.19 (0.24) | 54.5 |
| CB1 | defender 0 (outside corner) | 0.16 | -0.46 (0.29) | +0.68 (0.31) | +0.74 (0.31) | 51.9 |
| C | line 2 (centre) | 0.15 | -0.44 (0.31) | +0.59 (0.31) | +0.79 (0.32) | 51.8 |
| RG | line 3 (right guard) | 0.14 | -0.38 (0.32) | +0.40 (0.32) | +0.96 (0.32) | 52.5 |
| LG | line 1 (left guard) | 0.12 | -0.86 (0.31) | +0.53 (0.32) | +0.55 (0.33) | 51.2 |
| P | the punter | 0.11 | +0.23 (0.21) | +0.42 (0.22) | +0.55 (0.23) | 51.0 |
| K | the kicker | 0.09 | -0.14 (0.23) | +0.39 (0.22) | +0.43 (0.24) | 50.3 |
| RT | line 4 (right tackle) | 0.09 | -2.03 (0.32) | +0.51 (0.32) | +0.18 (0.32) | 50.0 |
| RET | the returner | 0.05 | -1.03 (0.26) | -0.07 (0.23) | +0.72 (0.25) | 51.8 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | 0.04 | +0.13 (0.12) | +0.17 (0.12) | +0.14 (0.13) | 49.8 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 22.04 points for, 22.23 against, 2.78 sacks allowed,
2.77 sacks made, 7.16 yards an attempt, 4.08 a carry, completion 66.7%, opponents 7.16 an attempt and 4.09 a carry, 1.24 turnovers, 1.26
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 26.75 | 21.46 | 2.00 | 2.83 | 8.20 | 4.01 | 70.8 | 7.19 | 4.18 | 0.90 | 1.24 |
| TE | 23.71 | 21.09 | 2.56 | 2.88 | 7.51 | 4.14 | 67.8 | 7.13 | 4.10 | 1.20 | 1.27 |
| RE | 22.44 | 20.18 | 2.84 | 3.83 | 7.20 | 4.13 | 67.1 | 7.26 | 3.84 | 1.26 | 1.21 |
| LE | 22.43 | 20.07 | 2.77 | 3.75 | 7.17 | 4.12 | 67.0 | 7.20 | 3.83 | 1.26 | 1.21 |
| HB | 23.82 | 21.64 | 2.73 | 2.81 | 7.35 | 4.33 | 68.2 | 7.11 | 4.11 | 1.16 | 1.26 |
| NICKEL | 22.38 | 20.64 | 2.76 | 3.00 | 7.17 | 4.13 | 66.8 | 6.92 | 4.13 | 1.25 | 1.30 |
| MIKE | 21.89 | 20.87 | 2.77 | 2.81 | 7.15 | 4.12 | 66.8 | 7.02 | 3.94 | 1.24 | 1.26 |
| CB2 | 22.11 | 21.48 | 2.78 | 2.81 | 7.21 | 4.05 | 67.0 | 7.11 | 4.15 | 1.26 | 1.27 |
| STC | 22.73 | 21.47 | 2.73 | 2.79 | 7.17 | 4.12 | 66.8 | 7.12 | 4.11 | 1.21 | 1.28 |
| SAMWILL | 22.09 | 20.90 | 2.75 | 2.84 | 7.12 | 4.07 | 66.8 | 7.13 | 4.07 | 1.24 | 1.26 |
| STBLK | 22.42 | 21.16 | 2.77 | 2.86 | 7.21 | 4.12 | 66.9 | 7.15 | 4.13 | 1.21 | 1.29 |
| S2 | 22.12 | 21.20 | 2.77 | 2.83 | 7.20 | 4.07 | 66.7 | 7.10 | 4.03 | 1.24 | 1.26 |
| DT | 22.17 | 20.65 | 2.81 | 2.94 | 7.16 | 4.14 | 66.9 | 7.16 | 3.81 | 1.24 | 1.28 |
| DT2 | 22.05 | 21.13 | 2.77 | 2.95 | 7.18 | 4.09 | 66.8 | 7.18 | 3.86 | 1.24 | 1.24 |
| WR1 | 22.96 | 21.76 | 2.71 | 2.81 | 7.31 | 4.20 | 67.1 | 7.15 | 4.10 | 1.25 | 1.27 |
| WR2 | 22.97 | 22.11 | 2.77 | 2.81 | 7.31 | 4.16 | 67.2 | 7.16 | 4.09 | 1.23 | 1.26 |
| S1 | 22.19 | 21.23 | 2.73 | 2.76 | 7.22 | 4.11 | 67.1 | 7.09 | 4.02 | 1.20 | 1.27 |
| GUNNER | 22.24 | 21.30 | 2.77 | 2.79 | 7.21 | 4.09 | 67.0 | 7.17 | 4.13 | 1.22 | 1.28 |
| SLOT | 22.82 | 22.03 | 2.63 | 2.82 | 7.29 | 4.07 | 66.4 | 7.14 | 4.13 | 1.27 | 1.31 |
| LT | 22.79 | 22.28 | 2.84 | 2.77 | 7.27 | 4.33 | 66.9 | 7.19 | 4.17 | 1.27 | 1.26 |
| STCOV | 22.29 | 21.29 | 2.78 | 2.80 | 7.21 | 4.10 | 67.0 | 7.16 | 4.13 | 1.22 | 1.28 |
| CB1 | 22.21 | 21.66 | 2.77 | 2.77 | 7.17 | 4.11 | 66.9 | 7.06 | 4.17 | 1.26 | 1.24 |
| C | 22.73 | 22.13 | 2.71 | 2.76 | 7.17 | 4.23 | 67.1 | 7.18 | 4.12 | 1.23 | 1.26 |
| RG | 22.67 | 21.90 | 2.73 | 2.79 | 7.19 | 4.30 | 66.7 | 7.15 | 4.13 | 1.25 | 1.26 |
| LG | 22.28 | 21.91 | 2.76 | 2.83 | 7.17 | 4.32 | 66.6 | 7.17 | 4.10 | 1.25 | 1.23 |
| P | 22.18 | 21.82 | 2.83 | 2.77 | 7.20 | 4.10 | 67.1 | 7.19 | 4.11 | 1.22 | 1.26 |
| K | 22.39 | 22.14 | 2.84 | 2.77 | 7.22 | 4.08 | 66.9 | 7.19 | 4.10 | 1.23 | 1.26 |
| RT | 22.48 | 22.49 | 2.90 | 2.79 | 7.25 | 4.28 | 66.8 | 7.20 | 4.15 | 1.29 | 1.22 |
| RET | 22.43 | 21.90 | 2.77 | 2.79 | 7.18 | 4.10 | 66.9 | 7.15 | 4.11 | 1.23 | 1.26 |
| FB | 22.06 | 22.11 | 2.77 | 2.79 | 7.16 | 4.10 | 66.8 | 7.14 | 4.08 | 1.26 | 1.26 |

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
| GUNNER | Gunner | speed, tackling, block_shedding, pursuit |
| STCOV | Coverage | tackling, pursuit, block_shedding, speed |
| STBLK | Return blocker | blocking, speed, block_shedding |
| STC | ST coordinator | st_coach = 50 + 2 x (level - 75) |

<!-- findings -->
## The fix pass (#34 approved 2026-11-20; sim session)

Rob's order: the QB, then separation, then the back, then the line, the full-engine grid re-run after each step
(3,000 paired games a cell, standard error about 0.3 points). Each cell: points a game at 99 / at 60 against an even
team, and in brackets the value a rating point with QB = 1. Step 0 is the first (draft) run at commit 851e554. The
tables above this section are the latest run. What each step changed is in docs/rulebook.md section 31; the choices
are in docs/handoffs/sim-34-inferences.md.

| Slot | step 0: 99 / 60 (value) | step 1: 99 / 60 (value) | step 2b: 99 / 60 (value) | step 4: 99 / 60 (value) | units: 99 / 60 (value) | round 2: 99 / 60 (value) |
|---|---|---|---|---|---|---|
| QB | +3.7 / -2.5 (1.00) | +6.3 / -7.0 (1.00) | +4.9 / -6.6 (1.00) | +5.2 / -7.2 (1.00) | +5.7 / -6.8 (1.00) | +5.0 / -6.2 (1.00) |
| TE | +0.4 / -0.1 (0.06) | -0.0 / -0.6 (0.02) | +1.6 / -0.8 (0.32) | +1.4 / -0.8 (0.25) | +2.2 / -0.7 (0.47) | +2.9 / -0.8 (0.60) |
| LE | +4.5 / -1.4 (1.37) | +4.7 / -1.0 (0.82) | +4.8 / -1.3 (1.06) | +1.7 / -1.8 (0.30) | +2.5 / -0.9 (0.39) | +2.6 / -1.3 (0.48) |
| WR1 | +1.5 / -0.6 (0.35) | +0.9 / -0.7 (0.14) | +1.4 / -0.9 (0.42) | +1.0 / -1.1 (0.29) | +1.1 / -0.7 (0.32) | +1.7 / -0.3 (0.40) |
| SAMWILL | +0.5 / -0.3 (0.03) | +0.0 / -0.2 (0.00) | -0.2 / -0.7 (-0.04) | +0.4 / -0.1 (0.03) | +1.1 / -0.1 (0.19) | +1.6 / -0.1 (0.33) |
| WR2 | +0.8 / -0.3 (0.26) | +0.9 / -0.2 (0.15) | -0.6 / -0.4 (0.06) | -0.4 / -0.5 (0.01) | -0.3 / -0.1 (0.11) | +1.3 / -0.1 (0.31) |
| CB1 | +0.3 / -1.3 (0.07) | +0.7 / -1.3 (0.05) | +0.6 / -0.9 (0.13) | +0.7 / -1.1 (0.13) | +0.4 / -0.7 (0.06) | +1.5 / -0.9 (0.26) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.0 (0.54) | +3.9 / -2.4 (0.71) | +2.4 / -1.5 (0.38) | +1.0 / -1.4 (0.23) | +1.3 / -1.8 (0.25) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.5 / -0.5 (0.24) | +1.4 / -1.9 (0.28) | +0.8 / -1.6 (0.24) | +0.9 / -1.1 (0.25) | +1.4 / -1.8 (0.25) |
| LT | +1.2 / -3.1 (0.24) | +1.1 / -2.7 (0.17) | +1.5 / -2.5 (0.30) | +1.0 / -1.9 (0.19) | +1.4 / -1.9 (0.25) | +1.3 / -2.4 (0.25) |
| DT | +1.6 / -0.8 (0.48) | +2.4 / -0.5 (0.28) | +1.8 / -0.7 (0.40) | +0.7 / -0.9 (0.12) | +1.1 / -0.5 (0.20) | +0.7 / -0.9 (0.24) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -0.8 (0.60) | +3.8 / -1.1 (0.71) | +0.6 / -0.8 (0.07) | +1.7 / -0.5 (0.25) | +1.6 / -0.5 (0.23) |
| SLOT | +1.0 / -0.9 (0.26) | +0.6 / -0.5 (0.11) | +1.0 / -0.2 (0.20) | +0.8 / -0.1 (0.07) | +1.1 / -0.3 (0.18) | +1.3 / -0.2 (0.23) |
| S2 | +0.9 / -0.5 (0.28) | +1.1 / -0.8 (0.13) | +1.8 / -0.9 (0.29) | +0.8 / -1.3 (0.13) | +0.7 / -0.3 (0.14) | +1.1 / -0.7 (0.22) |
| DT2 | +1.8 / -0.9 (0.47) | +2.5 / -0.8 (0.31) | +2.2 / -1.2 (0.50) | +0.9 / -1.2 (0.16) | +1.2 / -1.0 (0.17) | +1.3 / -0.7 (0.22) |
| MIKE | +1.2 / -1.1 (0.26) | +1.8 / -0.6 (0.21) | +1.4 / -1.1 (0.31) | +1.2 / -1.4 (0.23) | +1.2 / -0.5 (0.19) | +1.5 / -1.0 (0.22) |
| CB2 | +1.0 / -0.7 (0.17) | +0.5 / -0.7 (0.11) | +0.9 / -1.1 (0.17) | +0.2 / -0.8 (0.06) | +0.7 / -0.5 (0.09) | +0.7 / -1.1 (0.20) |
| LG | +0.9 / -1.5 (0.27) | +1.1 / -1.4 (0.12) | +0.9 / -1.2 (0.22) | +0.6 / -1.0 (0.08) | +0.7 / -0.8 (0.19) | +0.8 / -0.5 (0.18) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.3 (0.14) | +1.1 / -1.4 (0.26) | +0.5 / -1.0 (0.09) | +1.0 / -0.4 (0.18) | +1.0 / -0.7 (0.16) |
| STC | - | - | - | - | +1.6 / -1.0 (0.24) | +1.0 / -0.4 (0.14) |
| S1 | +1.2 / -0.4 (0.18) | +0.6 / -0.8 (0.13) | +1.0 / -0.4 (0.19) | +0.9 / -0.8 (0.14) | +0.5 / -1.0 (0.11) | +0.8 / -1.0 (0.13) |
| RT | +0.9 / -2.6 (0.28) | +1.5 / -2.4 (0.22) | +0.7 / -2.6 (0.14) | +0.4 / -1.1 (0.09) | +0.3 / -0.1 (0.10) | +0.3 / -1.7 (0.10) |
| C | +0.6 / -1.3 (0.19) | +0.8 / -1.1 (0.13) | +0.7 / -0.7 (0.14) | -0.0 / -0.8 (-0.04) | +0.6 / -0.2 (0.06) | +0.6 / -1.1 (0.08) |
| RET | +0.6 / -1.2 (0.16) | +0.8 / -1.1 (0.12) | +0.5 / -0.5 (0.09) | +0.0 / -0.7 (-0.04) | +0.6 / -1.2 (0.05) | +0.4 / -0.6 (0.07) |
| K | +0.6 / -0.2 (0.19) | +0.6 / -0.5 (0.09) | +0.4 / -0.3 (0.10) | +0.1 / -0.7 (-0.03) | +0.2 / -0.3 (0.07) | +0.5 / -0.5 (0.07) |
| STBLK | - | - | - | - | +0.3 / +0.1 (0.03) | +0.4 / -0.1 (0.06) |
| GUNNER | - | - | - | - | +0.2 / +0.1 (0.01) | +0.5 / -0.3 (0.04) |
| STCOV | - | - | - | - | +0.2 / +0.1 (0.01) | +0.6 / -0.3 (0.04) |
| P | +0.4 / -0.4 (0.10) | +0.4 / -0.5 (0.04) | +0.2 / -0.4 (0.04) | +0.0 / -1.0 (0.01) | +0.4 / -0.6 (0.07) | +0.2 / -0.2 (0.02) |
| FB | +0.0 / +0.2 (0.04) | +0.0 / -0.1 (-0.01) | -0.2 / -0.1 (-0.07) | -0.3 / +0.1 (-0.05) | -0.1 / -0.1 (-0.00) | -0.2 / -0.3 (-0.04) |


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

**Special-teams units (backlog #48; after step 4).** The units now play real men with their own ratings (a
special-teams core of 8, the returner as a player, a depth chart), the special teams coordinator acts (block
edges, return fouls, onside, fakes), punt returns have a second level. New slots: a 99 gunner, coverer or return
blocker +0.2 / +0.2 / +0.3 (inside the noise), the returner +0.6 / -1.2, **the coordinator +1.6 at 98, -1.0 at 20**.
The rest of the table moved within its noise (the line's and the receivers' cells are about +-0.4 from step 4's):
the watch items are as after step 4 (the tackle-above-guard item now ties, +0.88 each); the round queued by Rob
(receivers' short game, the line flattened only at the top) comes next.

**Round 2 (Rob's answers, 2026-11-20).** The line flattened only above 75 (a 60 left tackle costs 2.4 again); on
short throws the contest shrinks with the receiver's route running and he catches in stride; the closest cover
man's man coverage grows the contest; a designed-side concept is mirrored to the better outside receiver. The back
is now below the outside receivers (+1.3 against +1.7 / +1.3: passes). WR2 went from about 0 to +1.3, CB1 to +1.5.
Still failing: the tight end (+2.9) is now over half the QB (+5.0) - the short-route window helps him most; the
right tackle stays low at every step (+0.3; the left +1.3), so the tackles' mean is under the guards'; the corners'
mean (+1.1) is under the Mike (+1.5); the kicker (+0.5) is above the right tackle. Also: the Sam / Will jumped to
+1.6 (he now lines up over the tight end in the nickel and covers him). Values stay pending.
