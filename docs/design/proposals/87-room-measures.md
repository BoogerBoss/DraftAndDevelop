# #87 The room's measures: chemistry, buy-in and voices (group 7)

_Status: **approved by Rob 2026-11-22/23, all points settled.** Read with the
group 7 overview (`group7-locker-room-overview.md`). Designed from scratch at Rob's request ("easy to understand
but has some depth"). It replaces the built team chemistry number, the QB–WR and O-line bonuses, today's buy-in
formula and the hierarchy formula and counts. **Morale itself is kept as built for now and still needs its own pass
(see the last section).** Every number is a placeholder to tune and test._

## The shape
Three measures, each answering one question, each moving **its own ratings** (no rating is moved by two measures,
so nothing stacks and you can always read why a rating is down), plus **voices**, which decide whose morale and
trust count most.

| Measure | The question | Changes over | Moves |
|---|---|---|---|
| **Morale** (each player) | Are they happy? | weeks | his **key technical ratings** + **loafing** |
| **Chemistry** (each group, side, team) | Do they play well together? | seasons | **anticipation, play recognition, pre-snap** + each group's **teamwork ratings** |
| **Buy-in** (the team) | Do they believe in the coach and you? | weeks to months | **scheme discipline, hustle, toughness** + **freelancing** (toughness dropped 2026-12-07; freelancing moved into scheme discipline, −8 to +2, 2026-12-07; person-bible.md) |

- **Athleticism and leadership** are moved by none of them.
- **Freelancing moves from morale to buy-in** (ignoring the call is not buying in); loafing stays with morale.
- **The teamwork ratings** (below) come out of morale's list for those players so they never overlap.

## Part A: chemistry
### A1. Pairs: the one thing tracked
- Every **pair of players on the same side of the ball** (and the special-teams units) has one count: **how much
  they've played together**: snaps together on game day (games started together until the sim is linked) plus a
  small **practice tick** each week for any two players on that side, practice squad included.
- **Growth curve** (Rob 2026-11-23: steep, continuity helps a lot), share of a pair's full chemistry:

| Time together | Chemistry |
|---|---|
| Camp only | about 10–15 % |
| Half a season | about 40 % |
| 1 season | **70 %** |
| 2 seasons | **85 %** |
| 3 seasons | **95 %** |
| 4 seasons | **100 %** |
| Backups who only practise together | about 15 % a season (about 40 % after three) |

- **No fade** while both stay on the team. Pairs are kept when players move; **former teammates who reunite keep
  half** (approved 2026-11-23). Pairs drop when either player retires.
- **Camp counts more per week** than the season (team periods).

### A2. Weighting: the whole roster, starters heaviest
- A pair counts in an average by **how much both play now** (snap share; depth-chart role before the sim is linked):
  starter–starter full, starter–rotation partial, anything with a deep backup near zero until he plays.
- **Key connections count extra:** QB with the centre and each receiver; adjacent linemen; a corner and the safety on
  his side; the two safeties; linebackers with the linemen in front of them; snapper–holder–kicker.
- Falls out without extra rules: **injuries bite** (the backup's pairs suddenly count), **long-time backups step in
  well** (practice ticks), **turnover hurts** (a new player starts at zero), **rotations matter**.

### A3. The ladder (what you see)
- **Team chemistry:** one word, the headline on the Locker room overview; offence, defence and special teams weighted
  by play share (about 45 / 45 / 10). Display only.
- **Offence · Defence · Special teams:** a word each, the average over that side's pairs.
- **Groups** (these act on the field): offence **line · backfield · QB and receivers · receivers**; defence
  **front · linebackers · secondary**; special teams **kicking (snapper, holder, kicker) · coverage and returns**.
- Each is a **word with a trend arrow and reasons** ("Line: Good ↑, 4 of 5 starters 2+ seasons together; new right
  guard, 6 games"); words on the usual five-step ladder, plus **New** for a group mostly just arrived. The player page
  shows his strongest connections ("31 games with the centre") and his groups. Never a number.
- **Example (Rob's case):** a receiver trio together 10 years in an offence where everyone else is new reads
  "Receivers: Excellent · Offence: Poor": 3 of 55 starter pairs are old.

### A4. What it does on the field
- **Each group's chemistry moves its players' anticipation, play recognition and pre-snap**, plus the group's
  teamwork ratings: the line's **pass and run block technique** (stunts, combination blocks), the receivers' **short
  and medium routes** (timing with the QB), the secondary's **zone coverage** (handing off routes).
- **Range** (placeholder): brand new about −5, fully gelled about +3 on those ratings, tuned to the points budget
  (Part E).
- **Later (sim):** real mental-error odds per group (missed pickup, coverage bust, mistimed route) with the 3d
  session's coverage and protection work (QB realism question 8); **side chemistry limiting play complexity**
  (audibles, disguise, motion) parked until the sim models pre-snap checks.

### A5. Coaching
- **Relationships** drives it (Rob 2026-11-23, replacing Influence so each rating has one identity: Influence = the
  room's culture, Relationships = connection): the **position coach** speeds or slows his group's pairs (about
  ±25 %), the **coordinator** the whole side (about ±15 %). The head coach's **Influence** still sets how much a Tense
  room slows growth. **Relationships becomes a secondary rating for position coaches and coordinators** (today only
  the head coach and business staff use it), so hiring values it.
- **A new scheme doesn't touch chemistry** (Rob): it drops each player's **scheme proficiency** (#3), which already
  hurts through its mental effects. Players who know each other still gel in a new system.
- **Practice slider** (head coach or you): more team periods build chemistry faster, more individual work develops
  ratings faster. Camp team bonding (built) becomes extra camp practice weeks for every pair.
- **A bad room slows growth;** a Hostile tie (#5) between two starters stalls that pair.

## Part B: buy-in
- **What it is:** do the players believe in the head coach and in you? Separate from morale: an unhappy backup can
  believe; a happy star can think the coach is clueless.
- **Built from #5's relationships, no new number:** the room's average of each player's relationship with the **head
  coach** and with **you**, weighted by voice (Part C). One word with two lines, "with the coach" and "with you",
  with reasons. It no longer counts morale directly.
- **What moves it** (reasons on those relationships):
  - **Results, both ways** (Rob 2026-11-23): about half the **raw record** (losing wears belief down whatever the
    forecast; a 6–11 team never has great buy-in) and half **against expectations** (is the plan working). Morale
    keeps its own raw win and loss reasons; the overlap is deliberate and lands on different ratings.
  - **How you treat people** (promises, cut while hurt, trading a popular leader, a leader's contract): each event has
    a short **morale** part (the sting, fades in weeks) and a lasting **relationship** part (feeds buy-in), sized
    together so neither carries the full weight.
  - **Fairness:** benching a leader, playing a favourite.
  - **Coach fit:** the player's coaching-style preference against the head coach's style, read from his traits
    (**Taskmaster** = disciplinarian, **Player's coach**, neither = balanced; a 1–20 style slider left to #35).
  - **The head coach's Influence** (the room's culture) sets how fast buy-in moves and how much bad news it absorbs;
    whether his plans work; a **new coach** starts from his reputation with a short honeymoon.
- **Boundary:** a coach's **Relationships** rating acts on player-to-player connection (chemistry) and his read of
  morale, **not** on players' ties with the coach, so it never leaks into buy-in.
- **What it does:**
  - **On the field:** its players' **scheme discipline, hustle and toughness** (placeholder −4 to +2) and team-wide
    **freelancing** odds. Toughness only counts once the sim has injuries; until then freelancing does most of the work.
  - **How decisions land:** high buy-in turns a benching or a tough cut into grumbling; low buy-in turns it into a
    crisis.
  - **The coach's job:** the owner reads it ("he's lost the room").
  - **Contracts and free agency:** re-signing willingness, word to free agents; low buy-in feeds trade requests.
  - **Approval:** the players' approval group stays = buy-in (built).

## Part C: voices (the Team leaders ladder)
**Tiers (Rob 2026-11-22):** **Team leaders · Locker room voices · Core players · Low sway.** Voice weights for morale
spread and buy-in: 4× · 2× · 1.5× · 1×. (Personality drift uses its own weights, 4 · 2 · 1 · 0, in #8 M7: deliberate, Rob 2026-12-03.)

### C1. Standing: how much the room listens to him
**Earned standing** (placeholder points), then **× leadership** (about ×0.6 at the lowest rating to ×1.4 at the
highest), plus small parts for professionalism (respect), ego (a loud voice) and Good or Close ties (#5).

| Part | Points |
|---|---|
| Backup | 0 |
| Rotation player | 5 |
| Starter | 10 |
| Good starter (upper half at his position) | 18 |
| Star (top 5 at his position) | 30 |
| All-league or an award winner this season | 40 |
| Tenure with the team | 2 a season, up to 20 |
| Years in the league | 1 a season, up to 10 |
| Achievements (titles, past captaincies, all-league history) | up to 15 |
| QB (runs the huddle) | bonus; centre and middle linebacker a small one |

- **Leadership multiplies, it doesn't add** (Rob 2026-11-23): a 22-year-old with top leadership has little earned
  standing, so he starts in Core players (Low sway if a backup) and climbs faster; a veteran star with poor leadership
  is a Locker room voice, never a leader.
- **Talent counts far more than starting** (Rob): stars 30, all-league 40, a starter 10.
- Worked out weekly, moves slowly; a star signing arrives as a Locker room voice and becomes a leader after about a
  season; a rookie QB who starts can reach Locker room voice in year one.

### C2. Tiers
- **By thresholds, not fixed counts** (approved 2026-11-23): Team leaders above a high bar, **at most 3**; a
  young or rebuilt team can have one or none, and a **leaderless room** swings more (morale and buy-in move faster
  both ways). Locker room voices typically 4–8, Core players 10–18, Low sway the rest.
- **Loud isn't good:** standing says how loud he is; whether he pulls the room up or down comes from his own morale,
  buy-in and professionalism. The screen shows each leader "pulling up" or "pulling down" with the reason.
- **Captains** as built (the head coach names them from the top tiers).

## Part D: the Room (the team's one word)
- **Electric · Positive · Calm · Tense · Toxic** (built labels), read from morale and buy-in. Normal seasons move
  between the middle three (about +1 to −3 points a game from the three measures).
- **No single event sparks an extreme** (Rob 2026-11-22): it takes sustained build-up. Approved 2026-11-23: **both morale
  and buy-in past their extreme lines (about 20 / 80) for about 6 weeks**; **sticky** once there (out only past a line
  further in, held a few weeks); inside Toxic bad reasons count double and spread to every tier, inside Electric
  setbacks count half.
- **Size at the extremes** (placeholder): Toxic about −6 to −8 points a game (everyone a morale level lower, quitting
  late when trailing), Electric about +2 to +3. Soak target: about 1–2 of each a season league-wide.
- Staff warn as a room nears a line ("Tense 4 weeks, two Team leaders Unhappy"); you can head it off.

## Part E: balance and tests
- **Equal points budgets** (Rob 2026-11-23), whole team, equal talent, worst realistic state against best:

| Measure | Worst | Best |
|---|---|---|
| Morale | about −3 points a game | about +1 |
| Chemistry | about −2 per side (−4 for a brand-new team) | about +1 per side |
| Buy-in | about −3 | about +1 |

- **Budget test:** an equal-talent league; one team at a time set to each measure's worst and best for many seasons;
  measure its points margin; tune each measure's rating range until it hits its budget. Kept in the soak so a later sim
  change can't let one measure dominate. The Room's extremes are measured the same way.
- **Voices ladder test** (Rob 2026-11-23), each season: every team's Team leaders and Locker room voices with what
  put them there (talent, tenure, achievements, the leadership multiplier); league checks: the share of leaders who
  are stars, QBs or long-tenured veterans; **no rookie ever a Team leader**; teams with one or no leaders (a few, not
  none); leaders' ages (mostly 26–32); first-year star signings reaching leader (rare); a readable team-by-team list
  for Rob to review.
- **Chemistry soak:** teams' chemistry words by tenure of the roster; a full turnover side reads Poor/New; continuity
  pays about a win a side a season.

## Sim needs (for the 3d session)
1. **Folded into backlog #89, the full ratings review (Rob 2026-11-23); the 3d session holds this ask until that brief.**
   Was: the 3d session proposes where
   **anticipation, play recognition, pre-snap, scheme discipline, hustle, toughness**, the teamwork ratings and the
   freelancing and loafing odds belong in the sim, with a wiring plan for Rob (pre-snap for blitz pickup and play recognition for coverage fit belong with QB realism question 8).
2. **Later:** mental-error odds per group; play complexity per side; toughness once the sim has injuries.
The sim stays free of management: it receives adjusted ratings and freelancing odds only.

## Build notes (management)
- Pair store (side, player A, player B → snaps together, practice weeks), updated after each game and weekly;
  kept across moves; pruned on retirement; seeded at league creation from generated rosters (years together × start
  share).
- Group, side and team chemistry weekly from weighted pairs; the ratings adjustment handed to the sim per player.
- Buy-in from #5's player ↔ head coach and player ↔ you ties (needs #5's store); voice weights from Part C.
- Standing and tiers replace `room.json`'s `tiers` block; the atmosphere becomes the Room with build-up and
  stickiness.
- Exports: the chemistry ladder with reasons, buy-in with its two lines, the voices ladder, the Room with its trend.

## Settled 2026-11-23
The Room's build-up rule (both measures, about 6 weeks, sticky; out past about 35 / 65), tiers by thresholds
(one or no Team leaders possible; a leaderless room swings more), reunited teammates keep half: all approved.

## Part F: morale (approved 2026-11-23)
"Are they happy?" Each player, week to week; moves his key technical ratings and loafing; budget about −3 / +1 a
game for a whole team (Part E).

### F1. Stays as built (`mood.cpp`, `mood.json`, 05 L1–L5)
Dated reasons with sizes that fade, adding up to **Happy · Content · Unsettled · Unhappy · Checked out**; reasons
shown as + or − in words, the staff's read of the size can be wrong, guarded players hide small grievances;
personality sizes reactions (ego harder, resilience and professionalism softer); a preference's importance scales its
reasons; the head coach's **Influence** softens bad news; off the field, unhappy players ask more, Checked out
players won't extend, unhappiness feeds holdouts and trade requests, and morale feeds development's environment.

### F2. Reasons, by family (matching preferences; new ones marked)
- **Role:** starting, benched, a contract role kept or broken (#45), position change.
- **Winning:** raw results; **(new) direction mismatch** (a veteran who wants to win on a Blow it up team, #80).
- **Money:** underpaid against peers, a new contract, **(new) his contract year**.
- **How you treat him:** promises, shopped, fines, called out, injury handling. **Each such event has a short morale
  part and a lasting relationship part (#5, feeds buy-in), sized together** so neither carries the full weight.
- **People:** friends on the team, a Hostile teammate, his group's leader, a troublemaker. (**Coach fit is not a
  morale reason**: it goes on his relationship with the head coach, Part B.)
- **Where he lives:** the standing fit (climate, market, hometown; built).
- **(new) His own form:** a career year lifts him, a slump weighs on him. **Small and capped** so a hot streak can't
  feed itself (form → morale → ratings → form).
- **(new) Recognition:** an award, an all-league pick, or a snub when he had the numbers.

### F3. On the field
- His **key technical ratings**, minus chemistry's teamwork ratings; **loafing** (blocked at professionalism 14+).
  Freelancing has moved to buy-in.
- Level effects (placeholders): Happy +1 · Content 0 · Unsettled −2 · Unhappy −5 · **Checked out −10**. **All need
  testing and tuning** against the budget test (Rob 2026-11-23); professionalism limits the dip.

### F4. Spread: two channels, kept apart
- **Morale spreads morale** through his group, weighted by voice (4× · 2× · 1.5× · 1×); Team leaders also nudge the
  whole team a little; Low sway barely spreads; troublemakers sour their group; in a Toxic room spread doubles and
  reaches every tier.
- **Trust spreads trust** through #5's relationships (a leader's tie with you dropping hits those below him).
- The screen says which: "pulling the room's mood down" vs "turning the room against the coach".
- **Team morale** (for the Room) = the voice-weighted average of players' morale.

### F5. Soak targets (placeholders)
- League-wide level shares at any time: about **25 % Happy · 45 % Content · 18 % Unsettled · 9 % Unhappy · 3 %
  Checked out** (Rob 2026-11-23).
- No single reason drives most of the league's unhappiness.
- Every level drop explained by visible reasons.
- The team budget test (Part E).

### F6. Left to other items
Talking to players and team meetings (**backlog #88**), the boiling point and escalation (#6), promise types (#7),
lasting memories (#5).

## Suggested backlog items
- **Practice slider: team periods vs individual work** (from A5): lives in #10's practice design; small.
- **Leaderless rooms and leadership development:** whether young players' leadership grows by playing next to good
  leaders (mentoring, #8).
