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

## M4: #18 changes between seasons

**The catalogue file.** The brief names `rules/committee.json`, but every `.json` in `data/rules/` is read as a rules
preset (`rule_presets`), so it is `data/league/committee.json` (beside the league office's file).

**What's votable today.** Rob's rule: only what the engine reads. Of the engine-read keys, the ones that are real
rule debates: the two-point spot (2 -> 1; the engine's line is a whole yard), defensive holding yards (5 -> 10, the
"illegal contact emphasis" row: the engine has no separate illegal contact foul), offensive pass interference yards,
the punt touchback spot (25 is a real proposal; kickoffs aren't read), regular-season overtime length. Plus the
schedule items management reads: games, the playoff field, international games (a new rules key,
`leagueAndCap.internationalGames`, 0 in both presets). Not in: kickoff style and touchback, onside rules, overtime
format, PAT distance, roughing, safety rules, replay, roster sizes, play clock: the engine doesn't read them (rule 39).
So **no safety items exist yet**: the commissioner's safety lean has nothing to act on; the injury, kick-return,
replay and "dominant tactic" triggers wait for those rules. Timeouts and quarter length are read but have no trigger
and no real debate: left out.

**Triggers from what exists.** Game results carry scores only (the soak's placeholder engine), so the triggers are
league scoring (two-season points a team-game against 23, band 20-26) and ties (for overtime). Strength: every 3
points from 23 = 1. Routine interest 0.2 and a little noise so there is always a list (2-4 a year), and the
committee's own read moves year to year.

**Scoring needs to move for the loop to mean anything.** The placeholder engine plays a fixed 22 points, so nothing
would ever trigger and no change would ever show. Two additions, placeholder only: an era drift (sd 0.5 a season,
pulled back 15 % a year: about +-1 point over time) and each change in force moving scoring by its catalogue
estimate. Ties scale with overtime's length. With the 11v11 sim neither applies: the rules play.

**The vote's terms.** #18 lists the terms (roster and scheme at the affected roles, the head coach's Aggression, the
dynasty, the stance, owner motive, noise) without numbers. A club's "interest" in a scoring change is its own scoring
lean: the points in its games last season over the league's (offence-heavy clubs like more scoring). A status-quo
pull (-0.3), a shared mood of the room per proposal (sd 0.3: some items carry the room, most don't) and a 3/4 bar
aim at 3-8 passed a decade from 2-4 proposals a year; the soak checks it (a first pull of -0.55 passed nothing: the
best item got 17 of 24 votes).
Revenue items: owners like money (+0.35), profit owners more.

**Cooldowns.** "A failed proposal waits 2 years": skips the next two meetings. "Narrowly" = within a tenth of the
clubs of passing: back next year, +0.3. "Flip-backs rare": a changed item isn't proposed again for 5 seasons (either
way), which makes a flip-back inside 5 seasons impossible; the soak row stays as the check.

**Ratchets.** Revenue items (extra game, playoff field, international games) are never proposed back. No safety
items exist to ratchet.

**Your vote.** Unset = your staff vote as an AI club (the same terms). The vote happens on the meeting day whether or
not you looked at the ballot (a to-do at publication). Override: only this league year's votes, before they take
effect; the reverse patch is scheduled for the same season (it wins the merge).

**Second bye and dates.** At 18+ games the league's bye count goes to 2 and the bye window ends at the 3rd-last week
(32 teams x 2 byes need more than the 10-week window at 6 a week). The calendar's season end is fixed in the data
(a month before the new league year); a season long enough to push its playoffs past it opens a week earlier per
week. Only a 19-20-game season does today.

**International games.** "Volunteers, then rotation": an AI club volunteers with 15 % (+10 % per point of owner
motive toward Profit), your club only by the rotation. Hosts are North American clubs (the 4 European clubs' home games
already count). The pool is real cities with no league team (data). The travel rule ("no back-to-back transatlantic
trips") was an away-trip rule; an international game counts as a trip for both clubs, and the schedule check reads
it. The league's fee "roughly covers" the gate: the host's gate is counted as usual. Refusal reasons are free text
(the brief's examples: a stadium opening, a playoff race); AI clubs don't refuse. **The 11v11 engine has no neutral
site** (Part S): a simmed international game still has a home side.

**AI value nudges.** On the trade and roster valuation's position factor (the AI's own value), per club, not the
market table (`market.json` topShare is league-wide; a per-club factor lets analytics GMs move first). "Analytics" =
#44's analytics scale 11+. The measured effect is the league's scoring change in the rule's first season against the
season before (noisy: one season), rescaling the nudge 0-2; items with no scoring estimate keep their nudge.

**Scheme trends.** A team's scheme changes only with a new head coach (group 8), so the trend works through his pick:
a weight x exp(3 x hot), hot = the family's two-season win share - 0.5 with the champion's games doubled; newly
generated coaches' main family uses the same weights (they "learned what wins"). Counters: the table in
`schemes.json` from 09-counters (offence families mapped to our defensive families by my reading). Role demand by
scheme share (#9) is **not built**: the market is league-wide and a scheme-to-role table doesn't exist yet.

**Carousel fashion.** Profile = side (his last coordinator job) and age (under 45). A successful hire: 55 %+ win
share since, or a title. Champions' staff: +1 in every club's read (the read ranks who gets interviewed first).

**The report and the almanac.** The State of the League report's data is kept per season (`committee.reports`); the
almanac's eras are runs of seasons with the same voted rules (from the rules history). The UI pages are Part U.

## M5: #84 the spring league

**Name and teams.** "Continental Spring Football" (CSF), fictional and checked against real spring leagues past and
present (no XFL / USFL / UFL / AAF / WLAF / "The Spring League" names, none of their team names). Twelve candidate cities
in data; the first 8 whose city no FLA team uses make the league, so a config with other cities still gets 8.

**Dates.** "Starts with free agency": rosters form a week after the new league year, games two weeks after it. 10
regular weeks + 2 playoff weeks put the final about 13 weeks before week 1 (the proposal's "about 12").

**Who goes.** "A few weeks unsigned": 21 days. "His ask": the player knows himself, so his true overall stands for
what he could ask (4 extra days a point above 62), plus up to 14 days for a high financial ambition. "By age": a
table, rolled once a spring per player (a fixed draw, so passing the same week twice doesn't roll again). "Where he'd
start": the team where he'd be highest on the depth chart at his group, then the emptiest. Only open roster spots:
nobody is bumped. Kickers and punters only (no long snappers); fullbacks don't go (no FB spot in the results model).
When he became a free agent: his last release / waive / undrafted tx in the past year, else the new league year if
he was paid last season, else long ago. A player released, re-signed elsewhere and then out of contract at the new
league year reads as released (eligible sooner); rare and harmless (he still faces the age chance).

**The first spring.** A new save has no free agents at all in its first offseason (measured: 0 at the open), so a
spring needs 150 free agents aged 33 or under when rosters form; in practice it starts in the second offseason.

**Camp bodies.** The undrafted-day fill (AI teams to 90 from any young free agent) took 323 of 337 spring players a
spring in the first soak: the league emptied mid-season. "Leave any time through normal free agency" is kept for the
market (value and need), but the bulk fill skips players on a spring roster until the final: 58 a spring then sign
mid-spring.

**Status.** Spring players stay `FreeAgent` with no FLA team; the spring roster is a separate list. That's what makes
"leave any time through normal free agency" free: every FA path (the market, the late market, tryouts, emergency
lists, the offseason fill) already sees them. No spring contract, salary or injuries (results only).

**Results.** Drive-based scores (11 drives, touchdown / field goal / nothing) so the scores look like football and
the touchdowns can be handed to the stat lines. Unit = mean overall of the starters by group (true ratings: it's
the league's own result, not a team's read).

**Growth "like an FLA backup's".** A spring starter's game adds 0.35 of an FLA starter's game to his role's ratings
(10-12 spring games, about a quarter of an FLA starter's season, a typical FLA backup's). Backups a quarter of that.

**Tape.** As a public floor (every team sees the league's games): 30 + 2 a game, at most 50 (an FLA backup's floor is
40, a young starter's 50-80). It lasts the league year (the new league year's fall-back then applies as usual).

**AI scouting.** Every AI team with a funded pro scout makes one `spring` job in week 4 (automatic, behind its own
jobs in the queue). Their GM's philosophy works through the existing free-agent value and need (#44); no separate
spring-signing logic.

**Soak definitions.** "Return": on an FLA roster at the next new league year, or played FLA games in the season after
his spring. "Starter": 8+ FLA starts in a season, within 3 seasons of his first spring, and never 8+ starts in a
season before it (a cut veteran who went to the spring and won his job back isn't the spring league's doing; counting
them gave 15-18 a season). "Late bloomer": 24 or older at his spring, never a starter before it, later an FLA starter
and 8+ overall above his first spring (at any age it was 17-21 a decade: a 22-year-old undrafted rookie's +8 is
ordinary growth, not a late bloom). Counted at the next new league year, so a run's first season shows
none.

## M6: #23 league identity

- **Data shape.** One `teams.json` with two lists (`slots`, `identities`) rather than two files: one loader, and the
  configs keep naming slots by the same ids. The club's character line ("Glamour flagship ...") stays with the slot
  (it is the franchise's, 05 S8: identity is earned) and is renamed `character` in the data; `Team::identity` still
  holds it. The stadium's build (roof, surface, capacity, naming) is the slot's; its local name is the identity's.
- **Logos.** No logo art existed (01: two-colour placeholder SVGs). 42 simple marks drawn as 100 x 100 SVG paths in
  the primary and secondary colours, one matched to each shipped team's concept.
- **Colour check.** 01 1b keeps colours distinct within a division but gives no measure. Primary-to-primary plus
  secondary-to-secondary RGB distance under 100 is a clash (the shipped divisions' closest pair is 139); primary and
  secondary under 100 apart can't be told apart (the shipped lowest is 128). Primaries alone were too strict (New York
  and Philadelphia are 36 apart).
- **Fans.** A rebrand moves satisfaction at once and also pulls the fans' satisfaction targets by the same amount,
  fading in a straight line over 900 days (about 2.5 seasons), so fans come back on the proposal's "2-3 seasons"
  instead of in the few weeks the weekly pull would give. Core fans get half of the old-identity extra. Fairweather
  and corporate fans don't react (the proposal names the others).
- **Merchandise.** The bump multiplies the whole merchandise line (the proposal: casual and international buy the new
  jerseys; they are the bulk of it).
- **Throwback effects.** Hardcore +6, core +2, the rest small; the bump half a rebrand's.
- **When the cost is paid.** On draft day (the unveiling), not when it is started, so a cancelled rebrand costs
  nothing. It counts in that league year's operating costs.
- **A rebrand before a never-worn identity's first season** (a built team rebranded before its first draft) replaces
  it rather than leaving an era with no season.
- **AI rebrands.** 0.08 a season league-wide (one every 12.5 seasons, inside "10-15"); only a club whose identity is
  15+ seasons old; a pool name its city hasn't worn and no club wears now. They never happen to your club.
- **Blocklist scope.** Current NFL, NBA, MLB, NHL, MLS, WNBA, NWSL, CFL and UFL nicknames, without case or a trailing
  "s". Defunct and minor-league names are not blocked (the research rated them Minor); London Swans stays (design 01
  kept it). Shipped names must also differ from each other, which the spring league's Twisters broke.
- **The soak's rebrand.** `league` makes its first team rebrand in year 3 by default (`--rebrand-year`), from the AI
  pool, so every 20-season run checks the rows.
- **Not built:** the set history display (waits for the history loader, stage 5-6); the Brand view and setup screens
  (UI session); alternates and city swaps (after v1).
