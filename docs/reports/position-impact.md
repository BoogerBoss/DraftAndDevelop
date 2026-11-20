# Position impact

_Generated 2026-11-20 by `tune --impact` (sim 0.1.0). Proposal #34, approved 2026-11-20. Management reads the values
(data/players/position-values.json) only once every watch item below passes (#34 Q8): **not all pass yet - the values are pending**._

**Watch items** (#34 section 4; the 99 margins, judged on order):

| Item | Result | Passes |
|---|---|---|
| QB has the largest effect, no other slot within half of him | QB +4.94; the next, LE, +4.83 (half the QB: +2.47) | **no** |
| A 99 tackle above a 99 guard | tackles +1.47 / +0.72 (mean +1.09), guards +0.88 / +1.13 (mean +1.01) | yes |
| RB small but real: a 99 back below a 99 WR, above nothing | back +3.90, outside receivers +1.43 / -0.55 (mean +0.44) | **no** |
| Edge and CB above interior DL and LB | ends +4.29, outside corners +0.75; defensive tackles +2.01, Mike +1.45 (means) | **no** |
| A 99 kicker below every starting OL slot | kicker +0.37, punter +0.17; the lowest starting lineman +0.71 | yes |
| A 99 TE clearly beats a 60 TE | tight end +1.63 at 99, -0.76 at 60 (gap 2.40) | yes |

Also reported (not judged): Sam / Will (base package) -0.20 at 99, -0.74 at 60; fullback -0.20 at 99, -0.10 at 60.

**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to
60, 90 or 99 and the same 3000 seeds are played with and without it, in the full engine (not fast mode: section 29's line calibration blunts the line's ratings), the test team home in
half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its
standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it
and normalised so QB = 1. Run time 2081 s on 32 threads.

| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win % at 99 |
|---|---|---|---|---|---|---|
| LE | rush 0 (left end) | 1.06 | -1.28 (0.32) | +3.72 (0.31) | +4.83 (0.32) | 65.9 |
| QB | QB | 1.00 | -6.58 (0.32) | +3.28 (0.31) | +4.94 (0.31) | 65.9 |
| RE | rush 3 (right end) | 0.71 | -1.10 (0.32) | +2.18 (0.31) | +3.75 (0.32) | 62.2 |
| HB | receiver 4 (the back) | 0.71 | -2.37 (0.30) | +2.08 (0.32) | +3.90 (0.32) | 63.0 |
| DT2 | rush 2 (tackle / nose) | 0.50 | -1.21 (0.32) | +1.79 (0.31) | +2.24 (0.31) | 57.0 |
| WR1 | receiver 0 (outside, boundary) | 0.42 | -0.95 (0.31) | +1.78 (0.31) | +1.43 (0.32) | 54.4 |
| DT | rush 1 (tackle / nose) | 0.40 | -0.66 (0.32) | +1.46 (0.31) | +1.77 (0.31) | 56.6 |
| TE | the tight end (Team::tight_end, and te_block for his blocking) | 0.32 | -0.76 (0.31) | +1.03 (0.31) | +1.63 (0.32) | 56.4 |
| MIKE | defender 4 (Mike) | 0.31 | -1.11 (0.30) | +1.07 (0.31) | +1.45 (0.31) | 54.4 |
| LT | line 0 (left tackle) | 0.30 | -2.53 (0.31) | +1.00 (0.32) | +1.47 (0.32) | 54.2 |
| S2 | defender 6 (safety, mostly box) | 0.30 | -0.86 (0.30) | +0.77 (0.31) | +1.77 (0.31) | 55.6 |
| NICKEL | defender 2 (nickel) | 0.28 | -1.88 (0.31) | +0.89 (0.30) | +1.44 (0.31) | 54.5 |
| RG | line 3 (right guard) | 0.26 | -1.39 (0.31) | +0.92 (0.32) | +1.13 (0.31) | 54.4 |
| LG | line 1 (left guard) | 0.22 | -1.25 (0.31) | +0.85 (0.32) | +0.88 (0.32) | 52.7 |
| SLOT | receiver 1 (the left slot receiver; the tight end takes his spot when he lines up left) | 0.20 | -0.16 (0.31) | +0.66 (0.32) | +0.98 (0.31) | 53.9 |
| S1 | defender 5 (safety, mostly single-high) | 0.19 | -0.44 (0.29) | +0.60 (0.28) | +1.02 (0.29) | 53.7 |
| CB2 | defender 1 (outside corner) | 0.17 | -1.07 (0.29) | +0.51 (0.29) | +0.87 (0.29) | 52.9 |
| RT | line 4 (right tackle) | 0.14 | -2.61 (0.31) | +0.44 (0.31) | +0.72 (0.31) | 53.3 |
| C | line 2 (centre) | 0.14 | -0.70 (0.31) | +0.42 (0.31) | +0.71 (0.31) | 52.7 |
| CB1 | defender 0 (outside corner) | 0.13 | -0.88 (0.29) | +0.43 (0.29) | +0.62 (0.29) | 52.5 |
| K | the kicker | 0.10 | -0.34 (0.20) | +0.38 (0.20) | +0.37 (0.22) | 51.2 |
| RET | the returner | 0.09 | -0.53 (0.24) | +0.24 (0.19) | +0.50 (0.22) | 51.6 |
| WR2 | receiver 3 (outside, boundary) | 0.06 | -0.36 (0.30) | +0.71 (0.31) | -0.55 (0.31) | 48.4 |
| P | the punter | 0.04 | -0.44 (0.21) | +0.16 (0.20) | +0.17 (0.21) | 51.2 |
| SAMWILL | backer 0 (Sam / Will, base package only) | -0.04 | -0.74 (0.27) | -0.12 (0.27) | -0.20 (0.29) | 49.5 |
| FB | the fullback's blocking (fb_block; 21 personnel only) | -0.06 | -0.10 (0.10) | -0.29 (0.12) | -0.20 (0.13) | 49.8 |

**The slot's own effect at 99** (the test team's per-game averages; baseline: 20.46 points for, 20.33 against, 2.99 sacks allowed,
2.91 sacks made, 6.96 yards an attempt, 4.00 a carry, completion 66.5%, opponents 6.94 an attempt and 3.96 a carry, 1.24 turnovers, 1.24
takeaways):

| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp % | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |
|---|---|---|---|---|---|---|---|---|---|---|---|
| LE | 21.35 | 16.40 | 2.88 | 5.28 | 7.01 | 4.01 | 66.4 | 6.93 | 3.60 | 1.22 | 1.12 |
| QB | 24.62 | 19.56 | 2.07 | 2.97 | 7.80 | 3.92 | 70.4 | 6.94 | 4.02 | 0.92 | 1.21 |
| RE | 21.04 | 17.18 | 2.97 | 5.11 | 6.92 | 3.97 | 66.4 | 7.14 | 3.53 | 1.27 | 1.18 |
| HB | 24.14 | 20.12 | 2.76 | 3.00 | 7.16 | 4.97 | 66.6 | 6.86 | 4.00 | 1.12 | 1.30 |
| DT2 | 20.83 | 18.46 | 2.96 | 3.32 | 6.97 | 3.98 | 66.5 | 6.91 | 3.46 | 1.25 | 1.26 |
| WR1 | 22.18 | 20.62 | 2.88 | 2.93 | 7.35 | 4.10 | 66.8 | 6.97 | 4.02 | 1.27 | 1.27 |
| DT | 20.68 | 18.78 | 2.93 | 3.25 | 6.94 | 3.95 | 66.3 | 6.94 | 3.50 | 1.27 | 1.23 |
| TE | 22.55 | 20.80 | 2.65 | 3.02 | 7.41 | 4.07 | 66.9 | 6.97 | 4.05 | 1.27 | 1.26 |
| MIKE | 20.63 | 19.05 | 2.92 | 3.02 | 6.99 | 4.00 | 66.7 | 6.70 | 3.69 | 1.24 | 1.23 |
| LT | 21.65 | 20.06 | 2.65 | 2.96 | 6.91 | 4.30 | 66.4 | 6.92 | 3.99 | 1.23 | 1.25 |
| S2 | 21.03 | 19.14 | 2.91 | 3.07 | 7.01 | 3.97 | 66.6 | 6.80 | 3.79 | 1.26 | 1.29 |
| NICKEL | 20.77 | 19.21 | 2.94 | 3.16 | 6.95 | 3.97 | 66.4 | 6.68 | 3.97 | 1.29 | 1.28 |
| RG | 21.39 | 20.14 | 2.75 | 2.96 | 6.94 | 4.32 | 66.6 | 6.96 | 4.01 | 1.21 | 1.23 |
| LG | 21.36 | 20.36 | 2.78 | 2.90 | 6.91 | 4.35 | 66.2 | 6.96 | 3.99 | 1.24 | 1.22 |
| SLOT | 21.70 | 20.60 | 2.78 | 2.95 | 7.27 | 3.90 | 66.1 | 6.93 | 4.01 | 1.22 | 1.23 |
| S1 | 20.41 | 19.27 | 2.88 | 3.00 | 6.94 | 3.99 | 66.7 | 6.76 | 3.80 | 1.25 | 1.26 |
| CB2 | 20.66 | 19.67 | 2.92 | 2.90 | 6.95 | 4.00 | 66.6 | 6.79 | 3.96 | 1.26 | 1.26 |
| RT | 21.15 | 20.30 | 2.73 | 2.95 | 6.84 | 4.32 | 66.0 | 6.93 | 3.98 | 1.25 | 1.24 |
| C | 21.24 | 20.40 | 2.73 | 2.92 | 6.94 | 4.21 | 66.6 | 6.99 | 3.96 | 1.21 | 1.18 |
| CB1 | 20.48 | 19.73 | 2.88 | 2.85 | 6.95 | 3.98 | 66.4 | 6.78 | 3.97 | 1.27 | 1.26 |
| K | 20.72 | 20.24 | 2.94 | 2.94 | 6.92 | 4.00 | 66.3 | 6.96 | 3.99 | 1.25 | 1.23 |
| RET | 20.75 | 20.13 | 2.96 | 2.92 | 6.94 | 4.00 | 66.4 | 6.92 | 3.98 | 1.23 | 1.24 |
| WR2 | 20.27 | 20.70 | 2.97 | 2.91 | 6.91 | 4.09 | 66.7 | 6.93 | 3.98 | 1.29 | 1.23 |
| P | 20.26 | 19.97 | 2.95 | 2.90 | 6.93 | 3.99 | 66.3 | 6.94 | 3.98 | 1.26 | 1.26 |
| SAMWILL | 20.21 | 20.28 | 2.94 | 2.90 | 6.90 | 4.01 | 66.1 | 6.88 | 3.94 | 1.27 | 1.25 |
| FB | 20.40 | 20.48 | 2.96 | 2.93 | 6.95 | 4.00 | 66.5 | 6.97 | 3.96 | 1.24 | 1.22 |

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

| Slot | step 0: 99 / 60 (value) | step 1: 99 / 60 (value) | step 2: 99 / 60 (value) | step 2b: 99 / 60 (value) |
|---|---|---|---|---|
| LE | +4.5 / -1.4 (1.37) | +4.7 / -1.0 (0.82) | +5.0 / -0.8 (0.85) | +4.8 / -1.3 (1.06) |
| QB | +3.7 / -2.5 (1.00) | +6.3 / -7.0 (1.00) | +6.3 / -7.1 (1.00) | +4.9 / -6.6 (1.00) |
| RE | +4.3 / -1.4 (1.12) | +3.8 / -0.8 (0.60) | +4.1 / -0.9 (0.59) | +3.8 / -1.1 (0.71) |
| HB | +3.4 / -2.1 (0.82) | +3.9 / -2.0 (0.54) | +3.6 / -2.1 (0.49) | +3.9 / -2.4 (0.71) |
| DT2 | +1.8 / -0.9 (0.47) | +2.5 / -0.8 (0.31) | +2.5 / -0.7 (0.30) | +2.2 / -1.2 (0.50) |
| WR1 | +1.5 / -0.6 (0.35) | +0.9 / -0.7 (0.14) | +1.8 / -0.9 (0.24) | +1.4 / -0.9 (0.42) |
| DT | +1.6 / -0.8 (0.48) | +2.4 / -0.5 (0.28) | +2.1 / -0.9 (0.29) | +1.8 / -0.7 (0.40) |
| TE | +0.4 / -0.1 (0.06) | -0.0 / -0.6 (0.02) | -0.1 / +0.1 (-0.02) | +1.6 / -0.8 (0.32) |
| MIKE | +1.2 / -1.1 (0.26) | +1.8 / -0.6 (0.21) | +2.0 / -1.1 (0.29) | +1.4 / -1.1 (0.31) |
| LT | +1.2 / -3.1 (0.24) | +1.1 / -2.7 (0.17) | +1.2 / -2.8 (0.18) | +1.5 / -2.5 (0.30) |
| S2 | +0.9 / -0.5 (0.28) | +1.1 / -0.8 (0.13) | +1.0 / -0.8 (0.15) | +1.8 / -0.9 (0.29) |
| NICKEL | +1.5 / -0.9 (0.37) | +1.5 / -0.5 (0.24) | +1.4 / -1.0 (0.18) | +1.4 / -1.9 (0.28) |
| RG | +1.4 / -1.6 (0.44) | +1.1 / -1.3 (0.14) | +1.3 / -1.4 (0.16) | +1.1 / -1.4 (0.26) |
| LG | +0.9 / -1.5 (0.27) | +1.1 / -1.4 (0.12) | +1.2 / -1.1 (0.20) | +0.9 / -1.2 (0.22) |
| SLOT | +1.0 / -0.9 (0.26) | +0.6 / -0.5 (0.11) | +1.1 / -0.7 (0.18) | +1.0 / -0.2 (0.20) |
| S1 | +1.2 / -0.4 (0.18) | +0.6 / -0.8 (0.13) | +0.9 / -0.9 (0.14) | +1.0 / -0.4 (0.19) |
| CB2 | +1.0 / -0.7 (0.17) | +0.5 / -0.7 (0.11) | +0.6 / -0.5 (0.05) | +0.9 / -1.1 (0.17) |
| RT | +0.9 / -2.6 (0.28) | +1.5 / -2.4 (0.22) | +1.4 / -2.9 (0.22) | +0.7 / -2.6 (0.14) |
| C | +0.6 / -1.3 (0.19) | +0.8 / -1.1 (0.13) | +0.9 / -0.9 (0.15) | +0.7 / -0.7 (0.14) |
| CB1 | +0.3 / -1.3 (0.07) | +0.7 / -1.3 (0.05) | +0.4 / -1.0 (0.07) | +0.6 / -0.9 (0.13) |
| K | +0.6 / -0.2 (0.19) | +0.6 / -0.5 (0.09) | +0.4 / -0.1 (0.09) | +0.4 / -0.3 (0.10) |
| RET | +0.6 / -1.2 (0.16) | +0.8 / -1.1 (0.12) | +0.5 / -0.8 (0.04) | +0.5 / -0.5 (0.09) |
| WR2 | +0.8 / -0.3 (0.26) | +0.9 / -0.2 (0.15) | +1.1 / -0.3 (0.12) | -0.6 / -0.4 (0.06) |
| P | +0.4 / -0.4 (0.10) | +0.4 / -0.5 (0.04) | +0.2 / -0.4 (0.02) | +0.2 / -0.4 (0.04) |
| SAMWILL | +0.5 / -0.3 (0.03) | +0.0 / -0.2 (0.00) | +0.3 / -0.2 (0.02) | -0.2 / -0.7 (-0.04) |
| FB | +0.0 / +0.2 (0.04) | +0.0 / -0.1 (-0.01) | +0.2 / -0.1 (0.02) | -0.2 / -0.1 (-0.07) |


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
