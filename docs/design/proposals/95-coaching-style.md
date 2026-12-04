# #95 Coach tendencies (with the coaching style slider) — proposal

_Status: **approved 2026-11-26** (written 2026-11-26, **rewritten the same day**; Run ↔ pass, Tempo, Trick plays and in-game patience added by Rob: Rob combined #95 with the full
coach tendencies that #4 deferred on 2026-11-19, and asked that coaches use **the players' Aggression tendency**, not a
new one). Group 8. Every number is a placeholder to tune. body updated to the answers 2026-12-03 (proposal review):
run ↔ pass split, GMs settled, drift per #4 Q3._

_Change 2026-11-29 (Rob, #47 Q3): **Run ↔ pass is split in two**: **Offence run ↔ pass** (run first ↔ pass first)
and **Defence run ↔ pass** (built to stop the run ↔ built to stop the pass), each rolled on its own, so a coach can
lean run on one side and pass on the other._

## What exists today
- **Players' tendencies** (#74, approved): 1–20, 10 = neither end; choices, not quality; seeded as odds from
  personality; drift capped ±1 a season. One of their drift sources is "toward his position coach's and coordinator's
  style", which was never defined.
- **Coaches have no tendencies.** #4 deferred them (Rob 2026-11-19: "tendencies introduced for coaches").
- **Four coach traits are really two scales** (04 T1): **Taskmaster** and **Player's coach**; **Aggressive** and
  **Conservative**. Where they're read:
  - Taskmaster / Player's coach: coach fit (#87, room.cpp), practice fatigue (#32: ×1.12 / ×0.92), team talks (#88,
    talks.cpp: a Taskmaster demands), growth and discipline (04 T1).
  - Aggressive / Conservative: the head coach's game-day calls (#14: 4th downs, 2-point tries; "+0.1 / −0.2" leans)
    and his lean in the game simulation (00 §9).
- **Game-plan dials** (#74 A5): QB Play it safe ↔ Take shots; defence Disciplined ↔ Gamble; carriers Protect the ball
  ↔ Fight for yards; returners Safe ↔ Take chances. When delegated, the coordinators set them.
- **GMs** have an **Aggressive ↔ cautious** philosophy scale (#44, built).

## Principles
1. **One person, one list.** A coach's tendency uses the players' tendency of the same meaning wherever one exists
   (Rob: the same Aggression). A coach-read tendency (everyone carries it, #163) is added only where no player tendency fits.
2. **Tendencies say what he chooses, never how well.** Quality stays in ratings and the remaining traits.
3. **Replace, don't add:** four traits become two of the tendencies.
4. **Same model as players:** 1–20, seeded from personality as odds, slow continuous drift (#137, #4 Q3), words on
   #24's ladder.

## The design

### T1. The coach tendencies
| Tendency | Shared with players? | Ends | What it decides for a coach |
|---|---|---|---|
| **Aggression** | **Yes: the same tendency** (QB, defenders) | commits early ↔ waits to confirm | Head coach: 4th downs, 2-point tries, onside kicks, how early he uses timeouts and challenges. Coordinators: where he sets his unit's game-plan dial when delegated (OC Take shots; DC Gamble; special teams Take chances). Replaces Aggressive / Conservative |
| **Patience** | **Yes: the same tendency** (runners) | waits ↔ goes now | When he holds the depth chart (delegated): how long he sticks with a struggling starter and how slowly he brings a rookie in, vs a quick hook. **In games** (Rob 2026-11-26): how quickly he changes his game plan when it isn't working; a patient coach sticks with it longer, an impatient one switches early (how *well* he adjusts stays with ratings and #97) |
| **Offence run ↔ pass** | No: coach-read (players carry it asleep, T7; Rob 2026-11-26; split 2026-11-29) | run first ↔ pass first | Offensive play-callers: the run / pass balance of his calls in neutral situations, on top of his scheme |
| **Defence run ↔ pass** | No: coach-read (players carry it asleep, T7; split 2026-11-29) | built to stop the run ↔ built to stop the pass | Defensive play-callers: more in the box ↔ more in coverage in neutral situations, on top of his scheme |
| **Tempo** | No: coach-read (players carry it asleep, T7; Rob 2026-11-26) | hurry-up ↔ huddle and use the clock | Play-callers: his pace in neutral situations, using the sim's three paces (normal, hurry-up, burning clock). Situations still override it (two-minute drill, protecting a lead) |
| **Trick plays** | No: coach-read (players carry it asleep, T7; Rob 2026-11-26) | loves gadgets ↔ never | Play-callers and the head coach: how often he calls fake punts and field goals, reverses, flea-flickers, trick onside kicks. **Read once #47 adds trick plays to the sim**; until then it exists and shows, but nothing calls them |
| **Coaching style** | No: coach-read (players carry it asleep, T7) | Player's coach ↔ Taskmaster | Practice intensity and fatigue, coach fit with players, team talks (demand or rally), a small growth vs morale lean. Replaces Taskmaster / Player's coach |

The other coach traits (QB whisperer, Technician, Teacher, Motivator, Scheme guru, Evaluator, Innovator, Recruiter)
stay as traits: they're about how well, not what he chooses. Play-calling by situation stays in **#97**; each Run ↔ pass is only his neutral-situation balance.
With the split that makes **seven** coach tendencies (Rob's answers below say six, from before the split).

### T2. Where they come from (as #74 A3)
10 plus a lean from personality, plus a roll. Placeholder leans:
- **Aggression:** competitiveness and ego up; professionalism and resilience down (as players).
- **Patience:** loyalty and resilience up; competitiveness and ego down.
- **Offence run ↔ pass** and **Defence run ↔ pass**, each rolled on its own: mostly from his scheme preference and
  his background on offence or defence; personality barely moves them.
- **Tempo:** his scheme (spread schemes lean hurry-up) and competitiveness up; patience down.
- **Trick plays:** ego and competitiveness up; professionalism down; aggression adds a little.
- **Coaching style:** professionalism, work ethic and competitiveness toward Taskmaster; loyalty and low ego toward
  Player's coach.
- **Existing saves:** Taskmaster → 15–18, Player's coach → 3–6, Aggressive → aggression 15–18, Conservative → 3–6;
  a coach with neither is rolled as new.

### T3. Drift (continuous, #4 Q3)
_Changed by #4 Q3 (approved 2026-12-03): coach tendencies drift **continuously** like players' (#137), a little every
week, at #137's **judgement** sizes by the coach's age band; no ±1 a season cap. The pushes below are kept._
- **Experience:** a little toward the middle.
- **Results:** a gamble that cost a game nudges aggression down; one that won it nudges it up (small).
- **His personality:** toward the lean his current personality gives.
- **A young assistant:** toward his head coach's or coordinator's values, scaled by his coachability.

### T4. Coaches shape players (defines #74 A4's "coaching" source)
For a **shared** tendency, a player drifts toward **his coach's own value** of it: an aggressive DC slowly makes his
defenders more aggressive; a patient running-backs coach makes his runners more patient. Position-only tendencies
(throws deep, ball hawk…) drift toward the unit's game-plan dial, as #74 already says.

### T5. What the readers do with them (scaled, not on/off)
| Reader | With the tendencies |
|---|---|
| Head coach's game-day calls (#14) | aggression sets his lean: replaces the +0.1 / −0.2 trait leans with a straight line, the same sizes at the ends, zero at 10 |
| Game-plan dials when delegated (#74 A5) | each coordinator's aggression sets his unit's default, then the opponent report and the score move it as today |
| Delegated depth chart (#12) | patience sets how many bad games before a starter is benched and how fast a rookie is played |
| Coach fit (#87) | the player's preference against the head coach's style: closer = plus, further = minus |
| Practice fatigue (#32) | ×0.92 (style 1) to ×1.12 (style 20) |
| Growth and morale (04 T1) | a small growth and discipline lean toward Taskmaster, a small morale lean toward Player's coach |
| Team talks (#88) | demand or rally by odds leaning with his style |
| In-game adjustments | patience sets how many bad drives before he changes the plan (#97 decides how good the change is) |
| Pace (sim) | tempo sets his neutral pace: hurry-up share from about 0 % (huddle) to 40 % (hurry-up), placeholder |
| Trick plays (sim, after #47) | sets the chance of a gadget call when one fits, from about never to a few a game |
| Play-calling (sim) | offence run ↔ pass shifts the neutral-situation run share by up to about ±8 % around his scheme's |
| Defensive calling (sim) | defence run ↔ pass leans his neutral-situation calls toward more in the box or more in coverage. _Open: the size of the lean._ |

### T6. What you see
- **The coach page** (#71): a Tendencies block in Profile, in the same place and look as players' tendencies.
- **The ends shown depend on the job** (same tendency, his job's meaning): a QB's aggression reads "commits early ↔
  waits to confirm", a head coach's "goes for it ↔ plays it safe". Next to the tendency is its word; the ends show
  in More info.
- **Words** (#24 two-ended ladder): e.g. Very cautious · Cautious · Balanced · Aggressive · Very aggressive; Quick
  hook · … · Very patient; Player's coach · Easygoing · Balanced · Demanding · Taskmaster.
- **Fog:** your own staff show numbers; other coaches show words. An opponent's aggression is also visible in his
  record (#14's data hub: 4th-down go rate).
- **Hiring:** "Fits 31 players, clashes with 9" from the room's coaching-style preferences.

## GMs (settled)
#44's **Aggressive ↔ cautious** GM scale **is the same Aggression tendency** (Rob 2026-11-26): same name and words, no
change in what it does. GMs carry every tendency (all 15 player tendencies and the coach ones) like every person
(#163); Aggression is the one a GM reads.

## Not in scope
- New ratings or player preferences.
- Situational play-calling (#97).
- Changing any player tendency.

## Soak checks
| Check | Target |
|---|---|
| League 4th-down go rate | unchanged within 5 % of today |
| Average practice fatigue | unchanged within 1 % |
| Coaches at each end of each tendency (≤ 5, ≥ 16) | about 1 in 6 each |
| Players' average aggression after 10 seasons | no drift to an end (coaches pull both ways) |

### T7. Players carry the coach tendencies asleep (Rob 2026-11-26)
- **Everyone has every tendency** on the person layer. A player has both Run ↔ pass tendencies, Tempo, Trick plays
  and Coaching style from the start, seeded from personality; nothing reads them while he plays, and they stay hidden.
- **They drift continuously toward his coaches** (#4 Q3: one drift rule for every person; scaled by his
  coachability; _Open: the sizes, presumably #137's coaching-and-habit limits_): Offence run ↔ pass toward the
  offensive coordinator, Defence run ↔ pass toward the defensive coordinator, Tempo toward his side's coordinator; Trick plays toward the play-caller and head coach; Coaching style toward his head
  coach and position coach.
- **When he becomes a coach they wake up** with his career in them; Why? names the source ("Demanding: 7 seasons under
  a Taskmaster head coach"). A coach's player-read tendencies stay frozen.

### T8. A retired player's position-group sliders read his whole career (Rob 2026-11-26; extends #13)
_Since #163 (Rob 2026-12-03) a player carries his job ratings from generation, so these values are what his playing
career has moved them to by retirement (#166 designs that drift), not values created at the switch. Until #166 is
designed, the ranges below are the targets that drift should reach._
- **Every group he played** counts as his own group (slider 14–18), not just his last position: a safety who spent
  three years at corner, a converted tight end (TE and OL).
- **Seasons played** set where in 14–18 he starts: a 12-year veteran near 18, a 3-year backup near 14.
- Nearby groups 8–12, Teaching 5–10 and the rest of #13's retired-player row are unchanged; the group-slider formula
  (00 §6) still keeps his weakest group at about a third or more of his Teaching.

## Rob's answers (2026-11-26)
- **Approved**, Q1–8 (Rob: "Yes approve questions 1 and 8", read as 1 through 8): the six coach tendencies (Aggression and
  Patience shared with players; Run ↔ pass, Tempo, Trick plays, Coaching style coach-only) replacing the Aggressive,
  Conservative, Taskmaster and Player's coach traits; seeding and drift as players'; players drift toward their
  coach's value of shared tendencies; name and word on screen with the ends by job in More info; hiring fit; **GMs'
  aggressive ↔ cautious scale is the same Aggression tendency**; T7 sleeping coach tendencies; T8 positions played.
- Added by Rob during review: Run ↔ pass, Tempo, Trick plays, in-game patience.
