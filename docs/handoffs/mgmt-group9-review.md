# Group 9 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group9-10-build-brief.md`. Choices: `mgmt-group9-inferences.md`.
Branch `mgmt/group9-10` (from `mgmt/group8`, main eb22c71 merged)._

| Step | State |
|---|---|
| M1 #15 owner model | Built; tests green; full check 0 FAIL (20-season soak, 10-season league, 8-season analytics soak); five owner rows on watch |
| M2 #49 budget | Next |
| M3 #49 B7 sponsors | - |
| M4 #78 facilities | - |

## M1: #15 the owner model

**What changed for you**
- The owner's standing is now **five areas**, each with its own word and arrow: **Winning, Development, Culture,
  Goals, Money**. Overall standing is their weighted mean, and only overall standing can get you fired.
  - Winning counts most (about two-thirds); the owner's personality shifts the rest (a long-term owner cares more
    about Development, a proud or meddling one about Culture, a profit-minded or frugal one about Money).
  - With the business layer Off, Money drops out and the other four share its weight.
- **What moves each area:**
  - **Winning:** your record against his expectation. A game or two under it costs little; a collapse costs a lot.
  - **Development:** how many starts your young players (25 or under) get against the league.
  - **Culture:** player, staff and media approval; unhappy players, holdouts, league incidents; broken promises;
    interest in other jobs.
  - **Goals:** the season's goals, judged at the review.
  - **Money:** fans against the league's average, and at the review the owner's share of revenue.
- **The yearly expectation:** before camp the owner says what he expects ("8-9 wins"), with a Why? (roster rank,
  last season, his personality). It's fixed at camp. In your first season it reads only the roster you inherited,
  minus one win of grace.
- **Goals are scored in steps, not met or missed:** just short costs a little, well short costs more, beating the
  band earns a bit extra (tapering off), playoff wins add. In your first two seasons, missed goals count less
  (by how patient the owner is). Met goals always count in full.
- **Culture goals:** 0-2 a season by how involved the owner is (a hands-off owner rarely sets one, a meddling one
  usually two), drawn from the club's situation (develop the young QB, settle the unhappy players, keep the star).
- **The camp swap:** once a season, between camp and the first game, you can ask to swap a goal. He offers
  one-for-one or one-for-two replacements; whether he says yes depends on how much he cares about the new goals'
  areas. A refusal costs a little in Goals. AI GMs ask too.
- **Emergency meetings:** when overall standing falls to Low (that's the warning before any firing), or one area
  falls to Very low. He sets a condition to meet over the next few games, from the worst area.
- **Firing** keeps group 8's rules: never in your first season (a bad first review gives a final warning instead),
  only at the season review in your second, and from your third also after a spell at Very low. Always after a
  warning.
- **Hot seat:** at Low or below the rumour mill can say you're on the hot seat.

**How it was checked**
- New tests (`test_owner15.cpp`, 6 cases): the areas and their weights, the expectation, scaled goals with grace
  (your 8-9 example: 8 or 9 met, 10 above, 11 well above, 12 the same as 11), culture goals and the swap, meetings,
  talks and the Owner view.
- All 489 management tests pass (the known #62 probe 4 may-fail aside).
- 20-season soak and 10-season league: 0 FAIL. Analytics 8-season soak: 0 FAIL.

**The owner rows (20-season soak)**

| Check | Result | Target | |
|---|---|---|---|
| Overall at season's end: Very high / High / Neutral / Low / Very low | 12 / 34 / 26 / 22 / 5 % | 5-15 / 20-35 / 30-45 / 10-20 / 3-10 | Neutral and Low a little off |
| Expectation accuracy (wins from the band's middle) | 2.05 | 2.5 or less | ok |
| Teams above / in / below their band | 34 / 31 / 35 % | about 35 / 25 / 40 | ok |
| Swaps accepted | 55 % | 35-60 | ok |
| Culture goals met | 52 % | 40-65 | ok |
| Warnings before every firing | 100 % | 100 | ok |
| GMs fired in their first season | 0 % | under 5 | ok |
| Mean tenure at firing | 5.5 seasons | 3-6 | ok |
| Fired GMs rehired within two cycles | 47 % | 25-50 | ok |
| GMs fired a year | 1.4 | 2-7 | watch |
| Emergency meetings a season | 13 | 4-10 | watch |
| Firings where the worst area was not Winning | 0 % | 10-35 | watch |

**On watch, and why**
- **Firings are low (1.4 a year) and meetings high (13 a season).** Many owners drop to Low and warn, but few fall
  all the way to Very low for long enough. Pushing firings up mostly pushes the labels out of their bands; I left
  it here rather than over-tune before M2 adds the Money area's books. Seats still open about 7 a year counting
  retirements and departures.
- **No firing yet has had a worst area other than Winning.** Winning carries two-thirds of the weight, so a GM who
  wins is rarely fired for the rest. That may be right; the target came from the proposal's guess.
- **The rehire guarantee needs an open seat.** In a 32-club league that's about 7 a year; in a small test league
  it can go two cycles without one (the test now opens one).

**Not built in M1:** the screens (Part U), the vision adding a culture goal, the interview-panel input to Culture
(waits for 09 5h).

## M2: #49 the budget

**What it does now**
- **The owner's letter:** each new league year the owner splits the money into three areas: Players, Staff and
  Facilities. Each area has a floor (never less) and a ceiling (never more), and the total grows after a title and
  shrinks after a losing season.
- **Committed and free:** each area shows what's already committed (pay signed, money owed to fired staff, projects
  under way) and what's free. A 3-year outlook reads the contracts and staff pay already signed.
- **Your club is held to it:** a signing, hire or project bigger than the area's free money is refused, with a line
  saying which area and by how much. AI clubs make room first and ask their owner when short.
- **Asking the owner:** you can ask for more in one area. A short Staff area during the year is covered by the owner
  (counted, it should be rare).
- **Carry-over:** money not spent carries a little into next year.

**A fix found by the soak: tags can't be restructured**
- In the 20-season soak, Cleveland stayed over the cap for all of 2045, about $74M over. Their QB had been tagged
  five years running and they had restructured his 2044 tag, pushing money into later years. He retired in March 2045
  and all of it landed at once.
- In the NFL a tag is a one-year tender and can't be restructured. Now neither your club nor the AI can: the
  contract screen says "a tag is a one-year tender: it can't be restructured". A test covers it.

**How it was checked**
- New tests (`test_budget49.cpp`, 4 cases; one new case in `test_contracts.cpp` for the tag).
- All 500 management tests pass (the known #62 probe 4 may-fail aside).
- 10-season league: 0 FAIL, 0 days with a roster or cap violation. Analytics 8-season soak: 0 FAIL.
- The 20-season soak with the tag fix was still running at commit time (Rob asked to commit); its first run found
  only the Cleveland case.

**The budget rows (10-season league)**

| Check | Result | Target | |
|---|---|---|---|
| Budget after a title | +5.4 % | +4 to +12 % | ok |
| Budget after a losing season | -2.7 % | -9 to -1 % | ok |
| Richest club's total / poorest's | 1.38 | 1-2 | ok |
| Areas under their floor at the letter | 0 | 0 | ok |
| Biggest carry-over, in level-4 projects | 0.34 | 0-1 | ok |
| Owner covers a short Staff area (league, a season) | 0 | 0-12 | ok |
| Big signing bonuses (3 %+ of the cap), a club a season | 0.41 | 1-2 | watch |

**On watch:** big signing bonuses are rarer than the target. The Players area's cash floor makes AI clubs careful
with up-front money; it's a feel number, not a fault.

## M3: #49 B7 sponsors

**What it does now**
- **Offers each year:** a few sponsors make offers at the new league year. Each pays money and asks for something
  back: fans of one type staying away, player or coach appearances, a practice slot, camp at a worse site, results
  bonuses, and so on. Three offers a year; one of them is always a safe offer (less money, no catch).
- **The costs are real:** a fan hit costs fan revenue for a few seasons, appearances cost mood and coach time, a
  programme slot lowers attendance. Results deals settle at the season's end into next year's letter.
- **The money** goes into the owner's areas (M2), so sponsors are how a club adds to its budget beyond the owner.
- **AI clubs choose** by their owner and situation.

**How it was checked**
- New tests (`test_sponsors_b7.cpp`, 6 cases).
- Same full check as M2 (they were checked together): 500 tests pass, 10-season league and analytics soak 0 FAIL.

**The sponsor rows (10-season league)**

| Check | Result | Target | |
|---|---|---|---|
| Sponsor money a club, a season | $8.9M | $4-20M | ok |
| Offer types taken over the run | 17 of 21 | 15-21 | ok |
| A fan hit's cost over its seasons | $17.7M | $8-40M | ok |
| No offer taken | 0 % | 0-5 % | ok |
| The safe offer taken | 11 % | 20-60 % | watch |

**On watch:** AI clubs take the safe offer less than the target (8-11 % across runs). They weigh the money against
the catch and the catch usually looks small next to it. Raising the safe offer's money or weighing the catch more
would fix it; I left it for your read of how sponsors should feel.

**Not built in M3:** a pride owner's Culture lean on finished projects (F6) waits for M4 facilities.

## Fix: stars tagged at half the cap (found in the M3 soak)

**What was wrong**
- In the 20-season soak, four clubs (NSH 2037, LA 2042, LV 2045, DC 2046) put a repeat tag of $220-475M (35-60 % of
  the cap) on a star, then had to dump him with a first-round pick days later to get under the cap.
- **Why they tagged instead of re-signing:** a star's asking price is set by the biggest deals at his position. Tag
  salaries counted as those deals. A repeat tag climbs fast (by design: you asked for it to get ridiculous), so the
  asks kept climbing past what any club would pay. The talks failed and the club tagged him again.

**What it does now**
- **Only negotiated deals set the market.** Tag salaries no longer count as comparables. Repeat tags still get
  ridiculous; they just don't push everyone else's price up.
- **An AI club tags only what next year's cap can carry**, short by at most 5 % of the cap (cleared by ordinary
  moves). A tag can't be restructured, so a tag that can't fit is a forced dump.

**How it was checked**
- Two new tests: a star is tagged with cap room and not when next year's room is squeezed to $1M; an inflated deal
  counts as a comparable as a veteran deal but not as a tag, and the star's ask doesn't move.
- Checked together with M4 (below): 505 tests pass, 20-season soak, 10-season league and analytics soak all 0 FAIL.

| 20 seasons | Before | After |
|---|---|---|
| Tags a season | 15.9 | 13.2 |
| Re-tags a season (share of tags) | 5.1 (32 %) | 3.5 (26 %) |
| Tags turned into long deals a season | 5.5 | 5.4 |
| On a tag at the end | 18 | 10 |
| Biggest tag (% of cap) | 48 | 21 |
| Top 5 negotiated deals (% of cap) | 18.4, 15.4, 15.2, 14.9, 14.2 | 17.6, 17.6, 16.6, 12.1, 11.1 |
| Talks that ended with the agent walking, a season | 89.4 | 83.0 |
| Star-floor FAIL (stars dumped) | 4 | 0 |

## M4: #78 facilities

**What it does now**
- **Four groups, 33 parts.** Stadium (17 parts: seats, boxes, concessions, parking, video board and so on),
  Training facilities (8: practice field, medical centre, weight room, recovery suite, camp site and so on), Player
  amenities (4) and Player services (4: team hotel, charter, road hotels, offseason travel). Each part has its own
  level, shown as a word: Outdated, Basic, Good, Excellent, State of the art. A group shows the word of its parts'
  average, with an arrow when a part is about to slip.
- **Each part does one job.** Stadium parts move fans and revenue (seat quality, suites, concessions, family and
  casual fans). Training parts are the old five facilities split up: the practice field is the old "training",
  the medical centre the old "medical", and so on, plus new ones (recovery, mental growth, camp quality). Services
  give rest before games and less road-travel penalty.
- **Projects go one step at a time.** Each step costs more and takes longer than the last; small parts take
  weeks, big stadium parts up to a year. The money comes out of the owner's Facilities area (M2) day by day while
  it's built, and the part works at its old level until it's done.
- **Parts age.** A part loses a step every 5 years without an upgrade or a renovation. A renovation is cheap (12 %
  of the next step) and short, and resets the clock.
- **Upkeep** is paid first at each new league year, so the owner's Facilities floor always covers it. The charter
  and road hotels moved from the owner's running costs into Facilities ($6M a year).
- **AI clubs** renovate what's due, then upgrade the weakest part on their list (a contender: medical and weight
  room; a rebuilder: practice field and VR room; a profit owner: suites and concessions), asking the owner when short.
- **Old saves** carry over: each part starts at the level of the old facility it came from; stadium parts lean
  with the market size.

**How it was checked**
- New tests (`test_facilities78.cpp`, 3 cases): words and effects, one step at a time, building and paying,
  ageing and renovating, upkeep and ranks. The older health test now upgrades the practice field one step.
- Full check (with the tag fix): 505 tests pass; 20-season soak, 10-season league and 8-season analytics soak all
  0 FAIL; no day with a violation.

**The facilities rows**

| Check | 20 seasons | 10 seasons | Target | |
|---|---|---|---|---|
| Parts at Outdated / Basic / Good / Excellent / State of the art (%) | 17 / 33 / 34 / 8 / 9 | 24 / 32 / 35 / 7 / 2 | 3-45 each | 10 seasons: State of the art watch |
| League average level (Good = 3) | 2.60 | 2.29 | 2.6-3.6 | watch |
| Poor-market clubs with half their parts Good or better | 47 % | 11 % | 30-100 % | 10 seasons: watch |
| Win share, best 8 facilities minus worst 8 | 1.8 points | 3.2 points | 0-15 | ok |
| Clubs overspent on Facilities at the new year | 0 | 0 | 0 | ok |
| Upgrades a club, a season | 1.9 | 1.8 | 0.5-3 | ok |
| Renovations a club, a season | 4.8 | 4.3 | 1-8 | ok |
| Parts that lost a step, a club a season | 1.7 | 3.3 | 0.5-6 | ok |
| Upkeep a club, a season | $23.8M | $19.9M | $20-45M | 10 seasons: just under |

**On watch:** facilities slide down in the first ten years. The starting levels are spread 2-4, so many parts
start old and age out together, faster (3.3 a club a season) than AI clubs upgrade (1.8). By 20 seasons the
renovations catch up and the average climbs back to 2.6, but poor markets fall behind early. Fixes would be AI
clubs renovating more or ageing every 6-7 years instead of 5; I left it for your read of how fast facilities
should wear.

**Facilities matter but don't decide seasons:** the best 8 clubs win 1.8-3.2 points more of their games than the
worst 8.
