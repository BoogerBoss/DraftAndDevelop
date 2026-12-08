# #27 One person model: align traits, knowledge and preferences for every person — proposal

_Status: **approved by Rob 2026-11-19** as the one person model (shared person layer and systems; clutch; coaches'
mind traits; resilience after mistakes; learning fixed; coachability drift; staff potential per rating). Q6 TBD.
Group 3 of the implementation order. Folded into 00 (header, §3, §7) and 02 2a._

## What exists today

**Players**
- **Personality (02 2b; 00 §6):** 9 hidden traits, 1–20: work ethic · professionalism (incl. temper) · coachability ·
  ego · loyalty · competitiveness · resilience · financial ambition · media. Shown as a derived **personality
  archetype** plus scout notes (02 P8, F8). Drifts slowly toward the staff's personality within a per-season cap;
  **events never change it** (02 #19, 2b).
- **Hidden ratings (02 2a; 00 §3):** consistency · injury proneness · injury severity · healing · clutch ·
  concentration · learning · adaptability · penalty proneness · dirtiness · potential. Shown only as scout notes
  (02 F6). 02 2a also lists position proficiency here; it is now a fogged rating (00 §4, #26).
- **Potential is now per rating** (progression.md §2): every rating has a hidden potential; overall potential is
  derived. The prospect profile, growth curve and per-column peak, peak-end and cliff ages are also hidden
  (progression §3, §4, §6).
- **Leadership and hustle** are visible mental ratings (02 2a) but sit outside the growth columns, driven by
  personality, age and experience (progression §9).
- **Tendencies** (02 2a, P2) are playstyle sliders, separate from personality (02 #17).
- **Preferences** (05 L1): the full list, importance 1–20, shown as words.

**Staff**
- **33 ratings, 1–20** (02 P9; 00 §7), incl. the 9 group sliders.
- "Plus for everyone: **9 personality traits**, preferences, potential / peak ages, 1–2 special traits" (02 P9). "Coaches
  have the same personality traits as players" (02 2b).
- **Learning is a hidden trait outside the 33** (02 #21; 00 §7, Rob 2026-11-18): raises growth, slows decline,
  speeds slider drift, keeps play-calling and game preparation current.
- **Coach traits** (04 T1): 1–2 each (QB whisperer … Recruiter).
- **Scouts' biases** (02 P6): 1–2 hidden each. **Preferred schemes** (04 A2): hidden until scouted, then shown.
- **AI GMs** have 7 philosophy scales (03 B9); **owners** 5 personality scales (06; 00 §14).

**Scales disagree.** progression.md §5e calls learning a "hidden trait 1–20"; the code stores all 11 player hidden
ratings at **1–99** (`Player::hidden`, generator mean 50, sd 16), and the sim notes say "11 hidden ratings 1–99"
(sim-integration-notes §2). 02 2a gives no scale.

**Code today** (E:\football\mgmt): players have `hidden` (11, incl. one `potential`), `tendencies`, `personality` (9);
management reads only learning, healing, injury proneness and potential. Staff (`staff.h`) have 24 ratings (the 9
sliders aren't built), the 9 personality traits, preferences, **one** potential (1–20, "ceiling of his fit for his
role"), career ages and coach traits; **no learning** and no preferred schemes per coach.

**What's missing:** one list saying which kind each item is, which scale it uses, who has it, how it changes and
how it is shown. The words "hidden rating" and "hidden trait" are both in use for the same kind of thing.

## Principles
1. **Four kinds, one meaning each:**
   - **Ratings** — skills that are trained and grow (0–99 players, 1–20 staff). Visible through fog.
   - **Personality** — who he is as a person. Same 9 traits for everyone; drifts slowly; events never change it.
   - **Hidden traits** — how his body and mind work. Never trained, never shown as numbers.
   - **Labels** — categories shown as words: personality archetype, coach traits, philosophies, preferences.
2. **Same name, same meaning, same scale** for players and staff where both have it.
3. **Every item must be read by the sim or management, or it is cut** (02 2a rule, applied to staff too).
4. Hidden numbers stay hidden; words for personality and categories (09 6g).

## The design

### 0. One person model (Rob 2026-11-19)
**Everyone in the game is the same kind of person underneath** — players, coaches, scouts, executives, agents, owners,
media. Their job only decides which parts are used. A trait, rating or preference exists **once**, with one name, one
scale, one definition and one look on every screen. Purpose: fewer ratings, standard definitions, continuity across
screens and careers.

**Widened by #163 (Rob 2026-12-03): every person carries every layer.** Players, coaches, GMs, scouts, agents, owners
and media all carry the body layer, the job skills and the job labels as well as the person layer; the "Who" column
below now says only **who reads** each layer. Non-players' 79 player ratings and body traits are carried but never
shown. The one exception is you: the user has no ratings (#16).

| Layer | Read for | Contents |
|---|---|---|
| **Person** | Everyone | Age and origin · the 9 personality traits · mind traits (learning, adaptability, consistency, concentration, clutch), carried by everyone and read where the job reads them · preferences from **one master list** · relationships and memories (#5) · reputation (one ladder, #16) · career history · **knowledge: position proficiency (1–100 per position, #26) and scheme proficiency (1–20 per scheme, #3)** |
| **Body** | Players (everyone carries it; hidden on non-players) | Physical, technical and mental ratings (0–99) · body traits (injury proneness and severity, healing) · penalty proneness, dirtiness · tendencies · leadership, hustle |
| **Job skills** | Coaches, scouts, executives, agents, owners, media (players carry them from generation) | **One shared list of 1–20 job ratings** (02 P9's one staff list, extended); each job uses the ones it needs (an agent: Negotiation, Relationships; a scout: the five Scouting ratings) |
| **Job traits and leanings** | By job | Coach traits, preferred schemes, scout biases, GM philosophy and football beliefs, owner scales: **carried by everyone** (#163), acting only in a job that reads them |

**Continuity:** a player who retires into coaching, scouting, an agency or the media keeps his person layer —
personality, mind traits, preferences, relationships, reputation and **knowledge** (his position and scheme
proficiencies) — and his job ratings, job traits and scales, which he has carried since generation (#163) and which
now start being used, not created. Only the body layer stops being used; it stays on him, hidden.

**Agreed directions (designed in detail where noted):**
1. **Position knowledge is one thing** for players and coaches: coaches' group sliders become **position proficiency**
   (the 25 positions); a coach's effectiveness with a group = his teaching (Technical / Mental / Physical) × his
   knowledge of that group's positions. **Teaching stays separate**: a great former QB can be a mediocre QB coach.
   A player turned coach starts with the proficiencies he earned playing. _Design in #13 (staff loop) and 02 #23;
   touches 00 §7 (sliders, duty table, slider drift)._
2. **Scheme proficiency carries over** from player to coach (same 1–20 scale, 04 A2). _A line in #3 and 02 #23._
3. **Every player carries a stored preferred scheme (#163).** It is seeded at generation from the system that suits
   him (ratings, archetype, where his scheme proficiency is highest) and feeds free agency ("fits my game"), a mild
   mood reason when he's played out of system, and his preferred scheme when he coaches. _Design in #3; drift over a
   playing career in #166._
4. **One preferences list** with the same names and 1–20 importance (shown as words), each item tagged player, coach
   or both. **Everyone carries every item (#163)**; only the ones his job touches move his mood. Read for everyone:
   money, winning, location and home, climate, market and media, stability, facilities, family, loyalty to the club,
   the people he'd work with; read for players: playing time, role, position, scheme fit; read for coaches: authority
   and control, choosing his staff, owner interference, play-calling. Every item carries over a career change. _Design in 05 L1 and #13, worded per #24._

**Shared systems, not only shared traits (Rob 2026-11-19).** Where two kinds of people do the same kind of thing,
they go through **one system**, with different multipliers or small tweaks per job, never a parallel system:
| System | Shared by | Notes |
|---|---|---|
| **Development** (progression.md) | Every person's ratings | **Every rating has its own hidden potential**, overall potential derived (staff too: Q3); **stacked rolls, no named types** (#2: talent, room, every rating on its own; staff backgrounds such as former player, career assistant or analytics hire are facts that nudge the rolls — #13); **development dials** (growth timing, peak start, peak length, decline, with outlier tails); the **weekly step** with job-appropriate inputs (players: practice, snaps; staff: experience doing the job, learning from the staff above him scaled by coachability, his learning and work ethic, facilities where relevant); **peak, peak-end and cliff ages per rating area**; soft and hard potentials (most staff skills are soft). Players stay on 0–99 and staff on 1–20: **same engine, different multipliers** |
| **Preferences** | Every person | **One master list** (above) **and one model** for how preferences work: importance 1–20 shown as words, how they drive mood (met / unmet), job and contract choices (free agency, coaching vacancies, interviews), negotiation asks and walk-aways, and how they shift slowly with age and career. Each item tagged player, coach, both, or other jobs (agents, executives) as those are designed |
| **Mood and morale** | Players and staff | One model, one set of words (#13 already uses the player morale words) |
| **Contracts and negotiation** | Players and staff | One system: asks, factors, Why? rules (#30), walk-aways |
| **Relationships and memories** | Everyone | One store (#5) |
| **Retirement** | Players and staff | One model: age, decline, personality, money, health or burnout |
| **Reports and fog** | Judging players and judging staff | Who judges, how accurately, bands and words (#25, #28) |
| **Consistency, clutch, concentration** | Players and coaches | Already shared (#31, §2) |

**Rule for every later proposal:** look for an existing shared system before designing a new one; if one kind of
person needs something different, add a multiplier or a small tweak to the shared system.

**Mapping still to do, in each system's own proposal:** owners' 5 personality scales onto the 9 traits, keeping only
true owner-only items as labels (#15) · GM philosophy split into personality (from the 9 traits) and football beliefs
(GM labels) (#9) · agents as people with Negotiation and Relationships (#13 / #16 / negotiation) · media members as
people if they become characters.


### 1. Names and scales
- Call the hidden items **hidden traits** everywhere (00 §3 "Hidden" and 00 §7 "hidden trait" become one term).
  "Rating" means a trainable skill only.
- **All hidden traits and personality traits use 1–20**, players and staff alike. They are coarse "how much" values;
  1–99 adds false precision, and learning must be one scale on both sides (progression §5e already says 1–20). The
  sim reads them through its adapter, so only the conversion changes (old ÷ 5, rounded, for saves).
- Potential leaves the hidden-trait list: it is his **development rolls** (per-rating potentials, room, dials; #2), not one number.

### 2. The one list

| Item | Kind | Scale | Players | Staff | Changes | Read by |

_Since #163 (Rob 2026-12-03) everyone carries every row: the Players and Staff columns now say who **reads** it. "No" means carried but not read (and, for non-players' body rows, hidden)._

|---|---|---|---|---|---|---|
| Work ethic | Personality | 1–20 | Yes | Yes | Slow drift (02 #19) | Players: practice grade (progression §5d), offseason adherence (04 P2), extra training, hustle (§9). Staff: slows the fade of teaching with age (02 #21 "80-hour weeks"), burnout tolerance |
| Professionalism | Personality | 1–20 | Yes | Yes | Slow drift | Players: practice grade, morale floor and loafing (05 L2), conduct and temper (05 L8). Staff: conduct, how he handles losing his job or duties |
| Coachability | Personality | 1–20 | Yes | Yes | Slow drift | Players: practice grade, drift toward staff (2b), tendency coaching (#4), scheme learning (#3). Staff: how willing he is to take the head coach's direction; chance his preferred scheme shifts (04 A2) |
| Ego | Personality | 1–20 | Yes | Yes | Slow drift | Players: role acceptance, demands (2b), resisting tendency changes (#4). Staff: wants control (coach preference), friction when duties move (04 A4) |
| Loyalty | Personality | 1–20 | Yes | Yes | Slow drift | Contracts, re-signing, reaction to rumours; staff: openness to interviews elsewhere |
| Competitiveness | Personality | 1–20 | Yes | Yes | Slow drift | Winning preference, hustle (§9); staff: winning preference, walking away on top (02 #21) |
| Resilience | Personality | 1–20 | Yes | Yes | Slow drift | Boiling point (05 L7b), mood recovery, playing hurt; **in games (Rob 2026-11-19): a short dip after his own mistake** (an interception, fumble or drop: low resilience plays a bit worse for the next few snaps; one-sided). Staff: hot seat, losing streaks, burnout; **after a costly call or turnover, a low-resilience play-caller's next few calls dip briefly** |
| Financial ambition | Personality | 1–20 | Yes | Yes | Slow drift | Negotiation, holdouts (03 R13); staff: salary demands |
| Media | Personality | 1–20 | Yes | Yes | Slow drift | Stories, press (05 S6) |
| **Learning** | Hidden trait | 1–20 | Yes | Yes | **Fixed for everyone** (Rob 2026-11-19) | Players: technical and mental growth ×0.8–1.2, scheme and position proficiency speed (progression §5e), rookie readiness, settling after a move. Staff: growth, decline, slider drift, staying current (02 #21), scheme proficiency growth (#3) |
| Adaptability | Hidden trait | 1–20 | Yes | **Yes** | Fixed | New city or country, travel fatigue (00 §9). **Coaches: settling into a new club** — a small dip in his effective ratings for his first weeks, shorter with high adaptability, bigger for a move abroad |
| Consistency | Hidden trait | 1–20 | Yes | **Yes** | Fixed | Off days (#31). **Coaches: an off game** — play-calling and game management below his ratings for that game, the same one-sided table |
| Clutch (was composure) | Hidden trait | 1–20 | Yes | **Yes** | **Grows a little with big-game experience** (Rob 2026-11-19): about +1 per two seasons of real playoff and late-and-close snaps, at most +3 in a career, never past 20 | Sim: **two-sided** in big moments, about −5 to +5 (#31, Rob 2026-11-19); reverting to old habits under pressure (#4). **Coaches: play-calling and game management lift or drop in big games** |
| Concentration | Hidden trait | 1–20 | Yes | **Yes** | Fixed | Sim: lapses (drops, busts); busts also scale with scheme knowledge (#3). **Coaches: the rare game-management blunder** in a key moment (a wasted timeout, a clock or challenge mistake, a wrong fourth-down call) |
| Penalty proneness | Hidden trait | 1–20 | Yes | Carried, not read | Fixed | Sim: how often flags |
| Dirtiness | Hidden trait | 1–20 | Yes | Carried, not read | Fixed | Sim: which kind of flag |
| Injury proneness | Hidden trait | 1–20 | Yes | Carried, not read | Rises with serious injuries and age (#33, #32) | Injury model (00 §9) |
| Injury severity | Hidden trait | 1–20 | Yes | Carried, not read | Fixed | Injury model |
| Healing | Hidden trait | 1–20 | Yes | Carried, not read | Slowly falls with age (#33) | Recovery speed, potential loss (progression §7) |
| Development profile | Hidden | — | Rating potentials, prospect profile, growth curve, per-column ages, cliff age (progression §2–6) | Potential and career ages (02 #21) — see question 3 | Rating potentials only through injuries (progression §7) | Growth and decline |
| Scheme proficiency | Rating-like (fogged) | 1–20 per scheme | Yes | Yes | Grows and fades (#3) | Sim, learning period |
| Leadership, hustle | Rating (outside the columns) | 0–99 | Yes | Carried, hidden; not read (Influence is the staff equivalent, and players carry Influence too) | Progression §9 | Sim, hierarchy, mentors |
| Tendencies | Playstyle | 0–99 | Yes | Yes (coach tendencies, #95; player ones frozen, T7) | Coaching (#4), drift (#137) | Sim AI; coach tendencies read for coaches |
| Coach traits | Job trait | 1–2 each | Carried (wakes when he coaches) | Coaches | Fixed (a new one is a later idea) | 04 T1 effects |
| Scout biases | Hidden | 1–2 each | Carried | Read when he judges players (scouts, director of player personnel; GMs and coaches as #165 decides) | Fixed | Scouting grades (02 P6) |
| Preferred schemes | Label | 1 offence + 1 defence | Carried (seeded from his fit, item 3) | Read when he coaches | Can shift (04 A2) | Hiring, fit, play-callers' schemes |
| GM philosophy | Scales | 7 scales (03 B9) | Carried | Everyone carries; read by GMs and executives (Analytics ↔ Old school also by head coaches, #14) | Slow | AI GM decisions |
| Preferences | Label (importance 1–20, shown as words) | — | Every item; player items read | Every item; coach items read | Slow with age | Mood, negotiation |

**Notes on the overlaps** (kept apart on purpose, each with its own job):
- **Clutch vs resilience:** clutch is in the moment (hidden); resilience is afterwards (personality), as 2b says.
- **Concentration vs consistency:** concentration = lapses (a dropped ball, a blown assignment); consistency = how
  much his level swings play to play and game to game.
- **Coachability vs learning:** coachability is **willingness** (personality, can drift); learning is **capacity**
  (fixed). Progression already reads them in different places (practice grade §5d vs column multiplier §5e).
- **Professionalism vs penalty proneness:** off-field and temper vs on-field flags.
- **Staff "Influence" vs personality:** Influence is a trained rating (how well he motivates and disciplines);
  personality is who he is and what players drift toward.

### 3. Who has what, in short
**Everyone carries everything (#163, Rob 2026-12-03)**: the 9 personality traits, the mind traits, the 79 player
ratings and body traits, the 33 job ratings, every tendency, job traits, preferred schemes, scout biases, the GM and
owner scales, every preference, scheme proficiency and development rolls (#2). You, the user, are the one exception
and have no ratings (#16).
- **Read for players:** the player ratings, body and flag traits, player tendencies, leadership and hustle.
- **Read for staff:** the 33 job ratings, coach tendencies, job traits, preferred schemes, scout biases, GM philosophy
  (each job reads its own).
- **Carried but not read is not hidden** (Rob 2026-12-04): a rating, scale, tendency or trait his job doesn't read
  ("asleep") has no effect but is shown like anything else, with the usual fog. A player's job ratings and traits
  can be seen while he plays.
- **Hidden:** non-players' 79 player ratings and body traits are never shown. The body and flag traits stay on a coach
  but nothing reads them; he does use the on-field mind traits (Rob 2026-11-19) for play-calling and game management.

### 4. How each kind changes
- **Personality:** players as 02 #19 and 2b (drift toward staff, culture, age; per-season cap; events never).
  **Coaches (Rob 2026-11-19):** drift with age, and **young coaches drift toward the coaches above them** (the head
  coach; the coordinator over a position coach), **scaled by coachability**, fading with age and experience, capped
  per season, never toward players or juniors; events never change it.
- **Coachability vs learning for coaches:** coachability (openness) decides whether and how much he absorbs from the
  staff above him: slider drift (02 #21, upward only), preferred-scheme drift (04 A2) and personality drift. Learning
  (capacity) decides how fast the skill part sinks in, his own slider growth from coaching a group, scheme proficiency
  growth and staying current. Personality drift reads coachability only.
- **Hidden traits:** fixed for life, except injury proneness (up after serious injuries and with age) and healing
  (slowly down with age), both owned by #33 / #32.
- **Labels:** archetypes are recalculated from current traits (02 P8); coach traits fixed; preferred schemes can
  shift (04 A2).

### 5. Coaches' personality label
09 6b shows a "personality label" on the coach header. The player archetypes (Captain, Diva, Coaster,
Locker-room cancer…) read wrong for coaches. Use the same derivation (closest profile of the 9 traits, 02 P8) with a
**coach list**, e.g. Workaholic (work ethic) · Company man (loyalty, professionalism) · Climber (ego, financial
ambition) · Showman (media, ego) · Steady hand (resilience, professionalism) · Firebrand (competitiveness, low
professionalism) · Mercenary (financial ambition, low loyalty). Names must not repeat a coach trait (04 T1, e.g.
"Player's coach"). Placeholder list.

## What you see
- **Personality** (players and staff): the archetype label plus notes, words only, fogged (02 F8; 09 6g).
- **Hidden traits:** scout notes only, never numbers, **for your own people too** (00 §3): "picks things up quickly",
  "plays tight in big games", "has kept up with the game" (a coach's learning). Players: scouts' mental and
  character skills and the medical staff judge them (02 2a scouts section). **Coaches' learning:** shown through
  interview notes and his history (scheme history, how his play-calling has aged).
- **Coach traits and preferred schemes:** labels once scouted (04 A2, T1).
- **Staff ratings:** numbers for your own staff, words for others (00 §7, 09 6b); learning is not one of them.
- **Front Office Handbook** (09 6f): one page listing the four kinds and what each does.

## AI teams
Same lists, same rules. AI GMs and AI hiring read the same fogged notes you do.

## Interactions
- **progression.md:** learning ×0.8–1.2 (§5e) on the 1–20 scale; personality in the practice grade (§5d); per-rating
  potentials (§2) replace the single potential.
- **#3 scheme knowledge:** learning and coachability set learning speed; concentration scales busts.
- **#4 tendencies:** coachability and ego set how far and how fast; clutch sets reverting under pressure.
- **#8 mentoring, #13 staff loop:** personality drift and coach growth read this list.
- **#33 injuries:** owns how injury proneness and healing change.
- **#24 wording:** the word ladders for notes and labels.

## Build notes
- **Data:** `ratings.json` hidden list drops `potential`, rescales to 1–20, gains a short `drives` text per trait
  (as personality has); `staff.json` gains `learning` (hidden) and the coach archetype list; preferred schemes per
  coach (with #3).
- **Code:** `Player::hidden` 1–20 (migration ÷ 5); potential becomes per rating (progression build); `Staff` gains
  learning and preferred schemes; the generator rolls staff learning (mean 10.5, sd ~3.4 like free traits).
- **Sim hand-off:** sim-integration-notes §2 updates the hidden list and scale.
- **Docs to tidy on approval:** 00 §3 (term and scale), 00 §7, 02 2a hidden list (potential, proficiency), 02 P9
  ("special traits" = coach traits).

## Questions for Rob
**Answered 2026-11-19:** Q1 1–20 for every trait · composure renamed **clutch**, two-sided, growing a little with
big-game experience · Q2 changed: **coaches get learning, adaptability, consistency, concentration and clutch** (not
the body or flag traits) · **resilience** also gives a short in-game dip after a player's own mistake, and after a
costly call for a play-caller · **learning fixed for everyone** · Q4 changed: coaches drift with age, and young coaches
drift toward the staff above them by **coachability** · Q5 a separate coach personality-label list: **yes** (to be
edited later) · Q7, Q8 settled (#33 §7b).
**One person model (§0): approved in principle (Rob 2026-11-19)**, with the four agreed directions and **shared
systems** (development for every rating incl. staff, one preferences model, mood, contracts, relationships, retirement,
reports; same engines with different multipliers; staff 1–20, players 0–99).
**Q3 answered: yes** — staff potential per rating, through the same development engine (#13 designs the staff instance).
**Open:** 6. Hidden traits fixed for life except injury proneness, healing and clutch? _TBD (Rob)._
