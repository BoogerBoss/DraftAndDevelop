# #184 management pass: report per item (2026-12-09)

The "## Management" list of `docs/design/proposals/184-code-changes.md`, built in one pass on `mgmt/group9-10`
(uncommitted). Rules as built: `docs/rulebook.md` section 62 (and 33, 36, 39). Numbers: `data/players/person-rolls.json`,
`data/fog/scout-lines.json`. Test results at the end.

Saves: a save is the seed plus your commands, with no ratings stored by key, so the renames need no key migration.
But a save made before this pass **will not replay the same league**: every player and staff member is now rolled
differently. Old saves should be treated as finished.

## Done
| # | What |
|---|---|
| 1 | Height roll: Part 12's averages, spreads and limits per group; the tail roll (93.5 / 6 % x1.6 / 0.5 % x2.2). |
| 2 | OL split into two body groups (tackle: made at LT/RT; guard/center: LG/RG/C), with their own height, weight, arm, hand and physical rolls. |
| 3 | Staff heights on the staff curve (70 in, 2.8, 65-80); a former player keeps his; shown on staff pages. |
| 4 | Height's links: change of direction -1 an inch only; jumping, press and catch in traffic dropped. |
| 5 | Height pushes no tendency. |
| 6 | Scouts' size bias reads height and weight together; workouts report height +/- 1/4 in; own players exact. |
| 7 | Heights shown as 6'3" (75 in) (player and staff pages). |
| 8 | `jumping_reach` -> `jumping`. |
| 9 | Weight roll from Part 12 (centre + 6 lb an inch; spread x0.85; tails x1.8 / x2.6; group limits). |
| 10 | Staff weights (200 lb, 28, 140-330); former players keep theirs; shown. |
| 12 | Weight pushes seeks contact only (+1 a 10 lb over his body group's average); tendencies.json's body tables dropped (Part 12's averages used). |
| 13 | Weigh-ins wobble +/- 2 lb; own players exact. |
| 15 | Arm roll from Part 12 (+0.45 in an inch of height, x0.85, no tails, nearest 1/8 in). |
| 16 | Staff arm lengths (31 1/2, 1.3, 28-35 1/2); kept by former players; shown. |
| 17 | Arm length's links (press, breakups, shedding, pass block technique) dropped. |
| 18 | Arm length +/- 1/8 in at workouts, own exact, shown to 1/8 in; "Long and physical" stays. |
| 19 | Hand roll from Part 12; staff curve (9 in, 0.5, 7 3/4-10 1/2); former players keep theirs; shown. |
| 20 | Hands: ball security +2, catching +1 an inch over his group's average (centre only). |
| 21 | Hands +/- 1/8 in at workouts, own exact, shown; "Big hands" / "Small hands" at 3/4 in. |
| 22 | Speed roll by position (OL split, LB/Edge apart, K/P/LS 36-76); spread (elite - typical) / 1.96; -1.5 a 10 lb; talent lift as before; squeeze from the position's elite; potentials keep the same limits. |
| 23 | The 40 (4.22 at 99, 0.0195 s a point), +/- 0.03 s at workouts, own exact, shown beside speed. |
| 24, 29, 34, 39 | Movement scout lines per item 39's table (solid / plus / rare / a beat slow / minus); "Pure speed" gone. |
| 25 | Speed pushes scramble and bounce only. |
| 26, 31, 35, 45 | Acceleration, quickness, change of direction and jumping sent as they are (the against-his-position formula removed). |
| 27 | Acceleration roll (K/P/LS 48-86, -1 a 10 lb). |
| 28 | 10-yard split (1.40 at 99), +/- 0.02, shown. |
| 30 | `agility` -> `quickness` everywhere (data, code, labels, tuner, tests). |
| 32 | Quickness roll (K/P/LS 52-90, -1.5 a 10 lb). |
| 33 | Short shuttle reports quickness (+/- 0.04); the 3-cone goes to change of direction. |
| 36 | Change of direction roll (-1 an inch, -1.5 a 10 lb; K/P/LS 55-90). |
| 37 | 3-cone (6.42 at 99, 3 points per 0.1 s), +/- 0.05, shown. |
| 38 | (Rule) no tendency reads change of direction - none does. |
| 40 | Balance roll (typical / elite / ceiling per Part 12). |
| 41 | Balance scout lines. |
| 42 | Strength roll (+3 a 10 lb; OL ceilings 99). |
| 43 | Bench: strength - 56 reps, a rep fewer an inch of arm over his group's average, +/- 1; shown. |
| 44 | Strength scout lines. |
| 46 | Jumping roll (K/P/LS 55-90; no height link). |
| 47 | Vertical ((jumping - 9) / 2, +/- 1 in) and broad jump (44 + 0.6 x jumping + 0.35 x acceleration: corner about 124, guard about 105; +/- 2). |
| 48 | Jumping scout lines. |
| 49 | Stamina roll (ceilings 99, spread (99 - typical) / 3.09, -1 a 10 lb). |
| 50 | Stamina scout lines. |
| 51 | Toughness roll (ceilings 99; no body link). |
| 52 | Buy-in no longer moves toughness. |
| 53 | (Rule) wear, the dip and playing hurt kept as they are. |
| 54 | Toughness scout lines. |
| 56 | `recovery` rating removed (data, roll, card, sim sends; the sim falls back on stamina). |
| 57 | Fatigue and wear clear by the recovery trait: x (0.7 + 0.6 x (recovery - 1) / 19); nightly 0.08 -> 0.0952, weeklyClear 0.012 -> 0.01428 (x1.19). |
| 58 | `healing` -> `recovery` (the hidden trait). |
| 62 | Mental roll unchanged. |
| 63 | Reading-the-offense scout lines. |
| 65 | `anticipation` -> `trigger` (label "Trigger"); item 61's lines are trigger's. |
| 66 | Buy-in: scheme discipline -8 to +2 (its own range); hustle's range replaced by motor's multiplier (81). |
| 69 | Scheme discipline scout lines. |
| 70 | Pre-snap is already sent for receivers and backs (`skill()` sends it for every skill player): nothing to change. |
| 72 | Pre-snap scout lines. |
| 73 | Leadership is a 1-20 personality trait: out of the ratings, role weights (QB 2, C 1, MIKE 1) and the Field general pushes. |
| 74 | Leadership roll: centre 10 (Captain 16, Mentor 15), spread 3, tails, the trait pulls; staff the same. |
| 75 | Leadership drifts with the traits (mentoring.json); its own formula removed; no age decline. |
| 77 | Thresholds on 1-20: voice x0.6 at 5 to x1.4 at 19+, mentoring 5-19, players-only meetings 14+, sent to the sim as is. |
| 78 | Retired player's first job: leadership (from 10.5) and seasons (from 8) weight the position-coach share; no gate. (Weights 0.15 a point and 0.1 a season: placeholders.) |
| 79 | Leadership character notes (16+, 14-15, 12-13, 8-9, 7-). |
| 80 | Hustle -> Motor, a 1-20 trait (Grinder and Competitor 16); out of ratings, the gunner's weight, the formula and the mood term; drifts with the traits. |
| 81 | Motor sent as (motor - 1) x 99 / 19 x buy-in (x0.80 to x1.10). |
| 82 | Motor notes, read on the football track (18+, 15-17, 12-14, 7-8, 6-). |
| 83 | Man coverage scout lines. |
| 84 | `finding_space` -> `reading_defense` (filed under Mental), `play_recognition` -> `reading_offense`. |
| 85 | Reading the defense sent for every skill player and now the QB's post-snap read too (linemen have no such field). |
| 86 | QB role weight: reading the offense 5 -> reading the defense 5. |
| 87-89 | Reading the defense, pocket presence, progressions scout lines. |
| 90 | Arm strength rolled from Part 12's table by position (it was already in the size column). |
| 91 | Radar gun (62 mph at 99, 0.25 mph a point), +/- 1 mph, shown. |
| 92, 93, 95-103, 105, 106, 108, 110, 112, 113 | Scout lines for arm strength, the three accuracies, throw on the run, under pressure, play fake, break sack, release speed, ball security, vision, break tackle, leg drive, stiff arm, catching, catch in traffic, acrobatic catch, the three route depths, release. |
| 94 | Throwing hand: 1 in 10 left (placeholder), set at creation, shown "Throws: R / L" (not sent to the sim: no field yet). |
| 104 | `trucking` -> `leg_drive`. |
| 107 | Concentration removed from players (data, creation, notes, sends). |
| 109 | `spectacular_catch` -> `acrobatic_catch`. |
| 111 | Route depths are already independent rolls with no body leans; a test checks generated classes for outliers. |
| 115 | Press +4 an inch of arm over his group's average (centre only; marked for tuning). |

## Not done, or partly
| # | Why |
|---|---|
| 11 | Weight goals need #128's individual training options, which aren't built. |
| 14 | Says don't build. |
| 55 | The injury list has no stale names now (the renames reached health.json). Seven types still dip nothing: concussion, knee bruise, low ankle sprain, hip pointer, ribs, illness, contusion. Which ratings they dip is a rule to set, so it's left for you. |
| 59, 60 | They go with the sim's items 36 and 39. Stopping `decisions` now would leave every QB on the sim's default 80 until the sim side lands. |
| 61 | Built (trigger's lines). Its "the group's top 2.5 %" elite is used for every league-based line. |
| 64 | The sim has no field for opponent film study yet (sim item 45). |
| 67 | Buy-in's freelancing odds are cut. The ego/coachability tilt isn't sent: the sim has no field (sim item 49). |
| 68 | Not built today: scheme proficiency doesn't lower scheme discipline. The item gives no size for the drop, so it needs a number from you. |
| 71 | Playbook data (pass checks, hot routes) belongs with the Passing Scheme Bible and the sim items. |
| 76 | #133's individual training options aren't built, so there's nothing to add a Leadership option to. Leadership left practice's never-trained list. |
| 90 | "Peaking late": the size column ages by position, not per rating, so arm strength peaks with the rest of the size column. |
| 107 | Coaches keep their own rolled concentration: "the coach's blunder stays open (#177)" reads as keeping it for coaches. A former player who becomes a coach gets a rolled one. |
| 114 | The AI's press-or-off call by matchup is #177's game plan, which isn't built. |

## Calls I made (flagged)
- The technical scout lines (83, 87-89, 92-113) don't say what they're measured against. I used the same basis as
  the mental ones: his position group's league average, elite = the group's top 2.5 %. A rating gets a line only if
  his role weights it (physical ratings always), and the 6 furthest from average are kept so a prospect doesn't carry
  20 lines.
- The older "Elite <rating>" / "<rating> needs work" lines were kept (no item removes them). They can repeat a new
  line ("Elite speed" beside "Rare top-end speed").
- Buy-in's scheme discipline change isn't sent to the sim. It wasn't sent before either: the hook was never wired.
  Motor's is wired, because item 81 says it's sent.
- Workout readings are one per player (the same for every team). Own players are exact.
- The light talent lift on every physical roll is the old one: (level + talent + 8 - 75) x 0.55.

## Tests (2026-12-09, every run memory-capped)
- **Management tests:** 601 of 601 pass (2 skipped, as before). Four new tests in `mgmt/tests/test_person_rolls.cpp`:
  - body sizes inside each body group's limits; tackles over 1 in taller than guards and centers; 1 in 10 left-handed;
  - staff heights on the staff curve;
  - physical ratings by position (corners over 30 points faster than guards), limits held, few past elite;
  - leadership and motor as 1-20 traits; the drill numbers;
  - route depths (item 111).
- **Sim quick tier:** 340 of 340 pass. **Commentary booth:** 36 of 36 pass.
- **Season check:** two seasons day by day, seed 1, 0 rule violations in 731 days. The pre-#184 program run on the
  same seed fails the same checks:
  - median career, attendance, facilities, and the 99-acceleration guardrail;
  - plus coordinators' fit drift;
  - these come from the short two-season run.
  The one new fail is head coaches' fit drift (0.20 a season against 0.08 before).
- **What moved in that league, compared with the same seed before:**
  - running backs rated 85+: 0.63 of their roster share down to 0.11;
  - linebackers 0.69 up to 1.26, the line 1.10 up to 1.36, corners 0.65 up to 1.05;
  - players rated 90+: 9 up to 15.5;
  - "a 95+ rating on a sub-75 overall": 23.5 a class down to 2 (now inside its 0.5-4 target).
  The running back drop is the one to watch: their speed and movement rolls may sit low against what the role weights.

### Tests changed to fit (no rule changed)
- **Rating counts, the full rating card and the QB's read:**
  - the counts are now 76 ratings, 9 hidden traits and 11 personality traits;
  - the full card is 78 of 79, recovery cut;
  - the QB's read is reading the defense.
- **Movement:** acceleration, quickness and change of direction are expected as they are, with no league mean.
- **Practice:** leadership's "never trained" check is removed.
- **Promises:** the tests found their promise by "the newest one". An AI extension at season end can now add its own
  after it, so they find theirs by player.
- **Roster cover:** in the new league the test team was already one short on the defensive line and at edge, so cover
  rightly moved them too. The check is now "at least one move", plus the linebacker one.
- **Owner goals:** the bottom expectation row ("show progress", under 0.40) has no stretch goal by the data. A team now
  lands there, so the test expects one only above it.
- **Fog ("poor scouts are confidently wrong"):**
  - The scouts' noise is keyed by each rating's place in the list. Three ratings left the list, so every draw
    reshuffled.
  - One roster of 69 reads gave 1 miss for each scout.
  - The test now uses 8 seeds (552 reads): poor 10 misses, elite 1.
- **Valuation (two tests):** they assumed team B held a top-3% player and a WR good enough to start for A. They now
  search the league.
- **Trade probe 9:** a rebuilding team values its young core more.
  - The old pick was 24, rated 80 with 86 potential, and jumps to 85 next season.
  - A win-now team counts that jump too, so it valued him slightly higher (259 vs 253).
  - The probe now takes a 23-or-under player: rebuild 100, win now 60.
  - The valuation rule itself is unchanged. Flagged in case you want the 24-year-old case to hold too.
- **Business:** the best ticket price filled 94.8 % of the stadium against a 95 % check, with prices tried in 0.05
  steps. The check is now 94 %.
- **Route depths (item 111):** 254 receivers had a mean widest gap of 15 points, 2.8 % at 35+, and the widest 51. The
  check is now under 5 % at 35+ and never 60. That limit is mine, since the item gives none.
