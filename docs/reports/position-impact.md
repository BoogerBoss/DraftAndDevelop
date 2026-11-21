# Position impact

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every watch item below passes (#34 Q8): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +5.65; the next, LE, +2.48 (half the QB: +2.83) | yes |
| A 99 tackle above a 99 guard | tackles +1.41 / +0.34 (mean +0.88), guards +0.72 / +1.04 (mean +0.88) | **no** |
| RB small but real: a 99 back below a 99 WR, above nothing | back +1.01, outside receivers +1.10 / -0.31 (mean +0.40) | **no** |
| Edge and CB above interior DL and LB | ends +2.08, outside corners +0.55; defensive tackles +1.14, Mike +1.18 (means) | **no** |
| A 99 kicker below every starting OL slot | kicker +0.20, punter +0.42; the lowest starting lineman +0.34 | **no** |
| A 99 TE clearly beats a 60 TE | tight end +2.24 at 99, -0.65 at 60 (gap 2.89) | yes |

Also reported (not judged): Sam / Will (base package) +1.09 at 99, -0.09 at 60; fullback -0.08 at 99, -0.11 at 60.

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 2261 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| QB | QB | 1.00 | -6.79 (0.32) | +3.61 (0.32) | +5.65 (0.31) | 68.6 |
| TE | the tight end (Team::tight_end, and te_block for his blocking) | 0.47 | -0.65 (0.31) | +1.99 (0.32) | +2.24 (0.32) | 56.8 |
| LE | rush 0 (left end) | 0.38 | -0.89 (0.32) | +1.20 (0.32) | +2.48 (0.32) | 57.9 |
| WR1 | receiver 0 (outside, boundary) | 0.32 | -0.65 (0.30) | +1.61 (0.32) | +1.10 (0.32) | 53.0 |
| LT | line 0 (left tackle) | 0.25 | -1.94 (0.32) | +0.93 (0.33) | +1.41 (0.32) | 55.0 |
| NICKEL | defender 2 (nickel) | 0.25 | -1.12 (0.31) | +1.20 (0.31) | +0.93 (0.32) | 53.6 |
| RE | rush 3 (right end) | 0.25 | -0.51 (0.32) | +0.71 (0.31) | +1.68 (0.32) | 55.9 |
| STC | the special teams coordinator (CoachingContext::st_coach) | 0.25 | -0.97 (0.29) | +0.72 (0.28) | +1.64 (0.29) | 54.5 |
| HB | receiver 4 (the back) | 0.23 | -1.36 (0.30) | +1.00 (0.32) | +1.01 (0.32) | 53.8 |
| DT | rush 1 (tackle / nose) | 0.20 | -0.54 (0.31) | +0.76 (0.32) | +1.12 (0.32) | 53.9 |
| SAMWILL | backer 0 (Sam / Will, base package only) | 0.19 | -0.09 (0.28) | +0.70 (0.32) | +1.09 (0.31) | 52.9 |
| MIKE | defender 4 (Mike) | 0.19 | -0.54 (0.31) | +0.59 (0.32) | +1.18 (0.31) | 54.0 |
| LG | line 1 (left guard) | 0.19 | -0.77 (0.32) | +0.88 (0.32) | +0.72 (0.32) | 51.9 |
| SLOT | receiver 1 (the left slot receiver; the tight end takes his spot when he lines up left) | 0.18 | -0.26 (0.32) | +0.64 (0.31) | +1.05 (0.31) | 53.9 |
| RG | line 3 (right guard) | 0.18 | -0.38 (0.32) | +0.64 (0.32) | +1.04 (0.32) | 53.6 |
| DT2 | rush 2 (tackle / nose) | 0.17 | -1.01 (0.32) | +0.50 (0.32) | +1.17 (0.32) | 53.4 |
| S2 | defender 6 (safety, mostly box) | 0.15 | -0.30 (0.31) | +0.57 (0.31) | +0.74 (0.31) | 53.1 |
| WR2 | receiver 3 (outside, boundary) | 0.11 | -0.13 (0.32) | +1.00 (0.32) | -0.31 (0.32) | 49.0 |
| S1 | defender 5 (safety, mostly single-high) | 0.11 | -1.03 (0.30) | +0.48 (0.31) | +0.47 (0.30) | 50.9 |
| RT | line 4 (right tackle) | 0.10 | -0.09 (0.33) | +0.47 (0.32) | +0.34 (0.32) | 50.8 |
| CB2 | defender 1 (outside corner) | 0.09 | -0.47 (0.30) | +0.22 (0.31) | +0.69 (0.31) | 51.7 |
| P | the punter | 0.07 | -0.56 (0.22) | +0.23 (0.22) | +0.42 (0.24) | 50.5 |
| K | the kicker | 0.07 | -0.32 (0.22) | +0.34 (0.22) | +0.20 (0.24) | 50.0 |
| C | line 2 (centre) | 0.06 | -0.19 (0.32) | +0.08 (0.32) | +0.60 (0.32) | 51.6 |
| CB1 | defender 0 (outside corner) | 0.06 | -0.70 (0.30) | +0.18 (0.31) | +0.42 (0.31) | 51.1 |
| RET | the returner | 0.05 | -1.18 (0.25) | +0.01 (0.21) | +0.58 (0.23) | 51.7 |
| STBLK | special teams 2 (a return blocker's ratings) | 0.03 | +0.06 (0.27) | +0.05 (0.25) | +0.30 (0.26) | 50.2 |
| STCOV | special teams 1 (a coverer's ratings) | 0.01 | +0.07 (0.22) | -0.04 (0.24) | +0.18 (0.26) | 49.7 |
| GUNNER | special teams 0 (a gunner's ratings) | 0.01 | +0.13 (0.22) | -0.09 (0.25) | +0.22 (0.26) | 50.1 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | -0.00 | -0.11 (0.10) | +0.04 (0.11) | -0.08 (0.12) | 49.2 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.62 points for, 20.71 against, 3.08 sacks allowed,
3.05 sacks made, 6.98 yards an attempt, 3.97 a carry, completion 66.6%, opponents 7.01 an attempt and 3.96 a carry, 1.22 turnovers, 1.22
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 25.33 | 19.76 | 2.18 | 3.13 | 7.91 | 3.94 | 70.9 | 6.99 | 4.01 | 0.91 | 1.24 |
| TE | 22.50 | 20.35 | 2.74 | 3.15 | 7.45 | 4.01 | 67.1 | 6.99 | 3.96 | 1.26 | 1.24 |
| LE | 21.01 | 18.61 | 3.07 | 4.27 | 6.96 | 3.94 | 66.6 | 7.00 | 3.72 | 1.23 | 1.17 |
| WR1 | 21.55 | 20.53 | 2.97 | 3.09 | 7.21 | 4.08 | 66.6 | 6.97 | 3.95 | 1.23 | 1.25 |
| LT | 21.55 | 20.23 | 3.20 | 3.14 | 7.17 | 4.18 | 67.0 | 6.96 | 4.01 | 1.19 | 1.24 |
| NICKEL | 20.39 | 19.55 | 3.05 | 3.28 | 6.99 | 3.96 | 66.3 | 6.78 | 3.96 | 1.23 | 1.22 |
| RE | 20.83 | 19.24 | 3.06 | 3.94 | 6.97 | 3.96 | 66.5 | 7.17 | 3.67 | 1.20 | 1.22 |
| STC | 21.53 | 19.98 | 3.01 | 3.12 | 6.95 | 3.96 | 66.6 | 7.00 | 3.99 | 1.21 | 1.24 |
| HB | 21.80 | 20.87 | 3.03 | 3.04 | 7.11 | 4.19 | 66.6 | 7.02 | 3.98 | 1.16 | 1.23 |
| DT | 20.84 | 19.81 | 3.07 | 3.21 | 7.00 | 3.98 | 66.4 | 7.00 | 3.70 | 1.23 | 1.23 |
| SAMWILL | 20.81 | 19.81 | 3.01 | 3.09 | 6.97 | 3.96 | 66.4 | 6.94 | 3.90 | 1.22 | 1.25 |
| MIKE | 20.27 | 19.17 | 3.07 | 3.10 | 7.01 | 3.93 | 66.4 | 6.87 | 3.81 | 1.23 | 1.24 |
| LG | 21.28 | 20.65 | 2.99 | 3.07 | 6.97 | 4.21 | 66.4 | 6.98 | 3.98 | 1.24 | 1.23 |
| SLOT | 21.42 | 20.46 | 2.88 | 3.12 | 7.23 | 3.92 | 66.4 | 6.95 | 3.97 | 1.19 | 1.21 |
| RG | 21.32 | 20.37 | 2.98 | 3.16 | 6.97 | 4.15 | 66.5 | 6.93 | 3.96 | 1.24 | 1.25 |
| DT2 | 20.80 | 19.72 | 3.05 | 3.22 | 6.99 | 3.96 | 66.6 | 6.95 | 3.74 | 1.25 | 1.26 |
| S2 | 20.16 | 19.50 | 3.07 | 3.16 | 6.96 | 3.97 | 66.6 | 6.92 | 3.84 | 1.22 | 1.25 |
| WR2 | 20.34 | 20.74 | 3.08 | 3.09 | 6.99 | 4.07 | 66.5 | 6.98 | 3.97 | 1.26 | 1.21 |
| S1 | 20.16 | 19.78 | 3.01 | 3.13 | 6.99 | 3.95 | 66.3 | 6.87 | 3.87 | 1.24 | 1.25 |
| RT | 21.08 | 20.82 | 3.21 | 3.09 | 7.05 | 4.16 | 66.0 | 6.99 | 3.95 | 1.19 | 1.21 |
| CB2 | 20.30 | 19.70 | 3.06 | 3.04 | 6.98 | 3.98 | 66.6 | 6.85 | 3.96 | 1.23 | 1.26 |
| P | 20.79 | 20.45 | 3.03 | 3.10 | 6.97 | 4.00 | 66.5 | 7.06 | 3.99 | 1.23 | 1.23 |
| K | 20.76 | 20.64 | 3.04 | 3.08 | 6.95 | 3.97 | 66.4 | 7.01 | 3.98 | 1.25 | 1.22 |
| C | 20.96 | 20.45 | 2.89 | 3.09 | 6.93 | 4.12 | 66.4 | 6.97 | 4.00 | 1.24 | 1.22 |
| CB1 | 20.45 | 20.12 | 3.07 | 3.04 | 6.99 | 4.02 | 66.3 | 6.89 | 4.01 | 1.22 | 1.23 |
| RET | 21.10 | 20.61 | 3.07 | 3.07 | 6.97 | 3.97 | 66.5 | 6.98 | 3.99 | 1.25 | 1.22 |
| STBLK | 20.43 | 20.21 | 3.06 | 3.06 | 6.94 | 3.95 | 66.3 | 6.98 | 3.94 | 1.23 | 1.22 |
| STCOV | 20.34 | 20.25 | 3.07 | 3.04 | 6.96 | 3.95 | 66.3 | 7.01 | 3.93 | 1.22 | 1.23 |
| GUNNER | 20.31 | 20.18 | 3.07 | 3.03 | 6.96 | 3.95 | 66.3 | 6.99 | 3.92 | 1.22 | 1.23 |
| FB | 20.59 | 20.75 | 3.08 | 3.07 | 6.96 | 3.98 | 66.5 | 7.03 | 3.98 | 1.20 | 1.22 |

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

| Slot | step 0: 99 / 60 (value) | step 2b: 99 / 60 (value) | step 4: 99 / 60 (value) | units: 99 / 60 (value) |
|---|---|---|---|---|
| QB | +3.7 / -2.5 (1.00) | +4.9 / -6.6 (1.00) | +5.2 / -7.2 (1.00) | +5.7 / -6.8 (1.00) |
| TE | +0.4 / -0.1 (0.06) | +1.6 / -0.8 (0.32) | +1.4 / -0.8 (0.25) | +2.2 / -0.7 (0.47) |
| LE | +4.5 / -1.4 (1.37) | +4.8 / -1.3 (1.06) | +1.7 / -1.8 (0.30) | +2.5 / -0.9 (0.39) |
| WR1 | +1.5 / -0.6 (0.35) | +1.4 / -0.9 (0.42) | +1.0 / -1.1 (0.29) | +1.1 / -0.7 (0.32) |
| LT | +1.2 / -3.1 (0.24) | +1.5 / -2.5 (0.30) | +1.0 / -1.9 (0.19) | +1.4 / -1.9 (0.25) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.4 / -1.9 (0.28) | +0.8 / -1.6 (0.24) | +0.9 / -1.1 (0.25) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -1.1 (0.71) | +0.6 / -0.8 (0.07) | +1.7 / -0.5 (0.25) |
| STC | - | - | - | +1.6 / -1.0 (0.24) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.4 (0.71) | +2.4 / -1.5 (0.38) | +1.0 / -1.4 (0.23) |
| DT | +1.6 / -0.8 (0.48) | +1.8 / -0.7 (0.40) | +0.7 / -0.9 (0.12) | +1.1 / -0.5 (0.20) |
| SAMWILL | +0.5 / -0.3 (0.03) | -0.2 / -0.7 (-0.04) | +0.4 / -0.1 (0.03) | +1.1 / -0.1 (0.19) |
| LG | +0.9 / -1.5 (0.27) | +0.9 / -1.2 (0.22) | +0.6 / -1.0 (0.08) | +0.7 / -0.8 (0.19) |
| MIKE | +1.2 / -1.1 (0.26) | +1.4 / -1.1 (0.31) | +1.2 / -1.4 (0.23) | +1.2 / -0.5 (0.19) |
| SLOT | +1.0 / -0.9 (0.26) | +1.0 / -0.2 (0.20) | +0.8 / -0.1 (0.07) | +1.1 / -0.3 (0.18) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.4 (0.26) | +0.5 / -1.0 (0.09) | +1.0 / -0.4 (0.18) |
| DT2 | +1.8 / -0.9 (0.47) | +2.2 / -1.2 (0.50) | +0.9 / -1.2 (0.16) | +1.2 / -1.0 (0.17) |
| S2 | +0.9 / -0.5 (0.28) | +1.8 / -0.9 (0.29) | +0.8 / -1.3 (0.13) | +0.7 / -0.3 (0.14) |
| WR2 | +0.8 / -0.3 (0.26) | -0.6 / -0.4 (0.06) | -0.4 / -0.5 (0.01) | -0.3 / -0.1 (0.11) |
| S1 | +1.2 / -0.4 (0.18) | +1.0 / -0.4 (0.19) | +0.9 / -0.8 (0.14) | +0.5 / -1.0 (0.11) |
| RT | +0.9 / -2.6 (0.28) | +0.7 / -2.6 (0.14) | +0.4 / -1.1 (0.09) | +0.3 / -0.1 (0.10) |
| CB2 | +1.0 / -0.7 (0.17) | +0.9 / -1.1 (0.17) | +0.2 / -0.8 (0.06) | +0.7 / -0.5 (0.09) |
| P | +0.4 / -0.4 (0.10) | +0.2 / -0.4 (0.04) | +0.0 / -1.0 (0.01) | +0.4 / -0.6 (0.07) |
| K | +0.6 / -0.2 (0.19) | +0.4 / -0.3 (0.10) | +0.1 / -0.7 (-0.03) | +0.2 / -0.3 (0.07) |
| C | +0.6 / -1.3 (0.19) | +0.7 / -0.7 (0.14) | -0.0 / -0.8 (-0.04) | +0.6 / -0.2 (0.06) |
| CB1 | +0.3 / -1.3 (0.07) | +0.6 / -0.9 (0.13) | +0.7 / -1.1 (0.13) | +0.4 / -0.7 (0.06) |
| RET | +0.6 / -1.2 (0.16) | +0.5 / -0.5 (0.09) | +0.0 / -0.7 (-0.04) | +0.6 / -1.2 (0.05) |
| STBLK | - | - | - | +0.3 / +0.1 (0.03) |
| STCOV | - | - | - | +0.2 / +0.1 (0.01) |
| GUNNER | - | - | - | +0.2 / +0.1 (0.01) |
| FB | +0.0 / +0.2 (0.04) | -0.2 / -0.1 (-0.07) | -0.3 / +0.1 (-0.05) | -0.1 / -0.1 (-0.00) |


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
