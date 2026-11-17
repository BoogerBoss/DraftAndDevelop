# Football philosophy research: summary, scheme library spec and sim gap list (2026-11-17)

First (broad) pass of Rob's offence / defence / special teams philosophy research. Modern pro football (2015+).
Nine notes files, each with sources, data suggestions and rulebook gaps:

| # | File | Covers |
|---|---|---|
| 01 | [offence-systems](01-offence-systems.md) | Offensive systems, coordinator styles |
| 02 | [run-game](02-run-game.md) | Run concepts, blocking rules, run fits |
| 03 | [pass-game](03-pass-game.md) | Pass concepts, QB reads, protections, play-action, screens |
| 04 | [formations-personnel](04-formations-personnel.md) | Personnel, formations, motion, tempo, defensive matching |
| 05 | [defence-fronts](05-defence-fronts.md) | Defensive philosophies, fronts, gap fits, stunts |
| 06 | [coverage-pressure](06-coverage-pressure.md) | Two-high vs single-high, disguise, rotations, pressure styles, banjo |
| 07 | [special-teams](07-special-teams.md) | Modern kickoff, returns, punts, FGs, fakes, ST philosophy |
| 08 | [calling-situations](08-calling-situations.md) | Tendencies by situation, 3rd / 4th downs, 2-point, clock |
| 09 | [counters](09-counters.md) | What beats what, game-plan AI without exploits |

Real coaches and teams appear only in the notes; game data uses generic names. Numbers marked estimate / [est]
in the notes are not sourced.

## 1. The big picture

1. **The sim plays one football game.** Every snap is one 2x2 shotgun formation with four receivers and no tight
   end or fullback, against what is effectively a dime with one fixed even front. Every scheme in
   `schemes.json` therefore plays the same football on the field. **Formations / personnel and called fronts are
   the foundation** everything else in this research needs.
2. **Real counter effects are small** (about 0.05–0.15 EPA a play). Counters should **come out of the sim's
   mechanics** (fronts, fits, reads, bite), and the what-beats-what tables should be the **AI's beliefs and tuning
   targets**, not dice modifiers. This keeps the game-plan layer from becoming rock-paper-scissors.
3. **Two sim problems explain most of the tuning gaps:**
   - **The QB reads "who is open by a margin"** instead of a key defender, so he takes checkdowns (Dagger and Mesh
     complete about 90 % with 2–4 air yards) and his opening side is random (he never reads the shell, so
     disguise can't fool him).
   - **Runs are rarely stuffed** (about 10 % vs 15–20 % real): no assigned gaps, no live backside, no unblocked
     defenders. That is also why the sim has too few 3rd-and-longs and converts 44 % of 3rd downs (real 37–41 %).
4. **A "system" is two things:** a **language** (West Coast, Erhardt-Perkins, digits, one-word) and a **style**
   (wide-zone play-action, spread / RPO, gap / power, QB-option, vertical, quick game). Language becomes a
   **play-caller trait** (Rob, 2026-11-17: whoever calls the plays, the head coach or a coordinator) (install cost, tempo ceiling, how many tags the AI can use); style is the **scheme**.
   "Positionless / matchup hunting" is a modifier, not a scheme.
5. **Head coaches need two separate ratings:** **aggression** (a preference: 4th downs, 2-point, shots, blitz)
   and **game management** (how often he makes a clearly wrong call: timeouts, clock, kneels, the 2-point chart).
   An aggressive coach isn't a better one.

## 2. Real numbers to tune against (league, recent seasons)

| Area | Value | Note |
|---|---|---|
| Neutral-situation pass rate | about 57 % | falling since 2023; team spread about −10 to +9 points |
| Personnel | 11: 55–62 % · 12: 18–22 % · 13: about 5–9 % · 21: about 6 % | 2+ TE snaps rising (26 % → 33 %, 2023–25) |
| Under centre | 29 % (2023) → 35 % (2025) | over 75 % of under-centre dropbacks are play-action |
| Motion (motion or shift) | 38 % (2015) → 64 % (2025) | edge about +0.12 EPA vs man, +0.04 vs zone |
| Play-action | about 25 % of dropbacks | the best-supported counter (+0.08 to +0.17 EPA) |
| Screens | about 11 % of dropbacks | −0.08 EPA; not better vs the blitz |
| Time to throw / aDOT | 2.81 s / 7.65 yd | 2024 |
| Pressure / sacks | 30 % / 7–8 % of dropbacks | five-man protection on 70 %+ |
| Deep throws (20+ yd) | under 12 % of attempts, about 40 % complete | `schemes.json` `deepShare` 0.14–0.20 needs a definition |
| Run blocking | about 60 / 40 zone / gap | inside + outside zone about half of runs; duo about 16 % |
| Runs stuffed (≤ 0 yd) | 15–17 % vs even / under fronts, 23 % vs bear, 22 % vs blitz | sim about 10 % |
| Yards after contact | about 2.9 per carry | → about 1.5 before contact |
| Light boxes (≤ 6) | about 58 % | box count follows offensive personnel |
| Fronts | about 61 % even / over, 34 % under, 4.5 % bear | bear is the best run front |
| Defensive personnel | nickel about 60 %, base 21–30 % | 5+ DBs on 96 % of snaps vs 11 personnel |
| Shell played | about 40–44 % two-high; about 57 % shown | disguise about 30 % of snaps |
| Blitz | about 26 % of snaps (range 18 %–60 %+ by team) | Cover 0 about 4 %; simulated pressure about 20 % |
| Third down by distance | 1–2: 63 % · 3–6: 47 % · 7–10: 34 % · 11+: 16 % | about half of 3rd downs are 7+ yd |
| Fourth downs | about 25 attempts a team-season; 4th-and-1 go rate 71 % (88 % in opponent's half) | team spread 2–3.5× |
| Two-point | tried after about 10 % of TDs; about 48 % long-run | runs convert better than passes |
| Kickoffs (2025 rules) | returned 74.5 %; average start about the 31 | onside about 5–9 % |
| Punts | about 3.5 a team-game; gross 47.5, net 41–42 | gunner vs vise is the key matchup |
| Field goals | 40–49: 77–80 % · 50+: about 72 % · XP about 94–96 % | |

**Rule settled during research:** on kickoffs, a double-team block is legal only by receiving players who lined
up in the setup zone; wedge blocks are always illegal; both fouls are 15 yards (2026 rulebook, kicks rule).

## 3. Scheme library spec (management data, for `schemes.json`)

One entry per **style**, separate tables for offence, defence and special teams. Coordinators bring a style plus
their own dials; the game plan adjusts both per opponent. All values data; starting values per family are in the
notes (01, 04, 05, 06, 07, 08).

**Offence entry:** identity · roles used and their key ratings · **personnel mix** (11 / 12 / 13 / 21 / 22 / 10 /
empty / jumbo) · **formation mix** (gun / pistol / under centre; 2x2 / 3x1 / bunch / stack / empty; condensed
rate) · **run concept menu** with weights (inside / outside / split zone, duo, power, counter, trap, iso, toss,
draw, QB runs) · **pass concept menu** with weights by family (quick / dropback / play-action / screens) ·
run-pass split by personnel · rates for play-action, motion, motion at the snap, screens, RPO, designed QB runs,
deep shots (defined as 20+ air yards), tempo · protection preferences.

**Defence entry:** identity · roles used and key ratings · **front menu** by package (even / over, under, tite,
bear, odd) · one-gap vs two-gap · **personnel response table** (offensive personnel → base / nickel / dime / big
nickel mix, with down-and-distance modifiers) · **coverage call weights by situation** · shown vs played shell,
**disguise in both directions**, rotation preference and timing · **pressure style** (volume, simulated, four-man
games, two-high pressure) with blitz / simulated / stunt / Cover 0 rates · man and press rates · banjo, bracket and
shadow use · alignment rules (strength call, trips check, bunch rule, motion answer).

**Special teams entry:** kickoff aim (touchback / return-forcing / short), coverage style, return aggression and
fair-catch threshold, punt style (distance / hang / directional), punt-return mix (return / hold-up / block /
safe), gunner double-team rate, fake appetite, FG range trust, starters on special teams.

**Play-caller trait:** language (install cost, tempo ceiling, tag count); it belongs to whoever calls the plays,
so a play-calling head coach brings his own language and the coordinator's doesn't apply.

**Coordinator traits (on top of the style):** pass rate over
expected · motion appetite · shot appetite · scripting · tempo · **matchup hunting** · front aggression · line
movement · box lean · two-high lean · disguise · pressure style · "match big with big" vs "small ball" ·
game-plan variance (how far he changes per opponent) · self-scouting.

**Head coach:** aggression (4th-down go odds about ×0.45 to ×2.0, 2-point, shots) and game management (error rate
on clear decisions), separate.

**Packages and roles to add:** packages 21, 13, 22, empty, jumbo (6 OL), big nickel, dime-plus (the current set can't
express 21 or 13, the two biggest recent shifts). Special-teams roles: vise, personal protector, core coverer,
return blocker.

**Ratings and tendencies suggested:** RB patience · pull blocking · combo timing · DL anchor (exists, unused) · QB
option read · hang time · kickoff placement · fielding · block shedding · blocking in space · team spill-or-box
tendency.

**Fixes to current data:** define `deepShare` (20+ air yards → about 0.08–0.14); `manVsElite` should raise bracket /
shadow weight instead of lowering man; tendencies stored by situation.

## 4. Sim gap list (for the sim session; `docs/rulebook.md` is theirs, these are proposals)

**Quick wins (cheap, do first):**
- Special-teams dice in rulebook §19 updated to 2025+ numbers (kickoff returns, punt, FG curve), plus **2-point tries**.
- **4th-down go grid** scaled by head-coach aggression (about 25 attempts a team-season) instead of "4th-and-1 in
  the opponent's half".
- **Situational call table** (down, distance, field zone, score band, clock) feeding the call sheet; the
  four-minute rule runs about 83 % on first down (target 65–75 %).

**Tier 1: the foundation (everything else depends on it)**
1. **Formations and personnel:** TE and FB; 11 / 12 / 13 / 21 / 22 / 10 / empty; under centre and pistol; defensive
   packages and personnel matching; strength and alignment rules (today strength is a 50/50 roll).
2. **Called fronts and assigned gaps:** technique table, one-gap / two-gap, force and alley jobs from the coverage,
   double teams, a "reached" result, box-count logging.
3. **Run concepts on shared blocking machinery:** covered / uncovered, combos with timed release, pullers (kick vs
   log), down and pin blocks; the back's read key and patience; live backside and unblocked defenders. Target
   stuffs 15–20 %.
4. **QB read model:** key-defender reads per concept (high-low, in-out, triangle), pre-snap shell read to pick the
   side, drop depth and timing set by the concept, route conversions vs man / zone, a weaker "sticks" rule.
   **Designated first read (Rob, 2026-11-17):** every play in the playbook data names **one receiver who starts
   the QB's progression** (where his eyes go first), plus **overrides by the defensive look** (e.g. vs two-high →
   the dig; vs one-high → the post; vs press / man → the slant; hot vs pressure). The QB picks the first read
   **before the snap** from what he sees, so a disguise or a poor pre-snap rating can send his eyes to the wrong
   place; the rest of the progression follows from that start. Shown in the play art for the user.

**Tier 2: the main levers**
5. **Play-action** with a bite model (fake quality × (1 − play recognition)); boot and naked.
6. **Protection calls** (slide, 5 / 6 / 7 / max, chip, hot and sight), **stunts and twists** with offensive-line
   pass-off, **simulated pressure** (a lineman who drops).
7. **Motion and shifts** with defensive answers (lock, bump, spin); motion reveals man vs zone.
8. **Disguise both directions, rotation types and timing**, banjo / switch, two-high pressure, Cover 6.
8b. **Live tipped and batted balls (Rob, 2026-11-17):** today a tip or breakup ends the play incomplete. A deflected
   pass should stay live (ball flight after the touch; anyone may catch it: tipped interceptions, deflections caught
   by another receiver, balls batted at the line staying in the air). The sim session confirmed none of this exists.
9. **Third-down realism:** zone drops to sticks depth on 3rd and 5+; screens and draws on 3rd-and-15+ (mostly
   follows from 3 and 4).

**Tier 3: breadth**
10. Screens, RPOs, zone / power read, option routes, a dozen more pass concepts.
11. Live special teams: kickoff (frozen until landing, outcomes by landing zone, returner decision), punt
    (protection, gunner vs vise, return modes, fair catch and muffs), FG (snap-to-kick vs block), fakes.
11b. **Pass-defence contact rules and defensive pass fouls (Rob, 2026-11-17):** continuous jam inside 5 yards
   (receiver in front, release when level, no contact in the back, no re-contact); no initiated contact beyond 5
   yards while the QB is in the pocket (illegal contact, holding: 5 yards + first down); restrictions end on a
   handoff / throw / fumble / tackle (illegal contact also when the QB leaves the pocket); DPI and OPI with their
   windows, ending when the ball is touched; offensive PI on rubs. Comes with "penalties beyond holding". Today the
   sim has one jam at the line and no defensive penalties (sim session, 2026-11-17).
12. Tempo and the substitution lock, six-OL sets, shadow coverage, timeouts / spikes / kneels, prevent.
13. Game-plan and self-scouting AI: belief counts per situation that decay, call tilts capped at ×0.5–2.0 with a
    variety floor, changes only at series and halftime; flag any matchup above +0.3 EPA over 500+ snaps as an
    exploit to fix in the mechanics.

## 5. Where to go deep next (Rob's pick)
The broad pass gives concept-family rules. A deep pass would produce implementation-ready rules (exact
assignments, timings, landmarks) for chosen areas. Candidates, in the order the sim needs them:
1. **Formations, alignment and personnel matching** (offence and defence together).
2. **Fronts, gap fits and the run-blocking engine** (run game and defensive fronts together).
3. **QB read model per concept** (pass game, with coverage reads).
4. **Play-action, protection and pressure** (bite model, protections, stunts, simulated pressure).
5. **Special teams live play** (kickoff, punt, FG).
6. **Play-calling and game-plan AI** (situational tables, tendencies, self-scouting, coach traits).
