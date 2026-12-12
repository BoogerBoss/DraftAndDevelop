# Booth Improvements — Implementation Plan

Dec 9, 2026 · @Rob

## Summary

The booth keeps its rules engine. The recon (`docs/booth_recon.md`) shows that much of this plan already exists in the code, so six pieces of work remain: make week 14 repeatable, tighten the safety net and fix one memory leak, measure every rule, make season memory survive saves, add story sifting, and stop stale lines in the Unreal ticker.

| Area | Already in the booth | Still to build |
| --- | --- | --- |
| Facts and checks | 1,347 facts on 59 events; the C++ loader checks fact names, tokens and events | Types, ranges and labels; value, fallback and twin-rule checks; a fog test |
| Randomness | Per-snap rolls (`roll`, `roll2`) already hashed | Per-draw seeds for the 3 shared-stream draws; sorted finals for week 14 |
| Selection | Scoring, either voice answering, follow-ups that fit before the snap | Commit a line's memory only after it survives the angle-repeat check |
| Memory | `set` write-back with expiry (103 rules), once and max per game, cooldowns, season marks | Season memory that survives loading a game played in 3D |
| Stories | `PlayRecord` per snap; hand-coded three-and-out, QB hot/cold, momentum and payoff detectors | Play index, drive counter, stable ids; data-driven patterns |
| Timing | A time budget (2.7 words a second, 15 s line cap) that also caps density | Dropping stale lines in the Unreal ticker |

The guiding rule is unchanged: keep selection simple and put new intelligence in facts. Each phase is one or two Claude Code sessions with its own checks, and every session is diffed against the golden set.

## What the sources teach

Each source contributes one idea the booth does not have yet; none of them argues for replacing the rules engine.

| Source | What it is | What the booth takes from it |
| --- | --- | --- |
| [Ruskin, GDC 2012 (Valve)](https://cdn.fastly.steamstatic.com/apps/valve/2012/GDC2012_Ruskin_Elan_DynamicDialog.pdf) | The Left 4 Dead rule database: facts, criteria, most-criteria-wins | Keep plain criterion counting (he found it beat weighting). Add rule write-back with expiring facts. Resolve follow-ups when the first line ends, so a new play kills the reply on its own. Split long monologues into chained short lines. |
| [Yarn Spinner 3 saliency](https://docs.yarnspinner.dev/write-yarn-scripts/advanced-scripting/saliency) | A shipping storylet runtime with swappable selection strategies | Put selection behind an interface. Split it into a read-only query and a separate "was selected" callback that records history, because a picked line is not guaranteed to play. Count complexity per condition, `once` included. |
| [Short, "Storylets: You Want Them"](https://emshort.blog/2019/11/29/storylets-you-want-them/) | Storylet = content + prerequisites + effects | Treat every Story as a storylet with declared effects, not just a line. |
| [Kreminski, storylets design space (2018)](https://mkremins.github.io/publications/Storylets_SketchingAMap.pdf) | Four axes: preconditions, repeatability, internal structure, selection architecture | Make repeatability a per-rule choice (never / per game / per season / always). Allow dynamic-query preconditions that bind a player into the line. |
| [Felt (ICIDS 2019)](https://mkremins.github.io/publications/Felt_SimpleStorySifter) | Story sifter: Datalog-style patterns over an event log | Patterns with variables, ordering and "no event like X in between". A `whyNot` helper that tests clauses one at a time to find the one that fails. |
| [Winnow (AIIDE 2021)](https://ojs.aaai.org/index.php/AIIDE/article/download/18903/18668/22669) | Incremental sifter: partial matches advance as events arrive | The sifting layer's design: staged kernels, `unless-event between`, forked partial matches, pruning after K stale events. Late-stage partial matches let the booth call a story before it finishes. The paper's own example is a baseball collapse pattern. |
| [SCoReS (Lee, U. Alberta 2012)](https://era.library.ualberta.ca/files/1n79h570m/thesis.pdf) | Story selection for baseball color commentary as a ranking problem | Score stories by a similarity vector between game-state features and story features. Evaluate blind against a mismatch control. Watch for first-clip bias in any rating study. |
| [Hades, GDC 2021 (Supergiant)](https://www.gdcvault.com/play/1026975/contactUs) | Over 22,000 voiced lines from a team under 20 | Volume plus granular triggers plus weighting is what makes reactivity felt. Most lines play once; a pool of repeatable filler covers the gaps. |
| [Firewatch, GDC 2017 (Campo Santo)](https://gdcvault.com/play/1024000/contactUs) | Dialog system where the player can interrupt at any time | It started as an interrupt-heavy bark system and shipped long conversations that restart after an interruption. The booth needs a resume rule for stories cut off by a snap. |

The Hades and Firewatch talks are videos; their rows come from the session descriptions, press coverage and community write-ups, not the talks themselves. The SCoReS row comes from the first 40% of the thesis (method, training and user studies).

## Phase 0 — Recon and baseline

Phase 0 changes no behaviour: it confirms how the booth works and freezes golden broadcasts that every later session is diffed against. All three sessions are done.

| Session | Status | Result |
| --- | --- | --- |
| 0.1 Recon | Done | `docs/booth_recon.md`: 986 rules, 3,169 variants, 1,347 facts on 59 events |
| 0.2 Golden set | Done | 20 `tune --booth` games (seeds 1–20), 11,247 lines, byte-identical across runs; `tools/commentary/golden/diff.py` |
| 0.3 Week 14 | Done | `Scoreboard::finals()` sorts by game id; week 14 added; golden set now 21 games, 11,871 lines |

**0.3 Week 14.** The replay differs between runs only because management reads the other games' finals in the order the thread pool finishes them, and two equally ranked rival games are then picked first-in-list. Sorting the finals by game id before the booth sees them should fix it. Live games played in 3D can never join the golden set; they are checked by hand.

**Done when:** three week 14 runs are byte-identical; the week 14 replay is in the golden set; the 20 existing golden games show a zero diff.

## Phase 1 — Safety net

Phase 1 turns the remaining silent failures into load errors, makes the broadcast stable under small edits, and fixes one memory leak. It extends the C++ loader's existing checks (`EventDef` and `validate`); `lint_lines.py` stays a report that always exits 0.

**1a. Typed facts.** Today every fact is a number, a missing fact reads as 0, and types and ranges live only in the README's prose. Extend `EventDef` so each fact declares a type (bool, int, enum), a range, and labels for enums, such as `place_surface: grass | turf | hybrid`. The nine 74-fact person families are declared once as a template. Rules may then write `place_surface == turf`; the loader converts labels to numbers once, so the runtime does not change.

**1b. New loader checks.**

| Check | Fails when |
| --- | --- |
| Bad value | A condition's value is outside the fact's range or not one of its labels |
| No fallback | A required (non-optional) event has no rule with at most one condition |
| Twin rules | Two rules share event, speaker and identical conditions, so they always tie |
| Empty event | A declared event has no rules (today: `InterviewFollow`); a warning, not an error |

**1c. Fog test.** Fog is enforced by convention: `booth_feed.cpp` never passes ratings or hidden traits, and one test bans personality labels. Add a test that fails if any fact `booth_feed.cpp` passes comes from a rating or hidden trait, so the convention cannot drift.

**1d. Seeds per draw.** Only three places draw from the shared random stream: the tiebreak, the chance roll and the bag shuffle. Give each draw its own seed, `hash(game_seed, play_index, event, purpose)`, as the per-snap rolls already do. This rewrites every golden transcript once; regenerate the golden set right after it lands.

**1e. Commit only what plays.** Today a line can be picked, write its memory, and then be dropped by the angle-repeat check, so the booth remembers saying something it never said. Split choosing from committing: `set` writes, shuffle bags and phrase rests apply only after the line passes every check and is emitted. This is the read-only-query and separate-commit split that Yarn Spinner's strategy interface uses. Expect a small golden diff exactly where the leak fired; review each changed line.

**Done when:** the loader passes all 26 rule files plus the families file, and fixing what it finds is part of the phase; the fog test passes; a rule that can never match gives a zero-line golden diff after 1d; every line in 1e's golden diff traces to a dropped-after-pick case.

| Step | Status |
| --- | --- |
| 1a–1c | Done (73819ba) |
| 1d | Done (Session 2, 2026-12-10): tiebreak, chance and bag draws each hashed from the game seed and a key; the city turn and the full-name coin keyed the same way. A never-matching rule now moves 2 lines in 1 game (was 262) |
| 1e | Done (Session 2): `select` is pure, `commit` records; the angle check runs before commit; the opening hand-off's take-back restores everything it recorded. Golden diff: 8 lines, each traced to the hand-off leak |

## Fixes from the week 14 review

A review of the week 14 broadcast (`docs/booth_bug_report.md`) found eight suspected bugs and four missed moments. Three fixes are in commit 55fc705, Session B1 fixed six more and Session B2 (after Phase 1d) three more.

| Item | Status |
| --- | --- |
| Late-game lines firing with 14 minutes left | Fixed in 55fc705: clock limits on 14 rules |
| Excited contested-catch call on no gain | Fixed in 55fc705: 4-yard gain floor |
| No reaction to a muffed punt | Fixed in 55fc705: Harmon follow-up |
| Evans' rushing totals | Not a bug: wiped plays count for no one, and the −4 was a catch |
| Three-and-out counter counts punts, not drives, and counts a recovered muff | Fixed in Session B1: counts drives, resets on any other drive end and on a recovered muff |
| "40th" printed as digits | Fixed in Session B1: ordinal words to 999 |
| Run note right after the run team's own giveaway | Fixed in Session B1: skipped; `run_team_gave_it_away` fact added for reframing lines later |
| Momentum note lands on a kickoff return | Fixed in Session B2: `mom_cause` and `mom_cause_ago`; "stops them cold" needs a stop or takeaway in the last 2 plays, a score gets its own lines |
| "Quick to Evans" when Evans wasn't the target | Fixed in Session B1: 15 pass calls exclude it; 8 wordings for the caught-by-another call |
| No clock fact on momentum, game-end and elsewhere events | Fixed in Session B1, plus the other segment events |
| A missed extra point never gets airtime after a touchdown | Fixed in Session B2: a post-score window on the try, `kf.xp.miss*` follow-ups, `td_result` and four two-minute lines |
| A coach shares a surname with one of his players (9 of 800 staff) | To do, in management: extend the sound-alike check to staff |
| 3 of 17 Skyline completions caught by an unintended receiver | To check, in the sim: deflection frequency |

Harmon's fourth-and-one sneak preference now has a setup and payoffs (Session B1). Postgame facts (the leaders' numbers, the turnover margin, the pregame take) are in from Session B2, with seven rules; more lines for them join the writing track.

## Phase 2 — Observability

Phase 2 measures every rule across whole seasons and turns "robust vocabulary" into a writing worklist. It builds on `--booth-rules` and `--booth-why`, which already exist.

**2a. Decision log.** A `--booth-log` flag writes one JSON line per booth decision: event, play index, every candidate rule with its score and the facts it tested, the winner, the tie size, the variant dealt, and whether an optional event went silent.

**2b. Coverage and vocabulary report.** `tools/commentary/coverage.py` reads the logs from N simulated seasons and writes a sortable table per rule:

| Column | What it shows |
| --- | --- |
| Dead | The rule never matched |
| Shadowed | It matched but never won |
| Hot | It won more often per game than a set ceiling |
| Tie-heavy | Most of its wins came from the tiebreak, not its score |
| Padded | One of its conditions held in more than 95% of evaluations |
| Repeat distance | Median games between hearing the same variant |
| Variants needed | Wins per game × the target spacing, minus the variants it has |

Today's baseline is 3,169 variants across 986 rules, about 3.2 a rule. Sorting by "variants needed" gives the writing worklist; re-running the report after each writing pass shows progress. The report also counts how often each optional event went silent.

**2c. Why-not.** Following Felt's `whyNot`, which tests clauses on their own to find the one that fails: `--booth-why-not <rule>` lists every moment the rule missed by exactly one condition, with that condition and the fact's actual value.

**Done when:** the report runs over a full simulated season; `--booth-why-not place.said.turf` on a grass stadium answers in one line that `place_surface` was grass; the first report's dead and shadowed rules are each fixed, merged or deleted.

| Step | Status |
| --- | --- |
| 2a | Done (Session 3, 2026-12-11): `--booth-log` in `tune --booth` and `leaguesim --booth-season W [--booth-after Y]` (every game of a season called on its game day, with a past season first) |
| 2b | Done: `tools/commentary/coverage.py`; `docs/booth-coverage.csv`, `docs/reports/booth-coverage.md` (spacing target 3 games: still open) |
| 2c | Done: `--booth-why-not place.said.turf` answers "place_surface = grass, needs turf" |
| Triage | `docs/reports/booth-coverage-triage.md`: dead rules 158 to 59 after 6 bug fixes; the rest kept as rare or playoff-only, or waiting on Rob (never produced by the sim or management; shadowed by design) |

## Phase 3 — Selection core (folded in)

The booth already does almost everything this phase planned, so it has no session of its own.

| Planned item | Status |
| --- | --- |
| 3a. Separate choosing from committing | Moved to Phase 1e: it fixes a real leak |
| 3b. A `roll` fact | Exists as `roll` and `roll2` on snap, kick and timeout events |
| 3c. Follow-ups that can't outlive the snap | Exists: a follow-up is matched right after the first line, only if a whole line still fits before the snap |
| 3d. Either voice can answer | Exists: speaker is not a filter |
| 3e. Chained stories | Not needed: stories come at fixed moments and lines are capped at about 15 s |

A swappable selection strategy, for A/B runs of different tiebreak policies, stays possible later; it is not worth building until Phase 2's report shows a reason.

## Phase 4 — Season memory

Phase 4 shrinks to one real fix: season memory that survives a save. Rule write-back already exists as `set` (103 rules, with expiry), along with once and max per game, cooldowns and season marks. The name `then` is taken by follow-up events, so nothing new uses it.

**4a. Journal season memory.** A save is a command journal that gets replayed. `World::boothSaid` already holds season memory, but for games played in 3D it is lost on load. Record the booth's season writes as journal commands, so a load replays them like any other command.

**4b. Callbacks to itself.** Each rule exposes `self.games_since_heard`, so a variant can call back to its own last airing ("turf again here at Five Boroughs").

**4c. A repeatable fallback per Story family.** Hades' pattern is the target: most story lines play once a season, and a repeatable pool covers the gaps. The loader warns when a Story family has no rule without a once or season limit.

**Done when:** after save, load and one more game, season memory matches a run with no save, for a headless game and for a game played in 3D; a callback variant fires in a simulated season.

| Step | Status |
| --- | --- |
| 4a | Done (Session 3): `record_played` journals the booth's season writes; a load replays them. Test: "save and load: the booth's season memory from a game you played comes back". Not yet checked in a real 3D game |
| 4b | Done: `self.games_since_heard` (by the rule's topic, or its id); `res.safety.again` fired 29 times in a logged season |
| 4c | Done: loader warning `no_repeatable_story`; it found story 6 (last meeting), which now has `story.meeting.known` |

## Phase 5 — Story sifting

Phase 5 adds a sifter between the sim and the rules: it watches the play log for multi-play patterns and hands the booth facts. This is the largest phase and the one that adds the most new commentary.

**5a. Play log.** `PlayRecord` already exists for every snap, with people as per-game indices, and management keeps two seasons of play logs. Add a play index, a drive counter, and a map from per-game indices to stable player ids. Games played in 3D lose their plays on load; journal them the same way as 4a. The sifter reads only this public record, so anything it finds was visible on the field and cannot break fog.

**5b. Pattern format.** Winnow's staged kernels, written in JSON instead of Datalog:

```json
{
  "id": "rough_patch_since_pick",
  "stages": [
    { "bind": "e1", "type": "pass", "result": "intercepted", "qb": "?qb" },
    { "bind": "e2", "type": "pass", "result": "incomplete", "qb": "?qb", "repeat": 4 }
  ],
  "unless_between": [{ "from": "e1", "to": "e2", "type": "pass", "result": "touchdown", "qb": "?qb" }],
  "brewing_at": 1,
  "max_plays": 25
}
```

Variables such as `?qb` must bind to the same player across stages. Plays between stages are ignored unless an `unless_between` clause catches them. Winnow has no time-window syntax; `max_plays` is this plan's addition, because football patterns need one and it doubles as pruning.

**5c. Matcher.** One acceptor per pattern and a pool of partial matches. On each new play, every partial match dies (an `unless` fired), forks and advances (it matched the next stage; the parent stays in the pool), or passes through. Pruning follows Winnow's proposals: drop matches past `max_plays` or idle for K plays, stop forking once all non-event variables are bound, and clear the pool at the final whistle. Cap the pool size and log whenever the cap is hit. For scale: Winnow in browser JavaScript averaged about 13 ms per event with 10 partial matches and about 900 ms with 1,000, so pool size is the number to watch.

**5d. What the booth receives.**

- On completion: fact `story.<id> = 1`, its bound players as slots (`{story_qb}`), and an optional `Sifted` colour event.
- At the `brewing_at` stage: fact `brewing.<id> = 1`, so the booth can call a story before it finishes. Winnow's paper uses exactly this for a baseball collapse.
- If a brewing match later dies: `called_wrong.<id> = 1` for the season, so Harmon can own the miss later, the error-and-redemption arc Winnow describes.
- Completed matches are written back into the chronicle as events, so one pattern can build on another, the way Winnow handles combining patterns.

**5e. Port, then extend.** Three-and-out, QB hot/cold, momentum and payoff detectors are hand-coded in C++ today. Port them to patterns first; that session passes only with a zero golden diff, which proves the matcher on known behaviour. Then add new patterns: answer drive (a score answered on the next possession), short-field gift (turnover to score in three plays or fewer), bend-don't-break (two red-zone trips, no touchdown), lead collapse, revenge play (a defender beaten for a score later picks off the same receiver) and workhorse drive.

**5f. Tooling.** `--booth-sift` prints completed and live partial matches per play, and why-not works per stage, naming the stage a match never reached.

**Done when:** patterns load from their own folder and pass the loader's checks; the four ported detectors give a zero golden diff with their C++ removed; a unit test feeds a hand-written play log and gets exactly the expected matches; each new pattern completes in some simulated games but not most; one rule uses a `brewing` fact and one uses a `called_wrong` fact.

| Step | Status |
| --- | --- |
| 5a | The booth's own chronicle (record index, drive counter, people as team * 100 + index). Not built: stable player ids and journaling 3D games' plays; nothing reads across games yet |
| 5b-5d | Done: `commentary/src/sifter.cpp`, `data/commentary/patterns/`, event `Sifted`, facts `story.*`, `brewing.*`, `called_wrong.*` |
| 5e | Three-and-out and the QB hot / cold streaks ported (`10-ported.json`), C++ counters removed; run side by side with the old counters over 300 games: no play differs. Momentum and payoffs not ported (see below). New: answer drive, short-field gift, bend-don't-break, lead collapse, workhorse drive, revenge play: 2.5% to 46% of games each (200 games) |
| 5f | Done: `tune --booth N --booth-sift` |

Momentum is a running meter (levels, decay, a swing when it crosses even) and the payoffs follow setups the booth's
own lines open, not plays; neither is a sequence of events, so neither was ported. Rob to decide whether they stay in
C++.

## Phase 6 — Story selection and blind evaluation

Phase 6 picks the best-fitting story when several match, and gives you a blind test for whether any change made the booth better.

**6a. Graded fit for Story events.** SCoReS treats story choice as ranking: it compares game-state features with story features and scores the pair. It learns that score from about 4,400 human-labelled pairs; a solo project has no such labels, so this phase uses hand-written fit functions instead. SCoReS's own inning feature, (8 − |g − s|) / 8, is the model:

- each story declares its ideal state, such as `score_diff: -7`, `quarter: 4`, `stakes: playoff`;
- fit = the mean of per-feature closeness, each from 0 to 1;
- fit ranks only among Story rules tied on score, so the rules engine still decides which stories are eligible and how specific each is.

**6b. When to tell one.** Stories already come at fixed moments, never in a hurry-up, and lines are capped at about 15 s. The one addition is a fit floor: if the best fit at a story moment falls below it, the booth stays quiet, since silence is its normal answer when nothing fits.

**6c. Blind A/B harness.** `tools/commentary/ab.py` builds rating sets from the same seeded games:

- A = current rules, B = the change under test, C = a mismatch control with stories shuffled across games;
- each set shows two anonymised transcripts in random order, because SCoReS found the first clip in a session rated lower whatever its content;
- ratings go to a CSV on three 1–5 scales (fit, variety, would keep listening), and the key is revealed only after rating.

**Done when:** fit ranks tied Story candidates in the decision log; stories never fire during a two-minute drill in leaguesim; in a first harness session, the mismatch control rates below real commentary. If it doesn't, the rating scales are not sensitive enough to trust.

| Step | Status |
| --- | --- |
| 6a | Done (2026-12-11): `fit` on rules (README "Fit"), in the selector and the decision log. First fits: `story.season.race`, `ranks.scoring`, `ranks.power`. In a logged season the race won every tie from week 13 on (47 of 47) |
| 6b | Done: the fit floor (0.25). Stories already never fire in a hurry-up: 0 of 3,800 in a logged season |
| 6c | Built: `tools/commentary/ab.py` (make / score; A vs B and a mismatch control C). Waiting for Rob's first rating session |

## Phase 7 — Stale lines in the Unreal ticker

Headless, the time budget already keeps every line inside its gap: 2.7 words a second, 38 s between snaps with 10 s left to the crowd, and lines of at most 15 s, so nothing overlaps a snap and the budget doubles as a density limit. The gap is in 3D: the Unreal ticker queues every line and never drops one, so a line about one play can still be speaking after the next snap. This phase is mostly Unreal work.

**7a. Lines know their play.** Each line handed to the ticker carries the play index it is about and whether its rule sets `survives_snap`.

**7b. Drop and cut.** When a snap starts, the ticker drops queued lines about earlier plays and ends a playing optional line at its next sentence break. Live calls are never dropped.

**7c. Resume.** When a story is cut, the booth sets an expiring memory naming it with `set`. At the next downtime, rules can bridge back ("Back to what I was saying about the turf…") or let it lapse. Firewatch shipped this restart pattern after starting as an interrupt-heavy bark system.

**Done when:** in a 3D session log, no line about play N starts after play N+1 snaps; a cut story resumes at least once in a played game; the headless golden set is unchanged.

| Step | Status |
| --- | --- |
| 7a | Done (2026-12-11): each line carries its play (`snap`), `optional` and `survives_snap` |
| 7b | Text ticker: an optional line still queued at the next snap is dropped (logged "Booth: dropped a line about play N"). Cutting a line mid-sentence waits on voiced or text |
| 7c | `Booth::cut` and event `Resume` (README "Stale lines in 3D"); a booth test playing the ticker's part: 12 stories cut, 9 resumed. Not yet seen in a played 3D game |

## Later and optional

These four items wait until Phases 0–5 are in, because each depends on the schema, the decision log or the memory system.

- **Spreadsheet view.** Export the 27 rule files to CSV (one row per rule, one column per condition, as Valve's Dota writers worked) and import them back. A round-trip test must give identical JSON. Ruskin's drag-and-drop tool went unused, so build only the view you'd actually edit in.
  *Done (2026-12-11), as one row per line (the view Rob already edits in, `tools/commentary/lines_csv.py`), not one per rule: the importer now rewrites only files whose content changed, keeps each rule's key order, an empty `when` and a file's other keys. `lines_csv.py selftest`: an export and import with no edits leaves all 29 files byte-identical; one edited line changes only that file and that line. Story patterns (`patterns/`) stay JSON only.*
- **Broadcast graphics.** New non-voice speakers (`Graphics`, `Replay`) whose rules pick lower-third stats and replay angles from the same facts, so the screen agrees with the booth. Ruskin describes the system as a small language for game logic, not only for dialogue.
- **Recording script export.** If the booth is ever voiced, export each rule's variants with their slots to a recording script, and have the checker limit which slots may appear where.
- **Offline variant drafting.** A script sends one rule's conditions and existing variants to a language model and writes the drafts to a review file. Nothing reaches the JSON without passing the checker and your edit, and nothing runs at game time, which keeps fog and seeded replays intact.

## Sequencing and open questions

Phases 0 and 1 come first and in that order; after them the work branches, and Phase 3 is folded into the others.

&#91;embedded content: build order · 7 phases\]

Phases 2 and 4 can go in either order once Phase 1 lands, and Phase 7 can start any time after Phase 1 because it is Unreal work. Story sifting waits for both 2 and 4: its `brewing` and `called_wrong` facts need season memory, and its patterns are tuned with the coverage report.

A writing track runs alongside everything after Phase 2: write variants for the rules at the top of the "variants needed" list, then re-run the report.

*2026-12-11: 111 variants for the 33 rules on the list (draft `docs/booth-scripts/variants-2026-12-11.md`, put in on Rob's go-ahead). With them the report's worklist is empty at a 3-game spacing (from a season logged before they went in; the next logged season will say how far apart repeats really are).*

Open questions:

- [ ] Is the booth text-only for now, or will it be voiced? This decides how Phase 7 cuts a line and whether a recording export matters.
- [x] What spacing between repeats should the vocabulary target use? Rob 2026-12-11: 3 games by default; `coverage.py --spacing` sets it. (Phase 2b)
- [ ] Keep or restore the regenerated `docs/sample-booth-league-game.txt`? (Phase 0.3)
