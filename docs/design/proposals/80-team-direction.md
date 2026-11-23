# #80 Team direction — proposal

_Status: **approved by Rob 2026-11-22** (all five; widened to five directions with Win now and Blow it up, Retool's
weights from Rob, the extremes rare for AI teams). Group 6b, before #62. Every number is a placeholder to tune._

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

### A1. The five directions (Rob 2026-11-22)
| Direction | Means | Horizon weight (placeholder: this season / next / 2 out / 3 out) | Extra rule (numbers act) |
|---|---|---|---|
| **Win now** | moves assets to greatly improve the team this year | 60 / 25 / 10 / 5 | will trade future first-round picks and young players, and take on future cap and dead money |
| **Contending** | moves to get better this year without mortgaging the future | 45 / 30 / 15 / 10 | buys, but keeps its first-round pick and its young core |
| **Retool** | an OK roster getting younger, staying competitive, smart mid- and long-term moves to get into contention; not championship material this year, so one eye on the future | 25 / 30 / 30 / 25 | younger where it's even |
| **Rebuild** | sells veterans and extras, but builds around (or keeps) a young core to grow with | 15 / 25 / 30 / 30 | protects its young core (won't sell them) |
| **Blow it up** | sells veterans, extras and a good share of its current talent; can't compete for a few years, so keeps cost down and collects future assets | 5 / 15 / 35 / 45 | sells anyone whose best years come before its window, including good players in their prime; takes on bad contracts for picks to clear future cap |

- **One weight scale plus a yes/no rule each,** not five separate systems. The neighbours differ in kind at the ends:
  Win now spends the future to buy, Contending buys without spending it; Rebuild keeps its young core, Blow it up
  sells almost anyone.
- **Young core** (placeholder): his team's players aged about 25 or under that its staff value as starters within
  two seasons.

### A2. Who sets it, and when
- **You set your team's**, any time; the natural moments are the season review and the trade deadline. Your staff
  suggest one from #11's projections (roster age, cap outlook, playoff odds) with a one-line reason.
- **Changing it often has a cost:** a flip within a season is fine; flipping back and forth (placeholder: more than
  once a season) is noticed by the media, owner and players ("no plan").
- **Delegated GM:** follows your direction; with no direction set, he picks one by his philosophy (#44).
- **AI teams:** each picks its direction at the season review and at the deadline from its projections, its GM's
  philosophy and its owner (#15), so a fading contender can become a seller mid-season. **The extremes are rare**
  (Rob): 0–3 AI teams a season on Win now, and 0–3 on Blow it up.

### A3. What it changes (numbers act)
- **Value and the cap planner (#9, #40):** the horizon weights in A1 replace the GM's win-now lean for that team (his
  lean still nudges inside the band, ±).
- **Trades (#62):** Win now and Contending teams buy (picks out, veterans in); Rebuild and Blow it up teams sell
  veterans for picks and young players, with each direction's extra rule (A1); the finder's suggestions and AI
  partners match buyers with sellers.
- **Free agency:** Win now and Contending favour ready veterans on short deals (Win now pays most); Rebuild favours
  younger players and longer deals; Blow it up signs cheap, short deals and spends little.
- **Draft (#44's method):** Rebuild and Blow it up lean to ceiling and best available; Win now and Contending to
  ready players and needs (Win now trades up or trades picks away most).
- **Depth chart (#12, staff's Auto choices):** Rebuild and Blow it up give young players the start when close
  (placeholder: within 2 points instead of being beaten by 2); Win now and Contending play the best now; Retool in
  between.
- **Players (#5 / #6 when designed):** veterans who prize winning lose mood on a Rebuild team, more on a Blow it up
  team, and ask for trades more (odds); young players who prize playing time gain mood.
- **Owner, fans, media:** a declared rebuild buys patience for losing (placeholder: Rebuild 2 seasons, Blow it up 3
  seasons of smaller owner-standing and fan-confidence hits), by the owner's patience and time horizon; Blow it up
  costs the most fan confidence when declared. Contending teams that miss the playoffs are judged harder, Win now
  teams hardest.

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
| Directions across the league | a mix every season: 0–3 Win now, 0–3 Blow it up, the rest spread over Contending, Retool and Rebuild |
| Deadline trades | mostly from Rebuild and Blow it up teams to Win now and Contending teams |
| Young cores | Rebuild teams rarely trade a young-core player; Blow it up teams sell some prime starters |
| Win now | trades away more future firsts than any other direction |
| Rebuilds | rebuilding teams' young players get more snaps; most rebuilds improve within 3–4 seasons |
| Flip-flopping | AI teams rarely change more than once a season |

## Questions for Rob
1. **Directions:** ~~Contend, Retool, Rebuild~~ **five: Win now, Contending, Retool, Rebuild, Blow it up** (Rob
   2026-11-22; Retool 25 / 30 / 30 / 25). _Approved._
2. **You set yours any time,** staff suggest one, and flip-flopping is noticed? _Approved._
3. **It moves weights** (value horizon, trades, free agency, draft, depth-chart starts), never forbids anything?
   _Approved._
4. **Players, owner, fans and media react** (veterans' mood, patience for a declared rebuild)? _Approved._
5. **AI teams pick theirs** at the season review and the deadline, shown as the media's read? _Approved._

No backlog suggestions (#79 pitching a plan to the owner already covers taking a direction to the owner).
