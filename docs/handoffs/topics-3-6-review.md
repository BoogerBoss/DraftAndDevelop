# Topics 3–6 — review pack

_For Rob, 2026-11-17. Branch `mgmt/topics-3-6` (MG16–MG33, one commit per milestone, not pushed, not merged).
Merging into `main` is your call. Every number below comes from the default seed (2027) on the 32-team league._

## 1. Regenerate

From `E:\football\.claude\worktrees\topics-1-2`:

```
cmake --build build/all --config Release
build\all\mgmt\Release\footballmgmt_tests.exe
build\all\tools\league\Release\league.exe --out docs\reports --seed 2027
ctest --test-dir build\all\tools\league -C Release
```

- The tests take about 2 minutes (185 cases).
- `league.exe` takes about 5 minutes: 10 league years day by day, every day checked for roster and cap
  legality. It writes the Markdown reports, the JSON (`docs\reports\json`, documented in `SCHEMA.md`) and
  `docs\reports\index.html`.
- CTest takes about 7 minutes: both leagues (32 and 8 teams), the JSON contract and a headless viewer
  check of every tab.
- The 20-season soak below is a separate run (about 12 minutes):
  `league.exe --out build\soak20 --seed 2027 --franchise-years 20 --no-viewer`. Its report is in
  [soak-20-seasons.md](../reports/franchise/soak-20-seasons.md).

## 2. Viewer pages to open first

Double-click `docs\reports\index.html` (it works offline). Then look at these, in this order:

| # | Tab | What to judge |
|---|---|---|
| 1 | **Business** | The league table (revenue, tickets, merchandise, player cash, result, fill, fan confidence, atmosphere), then one team: budget by area against the owner's limits, the seven fan types, the ticket demand curve (revenue peaks at the sell-out price, max price loses), the business staff with strength and drawback, past seasons, every home gate |
| 2 | **Owner** | Personality (the GM's fogged read vs the truth), this season's goals and the vision, standing with its trend, reviews, emergency meetings, talks, and every firing in the league |
| 3 | **League health** | The soak checks and the per-season table: ages, careers, peaks, cap use, dead money, churn, holdouts |
| 4 | **Market** | Free-agent prices by position against the model, stars reaching free agency |
| 5 | **Morale**, **Locker room**, **Club**, **Storyteller** | Topic 5: mood reasons, the room's groups and captains, approval, identity, rivalries, stories with their causes, press conferences, news |
| 6 | **Practice**, **Injury report**, **Coaches & facilities**, **Game plan** | Topic 4: the practice week, the Wednesday report, coach traits and facility levels, game plans and tendencies |
| 7 | **Trades**, **Talent flow**, **Cap**, **Free agency** | Topic 3: the year's moves |

## 3. Top 15 inferences to review

Sorted by impact on play and the cost of changing them later. The full log has 177 rows:
[topics-3-6-inferences.md](topics-3-6-inferences.md).

| # | Row | What I chose | Why it matters |
|---|---|---|---|
| 1 | #128–131, #183–185 | The market: prices follow the market model; value for money in base-season dollars (#183); a late veteran market (#184: veterans hold out early and settle late, weekly to week 8); the star report split (#185). | 20 seasons: cap use 90.6 %; 12 % of veterans sign at camp or later, 23 % never; 3–8 stars aged 29 or under reach free agency a year. Open: RB, S and LB top contracts (one 58–94 price scale for every position). |
| 2 | #167 | Revenue scale in 2027 dollars: TV $520M a team, ticket reference prices $125–215, premium seats, concessions, merchandise. Sponsors are left for later. Revenue averages about 2.05× the cap; the best / worst spread is only about 1.3. | The real spread is nearer 2×, because local revenue (sponsors, bigger stadium premiums) varies much more than it does here. |
| 3 | #168, #178 | Ticket demand: elasticity 1.6. Since your review (#178) the price is set once a season from three seasons of form, games move ±10 % around it, never below 0.85×. Max price loses money and costs fan satisfaction. | This is the main business lever. Attendance averages about 94 %; a club losing for years drops to 65–80 % and can lose money at the gate. |
| 4 | #163, #165, #179 | Owners give a GM at least 2 full seasons. A GM is fired after 6 game weeks at Very low, or at the review when standing is Very low and the primary goal was missed. The head coach goes too half the time. | 20 seasons: 4.4 GMs fired a year, 0–7 in any season (no waves since GM tenure is staggered at the start, #179); 2.2 head coaches. Real leagues change about 6 coaches a year; coach firings without a GM change don't exist yet. |
| 5 | #169 | Budget = revenue × (1 − owner's share of 15–32 %). Player cash comes first, then 7 areas with minimums and maximums. | Only facilities and marketing change anything yet (see gaps). Owners keep large margins (about $300–600M a year). |
| 6 | #172 | Atmosphere gives the home side (atmosphere − 60) × 0.03 strength, about ±0.7. | This is a new home-field input. The sim should turn it into crowd noise (sim notes §3.6). |
| 7 | #173 | The cap two seasons out grows with league revenue, clamped to 0–10 %. | 20 seasons: $325M → $1,006M (about 6.1 % a year). |
| 8a | #179, #180 | Owner visions: 62 in owner.json (4 parked until sponsors, stadium projects, team sales and owner meddling exist), drawn from the owner's personality and the club's situation, scored by mode (any / count / every / average / end). A fired GM's successor starts in the fog. First pass: targets need tuning. | 20 seasons: 53 different visions drawn, 45 % met. Never met so far: a clean house, a rival sweep, a late-round Pro Bowler, fan base growth, a big free agent. Always met: no Unhappy players, families back, keep the fans. |
| 8 | #171, #177 | Seven fan types with drivers; fan confidence is the fans' approval group. Each season the mix drifts 10 % back toward the club's own. | This drives attendance, merchandise and the owner's fan goal. Casual fans still run high (19–34 %). |
| 9 | #166, #176 | A last-resort cap dump, ending in a forced swap if no one accepts. | It only fires when a roster of guaranteed rookie deals can't get under the cap. It is rare, but it is a trade no GM agreed to. |
| 10 | #114, #94 | Holdout rules (3+ accrued seasons, an ambition / professionalism gate, teams extending first). | 20 seasons: about 5–6 a year, almost all hold-ins; real holdouts are rare. |
| 11 | #142 | Morale levels and their thresholds. | The spread is narrow: 96 % Content, 3 % Happy, 1 % Unsettled over the last 5 seasons. The storyteller has less to work with than it should. |
| 12 | #156 | The storyteller's thresholds (boiling point 13, hot seat after 3 straight losses, a blowout = 28+). | About 90 stories a season in a 32-team league. |
| 13 | #102 | The game plan model (edges from matchups, readable tendencies). | It feeds the placeholder results until the sim plays the games. |
| 14 | #133 | Placeholder injuries: about 750 a season (about 23 a team). | This waits for the sim's contact model (sim notes §3.4). |
| 15 | #93, #98, #181 | Roster age policy (headroom, age penalty, rookie keep bonus) and a mature starting league (#181: older starters, younger depth, talent at the long-run level). Peak ages are measured on careers of 4+ seasons, as the development soak does. | 20 seasons: every position peaks on target (QB 30, OL 28, S 27, CB 26); mean career 4.8; mean overall flat at 69–71 from the first season (it used to climb from 67.5 for five years). Mean age 26.1, just under 26.2. |

## 4. The 20-season soak (every system on)

`--franchise-years 20`, 2027–2046:

- 7,305 days checked, 0 with a roster or cap violation.
- 43 checks: 0 FAIL, 6 watch (rerun 2026-11-18 after the ticket pricing, #178, owner visions, #179-180, the mature start and peak measurement, #181, the market fix, #183, and the late veteran market, #184–185).
- Rows for cap, dead money, holdouts, trades, signings, firings, attendance and revenue spread are from the rerun; the free-agent price, morale, injury, fan, cap growth, age and talent rows are from the first run (they barely depend on tickets). The full refreshed report is [soak-20-seasons.md](../reports/franchise/soak-20-seasons.md).
- Figures are the last 5 seasons unless the row says otherwise. Losing seasons: 8 of 640 club-seasons, mostly bonus-heavy years; Cleveland 2032 (65 % fill) is the first loss from the gate.

| Area | Number | Target |
|---|---|---|
| Cap use at week 1 | 90.6 % | 88–99 % |
| Dead money | 8.8 % of the cap | 3–12 % |
| Free-agent prices, top five, % of the cap | QB 15.3, Edge 12.3, WR 10.9, DL 9.9, OL 7.8, CB 5.4, TE 4.6, S 3.6, LB 3.0, RB 1.9, K 1.4 | The market model's own values (QB 15.5, Edge 11.8, WR 12.1, DL 9.8) |
| Free-agent medians, % of the cap | WR 2.5, OL 2.3, Edge 2.2, DL 1.7, TE 1.2, CB 1.2, S 1.0, LB 0.7, RB 0.4; QB 4.3 | — |
| Holdouts + hold-ins a year | 7.2 (almost all hold-ins) | 2–6 (watch) |
| Trades a year | 96 (7.8 cap dumps, watch: 2–6) | 85–110 |
| Free-agent signings a year | 694; veterans 30+: 12 % sign at camp or later, 23 % never | 300–1,200 |
| Injuries a year | about 750 (712–803; about 23 a team) | Placeholder |
| Morale | 96.3 % Content, 2.8 % Happy, 0.9 % Unsettled, 0 Unhappy or worse | Wider spread wanted (watch) |
| Owner firings | 3.4 GMs a season over the last 5 (no waves); head coaches only with a GM | GMs 2–7 |
| Attendance | League mean 94.3 % (last 5); 92.8–95.9 % a season in the first rerun; about 2.5 clubs under 85 % a season, 13 club-seasons under 75 % in 20 years (lowest 56 %) | 88–100 % |
| Revenue spread | Best / worst team 1.29 (last 5 seasons) | 1.3–2.6 (watch, low) |
| Fan confidence | Team means 40–80, league mean 56 → 63 over the run | — |
| Operating result | League mean $195M (2029) → $612M (2046) | Owners' margins are high |
| Cap | $325M (2027) → $1,006M (2046), about 6.1 % a year from league revenue | — |
| Ages and careers | Mean age 26.1, 30+ 14 %, median retirement 28, mean career 4.8 seasons (counting seasons before the simulation); every position peaks on target | 26.2–26.9, 14–19 %, 27–29, 4.5–6 |
| Talent | Mean rostered overall 69.9, 41 players at 90+, flat from 2027 (slope −0.01 a season) | 60–72, 20–80 |

## 5. Known gaps

- **Budget areas without effect:** football staff, scouting, medical, travel and business staff are budgeted
  within their limits but don't yet change their departments. Staff salaries aren't modelled. Facilities
  (upkeep, purchases with the president's discount), marketing (fan growth and satisfaction) and player cash
  (the 90 % floor) do act.
- **The user's levers:** the full business layer has no UI yet. Headless, every team runs the delegate layer (was "light"; renamed in Topic 9 7a),
  with a priority from the owner's motive. Ticket pricing has one general tier plus premium seats; season and
  single tickets aren't split.
- **Later by design (v1 table):**
  - sponsors and naming rights;
  - stadium projects, relocation, team sale;
  - staff, off-field and league stories;
  - owner meddling beyond the storyteller.
- **Head coaches** are only fired along with a GM.
- **Market:** RB, S and LB top contracts sit below their real shares (one price scale for every position);
  cap dumps (7.8) and hold-ins (7.2) a year run a little high. The revenue spread between clubs is too narrow (row 2).
- **Morale** clusters at Content (row 11). LS mean age 28 (target 30–31.5). In the first season about 14 rookies a team make the roster (normal
  is 9): the world starts with no free agents, so camps fill with undrafted rookies.
- **The sim:** results are still the placeholder model. Every on-field hook (depth and packages, game plans,
  practice and rust, injuries and wear, morale, atmosphere) is in
  [sim-integration-notes.md](sim-integration-notes.md) §3; nothing under `sim/` or `unreal/` was touched.
- **Cap-dump safety net:** a forced swap (#176) can move a player the partner didn't choose. It only fires
  when nothing else makes a team legal.
- **Practice and health (#22, #32):** built on today's yearly development through `practice_growth()`;
  not built yet: the in-game energy model (sim), the short week, the A4 duty holders for running practice, the
  UI levers (rep tags, group moves, saved presets), the offseason programme by phase, career load's effects.
  20 seasons: cap use 81.5 % in the last 5 (a late dip every run shows; watch). A test variant found one team
  $0.9M over the cap for 38 days (April-May 2040): a cap-compliance gap to fix.
- **Practice reports, joint practices, injury types (#28, #19, #33 build-now parts, #31):** the duty layout
  uses an implied load for A4's unbuilt duties (so coordinators are stretched and the AI moves reports to a
  position coach); coach relationships, preseason games and travel cost are stand-ins or missing for joint
  practices; owed injury losses, the recovery multiplier and potential loss wait for the progression rebuild
  (today's permanent loss now starts at Severe, 9+ games). 10 seasons: 0 FAIL; mean overall trend -0.22 a
  season (was -0.17; watch), RB wear 0.64 and WR 0.30 at the edges, revenue spread 1.29 (just under 1.3).
