# Management implementation queue

_Kept by the design session (2026-11-20). Rob approves before each item is sent to the management session; nothing
here is sent automatically. Each item gets its own brief when it is sent. Order follows dependencies._

| # | Item | What it builds | Depends on | Size |
|---|---|---|---|---|
| 1 | **Sim hookups** | Fill the new sim inputs from management: the QB's **pocket presence** (`QbRatings::pocket` from `pocket_presence`), the **tight end as a player** (`Team::tight_end`, `kPersonTE`, notes 3.10), the package **snap roles** (Dime, BigNickel, FlexTE; notes 3.9), the **special-teams units** and their depth chart (notes 3.11), and **fast mode** for league games nobody watches (notes 3.8). | The `mgmt/fog-scouting` merge (the sim session is doing it) | Small–medium |
| 2 | **Cap drift fix** | The 20-season soak drifts to 78 % cap use as cheap-roster teams pile up rollover. Enforce the league's **minimum spend** already in 00 §13 (90 % cash per team over blocks, 95 % league-wide; a shortfall is paid to the players) and let teams with big room extend their young core earlier and front-load. Rerun the 20-season soak. | Merge | Small |
| 3 | **#9 AI valuation** (approved 2026-11-20) | The whole proposal: the AI's own view, horizon weights with season worth, the risk quantile (already built in the fog work; reconcile its 10th / 15th / 22nd with #9 §3's 30th–50th placeholders), value over replacement, marginal team value, the Day 3 pick-pile discount, the star floor, picks from the original team's strength, priced conditional picks, the market pre-pass, the **moving FA ask**, the AI FA budget, the opening ask and `TalkState` negotiation with resends and cooling-off, philosophy on the GM person (eight dimensions), and every #9 soak check. Keep today's position values (#34 isn't ready). | 1–2 | Large |
| 4 | **#11 projection engine + #10 decision loop** | The shared projection (per player, role and season, own view), the weekly roster audit and needs list, channels competing on value, the reason / decider / lean / line on every transaction, news judged on public letters, published injuries with bending, rumours from real activity, power rankings, and the #10 soak checks. | 3 (#11 approved 2026-11-21) | Large |
| 5 | **Topics 7–8 (headless)** | The existing brief `topics-7-8-implementation.md` (to-do list, suggestions and delegation, Why? provenance, difficulty presets, setup), **refreshed** for everything approved since 2026-11-18 (#24 words, #25 / #36 fog, #9, #10). | Can run before or after 3–4; best after 4 so delegation uses the decision loop | Large |
| 6 | **#34 position values** | Read `data/players/position-values.json` into #9's `pos` and the market weights. | The sim's second #34 round marking the file ready, and Rob's review | Small |
| 7 | **Practice-squad protections to the pro rule** (#12, Rob 2026-11-21) | `classic-pro.json` `practiceSquadProtectionScope` "season" → "week" (up to 4 at a time, any weeks); each protection gets a length (indefinitely, X weeks, this week only); the user's choice comes with the Wednesday injury report; AI teams re-protect weekly by #9 value and poaching risk. | Merge | Small |

**Not queued (still in design):** #12 roster management (next in Roster and market), groups 6b–11 and the rest of
the backlog.
