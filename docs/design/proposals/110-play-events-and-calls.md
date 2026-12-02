# #110 Play events, play descriptions and the commentary booth — proposal

_Status: **approved 2026-11-29** (written 2026-11-29; part C rewritten the same day after a research pass:
`docs/research/commentary-systems-review.md`; **Rob answered the questions 2026-11-29**, see the last section). On the sim's timeline (like #34), not a management group; the
foundation for stage 7's commentary (SCOPE "Open": presentation). Every number is a
placeholder to tune._

Goal: a two-person booth that calls every game like a broadcast, **exactly true to what the sim played**, that
remembers the game and the season, changes tone with the stakes, and doesn't wear thin after ten games. Text first;
spoken later (written lines + local speech, `docs/research/commentary-feasibility.md`). Three layers, each built and
tested before the next:

| Layer | Answers | Lives in | Example |
|---|---|---|---|
| **A. Events** | *when* things happen in a snap | the sim (each play keeps a list) | tick 142: catch by the slot receiver at (31.2, 4.8) |
| **B. Play description** | *what kind* of play it was | the sim (the snap record) | route Out, short, quick, caught 3 yd from the right sideline, 5.4 yd |
| **C. The booth** | *what's worth saying, who says it, when, and how* | a commentary library (not the sim) | "Quick out to the sideline, Ruiz, about 5." |

A sample of the result, a full drive with the reason for every line, is in **Appendix: a sample drive**.

## What exists today
- **Events:** only physics events from the world (`world.h` `EventType`: stumbled, recovered, fell, got up, a block
  broken or released) and the drill's shed / hold. HANDOFF §4.1 drew "events" in the per-tick snapshot, but no
  football moment (snap, throw, catch, tackle, first down, touchdown, flag) is ever emitted.
- **Unreal works them out itself:** the game director watches the play's phase (`PassPlay::phase()`), the carrier
  and the tackling state each frame, for animation cues (`FootballGameDirector.cpp`, `FootballMoveCue`). Every new
  consumer (commentary, crowd, camera, rumble, replay markers) would repeat that guesswork.
- **Rich per-snap facts already computed** in `PassReport` (passplay.h) and kept per snap in `PlayRecord` (game.h,
  #14 A1): kind, personnel, coverage and shell, blitz, play action, motion, passer / target / carrier / tackler /
  sacker / interceptor / breakup, air yards, aimed depth, time to throw, separation at throw and catch, YAC,
  pressure (and its source), contested, dropped, throwaway, the read he threw on, why he threw, disguised shell, mug
  look, rubs, busted routes, run before / after contact, missed tackles and who missed, bounced, stuffed (and why),
  fouls, kicks.
- **Dropped after the play (needed for layer B):** the target's **route** (`PassPlay::route_of`; 19 named routes,
  `route_depth`), the **throw type** (bullet / touch / lob, ball.h), the **catch spot across the field**, a run's
  **hole and side**, the carrier's **moves** (only counted).
- **Play-by-play log** (`Game::log()`, `tune --game N --log`, the in-game ticker): one plain style.
- **Per-game stats** for every player (`Game::player_line`, `stats()`), live during the game.
- **Management knows the people and the season** (mgmt library): names, age, hometown, college, years pro, draft
  year, team history (transactions), contracts, honours (Pro Bowl, All-Pro), injuries and the published injury
  report, standings and schedule, power rankings, news and story events (`player.h`, `world.h`, `news.h`).
  **Missing:** per-season and career stat totals (`SeasonLine` has games, starts, snaps and a placeholder
  "production", no yards or touchdowns) and a league record book (00 §16, later). Career milestones wait for them.
- **Win probability:** approved as a public number in #14 (Q3: "public win probability and EPA"), **not built**.
  The booth needs it to judge how big a moment is (C3).
- **Names in the sim:** `person_name()` gives "qb", "receiver 2"; the sim bridge maps sim persons to management
  players (`SimLineup`), so a managed game has real names.

## Principles
1. **The sim states facts; it never phrases them.** Layers A and B are numbers and categories in the sim; words live
   only in layer C.
2. **Read-only.** Nothing in the sim reads events, descriptions or lines (HANDOFF §4.1; decision 19). Turning the
   booth off changes no outcome and no state hash.
3. **Deterministic.** Same seed and inputs → same events, descriptions and lines (the booth's own random stream,
   seeded from the game seed).
4. **Never claim more than the facts guarantee** (the ex-EA rule: one wrong claim makes the booth look foolish). A
   line's conditions must prove every fact it states. **Only what's visible:** no true ratings, potentials,
   personality or hidden traits (decision 24); injuries only as published. A player's character comes through as
   **reputation built from what he has visibly done** (Rob 2026-11-29; C3), never from his hidden values.
5. **Specific beats general.** The most specific line that fits wins; general lines are the safety net.
6. **Silence is a line.** The analyst stays quiet when there's nothing worth saying; the crowd carries big moments.
7. **Logic and words are both data.** Rob can change what's said *and* when it's said without code (OOTP's limit,
   text-only editing, avoided).
8. **Text first.** Every part is readable in a headless run before any voice.

## A. Events

Each play (pass/run play, kick play) keeps `events()`: a list in tick order. One event:

| Field | Meaning |
|---|---|
| `tick` | when (the play's tick; ×1/60 s) |
| `kind` | the moment (table below) |
| `actor`, `other` | body ids (the catcher and the man covering him; the tackler and the carrier...), or none |
| `at` | field position (x along, y across) |
| `value` | one small number where it helps (yards, throw type, move kind, foul) |

| Group | Kinds |
|---|---|
| Snap and backfield | Snap · Motion set · Handoff · Play-action fake · Pitch / toss |
| Pocket | Pressure (first rusher within 2 yd, the existing `pressured` rule) · Unblocked rusher through · QB leaves the pocket · Scramble starts · Sack · Throwaway |
| Pass | Throw (target, throw type, why he threw) · Tipped at the line · Ball arrives: catch / contested catch / drop / breakup / interception · Catch at the sideline (feet in) |
| With the ball | Carrier move (juke, spin, stiff-arm, truck, hurdle, dive; won or lost) · First contact · Missed tackle · Crosses the first-down line · Crosses midfield / the 20 · Fumble · Recovery · Out of bounds · Slide · Tackle (tackler, assist) · Touchdown · Safety |
| Officials | Flag (foul, team) · Play over (whistle) |
| Kicks | Kick (kickoff, punt, FG, XP, onside) · Block · Fielded / muffed / fair catch · Touchback · Downed · FG / XP good or no good |

- Recorded **where the sim already decides them**, never inferred afterwards.
- **Look-ahead:** the clone carries the list, so Unreal sees "catch in 0.4 s" on AI-driven plays and can start the
  call on time. On the human's own plays the call follows the event (a few hundred ms late at worst).
- **Fast mode** (decision 25): keeps layer B for every game, no event list (nobody watches).
- A finished game keeps only layer B in its snap records.

## B. Play description (the snap record)

New `PlayRecord` fields (the sim knows them, drops them today):

| Field | Values |
|---|---|
| `route` | the target's `Route` (19), its depth from `route_depth` |
| `throw_type` | bullet · touch · lob |
| `throw_reason` | read · hot · pressure · clock · checkdown (in `PassReport` already) |
| `catch_y`, `catch_side` | yards from the nearer sideline at the catch (or landing); offense's left / right |
| `run_side`, `run_hole` | left / right; the run concept's hole |
| `moves` | up to 3 carrier moves, each won / lost |
| `first_down_at` | yards gained when he crossed the line to gain, -1 none |

Derived words (in layer C, placeholders):

| Word | Rule |
|---|---|
| Across the field | Sideline: within 7 yd of the sideline (outside the numbers). Numbers to hash: 7–23.6 yd. Middle: between the hashes. |
| Depth | behind the line · short 0–9 · intermediate 10–19 · deep 20+ air yards |
| Quick | short route and time to throw ≤ 2.3 s, or a hot throw |
| Big play | 20+ yards passing, 10+ rushing (#14 counts explosive runs the same way) |

## C. The booth

### C1. The pieces
```
 events + snap records + game state + people + season   (facts, read only)
            │
            ▼
   Angles: what's interesting right now, scored 1-10        (C3)
            │
            ▼
   Rule database: the most specific line that fits         (C2)
            │   (writes back what was said; follow-ups)
            ▼
   Scheduler: who speaks when, fits the gap, drops stale   (C4)
            │
            ▼
   Text track (log, ticker)  ──later──>  voice, crowd, camera
```
A **commentary library** (`commentary/` at the repo root: plain C++, no Unreal, reads the sim's public records and a
small "people and season" feed from management; compiled into the game module with one wrapper per file, like the
sim). The same library runs headless (`tune`) and in Unreal.

### C2. Choosing the line: a rule database
The proven shape (Valve's dialogue system, Madden's "hierarchy", OOTP's text engine, `commentary-systems-review.md`
§3):

- **The query** is every fact at once, flat: the **event** (e.g. `PassComplete`, `PreSnap`, `Touchdown`,
  `QuarterEnd`), the **speaker** (play-by-play or analyst), the play's facts (layer B), the situation (down,
  distance, spot, quarter, clock, score margin, timeouts, win probability and its swing), the players involved and
  their facts (name, position, rookie, years pro, college, hometown, former team, today's line, season line when it
  exists), the **angles** live right now (C3), the game's **magnitude** and **phase** (C5) and the **booth's memory**
  (what's been said).
- **A rule** is a list of conditions, each a range on one fact (`down == 3`, `air_yards >= 20`,
  `margin within -8..0`, `angle_revenge_game == 1`). All must hold.
- **Score = how many conditions; the highest-scoring rule that holds wins**, ties picked at random (least recently
  used first). Writers think "general line, plus exceptions": *complete* → *complete on third down* → *complete on
  third down, short of the sticks* → *... in the fourth quarter, down by 4*.
- **A response** holds 2–25 variants. Picking: a shuffle bag (every variant once before any repeats), plus optional
  flags: once per game, once per season, chance to speak (below 100 % = sometimes silent), a **named cooldown shared
  by a topic** (all "rookie" lines rest for 10 minutes once one plays, whatever the wording), at most N a game.
- **Write-back:** a line sets facts (`said_revenge_whitcomb = 1`, `said_drive_summary = this drive`), optionally
  expiring after N snaps or seconds. Later rules read them: a "but now" line can only follow its setup.
- **Follow-ups:** a response can hand a new event to the other speaker ("analyst, react"), looked up **only when the
  first line finishes**; if the world moved on (the snap came), it simply doesn't happen. That gives back-and-forth
  without an interruption system.
- **Tokens:** `{carrier}`, `{carrier.first}`, `{yards~}` (rounded per C6), `{spot}` ("the Founders' 35"),
  `{down_distance}`, `{route}`, `{zone}`, `{team}`, `{score}`, `{stat:carrier.rec_yds}` ... Each event allows only the
  tokens it can fill (a load-time check rejects a line that asks for a fact its rule doesn't guarantee).
- **Data, not code:** rules and lines in `data/commentary/*.json`, one file per area (passing, running, kicks,
  situation, storylines, segments). Speed is not a concern (thousands of rules, a few lookups a snap).

### C3. Angles: what's worth talking about
Following StatsMonkey (the system behind automated sports stories): the booth doesn't react to plays only; it keeps a
list of **angles**, facts that are interesting right now, each with a **priority 1–10** that rises and decays.
Rules read them like any other fact; the scheduler gives the analyst's slot to the best one.

Starter set (priorities are placeholders):

| Angle | Fires when | Priority |
|---|---|---|
| Lead change, tie, comeback | the lead changes; a team that was below 15 % win probability takes the lead | 8–10 |
| Game in the balance | 4th quarter, within 8 points; two-minute drive | 7–9 |
| Big swing | a play moves win probability by 15 %+ | 6–9 |
| Big day | a player crosses a threshold today (100 rushing / receiving yards, 300 passing, 3 sacks, 2 picks) | 5–7 |
| Pattern | a repeat today: 3rd catch against the same corner, 2nd sack off the same tackle, the same play called a 3rd time, 3 straight 3rd downs converted (the ex-EA rule: **colour comes from patterns, not single plays**) | 4–7 |
| Struggle | a QB's 3 straight incompletions, a back stuffed 4 times, 2 drops | 4–6 |
| Drive story | a long drive (10+ plays or 6+ minutes), three-and-out streak, a turnover's points | 4–6 |
| Coaching call | going for it on 4th down, a 2-point try, a timeout, a challenge (when built) — what was decided, never the hidden reason | 5–7 |
| Firsts | a rookie's first catch / sack / touchdown in the league; first start | 5–7 |
| Revenge game | a player facing a team he played for (transactions), within 3 seasons | 4–6 |
| Contract year | a starter in the last year of his deal (public) | 3–4 |
| Back from injury | first game back after 2+ weeks (as published) | 4–5 |
| Stakes | division game, playoff race, clinching scenarios, rivalry (from standings and schedule) | 3–6 |
| Reputation | a player whose visible play stands out from his position (#74 style stats over this season and his career: deep-shot rate, risky throws, scrambles, contested catches, broken tackles, stepping out vs seeking contact, big hits); worded as character, never as a number or a trait name: "never afraid to take a shot", "there aren't many backs who run like this" | 3–5 |
| Background | school, hometown, how he arrived (draft round, trade, free agent) | 1–3 (filler) |
| Season form | team record, streak, last meeting result; season stats once they exist | 2–5 |
| Milestones | career thresholds (needs career stats; **later**) | 6–8 |

- An angle **decays** once said (half its priority, then gone for the game unless it grows again: a big day that
  becomes a huge day returns).
- **Win probability** drives the big ones. It's #14's approved public number; until #14's model is built the booth
  uses a small stand-in table (score margin × time left × field position × possession), validated against AI-vs-AI
  games (does a team at 20 % win about 20 % of the time).

### C4. When to speak: the booth's rhythm per snap
A real broadcast's order (research §4), as slots. The scheduler fills them; a line that won't fit is dropped, never
played late.

| Slot | Who | Length (words) | Content |
|---|---|---|---|
| 1. **Set-up** (pre-snap) | play-by-play | 8–15 | down and distance, spot; formation or personnel only when notable (empty backfield, goal-line, two-minute) |
| 2. **Live call** (the play, ~4 s) | play-by-play | 3–20, in **beats** | telegraphic present tense, name first: "Dellane... looking right... fires, *caught*, Whitcomb, the 40, the 45..." Beats follow events (snap, throw, catch, each 5-yard line on a long run, tackle) |
| 3. **Result** | play-by-play | 5–15 | the gain, the tackler when notable, first down, next down and distance |
| 4. **Analyst** | analyst (optional) | 15–40 | the why (what the sim decided: the read, the disguise, the missed pickup), an angle, or nothing |
| 5. **Space** | nobody | — | the crowd; at least ~10 s of each gap unless the clock is running out |

- **Live-call beats** come from layer A. On AI-driven plays the look-ahead lets a beat start on the moment ("...and
  he's got a step..." before the catch). On the human's plays beats follow the event.
- **Big moments:** rising beats through a long run, one clear call naming the play and the player ("Touchdown,
  Whitcomb!"), then **3–6 s of crowd only**, then the score, then the analyst. The analyst never speaks during a live
  play or over a touchdown call.
- **The gap varies.** Between snaps the human may spend 3 s or 30 s calling a play. The scheduler knows the slot is
  open until the snap and fills by priority: result, then the analyst's best angle, then filler only if the wait goes
  long (radio-style: the longer the gap, the more background). At the snap, an unfinished analyst line stops **at
  the end of its sentence** (lines are written as short sentences for this), never mid-word.
- **Priority and expiry** (Watch Dogs: Legion style): every queued line has a priority and a longest wait; a stale
  line is dropped. A big event (a turnover) cuts any analyst line at the next sentence end.
- **Length estimate** per line: words ÷ 2.7 a second (placeholder), later the speech engine's measured length.

### C5. Tone: magnitude, phase and intensity
- **Magnitude** of the game (set at kickoff): preseason · regular · division · rivalry · playoff race late in the
  season · playoff · championship. It picks the opening segment, raises intensity, and unlocks stakes lines
  ("A win clinches the division"). (College Football picks its booth by magnitude; Rob's answer 8: one booth first.)
- **Phase** (NBA 2K's lesson): early game, loose threads (background, season form, matchups); **a close fourth
  quarter is about the outcome only** (no background, no season talk); a blowout gets lighter and more background,
  fewer intensity peaks.
- **Intensity 1–4** on every line (calm · lively · big · huge). The moment's excitement (from win-probability swing,
  play size, magnitude, late-and-close) picks the band; a rule can require a band. Later the voice reads intensity
  as speed and pitch; in text it shows only through word choice and punctuation.

### C6. How it's written
- **Play-by-play:** clipped present tense, name first, result-led: "Okafor, up the middle, three." Spots with the
  defending team's name: "at the Founders' 35", "midfield", "inside the 20", "first and goal from the 6", "fourth
  and inches" (never fractions).
- **Analyst:** full sentences with a cause: "They showed two deep and rotated to a single safety at the snap. He
  read it and went right at the corner."
- **Yardage is spotted, not measured** (Rob 2026-11-29): every gain is approximate, short ones too: "about a
  yard", "about seven", "nearly forty", "just over twenty". Near the line to gain the booth hedges like a broadcaster
  eyeballing the spot: "looks like about a yard, maybe two, he's definitely picked it up" / "that's going to be close,
  they'll measure". The hedge must bracket the true value, and any claim about the first down must be true.
  **Exact:** a field goal's distance; and the score, the clock, down and distance (situation, not yardage). Spelled out
  for speech ("third and four").
- **Left / right** from the offense's view (Rob's answer 1).
- **Names:** full name on first mention in a game, surname after; first name only in rare familiar lines. Before
  names exist (or in tuning games): positions ("the slot receiver").
- **Short sentences**, so any line can stop cleanly at a sentence end and the voice later gets natural pauses.
- **No real broadcasters' catchphrases or phrasing; no NFL names** (decision 18).

### C7. The rest of the broadcast
Each is an event with its own rules (one file per area):

| Segment | When | Content |
|---|---|---|
| Open | kickoff | teams, records, stakes, the two or three top angles of the game, the weather when the sim has it |
| Kicks | each kick | the kick, the return, the spot; field goals with exact distance |
| Penalties | each flag | what was called, on whom, the result ("Holding, number 72, ten yards, repeat second down"); the analyst explains when the foul changed a big play |
| Timeouts, two-minute warning | as they come | the situation, timeouts left, what each side needs |
| Injuries | a player down | only what's published; never a guess |
| Quarter breaks | end of 1st and 3rd | the score, the leading stat line, the best angle |
| Halftime | the half | the score, each team's key numbers, the half's story (the top two angles) |
| Close | final whistle | the result, the key moment (largest win-probability swing), the leaders, what it means (standings) |
| Around the league (later) | breaks | scores of the week's other games (they're played in fast mode) |

### C8. Memory
- **In the game:** everything said (line ids, topics, angles), every stat, every pattern.
- **Across the season:** a small per-save record in management of what the booth told you about each player and team
  this season ("said the revenge angle for Whitcomb in week 3"), so the same background isn't repeated every week;
  last meeting's result; the season's streaks. Once-per-season lines use it.
- **Across seasons:** career milestones and records need career stat totals and the record book (later; 00 §16).

### C9. How big the line bank needs to be
Recorded games need 10–125k lines because every name and number is recorded. Here names and numbers are tokens, so
the bank is mostly **situations × variety**. The research rule: spend variants where repetition is noticed — long
lines wear out fastest, short play-by-play is barely noticed.

| Kind | Variants each | Note |
|---|---|---|
| Routine results (run for a few, short completion, incomplete) | 15–25, short | heard dozens of times a game |
| Common moments (sack, third-down conversion, big play, touchdown, turnover) | 8–15 | plus specific variants by situation |
| Analyst reasons (the read, the blitz picked up or missed, the rub, the disguise) | 6–10 each | the sim's depth shows here |
| Angles and storylines | 3–6 each, topic cooldowns, once per game | longest lines, most rest |
| Segments (open, halftime, close) | built from 3–5 sentence parts, each with 4–8 variants | combined, so they rarely repeat whole |

**Target:** a first bank of ~1,200 lines; no set number for release (Rob 2026-11-29), it grows as reading games
shows gaps. Claude drafts, Rob cuts and edits. Lines are written to be read aloud.

### C10. Tools
- `tune --game 1 --log --booth` prints the game as a broadcast: each snap's log line, then the booth's lines with
  speaker, slot and timing.
- `--booth-why` adds, under each line, the rule that won, its score and the facts that matched (Valve's lesson: give
  writers debug tools).
- `--booth-stats N` plays N games and reports the checks below.
- Line files are JSON; a script exports them to a spreadsheet view (CSV) and back, if Rob prefers editing in Excel
  (Rob's answer 7).

## What you see (and hear, later)
1. **Headless:** `tune --booth` (above). This is how Rob reviews the writing.
2. **In game:** the ticker shows the booth's lines (a setting keeps the plain log).
3. **2D debug view:** event markers on the field and a scrolling event list (for tuning, not only commentary).
4. **Stage 7:** the same lines go to the voice, with crowd and cameras reacting to the same events. Not in this
   proposal.

## Interactions
- **#14 analytics:** layer B extends `PlayRecord`; the booth uses #14's public win probability (and its stand-in
  until built); the analytics screens can use the new route and catch-zone fields.
- **#74 style stats:** moves and bounced already feed them; layer B stores them per snap.
- **Management (sim bridge):** a small "people and season" feed for the booth: names, background, team history,
  contract year, honours, published injuries, standings, schedule, last meeting. Read only; nothing hidden (fog).
- **#10 news and power rankings, #16 history:** the booth reads them for stakes and form; career milestones wait for
  career stats.
- **Fast mode (#46):** layer B must match between fast and full mode (the fast-mode check gains the route and zone
  shares). No booth in fast mode, but AI-vs-AI games watched (`-FootballWatch`) get the full booth.
- **Rulebook:** no rule changes; `docs/rulebook.md` gets a short "What the sim records" note when built.

## Checks (tests and `--booth-stats`)
- **Order:** every completed pass has Snap → Throw → Catch → (Tackle | Out of bounds | Touchdown | Fumble), in tick
  order; every sack follows Pressure or Unblocked; a touchdown event iff the record says touchdown.
- **Agreement:** each event matches the record (the catch spot gives the record's air yards; the tackler is the
  record's).
- **Determinism:** same seed → same events, records and lines; the state hash is unchanged with the booth on or off.
- **Truth:** in 100 games, every number and name in every line is reconstructable from the facts: each approximate
  or hedged yardage brackets the true value, every first-down or score claim is true, field goals are exact
  (automatic).
- **Rules load cleanly:** every token a line uses is guaranteed by its rule's event; every response has its variant
  minimum.
- **Timing:** no play-by-play line more than 1 s after its event; the analyst never speaks during a live play or in
  the 3 s after a touchdown call; at least 10 s of space in most gaps (placeholders).
- **Variety** (placeholders): no identical line twice in a game for responses with 10+ variants; no topic twice
  inside its cooldown; across 10 straight games of one team, the most-heard non-routine line plays ≤ 3 times.
- **Talk share:** the analyst speaks on 25–40 % of snaps; the booth is silent through ~40–60 % of the time between
  snaps.

## Build notes
1. Sim: event list on `PassPlay` / `KickPlay` (and the clone), recorded at the existing decision points. Tests.
   (Small.)
2. Sim: the new `PlayRecord` fields. Tests; fast-mode check extended. (Small.)
3. `commentary/`: facts, rule database, angles, scheduler, text output; `tune --booth`. Tests. (Medium.)
4. Win probability stand-in (or #14's model if built by then). (Small.)
5. First line bank (~1,200 lines, Claude drafts, Rob edits). (Writing; the largest part.)
6. Management feed for names, background and season. (Small; needs the sim bridge.)
7. Unreal: the ticker shows the booth; the debug view shows events. (Small.)
8. Voice, crowd, cameras: stage 7, separate.

## Build status (2026-11-29)
- **Step one built** (commit 04ca425): play events (`events.h`) and the play's description on the snap record;
  rulebook 37.
- **Step two built (text booth):** `commentary/` (the rule database, the booth with its angles and broadcast order,
  the win-probability stand-in), 2,021 lines in 345 rules in `data/commentary/` (Claude-drafted, over the 1,200 first
  target; trim in the spreadsheet), `tune --booth N [--booth-why]`, `tools/commentary/lines_csv.py`, tests
  (`footballcall_tests`). A called game: `docs/sample-booth-game.txt`. Measured over 20 games: the analyst on 35% of
  snaps, no non-routine line heard more than 5 times; win probability calibrated over 200 games (each tenth within
  about 10 points).
- **Step three built (2026-11-29):** management's feed (`mgmt booth_feed.h`): real names, public background (rookie,
  years, draft round, college, hometown, Pro Bowls, contract year, a former team), career touchdowns from the box
  scores, reputation from #74 style stats (deep thrower, scrambler, ball hawk), season memory (`World::boothSaid`);
  storylines for a rookie's first touchdown, revenge games, contract years, reputation and introductions
  (`data/commentary/55-people.json`); `leaguesim --booth W` calls a league game after W weeks
  (`docs/sample-booth-league-game.txt`). The Unreal ticker shows the booth's lines (made-up names until the game is
  fed real rosters; `-FootballPlainTicker` keeps the old play-by-play); a kick's call waits until the kick is shown.
- **Ticker timing (2026-11-29):** the set-up line before the snap (`Booth::presnap`), then the call as the play ends,
  the result and the analyst after it, each at its moment (waits kept within 2 s: the game leaves seconds between
  snaps, not a broadcast's 35); anything still waiting goes up when the next snap is set.
- **Game day in 3D (2026-11-29, merge c4a0bce):** the managed match carries the booth's snapshot (real names,
  backgrounds, season memory), taken on management's worker; what it says goes back when the game is handed back.
- **Stories away from the field (C3, 2026-11-29):** management also hands the booth each team's season (record, streak,
  last game, division place, games back, the seed if the season ended today, last season, champions), the matchup
  (division, named rival, rivalry heat, the series over the last three seasons, the last meeting) and every player's
  season and last-season line from the box scores. The booth tells them in the dead time: the matchup (or both
  records) before kickoff, each quarterback's season before his first snap, a team's season, its last game and the
  last meeting at quiet drive starts, what a win would mean late in the fourth; a back's, receiver's or pass rusher's
  season the first time he touches the ball (`data/commentary/56-stories.json`; README "Stories").
- **The game's own numbers (2026-11-29, group 1 of docs/research/commentary-stories-research.md):** every game keeps
  each team's third downs, red-zone trips, giveaways and points off them, flags, yards, time of possession and the
  scoring run; notes at quiet drive starts, timeouts in the two-minute drill, the kicker's numbers before a field goal,
  the teams' numbers at the quarter breaks and halftime (`data/commentary/57-numbers.json`; README "The game's numbers").
- **Injuries and roster firsts (2026-11-30, group 2):** who's missing from this week's public injury report (a leader,
  a Pro Bowler or a regular starter; before kickoff, a second key one later), the backup quarterback's introduction,
  and on a player's first touch his debut, first start, first game for a new team (traded or signed), playing through
  a questionable or doubtful injury, a new extension, or a high draft pick (`data/commentary/58-roster.json`; README
  "Injuries and roster firsts").
- **The league around the game (2026-11-30, groups 3-5):** the league's ranks from the box scores and the power
  rankings, league leaders, milestones within reach and reached live (season marks; career touchdown marks for careers
  the league has seen whole); the race (a win that clinches the division or a playoff spot, a loss that ends a division
  hope; only what is certain), the final word on the record, the day's other scores at the breaks (the 3D game: the
  engine's scoreboard as the other games finish); the head coach, the stadium and the visitors' trip, a bye, the
  analyst's key to the game told before kickoff and checked at the half and after the third, ties across the field
  (hometown, former and college teammates) (`data/commentary/59-league.json`; README "The league around the game").
- **The line writer's facts and game logs (2026-11-30):** where a run crossed the line (side, gap, the scheme called,
  a cutback), an accepted flag's yards (half the distance too), the score before the snap in set-up lines, the drive
  so far on every snap, two seeded rolls a snap so a detail line takes a share without leaving silence
  (`data/commentary/22-details.json`); each player's game log from the season's box scores (a season high told before
  the next snap) and back from an injury (out on the public reports of the weeks before; roster angle 7). A roster
  first now goes before the analyst's line, and one the play left no time for comes back on his next touch.
- **More flavour (Rob 2026-11-30):** records say what they mean (`56-records.json`: the division race, the .500
  line, point margins, one-score games, last season, home and road, and the analyst's "so what"); vague set-ups
  ("both teams know what's at stake") replaced by concrete ones (third downs today, field-goal range, the score and
  the time); live calls describe how the runner or catcher went down before the yards (wrapped up, a crowd, a big
  hit, dragged down, driven back, falling forward).
- **Broadcast research (Rob 2026-12-01; `docs/research/broadcast-transcripts.md`):** five real broadcasts read: the
  analyst has 42-55% of the words, two to four sentences a turn. Built from it: the analyst's breakdowns
  (`42-breakdowns.json`: the coverage and the man who won or lost, by name and position; where a sack came from and
  what the offense must change; disguises, pump fakes, a loaded box, the run's blocking; cover three explained the
  first time) and today's numbers on the result line (`32-today.json`: catches, yards, carries, receivers hit, a
  passer's line, tackles, sacks). League sample game: the analyst's share of words 17% -> 21%, 13 -> 17 words a
  line. The research's other eight changes (callbacks, clock talk, pre-snap reads, the week's interviews, the
  referee's voice, in-game injuries, a sideline voice) are not built.
- **Broadcast wording and "more why" (Rob 2026-12-01):** surnames in the game action, full names when a player or the
  crew is introduced; yardage with its unit ("for about five yards", "picks up...") or by size ("a short gain", "deep
  down the left sideline for a huge gain"); touchdowns say who threw it and where; no "blanket coverage" line under a
  breakdown that says the man got beaten. A depth-chart slot whose listed men are all hurt now goes to the best
  healthy man at the position (management's `fill_sim_team`), so no nameless "the defender" plays. Every line says
  why: the analyst's first word needs a reason (a careless quarterback, opposite streaks, a mismatch, two top
  offenses or defenses, last season in week one) or isn't said; the record comes with its streak, the last game and
  the series (this season's meeting, last season's); the generic analyst lines name the man and the situation. The
  crew say who they are at the open; the analyst's takes are opinions or game plans; "their own twenty-four"; a flag
  before the snap is called as one, with where it looks to be (the sim doesn't record which player yet).
- **Not yet:** group 6 (in-game injuries #93, momentum #90, weather), award races (no MVP or player-of-the-year
  awards exist; Pro Bowl picks use a hidden placeholder score), a coach against his old team or another coach
  (coaches don't move between teams; no tenure kept), franchise records, the voice (stage 7).

## Rob's answers (2026-11-29)
1. **Left and right:** from the offense's view.
2. **The analyst explains the why** from what the sim decided (disguise, unblocked blitzer, missed pickup, rub).
   **Added:** the booth also gives players character ("he's special", "he takes chances") without naming a trait.
   Source (Rob's pick): **his reputation from visible play** (#74 style stats, season and career), never his hidden
   values, so it never gets ahead of your scouting (C3 Reputation angle).
3. **Yardage:** approximate for every gain, short ones included ("about a yard, maybe two, he's definitely picked it
   up"); **exact for field goals** (C6).
4. **Text first**, voice in stage 7.
5. **Fast mode** keeps the descriptions (layer B); no events, no booth.
6. **Line bank:** Claude drafts ~1,200 for the first version; no set number for release.
7. **Editing:** JSON for the game, with a converter to a spreadsheet (CSV) Rob edits in Excel and back.
8. **One booth** for every game first; crews later as data.
9. **Named commentators with two distinct styles** (names are data, renamable).
10. **Win probability:** a stand-in table now, swapped for #14's model when built.

---

## Appendix: a sample drive

From the sample AI game (`docs/sample-game-log.txt`, second quarter): Home leads 7–0 and gets the ball at its own 12.
Home is the **Boston Freedom**, Away the **Philadelphia Founders** (from `data/league/teams.json`). Players' names are
made up for the sample. Regular-season week 9, a division game. Booth: **Mara Quinn** (play-by-play) and **Dell
Harmon** (analyst).

Each line shows its slot and, in grey, why it was chosen (the winning rule's conditions, its score, any angle).

---

**After the Founders' punt** (downed), Home ball at their 12.

> **QUINN** *(set-up)*: Freedom take over at their own twelve. First and ten.
> `PreSnap · own territory inside 15 · score 2`

**Snap 1.** Inside zone right for 3 (Cover 3).

> **QUINN** *(live)*: Dellane hands to Okafor... right side... about three.
> `RunTackled · short gain · score 2`
> **QUINN** *(result)*: Second and seven.

*(The analyst is silent: nothing worth adding.)*

**Snap 2.** Dagger, complete to the outside receiver for 41 (Cover 3).

> **QUINN** *(set-up)*: Second and seven, the Freedom fifteen.
> **QUINN** *(live)*: Dellane, play-action... steps up... throws deep middle... *caught*, Whitcomb! The forty... the
> forty-five... into Founders territory, brought down at the forty-four!
> `PassComplete · deep (20+ air yd) · middle zone · big play · score 4 · intensity 3`
> **QUINN** *(result)*: About forty yards on that one.
> **HARMON** *(analyst)*: That's three deep, and they let Whitcomb run free into the hole behind the linebackers.
> The safety had the seam runner in his eyes and Dellane put it right over the top of the hook defender.
> `Analyst · PassComplete · concept Dagger · vs Cover 3 · dig behind LBs · score 4`
> **HARMON** *(follow-up)*: And you know he enjoyed that one. Four years in Philadelphia before he came to Boston.
> `Angle revenge_game (Whitcomb, priority 5) · once per game · topic cooldown "background"`

**Snap 3.** Smash, complete to the slot for 9 (Cover 3).

> **QUINN** *(set-up)*: First and ten at the Founders' forty-four.
> **QUINN** *(live)*: Quick throw... Ruiz, on the hitch, turns upfield... about nine.
> `PassComplete · route Hitch · quick · short · score 4`
> **QUINN** *(result)*: Second and one.

**Snap 4.** Smash, complete to the slot for 7 (fire zone).

> **QUINN** *(set-up)*: Second and one at the thirty-five.
> **QUINN** *(live)*: Pressure off the edge... Dellane gets it out, Ruiz again... first down, about seven.
> `PassComplete · pressured · fire zone (blitz) · gains first down · score 5`
> **HARMON** *(analyst)*: Fire zone, five coming, and he never panicked. Ruiz knew he was the hot read the moment that
> nickel came, and he sat down right in the vacated spot.
> `Analyst · PassComplete · throw_reason hot · blitz · score 5`

**Snap 5.** Mesh, complete to the X receiver for 27 to the 1 (Cover 0).

> **QUINN** *(set-up)*: First and ten, Founders twenty-eight. They're showing everybody up on the line.
> `PreSnap · box 7+ · mug look · score 3`
> **QUINN** *(live)*: Here comes the blitz... Dellane throws quickly... Kessler crossing, he's loose! The twenty, the
> ten, the five... knocked out at the one!
> `PassComplete · vs Cover 0 · YAC 15+ · big play · score 5 · intensity 3`
> **QUINN** *(result)*: Just over twenty-five. First and goal at the one.
> **HARMON** *(analyst)*: Cover zero, nobody deep. The two crossers rub, the man chasing Kessler gets caught in the
> traffic, and there's no one behind him to clean it up.
> `Analyst · PassComplete · vs Cover 0 · picks ≥ 1 (rub) · score 5`

**Snap 6.** Slant-flat, complete to the tight end for 1, touchdown (Cover 4).

> **QUINN** *(set-up)*: First and goal from the one.
> **QUINN** *(live)*: Dellane, quick look... Brandt on the slant... *touchdown!* Cole Brandt!
> `Touchdown · pass · goal to go · first mention (full name) · score 4 · intensity 3`
> *(crowd, four seconds)*
> **QUINN** *(result)*: Freedom fourteen, Founders nothing.
> **HARMON** *(analyst)*: Six plays, nearly ninety yards, and Dellane's perfect on the drive. Five for five.
> `Angle drive_story (long drive by yards) + pattern (QB 5/5 this drive) · score 6`
> **QUINN** *(follow-up)*: And that's Brandt's first touchdown as a pro.
> `Angle firsts (rookie, first TD) · once per season · priority 6`

---

Notes on the sample:
- **In the real game every fact comes from the record.** The sample log gives the plays, yards, coverages and
  spots; the finer detail here (play-action, the edge pressure, the rub, the hot throw, the catch zones) is made up to
  show the kinds of lines, but each maps to a field the sim records (`play_action`, `pressured`, `picks`,
  `throw_reason`, `catch_y`). The revenge angle would come from his team history; "first touchdown as a pro" from
  his career line (management).
- **Silences are deliberate:** no analyst after snaps 1 and 3; four seconds of crowd after the touchdown.
- **Things it does *not* say:** "Whitcomb is a 92-speed receiver" (a hidden rating), "the corner is having a bad day
  because he's lazy" (a hidden trait).
