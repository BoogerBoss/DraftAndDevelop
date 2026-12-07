# Topic 2 — People (Design)

_Status: **Scoped** (pass 3 done 2026-11-16) — pass 1 done 2026-11-15; pass 2 parts 2a–2d done (ratings, fog,
roles / archetypes, development, personality, staff, early negotiation, lore). Items marked "pass 3" or ⚙
are deferred. Pass 3 (final review, details, tweaks, v1 scope) to come. First needed: stage 1 (ratings), stage 4–5 (the rest).
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#2-people--scoped)._

## Principles
- **Scout-heavy game.** You rarely see the truth. Ratings, potential, personality and hidden traits sit
  behind a **fog of war** that scouting, coaching and time slowly clear.
- **Everyone develops.** Players *and* staff have potential, a development curve, a peak and a decline.
- **People change.** Personality isn't fixed; mentors, coaches, the team's reputation and the locker
  room shape it.
- **Same ratings everywhere.** The on-field sim, the line-play resolver and management all read the same
  ratings (HANDOFF decision 20).

## Decisions

### A. Ratings
| # | Item | Decision |
|---|---|---|
| 1 | Scale | **0–99** per rating, plus an overall |
| 2 | Rating list | Start from 3 groups (physical incl. body measurements / technical by position / mental). **Exact list fleshed out in passes 2 and 3** |
| 3 | Overall + fog of war | **Overall rating per position** (data-driven weights; display only — the sim reads individual ratings). **Ratings are hidden or obscured by a fog of war**: what you see is an estimate whose accuracy depends on scouting, coaching and time. The game is meant to be scout heavy |
| 4 | Archetypes | **Three archetype layers**, details in later passes: (1) **on-field archetype** derived from ratings ("Pocket passer", can change as the player grows); (2) **personality archetype**; (3) possibly a **prospect archetype** (the kind of prospect he is coming out of college) |
| 5 | Hidden ratings | **Yes** (e.g. consistency, injury proneness, big-game performance). Specifics in a later pass |
| 6 | Rating visibility | Fog of war applies (see #3). How much you see of your own players vs others vs prospects — **details in a later pass** |

### B. Potential, development and aging
| # | Item | Decision |
|---|---|---|
| 7 | Potential | Hidden **soft** ceiling (see "Soft ceiling" under the development model, 2026-11-17); you see a scouted grade / range that tightens over time |
| 8 | Development drivers | Age, potential, work ethic, coaching quality, playing time, practice focus (Topic 4). Small weekly in-season changes, bigger offseason jump / drop |
| 9 | Development model | **Development tiers (or a sliding development scale) plus two per-player ages:** **peak age** — development stops (or growth equals regression; a plateau); **regression age** — regression outweighs development and the player declines. Position defaults as data, each player varies around them. Performance can still nudge the tier / scale, capped per season |
| 10 | ~~Development slider~~ | **Superseded by #31 Consistency (Rob 2026-11-19): no such setting**; consistency gives one-sided off days and off weeks |
| 11 | Guardrails | Keep: no absurd outliers, no systematic flaws. ~~Prospect types (#4) are an extra guardrail~~ (superseded by #2: no types; guardrails only catch broken data) |
| 12 | Aging curves | Position-specific, data-driven; physicals fall first, mental grows longest. Feeds the peak / regression ages in #9 |
| 13 | Retirement | Keep: age, decline, injuries, contract, titles, personality; vets may announce a season ahead; un-retiring rare. **Reports keep real retirements apart from unsigned players leaving the league** (Rob, 2026-11-17) |
| 14 | Origins | Real hometowns and countries (incl. international players); fictional / generic colleges. Name lists in pass 2 |

### C. Personality and character
| # | Item | Decision |
|---|---|---|
| 15 | Personality | Keep, ~6–8 traits (work ethic, ego, loyalty, leadership, competitiveness, temperament, professionalism, greed). Deep dive in pass 2 |
| 16 | Hidden behind a label | Keep: coarse visible label, sharpened by scouts and time (fog of war) |
| 17 | On-field tendencies | Keep, separate from personality (Risk taker, Gambler…); read by on-field AI |
| 18 | Stress and break events | Later (Topic 5) |
| 19 | Personality change | **Keep — personality is dynamic.** It's influenced by **veteran mentoring, coaching staff, team reputation and team composition** (the locker room). Mentoring build timing TBD |

### D. Staff and coaches
| # | Item | Decision |
|---|---|---|
| 20 | Staff roles | **Wider front office**, because you sit above it (#24): add **GM** and front-office roles (e.g. assistant GM, director of player personnel, pro / college scouting directors, cap manager) alongside HC, 3 coordinators, ~6 grouped position coaches, strength & conditioning, scouts, medical, analytics. All auto-fillable. Exact list in pass 2 |
| 21 | Staff ratings and careers | **1–20 scale** (changed from 1–10 in pass 2, 2026-11-16). **Staff have potential, peaks and regression** like players. Careers progress: a position coach can grow into a coordinator, then a head coach, if he reaches his potential — you can develop your own. **Coach career curve (Rob 2026-11-18, all ages and rates need tuning):** growth into the 30s (coaching his groups, drift until about 35, experience); peak about 40–60; slow, uneven decline from about 60, not a cliff. **Knowledge barely fades; teaching fades slightly more** (Rob 2026-11-18: slowing down, less willing to put in 80-hour weeks); **Organisation (his workload capacity) slips with age; play-calling and game preparation can fall behind the game at any age** unless he keeps up (his **learning** rating sets how fast) — "the game passed him by";
**Learning for staff** (Rob 2026-11-18): staff carry the same hidden **learning** rating as players (a **hidden trait** outside the 33 ratings, Rob 2026-11-18; aligning player and coach traits is 00 design backlog #27); it **raises
growth, slows decline and speeds the drift toward the head coach and coordinators** (P9); **Influence** can rise (veteran respect) or fall (generation gap) by personality. **Retirement** from age, burnout (Topic 4 A4), health or success (walking away on top) |
| 22 | Coordinators and schemes | Keep: coordinators bring scheme and play-calling style; new hires change the team scheme |
| 23 | Staff and player market | Keep: hiring / firing / contracts, living coaching carousel, retired players as staff, unstaffed-department warnings. **New: early negotiation** — before the offseason you can sound out coaches and players (yours and others'), gauge their interest, get a leg up on rivals, or **poison the water** for a rival. Rules, risks (e.g. tampering) and limits in pass 2. Later: coaching trees, coordinator trust, analytics dept, staff / alumni reports |

### E. Your career and game modes
| # | Item | Decision |
|---|---|---|
| 24 | Game modes and your role | **Franchise mode is the main game mode**; the only other mode is **Quick game**. In franchise mode you are the **President of Football Operations**, answering only to the **owner / board** |
| 25 | Reputation and job security | Keep: reputation, warning before firing, being fired continues the save, rival approaches, interest elsewhere hurts your standing |
| 26 | "On-field star if the GM is fired?" | Resolved: not applicable (you switch players freely) |

### F. Legacy
| # | Item | Decision |
|---|---|---|
| 27 | Career stats, awards, Hall of Fame | Keep |
| 28 | Sons of former players | Keep, build later |
| 29 | Franchise legacy traits | **Later; store the history to compute them from day one** (pass 2) |
| 30 | "Dynasty Heat" challenge modifiers | **Cut** (pass 2, 2026-11-16) |

## Pool review (every item from MANAGEMENT.md Topic 2)
| Pool item | Result |
|---|---|
| Ratings, position, age, height / weight, archetypes | **Keep / changed** — 3 archetype layers (1–4) |
| Potential, development curves | **Keep / changed** — peak and regression ages (7–9) |
| Position aging curves, decline, retirement | **Keep** (12–13) |
| Development tiers from performance, capped per season | **Keep** (9) |
| Development slider | ~~Keep~~ **Dropped** (#31 Consistency, 2026-11-19) |
| Potential guardrails | **Keep**, plus prospect types (11) |
| Career stats, awards, Hall of Fame | **Keep** (27) |
| Personality traits | **Keep**, pass 2 deep dive (15) |
| Hidden traits behind coarse label | **Keep** (16) |
| Stress / break events | **Later** (18) |
| AI behaviour traits | **Keep** (17) |
| Veteran mentoring | **Keep**, part of dynamic personality (19) |
| HC and coordinators, schemes | **Keep** (22) |
| Position coaches, scouts, medical; GM role | **Changed** — wider front office incl. GM (20) |
| Hiring, firing, staff contracts | **Keep** (23) |
| Coaching trees | **Later** (23) |
| Living coaching carousel | **Keep** (23) |
| Coarse staff ratings | **Changed** — 1–20 with potential and career growth (21) |
| Coordinator trust / job security | **Later** (23) |
| Unstaffed departments | **Keep** (23) |
| Analytics department | **Later** (23) |
| Retired players become staff | **Keep** (23) |
| Staff / alumni reports | **Later** (23) |
| Your reputation, warning, firing continues the save | **Keep** (25) |
| Rival approaches, job applications | **Keep** (25) |
| On-field star vs GM persona | **Resolved, n/a** (26) |
| Sons of former players | **Keep, later** (28) |
| Franchise legacy traits | **TBD later** (29) |
| Dynasty Heat modifiers | **Cut** (30) |

Added during scoping: fog of war (3), three archetype layers (4), peak / regression ages (9), dynamic
personality (19), wider front office (20), staff potential and careers (21), early negotiation /
poisoning the water (23), franchise mode + quick game (24).

## What this means for code
- **Stage 1:** a `Ratings` struct the sim reads (0–99), with body measurements for physics. Start
  with the ratings the 7v7 passing play needs; the full list grows in passes 2–3.
- **Stage 1 onward:** the sim always reads **true** ratings; the **fog of war is a UI / knowledge layer**
  (what your club believes) stored separately per team. Never let fog leak into the sim.
- **Stage 4–5:** player generator (prospect types, guardrails), development model with peak /
  regression ages, aging data, retirement, staff with the same development model.
- **Later:** personality influences, early negotiation, legacy systems.

## Pass 3 — final review and v1 scope (done 2026-11-16)
| # | Item | Decision |
|---|---|---|
| P1 | Every rating used | **Returns kept** — fielding punts / kicks and the fair-catch judgment (name may change). All others have a clear use; re-checked at build time |
| P2 | Tendency names | **Willingness** (was tackle appetite): low = avoids blocks and collisions, tackles at the ankles. **Goes over the middle** (final) |
| P3 | Jukes | **Separate ratings: spin, dead leg, jump cut, hurdle, stop and go**, rolled up into one **juke** number for display; click to see each |
| P4 | Out-of-position scaling | Start one-to-one on the selected ratings; tune in testing |
| P5 | Archetype lists | v1 = current lists; expanded when the data is built (stage 5) |
| P6 | Scout bias | 1–2 hidden bias types per scout (size, speed, production, small schools, avoids character risks, favours a position); at most ~half a letter / half a round on overall grades; exposed by hindsight reports. **#2 (2026-11-19):** a leaning shifts the scout's band slightly up or down against the actual value on prospects it touches |
| P7 | Mentors (**build later**) | **One mentor, one mentee**; bonus for the same position. Effectiveness from the mentor's **leadership, professionalism, years in the league, place in the locker-room hierarchy, captaincy, career success and overall rating, against the mentee's personality**. The mentee's personality slowly drifts toward the mentor's (within the per-season cap) |
| P8 | Personality archetypes | **A generation recipe:** each new player gets a personality archetype first (nudged by his prospect type), his 9 traits are rolled around its profile, then the traits drift over time; the displayed label is recalculated from current traits, so it can change. **v1: a couple of example archetypes; build out the list later** |
| P9 | Staff ratings | **Position-group sliders (Rob 2026-11-18): 9 more coaching ratings (1–20), one per group: QB, RB, WR, TE, OL, DL, Edge, LB, DB** (33 ratings in all). They only scale Technical, Mental and Physical **down** for that group (formula, uses and duties in Topic 4 A4). Generated coaches get high sliders where they played or coached; **sliders grow like other staff ratings**, mostly from coaching that group, so a young coach put on DEs at 5 can blossom into a well-rounded coach (part of developing your staff, #21). **Young coaches' sliders also drift toward the head coach's and coordinators' sliders** (Rob 2026-11-18), weighted toward their own side of the ball (a QB coach learns most from the offensive coaches), which rewards moving a young coach to the other side to round him out. **The drift only pulls up, never down** (Rob 2026-11-18: a weak staff stops a young coach growing, it never shrinks him), **and fades with age** (Rob 2026-11-18): roughly full until 35, tapering to almost none by 50 (numbers to tune); **a higher learning
rating speeds it** (#21). S&C coaches tend to be high across the board. **Original pass 3 list:** **One shared list of 24 ratings (1–20) for every staff member**; each role uses the parts it needs (same names reused to keep the count low). **Scouting (5):** athleticism · technique · mental · potential · character (judging those areas; coaches use these for practice reports). **Coaching (10):** offence · defence · special teams (knowledge) · technical · mental · **physical** (teaching those ratings — **physical = all development of athletic ratings: strength, speed, agility, explosiveness**, used by position coaches and the S&C coach; technical / mental also cover proficiency in new roles and scheme learning) · **game preparation** (game planning + practice management: opponent reports, game plans, reading and hiding tendencies, balancing intensity / fatigue / sharpness, install) · play-calling · game management (clock, timeouts, 4th downs, challenges, adjustments) · **influence** (motivation, discipline, man management and culture in one: effort, standards, handling bad news and egos, how strongly players drift toward the staff's personality). **Medical (4):** diagnosis · treatment · prevention · conditioning (**medical side of the body:** fatigue recovery, load management, nutrition, wear, slowing physical decline — not rating growth, which is Physical). The **S&C coach** uses Physical (development) + Conditioning (body maintenance). **Business (5):** negotiation · cap management · trades · relationships (agents, GMs, FA appeal, media) · organisation (scout coverage, board, logistics, scheduling, cost control). Plus for everyone: 9 personality traits, preferences, potential / peak ages, 1–2 special traits (list TBD); scouts also have position expertise |
| P9b | Staff roles → ratings (draft) | Primary ratings drive the job; secondary ones add to it. **GM / AGM:** Business (all 5) · Scouting (all 5). **Director of player personnel:** Scouting (all 5), Organisation. **College scouts:** Scouting (all 5; potential and character matter most), Organisation (coverage); position expertise. **Pro scouts:** Scouting (all 5; technique and mental matter most), Organisation; position expertise. **Head coach:** Game management, Influence, Game preparation · his side's knowledge (Offence / Defence), Play-calling (if he calls plays), Relationships, Scouting (reports). **OC / DC:** Offence or Defence, Play-calling, Game preparation · Technical, Mental, Influence, Scouting. **Special teams coordinator:** Special teams, Play-calling, Game preparation · Technical, Physical, Influence, Scouting. **Position coaches:** Technical, Mental, Physical · their side's knowledge, Influence, Scouting. **Quality control coaches:** Game preparation · side knowledge, Technical, Mental, Scouting. **Team doctor:** Diagnosis, Treatment · Prevention. **Head athletic trainer:** Treatment, Prevention · Diagnosis, Conditioning. **Physios:** Treatment · Conditioning. **S&C coach:** Physical, Conditioning · Prevention. **Director of team operations:** Organisation · Relationships, Negotiation (cost control). **Business staff:** Topic 6 pass 3 (reuse the Business group + a few business ratings) |
| P10 | Contract restrictions | Rookie deals can't be extended until after year 3; **players won't sign two contracts back to back** (a cooling-off period after any signing — length as rules data); other restrictions as rules data |
| P11 | Development tuning | At build time, with multi-season automated tests |

### Version-1 scope (agreed 2026-11-16)
| System | v1 | Later | Stage |
|---|---|---|---|
| Ratings, hidden ratings, tendencies (incl. juke breakdown, Willingness, Returns) | Full lists (sim starts with a subset) | — | 1 → 5 |
| Position proficiency, roles, archetypes | Full, current archetype lists | Expanded archetypes | 4–5 |
| Scouting and fog display | Letters + confidence, number bands, scout notes, two boards, practice reports, simple scout bias | — | 5 |
| Development (6 ages, development archetypes, prospect types) | Full | Tuning | 5 |
| Personality, preferences, personality archetypes | 9 traits, preferences, a couple of example personality archetypes | Drift toward coaches' personality (stage 6), full archetype list | 5–6 |
| Mentors | — | Later | 6+ |
| Staff (33 ratings incl. 9 group sliders, role map P9b) | Stage 4–5: head coach, coordinators, GM, scouts; stage 6: full list, careers, growth | Coach trades, coaching trees, special-trait list | 4–6 |
| Early negotiation | In-season extensions, pitch window, contract cooling-off | Tampering risk, poisoning the water | 6 |
| Legacy traits, sons of former players | History data stored from day one | Later | — |
| Names, hometowns, colleges | Full lists + real-name check on colleges | — | 4–5 |

## Pass 2 — part 2a: ratings, fog, archetypes (done 2026-11-16; placeholder tendency names → pass 3)
Topic 2 pass 2 is split: **2a** ratings / hidden / overall / fog display / archetypes · **2b** development
and personality · **2c** staff, early negotiation, open questions, Dynasty Heat, legacy · **2d** lore lists.
Compared against Madden's ~43–50 ratings and Football Manager's attributes (incl. FM hidden ones).

**Rule (agreed):** every rating must be read by the sim or by management — otherwise it's cut in pass 3.

### Visible ratings (0–99) — current draft
> **Current definitions: [person-bible.md](person-bible.md)** (Rob 2026-12-05). This table is the history.

| Group | Ratings |
|---|---|
| Body (measured facts) | Height, weight, arm length, hand size (small effect: grip / fumbles / catching in wet and cold). **All four ruled in person-bible.md (2026-12-06); hand size has no grip effect in play** |
| Physical | Speed, acceleration, quickness (was agility, Rob 2026-12-06), change of direction, **balance**, strength, jumping (was jumping reach, Rob 2026-12-06), stamina, toughness. **Speed, acceleration, quickness, change of direction, balance, strength, jumping, stamina and toughness ruled in person-bible.md (2026-12-06/07); recovery cut 2026-12-07** (refill to stamina, fatigue and wear clearing to healing, which is to be renamed recovery) |
| Mental | **Trigger** (was anticipation, was awareness; ruled and renamed in person-bible.md 2026-12-07), **reading the offense** (was play recognition; the defense's read after the snap; ruled and renamed 2026-12-07), scheme discipline (the little things right, freelancing included; ruled 2026-12-07), pre-snap (recognitions that lead to drawn decisions: QB checks and the hot, receivers' early option branch, backs' pickups, C protection calls, MLB / S calls; ruled 2026-12-07), **leadership** (moved back to personality as a 1–20 trait, Rob 2026-12-07, person-bible.md), **hustle** (became **motor**, a 1–20 personality trait, Rob 2026-12-07, person-bible.md), **reading the defense** (was coverage recognition, which replaced finding space; the offense's read after the snap: the coverage for the QB and catchers, stunts and blitz pickups for blockers; ruled and renamed 2026-12-07, person-bible.md) |
| Passing | **Arm strength** (was throw power), short / medium / deep accuracy, throw on the run, throw under pressure, play fake, break sack, release speed, pocket presence, progressions |
| Ball carrying | Ball security, vision, break tackle, **leg drive** (was trucking: powering through tackles and falling forward; Rob 2026-11-18), stiff arm, **juke** (a composite shown as one number; click it to see **spin, dead leg, jump cut, hurdle, stop and go** — each its own rating) |
| Receiving | Catching, catch in traffic, spectacular catch, ball tracking, short / medium / deep routes, release (beats press), **hand fighting** (added 2026-11-16: beats a corner's downfield contact — swipes / clubs his hands, keeps the stem, gets on top; counters route squeeze) |
| Blocking | Pass block power / technique / **footwork**, run block power / technique / **footwork**, combined pass-block and run-block scores (derived, display), lead block, blocking in space |
| Pass rush | Speed rush (incl. bend), power rush, technique rush, get-off |
| Run defence | Block shedding, tackling, hit power, pursuit, **anchor** (not getting pushed back: offensive and defensive linemen, against one), **double teams** (against two; read on runs and on the rush, where it unlocks power rush against a double; Rob 2026-11-23, #89) |
| Coverage | Man, zone, press, **coverage footwork** (backpedal, quick breaks, short-area steps — slot), **flip hips** (turning to run with deep routes — outside), **pass breakups**, **interceptions** (were "ball skills"), **route squeeze** (added 2026-11-16: staying in phase on deep routes, hands on the receiver, driving him toward the sideline; **while the CB wins, the receiver's top speed is capped at the CB's speed (or 1 lower, data setting)**, so a speed edge can't become separation — press is the jam in the first 5 yards, route squeeze is contact on the run downfield). Mirror dropped (covered by man + coverage footwork + change of direction) |
| Kicking | Kick power, kick accuracy, punt power, punt accuracy, long snap, **returns** (fielding punts and kicks cleanly + judging when to fair catch; may be renamed later) |

Cut / not added: contain, strip, separate bend, impact block (→ blocking in space), juke/spin as one rating.

### Tendencies (playstyle sliders — not better or worse)
Its own category, **not ratings** (Topic 2 #17): a scale between two styles, read by the on-field AI,
fogged and revealed by tape like personality. Agreed 2026-11-16:

| Tendency | One end ↔ other end |
|---|---|
| Ball hawk | Go for the pick / strip / jump the route ↔ safe swat / simple tackle / stay on top |
| Aggression | **Impulsive — commits early and all-out on his first read ↔ patient — waits to confirm** (redefined 2026-11-16). Raises variance, not quality: when the read is right he makes big plays, when it's wrong he's badly out of the play. **Whether the read is right comes from his ratings** (play recognition, anticipation, press, etc.), so aggressive + elite recognition = always flying to the ball; aggressive + poor recognition = boom or bust. Examples: LB / S trigger downhill on the first run key (fooled by play action, counters, screens) · CB lunges all-out at the press jam (big win or whiffed and beaten) and breaks on the first move in off coverage (double moves) · DL crashes on the snap read (traps, draws) · OL lunges / oversets (counter moves) · **QB throws into tighter windows** (more spectacular throws, more contested balls and picks; accuracy, anticipation and arm strength decide how often it works — *Throws deep* sets how far he looks, aggression how tight a window he'll accept). **Not a penalty factor** — flags come from penalty proneness. The *timing* of commitment; Shoots gaps, Ball hawk and Goes for sack say *what* he commits to |
| Throws deep | Higher = looks deep more ↔ lower = checks down more (replaces "check downs") |
| Scramble | Takes off running ↔ stays in the pocket |
| Throw away | Throws it away ↔ holds it looking for the play (takes sacks) |
| **Willingness** | Takes on blocks, contact and tackles head-on (classic LB) ↔ avoids blocks and collisions, tackles at the ankles |
| Hit or wrap | Big hit ↔ secure wrap-up |
| Seeks contact | Lowers the shoulder / fights for yards ↔ avoids contact / steps out / slides |
| Reach for it | Reaches the ball out for first downs and touchdowns (fumble risk) ↔ covers the ball up when tackled |
| Fair catch | Fair-catches / takes touchbacks ↔ returns everything |
| Shoots gaps | Shoots gaps for plays in the backfield ↔ stays home and reads |
| **Goes over the middle** | Goes up for 50-50 balls, works over the middle ↔ shies from contact |
| Patience | Waits for the hole to open ↔ hits it downhill right away (runners) |
| Bounce | Bounces runs outside ↔ stays inside (runners) |
| Goes for sack | Hunts sacks ↔ stays in his rush lane |

Covered elsewhere: grab when beaten → penalty proneness (hidden); slide → seeks contact; jump routes → ball hawk.

### Hidden ratings — current draft
_Superseded by #27 (approved 2026-11-19; 00 §3): one term, **hidden traits**, 1–20; clutch is two-sided; coaches share the mind traits; potential and position proficiency are no longer hidden traits (development profile, #26)._
Consistency · injury proneness (how often) · injury severity (how bad) · healing (injury recovery speed; also clears fatigue and wear; to be renamed recovery, 2026-12-07) ·
clutch (pressure and big games; replaces "big game") · concentration (lapses) · learning (how fast he
gains knowledge: rookie readiness, settling after a move, scheme changes, coaching gains) · adaptability
(new city / country; also **softens travel fatigue**, Rob 2026-11-18) · penalty proneness (how often; replaces "discipline") · dirtiness (which kind of
penalty: clean pre-snap → personal fouls / cheap shots) · potential (ceiling, always a band) ·
**position proficiency** (replaces versatility — see below).

### Position proficiency (agreed 2026-11-16; replaces "versatility")
- Every player has a **proficiency 1–100 at every position** (e.g. a left guard: LG 100, RG 90, C 70, T 50).
- Out of position, **select ratings are scaled by proficiency** (position skills: technique, footwork,
  assignment / pre-snap knowledge); raw physicals (speed, strength, size) are not ("speed is speed"). **The scaling is linear**
  (Rob 2026-11-18): at 70 proficiency those ratings play at 70 % of their value. (Deliberately different from the
  coaches' group sliders, which model a teaching cap, not missing technique.)
- The overall at a position includes proficiency, so depth charts and AI see true value there.
- **It changes:** practice reps at the position, game snaps and a good **learning** rating raise it.
  **Unused positions fall only to a floor** set by similarity (a LG is always ≥ 90 at RG and ≥ 70 at C).
  Floors per position pair are data.
- **Fogged** like other ratings.
- **Positions split left / right where it matters** (LT / RT, LG / RG, left / right DE), and **slot CB
  (nickel) is its own position**.

### Position groups and roles (agreed 2026-11-16)
Players are listed by **group** (a free agent "is a defensive lineman"); whether he fits your team comes
from his **role grades** — his ratings through each role's weights, plus his proficiency in that role.
**Proficiency is per position** (#26, approved 2026-11-19: 25 positions, roles nest inside them with their own grades; replaces "per role"). Role = where / how he's used; archetype = how he plays. Schemes / game plans
(Topic 4) choose which roles the formation needs. Each role has its own overall; his headline overall is
his best role. **Display (Rob, 2026-11-17):** a player shows his position, his best role and the overall
for that role; his overall at every other role is one click away (player card / depth chart).

**Role vs archetype (agreed 2026-11-16):** the **role** is the actual job (where he lines up, what the
scheme asks); role grades and proficiency are per role. The **archetype** is a two-word, at-a-glance
summary of *how* he plays, derived from ratings + tendencies (player card: "Nickel · Zone corner").
This replaces the on-field archetype list in 2a section E (layer 1).
Archetypes are **derived** (closest match of ratings + tendencies to each archetype's profile), **display
only** (the sim reads ratings; the overall comes from the role's weights, not the archetype), **change as
the player changes**, and are **fogged** (you see what your staff believe). **The archetype lists below
are a first cut — to be expanded in pass 3.**

| Group | Roles (the job) | Archetypes (how he plays) |
|---|---|---|
| QB | QB | Pocket passer, Field general, Gunslinger, Scrambler, Dual threat |
| RB | HB, Third-down back, Goal-line back | Power back, Elusive back, Receiving back, Workhorse back, Speed back |
| FB (own group) | Fullback | Lead blocker, Receiving fullback, Short-yardage runner |
| WR | Boundary, Slot, Gadget | Deep threat, Possession receiver, Route runner, Big body, YAC threat |
| TE | Inline, Flex | Traditional TE, Pass catcher, Move TE |
| OL | LT, LG, C, RG, RT | Road grader, Pass protector, Zone mover, Technician |
| DL | NT, DT, DE | Run stuffer, Penetrator, Power rusher |
| Edge | Edge, OLB, Rush specialist | Speed rusher, Power rusher, Edge setter, Outside linebacker |
| LB | MIKE, WILL, SAM, Sub linebacker | Run stopper, Coverage backer, Sideline chaser, Blitzer, Field general |
| CB | Outside, Nickel | Press man, Zone corner, Playmaker, Speed corner |
| S | Single high, Two high, Box, Big nickel | Centre fielder, Box safety, Big nickel, Split safety, Robber, Playmaker |
| Specialists | K, P, LS, Gunner, Kickoff specialist, Holder, Returner | Big leg, Accurate |

### Prospects and development (rethought 2026-11-16)
A player's future is three hidden things — **no separate "prospect archetype" is stored**:
- **Potential** — the ceiling (#7).
- **Shape of growth = peak age and regression age** (#9). No separate "development curve": a late
  bloomer is simply a late peak age; an early peaker has early peak and regression ages.
- **Year-to-year growth varies** even between players with the same peak age: **playing time,
  personality, coaching and team composition** speed it up or slow it down each year (no development
  slider: #31 Consistency) — so breakout years and stalled years emerge naturally, no stored curve.
- **Likelihood of reaching potential = personality + environment.** Personality (traits in 2b — e.g. work
  ethic, professionalism, coachability, complacency after a payday) and environment (coaching quality,
  playing time, practice focus, team culture, mentors — Topics 4 and 5). Personality is dynamic (#19),
  so the environment also shapes it: a good situation can turn a likely bust into a starter; a bad one
  can ruin a talent.

Former prospect archetypes now map onto these (e.g. "Workout warrior" = high physical potential + weak
personality for development); "Small-school gem" / "System product" are **scouting fog** problems (stats
over- or under-state true ratings) — Topic 3. **How prospects are labelled / presented: decided with the
scouting and fog display.** Flags (injury, character, legacy) also decided there.

### Scouting and fog display (agreed 2026-11-16)
Builds on Topic 3 #8 and Topic 4 #11 (% scouted, passive scouting, seasonal bands, hindsight reports).

| # | Item | Decision |
|---|---|---|
| F1 | Ratings by % scouted | **0–25%:** only the few letter grades the scout has picked up, "?" elsewhere — no overall verdict, no archetype. **25–50%:** adds an **overall word verdict** (for prospects in draft terms: Day 1 / Day 2 / Day 3 / Priority free agent) — **no confidence colour on the verdict; its vagueness does that job.** **The verdict hones in as % rises:** e.g. 25–50% "Day 3" → 50–75% "4th–5th round" → 75%+ "Late 4th". Display differs by who you're scouting: **Draft prospects:** a letter grade **F to A+ per rating** — **many "?" at low %; with each % tier more letters appear and confidence rises**, plus high-level **F to A** grades for athleticism, technical and mental. **Every letter carries a confidence**, shown by colour (red = low → green = high, with a non-colour marker too for accessibility). The confidence is the scout's own: a poor scout can be **confidently wrong**, so a green grade is only as trustworthy as the scout behind it. **Pros:** an **overall verdict in role terms** (Backup / Starter / Pro Bowl…), narrowing the same way as the draft verdict; high-level letter grades for athleticism, technical and mental, plus **number bands for the actual ratings** — **"???" for many ratings at low %**, with more ratings appearing and bands tightening as % rises. ~~Own veterans exact after ~half a season~~ _Superseded by #25 (2026-11-20): own players in year 4+ can become exact (a veteran by about week 4), reopening each league year_ |
| F2 | Measurables | **Exact per measurement, but measurements vary** between the combine, pro day and private workouts — a different number can be **concerning, misleading or affirm** a rating. Combine / pro days are seen by everyone, private workouts only by you |
| F3 | Stats / production | Always exact (public) — and misleading (weak opposition, easy schemes) |
| F4 | Potential | **A number band, and a wide one.** Unscouted prospects start at **1–99**; scouting narrows it. **Rookies and young players have a cap on how tight it can get** — a first-round rookie scouted 50 times may still be 75–99. The cap loosens with age and **accrued seasons in the league** (Rob, 2026-11-17: years of service, not snaps, so it is simple to tune) |
| F5 | Overall / role grades / archetype | Ranges / grades from the ratings **you believe**; the archetype is your staff's best guess (not shown at 0–25%) |
| F6 | Hidden ratings and tendencies | Never numbers — **scout notes** ("injury prone", "slow learner", "leans gunslinger"); **tendencies appear in the same notes**; wrong notes possible |
| F8 | Personality | **Revealed by scouting and interviews.** Scouting reveals it slowly alongside everything else; **interviews reveal only personality, at a much greater rate.** Shown as personality archetype + notes |
| F9 | Prospect profile | Shows the **visible profile** of his hidden prospect type (Traits-based · Production-based · Polished · Project), plus **your staff's projected draft range** and **where he'd fit on your depth chart**, shown **against the public mock-draft range**. Scouts can mislabel; the exact type only appears in hindsight. **Superseded 2026-11-19 (#2):** no visible profile groups; scouts write "what the scout says" lines; staff range and depth-chart fit stay |
| F10 | Flags | Injury (medicals; severity fogged) · Character (interviews / background) · Legacy (public) |
| F11 | Whose numbers | Default: your director of player personnel's board, with the **public media / league consensus shown beside it** (Rob 2026-11-18); each scout's own report one click away (name, confidence, track record); disagreements flagged |
| F12 | Own players: **practice reports** | Your own players get **practice reports** (same format as prospect reports), written by **that side's practice-reports duty holder** (default the coordinator; #28, Rob 2026-11-19, replaces "the coordinator and the position coach, the head coach influencing"): a weekly note and a full evaluation at camp's end, the bye and season end. Better coaches = tighter, truer reads |

**Scouts' own ratings:** each scout has **ratings for specific skills plus an overall word grade**
(Poor / Average / Good / Great / Elite). **Agreed 2026-11-16:**
- **Judging skills (1–20):** athleticism (physical ratings) · technique (technical ratings, position
  proficiency, penalty proneness) · mental (mental ratings, tendencies from tape, clutch /
  concentration / learning / consistency) · potential (potential band **and peak / regression timing** — the whole career arc,
  so pro scouts need it too for aging veterans) · character (personality, leadership, adaptability, dirtiness).
- **Also:** coverage (how fast % scouted rises) — **comes from Organisation, not a separate skill** (Rob 2026-11-18) — and position expertise (1–2 groups).
- **Bias:** every scout has one, **small**, and it **only affects his overall grades** — the round / draft recommendation (or role verdict for pros) and the athleticism / technical / mental letters. **Bias design: pass 3.**
- **Injuries:** scouts can report a player's **injury history**; **injury proneness / severity /
  healing are judged by the medical team** (combine medicals, FA physicals).
**One scout pool to hire from** (no regions); each scout is **hired into a pro scout or college scout role** on your team. Skills decide the best fit
(e.g. weak at projecting potential → pro scout on veteran free agents; strong → college scout).

## Pass 2 — part 2b: development and personality (done 2026-11-16; mentors and personality archetypes → pass 3)

> **Superseded for development (Rob 2026-11-18): [progression.md](progression.md)** replaces D1's trend words and
> timing, the development model, the soft ceiling, the development archetypes, the per-area ages and the prospect
> types below. They are kept here as history. Personality (traits, how it changes) is unchanged.

### Development
| # | Item | Decision |
|---|---|---|
| D1 | Tiers vs sliding scale | **Neither stored.** Each year's growth is calculated from potential, ages, personality, playing time, coaching, team composition (no development slider: #31 Consistency). You see a fogged **trend**: Rising fast · Rising · Steady · Stalled · Declining |
| D2 | Peak / regression ages | _Superseded by per-area ages (below)._ **Position defaults are only a starting point** (data): each player is generated with his own ages around them, and D4 shifts them further. Draft defaults: QB 28/35 · RB 24/28 · FB 25/30 · WR 26/31 · TE 27/31 · OL 27/33 · DL 26/31 · Edge 26/31 · LB 25/30 · CB 25/30 · S 26/31 · K/P 28/37 |
| D3 | What changes when | Physicals peak first and decline first. **Technique keeps growing past the peak, slowly.** Mental grows longest and holds past regression |
| D4 | What "peak" means | **Peak = the point where athleticism and potential stop driving growth.** Personality and situation can bring a player to his peak **early or late**, and push regression later |
| D5 | Retirement | As #13, plus **personality, playing time, etc.** all factor in |

**Development model (agreed 2026-11-16 — ⚙ further tweaking in pass 3) — growth and regression run together from day one:**
- Every rating has **both growth and decline every year**, from a player's first day. A rookie with 99
  acceleration may be 98 in year 2 and 97 in year 4 — but his other ratings grow far more, so overall he
  improves. Physicals start slipping earliest.
- **Before the peak:** natural growth (potential, athleticism) + practice and playing-time growth
  outweigh decline → net growth.
- **Peak to regression age:** natural growth is gone; **only practice and playing time** hold off
  decline → roughly a plateau.
- **After the regression age:** decline outweighs practice and performance; **good performance and
  practice slow it**. A player **out of the league** (unsigned) or **missing a whole season** (injury)
  regresses much more.
- **Injuries add regression**, tied to the hidden **healing** rating and **injury severity**: a serious
  injury can permanently cost the ratings it affects (e.g. a knee → speed, acceleration, change of
  direction), less for good healers.

**Soft ceiling (Rob, 2026-11-17, from the Topics 1–2 review — replaces "potential is a hard ceiling").**
Potential is where **natural** growth stops, not a wall. A young player the user invests in can go a
little past it; nobody goes far past it.
- **Natural growth** (potential, athleticism) still stops at potential, exactly as before.
- **Invested growth** (individual practice focus, training emphasis, coaching quality, playing time,
  work ethic) can carry on past potential with **steep diminishing returns**: each point above potential
  costs more than the last, and there is a **hard overshoot limit** (default **+3**, so a 90-potential
  player can reach 91–93 with real effort, never 97).
- **Age gates it:** full overshoot only before the area's peak age; it shrinks to nothing by the peak end.
- **Effort must be visible:** a user who focuses a player all season should always see *some* movement
  (trend arrow, practice report "still improving"), so effort never feels wasted. Neglected players
  don't overshoot.
- AI teams use the same rules (they just invest less deliberately).
- Data: overshoot limit, cost curve, age window, per-source weights. Checked by the soak (league mean
  drift and the share of 90+ players must stay in range).

### Personality traits (hidden, revealed by scouting and interviews)
| Trait | Drives |
|---|---|
| Work ethic | Development speed, practice gains, offseason programme adherence |
| Professionalism | Reaching potential, game-day readiness, off-field trouble — **and temper** (blow-ups, fights, sideline incidents; temperament rolled in) |
| Coachability | **How much coaching and instruction actually sticks**; also how strongly he drifts toward the coaching staff's personality |
| Ego | Demands for stats / touches / status; **role acceptance** (benching, new position, smaller role) |
| Loyalty | Hometown discounts, re-signing, reaction to trade rumours |
| Competitiveness | Wants to win; chases rings; frustrated by losing |
| **Resilience** (new) | Bouncing back from mistakes, criticism, losing streaks, bad press (clutch = in the moment; resilience = afterwards) |
| Financial ambition (was greed) | Money first in negotiations, holdouts |
| Media | Provocative to the press, creates stories (Topic 5) |

Agreed 2026-11-16: 9 traits.
Scale **1–20** (same as staff). Complacency is **behaviour**, not a trait change: low work ethic +
high financial ambition → coasting after a big contract.

### How personality changes (#19)
- **Coaches have the same personality traits as players.** Over long periods — and only if the player
  takes coaching — players **drift toward the coaching staff's personality**, weighted **head coach
  first, then coordinators, then position coaches**.
- Team culture / reputation and team composition (bad apples spread, leaders contain them) also pull.
- **Age:** young players change fast, veterans barely.
- **Per-season cap (important):** no personality flips overnight.
- **Events do not change personality** (they can change behaviour / mood — Topic 5).
- **Mentors: TBD — pass 3.**

### Prospect types (agreed 2026-11-16 — ⚙ further tweaking in pass 3)
_**Superseded** (2026-11-19): no named types; prospects are built from stacked rolls (proposals/02-draft-classes.md,
approved). Kept for history._
A **hidden prospect type** is a **generation recipe only**: it sets how a prospect's ratings, potential,
ages, personality and fog are combined when the class is created. Afterwards he develops by the same
rules as everyone. Scouting shows the **visible profile**; the exact type only appears in hindsight.
Classes are built from a spread of types (guardrail #11). Flags (injury, character, legacy) are separate.

**Class-strength swings (agreed 2026-11-17, after the Topics 1–2 review).** The MG15R soak showed every class
almost identical (median 54–55, best 78–79, top-32 mean ~72). Real drafts swing, so each class rolls a
**strength per position group** when it is generated (2 years ahead, so scouts can learn it):
- Each group gets a hidden class modifier: mostly near normal, sometimes **weak** or **deep**, with a
  small chance of an **elite** or **barren** year (e.g. no first-round QB). The modifier shifts that group's
  count of high-potential prospects and the top of its overall / potential range, not every prospect.
- An optional **whole-class roll** (strong / normal / weak year) sits on top, smaller than the position rolls.
- Guardrails still apply: the absolute ceiling stays, and a class can't be empty at any position.
- Odds, sizes and the ceiling live in data (draft class config), so they can be tuned.
- Scouting / media show it the fog way: pundits call a "deep receiver class" or "weak QB year" from the
  public view, which can be wrong; the truth shows in hindsight. AI boards and trade value react to
  scarcity (a rare QB in a barren year is worth more).

| Visible profile | Hidden types |
|---|---|
| Traits-based | **Blue chip**, Raw athlete, Workout warrior, One-trick athlete, Size prospect |
| Production-based | Overachiever, Small-school gem, System product, College veteran |
| Polished | Pro-ready, Technician, Early peaker, Film junkie |
| Project | Late bloomer, Position convert, Young for class, Two-sport athlete (may have oddly good skills in unusual areas), International |

### Development archetypes (agreed 2026-11-16 — ⚙ further tweaking in pass 3)
Hidden, decide **where growth goes** (physical / technical / mental split) and **how each area declines**;
potential, ages, personality and environment decide **how much**. Draft list: Prime athlete 40/30/30 ·
Ageless athlete (holds athleticism) · Cerebral 10/40/50 · Technician 10/60/30 · Balanced · Late strength ·
Burner (fast physical decline) · Physical only.

**Per-area ages (agreed):** every player has a **peak age and a peak end for each of physical, technical
and mental** — 6 ages. Built from position defaults (data) + per-player variation + development-archetype
shifts (e.g. Ageless athlete: later, gentler physical peak end; Burner: earlier, steeper). Peak = natural
growth stops in that area; between peak and peak end only practice and playing time hold off decline;
after peak end decline takes over. Typical: physical peak ~24–26 / end ~29; technical ~27–29 / ~31–32;
mental ~30+ / ~34+. These replace the single peak / regression pair in #9 and the D2 table.
**Cliff age (Rob, 2026-11-17):** a third stage after peak end. **Peak end → cliff: steady decline
(target −2 to −3 overall a year); from the cliff: steep decline (−5 to −7 a year), physical ratings hit
hardest.** One cliff age per player (not per area), from a group default ± 1–2, shifted by the
development archetype and brought forward by serious injuries. Hidden; the trend shows "Falling fast" (not one of D1's five labels; ages and trend labels are reviewed in 00 design backlog #1–2).
Amounts and defaults are data; targets in [research/position-aging.md](../research/position-aging.md).
**Tuning (Rob, 2026-11-17):** QBs should peak overall at **30–32** (the first soak gave 29.5). **Every
position's ages still need a tuning pass** against real peak / decline ages; treat today's defaults as
placeholders.

**Early-decline guardrail (agreed):** decline before an area's peak end is **tiny** — e.g. a 99
acceleration rookie is still ~97–99 at 26, never ~89 — unless injury or a season out of football.
Exact caps tuned later and checked by the stat sanity tests (Topic 8 #10).

### Personality archetypes (derived labels — review in pass 3)
Captain, Professional, Grinder, Competitor, Mentor, Mercenary, Diva, Hothead, Free spirit, Coaster,
Locker-room cancer.

## Pass 2 — part 2c: staff, early negotiation, open questions, Dynasty Heat, legacy (done 2026-11-16)

### Staff roles (below you, the President of Football Operations)
| Area | Role | What they do |
|---|---|---|
| Front office | **GM** | Your number two: runs whatever you delegate (Topic 8 delegation), advises, and **handles cap management** (contract structures, cap projections, finding room) |
| | **Assistant GM** | Backup; **assists with all GM activities**, so his unique skills can cover the GM's weak spots; can be promoted |
| | **Director of player personnel** | **All scouts report to him** (no separate college / pro scouting directors); produces the consensus board (F11) |
| | College scouts, Pro scouts | Hired from one pool into either role. **3 college + 3 pro per team for now** (Rob 2026-11-18; **needs tuning**) |
| Coaching | Head coach | Game management, staff culture, personality influence on players; hires assistants if delegated |
| | Offensive, defensive, special teams coordinators | Scheme and play-calling (#22); practice reports for their side |
| | Position coaches (8) | QB, RB (incl. FB), WR, TE, OL, **DL (covers Edge — no separate Edge coach)**, LB, DB — development, proficiency gains, practice reports |
| | Quality control coaches | Entry level; grow into position coaches (#21 career ladder) |
| Health | **Team doctor** | Diagnosis; judges injury proneness / severity / healing |
| | **Head athletic trainer** | Day-to-day injury care; decides when an injured player is ready to return, and the re-injury risk of rushing him |
| | **Physios / physical therapists (a few)** | Rehab speed; reduce permanent rating loss from serious injuries |
| | Strength and conditioning coach | Fatigue recovery, physical development, slowing physical decline, injury prevention — **also covers sports science / load management and nutrition** |
| | ~~Director of player development~~, ~~mental performance coach~~ | **Merged into the head coach's culture** (settling newcomers, off-field trouble, morale support, clutch / resilience support) |
| Operations | **Director of team operations** | Travel and logistics — reduces travel fatigue (Topic 1 #13a) |
| Later | Analytics department | Later |

**Each role's skill ratings use 1–20** (Rob 2026-11-16); the skill lists per role: pass 3.
**Departments later / elsewhere:** analytics department (later); **marketing department and business department** — roles designed in Topic 6 (pass 3 U1–U2: CFO, marketing and sales director, PR director, all on the existing 5 business ratings; the 24-rating list is unchanged).
### Early negotiation (agreed 2026-11-16)
| # | Item | Decision |
|---|---|---|
| E1 | Your own players and staff | Talk to them anytime — **within pro-style restrictions to confirm in pass 3** (e.g. rookie contracts can't be renegotiated early; rules as data, Topic 1 #20), and players can refuse ("I just signed, I'm not renegotiating") |
| E2 | Other teams' coaches | Promotions always allowed. **Rob 2026-11-18:** other teams' coaches under contract can't be approached until the regular season ends, then talks need permission; trades for coaches under contract happen outside the season only; out-of-contract coaches can be approached any time; your own staff can be promoted any time into an open role (or one whose holder you fire). |
| E3 | Other teams' players before FA | _**Superseded 2026-11-22 (Rob, #60 dropped): no tampering; a pre-window interest word instead (00 §13).**_ Legal pitch window before free agency. Before it, **back-channel feelers through agents carry no risk; actual negotiation does** — you choose how far to go and so how much tampering risk to take (fine / lost pick / voided deal if caught) |
| E4 | Poisoning the water | **Nice to have** (leaking interest, planting rumours, whispering about a rival's cap) |
| E5 | AI does it too | Rival front offices act the same way, scaled by their personality / ethics |

### Open questions (answered 2026-11-16)
- Owner goals / budgets / firing: answered in Topic 6 and #25.
- **Staff poaching:** promotions can't be blocked (builds your coaching tree). **Rob 2026-11-18:** other teams' coaches under contract can't be approached until the regular season ends, then talks need permission; trades for coaches under contract happen outside the season only; out-of-contract coaches can be approached any time; your own staff can be promoted any time into an open role (or one whose holder you fire). Trades are head coach for
  head coach, coordinator for coordinator (e.g. for draft picks).

### Legacy traits (#29, agreed 2026-11-16)
Franchise reputations earned over decades ("QB factory", "Free-agent destination", "Cursed"…), stored per
slot in the set history. **Build later; store the history needed to compute them from day one.**

### Dynasty Heat (#30)
**Cut** (Rob 2026-11-16). Scenario starts stay a long-term nice to have (Topic 8 #18).

## Pass 2 — part 2d: names, hometowns, colleges (agreed 2026-11-16)
| # | Item | Decision |
|---|---|---|
| N1 | Player names | Generated from first / last name lists (~2,000 / ~5,000), weighted to a realistic pro-football mix, separate pools for international players. **Blocklist of real current pro players' full names**. **Expand to the full target now** (Rob, 2026-11-17; the first build had 256 / 384) |
| N2 | Hometowns | Real US towns weighted by real talent production (TX, FL, CA, GA, OH heavy). **International ~3–5%**: Canada, Mexico, Europe, Australia / NZ, Pacific Islands, Africa |
| N3 | International growth | Since the 2020 European expansion, European-born prospects slowly increase each decade (ties to the International prospect type) |
| N4 | Colleges | **All fictional.** ~130 top-level schools in ~10 fictional conferences + ~80 small schools. Every name checked against real colleges in pass 3 |
| N5 | College prestige | Powerhouse / solid / mid / small — sets starting scouting knowledge (TV exposure) and how much stats are worth (strength of schedule) |
| N6 | Staff names | Same generator; retired players who become staff keep their names and careers |
| N7 | Data | All lists are editable data files (Topic 8 editors / mods) |
| N8 | Process | Claude generates; Rob reviews a sample before lists are locked. **Sample: [lore-sample-2d.md](lore-sample-2d.md) — style approved 2026-11-16**; real-name check in pass 3 |

## For pass 2
- Full rating list (with pass 3), hidden ratings list, overall weights.
- Fog of war: what's visible for own players vs other teams vs prospects, and what clears it.
- The three archetype layers: lists and how each is derived.
- Development tiers vs sliding scale; default peak / regression ages by position.
- Personality traits deep dive and how mentoring, coaches, reputation and composition change them.
- Full staff / front-office role list and what each does; what the GM does when you're above them.
- Early negotiation: what's allowed, tampering risk, how "poisoning the water" works.
- Name / hometown / fictional college lists.
- Explain "Dynasty Heat" (#30) and revisit franchise legacy traits (#29).

## Open questions (TBD, not blocking)
- ~~Can fog of war ever fully clear?~~ **Answered in Topic 4 #11: only for experienced veterans after about half a season, and only until next year — every player re-opens each year with a band, which hides regression.**
- ~~Does the owner / board set goals and budgets for you (Topic 6), and can you be fired by them?~~ **Answered in Topic 6: owner goals, budget and standing; warning, then firing.**
- ~~Can a staff member you develop be poached by rivals (and can you block it)?~~ **Answered in Topic 9 5h: interview requests (denied in season), promotions can't be blocked, lateral moves need permission; Rumours warn you and you can extend or make promises.**
- ~~Does a player with a high work ethic push back his regression age?~~ **Answered in 2b (D4): personality and situation can move peak and peak end.**
