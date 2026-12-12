# Overnight questions and judgment calls (2026-12-12)

Proposal session, working overnight on the management-game roadmap at Rob's request (relayed from the roadmap
session: "keep the roadmap work going overnight... hold questions for me until tomorrow"). Each entry: what came up,
what I chose, and why. Nothing here is a ruling; every choice can be reversed.

## Source of direction

- **Q0. The roadmap file wasn't reachable.** The roadmap session pointed at
  `football-research/management-game-roadmap.md` on `research/bible-proposals`; that path isn't on GitHub's copy of
  the branch or in any local ref. **Chose:** work from the roadmap session's note (its M0/M1/M2 lists and the eight
  decisions: Unreal front end ships, 32 teams, whole-World saves, Windows first, watch only, instant result + text
  play-by-play with the booth, publishable beta) plus my own roadmap (proposals/management-game-roadmap-proposal.md).
  **Why:** the note lists M0 and M1 item by item, enough to build from.

## M0 (merges into main, approved by Rob 2026-12-12)

- **Q1. Conflict calls in the merges** (all in the merge commits' messages): main's #184 one movement scale kept over
  the audit's league-mean scaling; the audit's penalty curve with #127's camp theme on top; draft.cpp's healthy_at and
  need_bonus both dropped (dead code / replaced by #109); the UI port's layout kept with the backlog's screens added;
  `FrontView::transactions` (the backlog's log lines) renamed `transactionLog`; `hand_over` takes both #126's line and
  the booth's said list.
- **Q2. Three tests changed to match code that is right:** the booth's lowercase-"they" check (an ellipsis isn't a
  sentence end); the hub leaderboard (WAR and surplus qualify kickers and punters on kicks); roster cover (bounded by
  the healthy corners on the squad). **Why:** each test assumed something the ruled code doesn't promise.
- **Q3. One booth data fix:** tally.catch no longer fires after a catch that lost yards. **Why:** the week-14 review
  test forbids "is up to" after a loss; this is the commentary session's file, a one-condition change.
- **Q4. Left failing for Rob (tuning):** "placeholder results ... follow strength" 0.594 vs > 0.6 (as on the backlog
  branch). **Why:** a tuning number; the tuning rule needs Rob's yes.
- **Q5. Code-read items, decided as:**
  - Fixed: plan_mode.cpp's 32-team pick slot (league size now); fa_late's untilWeek fallback (8, as the data);
    practice.json's learning comment (/21, as the code).
  - Not a bug: owner.cpp's homegrown_star counting internationals - owner.json's label says "homegrown international
    star" on purpose (the audit's F14 guessed it inverted).
  - Resolved already: 16 vs 17 games - classic rules 16, modern 17, and #132's schedule now takes 16-20.
  - **For Rob:** the two roster-minimum tables (charts.json staffMinimums: Edge 4, LB 5, no FB; policy.json
    minimumByGroup: Edge 3, LB 4, FB 1) serve different readers (the staff's chart vs the AI's roster); merging them
    picks design values. analytics_ingest.cpp:506's playoff `continue` does nothing: making it skip would drop playoff
    games from season player lines - a design call (do playoff stats count in season lines?). depth.cpp's up_by_21
    trigger is accepted but never fires: it needs an in-game switch in the sim (sim work, not M0).
- **Q6. Loose files in D:\football (229):** not committed. They belong to live sessions (stadium step 6, the booth,
  uniforms/helmets, ragdoll, 3D build) plus my own uncommitted tunable-index edit and the roadmap proposal. **Why:**
  the note says commit only what's clearly finished and not being worked on; none of it is clearly that.
- **Q8. M0 test results on merged main (a024c23):**
  - Tier 1: sim 377/377, commentary 64/64, mgmt 641/642 (Q4's 0.594).
  - Both windows build: proto.exe reaches week 1's game day; the Unreal FootballEditor builds, and the Unreal
    front end (`-FootballMode=front -FootballFrontAuto=14`, 8-team league) played three weeks (NY 0-3, "L 10-14 at
    PIT") into week 4 with standings, injuries and charts moving.
  - Sim slow set: 68/84 pass. 13 of the 16 failures fail the same way on main before the merges (dbb0c45). **New
    after the merges (3), each a statistical margin missed by a little:** #89 F play fake (99 fake 7.18 yd an attempt
    vs the 40's 6.90, needs a bigger gap); #112 hand-offs (a bust 0.620 vs sharp 0.623, needs higher); #34 a strong
    run game draws a safety (4.85 vs bound 4.75). **Chose:** leave them; most likely the audit fixes' sim changes
    (slot blockers reading quickness/trigger/reading, the penalty curve). Retuning is a tuning-rule proposal for Rob.
  - 20-season soak (default-32, proto_cli): 20 seasons, no crash, 0 broken games, peak 2.5 GB, 29-32 points a
    team-game. **26 calibration targets out of range** (tuning, not touched): #114 cut-down (QBs on the 53 3.7 vs
    2.4; picks cut 60 % vs 15-25; claims 182 vs 25-35; odd moves 261 vs 0-15), #115 sense (game days with a group
    under its minimum 60 % vs ~0; new head coaches former HCs 79 % vs a third, former OCs 5 %), league scoring 30 vs
    20-26, auto starter changes 26 vs 0-3, emergency owner meetings 19 vs 4-10, draft AI (first-round need 54 % vs
    75-90; mock exact 2 vs 8-14), scout hit-rate correlation -0.03 vs 0.2+, schedule rest spread 35 vs 0-14, lopsided
    trades 79 % vs under 20 %, a rebrand's hardcore satisfaction. Full list: the soak log in this session's report.
  - Mgmt slow set: the first run (16 slices) stalled; every slice ended inside the season-review test, which passes
    alone in 0.2 s. Rerun with 6 slices: 127 slow tests, 4 distinct failures. Two fixed in 63497ed: brand23's save
    (a dangling reference into a destroyed standings table in `save()`, also behind a packaged-game crash) and the
    booth save test (it now clears the game-day holds, as other save tests do). **Two left open:**
    - `front: ... game day and Sim the game`: after "Go to game day", `canPlay` is false. Most likely the game-day
      holds (depth chart holes, the 48) stand before the game and the test doesn't clear them. Q: is that right
      (Play the game hidden until the holds clear), and only the test is stale?
    - `free-agent bidding: ... a save keeps it`: the second offer is refused, "not enough cap room (your other open
      offers count against it)", with 80.9 M of room. Not looked into; it may be a real bug in the cap-room count.

## M1 (branch mgmt/m1, off main a024c23; not merged)

- **Q9. Saves: a whole-World snapshot, binary, with a schema check.** A generator (tools/gen_save_io.py) reads the
  mgmt headers and writes one read/write function per struct (549 structs, every data member in order); the build
  reruns it when Python is there. **Chose:** binary over JSON (a 32-team World is tens of MB; a JSON tree of it would
  take several hundred MB to build), and a schema hash that refuses a save from a build whose structs differ. **This
  goes against 09 7c ("saves never break; an old save migrates forward")**; the roadmap says saves from before 1.0
  need not load in 1.0. Q: keep the schema refusal until 1.0, then add versioned migration? Old replay saves (JSON)
  still load.
- **Q10. What a save leaves out:** the data loaded from data/ at start (roster policy, staff and depth data, schemes,
  contract figures, the market, draft data, fog, development, dates, tiebreakers, and the JSON blobs), the hooks, and
  the caches. A save starts the World's caches cold in the saved game too, so both go on the same. Placeholder results
  (changed by the committee) are saved.
- **Q10b. Saves, measured** (8-team league, October of season two): save 0.05 s, load 0.16 s, 25 MB. The saved and
  the loaded game stay identical field by field to the end of season two (a new [slow] test). Most of the size is
  the play records the analytics keep for two seasons; a 32-team save will be around 100 MB. Q: compress saves (no
  zlib in the build yet), or keep play records out of the save and accept analytics rebuilt from box scores?
- **Q10c. Autosave:** one slot, `Autosave.sav`, written at every stop Continue reaches and after game-day moves;
  your own saves are `<name>.sav`; older `.json` replay saves still list and load. Q: one slot or a rotation of 3?
- **Q10d. Standings, season stats and honours "kept in the World":** standings, results, history, awards and the
  hall are World fields; the season stats live in the sim engine (box scores, season totals) and are now saved with
  it. I did not move them into the World. Q: is "saved and drawn from the sim's real stats" enough, or should the
  engine's totals move into the World (a refactor of sim_bridge and every page that reads them)?
- **Q10e. Packaged front end** (m1 `build/package/Windows/Football.exe`, Win64 Development, 1.8 GB, ~10 min to
  package). Two fixes were needed, both also on main:
  - `Football.Build.cs` staged UIAssets onto itself, which fails every packaged build;
  - `save()` and the shell's standing line read a standings table that was already destroyed (a dangling
    reference). The test allocator hid it; the packaged game crashed on its first autosave.
  On the 32-team league it played to week 4 in 86 s and autosaved 55 MB in October of year one.
- **Q10e2. M1's "done when", on the packaged game** (32 teams, NY, staff deciding, `-FootballFrontAuto=600`): it
  played 12 seasons, every championship and draft, to December 2038 in 62 min with no crash. The year-12 autosave is
  302 MB. The packaged game loaded it, played the next game (NY 10-4) and quit in 19 s including launch; a headless
  load takes 1.15 s. **Save size grows about 25 MB a season.** Biggest fields at year 12: the event log 66 MB (never
  trimmed), analytics 48 MB, player ties 31 MB, people files 30 MB, deals 14 MB, scout reads 14 MB. Q: trim the
  event log and ties to the last N seasons (a design call: stories and soak checks read the log), compress saves, or
  both? Not changed.
- **Q10f. Pre-existing slow failure:** `front: the screens' views ... game day and Sim the game [slow]` fails
  `canPlay` after "Go to game day", on main as well as m1. Not fixed; it's the M2 game-day page's ground.
- **Q11. Found while building saves:** two different structs named `fmgmt::Reader` (reports.h and sim_team.h); a
  file including both doesn't compile. Left as is (the save code skips sim_team.h); worth renaming one.
- **Q12. "Seven truth leaks"** = the code read's list (docs/design/proposals/code-read-2026-12-10.md item 3), per the
  roadmap session; the audit's AI-side leaks (B8: trade roles, deadline targets, and the rest) wait for Rob.
- **Q13. Truth leaks closed in M1 (screens), each to an existing fogged read:**
  - Every list on every page (the shared player cell and player line) showed true overall and potential. **Chose:**
    one rule, `shown_overall` / `shown_potential` (knowledge.h): exact for your own club's players (as the person
    page already shows them), your club's belief for everyone else. Q: should your own players show the #25 season
    band (a range) instead of the exact number? The person page shows exact today; I kept the two the same.
  - Draft room Ovr/Pot columns and the Scouting overview's board order: your scouts' read.
  - Waiver flags: "over our weakest" now measured by your club's read of its own men, not their true overalls.
  - Other clubs' staff on the person page: ratings, coach traits and tendencies only for your own staff or a man
    you've dealt with (the same gate as his make-up); others show the verdict line (perceived fit, reputation).
  - The owner's area score (a 0-100 number) is off the owner tab (#24: words, never a number); label and trend stay.
  - The practice report's development outlook reads your club's potential read over his band's centre.
- **Q14. Leaks left for Rob (judgment calls):**
  - Owners and fans reacting to a true 85+ "star" (business.cpp, budget.cpp): never shown as a number, only felt
    through revenue and the owner's answers. Hidden mechanics or a public read (honours, the public floor)?
  - The booth's personality label (booth_feed.cpp) reads the true archetype after two years in the league. The public
    character floor (20 a pro, 35 a star) would mute it almost always under the 50 % gate; a "media years" floor is a
    design value.
  - Export files (players.json, staff.json, franchise.json's people table, comeBackTrue/takersTrue, the At-risk
    "injury prone" flag in franchise-health.json) are the dev viewer's; they stay, but a player-facing viewer must not
    read them. The packaged game ships none of them.
  - Development labels and the Hub's development tile use your own players' true potential gap, as the person page
    does for your own players (tied to the Q13 question).
  - The proto (tools/proto, the dev window) still reads truth in 34 places (the trade screen lists both rosters'
    true overalls); the shipped front end is Unreal, which draws the mgmt pages. Left as a dev tool.
- **Q7. ProtoUI check:** "Depth chart: 27 open starting spots" on Home at week 1 while the starters panel is full
  (8-team league, seed 7, NY). To look at in M1 (a page reading the user's own chart while the head coach's is used?).

## M2 (branch mgmt/m2, off main dc3f776; not merged)

- **Q15. The watched game is the sim's game, played whole, then shown.** `Front::watch_game` plays your game through
  the sim (full mode, the same game Sim the game would play) and hands the page a replay: every play's situation, a
  named play-by-play line and the score after it, the drives (start, plays, yards, time, result), and the booth fed
  every record as the 3D game feeds it. **Chose:** play first, then show, over running the sim live alongside the
  page. It's watch only, so nothing is lost, and the page can skip or change speed freely. Q: is a "leave the game"
  that keeps the result fine? (The game is already final when the page opens; leaving early just stops the show.)
- **Q16. The game-day page's pace:** 1x shows each play for 1.5 s per booth line (2.5-10 s); a game is about 15 min at
  1x, about 1 min at 16x. A play's result and the score land half way through its time, so the booth isn't
  spoiled. Speeds 1x/2x/4x/16x; Skip to the final. The play-by-play text is written from the play records with
  names (the sim's own log names receivers by slot letter). Q: the 1x pace, and should drive results show a
  scoring summary panel at the final?
- **Q17. The plan's pass rate now calls the offense** for every club (yours and the AI's): it replaces the
  play-caller's run/pass tendency for the game, converted on the sim's own scale (0.55 = neutral; ±0.08 of neutral
  pass share per 10 points). The plan already contains his lean, so the two aren't added. Measured over the same 16
  games: plan 0.70 → 67.0 % passes, 0.55 → 63.6 %, 0.40 → 59.8 %. **This changes AI clubs' play calling too**
  (their plans add scheme, tilt and noise to the coach's lean), so league pass rates may move; not soaked yet. The
  sim's ±8-point range on neutral downs is the rulebook's; a wider effect would be a sim rule change. Q: keep the
  plan as the caller's tendency, or add it on top of the coach's?
- **Q18. Featured players are not read by the sim yet.** The sim has no target or carry share: a QB's first read
  comes from the play's design and the coverage, and carries from the depth chart. Honoring "featured" means a new
  on-field rule in the sim's read engine (a lean toward the featured receiver as the first read, more touches for
  a featured back). A new on-field behavior belongs in a bible first (only bibles settle rules), so I left it. Q:
  write it up as a Passing Scheme Bible proposal?
- **Q19. Betting odds against real lines** (#126; a 32-team season, 256 games). No real line data can ship (FLA is
  commercial), so the test scores the book on published figures for real closing lines. **The book is honest:**
  bias −0.5 points, and in every band favourites win about as often as the line says (line 55 % → won 58 %, 65 →
  72, 74 → 70, 90 → 92). **The results are much wider than real games:** average miss 15.9 points (published
  10-11), sd 20.6 (13.86, Stern 1991), favourites win 73.9 % (about 66), totals sd 18.0. That is the sim's
  game-to-game spread (about 30 points a team, many mismatches: 72 of 256 games had a favourite at 80 %+), the same
  item as the soak's league scoring 30 vs 20-26. Not tuned (tuning rule). The test fails only on the book's honesty
  and warns on the spread. Q: a calibration proposal for the sim's scoring and competitive balance?

## Rob's answers (2026-12-12, relayed through the roadmap session)

- **OK as done:** Q0 (and from now on, keep shared work on the research branch or similar so sessions can pass files
  back and forth), Q1 (details asked for: given in chat), Q2, Q6, Q10e, Q11 (rename one of the two `Reader`s; not yet
  done), Q12, Q15.
- **Q3:** asked whether a catch that loses yards still counts. It does: the fix only stops the booth's catch-tally line.
- **Q4:** fine for now; noted (the placeholder-strength test stays failing at 0.594).
- **Q5:** the roster-minimum tables go to the Roster Building Bible for one definitive table; playoff and preseason
  stats are kept apart from the regular season (Stats bible). Both noted there.
- **Q7:** asked for details: answered in chat (your own chart's holes from players who left; Home's starters panel
  reads the roster, not the chart).
- **Q8:** fine for now; Play now asks when the depth chart has empty starting spots (mgmt/m2).
- **Q9:** refuse other builds' saves until 1.0; migration later. **Q10b / Q10e2:** a note in the Saves bible to
  investigate in detail. **Q10c:** three rotating autosaves (mgmt/m1). All three noted in the Saves bible.
- **Q10:** asked whether leaving start-up data, hooks and caches out of a save is OK. **Q10d:** asked what's best long
  term. Both answered in chat.
- **Q13:** yes, already defined (#25): your own players show their season bands (mgmt/m1).
- **Q14:** fans' and owners' reactions read a fogged star (mgmt/m1); the booth can read anything if it says it in
  general terms.
- **Q16:** asked the default quarter length (15 minutes); wants a scoring summary at the final (mgmt/m2).
- **Q17:** the plan and the play-caller's lean in combination, so he can fight it or add to it (mgmt/m2).
- **Q18:** asked what a featured player is: answered in chat.
- **Q19:** not yet.
