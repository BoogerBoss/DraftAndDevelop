# How teams keep a full roster through injuries: methodology (draft for Rob, 2026-12-08)

Status: **answered by Rob 2026-12-08 (section 14); built 2026-12-08 (rulebook section 61).** The to-dos for your team (section 9) built 2026-12-09: IR or keep, and a lasting hole's choices; game-day elevations are the check-in's 48. Rob asked for "a fully fleshed out methodology". Earlier versions were too narrow:
first "release injured players" (rejected), then "elevations only" (too narrow). This covers every tool a team has,
when it reaches for each one, and how we measure it against real football.

## 1. The problem

After the preseason came in, teams start the season with more players hurt: about 3.3 on the 53 and 1.9 on injured
reserve, against 0.7 before. That's within the real range. In 1-3 teams a league, though, the AI can't dress 47 at
week 1. The soak also shows an empty starting slot at the season's end now and then (0-1.2 a league).

The cause is a gap between the tools. Today:
- **IR** (#82 A1): a player expected out 4 or more games goes on IR, or sooner if his group is short.
- **Filling the 53** (`fill_active_roster`): a team under 53 promotes a practice-squad player or signs a free agent
  at its neediest group. Every day in season (from the day after the practice squads form); the offseason has
  its own weekly floor.
- **Group minimums** (`fill_group_minimums`): a group under its minimum on the 53 is filled, releasing the weakest
  player of a group above its own minimum.
- **Game-day elevations:** only where a group falls below its minimum of *healthy* players. Nothing tops the total
  up to 48.
- **The 48:** the best healthy players, group minimums first; 48 only with 8 offensive linemen, else 47.

The hole: a player out **1-3 games** can't go on IR. He holds a spot on the 53, so the roster looks full and nobody
is signed. Unless his group drops below its minimum, nobody is elevated either. Three or four of those at once and
the team dresses 44-46.

## 2. The principle

Each week a team's job is to **dress a full, balanced 48** (47 without 8 offensive linemen) of the best players it
can, **without giving away anyone it will want back.** It uses the cheapest tool that does the job, judging what
each costs:

| Tool | Costs | Lasts |
|---|---|---|
| Keep the injured man on the 53 | a roster spot while he's out | until he's back |
| Elevate a practice-squad player | one of 2 elevations a game; one of his 3 a season | one game |
| Promote a practice-squad player | a 53 spot (someone else may have to go); his full salary | the season |
| Claim a player on waivers | a 53 spot; waiver priority; his contract | the season |
| Sign a free agent | a 53 spot; a contract (a vested veteran's pay is guaranteed if he's on the week-1 roster) | the season |
| Injured reserve | out at least 4 games; one of 8 return designations if he's to come back | at least 4 games |
| Release someone to make room | the player (claimed or stashed on the practice squad), dead money | for good |
| Trade | picks or players | for good |

Injured players are **never released** to make room (Rob). Room comes from IR or from the least valuable healthy
player.

## 3. The decision ladder: what a team does about a hurt player

The doctor's read (#94: expected games out as a range, plus a likelihood word) drives it. A better doctor reads
better, so a weak medical staff makes worse IR calls. That's how staff quality shows up here.

**A. Day-to-day (Questionable, Doubtful; out 0-1 games):** keep him. If his group would be short on game day, or
the 48 can't be filled, **elevate** (section 5).

**B. Short-term (out 2-3 games):** keep him on the 53; he can't go on IR. Cover each game with **elevations**. Move
up to the next rung when any of these holds:
- the same group needs cover for a 3rd straight game, or the man elevated has used his 3 elevations: then **promote**
  that practice-squad player (or sign one, section 4). That needs a 53 spot, so the **least valuable healthy player**
  goes (section 6).
- two or more short-term injuries in one group (e.g. 2 of 5 corners): sign or promote now rather than elevating every
  week.
- he's a starter and the backup is far below him (the value gap is over the line, coach-dependent): a contender
  signs a veteran now; a rebuilding team plays its young backup.

**C. Long-term (out 4 or more games):** **IR**, with a return designation if the doctor expects him back this
season and designations remain (keep one back until week 12, as now). The spot opens and is **filled the same week**
(section 4).

**D. Season over:** IR, no designation. Fill the spot for the rest of the season. No special trade rule (Rob, Q4):
the weekly roster audit already counts a player's expected games this season, so a starter lost for the season
stops counting as a starter and the team gets a "no starter-quality player this season" need there (next season's
need is unaffected). The AI's trade interest follows that need (#40, #62), scaled by direction: a contender pays
more to fill a need now.

**E. Returning:** a player back from IR needs a 53 spot (as now, `make_room`): the least valuable healthy player
goes, or a player just signed as cover is released (the usual real move).

## 4. Filling a spot: where the player comes from

In this order, each judged on value at the position against what it costs:

1. **His own practice squad** at the position: knows the playbook, cheapest, no waiting. Promote him for the season.
   (A team that promotes loses him from the practice squad, so it signs a replacement there: section 7.)
2. **Waiver claims** (#58): players other teams have just released, by waiver order. A claim is decided the day
   after the release (as now); worth it when the player clears the team's bar at the position.
3. **Free agents** (#81): the emergency list first (players the team already knows), then the pool. **Tryouts on
   Tuesdays** (#81): a team brings in 2-4 free agents at the position when the hole is long-term. A veteran asks more
   after the cut-down (MG24M's anchor); a contender pays it, a rebuilding team signs a young player.
4. **Trades** for a starter lost for the season, by a contender, before the deadline (D above).

The bar: a replacement must be worth his roster spot (`inSeasonSignMinimumValue`, 52 now, moved by need). If nobody
clears it, the team stays short at that group and elevates.

## 5. Game day: elevations and the 48

**When:** elevations are decided **the day before the game** (the real deadline is the afternoon before), on the
doctor's odds of who will play. Players ruled out by the game-day readiness roll can't be replaced that day: a team
may then dress 46-47. Real teams do too.

**How many:** up to **2 a game**; each player **3 times a season** (the rules' numbers). Then:
1. first, any **group short** of its game-day need (the policy minimums: 2 QB, 8 OL, 5 DL, 5 CB...);
2. then the **total**: elevate while the expected healthy count is under 48 (47 without 8 OL), best fits first;
3. the **odds** count. A Questionable player (about 70 % to play) counts as 0.7 of a body, so two Questionables at
   one position can prompt an elevation.

A player at his 3rd elevation who is still needed is **promoted** instead (B above).

**The 48:** as now: group minimums first, then the best of the rest, the 48th spot to an offensive lineman when
possible. With the modern rules, an emergency 3rd QB who doesn't count.

## 6. Making room: who goes

When a spot is needed (a promotion, a signing, an IR return), the team releases its **least valuable healthy
player**:
- never an injured player (Rob), and never from a group at its minimum;
- not a rookie picked in rounds 1-3 (#114's protection, fading through years 2 and 3);
- a like-for-like swap is preferred (a corner for a corner);
- **value decides** (Rob, Q3): value is his projection over the GM's horizon, so a young player's upside already
  counts and a good prospect is rarely the least valuable. No extra youth protection; stashing never overrides it.
  When the one who goes would clear waivers, the team tries to sign him back to its practice squad (#58);
- dead money and the cap count (#40): a team won't cut a player whose release costs more than the hole does.

If nobody fits, the team **stays short** and elevates. A team doesn't go round in circles signing and releasing.

## 7. The practice squad stays useful

The practice squad is the bench for all of this, so it's kept stocked:
- after a promotion or a poach, the team signs a practice-squad replacement **at the group it just thinned**;
- it keeps at least one practice-squad player at QB, OL, DL and CB when it can (the groups that run out first),
  plus the young players it develops;
- veterans on the squad (6 places) are the elevation bench: a contender keeps more veterans there, a rebuilding team
  more young players.

## 8. The offseason and camp

- **90 in camp:** a group short of bodies to practise (e.g. 3 healthy corners in a 90-man camp) signs **camp bodies**
  (cheap free agents) so practice and the preseason can field both groups. Real camps do this every summer.
- **PUP / NFI** at camp (#82 A3, as now).
- **IR before the cut-down** ends the season (the rules' setting, as now); a team uses the 2 cut-down return
  designations for its best long-term injured.
- **The cut-down to 53** keeps room for injuries: a team carrying 3+ short-term injured keeps one extra player at
  those groups instead of the last developmental pick.
- **Week 1:** the same ladder from the first game. That's the case the soak caught.

## 9. Your team

The same ladder, as your staff's recommendations, on the stops you already have:
- the **doctor's report** (Saturday stop, #94): "IR or keep active" with the cost line (#82 A1);
- a **to-do** when a game day is short: "Elevate X and Y (2 of 2 this week)", accept or pick others;
- a **to-do** when a group needs a signing: the 2-3 best options (your practice squad, waivers, free agents) with the
  cost;
- delegated, the staff do it all as the AI does;
- your **depth chart** shows the hole (section 60) and links to the fixes.

## 10. Who varies how

- **Contenders (win-now direction, #80)** sign veterans, and pay more in trades to fill a need now (D above).
- **Rebuilding teams** promote and play young players and won't pay a veteran's anchor.
- **Ruthless GMs (#44)** cut faster; loyal ones keep a veteran on the 53 longer while he heals.
- **The medical staff** decides how good the reads are: a bad doctor misjudges weeks out, so IR calls go wrong
  (IR for a 2-game injury, or holding a man who's out 6).
- **The head coach** sets how big a starter's gap must be before the GM signs cover (B above).

## 11. Measures (soak checks, against real football)

Checked against real league transaction data (Rob, Q6; 2022-25, the current rules). Firm: elevations, counted from
two full weekends of transaction logs (2023 week 3, 2024 week 15), and reserve-list counts at a point in time (2024
week 4 and season's end). The rest are estimates from the rules and partial data, so their bands are wide.

| Measure | Real figure | Soak target |
|---|---|---|
| Team-games dressing 47-48 | 48 almost always, 47 now and then (OL injuries); 46 or fewer essentially never (estimate) | 98-100 % |
| Team-games dressing 45 or fewer | essentially never | under 0.5 % |
| Elevations a team-game | **about 1.4** (2 in ~55 % of games, 1 in ~30 %, 0 in ~15 %) | 1.2-1.6 |
| Practice-squad promotions a team a season | 5-8 (estimate) | 3-9 |
| IR placements in season a team | 12-18 (estimate; 14-16 a team in 2016-17 under the old rules) | 10-20 |
| On reserve lists at the season's end a team | **11.8** (2024; 4 to 22) | (reported) |
| Signings to the 53 from outside in season a team | 4-8 (estimate) | 2-10 |
| Injured players held on the 53 a team-week | 2-3 of the 5-7 inactives (estimate) | 1.5-4 |
| Camp bodies a team a camp | 5-10 (estimate) | 3-12 |
| Starting slots empty on a game day | 0 | 0 |

The finding that changes the design: real teams elevate about 1.4 players a game even with healthy players to spare
(special teams, a better fit than a healthy scratch), not only when they're short. So the elevation rule keeps a
cushion above 48, tuned on the soak to that rate.

Plus a week-1 check (the case found), and the existing #81 churn checks stay.

## 12. What changes (scope)

All in management; no sim change:
1. **The weekly cycle:** decisions run on the real days. Tuesday: IR, signings, promotions, releases. The day before
   the game: elevations by odds. Game day: readiness, the 48.
2. **The ladder (section 3)** in one place, replacing the scattered rules (`injured_list_daily`, `fill_active_roster`,
   `fill_group_minimums`, the game-day elevation loop). Reads the doctor's report, the policy minimums, the coach's
   gap line, and the team's direction.
3. **Elevations** to the total and by odds (section 5).
4. **Practice-squad restock** by the group just thinned (section 7).
5. **Camp bodies** (section 8).
6. **Your stops:** the elevation and signing to-dos (section 9). The UI session builds their screens.
7. **The soak measures** (section 11), then tune.
8. **The rulebook:** a new section with the ladder and the numbers as coded.

Tests: a team with 4 short-term injuries at one group dresses a full 48; the 3-elevation limit forces a promotion;
an IR return releases the cover signing, not an injured man; no one injured is ever released; a rebuilding team
promotes where a contender signs a veteran.

## 13. Questions for Rob

- **Q1.** Elevations decided the day before by the doctor's odds, so a game-day scratch can leave a team at 46-47,
  as in real football? _Recommend yes._
- **Q2.** Short-term injuries (2-3 games) covered by elevations, moving to a promotion or signing on the 3rd straight
  game, or when two are out at one group? _Recommend yes._
- **Q3.** Who goes to make room: the least valuable healthy player, a young one waived to stash on the practice
  squad when he'd clear waivers? _Recommend yes._
- **Q4.** Contenders trade for a starter lost for the season (before the deadline); rebuilding teams play the young
  backup? _Recommend yes._
- **Q5.** Camp bodies signed when a camp group is short to practise? _Recommend yes._
- **Q6.** Check the real ranges in section 11 against league transaction data before they become targets?
  _Recommend yes._

## 14. Rob's answers (2026-12-08)
- **Q1** yes: elevations the day before, on the doctor's odds.
- **Q2** yes: elevate, then promote or sign on the 3rd straight game or with two out at one group.
- **Q3** value only, as is: least valuable healthy player goes; value already counts a young player's upside.
- **Q4** follow need: no injury-trade rule; a season-ending injury raises the need and trade interest follows it.
- **Q5** yes: camp bodies.
- **Q6** yes: check the section 11 ranges against real transaction data first.
