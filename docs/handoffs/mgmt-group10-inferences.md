# Group 10: what the build inferred

_Management build session, from 2026-12-01 (Rob: "Do 9 then 10 / Then merge"). Each milestone lists the calls the
brief and proposals left open and how the code answers them. Built on `mgmt/group9-10` after group 9._

## M1: the timeline and rules by season

**One timeline, in the world.** `World::timeline` is a list of `LeagueEvent {season, day, kind, text, data}`
(`league_timeline.h`). Kinds today: `annual_meeting`, `cap_projection`, `cap_day`, `black_monday`, `rule_change`
(when a change is scheduled), `rules_in_force` (when it takes effect). Later milestones add their own kinds (TV
deals, proposals and votes, rebrands, spring-league dates). Each event also counts in the soak by kind (`tl:<kind>`).

**Calendar days.** The brief gives pro timing without dates; `year.json` sets:
- `annual_meeting`: league year + 17 days (late March);
- `december_projection`: 10 December;
- `cap_day`: 18 days before the next league year (late February).
The projection and cap day both read `league_cap(s+1)` as it stands; M2 makes the projection a range and cap day the
exact figure (#17 section 5).

**Rules by season as patches.** The league keeps its first rules (`rulesBase`) and one patch per season
(`rulesPatches`), in a preset's shape and merged the same way as `extends`. `rules_for_season(s)` = base + every
patch up to s. Scheduling a change validates the merged rules before it's accepted (unknown keys, the schema,
1-20 games, the bye window). A second change for the same season merges into its patch. A change applies at
`begin_league_year`, before the schedule, and the diff is kept (`rulesChanged`) and logged.

**The hand-off to the engine.** The brief asks that only rules the engine reads be votable. The engine's
`fsim::Rules` is filled from the league's rules in `sim_bridge.cpp` `sim_rules`, starting from the engine's own
defaults so an unmapped field keeps today's value. Mapped: 18 settings (timing, overtime lengths, yards to gain,
punt touchback, scoring, two-point spot, five penalties) plus `seasonGames` (the schedule). Not mapped, so not
votable: play clock (the engine never reads it), kickoff touchback (the engine always plays the 35), overtime
format, PAT distance, onside kick, downs. `league_game_setup` in `sim_team.h` (tests only) is left as it was.

**Classic pro's kickoff touchback (25) differs from the engine (35).** Left alone: matching it would change every
Classic game and the tuning behind them. Noted in the rulebook; a call for Rob if votes on kickoffs are wanted.

**Modern pro: 17 games.** The preset said 16 while its description says modern; set to 17 to match the pro game.
Classic pro stays 16. The 8-team test leagues keep their own 14.

**Save versions.** `kSaveVersion` 2. `migrate_save` walks a save forward one version at a time (1 -> 2 needs nothing:
the timeline rebuilds as the journal replays). A save newer than the build is refused with "a save from a newer
version".
