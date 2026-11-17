# 08. Play-calling tendencies and situational football (modern pro, 2015+)

Researcher slice 8 of 9, 2026-11-17. Feeds the play-call AI (sim) and coordinator / game-plan data
(management). Numbers carry year and source; anything I could not source to a page is marked **(est.)**
and comes from general knowledge of nflfastR-era play-by-play analyses. Treat (est.) values as starting
points to tune against, not facts.

## Summary

Modern NFL play-calling is driven by down, distance, score and clock far more than by "philosophy":
roughly half of first downs are dropbacks, about 60% of second-and-long, and 85-95% of third-and-3-plus,
while a team's own lean (pass rate over expected, PROE) only moves it about +/-10 points. The league
passed the most around 2020 and has run more each year since: neutral-script pass rate 59.0% (2023),
57.3% (2024), 57.4% (2025, PFF), with the run share up about 2 points in 2024 as defenses lived in
two-high shells (63% of pass snaps in 2024, up from 44% in 2019). The biggest change of the period is the
fourth down: attempts rose from about 450 a season (2014) to 766 (2024) and 837 (2025), 4th-and-1 go rate
from 42% to 71% (88% in plus territory), with conversions at 55-57%. Two-point tries sit near 10% of
touchdowns and convert 41-55% from year to year (about 48% long run, the break-even vs a 94% PAT). Third
downs convert about 37-39% league-wide because about half of third downs are 7+ yards: 3rd-and-1-2
converts about 63%, 3-6 about 47%, 7-10 about 34%, 11+ about 16%. The sim's 44% comes mostly from too few
long third downs, which in the NFL are made by stuffed runs, sacks, incompletions and offensive penalties.
Coordinator aggression varies a lot: 4th-down go rate 9-30% by team, PROE -10 to +9, 3rd-down blitz rate
19% to 60%+. For the AI, coach traits should split into **aggression** (moves the mean: go rates, PROE,
blitz, 2-point) and **game management** (how close to the correct decision: timeouts, clock, kneel, chart),
a split the sources support: the same coach can be aggressive and still poor at managing the clock.

---

## 0. Definitions used below

- **Pass rate** = dropbacks / (dropbacks + designed runs). Dropbacks include sacks and scrambles (the
  nflfastR `pass` flag). Kneels and spikes are excluded.
- **Neutral situation** varies by source. PFF: score within 3, excluding two-minute and four-minute
  situations. Neil Paine / nflfastR style: 1st-2nd down, 10 or less to go, between the 20s, within 7
  points, quarters 1-3. Win-probability filters (20-80%) are also common.
- **PROE** (pass rate over expected): a team's dropback rate minus what an average team would do given
  down, distance, field position, quarter, clock and score (Sharp, nfelo, nflfastR `pass_oe`). League
  average is 0 by construction.
- **Field zones:** own 1-20 ("backed up"), own 21 to opp 21 ("open field"), red zone (opp 20 and in),
  high red / low red (20-11 / 10-1), goal-to-go.

---

## 1. Run/pass by down and distance

### 1.1 League pass rate by down and distance (all situations; 2021-2024 shape)

| Situation | Pass rate (dropbacks) | Notes |
|---|---|---|
| 1st and 10 | 47-52% (est.) | 51.5% in the first half in 2018, a record then (33rd Team via search). Neutral 1st-and-10 has fallen a few points since 2020 (est.) |
| 1st and 15+ (after penalty) | 60-65% (est.) | |
| 2nd and 1-3 | 35-45% (est.) | Shot plays common here ("free play"): 2nd-and-short has the highest deep-pass share of any early down (est.) |
| 2nd and 4-6 | 50-55% (est.) | |
| 2nd and 7-10 | 58-64% (est.) | |
| 2nd and 11+ | 65-72% (est.) | Screens and draws are a big share of the "runs" and short passes here |
| 3rd and 1 | 30-40% (est.) | QB sneak dominant; sneaks on 4th-and-1/2 converted 82.4% (192/233, three seasons to 2023, Sharp) |
| 3rd and 2 | 50-60% (est.) | |
| 3rd and 3-6 | 85-90% (est.) | |
| 3rd and 7-10 | 92-95% (est.) | |
| 3rd and 11+ | 85-92% (est.) | 8-15% "give-up" draws/screens, more when leading or backed up |
| 4th down, going for it, 1 yd | 35-45% (est.) | Sneaks and power runs |
| 4th down, going, 2-3 yd | 65-75% (est.) | |
| 4th down, going, 4+ yd | 90%+ (est.) | |

Whole-season context: run rate 40.6% in 2024, up more than 2 points on 2023 (The Analyst); 57% of all
plays were passes in 2022 (Paine). Neutral pass rate: 59.01% (2023), 57.30% (2024), 57.44% (2025), PFF.

### 1.2 Neutral pass rate trend and why

- Passing peaked around 2018-2020 (league "analytics" push: early-down passing has higher EPA). The
  pass-run EPA gap was widest this century in 2015, reached near parity in 2022, and passing regained a
  slight lead in 2023 (Paine). Early-down neutral passing still carries a large EPA premium.
- 2022-2025: defenses moved to two-high shells (44% of pass snaps in 2019 to 63% in 2024, NGS via NFL
  Football Operations). Two-high plus light boxes makes runs better, so offenses ran more: PFF rushing
  success 30.1% in 2024 vs 28.8% in 2023; yards after contact per carry best since 2006 (PFF). Deep
  passes (20+ air yards) fell to 2,359 in 2024, fewest since 2009 (PFF).
- Weekly league PROE in early 2025 drifted 0.0 to -3.8 (FanDuel), i.e. teams called runs more than the
  2024-trained models expected.

### 1.3 Team spread (PROE)

| Season / source | Most pass-heavy | Least | Spread |
|---|---|---|---|
| 2026 to date, nfelo (27 teams visible) | CIN +9.0% | MIA -10.3% | ~19 pts |
| 2026 to date, nfelo, raw pass rate | CIN 67% | BUF, JAX 54% | 13 pts |
| Typical full season (est.) | +7 to +10 | -8 to -12 | 15-20 pts |

Rule of thumb for the AI: a coordinator's lean is a shift of about -10..+10 points on the situational
base, with the league standard deviation about 5 points (est.). It does not replace the situational table.

---

## 2. Field zone

### 2.1 Red zone and goal-to-go

| Zone | Pass rate | Source |
|---|---|---|
| Red zone overall | pass:run 1.15 (2022), 1.09 (2023), 1.15 (2024), i.e. 52-53% pass | SIS |
| Opp 10 and in | about 50/50 | Sharp (older seasons) |
| Opp 5 and in | about 45% pass (55% run) | Sharp |
| 3rd/4th down at the 2 (2024) | 81% pass (47 of 58), 47% scored | Fox Sports |
| 2-point try (2024) | 73% pass | Fox Sports |

- Red-zone success rate, last decade: passes 42.1%, runs 46.2% (outside the red zone: passes 46.7%,
  runs 40.5%) (SIS). Runs are relatively better in the red zone because the field compresses: no deep
  safety help needed, more man coverage, less space to throw into. 2024 red-zone pass success fell to
  37.3%, the worst in a decade; red-zone on-target rate 68.5% vs 78.7% elsewhere (SIS).
- Goal-to-go shape: heavier personnel (12/13/22), QB sneak / "tush push" style plays at the 1 (est. for
  frequency), fades and rubs vs man, play-action boots.
- Defense in the red zone: more man (Cover 1, Cover 0 inside the 5), bracket rules, fewer deep zones;
  the sim already has this (rulebook 12).

### 2.2 Backed up (own 1-10)

- Run rate rises on 1st and 2nd down (fear of safety/turnover); fewer deep drops; max protection on
  passes (est.: pass rate 5-10 points below the open-field base on early downs).
- Three-and-out often ends with a give-up run on 3rd-and-long to set the punt (est.).

### 2.3 Plus territory / fringe field goal range (opp 30-40)

- Coaches avoid sacks and negative plays (they push the team out of field goal range): more quick game,
  more runs on 3rd-and-long once in range (est.).

---

## 3. Score and time

### 3.1 Trailing / leading (NFL Football Operations, first downs 2006-2021, before field goal range)

- Trailing teams lean toward passing from late in the 3rd quarter; late in games, a trailing team passes
  on close to 90% of first downs.
- Margin matters more than clock alone: trailing by two scores, 80% pass vs 68% trailing by one score
  (same study).
- Final 2 minutes of the 1st half: about 75% of first downs are passes.
- Leading: offenses use about 0.8 s more of the play clock per snap than in neutral (Fantasy Footballers,
  3-season average); neutral play-clock use 36.8 s (2023, Establish The Run).

### 3.2 Four-minute offense (leading in the last ~4-6 minutes)

Goal: end the game without giving the ball back. Typical behaviour (coaching norm; rates est.):
- Run rate on 1st and 2nd down 70-80% (est.); 3rd-and-long often a safe throw or a run that keeps the
  clock moving and sets up the punt or field goal.
- Run the play clock down to 1-3 s every snap; stay in bounds; ball carriers go down in bounds; QB avoids
  incompletions (incomplete pass stops the clock).
- Many coaches now **pass to close** on 3rd down with a good QB (a first down ends the game; a punt does
  not), and the analytics view (nflfastR WP) says over-running in four-minute is a common error (est.).

### 3.3 Two-minute offense (trailing or tied, end of either half)

- No huddle, pass 85-95% (est.), sideline and middle-of-field throws, spike to stop clock when out of
  timeouts, save timeouts for after runs/completions in bounds.
- Defense against it: no blitz, keep everything in front, 2-high or "prevent" (three-man rush, deep
  zones), already modelled (rulebook 12).

### 3.4 End of first half

- The "take a knee with 40-50 seconds left at our own 20" decision is common and is usually wrong by WP
  models when the team has timeouts and a competent QB (est.; widely discussed by nflfastR analysts).
- Common good practices: use timeouts on defense to get the ball back if the opponent is backed up on
  3rd down with 1:30+ left; take the ball after the two-minute warning with all three timeouts and drive
  for a field goal; "double score" (score at end of the 1st half, receive the 2nd-half kickoff).

---

## 4. Third downs

### 4.1 How often each distance comes up

Passes only, 2012 (Football Perspective, Chase Stuart, n = 5,895 third-down passes; runs on 3rd-and-short
are excluded, so short is under-counted):

| 3rd and | Share of 3rd-down passes | Pooled conversion |
|---|---|---|
| 1-3 | 20.5% | 47.3% |
| 4-6 | 27.3% | 42.2% |
| 7-9 | 22.3% | 33.5% |
| 10+ | 29.9% | 24.1% |

Average third down: 3rd and 7.3 (2017, PFF); 1st downs average 10.0 to go, 2nd downs 8.1.

**All third downs, runs included (modern estimate for the sim to target):**

| 3rd and | Share (est.) |
|---|---|
| 1-2 | 18-22% |
| 3-6 | 25-28% |
| 7-10 | 28-32% |
| 11+ | 18-22% |
| average distance | 7.0-7.5 |

### 4.2 Conversion rate by distance

| 3rd and | Conversion | Source |
|---|---|---|
| 1-2 | 62.8% | PFF via WOKV (2025 article, recent seasons) |
| 3-6 | 46.8% | same |
| 7-10 | 34.4% | same |
| 11+ | 16.3%; 16.4% in 2024, worst since 2013 | same; PFF 2024 lessons |
| smoothed by yards (passes, 2012) | rate = 0.530 - 0.0224 d - 0.0001 d^2 (51% at 1, 30% at 10, 5% at 20) | Football Perspective |
| League, all 3rd downs | 41.6% (2020 peak), 38.8% (2023), about 37-39% (2024-25) | The Analyst, 33rd Team |
| Best team on 3rd-and-7+ (2024) | 36.4% (TB) | PFF |

Throwing past the sticks: on 3rd-and-long, throws short of the sticks rarely convert (YAC needed), so
good offenses throw at or past the line to gain; league "vs sticks" averages about -1 yd (nfelo 2026).

### 4.3 Why the sim converts 44% (rulebook 20, tuning-game.txt)

The NFL rate is a weighted mix: about 0.20 x 63 + 0.27 x 47 + 0.30 x 34 + 0.20 x 16 = 38-39%. The sim
hits 44% mainly because the mix is too short. What makes NFL 3rd-and-longs (in rough order):
1. **Negative and zero runs:** 15-20% of NFL runs are stuffed (sim about 10%).
2. **Incompletions on 1st and 2nd down:** about 35% of early-down passes (est.) leave 2nd/3rd-and-10.
3. **Sacks:** 6-7% of dropbacks (sim's per-game count is right, but check that early-down sacks happen).
4. **Offensive penalties:** false starts, holding, illegal formation, about 2-3 accepted per team-game
   (est.), many on early downs, each creating 1st-and-15/20 or 2nd-and-long. The sim has only holding.
5. **Play-calling:** NFL early-down calls include low-variance concepts that often gain 0-3; teams also
   throw deep on 2nd-and-short (a miss gives 3rd-and-short, a hit is explosive).

The sim's first downs are also low (17.4 vs 18-21) while conversion is high: early downs produce too few
first downs outright, so too many drives reach a makeable third down. That points to too little variance
on early downs (few stuffs and few explosives), not too little efficiency.

### 4.4 Third-down call tendencies

| 3rd and | Offense | Defense |
|---|---|---|
| 1-2 | Run 40-65% (sneak, inside zone, power), or quick pass vs loaded box; play-action shot sometimes | Heavy front, man (C1/C0), run blitz |
| 3-6 | Quick game, option routes, rubs and mesh vs man, RB checkdown | Peak pressure down: blitz and sim pressure highest, C1 and fire zone |
| 7-10 | Dropback, sticks routes, deeper crossers, screens vs blitz | Two-high, 3-deep sticks coverage; some 3-man rush/drop 8 |
| 11+ | Screens, draws, checkdowns to set up 4th or punt | Deep zones, rally and tackle short of sticks |

---

## 5. Fourth down

### 5.1 League trend

| Season | Attempts | Conversion | Source |
|---|---|---|---|
| 2014 | 451 | 46% | Fox Sports |
| ~2015 | 16.7 per team | | PFF |
| 2017 | | 223 conversions total | AP via Fox |
| 2023 | | 51.8% | UW-Madison |
| 2024 | 766 (60% more per game than 2014) | 57% (PFF 56.2%, highest since 2018) | Fox, PFF |
| 2025 | 837 (record, with a week left); PFF counts 30.75 per team | 462 conversions (record), about 55%; 59.7% at midseason, highest since 2000 | AP via Fox, PFF |

- 4th-and-1: go 42% (2014) to 71% (2024), converting 65% then and 71% now. In plus territory: 70% to 88%
  go, 64% to 72% converted; only 3 punts on 4th-and-1 in plus territory in 2024 (Fox).
- Punts from inside the opponent's 40: 93 (1994), 15 (2024) (Fox). Fourth-down plays inside own 40
  before the 4th quarter: 9 (1994), 67 (2024).
- Punts per team-game: 3.54 in 2025, record low (AP). Long field goals also rose: 105 tries from 55+ in
  2025 (AP); 57+ yd make rate 58.2% in 2024 (PFF).
- PFF's model agreed with coaches' fourth-down decisions only 74.5% of the time in 2024 (lowest since
  2012): going more is not the same as deciding better.

### 5.2 Conversion rate by distance (for the sim's go decision and outcome check)

| 4th and | Conversion | Source |
|---|---|---|
| 1 | about 71% (2024); QB sneaks on 4th-and-1-2 82% | Fox; Sharp |
| 2-3 | 55-62% (est.) | |
| 4-6 | 42-48% (est.) | Wharton note: 40% base rate for 5 to go (all downs) |
| 7-10 | 28-35% (est.), close to 3rd-down rates | |
| 11+ | 15-20% (est.) | |
| All attempts | 52-57% (2023-2025) | above |

### 5.3 Decision models

- **nflfastR / Ben Baldwin "4th down bot"**: compares win probability of go / punt / kick, using
  conversion probability by distance, field goal make rate by distance, punt net, then WP from the
  resulting state. Posts recommendations live (@ben_bot_baldwin, 11,000+ by early 2025). Rams were the
  least aggressive team by this measure 2017-2024; McVay's 2025 Next Gen Stats "optimal go rate" was
  85.7%.
- **NGS "optimal go rate"**: share of model-recommended go situations where the team went (Bears 82.6%,
  10th in 2025): league-wide, teams go on roughly 75-85% of "should go" spots now (est. from these).
- **PFF aggressiveness**: go frequency vs historical norm for the same situation (field position, score,
  time, timeouts, distance), tiers Daring to Conservative. Week 5 2024: Eagles +0.94, Bills +0.93 vs
  Chargers -0.65.
- **Uncertainty**: Brill, Yurko and Wyner ("Analytics, have some humility", arXiv 2311.03490) show many
  model recommendations are within the error bars; only large WP gaps are clear calls. Design implication:
  a coach should only be "wrong" in the sim when the gap is big; near-even calls are style.

**Rule-of-thumb go chart a model would produce (neutral score, 1st-3rd quarter, average offense and kicker)
(est., consistent with the 2024 4th-and-1 go rates above):**

| Ball on | 4th and 1 | 2 | 3 | 4-5 | 6-9 | 10+ |
|---|---|---|---|---|---|---|
| Own 1-20 | punt (go if late/trailing) | punt | punt | punt | punt | punt |
| Own 21-34 | go | punt/close | punt | punt | punt | punt |
| Own 35-49 | go | go | close | punt | punt | punt |
| Opp 49-40 | go | go | go | close | punt | punt |
| Opp 39-30 (FG 47-57) | go | go | go | go/close | FG or punt (kicker) | FG/punt |
| Opp 29-10 | go | go | close vs FG | FG | FG | FG |
| Opp 9-1 | go | go | go/close | FG/close | FG | FG |

Actual 2024 coach behaviour lags this: go about 70-90% where the chart says "go" at 1-2 yards, 30-60% at
3-5 yards in plus territory, under 10% in own territory except 4th-and-1 (est.).

### 5.4 Team spread

| Measure | Most | Least | Source |
|---|---|---|---|
| Attempts, 2021-25 (5 seasons) | DET 198, CLE 187, CAR 183 | SEA 90, SF 103, CIN 104 | PFF |
| 4th-down go rate, 2026 to date | CAR 30.4% | DEN 8.8% | nfelo |
| Avg go spot (yards to end zone), 2024-25 | MIN/DET/HOU about 29 | LV about 46 | SIS |
| Conversion 2021-25 | KC 67% | ARI 46.9% | PFF |
| Agreement with PFF model 2021-25 | BUF 81.2% | DAL 71.6% | PFF |

So the most aggressive team goes about 2-3.5x as often as the least; and aggression, conversion skill and
decision quality are three separate things (Seattle: fewest attempts, second-best model agreement).

---

## 6. Two-point tries

| Measure | Value | Source |
|---|---|---|
| Attempt rate after TDs | 6% or less each year 2003-2014; about 10% since 2017; 9.8% in 2024 (135 tries) | Fox |
| Conversion | 55% (2023), 41% (2024, lowest in 15 years); 47.6% five-season average; 48% since 2015 (PAT 94.4% since 2015) | Fox, UW, AP |
| Pass / run | 73% of tries are passes; 2024: pass 37%, run 50%; 1999-2024: pass 43.4%, run 54.9% | Fox, Squarespace analysis |
| When | 72% of 2024 tries came in the 4th quarter | Fox |
| Team spread, 2026 to date | DEN 23.8% of TDs; ARI/CHI/IND 0% | nfelo |

Break-even: 2-point rate x 2 = PAT rate x 1 gives 47-48%. So early-game choice is close to neutral, and
the decision is mostly a late-game chart.

**Late-game chart (margin after the touchdown, before the try; 4th quarter; standard chart):**

| Margin after TD | Go for 2? | Why |
|---|---|---|
| Down 2 | Yes | ties |
| Down 5 | Yes (most charts) | down 3 = FG ties |
| Down 8 | Analytics yes (about 59% to win vs ~50% kicking); a record 9 teams did it in 2025; coaches split 20/20 in the last 10 minutes since 2023 | AP |
| Down 9/10 | Mostly kick (est.) | |
| Down 1 | Kick to tie late, go to win only in the final seconds or with a weak defense | |
| Up 1 | Yes | up 3 |
| Up 5 | Yes | up 7 |
| Up 12 | Yes | up 14 |
| Up 4 / Up 11 / Up 15 | Chart-dependent (est.) | |
| Anything else | Kick | |

Defense on 2-point tries: teams install about two calls a week (Commanders: same look on 6 of 9 tries,
Fox), mostly man or tight red-zone zone.

---

## 7. Clock and timeout norms

- Three timeouts per half; they do not carry over. Norm: keep at least two for the last two minutes of
  each half; coaches rarely spend them on defense early (NFL Ops: timeouts worth saving are mostly called
  late in a half; under 5% are for injury stoppages or icing).
- **Wasted timeouts:** spending one to avoid a delay of game or to challenge-ready a bad play call early
  in the 2nd half is the classic error; also ending a half with timeouts unused when the opponent had the
  ball (est.).
- **Offense trailing late:** use the sideline, spike (costs a down, saves about 20-25 s vs a huddle) when
  out of timeouts, timeouts after in-bounds plays, hurry-up pace about 12-18 s between snaps (sim 14).
- **Offense leading late:** run the play clock to 1-3 s (about 40 s per snap), stay in bounds, avoid
  incompletions. "Kneel math": each kneel burns up to 40 s minus defensive timeouts; three kneels burn
  about 2 minutes if the defense has none.
- **Defense trailing late:** call timeouts after 1st and 2nd down runs to get the ball back with time; the
  two-minute warning works as a fourth timeout.
- **Kneel-downs:** victory formation when leading and the remaining downs x 40 s minus defensive timeouts
  covers the clock (sim does this); also at the end of the 1st half when the team is backed up with under
  about 30-40 s (common, est.); and "kneel on 3rd, punt on 4th" when not quite enough clock. Sim lacks
  end-of-half kneels and the "kneel then punt" case.
- **Running out the clock on 4th:** leading teams punt rather than kneel on 4th down; some teams take a
  deliberate safety or a delay-of-game penalty to drain time (est.).
- Teams appoint a "game management" staffer (33rd Team, 2022): the decision support is now routine.

---

## 8. Defensive calls by situation

| Situation | Blitz (5+) | Coverage tendency | Source |
|---|---|---|---|
| League average (all dropbacks) | 25-34% depending on definition: Sharp 25.9% (2025); PFF "about 33% for years"; 25.3% (2021, lowest since 2013) | 2-high on 63% of pass snaps (2024, 44% in 2019) | Sharp, PFF, NFL Ops |
| 1st/2nd down dropbacks | 27.1% (2020) | 2-high base (C4, C2, C6), C3 still the single most used (24 teams 25%+ in 2024) | Sharp, PFF |
| Early-down runs | defenses largely stopped blitzing early-down runs in 2024; sim pressures replaced them in 2025 | | MatchQuarters |
| 3rd down | about 34% average (PFF 2020 threshold); team range 19% (TB) to 61% (CLE), 2017 | 3rd 3-6: C1 / C0 / fire zone; 3rd 7+: 2-high, sticks | PFF |
| 4th down (pass) | team range 0% to 73% (small samples, 2017) | | PFF |
| Red zone / goal line | higher | man up (C1, C0 inside 5) | sim already |
| Two-minute / prevent | low (3-4 rush) | deep zones, sometimes 3-man rush + 8 drop | coaching norm |
| Team extremes | MIN (Flores) 56.9% (2024), 63.1% (2025); SEA 19.2% | | The Analyst, SI |

- Cover 3 usage fell in each of 2023 and 2024 (10,905 snaps, fewest since 2020); Cover 1 rose to 7,740
  snaps, most since 2021 (PFF 2024).
- Prevent (est.): used when leading by one score or more in the last 1-2 minutes with the offense needing
  a TD; 3-4 rushers, deep zones at 15-25 yd, give up the underneath; it costs about the same EPA per play
  as normal defense but saves time-weighted big plays. Many coordinators now play "sticks and deep" rather
  than true prevent.

The sim's call sheet (rulebook 12) already matches these shapes. Gaps: no early-down run/pass prior in
the defense (it should play more run-fit fronts on 1st-and-10 vs 12/21 personnel), no 3-man rush/drop 8
call for 3rd-and-very-long, no prevent call (it uses Cover 2/4 weights), no score-margin effect except
two-minute.

---

## 9. Sequencing and "setting up" plays

How real callers do it (The Ringer 2017 on Arians and McVay; coaching clinics):
- **Script:** 15-25 opening plays, but followed loosely; goals are to see how the defense adjusts to
  personnel and formations, get a key player touches early, and test planned "shots" (Arians brought 6
  shot plays a game, about 4 scripted).
- **Call sheet:** about 30 plays split half runs and half passes (Arians), organised by situation:
  openers, 1st and 10, 2nd and long / medium / short, 3rd-down sections by distance, red zone, goal line,
  two-minute, four-minute, shots, "get back on track" plays after a stalled 1st-down run (McVay).
- **Pairing / constraints:** a base play and its answer from the same look. Inside zone, then play-action
  off it; jet sweep, then the fake jet and a run the other way; screens once the defense pins its ears
  back; quick game after a sack (est., coaching norm).
- **Illusion of complexity** (McVay from Jay Gruden): same personnel and formation for different plays,
  different looks for the same play. Arians avoids the same pass from the same formation twice in a game.
- **Shot triggers** (coaching norm, est.): after a takeaway ("sudden change"), on 2nd-and-short, after a
  big gain, once the safety starts to fill on play-action.
- **Seeing ahead:** Whisenhunt and McVay both describe calling two or three plays ahead ("play the game
  before the game").

Sim-ready version: each call has a "family"; repeating a family raises the defence's read of it (P7 in
design doc 04); a run family that has been successful raises the value of its play-action pair; after a
negative play the caller prefers a "get back on track" (high-floor) call.

---

## 10. Self-scouting and tendency-breaking

- Weekly self-scout by down/distance, personnel, formation, field zone; a bigger one at the bye and after
  the season (Coach and Coordinator, X&O Labs, Ringer).
- What defences key on: run/pass by personnel and formation, direction by formation strength, motion
  tells, 2nd-and-short shot habits, red-zone favourites, 3rd-down concept repeats (McVay was burned
  repeating a 3rd-down concept too often against the Jets, 2017).
- Practical thresholds (coaching rule of thumb, est.): a formation or personnel group that is 75-80%+
  run or pass is a "tell"; coaches break it by calling the opposite 10-20% of the time, preferably in
  low-cost spots (1st and 10 in open field).
- Tendency-breakers are worth it only when the defense is actually keying it (the design doc's P7 says
  ~80% repeat gets read). For the AI: track own rates per (personnel x formation x down band); if any
  exceeds about 75% and the opponent's DC scouting is good, apply a pull toward 50/50 scaled by the
  coordinator's "self-scout" skill.

---

## 11. How much coordinators differ (spread summary)

| Dimension | Low team | High team | Notes |
|---|---|---|---|
| PROE | -10% | +9% | 2026 nfelo |
| Raw pass rate | 54% | 67% | 2026 nfelo |
| 4th-down go rate | 9% | 30% | 2026 nfelo |
| 4th-down attempts / season | ~18 (SEA 2021-25 avg) | ~40 (DET avg), 46 (CAR 2025) | PFF |
| 2-point rate of TDs | 0% | 24% | 2026 nfelo, small samples |
| No-huddle | 0.8% | 16.4% | 2026 nfelo |
| Blitz rate (all) | ~19% | 57-64% | MIN / SEA |
| 3rd-down blitz | 19% | 61% | 2017 PFF |
| aDOT | 5.6 | 9.7 | 2026 nfelo |

---

## 12. Play-call AI table (base rates by situation, with ranges)

All rates are a league-average coordinator; ranges are the realistic team spread. "Pass" includes
scrambles and sacks. "Shot" = called deep (20+ yd) concept as a share of passes.

### 12.1 Offense: run/pass

| Situation | Pass base | Range (team) | Shot share of passes |
|---|---|---|---|
| 1st and 10, open field, neutral | 0.50 | 0.40-0.60 | 0.14 |
| 1st and 10, backed up (own 1-10) | 0.42 | 0.30-0.52 | 0.08 |
| 1st and 15+ | 0.62 | 0.52-0.72 | 0.12 |
| 2nd and 1-3 | 0.40 | 0.30-0.55 | 0.22 |
| 2nd and 4-6 | 0.52 | 0.42-0.62 | 0.12 |
| 2nd and 7-10 | 0.61 | 0.50-0.70 | 0.12 |
| 2nd and 11+ | 0.68 | 0.58-0.78 | 0.08 (screens up) |
| 3rd and 1 | 0.35 | 0.20-0.55 | 0.10 |
| 3rd and 2 | 0.55 | 0.40-0.70 | 0.08 |
| 3rd and 3-6 | 0.87 | 0.80-0.93 | 0.06 |
| 3rd and 7-10 | 0.93 | 0.88-0.97 | 0.15 |
| 3rd and 11+ | 0.88 | 0.80-0.95 | 0.12 (draw/screen 0.10-0.15) |
| 4th and 1 (go) | 0.40 | 0.25-0.60 | 0.05 |
| 4th and 2-3 (go) | 0.70 | 0.55-0.85 | 0.05 |
| 4th and 4+ (go) | 0.92 | 0.85-0.98 | 0.20 |
| Red zone, 1st/2nd down (opp 20-11) | 0.53 | 0.45-0.62 | 0.05 (fades) |
| Opp 10-6 | 0.50 | 0.40-0.60 | |
| Opp 5-1 | 0.45 | 0.30-0.55 | |
| 2-point try | 0.73 | 0.55-0.90 | |

### 12.2 Modifiers (multiply the odds, or add points, then clamp)

| Condition | Effect on pass rate | Source |
|---|---|---|
| Trailing by 9+ in 4th quarter | early downs -> 0.80-0.90 | NFL Ops (80% vs 68% by margin; ~90% late) |
| Trailing by 1-8, last 5 min of 4th | early downs -> 0.75-0.85 | NFL Ops |
| Last 2 min of either half, not leading | early downs -> 0.75 (1st half), 0.90 (4th) | NFL Ops |
| Leading by 1-8, last 5 min (four-minute) | early downs -> 0.25-0.35; 3rd and 4+ stays pass-first | (est.) |
| Leading by 9+, 4th quarter | early downs -> 0.30-0.40 | (est.) |
| Leading by 17+, 2nd half (garbage time) | -0.10 on all downs | (est.) |
| Trailing by 17+, 2nd half | +0.10 to +0.15 on all downs | (est.) |
| Opponent has elite run D / weak pass D | +/-0.05 (game plan) | (est.) |
| Own run game succeeding this game (success rate > 50% on last 6 runs) | -0.03 to -0.05 ("feed the hot hand", a real coaching bias) | (est.) |
| Weather: heavy wind/snow | -0.05 to -0.10 | (est.) |

Pace: neutral 36-38 s of play clock used (2023: 36.8); leading +1 s and up to the full 40; hurry-up
12-18 s between snaps.

### 12.3 Fourth down (go probability, neutral score, 1st-3rd quarter)

| Ball on \ to go | 1 | 2 | 3 | 4-5 | 6-9 | 10+ |
|---|---|---|---|---|---|---|
| Own 1-20 | 0.10 | 0.03 | 0.02 | 0.01 | 0 | 0 |
| Own 21-34 | 0.45 | 0.20 | 0.10 | 0.04 | 0.01 | 0 |
| Own 35-49 | 0.70 | 0.45 | 0.25 | 0.10 | 0.03 | 0.01 |
| Opp 49-40 | 0.88 | 0.70 | 0.50 | 0.30 | 0.10 | 0.03 |
| Opp 39-30 | 0.88 | 0.70 | 0.55 | 0.35 | 0.15 (else FG if ≤ kicker range) | 0.05 |
| Opp 29-10 | 0.75 | 0.50 | 0.30 | 0.12 | 0.03 | 0.01 |
| Opp 9-1 (goal to go) | 0.65 | 0.45 | 0.30 | 0.15 | 0.05 | 0.02 |

(est., calibrated so 4th-and-1 overall ≈ 0.71 and plus territory ≈ 0.88 as in 2024, and total attempts
≈ 24-26 per team-season as in 2024-25.) Late-game overrides: trailing in the 4th, go whenever WP of
punting/kicking is lower (the sim's current "trailing by more than 3 late" rule is a fair first proxy);
leading late, go rates drop about half except 4th-and-1 near midfield (est.).

Field goal range: kick up to about 57 yd (sim rule; matches 2024-25 55+ volume); 4th-and-1-2 inside the
opp 10 is a go far more often than a 20-yard field goal for aggressive coaches.

### 12.4 Two-point, timeouts, kneels

| Decision | Base rule |
|---|---|
| 2-point, Q1-Q3 | 0.04-0.08 of TDs (est.; league ~10% overall with 72% in Q4) |
| 2-point, Q4 | Follow the chart in section 6; down 8 = 0.45 go rate (coaches split 50/50) |
| Timeouts | Hold 2+ until under 2:00 of each half unless a delay-of-game/bad-look would cost more |
| Defense timeouts late | Trailing, opponent running clock: call after each in-bounds play when the offense can't kneel it out |
| End-of-1st-half drive | With 2 timeouts and 1:00+ from own 25+, attempt a drive (est.) |
| Kneel | Q4 victory formation (current rule); Q2 under ~0:35 and own side of 50 with no timeouts or bad field (est.) |

### 12.5 Defense: blitz and shell (league average; multiply by DC aggression)

| Situation | Blitz (5+) | Two-high share | Man share |
|---|---|---|---|
| 1st/2nd and 10, neutral | 0.22 | 0.60 | 0.30 |
| 2nd and long | 0.27 | 0.60 | 0.30 |
| 3rd and 1-2 | 0.35 | 0.30 | 0.60 |
| 3rd and 3-6 | 0.38 | 0.40 | 0.50 |
| 3rd and 7-10 | 0.30 | 0.65 | 0.30 |
| 3rd and 11+ | 0.18 | 0.75 | 0.20 (3-man rush 0.10) |
| Red zone | 0.30 | 0.35 | 0.55 |
| Goal line (5 and in) | 0.40 | 0.15 | 0.70 |
| Two-minute / prevent (defense leading) | 0.10 | 0.85 | 0.15 |

(est. shapes from the PFF/Sharp/NGS figures in section 8; the sim's current weights produce similar
numbers.)

### 12.6 Coach traits: how they shift the table

Split the two things the data shows are independent:

**Aggression (Conservative 0 ... Aggressive 100, 50 = league average).** Shifts *preferences*.
Let a = (aggression - 50) / 50, in -1..+1.

| Decision | Shift at a = +1 (Aggressive) | at a = -1 (Conservative) |
|---|---|---|
| 4th-down go probability | odds x 2.0 (≈ CAR/DET); go-zone extends 1-2 yd further and ~10 yd deeper into own territory | odds x 0.45 (≈ DEN/SEA) |
| PROE (offense) | +5 points on all early downs | -5 points |
| Shot share | +0.05 | -0.04 |
| 2-point attempts outside the chart | x 2.5; take "down 8" ~0.8 | x 0.3; "down 8" ~0.15 |
| End-of-half drive attempt | yes from own 20 with 0:45+ and 1 TO | kneel more |
| Four-minute | still throws on 3rd and 4+ | runs on 3rd and medium, punts |
| Defensive blitz (DC aggression, rulebook 12 already) | x (0.3 + 1.4 r) on pressure calls, matches 19-63% spread | |

**Game management (0-100).** Shifts *accuracy*, not preference. Each late-game or 4th-down decision is
computed from the WP-ish rule, then with probability p_err = 0.25 x (1 - GM/100)^1.5 (0 at 100, ~0.25
at 0; est.) the coach makes a typical error instead:
- 4th down: picks the conventional option (punt/kick) when the model says go and the WP gap is small;
  at very low GM also goes in silly spots.
- Timeouts: burns one early in the 2nd half; fails to use them on defense late; leaves a half with
  timeouts.
- Clock: lets the clock run while trailing (huddles under 2:00), or stops it while leading (incompletion
  calls, out of bounds).
- Kneels: kneels too early at the end of the 1st half, or fails to kneel when it could.
- 2-point chart: misreads (kicks down 2 late).
Only make the error *matter* when the model's WP gap is large (the "humility" paper): for close calls
treat both choices as fine.

**Other useful traits:** self-scout (how much the caller breaks its own tendencies, section 10),
"hot hand" bias (feeds what worked), and scheme lean (PROE from the scheme entry,
`tendencies.passRate` already in schemes.json).

---

## Data suggestions

For `schemes.json` / coordinator data (management side):

```json
"tendencies": {
  "passRate": 0.58,          // keep: scheme's neutral early-down lean
  "proe": 0.02,              // or derive from passRate - league base
  "playAction": 0.22, "deepShare": 0.14,
  "screenShare": 0.10,
  "noHuddle": 0.05,
  "fourthDownAggression": 50, // 0-100, becomes go-odds multiplier
  "twoPointAggression": 50,
  "selfScout": 50,           // tendency-breaking
  "paceNeutral": 37          // play-clock seconds used
}
```

Coach / coordinator ratings: `aggression` (offense and defense separately), `gameManagement` (head coach),
`playCalling` (OC: quality of matching calls to defense / situation), `selfScout`. Keep aggression and
game management separate: real coaches combine high go rates with poor model agreement (CLE, NYG) and low
go rates with high agreement (SEA).

Game-plan focus (design doc 04 A.3): run/pass balance moves PROE within -10..+10; blitz rate within the
DC's band; "attack" vs "protect the lead" sets the four-minute/garbage-time thresholds.

Situational table as data: store section 12.1 and 12.3 as `data/rules/playcall_base.json` keyed by
(down, distance band, field zone) so tuning does not need code edits.

## Rulebook gaps (priority order)

1. **Third-down mix (rulebook 20):** too few 3rd-and-longs. Add early-down variance: more stuffed runs
   (target 15-20%), offensive pre-snap and holding penalties at NFL rates, keep early-down sack rate; then
   re-check 3rd-down distance shares against section 4.1 and conversions against 4.2. Log a 3rd-down
   distance histogram in `tuning-game.txt` (target 1-2 ≈ 20%, 3-6 ≈ 27%, 7-10 ≈ 30%, 11+ ≈ 20%).
2. **Fourth-down decisions (rulebook 19):** today only 4th-and-1 in the opponent's half; the NFL goes on
   71% of all 4th-and-1 and often at 2-3 yd in plus territory and 4th-and-1 near midfield. Replace with
   the 12.3 grid x coach aggression; add go-for-it in own territory at 4th-and-1 (rare, aggressive
   coaches). Target about 24-26 attempts per team-season and ~55% conversions.
3. **Two-point tries (rulebook 20 says not built):** add the try, the chart (section 6) and a ~48%
   base conversion (run 50-55%, pass 40-45%).
4. **Coach traits:** no head-coach aggression or game-management rating in the sim; only DC dials.
   Add offensive aggression (PROE, shots, 4th, 2-point) and game management (error model, 12.6).
5. **Score/clock modifiers on run/pass:** sim uses "late" = last 5 min of Q4 and the 1st-half two
   minutes; add margin bands (one score vs two scores, NFL 68% vs 80%), garbage time, and an
   earlier (late Q3) trailing lean. Four-minute currently `p_run x 1.6`: on 1st down gives ~0.83 run,
   a bit high (target 0.65-0.75), and should keep passing on 3rd-and-4+.
6. **Timeouts:** offense/defense timeout use is only modelled in the kneel rule; add defensive timeouts
   late when trailing, offensive timeouts in two-minute, spikes, and end-of-1st-half kneels.
7. **Defense:** score-margin effects beyond two-minute, a prevent/3-man rush call for 3rd-and-very-long
   and end of game, early-down run-fit tendencies by offensive personnel (needs personnel, rulebook 20).
8. **Sequencing and self-scout:** concept families, play-action pairing (needs play-action), "get back on
   track" after negative plays, and opponent tendencies on the call sheet (rulebook 20 lists this).
9. **Penalties beyond holding:** needed for 1st-and-15/2nd-and-long situations (also feeds item 1).

## Sources

- https://www.footballperspective.com/tag/third-downs/ : 2012 third-down passes by yards to go, smoothing formula.
- https://www.wokv.com/news/local/importance-staying-ahead-sticks-nfl/2NWDDFZXEFGG3CWN2JVHXSDWCQ : PFF 3rd-down conversion by bucket (62.8/46.8/34.4/16.3).
- https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season : 3rd-and-11+ 16.4% (2024), 4th-down 56.2%, model agreement 74.5%, coverage and RPO trends.
- https://www.pff.com/news/nfl-top-offenses-third-down-2024 : team 3rd-and-long leaders (TB 36.4%).
- https://theanalyst.com/articles/why-nfl-scoring-keeps-going-down : 3rd-down rate 41.6% (2020) to 38.8% (2023).
- https://the33rdteam.com/?p=74981 : early 2024 3rd-down rate 37%, early-down completion first-down rate.
- https://theanalyst.com/articles/whats-behind-drop-in-2024-nfl-passing-stats : 2024 run rate 40.6%, passing efficiency trends.
- https://neilpaine.substack.com/p/will-passing-still-be-king-in-2024 : pass vs run EPA trend, neutral definition, 57% pass (2022).
- https://www.pff.com/news/projecting-2026-fantasy-volume-through-neutral-situation-pass-rates : neutral pass rate 59.0/57.3/57.4% (2023-25) (via search summary; paywalled).
- https://nfeloapp.com/nfl-power-ratings/nfl-team-tendencies : 2026 team PROE, pass rate, 4th-down go rate, 2-point rate, no-huddle spreads.
- https://www.sharpfootballanalysis.com/stats-nfl/nfl-pass-rate-over-expected/ : PROE definition.
- https://fanduel.com/research/adjusted-nfl-pace-and-pass-rate-report-ranking-week-5-s-fastest-games-2025 : 2025 weekly league PROE drift.
- https://www.sportsinfosolutions.com/?p=6852 : red-zone pass:run ratio 2022-24, red-zone success and on-target rates.
- https://www.sharpfootballanalysis.com/?p=36848 : red zone inside 10 / inside 5 run-pass split (older seasons; via search).
- https://www.foxsports.com/stories/nfl/why-nfl-offenses-going-fourth-down-more-than-ever : 4th-down attempts 1994-2024, 4th-and-1 go rates, plus-territory punts.
- https://www.foxsports.com/articles/nfl/nfls-fourthdown-revolution-and-new-rules-lead-to-recordlow-punts-in-2025 : 2025 record 837 attempts, 462 conversions, 3.54 punts/game, 55+ yd FGs.
- https://www.pff.com/news/identifying-the-nfls-most-and-least-aggressive-teams-on-fourth-down : 2021-25 team attempts, conversion, model agreement; 30.75 per team in 2025.
- https://pff.com/news/nfl-fourth-down-aggressiveness-week-5 : PFF aggressiveness metric methodology (2024).
- https://www.sportsinfosolutions.com/?p=8376 : 4th-down attempts and average go spot by team, 2024-25.
- https://bracketology.engr.wisc.edu/nfl-analytics-recap-of-the-2024-regular-season/ : 2024 4th-down 56.8%, 2023 51.8%, 2-point 40% vs 56.5%.
- https://www.therams.com/news/feature-why-sean-mcvay-has-been-more-aggressive-than-ever-on-fourth-downs-this-year-and-how-that-could-factor-into-sunday-s-divisional-round-matchup : Baldwin model, NGS optimal go rate (via search).
- https://arxiv.org/html/2311.03490v5 : "Analytics, have some humility": uncertainty in 4th-down recommendations.
- https://www.sharpfootballanalysis.com/analysis/commanders-fourth-down-2024-jayden-daniels/amp/ : QB sneak 4th-and-1-2 82.4%; Commanders 2024.
- https://wsb.wharton.upenn.edu/fourth-down-conversion-frequencies-are-higher-than-you-think/ : 40% base rate at 5 to go.
- https://www.foxsports.com/stories/nfl/why-nfls-two-point-conversion-rate-15-year-low : 2-point attempt and conversion rates, run/pass, 2024.
- https://www.wsbtv.com/sports/math-behind-why-some/4TMLXBDQUMYP7FADRXWECA5RY4/ : down-8 two-point math, 2023-26 counts.
- https://sphere-violet-aj87.squarespace.com/blog/on-two-point-conversion-attempts-should-nfl-teams-run-or-pass-more : 1999-2024 2-point run vs pass rates (via search).
- https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-nfl-teams-use-the-game-clock-and-what-it-says-about-late-game-strategy : first-down pass rates by score and clock 2006-21 (via search summary; page 404 on fetch).
- https://operations.nfl.com/gameday/analytics/stats-articles/how-do-nfl-coaches-use-their-timeouts : timeout usage categories (via search summary).
- https://establishtherun.com/?p=902347 : neutral pace 36.8 s (2023).
- https://www.thefantasyfootballers.com/analysis/pace-of-play-why-it-matters-for-start-sit-decisions/ : leading teams 0.8 s slower per play.
- https://www.theringer.com/nfl/2017/8/24/16193394/play-calling-strategy-bruce-arians-sean-mcvay : scripting, call sheets, self-scouting, illusion of complexity.
- https://www.footballscoop.com/11-characteristics-of-the-top-high-school-and-college-offensive-coordinators : self-scouting as part of play-calling.
- https://coachandcoordinator.com/?p=14789 : self-scout process (Coverdale).
- https://www.pff.com/news/pro-blitz-tendencies-on-passing-plays-in-the-nfl : 2017 blitz rate by down, team extremes.
- https://www.sharpfootballanalysis.com/analysis/defense-blitz-coverage-staley-fangio-2022-sharp-football-preview : 2021 blitz 25.3%, 2020 early-down 27.1%.
- https://www.pff.com/news/nfl-most-effective-blitzing-defenses-2020 : 34% average 3rd-down blitz (2020 threshold).
- https://theanalyst.com/articles/nfl-blitz-rate-minnesota-vikings-brian-flores : Vikings blitz 56.9% (2024), 63.1% (2025); league rates.
- https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots : 2024-25 shift away from early-down run blitzes.
- https://nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season : 49ers 3rd-down blitz 29%.
- https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024 : two-high 44% (2019) to 63% (2024) of pass attempts (via search summary; page 404 on fetch).
- https://www.pff.com/news/fantasy-football-the-relationship-between-down-and-distance-and-scoring : average 3rd down 7.3 yd (2017, via search).
