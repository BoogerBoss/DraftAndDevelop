# The Bible Index

Rob 2026-12-10: every bible follows one layout, every bible has a Define section, and every number carries its tags.
This file holds the list of bibles, the layout, the tags, the rules that apply to every bible, and how things get
into a bible. It replaces the lists in 00-systems #197, which now points here.

**Only bibles settle rules.** A rule counts as settled only when it is reviewed and approved in its bible and marked
**Locked (date)** (Rob 2026-12-09, #188). Topic docs, proposals and the code are what's built, not what's ruled. A
Locked rule changes only when Rob says so, dated in the bible.

---

## The bibles (24)

| # | Bible | File | What it covers |
|---|---|---|---|
| — | **Person** | [person-bible.md](person-bible.md) | Everything that makes up a person in the game: every rating, trait, personality value, tendency, preference, job rating, metric and measure |
| **On the field** | | | |
| 1 | Offense | [offense-bible.md](offense-bible.md) | Formations, the Passing Scheme, passing and catching, runs and blocking, protection, offensive pre-snap, playbooks, offensive schemes |
| 1a | ↳ Passing Scheme (a branch, own file) | [routes-bible.md](routes-bible.md) | Routes, concepts and reads, passing plays, the QB under pressure |
| 2 | Defense | [defense-bible.md](defense-bible.md) | Formations and fronts, coverage, pass rush (each rush with its pickup), line techniques, run defense, defensive pre-snap, playbooks, defensive schemes |
| 3 | Ball Carrying and Tackling | [ball-carrying-and-tackling-bible.md](ball-carrying-and-tackling-bible.md) | Every contact between carrier and tackler: moves, tackles, misses, breaks, falls, turnovers |
| 4 | Special Teams | [special-teams-bible.md](special-teams-bible.md) | The kick and the snap, kickoffs, punts, field goals, returns and coverage, blocks and fakes |
| 5 | Situational Football and Play-calling | [situational-football-bible.md](situational-football-bible.md) | Down, distance, field, score and clock; fourth downs; how plays are called |
| 6 | Rules of the Game | [rules-of-the-game-bible.md](rules-of-the-game-bible.md) | Penalties and enforcement, officiating, the clocks, the ball, overtime, replay |
| **Game day** | | | |
| 7 | Game Day Bodies | [game-day-bodies-bible.md](game-day-bodies-bible.md) | Movement and physics, perception, blocking contact, fatigue, effort, rotation, in-game injuries, momentum, weather and field |
| 7a | ↳ Blocking contact (a branch, own file) | [blocking-contact.md](blocking-contact.md) | How every block physically works |
| 8 | Sim Bridge | [sim-bridge-bible.md](sim-bridge-bible.md) | What management sends the sim and what comes back |
| 9 | 3D Gameday Experience | [3d-gameday-bible.md](3d-gameday-bible.md) | Leaving and resuming, quarter length, call screens, banners, replays, crowd |
| 20 | Controls and On-field Play | [controls-and-on-field-play-bible.md](controls-and-on-field-play-bible.md) | The user's controls in 3D: who he controls, moves, audibles, the camera |
| 21 | Commentary | [commentary-bible.md](commentary-bible.md) | The booth: play-by-play, color, what they know and say |
| **Management** | | | |
| 10 | Roster Building | [roster-building-bible.md](roster-building-bible.md) | Value, contracts and cap, trades and transactions, free agency, draft and scouting, AI front offices |
| 11 | Development and Health | [development-and-health-bible.md](development-and-health-bible.md) | Growth, practice and training, aging, injuries and healing, body changes |
| 12 | Calendar and Weekly Flow | [calendar-and-weekly-flow-bible.md](calendar-and-weekly-flow-bible.md) | The season calendar, the week, the to-do list catalog |
| 13 | Locker Room and Story | [locker-room-and-story-bible.md](locker-room-and-story-bible.md) | Morale, chemistry, buy-in, voices, promises, talks, escalation, the story engine |
| 14 | Staff and Front Office | [staff-and-front-office-bible.md](staff-and-front-office-bible.md) | Staff and duties, the carousel, your career and the GM seat |
| 15 | Owner, Business and Fans | [owner-business-and-fans-bible.md](owner-business-and-fans-bible.md) | Owner, budget, brand, sponsors, facilities, fans, media, betting |
| 16 | League and World | [league-and-world-bible.md](league-and-world-bible.md) | Schedule, standings, league rules, the commissioner, the spring league, world generation, history, awards |
| **Across the game** | | | |
| 17 | Knowledge and Fog | [knowledge-and-fog-bible.md](knowledge-and-fog-bible.md) | What each side knows versus the truth; owns the visibility labels |
| 18 | Stats, Analytics and Records | [stats-analytics-and-records-bible.md](stats-analytics-and-records-bible.md) | Stat counting, WAR, the analytics department, records |
| 19 | Difficulty and Settings | [difficulty-and-settings-bible.md](difficulty-and-settings-bible.md) | Difficulty, AI help, sliders, which settings may change rules |
| 22 | Visuals | [visuals-bible.md](visuals-bible.md) | Models, animation, team identity, logos, uniforms, stadiums, graphics |
| 23 | Game Modes, Menus and Saves | [game-modes-menus-and-saves-bible.md](game-modes-menus-and-saves-bible.md) | Game modes, menus, the management screens, saves and file formats |

**Index files** (across every bible):
- **This file:** the list, the layout, the tags, the general rules, how things get in.
- **[glossary.md](glossary.md):** football terms. Each bible's Define: Terms lines feed it.
- **[tunable-and-calibration-index.md](tunable-and-calibration-index.md):** every Tunable, Calibration metric and
  Design target across the bibles, with its owning entry and every from → to change.

**Where mechanics live** (Rob 2026-12-10): the Person Bible holds what a person is (each rating's definition, scale,
creation, movement, scouting and value). **How a rating plays out on the field lives in its subject bible**, and the
Person Bible entry points there. Locked text already in the Person Bible stays where it is until its subject bible
is built, then moves with a pointer left behind.

---

## The layout (every bible)

1. **Header.** Name and number, what it covers, status, and the line on Locked rules.
2. **Branches.** The main level splits into named branches, and each branch into entries. Each branch line shows
   its status and its file if it has been split out. A branch that grows large gets its own file, linked here.
3. **Entries**, one field set:
   - **Definition:** what it is and isn't.
   - **Who and when:** who it applies to and when it's read.
   - **Was:** what the code does today (file:line).
   - **Standard:** how it works, every number carrying its tags.
   - **Points to:** the entries in other bibles it depends on.
   - **Status:** Locked (date), amendments dated.
4. **Define.** One section, three lists. Each line: what it is, where it came from, the date.
   - **Terms:** football words this bible uses that need a definition (each goes into the glossary).
   - **Rules:** behavior that isn't ruled yet.
   - **Measures:** a rating or number that needs a definition or a way to measure it.
5. **Tunables and calibration.** This bible's Tunables, Calibration metrics and Design targets, listed in the
   tunable and calibration index.
6. **Cross-references.** What this bible points to, and what points to it.
7. **Code changes.** This bible's code list (like proposals/184-code-changes.md).
8. **Change log.** Locks and amendments, dated.

---

## The tags

Rob 2026-12-10: the labels are **tags**, written in **one fixed format in every bible** so a script can find every
one and build the [tunable and calibration index](tunable-and-calibration-index.md) instead of it being kept by hand.

### The tag format
- **A tag is the exact name in square brackets:** `[Tunable]`, `[Calibration metric]`, `[Design target]`, `[Fixed]`,
  `[Scale]`, `[Derived]`, `[Slider]`, `[Placeholder]`, and `[Shown]`, `[Fogged]`, `[Hidden]`, and the status tag
  `[Proposed]` (on an entry, beside its source). Exactly these
  spellings and capitals, singular even for a group of numbers, never bold, never inside a link.
- **Each value carries two tags,** one number tag then one visibility tag, side by side: `0.30 s [Tunable][Hidden]`.
- **Where a tag goes:** right after the number it labels; for a group of numbers or a table, at the end of the line
  that introduces them ("every number [Tunable]:", "against a 75 shedder [Design target]:"); it covers everything
  in that line, list or table.
- **Prose about the tags** (this section, a bible's "Tunables and calibration" heading) writes the names without
  brackets, so the script never counts it.
- **The script reads** each bible file, finds every `[...]` matching a tag name, and files it under the bible and
  the nearest entry or heading above it. A value with a number tag and no visibility tag is reported as a gap.
- **Until an entry's review adds its visibility tags** (they were never written before 2026-12-10), the defaults
  are: a person's ratings and measures [Fogged]; Tunables, Design targets and Calibration metrics [Hidden]; Fixed
  rules of the game [Shown]. The script lists defaulted values so they get written in.

### Number tags (every number carries one)
| Tag | What it means | Who changes it |
|---|---|---|
| **Tunable** | A dial in the code, adjusted to balance the game (a chance it rolls, a multiplier, a time, a distance) | Tuning, with Rob's yes (the tuning rule) |
| **Calibration metric** | A result measured over many reps and checked against real football, with its published or licensed source | Only by a ruling |
| **Design target** | A result we want for how the game plays, with no real-football source (a band table against a 75 opponent, how often a 99 beats a 30). Tuning aims at it like a calibration metric | Only by a ruling |
| **Fixed** | A rule of the game or a physical fact (field size, roster limits, cap rules, gravity) | Only by a ruling, or never |
| **Scale** | How a rating converts to a real unit (99 = 62 mph; strength = bench reps + 56) | Only by a ruling |
| **Derived** | Worked out from other numbers, never stored or rolled (the overall, the Pass block display) | Only when its formula is ruled |
| **Slider** | A setting the player can change; it names the Tunables it moves | The player |
| **Placeholder** | A starting value nobody has checked. It gets one of the tags above before its entry can Lock | Anyone, until ruled |

Under the tuning rule, the Calibration metric or Design target is the target and the measured result; the numbers
moved to hit it are Tunables. In a Locked entry an unlabeled number is a Tunable. (Was "tuning value" and
"calibration target", Rob 2026-12-09; renamed 2026-12-10.)

### Visibility tags (owned by Knowledge and Fog)
| Tag | What it means |
|---|---|
| **Shown** | The true value on screen |
| **Fogged** | A true value exists; you see an estimate that improves with knowledge (scouting, a coach reading personality) |
| **Hidden** | Used by the game, never on screen, not even as an estimate (momentum's lean, the per-play rolls, every Tunable) |

A number carries one of each kind (a prospect's 40 time: Scale, Fogged; the shed chance: Tunable,
Hidden).

### Status labels (words, except Proposed)
| Label | What it means |
|---|---|
| **Stub** | The bible or branch exists with its sections; nothing ruled |
| **To define** | Captured in a Define list, not yet reviewed |
| `[Proposed]` | **A tag** (Rob 2026-12-10), written in the fixed bracket format so a script can list it: drafted for review, not yet approved by Rob. **Every Proposed entry cites its source** (code file:line, a design doc, a chat, or an external URL). Proposed entries never replace or edit Locked text; they sit beside it until Rob rules them in (Locked) or out (Cut) |
| **Being built** | Under review, a proposal in progress |
| **Locked (date)** | Ruled by Rob; changes only when he says so |
| **Amended (date)** | A Locked rule changed by Rob, the change dated |
| **Parked (date)** | Held for a later review (the juke rework) |
| **Cut (date)** | Removed by a ruling |
| **Audit: pending** | Person Bible only: an entry #184 hasn't reached yet |

---

## Rules for every bible
- **Only bibles settle rules;** a Locked bible beats the code and the topic docs (Rob 2026-12-09).
- **Lock only on Rob's approval;** answers to questions aren't approval.
- **Everything found goes in a Define list** (Rob 2026-12-10): a term, a rule, or a number needing a definition or
  measure, written into its bible's Define section in the same change that found it. One owner bible; others point to it.
- **Every number carries its two tags** in the fixed format (above).
- **No absolute rules on the field:** every effect is a tendency (usually, works badly), never "never" or "always".
- **There is always a chance:** no rating-driven chance held between hard limits, none at 0% or 100% (Rob 2026-12-09).
- **Extreme mismatches dominate:** an elite rating against a poor one should usually win, clearly.
- **One owner per effect:** a moment on the field is decided by one rating.
- **Drawn decisions only:** sim players make only the decisions drawn into the play (user audibles later, #185).
- **Every person plays on his own card;** no flat stand-ins (Rob 2026-12-09).
- **Timings carry the fraction** (Rob 2026-12-09).
- **Settled decisions stay settled:** don't re-propose what Rob decided.
- **Licensed or published data only** (FLA is commercial): every Calibration metric cites a commercially licensed
  source or a published finding.
- **The tuning rule** (Rob 2026-12-09): propose before tuning; report every changed number from → to.
- **American spelling** (offense, defense, center, recognize).

The Person Bible keeps its own rules for persons (every person carries everything, ratings against tendencies,
motor is not ability, the sim reads true ratings).

---

## How things get into a bible (Rob 2026-12-09, from 00-systems #197)
1. **Capture.** Anything unruled that someone finds goes on its bible's **Define** list as one line (Terms, Rules or
   Measures): what it is, where it came from, the date. Nothing is ruled at capture; the build may use a Placeholder.
2. **Review.** When Rob opens a branch, its Define lines, the code, the topic docs and the proposals are gathered,
   then proposed with labelled parts and Q1, Q2 questions.
3. **Rule.** The ruling is written into the branch, **Locked (date)**; its Define lines come off the list;
   conflicting docs get a pointer to the bible; numbers go into the tunable and calibration index.
4. **Code.** Code changes collect in the bible's code list and go to the owning session on Rob's word.
5. **Change.** A Locked rule changes only when Rob says so, dated in the bible.
6. **Track.** 00-systems #197 notes each bible's progress.
