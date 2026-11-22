# #80 Team direction — proposal

_Status: proposal for Rob's review (2026-11-22). Group 6b, before #62. Not current until approved. Every number is a
placeholder to tune._

## Where things stand
- **#9 (approved):** every team values a player over a 4-season horizon weighted by **its GM's win-now lean** (#44's
  win now ↔ rebuild scale, ±2 from the owner), with **this season worth** games left × (0.3 + 0.7 × playoff odds). So
  AI teams already act like contenders or rebuilders, but nobody names it and you can't set it.
- **#44 (approved):** a GM's win-now ↔ rebuild slider drifts slowly with results and the owner.
- **#15 (old proposal):** owner goals and patience.
- **#62's scope** lists "buyers and sellers (contender vs rebuild, by record, cap and window)".
- **Missing:** a named direction for your team that your staff, delegated GM, players, media, fans and owner all read,
  and the same for AI teams so the league has visible buyers and sellers.

## Principles
1. **One word, many effects:** a direction is a label you choose; under it, numbers act (labels describe, numbers act).
2. **It moves weights, not rules:** the same engines (#9, #40, #12) with different weights; nothing is forbidden.
3. **Everyone reads the same word,** so a rebuild buys patience and costs veterans' mood.

## Part A: the engine

### A1. The three directions
| Direction | Means | Horizon weight (placeholder, this season → 4 seasons out) |
|---|---|---|
| **Contend** | win now | heavy on this season and next |
| **Retool** | stay competitive while getting younger | even |
| **Rebuild** | build for later | heavy on seasons 2–4 |

### A2. Who sets it, and when
- **You set your team's**, any time; the natural moments are the season review and the trade deadline. Your staff
  suggest one from #11's projections (roster age, cap outlook, playoff odds) with a one-line reason.
- **Changing it often has a cost:** a flip within a season is fine; flipping back and forth (placeholder: more than
  once a season) is noticed by the media, owner and players ("no plan").
- **Delegated GM:** follows your direction; with no direction set, he picks one by his philosophy (#44).
- **AI teams:** each picks its direction at the season review and at the deadline from its projections, its GM's
  philosophy and its owner (#15), so a fading contender can become a seller mid-season.

### A3. What it changes (numbers act)
- **Value and the cap planner (#9, #40):** the horizon weights in A1 replace the GM's win-now lean for that team (his
  lean still nudges inside the band, ±).
- **Trades (#62):** Contend teams buy (picks out, veterans in), Rebuild teams sell veterans for picks and young
  players; the finder's suggestions and AI partners match buyers with sellers.
- **Free agency:** Contend favours ready veterans on short deals; Rebuild favours younger players and longer deals.
- **Draft (#44's method):** Rebuild leans to ceiling and best available; Contend to ready players and needs.
- **Depth chart (#12, staff's Auto choices):** Rebuild gives young players the start when close (placeholder: within
  2 points instead of being beaten by 2); Contend plays the best now.
- **Players (#5 / #6 when designed):** veterans who prize winning lose mood on a rebuilding team and ask for trades
  more (odds); young players who prize playing time gain mood.
- **Owner, fans, media:** a declared rebuild buys patience for losing (placeholder: 2 seasons of smaller owner-standing
  and fan-confidence hits), by the owner's patience and time horizon; a Contend team that misses the playoffs is judged
  harder.

### A4. What others see
- **Your direction is public** (news when you set or change it; on the team page).
- **AI teams' directions** show as the media's read ("sellers at the deadline", "all in"), usually right, sometimes not
  (fog: their real direction can differ from the read).

## Part B: screens
- **Front office page:** the direction picker with your staff's suggestion and reason, and what it changes.
- **Team pages and power rankings:** each team's direction word.
- **Trade finder and deadline:** buyers and sellers marked.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Directions across the league | a mix every season: several Contend, several Rebuild, the rest Retool |
| Deadline trades | mostly from Rebuild to Contend teams |
| Rebuilds | rebuilding teams' young players get more snaps; most rebuilds improve within 3–4 seasons |
| Flip-flopping | AI teams rarely change more than once a season |

## Questions for Rob
1. **Three directions:** Contend, Retool, Rebuild? _Recommend yes._
2. **You set yours any time,** staff suggest one, and flip-flopping is noticed? _Recommend yes._
3. **It moves weights** (value horizon, trades, free agency, draft, depth-chart starts), never forbids anything?
   _Recommend yes._
4. **Players, owner, fans and media react** (veterans' mood, patience for a declared rebuild)? _Recommend yes._
5. **AI teams pick theirs** at the season review and the deadline, shown as the media's read? _Recommend yes._

No backlog suggestions (#79 pitching a plan to the owner already covers taking a direction to the owner).
