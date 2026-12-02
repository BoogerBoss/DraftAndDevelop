# Group 8 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group8-staff-career-brief.md`. Choices: `group8-inferences.md`.
Branch `mgmt/group8` (from main 9c6f05a)._

| Step | State |
|---|---|
| M0 one person, one record | Built at the start of M2: a retiring player can become a coach with the same id |
| M1 #95 coach tendencies | Built; tests green; full check 0 FAIL (20-season soak and 10-season league) |
| M2 #13 staff loop | Built; tests green; full check 0 FAIL (20-season soak and 10-season league) |
| M3 #16 your career | Built; tests green; full check 0 FAIL (20-season soak and 10-season league); three seat rows on watch |
| M4 #71 person page data | Built; tests green; full check 0 FAIL (20-season soak and 10-season league); league plays out identically to M3 |
| M5 #14 Part B analytics | Built; tests green; full check 0 FAIL (20-season soak, 10-season league, 8-season analytics soak); league plays out identically to M4; band table waits for Rob |

## M1: #95 coach tendencies

**What changed for you**
- Every coach has six tendencies, 1–20, each with a word:
  - Aggression and Patience: the same tendencies players have;
  - Run or pass, Tempo, Trick plays, Coaching style: coach-only.
  - In the league viewer's Coaches tab, hover a word for the ends his job shows.
- **Taskmaster, Player's coach, Aggressive and Conservative are gone** as traits. The tendencies do their work, on a
  sliding scale instead of on/off:
  - the head coach's **coaching style** sets practice fatigue (×0.92 to ×1.12), a strict room, the growth and morale
    leans, coach fit with each player, and whether a team meeting demands or rallies;
  - the defence's play-caller's **aggression** sets the blitz lean; the offence's play-caller's **run or pass** sets
    the pass lean; each coordinator's **aggression** sets his unit's game-plan dial when you delegate it;
  - the head coach's **patience** sets how long a starter keeps his job and how slowly a rookie gets one;
  - the head coach's **aggression** now reaches the sim (4th downs, 2-point tries). Before, every team played at the
    sim's default.
- **A GM's Aggression** is his philosophy's aggressive scale, shown with the tendency's words. Nothing it does changed.
- **Players carry the four coach-only tendencies asleep:** hidden, read by nothing, drifting each season toward
  their coaches. Players also drift toward their coaches' Aggression and Patience. They wake up when a player
  becomes a coach (M2).
- Most coaches still have a special trait (QB whisperer, Teacher, ...). Each remaining trait is as common as before,
  so some coaches now have none.

**Checks**
- **Tests:** all 424 management tests pass. #62's probe 4 is the known expected failure. New:
  `test_coach_tendencies95.cpp` (10 cases), and the coaching adapter test covers the head coach's aggression.
- **One fix on the way:** the four new tendencies first shifted the player generator's random stream, so every
  generated player changed and four seed-sensitive tests failed. The generator now skips them, and the same seed
  makes the same players as before. Those tests pass unchanged.
- **#95's soak checks** (4-season soak, 32 teams):
  - coaches at each end of each tendency: 13–20 % (target about 1 in 6);
  - players' mean aggression, last season minus first: −0.27 (target ±0.5);
  - practice fatigue from coaching, league mean: 1.01, the old traits' 1.01 measured on main.
- **4th-down go rate** (through the sim, every pairing of two 8-team leagues, seeded head coaches against all at
  10, the old default): −4 % and −1 %, inside the 5 % target. The pass share didn't move.
- **The rest of the short soak:** no new FAIL. Against main's short soak on the same seed, 7 rows moved from watch to
  ok and 8 from ok to watch, none on what #95 touches directly: the usual short-soak noise. The full check (20
  seasons, 10-season league) is the judge.
- **The full check:** 424 tests pass (the one failed assertion is #62's probe 4). The 20-season soak: 20 league years day
  by day, 0 days with a violation, 331 sanity checks, 0 FAIL. The 10-season league: the same, 0 FAIL. #95's rows:
  - coaches at each end: 12–17 % on every end, all ok, in both runs;
  - practice fatigue from coaching: 1.01 and 1.00, ok;
  - players' mean aggression, last season minus first: −0.33 over 10 seasons (ok), −0.53 over 20 (**watch**, just past
    ±0.5; −0.27 over 4). A slow slide of about 0.03 a season, **and it was already there:** main before M1 (943db32,
    with only this row added), the same seed and 20 seasons, slides −0.55. #95's pull toward coaches adds nothing to it.
    The slide comes from the players' own drift (#74), not from group 8.
  - Watch rows overall: 71 (20 seasons) and 72 (10 seasons), against 68 in the committed reports and 70 in main's own 20-season soak (with the aggression row).

**For the 3d session (Part S):** the coaching record already carries the head coach's patience, the offence's
caller's run or pass and tempo, the defence's caller's run or pass and trick plays. Management's game plan already
leans the pass rate ±3 points on the play-caller's run or pass (the size the old trait had). If Part S also shifts the
sim's run share from the same value, the two stack. One of them should own it: Rob's call.

**Not built (noted in the data):** "results" drift (a gamble that cost or won a game) needs a per-game 4th-down
record in management. There are no stored saves to migrate.

## M2: #13 staff loop (with M0's one person)

**What changed for you**
- **Some retired players become coaches.** Odds start at 4 % and rise with leadership, mental ratings, a long career
  and competitiveness. They keep their id, name, personality and tendencies (the four asleep wake up), start in the
  pool, and their career history shows their playing years. Most players still just retire.
- **Every coach and executive has a career:** age, reputation (a word), salary, contract end, past jobs. The league
  viewer's Coaches tab shows Age, Reputation, Pay, Through, Morale (hover for why) and Career.
- **Group sliders:** nine teaching groups (QBs, receivers, line, ...). A coach teaches a group as before at 15 or more,
  less below it. They grow by coaching that group.
- **The carousel:** no seat is ever empty. Black Monday, AI clubs fire by results, decide expiring deals, and the
  pool gets its yearly inflow (retired players, college coaches, young entrants). Then offers until camp. A new head
  coach brings his own coordinators. Clubs earn two 3rd-round picks when a man they developed leaves to be a head
  coach or GM. The AI never fires your staff.
- **Staff morale:** dated and standing reasons (results, pay, control, the hot seat, his scheme, workload, a hostile
  colleague). It scales every duty rating ×0.88 to ×1.03, so it reaches game day. Staff approval is half ties with
  you, half morale.
- **Requests and promises:** staff ask for raises or releases. Yours wait 14 days (7 in season). Coach promises are
  judged a season later. Clinics can be booked from the day after the draft until camp.
- **Player and coach ties:** played for him, developed him, fairness, a liked coach fired, scheme fit. They feed morale
  and re-signing interest.
- One quality-control coach per side added on every club (the first rung).

**Checks**
- **Tests:** 435 management tests; all pass except #62's probe 4 (the known expected failure). New:
  `test_staff_loop13.cpp` (10 cases). The duties test now includes the morale step.
- **Fixes on the way:**
  - a leaving coach's refill could chain through other clubs and crash, so refills now come from the pool only;
  - in January the carousel read last summer's camp date and filled every opening at once;
  - a refill could take the wrong leaving man's seat (up to 34 seats briefly short);
  - the pool and QC coaches had no tendencies.
- **The full check:** both runs have 0 days with a violation and 360 sanity checks, 0 FAIL.

  | Row | 20 seasons | 10 seasons | Target |
  |---|---|---|---|
  | Head coach changes a year | 7.45 | 7.5 | 4–8 |
  | Coordinator changes a year | 33.7 (watch) | 33.4 (watch) | 15–30 |
  | Mean head coach age | 52.2 | 51.2 | 50–56 |
  | First-time head coaches' age | 48.0 (watch, by 0.03) | 46.2 | 42–48 |
  | Head coaches who played (%) | 31 | 50 (watch) | 20–40 |
  | Role fit drift a season (HC, OC, DC, position) | +0.02 to +0.04 | +0.06 to +0.10 (watch) | ±0.05 |
  | Pool top-ups a year | 10.4 (watch, by 0.4) | 7.7 | 0–10 |
  | Inflow (retired, college, young) | 17 / 29 / 28 | 16 / 28 / 29 | 10–20 / 25–35 / 25–35 |
  | Salary vs typical (12 roles) | 0.82–1.00 | | 0.8–1.2 |
  | Clubs over budget / seats short | 0 / 0 | 0 / 0 | 0 / 0 |
  | Staff-hire picks a year | 1.1 (watch) | 1.0 (watch) | 2–8 |
  | Pool size | 152 | 166 | 60–250 |

  - **Fit drift** is high early: clubs pick the best of the starting pool. It settles over 20 seasons.
  - **Staff-hire picks** are rare because three seasons on a club, then a head coach or GM job, is rare. The target
    may be high.
  - Watch rows overall: 74 (20 seasons) and 70 (10 seasons), against M1's 71 and 72.

**Not built:** coach trades and asking for compensation, the tax adjustment (clubs have no tax data), location as a
morale reason (no market or climate data), the other new roles (8 position coaches, AGM, analytics: a balance change).
The Part S pass-lean stacking question from M1 is still open.

## M3: #16 your career

**What changed for you**
- **The seat.** Each club has one head of football: you on yours (President of Football Operations, with your GM as
  your number two), the AI GM elsewhere. When an owner fires, he fires the seat holder, so on your club he fires you.
- **Warnings first.** No one is fired without a warning in the current bad spell. A review that would fire with no
  warning gives a final warning instead: win 6 of the first 10 next season or you're out at game 10.
- **The owner's review** runs per club the day after its last game. It also decides the seat's contract: High or better
  with two years or fewer left earns 2-3 more years; at expiry Neutral gets one, Low or worse is not renewed.
- **Your pay** is the GM price at your reputation and comes out of the club's staff budget. You can take an offer up to
  10 % under your price, never over.
- **The GM search:** an interim runs the club; the search opens when the club's season is over. The owner ranks
  everyone (you by the same formula), interviews his top 3, sees 2 again, offers on day 7 with 3 days to reply. The
  day before the combine any search still open hires at once.
- **Out of work:** at least one interview every hiring cycle, and by your second cycle a direct offer from the least
  attractive open job. Sit a cycle out or retire if you like. An owner never re-hires a man he fired within the year.
- **While employed:** another club can ask your owner to talk to you. Listening costs standing; declining publicly
  earns a little. Your interview answers carry weight (Rebuild or Win now becomes your first goal; "keep him", "hire
  my own" and "your say on big moves" become conditions).
- **Also built:** a resume and reputation for every GM and for you, owners who remember, Executive of the Year,
  mentors and front-office trees, coaches with a Good tie bringing rival offers to you first (counter or let go),
  and inherited promises costing half in your first season.

**Checks**
- **Tests:** 444 management tests; all pass except #62's probe 4 (the known expected failure). New:
  `test_seat16.cpp` (10 cases).
- **Fixes on the way:**
  - a crash when one club hired another's GM (a search record moved in memory while in use);
  - a fired man could be re-hired by the owner who had just fired him;
  - an endless loop: a search forced to hire before the combine could take another club's GM, whose club then had
    to hire at once too, and so on (the soak ran almost four hours before I stopped it). The deadline hire now takes
    only the interim, men out of work and promotions;
  - GM poaching: owners let their GM talk to other clubs 45 % of the time, so searches kept hiring each other's GMs
    (24 seats a year, tenure 2 seasons). Now an AI GM is released only when his owner is Low or worse or his deal is
    in its last year, never in his first two seasons, and taking another club's GM costs 3 points in the ranking;
  - directors almost never qualified for a GM job (1-3 of 32 met the carousel's bar). GM searches now take any
    director with GM fit 9.5 or more (about half of them).
- **The full check:** both runs have 0 days with a violation and 372 sanity checks, 0 FAIL.

  | Row | 20 seasons | 10 seasons | Target |
  |---|---|---|---|
  | GMs fired a year | 3.8 | 4.8 | 2-7 |
  | Seats opened a year | 8.65 | 8.0 | 3-9 |
  | Warnings before every firing | 100 % | 100 % | 100 % |
  | Final warnings a year | 1.9 | 2.3 | 0-6 |
  | New GMs who held a GM job before | 56 % (watch) | 60 % (watch) | 20-45 % |
  | New GMs promoted from assistant GM or director | 30 % (watch) | 26 % (watch) | 40-70 % |
  | Mean GM tenure (seasons) | 3.4 (watch) | 3.6 (watch) | 4.5-8 |
  | Fired GMs rehired within two cycles | 31 % | 21 % (watch) | 25-50 % |
  | Interim past the combine | 0 | 0 | 0 |
  | Your stand-in: interviewed the cycle he was fired / hired within two cycles | 100 % / 100 % | 100 % / 100 % | 95 %+ / 100 % |
  | A moved GM's club runs his philosophy | 100 % | 100 % | 100 % |
  | Executive of the Year named | 1 a season | 1 a season | 1 |
  | Staff-hire picks a year | 3.55 (was 1.1) | 3.5 (was 1.0) | 2-8 |

  - **The three watch rows** are one balance: owners favour men who've done the job. Raising that credit from 0.6 to
    1.5 brought rehires into range but pushed retreads over. Somewhere near 1.0 should land both; each try costs a
    2.5-hour full check.
  - **GM style shows less:** "cap share where the GM's slider is high, over low" fell from 1.53 to 0.97 (watch). Likely
    shorter GM tenures blur a slider that takes years to show; not proven.
  - Watch rows overall: 82 (20 seasons, 3 of them the new seat rows) and 73 (10 seasons), against M2's 74 and 70.

**Not built:** the head coaches' game-day decision record on the resume (waits on #14 Part B), the small morale lift
with the players when a loyal coach stays (he gets +5 on his tie with you instead), greying the club screens while
you're out of work and Fast-forward to the next cycle (Part U, the UI session), the trade- and draft-behaviour
correlation for a moved GM (no per-GM season tallies yet), #15's grace period. The Part S pass-lean stacking question
from M1 is still open.

## M4: #71 the person page's data

**What changed for you**
- **Everyone has a page:** players (yours, other clubs', free agents, draft prospects), coaches, scouts and other
  staff, GMs, you, agents, owners, and anyone retired. The UI asks for a page by id and draws what comes back.
- **One shape:** a header (name, club, job, personality word, your tie, grade line, contract line, flags, actions),
  the four shared tabs (Profile, Personality and relationships, Career and history, Reports), then the tabs of each
  job the person holds now. Past jobs fold into Career and history.
- **Two jobs at once:** a head coach who calls his own plays, or a director running the club as interim GM, shows
  both jobs' tabs.
- **The quick card** (the (i) after any name): the header line, up to six job lines, flags, "open".
- **The fog:** your own players and staff show numbers; others show words or letter ranges ("A- to A") from your
  scouts' knowledge. Other clubs' staff show a quality word and no pay. Morale shows only for your own people.
  Another club's player shows only his ties with your people. Only your own owner shows his standing and goals.
- **Retired people keep their page.** Retirement used to delete them; an archive now keeps name, last club, role,
  age, personality and career timeline. A retired player who becomes a coach keeps one page with both careers.

**Checks**
- **Tests:** 450 management tests; all pass except #62's probe 4 (the known expected failure). New:
  `test_person_page71.cpp` (6 cases: one page for everyone, the fog, your tie, two jobs, a card for every person,
  retired pages).
- **Fixes on the way:** a former player's role reads "Player (GROUP)"; the owner test read a temporary (fixed).
- **The full check:** both runs 0 days with a violation, 375 sanity checks, 0 FAIL. The three new rows (cards that
  build for every person, full pages for an even sample, retired players who keep a page) are 100 % in both.
  Every other row is identical to M3 to the last digit: the page only reads, so the league plays out the same.
  Watch rows 82 and 73, unchanged. The 4-season export (`franchise-people.json`) is 1.3 MB: 6,597 cards.

**Not built:** the two-word personality pair ("Very patient · Driven"; the nine traits have no end-words yet, so the
line is the archetype word), owner names (pages say "Owner of NY"), stat percentiles (#14 D2b), interview reports, a
coach's growth by season, a medical caseload, the media coverage tab (#55). Each is listed in the page's `notBuilt`.
Drawing the page is Part U.

## M5: #14 Part B, the analytics

**What changed for you**
- **Every game is measured.** Each play the sim plays is turned into counts for every player and club: about 70
  metrics (time to throw, completion % over expected, pass-block and pass-rush win rates, yards after contact,
  separation, EPA a play, the decision review and more). Each metric has a percentile within its position group.
- **The models** (expected points, win probability, expected completion, rush and YAC, field goals, 4th downs,
  tries) are fitted from the sim's own games (801 games, 134,000 plays). A 1st and 10 at your 25 is worth 1.0
  point, at their 20 4.7; 37 points of margin is a win; two-point tries succeed 61 %. Refit them with
  `anfit --fit 3` whenever the sim is retuned.
- **WAR** for every player, kickers and punters included. Team WAR tracks wins (correlation 0.90); the best
  quarterback in the last soak season was worth 3.2 wins.
- **A director of analytics** at every club, a new staff job. A better one writes more tidbits for your opponent and
  practice reports (about 3 a report from a weak one, 4 from a good one), sorts by what matters, and misreads luck
  as skill half as often (32 % against 16 %).
- **Game-day advice** on 4th downs, tries and late timeouts, with each option's win probability, and a season
  decision review of your head coach's calls (coaches agree with the model on 72 % of 4th downs).
- **AI clubs value players with it.** An analytics-minded GM leans on the Skill metrics and WAR and sees through a
  lucky season; an old-school GM leans on the box score and overpays it.
- **The analytics writer** posts 2 public numbers a week and a hot-take host 1 box-score boast.
- The person page's stats tab gains the analytics card and its reports tab the tidbits.

**Checks**
- **Tests:** 458 management tests; all pass except #62's probe 4 (the known expected failure). New:
  `test_analytics14.cpp` (8 cases: the counts add up to the box score, the models, the metrics and percentiles,
  WAR, the director's tidbits, advice, valuation, determinism and the page).
- **The full check:** the 20-season soak and the 10-season league are 0 FAIL, 0 days with a violation, and identical
  to M4 line for line (the league soak plays placeholder scores, so analytics only reads; the director has his own
  random stream). Watch rows unchanged.
- **The analytics soak** (`tools/analytics`, `anfit --soak 8`, 32 clubs, 2,136 sim games): 0 FAIL.
  `docs/reports/analytics/analytics-soak.md`.
- **Fixes on the way:** the soak counted the writer's posts from the news feed, which the game trims to 400 items,
  so it read 0.46 a week (a harness bug; the soak now keeps the whole feed: 2.00). anfit now creates its output
  folder.

**For Rob to decide (B4: the bands are placeholders until you've seen the table)**
- `docs/reports/analytics/analytics-stability.md` gives each metric's split-half and year-to-year correlation, the band
  they point to (Skill / Production / Luck) and the sample it needs. 37 of 71 (after the merge's refit; 34 before) differ from the catalogue's placeholder
  band, mostly Production metrics that measure as Skill in the sim (sack rate, EPA a dropback, missed-tackle rate).
- **WAR's range:** one season's WAR measures good to +-0.19 wins; the shipped range is +-0.60.
- **Heavy boxes:** the sim's box count runs low (the busiest club averages 5.6), so 8+ never happens and "yards a
  carry against heavy boxes" never qualifies. A heavy box from 7 would make it read.

**Not built:** challenges (no sim logic), line-combination splits, fumble recovery %, the time-near-half's-end EP
adjustment, a point spread in WP, weather in field goals, the hub screens (Part C).

**After the merge with main:** three conflicts (the build lists, both sides kept; a trade now passes the game
session's gate first, then the owner's say on a first-round pick, so the owner is asked once). The models were refitted on
main's sim (EP 0.91 at your 25, 4.61 at their 20; 35.2 points a win; extra point 97.0 %, two 59.5 %), with expected
points now held to never fall toward the goal line. Checks after the merge: 480 management tests green except #62
probe 4; the 20-season soak and 10-season league 0 FAIL (watch rows 79 and 80, main's changes included); the
analytics soak 0 FAIL on the refitted models (`docs/reports/analytics`). The sim's own tests: 354 of 355; the one
failure (`test_events`: a play's first-down event without the report's first down) is main's sim at 8bd4f22,
untouched here.

**Second merge with main (fcffe8e: the new tackling, commentary groups 2-5):** no conflicts. Models refitted on sim
c253db3 (EP 0.96 / 4.68, 35.3 points a win, extra point 97.1 %, two 63.0 %). Checks: 482 management tests green
except #62 probe 4; the sim's 361 tests all pass (main fixed the first-down event); the 20-season soak and 10-season
league 0 FAIL, 0 days with a violation (watch rows 79 and 80, unchanged by the second merge); the analytics soak 0 FAIL.
40 of 71 metrics now measure in a different band from the catalogue's placeholder (the table in
`docs/reports/analytics/analytics-stability.md`). `GameSession::advice` gives the live game your director's advice (a new test). Saves replay commands, so
the analytics rebuild on load.
