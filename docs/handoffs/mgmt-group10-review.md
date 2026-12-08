# Group 10 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group9-10-build-brief.md` (group 10 from "Group 10 build brief").
Choices: `mgmt-group10-inferences.md`. Branch `mgmt/group9-10`, after group 9 (fc4a455)._

| Step | State |
|---|---|
| M1 timeline and rules by season | Built; tests green; full check 0 FAIL (20-season soak, 10-season league, analytics soak); watch set unchanged from group 9 |
| M2 #17 cap changes | Built; tests green; full check 0 FAIL in the 10-season league and analytics soak, 20-season soak 0 FAIL but one soak-bookkeeping row (fixed, below; 100 % in M3's check) |
| M3 #83 league office | Built; tests green; 20-season soak and analytics soak 0 FAIL; 10-season league 1 FAIL, a facilities row that sits on its fail line (below) |
| M4 #18 votes | Built; tests green; 10-season league and analytics soak 0 FAIL; 20-season soak 1 FAIL, a contract checker false alarm (fixed, below) |
| M5 #84 spring league | Built; tests green; full check: 2 spring rows FAIL, both soak definitions (fixed, below) |
| M6 #23 identity | Full check: 0 FAIL (20 seasons, analytics); 10 seasons: the M3 facilities row only |

## M1: the league timeline, rules by season, the rules handed to the engine, save versions

**What changed for you**
- **The league has a timeline.** Every dated league event is kept in the save and shown in the export
  (`franchise.json` `leagueTimeline`, each with its date). Today it holds:
  - the **annual meeting** (late March, about two and a half weeks into the league year), with any rule changes
    waiting for a later season;
  - the **December cap projection** (10 December): the league's estimate of next season's cap;
  - **cap day** (late February, 18 days before the new league year): next season's cap is set;
  - **Black Monday** (the day after the regular season), the firings;
  - and, once votes exist (M4), rule changes and the season they take effect.
- **Rules by season.** A rule change waits for its season. At that season's new league year it takes effect, before
  the schedule is made, so a 17-game vote gives a 17-game schedule. Earlier seasons keep their own rules in the
  history. A change is refused if it names a setting that doesn't exist, breaks the rules' checks, asks for more
  than 20 games, or doesn't fit the bye weeks.
- **League rules now reach the game.** Until now every game played the engine's own rules whatever the preset said.
  Now each game gets its season's rules: quarter length, two-minute warning, timeouts, overtime lengths, yards to
  gain, punt touchback, every scoring value, the two-point spot and five penalties' yards. With the shipped presets
  these equal what the engine always played, so **no game changes** (a test plays one game both ways, snap for
  snap). Rulebook section 46 lists them.
- **Some preset settings the engine ignores** (and so can't be voted on): the play clock, the kickoff touchback
  (the engine always uses the 35; Classic pro says the 25), the overtime format (always both teams possess), the
  extra-point distance, the onside kick, the number of downs. Left as they are; changing any of them would change
  today's games.
- **Modern pro is a 17-game season** (it said 16 before; Classic pro stays 16).
- **Saves carry a version.** An older save is brought forward when loaded; a save from a newer build is refused with
  a clear message instead of loading wrong.

**How it was checked**
- 6 new tests (`mgmt/tests/test_timeline10.cpp`): the presets hand the engine its own defaults and the same game
  comes out; a changed rule reaches the engine and only engine-read rules are votable; Modern pro plays 17; a rule
  change waits for its season, then the schedule follows (17 games each); the calendar's league days arrive once,
  in date order; an old save loads and a newer one is refused.
- Full check: 511 tests pass (the known #62 probe may-fail only); 20-season soak 0 FAIL, 0 day violations; 10-season
  league 0 FAIL; analytics soak 0 FAIL.
- **Same league as before:** the 91 watch rows are the same rows with the same values as group 9's last check, and
  the tag figures match exactly (13.2 tags a season, 26 % re-tags, biggest tag 21 % of the cap). Nothing about
  today's games or money moved.
- New soak rows (timeline): annual meetings, cap projections, cap days and Black Mondays each 1.00 a season (ok);
  rule changes in force 0 (ok, none before #18's votes).

**For you to try**
- Run a franchise past late February and look at `franchise.json` `leagueTimeline`: the meeting, the projection,
  cap day and Black Monday, dated, each season.

## M2: #17 cap changes

**What changed for you**
- **The cap no longer grows a fixed amount.** Each season is a **flat** (0-2 %), **normal** (3-6 %) or **big**
  (7-10 %) year (15 / 65 / 20 %, last season's kind a little likelier), plus a small nudge from the league's own
  ticket, suite, concession and merchandise money (at most 1.5 points either way). It never falls.
- **The national TV deal.** One deal, 5-11 seasons long. Talks open the league year before its last season; it's
  signed some day between October and cap day and the news names its size: disappointing (0-3 %), modest (4-8 %),
  solid (9-15 %) or blockbuster (16-28 %). The jump lands in full on the cap of the new deal's first season. Fan
  confidence, international fans and longer seasons tilt the odds up (low confidence down).
- **You learn the cap the pro way.** In December the league publishes a range for next season's cap; your staff
  narrow it (the best of your GM, assistant GM and president of business operations: a 20 reads a third of the
  range, a 1 the whole of it, with a small lean). On cap day (late February) the exact cap is set. Nothing further
  ahead is fixed: the cap table shows announced and projected columns.
- **Prices follow the league.** Every money figure (staff pay, facilities, sponsors, tickets) now rises with each
  season's base growth (about 4.8 % a year) instead of a flat 6 %; TV money also rises with each new deal.
- **The cash floor is the owner's problem.** The 95 % league-wide line is gone. A club short of its 4-season floor
  still pays the shortfall to its players, but the owner pays it, outside your budget, and it costs you Money standing
  (2 a point short, 1-12). A to-do warns you in the block's last two seasons when you're not on track.
- **AI clubs read the cap too.** Before a flat year they front-load more; before a big year or a TV jump they extend
  their core more; contract raises follow the projected growth; players ask shorter before a jump, longer before a
  flat year.
- **AI clubs stop repeat tags sooner.** A club tags a star only while the tag is at most 1.6x his market value (a
  premium star) or 1.25x (another), as you set on 2026-11-21; the code had stopped reading it. The check's first pass
  showed why it matters: with the cap growing a little slower, repeat tags (44 % a year) reached 60 % of the cap.
- **Custom leagues** can choose the Fixed model (the cap grows by the set percentage, locked at the start).

**How it was checked**
- 8 new tests (`mgmt/tests/test_cap17.cpp`): the model alone (types, growth, TV deals 5-11 seasons, all four sizes);
  the save's running deal; December's range and cap day's exact cap (the staff narrow the range by rating); a TV
  jump landing on the new deal's first season; talks and the signing window; the cap never falls, the Fixed model,
  the layer Off; AI planning, raises and outlooks; the floor (the owner pays, Money standing). One new tag test
  (`test_contracts.cpp`): a 3rd tag at 1.04x his worth goes ahead, at 2.88x it doesn't.
- Two older tests updated to the new rules: the cap planner's later seasons read the staff's cap (not the public
  midpoint); the #62 probe 3 now uses the first of your best ten players an AI will pay a pick for (the market
  played out differently and its 4th-best was a 33-year-old on a one-year deal over his price: worth no pick).
- Full check (520 tests pass, the known #62 probe may-fail only): 10-season league 0 FAIL, analytics soak 0 FAIL,
  20-season soak 0 day violations and 0 FAIL but one: "User proxy: hired within two cycles" 80 %. The soak's
  scripted you was fired in 2035 and its guaranteed offer came due in a cycle in which **no club changed its head of
  football at all**, so there was no seat to offer. Your own guarantee already waits for the next open seat; the
  proxy's count didn't. Fixed (a cycle with no open seat doesn't count) with a test; M3's full check re-runs it.
- #17's rows: model mean growth 6.2 % (5-7 ok), flat 13 %, big 18 %, 3rd same in a row 1 % of seasons, never falls,
  back-to-back equal to 0.1 % 1 % of pairs, TV deals 8.1 seasons on average and never outside 5-11, all four sizes;
  this league 5.3 % a season, TV deals 0.15 a season, teams short of the floor 1 a block (0-2 ok), core extensions
  before a jump 1.4x the season after (ok). **Watch: the growth's spread is 5.2 points** (#17 says 3-5): the TV
  jumps alone give most of it (a call for you: smaller blockbusters, or a wider target).
- **Watch: cap use at week 1** 86 % in the 20-season run (88-99; it was 89 %): clubs plan next season with the low end
  of their staff's range, so they leave a little more room. 90 % in the 10-season run.
- Repeat tags: before the fix 15 tags over 25 % of the cap in 20 seasons (60 % the biggest); after it 1 (27 %).
  Tags a season 10 (13 before M2), re-tags 2 a season.
- Other watch rows moved both ways as a different league history plays out (81 watch rows in the 20-season run, 91
  before; 88 in the 10-season run, 84 before).

**Calls for you**
- The cap growth's spread (above): leave #17's numbers, or shrink the blockbuster jumps.
- Cap use at week 1 sitting just under 88 %: fine as cautious planning, or have clubs plan nearer the midpoint.

**For you to try**
- Run a franchise to December and read the to-do: next season's cap range, with your staff's narrower read. On cap
  day the exact cap; when TV talks open and the deal is signed, the news says its size.
- `franchise-cap.json` `capEconomy`: year types and growth parts by season, the TV deal, your staff's ranges, and
  the cash floor tracker.

## M3: #83 the league office

**What changed for you**
- **The league has a commissioner.** One person, in office from the start (up to 12 seasons in already), with a name,
  an age and two words on his card: how strict he is (lenient ... strict) and how consistent (steady ... erratic).
  He retires at 70-77; the league names a successor that day (news: who, why, his two words).
- **He rules on every league incident** (conduct, recreational substances, performance drugs), on the day the 14-day
  investigation ends, with a short quote. No appeals. Conduct: 1-3 games, longer under a strict commissioner, for a
  repeat offender and for a well-known player; an erratic one varies a lot from case to case, a steady one hardly.
  Recreational: a fine ($25-75k), no games. Performance drugs: the fixed 6 / 10 / 17-game ladder, whoever is in office.
- **Who gets in trouble follows professionalism, steeply.** A 1 averages about one league incident every two years; a
  10 rarely; 18 and up never (flagrant fouls and team fines follow the same curve). Offseason weeks count too, at
  half rate, so about half of incidents happen away from games.
- **The owners can vote him out.** Their approval falls with unpopular and high-profile rulings, a drop in league
  revenue and a long tenure, and drifts back toward 60. Below 25 they vote at the annual meeting (at most once every
  3 seasons); 3/4 of the clubs must agree. Surviving a vote lifts his approval.
- **A ruling on your player is a to-do**; commissioner news (new, retiring, votes) is in FYI. The League office card
  in the export lists him, his era history and every ruling.
- **The ballot hook for M4:** the commissioner picks the top 3 proposals for the owners' vote, a strict one leaning
  to safety items, and says whether he supports, is neutral or opposes each.

**How it was checked**
- 8 new tests (`mgmt/tests/test_office83.cpp`): the professionalism curve (a 1 has 0.50 league incidents a season);
  rulings stay in range (lenient 1.31 games on average, strict 2.61; erratic ones vary over twice as much; repeat and
  famous offenders get more; the substance ladder and fine fixed); in office from the start and a ruling recorded and
  served; a league of 18+ players has no incidents, fouls or team fines in a season, a league of 1s 211 (120 in the
  offseason); retirement and the new era; the vote (only when approval is very low, 3/4, not again within 3 seasons);
  the ballot; the to-do.
- Full check (529 tests pass, the known #62 probe may-fail only): 20-season soak 0 FAIL, analytics soak 0 FAIL.
  #83's rows: 68 league incidents a season (20 seasons; 69 in 10), 1.00 of the curve's expectation, none at 18+,
  51-54 % in the offseason; strict eras give 1.26x the conduct games of lenient ones; in 20 seasons one vote (2040:
  22 for removal, 24 needed) and one retirement after 23 seasons (2045). M2's proxy row: 100 %.
- **The 10-season league: 1 FAIL**, "Poor-market clubs with half their parts Good or better" 0 % (fail line 10 %).
  It counts about 3 clubs over the last 5 seasons (27 club-seasons); it read 11-19 % in every check since group 9 M4
  (3-5 clubs just over the half-Good line) and here none. Every other facilities row is unchanged to a decimal
  (parts at each level, upkeep, upgrades), and M3 moves no club money: noise around a line it already sat on (it was
  already on the 4-season FAIL list). A call for you below.
- **Watch: the least-used conduct length in a run** (4 % of suspensions in 20 seasons, under 1 % in 10): the
  commissioner in office leans one way for decades, so one end of 1-3 games is rare in a given run. Across
  commissioners the model spreads all three (18 % for the least-used at an even-handed one).
- **Watch-ish: owners' approval** averages 38 in 20 seasons (35-80): a long-serving commissioner loses some each
  season after 12, so the one 23-season era ended near the vote line.

**Calls for you**
- The poor-market facilities row: lower its fail line (for example 0, a watch only), or give poor clubs a bit more
  facilities money so the row clears its target.
- One commissioner can stay 20+ seasons (he took office at 50-68 and retires at 70-77): fine, or shorten tenures.

**For you to try**
- Run a franchise and read the League office card in the export: the commissioner's words and his rulings. When one
  of your low-professionalism players is in trouble, the to-do gives the ruling and the quote.

## M4: #18 changes between seasons

**What changed for you**
- **The owners vote on rule changes every spring.** At the combine the competition committee drafts 2-4 proposals
  from what it sees (league scoring off 23 points a team-game, too many ties, the TV talks, revenue). The commissioner
  puts the top 3 on the ballot and says whether he supports each. At the annual meeting every club votes and 3/4
  must agree. Votes lean on the status quo, the club's own interest (an offence-heavy club likes more scoring), its
  head coach's aggression, its owner's motive (money items), whether it's the reigning dynasty, the commissioner's
  stance and a shared mood of the room. A passed change takes effect the next season.
- **What can be voted on:** only what the game engine actually plays: the two-point spot, defensive holding yards,
  offensive pass interference yards, the punt touchback spot, regular-season overtime length, the number of games
  (only while TV talks are open), the playoff field (12 -> 14) and international games (0 -> 2). Money items never go
  back once passed. A failed item waits two years (back next year if it missed narrowly); a changed item isn't
  proposed again for 5 seasons.
- **Your vote:** the ballot is a to-do when it's published; unset, your staff vote as an AI club would. In
  Commissioner mode you can overrule a result before it takes effect.
- **18+ games bring a second bye** and the season opens a week earlier if the playoffs would run past the calendar.
- **International games:** hosts volunteer (profit-minded owners more often), then a rotation; the cities are real
  ones with no team (Mexico City, Dublin, Frankfurt, Berlin, Barcelona, Sao Paulo). An international game counts as a
  long trip for both clubs, so the schedule never gives anyone back-to-back ones. Yours is a to-do; you may refuse one
  in four.
- **The league reacts:** analytics GMs adjust how they value positions first when a rule changes; schemes that win
  become fashionable (new head coaches lean to them, and defences to their counters); coaches from the champion's
  staff move up the interview lists, and a hot profile asks a bit more pay.
- **State of the League** at the awards: what changed, what it did to scoring, and the eras in the almanac.

**How it was checked**
- 11 new tests (`mgmt/tests/test_committee18.cpp`): the catalogue; proposals, the vote and the override; the extra
  game only during TV talks; the second bye and the dates; international games and the travel rule; analytics vs
  old-school GMs' value nudges; scheme trends; the report; your to-do; overrides both ways.
- Full check (541 tests pass, the known #62 probe may-fail only). 10-season league 0 FAIL; analytics soak 0 FAIL.
  10 seasons: 6 changes passed (international games, 14-team playoffs, 15-minute overtime, 17 games, holding 10
  yards, two-point from the 1), scoring 22.0, 1.4 international games a season, none breaking the travel rule.
- **The 20-season soak first read 1 FAIL**: 91 days in which 2045 rookie deals looked like 25 % raise breaches. Not
  M4's doing and no deal was wrong: minimum salaries follow the projected cap, a 2045 rookie's second year was set
  at a minimum projected with the coming TV jump, and the 10 December projection came in a little lower, so the
  checker saw a raise above 25 % that was really the minimum. The pro rule allows a raise up to the minimum: a year
  lifted to the minimum when signed is now marked and exempt (a test, rulebook 47). Committed on your word while
  the re-run of the tests and the 20-season soak was still going.
- **The re-run: 541 tests pass; 20-season soak 0 FAIL, 0 days with a violation.** It played differently from the
  first run, which led to a real bug: the same check runs when a contract is signed, so before the fix a draft held
  while a TV jump was projected refused most late-round rookie deals (in a 5-season run, 2031's draft signed 147 of
  262 picks; the rest went unsigned). Now every pick signs. Two runs of the same build match byte for byte, so the
  league is still repeatable.
- 20 seasons otherwise: 11 changes (5.5 a decade), scoring 23.0, 1.7 international games a season, longest title
  run 2. The regular season went 16 -> 17 -> 18 -> 19 games over the 20 seasons (a call below).
- **Watch: proposals drafted 1.6-1.8 a year** (2-4): once the money items pass they leave the list, so later years
  draft fewer.
- **Watch: one flip-back in 20 seasons** (the punt touchback to the 25 in 2037, back to the 20 in 2042): exactly 5
  seasons in force, on the counter's line.
- **Watch: the champion's scheme isn't copied more** (-0.2 to -0.9 points three seasons on; target 0-15). Schemes
  only change with a new head coach, about 5 a year, so a title moves few clubs inside three seasons.

**Calls for you**
- Games a season: the extra-game item can climb to 20 (each step only while TV talks are open). 19 games by year 20
  is a lot; cap it at 18 or keep it.
- The flip-back lock: 5 seasons (as now), or 6 so a change always gets a full 5 seasons before it can be reversed.

**For you to try**
- Run a franchise to the combine: the ballot to-do shows the 3 proposals and the commissioner's stance. Leave your
  vote to your staff or set it, then read the annual meeting's result and next season's State of the League.

## M5: #84 the spring league

**What changed for you**
- **A spring league, Continental Spring Football (CSF).** 8 fictional teams in US cities without an FLA team
  (San Antonio Marshals, Orlando Tides, Birmingham Furnace, Memphis Bluffs, Oklahoma City Rustlers, Salt Lake City
  Summit, Portland Loggers, Columbus Ironclads). It plays March to June, inside your offseason: rosters form a week
  after free agency opens, 10 weekly rounds from two weeks in, then semi-finals and a final, about 13 weeks before
  week 1. Results only: scores, standings and stat lines come from each player's ratings and role.
- **Who goes.** Unsigned free agents aged 33 or under, once they've waited for an FLA deal (three weeks, longer for
  better and money-minded players). Young players nearly always go; at 31, 1 in 4. Each picks the team where he'd
  start. Nobody is sent there, yours included.
- **He can leave any time.** A spring player is still a free agent: any FLA team (you too) can sign him through
  normal free agency; he leaves his spring team, and it's news. Only the undrafted-day roster fill (teams topping up
  to 90) leaves spring players alone until the final.
- **Why it matters to you:** a spring game helps a player grow like an FLA backup's snaps (late bloomers come from
  here); his tape raises what every team knows about him (at least 30 % + 2 a game, up to 50 %); you can put a pro
  scout on the league (scout job "spring"). AI teams do in week 4.
- **News:** a former first-rounder with a big week, each player who leaves for the FLA, the champion.
- **The Other leagues page** (export `springLeague`): standings, results with dates, leaders, the top FLA prospects
  (this spring's unsigned players by your scouts' read), champions and every player's spring line.
- **A new save's first offseason has no spring:** a new league starts with no free agents (measured: none), so the
  league starts in your second offseason.

**How it was checked**
- 5 tests: the teams and dates; who goes (wait and age); the results model; a new save's first spring is skipped;
  and a full second-year spring (286 players at the open, an FLA signing mid-spring leaves and is news, a pro scout
  lifts his team's reads 43 -> 47 %, about 20 points a team a game, a champion after 3 playoff games, the page).
- 3-season soak (rows "spring"): 327 players a spring; 58 signed mid-spring; 29 a season back in the FLA; 1 a
  season starting within 3 seasons. **Found and fixed:** the first run had 323 of 337 signed mid-spring, the
  undrafted-day roster fill taking them as camp bodies; the fill now waits for the final.
- Full check (the day loop changed): tests 547/547; analytics soak 0 FAIL (2194 games); 20-season and 10-season
  soaks 2 FAIL each, both spring rows: "players a spring" 391-405 over a 384 cap (the row counted everyone who played,
  replacements included: relabelled, band 250-480 since a real spring team uses 55-60 a season) and late bloomers
  32-40 a decade (starters 15-18 a season, watch). **Found and fixed:** both counted veterans who were FLA starters
  before they were cut, and bloomers counted 22-year-olds' ordinary growth; now a starter must never have started
  before his spring, and a bloomer must be 24+ at it. Two 8-season soaks (seeds 2027, 2031) after: 380 players a
  spring, 51 signed mid-spring, starters 7.5 / 6.6 a season (ok), bloomers 24+ 11.3 / 8.8 a decade (watch / ok),
  returns 88 / 84 a season (ok with the band at 20-100: real spring leagues send 70-100 a year to NFL deals). Other
  FAILs are the known short-run rows.

**Calls for you**
- The names (league and teams) are placeholders in `data/league/spring.json`; rename freely.

**For you to try**
- Run a franchise into its second offseason: League -> Other leagues once the UI has it; until then the export's
  `springLeague`. Sign a spring player you like mid-spring and watch him leave his spring team.

## M6: #23 league identity

**What it does** (rulebook 51)
- **The slot is the franchise.** `teams.json` is now slots (city, founding year, rival, character, the stadium's build)
  and identities (name, colours, logo, stadium name, logo concept). History, records, fans and the division stay with
  the slot; the save keeps each slot's identities by season, so the almanac shows who wore what when.
- **Logos:** a library of 42 two-colour placeholder marks; every shipped team has one.
- **Build your own team** (a setup option): any slot, your own city name, name, colours (checked against the
  division), a logo, the stadium's name, Continue or Relaunch, and "generate fresh" players and staff for your team.
- **Rebrand:** between the season's end and the draft, unveiled on draft day. $8M (2027 prices, growing with the
  price index) paid by the owner. Hardcore and core fans dip (more for an old identity with titles, more again within
  5 seasons, less with a good marketing director) and come back over about 2.5 seasons; casual, family and
  international fans like it; new jerseys sell (+12 %, then +6 %). A **throwback** to a former identity costs half,
  and hardcore fans like it.
- **AI rebrands:** about one every 12 seasons, from a hand-made pool of two names per city.
- **Name check:** every shipped name (FLA, spring league, AI pool) against current real-team nicknames in nine
  leagues and against each other. It caught the spring league's Oklahoma City Twisters (the FLA has the Kansas City
  Twisters); renamed with two near-misses: Memphis Pilots (MLB's old Seattle Pilots) and San Diego Harbormen (too
  close to Baltimore Harbormasters) -> Memphis Bluffs, Oklahoma City Rustlers, San Diego Tradewinds.
- **Saves:** rebrand, throwback and cancel are save commands; the build is part of the save.
- **A fix on the way:** a missed cash floor (#17) never reached the owner's books (it was added to the costs one line
  before the line that replaces them). It does now, with the rebrand cost.

**How it was checked**
- 5 tests: the shipped data and the name check; Build your own team (the checks, what it inherits, Relaunch, fresh
  players for your team only); a rebrand before the first draft (unveiled on draft day, the owner pays $8M, hardcore
  fans dip more than 10 points for an 81-year-old identity, casual fans rise, merchandise x1.12, news, the forecast in
  words); a season on (two thirds of the fans' dip left at the season's end, the to-do, a throwback restores the name
  at half the cost and hardcore fans like it, the save replays both); an AI pool rebrand and a built team's save.
- Full check: 552 tests pass (the known #62 probe may-fail only); the 20-season soak 0 FAIL; the analytics soak
  0 FAIL; the 10-season league 1 FAIL, the same poor-market facilities row as M3 (0 %, a call already with you).
  The brand rows (both runs agree to a decimal over their shared seasons): no slot-season without exactly one
  identity, no name failing the check, AI rebrands 0.5 a decade in 20 seasons (1.0 in 10). The soak's forced rebrand
  (New York -> Lamplighters, 2029): hardcore fans -11.8 points against the league in the first season, +6.4 by the
  third (watch: past the dip, the team's results carried them higher), merchandise x1.20. The one AI rebrand (New
  Orleans -> Brass, 2034): -15.5, then -5.0 by the third (watch, on the line), merchandise x0.99 (watch: a losing
  season ate the bump). Single clubs, so team results move them; watches, not fails.

**Calls for you**
- The rebrand numbers (cost, the fans' dip and recovery, the merchandise bump, how often AI clubs rebrand) are
  placeholders in `data/business/business.json` ("rebrand").
- The AI pool's names, colours and logos (`data/league/identity-pool.json`) and the 42 logo marks are placeholders.
- The three renamed spring teams.

**For you to try**
- In the export: `franchise.json` -> `identities` (every club's identities by season) and `brand` (your Brand view:
  cost, the fans' forecast in words, past identities for a throwback). The UI session builds the Brand view and setup
  step 4 from these.

## Before the merge: the spring late-bloomer fix and the decisions wired into the game (2026-12-04)

**What changed**
- **Spring late bloomers (#84, rulebook 50):** the soak counted 31 a decade (band 2-10). The definition is tightened
  (your call): a spring player counts only if he hadn't started before, started in the league within 3 seasons of his
  spring year, was at least the bloom age then, and gained the bloom amount *beyond what a typical player of his age
  gained* over the same seasons. Each new league year keeps every player's age and overall for that comparison
  (`data/league/spring.json` "bloomWindow": 3).
- **Groups 9-10's decisions are game commands:** from the game (the prototype, and the UI and Unreal later) you can
  move budget between areas, ask the owner for more (and take his counter), talk to the owner, swap a goal at the
  camp check-in, take a sponsor offer, start a facility upgrade or renovation, vote on the committee's ballot,
  override a vote in commissioner mode, and refuse a game abroad. Each is saved, and a save replays it on its day.
- **Your club is now yours in the game:** the game session never told the league which club you run, so about 80
  "your club only" checks across 29 files treated it as an AI club (the AI owner used your camp swap, the director
  picked your sponsor, your ballot vote wasn't counted, trade offers to you weren't routed to you, the AI decided your
  staff firings, your seat never started). The session now marks your club when the league begins and when you
  choose a team.

**How it was checked**
- The bloomer fix's full check: the 20-season soak 0 FAIL, late bloomers 2.0 a decade (band 2-10), the other spring
  rows unchanged; the analytics soak 0 FAIL.
- A new test plays each decision for your club in one league year, saves, reloads, and finds the same players and
  the same budget, sponsor, facilities, owner and committee views: 7 of 7 decisions acted (the camp swap reached your
  owner, who refused this time; before the fix the AI had already used it).
- With your club marked: 475 of 475 fast tests pass, and a league year walked through Continue in the prototype
  (43 stops, 74 s, no stall).

**Still open**
- If your seat is lost (fired) the league clears your club; the game session keeps acting for the old club until a
  new job is wired into the session (the seat's job offers are not yet session commands).
