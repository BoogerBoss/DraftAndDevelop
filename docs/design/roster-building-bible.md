# The Roster Building Bible (bible 10; [index](bibles-index.md))

How rosters are put together and what players are worth.

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled. **Reshaped to the bible layout 2026-12-10.**

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- **Value:** what a player or pick is worth to each team, seen through fog. *Stub.*
- **Contracts and Cap:** what a deal is and the cap rules it must follow. *Stub.*
- **Trades and Transactions:** trades, waivers, cuts, the practice squad, tags. *Stub.*
- **Free Agency:** the market and how a player picks a team. *Stub.*
- **Draft and Scouting:** class generation, scouting, the board, the draft. *Stub.*
- **AI Front Offices:** how AI teams build and run their rosters. *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date. Items captured before 2026-12-10 sit under Rules until their branch's review sorts them.

### Terms

- None captured yet.

### Rules

- Audit proposals/hidden-mechanics-audit-2026-12-08.md sections B2, B3.
- Conflicts to review (audit Q9, not Locked in a bible): PPE 60% vs 35%; comp-pick cancellation; exclusive tag basis; the June 1 tender; the 48th OL spot; the counter-offer's players.
- Backlog (00-systems): #62 trade logic, #69 player valuation, #86 trade history, #109/#156 AI draft, #111/#159 scouting staff, #145 unused valuation keys, #146 the bad-contract dump hole, #161 slot values.
- Counter-offers in trades are picks only; the 48th roster spot (nothing uses it); the June 1 tender goes to every unsigned 80+ (reported by Tweaks and fixes, F19, 2026-12-09: rule-like code with no ruling).
- **To review (Rob 2026-12-11, open questions to settle in this bible):**
  - #153 forced depth review: a to-do or a blocking stop? Staff fill the spot by kickoff? Only one in-game second chart (up 21+ in the 4th)?
  - #156 keep #109's built AI draft placeholders (need cap 3, settled-position penalty, repeat-pick penalty by round, 2-point cliff, age 0.1 a year from 22) as starting values?
  - #159 a hard cap of 6 college plus 2 pro scouts?
  - #160 add college stat lines for prospects so the board's production bias works? If no, drop the production bias for good?
  - #161 a position's value: its slots averaged by snaps, or its most valuable slot?
  - #162 a "Starter" contract term: forced onto the chart, or a promise only? Same rule as #7/#40's Role promise?
  - **One definitive roster-minimum table** (Rob 2026-12-12, overnight Q5): two tables exist today and disagree -
    data/depth charts.json `staffMinimums` (the staff's chart: Edge 4, LB 5, no FB) and data/roster policy.json
    `minimumByGroup` (the AI's roster: Edge 3, LB 4, FB 1). Settle one table here, with its values, for both readers.
    **Tight ends and fullbacks: 3-4 in total** (Rob 2026-12-12; #114's "TE and FB 3-4"). Today's minimums are TE 3
    plus FB 1 = 4, already the top of that range: settle with the table. A group at its minimum is an odd move, except
    fullbacks and specialists (Rob 2026-12-12: correct).
  - **The depth chart, defined in full here** (Rob 2026-12-12: "we will fully define depth chart there"). Start with
    this bug: on a game day the head coach is meant to cover your injured starters "from your order" (depth.h; Rob
    2026-12-07), but the code doesn't move your #2 up. In `build_depth_chart` (mgmt/src/depth.cpp) your order becomes
    pins at their old ranks, the hurt starter is left out, and a pin is only placed once the list reaches its rank, so
    the #2's rank-1 pin waits while the spot is empty. The spot is then filled as an Auto pick (the staff's best grade,
    with the incumbent margin, the young-player bonus and the rookie wait), and only then does your #2 go in behind.
    Usually the pick is your #2, but not always. The same holds for AI clubs' pins. Home's starters panel (Q7, mgmt/m2
    3af3b0a) shows your #2 starting, so the two can differ. Not fixed: settle the rule here first (does the next man in
    your order start, or does the head coach pick?), then fix the code to match.
  - #114 cut-down keeps 3 special teamers in total, not one each of K, P and LS (week-1 teams short a long snapper, punter or kicker): fixed by #114 point 2, position ranges.
- **Draft grades** (#76) (Rob 2026-12-12): define fully here. The hindsight slot curve (what each pick slot is expected to
  produce) reads #72 measured value today; should it read #69 league worth? (M12.)
- **Cap style** (#115) (Rob 2026-12-12): #115's target "cap styles stay stable per team (about 3x apart)" names no measure.
  To be decided here: what a team's cap style is, then its target.
- **Pro scouts' hit window** (#111 M26) (Rob 2026-12-12): a pro scout's read counts as a hit when the player's
  measured value lands within .35 on the log ratio of what was expected (about 0.7x to 1.4x). Decide here whether that
  window is right, tighter or looser.

### Measures

- **Cut-down, waiver and trade targets** (Rob 2026-12-12): #114's targets live only in the proposal and the soak. Each season,
  league-wide: that year's draft picks cut at the final cut-down about 15-25 (rounds 1-4 almost never, round 6 about
  15%, round 7 about 25%; more than half the teams cut none) - measured 68; waiver claims at the cut-down about 25-35
  - measured 185; QBs about 2.4 a team, none with 1, about 1 team a year with 4 - measured about 11 with 4+; one each
  of K, P and LS (about 5 teams kept two healthy kickers); lopsided settled trades under about 20% (#86) - measured
  0.8 (80%). Settle each target here.

### Proposed from outside research (2026-12-11)

Outside research for the bibles, added 2026-12-11 (gap-fill pass folded in the same day). Every entry here is `[Proposed]`: drafted for review, not ruled, and it changes no Locked or existing text. One line per entry: definition, aliases, the game name it matches, and the sources the researcher fetched and read. The full entry (components, what it beats and loses to) is in the linked research file. Where a list said "match pending", the game match was done here by name against the code read and needs a check.

#### Quarterback archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Pocket passer** [Proposed] A QB who stays inside the protection and wins with arm strength, accuracy and pocket presence. Aliases: pocket QB, statue (slang, not sourced). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Pocket_passer
- **Dual-threat quarterback** [Proposed] A QB with the skills and build to run as well as pass; more common since the 2010s. Aliases: dual-threat, running QB. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Quarterback, https://en.wikipedia.org/wiki/Pocket_passer, https://en.wikipedia.org/wiki/Read_option
- **Mobile / scrambling quarterback** [Proposed] A QB who leaves the pocket when it breaks down to buy time, avoid sacks or run, without being a designed-run QB. Aliases: scrambler, mobile QB. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Quarterback, https://en.wikipedia.org/wiki/Pocket_passer
- **Game manager** [Proposed] A QB with modest passing numbers who keeps mistakes (interceptions, fumbles) low and lets the run game and defense win. Aliases: game-manager QB, caretaker (not sourced). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Game_manager, https://bleacherreport.com/articles/1429865-the-nfl-quarterback-spectrum-analyzing-the-various-models-for-success (Research filled or corrected 2026-12-11.)
- **Gunslinger** [Proposed] A very confident QB who attempts risky throws, including "willingly throwing into tight windows", producing both big mistakes and spectacular plays. Aliases: riverboat gambler (not sourced). In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://bleacherreport.com/articles/1429865-the-nfl-quarterback-spectrum-analyzing-the-various-models-for-success (Research filled or corrected 2026-12-11.)

#### Running back archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Power back** [Proposed] A bigger, stronger back who runs through tacklers, mostly straight ahead. Aliases: bruiser, downhill back, big back. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Running_back
- **Scatback** [Proposed] A small, quick, elusive runner who dodges tacklers. Aliases: scat back, speed back, elusive back. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Running_back
- **Receiving / third-down back** [Proposed] A back skilled at catching passes and pass blocking, used often on third and long. Aliases: third-down back, passing-down back, receiving back. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Running_back
- **Change-of-pace back** [Proposed] A back in a committee who takes the snaps the featured back doesn't. Aliases: committee back, RB2. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Running_back
- **Fullback** [Proposed] A back who mainly lead-blocks for the ball carrier and runs mostly in short yardage. Aliases: FB, lead blocker. In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://en.wikipedia.org/wiki/Running_back

#### Wide receiver archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Possession receiver** [Proposed] A receiver with good hands, prized for crossing routes over the middle and converting third downs. Aliases: chain mover, possession WR. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Wide_receiver
- **Deep threat** [Proposed] An especially fast receiver seen as a threat to go deep. Aliases: burner, field stretcher, speed receiver. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Wide_receiver
- **Slot receiver** [Proposed] A receiver lined up between the tackle and split end (or TE and flanker), catching passes over the middle. Aliases: slot, Y/SB/SR in some systems. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Wide_receiver, https://www.pff.com/news/pro-pff-signature-statistics-a-glossary
- **Split end (X)** [Proposed] The receiver farthest from the center on their side, on the line of scrimmage. Aliases: X, SE. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Wide_receiver
- **Flanker (Z)** [Proposed] A receiver a yard or so off the line, usually on the TE's side. Aliases: Z, FL. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Wide_receiver
- **Red-zone target** [Proposed] A receiver used as a prime scoring target inside the opponent's 20; often the one who wins contested catches. Aliases: red-zone threat, contested-catch receiver. In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://en.wikipedia.org/wiki/Wide_receiver, https://www.pff.com/news/pro-ranking-the-nfls-top-receivers-in-contested-catch-situations

#### Tight end archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Blocking tight end** [Proposed] A TE who specializes in run blocking; in some systems acts as a sixth offensive lineman and rarely runs routes. Aliases: inline TE, Y (see "Y and F tight ends"), sixth lineman. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Tight_end (Research filled or corrected 2026-12-11.)
- **Receiving tight end** [Proposed] A TE with better pass-catching skills, used in passing situations to create size mismatches on defensive backs. Aliases: pass-catching TE. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Tight_end
- **Move / hybrid tight end** [Proposed] A TE with near-receiver speed and bigger size who lines up wide, in the slot, in a stance or in motion. Aliases: hybrid TE, "joker" (Jon Gruden's term), move TE, F (see "Y and F tight ends"). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Tight_end (Research filled or corrected 2026-12-11.)
- **Y and F tight ends (letter names)** [Proposed] Playbook letters for two TE jobs. The Y is the in-line TE who blocks at the point of attack and works underneath; the F is the formation-adjusting receiver who moves to the slot or wide. Aliases: Y = in-line / point-of-attack TE; F = matchup / flex TE (also used for a slot player or second TE). In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://rememberthetightends.substack.com/p/the-different-worlds-of-the-y-and, https://www.the33rdteam.com/?p=7516 (Research filled or corrected 2026-12-11.)

#### Defensive line and edge archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Edge rusher** [Proposed] A pass-rushing defensive end or outside linebacker aligned just outside the offensive tackles. Aliases: edge, edge defender, pass-rush end. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Edge_rusher, https://en.wikipedia.org/wiki/Defensive_end
- **Speed-rush vs. run-stopping end** [Proposed] Ends built for speed are used to rush the QB; ends built for size close their gap against the run. Aliases: speed rusher, crashing end, 9-technique (4-3 right end); run-stopping end, stand-up/waiting end, power end, 6/7-technique (4-3 left end). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Defensive_end, https://www.pff.com/news/defensive-line-techniques-the-prototypes (Research filled or corrected 2026-12-11.)
- **3-4 defensive end** [Proposed] A larger end in a three-man front, used mainly as a run stopper; often an undersized tackle. Aliases: 3-4 end, five-technique, 5-tech. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Defensive_end, https://www.pff.com/news/defensive-line-techniques-the-prototypes (Research filled or corrected 2026-12-11.)
- **Nose tackle** [Proposed] In a 3-4, the lone tackle head-up on the center (0-technique) who holds the point and draws double teams; in a 4-3, a lighter, quicker player who shoots the A gap. Aliases: nose, NT, 0-technique (3-4), 1-technique (4-3). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Defensive_tackle, https://www.pff.com/news/defensive-line-techniques-the-prototypes (Research filled or corrected 2026-12-11.)
- **3-technique tackle** [Proposed] A leaner, quicker DT aligned on the weak side who penetrates to disrupt the backfield. Aliases: 3-tech, under tackle. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Defensive_tackle, https://www.pff.com/news/defensive-line-techniques-the-prototypes (Research filled or corrected 2026-12-11.)
- **Run-stopping defensive tackle** [Proposed] A tackle whose job is to hold the point of attack and absorb double teams. Aliases: run stuffer, space eater. In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://en.wikipedia.org/wiki/Defensive_tackle

#### Linebacker archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Middle linebacker (Mike)** [Proposed] The center linebacker who usually relays the defensive call and often leads in tackles. Aliases: Mike, MLB, "quarterback of the defense". In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Linebacker
- **Strongside linebacker (Sam)** [Proposed] The linebacker across from the tight end, usually the strongest, often tasked with the running back. Aliases: Sam, SLB. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Linebacker
- **Weakside linebacker (Will)** [Proposed] The fastest of the three, often dropping into coverage and pursuing from the backside. Aliases: Will, WLB. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Linebacker
- **Coverage linebacker** [Proposed] A smaller, faster linebacker who excels in pass coverage. Aliases: cover backer, (3-4) smaller inside linebacker. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Linebacker
- **Run-stopping linebacker** [Proposed] A linebacker better able to take on offensive linemen against the run. Aliases: run stuffer ("thumper" common but not found in a fetched source). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Linebacker
- **Rush linebacker (3-4 OLB / Buck)** [Proposed] A stand-up defensive end in a 3-4 whose first job is to rush the passer. Aliases: Buck, Jack, Joker, Bandit, 3-4 outside linebacker. In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://en.wikipedia.org/wiki/Linebacker, https://en.wikipedia.org/wiki/Edge_rusher

#### Cornerback archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Press corner** [Proposed] A corner who jams receivers within five yards of the line in man coverage to disrupt timing. Aliases: press-man corner, bump-and-run corner. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Cornerback, https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019, https://www.dummies.com/article/home-auto-hobbies/sports-recreation/fantasy-sports/fantasy-football/tricks-and-techniques-of-a-football-secondary-186738
- **Zone corner** [Proposed] A corner who defends an assigned area rather than a man, reading the QB to break on throws. Aliases: deep zone corner, off corner. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Cornerback, https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019
- **Lockdown corner** [Proposed] A corner who covers so well that QBs avoid throwing at them. Aliases: shutdown corner (common usage), CB1. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Cornerback
- **Slot corner (nickelback)** [Proposed] The fifth DB in nickel, covering the slot; tackles in the open field and sometimes blitzes. Aliases: nickel, nickelback, slot CB, Star (Nick Saban's name for the nickel). In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://en.wikipedia.org/wiki/Nickelback_(American_football), https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019, https://throwdeeppublishing.com/blogs/news/nick-saban-s-alabama-pass-coverages, https://www.footballstudyhall.com/2015/10/22/9592092/dime-packages-and-blueblood-privilege-Alabama-Tide-defense-Saban-Michigan-Harbaugh (Research filled or corrected 2026-12-11.)

#### Safety archetypes ([full research](research/bible-proposals/16b-player-archetypes.md))

- **Free safety / single-high (ball hawk)** [Proposed] The deep safety who watches the play develop and follows the ball; most likely to intercept. Aliases: centerfielder, single-high safety, ball-hawk safety, post safety. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Safety_(gridiron_football_position), https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019, https://www.nfl.com/_amp/top-10-nfl-ballhawks-in-2021-kevin-byard-trevon-diggs-among-those-making-plays
- **Strong / box safety** [Proposed] A bigger safety who plays nearer the line to help against the run and covers TEs and backs; part linebacker, part safety. Aliases: box safety, strong safety, SS, in-the-box safety, space-backer, "D" (Alabama). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://en.wikipedia.org/wiki/Safety_(gridiron_football_position), https://www.footballstudyhall.com/2015/7/2/8883483/the-return-of-the-classic-box-safety-roy-williams-kansas-state-alabama, https://www.footballstudyhall.com/2015/10/22/9592092/dime-packages-and-blueblood-privilege-Alabama-Tide-defense-Saban-Michigan-Harbaugh, https://sportsfanfocus.com/what-is-a-box-safety-in-football/, https://bleacherreport.com/articles/1686933-how-do-scouts-break-down-nfl-safety-prospects (Research filled or corrected 2026-12-11.)
- **Split-field safety** [Proposed] A safety who only has to cover their own side of the field (PFF prototype Eddie Jackson). Aliases: two-high safety, half-field safety. In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019
- **Versatile safety** [Proposed] A safety who can play in the slot, in the box and at single-high (PFF prototypes Derwin James, Jamal Adams). Aliases: do-everything safety, chess piece (not sourced). In game: game list not printed (players/positions.json) — needs a re-read. Sources: https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019
- **Big nickel / dime linebacker** [Proposed] A DB with "the ball skills of a top corner with the size of a linebacker" who plays a linebacker spot in sub packages. Aliases: big nickel, safety-linebacker hybrid, dimebacker, Money (Nick Saban's name for the dime player; "money backer"). In game: game list not printed (players/positions.json) — needs a re-read ---. Sources: https://www.pff.com/news/pro-the-nfls-prototypical-defensive-backs-for-each-secondary-position-heading-into-2019, https://throwdeeppublishing.com/blogs/news/nick-saban-s-alabama-pass-coverages, https://www.footballstudyhall.com/2015/10/22/9592092/dime-packages-and-blueblood-privilege-Alabama-Tide-defense-Saban-Michigan-Harbaugh (Research filled or corrected 2026-12-11.)

#### Open questions from the research

- Game names the research flags as nonstandard ([16b-player-archetypes.md](research/bible-proposals/16b-player-archetypes.md)); nothing renamed:
  - None checked: the game's archetype names (players/positions.json) weren't printed. Re-read that file and match each name to the entries above.
- Uncertain items (not sourced, or sources disagree): see the Uncertain section of [16b-player-archetypes.md](research/bible-proposals/16b-player-archetypes.md).

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Person (value inputs), Knowledge and Fog, League and World (cap rules). Pointed to from: Staff and Front Office, Owner, Business and Fans.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-09: created as a stub (00-systems #197).
- 2026-12-10: reshaped to the bible layout (Rob).
- 2026-12-12: the depth chart to be defined in full here, starting with the game-day cover bug (Rob).
