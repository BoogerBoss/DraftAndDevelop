# Group 7, the locker room: inferences

_Queue item 23 (`docs/design/proposals/group7-locker-room-overview.md` and its seven proposals). Each entry is a
choice the design left open: the question, what I chose, why, and the design reference. Every number is a placeholder
in `data/locker/*.json`._

**Branch:** `mgmt/group7` starts from `mgmt/people-and-grades` (after #62 and the London fix), not from `main`. The
brief says "from main after the management merge", but main doesn't have items 15–22 yet. Rob asked to merge main
only when he says, so I branched from the work it builds on.

## G1 #5 Relationships and memory

- **One store** (`World::ties`, "from|to"): #42's agent ↔ GM pairs are entries in it, so `agentRelations` is gone
  (P19). A tie is #42's running score (agent events) plus #5's dated reasons, each with its fade.
  - Reasons with a year-by-year schedule follow it.
  - Others fade linearly over their seasons.
  - Formation reasons (same college, countrymen, a season in a group) have neither. They fade only while the two are
    apart, at the season review (`apartFade`).
  - Nothing is permanent; the heaviest last 6 years. (05 A2, A3)
- **Who "you" is:** for your team, "you"; for an AI team, its GM's staff id (`decision_maker`). So a player who
  moves to an AI team remembers the GM who cut him, and remembers you at full weight wherever you go (brief G1).
  Reasons also land on his tie with the team ("team:XXX").
- **Notable ties only:** each player keeps his 4 strongest good and 3 strongest bad player ties, at 15 or more either
  way. Weaker ones are trimmed at the season review, which keeps the store small over 20 seasons. (05 A3: "a few
  notable ties", sizes mine)
- **How ties form:**
  - same college within 3 years of age +30, both ways;
  - countrymen +25, only when their country is under 10 % of the roster (as #28's social groups read country);
  - +6 for a season in the same social group;
  - +8 for a season as a QB–WR duo or on an unchanged line;
  - a title together, on a 20 → 5 schedule;
  - −3 a month for the player losing out in a close job battle (more with ego);
  - −2 a month in one group with a 8+ gap in work ethic or professionalism.
  Seeded when two players first share a roster.
- **Cut while hurt** reads the doctor's shown games out at the cut: serious from 6 games or on IR (−40 on the
  6-year schedule), moderate from 2 (−15 → −3). Under 2 games it's an ordinary cut.
  - **The settlement:** the player's agent accepts with odds (base 0.75, plus his tie with you, minus financial
    ambition). It halves the reason, and blocks re-signing for the settled weeks + 6.
  - AI GMs settle at odds from their ruthlessness. (05 A4)
- **Agents count their clients' ties with you at a quarter weight** (`clientWeight` 0.25), so a cut-while-hurt costs
  you with every client of that agent. A player's ask is multiplied by his ties with the team and with you: Close
  discounts, Hostile adds. (05 A4, A6)
- **Free agency:** each friend on a roster raises his interest there. A Hostile teammate there lowers it sharply
  (about ×0.45) but never to zero: odds, not a wall. The negotiation "friends" preference now reads real ties.
  (05 A6)
- **Practice fights** on contact days (shells and full pads), camp ×1.5:
  - the odds per pair a day rise with the tie (Wary ×2, Hostile ×4), low professionalism, high ego, unhappiness and
    the day's intensity;
  - a head coach's Influence lowers them, and a Team leader in the group keeps the peace;
  - after a fight, the pair's odds are cut for a cool-off;
  - a fight clears the air (35 %, the tie +20), deepens it (50 %, −20) or escalates (15 %: a $25k fine);
  - some fights leak to the media.
  Odds and cool-offs only, no caps (brief: "odds, not caps"). (05 A5)
- **Morale reasons ties carry**, as standing reasons refreshed weekly: friends on the team (+), a Hostile teammate in
  the room (−1; −2 in his own social group), being on the wrong side of a Team leader (−2), and losing a friend (−2, one-off). (05 A6)
- **Social groups:** friends lean together (+2 similarity) and Hostile pairs apart (−6). The existing spread rule
  needs no change. (05 A6)
- **Fog:** for a tie between two of your players, the word shown is your staff's read. It is as good as their morale
  read (head coach's Influence); a weak staff shows Neutral for ties they can't see. (05 A7)
- **Nemesis patent (05 A8):** no generated rivals, no standing from ties, no avatar encounters.

## G2 #87 Chemistry, buy-in, voices and the Room

Settings in `data/locker/room.json` (`standing`, `tiers`, `pairs`, `bonding`, `buyIn`, `sides`, `room`); code in
`room.h` / `room.cpp`.
- **Pairs store only starts together.** Practice time comes from when both players joined (`LockerRoom::since`,
  refreshed weekly), so the store holds only pairs who started together: about 120 a team a season, not thousands.
  - A pair's time = practice (0.2 a season; a camp together counts 0.15 of it at once) + starts together (1/17 each).
  - The curve gives camp only 12 %, half a season 40 %, a season as starters 70 %, two 85 %, three 95 %, four 100 %.
    Backups grow about 15 % a season, 45–55 % after three.
  - Former teammates who reunite keep half their starts; the practice part restarts. (A1)
- **Seeding without depth charts:** at league creation the charts don't exist yet. The seed takes the best players
  at each group by the usual starter counts and gives them 70 % of their shared seasons as starts together.
- **Groups (A3)** read the base charts: line; backfield (QB, RB, centre); QB and receivers (pairs with the QB only);
  receivers; front; linebackers (with the two tackles in front); secondary; kicking; coverage and returns.
  - Pairs weigh by depth: starter 1, second 0.35, third 0.1, deeper 0.03.
  - Key connections (A2's list) count ×2.
  - A group is "New" when over half its starters joined in the last 120 days.
  - Words: Poor, Fair (0.3), Good (0.5), Very good (0.7), Excellent (0.85).
- **Coaching (A5):** the coordinator's Relationships ±15 % on his side's growth; the position coaches' best
  Relationships ±12.5 % (half of ±25 %, since one position coach covers several groups here). I didn't make
  Relationships a secondary rating for coordinators and position coaches in `staff.json`. It changes staff
  generation, so every seeded league would come out different (the same problem #89 hit). Hiring value can read it
  later.
- **On the field, until the sim reads the per-player hooks:** the placeholder result gets the points budget
  directly:
  - chemistry: offence and defence each −2 (share 0) to +1 (share 1), special teams −0.3 to +0.15;
  - buy-in: −3 at Wary-and-worse (−60 or lower) to +1 at Close (+60);
  - the Room's extremes: Toxic −3 and Electric +1 on top.
  This replaces the old chemistry number, the QB–WR duo and the O-line bonus (`chemistry_strength` now returns
  this). Morale's own `morale_strength` is unchanged (F1). The per-player hooks for the sim are in
  `sim-integration-notes.md` section 4.
- **Buy-in (B)** = the voice-weighted mean of (tie with the head coach + tie with you) / 2. `LockerRoom::buyIn` stays
  as 50 + that / 2, so business and approval read it unchanged. Its reasons on those ties:
  - results, a standing reason refreshed weekly: 30 at full weight from 6 games, half the raw record and half
    against the roster's projection at the first game; a strong head coach's Influence absorbs up to 30 % of bad
    results;
  - coach fit: ±25 × his coaching-style preference against the coach's traits. This moves out of morale's standing
    fit (F2);
  - a new head coach's honeymoon: from his head-coach fit, fading over half a season;
  - story cards: a team-wide reason on every tie with you (the card's old buy-in points × 2), fading over half a
    season.
  The leaders-take-sides rule reads buy-in / 5 against its ±4.
- **P41 (B):** coaching pull × (1 + buy-in / 150), between 0.4 and 1.4.
- **Freelancing** (% a play): 0 until his buy-in falls below −15, rising to about 3 % at −100; more with ego, less
  with coachability. Loafing stays with morale's levels (never at professionalism 14+). (B, F3)
- **Standing (C1):**
  - "All-league" needs awards, which don't exist yet; the stand-in is top 2 at his position league-wide. A star is
    top 5.
  - A "good starter" is in the upper half of starters at his position (×2 for positions with two or more starters a
    team).
  - Achievements: 8 for a title (from #5's title reasons), 5 for a current captaincy, up to 15.
  - Leadership multiplies from ×0.6 at 30 or less to ×1.4 at 95.
- **Tiers (C2):** Team leaders at 45+ standing (at most 3, never a rookie), Locker room voices 25+, Core players 12+,
  Low sway the rest.
  - Internal ids are `leader` / `voice` / `core` / `low`; the export shows the labels.
  - Morale spread (F4): the group seed's pull scales with his voice (a leader 4/4, a voice 2/4).
- **The Room (D):**
  - team morale = the voice-weighted mood mapped onto 0–100 (50 at mood +1, 5 a point);
  - Electric / Toxic need both team morale and buy-in past 80 / 20 for 6 weeks running, and leave only after 3 weeks
    with either back past 65 / 35;
  - otherwise Positive (mean 58+), Tense (42 or less), or Calm;
  - inside Toxic every bad morale reason counts ×2, inside Electric ×0.5;
  - the "spreads to every tier" part of Toxic isn't built separately; the ×2 covers it.
- **Team bonding** (F4, A5) is booked by AI teams whose sides' chemistry is under 0.45. It gives every pair 0.1
  seasons of extra camp time instead of +8 chemistry points. Its cost is unchanged.
- **F2's new morale reasons:**
  - **contract year** is built: −1, a standing reason sized by the money preference;
  - **direction mismatch** was built in #80;
  - **form** (career year or slump) and **recognition** (awards, all-league, snubs) need season grades and awards,
    which don't exist in management yet. They wait for those, with a hook noted here.
- **Trust spreading** from leaders' ties with you is G1's (`you_reason` spreads to friends and lower tiers).

## G3 #7 Promises with conditions

Settings in `data/contracts/negotiation.json` `promises`; code in `promises.h` / `promises.cpp`.
- **Start windows are read from the season line.** A start-like promise records the player's games active and
  started (and snaps) when its window opens: at the season's first game, or when he meets the condition. At the
  end it compares. Games he's hurt or suspended for aren't "active", so injuries and suspensions are excused
  without extra rules. With no available games at all, the promise is Void. (R4)
  - Rest after a clinch and the 4th quarter of a blowout aren't modelled yet: the placeholder games have no quarters
    or rest days.
  - "Telling him first" needs #88's talks and comes in G4.
- **Close enough (R9):**
  - shortfall = (85 % − his start rate) / 85 % (for a snap-share promise, against the share promised);
  - his tolerance: 5 % base; Happy +5, Content +2, Unhappy −3, Checked out −5; ±0.4 % a point of professionalism and
    loyalty and −0.5 % a point of ego from 10; +3 % on a winning team (× his winning preference); −3 % in his
    contract year and once he's met a condition; kept between 0 and 20 %;
  - inside the tolerance it's Kept;
  - past it, a partial break from 20 % of the full cost rising to the full break at 25 % short.
  A partial break scales the credibility loss, the reason on his tie with you (`you_reason` gained a scale) and the
  morale reason.
- **Costs (R5)** use G1's year-by-year schedules (`relations.json` `you`):
  - kept: +20 → +2 on his tie with you, +4 credibility, the morale "promise kept";
  - broken: −25 → −2, −12;
  - broken after he met it: −40 → −5, −18 (×1.5), and a new morale reason −10.
  - Missed: no credibility change; "Fell short" −1 for ego 14+.
  Buy-in follows through the tie (#87).
- **Conditions (only visible measures):** game grade averages and conduct (no fines).
  - Stats and body weight aren't conditions yet: mgmt keeps no per-game stats, and weight isn't tracked
    week to week.
  - **Placeholder game grades** until the sim grades plays: 55 + (overall − 70) + a normal spread of 9, for players
    who start or are second on a base chart. This leaks his overall a little; it goes when the sim's grades arrive.
  - The last 40 games are kept on `PlayerFile::gameGrades`.
  - The window stretches up to double for games he misses hurt.
- **No caps (R6):** belief = form against the target (0.5 + (last 4 grades − target) / 20, ×(1 + 0.03 × (ego − 10))).
  It's divided by (1 + 0.5 × the other open start promises in his position group), and multiplied by
  (1 − 0.04 × the team's open promises past 6), not under 0.4. The worth in talks = base × credibility / 100 × belief.
  Base values for the new kinds follow the proposal (role 4 %, snap share 3 %, extension talks 2 %, keep a teammate
  2 %; start next season 4 % and start when X leaves 3 % are mine).
- **The depth chart honours open start promises** (unconditional, or met) the way it honoured "start" tags.
  - A manual change that benches him: `promise_warning` gives the line the screen asks with first.
  - Once confirmed, it logs "promise_benched" and costs nothing by itself; the window judges it (R4). Before, a
    benching broke a tag at once.
- **Tags are messages only (R1, R2):** every tag's promise is "none" and its break cost 0, and trading a Franchise
  player or Cornerstone no longer costs anything.
  - The role tags (Franchise player, Cornerstone, Day 1 starter, Future starter, Developing, Bridge, Veteran leader)
    stay in `tags.json` for now, because #40's trade asks and AI tag offers read them. Removing them from the
    screens is the UI's step. The "valued" morale reason ("Told he's a cornerstone") stays, as R2 says.
- **Trading him** breaks an open no-trade promise at once (the bigger break if he met a condition). His other open
  promises go Void.
- **AI teams:** at their money limit in extension talks, an AI GM adds one promise instead of more money:
  - a start, if he'd start anyway;
  - else a no-trade for a veteran (29+).
  - AI teams use conditional promises in #6's cards (G6).
  Same rules otherwise.
- **Export:** franchise.json `promises` rows now carry the detail, the condition in words, the status word (On
  track, Behind, Behind but he's fine with it, Met – deliver by …, Kept, Partly broken, Broken, Broken after he met
  it, Missed, Void), the progress line and the delivery deadline (`promiseColumns`).

## G4 #88 Talks and meetings

Settings in `data/locker/talks.json`; code in `talks.h` / `talks.cpp`.
- **When a talk is offered (A1)**, checked after each game week:
  - he became Unhappy or Checked out this week;
  - he asked for a trade;
  - he met a promise's condition, or a promised starter was benched (at risk);
  - he lost his base-chart start while healthy (benched);
  - the season's first week of his contract year;
  - a close friend left (#5's "lost a friend").
  One per player per situation every 28 days.
  - **Not in yet:** new arrivals (an optional welcome) and position moves. A welcome would roughly double the count,
    and the soak target is 1–3 a week; position moves have no log event to read.
- **Who answers:** your team's talks stay open 7 days as to-dos, then the head coach handles them. AI teams' head
  coaches handle theirs at once, picking the approach their read says lands best (land − 1.5 × backfire). A better
  communicator reads better.
- **The odds (A3):**
  - each approach has a base and a backfire chance, moved by its traits (per point from 10), his morale level and the
    situation's lean;
  - ±0.15 × his tie with the speaker / 100;
  - the head coach's Influence when he speaks;
  - −0.25 and +0.1 backfire if you shopped, benched or broke a promise to him in the last 21 days;
  - Promise: ±0.006 a point of credibility from 60.
  - "Ask what he wants" always lands, moves no morale, and records his top preference (`PlayerFile::revealedPref`).
- **Outcomes:** landed → "A good talk with the coaches" (+, × the approach's size), plus +3 on his tie with the
  speaker for Reassure or Explain. Backfired → −, and −4 on his tie with you.
  - A landed Promise makes a #7 promise: a start on a 62+ grade over 4 games, or extension talks in his contract
    year.
- **Wearing thin:** each earlier use of the same approach on him in 120 days without action since (a promise, a new
  deal, a promise kept) halves it (Praise wears 1.5× faster) and adds 5 % backfire. Empty reassurance costs 1
  credibility.
- **Fog (A3):** the likelihood word is the staff's read. It's off by up to about one ladder step for good staff and
  two for poor ones (the head coach's Relationships and the position coach's Influence), and never crosses the 0.4
  middle. The proposal also has the read clear with history; that isn't built.
- **Lines (A2b):** two variants per approach for now, filled with his name, position and the situation's reason, and
  three replies per outcome. The 150-line set is writing work for later; `talks.json` `lines` holds them.
- **Team meetings (B2):** the head coach calls one when something changed: 3 losses in a row (Rally, or Demand from
  a Taskmaster), a Team leader traded or cut (Explain), a 21+ point loss (Demand) or win (Praise), a room turning
  Tense (Calm). Never Demand from a Toxic room.
  - Each player takes it well at the tone's base + the Room + 0.3 × his buy-in / 100 (+ traits), and badly at its
    backfire odds.
  - Demand in a Toxic room +30 % backfire; Rally with buy-in below −15 +15 %.
  - Meetings inside 21 days count half each.
  - Your team's meetings are held by the head coach in headless runs and logged as offered: the stop needs the UI.
- **Leaders first (B3):** the head coach always talks to the Team leaders and voices before a meeting. Their
  voice-weighted buy-in sets the stance: on board ×1.3, against ×0.7 and +5 % backfire.
  - Leaders first before trades and cuts (B3's other half) needs the UI's decision flow; it isn't built.
- **Players-only meetings:** in a Tense or Toxic room, a Team leader with 70+ leadership calls one at 12 % a week;
  everyone gets a small lift.
- **Public words (C)** wait for #55's press answers. Story cards' answers already land on ties (G2).
- **#7's "telling him first":** an Explain or Reassure that landed in the last 21 days adds 5 % to his tolerance
  for a shortfall.
- "Exit interview" is renamed **End-of-season interview** in the mood.json label and culture.json. The code names
  (`exit_interviews`, `exit_interview`) stay, as the brief allows.
- **Found by G4's soak, fixed in G4** (the first promises talks made):
  - AI head coaches promised extension talks in contract years, and no one opened them; credibility fell to 0. An
    AI team (or a delegated GM) with an open extension-talks promise now makes a real extension offer before the
    season-end deadline. Talks happened, so it's kept even if he turns it down (#7 section 1).
  - The head coach's conditional start had a flat 62 grade target that backups couldn't reach. It's now his own
    recent form (`promiseAboveForm` 0), aiming at #7's 40–60 % met.
- **Head coaches pick the approach their read favours,** so the soak's landing rates by approach are for chosen
  talks (Challenge lands about 85 % when chosen). The "no approach always best" check is the unit test over every
  player and situation.

## G5 #8 Mentoring and the drift limits

Settings in `data/locker/mentoring.json`; code in `mentoring.h` / `mentoring.cpp`.
- **Rooms:** the nine groups (QB, RB with FB, WR, TE, OL, DL, Edge, LB, DB with CB and S). Special teams have no
  room.
- **Who:** mentees ≤ 3 accrued seasons or age ≤ 25, on the 53 or the practice squad. Mentors 5+ seasons, 3+ years
  older, on the 53, never a Hostile pair. A Wary pair works at ×0.8 effectiveness (M1).
- **No caps (M3):** dilution 1.0, 0.9, 0.8, 0.7, 0.6, 0.5 by the mentor's count.
- **Effectiveness (0–1):**
  - weights: leadership 0.35 (rating 30–95), professionalism 0.3, years 0.15 (full at 10), tier 0.1, career
    success 0.1 (Pro Bowls + 2 × All-Pros, full at 6);
  - × the tier multiplier (M9), +0.1 for a captain;
  - × the mentee's coachability (0.5 + c / 20) and ego (−3 % a point over 10);
  - × the tie (Good ×1.1, Close ×1.2);
  - × 0.5 for the heir problem: a mentor with ego 15+ training a younger man at his position who rates within 6
    of him.
- **Growth (M10):** the mentee's mental column × (1 + 0.10 × effectiveness × dilution × growth factor), same room
  only. The factor runs from 0.3 (mentor at or below him) to 1.0 (10+ above). Leadership is a mental rating, so M5
  needs no extra rule.
- **Drift (M11), the shared budget,** worked weekly (/52) for every player on a 53 or practice squad:
  - pulls: mentor 0.10 × gap × effectiveness × dilution (×0.5 across rooms, ×0.5 if he rates above his mentor);
    room 0.04 × the gap to the voice-weighted mean of his room's longer-serving players (4/2/1/0, practice-squad
    veterans 0.5); team 0.015 × the gap to the Team leaders' mean;
  - the season's total for each trait is held to the limit for his age (22 and under ±1.25 … 31+ ±0.05);
  - fractions carry until they make a whole point;
  - drifting traits: work ethic, professionalism, competitiveness, resilience, coachability, ego, media (not
    loyalty or financial ambition, as #8 4b says).
  The budget resets at the new league year.
  - Staff and culture pulls (02 #19) aren't separate sources yet: the room and team pulls stand for "team
    composition". Coach-to-player drift can join the same budget later.
- **Assignment:** the head coach fills rooms at the cut-down, best prospects first. He picks the best believed
  effectiveness × dilution, needing at least 0.15. Staff never pick a mentor they read as worse on work ethic or
  professionalism (their read is ±4 for poor Character staff, ±1 for the best).
  - Your team's head coach does the same headless (the UI makes it a suggestion); `set_mentor` is your own pick.
- **Endings:** either player leaves, or a Hostile tie forms. Graduation at the cut-down at 4 accrued seasons or age
  26.
- **Bonds:** +4 a season on both ties, at the cut-down. "Mentored by him" +10, fading over 4 seasons, when it ends at
  Good or better after most of a season.
- **Bad influence (M9):** when a mentor is 2+ below his mentee on work ethic or professionalism, the staff see it
  only with a strong enough Character read. After 4 weeks seen, it's logged as "watch: X's habits are rubbing off";
  an AI team ends the pairing, and yours shows it in the Mentoring view.
- **Chemistry (M6):** a mentor and his mentee get double practice time on their pair.
- **The mentor:** a standing "Mentoring role" morale reason at professionalism 12+. The heir problem is only the
  ×0.5 (M9 replaced M4's talk).
- **Export:** franchise-locker.json `mentoring`: room, mentor, mentee, the fit word, since, "what's rubbing off",
  growth or personality only.

## G6 #6 Upside and escalation

Settings in `data/locker/escalation.json`; code in `escalation.h` / `escalation.cpp`, called from the storyteller's
week in place of the single "speaks out".
- **Good events (section 1, E3):** a player Happy 2+ weeks has 2.5 % a week (×1.5 for Team leaders and captains,
  × the storyteller's personality setting). A team that just had one is at ×0.2, recovering over 2 weeks: odds, not
  the old team cap. The kind is picked at random among those he qualifies for.
  - Film-room breakthrough: +10 on this week's practice grade.
  - Leader moment: clears his group's unrest and troublemaker reasons; +2 buy-in, as a reason on ties with you.
  - Under his wing: a mentoring pair; your team gets a suggestion.
  - Recruiter: +12 on a free-agent friend's tie with your team.
  - Team-first: +10 on his tie with the team, so his ask drops through #5's ask factor.
  - Community favourite: fans +2, media +2.
  - **Goodwill:** while Happy, a role change lands ×0.7 and he won't hold out. "More willing to play hurt" waits for
    #33's playing-hurt choice to read morale.
- **Breaks (section 2, E3):** pressure is the boiling point, with vented reasons counting only their unvented share.
  The threshold shifts with ego (×(1 − 0.03 × (ego − 10)), 0.75–1.25). Tiers: Minor 9, Major 13, Extreme 22.
  - A tier he reaches fires at 35 / 40 / 20 % a week × the style setting.
  - After a break at that tier or above, the odds are × (weeks since / 3, 6 or 10)² (a cool-off in odds, no gap).
  - Venting: every live bad reason is marked 50 / 75 / 100 % vented. A standing reason re-added keeps its vented
    share.
  - Forms:
    - Minor: a complaint or a request for a meeting (an #88 talk offered), a sulk (practice grade −8), skipped
      voluntary work in the offseason;
    - Major: criticising a teammate he has a bad tie with (−25 on that teammate's tie with him), a role demand
      (ego 15+), a trade request, or speaking out;
    - Extreme: a fight with his bad-tie teammate, a public trade demand (media 13+ and ego or ambition 12+), or
      walking out of practice (a $50k fine).
  - Public and private forms follow media and professionalism, as section 2 says.
  - Major and Extreme go through the storyteller's pacing. Breaks add reasons only; they don't touch the Room (E7).
- **Causes (section 3; only the four listed):**
  - Pay him: a Team leader or voice who is underpaid, holding out or in his contract year.
  - Keep him: a Team leader tagged For sale or Listening.
  - Keep the coach: a hot-seat story in the last 4 weeks while the room's buy-in is 30+.
  - Treat us right: a promise broken after he met it, or a cut while hurt, in the last 8 weeks.
  - **Joining:** stake = 0.01 × his tie with the subject + 0.3 for the same social group + 0.3 for his own matching
    grievance ± his loyalty and competitiveness; he joins at 0.4. The subject's job rival is −0.5.
  - **Clout:** joiners' voice weight ÷ the roster's. At 15 % the captains tell you. From 35 % an ultimatum's odds a week
    = 0.3 × clout, only with a Team leader or two voices among the joiners (E3), through the pacing.
  - **Answers:**
    - The AI (and your team, headless) accepts the coach and gesture causes; on Pay him and Keep him, a loyal GM
      (ruthless ≤ 8) accepts, a ruthless one (13+) refuses, the rest promise.
    - Accept does it: talks with an offer, the tag off, a meeting; the joiners get "the room was heard" and +4 ×
      clout on their tie with you.
    - Promise makes a #7 promise: extension talks, no trade, or keep a teammate.
    - Refuse costs the joiners morale and −6 × clout on their tie with you, plus one escalation: a public statement
      in season (media −2), skipped voluntary work in the offseason.
  - An answered cause rests 8 weeks.
- **Holdouts (section 4, E6):** a holdout by a player with ego or financial ambition 14+ turns into a public trade
  demand after 14 days, or at once if his tie with you is −30 or worse. That brings a "Wants out" standing reason and
  a story.
  - Stage 3 (into the season) and the fines stay #40's. Permission to seek a trade is #40 A10 as built; its "Allowed
    to find a new team" mood isn't wired here.
- **Cards (E4):** the storyteller's existing card rule answers the speaks-out card. Talk and Promise on every card
  need the UI's decision flow; the AI's answers above use Promise directly.
- **Export:** franchise-locker.json `pressure` (Settled, Frustrated, Close to speaking out, from the true pressure:
  the fog on it is the morale read, not built separately) and `causes` (stage: Talk in the room, Growing, Ready to
  act).

## G7 #41 Approval groups

Code in `culture.cpp approval_week` (`media_reason`, `staff_tie_reading`, `approval_why`); settings in
`data/locker/culture.json` `approval`.
- **Owner and fans unchanged:** his standing, and fan confidence.
- **Players** = 50 + buy-in's "you" line / 2. It isn't paced any more: the ties move slowly already.
- **Staff** = 50 + the staff's ties with you / 2, head coach ×3, coordinators ×2, everyone else ×1 (the GM and
  assistant GM left out). The stand-in formula is gone. What moves those ties:
  - a weekly standing results reason, ±20 at full weight from 6 games;
  - −10 on every remaining staff member's tie when you fire a coach, fading over 2 seasons.
  - Budget backing, contracts and hires they wanted need #13 and #16's hooks; they aren't built.
- **Media** = 50 + fading reasons. The formula is gone. Its reasons:
  - results, a standing reason refreshed weekly (±35 at full weight);
  - the PR director's term, standing;
  - each player incident, −4 × the PR shield, fading over 10 weeks;
  - every story or press media delta that used to add straight to the number, fading over 8 weeks.
  When #55's reporters exist, these reasons move onto their ties, weighted by reach (the #55 refinement).
- **Effects:**
  - Media nudges fan confidence a tenth of the gap in each month's first game week.
  - The owner's standing target takes ±0.05 × (staff − 50) and ±0.05 × (media − 50) (the staff-harmony and conduct
    lines).
  - Coaches leaving and hiring interest (#16) aren't built, so staff approval acts only through the owner for now.
  - No group touches free agents (Q5).
- **Export:** franchise-locker.json `howYoureSeen`: each group's word, arrow and up to six Why? lines (+ / −).
  Players links to the Locker room tab, Staff to the Staff tab.
