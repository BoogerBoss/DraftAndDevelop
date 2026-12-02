# Group 10 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group9-10-build-brief.md` (group 10 from "Group 10 build brief").
Choices: `mgmt-group10-inferences.md`. Branch `mgmt/group9-10`, after group 9 (fc4a455)._

| Step | State |
|---|---|
| M1 timeline and rules by season | Built; tests green; full check 0 FAIL (20-season soak, 10-season league, analytics soak); watch set unchanged from group 9 |
| M2 #17 cap changes | Next |
| M3 #83 league office | - |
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
