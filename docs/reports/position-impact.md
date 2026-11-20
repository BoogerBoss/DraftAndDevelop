# Position impact

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every watch item below passes (#34 Q8): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +6.28; the next, LE, +5.03 (half the QB: +3.14) | **no** |
| A 99 tackle above a 99 guard | tackles +1.22 / +1.38 (mean +1.30), guards +1.19 / +1.28 (mean +1.24) | yes |
| RB small but real: a 99 back below a 99 WR, above nothing | back +3.65, outside receivers +1.79 / +1.12 (mean +1.46) | **no** |
| Edge and CB above interior DL and LB | ends +4.56, outside corners +0.53; defensive tackles +2.31, Mike +2.02 (means) | **no** |
| A 99 kicker below every starting OL slot | kicker +0.43, punter +0.22; the lowest starting lineman +0.93 | yes |

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 2033 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| QB | QB | 1.00 | -7.13 (0.32) | +4.47 (0.31) | +6.28 (0.31) | 71.5 |
| LE | rush 0 (left end) | 0.85 | -0.78 (0.32) | +3.96 (0.31) | +5.03 (0.32) | 66.8 |
| RE | rush 3 (right end) | 0.59 | -0.89 (0.32) | +2.39 (0.32) | +4.08 (0.31) | 63.9 |
| HB | receiver 4 (the back) | 0.49 | -2.12 (0.31) | +1.82 (0.32) | +3.65 (0.32) | 61.6 |
| DT2 | rush 2 (tackle / nose) | 0.30 | -0.67 (0.32) | +0.96 (0.31) | +2.53 (0.31) | 59.8 |
| DT | rush 1 (tackle / nose) | 0.29 | -0.86 (0.32) | +1.12 (0.32) | +2.09 (0.32) | 56.4 |
| MIKE | defender 4 (Mike) | 0.29 | -1.08 (0.31) | +1.14 (0.32) | +2.02 (0.31) | 56.3 |
| WR1 | receiver 0 (outside, boundary) | 0.24 | -0.90 (0.31) | +0.93 (0.32) | +1.79 (0.31) | 55.5 |
| RT | line 4 (right tackle) | 0.22 | -2.87 (0.32) | +0.96 (0.32) | +1.38 (0.32) | 53.9 |
| LG | line 1 (left guard) | 0.20 | -1.08 (0.32) | +0.97 (0.32) | +1.19 (0.32) | 53.0 |
| NICKEL | defender 2 (nickel) | 0.18 | -1.03 (0.31) | +0.64 (0.31) | +1.43 (0.31) | 54.9 |
| LT | line 0 (left tackle) | 0.18 | -2.81 (0.31) | +0.73 (0.32) | +1.22 (0.32) | 53.6 |
| SLOT | receiver 1 (slot WR, or the tight end's catching: 56% of his snaps are at TE) | 0.18 | -0.72 (0.32) | +0.79 (0.32) | +1.13 (0.32) | 53.8 |
| RG | line 3 (right guard) | 0.16 | -1.42 (0.31) | +0.52 (0.32) | +1.28 (0.32) | 53.7 |
| S2 | defender 6 (safety, mostly box) | 0.15 | -0.82 (0.31) | +0.66 (0.30) | +0.96 (0.30) | 53.1 |
| C | line 2 (centre) | 0.15 | -0.93 (0.31) | +0.67 (0.32) | +0.93 (0.32) | 52.5 |
| S1 | defender 5 (safety, mostly single-high) | 0.14 | -0.86 (0.29) | +0.66 (0.29) | +0.88 (0.30) | 51.4 |
| WR2 | receiver 3 (outside, boundary) | 0.12 | -0.34 (0.31) | +0.30 (0.32) | +1.12 (0.32) | 53.0 |
| K | the kicker | 0.09 | -0.12 (0.21) | +0.45 (0.20) | +0.43 (0.22) | 51.1 |
| CB1 | defender 0 (outside corner) | 0.07 | -0.97 (0.29) | +0.32 (0.29) | +0.42 (0.29) | 51.5 |
| CB2 | defender 1 (outside corner) | 0.05 | -0.54 (0.29) | +0.06 (0.30) | +0.64 (0.30) | 52.0 |
| RET | the returner | 0.04 | -0.81 (0.24) | +0.04 (0.19) | +0.45 (0.23) | 51.1 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | 0.02 | -0.10 (0.12) | +0.04 (0.12) | +0.24 (0.13) | 51.5 |
| P | the punter | 0.02 | -0.43 (0.21) | +0.03 (0.21) | +0.22 (0.23) | 51.8 |
| SAMWILL | backer 0 (Sam / Will, base package only) | 0.02 | -0.25 (0.26) | -0.05 (0.27) | +0.33 (0.28) | 51.2 |
| TE | the tight ends' blocking (te_block) | -0.02 | +0.09 (0.28) | -0.06 (0.28) | -0.12 (0.28) | 50.0 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.24 points for, 20.20 against, 2.85 sacks allowed,
2.79 sacks made, 6.75 yards an attempt, 3.98 a carry, completion 65.2%, opponents 6.79 an attempt and 4.01 a carry, 1.24 turnovers, 1.25
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 25.41 | 19.09 | 2.02 | 2.88 | 7.99 | 3.93 | 70.1 | 6.70 | 4.12 | 0.89 | 1.24 |
| LE | 21.32 | 16.25 | 2.75 | 5.43 | 6.74 | 3.98 | 65.7 | 6.84 | 3.54 | 1.24 | 1.17 |
| RE | 21.02 | 16.90 | 2.80 | 4.98 | 6.80 | 3.98 | 65.5 | 6.90 | 3.57 | 1.24 | 1.19 |
| HB | 23.63 | 19.95 | 2.64 | 2.90 | 6.95 | 4.99 | 65.6 | 6.75 | 4.06 | 1.16 | 1.26 |
| DT2 | 20.91 | 18.34 | 2.83 | 3.27 | 6.76 | 4.01 | 65.2 | 6.71 | 3.51 | 1.25 | 1.27 |
| DT | 20.82 | 18.70 | 2.78 | 3.18 | 6.74 | 4.04 | 65.2 | 6.71 | 3.55 | 1.27 | 1.25 |
| MIKE | 20.62 | 18.57 | 2.81 | 2.91 | 6.78 | 3.99 | 65.5 | 6.51 | 3.74 | 1.20 | 1.28 |
| WR1 | 22.28 | 20.45 | 2.72 | 2.79 | 7.24 | 4.14 | 66.0 | 6.79 | 4.02 | 1.25 | 1.21 |
| RT | 21.40 | 19.98 | 2.57 | 2.78 | 6.76 | 4.34 | 65.3 | 6.74 | 4.02 | 1.23 | 1.26 |
| LG | 21.29 | 20.06 | 2.65 | 2.79 | 6.72 | 4.40 | 65.2 | 6.70 | 4.05 | 1.26 | 1.23 |
| NICKEL | 20.57 | 19.11 | 2.73 | 3.02 | 6.78 | 4.03 | 65.3 | 6.53 | 4.00 | 1.24 | 1.24 |
| LT | 21.23 | 19.97 | 2.52 | 2.88 | 6.76 | 4.34 | 65.4 | 6.76 | 4.01 | 1.27 | 1.25 |
| SLOT | 21.76 | 20.60 | 2.50 | 2.84 | 7.10 | 3.95 | 64.5 | 6.77 | 4.05 | 1.23 | 1.25 |
| RG | 21.26 | 19.95 | 2.62 | 2.77 | 6.76 | 4.34 | 65.6 | 6.72 | 4.04 | 1.23 | 1.28 |
| S2 | 20.35 | 19.36 | 2.77 | 2.86 | 6.79 | 4.02 | 65.4 | 6.65 | 3.82 | 1.29 | 1.29 |
| C | 21.00 | 20.04 | 2.63 | 2.82 | 6.74 | 4.25 | 65.8 | 6.73 | 4.04 | 1.24 | 1.24 |
| S1 | 20.01 | 19.09 | 2.84 | 2.82 | 6.75 | 4.00 | 65.3 | 6.53 | 3.81 | 1.25 | 1.30 |
| WR2 | 21.16 | 20.00 | 2.76 | 2.90 | 6.93 | 4.13 | 66.0 | 6.74 | 4.01 | 1.27 | 1.24 |
| K | 20.83 | 20.36 | 2.78 | 2.80 | 6.79 | 3.99 | 65.1 | 6.80 | 4.03 | 1.24 | 1.24 |
| CB1 | 20.04 | 19.58 | 2.81 | 2.80 | 6.75 | 3.99 | 65.2 | 6.67 | 3.97 | 1.25 | 1.25 |
| CB2 | 20.23 | 19.55 | 2.75 | 2.82 | 6.72 | 4.01 | 65.2 | 6.65 | 3.98 | 1.23 | 1.30 |
| RET | 20.67 | 20.19 | 2.80 | 2.79 | 6.75 | 4.00 | 65.2 | 6.79 | 4.05 | 1.24 | 1.27 |
| FB | 20.27 | 19.99 | 2.85 | 2.84 | 6.75 | 4.00 | 65.1 | 6.77 | 4.01 | 1.22 | 1.23 |
| P | 20.01 | 19.75 | 2.78 | 2.81 | 6.67 | 4.02 | 64.9 | 6.78 | 4.02 | 1.23 | 1.26 |
| SAMWILL | 20.13 | 19.76 | 2.84 | 2.81 | 6.72 | 4.02 | 65.2 | 6.73 | 3.97 | 1.24 | 1.29 |
| TE | 20.01 | 20.10 | 2.90 | 2.87 | 6.74 | 4.07 | 65.2 | 6.74 | 4.00 | 1.29 | 1.25 |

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

| Slot | step 0: 99 / 60 (value) | step 1: 99 / 60 (value) | step 2: 99 / 60 (value) |
|---|---|---|---|
| QB | +3.7 / -2.5 (1.00) | +6.3 / -7.0 (1.00) | +6.3 / -7.1 (1.00) |
| LE | +4.5 / -1.4 (1.37) | +4.7 / -1.0 (0.82) | +5.0 / -0.8 (0.85) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -0.8 (0.60) | +4.1 / -0.9 (0.59) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.0 (0.54) | +3.6 / -2.1 (0.49) |
| DT2 | +1.8 / -0.9 (0.47) | +2.5 / -0.8 (0.31) | +2.5 / -0.7 (0.30) |
| DT | +1.6 / -0.8 (0.48) | +2.4 / -0.5 (0.28) | +2.1 / -0.9 (0.29) |
| MIKE | +1.2 / -1.1 (0.26) | +1.8 / -0.6 (0.21) | +2.0 / -1.1 (0.29) |
| WR1 | +1.5 / -0.6 (0.35) | +0.9 / -0.7 (0.14) | +1.8 / -0.9 (0.24) |
| RT | +0.9 / -2.6 (0.28) | +1.5 / -2.4 (0.22) | +1.4 / -2.9 (0.22) |
| LG | +0.9 / -1.5 (0.27) | +1.1 / -1.4 (0.12) | +1.2 / -1.1 (0.20) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.5 / -0.5 (0.24) | +1.4 / -1.0 (0.18) |
| SLOT | +1.0 / -0.9 (0.26) | +0.6 / -0.5 (0.11) | +1.1 / -0.7 (0.18) |
| LT | +1.2 / -3.1 (0.24) | +1.1 / -2.7 (0.17) | +1.2 / -2.8 (0.18) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.3 (0.14) | +1.3 / -1.4 (0.16) |
| S2 | +0.9 / -0.5 (0.28) | +1.1 / -0.8 (0.13) | +1.0 / -0.8 (0.15) |
| C | +0.6 / -1.3 (0.19) | +0.8 / -1.1 (0.13) | +0.9 / -0.9 (0.15) |
| S1 | +1.2 / -0.4 (0.18) | +0.6 / -0.8 (0.13) | +0.9 / -0.9 (0.14) |
| WR2 | +0.8 / -0.3 (0.26) | +0.9 / -0.2 (0.15) | +1.1 / -0.3 (0.12) |
| K | +0.6 / -0.2 (0.19) | +0.6 / -0.5 (0.09) | +0.4 / -0.1 (0.09) |
| CB1 | +0.3 / -1.3 (0.07) | +0.7 / -1.3 (0.05) | +0.4 / -1.0 (0.07) |
| CB2 | +1.0 / -0.7 (0.17) | +0.5 / -0.7 (0.11) | +0.6 / -0.5 (0.05) |
| RET | +0.6 / -1.2 (0.16) | +0.8 / -1.1 (0.12) | +0.5 / -0.8 (0.04) |
| FB | +0.0 / +0.2 (0.04) | +0.0 / -0.1 (-0.01) | +0.2 / -0.1 (0.02) |
| P | +0.4 / -0.4 (0.10) | +0.4 / -0.5 (0.04) | +0.2 / -0.4 (0.02) |
| SAMWILL | +0.5 / -0.3 (0.03) | +0.0 / -0.2 (0.00) | +0.3 / -0.2 (0.02) |
| TE | +0.4 / -0.1 (0.06) | -0.0 / -0.6 (0.02) | -0.1 / +0.1 (-0.02) |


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
