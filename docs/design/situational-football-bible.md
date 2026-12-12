# The Situational Football and Play-calling Bible (bible 5; [index](bibles-index.md))

How players and coaches act by down, distance, field position, score and clock, and how the AI picks plays (#177).

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled. **Reshaped to the bible layout 2026-12-10.**

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- Down and distance, field position, the red zone. *Stub.*
- **Score and clock:** two-minute, end of half, timeouts, kneels and spikes. *Stub.*
- Fourth down and two-point decisions. *Stub.*
- **Play-calling:** how AI coaches pick plays and build the game plan. *Stub.*
- Weather, momentum and fatigue as situations. *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date. Items captured before 2026-12-10 sit under Rules until their branch's review sorts them.

### Terms

- None captured yet.

### Rules

- Audit proposals/hidden-mechanics-audit-2026-12-08.md section A11 (call tables, the defense call sheet, the fourth-down grid, the clock, overtime, coach game day).
- 00-systems #177 notes: the AI hurries up in Q2 under 2:00 even when ahead (Rob 2026-12-09); the coach's game-management blunder; press or off by matchup.
- Backlog (00-systems): #143 situation-adjusted effects, #147 AI play-calling from the data, #155 calling thresholds, #176 hard rules review.
- **To review (Rob 2026-12-11, open questions to settle in this bible):**
  - #155 placeholder sizes for #97's play-caller in-game reads, tuned to +1.5 to +3 points a game?

### Measures

- None captured yet.

### Proposed from outside research (2026-12-11)

Outside research for the bibles, added 2026-12-11 (gap-fill pass folded in the same day). Every entry here is `[Proposed]`: drafted for review, not ruled, and it changes no Locked or existing text. One line per entry: definition, aliases, the game name it matches, and the sources the researcher fetched and read. The full entry (components, what it beats and loses to) is in the linked research file. Where a list said "match pending", the game match was done here by name against the code read and needs a check.

#### Pace and tempo ([full research](research/bible-proposals/08-motion-presnap-pace.md))

- **Huddle (normal tempo)** [Proposed] The offense gathers, usually in a tight circle led by the QB, to hear the play call and snap count, then breaks to the line. Aliases: huddle, circular huddle, typewriter huddle; Gailey's "first gear". In game: "normal (huddle)". Sources: https://en.wikipedia.org/wiki/Huddle, https://bleacherreport.com/articles/1650439-the-xs-and-os-of-a-nfl-no-huddle-attack
- **No-huddle** [Proposed] The offense skips or shortens the huddle and calls plays at the line, by signals or radio, at any point in a game. Aliases: HUNH (hurry-up no-huddle), K-Gun (Bills' 1990s version), Gailey's "second gear". In game: new. Sources: https://en.wikipedia.org/wiki/No-huddle_offense, https://bleacherreport.com/articles/1650439-the-xs-and-os-of-a-nfl-no-huddle-attack
- **Hurry-up** [Proposed] An umbrella term for any style that avoids delays between plays; its two forms are the no-huddle and the two-minute drill. Aliases: hurry-up offense, up-tempo, Gailey's "third gear" ("hurry-hurry offense"). In game: "hurry-up". Sources: https://en.wikipedia.org/wiki/No-huddle_offense, https://bleacherreport.com/articles/1650439-the-xs-and-os-of-a-nfl-no-huddle-attack
- **Two-minute drill** [Proposed] Late-half hurry-up that limits huddles and favors plays that stop the clock. Aliases: two-minute offense. In game: new (close to "hurry-up"). Sources: https://bleacherreport.com/articles/2504050-nfl-101-introducing-the-basics-of-the-two-minute-offense, https://en.wikipedia.org/wiki/No-huddle_offense
- **One-word calls** [Proposed] A single word (or sideline picture) tells the whole offense the formation, play, protection and more. Aliases: one-word play calls, "fast-break attack" (Patriots). In game: new. Sources: https://nfl.com/news/new-england-patriots-using-complex-no-huddle-offense-0ap1000000078818, https://blogs.usafootball.com/blog/6606/how-to-create-pre-snap-advantages-using-tempo, https://bleacherreport.com/articles/1650439-the-xs-and-os-of-a-nfl-no-huddle-attack
- **Sugar huddle** [Proposed] A huddle right next to the line: linemen stand with their backs to the line about two yards off it, then break and quick-snap. Aliases: "fire alarm" (USA Football). In game: new. Sources: https://blogs.usafootball.com/blog/5357/how-auburn-university-s-sugar-huddle-befuddles-defenses-and-why-it-s-easy-to-install-in-your-game-plan, https://blogs.usafootball.com/blog/6606/how-to-create-pre-snap-advantages-using-tempo
- **Check-with-me** [Proposed] No play is called at first; the QB goes to the line, runs a cadence, and then the offense looks to the sideline for the play after seeing the defense's alignment. Aliases: check with me, "look to the sideline". In game: new. Sources: https://blogs.usafootball.com/blog/6606/how-to-create-pre-snap-advantages-using-tempo, https://en.wikipedia.org/wiki/No-huddle_offense
- **Fake check-with-me** [Proposed] The offense uses a fake count and looks to the sideline as if checking, then snaps quickly. Aliases: fake check. In game: new. Sources: https://blogs.usafootball.com/blog/6606/how-to-create-pre-snap-advantages-using-tempo
- **Repeat (tempo)** [Proposed] Run the same play again right away, sometimes with the formation flipped. Aliases: repeat; "Go-Go-Go" (same vertical play three times with fresh receivers). In game: new. Sources: https://blogs.usafootball.com/blog/6606/how-to-create-pre-snap-advantages-using-tempo
- **Four-minute offense** [Proposed] Fourth-quarter game management when protecting a lead: keep the ball, run the clock and move the chains. Aliases: four-minute drill, "grind the clock". In game: close to "burn / milk". Sources: https://bleacherreport.com/articles/2512405-nfl-101-introducing-the-basics-of-the-four-minute-offense
- **Burn the clock (play-clock bleed)** [Proposed] The leading team uses as much time as possible: snaps late in the play clock and keeps the ball in bounds and live. Aliases: burn clock, run out the clock, timewasting; "milk the clock" is common speech but no fetched page used it. In game: "burn / milk". Sources: https://en.wikipedia.org/wiki/Clock_management
- **Kneel (kill the clock)** [Proposed] The QB takes the snap and kneels to end the play while the clock keeps running. Aliases: quarterback kneel, kneel-down, taking a knee, victory formation. In game: new. Sources: https://en.wikipedia.org/wiki/Clock_management
- **Spike (clock the ball)** [Proposed] The QB throws the ball into the ground right after the snap to stop the clock, giving up a down. Aliases: spike, clock it; fake spike. In game: new ---. Sources: https://en.wikipedia.org/wiki/Clock_management, https://bleacherreport.com/articles/2504050-nfl-101-introducing-the-basics-of-the-two-minute-offense

#### Play kinds ([full research](research/bible-proposals/12-tackling-schemes-playcalling.md))

- **Pass play** [Proposed] A play from scrimmage built around a forward pass. Aliases: passing play, dropback. In game: pass. Sources: https://en.wikipedia.org/wiki/Football_play, https://en.wikipedia.org/wiki/Run_defense, https://en.wikipedia.org/wiki/Two-minute_drill
- **Run play** [Proposed] A play from scrimmage where the ball is handed off or kept and carried. Aliases: running play, rush. In game: run. Sources: https://en.wikipedia.org/wiki/Run_defense, https://bleacherreport.com/articles/2512405-nfl-101-introducing-the-basics-of-the-four-minute-offense
- **Scramble** [Proposed] On a called pass, the QB runs from the pocket to avoid a sack. Aliases: QB scramble. In game: scramble (a result, listed as a play kind; see Nonstandard). Sources: https://en.wikipedia.org/wiki/Hut!
- **Sack** [Proposed] Tackling a ball carrier who intends to throw a forward pass, at or behind the line of scrimmage. Aliases: QB sack. In game: sack (a result; see Nonstandard). Sources: https://en.wikipedia.org/wiki/Hut!, https://en.wikipedia.org/wiki/Tackle_(football_move)
- **Kneel (victory formation)** [Proposed] The QB takes the snap and immediately kneels, downing the ball and running clock with almost no fumble risk. Aliases: quarterback kneel, take a knee, kneel-down, victory formation. In game: kneel. Sources: https://en.wikipedia.org/wiki/Quarterback_kneel, https://en.wikipedia.org/wiki/Hut!
- **Spike** [Proposed] The QB throws the ball straight into the ground to stop the clock. Aliases: clock-stop spike. In game: spike. Sources: https://operations.nfl.com/the-rules/nfl-video-rulebook/intentional-grounding, https://en.wikipedia.org/wiki/Hut!, https://en.wikipedia.org/wiki/Two-minute_drill, https://en.wikipedia.org/wiki/Fake_spike (Research filled or corrected 2026-12-11.)
- **Punt** [Proposed] The punter catches a long snap and kicks the ball away, giving possession to the other team. Aliases: punt play. In game: punt. Sources: https://en.wikipedia.org/wiki/Punt_(gridiron_football), https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/, https://en.wikipedia.org/wiki/Football_play, https://en.wikipedia.org/wiki/Run_defense (Research filled or corrected 2026-12-11.)
- **Field goal** [Proposed] Three points for place- or drop-kicking the ball through the goal from the field of play. Aliases: FG. In game: field goal. Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/, https://en.wikipedia.org/wiki/Hut!, https://en.wikipedia.org/wiki/Football_play
- **Extra point (PAT kick)** [Proposed] After a touchdown, a one-point kick through the uprights. Aliases: PAT, point after, try. In game: extra point. Sources: https://en.wikipedia.org/wiki/Conversion_(gridiron_football), https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/
- **Two-point try** [Proposed] After a touchdown, one scrimmage play from the 2-yard line (NFL) worth two points if it reaches the end zone. Aliases: two-point conversion, going for two. In game: two-point try. Sources: https://en.wikipedia.org/wiki/Conversion_(gridiron_football), https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/, https://global.espn.com/nfl/story/_/id/33059528/nfl-game-management-cheat-sheet-punt-go-kick-field-goal-fourth-downs-plus-2-point-conversion-recommendations
- **Kickoff** [Proposed] The kick that starts each half and follows a touchdown or field goal. Aliases: free kick. In game: kickoff. Sources: https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/, https://en.wikipedia.org/wiki/Run_defense, https://en.wikipedia.org/wiki/Football_play
- **Onside kick** [Proposed] A short kickoff the kicking team tries to recover itself. Aliases: onside, declared onside kick. In game: onside kick. Sources: https://static.www.nfl.com/image/upload/fl_attachment/league/tqivdkzt9mu6wdgsh1ku.pdf, https://operations.nfl.com/the-rules/nfl-rulebook/index.html, https://en.wikipedia.org/wiki/Hut!, https://en.wikipedia.org/wiki/Run_defense (Research filled or corrected 2026-12-11.)
- **Fake punt** [Proposed] A run or pass from punt formation. Aliases: fake. In game: fake, fake punt. Sources: https://en.wikipedia.org/wiki/Fake_punt, https://en.wikipedia.org/wiki/Run_defense
- **Fake field goal** [Proposed] A run or pass from field-goal formation, usually by the holder. Aliases: fake FG, fake kick. In game: fake, fake FG. Sources: https://en.wikipedia.org/wiki/Fake_field_goal, https://en.wikipedia.org/wiki/Run_defense
- **No play (replayed down)** [Proposed] A snap that doesn't count as a down: the down is replayed after a pre-snap dead-ball foul or offsetting fouls. Aliases: down replayed, dead-ball foul, offsetting fouls. In game: no play. Sources: https://en.wikipedia.org/wiki/Illegal_contact, https://static.www.nfl.com/image/upload/fl_attachment/league/tqivdkzt9mu6wdgsh1ku.pdf, https://operations.nfl.com/the-rules/nfl-rulebook/index.html (Research filled or corrected 2026-12-11.)

#### Down-and-distance situations ([full research](research/bible-proposals/12-tackling-schemes-playcalling.md))

- **First down (1st and 10)** [Proposed] The first of four downs to gain 10 yards; also the result of gaining the line to gain. Aliases: first down, 1st and 10, new set of downs. In game: first_down. Sources: https://en.wikipedia.org/wiki/4th-and-1, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/
- **Short yardage** [Proposed] A down with only a yard or so to go, where a run is usually called and defenses stack the line. Aliases: and short, and inches. In game: short_yardage. Sources: https://en.wikipedia.org/wiki/4th-and-1, https://en.wikipedia.org/wiki/Run_defense, https://en.wikipedia.org/wiki/West_Coast_offense
- **Third and short** [Proposed] Third down with about 1–3 yards to go. Aliases: 3rd and short. In game: third_short. Sources: https://www.pff.com/news/nfl-top-offenses-third-down-2024, https://www.sharpfootballanalysis.com/analysis/nfl-teams-throw-past-sticks-third-down/
- **Third and medium** [Proposed] Third down with about 4–6 yards to go. Aliases: 3rd and medium. In game: third_medium. Sources: https://www.pff.com/news/nfl-top-offenses-third-down-2024, https://www.sharpfootballanalysis.com/analysis/nfl-teams-throw-past-sticks-third-down/
- **Third and long** [Proposed] Third down with 7 or more yards (PFF) or 8+ (Sharp) to go. Aliases: 3rd and long, "and long". In game: third_long. Sources: https://www.pff.com/news/nfl-top-offenses-third-down-2024, https://www.sharpfootballanalysis.com/analysis/nfl-teams-throw-past-sticks-third-down/, https://en.wikipedia.org/wiki/Zone_blitz
- **Red zone** [Proposed] The area between the defense's 20-yard line and its goal line. Aliases: inside the 20. In game: red_zone. Sources: https://en.wikipedia.org/wiki/Hut!, https://en.wikipedia.org/wiki/Air_Coryell
- **Goal line / goal-to-go** [Proposed] When the goal line is closer than 10 yards, it becomes the line to gain ("1st and goal"). Aliases: and goal, goal-to-go, goal line. In game: goal_line. Sources: https://en.wikipedia.org/wiki/4th-and-1, https://en.wikipedia.org/wiki/Hut!, https://playfootball.nfl.com/tackle/youth-and-high-school-tackle-football-glossary/
- **Two-minute (two-minute drill)** [Proposed] Clock-management mode late in a half, usually after the two-minute warning, by a tied or trailing team. Aliases: two-minute drill, hurry-up, two-minute offense. In game: two_minute. Sources: https://en.wikipedia.org/wiki/Two-minute_drill, https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/
- **Four-minute offense** [Proposed] Late fourth-quarter ball-control mode to protect a lead by running and staying in bounds. Aliases: four-minute, ball control, milk the clock. In game: new (pairs with the game's "burn / milk" pace mode in 08). Sources: https://bleacherreport.com/articles/2512405-nfl-101-introducing-the-basics-of-the-four-minute-offense
- **Backed up (coming out)** [Proposed] Offense starting near its own goal line, where a safety or a punt from the end zone is the risk. Aliases: backed up, backed-up offense. "Coming out" wasn't used in the page read. In game: backed_up. Sources: https://www.americanfootball.ie/?p=257, https://www.si.com/ifl/2017/03/24/salt-lake-screaming-eagles-playcalling-goalpost (Research filled or corrected 2026-12-11.)
- **Any (no situation filter)** [Proposed] Game wildcard meaning a play is legal in every situation. Not a football term. In game: any (see Nonstandard). Sources: https://en.wikipedia.org/wiki/4th-and-1 (situations it stands in for)

#### Fourth-down decisions ([full research](research/bible-proposals/12-tackling-schemes-playcalling.md))

- **Go for it** [Proposed] Running a play on fourth down to gain the line to gain instead of kicking. Failure is a turnover on downs at that spot. Aliases: go, keep the offense on. In game: go. Sources: https://en.wikipedia.org/wiki/4th-and-1, https://global.espn.com/nfl/story/_/id/33059528/nfl-game-management-cheat-sheet-punt-go-kick-field-goal-fourth-downs-plus-2-point-conversion-recommendations, https://en.wikipedia.org/wiki/Run_defense
- **Punt (fourth-down choice)** [Proposed] The safe choice when a first down is unlikely and a field goal is out of range. Aliases: kick it away. In game: punt. Sources: https://en.wikipedia.org/wiki/Run_defense, https://www.nfl.com/news/introducing-the-next-gen-stats-decision-guide-a-new-analytics-tool-for-fourth-do
- **Field goal (fourth-down choice)** [Proposed] Attempting three points when the kicker is in range. Aliases: kick the field goal. In game: field goal. Sources: https://www.nfl.com/news/introducing-the-next-gen-stats-decision-guide-a-new-analytics-tool-for-fourth-do, https://en.wikipedia.org/wiki/Run_defense
- **Fourth-down decision charts (analytics)** [Proposed] Win-probability models that compare go, punt and kick, weighted by conversion and make odds. Aliases: 4th-down bot, decision guide, go-for-it chart, cheat sheet. In game: new (fake FG / fake punt are matched above under Play kinds) ---. Sources: https://global.espn.com/nfl/story/_/id/33059528/nfl-game-management-cheat-sheet-punt-go-kick-field-goal-fourth-downs-plus-2-point-conversion-recommendations, https://www.nfl.com/news/introducing-the-next-gen-stats-decision-guide-a-new-analytics-tool-for-fourth-do

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Offense, Defense and Special Teams (the plays), Rules of the Game (the clock), Staff and Front Office (coach tendencies). Pointed to from: Sim Bridge, 3D Gameday.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-09: created as a stub (00-systems #197).
- 2026-12-10: reshaped to the bible layout (Rob).
