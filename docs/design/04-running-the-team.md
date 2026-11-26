# Topic 4 — Running the Team (Design)

_Status: **Scoped** (2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(P1–P7). **Pass 3 done (T1–T5, v1 scope) — Scoped.** First needed: stage 2 (injuries / fatigue in the sim),
stage 3 (schemes, game plan), stage 4–6 (the rest).
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#4-running-the-team--scoped)._

## Principles
- **Every coach matters.** Position coaches and coordinators, not just the head coach, drive training
  quality, game plans and what you learn about your own players.
- **A real football week.** Practice days, pads levels, injury reports — the week is a schedule you shape.
- **Growth has many sources:** snaps, practice, individual training, the offseason programme, coaching
  and personality.
- **Injuries come from what happened on the field**, and they're behind a fog too.

## Decisions

### A. Strategy and playbooks
| # | Item | Decision |
|---|---|---|
| 1 | Schemes | Scheme families as data (offence: West Coast, Air Raid, Spread, Power run, Zone run…; defence: 4-3, 3-4, Nickel base + coverage styles). Coordinators bring them. **A scheme decides which positions it uses; a player's value to you is his positional fit (Topic 3 #14) at those positions** |
| 2 | Playbooks | Stock playbook per scheme; custom playbooks by picking plays from the library; full play designer later |
| 3 | Weekly game plan | Coordinators produce an opponent scouting report (fogged, quality from their ratings); you set focus (run / pass balance, featured players, blitz rate, coverage tendencies); coordinator auto-suggests. **The game plan also drives in-game behaviour: automated substitutions and the play recommendations you get during games** |
| 4 | Play-calling | **Whoever holds the play-calling duty (A4) calls plays in simmed games** (Rob 2026-11-18; was "coordinators") and suggest in played games (suggestions shaped by the game plan, #3). Trust effects later (Topic 2) |
| 5 | Game priority tags | Later / TBD (Topic 7) |

#### A2. Coach philosophies, scheme proficiency and learning periods (Rob, 2026-11-17)
- **Every coach has built-in philosophies.** Every generated coach (any role, any age, down to a 26-year-old
  assistant) has a **preferred offensive scheme and a preferred defensive scheme**. Hidden until the coach is
  scouted, then shown openly.
- **Defensive schemes include their coverage.** A defensive scheme is a family defined by its front *and* its
  coverage base (e.g. single-high Cover 3, Tampa 2, two-high match / quarters, 3-4 two-gap, pressure-heavy,
  multiple). No separate coverage proficiency: a Cover 3 coach's knowledge of two-high comes from how related the
  two families are (below).
- **Proficiency in every scheme.** Every coach has a proficiency in **every** scheme, separate from his
  preference, shown as a **word with a 1–20 rating behind it** (e.g. Unfamiliar 1–4 · Learning 5–8 · Competent
  9–12 · Proficient 13–16 · Expert 17–20; the number stays hidden like other staff ratings; **Topic 9 6b, 2026-11-18: your own staff now show numbers; other clubs' and free-agent coaches show words (Rob 2026-11-18)**). Grows with exposure
  (years in an organisation running it, working under a coach who runs it, his learning), fades
  slowly without use. **Related schemes share part of it** (a similarity table in data), so moving between
  neighbouring systems costs less.
- **Young coaches start with little knowledge of everything** and can develop in completely different
  directions. **Preferences can change**: long exposure and high proficiency in another system can pull a coach's
  preferred scheme toward it (chance by personality and years).
- **Only play-callers implement.** The team's offence runs the offensive play-caller's preferred scheme; the
  defence runs the defensive play-caller's (the head coach or the coordinator, per team). Everyone else's
  preference matters for hiring, fit, staff harmony and later promotion. How well the scheme is run follows the
  play-caller's proficiency in it.
- **Players have scheme proficiency too, and the team's is a reflection of its players.** Each player has a
  proficiency per scheme (same word + 1–20), grown by time in the system, coaching and his learning rating,
  fading without use. **Team proficiency = the snap-weighted proficiency of the players who play, plus the
  staff's teaching** (how many of the coaches know it and how well). Signing or trading for players who already
  know the system speeds a transition.
- **Learning period.** A new scheme makes the team **less efficient for a while** (execution errors, slower
  reads, busts), sized by the gap between the team's proficiency and full mastery, so it is bigger the further the
  new scheme is from the old one. **Continuity, a staff sharing the philosophy, and players who know the system
  all shorten it.** The offseason programme and camp do most of the learning; the rest carries into the season.
  The on-field effect is a sim hook (execution / mental-error modifier by team proficiency).
- AI teams and GMs weigh all of this when hiring coaches and signing players (fit to the play-callers' schemes).
- **Losing proficiency (Rob, 2026-11-17)** — same rules for coaches and players, all numbers data:
  1. **Grace year:** nothing is lost in the first season a scheme isn't used.
  2. **Fade:** about −1 a season while above 12 (Competent), about −0.5 a season below.
  3. **Floor:** never below about half the peak reached.
  4. **Related schemes slow the fade** (same similarity table as above).
  5. **Deep roots:** 8+ years in a scheme halve the fade.
  6. **Personality / learning ability** shift the rate a little.
  7. **Relearning:** a scheme once known is regained at about twice the normal rate until back to the old peak.
  8. **Players gain and lose about 1.5× faster** than coaches (Rob, 2026-11-17): they pick up a new system's
     terminology and habits quickly, and those are also what go first. Coaches' knowledge is deeper and moves slower.
  9. **Caps (Rob, 2026-11-17):**
     - **Players** can't grow a scheme past the **highest proficiency among their head coach and that side's
       coordinator** (HC / OC for offence, HC / DC for defence; position coaches don't count). A player who
       arrives **already above the cap keeps it** and doesn't fade while his team runs that scheme; he just can't
       grow further. This gives value to veterans and to players from well-run organisations.
     - **Coaches** can't go past their **side knowledge rating** (P9 offence / defence, 1–20): a coach with Offence
       18 tops out at 18 in every offensive scheme. It is a ceiling, not a level (exposure decides how close he
       gets in each scheme), and it rises as his knowledge grows toward its potential. **Mentors speed learning but
       don't cap it**: a coach can surpass the coach he learned under, so coaching trees don't decay.
  Example: West Coast 17 after 5 years, then 10 years elsewhere → 17 after year 1, about 14 by year 4, about 11
  by year 10, floor 8.5; back on a West Coast team he returns to 17 in about 3 seasons.

#### A3. Personnel packages, variants, matching and plays across personnel (Rob, 2026-11-17)
- **Personnel matching table — core system.** For each situation (offensive personnel on the field, down,
  distance, field zone, score / clock) it gives the defence's **package family** mix (base 4-3 / 3-4, nickel, big
  nickel, dime, dollar, goal line), set by the defensive play-caller's scheme and dials ("match big with big" vs
  "small ball", dime lean). Starting numbers from real data: 5+ DBs on about 96 % of snaps vs 11 personnel; about
  60 / 40 base vs sub against 12 and 21; dime about 43 % on 3rd-and-7 to 10
  ([research](../research/football-philosophy/10-deep-formations-alignment.md) §8). The offence sees which
  defensive personnel ran on before the snap and can hunt mismatches; under tempo with no substitution the defence
  is locked in its package.
- **Package variants (presets).** A package is a personnel group plus who fills each slot. A **variant** keeps the
  shape but changes the player type in a slot: e.g. nickel with 2 corners and 3 safeties (big nickel), 12
  personnel with the flex TE on the boundary, a joker hybrid. Players out of their usual role play at their **role
  grade** for that slot (role weights × ratings, skill ratings × his proficiency at the role's position: #26), so variants have real costs and benefits.
  - **Coaches bring presets:** play-callers carry signature variants as part of their philosophy (shown once
    scouted); a new play-caller brings his.
  - **The user can make, name and edit presets** for his team; they appear in the depth chart like any package.
  - The matching table picks the package family; the play-caller's (or the user's) preset decides the variant.
- **Plays across personnel.** A play = **concept + formation + allowed personnel**:
  - Pass concepts assign routes **by alignment** (#1 / #2 / #3 from the outside on each side, plus the backs),
    not by position, so the same concept runs from 11, 12, 21 etc. with whoever lines up in each spot.
  - **Role tweaks** adjust a route by who runs it (e.g. a TE's seam bends at 12 yd; RB routes from the backfield).
  - **Some plays are tied to personnel** (fullback lead, inline-TE runs, Y-option for a TE / big slot).
  - Running the same play from different personnel is a tactic (harder to read, creates mismatches), and it
    multiplies a playbook without designing every play per grouping.
- **Packages to add** (research): offence 21, 13, 10 / empty, jumbo (6 OL); defence base 3-4, big nickel,
  dollar / dime-plus.

#### A4. Coach workload (draft, Rob 2026-11-18; **all numbers need tuning**)
- Every coach has a **capacity** (about 10, ±2 from his Organisation rating) and each duty he holds adds **load**:

  | Duty | Load | Can be shared? | Rating used |
  |---|---|---|---|
  | Head coach base: running the staff, culture, **game management (always the head coach's; it's what separates him from a coordinator)** | 4 | No | Game management, Influence |
  | Calling plays, offence / defence | 3 each | **No** | Play-calling |
  | Game plan, offence / defence (coordinator job) | 3 each | Yes | Offence / Defence + Game preparation |
  | **Situational offence / defence** (short yardage, goal line, red zone, third down) | 2 each | Yes | Offence / Defence |
  | Running offence / defence practice | 2 each | Yes | Game preparation |
  | Special teams | 3 | Yes | Special teams |
  | **Cutting game film** | 2 | Yes | Game preparation |
  | **Practice reports, offence / defence** (#28, 2026-11-19) | 2 each | Yes | Scouting (the five, by area) |
  | **Scout team and youth development** | 2 | Yes | Game preparation (the scout-team look) + group-sliced Technical / Mental / Physical (development) |
  | Small position group: QB, RB, WR, TE, **Edge**, LB | 2 each | Yes | Group-sliced Technical / Mental / Physical |
  | Big position group: OL, DL, DB | 3 each | Yes | Group-sliced Technical / Mental / Physical |
  | Strength and conditioning | 3 | Yes | Group-sliced Physical + Conditioning |

  - **Situational offence / defence** (Rob 2026-11-18): the short-yardage, goal-line, red-zone and third-down parts
    of the game plan, which real teams often hand to separate coaches. If nobody holds it, the side's game-plan holder
    covers it with no extra load but at **about 75 %** (agreed; to tune). Ties to the heavy fronts and short-yardage personnel in the packages work.
  - **Cutting game film** (Rob 2026-11-18): opponent and own film breakdown that feeds game-plan quality and
    practice reports.
  - **Scout team and youth development** (Rob 2026-11-18): runs the scout team (how well practice mimics next
    week's opponent) and develops **players who get little or no playing time** (backups, practice squad, young
    players), who otherwise lean on the position coach alone.
  - Considered and dropped (Rob 2026-11-18): kicking specialists coach, self-scouting, separate young player
    development, seasonal pre-draft and free-agent recruiting duties, an assistant head coach taking base load.
- **Sharing a duty** (Rob 2026-11-18): **up to 3 coaches** on any duty except calling plays and the head coach base.
  Each coach's load is **the duty's load ÷ coaches, rounded up**: a 2-load duty is 1 each for 2 or 3 coaches (3
  total with 3, too many cooks); a 3-load duty is 2 each for 2 coaches (4 total) and 1 each for 3 (3 total, since a big
  group is easier to run with more hands). The duty's rating is the **average** of the coaches' effective ratings
  (each after his own group slider and stretch); e.g. an OC at 20 and a QB coach at 10 sharing QBs give 15.
- **Position-group sliders** (Rob 2026-11-18; Topic 2 P9): each coach has a 1–20 rating per group (QB, RB, WR, TE,
  OL, DL, Edge, LB, DB). They **only pull a teaching rating down, never up**:
  **effective = teaching × (1 − (20 − group) ÷ 30)** (the 30 needs tuning). Applies to Technical, Mental **and
  Physical**. Example, an OL coach with Technical 15: OL 20 → 15 · TE 15 → 12.5 · QB 5 → 7.5. A poor teacher stays
  poor in his best group (Technical 6, OL 20 → 6). An OC can be 20 at play-calling and a QB guru and still a poor OL
  developer, which is why position coaches matter.
  - **What the sliced ratings drive:** player growth (technical / mental / physical), **scheme familiarity** speed
    (Mental), **position retraining** speed (Technical, using the new position's group), **veteran decline** slowed
    slightly, and a **small
    morale / relationship effect** for players under a good coach for their position (a storyteller hook). (They no
    longer narrow practice-report bands: only the practice-reports duty holder reads, #28, Rob 2026-11-19.)
    Discipline and penalties stay with Influence (Topic 5 L5). None of these act on game day.
  - **S&C coaches** usually have high sliders across the board, but one can still be better with the 180 lb athlete
    than the 320 lb lineman.
  - Order: group slider → workload stretch → average across shared coaches. The "Why?" panel shows it, e.g. "TE
    technique coaching 12.5 (Technical 15, TE 15)".
- **Effectiveness = capacity ÷ load** (100 % at or under capacity). It applies to **his duties, not his ratings**:
  for each duty he holds, the rating that duty uses is scaled down:
  **effective = rating × (0.6 + 0.4 × effectiveness)** (Rob 2026-11-18), so a coach never drops below **60 % of his
  rating** however stretched (**the 60 % floor and 0.4 slope need tuning**). Examples: at 80 % effectiveness a 16
  play-caller calls like a 14.7 and a 10 like a 9.2; at 50 % (double load) a 16 calls like a 12.8. A stretched coach
  never gets better, and the stretch costs more the better he is. His true ratings and growth are unchanged; the
  "Why?" panel shows "calling plays like a 14.7 (stretched)".
- **Burnout** (Rob 2026-11-18): above about 150 % load, a growing risk over the season of burnout: worse mood,
  more game-management mistakes, **more likely to retire** and **more open to interviews elsewhere**.
- **Staff chart:** each coach's load bar (Light / Full / Stretched / Overloaded); duties dragged between coaches; an
  empty position coach job goes to someone (extra load) or stays uncovered (no position coaching for that group).
  Quality control coaches can take a group at lower quality.
- **Duties move, jobs stay** (Rob 2026-11-18): a head coach can take a side's duties (run defence practice, call
  the defensive plays, make the defensive game plan), but **the coordinator job must still be filled**; the
  coordinator keeps whatever duties are left (e.g. coaching a position group) and his title.

### B. Practice and training
| # | Item | Decision |
|---|---|---|
| 6 | Weekly practice | **Practice days.** Each day of the week is set as **off day, walkthrough, shells, full pads**, etc., **each with an intensity and a focus** (opponent prep vs development, position groups). The weekly practice plan **partially influences how players grow**, and drives fatigue and injury risk. Exact day types in pass 2 |
| 7 | Individual training | Keep: per-player focus on a rating group or **retraining at a new position** (how positional fit improves). **Quality is driven by the player's position coach and coordinator, not the head coach**, so every coach matters and coaches with the right traits are valuable. **Individual training and extra training (Topic 9 Seg 2) are one system** (Rob 2026-11-18) |
| 8 | Camp and offseason | Keep training-camp programmes (development vs injury risk). **New: offseason programme** — you assign it; **whether a player sticks to it and how well he does depends on his personality** (work ethic, professionalism…) |
| 9 | Delegation and templates | Keep: **whoever holds the running offence / defence practice duty (A4) runs practice** (Rob 2026-11-18; was "head coach by default"); you set policy or override; reusable templates |
| 10 | Development sources | **Not only snaps played:** snaps, practice days, individual training, offseason programme, coaching quality and personality all feed development (with Topic 2 #8–9) |
| 11 | Practice clears fog | **Seasonal bands.** Every player **opens each year with a band** (**narrower the longer he's been in the league**) that shrinks as the season goes on (practice, games, coaches watching). You only see **an exact number for experienced veterans** — roughly a veteran of X years you've watched for about half a season (e.g. a 30-year-old might be exact by week 4). A **rookie still has a wide band at year end**. Because veterans re-open each year with a band, **regression is hidden**: you may re-sign a player expecting last year's version and get a worse one — or be pleasantly surprised. Exact X and shrink rates in pass 2. **Exact numbers still exist; when a rating becomes exact is open for tuning (00 design backlog #25, Rob 2026-11-18)** |

### C. Facilities
| # | Item | Decision |
|---|---|---|
| 12 | Facilities | Keep, stage 6: training (development), medical and rehab (recovery), film and analytics (scouting, game plans), strength and conditioning (aging). Owner funds them (Topic 6); stadium in Topic 6 |
| 13 | Facilities and free agency | Keep, as part of team reputation |
| 14 | Upkeep and depreciation | Keep |
| 15 | Slot limits | Cut; owner budget is the limit |

### D. Injuries and health
| # | Item | Decision |
|---|---|---|
| 16 | Injury source | **Injuries come out of the on-field sim**: contact events (who, how hard, angle) + fatigue + wear + hidden injury proneness → type and severity by body part. **Affects sim code from stage 2** |
| 17 | Recovery and status | Recovery as a narrowing range of weeks; re-injury risk |
| 17a | **Wednesday injury report** | **New.** Weekly practice participation report (e.g. Wed / Thu / Fri: did not practise / limited / full) and a final game status (Out / Doubtful / Questionable). Published league-wide for every team, so you read opponents' reports too. **You can set your report manually or delegate it** (e.g. to the head coach / medical staff), and players react: a banged-up player may resent not being listed; one who expects to play may resent being labelled; one with a minor knock may appreciate being listed. Reactions depend on personality. Detail in pass 2 |
| 18 | Fatigue and wear | 3 layers: in-game fatigue (sim), season-long wear from hits taken, career health pool feeding aging and retirement. **Numbers: #32 (approved 2026-11-19; 00 §9): per-play energy, daily fatigue, season wear, rust, out of shape at camp** |
| 19 | Playing through injury | Medical staff recommend, you decide, personality affects his willingness; risk of aggravation. **Detail: #33 §7c (approved 2026-11-19):** Minor freely, Moderate when cleared, never Serious+; a temporary dip softened by toughness; aggravation 20 % / 35 %; your call at the Saturday stop (Play · limited snaps · Sit) |
| 20 | Medical staff | Quality affects recovery speed, in-game risk and diagnosis accuracy (injury fog) |
| 21 | Rotation | "Keep fresh" vs "grind it out" per position group |
| 22 | Travel fatigue | Keep, light; detail in pass 2 (Europe trips, time zones, byes) |

## Pool review (every item from MANAGEMENT.md Topic 4)
| Pool item | Result |
|---|---|
| Offensive / defensive schemes and scheme fit | **Keep / changed** — schemes define positions used; fit is positional (1) |
| Custom playbooks | **Keep**; play designer later (2) |
| Weekly game plan, scouting cards, auto-suggest | **Keep + drives subs and in-game recommendations** (3) |
| Game priority tags | **Later / TBD** (5) |
| In-season progress from practice and snaps | **Keep / expanded** (6, 10) |
| Camp focus programmes | **Keep + offseason programme** (8) |
| Reusable schedules; individual training | **Keep**; position coach + coordinator drive quality (7, 9) |
| Upgradable facilities | **Keep**, no slot limits (12, 15) |
| Facilities affect FA | **Keep** (13) |
| Upkeep and depreciation | **Keep** (14) |
| Injury types, severity, recovery, re-injury | **Keep**, from the sim (16–17) |
| Season fatigue, playing through injury | **Keep** (18–19) |
| Wear from real hits; health pools; sub strategies | **Keep** (18, 21) |
| Recovery range; Out / Doubtful / Questionable | **Keep + Wednesday injury report** (17, 17a) |
| Medical staff quality | **Keep** (20) |

Added during scoping: game plan drives subs and recommendations (3), practice days with pads levels (6),
coach-driven training quality (7), offseason programme with personality-based adherence (8), development
from many sources (10), seasonal fog bands that hide regression (11), manually set Wednesday injury
report with player reactions (17a), travel fatigue (22).

## What this means for code
- **Stage 1–2:** the sim emits **contact events** (participants, force, angle) and tracks in-game
  fatigue; an injury model reads them. Injury proneness is a hidden rating.
- **Stage 3:** scheme data (positions used), game plan data that the substitution AI and play-call AI
  read.
- **Stage 4–5:** weekly calendar with practice days, practice effects on development / fatigue / fog,
  injury report, individual training, offseason programme.
- **Stage 6:** facilities, travel fatigue, career health pool.

## Pass 2 (done 2026-11-16)
Answered by Topic 2 pass 2: #1 / #7 positional fit and retraining → **position proficiency per position** (#26, 2026-11-19)
(schemes choose which **roles** they use); #10 → Topic 2 development model; #20 → team doctor, head
athletic trainer, physios.

| # | Item | Decision |
|---|---|---|
| P1 | Practice day types | **Day off** (full recovery) · Recovery / treatment (injured players, wear) · Walkthrough (game-plan install, mental, almost no fatigue) · Film / meetings (mental, fog) · Shells (technique, moderate fatigue) · **Full pads** (live contact — **the most effective practice for growing every rating** (Rob 2026-11-18), most of all the contact skills: tackling, blocking, shedding; **highest fatigue and injury cost**; capped by the CBA limits, T3) · Conditioning (stamina, recovery). **Note: a "rust" penalty for not practising in shells or full pads** (detail in pass 3, T2). **Superseded by #22 (approved 2026-11-19; 00 §10; proposals/22-practice-types.md):** three blocks a day (block 3 extra work), sessions as level (full pads · shells · helmets · walkthrough · classroom · strength and conditioning · recovery) then football focus, half Standard and half focus |
| P1b | Intensity and focus | Intensity Light / Normal / High; **focus is now the second click of a session (#22): Red zone, Two-minute, Four-minute, Situational, Goal line, Inside run, Perimeter run, 7-on-7, Vertical offence, Quick game and RPO, Pass protection, Blitz period, One-on-ones, Play action, Ball security, Space game, Contact fundamentals, Pre-snap, Special teams, Install, or Standard**; rep plans (Game prep, Balanced, Development, Competition) replace the development focus. Was: focus opponent prep, development, situational, or one position group. Typical week: Mon recovery, Tue day off, Wed full pads / shells, Thu shells, Fri walkthrough, Sat walkthrough + travel |
| P1c | Practice limits | Rules data (Topic 1), pro style (e.g. cap on in-season full-pads days, camp rules). Full pads are the best for growth at the highest injury and fatigue cost (P1) |
| P2 | Offseason programme | Phases: voluntary workouts (veterans may skip), mandatory minicamp, summer on their own. Focus: strength / bulk, speed / agility, technique, film / mental, weight targets, rehab. At the facility (supervised, coaches) or on his own. Adherence: work ethic, professionalism, coachability. Quality: S&C coach, position coach (facility only), facilities |
| P3 | Injury report | **Wednesday (you set it), Thursday and Friday (delegated)** (Rob 2026-11-18, as Topic 9 Seg 2; replaces "one a week"): each listed player's status and game outlook (Out / Doubtful / Questionable). League fines if caught misleading; AI teams bend theirs too, so opponents' reports can't be fully trusted. Player reactions as in #17a. |
| P4 | Coach traits | Each coach has 1–2 traits on top of his 1–20 skills (e.g. QB whisperer, Technician, Teacher, Motivator, Taskmaster, Player's coach, Scheme guru, Evaluator). **Full list TBD (pass 3)** |
| P5 | Travel fatigue | Uses Topic 1 travel tiers: fatigue at kickoff, small performance dip, a little season wear. Reduced by the director of team operations and a bye after Europe. Every trip leaves the day before; only transatlantic trips let you pick the flight day (Rob 2026-11-18, Topic 9 Seg 2). East-bound is harder than west-bound. **A player's hidden adaptability rating softens it** (Rob 2026-11-18) |
| P6 | Seasonal fog band numbers ⚙ pass 3 | Starting width e.g. rookies ±10, 2–4 yrs ±6, 5+ yrs ±4, narrower with time on your team; shrinks weekly with practice / games, faster with better coaches; exact at 5+ yrs in league and ~half a season watched. _Superseded by #25 (approved 2026-11-20): year 1 ±10, years 2–3 ±6, year 4+ ±4 and can become exact; see 00 §8_ |
| P7 | Game plan and tendencies | **Yes:** opponents scout what you actually do. Run the same game plan, or call the same play ~80% of the time, and other teams pick up on it — **especially week-over-week consistent tendencies**. A reason to break your own tendencies |

## Pass 3 (done 2026-11-16) — Scoped
| # | Item | Decision |
|---|---|---|
| T1 | Coach special traits (each coach has 1–2) (**2026-11-26, #95:** Taskmaster, Player's coach, Aggressive and Conservative are now coach tendencies, not traits) | **QB whisperer:** QB development. **Technician:** technical growth. **Teacher:** young players develop faster. **Motivator:** effort and morale. **Taskmaster:** more growth and discipline, but more fatigue and friction with big egos. **Player's coach:** morale up, discipline down. **Scheme guru:** faster proficiency in his roles. **Evaluator:** sharper practice reports. **Aggressive:** goes for it on 4th down, blitzes more. **Conservative:** punts, plays it safe. **Innovator:** opponents need longer to read his tendencies. **Recruiter:** free agents want to play for him |
| T2 | **Rust** (replaces "sharpness") | A player builds up **rust** when he goes too long without **playing in a game** or **practising in shells or full pads**, or when he's **returning from injury**. Rust is a level, and it causes a **small temporary drop in his technical and mental ratings** that scales with that level. **Ratings only:** no forced outcomes such as scripted missed tackles; the lower ratings produce those effects naturally in the sim. Game snaps, shells and full pads wear rust off. **This puts a cost on a week spent just recovering** (only day off, recovery and walkthrough days): players stay fresh but build rust, so resting versus staying sharp is a real weekly trade-off |
| T3 | Practice limits | Pro style, as rules data: a season cap on full-pads practices (most allowed in the first half of the season), one padded practice a day in camp, no live contact in voluntary workouts. Numbers checked at build time |
| T4 | Offseason phases | Phase 1: strength and conditioning only. Phase 2: individual drills, no offence vs defence. Phase 3: organised team activities (~10 days, no live contact), with rookie minicamp right after the draft and the mandatory minicamp after OTAs (real pro order, Rob 2026-11-18). Ties into the offseason programme (P2) |
| T5 | Fog band numbers ⚙ | No decision now; tuned at build time |

### Version-1 scope
| System | Version 1 | Later | Stage |
|---|---|---|---|
| Schemes (families as data, the roles each uses) | Full | — | 3 |
| Playbooks | Stock playbook per scheme | Custom playbooks (stage 6), play designer | 3 → 6 |
| Game plan (focus, substitutions, in-game recommendations) | Full | — | 3–4 |
| Opponents reading your tendencies (P7) | Full | — | 6 |
| Practice days, intensity, focus, limits, rust | Full | — | 4–5 |
| Individual training, position retraining | Full | — | 5 |
| Offseason programme and phases | Full | — | 6 |
| Facilities | Full | — | 6 |
| Injuries from contact in the sim | Full | — | 2 |
| Recovery ranges, re-injury, the Wednesday report, playing through injury | Full | — | 5–6 |
| Fatigue: in-game / season wear / career health | In-game (stage 2), season wear (stage 5) | Career health pool (stage 6) | 2 → 6 |
| Rotation ("keep fresh" vs "grind") | Full | — | 4 |
| Travel fatigue | Simple tiers; transatlantic flight day | Time zones | 6 |
| Seasonal fog bands | Full | Tuning | 5 |
| Coach special traits | Full list (T1) | More traits | 6 |
| Game priority tags | — | Later | — |

## For pass 2
- Practice day types (off, walkthrough, shells, full pads…), intensity and focus options, effects.
- Offseason programme: options, and how personality drives adherence and quality.
- Wednesday injury report format; player reactions to how they're listed; league rules or penalties for
  misleading reports?
- Which coach traits matter for training (e.g. "QB whisperer", "technician").
- Travel fatigue details.
- Seasonal fog bands: opening width by age / years in league / time on your team, shrink rate,
  coach quality, and the "X years + half a season" rule for exact numbers.

## Open questions (TBD, not blocking)
- ~~Can full-pads practice days improve tackling / blocking at a higher injury cost?~~ **Answered (P1, Rob 2026-11-18): full pads are the most effective practice for every rating, at the highest injury and fatigue cost; the padded-practice cap keeps it a choice.**
- ~~Does the game plan's focus reveal anything to opponents' scouts?~~ **Answered in P7: opponents read your tendencies from what you actually do.**
- ~~Rule limits on practice (e.g. number of full-pads days, a rules-as-data item for Topic 1)?~~ **Answered in Topic 9 Segment 2: CBA limits tracked by the planner (14 padded practices, hours, the weekly day off).**
