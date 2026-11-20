# Review: fast mode, the position impact grid and defensive packages

_Sim session, 2026-11-20, for Rob. The brief: docs/handoffs/sim-fastmode-impact-packages.md. Every choice made without
asking is in docs/handoffs/sim-fastmode-inferences.md. Nothing here has been played with a controller._

## A. Fast mode (rulebook section 29)

**What it is.** A switch on the game (`GameSetup::fast.on`) for games nobody watches. The same engine plays the same
football (calls, coverage, the QB's reads, line play's dice, tackling, coaching, energy, injuries), but the players
decide once every two ticks instead of every tick and the physics moves those two ticks in one go.

**How fast.** On one core a full game takes about 0.1 s (9.9 games a second) and a fast game 0.06 s (17 a second). On
all 32 cores of this machine: about 110 full games a second, 190 fast - a 272-game season in under two seconds. The
full engine also got 1.7 times faster today (5.9 games a second this morning) without changing a single result.

**How close it is.** A new tool (`tune --fastcheck`) plays the same seeds both ways and compares 13 league numbers
(their averages and their spread), the protection-by-coverage table, play-action, screens and the run game, against
a rule written before tuning. Result: it **matches on 4 of 5 independent samples of 400 games** (measured before the packages; after them the
same small lean shows, one sample passing and one not). What's left is a small, steady lean: fast mode's passing game is
about 1.5% better (about +0.1 yards an attempt). Inside that: bubble screens gain about a yard more (cause not
found), boots take more sacks, everything else is level. Details: docs/tuning-fastmode.txt.

**What it needed.** Deciding once a step makes everyone react a moment late, which favours whoever acts first (the
rusher, the receiver). Five fixes, each measured: the hands lock at the tick the blockers would have met with a
slightly longer arm, everyone reads the field half a step fresher, a beaten blocker's grab is likelier, and
receivers and tacklers brake for where they'll be. Without them fast mode gave up 5 points more pressure and the
passing game ran 4% hot.

**A limit found later:** fast mode may understate a great offensive line (a 99 left tackle +0.4 fast against +2.3 full
on one code version, +0.7 against +1.2 on the current one). League averages match; player and position values should
come from the full engine.

**Not built:** dice-only line play (the other half of decision 25). The coarse step gave the speed; line play is about
a quarter of a game's time, so it would add at most ~25% and needs its own checking.

## B. Position impact (#34 - a DRAFT run)

#34 isn't approved, so this used its recommended answers and nothing reads the results yet.

**What was measured.** Two even teams; one slot of one team set to 60, 90 or 99 and the same 3,000 games played with
and without it (home and away), on the **full engine** with the packages in: 26 slots, 237,000 games, plus five slots
in fast mode for comparison. (A first fast-mode run of 312,000 games showed fast mode understating a great left
tackle, so the grid that counts is the full engine's.)

**What came out** (points a game at 99 / at 60, against an even team; value a rating point with QB = 1):

| Slot | At 99 | At 60 | Value a point (QB = 1) |
|---|---|---|---|
| Left end | +4.5 | -1.4 | 1.37 |
| Right end | +4.3 | -1.4 | 1.12 |
| QB | +3.7 | -2.5 | 1.00 |
| Back | +3.4 | -2.1 | 0.82 |
| Defensive tackles | +1.6 / +1.8 | -0.8 / -0.9 | 0.47-0.48 |
| Right guard | +1.4 | -1.6 | 0.44 |
| Nickel | +1.5 | -0.9 | 0.37 |
| WR1 | +1.5 | -0.6 | 0.35 |
| Tackles (L / R) | +1.2 / +0.9 | -3.1 / -2.7 | 0.24 / 0.28 |
| Mike | +1.2 | -1.1 | 0.26 |
| Centre | +0.6 | -1.3 | 0.19 |
| Kicker / punter | +0.6 / +0.4 | -0.2 / -0.4 | 0.19 / 0.10 |
| Outside corners | +0.3 / +1.0 | -1.3 / -0.7 | 0.08 / 0.17 |
| Tight ends' blocking, fullback | about 0 | about 0 | 0.04-0.06 |

(Standard error about 0.3 points a cell.)

**The headline:** the order is wrong in ways that matter for pay and the draft. A 99 end (+4.3 to +4.5) is worth more
than a 99 QB (+3.7) and a 99 back nearly as much (+3.4); corners and safeties barely move games; tackles matter as weak
links (-2.7 to -3.1 at 60) but a 99 tackle is only a little better than a 75. Likely causes are in the report
(docs/reports/position-impact.md): the QB's ratings move little, the tackling model rewards elusive backs a lot,
line play saturates at the top, and the separation model is flat across receiver and corner ratings.

The draft table is data/players/position-values.json; the full tables and the slot-setter (which ratings each slot
sets) are in the report and docs/reports/json/position-impact.json.

## C. Defensive packages and the flexed tight end (rulebook section 30)

**What changed.** The defence now picks a package for each snap: base (4-3), nickel (4-2-5: a slot corner and two
linebackers), dime (4-1-6) and big nickel (a third safety as the fifth defensive back), by the offence's personnel
and the down, at the rates in the research (PFF). Before, the sim's "nickel" against 11 personnel was really a dime
(two defensive backs with the Mike). The nickel's second linebacker is the Sam or the Will by the tight end's side.
On offence the tight end now sometimes lines up in the slot (the flexed tight end), and defences answer with the big
nickel. Each player's snaps count in the role he played (dime, big nickel, flex TE are new), for management.

**Measured** (400 games): base 21%, nickel 61%, big nickel 6%, dime 12%; the dime on 42% of 3rd and 7+ (NFL 2023-25:
base 21-30%, nickel 59-67%, dime ~10%; dime 43% of 3rd-and-7-10). The flexed tight end is on 11% of snaps.

**Its effect on the league:** the defence got stronger - 20.8 points a team (22.0 before, target 21-24), 4.01 yards a
carry (4.13), 6.87 a pass (7.11), 2.77 sacks (2.49). Points are just under the target. I didn't retune it: the
packages are the research's, and whether to give the offence something back (and what) is your call.

**Not built:** the gadget (needs jet sweeps and reverses in the run book first); goal-line and short-yardage
defences; coverage calls that depend on the package; a coordinator's small-ball / big-on-big dial.

## Questions for Rob

1. **Fast mode's lean:** is "matches on 4 of 5 samples, passing game about 1.5% hot" good enough for background games,
   or should I keep tuning (the bubble screen and the boot are the places to look)?
2. **Dice-only line play:** build it now (at most ~25% more speed), or leave fast mode as it is?
3. **#34:** the impact order says the QB, receivers and secondary matter too little and the back and the ends too
   much. Which do you want fixed first? (The report lists likely causes; the grid already includes the packages.)
4. **Packages and scoring:** points fell to 20.8 (target 21-24). Leave it, or tune something back - for example the
   nickel linebacker's coverage, or the dime's share?
5. **Flexed tight end rates** (15% of 11-personnel snaps, 40% on passing downs) are my estimates - no sourced rate in
   the research. OK as placeholders?

## Commits

- 5bb6af3 Fast mode for background games; contact broad phase (full engine 1.7x faster)
- 851e554 Defensive packages and the flexed tight end; the position impact harness
- (B) the position impact report, draft values and this review

All tests pass, the six replays match and Unreal builds at each commit.
