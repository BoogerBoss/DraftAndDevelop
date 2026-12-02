# Group 10 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group9-10-build-brief.md` (group 10 from "Group 10 build brief").
Choices: `mgmt-group10-inferences.md`. Branch `mgmt/group9-10`, after group 9 (fc4a455)._

| Step | State |
|---|---|
| M1 timeline and rules by season | Built; tests green; full check 0 FAIL (20-season soak, 10-season league, analytics soak); watch set unchanged from group 9 |
| M2 #17 cap changes | Built; tests green; full check 0 FAIL in the 10-season league and analytics soak, 20-season soak 0 FAIL but one soak-bookkeeping row (fixed, below) |
| M3 #83 league office | Next |
| M4 #18 votes | - |
| M5 #84 spring league | - |
| M6 #23 identity | - |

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
  snap). Rulebook section 39 lists them.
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
