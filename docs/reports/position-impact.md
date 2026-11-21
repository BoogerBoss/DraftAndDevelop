# Position impact

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every watch item below passes (#34 Q8): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +5.10; the next, LE, +4.65 (half the QB: +2.55) | **no** |
| A 99 tackle above a 99 guard | tackles +1.27 / +0.29 (mean +0.78), guards +1.00 / +1.27 (mean +1.14) | **no** |
| RB small but real: a 99 back below a 99 WR, above nothing | back +2.21, outside receivers +1.37 / +0.08 (mean +0.72) | **no** |
| Edge and CB above interior DL and LB | ends +4.28, outside corners +0.55; defensive tackles +2.13, Mike +1.50 (means) | **no** |
| A 99 kicker below every starting OL slot | kicker +0.41, punter +0.34; the lowest starting lineman +0.29 | **no** |
| A 99 TE clearly beats a 60 TE | tight end +1.84 at 99, -0.53 at 60 (gap 2.37) | yes |

Also reported (not judged): Sam / Will (base package) +0.05 at 99, -0.56 at 60; fullback -0.09 at 99, +0.06 at 60.

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 2048 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| QB | QB | 1.00 | -6.60 (0.32) | +3.22 (0.31) | +5.10 (0.31) | 66.1 |
| LE | rush 0 (left end) | 0.96 | -1.20 (0.32) | +3.26 (0.32) | +4.65 (0.32) | 65.0 |
| RE | rush 3 (right end) | 0.76 | -1.17 (0.32) | +2.40 (0.32) | +3.91 (0.32) | 62.7 |
| HB | receiver 4 (the back) | 0.42 | -1.82 (0.31) | +1.33 (0.32) | +2.21 (0.32) | 58.2 |
| DT2 | rush 2 (tackle / nose) | 0.41 | -0.95 (0.32) | +1.34 (0.31) | +2.08 (0.31) | 57.5 |
| WR1 | receiver 0 (outside, boundary) | 0.41 | -0.75 (0.32) | +1.76 (0.31) | +1.37 (0.31) | 54.8 |
| TE | the tight end (Team::tight_end, and te_block for his blocking) | 0.35 | -0.53 (0.31) | +1.08 (0.31) | +1.84 (0.31) | 57.1 |
| DT | rush 1 (tackle / nose) | 0.32 | -1.21 (0.31) | +0.67 (0.31) | +2.18 (0.32) | 57.7 |
| RG | line 3 (right guard) | 0.28 | -1.44 (0.32) | +1.02 (0.32) | +1.27 (0.32) | 54.5 |
| NICKEL | defender 2 (nickel) | 0.25 | -1.43 (0.32) | +0.94 (0.31) | +1.10 (0.31) | 53.8 |
| MIKE | defender 4 (Mike) | 0.24 | -1.10 (0.31) | +0.61 (0.31) | +1.50 (0.31) | 55.5 |
| LT | line 0 (left tackle) | 0.21 | -2.59 (0.31) | +0.57 (0.31) | +1.27 (0.32) | 54.4 |
| LG | line 1 (left guard) | 0.19 | -1.59 (0.31) | +0.62 (0.32) | +1.00 (0.32) | 53.5 |
| SLOT | receiver 1 (the left slot receiver; the tight end takes his spot when he lines up left) | 0.16 | -0.10 (0.32) | +0.39 (0.31) | +0.98 (0.32) | 53.9 |
| S2 | defender 6 (safety, mostly box) | 0.14 | -1.24 (0.31) | +0.30 (0.31) | +0.97 (0.31) | 53.1 |
| C | line 2 (centre) | 0.14 | -1.33 (0.32) | +0.42 (0.32) | +0.77 (0.32) | 52.1 |
| RT | line 4 (right tackle) | 0.14 | -2.10 (0.32) | +0.70 (0.32) | +0.29 (0.31) | 51.6 |
| S1 | defender 5 (safety, mostly single-high) | 0.12 | -0.58 (0.29) | +0.18 (0.29) | +0.93 (0.29) | 53.2 |
| CB1 | defender 0 (outside corner) | 0.11 | -0.98 (0.30) | +0.33 (0.29) | +0.63 (0.30) | 53.1 |
| CB2 | defender 1 (outside corner) | 0.11 | -0.77 (0.29) | +0.44 (0.29) | +0.46 (0.29) | 51.7 |
| WR2 | receiver 3 (outside, boundary) | 0.10 | -0.32 (0.31) | +0.60 (0.32) | +0.08 (0.32) | 50.4 |
| K | the kicker | 0.08 | -0.41 (0.20) | +0.23 (0.21) | +0.41 (0.23) | 52.3 |
| P | the punter | 0.06 | -0.40 (0.22) | +0.19 (0.20) | +0.34 (0.22) | 51.3 |
| RET | the returner | 0.02 | -0.87 (0.24) | -0.03 (0.19) | +0.23 (0.21) | 51.6 |
| SAMWILL | backer 0 (Sam / Will, base package only) | -0.03 | -0.56 (0.27) | -0.23 (0.28) | +0.05 (0.28) | 50.8 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | -0.04 | +0.06 (0.11) | -0.22 (0.12) | -0.09 (0.12) | 50.2 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.46 points for, 20.32 against, 2.94 sacks allowed,
2.88 sacks made, 6.94 yards an attempt, 4.03 a carry, completion 66.4%, opponents 6.93 an attempt and 4.03 a carry, 1.22 turnovers, 1.27
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 25.00 | 19.75 | 2.07 | 2.97 | 7.86 | 3.99 | 70.7 | 6.95 | 4.09 | 0.91 | 1.25 |
| LE | 21.45 | 16.65 | 2.91 | 5.29 | 6.95 | 4.05 | 66.3 | 6.98 | 3.60 | 1.22 | 1.16 |
| RE | 21.31 | 17.25 | 2.91 | 5.09 | 6.91 | 4.01 | 66.3 | 7.09 | 3.58 | 1.25 | 1.17 |
| HB | 22.97 | 20.61 | 2.80 | 2.99 | 7.09 | 4.75 | 66.7 | 6.97 | 4.07 | 1.18 | 1.23 |
| DT2 | 20.94 | 18.72 | 2.90 | 3.32 | 6.96 | 4.03 | 66.5 | 6.91 | 3.53 | 1.27 | 1.23 |
| WR1 | 22.45 | 20.93 | 2.87 | 2.95 | 7.32 | 4.19 | 66.8 | 6.97 | 4.09 | 1.25 | 1.25 |
| TE | 22.63 | 20.64 | 2.62 | 3.02 | 7.35 | 4.09 | 66.8 | 6.94 | 4.04 | 1.23 | 1.26 |
| DT | 20.91 | 18.58 | 2.95 | 3.25 | 6.95 | 4.01 | 66.6 | 6.89 | 3.51 | 1.29 | 1.26 |
| RG | 21.70 | 20.28 | 2.78 | 2.97 | 6.95 | 4.36 | 66.5 | 6.92 | 4.06 | 1.23 | 1.26 |
| NICKEL | 20.80 | 19.56 | 2.85 | 3.17 | 6.96 | 4.02 | 66.4 | 6.76 | 3.99 | 1.24 | 1.29 |
| MIKE | 20.68 | 19.03 | 2.90 | 3.02 | 6.97 | 4.05 | 66.6 | 6.73 | 3.80 | 1.22 | 1.23 |
| LT | 21.75 | 20.33 | 2.70 | 2.96 | 6.94 | 4.39 | 66.5 | 6.99 | 4.02 | 1.23 | 1.27 |
| LG | 21.82 | 20.68 | 2.73 | 2.92 | 6.96 | 4.42 | 66.7 | 6.98 | 4.05 | 1.24 | 1.22 |
| SLOT | 21.68 | 20.55 | 2.73 | 3.03 | 7.20 | 3.98 | 66.0 | 6.94 | 4.04 | 1.23 | 1.24 |
| S2 | 20.70 | 19.59 | 2.92 | 3.05 | 6.96 | 4.05 | 66.3 | 6.87 | 3.83 | 1.24 | 1.27 |
| C | 21.20 | 20.29 | 2.72 | 2.94 | 6.95 | 4.24 | 66.5 | 6.95 | 4.04 | 1.23 | 1.20 |
| RT | 21.32 | 20.88 | 2.74 | 2.92 | 6.85 | 4.36 | 66.0 | 6.96 | 4.01 | 1.25 | 1.22 |
| S1 | 20.56 | 19.49 | 2.92 | 2.93 | 6.93 | 4.09 | 66.5 | 6.82 | 3.80 | 1.20 | 1.26 |
| CB1 | 20.51 | 19.74 | 2.94 | 2.98 | 6.92 | 4.09 | 66.3 | 6.79 | 3.94 | 1.27 | 1.25 |
| CB2 | 20.67 | 20.06 | 2.94 | 2.94 | 6.96 | 4.03 | 66.3 | 6.77 | 4.04 | 1.29 | 1.27 |
| WR2 | 20.96 | 20.73 | 2.98 | 2.97 | 6.97 | 4.13 | 66.7 | 6.96 | 4.03 | 1.26 | 1.24 |
| K | 20.90 | 20.35 | 2.92 | 2.92 | 6.90 | 4.03 | 66.3 | 6.90 | 4.04 | 1.22 | 1.25 |
| P | 20.37 | 19.89 | 2.86 | 2.90 | 6.89 | 4.03 | 66.3 | 6.94 | 4.03 | 1.24 | 1.24 |
| RET | 20.80 | 20.43 | 2.92 | 2.89 | 6.93 | 4.04 | 66.2 | 6.93 | 4.03 | 1.23 | 1.25 |
| SAMWILL | 20.40 | 20.20 | 2.95 | 2.94 | 6.91 | 4.03 | 66.3 | 6.86 | 3.99 | 1.27 | 1.23 |
| FB | 20.46 | 20.41 | 2.93 | 2.91 | 6.94 | 4.04 | 66.4 | 6.92 | 4.04 | 1.24 | 1.27 |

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

| Slot | step 0: 99 / 60 (value) | step 1: 99 / 60 (value) | step 2: 99 / 60 (value) | step 2b: 99 / 60 (value) | step 3: 99 / 60 (value) |
|---|---|---|---|---|---|
| QB | +3.7 / -2.5 (1.00) | +6.3 / -7.0 (1.00) | +6.3 / -7.1 (1.00) | +4.9 / -6.6 (1.00) | +5.1 / -6.6 (1.00) |
| LE | +4.5 / -1.4 (1.37) | +4.7 / -1.0 (0.82) | +5.0 / -0.8 (0.85) | +4.8 / -1.3 (1.06) | +4.7 / -1.2 (0.96) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -0.8 (0.60) | +4.1 / -0.9 (0.59) | +3.8 / -1.1 (0.71) | +3.9 / -1.2 (0.76) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.0 (0.54) | +3.6 / -2.1 (0.49) | +3.9 / -2.4 (0.71) | +2.2 / -1.8 (0.42) |
| DT2 | +1.8 / -0.9 (0.47) | +2.5 / -0.8 (0.31) | +2.5 / -0.7 (0.30) | +2.2 / -1.2 (0.50) | +2.1 / -0.9 (0.41) |
| WR1 | +1.5 / -0.6 (0.35) | +0.9 / -0.7 (0.14) | +1.8 / -0.9 (0.24) | +1.4 / -0.9 (0.42) | +1.4 / -0.8 (0.41) |
| TE | +0.4 / -0.1 (0.06) | -0.0 / -0.6 (0.02) | -0.1 / +0.1 (-0.02) | +1.6 / -0.8 (0.32) | +1.8 / -0.5 (0.35) |
| DT | +1.6 / -0.8 (0.48) | +2.4 / -0.5 (0.28) | +2.1 / -0.9 (0.29) | +1.8 / -0.7 (0.40) | +2.2 / -1.2 (0.32) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.3 (0.14) | +1.3 / -1.4 (0.16) | +1.1 / -1.4 (0.26) | +1.3 / -1.4 (0.28) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.5 / -0.5 (0.24) | +1.4 / -1.0 (0.18) | +1.4 / -1.9 (0.28) | +1.1 / -1.4 (0.25) |
| MIKE | +1.2 / -1.1 (0.26) | +1.8 / -0.6 (0.21) | +2.0 / -1.1 (0.29) | +1.4 / -1.1 (0.31) | +1.5 / -1.1 (0.24) |
| LT | +1.2 / -3.1 (0.24) | +1.1 / -2.7 (0.17) | +1.2 / -2.8 (0.18) | +1.5 / -2.5 (0.30) | +1.3 / -2.6 (0.21) |
| LG | +0.9 / -1.5 (0.27) | +1.1 / -1.4 (0.12) | +1.2 / -1.1 (0.20) | +0.9 / -1.2 (0.22) | +1.0 / -1.6 (0.19) |
| SLOT | +1.0 / -0.9 (0.26) | +0.6 / -0.5 (0.11) | +1.1 / -0.7 (0.18) | +1.0 / -0.2 (0.20) | +1.0 / -0.1 (0.16) |
| S2 | +0.9 / -0.5 (0.28) | +1.1 / -0.8 (0.13) | +1.0 / -0.8 (0.15) | +1.8 / -0.9 (0.29) | +1.0 / -1.2 (0.14) |
| C | +0.6 / -1.3 (0.19) | +0.8 / -1.1 (0.13) | +0.9 / -0.9 (0.15) | +0.7 / -0.7 (0.14) | +0.8 / -1.3 (0.14) |
| RT | +0.9 / -2.6 (0.28) | +1.5 / -2.4 (0.22) | +1.4 / -2.9 (0.22) | +0.7 / -2.6 (0.14) | +0.3 / -2.1 (0.14) |
| S1 | +1.2 / -0.4 (0.18) | +0.6 / -0.8 (0.13) | +0.9 / -0.9 (0.14) | +1.0 / -0.4 (0.19) | +0.9 / -0.6 (0.12) |
| CB2 | +1.0 / -0.7 (0.17) | +0.5 / -0.7 (0.11) | +0.6 / -0.5 (0.05) | +0.9 / -1.1 (0.17) | +0.5 / -0.8 (0.11) |
| CB1 | +0.3 / -1.3 (0.07) | +0.7 / -1.3 (0.05) | +0.4 / -1.0 (0.07) | +0.6 / -0.9 (0.13) | +0.6 / -1.0 (0.11) |
| WR2 | +0.8 / -0.3 (0.26) | +0.9 / -0.2 (0.15) | +1.1 / -0.3 (0.12) | -0.6 / -0.4 (0.06) | +0.1 / -0.3 (0.10) |
| K | +0.6 / -0.2 (0.19) | +0.6 / -0.5 (0.09) | +0.4 / -0.1 (0.09) | +0.4 / -0.3 (0.10) | +0.4 / -0.4 (0.08) |
| P | +0.4 / -0.4 (0.10) | +0.4 / -0.5 (0.04) | +0.2 / -0.4 (0.02) | +0.2 / -0.4 (0.04) | +0.3 / -0.4 (0.06) |
| RET | +0.6 / -1.2 (0.16) | +0.8 / -1.1 (0.12) | +0.5 / -0.8 (0.04) | +0.5 / -0.5 (0.09) | +0.2 / -0.9 (0.02) |
| SAMWILL | +0.5 / -0.3 (0.03) | +0.0 / -0.2 (0.00) | +0.3 / -0.2 (0.02) | -0.2 / -0.7 (-0.04) | +0.1 / -0.6 (-0.03) |
| FB | +0.0 / +0.2 (0.04) | +0.0 / -0.1 (-0.01) | +0.2 / -0.1 (0.02) | -0.2 / -0.1 (-0.07) | -0.1 / +0.1 (-0.04) |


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
