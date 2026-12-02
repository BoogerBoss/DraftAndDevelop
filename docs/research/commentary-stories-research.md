# What real broadcasts talk about (#110, more stories)

Rob asked (2026-11-29): research more things that make sense to say and that real broadcasts say. This lists what a
pro football broadcast talks about beyond the play, checks each against what the game already knows, and ranks what
to build next. The first batch (records, streaks, the matchup, quarterbacks' and players' season lines, last game,
late stakes) is built: `data/commentary/56-stories.json`. Group 1 (the game's numbers, `57-numbers.json`), group 2
(injuries and roster firsts, `58-roster.json`) and groups 3-5 (the league around the game, `59-league.json`) are built
too, and so are the season highs and back from injury (game logs, 2026-11-30); what's left is in the #110 proposal's
build status.

## How broadcasts use stories (what the research says)

- **Prepared, then mostly unused.** Crews build storylines in the production meetings before the game (the
  coaches' keys, injuries, who's hot), from 15 to 20 pages of notes. Joe Buck puts about a tenth of his notes on
  air; another announcer put it at 15 to 20 percent. **For the booth:** have many stories ready and tell few, the
  ones that fit the moment. That's the shape we built: the booth picks, and most stories go unsaid.
- **Less room than it used to have.** Kevin Harlan says replays, graphics and ads have squeezed out between-play
  conversation. Silence is fine (Buck: let the crowd carry a big moment). **For the booth:** stories belong in the
  dead time (drive starts, after scores, quarter breaks, halftime), never over the action.
- **Who says what.** Play-by-play gives down, distance, the clock, the ball carrier and the tackler. The analyst
  explains, and waits for the play to end. Prepared material fills slow stretches: researched stats, a question to
  the partner, a look back at an earlier play. Save some good material for later in the game (Vin Scully's advice).
- **The graphics are the stats.** What's on a broadcast's screen gets said too: third-down conversions, red-zone
  trips, drive summaries, the distance to the line to gain, run/pass and blitz probabilities (ESPN's Next Gen
  altcasts). Buck: a third-down stat is on the score bug before he says it.
- **League notes.** The league and the teams send out weekly notes: milestones within reach, records, active
  streaks, series history, coach against coach. These are a broadcast's raw material.
- **Games.** NBA 2K records 40 to 50 hours a season with each commentator, more than a quarter of a million lines in
  all, and repetition still shows. Madden added more than 70 storylines to franchise mode in Madden 25, but its
  commentary was panned. Reviewers say a few well-written crews beat many thin ones. **For us:** fewer stories,
  told well and true, rather than lines that repeat.

## The list, against what the game knows

Ease: **built** (nothing new to add), **now** (the data exists, only the booth and lines need work), **small**
(the data needs a little work in management or the booth), **later** (another system has to exist first).

### 1. The game's own numbers (every game, no league needed)
| What they say | Example (ours) | Ease |
|---|---|---|
| Third-down conversions | "Freedom are three of nine on third down." | now (the booth's records) |
| Red-zone trips and touchdowns | "Two trips inside the twenty, two field goals." | now |
| Turnover margin, points off turnovers | "Fourteen points off turnovers today." | now |
| Time of possession | "They've had it for almost twenty minutes this half." | now |
| Penalties | "That's their eighth flag today." | now |
| Team rushing and passing totals | "Over a hundred and fifty yards on the ground as a team." | now |
| Scoring runs | "Twenty-one straight points for the Skyline." | now |
| A player against his own season | "He's already past his season average." / "a season high" | small (needs his game log) |
| Timeouts left late | "Two timeouts left for the Chrome." | now (on the record) |
| The kicker before a long try | "Forty-eight yards. He's been good from this range all year." | now (season fg_made_by bands) |
| End-of-quarter and halftime summaries | the leaders and the key numbers | built in part (the leaders); now for team stats |

**Why first:** it works in every game, tuning games included, and it's the biggest help to the 72% quiet share.
Broadcasts lean on these hardest.

### 2. Injuries (public reports only)
| What they say | Example | Ease |
|---|---|---|
| Who's out today | "Freedom are without their top receiver, Eze, out with a hamstring." | now (InjuryReportLine: designation, body part) |
| Questionable but playing | "Rutland was questionable with an ankle. He's out there." | now (`played`, designation) |
| Back from injury | "His first game back after five weeks out." | small (games missed from the injured list) |
| Hurt during the game, his status | "He's being looked at in the medical tent." | later (#93 in-game injuries, approved, not built) |

Fog: only the designation, the body part and the public timeline, never his real chance to play.

### 3. Roster moves and firsts
| What they say | Example | Ease |
|---|---|---|
| First game for a new team | "His first game for the Freedom since the trade." | now (Transaction log: kind, day) |
| A backup's first start | "Making his first career start at quarterback." | small (starts from box scores) |
| A big contract just signed | "Just signed his extension this week." | now (Transaction / contracts) |
| A rookie's first game | "His first game as a pro." | now (rookie, games 0) |
| Where he was drafted | "The third overall pick in April." | now (PlayerFile: draftPick, draftYear) |
| Facing his old team | built (revenge) | built |

### 4. League ranks, leaders, milestones
| What they say | Example | Ease |
|---|---|---|
| Unit ranks | "The league's best run defense, about eighty yards a game allowed." | small (rank teams from the box scores) |
| League leaders | "He leads the league with twelve sacks." | small (rank players' season lines) |
| Milestones within reach | "Forty yards from a thousand on the season." | small |
| A milestone reached live | "That's a thousand yards on the season for him." | small (season line + this game) |
| Career milestones | "His hundredth career touchdown pass." | small (seasonStats across seasons) |
| Franchise and league records | "A franchise record for sacks in a season." | small (needs the history kept per team) |
| Power rankings | "The media have them third in the league." | now (PowerWeek) |

### 5. Around the league
| What they say | Example | Ease |
|---|---|---|
| Other scores at quarter breaks | "Elsewhere, the Comets lead the Pilots at the half." | small (the other games play at the same time on management's workers; the 3D game needs their results passed in) |
| The division race today | "The Monarchs lost earlier, so a win puts the Skyline alone in first." | small |
| After the game, in the standings | "With the win, Freedom go to ten and oh, two games clear." | now |
| Clinching and elimination | "A win clinches the division." | small (scenarios from the standings; a simple version: clinch only when nobody can catch them) |

### 6. Coaches
| What they say | Example | Ease |
|---|---|---|
| The head coaches by name | "Coach Marlow's group..." | now (Staff: first, last, role) |
| A first-year coach | "In his first season here." | small (staff history) |
| Coach against his old team | "He was their coordinator two years ago." | small |
| His record, coach against coach | "He's four and one against this staff." | small |
| Fourth-down and clock decisions | built in part (`going_for_it`); the analyst's view of the call | now |

Fog: a coach's hidden traits stay hidden. "Hot seat" talk only from public news or rumours (owner standing is
private).

### 7. The place and the week
| What they say | Example | Ease |
|---|---|---|
| The stadium, roof, surface, crowd | "A sellout here today, the roof is closed." | now (Stadium; GateRecord attendance) |
| Altitude | "The thin air can wear on a visiting team." | now (the altitude rule exists) |
| Travel | "A long trip for the Founders, across three time zones." | now (League distance) |
| Rest | "Coming off their bye." / "a short week" | small (from the schedule) |
| Weather | "Snow coming down in the fourth." | later (no weather in the sim) |

### 8. People's ties
| What they say | Example | Ease |
|---|---|---|
| A hometown game | "He grew up twenty minutes from here." | now (hometown vs the home city) |
| College teammates on both sides | "He and Eze were teammates at Ohio Central." | now (college) |
| Former teammates | "They were teammates in Boston two years ago." | now (SeasonLine history) |

### 9. The analyst's keys
| What they say | Example | Ease |
|---|---|---|
| Keys to the game before kickoff | "If the Skyline can run the ball, they keep that offense off the field." | small (from the unit ranks) |
| Coming back to them | "Remember the key: they've run for a hundred and forty." | small |
| Momentum | "You can feel the momentum swinging." | later (#90 momentum, approved, not built) |

## What to build next (recommended order)

1. **The game's own numbers** (section 1): third downs, red zone, turnovers, penalties, time of possession, scoring
   runs, timeouts, the kicker's range; and team stats at quarter breaks and halftime. Every game gains, tuning
   included, and it eats into the quiet share most.
2. **Injuries and roster firsts** (sections 2 and 3): who's out or playing hurt, debuts after a trade or signing,
   first starts, draft position. The data is all there and public.
3. **Ranks, leaders and milestones** (section 4): unit ranks, league leaders, milestones within reach and reached
   live. Needs a small league-wide table from the box scores.
4. **The standings around the game** (section 5): other scores at quarter breaks, what this result does to the
   race, clinching. Needs the other games' results handed to the 3D match.
5. **Coaches, the place, ties, keys** (sections 6 to 9): good colour, cheap one by one.
6. **Later, with their systems:** in-game injuries (#93), momentum (#90), weather, awards beyond the Pro Bowl
   (MVP races).

Rules for all of it, same as now: public knowledge only (fog), spotted yardage, each story once a game (season
memory where it would repeat every week), told in the dead time, and silence when nothing fits.

## Sources
- [NFL.com: Calling the Game](https://www.nfl.com/news/sidelines/calling-the-game) (prep, the 15 to 20 pages of notes)
- [Sports Illustrated: what NFL viewers don't see](https://www.si.com/nfl/2016/01/26/nfl-fox-television-broadcast-nfc-title-game-behind-scenes)
- [Times Union: behind the scenes at an NFL telecast](https://www.timesunion.com/sports/article/Behind-the-scenes-at-an-NFL-telecast-2206956.php) (Buck's ~10 percent)
- [Fox Sports: behind the scenes with Fox's NFL crew](https://www.foxsports.com/stories/nfl/behind-scenes-foxs-nfl-crew-long-haul-great-game)
- [Fox News: how Tom Brady and the crew tell stories with graphics](https://www.foxnews.com/sports/behind-scenes-foxs-nfl-crew-how-tom-brady-team-tell-stories-graphics)
- [ESPN Front Row: how the MNF graphics team adds to the broadcast](https://espnpressroom.com/feature/how-the-monday-night-football-graphics-teams-adds-to-the-viewing-experience/)
- [Sports Video Group: ESPN's MNF Playbook with Next Gen Stats](https://www.sportsvideo.org/2025/12/22/espn-takes-data-driven-storytelling-to-new-heights-with-mnf-playbook-with-next-gen-stats-nfl-altcasts)
- [The Ringer: NBC's Green Zone](https://www.theringer.com/2018/09/06/nfl/nbc-green-zone-eagles-falcons-first-down)
- [NFL Research: milestones, records and numbers to watch](https://www.nfl.com/news/series/nfl-research-news); [2024 kickoff guide](https://edge-operations.nfl.com/media/2c1hiep0/2024-kickoff-guide.pdf)
- [Awful Announcing: Joe Buck on silence](https://awfulannouncing.com/espn/joe-buck-presses-young-broadcasters-have-confidence-not-talk.html); [Kevin Harlan on conversation space](https://awfulannouncing.com/nfl/kevin-harlan-good-conversation-space-broadcast-harder-to-find.html)
- [Calling the game (play-by-play and analyst roles)](https://www.oocities.org/jleahy142002/calling_the_game.htm); [JEA: announcing tips](https://jea.org/digital-media/tips-for-announcing-live-sports-remotes/); [STAA: play-by-play tips](https://staatalent.com/great-play-by-play/)
- [NPR: realistic commentary in video games](https://www.npr.org/sections/alltechconsidered/2013/11/18/245974844/calling-the-shots-realistic-commentary-heightens-video-games) (2K's quarter of a million lines); [GamesRadar: NBA 2K14, 50+ hours a year](https://gamesradar.com/nba-2k14-50-hours-fresh-commentary-every-year)
- [EA: Madden 25 franchise and presentation](https://ea.com/games/madden-nfl/madden-nfl-25/news/gridiron-notes-madden-25-franchise-and-presentation); [Dot Esports: Madden 25 review](https://dotesports.com/?p=1314044)
