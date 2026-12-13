# 00 — Systems: the source of truth

_Created 2026-11-18 from a full read of design docs 01–09. **Status: draft until Rob settles the conflicts in the
last section.**_

## How this doc works
- **This is the one place that says how the game works now.** Docs 01–09 keep the history (passes, reasons,
  research); this doc keeps only what is true today, with the key numbers and what each system feeds.
- **If this doc and a topic doc disagree, this doc wins** and the topic doc gets fixed. Every design change updates
  this doc in the same commit.
- **Refs** point to the detail: `02 P9` = doc 02, row P9; `09 6g` = doc 09, segment 6g. "v1 stage N" = the build stage
  from the topic's version-1 scope table.
- **⚠ Cn** marks a point where the docs disagree. It is listed under **Conflicts to settle** and this doc does not
  pick a side until Rob does.
- **All numbers are data and need tuning** unless stated. Formulas are shown exactly as agreed.
- **One person model (Rob 2026-11-19; proposals/27-traits-alignment.md §0):** every person — player, coach, scout,
  executive, agent, owner, media — shares one person layer (personality, mind traits, preferences, relationships,
  reputation, career history, position and scheme knowledge), with a body layer for players and one shared list of job
  ratings for everyone else. A trait or preference exists once, with one name, scale and definition, and looks the
  same on every screen; a career change keeps the person layer. **Systems are shared too:** development (every rating, staff included, has its
  own potential, profiles, curves and per-area ages: one engine, different multipliers; staff 1–20, players 0–99),
  preferences (one list and one model), mood, contracts and negotiation, relationships, retirement, reports and fog.
  Every new design follows this: reuse a shared system, add a multiplier or a small tweak, never a parallel one.
- **The sim always reads true ratings.** Fog, words, grades and confidence are a management-side knowledge layer,
  stored per team, and never leak into the sim (02 code notes; 03 code notes). The sim is pure C++; Unreal only
  presents.

---

## The map: how the systems connect

```
                 ┌──────────── OWNER (goals, standing, budget) ◄──── revenue ◄──── FANS
                 │                                                        ▲
                 ▼                                                        │ winning, stars, prices
 BUDGET ──► STAFF (33 ratings + learning) ──► coaching ──► PLAYER GROWTH ──► RATINGS ──► SIM (games)
   │          │  ▲ grow by coaching, drift,      ▲  ▲  ▲                   ▲   ▲            │
   │          │  │ career curve; workload       │  │  │                   │   │            │ snaps, stats,
   │          │  └─ burnout                     │  │  └ practice, rust ──┘   │            │ grades, injuries
   │          ▼                                 │  └─ playing time ◄─────────┼────────────┘
   └──► FACILITIES ─────────────────────────────┘                            │
                                                                MOOD (morale levels) ◄── preferences, promises,
 SCOUTS ──► FOG (what you believe) ──► draft / trades / contracts            │           tags, playing time,
                                                                             ▼           social groups
                                       REPUTATION (behaviour, tags) ──► agents, free agents, AI GMs, media
```

- **Growth:** potential and the player's ages, plus practice, coaching (group-sliced teaching ratings), facilities,
  playing time and personality, minus injuries, gives each year's ratings. Rust is a temporary dip on top.
- **Staff growth:** coaches grow by coaching a group, by drift toward the head coach and coordinators, and by their
  learning rating; better coaches grow players faster, limited by workload and burnout.
- **Mood:** preferences and promises (tags, role, money) set mood; mood changes on-field ratings, spreads within
  social groups, fills the boiling point that fires story events, and shapes contract talks.
- **Reputation:** your behaviour sets how agents, free agents and AI GMs treat you; results and kept promises set
  your standing with the owner, the players (buy-in) and the fans.
- **Money:** fans and results bring revenue; revenue sets the budget; the budget pays for staff, facilities and
  scouting, which feed growth, health and fog.
- **Fog:** better scouts and coaches, and time watching, give narrower ranges and better decisions. AI teams play
  under the same fog with the same rules.
- **The sim boundary:** management hands the sim true ratings (scaled by proficiency, morale and rust), the game plan
  and the coaching summary (sim-integration-notes.md §3.7). The sim hands back snaps, stats, per-play grades and
  injuries.

---

## 1. League and world
- **Structure (01 A1–A6):** 32 teams (configurable 8–40), 2 conferences × 4 divisions × 4 teams. Schedule is the pro
  rotation (division twice, one division in each conference, rest by finish), as data. Whole division takes its bye
  the same week (weeks 5–14; to revisit, 01 Q3b). Playoffs: 12 teams (4 division winners + 2 wild cards per
  conference, top 2 seeds bye), 4 rounds, neutral-site **World Championship**. Tiebreakers: pro procedures, locked
  (01 T5).
- **Season length (01 A3, A7; 09 7b):** chosen at setup by league preset. **Classic: 16 games + bye, 4 preseason.
  Modern: 17 games + bye, 3 preseason.** Both to tune. **Classic is the default**; season length lives in the league
  preset, and league setup shows every preset rule for you to confirm or edit (pick Classic, then change one rule).
  Preseason is a self-scouting tool before cuts; **a preseason week runs like an in-season game week** (Rob 2026-11-18).
- **Teams (01 C11–C15):** hand-made fictional teams; default 32 = 25 US, 2 Canada, Mexico City, 4 Europe; 16 slots
  locked, others drawn from alternates pools (67 hand-made teams in all; alternates after v1). Each city has market
  size (L/M/S), climate, altitude, time zone, tax level. Real city names, no real team names or logos.
- **Weather and travel (01 C13, C13a):** climate drives weather, which affects traction and ball handling (small home
  edge). Travel disadvantage in steps by trip length (transatlantic worst), mostly through fatigue (§9). No
  back-to-back transatlantic trips. **Every trip leaves the day before, except transatlantic games, where you pick the
  flight day** (Rob 2026-11-18).
- **Stadiums (01 C14):** name, capacity, roof, surface. Local names permanent; sponsor names change when deals end;
  naming rights can be sold. Stadium projects later.
- **Set history (01 F23, B2):** the FLA, founded 1946; one shipped history 1946–2026 stored **per slot**, so a team in
  a slot inherits its champions, records and legends (⚠ C9: shown at setup or not). Expansion waves: 26 teams to 2013, 28 for 2014–19, 32 from 2020.
- **Rules as data (01 E20, Rule settings):** every rule the sim uses is a setting; presets Classic pro (default) and
  Modern pro, Custom; College later. Rules lock when the save starts; afterwards committee votes (build later) or
  Commissioner mode (§15) change them. Committee specifics are in the design backlog (#18). Rulebook detail:
  docs/rulebook.md.
- **Currency:** USD only (01 C13b).
- **Later:** expansion, relocation, league crises, committee votes, all-star game, alternate-city teams. Rebrand and
  create-your-own-team are in the design backlog (#23).
- v1: structure full, stage 4 (8-team subset) → 6; set history stage 5–6.

## 2. The calendar
- **In season (09 Seg 2):** the standard week, Sunday game: Mon recovery/film + recap · Tue day off (locked) · Wed
  install + the week's padded slot + opponent scouting report + game plan · Thu shells · Fri walkthrough (red zone,
  two-minute) + doctor's recommendations + game designations · Sat walkthrough/travel (locked) · Sun game. Short-week
  presets for Thursday, Monday night, Saturday, international and post-bye weeks. **Injury report Wed (you), Thu and
  Fri (delegated)** (09 Seg 2).
- **Trade deadline:** default after week 8 (data, 01 B9).
- **Offseason (09 Seg 4, default stops ✅; follows the real pro order, Rob 2026-11-18):** season end + awards ✅ ·
  owner season review ✅ · Black Monday (day after the regular season) + staff hiring and firing ✅ · combine + tag
  window ✅ · re-signings, tags, tenders ✅ · free agency (window → opening day → daily rounds → quiet weeks) ✅ ·
  offseason programme opens ✅ · draft ✅ · UDFA ✅ · rookie minicamp · OTAs and mandatory minicamp ✅ · camp opens with
  the code of conduct ✅ · preseason ✅ each game · cut-down to 53 ✅. Dates checked against pro rules at build.
- **Start point (09 7b):** after the championship game (full offseason) or start of preseason.

## 3. Players: ratings
- **Definitions live in the Person Bible** (person-bible.md, Rob 2026-12-05): every rating, hidden trait,
  personality trait and tendency, what it means and what reads it. This section keeps how the systems work.
- **Visible 0–99 (02 2a):** body (height, weight, arm length, hand size) · physical (speed, acceleration, quickness (was agility, Rob 2026-12-06),
  change of direction, balance, strength, jumping (was jumping reach, Rob 2026-12-06), stamina, toughness; recovery cut 2026-12-07, person-bible.md) · mental (trigger, reading the
  offense, reading the defense, scheme discipline, pre-snap; leadership and hustle (now motor) became personality traits 2026-12-07) · passing · ball carrying · receiving · blocking ·
  pass rush · run defence · coverage · kicking and returns. Full lists in 02 2a. Every rating must be read by the sim
  or management, or it's cut.
- **Overall (02 #3, 2a):** per role (role weights + proficiency), display only; headline = best role. The sim reads
  individual ratings.
- **Hidden traits (02 2a; #27, approved 2026-11-19; proposals/27-traits-alignment.md):** one term, **1–20**, shown
  only as scout notes (never numbers, even your own). **Mind traits, players and coaches:** learning (fixed for
  everyone) · adaptability (new city or country, travel; a coach settling at a new club) · consistency (off days;
  a coach's off game) · ~~concentration~~ (cut 2026-12-08, #184) · **clutch** (renamed from
  composure; two-sided in big moments; grows a little with big-game experience, at most +3). **Players only:** injury
  proneness · injury severity · healing · penalty proneness · dirtiness. **Potential is no longer a hidden trait:** it
  is the development profile (per-rating potentials, profile, curve, ages; progression.md). Which traits change over a
  career beyond proneness, healing and clutch: _TBD (Rob, #27 Q6)._
- **Personality** (9 traits, 1–20, everyone): resilience also gives a short in-game dip after a player's own mistake
  and after a costly call for a play-caller (#27). Coaches' personality drifts with age and, for young coaches, toward
  the staff above them by **coachability** (learning sets how fast the skill part sinks in).
- **Tendencies (02 2a, P2):** playstyle sliders, not quality (ball hawk, aggression, throws deep, scramble, throw away,
  willingness, hit or wrap, seeks contact, reach for it, fair catch, shoots gaps, goes over the middle, patience,
  bounce, goes for sack). Read by on-field AI; revealed by tape. **#74 (approved 2026-11-22, with #75;
  proposals/74-qb-styles.md):**
  - **Every player has every tendency, rating and personality item** (Rob 2026-12-03); position lists only pick
    which tendencies count for the against-type check, scheme fit and the style label, and which show first.
  - **Ratings are how well; tendencies are what he chooses.** A tendency never adds quality; it changes his choices and
    the spread of outcomes (74 A2 lists each tendency's choice and the ratings that decide whether it works).
  - **1–20** like the rest of the person model (10 = neither end); the sim converts at its boundary.
  - **Seeded as odds:** 10 + a lean from personality (competitiveness and ego bold; professionalism and resilience
    disciplined), body measurables (speed, height, weight) and background (#68: college scheme), capped ±5, + his own
    bell-curve roll (two in three within ±3). **Never from his ratings or best role.** About 1 in 4 players ends up
    clearly against type somewhere, by chance.
  - **Drift** (**#137 approved 2026-12-03**, replacing the offseason roll below: continuous weekly drift; two types,
    body (scramble, bounce on speed; seeks contact, over the middle, willingness, hit or wrap on wear and injuries) and
    judgement (the other nine toward disciplined: 0.3 a year to 25, 0.2 to 29, 0.1 to 32, 0.05 after); body changes
    ×1.5 at 30–32, ×2 at 33+; coaching and habit at most 0.5 → 0.15 a year by age; weight only through speed; no
    career limit; tendency work 0.6 → 0.1 a year by age). Built today: each off-season, capped ±1 a tendency: experience (toward disciplined), body (speed falling → scramble
    and bounce down; weight → contact), coaching toward his schemes' styles (his coachability × his buy-in × the staff's **Influence**, blended head coach 40 % ·
    coordinator 40 % · position coach 20 %; Rob 2026-11-23: buying in to playing the way the coaches want), habit from the season's
    game-plan dials, a small pull toward his current personality's lean (about 10 % of the gap), injuries (one step,
    by odds). Results never move him directly.
  - **Game-plan dials by unit** (QB Play it safe ↔ Take shots; defence Disciplined ↔ Gamble; carriers Protect the
    ball ↔ Fight for yards; returners Safe ↔ Take chances), up to about ±3, scaled by his **coachability** and the
    game-plan coach's **game preparation**; low coachability with high ego sometimes **ignores the game plan** ("freelancing" is #87's buy-in effect).
  - **Value only through scheme fit and production.** Style stats on the player page.

## 4. Players: positions, roles, proficiency
- **Groups, roles, archetypes (02 2a):** players listed by group; each role has its own overall (role grade). Archetype
  = a two-word, derived "how he plays" label, display only, fogged. **One play style per player: #108's (ratings,
  with the tendencies Rob put in them), on the card;** #74's tendency-only style label is retired (#70, 2026-11-30).
- **Proficiency (02 2a; #26, approved 2026-11-19; proposals/26-proficiency-position-or-role.md):** 1–100 **per
  position** (25 positions; roles nest inside with their own grades and weights; MIKE, WILL, SAM and sub are one
  position, off-ball LB; returner, gunner, holder have none). Proficiency = knows the spot; role weights = suits the
  job. Game snaps (~+1 a week), practice (~+0.3 a week × the rep plan's practice value) and retraining (~+2 a week);
  **practice and retraining alone cap at 90**: only game snaps take a position past 90. Cross-group floors (RDE–Edge
  70, CB–FS 55, Nickel–SS 55 …). Out of position,
  **skill ratings (technique, footwork, assignment and pre-snap knowledge) scale linearly with proficiency; physicals
  don't** ("speed is speed"). Raised by practice reps, game snaps and the learning rating; unused positions fall only to
  a similarity floor (a LG is always ≥ 90 at RG, ≥ 70 at C). Retraining speed comes from the position coach's Technical,
  sliced by the new position's group (04 A4).
- **Scheme proficiency (04 A2):** every player and coach has 1–20 in every scheme, shown as a word: Unfamiliar 1–4 ·
  Learning 5–8 · Competent 9–12 · Proficient 13–16 · Expert 17–20. **Your own staff show the number; other teams' and
  free-agent coaches show the word** (Rob 2026-11-18; one wording standard: design backlog #24). Grows with time in the system, coaching and
  learning. **Players gain and lose about 1.5× faster than coaches.** Loss: grace year, then about −1 a season while
  above 12 and −0.5 below, floor about half of peak, related schemes fade slower, 8+ years halves the fade, relearning
  about 2× normal speed. **A player can't grow past the higher of his head coach's and that side's coordinator's
  proficiency**; a coach can't exceed his side knowledge rating.
  **Full design: #3, approved 2026-11-19 (proposals/03-scheme-knowledge.md).** Defence as **6 families** (front +
  coverage base); related schemes share knowledge by similarity. **Mental only:** below Proficient, lower processing
  ratings and more real assignment errors; Expert a small bonus (up to +2, fewer errors). Effects per player in the
  sim; team proficiency for display and AI. **Weekly growth** (offseason programme and camp do most), slowing hard
  near the top: an average player reaches Expert in about 4 seasons and 20 in 8–10 (only under a 20 coach); an
  average coach 20 in 12–15. **Coaches grow by being in the system.** The play-caller's proficiency scales his
  play-calling and game plan. Players' numbers shown as words with a trend arrow. An interim play-caller may keep
  the scheme mid-season only, at his own proficiency in it. A trait (unnamed, #35) brings a prospect in at about 13.

## 5. Players: growth, aging, retirement
Full spec: **progression.md** (approved by Rob 2026-11-18; replaces the development parts of 02 2b).
- **Weekly, per rating, all year:** growth = (natural + practice + games) × cost, minus decline. The offseason is not
  a boost, just more opportunity (no games). Ratings are stored as decimals.
- **Rating columns:** size, strength and power (incl. arm strength, kick and punt power, hit power, **leg drive**,
  formerly trucking) and speed and movement have **hard** potentials; technical and mental (processing) have **soft**
  potentials (+3 per rating at steep cost). Hustle sits outside (personality, age, experience); **leadership also grows by training** (Rob 2026-12-02, #133's Leadership option).
- **Potential:** every rating has a hidden potential; **overall potential is derived from the main ratings'
  potentials**. Natural growth gets ~80 % of the way (varied per player, to tune); practice and games the rest.
  Overall never ends more than +3 above overall potential.
- **No named types (#2, approved 2026-11-19; proposals/02-draft-classes.md):** every person is built from **stacked
  random rolls**: body first (position limits), then **talent** (his level), **room** (now vs later) and **every
  rating on its own** (position bell curves, body-only links, standout tails); potential = current + room per rating.
  **Development dials** replace named curves: growth timing, peak start, peak length, decline rate around the
  position's base ages, each with wide and extreme tails (**outliers are very important**). Physical natural growth
  tapers with **age** (body maturity). International is an origin fact. One generator for every person.
- **Busts** come only from scouting misjudgement, sustained poor play or injuries — no bust curves.
- **Practice:** each practice type has a training list; **full pads trains every rating** with extra for contact
  skills. Individual training moves a tunable share (~20 %) to chosen ratings. **Weekly practice grade** (0–100, =
  practice quality: personality, coaching, morale and mood, scheme understanding, fatigue / wear / injury) reported at
  the Saturday day-before stop.
- **Games:** snaps train the ratings his role uses; **grades scale growth, harsher on the bad side** (×1.3 at 85+ …
  ×0.25 at 30 or less).
- **Cost:** room to the rating's potential and the rating's level (98 → 99 far harder than 50 → 51).
- **Multipliers:** learning (technical, mental), S&C coach and weight room (physical), practice fields (all), film
  facility (mental), years with his position coach, season wear, mentor (placeholder).
- **Decline:** weekly from day one, outweighed early; per-column peak start and peak end plus one cliff age
  (replaces aging archetypes); speed and movement first and hardest, mental last. Not playing (unsigned or benched)
  speeds it.
- **Injuries:** serious injuries lower current ratings (earned back faster than new growth) and may lower rating
  potentials (less likely with high healing); physical and body-dependent technical ratings, mental only from
  concussions (backlog #33).
- **Development label:** Room to grow · Nearing his ceiling · In his prime · Starting to decline · Declining ·
  Recovering from injury. Sources show on the Development and Health pages.
- **Retirement (02 #13, D5):** age, decline, injuries, contract, titles, personality, playing time; some announce a
  season ahead; un-retiring is rare. Retired players can become staff (02 #23).
- v1: full, stage 5; all ages to tune with multi-season soak tests.

## 6. Players: personality, preferences, prospects
- **Personality (02 2b):** 9 hidden traits, 1–20: work ethic · professionalism · coachability · ego · loyalty ·
  competitiveness · resilience · financial ambition · media. Shown as a derived personality archetype (Captain,
  Professional, Mercenary, Diva, Coaster…) plus scout notes.
- **How it changes (02 #19, 2b):** slowly, within a per-season cap: drift toward staff personality (head coach first,
  then coordinators, then position coaches) if he takes coaching (coachability, staff Influence); team culture and
  composition; age (young change fast). **Events change mood and behaviour, never personality.** **Limits (Rob
  2026-11-23, #8):** all drift sources together, **22 and under ±1.25 · 23–24 ±1.0 · 25 ±0.5 · 26–27 ±0.25 · 28–30 ±0.15 · 31+ ±0.05** a trait a season (Rob 2026-11-23); no separate career limit: the caps add up to **about 6 points at most over a career** (a player at 21 drifting the same way every
  season to 35), so no trait can move 10 in a career. Mentors, the position room and the team
  pull (#8).
- **Preferences (05 L1, S1, S2):** every player has the full list, importance 1–20 (some with a direction): winning,
  playing time / role, money, contract length, hometown, loyalty, climate, market, scheme fit, home country, taxes,
  coaching style, playing with friends. Most low, **2–4 that matter a lot**; shift slowly with age; fogged.
  **Shown as words** (09 numbers-vs-words rule). Coaches have their own list (winning, money, job security, control, scheme freedom,
  market, climate, hometown).
- **Prospects (#2, approved 2026-11-19; 03 R14):** generated bottom-up (above); **position volume** follows slow
  random self-correcting trends (nothing reads league schemes); the whole class's level swings modestly and each
  position group's more aggressively; **class and group strength are measured after generation** (barren to elite),
  never set first. No profile labels: scouts write **"what the scout says" lines** from what they can read through
  their bands; **projection difficulty** (room, timing, age, school, convert, injuries) plus a **readability roll**
  widens bands; scout leanings shift bands slightly; peak length and decline hidden; the truth as words after year
  four. Prospect age varies; classes generated two years ahead; juniors may return to school; a college year rolled
  per prospect. AI boards and trade values react to scarcity.
- **Names and colleges (02 N1–N8):** fictional, real-name checked; ~130 top schools + ~80 small; college prestige sets
  starting scouting knowledge.

## 7. Staff and coaches
- **Ratings (02 P9):** 33 ratings, 1–20, for every staff member; each role uses what it needs:
  - Scouting (5): athleticism · technique · mental · potential · character. _**Rename note (Rob 2026-11-20):** the
    scouting "potential" rating becomes **Projection** (judging a player's future), so it isn't confused with a person's
    own potential to grow. Rename in docs, data and code at build._
  - Coaching (10): offence · defence · special teams (knowledge) · technical · mental · physical (teaching) · game
    preparation · play-calling · game management · influence (motivation, discipline, man management, culture).
  - Medical (4): diagnosis · treatment · prevention · conditioning.
  - Business (5): negotiation · cap management · trades · relationships · organisation (also workload capacity).
  - **Group sliders (9):** QB, RB, WR, TE, OL, DL, Edge, LB, DB. **FB falls under RB; the DL coach covers Edge, with
    separate DL and Edge duties** (Rob 2026-11-18).
  - Plus (one person model, #27): 9 personality traits, the mind traits (learning, adaptability, consistency,
    concentration, clutch), preferences from the one master list, potential and ages, 1–2 coach traits; previously
    **learning, a hidden trait**
    outside the 33 (02 #21; Rob 2026-11-18). Aligning player and coach traits: design backlog #27.
- **Group sliders (02 P9; 04 A4):** only pull teaching down for that group:
  **effective = teaching × (1 − (20 − group) ÷ 30)**. E.g. Technical 15: OL 20 → 15, TE 15 → 12.5, QB 5 → 7.5.
  They drive player growth (T/M/P), scheme learning speed (Mental), retraining speed (Technical), slightly slower
  veteran decline, and a small morale effect (no longer practice-report accuracy: #28). **Never on game
  day.**
- **How coaches grow (02 P9, #21):** sliders grow mostly from coaching that group. **Young coaches' sliders drift
  toward the head coach's and coordinators'** (weighted to their own side of the ball), **only upward**, roughly full
  until 35 and almost none by 50; a higher **learning** rating speeds it.
- **Career curve (02 #21, all to tune):** growth into the 30s; peak about 40–60; slow, uneven decline from about 60.
  **Knowledge barely fades; teaching fades slightly more; Organisation slips with age.** Play-calling and game
  preparation can fall behind the game at any age unless **learning** keeps him current. Learning also raises growth
  and slows decline. Influence can rise or fall by personality. Retirement from age, burnout, health or success.
- **Coach traits (04 T1):** 1–2 each: QB whisperer, Technician, Teacher, Motivator, Scheme guru, Evaluator, Innovator,
  Recruiter. (Taskmaster, Player's coach, Aggressive and Conservative became coach tendencies, #95, 2026-11-26.)
- **Schemes (04 A2):** every coach prefers an offensive and a defensive scheme (hidden until scouted). **Only the
  play-callers' schemes run.** The coach page shows both preferred schemes and includes Organisation and
  Conditioning (Rob 2026-11-18).
- **Duties and workload (04 A4, all to tune):** capacity about 10, ±2 from Organisation.

  | Duty | Load | Shared? |
  |---|---|---|
  | Head coach base (staff, culture, game management — always his) | 4 | No |
  | Calling plays, offence / defence | 3 each | No |
  | Game plan, offence / defence | 3 each | Yes |
  | Situational offence / defence (short yardage, goal line, red zone, third down) | 2 each | Yes |
  | Running offence / defence practice | 2 each | Yes |
  | Special teams | 3 | Yes |
  | Cutting game film | 2 | Yes |
  | Practice reports, offence / defence (#28) | 2 each | Yes |
  | Scout team and youth development | 2 | Yes |
  | Small group: QB, RB, WR, TE, Edge, LB | 2 each | Yes |
  | Big group: OL, DL, DB | 3 each | Yes |
  | Strength and conditioning | 3 | Yes |

  - **Sharing:** up to 3 coaches per shareable duty; each carries the load ÷ coaches, **rounded up**; the duty's rating
    is the average of their effective ratings.
  - **Uncovered situational duty:** the side's game-plan holder covers it at **~75 %**, no extra load.
  - **Stretch:** effectiveness = capacity ÷ load; **effective = rating × (0.6 + 0.4 × effectiveness)**. True ratings
    and growth unchanged.
  - **Order:** group slider → workload stretch → average across shared coaches.
  - **Burnout:** above ~150 % load: worse mood, more game-management mistakes, more likely to retire or leave.
  - Duties move, jobs stay: the coordinator job must be filled even if the head coach takes its duties.
- **Roles (02 2c):** GM, assistant GM, director of player personnel (all scouts report to him; writes the pro report),
  up to 6 college + 2 pro scouts, the number set by the scouting budget (Rob 2026-11-20; to tune); head coach, OC, DC, ST coordinator, position coaches, QC coaches; team doctor,
  head athletic trainer, physios, S&C coach; director of team operations; business staff (§15).
- **Market (02 #23, 2c; 09 Seg 4):** a living coaching carousel (Black Monday, two-phase interviews, interview panel,
  AI competing day by day). Promotions can't be blocked; in-season interview requests denied.
  **Other teams' coaches under contract: no contact until the regular season ends, then talks with permission; trades for them only outside the season. Out-of-contract coaches:
  any time. Your own staff can be promoted any time into an open role, or one whose holder you fire** (Rob 2026-11-18).
  A person on your staff for **3 continuous seasons** who leaves to become a head coach or GM elsewhere earns you two 3rd-round picks (03 B7; Rob 2026-11-24, #13).
- **Coach relationships (09 5h):** every coach has people he likes (his tree, former colleagues) and people he won't
  work with; after a hire he recommends his people. Liked hires help harmony and share philosophy; disliked ones cause
  friction.
- **Coaching summary to the sim:** sim-integration-notes.md §3.7.
- v1: head coach, coordinators, GM, scouts stage 4–5; full list, careers and growth stage 6; coaching trees, coach
  trades, coordinator trust later.

## 8. Scouting and fog
- **% scouted (03 #8):** every player has a % scouted per team; low for unknowns, high (~80–90 %) for established
  stars. Camp and preseason reveal more; snaps and performance earn more; playing a team scouts part of its roster.
- **What fog does (02 F1–F12):** at low % you see letters with "?"; more % brings a verdict (prospects: Day 1/2/3, then
  rounds; pros: Backup / Starter / Pro Bowl), letter grades, then number bands. Potential is always a band (a rookie
  stays wide). Measurables exact but vary by event; stats exact but can mislead. Hidden ratings and tendencies only as
  scout notes, which can be wrong. Personality from scouting and interviews.
- **Seasonal bands and exact ratings (#25, approved 2026-11-20; proposals/25-exact-ratings.md):** every own
  player's ratings reopen each league year (regression stays hidden): year 1 ±10 (floor ±3), year 2 ±6 (±2), year 3
  ±6 (±1), **year 4+ ±4 and can become exact**; new to you +2, after a full season with you −1. Weekly narrowing 0.2 ×
  #28's reader × exposure (offseason programme 0.5), every rating at the same rate; an 8-year vet is exact by about
  week 4 with average staff. A serious injury reopens the affected ratings to ±3. **Only your own players' current
  ratings can be exact**; others floor ±2; potentials never. **Overall potential** is always a band: starts from #2's
  projection difficulty (~18 / 24 / 30), narrows −4 / −5 / −6 a league year to a floor of 6 (**4 for your own
  veterans in year 4+**); an injury that can cost potential widens it ~6 until he's back. For others, **width = year
  width + 16 × (1 − S(% scouted))**, S an S-curve (0–25 % the essentials, 25–75 % the fundamental evaluation, 75–100 %
  fine tuning); 0 % shows "?". **Public floors** of % scouted by player type (prospects ~5–40 %, drafted rookies
  ~25–60 %, backups ~40 %, starters ~50→75 %, established ~80 %, stars ~90 %); other teams' % falls ~25 at the
  league year but never below the floor. Own players start at the higher of the floor and your %, reaching 100 %
  after a year with you. **On screen:** overall and overall potential as bands on the scouting report and player
  page; other ratings number + meter; a display option switches all to bands. Meter cut-offs fixed (current: ±7+ /
  ±4–6 / ±1–3 / exact; potential width 25+ / 15–24 / 7–14 / 4–6).
- **What scouting reveals (#36, approved 2026-11-20; proposals/36-scouting-reveals.md):** three tracks, each its own
  % per team: **Football** (ratings, potential, archetype, tape traits, tendencies, proficiency, scheme), **Character**
  (personality, leadership, coachability, learning, preferences, red flags, ties) and **Medical** (history, proneness,
  wear; caps at 90 % without your own physical). **Organisation is the speed** on every track; the matching judging
  skill (athleticism, technique, mental, Projection, character) sets **accuracy** and whether notes are noticed.
  **Unlock ladders** per track (essentials 0–25, fundamental 25–75, fine tuning 75–90; 100 % = certainty and a "Fully
  scouted" mark). **Everyone not on your team shows letters** (players, prospects, other clubs' coaches); overall
  potential a letter range; your own players numbers and bands, your own staff exact. Sources: scout weeks by **job
  focus** (Full workup default 60 / 25 / 15, Tape, Background, Records), interviews (+25 character), visits (+15 / +30
  / +30), combine medicals (+50 shared), games, TV, your physical, your building. **Access** slows scout weeks for
  small schools, internationals, short careers and injured seasons; direct access never slowed. **Scouting jobs**
  page: players, lists, team rosters (team knowledge), filter **searches** (prospects or pros per scout), regions,
  draft parts, hidden gems; presented scouts or Auto-assign, queues, staff-recommended searches; a **standing
  scouting plan** the director runs (tiers mixed 2 : 2 : 1), which you can edit (Rob 2026-11-20). Draft-day coverage
  target ~50 deep / 120 fundamental / 140 light / 75 floor of ~384.
- **Display (09 6g):** the value plain, with a **4-block confidence meter** (? then 1–4); the range and "what would
  raise it" in the Why? panel. Tables show the same plain value and meter (Rob 2026-11-18).
- **Scouts (02 2a, P6):** five judging ratings; 1–2 small hidden biases each (≤ half a letter or half a round), exposed
  by hindsight reports; position expertise; one pool hired into college or pro roles; no regions. Scout coverage comes from **Organisation** (Rob 2026-11-18).
- **Boards (03 R3):** a consensus board and your director's board (with your pins); each scout's board one click away.
  The consensus is the **public media / league consensus**, shown beside your director's board (Rob 2026-11-18).
  **Practice reports (#28, approved 2026-11-19; proposals/28-practice-report-duty.md):** the **Practice reports,
  offence / defence** duty (load 2, shareable; default the coordinator; uncovered → the coach running that side's
  practice at 75 %) writes every report on that side from his Scouting ratings. A **weekly note** at the Saturday stop
  (grade with meter, a football note, anything new; only notable ones flagged) and a **full evaluation** at the end of
  camp, the bye and season end. Accuracy sets how fast own-player bands narrow (one formula: 0.3 × (0.6 + 0.8 × A ÷ 20)
  × film × Evaluator × exposure), the shown value's error and the practice grade's error; decisions read the shown
  grade. **Potential** keeps an error floor and a random band offset (#25 §3b), so a band's midpoint never gives it away.
- **Pro report (03 #37, Rob 2026-11-18):** the director of player personnel's report replaces a trade hub:
  availability, shopping, rumours, targets, cap-trouble hints; quality from his ratings and biases.
- **Budget (03 R8):** split pro / college; international inside college (costlier, slower).
- **Assignments (09 5g):** each college scout is pointed at a player, shortlist, position group, region (college
  regions plus international), part of the draft, hidden gems, or "director decides". Scouts have no regional skill;
  regions are only where you send them. Film only; the deep looks are combine interviews and visits.
- v1: stage 5.

## 9. Health: injuries, fatigue, rust, travel
- **Injuries (04 #16–20):** from sim contact (force, angle) + fatigue + wear + rust + hidden proneness, by body part
  and severity. Recovery is a narrowing range; re-injury risk. Medical staff set recovery speed, prevention and
  diagnosis accuracy. In game: minor injuries can return at higher risk; major can't.
- **Injury impact (#33, approved 2026-11-19; proposals/33-injury-impact.md; research: docs/research/injuries.md):**
  **35 injury types** (hamstring the most common, ~13 %; ACL, Achilles, patellar tendon, multi-ligament knee and
  biceps/triceps the lasting ones), each with a spread of time out, primary and secondary ratings and a potential factor;
  position rates (WR highest, K/P lowest); games ~5× as risky as practice; a camp spike. **Tiers** by games out: Minor
  0–1 · Moderate 2–3 · Serious 4–8 · Severe 9–16 · Major 17+. **Serious+** take an owed current-rating loss (earned back
  ~2× faster, faster with healing, even past his peak) and roll for **potential loss** (5 / 25 / 50 %; healing and
  physios lower it). Injuries from Moderate add rust. **Concussions** are the only mental damage (none for the first in
  3 seasons). Severe and Major have a **chance** to bring the cliff age forward (at most twice). **Proneness** rises
  after Severe/Major injuries and from about 28; healing falls past 30 (to tune). **Fog:** your doctor's words and
  ranges; **potential loss never as a number, but the doctor's note is a real signal**. **Prospects** can arrive
  injured or with a history: no special penalty, just the lowest certainty (widest bands) and missed camp or rookie
  time. **Playing hurt:** Minor freely, Moderate when cleared, never Serious+; a temporary dip softened by toughness;
  aggravation 20 % / 35 %; **your call at the Saturday day-before stop** (Play · limited snaps · Sit); rushing a return raises
  re-injury risk only. Soak: physical ratings must not drift down league-wide. **Nagging injuries (Rob 2026-11-22):** some Minor and Moderate injuries of the lingering kinds (low and high ankle
  sprain, turf toe, plantar fascia, hamstring, quad, groin and calf strains, hip pointer, core muscle, AC joint, back
  strain, ribs, knee bruise, MCL sprain, hand and wrist) **are rolled as nagging when they happen**: a chance
  (placeholder 30 %) raised by his injury proneness and lowered by his healing. **Each game he plays on a nagging
  injury: a 50 % chance (placeholder) of adding one week** to his recovery; no cap. This is **separate from
  aggravation**: aggravation is a setback into a re-injury or a new, bigger injury; nagging only makes it linger.
  **Shown:** a "Nagging" tag on the injury (Day to day tab, player page, doctor's report); **no odds shown**; after the
  first extension the doctor notes "may keep nagging until you rest him". AI teams decide on the same information. **Soak:** aggravation and nagging together never trap a player in an
  endless loop of extensions and setbacks.
- **Injured-list choices and the Injuries and medical screen (#82, approved 2026-11-22; proposals/82-injured-list.md):**
  **no IR stashing**: only an injured player can go on IR (expected time out reaches the minimum, by your doctor's
  read); no phantom injuries, no league checks. The legal choices get support: IR or keep active (cost line: "uses a
  return designation; 6 of 8 left"), when to designate to return (the doctor's odds he's ready inside the practice
  window; staff warn when designations go fast), PUP and NFI at camp; AI teams the same. **Screen, four tabs:** **Day to
  day** (hurt players on the active roster; an "Include reserve lists" check box makes it one injury view), **Reserve
  lists** (IR, PUP, NFI, suspended only; counters; sorted by earliest return; designation window, readiness odds,
  rehab progress; highlighted when available next week; the same view as the Roster page's Reserve tab), **At risk**
  (wear, fatigue, proneness), **League** (opponents first).
- **Injury report (04 P3):** published league-wide; **Reworked by #94 (approved 2026-11-24):** honest for every team; the doctor's section of each practice report (participation chosen by the medical staff, designation as a chance to play with Diagnosis error, a readiness roll on game day), published league-wide with a toggle for this week's opponent; no bending, caught or fines; players react by
  personality. Wednesday (you), Thursday and Friday (delegated).
- **Energy, fatigue, wear, rust (#32, approved 2026-11-19; proposals/32-rust-fatigue-wear.md):** five time scales.
  **In-game energy** (0–100): each play costs what he did (uninvolved 0.5 · light 1 · normal 3.5 · hard 6 · a long run
  25–35); recovers every play (+2.5 on the field, +1 in hurry-up; **+5 every play off the field, the opponent's
  included**; timeouts, quarters, halftime); recovery slows as his game workload builds (to ×0.6; halftime clears a
  third). Below 80 it lowers speed, movement and strength most, technical and mental a little, and raises injury
  chance. **In the game only energy (and rust) lowers ratings; fatigue sets the starting energy and wear caps it.**
  Subs follow rotation (keep fresh / normal / grind) and #12's snap-limit tag. **Fatigue** (days; Rested · Normal ·
  Tired · Exhausted) from practice by level, games and travel, cleared nightly by recovery and the recovery staff
  (physios 60 % / S&C 40 % Conditioning) and the medical centre; it scales each practice session and lowers the
  grade. **Wear** (a season; Fresh → Beaten up) from hits, contact practice and a little from lifting; toughness and
  prevention (head athletic trainer + S&C) lower football wear, a better weight room lowers lifting wear; cleared
  weekly, faster at the bye; physical growth ×0.8 at Heavily worn, ×0.6 at Beaten up. **Rust** keeps its technical and
  mental dip (04 T2), raises injury chance, clears in every field session (specialists too). **Out of shape at camp:**
  occasionally a player reports with fatigue and wear (chance mostly from personality: work ethic and
  professionalism; small nudges for skipped offseason work, a big new contract, age, holdouts). Career load: a hook. **Stamina, healing and toughness's weights and all recovery rates are to tune** (the recovery rating was cut 2026-12-07: the in-game refill is stamina's, nightly fatigue and weekly wear clearing healing's).
- **Travel (04 P5; 09 Seg 2; #32):** travel tier → fatigue (transatlantic = a travel day plus a little), a little wear; east-bound harder; a player's
  hidden **adaptability** softens it (Rob 2026-11-18);
  director of team operations reduces it. Every trip leaves the day before; you pick only the transatlantic flight day.

## 10. Practice and the offseason programme
- **Your practice and staff (M4, roadmap 2026-12-12):** you set a **standing week** (a preset), any one week's own
  preset, the rep plan and the camp programme; with none set your staff plan each week (a to-do at camp says so), and a
  week of yours that breaks the practice rules runs the staff's plan (logged). Your open staff seats stay open until you
  hire (a to-do; the staff fill one only if camp opens with it still open, or if you hand them hiring); you fire, and
  you set coaching duties. Screens: Home (Practice, Training, Camp, Offseason plans), Team: Development (why each
  player grew, by source and by sign, #30) and the player page's Growth tab, Staff (Hiring, Duties).
- **Practice (#22, approved 2026-11-19; proposals/22-practice-types.md):** a day has **three blocks**: blocks 1–2 open,
  **block 3 always extra work**. Fixed shapes: **game day** walkthrough · game · post-game; **domestic travel day**
  walkthrough · travel · travel; **transatlantic flight day** travel in all three; **day off** the same day every week,
  set at the code-of-conduct meeting (default Tuesday), moved only when the schedule forces it. Offseason: all three
  blocks open within each phase's rules.
- **Sessions are two clicks: level, then focus.** Levels: **full pads** (live, padded, the best for every rating;
  contact skills 1.5) · shells (thud) · helmets · walkthrough · classroom (own film, opponent film, install) · strength
  and conditioning (weight room, conditioning, speed and agility) · recovery. The level sets the cost (fatigue, injury,
  field time, padded, rust) and the training strength. **Every session is half the level's Standard, then half the
  focus.** Football focuses, each with an offence and a defence rating list: Red zone · Two-minute · Four-minute ·
  Situational · Goal line / short yardage · Inside run · Perimeter run · 7-on-7 · Vertical offence · Quick game and RPO ·
  Pass protection · Blitz period · One-on-ones · Play action and boots · Ball security and takeaways · Space game ·
  Contact fundamentals · Pre-snap · Special teams · Install; Standard is the default; Scrimmage (camp) and Joint
  practice (joint weeks: a little more growth and injury). Intensity Light / Normal / High; weather and crowd-noise
  toggles. Scheduling beyond the defaults gives a small "hard practice week" mood reason.
- **Reps:** practice groups (first, second, scout team) from the depth chart, changed on its **Practice toggle**; the
  practice squad is on the scout team by default. **Rep plans** (share of team snaps, always first ≥ second ≥ scout):
  Game prep 70/20/10 · Balanced 55/30/15 · Development 40/35/25 · Competition 35/35/30; per-player rep tags More ·
  Normal · Fewer · Rest. Scout-look snaps count for contact and physical work; the scout-team duty holder improves them.
- **Fatigue scales each session** (Rested ×1.0 · Fine ×0.9 · Tired ×0.6 · Exhausted ×0.25), on top of fatigue's penalty
  on the practice grade: overworking costs twice (Rob). How fatigue builds and clears is #32.
- **Participation:** Full · Limited (half, no contact) · DNP (classroom, half the walkthroughs), with a reason; medical
  staff decide for the injured, rest days follow your policy. Feeds growth, rust, the injury report, fog and the grade.
- **Limits (09 Seg 2; 04 T3), always on screen in a limits bar:** **14 padded sessions a season (11 in weeks 1–11), at
  most one a week (two in one week once in weeks 1–11)**; ≤ 3 h on the field a day + 30 min extra work; one padded block
  a day in camp; no live contact in voluntary work; the day off; a 4+ day bye break; the day before a game is locked. The
  planner won't confirm an illegal week and explains why.
- **Who plans, who runs:** you plan (grid, presets, or delegate). The **running offence / defence practice** duty
  holders (§7) run it: one third of the coaching input to the weekly practice grade, plus install and practice
  injuries.
- **Joint practices (#19, approved 2026-11-19):** in camp only, up to 2 partners × 2 days, **host at most one**
  (with two, host one and travel to the other); within the national travel tier. A "Full pads · Joint practice"
  session (growth and injury ×1.1); a little extra evaluation of your own players (×1.25 that session) and a modest
  read on the partner's (+4 % starters, +6 % depth); lets you rest starters in that preseason game. Scuffles (about
  10 % a session; brawls end it) are news, mood and discipline. **You book it** at camp opening (delegable to the head
  coach); partners accept by coach relationships. AI teams book by the same rules.
- **Individual work (04 #7; one system):** you assign a focus (a rating group, up to 3 ratings, or a new position);
  20 % of his practice growth shifts to it. Block 3 extra work earns **about 20–95 % of its benefit by personality**.
  No team cap; each focus adds load to his position coach.
- **Offseason programme (04 P2, T4):** focus (strength, speed, technique, film, weight targets, rehab), at the facility
  or on his own; adherence from work ethic, professionalism, coachability; quality from the S&C coach, position coach
  and facilities. Phases: S&C only → individual drills → OTAs and minicamps. **As built:** the focus is each player's
  #128 offseason plan (one #133 option or a weight goal, progression.md 8b); attendance is set at the programme's start
  (offseason_programme_start) and its growth runs through the weekly step (progression.md 8).
- v1: practice stage 4–5; offseason programme stage 6.

## 11. Strategy, game plans and game day
- **Schemes (04 #1, A2):** scheme families are data (offence e.g. West Coast, Air Raid, Spread, Power run, Zone run;
  defence = front + coverage base). A new scheme brings a **learning period** sized by the gap in team proficiency
  (players by snaps + staff teaching).
- **Personnel (04 A3):** a matching table picks the defence's package family per situation; variants and presets pick
  the players; plays = concept + formation + allowed personnel, routes by alignment. Stock playbook per scheme in v1.
- **Game plan (04 #3):** coordinators write a fogged opponent report; you set the focus; it drives substitutions and
  play suggestions. Goes in on Wednesday; minor tweaks only at pre-game (big late changes carry an install penalty).
- **Tendencies (04 P7):** opponents read what you actually do; repeat a plan or call one play ~80 % of the time and
  you get read. The Innovator trait slows it.
- **Involvement (07 7.1–7.3):** per game: Play · Coach · Call and result · Sim; jump in or out at any snap; simming is
  never a penalty (plays like an average player). Whoever holds the **play-calling** duty (§7) calls plays in simmed
  games. Play-calling is one duty per side, assignable to **any coach on staff**: you pick for your team; an AI head
  coach gives each side to his best caller and takes a side himself only when he is at least 3 better (1–20; tune)
  (Rob 2026-11-20).
- **Game-day decisions (07 V1; 09 Seg 3):** game-day roster (53 + up to 2 practice-squad call-ups; 48 active, 47
  unless 8 OL, + emergency third QB); coin toss, timeouts, challenges, 4th downs, 2-point tries — yours or the head
  coach's (game management rating, Aggressive / Conservative). Halftime adjustments. Monday recap after.
- **Per-play grading (07 G2, V3):** every player graded each play on what he controlled, not the result; each action
  −2…+2 weighted by difficulty and importance; play grade = sum, no cap; game grade 0–100; season grade = snap-weighted.
  Feeds fog, development, pay demands, morale, awards. Fogged for other teams.
- **Difficulty (07 V4; 08 I3):** on-field = smarter opponent AI, never your controls or ratings; management Easy /
  Normal / Hard / Brutal / Custom (AI GM skill, fog, owner patience, negotiation). **Per-skill gameplay sliders (you
  and CPU) apply only to snaps played at the Play level**; coach, call-and-result and simmed snaps ignore them, and
  grades, development and value use the unadjusted result (Rob 2026-11-18). Weather toggle: nice-to-have.
- **Consistency (#31, approved 2026-11-19; proposals/31-consistency.md):** **no luck setting**, on the field or in
  development. Outcomes come from ratings plus seeded draws (same save + same decisions = same result). **A player's
  ratings are his ceiling; inconsistency only takes away:** each game a roll from **consistency** decides whether he
  has an **off day** (5 % of games at 20, 30 % at 10, 50 % at 1, Rob 2026-11-22; −1 to −6 on technical and mental ratings); (lapses cut 2026-12-08 with
  concentration); **clutch** (renamed from composure) **two-sided in big moments**, about −5 to +5 on technical and
  mental ratings, the one exception to the ceiling rule; per-rep noise is the same for everyone. Aggression is the timing of
  commitment (02 P2), not consistency. The weekly practice grade has one-sided **off weeks** the same way, re-centred so
  the league average stays 60. No noise on weekly growth or decline. Event style (09 7a) is the storyteller's own.

## 12. Locker room and story
- **Your room (M5, roadmap 2026-12-12):** Team: Locker room shows the Room's word, the leaders' stance, captains,
  each player's morale level and standing, trade requests, mentors and open promises, and what happened (talks,
  meetings, requests, promises). You hold one-on-ones (your staff's likelihood word for each approach), call team
  meetings, make promises and pair mentors. A checked-out player won't talk extension, so the room changes that
  decision for you.
- **One word: Morale (Rob 2026-11-22).** "Mood" and "morale" are one thing: **morale reasons** add up to a
  **morale level**. Older text saying "mood" means morale; code names (`mood.cpp`) stay until next touched. The whole
  locker room's end goal, layers and flow: proposals/group7-locker-room-overview.md.
- **Morale reasons (05 #1–3, S3):** dated reasons (playing time, role vs promises, contract, winning, coaches, teammates, how
  you've treated him, location), shaped by personality and preferences; each reason fades (benching ~4 weeks, a broken
  promise a season). Reasons show as **+ or −, never a number** (05; Rob 2026-11-18).
- **Morale levels, on the field (05 L2):** 5 levels, exponential: Happy +1 · Content 0 · Unsettled −2 key ratings · Unhappy
  ~−5, occasional loafing · Checked out −10, loafing (freelancing moved to buy-in, #87). Professionalism limits it.
  Film and practice reports spot loafing (clears morale fog).
- **Teammates (05 L4, Rob 2026-11-18):** morale spreads on the field **only within a social group or from a player high
  in the hierarchy**; small, both ways; shown in Why?.
- **The room's measures (#87, approved 2026-11-23; proposals/87-room-measures.md; supersedes the hierarchy,
  chemistry and buy-in lines below where they differ):** three measures, each moving its own ratings: **morale**
  (key technical ratings + loafing), **chemistry** from **pairs** of players' time together (70 / 85 / 95 / 100 % after
  1–4 seasons, whole roster weighted by playing time, groups → sides → a team word; anticipation, play recognition,
  pre-snap + group teamwork ratings; coaches' **Relationships** speeds it (a new secondary rating for position coaches
  and coordinators); a new scheme hits proficiency, not chemistry), **buy-in** from players' #5 relationships with the
  head coach and you, weighted by voice, moved by the raw record and results against expectations, coach fit (style
  from the Taskmaster / Player's coach traits) and the head coach's **Influence** (the room's culture) (scheme
  discipline (−8 to +2), motor's effort on the day (×0.80 to ×1.10); toughness and the separate freelancing odds dropped 2026-12-07, person-bible.md: freelancing is scheme discipline's). **Voices:** Team leaders · Locker room voices · Core players · Low sway, from earned
  standing (stars far above starters, tenure, achievements) × leadership. **The Room** (Electric … Toxic): extremes
  only from sustained build-up, never one event. Equal points budgets per measure, tested in the sim; a voices ladder
  test.
- **Hierarchy and groups (05 S4, S4b, F1–F4):** tiers Team leaders (1–3) · Highly influential · Influential · Others;
  3–5 social groups (position, age, college, tenure, personality); a leader's morale pulls his group. **Chemistry**
  grows with time together, drops with heavy turnover; same-group players get a small boost; optional camp
  team-bonding event. **Pairings** (05 #6): QB–WR duos and O-line continuity give small boosts. **Buy-in** = how much the players back you (leaders weigh most). Captains.
- **Coach influence (05 L5):** one rating: enforces conduct, cuts loafing and penalties, softens bad news, scales
  reactions; head coach counts most.
- **Talks and meetings (#88, 2026-11-23; proposals/88-talks-and-meetings.md):** one-on-ones only when something
  changed (delegable), words wear thin through credibility, team meetings you call (Rally · Demand more · Calm things
  down · Explain a decision · Praise; can backfire), leaders first, public words count. "Exit interview" is now the
  **End-of-season interview**. Approaches shown as **sentences** written for the situation, tagged with the
  approach and its likelihood word; replies as lines. **Approved 2026-11-23.**
- **Meetings (05 L6; 09 6g):** camp opening, post-game talking points, end-of-season interviews; appear only when something
  changed, except **camp opening and end-of-season interviews, which happen every year** (Rob 2026-11-18).
- **Storyteller / Events (05 L7–L7c; 09 7a):** builds events from real state (players near their **boiling point**,
  contract years, poachable coordinators, rivals); 8–12 marquee people; pacing 1–5 (default 3); categories contracts,
  locker room, media, on-field (v1), staff, off-field, league (later). Supplemental draft entrants come from story
  events (03 R6). Event settings lock at save start like every setting; changing them means Commissioner mode
  (§15).
- **Discipline (05 L8, S5):** code of conduct; league suspensions (conduct, substances), rare minor arrests (can be
  off); flagrant-foul fines.
- **Media and approval (05 S6, S7):** press conferences at big moments only (tone answers move media, moods, opponent
  motivation). Approval groups owner, staff, players, fans, media: 5-step label + trend arrow, **never a number**.
- **Team identity (05 S8):** never declared; earned from what you do (Built through the draft, Big spenders, QB
  factory, Cutthroat…), with strength; affects free agents, fans and media.
- v1: stage 6 (sim hooks from stage 3).

## 13. Building the roster
- **Roster (03 #1–3, R1):** 53, game day 48 (47 unless 8 OL) + emergency third QB. Practice squad 16 (10 restricted ≤ 2
  accrued seasons + 6 unrestricted), **4 protected at a time** from poaching (#12: the pro weekly rule; each protection indefinite, X weeks or one week; asked with the Wednesday injury report), 3 call-ups per player a season, +1 international
  slot. Depth chart with sub packages, auto-filled. IR, cuts, waivers (pro rules).
- **Every roster move yours (M3, roadmap 2026-12-12):** your staff make no roster move for your club unless you hand
  them the area: contracts (tags, extensions, front-loads, dead-weight cuts, options), the public player tags,
  waivers, the practice squad (signings and protections), undrafted signings (your bids go into the scramble), the
  cut-down's reserve lists, and in-season roster cover (filling the 53 and short groups). Legality still holds: past
  53 at the cut-down deadline, or an option still open at its deadline, your staff act and the log says so. Screens:
  Transactions (Cap, Waivers, Practice squad, Undrafted, three-team trades and "What would make this work?" on
  Trades), Scouting (Board, Combine, College, Pro, Shortlists). Free agency works the same way (Rob 2026-12-12).
- **Roster management (#12, approved 2026-11-21; proposals/12-saved-depth-charts.md):** every depth chart entry is
  Auto (staff), **Set** (yours; delegated staff may overwrite) or **Locked** (yours; never changed). An unavailable
  player stays in his spot greyed with an icon and the numbers below move up; he slots back when available; only a
  player leaving or an extreme case forces a review. Saved charts with scopes and triggers (incl. up 21+ in the 4th
  quarter); a trigger that would bench a promised starter waits for you; Auto starters change only when beaten by 2+
  points; snap limit tags; "Head coach sets chart". **Practice-squad protections: the pro rule** (up to 4 at a time,
  weekly; each indefinite, for X weeks or this week only; asked with the Wednesday injury report, only when something
  needs deciding). Cut-down screen with position filters and counts against the
  staff's minimums; call-ups at the Saturday day-before stop; waivers daily, stopping when a scout flags a player (skip for X days, forever, or delegate); IR with 8 return designations; waivers to the to-do only when scouts
  flag someone; roster-limit strip; roster page tabs All, Active, Practice squad, Reserve, Waivers.
- **Trade tags and promises (03 R2 split by #40, Rob 2026-11-21):** **trade tags** (Untouchable · Not for sale ·
  Listening · For sale) are **public messages to other GMs only**, with no credibility cost if you trade him: For sale
  and Listening draw more offers; Not for sale and Untouchable make offers reach about 1.25× and 1.6× his value first
  (placeholders). The rest of the old list (Franchise player, Cornerstone, Day 1 starter, Future starter, Developing,
  Bridge, Veteran leader) become **promises**: internal, between you and the player; breaking one costs that
  relationship and, if he is influential, trust across the room. Promise types are reworked in #7.
- **Trades, contracts and signings (#40, approved 2026-11-21; proposals/40-trades-contracts-fa.md):** one engine for
  AI teams, your delegated GM and your staff; every AI gate reads the team's own view. A **4-season cap planner** per
  team prices every move (extend, tag, trade, restructure, cut, June-1 cut, front-load, do nothing) as #9 value change
  minus cap cost weighted by future tightness (pressure weight 1 + 5 × shortfall ÷ cap); money up to a projected
  cash-floor shortfall is nearly free; the GM's cap-management rating blurs years 2–4. **Extension** (replaces and
  adds years, shown as new money), **Rework** (no new years) and **Restructure**, each with an ⓘ; renegotiation by the
  real rule (first any time, a later raise 12 months after the last); rookie deals locked until after the 3rd
  season's last regular-season game. **Pay cuts** (Rob 2026-12-01) are a Rework (no new years); in a Rework or
  Extension that pays less, he won't take less than what he expects to keep (guarantees + unguaranteed pay × his
  chance of not being cut), and being asked stings by ego and money focus. **Expiring-contracts hard stop** the day before the negotiating window (reminders
  every two weeks from the trade deadline, then weekly). Tags and tenders by price; the 5th-year option by the team's
  view. Free agency: opening day in hours, verbal agreements that can fall through (rival gap, personality, agent),
  a fogged "considering" list, visits players can decline. Trades: **Make a trade** from any screen, a finder on your
  staff's fogged values (8 partners × 3 packages), the trade block, incoming offers as to-do items (2 days; hours on
  deadline day). Comp-pick projections; undrafted scramble with a bonus budget and players choosing by one list of
  signing reasons (with coaching quality); holdout fines and forfeiture, rare in-season holdouts; the no-trade clause
  as a real term; permission to seek a trade. Delegated-GM limits (guarantees over a set amount, trading a 1st) come
  as approve / decline to-do items you can turn off; the owner's restrictions are #15. Screens: Contracts (All
  contracts with % of cap and a group summary · Cap table with Scenarios · Expiring and extensions · Tags and tenders ·
  Options), the player Contract tab, Negotiation, Trades, Free agency, the undrafted scramble, the transaction log.
- **Agents (#42, approved 2026-11-21; proposals/42-agents-as-people.md):** about 120 agents as full people (5 big
  agencies hold most stars), with #27's job ratings **Negotiation** (incl. how accurately he prices his client) and
  **Relationships**; his **shared traits drive his behaviour** (financial ambition → opening ask and tough style;
  resilience → patience and grudges; ego; competitiveness → bidding wars; professionalism → honesty; media → leaks
  and public demands; loyalty → favours and steering; work ethic; coachability → flexible structures; consistency,
  clutch, learning). Hardliner = a trait combination. Relationships are per person (your GM, you), words Hostile to
  Close, up and down with reasons, fading, his clients' view counted. The opening ask adds the relationship
  (Close −4 %, Hostile +6 %) and the player's feeling for your team (hometown discount or premium). Agents shop
  clients to teams with needs, tell honest or inflated "considering" lists, steer a little, leak offers as rumours,
  raise holdout and trade-request odds. **Shopping** to-do: players offered to you, a quiet daily list highlighted
  when scouts like one. Agent page and Agents list.
- **Draft (03 #19–20, R6, R9, R10, B7):** 7 rounds, live draft room with pick trades; **conditional picks** (any
  condition, checked at season end); **comp picks** from net free-agent losses (rounds 3–7, max 4 a team, tradable);
  staff-hire picks; **supplemental draft** for prospects knocked out of the main draft by story events (about 0–2 a
  year; bid a round, forfeit it next year), **in** (Rob 2026-11-18); UDFA scramble after the last pick.
- **Contracts and cap (03 #22, B1–B10, R11–R13):** two cap models (full pro-style / simple). Cap ~$325M in 2027
  (placeholder), rising with revenue; floor 90 % cash per team over blocks (no league-wide rule, #17); full rollover; top-51
  offseason rule. Minimum salaries by credited seasons; signing bonus prorated over max 5 years; rookie deals slotted
  (4 years, 5th-year option for first-rounders); franchise and transition tags; RFA tenders; incentives (LTBE / NLTBE);
  holdouts or hold-ins by personality. Full figures in 03 B1–B8.
- **Contract structure (#45, approved 2026-11-21; proposals/45-contract-structure.md; with #59 and #64):** offers carry
  the whole contract; the quick offer builds it from a shape (Cap-friendly now, Even, Team-friendly later, Max
  guarantees) plus void years and length; Advanced edits every part year by year. **A player values each part**
  (bonus 1.00, full guarantee 0.95, injury guarantee ~0.80, non-guaranteed salary 1 − his own cut-risk estimate,
  incentives and escalators by his own odds) with weights from his traits, and accepts and chooses by value, not APY.
  **He prices his future** by his self-belief (his fogged read of his potential, his agent's, ego and ambition up,
  security need down): prove-it deals, higher prices or escalators. **Contract bets:** each side prices on its own
  belief; incentive odds = the chance each side's projection clears the threshold. Incentive types and negotiated
  escalators; team and player options, option bonuses, void years, no-trade, rookie offsets. **Role terms** (Star,
  Starter, Rotation, Backup, Bottom of roster): below his expected role his ask rises steeply, a dealbreaker for
  role-and-ego personalities, buyable for money-first ones; tracked with #7's nuance; void on a trade or claim. AI
  structure from #40's planner, #44's philosophy, the GM's negotiation rating and the agent (#42). **Taxes:** five
  levels per city (None to Very high), a consideration for the player by his taxes preference. **Fit marks**
  (green ++ / + , grey ·, red − / −−) beside each preference that matters, in negotiation, free agency and the
  Contract tab. **Practice squad:** pay as a cap share with raises allowed, call-ups paid the 53-man weekly rate,
  poaching offers as real contracts; mid-season contracts count only the weeks left and show "this season: $X of $Y
  (N weeks left)". Minimums grow with the cap. **Asks anchored on comparables (#45 A11, Rob 2026-11-22, from
  #73):** each position's contracts ranked by money a year and guarantees (older deals by cap share); his standing is
  where he believes he ranks; the best (top ~3) reset the market (+2–8 % on the biggest deal), the top 5–10 want
  slightly more than the other top 5–10 (+0–3 % on their average), top 25 more than similarly ranked peers; depth
  players no anchor and little guarantee demand. Guarantees rise with standing; well below his standing's guarantee is
  a lowball. Ego and ambition set how hard he pushes; the team prices from the same table with its own read of his
  rank; peers' signings move the anchors (leapfrogging, waiting for the market setter); the cap planner stops a
  runaway. Guaranteed share varies by position value (QB most). The comparables drawer shows his agent's deals.
- **No tampering (Rob 2026-11-22, #60 dropped):** nobody talks to another team's players before the rules allow;
  02 E3's feelers and 03 #32's in-season sounding out are out. **Pre-window interest word:** in the weeks before the
  negotiating window, each player heading for free agency shows an interest word for your team (#24 ladder, e.g.
  "Open to you" → "Unlikely"), from your staff and agents (#42; clearer when you're Close with his agent). No action,
  no risk. Permission to interview other teams' staff stays (#16).
- **In-season free agents and tryouts (#81, approved 2026-11-22; proposals/81-in-season-free-agents.md):** the pool
  changes weekly (rust builds, the ask falls toward the minimum, older veterans may retire); mid-season, playing time
  now weighs most in his choice. **Tryouts:** up to 4 free agents a week, **no cost**, picked at the **Monday recap**
  (staff pick from the emergency list unless you do); a tryout sets him to **50 % scouted** (to tune) and tryouts can
  never take him above it (scouting or signing go further); shape and measurables exact on the day; AI teams by need,
  shown in the news. **Emergency list = a third default shortlist** (about 2 free agents per position group), shown
  with "sign now" in the injury report beside call-ups; AI teams use the same idea instead of a perfectly known pick.
  **Every shortlist has a "Managed by" toggle, Me or Staff:** Staff lists are kept by your staff (pin a player to keep
  him); taking one over = flipping it to Me (contents kept); emergency starts on Staff, everything else on Me.
  **Futures deals** at season's end by value and need (one to-do, or delegate), replacing the fixed count.
- **Multi-team trades (#61, approved 2026-11-22; proposals/61-multi-team-trades.md):** up to **three teams**, each
  sending and receiving at least one asset; the AI looks for a third team **only when a two-team deal is close but
  blocked** (salary the buyer can't fit, or the seller wants an asset the buyer lacks), checking a few teams with room
  and need; all three must come out ahead in their own view. "Add a third team" (a third column in Make a trade, a
  verdict per team) and "Find a third team" on a blocked offer (up to 3 suggestions); AI three-team offers arrive as
  one to-do item; the delegated GM may make them within limits. Rare: 0–3 a season league-wide.
- **Team direction (#80, approved 2026-11-22; proposals/80-team-direction.md):** five directions, each only a
  horizon weight (this season / next / 2 out / 3 out, placeholders): **Win now** 60/25/10/5, **Contending**
  45/30/15/10, **Retool** 25/30/30/25, **Rebuild** 15/25/30/30, **Blow it up** 5/15/35/45. **No extra rules:** the
  behaviour falls out of #9's value under the weights (Rebuild keeps young players who'll be good later; Win now
  trades picks and young players cheaply; Blow it up sells prime starters and takes bad contracts for picks), checked
  by soak. The weights replace the GM's win-now lean in #9's value and #40's cap planner and move trades (buyers and
  sellers), free agency, the draft and depth-chart starts (Rebuild and Blow it up start a young player within 2).
  **You set yours any time** (staff suggest one with a reason; flipping back and forth more than once a season is
  noticed as "no plan"); the delegated GM follows it. Reactions: veterans' mood (worst on Blow it up), owner and fan
  patience for a declared rebuild (Rebuild 2 seasons, Blow it up 3; declared at Low standing it counts half, at Very low a quarter, #125; Blow it up costs the most fan confidence at
  first), Win now judged hardest for missing the playoffs. **AI teams** pick theirs at the season review and the
  deadline, shown as the media's read (fogged); **0–3 a season on each extreme**. Public on team pages, power
  rankings and the trade finder.
- **Poaching and roster games (#58, approved 2026-11-22; proposals/58-poaching-roster-games.md):** teams poach a
  practice-squad player for a need and a value gap over their weakest player at his position (odds by #44's
  philosophy), replacing the flat weekly chance; the offer is a real 53-man contract (#45). The original team has until
  the next day to **promote him** (usually keeps him) or **raise his pay** (sometimes); **the player chooses** by
  value, opportunity and loyalty. You get a to-do (promote / raise / let go, staff's pick and costs) or delegate, and
  can poach from any practice squad. **Stashing** through the cut-down risks a waiver claim and, if he clears, another
  team's practice-squad offer; the cut-down screen shows both chances and who might take him. **Waiver claims** by
  value over the weakest at the position after the contract's cost and need; teams that know him better (#36) claim
  better; **blocking claims** against a rival are rare (cheap player, competitive GM), and the blocker **guesses** the rival's
  want from its visible needs and its own scouting, never reads it (Rob 2026-12-02), so some blocks are wasted. Your staff estimate others'
  interest; you never see it directly.
- **Plan mode (#54, approved 2026-11-22; proposals/54-scenarios.md):** a switch in the top bar on every screen; while
  on, every move (cut, sign, trade, claim, draft, extend, rework, restructure, tag, let walk) is **pencilled** through
  its normal screen, not made, and the roster, depth chart, Plan view and cap screen show the planned world (pencilled
  players faded or struck through; a "nothing here is real" banner). A **strip** shows now → planned: cap room this
  season and next and dead money, the roster count with positions below the depth chart's need, and the **comp-pick
  forecast** (picks with the player each is for; signings that cancel one); selecting a target previews the strip.
  The **Plan list** (side panel) has one line per player: move toggle, terms (staff estimate, editable), cap effect,
  odds word, **Me / Delegate**, remove; impossible lines flagged. **Make it real** queues Me lines as to-do deals with
  terms filled in and hands Delegate lines to your GM within your limits (Delegate all); later-dated moves wait for
  their date. One plan, plus up to 2 saved alternatives.
- **Contract grades and hindsight (#72, approved 2026-11-22; proposals/72-contract-grades.md):** every contract and
  trade is graded at signing, A+ to F with a one-line reason, by **your staff** (their fogged view; a proud GM grades
  his own up), **the media** (public value; big names, recency) and **fans** (by type), each as his value against the
  cost and similar recent deals, context counting a little. **Hindsight is measured:** each season's production at
  that year's market price minus its cap cost gives a **season grade**; a **whole-deal grade** updates each season and
  locks as the final grade when the deal ends (dead money included); injuries count with a note. Signing grades never
  change. Your staff grade your offer before you send it. Best and worst lists, contract records, and a **Deals tab**
  on the GM page (every deal, three signing grades, season grades, whole-deal grade, summary). Grades feed GM
  reputation and the job market (#16), GM drift (#44), news, fan confidence and an underpaid player's mood, each
  through its own rules.
- **Negotiation (03 #24–29; 02 E1–E5):** transparent; offer value dominates; agents and mood adjust; your business
  staff's ratings matter; tracked promises and credibility; anchoring; performance drives asks; a fogged "risk of leaving" estimate
  (03 #28). Early talks with your
  own anytime; a legal pitch window before free agency.
- **Free agency (03 R5):** runs in days; players review offers daily against their preferences; verbal agreements can
  fall through; fogged "teams he's considering".
- **AI valuation (#9, approved 2026-11-20; proposals/09-ai-valuation.md):** every AI (and your delegated GM and trade
  finder) values players from **its own scouted view**, never the truth: contribution over a 4-season horizon weighted
  by the GM's win-now lean (± 2 owner), with **this season worth** games left × (0.3 + 0.7 × its playoff odds), read at
  a **risk quantile** by aggressive ↔ cautious (the only uncertainty discount), as value over replacement. Trades use
  the **roster after the trade** (no buying a star with quantity; star floor: the two best assets ≥ 50 %); only piles
  of extra Day 3 picks are discounted; picks priced from the original team's strength after the trade; conditional
  picks at the AI's own chance (shown as likelihood words). Losing a starter is priced, not forbidden (in-season loss
  × season worth; young stars keep their price); only a body-count rule counting who it can get now. FA: market
  pre-pass, a **visible ask** that falls each day it isn't met (2 % / 1 % with bids below it) and rises with rival
  bidders, a yearly FA budget by spends ↔ thrifty (~20 / 50 / 85 % of cap room). Talks: the agent opens with inflated
  terms pre-filled in the offer; rounds by agent style and gap; resends count as lowballs; cooling-off; state lasts
  the league year. GM negotiation rating: fewer wasted rounds and ~3–5 % better prices. Philosophy belongs to the GM
  person; difficulty changes AI GM and scout ratings only.
- **Trades (03 #35–38):** players and picks (3 drafts out); AI value = talent × need × fit × age / contract × plan, plus
  tags; AI makes offers; "What would make this work?"; live deadline day.
- **AI GMs (03 #39, B9):** same rules and tools; people with personality on **eight dimensions** (#9, Rob 2026-11-20):
  seven 1–20 scales (win now ↔ rebuild, analytics ↔ old school, loyal ↔ ruthless, aggressive ↔ cautious, draft ↔
  trades picks, spends ↔ thrifty, trades down ↔ up on draft weekend) plus positional values (a small per-position
  shift). Shown as two-ended words plus a label (#24); the philosophy moves with the GM. Fuller design: #44, #52.
  **#44 (approved 2026-11-21; proposals/44-gm-philosophy.md):** every scale and positional slider is **seeded from
  the man** (traits, background #68, mentor) plus noise; the sliders hang together and **move money** (about ±8 % at
  the ends), with theme words ("Builds in the trenches") read from them. **Draft method runs through #9's value** on
  the roster after the pick: win now (horizon), analytics (production weight, small-school trust), character tolerance
  from professionalism and ego (risk quantile), the sliders. **Scheme leans** (a slider per family) feed coach hiring
  and scheme-fit weight; a new head coach brings his schemes. **One or two labels** from his strongest leanings
  (Balanced about 20 %; names placeholder until #70). Your GM follows his philosophy inside your policies when you
  delegate; you see his numbers, can't edit them. **Drift:** at most ±1 a scale a season, by results against
  expectations, his own bets, the owner, analytics and the head coach, age; scaled by coachability, resisted by ego.
- **Behavioural reputation (03 R4):** tracked patterns (letting stars walk, cutting injured players, honouring
  promises…; tampering is out of the game, #60) → agents' demands, free-agent interest, AI caution, media; shown as front-office tags.
- v1: roster rules stages 4–6; draft stage 5–6; contracts stage 5 simple → 6 full; free agency and trades stage 6.

## 14. Owner, money and fans
- **The business screens (M5, roadmap 2026-12-12):** Business: Owner (standing, expectation, goals with progress,
  the areas by label and trend, what moved his view, your asks and his answers), Finances (the budget's areas with
  moves and asks, facilities, season tickets, what the money did) and Fans (fan lines, talk radio). A deal over his
  comfort line needs his OK, which you can now ask for. A staff hire is checked against the Staff budget (it was
  unchecked for you before). Reporters are not built (#55 has no bible rule yet).
- **Owner (06 U3, U4, O1, O2; current design #15, refreshed 2026-11-30):** personality on 5 scales (patience,
  spending, time horizon, involvement, motive), stored 1–20, shown as words on #24's two-ended ladder. Goals tiered
  primary / secondary / stretch each season (scaled), culture goals, a multi-year vision; **standing in five areas**
  (Winning, Development, Culture, Goals, Money; overall the weighted mean, Winning about 0.55), each a 5-step label +
  arrow; a yearly expectation; one goal swap a season at camp. End-of-season review (report card by area, verdict,
  next goals; no pitch, #79 dropped: the swap and #49's asks cover it). Max 2 one-off conversations a season. A
  meeting at **low** overall or any area **very low**. Firing: any year, always after a warning (#16).
- **Your career (02 #25):** reputation; a warning before firing; being fired continues the save; rival approaches;
  interest elsewhere hurts your standing. How the job market works after a firing is not designed yet.
- **Budget (#49, refreshed 2026-11-30):** the owner's letter each year: a total (revenue less his share, × goodwill
  from standing) over **three areas** (Players, Staff, Facilities), each with a floor and ceiling; money moves freely
  between areas within them; every signing, hire and project checks its area; ask the owner above a ceiling; unspent
  money partly returns to him. Running costs (travel, equipment, scouting trips, marketing campaigns) are the
  owner's. The 90 % cash floor applies whatever the owner (#17).
- **Revenue (06 O5):** tickets (demand model incl. atmosphere), suites, concessions, merchandise (stars sell), shared
  TV deal, playoffs. Every lever has a real trade-off. **Sponsors:** one choice a season (#49 B7): the marketing
  director brings three one-year offers; no naming rights.
- **Fans (06 O7):** 7 types (Hardcore, Core, Family, Fair-weather, Corporate, Casual, International); mix from market
  and history, shifted by your choices; fan confidence; home atmosphere from hardcore and core fans → home-field edge.
- **Facilities (#78, refreshed 2026-11-30):** four groups (Stadium, Training facilities, Player amenities, Player
  services) of sub-facilities, each with its own level shown as a word and a league rank; upgraded one step at a
  time (each dearer, build time by size, works at its old level while built), paid from the Facilities area;
  renovation resets ageing (a step lost every 5 years without it); upkeep yearly. Field surface a league standard,
  roofs fixed.
- **Taxes (06 O9):** each city none / low / medium / high; a player and coach preference.
- **Business layer (06 U7; 09 7a):** **Off / Delegate / Full, switchable any time.** The Business section always shows; when
  Off, the parts that are off are greyed out (owner and facilities stay usable) (Rob 2026-11-18).
- **Business staff (06 U1, U2):** President of business operations / CFO, marketing and sales director, PR director;
  the 5 business ratings; one strength and one drawback each.
- v1: stage 6; team sale, stadium projects, relocation later.

## 15. Running the front office (interface systems)
- **To-do (08 I1, X3; 09):** one-line items (Decision / FYI / Story), each with a recommendation, More info and
  Delegate; act in the list or go to it; every screen's context column shows that area's to-do (hidden when empty);
  same-kind items roll up; a missed deadline is decided by the owning staff member. **The catalog of which items appear** (trigger, type, deadline, owner,
  delegable) belongs to the Calendar and Weekly Flow Bible (Rob 2026-12-09, #197); today the items are spread through
  this doc.
- **Suggestions (09 6g):** the one staff-advice feature (who, why, Accept); quality follows his ratings.
- **Delegation (08 I2; 09 6g):** one Delegate button: owner, mode (Do it / Propose, I approve / Me), policies,
  duration. Default owners in 08 I2. **You have the final say on everything for your own team unless you delegate
  it** (Rob 2026-11-26, dropping #66); the depth chart starts with you. **Delegation never does anything stupid**: ratings set how well, never whether it
  is sensible.
- **The staff pop-up (Rob 2026-12-12; to review in the Calendar and Weekly Flow Bible's Rules):** before a staff
  member does anything on your behalf in an area you haven't delegated, a pop-up says exactly what he would do and
  offers a one-time staff fix, full delegation of the area, or leaving it to you. Nothing moves without you knowing,
  legality deadlines included (cut-down, options, a staff seat at camp). "Leave it to me" is a hard wall where the game can't go on (too few at a
  position, over 53): Continue holds until it's fixed, the one-time fix is taken, or the area is delegated.
- **Why? and numbers (09 6e, 6g):** every explained number opens a Why? panel (definition, number and confidence,
  source, contributions, changes, history, suggestion). **Numbers for skill and quality scales; words for states,
  personality and categories.** Your own staff show numbers; other clubs' staff, free-agent coaches and candidates show words (Rob 2026-11-18).
- **What Why? may show (#30, approved 2026-11-19; proposals/30-why-scope.md):** Why? explains what your staff know and
  how they know it, **never the engine's arithmetic**. Contributions are **named factors with + / ++ or − / −−**
  (two levels only; ++ = a main reason as your staff judge it), ordered biggest first by your staff's estimate, which
  can be wrong. **Exceptions with full arithmetic:** your own staff's effective ratings and public cap and contract
  rules. **Never shown:** formulas or weights, the size of a factor, hidden ratings and traits (scout notes only),
  rating potentials, profiles and curves before hindsight, true values behind the fog, random rolls, event
  thresholds, other teams' internal values, the number behind a word. Per kind: a rating shows temporary modifiers
  and its net change (growth sources by sign only on the Development and Health pages, no shares); overall lists
  the role's key ratings in order of importance, no weights; contract asks show factors by sign and comparable
  contracts, never dollars per factor (agents may state their own demands in numbers; agent design work); owner
  standing by area plus this season's expectation in words (#15); facts get a definition, plus a worked example
  with your own figures for complex ones (bonus vs cap); game-day advice shows public win probabilities and your
  staff's estimated chance (#14). **Opened by click, never hover; key words and numbers on cards, headers and
  summaries carry a Why? link style (dotted underline), distinct from links to a page; table cells stay plain but
  open on click.**
- **Sim controls (09 Seg 1):** Continue (stops on urgent decisions; setting), next-stop box, sim to a date or
  Fast-forward, Stop. **Hard stops** at the draft, FA opening, trade deadline day, UDFA scramble, cut-down, Black
  Monday, playoffs. **Default week stops: Monday recap and game day; Wednesday and the Saturday day-before stop (designations, doctor's recommendations, call-ups) only when something needs you; waivers daily, stopping when a scout flags a player (Rob 2026-11-21).** These replace 01 B10 / 08 8.11's "sim to next
  decision, week, phase".
- **Live events (09 Layout):** Continue moves one step: half a day (FA window) · 1 hour (FA opening day, deadline day) ·
  1 day (daily rounds, carousel, combine) · 1 round (UDFA) · 1 pick (draft).
- **Shortlists, alerts, compare (09):** unlimited shortlists; notes follow the player; player alerts and "remind me in
  X days"; compare 2 at most.
- **Settings and saves (09 7a–7c):** every setting locks at save start (except the business layer, switchable any
  time). **The only way to change a locked setting is Commissioner mode**: a confirm prompt, then the save is a
  Commissioner save with a permanent badge, no different from starting in Commissioner mode (Rob 2026-11-18). **No rewind, no ironman; autosave after every major event**; one save per franchise;
  versioned saves that never break. Presets Hands-on / Balanced / President for delegation.
- **Built in M7 (2026-12-13; not rulings, the bibles still settle them):** new-league setup (you, league, rules,
  your experience, delegation, summary) whose choices lock in the save: seed, league preset (Classic 16 games and 4
  preseason; Modern 17 and 3; the 32-team format only), rules preset, difficulty (one level, **Standard**, today's
  game unchanged: data/difficulty/levels.json) and first-season guidance. Settings has League (read-only, locked),
  Game (guidance on or off, shown again) and App (UI scale, Continue mode, units, kept in Documents/Football/settings.json).
  First-season hints come once each at the first game day, free agency, the draft, cut-down and other first stops,
  behind any staff pop-up and never a wall. The Handbook's six sections are generated from the save (the rulebook
  from the active rules and the committee's changes); Why? (overall, morale, cap space) shows your staff's read only.
  Saves can be renamed and deleted (after an are-you-sure). Team logos are drawn from data/league/logos.json in the
  team's colors. Crash reports (a minidump and the log) stay in Documents/Football/Crashes and the next start says so;
  nothing is sent.
- **Built in M8 (2026-12-13; not rulings, the bibles still settle them):** development labels (Team: Development, the
  player's Growth and Development tabs, the training drivers) read your staff's potential less their overall read,
  never the true gap. Transactions > Free agency says who bids for you and hands free agency to your staff or takes
  it back; the negotiating window and the new league year's first day (after a window) raise a staff pop-up (their
  bids that day, all from then on, or only your offers). A trade request or demand from one of yours is an FYI
  to-do (closed if he takes it back). Picking a new starter over a man promised a start warns you first, and the
  move's note says so after. Business > Owner sets your direction (your staff's suggestion beside it); Business >
  Finances sets the business priority and, yourself, the concession and merchandise prices (inside business.json's
  ranges) and single-game tickets (a shift inside the in-season band); what you set stays yours at the new league
  year, and "Staff set it" hands each back. The roadmap's booth check runs as a test: a whole managed game called
  by the booth agrees with its box score (final score, leaders, every touchdown called, every spotted yardage). Home's starters list each man once, as the game picks them (a fix:
  a man starting at one spot no longer shows as the backup in another). Facilities' ageing clocks start on the
  league's first day, staggered (a fix: they were stamped decades back, so every part lost a step every league year).
  Business > Finances lists each facility part and the season tickets in plain lines.
- **Speed (08 X7; 09):** a league season in about a minute; ~5 minutes of management a week when simming.
- **Front Office Handbook (09 6f):** key dates, the rulebook generated from the active rules, concepts, ratings, a
  **Contract helper** (common contract methods and cap moves with worked examples, linked by ⓘ from every contract
  part; #45, Rob 2026-11-21) and systems explained (factors and direction, not formulas). The player page also shows a peak-and-decline projection
  (09 6a).
- **Layout:** see 09 "The layout".
- v1: stages 4–6; editors, Commissioner, import/export stage 7; scenario mode later.

## 16. History, records and news
- **News (08 8.6; 05 #20–21):** news feed, breaking-news decision cards, weekly recap, weekly awards, power rankings
  (a view of Standings, 09). Player social posts (#56), the fans' lines and talk radio (#121) and community work
  (#122): built 2026-12-11 (`posts.h`, `fan_voice.h`).
- **Records (08 8.7, 8.8; 02 #27):** stats, records, history and a transaction log; the league almanac with everything
  cross-linked; career stats, awards and the Hall of Fame. The set history (§1) seeds all of it.
  **Built 2026-12-13 (M6, `almanac.h`, `pages_history.cpp`):** League > History, records and almanac as one page with
  tabs: Season by season (champion, the final, the final table, All-League, Executive of the Year, the hall's class,
  the #124 review), Record book (single game, season, career; players from the sim's box-score counts, clubs from the
  results; a finished season's best single games kept in the save on its review day, since game logs last two
  seasons), Hall of Fame (classes, each vote's finalists and shares, the next ballot's cases), Clubs (09 6c's History
  tab: seasons, titles and playoff runs, head coaches and GMs, members, club records, draft picks and how they went)
  and Set history (the clubs' founding, the seeded hall classes and eras). No ratings anywhere (history is public).
  The honours (Pro Bowl, All-League) and the hall's peak read the sim's WAR in any season it played (the placeholder
  production line only for seasons without it). Not built: the shipped set history's champions, records and
  legends per slot (§1 ⚠ C9), season awards beyond All-League and Executive of the Year, retired numbers and rings of
  honour.
- **League moves and news (#10, approved 2026-11-20; proposals/10-league-moves-news.md):** one AI decision loop for
  every AI team and your delegated GM: a weekly roster audit builds one needs list (its own view); every open channel
  competes on #9 value minus cost; no volume cap; #10 decides whether, when and why, #40's engine how. Every move
  records its real reason, decider and philosophy lean as a public line (Transaction log Why column, headlines,
  tickers, trade card, team and player pages). News is a view of what happened, judged on public profile (public
  letters) and relevance to you, never true ratings: headlines 6–10 a week, a feed, the log, small moves rolled up.
  Injuries as each team published them (true statuses; no bending, Rob 2026-11-24). Rumours
  from any real activity, with a likelihood word. Media power rankings from results, the public roster view, form and
  a fading preseason expectation.
- **Succession planner (#11, approved 2026-11-21; proposals/11-succession-planner.md):** a Plan view on the Depth
  chart screen. The field in your scheme's shape (Offence / Defence / Special teams toggle; package spots used about a
  third of snaps or more), a season selector for this season and the next three, five lines under every spot (auto-filled
  with your players under control, any line can hold a pick, prospect, trade target, free agent or re-sign; players
  can be sent from other screens). In later seasons players out of contract disappear and the backups move up. Flags:
  Hole (below the 10th-percentile starter, tunable), Weak starter (bottom quarter), Contract cliff, Decline, Thin,
  Decision dates; only dated decisions reach the to-do list. Your staff's fogged projections from the shared engine
  (#9, #10); risk words, never a cliff age; private pencil marks ("Make it a promise" to tell the player, #40's tag split); other teams' rosters
  projected, never their plans; AI teams use the same engine as their needs list.
- **Later:** honours (retired numbers, ring of honour, Hall of Fame vote stories, contract history; 08 8.9), sons of
  former players (02 #28), franchise legacy traits.
- v1: stages 4–6; honours stage 7.

---

## Design backlog (Rob, 2026-11-18)
Systems still to design, from the FM26 and genre reviews (docs/research/fm26-systems-review.md,
genre-systems-review.md) and Rob's picks. **Groups and implementation order: proposals/00-implementation-order.md**;
each item's proposal is proposals/NN-*.md. When one is approved it moves into the sections above and leaves this list.

**Players**
1. ~~**Progression rework**~~ — **done:** progression.md (approved 2026-11-18).
2. ~~**Draft class and prospect rework**~~ — **done:** approved 2026-11-19 (proposals/02-draft-classes.md): stacked
   rolls, no named types or curves, development dials with outlier tails, measured class strength, scout lines.
3. ~~**Scheme knowledge for players**~~ — **done:** approved 2026-11-19 (§4; proposals/03-scheme-knowledge.md).
   Q6 (Scheme guru) waits on #35.
4. **Tendencies that coaching can shift.** _**Deferred (Rob 2026-11-19):** skipped for now, to return later with a full
   evaluation of tendencies: more tendencies for players, and tendencies introduced for coaches (one person model,
   #27). Proposal kept as a starting point: proposals/04-coachable-tendencies.md._ **Players' side done by #74
   (2026-11-22); coaches' tendencies by #95 (2026-11-26).** **Un-parked 2026-12-03 (Rob): new proposal
   proposals/04-tendencies-review.md, approved 2026-12-03**: no new tendencies (sliding is aggression; existing
   ratings and traits cover the rest); coach tendencies drift continuously at #137's judgement sizes; opponents' reads
   of your players' tendencies lag (past tape); AI and delegated tendency work only for clear mismatches; mentors pull
   a little toward their own tendencies inside #137's coaching limit.

**Locker room** (design 5 and 6 together)
5. **Player-to-player relationships and memory:** named likes and grudges, "won't sign while X is here", permanent
   memories brought up later, practice fights. (Keep "events change mood, never personality".) (#53's injury-report
   lies are dropped, Rob 2026-11-24.) **Also (Rob 2026-11-21, from #40):** a broken
   promise (#7) ruins that player's relationship with you, and a role offered in his contract (#45) that isn't kept
   aggravates him; both are remembered, and if he is influential his trust issues spread to teammates.
   **Approved 2026-11-23 (proposals/05-player-relationships.md, aligned with #87):** one relationship model for every
   person (#42's −100..+100, Hostile · Wary · Neutral · Good · Close), memories as lasting reasons on it; ties not
   mutual; **nothing is permanent**: the heaviest reasons clear on year-by-year schedules, about 6 years (cut while **seriously** hurt: 6+ weeks out, IR, season-ending or recent surgery; 2–5 weeks
   is −15 and fades; under 2 weeks is an ordinary cut; an **injury settlement** (his pay × the weeks out, agent accepts by
   odds, dead cap, no re-signing for the weeks + 6) turns a serious cut into −20 over 4 years; a promise broken after he met its condition, a title together; an ordinary
   broken promise −25 → −12 → −6 → −2 → 0);
   a Hostile teammate lowers a free agent's interest (odds, never a block); players remember **you at full weight**
   if you move teams; practice fights by odds with a cool-off; the four voice links (leaders take sides, "on the wrong
   side of X", leaders keep the peace, broken promises spread down the tiers); stays clear of the Nemesis patent.
6. **Locker room upside and escalation:** good events for happy players, break severity tiers and a cool-off, players
   **Approved 2026-11-23 (proposals/06-locker-room-escalation.md, refreshed):** happy players' one-off good events and
   goodwill while Happy; Minor / Major / Extreme breaks with venting and a cool-off in odds; causes and ultimatums
   (need a Team leader or two voices; skip voluntary work or a public statement, never a strike) — **more causes to
   scope**; the holdout ladder (public trade demand as stage 2; into the season as rare odds, #40); trade tags carry
   no cost (#40); events-off stops only optional events.
   uniting behind a demand, holdout → public trade demand, letting an agent seek a trade. **Also (Rob 2026-11-21, from
   #40):** how a broken promise (#7) or a role not kept (#45) escalates: the player's reaction by personality, and
   the spread through the room when he is influential (leaders and his friends first), down to team-wide trust issues.
7. **Promises with conditions:** measurable targets with tracked progress (e.g. "start if your grade is 70+ over 4
   games"). **Resting a promised starter (Rob 2026-11-21, from #12):** a start promise needs nuance, so resting him for a game
   near the season's end doesn't make him angry. To design here: promises judged over a window (starts or snap share
   across the season), not game by game; excused absences that never count as benching (injury, rest after a clinch,
   a snap limit after injury, the 4th quarter of a blowout); telling him first (a short talk, his personality and mood
   deciding how he takes it); and players with a big ego or a contract year who may still grumble.
   **Full rework of promise types (Rob 2026-11-21, from #40):** promises are **internal only**, between you and the
   player ("you'll start if your grade is 70+", "you'll start next year", "you'll start when X retires"). Breaking one
   ruins that relationship and, if he is influential, spreads trust issues across the team (#5, #6). Settle the list of
   promise types and their conditions. The old public tags split (#40): **trade tags** (Untouchable, Not for sale,
   Listening, For sale) are messages to other GMs only; everything else on 03 R2's list (Franchise player,
   Cornerstone, Day 1 starter, Future starter, Developing, Bridge, Veteran leader) is reviewed here as a promise or
   dropped. **Roles offered in contract talks** are #45's lever, not a promise.
   **Approved 2026-11-23 (proposals/07-conditional-promises.md, refreshed):** internal-only promises (Start, Role,
   Snap share, Start next season, Start when X leaves, Extension talks, Extension, No trade, Keep a teammate) with
   optional conditions on visible measures; start promises judged over a window (about 85 % of available games,
   excused absences, tell him first); close-enough tolerance (base about 5 %, moved by morale, personality and
   situation; a slope to a full break at about 25 % short); costs as reasons (broken −25 → 0 over 4 years, broken after
   he met it −40 → 0 over 6, kept +20 over 4); no caps, belief falls as you promise more; the old tags mapped to
   promises or dropped; made in talks, one-on-ones (#88) and #6's cards.
8. **Mentoring, full review** (replaces the "later, stage 6+" note), including position-room groups.
   **Approved 2026-11-23 (proposals/08-mentoring.md, refreshed):** position-room groups with dilution, no caps; mental
   growth up to ×1.1 led by the mentor's overall against the mentee's (0.3 when the mentee rates at or above him) and
   including leadership; personality drift both ways (half for a mentee rated above his mentor) plus **room drift** by
   voice (Team leaders 4×, voices 2×, Core 1×, Low sway 0, about 40 % of a mentor); effectiveness from leadership,
   professionalism, standing (×1.2 / 1.1 / 1.0 / 0.8, captain +0.1), years, career success; ego cuts it, the heir
   problem ×0.5; a double practice tick for the pair's chemistry; staff flag bad influences through the Character
   read; never raises standing; no scheme-learning boost.

**Roster and market** (design 9 and 10 together)
9. ~~**AI valuation rules:**~~ **Done (approved 2026-11-20; proposals/09-ai-valuation.md).** Value from the AI's own scouted view, never the displayed overall; no buying a star with
   quantity; pick value from the team's strength after the trade; conditional picks priced at their real chance;
   market-clearing free-agent asks; negotiation patience and walk-away.
10. ~~**League moves and news:**~~ **Done (approved 2026-11-20; proposals/10-league-moves-news.md).** what generates AI–AI trades, signings, cuts and league-wide injuries, and how the
    transaction log becomes news with the AI GM's real "why". The storyteller keeps stories and decision cards.
11. ~~**Succession planner:**~~ **Done (approved 2026-11-21; proposals/11-succession-planner.md).** a 3-season future depth chart with contract ends, cliff ages and rookie-deal dates.
12. ~~**Roster management**~~ **Done (approved 2026-11-21; proposals/12-saved-depth-charts.md).** (merged with #39, Rob 2026-11-20): saved depth charts and a rule that the AI keeps your
    manual changes (proposal 12), plus #39's scope: practice-squad protections, the cut-down to 53, elevations and
    call-ups, IR and return designations, waivers and claims, roster-limit warnings, and the roster page.

**Staff and front office**
13. **Staff loop:** staff mood with visible effects, clinics, raise or resign pressure, how coach salaries are set,
    coach inflow in long saves.
    **Approved 2026-11-24** (proposals/13-staff-loop.md, Refresh S1-S13 and Rob's answers): staff morale (player words) as
    a step in the effective-rating chain; morale vs his tie with you; player-coach tie sources now (coach fit, played for
    him, developed him, fairness, a liked coach fired, scheme fit); staff approval = staff ties (3/2/1) blended with
    morale; coach promises on #7; requests on the shared cards with Talk; odds not limits; contact with other clubs'
    coaches once the regular season ends (he joins when his team is done); offsets on; staff pay off the cap; promotion
    requests as an FYI; staff-hire picks after 3 continuous seasons.
14. **Analytics system** (merged with #52, Rob 2026-11-20; **approved 2026-11-25**, proposals/14-analytics-department.md):
    - **Staff:** one director of analytics. His quality is his fit × the film and analytics facility.
    - **Game-day advice:** from the director only. The odds are always exact, and you can turn it on or off.
    - **No standing order to the head coach:** in simmed games he makes his own calls.
    - **Public numbers:** win probability and EPA for everyone.
    - **The data hub:** Stats and Advanced areas with percentile bars, plus tidbits in the weekly opponent and practice
      reports. The director's quality sets only how insightful the tidbits are. WAR's range is fixed.
    - **No director:** no advice and no tidbits.
    - **The GM's analytics scale:** #44's existing analytics ↔ old school scale, with everything it does in one list.
      AI GMs value players through it.
15. **Owner model:** grace period for a new hire, standing broken down by area, a visible yearly expectation;
    optional culture goals and goals you can push back on at season start (extends 06 and owner.json).
    **Owner's impact on team building and financing (Rob 2026-11-21, from #40):** the owner places restrictions on
    how you build the team: whether he will pay big signing bonuses and guarantees up front (cash, not cap), limits on
    the size or length of guarantees, deals that need his OK, and how this sits with the league's cash floor. By his
    spending scale, motive and wealth. Details designed here; #40 only carries out deals inside his limits.
    **Approved 2026-11-25** (proposals/15-owner-model.md, Refresh O1-O8 and Rob's answers). The money limits
    moved to #49.
    - **Areas:** Winning, Development, Culture (renamed from "Conduct and culture"), Goals, Money. Winning outweighs
      the other four combined (about 0.55 vs 0.45). Overall is the weighted mean; no worst-area rule, no 85 cap.
    - **Meetings:** when overall falls to Low, or any single area to Very low (that one is a warning about the area
      only, with no firing risk).
    - **Grace:** fireable in any year, after a warning. Missed goals count 25–75 % in year 1 and 60–100 % in year 2
      by the owner's patience, then 100 %. Met goals count in full. You start a save as a new hire.
    - **Scaled goals:** every goal is measured in steps from its target. Below: the full amount per step (win goal 4,
      secondary and stretch 2, culture 1). Above: half a step, then a quarter, then flat. Shown as Well above ·
      Above · Met · Just short · Short · Well short.
    - **Culture goals** (0–2) from his personality, filtered by the club's situation.
    - **Pushback as a swap:** one goal a season at camp, one-for-one or one-for-two, agreed by odds.
    - **Business layer Off:** the Money area is greyed and its weight spread.
16. **Front-office job market** (merged with #43, Rob 2026-11-20): your career after a firing (job offers,
    interviews, a résumé; 02 #25; proposal 16) and AI GMs and directors hired and fired, bringing their philosophies
    with them, plus how much you know of another GM's philosophy (#43). **Approved 2026-11-25** (proposals/16-your-career.md,
    Refresh R1-R14 and Rob's answers). #67 front-office trees, #77 Executive of the Year and #96 assistants' ambitions
    are folded in.
    - **Your career:** being fired continues the save, with an unemployed phase and a job market (interviews, offers
      with goals from your answers). There's a guarantee: an interview every cycle, and an offer after two.
    - **Your contract:** a salary from the club budget (you may take at most 10 % less than your price).
    - **Firing:** always a warning first, and the owner review the day after each club's last game.
    - **Hiring:** no mid-season hires for the head-of-football seat (coaches can be replaced any time), and no
      compensation.
    - **Inherited promises** stand, and breaking one costs half in your first season.
    - **People:** owners remember; the résumé has Deals, decision-review and Awards lines.
    - **Front-office trees:** a mentor after 3 seasons, and hiring from a tree.
    - **Assistant coaches' ambitions:** a coach with a good tie brings you his offer and you can counter (odds); a
      promotion nearly always wins.
    - **Owner-side rules** settle with #15.

**League over time** (design 17 and 18 together)
17. ~~**Cap changes**~~ **Done: approved 2026-11-27** (proposals/17-cap-changes.md). The cap follows league revenue
    (no CBA, never falls). Each year draws a type as odds (Flat 0–2 %, Normal 3–6 %, Big 7–10 %; the last year's type
    a little likelier) plus a local term (±1.5 points from the league's crowds and playoffs). TV deals of 5–11 seasons
    jump the cap in full in their first season (Disappointing, Modest, Solid, Blockbuster); talks are news a year
    ahead; a TV marker on the cap table. Pro timing: a December range (narrowed by your staff's cap management), the
    exact cap on cap day in late February. Prices move with the year type. The cap floor is 90 % cash over 4-year
    blocks with five guardrails (tracker, staff warning, the owner's Players floor covers it, Plan mode, a missed
    floor paid by the owner against your Money standing); no league-wide 95 % rule. Minimum salary grows with the
    cap; Fixed % growth is a Custom option. AI teams plan with the same information.
18. ~~**Changes between seasons**~~ **Done: approved 2026-11-27** (proposals/18-between-seasons.md). Just a vote:
    each offseason the top 3 proposals (raised by the league's state: scoring, injuries, dull kickoffs, overtime, a
    dominant tactic) go on a ballot with a Yes / No toggle for you; AI teams vote by interest, the league office and
    their owner; 3/4 to pass; in force the season after. No lobbying or setting; overriding a result switches the
    save to Commissioner mode. Only rules the sim reads are votable; never the cap, contracts or sliders. Schedule
    changes (an extra game only during TV talks, at most 20; international games by volunteers then rotation; a
    bigger playoff field). Scheme trends (copied, then countered through coaches, hiring and the sim) and carousel
    trends. New stadiums stay with #104.

**Practice**
19. ~~**Joint practices** in camp~~ — **done:** approved 2026-11-19 (§10; proposals/19-joint-practices.md). Cross-team
    relationships from them: noted for #5.

**Testing**
20. ~~**Enhanced soak test:**~~ **Done: approved 2026-11-29** (proposals/20-enhanced-soak.md, refresh; register
    proposals/20-soak-register.md): the register of every approved proposal's soak checks is the soak's to-do list (66
    missing and 34 partly added next); every target carries its source and date; watch items sorted stale or real
    before tuning; 90+ target reset to about 8–20; new checks for champion variety, draft outcomes, the rating-effect
    test and a staff-effect test; the original's settled points kept. Original: add to the existing 20-season soak (mgmt franchise_soak.cpp; soak.cpp is the older 10-season development soak): elite players per position, injury
    mix, coach pool size and quality, champion variety and dynasty length, long-run AI cap health; work through the
    current "watch" items.
21. ~~**Draft soak**~~ — **done:** approved 2026-11-19 (proposals/21-draft-soak.md): follows every class through
    careers; tiers relative to the league by position (Star top 5 %, Starter inside the starting jobs); hit = Star
    from round 1, Starter+ from round 2 on; bust = round 1 Backup or worse, rounds 2–4 Washout; every bust and hit
    split by scouting / play / injuries ("other" > 20 % fails); checks #2's class shape, round targets, development
    measures, outliers and readability; 3 seeds × 20 seasons. Targets set from draft-outcome research first.

**From the conflicts review (Rob, 2026-11-18)**
22. ~~**Practice types and the weekly schedule**~~ — **done:** approved 2026-11-19 (§10; proposals/22-practice-types.md).
23. ~~**League identity**~~ **Done: approved 2026-11-27** (proposals/23-league-identity.md). The slot is the
    franchise (history, division, rival, fans); name, colours and logo are a costume. **Build your own team** at
    setup: any slot, type your own city name (the slot's place data stays), any name, colours, a library logo, the
    stadium name; history Continue or Relaunch; optionally generate your team's players and staff fresh. **Rebrand**
    in a save: your decision (no owner talk), offseason, unveiled on draft day, full naming freedom, ~$8M paid by the
    owner, hardcore and core fans dip (more if again within 5 seasons), casual and international rise, a merchandise
    bump; throwbacks at half cost; the stadium name changes only at creation or relocation (#104). AI rebrands rare,
    from a fictional pool. No blockers on names you type. The shipped history is shown at setup, never generated;
    the founding year stays the slot's.
24. ~~**One wording standard across all rating displays**~~ — **done:** approved 2026-11-20
    (proposals/24-wording-standard.md): numbers for skills and qualities, words for states, attitudes, likelihoods and
    categories; **letters for everyone not on your team** (players, prospects, other clubs' staff), replacing the
    Poor → Elite words everywhere (scout grades, the summary beside your staff's numbers, game-grade bands); your own
    staff exact, only their potential banded; ladders: knowledge (Unfamiliar → Expert), attitude (Very low → Very
    high, with arrow), amount (None · Low · Some · Strong · Very strong), likelihood (Very unlikely → Very likely; shown first on the player page, contract screen and draft board, Rob
    2026-11-20),
    two-ended (Very A → Very B, Balanced in the middle), risk (… Moderate …), states with their own words; one "Fans"
    value (#15); "Atmosphere" = the locker room, the stadium's crowd = "Home-field advantage"; owner goals in words;
    media approval is the one media reading; one data file `ladders.json`. The Cutthroat rename waits on #40.
25. ~~**When a rating becomes exact**~~ — **done:** approved 2026-11-20 (proposals/25-exact-ratings.md); see §8.
26. ~~**Proficiency per position or per role**~~ — **done:** per position, approved 2026-11-19 (§4; proposals/26-proficiency-position-or-role.md).
27. ~~**Align personality traits and hidden traits**~~ — **done:** approved 2026-11-19 as the **one person model**
    (header principle; §3; proposals/27-traits-alignment.md). Q6 (which hidden traits change) TBD.
28. ~~**Practice-report accuracy as a duty**~~ — **done:** approved 2026-11-19 (§8; proposals/28-practice-report-duty.md).
29. ~~**Sponsors**~~ **Folded into #49** (Rob 2026-11-26: not its own section). proposals/29-sponsors.md stays as
    the starting point for #49's sponsor part.
30. ~~**Why? scope**~~ — **done:** approved 2026-11-19 (§15 "What Why? may show"; proposals/30-why-scope.md).
31. ~~**Consistency**~~ — **done:** approved 2026-11-19 (§11; proposals/31-consistency.md).
32. ~~**Rust, fatigue and wear**~~ — **done:** approved 2026-11-19 (§9; proposals/32-rust-fatigue-wear.md).
33. ~~**Injury impact on ratings and potential**~~ — **done:** approved 2026-11-19 (§9; proposals/33-injury-impact.md).

**From the position review (Rob, 2026-11-19)**
34. ~~**How much each position matters on the field**~~ — **done:** approved 2026-11-20 (proposals/34-position-impact.md;
    first run docs/reports/position-impact.md; the sim's fix pass QB → separation → back → line is next). **The back (Rob 2026-11-21):** small in the middle, big at the top; carriers keep full elusiveness, and gang tackling, pursuit, usage (bell cows allowed) and box counts hold average backs down; the watch item is now "well below the QB", back versus WR decided by the data. Measure, in the 11v11 sim, what a rating at each position and
    role is worth in results (e.g. a 99 tackle vs a 99 guard, a 90 running back vs a 70 one, holding the rest of the
    team equal), and check it against real positional value (research: position-tiers.md, real-league notes). Decide
    whether any position matters too much or too little and how to fix it in the sim (not by changing overall). The
    results set the positional values the AI and the market use (item 9, market.json's position weights) and the
    draft's position shifts. Runs in the 11v11 sim (proposal: proposals/34-position-impact.md).

**Added 2026-11-19 (Rob, during the #3 review)**
35. **Traits: full review, every person** (Rob 2026-11-22; expanded from "player and prospect traits"). One pass over
    traits for **everyone in the one person model** (#27): players and prospects, coaches and coordinators, GMs and
    executives, scouts, medical and S&C staff, agents, owners and media. A trait is something a person **is** that his
    ratings, personality and tendencies don't already express. Scope:
    - **The list per kind of person**, shared where the same idea fits more than one (a "film junkie" player and coach;
      a "networker" scout, agent and GM), with no trait duplicating a rating, a personality trait (#27) or a tendency
      (#74).
    - **How they're rolled:** odds from the generator (#2 for players; staff, agents and owners at creation and as
      careers grow, #68 backgrounds), never set types; how many a person has; whether they can be gained or lost
      (a coach earning "Quarterback whisperer" from results).
    - **What each does** in numbers, small and specific; positive and negative traits, and mixed ones.
    - **How you learn them:** scouting and tape for players (#36's tracks), reputation and track record for staff and
      executives, scout notes and media for others; fogged like hidden ratings.
    - **Display:** words on the one person page (#71), with #70's naming rules.
    - **Known so far:** the prospect who enters at about 13 in his best scheme (old "System product"; unnamed, #3
      §6); the coaches' **Scheme guru** (#3 Q6: scheme learning speed vs position retraining); 02's tape traits
      (scouting observations, to reconcile with this list).
    - **Soak:** how common each trait is, and that no trait dominates value (#69).
    Group 10b (with archetypes and the draft board).

**Added 2026-11-20 (Rob, during the #36 review)**
37. **Confirm archetypes:** the play-style archetypes per group (positions.json; three names used by two groups:
    Field general, Playmaker, Power rusher) and the personality archetypes (personality.json's 12: Captain …
    Steady). Personality archetypes must be **derived from the 9 traits**, not a generation recipe nudged by prospect
    type (#2 removed types); coach versions under the one person model (#27). **Parked 2026-11-28** with Rob's
    answers so far; to be finalised together with #108 (Rob).
38. ~~**Draft board, draft day, consensus movement, risers and fallers:**~~ **Done: approved 2026-11-28**
    (proposals/38-draft-board.md): the public consensus is a rolled gap per prospect (odds bands, tighter for top
    talent; an August gap moving to a draft-day gap, the combine the biggest step; monthly wobble only); a public top
    200, the rest Unranked and alphabetical; AI teams see only the top 200; the blind spots (production, measurables,
    school) stay; risers and fallers monthly and after events; director's tiers, versus consensus, scout split, needs,
    don't draft; a pausable draft clock; picks tagged against the consensus and your board; mock drafts in (#109).
    Original: the public consensus board must **move a lot
    early in the season** (if its top 50 were the true top 50, you'd know exactly whom to scout) and settle toward the
    draft; draft moves (risers and fallers through the season, all-star games, the combine, pro days); a review of
    your director's board and the draft room (03 R3, 00 §8 and the draft section) after #2 and #36.
39. ~~**Roster management review**~~ **Merged into #12** (Rob 2026-11-20). Original: choosing practice-squad protections (when, how often, a suggested four; today the
    code auto-protects the four most valuable at the cut-down), the cut-down to 53, practice-squad elevations and
    call-ups, IR and return designations, waivers and claims, roster-limit warnings, and how it all shows on the roster
    page (Rob 2026-11-20).
40. ~~**Trades, contracts, free agency and signings: screens and engine**~~ **Done: approved 2026-11-21**, summary in
    §13 (merged with #50, Rob 2026-11-20; proposal: proposals/40-trades-contracts-fa.md). The
    review (Rob 2026-11-20): the trade screen and trade finder,
    extensions, holdouts, tags, rookie deals, the free-agency days, how AI GMs behave and are labelled (the
    "Cutthroat" GM label clashes with the team identity: rename, #24 Q7). #9 (AI valuation) and #10 (league moves)
    are the AI rules inside it. **Players' side of trades** (Rob 2026-11-20): no-trade clauses (a #45 contract
    lever), trade requests, and how a traded player, his old locker room and his new one react (#5, #6 hooks).
    **The engine (was #50):** see #50's text below, now part of this item.
41. **Approval groups review** (Rob 2026-11-20): the five groups (owner, staff, players, fans, media; 05 S7, 00 §12):
    what moves each, how each shows, what each does to you (owner patience, free agents' interest, staff mood, the
    locker room); "Fans" as one value (#24 Q3) and media approval as the only media reading (#24 Q8). #15 covers the
    owner's side. **Approved 2026-11-24** (proposals/41-approval-groups.md): each group reads one existing thing
    (owner standing, buy-in's "you" line, staff ties 3/2/1, fan confidence, fading media reasons); none touches free
    agents; shown as the **How you're seen** tab on a new **Relationships** screen (tabs: How you're seen · Locker
    room · Staff · Agents).

**Added 2026-11-20 (Rob, during the #9 review)**
42. ~~**Agents as people:**~~ **Done: approved 2026-11-21** (proposals/42-agents-as-people.md; summary in §13). agent styles, client lists, relationships with your front office, how they shop clients and
    leak rumours. **The opening ask's inflation** (tough agents ~15–25 % over his price, fair 5–10 %, quick closers
    0–5 %, plus leverage) **hooks into relationships:** the agent's with your front office and the player's with your
    team (loyalty, happiness, #5). Today only #9 §8's ±1 round touches the agent relationship.
43. ~~**Front-office carousel**~~ **Merged into #16** (Rob 2026-11-20). Original: AI GMs and directors hired and fired, bringing their philosophies with them (#9 Q2);
    how much you know of another GM's philosophy (the label public, the scale words learned through dealings with
    him).
44. ~~**GM football philosophy:**~~ **Done: approved 2026-11-21** (proposals/44-gm-philosophy.md; summary in §13). positional values that move pay and trades, not only the draft board (today a ±2
    board shift); preferred schemes (coach hires, valuing scheme fit); draft method (best player vs need, traits vs
    production, age, character tolerance, small schools); roster building (trenches first, speed over size); a
    **review of the GM labels** (Gambler, Moneyball, Old guard, Patient builder, All in, Cutthroat → Ruthless). Rob
    2026-11-20: no new win-now lean ("dynasty"); review the labels here instead.
45. ~~**Contract structure value and contract bets**~~ **Done: approved 2026-11-21** (proposals/45-contract-structure.md;
    summary in §13) (+ #59 practice-squad pay, + #64 take-home pay; merged Rob
    2026-11-21): how a player values each part of a deal and how AI teams build
    offers around cap timing. **Also scope (Rob 2026-11-21, from #40):** the **types of incentives** (likely and
    not-likely-to-be-earned, playing time, statistical, honours, per-game roster bonuses, escalators) and **contract
    options** (team and player options, option bonuses, void years, no-trade clauses) to offer; and **roles as a
    lever in talks**: offer starter, backup, star or a named role to move the needle or meet a good player's
    expectations. A role offered is written into the deal's terms; not sticking to it aggravates him and, if he is
    influential, spreads to others (#5, #6). Today a player judges the total plus preference discounts and a length preference;
    nothing values bonus vs salary, guarantees, incentives or escalators. **Starting point (Rob 2026-11-20):**
    - **His dollar weights** (placeholders): signing bonus 1.00 · fully guaranteed salary 0.95 · injury-only guarantee
      ~0.80 · non-guaranteed salary falling each year out by his own read of the chance he's cut first · roster bonus
      like that year's salary, a little more for being paid early · incentives and escalators 0.3–0.7 by how likely
      he thinks he is to hit them (confident players value them more) · per-game bonuses by his health · years by his
      security vs prove-it preference · promises by his preferences.
    - **He prices his future, not his present.** A 60 with 80–99 potential won't take seven years at a 60's pay: he
      values each year against what **he believes** he'll be worth then. His self-belief comes from his own (imperfect)
      read of his potential, his agent's read, and his personality (confidence and ambition push it up, a security
      need pulls it toward today). He asks for a short "prove it" deal, a higher price that pays for his future, or
      **escalators** that pay him if he gets there.
    - **Contract bets:** the team prices the same deal on its own scouting band. When the two beliefs differ, both
      sides can think they won: escalators, short deals, guarantees and options are how a gap in belief becomes a
      signed contract. Hindsight makes stories ("bet on himself", "the bargain of the decade", the escalators that
      never paid out).
    - AI teams: win-now GMs push money into later years; cap-tight teams use bonuses to lower this year's hit;
      cautious GMs prefer escalators and short deals, aggressive ones lock in long.
46. ~~**Fast mode: revisit and retest**~~ **Done: approved 2026-11-29** (proposals/46-fast-mode.md): the full engine
    for every game in a save; budgets on a typical 8-core PC (a week 3 s, a season 60 s, 10 seasons 10 min); fast mode
    only as a fallback and for tools; dice-only line play dropped unless needed; the sim session retests. Original
    (Rob 2026-11-20): fast mode is built as the coarse step only (sim 5bb6af3; it
    matched the full engine on 4 of 5 samples, passing about 1.5 % hot, and may understate a great offensive line).
    Dice-only line play (HANDOFF decision 25) is deferred. Revisit after the #34 fix pass and with C9: measure
    history generation on a typical 8-core PC, rerun the full-vs-fast check, and build dice-only line play only if
    setup is too slow.
47. ~~**Situational football and trick plays:**~~ **Done: approved 2026-11-29** (proposals/47-situational-football.md):
    short-yardage and goal-line packages both sides (jumbo included); coverage mixes by package; small ball and
    match-big leans read the split Run ↔ pass tendencies; trick plays (jet sweep, reverse, end-around, halfback and
    receiver pass, flea flicker, QB throwback) by the Gadget role and the Trick plays tendency, losing effect once
    shown, no install; pre-snap motion (jet, orbit, shifts; defenders adjust, can misalign); a build list for the sim.
    Original: goal-line and short-yardage packages, jet sweeps, reverses and the
    gadget role, coverage calls that depend on the package, a coordinator's small-ball / big-on-big dial; when
    coordinators use each (04 game plans). The sim lists them as not built (rulebook §27 and §30).
48. ~~**Special teams units:**~~ **Done: approved 2026-11-29** (proposals/48-special-teams-units.md): five units on
    the depth chart (you or the special teams coordinator, delegated by default); graded roles Gunner, Returner,
    Coverage, Return blocker, Vise, Personal protector; a core and aces valued by #9 with a Special teams ace role term;
    a starters-on-units setting; special-teams play-calling as a third duty (returns, punt safe or block, kickoffs);
    the head coach's gambles (real fake plays, onside kicks); #34 extended to units; a special-teams all-league spot.
    Original: coverage and return units, who plays on them (backups, special-teams aces), how much
    they matter, and how the depth chart and practice cover them. #34 tests only K, P, LS and the returner.
49. **Budget and club finance** (Rob 2026-11-20; **widened 2026-11-26** to all the club's money except player
    contracts, which stay in #40): go over the whole budget model in one pass: the areas
    (football staff, scouting, medical, facilities, travel, marketing, business staff, player cash), what each dollar
    buys in each area (staff counts such as the scouting budget setting up to 6 college + 2 pro scouts, ratings,
    facilities), diminishing returns, how revenue and the owner's minimum and maximum per area shape it, how AI teams
    split theirs by owner and GM type, and balance: no area a must-max or a dead spend, rich and poor markets both
    viable. Soak: spend by area and its effect across teams and seasons.
    **Plus the owner's money limits** (moved here from #15 by Rob 2026-11-25; "needs more detail"): whether the owner
    pays big signing bonuses and guarantees up front (cash, not cap), limits on their size and length, deals that need
    his OK, and the league's cash floor. #15's draft O4 is the starting point: a comfort line from his spending, motive
    and the club's revenue; over it needs his OK by odds; the floor raises the line. Your salary (#16) is in the budget
    too.
    **Plus sponsors** (#29 folded in, Rob 2026-11-26): deal slots, generated fictional sponsors, offers and
    obligations, fan reaction, the marketing staff, the owner's reaction; proposals/29-sponsors.md (its 2026-11-26
    Refresh and 7 open questions) is the starting point.
    **And the rest of the club's money:** revenue streams (tickets, suites, concessions, merchandise, TV share,
    playoffs), staff pay from the budget (#13's market), facility costs and upkeep (#78 reads its money from here),
    the owner's share and profit, and the club's books screen. Not player contracts, the cap or bonuses' cap side (#40).
    **Rob's intent (2026-11-26):** separate areas (player bonuses, staff, facilities and others) with a floor and a
    ceiling each; move money between them easily at any time; it must bite (no 20 big free agents in one offseason,
    no elite coach in every role without committing the money); it grows with success; the owner dictates the budget
    at the start of each year. **Approved 2026-11-26** (proposals/49-budget-and-finance.md):
    - **Three areas:** Players (cash paid this year, signing bonuses up front), Staff (every hire, business staff
      included), Facilities (projects paid over the build, upkeep). Running costs are the owner's, out of sight.
      Scouting personnel have a hard cap (TBD).
    - **The owner's letter** at the new league year: total, every floor and ceiling, his starting split. You move free
      money between areas any time; committed money can't move; a deal that doesn't fit can't be offered.
    - **Over a ceiling:** ask the owner straight up, or for a share (up to 100 %) out of next year; more from next year
      = better odds; he may counter with a bigger share.
    - **Growth:** revenue plus his goodwill (−5 % to +5 %); floors and ceilings move with the total; soak checks for
      downward loops and hoarding.
    - **Unspent money:** the owner keeps a share by personality and performance (helps your Money standing); the rest
      goes into next year's budget.
    - **Owner's money limits (O4):** his comfort line on guarantees, by owner, inside Players.
    - **Sponsors (B7, replaces #29):** each season after the letter the marketing director brings three one-year
      offers (two with a cost, one safe) from a pool of 21; his quality scales the offers and his read of the risk;
      costs are money or existing systems (fan losses as fan revenue, shown only in his words); all examples to test.
    - **Business layer Off:** areas, moves and the sponsor choice stay; growth by a simple success rule.
50. ~~**Player signing and cap planning engine**~~ **Merged into #40** (Rob 2026-11-20); the scope stays here for reference: the backend behind every way a player joins or
    stays, for AI teams and your delegated GM, in one model with #9's valuation: **multi-year cap planning**
    (when to extend, restructure, cut or accept dead money, June-1 timing, front-loading, using rollover; the GM's
    cap-management rating), **free agency** (market pre-pass, budgets, bidding, verbal agreements, quiet weeks),
    **re-signing and extensions** (core extensions early, the 5th-year option), **tags and RFA tenders** (offer
    sheets and matching), **waivers and practice-squad poaching**, **UDFA signing day**, **compensatory picks** from
    free-agent losses, holdouts as a signing outcome, and the **league's minimum spend** (the 90 % cash floor in
    force, shortfall paid to players). Starting evidence: management's 20-season soak drifts to 78 % cap use as
    cheap-roster teams pile up rollover (fog-scouting-review.md). Conditional picks stay in #9 §6. Screens are #40's.
51. **Difficulty** (**the last item**; Rob 2026-12-03: the write-up is cleared, **to be scoped** once everything else
    is built; proposals/51-difficulty.md keeps only the list of what other proposals send here).
52. ~~**Analytics system, full review**~~ **Merged into #14** (Rob 2026-11-20). Original: one design for what analytics is in the game: the AI GM's
    analytics ↔ old school scale (one list of everything it does, today spread across #9 production vs scouts' eye,
    age curves and pick values; #14 department size, game-day lean and model-report weight; #18 rule-change
    reactions), your analytics department and staff (#14), the advanced stats and models it produces, how its advice
    and reports are presented (win probability, 4th-down advice, draft models), and how much the AI's view trusts the
    numbers (#9 and #14's weight built as one mechanism).
53. ~~**Injury-report integrity**~~ **Dropped: there are no injury-report lies** (Rob 2026-11-24); reports list the true status, and #10's bending is removed. Original (Rob 2026-11-20, from #10; listed on its own so it isn't missed): AI teams bend
    about 1 in 10 listed players by one step (#10 §2); what counts as caught, and the cost: relationships with other
    GMs and with opposing coaches and coordinators drop (a league fine is too small to matter). Applies to you and AI
    teams; how long the memory lasts, and whether players, media or the league office react. Designed with #5.
54. ~~**Contract and roster scenarios**~~ **Done: approved 2026-11-22 as Plan mode** (§13; proposals/54-scenarios.md).
    (Rob 2026-11-21, from #11): try a trade, cut, signing, extension or
    restructure on the plan and see next seasons' cap, dead money and roster holes change before you commit. Several
    saved scenarios side by side; built on #11's projection and #40's cap engine; the delegated GM's choices shown
    the same way.
55. **Media as people** (Rob 2026-11-21, from #10 and #11): reporters and outlets with their own lean, accuracy and
    beat (national insider, local beat writer, analytics writer, hot-take host). They break news and rumours with
    their own track record, make wrong calls, publish their own power rankings and grades, and remember how you treat
    them (press conferences, leaks). Ties to the media approval group (#41).
    **Approved 2026-11-24** (proposals/55-reporters.md): a beat writer per team plus six national voices (two insiders,
    analytics writer, old-school columnist, hot-take host, draft analyst) as people with **no new ratings** (Relationships
    = what he hears; professionalism and ego = how right he is; a lean from the job). Public rumours carry bylines and
    per-reporter track records (accuracy = the leak × the reporter). The three graders grade and rank, with a consensus.
    Light ties with you (headline wording, question difficulty); media approval reads them weighted by reach. Press
    conferences: post-game and big-move, big moments only, separate and delegable, both yours by default.
56. ~~**Player social posts and reactions**~~ **Done: approved 2026-12-01** (Rob 2026-11-21, from #10; nice to have, group 13; proposals/56-players-posts.md: posts only from real events, the media trait sets how often, #6 breaks shown as posts, small effects through existing channels, a Posts feed with follow alerts, and a social media line in #107's code of conduct): players react publicly to trades, signings,
    benchings, contracts and results, by personality and mood (events change mood, never personality). Posts feed
    news, morale, relationships and fans; a few can start a story (a holdout hint, a teammate's support). 05 lists
    this as "later" without a design.
57. ~~**Rating ranges by position**~~ **Done: approved 2026-11-29** (proposals/57-rating-ranges.md): one real speed
    scale (99 at 4.29 or faster, 5 points per 0.1 s, from today's centres; **speed's scale and ranges superseded
    2026-12-06 by the Person Bible speed entry**); typical, elite and ceiling by position;
    squeeze from the position's elite; about 1 in 50 past elite, 1 in 1,000 past the ceiling by at most 3; potentials
    the same; combine measurables in real units; off-position ceilings (arm strength 85, kick and punt power 70).
    Every physical rating mapped (2026-11-29): split → acceleration, 3-cone → agility, shuttle → change of direction (**swapped 2026-12-07: shuttle → quickness, 3-cone → change of direction**),
    vertical → jumping reach (headroom scales); broad jump and bench shown only; agility and change-of-direction centres
    follow the drills; elite = the best 2.5 %; talent lifts physicals 0.2 a point (was 0.55). Original (Rob 2026-11-21, from #34 round 3): a realistic maximum (and typical range) for the key
    physical and skill ratings at each position, so a 99 at one position never carries another position's
    physicals (the grid's 99 tight end ran at speed 99, faster than any real tight end, which inflated his value).
    Sourced from real measurables (combine, tracking speeds) per position and archetype. Used by player generation
    (#2), progression caps, the editors, and #34's grid, which raises a slot only to its position's elite profile.
    Outliers stay possible as rare odds (a freak athlete), not a hard wall.
58. ~~**Poaching and roster games**~~ **Done: approved 2026-11-22** (§13; proposals/58-poaching-roster-games.md).
    (Rob 2026-11-21, from #12): AI teams signing players off your practice squad (and you
    off theirs), stashing players through the cut-down (cut, clear waivers, re-sign to the practice squad), and waiver
    claim strategy (claiming to block a rival, claim order). By #9's values and #10's loop; you and AI teams alike.
59. ~~**Practice-squad and call-up pay**~~ **Merged into #45** (Rob 2026-11-21). Original (from #12): practice-squad salaries (restricted vs veteran
    rates), pay for a call-up week, poaching offers that must pay a 53-man salary, and whether any of it counts against
    the cap. Decide what is worth modelling.
60. ~~**Tampering and early contact**~~ **Dropped: tampering is out of the game** (Rob 2026-11-22;
    proposals/60-tampering.md kept for the record). Instead, before the negotiating window, players heading for free
    agency show a fogged **interest word for your team** from your staff and agents you get on with (§13, #40). No
    early talks, no direct contact, no penalties; staff interviews by permission stay (#16). Original (Rob 2026-11-21,
    from #40): talking to other teams' players, coaches or staff
    before the rules allow (AI teams and you), the chance of being caught, and the cost (relationships first, then
    league penalties: fines, lost picks, voided deals). Ties to #53's "caught" model.
61. ~~**Multi-team trades**~~ **Done: approved 2026-11-22** (§13; proposals/61-multi-team-trades.md). (Rob 2026-11-21,
    from #40): three-team deals in the trade screen and the AI, for the rare
    cases they make sense (a third team taking salary or a pick).
62. **Trade logic: full pass** (Rob 2026-11-21). **Review plan approved 2026-11-22** (proposals/62-trade-logic.md:
    the end-to-end trace, checklist, exploit probes kept as permanent tests, weakness tests, soak targets; offers to
    you come from each AI team's odds, the rate is a soak target). Runs once the trade code is merged. **After #9, #10, #40, #44 and #61 are built** (and #58 where
    they touch trades): one end-to-end review of how trades happen, checking every piece plugs into the others, then
    adding and tuning what's missing. Scope: **team needs** (how #11's holes, depth, age curves and the season's
    outlook become a needs list, and how hard a team chases each need); buyers and sellers (contender vs rebuild,
    by record, cap and window); what a team asks for back (picks vs players vs cap relief); salary matching and
    taking on bad money for a sweetener; pick valuation by year and projected slot; GM philosophy and personality
    in offers (#44); how trade tags, rumours and the block shape who calls whom; deadline-day and draft-day behaviour;
    AI-to-AI vs AI-to-you offer rates; trades between rivals and within the division; repeat partners and GM
    relationships; avoiding exploits (lopsided deals the AI accepts, trading back for the same player, dumping
    contracts). **Tuning in soak** against sourced numbers: trades a season and their timing (today's branch runs
    103–112 vs a 40–70 target), the share of player vs pick trades, blockbusters a year, how often stars move.
    Output: a review doc and a tuning pass for the management session.

63. **Rumours as one system** (Rob 2026-11-21, from #42): every source (pro scouts, GM relationships, agents, media,
    leaks, planted rumours), accuracy by source, how rumours spread and fade, how you test them, who can plant them.
    Today split across #9 §9, #10, #55, 02 E4 and #42's agent leaks.
    **Approved 2026-11-24** (proposals/63-rumours.md): rumours only from real leaks (True, Stale, Inflated; no planting
    by anyone, 02 E4 dropped); accuracy by source with a track record, GM tips read through your tie with him; private
    tips (scouts, GMs, agents) and public headlines; no testing, just headlines; fade in about 2–4 weeks; public ones
    move morale, fans, AI calls and free agents' asks.
64. ~~**Take-home pay**~~ **Merged into #45** (Rob 2026-11-21). Original (from #42): taxes are already a player preference (§6); add state tax rates and
    cost of living by city, offers shown in take-home terms, and agents arguing take-home pay in talks.
65. ~~**Agency business**~~ **Done: approved 2026-12-01, built 2026-12-11 (management side, rulebook 67)** (Rob 2026-11-21, from #42; nice to have, end of the line;
    proposals/65-agency-business.md; no agent discipline; endorsements are part of a player's interest in money): agents recruiting draft prospects and poaching each other's
    clients, players changing agents, agencies growing and shrinking, bundling clients in talks (09 5a's later item).

66. ~~**Roster control: head coach vs GM**~~ **Dropped 2026-11-26** (Rob: "The user has final say on everything for
    his own team unless delegated"; no power coaches; proposals/66-roster-control.md kept as a record) (Rob 2026-11-21, from #44): who has the final say on the 53 (some clubs give
    it to the head coach), how disagreements play out, what a power coach demands when hired, and how it sits with
    your own role and delegation.
67. **Front-office trees** (**folded into #16's refresh 2026-11-25**, R8) (Rob 2026-11-21, from #44): GMs' and executives' mentors and protégés, like coaching
    trees: who came from whose front office, philosophy passed down, hiring from a tree.

68. ~~**Career backgrounds for everyone**~~ **Closed 2026-11-26: folded into the one person model** (Rob: everyone is
    just a person; a retired player stays the same person with the same background). A background is his career
    history on the person layer. Left: league-start people get a short written history matching their rolled numbers
    (labels describe); #44's GM stand-in background becomes his real past jobs. proposals/68-career-backgrounds.md.
    (Rob 2026-11-21, from #44): every person gets a background that seeds traits,
    ratings and leanings at creation, on #27's person layer. Players: their playing career (position, schemes, college,
    draft), carried into coaching, scouting, agencies or media when they retire. Coaches: side of the ball, positions
    coached, coordinator path (seeds ratings, schemes, group sliders). Scouts: ex-player, area scout, analytics hire
    (seeds judging areas and leanings). GMs and executives: scouting, coaching, cap or analytics (seeds #44's
    philosophy). Agents: ex-player, lawyer, agency-trained (seeds style, #42). Media and owners (self-made or inherited,
    #15). You: #16's setup background. Generated for people who exist at league start; afterwards it is simply what
    they did. The list of backgrounds and what each seeds.
69. **Player valuation, draft and pro: full review** (Rob 2026-11-21; last in the backlog; **approved 2026-12-03**, proposals/69-player-valuation-review.md: one worth function for trades, contracts, prospects and picks; the AI's steep pick market kept apart from worth, its gap a #51 difficulty setting; future picks about × 0.6–0.7): one end-to-end review of
    how players are valued everywhere, after everything that feeds it is built: prospects on draft boards (scouts'
    bands, combine and pro days, #44's draft method, #57's rating ranges, #35 traits) and pros in trades, free agency,
    contracts and re-signing (#9's value, #11's projection, #34's position values, #44's sliders, #45's contract parts,
    #62's trade pass). Check they agree with each other (a prospect and a pro of the same projected value price alike),
    with the market, and with sourced real-league patterns; tune in soak.

70. ~~**Labels and names: full review**~~ **Done: approved 2026-11-30** (proposals/70-labels-and-names.md): one play
    style per player, #108's as Rob defined it (the separate #74 tendency style list goes; tendencies still show as
    words and scout notes, no habits); Pro Bowl → All-Conference, All-Pro → All-League everywhere; coach trait
    Technician → Mr. Fundamentals, tag Veteran leader (mentor) → Veteran leader; duplicate lists merged; each label
    family in one place (card: overall · position · play style). Original (unparked after #108) (Rob 2026-11-21, from #44): every emergent label in one pass, one rule (read
    from the numbers, never set; no word clashes; one tone): player personality archetypes (02 P8's list), coach
    personality labels, GM labels and theme words (#44), team identities, agent words (#42), front-office tags, ladders
    from #24, and **style labels for every position** (#74: read from tendencies only; Rob 2026-11-22 wants more
    names, so every position gets a fuller list covering its tendency mixes, including against-type ones). #24 set how things show (numbers, words, letters); this sets the lists themselves. Before #69.

71. **One person page for everyone** **Approved 2026-11-26** (proposals/71-one-person-page.md: shared header with your tie,
    four shared tabs, job tabs, old jobs fold into Career, quick card for everyone) (Rob 2026-11-21, from #44): one layout for every human (players, coaches, scouts,
    medical, executives, GMs, agents, owners, media): the same header (name, role, age, team, personality label,
    contract line, flags, actions by context) and shared tabs (Profile · Personality and relationships · Career and
    history · Reports), with job tabs added (players: Development and health, Stats, Contract; coaches: Duties and
    workload; GMs: Philosophy, Deals (#72); agents: Clients and deals; owners and media when designed). Merges 09 6a and 6b; the
    personality tab moves to the shared set.

72. ~~**Contract grades and hindsight**~~ **Done: approved 2026-11-22** (§13; proposals/72-contract-grades.md).
    (Rob 2026-11-21, from #45): your staff, the media (#55) and fans grade deals at
    signing and again later; "best and worst contracts" lists; feeds GM reputation (#16) and the news.
73. ~~**Player finances**~~ **Dropped; merged into #45 as A11, asks anchored on comparables** (Rob 2026-11-22: "way
    too elaborate"; the real gap was guarantee asks rising with standing). Original (Rob 2026-11-21, from #45): players' spending and savings shaping how much security they want
    (the broke veteran takes any guarantee, the set-for-life star takes a prove-it deal), and post-career stories.

74. ~~**Tendencies and styles, every position**~~ **Done: approved 2026-11-22** (§3; sim brief
    docs/handoffs/sim-tendencies.md). (Rob 2026-11-21; #75 merged in: every
    position's tendencies on one model, built in tandem; proposals/74-qb-styles.md). Originally QB: the QB's four tendencies (aggression,
    throws deep, scramble, throw away) and how they split the work with the split QB ratings, so two QBs with the same
    overall play differently; where tendencies come from (personality such as ego and competitiveness, coaching, or
    both) and whether they drift with age and experience; whether the game plan can tell him to play safer or take
    shots and how far he listens (coachability); style labels read from the numbers (Gunslinger, Game manager,
    Scrambler, Pocket passer; names for #70); how teams value styles (scheme fit, #44's sliders) and how scouts read
    a prospect's style. Sim side waits on it (docs/handoffs/sim-qb-realism.md).

75. ~~**Tendencies for every position in the sim**~~ **Merged into #74** (Rob 2026-11-21): one model for all 15
    tendencies, so positions don't build in different directions.

76. ~~**Draft grades and hindsight**~~ **Done: approved 2026-11-29** (proposals/76-draft-grades.md): draft-night
    grades by staff, media and fans (instant on each pick's card; your staff's preview before you confirm); a slot curve
    (fixed, then learned); a 3-year grade that locks plus a running career grade; class grades; undrafted steals; the
    redraft; the media's track record, your scouts' hindsight report (exposing biases) and your board vs the consensus;
    a Drafts section on the GM Deals tab. Original (Rob 2026-11-22, from #72): media, fans and your staff grade each team's draft on
    draft night; each pick re-graded after three seasons by what he became against his slot (#72's measured value);
    feeds GM deal records (#72's Deals tab), the job market (#16) and #69's valuation review.

77. **Front-office awards** (**folded into #16's refresh 2026-11-25**, R7) (Rob 2026-11-22, from #72): executive of the year and similar, voted by the media (#55)
    from records and #72's grades; feeds reputation and the job market (#16).

78. **Facilities** — **approved 2026-11-26** (proposals/78-facilities.md). Paid from #49's Facilities area.
    - **Four groups of sub-facilities**, each with its own word, upgrades and upkeep:
      - **Stadium:** seating capacity, seat quality, club seating, loge boxes, luxury boxes, party deck, season-ticket
        lounge, video board, stadium audio, stadium tech, concessions, restrooms, parking, family zone, fan plaza, team
        store, hall of fame. The field is a league standard; roofs stay as in the league data.
      - **Training facilities:** practice field (indoor and outdoor), medical centre, weight room, recovery suite, team
        rooms, sports science lab, VR room, training-camp site.
      - **Player amenities:** locker room, player lounge, family services, staff offices.
      - **Player services** (upgrades like the rest): team hotel, offseason private travel, team charter, road hotels.
    - **Words with arrows** (Outdated · Basic · Good · Excellent · State of the art; ↑ building, ↓ due to slip); levels
      1–5 underneath. Small, diminishing effects; no new ratings.
    - **One step at a time;** each step costs more; build time varies by part (weeks to a year); works at the old
      level while built. Upkeep rises with each step and is committed first.
    - **Slow ageing:** a step lost every 5 years since the last renovation or upgrade, never below the lowest.
    - **A league facilities ranking.** Revenue parts can pay for themselves slowly.
    - New stadium and relocation: #104.


79. ~~**Pitching a plan to the owner**~~ **Dropped 2026-11-27** (Rob): covered by negotiating the owner's goals at the
    start of the year (#15) and the budget asks (#49 B3).

80. ~~**Multi-year team direction**~~ **Done: approved 2026-11-22** (§13; proposals/80-team-direction.md).
    (Rob 2026-11-22, from #54): a named direction for the next seasons (rebuild, retool,
    contend) that your staff, delegated GM (#44), the media and the owner's goals (#15) all read; how it's set, how
    long it lasts, what it changes (trade stance, cap planner weights, development minutes), and how AI teams pick
    theirs. With #62 trade logic (group 6b) or #15 (group 9).

81. ~~**In-season free agents and tryouts**~~ **Done: approved 2026-11-22** (§13; proposals/81-in-season-free-agents.md).
    (Rob 2026-11-22, from #58): the pool of street free agents through the
    season, weekly tryouts and workouts (teams bring players in to look at them; what scouts learn), emergency
    signings after injuries, and how AI teams use them. Group 6b, with #58.

82. ~~**Injured-list gamesmanship**~~ **Done: approved 2026-11-22 as "Injured-list choices" plus the Injuries and
    medical screen; no IR stashing** (§9; proposals/82-injured-list.md). (Rob 2026-11-22, from #58): the timing of return designations, keeping a player on IR
    to stash him, and the league checking abuse (with #53's "caught" model). Group 6b, with #58.

83. ~~**The league office**~~ **Done: approved 2026-11-27** (proposals/83-league-office.md). One commissioner, a
    person with two leanings in words (lenient ↔ strict, erratic ↔ consistent), who rules within each offence's range
    (final, no appeals) and sets #18's ballot; he changes by retirement or an owners' vote. No appeals, coach or team
    fines, contract disputes or tampering. Trouble odds by professionalism, steep at both ends (×0 at 20 … ×1.3 at 10
    … ×36 at 1: a 1 is in trouble about every other year), base rates halved, offseason weeks at half rate.

84. ~~**Other leagues**~~ **Done: approved 2026-11-28** (proposals/84-other-leagues.md). One fictional spring league
    (8 teams, March to June, entirely in the FLA offseason), results only. Undrafted and cut players go by age, ask
    and playing time; reps count toward growth (late bloomers); new tape narrows scouts' reads; a pro scout can be
    assigned. Players leave for an FLA deal at any time; the unsigned sit in the pool with fresh tape. No league
    abroad, no allocating your own players.

85. **Exploit and weakness pass** (Rob 2026-11-22, from #62; **approved 2026-12-03**, proposals/85-exploit-and-weakness-pass.md: #62's referee and strategy bots in every area, a designed edges register): #62's weakness tests (a neutral referee splitting fog,
    opinion and logic; a clean-room league; acceptance curves by group; buy-and-sell round trips; an exploit bot;
    flag any group whose logic part averages beyond ±5 %) run on every other place a player can find a consistent
    edge: **information leaks** (counter-offers, likelihood words, Plan mode previews and incoming offers probed
    repeatedly to recover true ratings better than your scouts can); **draft pick values vs what picks actually
    produce** over 20 seasons (trading down always winning); **contract structures** players reliably overvalue
    (incentives, options, back-loading, void years) and restructures pushed forward forever; **free-agency timing**
    (is waiting for asks to fall always better?); **comp picks** (letting players walk on purpose); **tanking** (does
    Blow it up pay off too reliably?); **delegation** (AI teams shouldn't exploit your delegated GM, and staff
    shouldn't beat a careful player); **waivers and stashing** (cut-and-re-sign loops, stashes that always clear);
    **promises and mood** (promising playing time to everyone, then breaking it). Each finding becomes a fix and a
    permanent test. Group 12, with #69's valuation review, once everything it checks is built.

86. **Trade history between teams** (**approved 2026-12-01**, proposals/86-trade-history.md: the Transaction log as a team page tab with type and other-team filters; history line in the trade screen; lopsided trades cost a step with that GM) (Rob 2026-11-22, from #62): a view on each team page of every trade between your
    team and that team, with #72's grades (staff, media, fans; season and whole-deal), so you can see which GMs have
    fleeced you; feeds #42's relationships. Small; can ride with #72's build (GM Deals tab), else group 13.

87. **The room's measures: chemistry, buy-in and voices** (Rob 2026-11-23, group 7): **approved**, see
    proposals/87-room-measures.md and §12. **All points settled 2026-11-23** (the Room's build-up rule, tiers by
    thresholds, reunions at half). **Morale pass approved 2026-11-23** (#87 Part F: reason families, key technical ratings +
    loafing, spread by voice kept apart from trust, level-share targets; all sizes to test and tune).

88. **Talking to players and team meetings** (Rob 2026-11-23, group 7, from #87's morale pass): one system for every
    conversation with players. **One-on-ones** ("Talk to him"): offered when a player is Unhappy, asks for a trade, or
    hits a decision point (a promise coming due, a role change, a contract year), never a weekly chore; reassure,
    promise (#7), set expectations, challenge him; the outcome is odds from his personality, his relationship with you
    and whoever delivers it (you or the head coach, delegable). **Team meetings:** the built camp-opening tone,
    post-game talking points and end-of-season interviews, plus meetings you can call when something changed (a losing
    streak, a trade of a leader, a Tense room); how they land depends on the Room, buy-in and the speaker's Influence.
    **Leaders' meetings:** talk to the Team leaders first so they carry the message (voices, #87). Also: what you say
    publicly (press, #55) counting as talking to players; repeated reassurance with nothing behind it wearing thin.
    Design after #7 (promises), before #6 (escalation).
89. **Ratings review: what every rating does** (Rob 2026-11-23, from #87's sim needs; **approved 2026-11-23**, proposals/89-ratings-review.md): one full pass over every
    player rating (02 table, `ratings.json`): what it means, **where the sim reads it** (which plays, moments and
    positions), what management reads it for (development, scouting, proficiency, #87's measures), **which systems move
    it** (one owner per effect: morale, chemistry, buy-in, proficiency, fatigue and wear), and the gaps (rated but read
    nowhere, read but never moved, two ratings doing one job; cut or merge). Output: a review doc plus **one brief to
    the 3d session** with a wiring plan for Rob to approve; it replaces #87's piecemeal sim request. Already decided
    to carry in: hustle is moved by buy-in only (not mood); the goes-for-sack tendency's high end reads **"Hunts sacks"** ("freelancing" is buy-in's); morale's level effects (+1 … −10 key technical); chemistry's teamwork
    ratings. Tendencies stay separate (#74) but the review notes which ratings decide whether each tendency works.
90. ~~**Momentum**~~ **Done: approved 2026-11-29** (proposals/90-momentum.md): a meter per game with levels −5 to +5
    (hard to reach and hold at the extremes; a long drive reaches high level 2), moved by in-game events (no strings;
    the defence +1 for each failed play; leader-made plays up to ×1.2; close and late counts more); ±1 to ±5 on a set
    list of mental, hidden and technical ratings; leadership, resilience and consistency resist it (clutch out); the
    home crowd scales it; no flat home bonus or away penalty (travel stays #32's fatigue); a timeout takes one level
    off 3–5. Original (Rob 2026-11-23, from #89): in-game momentum swings (big plays, turnovers, a run of
    scores) that lift or sink a side for a stretch; **leadership** dampens a bad swing and amplifies a good one. Odds
    and small rating shifts, never scripted comebacks. With the 3d session; ties to the Room (#87).
    **Rob 2026-11-24: momentum should replace or tie into home-field advantage** (today a flat points edge from base,
    travel and altitude in `season.cpp`, plus the sim's crowd-noise false starts; the home crowd word isn't read yet).
    **Rob 2026-12-02: the home edge comes from momentum,** tuned home team against away team to about +1.5 points
    (measured about 0 in 2026-12 anfit fits; real about 1.5–2); no flat bonus.
91. ~~**Hidden traits review**~~ **Done: approved 2026-11-30** (proposals/91-hidden-traits-review.md): consistency as
    built plus a position coach's "looked off today" callout only when he notices; concentration means late (busts
    are scheme discipline), lapses rise with low energy, momentum against and road noise; clutch moves technical and
    mental ratings only, with two more big moments (a 2nd-half 4th down within 8, a late go-ahead or tying kick);
    penalty proneness sets how often (a written 1–20 to 0–99 conversion; fatigue and momentum raise it; a head
    coach's Influence cuts flags up to 10 %), dirtiness how severe (personal fouls, flagrant, ejections; no upside);
    coaches' off games and blunders in the game report; traits learned from game evidence too. Original (Rob
    2026-11-23, from #89): consistency, concentration, clutch and penalty proneness get #89's pass (what each moves
    on the field, how often, who moves them), alongside #27.
92. **Overall formula review** (**approved 2026-12-01**, proposals/92-overall-formula-review.md: Rob's #108 weights as the start; measure in points with group rows and the sim's own expected points; bins agrees / weight off / sim off / not on a play; same scale; changes after the remaining wiring) (Rob 2026-11-23, from #89): once every rating is wired, re-weight each position's
    overall from the rating-effect test so overall, value and pay track what wins on the field.
93. ~~**In-game injuries**~~ **Done: approved 2026-11-29** (proposals/93-in-game-injuries.md): injuries happen on a
    play in the sim (contact forces and today's risk weights, at today's league rate); the sim hands over body area and
    force, management rolls type and tier (#33); an "Injured on the play" pop-up and the next man in, then a medical
    tent pop-up (out / questionable / probable), visuals built to grow later; returning hurt with a dip softened by
    toughness (head coach or you); in-game aggravation puts him out for the game with #33's setback. Original (Rob
    2026-11-23, from #89): what happens on the field when a player gets hurt (§9 says only
    "minor can return at higher risk; major can't"): the knock on the play, leaving the field, the medical check and
    return odds, **playing hurt** with a rating drop that **toughness** reduces (#89), the backup coming in, and how the
    sim hands it to management's injury model (#33). With the 3d session.
94. **Injury report rework** (Rob 2026-11-24; **approved 2026-11-24**, proposals/94-injury-report.md): the whole published injury report (04 P3,
    #10 §2, #82): what each status means, who sets it on which day, what the league and opponents learn, the doctor's
    read and its fog, how players react, and whether any team can shade it. Starts from Rob's "there are no injury
    report lies": #53 is dropped and the built bending (about 1 in 10 shown one step better, AI teams only, a
    "caught" mark) is on hold, not yet removed (queue item 24 waits for this).
95. **Coach tendencies** (was "Coaching style slider"; Rob 2026-11-24, from #13; **approved 2026-11-26**,
    proposals/95-coaching-style.md, combined with the coach tendencies #4 deferred).
    - **Six coach tendencies, 1–20 like players':** **Aggression** and **Patience** (the players' own tendencies; patience
      also sets how quickly he changes a failing game plan) · **Run ↔ pass** (split 2026-11-29, #47: **Offence run ↔ pass**, run first ↔ pass first; **Defence
      run ↔ pass**, built to stop the run ↔ built to stop the pass; a coach can lean run on one and pass on the other) ·
      **Tempo** · **Trick plays** (read once
      #47 adds them) · **Coaching style** (Player's coach ↔ Taskmaster). They replace the Aggressive, Conservative,
      Taskmaster and Player's coach traits.
    - Seeded from personality and scheme as odds; drift ±1 a season at most. Players drift toward their coach's value
      of a shared tendency. On screen: name and word, the ends by job in More info; hiring shows room fit.
    - **GMs' aggressive ↔ cautious scale (#44) is the same Aggression tendency.**
    - **Everyone has every tendency:** players carry the coach-only ones asleep, drifting toward their coaches, and
      wake them on becoming a coach. A retired player's own position groups are **every group he played**, set by
      seasons played (extends #13).
96. **Assistant coaches' own ambitions** (**folded into #16's refresh 2026-11-25**, R9) (Rob 2026-11-24, from #13): coordinators and position coaches angling for the
    next job: interviewing elsewhere once the regular season ends, leaks through #63 and #55, a ready coach's morale
    when he's passed over, and how it shows on his page. Group 8, with #16.
97. ~~**In-game coach and play-calling intelligence and tendencies**~~ **Done: approved 2026-11-29**
    (proposals/97-play-calling-intelligence.md): each caller keeps an in-game read (the other side's tendencies by
    situation, his own success); good calls go at what he's seen today, back to what works, dropping what doesn't at
    his Patience's pace; halftime the biggest update (game preparation, your analytics); callers break their own
    predictability (play calling, Innovator); tidbits, halftime notes, an adjustments section and the data hub's
    opponent tendencies. No new ratings. Original (Rob 2026-11-24, from #14): how play-callers think
    during a game. Each coordinator and head coach has play-calling tendencies (by down, distance, score, field zone,
    personnel) that show up in the data hub and the tidbits; play-callers read the other side's tendencies as the game
    goes (an early read, halftime adjustments, going back to what works, abandoning what doesn't) and adapt to an
    aggressive 4th-down team; how good they are at it comes from existing ratings (game preparation, game management;
    which ones is part of the proposal) with no new ratings. Builds on #4's coaches' tendencies, 04 P7 (being read), #74's game-plan dials,
    #90 momentum and #14's research gap on opponent adaptation. Sim and mgmt together.
98. ~~**In-game player intelligence and the line of scrimmage**~~ **Done: approved 2026-11-29; built 2026-12-01 (sim 7eb8f29: look-offs, play-action bite by alignment, AI pump fakes; concept fixes parked as #120)**
    (proposals/98-player-intelligence.md; research fakes-disguise-coverage-actions.md, play-action-and-fakes-evidence.md):
    one fooling model for every deception (reading rating vs the trickster, aggression as commit timing); play-action
    by the evidence (situation, the fake, the defender, the coverage; man defenders never bite; runs help through the
    defence's heavier call; hard vs soft play-action per play, sold by pass block technique and scheme discipline; under centre a major factor, a shotgun fake about a quarter
    the bite in normal personnel, closer in heavy, Rob 2026-11-30);
    belief tallies for trick plays, kick fakes and disguise; new fakes by frequency (screens, RPOs, pump fakes, double
    moves, hard counts; look-offs read the defender's play recognition, Rob 2026-11-30); defensive disguise and
    simulated pressures; the offence's answers; no limit on checks (play
    clock and position decide); players noticing tells; scouting notes from the same model. Original (Rob 2026-11-24,
    from #14): the pre-snap battle as players
    play it. QB checks and audibles, protection calls and slides, hot routes and sight adjustments, receivers' option
    routes, the defence's disguises, checks and stunt calls, a veteran linebacker recognising a formation tell, and
    players picking up the opponent's habits during a game. Read from existing ratings (#89's ratings review: anticipation, play
    recognition, pre-snap, scheme knowledge #3) and builds on what the sim already logs (Mike ID and slide errors, disguised
    shells, the QB fooled before the snap, run checks). Mostly sim (the 3d session), with #34's QB realism.
    **Widened 2026-11-29 (Rob): fakes, misdirection and disguise.** Who falls for what, read the same way for every
    kind of fake (play recognition, anticipation, scheme discipline, the aggressive and ball-hawk tendencies): pump
    fakes; receivers' double moves (stop-and-go, out-and-up); the QB looking off a safety; run misdirection (counters,
    cutbacks, boots pulling linebackers); and on defence **disguised coverages, disguised blitzes, stunts, simulated
    pressures and rolled coverages** (the offence's reads and checks against them). Play-action's bite is built and
    stays the model. **Step 0: research** more situations where fakes, misdirection and disguise happen before the
    proposal is written.
99. **A "just hired" start** (**approved 2026-12-01**, proposals/99-just-hired-and-legacy.md) (Rob 2026-11-25, from #16): a new save that begins on Black Monday with you out of work,
    interviewing for openings through #16's job market (interviews, offers, goals from your answers), instead of
    starting in the seat. A setup option beside the usual start (09 7b's later option).
100. **Your legacy page at retirement** (**approved 2026-12-01**, proposals/99-just-hired-and-legacy.md) (Rob 2026-11-25, from #16): when you retire (or the save ends), one career
    summary built from your résumé: jobs and records, titles, awards (Executive of the Year), your front-office and
    coaching trees, best and worst deals (#72), draft hits, career earnings and a timeline (07 7.10).
101. **Follow anyone** (**approved 2026-12-01**, proposals/101-small-extras.md; teams too: a bell on the team page) (Rob 2026-11-26, from #71): the bell and "remind me" for any person, not just players (e.g. an
    alert when a coordinator you like becomes available or changes jobs).
102. **Compare staff** (**approved 2026-12-01**, proposals/101-small-extras.md) (Rob 2026-11-26, from #71): side-by-side compare for coaches, scouts and executives, like the
    player compare (09 6d), on the shared page's ratings and history.
103. **Owner budget news** (**approved 2026-12-01**, proposals/101-small-extras.md; **built 2026-12-11**, rulebook 65) (Rob 2026-11-26, from #49): a line in the league news when an owner opens or tightens his
    wallet at the new league year ("Harbor's owner hands his GM a bigger budget after the title run").
104. **New stadium and relocation** (**approved 2026-12-01**; **built 2026-12-11**, rulebook 65; proposals/104-stadium-and-season-tickets.md: the owner dictates a new stadium, no say for you; upgraded facilities by odds; budget limits and maybe money goals during the build; maybe a new budget style after; relocation rare, AI owners only, 3/4 vote; Commissioner mode can relocate any team any time) (Rob 2026-11-26, from #78).
105. **Season tickets** (**approved 2026-12-01**; **built 2026-12-11**, rulebook 65; proposals/104-stadium-and-season-tickets.md: holder shares inside each fan type, spring renewals by their mood, a waiting list, prices by seat tier, business staff by default; no seat licences) (Rob 2026-11-26, from #78).
106. **Ribbon-cutting news** (**approved 2026-12-01**, proposals/101-small-extras.md; **built 2026-12-11**, rulebook 65) (Rob 2026-11-26, from #78): a league news story when a big facility project opens.
107. ~~**Team discipline decisions**~~ **Done: approved 2026-12-01** (Rob 2026-11-27, from #83;
     proposals/107-team-discipline.md): within-team issues only (league matters stay #83); the code
     of conduct at camp states a fine and an optional benching (quarters or games) per infraction, with repeat-
     offender scaling; when one happens you stick to the code or adjust up or down, delegable to the head coach. The
     code's strictness and going easier than it move morale by personality (professionalism, ego); a double standard
     between players of different standing costs buy-in.
108. ~~**Roles review**~~ **Done: approved 2026-11-30** (proposals/108-roles-review.md): a role is a graded spot
     on the depth chart, a play style how he plays. Roles: QB Pocket passer, Mobile QB · RB HB, Third-down,
     Goal-line · FB · WR Boundary, Slot, Gadget · TE Inline, H-back, Flex · OL LT, Guard, C, RT (scheme-neutral
     grades) · DL NT, DT, DE · Edge Edge, OLB, Rush specialist · LB MIKE, WILL, SAM · CB Outside, Nickel · S Free,
     Strong · specialists as today; full weights per role set with Rob (#92 tunes). Play styles: LB Green dot,
     safeties four, RB Pass-catching back and Between the tackles. Dime snaps by grade, adjustable in the game plan
     and depth chart. #45's playing-time terms renamed "Proposed snaps". The card shows overall, position, play
     style; role grades on the depth chart and a Roles tab. Spectacular catch renamed Acrobatic catch. Play-style weights reviewed for every group (styles only
     choose the label; QB Field general renamed Conductor; Every down back is equal weights); end review added
     scheme discipline to defenders, coverage recognition to TEs, anchor to the line, and kept hustle out of grades.
109. ~~**AI draft logic and mock drafts**~~ **Done: approved 2026-11-30** (proposals/109-ai-draft-logic.md; research
     ai-draft-logic.md): a draft report first (positions by round, need hit rate, QBs onto good starters, doubling
     up, specialists, odd picks with reasons), tuned to the research; the pick score uses #34's position values (no
     second scoring; specialists pushed down by them), need as a one-tier tiebreak and an age tiebreak; settled
     positions push away by odds (a young starter or recent high pick; the minus fades as the starter ages and an
     old one becomes a need, no cap); needs refresh after every pick (today's audit is cached for the day), with a
     minus at a position just picked, small at multi-starter positions; tier cliffs make reaches, trade-ups and runs;
     trades tuned to real counts; mocks from the consensus board plus this logic, several outlets; each AI pick's
     reason in the ticker and a post-draft page per team. Original (Rob 2026-11-28, from #38; widened 2026-11-30):
     look at the drafting logic as a whole so teams actually draft logical players.
110. ~~**Play events, play descriptions and the commentary booth**~~ **Done: approved 2026-11-29**
     (proposals/110-play-events-and-calls.md). The sim records each snap's moments (events) and what kind of play it
     was (route, throw type, catch zone, run hole); a commentary library outside the sim runs a two-person named booth:
     a rule database (most specific line wins), angles for what's worth saying (win-probability stand-in until #14),
     broadcast pacing, spotted yardage (exact only for field goals), player character from reputation in visible play
     (never hidden values). Text first (log, ticker), voice in stage 7; ~1,200 first lines, edited in a spreadsheet.
111. **Scouting staff review** (**approved 2026-12-01**, proposals/111-scouting-staff-review.md: your scouts' records side by side, pro scouts too, a season-end review with the director's advice, records move pay and the market) (Rob 2026-11-29, from #76): every scout's track record side by side, for keeping and
     hiring. Scope to be set with Rob before it's written.
112. ~~**Unique coverage actions**~~ **Done: approved 2026-11-30** (proposals/112-coverage-actions.md; research
     fakes-disguise-coverage-actions.md Part B): named rules as data per coverage with existing ratings, by priority
     (motion lock/bump/spin, collisions, stack and bunch rules; then Cover 1 hand-offs, match-quarters checks, cut,
     wall and push; then spy, peel and hug, plaster, red-zone match, mesh under-over); break and drive for every zone
     defender (break by zone coverage, per person-bible.md and the code (Rob 2026-12-09 audit; was "by anticipation"); play the ball, hit the receiver or wrap up); coverage tags in the game plan; a
     pair rule goes wrong by a lapse (late) or a bust (wrong man); in 3D your rule is shown before the snap, and with
     the ball in the air Y picks, X swats, A hits. Original (Rob 2026-11-29): the special jobs inside coverages, e.g. a linebacker collisioning
     (hitting) an underneath route; a secondary handling stack and bunch releases in man (banjo, switch, in-out
     calls); Cover 1 hand-offs on crossers (the robber and the lurk passing a crosser on). **Step 0: research** more
     situations like these before the proposal is written. With the sim (coverage), beside #98.
     **Step 1 built (sim ff074f1, 2026-12-01):** zone defenders contest catches by zone coverage (was man); the
     closest one at the catch swats or hits by his hit-or-wrap tendency; landmarks set how far past his area he
     reaches. Hand-offs as "hold your man" backfired (helped a poor Mike in Cover 4) and wait for the named rules;
     curl-flat and apex keep a fixed sit and reach. All 63 position × zone-call cells checked, none worse. +20 zone
     coverage: −0.19 opponent yards per attempt for all seven, safeties −0.14; corners just short (t 2.0; to recheck
     with #92 and #116). **Then (sim 31b6aba, Rob):** the 3D buttons (A hits, X swats) and zone hand-offs (a lapse
     leaves the new defender a step late; a bust leaves both on one man).
113. **Play style and role fit distribution check** (**approved 2026-12-01**, proposals/113-style-and-role-spread.md; runs once #108 is built) (Rob 2026-11-30, from #108): generate large player pools and check
     that each group's play styles and role fits come out in a good spread (no style empty or above about half the
     group, every role with enough good fits), then tune the generator or the style weights.
114. ~~**AI roster cuts check**~~ **Done: approved 2026-11-30** (proposals/114-ai-roster-cuts.md, research
     ai-roster-cuts.md): a cuts report first; usual position ranges by odds, moved by scheme; round 1–3 picks
     protected into years 2–3, fading; special teams breaks ties for the last spots, weighted by the ST
     coordinator's Influence and the head coach's background; cut-down trades; veteran timing around week 1; a
     reason on every move. Original (Rob 2026-11-30, from #109): the same sense check for AI cut-downs to 53 and practice
     squads: who gets cut and kept by position, value and contract, how often a team keeps too few or too many at a
     position, practice-squad stashing and waiver claims; a report with odd moves and their reasons, tuned to real
     cut-down patterns (research first).
115. **AI sense audit** (**approved 2026-12-01**; tuning fixes to Rob first; play-by-play count approved; proposals/115-ai-sense-audit.md; research
     ai-sense-front-office.md, ai-sense-play-calling.md) (Rob 2026-11-30, from #109): one pass checking that every AI team's decisions read as
     sensible to a fan, the way #109 does for the draft and #114 for cuts. For each area, a report of what AI teams
     do, odd moves flagged with their reasons, checked against real patterns (research first), tuned in soak:
     1. **Free agency:** who signs whom, at what price, by position (no starter money for a second QB behind a young
        starter; spending within the cap plan).
     2. **Re-signings, tags and extensions:** who is kept, tagged or let walk; young stars extended before the market.
     3. **AI-to-AI player trades:** they read sensibly (a contender doesn't sell its starter mid-season); #85 covers
        exploits against you.
     4. **Depth charts and starters:** the best players start; a high rookie QB sits or starts for a reason; a
        struggling starter is benched.
     5. **Cap health over years:** dead money, pushed-forward restructures, cap trouble that lasts; teams don't all
        drift to one cap shape.
     6. **Rebuild or contend:** each team's direction matches its roster and record (sellers and buyers at the
        deadline).
     7. **In-season replacements:** injury signings, IR, practice-squad call-ups and waiver claims fill the right
        positions quickly.
     8. **Staff hires and firings:** owners fire and hire coaches and GMs for believable reasons at real rates; hires
        fit the team.
     9. **Offensive and defensive play-calling** (#97): calls by down, distance, score and time look like real
        coordinators' (run-pass mix, 4th downs, two-minute, coverage and blitz mix), with no repeated-call exploits.
     10. **Game planning** (#97): each AI team's weekly game plan answers its opponent and its own roster (attacks a
         weak corner, protects a weak tackle, leans on its strengths), and changes in the game when it isn't working.
116. **Faster rating-effect test** (**approved 2026-12-01**, proposals/116-faster-rating-effect-test.md: paired plays
     from a library of game states, measured in expected points on the plays each rating can touch, adaptive run
     length, three doses; built by the 3d session after its wiring list, before #92's weight changes) (Rob 2026-12-01, from #92): one player's +20 is mostly lost in the noise at 4,000
     games a row, so most single-player rows can't be read. A faster test mode (or a smarter paired design: shared
     seeds, only the plays he's in, variance reduction) so every rating's effect reads clearly in a sensible run
     time; #92's report and every later tuning check use it. With the 3d session (tools/tune).
117. **Scheme supply check** (**approved 2026-12-01**, proposals/117-scheme-supply-check.md: each scheme fed under a
     third of the league, cover ratio 1.2×, fit cost, price premium, draft flow; college trends drift toward pro
     demand; staff mention scarce roles; runs with #113) (Rob 2026-12-01, from #113): across generated leagues, every scheme (#4) can find
     enough players of the styles and roles it wants, so no scheme is unplayable in some leagues; fixes go to the
     generator first, as in #113.
118. ~~**News filters**~~ **Done: approved 2026-12-01** (Rob 2026-12-01, from #101; proposals/118-news-filters.md: ten grouped kinds, a Following filter, headline muting, remembered filters, and one search box over news, transactions and history): the news feed filtered by kind (moves, staff, business,
     facilities, injuries) and by the people and teams you follow, as the news grows.
119. ~~**Executive Hall of Fame rules**~~ **Done: approved 2026-12-01** as one Hall of Fame for players, coaches and
     contributors (proposals/119-hall-of-fame.md: reporters vote by their lean, 5 seasons after retiring, at most 4 a
     year at 95 %, era-defining only; the set history comes with its hall) (Rob 2026-12-01, from #100): who votes, when an executive becomes eligible,
     how many go in a year and what the case reads (the résumé, #77 awards, titles); #51 names the hall and #100
     shows your case on the legacy page. Players' and coaches' halls follow #27.
120. **Play-action concepts** (**parked 2026-12-01**, Rob: too few play-action concepts to tune to the research;
     the in-game lift, +0.92 a dropback, is on target): when more play-action concepts are added, fix what the 3d
     session found in #98's drill (rulebook §40): the TE cross runs toward the fake into the biters' flow; the boot's
     QB takes the short routes before the deep over; PA cross's outside reads are poor; straight dropbacks gain about
     a yard more under centre than from the gun (research: about equal). Targets then: +2.5 yards an attempt under
     centre, +0.5 from the gun (11 personnel).
121. ~~**Fans' reactions feed**~~ **Done: approved 2026-12-01** (Rob 2026-12-01, from #56;
     proposals/121-fans-voice-and-community.md; Monday talk radio for your market): fans reacting to moves and results (a signing, a cut
     favourite, a losing streak, a new stadium), by fan type (06 O7) and mood, beside players' posts in News; with
     #55's talk radio suggestion. Shows the fans' side of what MG32's fan confidence already measures.
122. ~~**Community work**~~ **Done: approved 2026-12-01** (Rob 2026-12-01, from #56; with #121: a club programme in an
     offseason slot, a "Community club" identity, goodwill softening fans' reaction to bad news): players' charity and community events (a camp, a hospital
     visit), posted and in the news; a small lift for fans and the club's reputation, more from high-loyalty
     players; a counterweight to the negative news.
123. **Scheme eras** (**approved 2026-12-01**, proposals/123-scheme-eras.md: no new trend engine; eras detected and
     named by the media; an almanac Eras page; era-adjusted stat indexes; the set history ships its eras; **built 2026-12-11**:
     eras.h, data/league/eras.json, rulebook 70; era rates for the sim (#141 motion/blitz, #147 caller table) not yet)
     (Rob 2026-12-01, from #117): the league's scheme mix drifts over decades (a run-heavy era, a
     spread era) from coordinators' success (#13) and #117's college trends; the almanac shows each era.
124. **Season in review** (Rob 2026-12-01, from #123; **approved 2026-12-02**, proposals/124-season-in-review.md; **built 2026-12-11**, season_review.h, data/league/season_review.json, rulebook 71; #55 bylines, beat writers and preseason picks, and the game of the year, not yet): a **Year in review page with tabs** at season end
     (Rob 2026-12-02: not an article; **your team is the first tab, with a team picker for any other team**; eight tabs of
     cards picked by data rules, blurbs bylined by #55's national voices), linked from the news and kept in the almanac per season. Rob's sections: stand-out players, coaches, teams and schemes; the
     highest-scoring game; records set; the game of the year (biggest win-probability swings); biggest upsets;
     breakouts and disappointments; the rookie class; best and worst moves (#72 grades); the best hire at each major
     staff position (head coach, coordinators, GM); milestones; farewells (retirements and the Hall of Fame class,
     #119); the champion's story; trends (schemes and eras, #123, and next year's rule ballot, #18); the media's
     preseason predictions graded (#55); your team's chapter.
125. **GM hot-seat behaviour** (Rob 2026-12-01; **approved 2026-12-02**, proposals/125-gm-hot-seat.md: pressure at Low or
     below; All in, Hold steady or Play it safe, each a valuation shift scaled by pressure × his lean; a rare reset into
     a rebuild that slows the fall but buys less under pressure, for you too): as an AI GM's standing with his owner falls (#15), his horizon
     shortens by his personality and by odds: some go all-in (future picks for veterans, older free agents, deadline
     buys), most hold steady, a few play it safe. It shows in his moves' public why lines (#10) and in hot-seat news;
     a desperate GM is one you can trade with.
126. **Betting odds** (Rob 2026-12-02; **approved 2026-12-02**, proposals/126-betting-odds.md: the line shown on every
     upcoming game as real coverage shows it; futures beside the experts' preseason picks; no analytics comparison; a
     league on/off setting; no effect on anything): a fictional sportsbook's lines for every game (spread, total, moneyline), set in
     the week of the game from the teams' strength, injuries and form, moving through the week (the injury report,
     weather, public money), a closing line at kick-off and live odds during the game (from the sim's win probability,
     #14). Shown on the game preview, the scoreboard and the broadcast; reporters and fans quote them (#55, #121);
     results graded against the spread in the season's records. Also: season futures (title, division, awards).
     Nothing in the game bets; it's the world's read on the game. Scope first: how close the line is to the truth
     (the market can be fooled by fog, like everyone else). **Built 2026-12-11** (management; as built in the rulebook's
     "Betting odds (#126)"; not built: experts' picks (#55), award futures, playoff lines, booth / reporter / fan mentions).
127. **Camp theme** (was training camp focuses; Rob 2026-12-02 reworked it: one theme at camp opening, a team-wide buff
     separate from practice, for weeks 1–4 or a scheme, morale or scouting boost; **approved 2026-12-02**: ten themes
     (Install, Conditioning, 1 on 1s, Marathon not a race, Ground and pound, Red zone, Drop back pass, Turnover battle,
     The You You Could Be, Business as usual), rating themes two-sided, every number set by #116 testing; position
     battles every camp;
     proposals/127-training-camp-focuses.md). Original: a camp-wide plan set when camp opens, on top of #22's daily sessions
     and 04 #8's development-against-injury-risk choice: what camp is for this year (install a new scheme, conditioning,
     toughness, position battles, youth development, rest the veterans), which shapes the default session mix, rep
     plans, how hard the bubble players are pushed, and the mood and news around camp. Builds on #22, #19 joint
     practices, #32 conditioning and #107's code of conduct (camp opens with it).
128. **Individual offseason plans** (Rob 2026-12-02; **approved 2026-12-02**, proposals/128-offseason-plans.md): a
     per-player plan set at the end of your season **after your futures signings** (#81 A4), applied to the whole team
     or a position group at once then edited per player (or delegated), running through programme phases 1–3: on his
     own until phase 1 (work ethic counts double), then with your coaches. One goal from the individual training
     options (#133 picks the list); **Put on weight** and **Cut weight** are two of them, in 3 / 6 / 9 lb steps limited by
     position and frame (a cornerback only 3 lb). Check-ins at the start of phase 1 and of camp (Met / Partly / Missed).
     **Weight (Rob 2026-12-02): the offseason plan is the only time a player's weight moves,** and only when a weight
     option is his goal; per 3 lb about +1.5 strength and +1 anchor or leg drive, −1 speed and quickness (reverse for a
     loss); fixed from camp to the end of the season; #32's out of shape stays the camp-time miss.
     **Built 2026-12-11** (mgmt offseason_plan.h / .cpp; data practice.json "offseasonPlan", every number a placeholder;
     progression.md 8b; GameSession offseason_plans / set_offseason_plan / apply_offseason_plan / offseason_plan_talk,
     journalled; Front `plans`). Measured at batch end.
129. **Route conversions by coverage technique** (Rob 2026-12-02; research done 2026-12-02, reports/Route conversions by
     coverage technique.md; **approved 2026-12-02**, proposals/129-route-conversions.md; Rob: **a route converts only when the play design draws it as an option
     route**, no scheme-wide freedom): receivers
     converting routes against what the defender in front of them does, not only man or zone and the safeties (as
     built): a comeback or hitch to a go against a cloud or squatting corner, a go to a stop against a bailing corner,
     an out to a fade against press, others the research finds. The QB and receiver must read it the same way
     (route running, coverage recognition, chemistry); misreads are interceptions. Builds on rulebook §14's
     conversions and #98's option routes and sight adjustments.
130. **Pre-snap reads review** (Rob 2026-12-02; **approved 2026-12-02**: gaps folded into #47, #98, #112 and the rules; two-play
     calls; identifiers with honesty rates; motion as a playbook tag; off-target tuning waits for fuller playbooks; proposals/130-pre-snap-reads-review.md; research
     research_notes/Pre-snap reads catalogue): a review of everything before the snap, both sides, built and
     approved (QB shell and disguise reads, the press alert, side choice, hot throws, run checks, protection and Mike
     ID, the Mike's and safeties' calls, #98's audibles, alerts and tells, #97's tendencies), against research, to
     find what's missing (e.g. no defender adjusts to motion yet, so there's no check to miss).
131. **Drops and offensive line sets** (Rob 2026-12-02; **approved 2026-12-02**, proposals/131-drops-and-line-sets.md: the set
     follows the drop; four play-action looks drawn in the play; ineligible downfield checked; no bonuses, all from
     the play itself): a review and build of the QB's 3-, 5- and 7-step drops (and
     shotgun equivalents) timed to the routes, and of the line's sets by play: pass sets (vertical, angle, jump or
     quick sets), run blocking (zone, gap, power), play-action looks (run-like first steps, and **pulling linemen on
     play action**, e.g. a pulling guard on a boot or counter fake), and how each sells the fake (#98's play-action
     bite reads pass block technique).
132. **Schedule opponent review** (Rob 2026-12-02; **approved 2026-12-02**, proposals/132-schedule-review.md: the rotation for 17+ games;
     game days and primetime slots; weeks 1–2 and the last two always division games; flex; fairness checks; a
     schedule release day; 2-game European road blocks replacing the no-back-to-back-transatlantic rule): a review of how each team's opponents are chosen (01 A1–A6: the
     pro rotation, division twice, one division in each conference, the rest by last season's finish, the extra game,
     international and neutral-site games, byes) against the real league's formula and its fairness (strength of
     schedule, travel, short weeks, primetime spread), and what's built against what's designed.
133. **Individual training review** (Rob 2026-12-02, from #128; **approved 2026-12-02**, proposals/133-individual-training.md: small
     options of 1–3 ratings, Leadership trainable, physical gains all year, the shift capped at 2×, growth shown openly;
     tendency work moved to #137): pick the individual training options, one list for
     in-season individual work (04 #7) and the offseason plans (#128): which goals exist (today strength, speed,
     technique, film, rehab, learn the playbook, a position change; #128 adds Put on weight and Cut weight), what each
     moves and how fast, and how they read on the screens. **Built (management side) 2026-12-11**, as-built in
     progression.md 5b and data/practice/practice.json "training": 41 rating options + Leadership, Learn the playbook,
     Position change (stages with an estimate), Rehab, Maintenance (30+); Weight is #128's hook (not offered); tendency
     work waits for #137. Soak checks not yet audited (20-soak-register).
134. **Cut blocks on quick throws** (Rob 2026-12-02, from #131; **approved 2026-12-02**, proposals/134-cut-blocks.md: drawn with a cut shape in the play;
     the rusher knocked over, staggered or hindered; rules as data, no ban option; a small injury chance): linemen cutting rushers on quick throws (hands down,
     fewer batted passes), the defender's injury risk, and the rules on where cuts are legal.
135. **Defensive keys and run fits** (was linebackers reading the guards; Rob 2026-12-02, from #131; widened after research;
     **approved 2026-12-02**, proposals/135-linebacker-keys.md: front gap rules; one key per defender with a pre-snap read;
     false keys and sideways / downhill bite from existing ratings; run-fit roles by call; rush lanes, contain, spy;
     outcomes from the play, measured curves as checks): a run key for linebackers (a pulling guard pulls
     them, a high hat says pass), on runs and play-action, read by play recognition, and exploited by pull play-action.
136. **Protection calls by front** (Rob 2026-12-02, from #131; **approved 2026-12-02**, proposals/136-protection-calls.md: slide size from the
     first uncovered lineman; the Mike call, redirects, kick-inside, back-only flip, squeeze; the back's two-man read,
     hot and sight; slide away from the first read by default; a pre-snap protection view toggle and sack blame): the slide toward the threat, man protection when the
     centre and both guards are covered, and the calls against overloads, read by the centre's and QB's pre-snap.
137. **Tendency drift and training review** (Rob 2026-12-02, from #133; **approved 2026-12-03**, proposals/137-tendency-drift.md; research pass on real careers before the build): a finer pass on how tendencies change over a
     career, especially how older players naturally drift (experience, a body slowing down, habits settling), then
     tendency training on top. To settle: drift **continuous** (decimals, weekly) instead of one offseason roll; the
     yearly size by age; injuries and weight as they happen; **no career limit** (Rob 2026-12-03: the 1–20 bar
     is the only bound); and **Tendency work** as an individual training option
     (#133's draft: one tendency toward one end, his answer by coachability and ego, up to 0.6 a year
     beyond drift, falling to 0.1 at 33+; about 4.9 over a career, Rob 2026-12-03).
138. **Play library and plays as data** (Rob 2026-12-02, from #129–#135; **approved 2026-12-02**, proposals/138-plays-as-data.md; **parked 2026-12-03** (Rob: needs visual tuning, not applicable yet); about 100 plays per
     offensive scheme to start; one playbook per side, no weekly or call sheets): move the offence's plays out of the sim's
     code into data with a play format carrying every new tag: motion and shifts (#130: type, who moves, snap after set
     or at the snap), the four play-action looks and who pulls (#131), drawn option routes and their branches (#129),
     cut shapes (#134), two-play calls (#130), and each concept's false-key tags (#135). Then fill each scheme's stock
     playbook to realistic volumes (motion about 70–85 % for wide-zone teams down to 40–50 % for tempo teams;
     play-action about 25 % overall), since Rob ruled those rates come from the playbook, not a dial.
139. **Defensive playbooks as data** (Rob 2026-12-02, from #130, #135; **approved 2026-12-02**, proposals/139-defensive-playbooks.md; **parked 2026-12-03** (Rob: needs visual tuning, not applicable yet); renamed: **one playbook per side, no call sheets**,
     Rob 2026-12-02): each scheme's defensive playbook of **about 100 calls** (Rob 2026-12-02), each call a front + a coverage
     variant + a pressure, built from about 25–30 base parts (8–10 coverage families with their variants, 12–18 pressures
     with the coverage behind them, 4–6 fronts): fronts
     with their gap rules (#135), coverages, pressures and Cover 0, simulated pressures, stunts by style, and coverage
     checks against trips, empty, crossers and stacks (#112, #130), with the spill or box call and the safety fit
     style; Cover 0 and blitz rates then come from what's called.
140. **Option offence** (Rob 2026-12-02, from #135; **approved 2026-12-02**, proposals/140-option-offence.md: the family as
     plays; the QB threat from his running and how often the option has been run; the read by coverage recognition
     against the end's aggression and play recognition; defensive answers as game-plan and in-game toggles): read option and its family as plays: dive, QB and pitch
     assignments, the read player left unblocked; the edge's answers (squeeze, slow-play, a safety rolled onto the QB,
     make the give) and the scrape exchange; QB run risk and injuries.
141. **Calibrating estimates from public data** (Rob 2026-12-02, from #129–#135; **approved 2026-12-03**, proposals/141-public-data-calibration.md: FLA will be sold, so commercially licensed open charting and play-by-play data replace the non-commercial competition tracking data; timings from published findings): the public tracking data
     released for the annual analytics competitions, mined to replace estimates: how often each key and tell tells
     the truth, read and reaction times, safety trigger depth and time, the man-or-zone read from motion, option-route
     and play-action outcomes. Downloads need Rob's OK when it starts.
142. **In-game play creator** (Rob 2026-12-02, **future nice to have**, from #138): design your own plays in the
     game on #138's play format (formation, routes and option branches, blocks, motion, play-action look, protection,
     hot routes), checked by #138's playbook checker; the 04 #2 "full play designer later".
143. **Situation-adjusted effects** (Rob 2026-12-03, from #141): a model over the open charting and play-by-play data
     that controls for down, distance, field position, score and time, so each tactic's own effect (play-action,
     motion, blitz, box count, screens, reads) is separated from when it gets called. Replaces #141's raw splits as
     the soak checks' shapes where they differ. **Approved 2026-12-03** (proposals/143-situation-adjusted-effects.md; the adjusted shapes replace #141's raw ones).
144. ~~**Confirm the read-thrown codes**~~ **Done 2026-12-03** (no published definition; inferred from the data's own patterns and **approved by Rob**: 1 first read, 2 second read, CHK checkdown, DES designed throw, SD scramble drill, 0 no throw; research_notes/Public charting rates/notes.md) (Rob 2026-12-03, from #141): find what the charting's "read thrown" values
     mean (1, 2, CHK, DES, SD, 0) from the data's own documentation or its publisher, before the read targets in
     #141 are used.
145. ~~**Unused valuation keys clean-up**~~ **Done 2026-12-11** (all four confirmed unread - the keys are top-level `age` / `contract` and `playerValue.youngAge` / `.headroomShare`; removed from data/trades/trades.json, no reading code to remove) (Rob 2026-12-03, from #69): data/trades/trades.json still carries `age`,
     `contract`, `youngAge` and `headroomShare` inside `playerValue` that the code no longer reads; remove them (or
     wire them if still meant) so the tuning files show only live numbers. Management session.
146. **Close the bad-contract dump hole** (Rob 2026-12-03, from #85): #62's exploit probe 4 (a bad contract dumped on
     an AI team with nothing attached) is still marked should-fail in test_trade_probes.cpp; fix it now, before #85's
     full pass, so taking on a bad contract always needs a sweetener (as the real market prices salary dumps).
     Management session.
147. **AI play-calling tendencies from the data** (Rob 2026-12-03, from #143): how often real teams call play-action,
     screens, blitzes and heavy boxes by down, distance and score (the open charting and play-by-play data), as targets
     for the AI coordinators' calling (#97), so AI teams call tactics when real teams do. **Approved 2026-12-03**
     (proposals/147-ai-calling-from-data.md; a league caller table in data, sim session). The bands of #141, #143
     and #147 are gathered in 20-soak-register.md's league calibration card (2026-12-03).
148. **Play-selection screen, 3D game** (was "playbook visual"; Rob 2026-12-03: the 3D game's playbook for selecting a
     play): the coordinator's suggestions first with his reason and a one-button sub, browse by formation or concept
     with filters, diagrams calling out every variable, a "?" pop-up explaining each part with positives and negatives,
     favourites and order set from the management side; defence the same. **Proposed 2026-12-03**
     (proposals/148-play-select-screen.md).
149. **Pre-play visuals** (Rob 2026-12-03; **scope from Rob first**): what you see between the huddle and the snap:
     both sides' formations and alignments, motion, shifts, the defence's shell and disguise, checks and hot routes
     (#98), pre-snap reads (#130). Not yet scoped.

150. **Final look at the unapproved proposals** (Rob 2026-12-03, from the proposal review, pattern 4; **re-review**):
     #22 practice types, #30 why scope, #32 rust, fatigue and wear and #33 injury impact never say approved, yet others
     build on them. Settle each, including #22's intensity and field-toggle numbers, #31's (built) lapse multipliers
     that it says come from #32 and #32 never defines, and #32's "a good day +1" against #31's take-away-only game form.
151. **#78 sub-facilities, effects and costs** (re-review, pattern 5): about 33 sub-facilities with no effect per step,
     cost scale, upkeep or build size; "disruption" named with no rule.
152. **#7 new commitments, kept or broken** (re-review, pattern 5): "Start next season" and "Start when X leaves" have
     no rule for when they count as kept, and no window or deadline.
153. **#12 "forces a review"** (re-review, pattern 5): what the review is (a to-do, a blocking stop), what happens if
     it's ignored before kickoff, and the sim interface for the 4th-quarter chart.
154. **#16 reputation words** (re-review, pattern 5): the cut points from reputation 1–20 to its five words. (Your
     salary is settled by #16 Q3: asking price from reputation and the market.)
155. **#97 calling thresholds** (re-review, pattern 5): the thresholds the in-game reads use have no sizes.
156. **#109 draft terms sized** (re-review, pattern 5): the new terms in Rob's answers have no sizes.
157. **#140 option scheme and the running rating** (re-review, pattern 5): which scheme runs the option family and which
     rating "running" means for the QB threat.
158. **#128 weight limits** (re-review, pattern 5): how far weight can move in an offseason plan, and whether it moves
     outside the plan at all. _Built with placeholders 2026-12-11 (#128): weight moves only through a plan's weight goal
     (the person Bible; "let himself go over the summer" dropped); the largest step by body group (CB 1 step, tackles,
     guards / centres and DL 3, kickers 1, the rest 2; +1 for a man playing away from the body he was made at, not CB),
     never past the body group's lo / hi (person-rolls.json). Still Rob's to set._
159. **#49 scouting staff cap** (re-review, pattern 5): the hard cap is "specifics TBD" (placeholder 6 college + 2 pro).
160. **#38 college stats owner** (re-review, pattern 5): #38's production blind spot needs college stats; no proposal
     makes them.
161. **#34 slot values to position values** (re-review, pattern 5): how slot values become position values.
162. **#45 role terms on the field** (re-review, pattern 5): what each contract role term means on game day, and how it
     overlaps #40's promises.

163. **Every person carries every rating and scale** (Rob 2026-12-03, **to go back to after the review's open items**):
     proposals that give a rating or scale only to some people break the rule (e.g. #89 round 4: coverage recognition
     "carried by everyone who may catch the ball and the QB"; #44's philosophy scales on GMs only; first applied in
     #14: head coaches carry Analytics ↔ Old school). Every person has every rating and scale; a job just doesn't use
     some of them. Find each such limit across the proposals and reword it.
     **Widened by Rob 2026-12-03:** a player, coach, GM, scout, agent, owner or reporter is just a person. Every
     person carries the 79 player ratings and body traits, the 33 job ratings (business included), personality and
     hidden traits, every tendency, the GM's philosophy scales and the owner's scales. Players carry job ratings and
     GM scales from generation; on retirement into a job they start being used, not created. Job traits (Networker,
     scout biases and the like) are ratings everyone carries, not labels that come with a job. **Hidden:** the 79
     player ratings and the body traits of non-players are never shown; everything else follows the usual display
     rules. **The one exception is you:** the user has no ratings (#16).
     **Wording sweep done 2026-12-04:** #27 (§0 layers, §2 table, §3 summary, preferred schemes, preferences), #89
     round 4, #74 A2, #44, #14, #95 (T1 "coach-read", GMs, T8), #04 review, #15 §7, #42, #55, #09, #17, #13, #68,
     #35 and #29 now say every person carries it and only who **reads** it differs. Retirement values in #13 and #95
     T8 and #68's seeding are now drift targets pending #166 and #165. The methods themselves are #165.
164. **User creation** (Rob 2026-12-03, from #163): how you, the GM, are created at the start of a career. You stay
     the one person with **no ratings** (#16 stands; Rob 2026-12-03). Not yet scoped.
165. **Single person methodology alignment** (Rob 2026-12-03, from #163): one person model across every proposal:
     one generation method, one growth and decline method, one display and fog rule set, and one path between jobs
     (player to coach, scout to GM and so on), replacing per-type methods. Covers the wording sweep in #163 plus
     the methods themselves. Not yet scoped.
166. **Non-player traits drift for players** (Rob 2026-12-03, from #163): a player's job ratings, philosophy scales
     and job traits move over his playing career (by role, experience, the coaches around him), so what he brings to
     a job when he retires reflects that career. Not yet scoped.
167. **Play visuals** (Rob 2026-12-04, from #138): look at the design of an individual play visually, drawn from
     data/plays, to set the design rules and consistency every play follows: how a play is drawn (formation, routes,
     depths and breaks, blocks, motion, the read), what makes a play well formed (spacing, timing, landmarks, who
     protects), and one look for every play, **including how it looks in the 3D game** (merged from #168, Rob
     2026-12-04: the colours, weights and styles of arrows and lines, symbols, labels, the field behind them, on the
     call screen #148 and pre-snap #149). Comes before #138's plays are written and before #139 and #142; feeds
     #148's diagrams. **Scoped 2026-12-04** (proposals/167-play-visuals.md; first sheet: Smash, drawn from the data;
     Q1–Q7 open). Since then (Rob 2026-12-04): #168 (the in-game look) merged in; the look follows the 3D call
     card on a ****a dimmed real field, locked** (dark muted turf, faint lines, hashes, numbers with arrows; the card sits at a real spot on the field); rounded open arrowheads, square route corners; 5 px routes with a dark outline and soft glow**: **thick yellow routes**, **dashed options**, T-ended blocks,
     a dotted QB drop, a magenta **chip and release** (was cyan; Rob 2026-12-04, to keep clear of other games' play art), no read-order numbers. **Q10 approved:** Smash's corner per a
     research pass (six coaching write-ups) runs to the front pylon, caught about 14–20 yards, with one drawn option
     branch (sit down against a deep corner); the coded flatten and push come out of every corner (#129's rule;
     3d session). The route as written is solid; only drawn branches are dashed. **Motion: a white dotted line ending in a snap dot**, then his route in yellow (Rob 2026-12-04). **Players** are filled white shapes over the routes (tight ends diamonds), **labelled by depth-chart rank** (WR1, WR2, SLOT1, SLOT2, TE1–3, RB, FB), so a play shows where your best players line up; the depth chart gets numbered slots and tight ends and a 10-personnel package (Q11, management session). **Also approved (Rob 2026-12-04):** one read per play, no card shows progression numbers (Q5); the existing plays first, then new tags, then defence, with **concepts split by option** into a base play and a named option play (Smash, Smash Sit) (Q6); the drawing script stays with the design docs for now (Q7); play art neutral, team colour only on the title or frame (Q9); **hash width as on the pro field** (18 ft 6 in apart). #167 is the **small in-game call card**; the full view is #169. **Q4: no landmarks** (routes stay in yards from the spot; boundaries are #170). **The small card (Rob 2026-12-04, Q12–Q17):** the field at the real spot, the line of scrimmage and line to gain, labelled players, routes, options, blocks, motion, the QB's drop, and the play's name, formation and personnel; the read in words, throw times and **the read key go on #169's full view only**; drawn at the real yard line and hash (the end zone shows near the goal line); long routes cropped at the edge with a mark, one scale for every card; flipped calls drawn flipped; **runs drawn** (Inside Zone, Power): the back's path orange, slightly thinner than a route, stopping short of the line with its arrow at the gap he takes, no zoom (pass-card scale); line splits checked against coaching sources, the sim's 1.53 yd spacing kept; inside zone's aiming point sits on the guard (the 3d session's fix); **all six runs drawn** (Outside Zone a flatter stretch track, its reads for #169; the sim's counter is a same-side counter, its card titled "Same side counter"; every run from the gun, the sim's one formation); **no overlapping lines** (where two would cross, the later one stops short); **labels below every player**, the QB's too (labels inside discs tried and turned down); **pass concepts one at a time, each against a research pass** (Four Verticals settled: base, Bender on one slot vs two-high, Stop vs a bailing corner, the back's option at 5; the sim's seam read is backwards, the 3d session's fix; Dagger drafted, not settled: dig at 15, seam clearing, the drag drawn short, curl, the back a check-release, Dagger Bend on one slot vs two-high; where two routes must cross, the deeper one is drawn behind; chip and release magenta; a check-release drawn as a white block T (the check) then the release in magenta (Rob 2026-12-04, option B over an all-magenta line with a gap); slants 30 deg off the line); the design rules (spacing, timing, protection, room, completeness) adopted as the checker's rules, numbers tuned as the plays are drawn. **#172 The Routes Bible comes first** (Rob 2026-12-04): each play's routes and read are locked there as it is reviewed.
168. ~~**In-game play art look**~~ **Merged into #167** (Rob 2026-12-04): colours, arrows, symbols and labels in the
     3D game are part of play visuals.
169. **Full play view with explainer** (Rob 2026-12-04, from #167): the full-size view of a play, opened from the
     small in-game call card or the playbook, with an explainer in words: what the play is for, what it beats and
     what beats it, the read in plain language, each drawn option and when it triggers, and who to look for. **The
     read key lives here** (Rob 2026-12-04), in a clearer form than a bare red X marked "key": it must say who he is
     and what his move means (e.g. the flat defender: sinks, throw the hitch; jumps the hitch, throw the corner). Same
     look as #167's cards. Not yet scoped; after #167.
170. **Boundary awareness** (Rob 2026-12-04, from #167 Q4): players know where the sideline and end line are, so
     an out near the sideline doesn't carry out of bounds and a go in the red zone doesn't run through the back of
     the end zone. Today routes are only clipped (3 m inside the sidelines, short of the end line, rulebook 13); this
     makes it football: routes shortened, flattened or turned up by the room left (outs break shorter, gos become
     fades or stop at the back line, corners and posts compress in the red zone), and the QB's throw placed for it. **The QB too** (Rob 2026-12-04): a scramble or rollout knows the sideline (get
     out to stop the clock or stay in to keep it running, by the situation), a throwaway lands out of bounds past the
     line, and throws near the sideline or end line go where the receiver can get his feet down.
     Not yet scoped; the 3d session's sim, on Rob's word there.
171. **Better coverage reads by receivers** (Rob 2026-12-04, from #167's Four Verticals; widened the same day): receivers
     read the coverage better, so drawn options and route adjustments turn on what is really there. Two parts so far:
     (1) **the corner's leverage and depth**: press, off, bail at the snap or squat, and which side he leans; feeds
     the fade-stop (stop vs a bail or off corner, go vs a corner fighting for outside leverage), the boot's comeback
     and later choice routes. The sim doesn't read this today. (2) **The slot seam fix**: the sim's seam read is
     backwards (it bends to the post vs one-high, into the middle safety, and sits at 13 vs two-high). Per the
     research and #129 (convert only when drawn): every plain seam goes straight up with no coded read (Four
     Verticals base, Dagger, Outs, Stick-nod, RB screen), and the two-high bend (one slot only, about 30 degrees
     inside at 12-15, between the safeties at 18-20) runs only on plays that draw it (Four Verticals Bender; likely
     a Dagger option). The sim already reads man or zone and one- or two-high. Not yet scoped; the 3d session's
     sim, on Rob's word there.
172. **The Passing Scheme Bible** (Rob 2026-12-04 as the Routes Bible; renamed Rob 2026-12-05, in three parts:
     Routes, Concepts, Passing plays; **Part 4 The QB under pressure** added and Locked Rob 2026-12-07; the file keeps its path) (from #167; **ahead of #167**): `docs/design/routes-bible.md`, the one
     central place where every route, option, back's job and concept read is defined and locked: per route the stem,
     break type and angle off the line, catch spot, after the break, timing, spacing, drawn options and their
     triggers, how the card draws it, the sim's path and whether it matches, sources and status; per concept the
     drop, key defender, progression, checkdown, hot and the back. Not a scoping job: it is built as each play is
     reviewed in #167, and the sim, the cards and the rulebook follow it. Caught up 2026-12-04 with Four Verticals,
     Smash, Slant-flat and Dagger.
173. **Scramble drill** (Rob 2026-12-04): when the QB leaves the pocket or extends the play, every receiver breaks
     off his route and follows set scramble rules so the QB has someone to throw to on the run: which way to work
     (toward the side he's rolling), deep routes coming back down, short routes working up or to the sideline,
     crossers carrying on to his side, staying in his sight and clear of each other, and getting feet down near the
     sideline (#170). Defenders plaster: zone drops turn to the nearest man. The sim has no scramble drill today
     (rulebook 14's open list); the charting's SD code (#144) is the throw it should produce. The rules go in the
     Routes Bible (#172) from published coaching sources. Not yet scoped; the sim is the 3d session's, on Rob's word
     there.
174. **Regrouped 2026-12-09 into #197 (Offense and Defense).** **More bibles** (Rob 2026-12-04; regrouped Rob 2026-12-05): central locked definitions like the Routes Bible
     (#172) for the other parts of the game, each built as its plays or calls are reviewed, each with fixed fields
     and per-field status. Every word means one thing across them. The list:
     - **Coverage Bible**: every coverage (the shell, each defender's zone or man job, landmarks in yards, drop
       depths, match rules, the rotation and the disguise, what beats it); a **ball skills** section (Rob
       2026-12-05: the defender playing the ball in the air, breaking it up, the interception, tipped balls); and
       the defender's techniques (press, off, bail, squat; from the Techniques Bible, split up Rob 2026-12-05).
     - **Pass Rush and Protection Bible** (Rob 2026-12-05: the Rush and Pass Protection Bibles combined; each rush
       and its pickup defined together): the four-man rush, each blitz and stunt by who comes and through which gap,
       the pass-rush moves; slide, man and half-slide, who picks up whom, the back's dual read, hot and sight
       adjustments; the source of truth for the back's check-release. **Batted balls at the line** (Rob 2026-12-06):
       the swat calculation (in the lane, hands up or keep rushing, the gap and its S-curve) is ruled in the Person
       Bible's height entry; this bible points there and holds the rusher's side (when he gets his hands up).
       **To expand: strip sacks** (Rob 2026-12-07): the rusher going for the ball (chop or rip at the arm) as he
       gets there; the QB's side (ball security) is in the Passing Scheme Bible's pressure notes.
       **The blind side follows the QB's throwing hand** (Rob 2026-12-08, Person Bible): a lefty's blind side is his
       right, so the protection guards that side.
     - **Runs and Blocking Bible** (renamed from Run Concept Bible, Rob 2026-12-05): each run scheme (the back's path
       and aiming point, each lineman's block, the read); receiver blocking, the stalk's block in full, for runs and
       screens alike; and every blocking start that comes before a route (the sold run block, the Leak's; the shown
       pass block, the Delay), so the same block can lead into any route; the Routes Bible's Blocking starts
       section points here.
     - **Formations Bible**, offense and defense (Rob 2026-12-05: expanded; Fronts and Alignments folded in):
       offensive personnel, sets and splits; defensive fronts, techniques (alignments) and the box count. Motion
       and shifts live in the Pre-snap Bible.
     - **Passing and Catching Bible**: #182.
     - **Pre-snap Bible**, offense and defense in one (Rob 2026-12-05: the QB Pre-snap and Defense Pre-snap Bibles
       combined). *Offense pre-snap* (was the QB Pre-snap Bible): what the QB reads before the snap (the shell, the
       box count, leverage, motion tells), the checks and alerts he can make, and when, tied to #141's tells and the
       coverage recognition rating; **offensive motion and shifts live here** (Rob 2026-12-05). Half-field reads
       (Rob 2026-12-04): the QB reads one side of the field on a play, the progression and the drop matching it.
       The stretch to the sticks (Rob 2026-12-05): on 3rd and 4th down, deepening a route to the line to gain is a
       per-route toggle, set in the play before the game and changeable at the line before the snap, not an
       automatic receiver adjustment. The QB's sticks habit (Rob 2026-12-05: needs investigation and tuning): on
       3rd and 4th with 3+ to go, a per-play chance by pre-snap (35% at 0, 80% at 100) that for his first 0.6 s
       after setting he looks past a catch short of the line to gain to the read's other route if it gets there,
       else the short one needs a bigger window (qbread.cpp; doc 12 8.2; the classic QB's older every-QB 1.2 s
       version in passplay.cpp too). *Defense pre-snap*: what the defence shows and reads before the snap
       (alignment, the shell and its disguise, the box, motion checks and adjustments, the calls and who makes
       them).
     - **Person Bible** (Rob 2026-12-05; `docs/design/person-bible.md`, built): every rating, hidden trait,
       personality trait, tendency, proficiency and the overall, each with its definition and status; #184's audit
       fills in where each is read.
     - Also: #177 Situational Football, #179 Tackling, Missed Tackles and Breaking Tackles, #181 Special Teams,
       #183 Schemes. The Techniques Bible is split up (Rob 2026-12-05): the defender's techniques to Coverage,
       release and leverage terms to Routes. Not yet scoped; Coverage and Pass Rush and Protection first.
175. **Route savvy** (Rob 2026-12-04, from #172): a better-run version of each route (the Routes Bible's "Route
     savvy" field: the out stems to 6 and comes back to 5, and so on). Each snap the receiver runs it with a chance
     rising with his route rating at that depth (60 / 40 / 17 / 5% at 99 / 75 / 50 / 30, Rob 2026-12-08; each savvy version a real path, footwork or speed change, no fakes); the separation comes
     from the shape, so it is tuned against route running's existing edge at the break so the two don't double
     count. The card shows the plain route. Built once several routes have savvy versions; the 3d session's sim, on
     Rob's word there.
176. **Hard rules review** (Rob 2026-12-05; research: reports/Situational habits in the sim.md): every hard rule
     in the sim (every player or coach, every time) reviewed one by one and, where it is on-field behaviour, turned
     into a tendency (no absolute rules): the goal-line dive, the AI never kneeling in the end zone, always going for
     it late, QBs never rotating for fatigue, grounding never called, no mug looks inside the 5, every zone defender
     squeezing short of the sticks on 3rd down, the classic QB's every-QB sticks rule, clutch shifting everyone,
     pass-clock throwaways, the third-down back swap and the rest the report marks Hard. Also fix the defensive
     timeout that never fires when tied. Not yet scoped; sim.
177. **Now bible 5 of #197.** **Situational Football Bible** (Rob 2026-12-05; one of #174's bibles; research: reports/Situational habits in
     the sim.md): one locked place defining how players and coaches act by situation (down and distance, field
     position and red zone, score, clock and two-minute, end of half, timeouts, momentum, fatigue, home and away,
     weather), reviewed and defined there one by one; the sim follows it. Covers the missing pieces (spike, Hail
     Mary, offensive timeouts, end-of-half logic in Q2, getting out of bounds to stop the clock, QB risk by score and
     clock, weather) and the playbook's unused situation tags. The 3rd/4th-down stretch toggle and the QB's sticks
     habit stay in the Pre-snap Bible (offense pre-snap). **Play-calling** (Rob 2026-12-05) is a callout here: how AI coaches pick
     plays and build the game plan by situation. **Open note** (Rob 2026-12-08, from the concentration cut): the coach's rare game-management blunder in big moments (was concentration's), to rule here; **press or off by matchup** (Rob 2026-12-08, from release: an elite releaser makes press a gamble). **Note** (Rob 2026-12-09, from the hidden mechanics audit): the AI hurries up in Q2 under 2:00 even when ahead (a loose reading of the two-minute drill that ignores the score); to rule here with the rest of tempo by situation. Not yet scoped.
178. **A button for each ball-carrier move** (Rob 2026-12-05, from the tackle rework, rulebook 18): the human carrier
     picks his move himself - one button (or gesture) for each: spin, dead leg, jump cut, hurdle, stop and go, stiff
     arm, truck, dive - instead of today's juke left/right (whose juke the sim picks by the situation). The AI already
     picks its juke by what the tackler is doing, read with vision; the human's skill would be that read. Layout and
     details to come. Not yet scoped.
179. **Now bible 3 of #197 (Ball Carrying and Tackling).** **Tackling, Missed Tackles and Breaking Tackles Bible** (Rob 2026-12-05; was the Tackling and Pursuit Bible,
     then Two Players Meeting; #180 merged in; one of #174's bibles): the carrier and the defender, from both sides.
     **Running with the ball** (broadened from Jukes and Trucks): every ball-carrier move (juke, spin, dead leg,
     jump cut, hurdle, stop and go, stiff arm, truck, dive, cutback), vision and reading the tackler, what each
     move does, when it works and against which tackle, the ratings behind it; the moves #178's buttons pick.
     **Tackling**: every tackle type (form, wrap, arm, shoestring, gang, strip attempts, the hit stick), how each
     lands by the tackler's ratings against the carrier's, angles and pursuit (the pursuit angle, leverage, keeping
     outside contain, the backside chase), when a tackle is missed or broken. **Ball security and turnovers**
     (Rob 2026-12-05): how he carries the ball, strips, fumbles and recoveries. **To define here** (Rob 2026-12-08,
     from the Person Bible's ball security): **punch-outs and rips** (a second defender going for the ball while the
     carrier is held: when he tries, how well, by his ratings; tackling for now) and **strip sacks** (the rusher's
     chop or rip at the QB's arm; with the Pass Rush and Protection Bible). The carrier's side is ruled (ball
     security). **Switching the ball hand** (Rob 2026-12-08, from the stiff arm): he may need the ball in the far arm to stiff-arm; when he switches, what it costs, ball security. **The defender at the catch point** (Rob 2026-12-08, from catch in traffic): play the ball, break it up (swat or through the hands, by position) or hit, the failed-attempt costs and the jolt (person-bible.md catch in traffic); two or more defenders in arrival order, one ball one man (acrobatic catch). **Turnovers** (Rob 2026-12-09, from the audit): today there are no interception or fumble returns and no defensive touchdowns; not intended, but acceptable until this bible rules returns and recoveries (the nearest body always recovers; the strip sack is a 50% coin). Locked fields like the Routes Bible. Not yet scoped.
180. *(Merged into #179, Rob 2026-12-05: Jukes and Trucks, broadened to running with the ball.)*
181. **Now bible 4 of #197.** **Special Teams Bible** (Rob 2026-12-05; one of #174's bibles): kickoffs, punts, field goals and extra points,
     returns, coverage lanes, onside kicks and fakes; locked fields like the Routes Bible. Not yet scoped.
182. **Now a section of Offense, #197.** **Passing and Catching Bible** (Rob 2026-12-05; one of #174's bibles; QB Drops and Timing folded in): both
     ends of the pass. The drops (each by steps, depth and set time) and the timing they set; throws: each type
     and placement (back-shoulder, touch, drive, on the run, the throwaway; the back-shoulder ball, Rob 2026-12-04,
     a placement the receiver stops and turns back to, not a route); catches: each catch type (contested,
     sideline, over the shoulder, diving), drops and tipped balls. **Batted balls** (Rob 2026-12-06): the QB's release
     point and the swat calculation are ruled in the Person Bible's height entry; this bible points there for the
     thrower's side (release point, release speed, short QBs and passing lanes). Not yet scoped.
183. **Now Offensive and Defensive Schemes sections, #197.** **Schemes Bible** (Rob 2026-12-05; one of #174's bibles): one high-level place for offensive and defensive
     schemes, describing each one's intent (e.g. the West Coast offense, a 3-4 two-gap defense): what it is
     trying to do, its core plays or calls, the players it wants, how it is beaten. The other bibles hold the
     details. Not yet scoped.
184. **Ratings audit: as defined vs as implemented** (Rob 2026-12-05): go through every rating one by one and check
     the sim uses it the way the design defines it (what it drives, how strongly, where), recording each as
     matching, partly or not implemented, or different, with the fix. Builds on #163's every-person-every-rating
     sweep. Not yet scoped; fixes are the sim's, on Rob's word there. **Became official rulings in the Person Bible**
     (Rob 2026-12-05; four steps: gather, propose, Rob tweaks, write). **The body group ruled and Locked 2026-12-06** (height, weight, arm length, hand size)
     (person-bible.md Part 1 §1; their rolls in the new Part 12, Person generation, which will hold every roll in
     person creation; weight clauses dropped; arms link to no rating; hand size shapes ball security and catching at creation only); group 2 started: **speed Locked 2026-12-06** (one
     straight 40-time scale, 99 = 4.22, combine-checked ranges replace #57's; Part 12 speed roll); **acceleration Locked 2026-12-06** (absolute 10-yard split
     scale, 99 = 1.40; it alone sets the burst to top speed); **quickness Locked 2026-12-07** (renamed from agility; the
     short shuttle, 99 = 3.81; drills swapped); **change of direction Locked 2026-12-07** (redirecting at speed; the 3-cone, 99 = 6.42); **balance Locked 2026-12-07** (every body's base; staying up is balance's, tearing free is break tackle's; falling forward a pair with leg drive); **strength Locked 2026-12-07** (bench-based, rating = reps + 56; scales each contact rating, never adds alone; engagements are physics: momentum then the push); **jumping Locked 2026-12-07** (the vertical, 2 points per inch, 99 = 45 in; timing is ball tracking's); **stamina Locked 2026-12-07** (the cost of a play and the capacity; every ceiling 99); **toughness Locked 2026-12-07** (wear and the dip while playing hurt, a third of the willingness; out of the in-game injury chance and out of buy-in; every ceiling 99); **recovery Cut 2026-12-07** (the in-game refill to stamina at ×1.20 to ×1.0; nightly fatigue and weekly wear clearing to healing; healing to be renamed recovery); group 2 done. **Anticipation Locked 2026-12-07** (one reaction lag, steep: 0.03 / 0.12 / 0.25 s at 99 / 75 / 50, marked for tuning; read once; `decisions` cut); the mental roll written in Part 12; **play recognition Locked 2026-12-07** (recognises, anticipation reacts; defence and blockers; the opponent's concept as new work; reading the carrier moved to pursuit; steep, marked for tuning); **anticipation renamed trigger** (Rob 2026-12-07); **scheme discipline Locked 2026-12-07** (the little things right: precision every play, small freelancing, rare busts; contain = discipline × goes for sack; buy-in's freelancing odds cut, its swing on scheme discipline −8 to +2); **pre-snap Locked 2026-12-07** (recognitions that lead to drawn decisions: drawn audible checks, the run flip, the receiver's early option branch, the back's pickup, the hot drawn per play, the disguise, the calls; continuous curves); **leadership Locked 2026-12-07 as a 1–20 personality trait** (rolled almost at random around 10 with small trait pulls; the shared personality drift, no age decline; out of the overall; momentum against per player, resilience out of the momentum dip); **hustle became Motor, a 1–20 personality trait, Locked 2026-12-07** (effort when the play is away; shared drift; buy-in ×0.80 to ×1.10 on the day; out of the overall; the playside late shed is run blocking's); coverage recognition next. **Man coverage Locked 2026-12-07** (where he is: everyone aims at the same spot, a random-direction miss by rating; rub read to play recognition; gentler catch window; QB reads a corner's role grade; closes known gap 13). **Reading the defense Locked 2026-12-07** (was coverage recognition; the offense's read after the snap, now also blockers' stunts and blitz pickups) and **play recognition renamed reading the offense** (defense only); mental group done. **Pocket presence Locked 2026-12-07** (his feel for the rush: felt heat and the breaking point (moved from progressions), the rated slide, eyes downfield while moving, under-fire throws; slipping a sack to break sack; no internal clock; about 90% right at best at 99). **Progressions Locked 2026-12-07** (his eyes on his receivers: the window miss both ways, lock-on and leave-early added, reaching his last drawn read; the eye lag cut to trigger; read types noted to expand in the Passing Scheme Bible). **Arm strength Locked 2026-12-07** (radar scale, 99 = 62 mph; air drag; the ball picked from the moment by ratings; bullet speed by distance; knowing his arm; a physical roll by position). **Short, medium and deep accuracy Locked 2026-12-07** (on-target rates checked against published figures; the miss random in 3D with high and low, shaped by the ball; tight windows accuracy alone). **Throw on the run Locked 2026-12-08** (no flat top; direction toward / across / away; **throwing hand** added as a body fact, across the body ×1.2, the blind side by hand). **Throw under pressure Locked 2026-12-08** (stays on felt heat, no flat top; hit as he throws built). **Play fake Locked 2026-12-08** (the sell with a per-play swing; the pump moves zone defenders toward its target; the AI pumps drawn or on its own under four conditions, tuned to about 3–5% of dropbacks). **Break sack Locked 2026-12-08** (a contest scaled by the rusher's tackling, top-heavy, likely to need tuning; no floor; pocket presence picks the move after the slip). **Release speed Locked 2026-12-08** (today's curve kept, marked for tuning); **passing group done**. **Ball security Locked 2026-12-08** (fumbles per touch ~400 / 130 / 70 / 40; punch-outs added; the strip sack against ball security). **Vision Locked 2026-12-08** (no flat tops; every carrier: returner seams and after the catch). **Break tackle Locked 2026-12-08** (a contest scaled by the tackler's tackling; a rare tear-out of a wrap; momentum full at about 55% of top speed and time with the ball). **Leg drive Locked 2026-12-08** (was trucking, renamed; a pile push from strength × leg drive so a stopped carrier still drives; steeper, marked for tuning). **Stiff arm Locked 2026-12-08** (front and side up to level with him; one factor drives miss, wrap and a strength-scaled shove; closing momentum scales the help; arm length sets the reach; the computer leans to his best moves). **Juke and its five moves parked 2026-12-08** for a full juke type rework (review 4); ball carrying done. **Catching Locked 2026-12-08** (a clean-ball drop 2 / 5 / 9 / 14%, marked for tuning; sim key renamed from hands). **Concentration Cut 2026-12-08** (every rating carries its own failure chance; the per-snap lapse removed; the zone hand-off zone coverage's alone; the coach's blunder left open in #177). **Catch in traffic Locked 2026-12-08** (the defender's three options, play the ball / break it up / hit, with failed-attempt costs; break it up's form by position; the jolt; boxing out to review with hand fighting and route squeeze). **Acrobatic catch Locked 2026-12-08** (renamed from spectacular catch; the edge of reach; the high point by top reach then the swat, about 2.5 points an inch; two or more defenders act in arrival order, one ball one man; the toe tap). **Ball tracking parked 2026-12-08** until the Passing Scheme Bible reviews the catch's costs (placement, adjustment, speed after the catch: a full rework). **Short, medium and deep routes Locked 2026-12-08** (depth from the break's actual depth; the defender's reaction dormant; the short-throw window to boxing out; route savvy 60 / 40 / 17 / 5% and design not fakes; independent rolls, outliers to test; savvy chance cut to 60 / 40 / 17 / 5%). **Release Locked 2026-12-08** (one five-outcome contest against press, most snaps solid or jammed, the whiff steep at the extremes; the release side; every jam in the first 5 yd; press or off by matchup noted for the coverage calls). **Hand fighting Locked 2026-12-09** (a five-outcome contest every 0.5 s on every stem from 5 yd to the break: breaks free, clean, hands on, ridden, smothered; man, match and zone carries; the push by the defender's leverage; working back to the landmark; the squeezed fade's sideline conversion to the Offense Bible). **Route squeeze Locked 2026-12-09** (the defender's side of the same contest; a bad squeezer beaten clean more often). **Boxing out Locked 2026-12-09** (position with the ball in the air, a contest every 0.1 s; technique, mass and balance, no height; sets catch in traffic's options; replaces the short-throw window). **One counter for each rush rating** (Rob 2026-12-09: power by power, speed by footwork, technique by technique; the move inventory in the Defense Bible). **No squeeze on line ratings** (the compression above 75 removed for all). **Pass block power Locked 2026-12-09** (the punch, continuous with a floor; counters power moves; a back's strength is his strength; pickups using the center's ratings sent as F20). **The squeeze sweep 2026-12-09** (proposals/rating-squeeze-sweep-2026-12-09.md): new Person Bible rules: there is always a chance (no hard limits, never 0% or 100%), every person plays on his own card, in-game boosts stop at 99, timings carry the fraction; the hurt tight end's slot sent as F21. **Pass block technique Locked 2026-12-09** (first contact a curve; counters technique moves only; speed rush out of the hand fight; the punch's timing). **Pass block footwork Locked 2026-12-09** (the race to the corner, five bands of one margin; what follows is the rusher's next move; a cut-off rusher comes back; the race to the gap inside; get-off sets the head start, to define with get-off; backs' and tight ends' footwork reaches their bodies). **One counter for each run rating** (power against anchor, technique against shedding, footwork against get-off and quickness). **Run block power Locked 2026-12-09** (the push: five bands of one margin against anchor; out of the shed roll; kick-outs in three phases; double teams undefined until its entry). **Lead block Cut 2026-12-09** (a lead through the hole is the three run phases). **Block types scoped in the Offense Bible** (Runs and Blocking: Blocks (TBD), each a recipe of the three phases). **Run block technique Locked 2026-12-09** (the sustain: five bands against block shedding; first contact as in pass blocking; climbing in phases; holding in the shed bands). **Run block footwork Locked 2026-12-09** (the position contest: against get-off on the line, reading the offense and trigger off the ball; penetration is the Beaten band and the engage roll is gone; the pull's start). **Double teams Locked 2026-12-09** (retention: the share of anchor, shedding and the rush ratings he keeps against two; the offense's combined push and combined technique, the coordination; the helper gets real hands). **Blocking contact Locked 2026-12-09** (Game Day Bodies, blocking-contact.md: a block needs position, not proximity; the angle every tick: square, the ride, glancing; leaving is easy; the band tables become calibration targets). **Take on or avoid a block** to define (Defense Bible). **Blocking in space Locked 2026-12-09** (footwork and technique in the open, replacing the run ones on space blocks; space by block type; the approach; it settles into a regular block). **Pass block and Run block (display) Locked 2026-12-09** (equal averages, display only); **Blocking group done.** **Speed rush Locked 2026-12-09** (the pure bend rush, finishing the corner, speed moves; the race to the gap's four bands; any rusher, the rush plan picks). **The rush plan** and **defensive line techniques** (penetrate, two-gap, set the edge, mush rush) to define (Defense Bible). **Power rush Locked 2026-12-09** (the counter, the push and the shed against anchor with Gets home, the long arm; pass only; physical fatigue). **Technique rush Locked 2026-12-09** (first contact, the counter, the move's result; shedding in the pass rush is technique and power rush). **Tuning values and calibration targets** (Rob 2026-12-09: a rule, and the Locked entries relabeled). **Get-off Locked 2026-12-09** (the snap only: the lag from the ball moving, for defenders attacking at the snap; the offense on the count at 0.05 s; no timing the count; stunts to define; momentum to lean to the home team, Game Day Bodies). **Block shedding Locked 2026-12-10** (getting off a block to tackle a ball carrier; the rush owns getting to a passer, the switch at the tuck or the catch after a reading the offense row; a per-tick shed with time to get off, and run block technique amended to match: the seal replaces finishing; shed toward the ball, across the face costs). **At the end of #184** (person-bible.md "Reviews at the end of #184"): **the stamina review** (fatigue's size in real units across every physical rating, jumping included) **the injury list update** (each injury type's dipped ratings brought in line with the rulings) and **the role weight review** (every role's weights from what each rating does in the sim, a balanced overall; meant to replace the mental roll's talent link) and **the juke type rework**. Each movement rating has plus, rare and minus scout lines, worded differently. Code changes collect in proposals/184-code-changes.md.

185. **The user's audible system in 3D** (Rob 2026-12-07): when the user plays the game in 3D, a fuller audible
     system (calling his own checks and changes at the line). The sim's own play stays drawn checks only (#184,
     pre-snap). Not yet scoped.
186. **Mixed coverage reads** (Rob 2026-12-07, from #184 coverage recognition): when the QB and his receiver read
     the coverage differently (man against zone), the receiver runs one drawn branch and the ball goes to the other:
     miscommunication incompletions and picks. Today the two reads are rolled apart and a mismatch costs nothing.
     Chemistry should shrink it. Not yet scoped.
187. **Disguise as a coaching feature** (Rob 2026-12-07, from #184 coverage recognition): the defensive staff's
     skill at teaching and calling disguises (how late and cleanly the safeties rotate), on top of the game plan's
     disguise quality; a coaching rating or job trait, not a player rating. Not yet scoped.
188. **Regrouped 2026-12-09 into #197.** **Management bibles** (Rob 2026-12-09, from the hidden mechanics audit Q2): management gets the same bible layer as the
     sim, locked fields reviewed one by one: **Contracts and Cap**, **Draft and Scouting** (fog, knowledge, class
     generation), **Development and Health** (progression, practice's effect on growth, injuries; the week itself is #196), **Locker Room** (morale, chemistry, buy-in,
     voices, promises, talks, escalation, story), **Staff and Front Office** (staff, duties, carousel, the GM seat),
     **Owner and Business**, and **League** (schedule, standings, rules, commissioner, spring league). Each starts from its
     section of proposals/hidden-mechanics-audit-2026-12-08.md Part B. **Rule for every bible** (Rob 2026-12-09, Q1 and
     Q9): a rule counts as settled only when it is in a bible, reviewed and approved there; anything only in a proposal,
     a topic doc or the code moves into its bible to be re-reviewed. Where code and a doc disagree: if the rule is
     Locked in a bible, the bible wins and the code is fixed; if not, it goes into a bible set for review. Not yet
     scoped.
189. **Now bible 9 of #197.** **3D Gameday Experience Bible** (Rob 2026-12-09, from the audit Q7): everything about playing a game in 3D around
     the play itself: leaving a game early (**the sim finishes it from where you left**, never a replay from kickoff;
     fix sent 2026-12-09 as F8), quarter length and whether short-quarter games feed season stats, sim the rest,
     the game-day calls the 3D side offers (fourth down, two-point, toss, challenges, onside, kneels, timeouts), the
     call screens, the banners, replays and crowd. Not yet scoped.
190. **Now bible 6 of #197.** **Rules of the Game Bible** (Rob 2026-12-09, from the hidden mechanics audit A12): the rules the sim enforces:
     penalties and their enforcement (spots, half the distance, declines, offsetting), the play clock and the 15 s
     play cap, the ball's plane and first downs (revoked on review), the two-minute warning, overtime (regular season
     and playoffs), challenges and replay, kickoff and touchback spots. Today in 01's rules and the rulebook (what is
     built); moves here to be reviewed. Not yet scoped.
191. **Now bible 7 of #197.** **Game Day Bodies Bible** (Rob 2026-12-09, from the audit A13): bodies over a game: in-game fatigue and the refill,
     cruise speed and effort, loafing, rotation and substitutions, in-game injuries (the chance, the type, playing
     hurt, return), momentum and the home edge. The Person Bible defines the ratings; this rules the system. Not yet
     scoped.
192. **Now bible 8 of #197.** **Sim Bridge Bible** (Rob 2026-12-09, from the audit B1): how management feeds the sim and reads it back: which
     ratings are sent and how (composites, means, conversions), the stand-ins and defaults for unsent ratings, the depth
     chart, packages and who plays where, the coordinators' dials, the game plan's reach into the sim, and how results,
     stats and injuries come back. Not yet scoped.
193. **Now bible 17 of #197.** **Knowledge and Fog Bible** (Rob 2026-12-09, from the audit B8): what the user and each AI team know versus the
     truth: scouting fog, the coach's estimate (morale, personality, hidden traits), what pages and reports may show,
     how knowledge grows, and the AI's own fog. One rule for every screen, so no page leaks the truth. Not yet scoped.
194. **Dissolved 2026-12-09, see #197.** **Media, Fans and Story Bible** (Rob 2026-12-09, from the audit): news and the story engine, the media, the fans'
     voice and community, betting odds, the season in review, awards and the Hall of Fame (today in proposals #10,
     #118, #119, #121, #124, #126 and code; moves here to be reviewed). Not yet scoped.
195. **Now Roster Building, #197.** **Trades, Transactions and Value Bible** (Rob 2026-12-09): how players move and what they're worth. **Value**:
     a player's worth (age, position, contract, scheme fit, the team's window; #9 AI valuation), pick values and the
     trade chart, value seen through fog. **Trades**: finding, offering, countering, accepting, the deadline, the
     draft-day trade cap, For sale tags. **Free agency**: the market, how a player picks a team, tenders (the June 1
     tender), the bottom of the market. **Other moves**: waivers and claims, cuts and the cut-down (#114), the practice
     squad, tags, comp picks. **AI Front Offices** (Rob 2026-12-09: folded in here): how AI teams build and run their
     rosters (signings, trades, the draft board's use, cuts). Contracts and Cap (#188) keeps what a deal is and the cap
     rules. Not yet scoped.
196. **Now Calendar and Weekly Flow, #197.** **Weekly Flow Bible** (Rob 2026-12-09): the week between games: the game plan (coverage tags, call sheets, the
     opponent scout), weekly prep, practice (focus, intensity, wear, individual training #133, joint practices #19),
     meetings, injury reports and who's ready, the depth chart for the week, and the calendar of what happens on which
     day. Training camp and the offseason weeks follow the same frame. Practice moves here from Development and Health
     (#188), which keeps what practice does to growth. Not yet scoped.
197. **The bible structure** (Rob 2026-12-09; replaces the lists in #174 and #188 and regroups #177, #179, #181–#183,
     #189–#196): 19 bibles plus the Person Bible, each with sections. Each bible is one index file holding its sections;
     a section that grows large gets its own file, linked from the index (the Passing Scheme Bible, routes-bible.md,
     is already one).
     - **Reorganized 2026-12-10 (Rob): [bibles-index.md](bibles-index.md) now holds the list (24 bibles: these 19,
       the Person Bible, and four new ones: 20 Controls and On-field Play, 21 Commentary, 22 Visuals, 23 Game Modes,
       Menus and Saves), the one layout every bible follows (branches, entries, a Define section of Terms, Rules and
       Measures, tunables and calibration, cross-references, code changes, change log), the number labels (Tunable,
       Calibration metric, Design target, Fixed, Scale, Derived, Slider, Placeholder), the visibility labels (Shown,
       Fogged, Hidden), the status labels and the rules for every bible.** New branches: practice and training
       (Development and Health), the kick and the snap (Special Teams), movement and physics, perception, and weather,
       field and stadium (Game Day Bodies), officiating (Rules), playbooks (Offense, Defense), line techniques and the
       rush plan (Defense). Management screens, saves and file formats go to Game Modes, Menus and Saves; mechanics
       live in the subject bibles and the Person Bible points to them. Index files: [glossary.md](glossary.md) and
       [tunable-and-calibration-index.md](tunable-and-calibration-index.md). The lists below are the 2026-12-09 record.
     - **People:** **Person Bible** (built): every rating, trait and tendency.
     - **On the field:**
       1. **Offense**: Formations (personnel, sets, splits); Passing Scheme (built, routes-bible.md); Passing and
          Catching (the throw, the catch and its costs; was #182); Runs and Blocking (each run scheme points to the fits
          it attacks); Protection (points to Defense's Pass Rush for each rush's pickup); Offensive Pre-snap (motion,
          shifts, checks); Offensive Schemes.
       2. **Defense**: Formations (fronts, techniques, the box); Coverage (ball skills, techniques); Pass Rush (rushes,
          blitzes, stunts, moves; **each rush and its pickup defined together here**, Rob 2026-12-09 keeping the
          2026-12-05 rule); Run Defense (fits, gaps, force and alley, spill or box; moved from Runs and Blocking);
          Defensive Pre-snap (disguise, checks, calls); Defensive Schemes.
       3. **Ball Carrying and Tackling** (was #179): contact on both sides, plus turnovers.
       4. **Special Teams** (#181).
       5. **Situational Football and Play-calling** (#177).
       6. **Rules of the Game** (#190).
     - **Game day:** 7. **Game Day Bodies** (#191). 8. **Sim Bridge** (#192). 9. **3D Gameday Experience** (#189):
       leaving and resuming, quarter length, sim the rest; call screens, banners, replays, crowd; broadcast and
       commentary (#110).
     - **Management:**
       10. **Roster Building**: Value; Contracts and Cap; Trades and Transactions (waivers, cuts, practice squad, tags);
           Free Agency; Draft and Scouting; AI Front Offices (was #195 with Contracts and Cap and Draft and Scouting).
       11. **Development and Health**: growth, aging, injuries and healing.
       12. **Calendar and Weekly Flow** (was #196): the season calendar (offseason phases, camp, cut-down, the
           deadline, playoffs); the week (game plan, prep, practice, meetings, injury reports).
       13. **Locker Room and Story**: morale, chemistry, buy-in, voices, promises, talks, escalation, the story engine.
       14. **Staff and Front Office**: staff, duties, the carousel, your career and the GM seat.
       15. **Owner, Business and Fans**: owner, budget, brand, sponsors, facilities, fans, media, betting.
       16. **League and World**: schedule, standings, league rules, the commissioner, the spring league, world and
           class generation, history and eras, awards, the Hall of Fame.
     - **Across the game:** 17. **Knowledge and Fog** (#193). 18. **Stats, Analytics and Records** (new): stat
       counting, WAR (playoffs in or out), the analytics department (#14), records. 19. **Difficulty and Settings**
       (new): difficulty, AI help, sliders, which settings may change rules.
     - **Media, Fans and Story (#194) dissolved:** story to Locker Room and Story, fans and media to Owner, Business and
       Fans, awards and the Hall of Fame to League and World.
     - **Waiting "to define" items** (Rob 2026-12-09): the player capsules proposal (proposals/player-capsules.md, "Sent
       to the bibles") lists items for bibles 1-9, 18 and 19 (stepping over, tripping, the hurdle, piles, the dive's
       flight, the reaches by arm length, down by contact, sending height and arm length); each bible takes its own
       when it's written.
     - **Files** (created as stubs 2026-12-09, each with its sections and a **To define** list of waiting items):
       offense-bible.md (Passing Scheme stays routes-bible.md), defense-bible.md, ball-carrying-and-tackling-bible.md,
       special-teams-bible.md, situational-football-bible.md, rules-of-the-game-bible.md, game-day-bodies-bible.md,
       sim-bridge-bible.md, 3d-gameday-bible.md, roster-building-bible.md, development-and-health-bible.md,
       calendar-and-weekly-flow-bible.md, locker-room-and-story-bible.md, staff-and-front-office-bible.md,
       owner-business-and-fans-bible.md, league-and-world-bible.md, knowledge-and-fog-bible.md,
       stats-analytics-and-records-bible.md, difficulty-and-settings-bible.md.
     - **How things get into a bible** (Rob 2026-12-09):
       1. **Capture.** Anything unruled that someone finds (a session, a proposal, an audit, Rob) goes on its bible's
          **To define** list as one line: what it is, where it came from, the date. One owner bible; others point to
          it. Nothing is ruled at capture, and no number is chased: the build may use a plain starting value, marked
          for tuning.
       2. **Review.** When Rob opens a section, its To define items, the code, the topic docs and the proposals are
          gathered, then proposed with labelled parts and Q1, Q2 questions; Rob tweaks.
       3. **Rule.** The ruling is written into the section, **Locked (date)**; its To define lines come off the list;
          conflicting docs get a pointer to the bible.
       4. **Code.** Code changes are collected in a list for that bible (like proposals/184-code-changes.md) and sent
          to the owning session on Rob's word; that session keeps docs/rulebook.md in step.
       5. **Change.** A Locked rule changes only when Rob says so, dated in the bible.
       6. **Track.** This item (#197) notes each bible's progress.
     - The rule for every bible (#188) stands: settled only when reviewed and approved in its bible. Order of work: not
       set. Not yet scoped.

**Long-term nice to have:** fantasy-draft league start.
**Dropped:** weekly injury-risk report (doctor's recommendations cover it); "post a need" (the trade finder and For
sale tag cover it); CBA and lockouts.

---

## Conflicts to settle (found 2026-11-18)
Each needs Rob's call; until then neither version is "current". C1–C38 were settled on 2026-11-18 and folded into the
sections above, except:

- **C9 Setup.** 01 #25 exposes the set history at setup; 09 7b has no history step and says "generated team list"
  though teams are hand-made. **Rob: depends on how long generating the history takes; measure it, then decide.**

## Stale text to tidy (no decision needed)
These are already settled by a later, dated decision; the old text just needs updating in its topic doc.
- 02 #15 old trait list (now 9 traits); 02 #19 and 2b "mentoring TBD" (later, stage 6+); 02 P6 bias 1–2 replaces "one";
  02 code section "peak / regression ages"; 02 and 03 status headers; 02 F7 gap.
- 03 #10 / 02 #20 "scouting director(s)" (now the director of player personnel); 03 #37 / R7 / v1 "head pro scout"
  (now the director of player personnel); 03 code "compliance window" (top-51 is default); mixed 2026 / 2027 money
  years.
- 05 #4a "discipline rating TBD" (merged into Influence).
- 06 #11 and U7 "Light" / "at league setup" (now Off / Delegate / Full, switchable); 06 O6 "skill lists pass 3" (U1).
- 08 v1 '"Why" tooltips' (now a click-open panel); 08 X5 "confidence colours" (now one-colour meter).
- 01 status lines; 01 26/28-team era and alternate-city timing; 07 call-and-result stage.
