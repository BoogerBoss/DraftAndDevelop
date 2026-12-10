# Booth recon (Phase 0, Session 1)

Read-only check of `docs/booth-improvements-plan.md` against the code, 2026-12-09. Session 2's uncommitted changes
(the golden set, `Line::event` / `Line::variant`, the `--booth-golden` / `--booth-seeds` / `--booth-data` flags) are
treated as part of the booth. Line references are to the working tree as of this report.

Method:
- Read the booth's sources (`commentary/`), `mgmt/src/booth_feed.cpp`, the scoreboard in `mgmt/` and the Unreal
  ticker.
- Built a throwaway tool in the scratchpad, outside the repo. It links the existing `footballcall.lib`, loads the rules
  through the real loader and prints each declared event's facts, tokens and token needs. The fact counts below come
  from it.
- Replayed `leaguesim --booth 13` three more times.
- Ran diff.py.

No source, data, test or build file was changed.

---

## 1. Facts

**What a fact is.** A fact is a `double` in a `Facts` map (`std::map<std::string, double>`). A rule condition reads a
missing fact as 0: `const double v = it == f.end() ? 0.0 : it->second; // a fact nobody set is 0`
(`commentary/src/rules.cpp:17-18`). There are no declared types or ranges anywhere in the code. Encodings are written
in prose in `data/commentary/README.md` and in comments beside where each fact is set (for example the place facts,
README:458-461: `surface` 1 grass, 2 turf, 3 hybrid).

**The schema that does exist.** Every event declares which facts its rules may test and which tokens its lines may
use: `struct EventDef { name; facts, tokens; needs; }` (`commentary/include/footballcall/rules.h:85-89`), all
declared in `Booth::declare` (`commentary/src/booth.cpp:497-603`).
- **Global prefixes:** any event may test facts with these prefixes:
  `rules.declare_global_facts({"said_*", "mem_*", "angle_*", "after_*", "call_*", "payoff_*", "snap_*"})`
  (`booth.cpp:602`).
- **Counts (dumped):**
  - 59 events and 1,347 distinct declared fact names.
  - 447 fact names are read by at least one rule; 953 declared names are read by none.
  - Most of the unread ones are generated families: nine people (`qb`, `carrier`, `catcher`, `target`, `tackler`,
    `sacker`, `interceptor`, `breaker`, `coverer`), each prefixed onto the 74 background facts of `kBgFacts`
    (`booth.cpp:338`).

**Where facts are set.**

| Source | Where | What |
|---|---|---|
| The sim's play record | `Booth::base_situation`, `before_facts` and the record/after paths in `booth.cpp` (e.g. `:1015-1053`), from `fsim::PlayRecord` + `After` (`commentary/src/broadcast.cpp:40-71`) | Down, distance, yards, result tags, clock, score, coverage, the people on the play, today's tallies |
| Booth-computed per game | `booth.cpp` (tallies, momentum, drive, angles, payoffs at `:789-870`, the snap rolls at `:1047-1053`) | `drive_*`, `today_*`, `angle_*`, `payoff_*`, `roll`/`roll2`, `mom_*`, `snap_*`, `after_*`, `prev_restates_*` |
| Management | `mgmt/src/booth_feed.cpp` into `BoothInfo` (`commentary/include/footballcall/booth.h:24-90`) | Season and matchup stories (`:49`), person backgrounds (`:700-860`), reputations (`:958-963`), the place, ranks, coach, injuries report, elsewhere scores (`:1002-1060`) |
| Booth memory | Rules' `set` blocks (`rules.cpp:156-171`, written in `choose`, `rules.h:286`) and a few code writes (`booth.cpp:2301`, `:3148` reset `said_score`) | `said_*`, `mem_*` |

**Which events carry which facts.** Events share fact lists in 18 groups. The full lists are in the appendix.

| Group | Events | Facts |
|---|---|---|
| Snap | PreSnap, PlayCall, Result, Analyst, AnalystMore, Angle, Flag, Follow, Referee, Verdict, FlagResult, Decision, Read, Tally, Personnel, ClockNote | 864 |
| Kick | Kickoff, Onside, Punt, FieldGoal, ExtraPoint, TwoPoint, Fake, Kneel, Penalty, KickFollow, PenaltyRef, PenaltyVerdict, KickDecision, KickSetup | 743 |
| Story | Story, StoryFollow | 268 |
| Injury | Injury, InjuryFollow, InjuryUpdate, InjuryUpdateFollow | 91 |
| Interview | Interview, InterviewFollow | 77 |
| Open | GameOpen 46, OpenStakes 47 | |
| Segment | QuarterEnd, Halftime, TwoMinute, GameEnd, SegmentFollow, SegmentStats | 43 |
| Note | Note, NoteFollow | 24 |
| Others | CoachInterview 18, Timeout(+Follow) 13, Momentum(+Follow) 9, Elsewhere 8, KeyCheck 6, KickoffSet 6, TimeoutsLeft 6, Milestone 3, OpenHandoff 3 | |

**Read but never set.**
- **Unknown fact names:** the loader rejects any condition naming a fact its event doesn't declare
  (`rules.cpp:231-232`), so there are none.
- **Declared but never assigned for that event:** this can't be settled statically. Many keys are composed at run
  time (`r + "_known"`, `booth.cpp:491`; `"payoff_" ...` via `hit()`, `:852`; the `best()` helper sets
  `has_pass_leader`, `:1596`).
  - A literal-string scan flagged 24 keys. I spot-checked `payoff_*`, `has_*_leader`, `rank_*`, `*_third_att`,
    `*_known` and `*_pos_group`; all are set through composed keys.
  - **No confirmed dead reads.** A definite answer needs the runtime log the plan puts in Phase 1 ("a debug build
    logs any event emitted without a fact the schema says it carries").

**Set but never read.**
- All 16 keys that rules write with `set` are read by some rule.
- 953 declared facts are read by no rule (listed in the appendix, unread ones unstarred).

## 2. Rule schema

**Fields** (`commentary/src/rules.cpp:93-171`, structs at `rules.h:30-76`):

| Field | Meaning | Rules using it |
|---|---|---|
| `id`, `event`, `lines` | identity, event, the variants | 986 |
| `speaker` | `pbp`, `analyst` or `referee` (`rules.cpp:105-108`) | 986 |
| `when` | fact -> value, `[lo, hi]` or `{min, max}` (`read_range`, `rules.cpp:25-46`) | 976 |
| `slot` | where in the snap (set-up, live, result, analyst, angle, segment ...) | 435 |
| `priority` | added to the score | 390 |
| `topic` + `cooldown` | a topic rests N snaps once any rule on it speaks | 279 / 238 |
| `chance` | % it speaks when it wins | 154 |
| `set` | write-back: `key: value` or `key: [value, snaps]` (expiry in snaps); only `said_*` / `mem_*` keys pass validation (`rules.cpp:233-234`) | 103 |
| `says` | subjects left for the next line | 93 |
| `then` | **a follow-up event** looked up when this line ends | 93 |
| `max_per_game` | cap | 74 |
| `pays`, `setup {kind, who}` | setups and payoffs | 12 / 11 |
| `after` | variants said when the line before said a subject | 8 |
| `once_per_game` | | 4 |
| `rests`, `carries`, `restates` | extra topics rested; restate tags | 3 / 3 / 1 |

A file may also hold `families: [{id, pattern, rest}]`. There are 12 families, all in `00-families.json`
(`rules.cpp:73-91`).

**Loading** (`load_rules`, `commentary/src/broadcast.cpp:7-14`):
1. `Booth::declare`.
2. `load_dir` reads every `*.json` in name order: "std::sort(files...) // name order: stable load order on every
   machine" (`rules.cpp:177-197`).
3. `validate()` (`rules.cpp:219-277`) checks:
   - duplicate ids, unknown events, no lines;
   - unknown facts per event, and `set` keys that aren't memory facts;
   - setup `who` not a token, a follow-up to an unknown event;
   - unknown tokens, bad team-form suffixes, and token "needs" (a token only on a rule that requires its fact).

Tools print the errors and refuse to run (`tools/tune/booth.cpp`, after `load_rules`).

**Counts.** 986 rules and 3,169 variants (`after` variants included). There are 26 JSON files with rules, plus
`00-families.json` (families only) = 27 files.
- **Per speaker:** pbp 568, analyst 415, referee 3.
- **Per file:**

| File | Rules | File | Rules | File | Rules |
|---|---|---|---|---|---|
| 10-presnap | 66 | 41-analyst-more | 18 | 59-league | 84 |
| 20-pass | 55 | 42-breakdowns | 36 | 60-kicks | 65 |
| 21-run | 41 | 50-angles | 22 | 70-flags-segments | 64 |
| 22-details | 41 | 55-people | 18 | 72-referee | 43 |
| 30-result | 21 | 56-records | 29 | 74-game-management | 39 |
| 32-today | 18 | 56-stories | 71 | 76-reads-callbacks | 18 |
| 33-tally | 7 | 57-numbers | 29 | 77-payoffs | 12 |
| 40-analyst | 103 | 58-roster | 30 | 78-injuries | 27 |
| | | | | 79-momentum | 8 |
| | | | | 80-interviews | 21 |

- **Per event:**
  - Analyst 167, Story 140, PlayCall 108, PreSnap 88, Angle 58, Result 39, StoryFollow 30, SegmentFollow 24,
    Verdict 23, AnalystMore 18, Interview 15.
  - Note 13, Flag 13, KickFollow 12, Elsewhere 11, Punt 10, FieldGoal 10, Penalty 10, Timeout 10,
    InjuryUpdateFollow 10.
  - KeyCheck 8, PenaltyVerdict 8, Decision 8, InjuryUpdate 8, Tally 7, Kickoff 7, QuarterEnd 7, GameEnd 7,
    Momentum 7.
  - KickoffSet 6, TwoMinute 6, Read 6, Injury 6, CoachInterview 6, KickSetup 5, Kneel 5, GameOpen 5, OpenStakes 5,
    Halftime 5, TimeoutFollow 5, KickDecision 5, TimeoutsLeft 5.
  - Personnel 4, ClockNote 4, SegmentStats 4, Milestone 4, FlagResult 4, NoteFollow 3, InjuryFollow 3.
  - Onside 2, ExtraPoint 2, TwoPoint 2, Fake 2, Referee 2, Follow 1, OpenHandoff 1, PenaltyRef 1, MomentumFollow 1.
  - `InterviewFollow` is declared but has no rules.

## 3. Selection

The order from "event arrives" to "line text emitted":

1. **The booth builds the event's facts.** `Booth::record`, `open`, `presnap` and the segment calls set
   `Facts f` from the play record, the tallies and `BoothInfo`, then call
   `say(event, slot, facts, at, quarter, clock, follow)` (`booth.cpp:887`).
2. **`say` adds memory and context** (`booth.cpp:889-908`):
   - `mem_.add_to(facts, index_)` adds the live written-back facts (`rules.cpp:286-290`; expired ones are skipped).
   - `after_<subject>` = 1 for the subjects the previous line on this snap left (`says`).
   - `snap_<subject>` for anything said this snap, `snap_next_dd`, and `prev_restates_<tag>`.
3. **Candidates** (`choose`, `rules.h:238`, calls `candidates`, `rules.cpp:388-411`). For each rule of the event, in
   load order:
   - skip it on no lines, a restate tag already said, `once_per_game` used, `max_per_game` reached, every long
     variant worn (`Memory::spent`), or its topic in cooldown;
   - otherwise keep it if every condition holds.
   - The survivors are `stable_sort`ed by `score_of` (`rules.h:94`): `when.size() + priority`, **+1 if it links**
     (an `after` subject the query marks, `link_of`, `rules.cpp:379-386`).
4. **Phrase-family rest filter** (`rules.h:241-260`): a rule drops out if every one of its variants matches a resting
   family (matched on `plain_teams(raw)`).
5. **Optional silence** (`rules.h:261-266`): the event is optional when it isn't a `...Follow` and the top candidate is
   the analyst's, or the event is Angle, Story, Note, Tally or Momentum. With nothing fresh, an optional event says
   nothing; a required one falls back to the resting candidates.
6. **The top score's rules** (`rules.h:267-271`).
7. **Least recently used tiebreak** (`rules.h:272-275`): `mem.last_used(id)`, where never = -1,000,000.
8. **Seeded tiebreak roll** (`rules.h:277`): `rng.next_below(pool.size())`, only when more than one rule is left.
9. **Chance roll** (`rules.h:278`): `rng.next_below(100)`, only for `chance < 100`. A miss is silence.
10. **Variant** (`rules.h:279-282`, `Memory::next_from`, `rules.cpp:346-377`). It deals from a per-rule shuffle bag
    (per subject for `after` variants). The bag is refilled with the fresh variants and Fisher-Yates shuffled from
    `rng`. A resting-family variant is swapped behind a fresh one in the bag, or a fresh line is taken from outside
    the bag. Long lines (`kWornWords`) are "worn" once said.
11. **Optional again** (`rules.h:283`): if the dealt variant still rests and the event is optional, silence.
12. **Memory writes** (`rules.h:284-287`): `mem.used` (count, last snap, topic and `rests` stamps), the families'
    last snap, and the rule's `set` facts with expiry.
13. **Tokens filled and the first letter capitalised** (`rules.h:288`, `fill_line`; team forms rotate through
    `Booth::token`).
14. **Back in `say`, text post-processing** (`booth.cpp:911-958`):
    - **the angle repeat check:** an angle about the man the last angle named within 2 snaps is dropped, which
      returns **after** step 12's memory writes (`:916-923`);
    - `own_side`, tidying the gap left by an omitted team name;
    - the analyst hedge cap ("I think ..." after `kHedges`);
    - doubled small words; the "dropped ... Dropped" fix.
15. **Timing and bookkeeping** (`booth.cpp:962-1012`):
    - `seconds = words / 2.7`; the rule, event, variant, score, link and restates go on the `Line`;
    - setups open and payoffs count; `why` is built; `lines_.push_back`;
    - running totals are marked said; `cursor_ = at + seconds + 0.5`; angles rest.
16. **The follow-up**, if the rule has `then` and there's room (`booth.cpp:1013-1014`). See question 6.

## 4. Nondeterminism

**(a) Random draws.** There is one stream per booth, `fsim::Pcg32 rng_` (`booth.h:322`), seeded in the constructor:
`rng_(info_.seed * 0x9E3779B97F4A7C15ULL + 0xB0074, 0xb007ULL)` (`booth.cpp:606`). `BoothInfo::seed` is the game's
seed (tune `info.seed = s.seed`, `tools/tune/booth.cpp`). The stream has exactly three draw sites:
- the tiebreak among equally old top-score rules (`rules.h:277`);
- the `chance` roll (`rules.h:278`);
- the shuffle-bag refill (`rules.cpp:358`).

Every one of these is reached only through `choose`, called from `say` (`booth.cpp:909`). One choice that changes
(a different winner, a bag refilled at a different moment) shifts every later draw in the game.

Other "random" choices already use **hashes, not the stream**:
- `Booth::coin(who)`: seed, snap, man and line count (`booth.cpp:637-645`).
- The two snap rolls `roll` / `roll2` (0-99): seed and snap (`booth.cpp:1047-1053`). Rules test them: "a detail line
  takes a share of the snaps ("roll": [0, 39])".
- A size-word parity: `(pt * 31 + pp + int(info_.seed)) & 1` (`booth.cpp:2868`).

**(b) Other sources of difference.**
- **Thread-pool completion order (the only one found).** The day's other games run on a pool and post their finals
  to a `Scoreboard` in finishing order (`mgmt/src/sim_bridge.cpp:376-400`; the `Scoreboard` struct is at
  `mgmt/include/footballmgmt/sim_bridge.h:97-117`). The booth reads `board->finals()` in that order
  (`mgmt/src/booth_feed.cpp:1012-1014`).
- **Unordered containers:** none in `commentary/` or `booth_feed.cpp` (grep: no `unordered_`). Booth state is
  `std::map` / `std::set` keyed by strings; rules keep load order; candidates are `stable_sort`ed.
- **Pointer-keyed ordering:** none found. The `const Rule*` lists are ordered by load order, never by address.
- **Wall-clock time:** none in the booth. `sim_bridge.cpp:366` reads `steady_clock` "reporting only: nothing in a game
  reads it".
- **Uninitialised values:** not determinable by reading. The structs use default member initialisers throughout
  (e.g. `Line`, `booth.h:143-161`). A sanitizer run would settle it; no existing tool does that.
- **Live 3D games:** while you play, the pool is still running. The booth reads whatever has finished at each
  quarter break (`booth.h:86` `elsewhere`, "the pool's games end while you are still playing yours"). That is
  timing-dependent by design.

**(c) Week 14.**
- **Each game's score is repeatable.** Every other game is seeded from its id:
  `w.seed ^ Rng::hash("booth/" + sg.id)` (`tools/leaguesim/main.cpp:113`).
- **The order varies, and the pool always finishes first.** `engine.play` joins the pool before returning
  (`sim_bridge.cpp:400`), so the booth sees *every* final, in thread-finishing order.
- **The pick depends on that order.** `Booth::elsewhere` picks one game a break by a score: 2 for a division rival,
  +1 for the same conference. On a tie, the strict `if (score > best)` keeps the **first in the list**
  (`booth.cpp:1505-1513`).
  - Two rival games scored equal in week 14, so the finishing order picked which was told: the Freedom vs Blizzard
    in one run, the Iron vs Twisters in the other (Session 2's run pair).
  - That changes `elsewhere_told_` and the rule said (`rival_lost` vs `rival_won`), which may consume a different
    number of stream draws. From there on, variants and tiebreaks shift (Session 2 saw play 87 deal variant 1 in one
    run and 3 in the other).
- **Why Q1 matches across builds.** The first `Elsewhere` call is the end of Q1 (play 44, `Q1 0:00`). Nothing before
  it reads the scoreboard, so everything up to that line is fully seeded. In Session 2, run 2's Q1 matched the
  pre-change v11 sample byte for byte. Run 1 differed only on that last line.
- **It's only the order.** Three more replays here gave identical transcripts, with the same five `Elsewhere` picks
  at plays 44, 86, 120, 163 and 163. Across all pairs, the play indices and events never differ; only the rules and
  variants from the first `Elsewhere` line on do. I found no second source. Sorting `finals()` (or the booth's pick)
  by game id would make leaguesim repeatable. Per-decision seeds (Phase 1c) would limit the spread to the elsewhere
  lines themselves.

## 5. Session 2's engine changes

`git diff --stat` shows 60 insertions and 6 deletions over seven files. In the booth itself:

```
rules.h   + int variant = -1;   (in Pick)
rules.h   + p.variant = v;      (after the variant is dealt, before return)
booth.h   + std::string event; int variant = -1;   (in Line)
booth.cpp + l.event = p.rule->event; l.variant = p.variant;
```

- `broadcast.cpp` adds `golden_transcript()`, which only reads `booth.lines()`.
- tune and leaguesim add the flags.
  - Defaults are unchanged: `data_dir` defaults to `FCALL_DATA_DIR`, the same argument `load_rules()` used, and the
    seed formula changes only when `--booth-seeds` is given.
  - The transcript is written after the broadcast finishes.

**Answer: no.** Recording the event and the variant adds, removes and reorders no random draw and no selection step.
They are copies of values already computed (`v` from `next_variant`, the winning rule's `event`), assigned after
every draw and memory write. Evidence: `diff.py` exits 0 against the golden set, and the default week 14 Q1 matched
the pre-change sample byte for byte.

## 6. Follow-ups

**Matched when the first line finishes, synchronously, in the same call.** At the end of `say`, after the first line
is pushed and `cursor_` moved past it:
`if (follow && !p.rule->response.then.empty() && cursor_ + kLongLine <= gap_ - kSpace) say(p.rule->response.then, "follow", facts, cursor_, ...)`
(`booth.cpp:1013-1014`).
- **Nothing is queued:** the follow-up is resolved immediately, on the same snap and before the next play record is
  fed.
- **It speaks only if a full long line still fits** in the gap before the next snap.
- **One level only:** the nested `say` passes `follow = false`, so a follow-up's own `then` is ignored.

**What the follow-up query sees:**
- the same `facts` copy as the first line, which already includes the live memory facts;
- re-added memory, which now includes the first line's `set` writes;
- `after_<subject>` for what the first line `says`, because `lines_.back()` is now the first line on the same snap
  (`booth.cpp:893-894`);
- `snap_*` for every subject said this snap, and `prev_restates_*`.

Speaker is not a query filter: `candidates` filters by event only (`rules.cpp:391`), so a follow-up event's rules can
be either voice today.

## 7. Timing

**The booth models time.** Each line has `at` (seconds from the snap; negative is before it) and `seconds`
(`words / 2.7`, `kWordsPerSecond`, `booth.cpp:22`, `:963`). A per-snap budget decides what is said:
- `cursor_`: the end of the last line plus a 0.5 s breath (`:1006`);
- `gap_`: the time to the next snap, 38 s or 22 s in a hurry-up (`:2060`, `:2455`), 60 at the open (`:1237-1238`),
  40 at breaks (`:1606`, `:1943`), stretched for big plays (`:2486`) and injuries (`:1837`);
- `kSpace = 10`: "seconds of each gap left to the crowd" (`:23`);
- `kLongLine = 15`: "the longest a line may run" (`:24`).

Every optional beat checks `cursor_ + kLongLine <= gap_ - kSpace` before it speaks: the analyst, his second beat,
angles, the tally, follow-ups (`:2526-2552`, `:1013`). The "quiet rules" are this budget plus the optional silence in
`choose`, `chance`, the `roll` shares and topic cooldowns. tune checks the result against its targets (talk share,
"quiet 40-60% of a 38 s gap").

**What happens at the next snap.**
- **Headless:** nothing is ever cut or left queued. The booth runs after each play record arrives and fills only the
  budget before the next snap, so no headless line overlaps a snap by construction.
- **In the 3D game:** lines are queued as text. Each shows at `BoothClock + clamp(at - playEnd, 0, 2)`, in order, and
  is **never dropped or cut**: `BoothQueue.Add(...)` then `PumpBooth` shows what's due and keeps the last five
  (`unreal/Football/Source/Football/FootballGameDirector.cpp:636-665`). The 3D game leaves only seconds between
  snaps, not 38, so a line about play N can appear after play N+1 snapped.

## 8. Tests and tools

**46 tests:** 33 in `commentary/tests/test_booth.cpp`, 9 in `test_rules.cpp` and 4 in `test_words.cpp`.
- **Loading:** `test_rules.cpp:99` (unknown fact, unknown token, unguaranteed token, unknown event, duplicate id),
  `:167` (after-variants), `:184` (setups); `test_booth.cpp:40` (the real files load clean).
- **Selection:** most specific wins (`rules:31`), shuffle bag (`:46`), once / cooldown / set expiry / rests (`:57`),
  after-variants (`:125`), families (`:218`), restates (`:242`).
- **Words:** number words, spotting, records and ordinals (`test_words.cpp`).
- **Whole games on fixed seeds** (typically 41-48, 31-60, 61-90):
  - structure: one set-up and one live line a snap, no `{` left in the text, analyst share, quiet share;
  - truth: spots, third-down counts, run gaps, today's stats, flags and fouler, injuries, personnel;
  - timing and order: notes before the snap, reads before the snap, kickoff set-ups;
  - repetition: momentum, recaps, family rests, payoffs;
  - names: surnames on the field, team forms;
  - management inputs: stories, interviews, elsewhere.
- **Determinism:** only `test_booth.cpp:136` "the same seed calls the same game" (seed 7 twice, line texts compared).
  The golden diff is not in the suite.
- **Fog:** no direct test. `test_booth.cpp:1082` bans personality labels ("Captain", "Diva", "Hothead"...) from all
  text.

**`tools/commentary/lint_lines.py`:**
- **Checks:** `ithink`, `nobody` (P14), `record` (P17), `bare` (P7), `filler` (P2/P13), `flag` (P9), `clock`, `the`
  (team tokens and doubled articles), `nameless` (P5).
- **Game mode:** `--game FILE` counts the analyst's takes, how many are marked as opinion, and filler in a transcript.
- **What it doesn't check:** fact names, token names or fog. It **always exits 0**; it's a report.

**Command lines:**
```
tune --booth N [--booth-why] [--booth-rules] [--booth-golden DIR] [--booth-seeds A-B] [--booth-data DIR]
    plays N games (seeds 51000 + 977*g unless --booth-seeds), prints game 1 as a broadcast (--booth-why adds
    "[rule, score N, picks up S: fact=value ...]" under each line), then the checks over all N; --booth-rules: every
    rule's count. Exits 1 if the line files have errors.
leaguesim --booth W [--booth-why] [--out FILE] [--booth-golden FILE] [--booth-data DIR] [--data DIR] [--seed N] [--config C]
    plays W weeks, then calls week W+1's first game (default seed 2027, config default-32); prints it, writes --out
    (default docs/sample-booth-league-game.txt), then the team-name counts.
py tools/commentary/golden/diff.py [--update] [--data DIR]
py tools/commentary/lint_lines.py [--max N] [--game FILE]
build/all/commentary/Release/footballcall_tests.exe
```

## 9. Play log

**It exists:** `fsim::PlayRecord` (`sim/include/footballsim/game.h:621-687`), one per snap, from
`Game::plays()` (`:897`).
- **Situation before the snap:** quarter, `offense` (0 home, 1 away), down, distance, yardline, timeouts, score,
  clock (tenths of a second).
- **The call:** `kind` (the `PlayKind` enum: Pass, Run, Scramble, Sack, Kneel, Spike, Punt, FieldGoal, ExtraPoint,
  TwoPoint, Kickoff, Onside, Fake, NoPlay), personnel, box, coverage, play-action, motion and so on.
- **People:** `passer`, `target`, `carrier`, `tackler`, `assist`, `sacker`, `interceptor`, `forced_fumble`, `kicker`,
  `returner`, `foul_by` and others.
  - These are `int8` per-game person indices (-1 none; kicker -2, punter -3, `:619`), **not** management player ids.
  - Management maps them through `SimBoxScore::lineups` (`mgmt/include/footballmgmt/sim_bridge.h:58`).
- **Results:** yards, `first_down`, `touchdown`, `turnover`, `safety`, the penalty fields, the next situation, kick
  results. Interceptions and sacks show through `kind` and the people.
- **No play index field:** the index is the vector position.
- **No drive number:** the drive is private game state (`game.h:1082-1083`). The booth rebuilds drives itself
  (`booth.cpp:2641`, `:3274`).
- **Management keeps play logs too:** `SimBoxScore::plays`, "kept for the current and last season"
  (`sim_bridge.h:56-57`), filled at `sim_bridge.cpp:265`, cleared for older seasons at `:434-436`.
- **How the booth receives plays:** `Booth::record(rec, after, detail)` (`booth.h:172`). `broadcast_game` feeds each
  record once the next one exists (`broadcast.cpp:92-107`).

## 10. Save system

**A save is a command journal that is replayed from the seed, not a dump of the World.** Management "can't write a
World out yet" (`mgmt/include/footballmgmt/game_session.h:198-206`).
- **File:** one JSON file, `{"format":"football-proto-save", version, options, journal, check}`, written to a `.tmp`
  file and renamed (`mgmt/src/game_session.cpp:1316-1333`).
- **Loading:** `load` migrates and replays the journal (`:1363-1419`).
- **Games you played in 3D** are journaled as box JSON (`box_json`, `:171-219`), **without `plays`**. Their play
  records are gone after a load.

**Season memory already exists:** `std::map<std::string, int> boothSaid; // #110 C8: the commentary booth's season
memory` (`mgmt/include/footballmgmt/world.h:1282`).
- It's used through the `said_this_season` / `mark_said` hooks (`booth.h:44-46`, `booth_feed.cpp:965-999`,
  `:1075-1087`; `apply_booth_said` is called after a 3D game in `mgmt/src/front.cpp:270-273`).
- **Gap: it's lost on load for 3D-played games.** On replay, the human hook returns the saved box
  (`game_session.cpp:1414`), so `apply_booth_said` never runs for them. AI games re-run their booth-free sim, so
  nothing marks them either.

Season-scope booth memory could live in `boothSaid` (it's already on the World) if the journal records it, e.g. in
the played-game entry. Other non-sim season memory sits beside it: `stories`, `news`, `pressers`, `recaps`,
`powerRankings` (`world.h:1271-1279`).

## 11. Memory

**Per game:**
- `Memory mem_` (`booth.h:321`; class at `rules.h:142-170`) holds:
  - per-rule use counts and last snap, topic stamps, shuffle bags, worn long lines;
  - family stamps;
  - written-back facts `{value, expire snap}`, added to every query while live (`rules.cpp:286-290`).
- `said_*` and `mem_*` are just written-back facts, set by rules' `set` blocks (`said_stadium` by the open's rules)
  and in two places in code (`said_score` reset to 0 on a score, `booth.cpp:2301`, `:3148`).
- A lot of booth memory is plain C++ members, not facts: `elsewhere_told_`, `setups_` (payoffs), the tallies, angle
  priorities, `hedges_`, `dd_said_`, the team-voice state.

**Reset:** a new `Booth` is constructed per game (`broadcast_game`; the Unreal director makes one per match), so
everything resets by construction. **Across games:** only the `boothSaid` hooks (question 10) and management's story
facts.

## 12. Fog

**Enforced by convention, in `booth_feed.cpp`, which decides what reaches the booth.**
- Its comments mark each input public: "public, from the results and standings" (`:49`), "the media guide" (`:734`),
  "the roster's listed height and weight" (`:742`), "never the label itself, only what he says" (`:753`).
- Reputations come from public stat lines, e.g. `rep_scrambler` from scrambles per dropback (`:958-963`).
- No rating or hidden-trait value is passed as a fact or token, so no rule can test or say one.

**What is not enforced:**
- **The loader:** facts carry no "exposable" flag, and the token "needs" mechanism guards presence, not secrecy.
- **The linter:** it doesn't check fog.
- **The tests:** one test bans personality labels from the text (`test_booth.cpp:1082`).

---

## Plan deviations

| # | The plan assumes | The code shows | Phase | Effect |
|---|---|---|---|---|
| 1 | No fact schema; rules fail silently on unknown facts | Every event declares its facts and tokens (`EventDef`, `booth.cpp:497-603`). The loader rejects unknown facts, tokens and events, duplicate ids, non-memory `set` keys and unguaranteed tokens (`rules.cpp:219-277`), and tools refuse to run. What's missing: types, ranges, enum labels, sources, `exposable`. The silent failure left is a declared fact the code doesn't set (read as 0). | 1a, 1b | Easier: extend `EventDef` rather than invent `facts.json`. "Unknown fact" and "wrong event" already exist. |
| 2 | Checks go in `lint_lines.py` | The real validator is C++ and tested (`test_rules.cpp:99`). The linter is a report that always exits 0 and knows no fact names. | 1b | Put schema checks in the C++ validator, or give the linter an exit code. |
| 3 | One shared stream drives everything | The stream has 3 draw sites (tiebreak, chance, bag shuffle). `roll`/`roll2`, `coin` and the size parity are already per-snap hashes. | 1c | Smaller than implied. |
| 4 | Week 14's instability is an RNG problem | It's the scoreboard order, which 1c alone won't fix: management must sort `finals()` or the booth break ties by game id. Live 3D games are timing-dependent by design and can't join a golden set. | 0, 1c | A small management fix is needed before week 14 can rejoin the golden set. |
| 5 | A `roll` fact is new | `roll` and `roll2` (0-99) are already on every snap and kick event, and Timeout has `roll` (`booth.cpp:58`, `:137`, `:583`). Story and segment events lack it. | 3b | Mostly done. |
| 6 | `query` and `selected` are one step today, which matters once Phase 7 drops lines | They are one step, and it already bites: `choose` writes all memory (uses, bags, families, `set` facts) before `say` can still drop the line (the angle repeat check, `booth.cpp:916-923`). | 3a | Confirms the need; the split fixes an existing leak. The text rewrites in `say` (hedges, own side) must stay after selection. |
| 7 | Follow-ups might be matched when queued; a snap can land during Quinn's line | Follow-ups resolve synchronously right after the first line, on the same snap, and only if a whole line still fits before the snap (`booth.cpp:1013`). Headless, no line overlaps a snap. | 3c, 7a-7b | 3c's goal already holds headless. The real gap is the Unreal ticker, which queues text and never drops or cuts it (`FootballGameDirector.cpp:636-665`), with seconds between snaps, not 38. Phase 7 is mostly Unreal-side work. |
| 8 | "Either voice picks up" needs new query logic | `candidates` doesn't filter by speaker, so a follow-up event's rules can already be either voice. Only the "the other voice first" tiebreak is new. | 3d | Easier. |
| 9 | Long stories need chaining for interruption points | Lines are capped at about 15 s (`kLongLine`) and budgeted per gap. Stories already come at fixed moments (README story table) and "none in a hurry-up, the two-minute drill or overtime". | 3e, 6b | 6b's downtime rule largely exists. 3e matters only with Unreal-side cutting. |
| 10 | Rules get a new `then` block for effects | `then` already exists: it's the follow-up event (93 rules). Effects already exist as `set` with expiry in snaps (103 rules). | 4a | Name clash: the effects block needs another name, or extend `set`. Missing: season scope, drive/quarter/game expiry units, and non-`said_`/`mem_` keys. |
| 11 | `said_*` must move onto rule write-back | `said_stadium` etc. are already set by rules' `set`. What's left is C++ member state (`elsewhere_told_`, setups, tallies, angles) and two code writes of `said_score`. | 4b | Mostly done; a zero-diff refactor of the rest is still possible. |
| 12 | Repeatability is new | `once_per_game` (4 rules), `max_per_game` (74), topic cooldowns (238), worn long lines, and season-level `said_this_season`/`mark_said` for interviews, angles and hometown already exist. | 4c | Partly done; per-season repeatability is the new part. |
| 13 | Season memory saves with the franchise | `World::boothSaid` exists, but saves are journal replays, and it's lost on load for 3D-played games (`game_session.cpp:1414`). | 4d | Harder: needs journaling of booth memory, not just a field. |
| 14 | The chronicle may be mostly wiring | `PlayRecord` exists per snap with people. But ids are per-game int8 indices (mapped via `lineups`), there's no drive number or play index field, and 3D-played games lose their plays on load. | 5a | Mostly wiring plus a drive counter and an id map. Season-old chronicles need the box's `plays` saved. |
| 15 | Sifted patterns are new commentary | The booth already hand-codes several of the starter patterns: three-and-out (`angle_three_out`), QB hot/cold streaks, momentum (`mom_*`), payoffs for tested men, drive tallies, lead changes. | 5e | Overlap: sifted patterns should replace or feed these, or they'll double up. |
| 16 | Observability starts from nothing | `tune --booth-rules` already counts every rule and "rules used at least once" (`tools/tune/booth.cpp:258`). `--booth-why` prints each winner's matched facts. `candidates()` is public, so a decision log can list the field. | 2a, 2b | Easier. |
| 17 | `exposable` per fact enforces fog | Fog is enforced upstream: management never passes ratings or hidden traits. | 1a | An `exposable` flag mostly documents. The real guard would sit on `booth_feed.cpp`'s inputs and on tokens. |
| 18 | A words-per-play density budget is new | The time-gap budget (`kSpace`, `kLongLine`, the gaps) already acts as one, and tune checks talk share and quiet share. | 7d | Partly exists; the work is making it one tunable setting. |
| 19 | 27 rule files | 26 files with rules plus `00-families.json`; 986 rules, 3,169 variants; 1,347 declared facts (953 unread). | 1a | Writing a typed schema is a big job unless the person families (9 × 74) are declared as one template. |
| 20 | (not covered) `InterviewFollow` | Declared with no rules. | 2 | A dead-rule report should include dead events. |

## Final check

`py tools/commentary/golden/diff.py`: "golden: 20 games, 11247 lines; 0 games changed, 0 lines changed", exit 0.

## Appendix: declared facts by event group

Starred facts (`name*`) are read by at least one rule. "Person families" are the prefix plus each of the 74
background facts listed first. Types and ranges aren't declared in code; see `data/commentary/README.md` for
encodings.

```
BG (74): pos_group rookie years_pro draft_round pro_bowls contract_year revenge career_td career_pass_td rep_deep_thrower rep_scrambler rep_ball_hawk known season_games season_att season_comp season_pass_yds season_pass_td season_int season_rush season_rush_yds season_rush_td season_rec season_rec_yds season_rec_td season_sacks season_picks season_tackles last_games last_pass_yds last_pass_td last_int last_rush_yds last_rec last_rec_yds last_sacks season_fg_att season_fg_made season_fg_long season_fg50_att season_fg50_made inj_status new_team debut first_start draft_pick draft_ago new_deal lg_rank_pass_yds lg_rank_pass_td lg_rank_rush_yds lg_rank_rec_yds lg_rank_sacks lg_rank_picks hometown_game tie_kind tie_ago games_logged best_rush_yds best_rec_yds best_pass_yds best_sacks best_catches back_games age season_nth years_team one_team rep_checkdown rep_bouncer voice height_in weight_lb size_kind

### Analyst, AnalystMore, Angle, ClockNote, Decision, Flag, FlagResult, Follow, Personnel, PlayCall, PreSnap, Read, Referee, Result, Tally, Verdict (864 facts)
person families (each + the 74 background facts): breaker, carrier, catcher, coverer, interceptor, qb, sacker, tackler, target
after_contact* air_yards* align_errors* angle_top* before_contact* big_play* blind* blitz* blockers blowout* bounced* box* broken busted* career_kind* caught_by_other* cb_careful* cb_careless* cb_giveaways* cb_key* cb_turnover* cb_upset* chipped clock* completed* contested* coverage* cutback* dd_said* def_blitzes* disguised* distance* down* down_again* drive_count* drive_gained* drive_secs* dropped* early* excite fg_range_if* fg_range_now* first_down* flag_again* flag_count_team* flagged_home* fooled* form_kind* form_league_rank* form_near* foul* foul_accepted* foul_first_down foul_on_offense* foul_repeat* foul_yards fouler_nth* fumble fumble_lost* gain* goal_to_go* going_for_it* has_assist* has_breakup* has_carrier* has_coverer* has_fouler* has_fouler_number has_fouler_pos has_route* has_tackler* has_target* heavy* home_offense* hurry* incomplete* intercepted* kind_pass kind_run* kind_sack kind_scramble* late_close* lead_change* lead_taken man* margin* margin_after* missed* move_won* moves* mugged* near_line* next_decision* next_distance* next_down* next_first* off_rush_today* off_third_att* off_third_conv* off_third_rate* offsetting* out_of_bounds* overtime* personnel* personnel_new* picks* play_action* playoff* points* possession_change* press_bail* pressure_source* pressured* pump_bit* qb_keep* qb_receiver_new* qb_receivers* qb_today_att* qb_today_comp* qb_today_cross* qb_today_yds* quarter* quick* read_step* red_zone* rep_kind* roll* roll2* roster_back_games* roster_kind* roster_status* roster_via* route* route_depth run run_crossed* run_design_side run_gap run_scheme* run_side rushers* sack_lane* sacked* sacker_today_sacks* safety* screen* sep_catch* shell* short_of_line* shown_shell* side size_kind* size_side* slid* sneak* spot_play* spot_said* stuff_cause* stuffed* tackle_how* tackler_today_tackles* td* throw_reason* throw_type* throwaway* thrown tied_before* tied_now* ties_ago* ties_kind* timeouts_def* timeouts_off* tipped* to_goal* today_catches* today_rec_cross* today_rec_moved* today_rec_yds* today_rush* today_rush_cross* today_rush_moved* today_rush_yds* ttt* turnover* two_minute* unblocked* under_center wiped_gain* wiped_pick* wiped_stop* wiped_td* wp wp_after wp_swing wp_swing_abs* yac* yardline* zone*

### ExtraPoint, Fake, FieldGoal, KickDecision, KickFollow, KickSetup, Kickoff, Kneel, Onside, Penalty, PenaltyRef, PenaltyVerdict, Punt, TwoPoint (743 facts)
person families (each + the 74 background facts): breaker, carrier, catcher, coverer, interceptor, qb, sacker, tackler, target
angle_top* big_return* blocked* blowout* clock* distance* down* downed early* ends_game* fair_catch* fg_range_now* first_down* flag_again* flag_count_team* flagged_home* foul* foul_first_down foul_on_offense* foul_repeat* foul_yards fouler_nth* has_fouler* has_fouler_number has_fouler_pos inside20* kick_distance* kick_out kick_result kicker_beyond_long* kicker_game_fg_att* kicker_game_fg_made kicker_known kicker_season_fg50_att* kicker_season_fg50_made kicker_season_fg_att* kicker_season_fg_long* kicker_season_fg_made kind_fg* kind_kickoff kind_onside kind_punt* kind_two kind_xp kneel_first* late_close* lead_change* lead_taken made* margin* muffed* net next_first* off_rush_today* offsetting* overtime* playoff* points* quarter* quarter_open* return_td* return_yards* returned* roll* roll2* short td* tied_before* tied_now* timeouts_def* timeouts_off* to_goal* touchback* turnover* two_minute* wp yardline*

### Story, StoryFollow (268 facts)
person families (each + the 74 background facts): qb
blowout* clock* early* has_out_sub* key_kind* late_close* margin* match_division* match_last* match_last_ago* match_last_lost* match_last_margin* match_last_playoff* match_last_tied* match_last_won* match_losses match_ls_losses match_ls_meetings* match_ls_wins match_meetings match_rival* match_rivalry* match_season_meetings* match_streak* match_wins other_berth_clinched other_champion other_clinch_berth_if_win other_clinch_div_if_win other_close_games* other_close_losses* other_close_wins* other_coach_known other_coach_new other_coach_side other_diff_abs* other_div_clinched other_div_out other_div_rank other_elim_div_if_loss other_games* other_games_back other_games_over* other_home_games other_home_losses other_home_wins other_last_home other_last_margin other_last_result other_last_season_games* other_last_season_losses other_last_season_playoff* other_last_season_wins* other_losses* other_low_pass other_low_pass_def other_low_rush other_low_rush_def* other_low_sacks other_low_scoring other_low_scoring_def other_low_takeaways other_missing_qb other_off_bye* other_papg other_pass_def_pg other_pass_pg other_point_diff* other_power_move other_power_prev other_power_rank other_ppg other_prev_result other_rank_pass other_rank_pass_def other_rank_rush* other_rank_rush_def* other_rank_sacks other_rank_scoring other_rank_scoring_def other_rank_takeaways other_road_games* other_road_losses other_road_wins* other_rush_def_pg other_rush_pg other_sacks other_seed other_streak other_takeaways other_team_count other_ties* other_week other_wins* out_group* out_leader* out_nth* out_pro_bowl out_rank out_sub_first* out_timeline* out_weeks* overtime* place_altitude place_capacity place_high_altitude* place_named* place_neutral* place_roof* place_sellout* place_surface* place_transatlantic* place_travel_km place_tz_diff* playoff* qb_milestone_near* quarter* rec_gap* result* story* story_home story_offense* team_berth_clinched team_champion* team_clinch_berth_if_win* team_clinch_div_if_win* team_close_games* team_close_losses* team_close_wins* team_coach_known* team_coach_new* team_coach_side* team_diff_abs* team_div_clinched team_div_out* team_div_rank* team_elim_div_if_loss* team_games* team_games_back* team_games_over* team_home_games* team_home_losses* team_home_wins* team_last_home team_last_margin* team_last_result* team_last_season_games* team_last_season_losses team_last_season_playoff* team_last_season_wins* team_losses* team_low_pass team_low_pass_def team_low_rush team_low_rush_def team_low_sacks team_low_scoring team_low_scoring_def* team_low_takeaways team_missing team_missing_qb* team_off_bye* team_papg team_pass_def_pg team_pass_pg team_point_diff* team_power_move* team_power_prev team_power_rank* team_ppg team_prev_result team_rank_pass team_rank_pass_def team_rank_rush* team_rank_rush_def* team_rank_sacks* team_rank_scoring* team_rank_scoring_def* team_rank_takeaways* team_road_games team_road_losses team_road_wins team_rush_def_pg team_rush_pg team_sacks team_seed* team_streak* team_takeaways team_team_count team_ties* team_week* team_wins* two_minute* wp

### Injury, InjuryFollow, InjuryUpdate, InjuryUpdateFollow (90 facts)
person families (each + the 74 background facts): hurt
blowout* has_inj_sub* inj_backup_qb* inj_contact* inj_group* inj_head* inj_home inj_margin inj_off inj_on_ball* inj_qb* inj_severity* inj_status* inj_sub_seen* inj_team_qb_other* quarter*

### Interview, InterviewFollow (76 facts)
person families (each + the 74 background facts): iv
margin* quarter*

### OpenStakes (47 facts)
away_flags away_games away_giveaways away_last_result away_ls_games* away_rush_yds away_streak away_third_att* away_third_conv away_top away_yards* blowout* has_pass_leader* has_rec_leader* has_rush_leader* home_flags home_games home_giveaways home_last_result home_leads home_ls_games* home_rush_yds home_streak home_third_att* home_third_conv home_top home_yards* late_close* margin_abs* open_careless* open_defences* open_gap* open_opener* open_shootout* open_stakes* open_streaks* overtime* pass_leader_blitzed* place_named* place_sellout* playoff* points_total* quarter* tied_now* top_diff* week* yards_diff*

### GameOpen (46 facts)
away_flags away_games away_giveaways away_last_result away_ls_games* away_rush_yds away_streak away_third_att* away_third_conv away_top away_yards* blowout* has_pass_leader* has_rec_leader* has_rush_leader* home_flags home_games home_giveaways home_last_result home_leads home_ls_games* home_rush_yds home_streak home_third_att* home_third_conv home_top home_yards* late_close* margin_abs* open_careless* open_defences* open_gap* open_opener* open_shootout* open_streaks* overtime* pass_leader_blitzed* place_named* place_sellout* playoff* points_total* quarter* tied_now* top_diff* week* yards_diff*

### GameEnd, Halftime, QuarterEnd, SegmentFollow, SegmentStats, TwoMinute (43 facts)
away_flags away_games away_giveaways away_last_result away_ls_games* away_rush_yds away_streak away_third_att* away_third_conv away_top away_yards* blowout* has_pass_leader* has_rec_leader* has_rush_leader* home_flags home_games home_giveaways home_last_result home_leads home_ls_games* home_rush_yds home_streak home_third_att* home_third_conv home_top home_yards* late_close* margin_abs* open_careless* open_defences* open_gap* open_opener* open_shootout* open_streaks* overtime* pass_leader_blitzed* playoff* points_total* quarter* tied_now* top_diff* yards_diff*

### Note, NoteFollow (24 facts)
blowout* clock* flags giveaways late_close* margin* note* note_home note_offense other_giveaways* pass_yds playoff* pts_off_to* quarter* red_fg red_td* red_trips run_pts rush_yds* third_att third_conv third_rate* top top_other

### CoachInterview (18 facts)
coach_known* coach_new* coach_side games home losses quarter* rank_pass* rank_pass_def rank_rush* rank_rush_def rank_sacks* rank_scoring rank_scoring_def rank_takeaways streak* team_count* wins

### Timeout, TimeoutFollow (13 facts)
caller_against* caller_left caller_margin* caller_off* clock* distance* down* kick_next* late_close* quarter* roll* to_goal* two_minute*

### Momentum, MomentumFollow (9 facts)
blowout* late mom_home* mom_kind* mom_level* mom_margin* mom_swung* playoff* quarter*

### Elsewhere (8 facts)
final* margin* quarter* rival_lost* rival_side* same_conf scoreless* tie*

### KeyCheck (6 facts)
key_good* key_home key_kind* key_stat margin* quarter*

### KickoffSet (6 facts)
kick_home kick_set* margin* playoff* quarter* tied_now*

### TimeoutsLeft (6 facts)
tl_end* tl_fg_range* tl_had_ball* tl_left tl_margin tl_points*

### Milestone (3 facts)
margin* milestone_kind* quarter*

### OpenHandoff (3 facts)
key_kind* playoff* quarter*
```
