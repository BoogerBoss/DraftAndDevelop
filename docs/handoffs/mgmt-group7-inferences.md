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
