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

## M2: #17 cap changes

**One module.** `cap_economy.h/.cpp` holds the model's draws (pure functions, so the soak runs 50 seasons x 20 seeds
of the model alone), the league's state (`World::capEco`: year types and growth parts per season, the price index,
TV money's factor, the TV deal, each club's staff range) and the December / cap day / daily steps.

**When things are drawn.** The year type and base growth for next season are drawn in December (hidden); the public
range is that type's band plus any signed TV jump, +-1.5 points for the local term (unknown until the books close).
The local term and the exact cap come on cap day (after the season's books close: `season_end` is 30 days before
the new league year, cap day 18). So the range shows roughly what kind of year it is before cap day names it.

**What `league_cap` returns for a season not announced.** The December range's midpoint once there is one; before
that the last cap grown at the expected base growth (4.8 %, the year types' mean), plus a signed deal's jump, or the
expected jump (about 11 %) in the season after the running deal ends. It moves in December and on cap day; every
caller already treated future caps as estimates (the old model also changed s+2 a year ahead).

**The save's running deal.** 1-8 seasons left; its length is drawn too (at least the seasons left). With 1 season
left the next deal was agreed before the save (logged at the start); with 2 left talks open at once. Talks otherwise
open at the new league year before the deal's last season; on 1 October the signing day is drawn, anywhere from
then to the day before cap day.

**Odds shifters.** Fan confidence (league mean over the last 3 seasons, 62+ up, under 45 down), international fans
(8 %+ of the fan mix up) and 18+ games a season (up). Each step moves 30 % of each category's weight one category.

**TV money and the price index.** `revenueGrowth` (6 % a year on every money figure) is gone: prices follow the
index (each season's base growth, so about 4.8 % on average), and TV money also rises by each new deal's jump x 1.3
(TV is about three quarters of revenue), so league revenue keeps pace with the cap (about 6 %). Seasons before the
save keep 6 %. The owner's profit check used TV money that never grew with prices; it now reads that season's TV
money (a fix met on the way).

**The local term's revenue.** League local revenue = each club's revenue less its TV money (tickets, suites,
concessions, merchandise, playoffs), against the index's growth over the same two seasons.

**Planning.** `planning_cap(team, season)`: exact once announced; else the staff range at the GM's aggression
(1 = its low end, 20 = its midpoint, straight line between); before December the staff narrow the wide public range
the same way. `next_cap_budget` (every re-sign and extension check, the user's too) and the cap planner's seasons
1-3 read it. Outlook words (flat / normal / big) come from the staff's midpoint growth, and a signed TV jump reads big.

**AI behaviour (#17 "AI teams").** Built through tools that exist:
- Flat ahead: front-load with the whole spare room (useShare 1.0 vs 0.8). "Fewer restructures and void years" and
  "cut an ageing contract a year early" come from the cap planner reading tighter later caps (it prices moves by how
  tight those seasons are); no separate rule.
- Big year or a TV jump next season (or the one after): core extensions x1.5 likely.
- Raises: the projected (public) cap growth over the deal's years, 0-15 %; the win-now / rebuilder tilt isn't
  built (contract shapes already vary by GM bets).
- Players: shorter (-1 year, ambition 12+) before a jump in the next two seasons; longer (+1, ambition 9 or less)
  before a projected flat year.
- The floor: in a block's last season an AI club that would miss front-loads the gap (bounded by its room). The
  existing room extensions already react to falling behind pace.

**The floor.** The shortfall is still paid to the players (that's the rule), but booked to the owner (that season's
operations, outside the budget's areas) and not to the club's cash for the new block (the old code counted it as
new-block cash, which made the next floor easier). Money standing: -2 a point of the block's caps short (at least
-1, at most -12). Guardrail 3 (the owner's Players floor covers the cap floor) already existed (#49). Guardrail 4
(Plan mode) reads the same tracker when Plan mode shows the cap (data in the export now). The to-do comes at each new
league year in the block's last two seasons when not On track.

**Soak targets read as built.** "3 of a kind in a row rare (under 2 % of runs)": read as a 3rd flat or big year in a
row, as a share of seasons (3 normal years in a row are the usual climb). "No two consecutive seasons with the same
growth to 0.1 %": with continuous draws, about 1 % of pairs land in the same 0.1 % (ok up to 3 %, fail at 10 %; the
old model was 100 %). **The growth's spread is about 5.2 points**, above #17's 3-5: the TV jumps (16-28 % once in a
while) alone give most of it. Left as #17's numbers and a watch; a call for Rob (smaller blockbusters, or a wider
target).

**Repeat tags (found in M2's check).** With the cap growing about 5 % instead of 6 %, repeat tags (+20 %, then +44 % a
year, and the count follows the player through trades) reached 60 % of the cap: the AI tag check read only next
season's room. Rob's rule of 2026-11-21 ("tagged when the tag is at most tagMultiplier x his market value",
negotiation.json) was in the data but no longer read since #40 A3 priced tags. Now applied: a premium star's tag at
most 1.6x his market value in the club's eyes; another star's at most 1.25x (`starRetention.limitMultiplier`, the
re-sign limit: the inference). The user's own tags are unchanged.

## M3: #83 the league office

**The commissioner as a person.** Built like #42's agents (the person layer's shape): a name from the name pools,
age, the 9 personality traits and a mind (consistency, clutch, learning). His **Consistency is his mind's
consistency**; Strictness is his own 1-20 (no player trait fits it). Words come from a ladder in `office.json`.
He's in `World::office`, not the staff list (he works for no club).

**18 and 19 professionalism.** The approved curve gives x0.1 at 17 and x0 at 20; "smooth between" would leave 18-19 a
sliver, but the soak check says no 18+ player ever has an incident. The curve has a point at 18 = 0.

**Smooth between.** Log-linear between positive points (the points fall roughly by a constant factor: 36, 20, 10,
5), linear into the zero.

**Offseason weeks.** The weekly tick (`development_day`) on days the calendar calls offseason or postseason; every
team's rostered players at half rate. Playoff teams' game weeks roll after their games as before; teams out of the
playoffs don't roll until the season is over (the calendar's postseason) - a small gap, left.

**Rulings.** "Strictness picks the point, history and heat push it, consistency adds noise" as one sum: strictness
spans 0.15-0.85 of the range; each earlier league incident +0.2 (at most +0.4); heat up to +0.2; noise sd 0.35
(erratic) to 0.05 (consistent). Conduct's 1-3 games: each a third of the range. **The substance ladder stays fixed
by offence** (it's a policy, not a judgment); **the recreational fine became a range** ($25,000-$75,000 around the old
$50,000) so it has a point to pick. **Heat:** #55 isn't built; the player's public profile (news.cpp: contract share,
Pro Bowls, All-Pro, starting role, QB) stands in, full at 20 (a starter on a 10 % deal with a couple of Pro Bowls).

**Who commits a flagrant foul.** Was weighted 20 - professionalism (a 20 at a sliver); now the curve, so a 20 never.
How often a team has one (a quarter of games) is unchanged.

**Owners' approval.** The brief names what lowers it (unpopular rulings, falling revenue, a long tenure) without
numbers. Unpopular = a ruling more than 0.3 of the range from where the owners expected it (the same sum without
the noise), so an erratic commissioner is the unpopular one; double on a high-profile player. Falling revenue =
league revenue grew less than the price index (needs the business layer; with it Off, never). The vote: each owner
votes with a chance from approval; a profit-driven owner (motive 13+) is likelier while revenue falls. Survived:
+12 approval.

**Ballot hook.** `office_ballot(items)` takes M4's proposals with a score and a safety flag; returns the top 3 with a
stance. M4 fills the scores from its triggers.

**Where you see it.** `leagueOffice` in `franchise.json` (the card's data). The almanac isn't built; the eras list is
its data. Rulings on your players: a `league_ruling` to-do; commissioner news (new, retired, a vote): `league` FYI.
