# #93 In-game injuries — proposal

_Status: **approved 2026-11-29** (Rob: "Yes to all"; Q3 with room to build out the visuals later). Group 11b. Every number is a placeholder to tune. The sim and 3d
sessions build the on-field side; management keeps the injury model (#33)._

## What exists today
- **Injuries are rolled after the game, not in it** (`injuries_after_game`): a Poisson count per team per game
  (`injuriesPerTeamPerGame` × the injury slider × prevention), each landing on an active player weighted by fatigue,
  wear, rust, a re-injury window and position risk. **The sim never knows**: everyone hurt in a game played all of it.
- **The injury model is built** (#33): 35 types, tiers by games out (Minor to Major), rating and potential loss,
  concussions, nagging, aggravation, playing hurt (decided at the Saturday stop: Play · limited snaps · Sit), the
  doctor's fogged read.
- **The sim** counts every contact (force, carries, catches) for wear (#32) but has **no injury moment**, and lists
  in-game injuries as not built (rulebook §25). Toughness is read only by management ("plays through an in-game
  injury: later, #93").
- **#90 (approved):** momentum; **#110 (approved):** play events and commentary; **#94 (approved):** the injury report.

## The idea
An injury happens **on a play**, to the player in that contact, and the game reacts: he goes down or limps off, the
backup comes in, the medical staff look at him and he may come back, play hurt or be out. Management's model then
decides what it was and how long he's out, exactly as now. The league's injury rate stays the same; only the
**moment** moves into the game.

## The design
1. **The moment** (sim): each contact carries an injury chance from the forces involved (the collision, the angle, a
   twist or a pile), raised by fatigue, wear, rust, proneness and position risk (the same weights as today) and
   lowered by toughness. Non-contact injuries (a hamstring on a sprint, a cut) roll on hard accelerations and cuts.
   The sim tunes the chance so the league's rate matches today's (`injuriesPerTeamPerGame`).
2. **What the sim hands to management:** who, on which play, the body area (lower leg, knee, upper body, head and so
   on) and the force. **Management rolls the type and tier** from #33's table limited to that body area, as now.
   A head contact above a force rolls concussion first.
3. **On the field: kept simple** (Rob 2026-11-29): an **"Injured on the play" pop-up** names the player and the body
   area; he leaves and the depth chart's next man comes in (the game-day rotation rules already pick him). No
   on-field animation is needed for v1. **Built to grow later** (Rob Q3): the pop-ups read the same injury event, so
   trainers, the cart, a sideline tent scene or replays can be added without changing the system.
4. **The medical tent pop-up, a series or two later** (the team doctor's diagnosis rating, fogged as #33):
   - **Out for the game:** Serious and up, and every concussion (the protocol).
   - **Questionable to return:** Moderate. The doctor gives a read after a series or two.
   - **Probable to return:** Minor. Back after a few plays.
5. **Going back in, playing hurt** (the in-game side of #33's playing hurt):
   - A Minor or cleared Moderate player can return **playing hurt**: a temporary dip on the ratings the injury
     touches (#33's primary ratings), **softened by toughness**, with #33's aggravation chance on each snap he plays.
   - **Who decides:** the head coach by default (his Patience and Aggression, #95: a win-now coach sends him back);
     **yours when you hold game-day decisions**, with the doctor's read beside it.
   - Never for Serious and up, or a concussion.
5b. **Aggravating it in the game** (Rob 2026-11-29): yes, a player who goes back in hurt can aggravate it. #33's
   aggravation chance is spread over the snaps he plays hurt (more snaps, more risk; limited snaps at #33's 0.7). If
   it hits: an **"Aggravated" pop-up**, he's **out for the rest of the game**, and the injury takes #33's setback (more
   games out, maybe a higher tier) when management records it.
6. **After the game:** management records the injury exactly as now (tier, games out, rating loss, nagging), adding
   the snaps he played hurt to the aggravation roll; it feeds the injury report (#94) and the doctor's note.
7. **What you see:** the "Injured on the play" pop-up, the medical tent pop-up (with the return choice when it's yours),
   an "Aggravated" pop-up if it comes to that, the commentary line (#110), and injuries by play in the game report.
   A star going down is not a momentum event on its own (#90), but it can change the game through the backup.
8. **Simmed games** (other teams, and yours when simmed): the same, from the full engine (#46); the doctor's and
   head coach's calls are made automatically.

## AI teams
The same: their doctors read, their head coaches decide returns.

## Soak checks
- Injuries per team-game and the type, tier and body-part mix stay where #33 and the research set them.
- Contact-heavy positions get hurt more in-game than today's weighting alone gives; specialists rarely.
- Players returning hurt aggravate at #33's rates; win-now coaches send players back more often.
- Concussions: always out for the game.

## Interactions
#33 injury model · #32 wear, fatigue, rust · #94 injury report · #95 coach tendencies · #46 full engine · #90 momentum
· #110 commentary · the doctor (medical staff) · the sim's contacts (rulebook §25).

## Not in scope
New injury types; changes to #33's tiers, rating loss or recovery. Weather.

## Questions for Rob
- **Q1.** Injuries happen on a play in the sim, from the contact's forces and today's risk weights, at today's
  league rate? _Recommend yes._
- **Q2.** The sim hands over the body area and force; management rolls the type and tier from #33? _Recommend yes._
- **Q3.** A simple "Injured on the play" pop-up and the next man in, then the medical tent pop-up? _Recommend yes._
- **Q4.** The medical tent: out (Serious+, concussions), questionable (Moderate), probable (Minor)? _Recommend yes._
- **Q5.** Returning hurt with a dip softened by toughness, decided by the head coach or you? _Recommend yes._
- **Q6.** Aggravation during the game: the risk spread over his hurt snaps; if it hits, out for the game and #33's
  setback? _Recommend yes._
