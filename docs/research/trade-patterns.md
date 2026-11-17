# Real NFL trade volume and patterns (research for MG24M trades), 2026-11-17

Purpose: set targets for the AI trade logic in [mg23-market-changes.md](../handoffs/mg23-market-changes.md)
section 1 (trades) and section 5 (pick values by class quality). The MG23 soak made about 14 trades a year;
the handoff's targets were 25–50 player trades and 15–30 draft-day pick trades a year.

## Summary

- **Both handoff targets are too low for the modern NFL.** Player trades have run about **48–70 a year
  since 2023** (PFR logs: 48, 57, 63, 70); 25 a year was the 2016 level. Draft-weekend trades run
  **about 28–43 a draft** (2017–2025 median about 35; 2020 low 25–29, 2023 record 43). The whole league year
  has **about 85–110 trades**; NFL Network counted 110 in 2026, the most since at least 1990.
- **Player trades come in three bursts of about equal size.** Over 2023–2026, the pre-draft/free-agency
  window (March–April) had about 30 %, the August cut-down about 33 % and the in-season deadline window
  about 32 %. Draft weekend and May–July add a few each.
- **Most player trades are small.** About 55–65 % return only 5th–7th-round or conditional picks: backups,
  kickers and cut-down casualties. Deals that use a 1st or 2nd-round pick are rarer (about 5–10 a year), and
  stars (All-Pro level) move about 3–4 times a year.
- **The deadline has grown.** Deadline day went from about 1 player trade (2010–2016) to 6–10 (2022–2026).
  In-season trades went from fewer than 12 a year before 2018 to 15–22.
- **Draft-day trade prices follow the Jimmy Johnson chart** (teams' implied values still match it closely),
  not the analytics charts. Teams trading up paid about **38 % over the Fitzgerald-Spielberger chart** in 2025.
- **Future picks:** the market discounts them by about **one round (about 50 %)**, and future 1sts even more
  in pick-for-pick deals. In star trades, though, future 1sts are the standard currency at near full value.
  Analysts (OTC, Massey-Thaler) say the market discount is too steep.
- **Class strength:** true first-round class value varies a lot from year to year (OTC: 2 %–6.8 % of the cap
  per player). Later rounds are stable. Teams' trade prices show only anecdotal adjustment for class
  strength, which supports small, round-1-weighted modifiers like the handoff's.

## 1. Trades per league year

Source: Pro Football Rumors (PFR) yearly trade logs, counted by date, plus outlet counts where the log
was missing. For **2023 onward, PFR logs leave out pick-for-pick swaps**, so pick-only draft trades come from
draft trackers. "Player trades" = any trade involving at least one player.

| Year | Pre-draft (Mar–Apr) | Draft weekend (all) | Of which pick-only | May–Jul | Aug cut-down | In-season to deadline | Player trades | All trades |
|---|---|---|---|---|---|---|---|---|
| 2016 | 8 | 24 | 23 | 1 | 12 | 5 | 25 | 50 |
| 2017 | 11 | 37 (38–39 per NFL.com/theScore) | 36 | 5 | 12 | 27* | 56 | 92 |
| 2018 | 25 | 39 | 34 | 3 | 19 | 11 (12 per CBS) | 62 | 97 |
| 2019 | 14 | 39–40 (record then) | 36 | 3 | 7+ (log stops 28 Aug) | ~12–15 (log missing) | ~40–45 est. | ~80 est. |
| 2020 | n/f | 25–29 (PFF 25 pick-for-pick; CBS 29) | ~25 | n/f | n/f | 15 | n/f | n/f |
| 2021 | n/f | n/f (49 trades involved 2021 picks, offseason + draft) | n/f | n/f | n/f | 16 | n/f | n/f |
| 2022 | n/f | 35 | ~33 | n/f | n/f | 22 (record then) | n/f | n/f |
| 2023 | 12 | 43 (record) | ~41 | 3 | 17 | 16 | 48 | ~90 |
| 2024 | 19 | 28–29 | ~27 | 1 | 18 | 18–19 | 57 | ~85 |
| 2025 | 15 | 35 | ~34 | 4 | 21 | 22 (most since 1995) | 63 | ~97 |
| 2026 | 24 (21 per USA Today; 2nd-most since 2016) | 22+ through day 2 (8 in R1) | n/f | 4 | 23 | 18–19 | 70 | 110 (NFL Network) |

\* 2017's window runs from 1 September, so it includes cut-down trades (cut-down day was 2 September); true
in-season deals were roughly 12–15. "n/f" = no reliable count found. Draft-weekend player trades are listed
under "draft weekend" and counted in "player trades".

**Player trades by window, 2023–2026 average (all four years from PFR logs):**

| Window | Avg / year | Share |
|---|---|---|
| Pre-draft / free agency (Mar–Apr) | 17.5 | 30 % |
| Draft weekend (player involved) | 1.8 | 3 % |
| May–July | 3.0 | 5 % |
| August cut-down | 19.8 | 33 % |
| In-season to deadline | 18.8 | 32 % |
| **Total** | **~60** | |

**Pre-draft trades are rising:** 8 (2016) → 25 (2018, the high) → 12–19 (2023–25) → 21–24 (2026).

### Cap dumps / salary relief
True "pay to dump" trades, where a team attaches a pick to shed salary, are **rare: 0–2 a year**. The
classic case is Houston sending Brock Osweiler and a 2018 2nd to Cleveland in 2017 for a 4th and 6th to shed
$16M of guaranteed salary; commentators called it almost unheard of in the NFL. Cap motives drive many
more deals indirectly, about **3–8 a year**:
- Sellers take **dead money** to move a contract: Buffalo took about $31M of dead cap to trade Stefon
  Diggs (2024) and still got a 2nd. Carolina took $14.6M of dead cap trading D.J. Moore in the 2023 No. 1
  pick deal.
- **Salary retention**, done in the NFL by converting salary to bonus before the trade, or by paying part
  of it: the Rams paid $5M of Allen Robinson's salary (2023, for pick 234). The Jets paid part of Zach Wilson's
  salary (2024, swapping a 6th for a 7th). Cleveland absorbed salary on Amari Cooper (2024) and so got a
  3rd + 6th instead of the expected 4th + 6th.
- Bad-contract swaps: Minkah Fitzpatrick for Jalen Ramsey + Jonnu Smith (2025), with only late picks moving.
- Stated cap goals in big deals: Titans (Simmons, 2026) and Browns (Garrett, 2026) both cited $20–30M of
  cap savings alongside the picks.
- Most August trades are roster-squeeze moves (a player who would be cut fetches a 6th/7th), not cap dumps.

## 2. Draft-day trades

| Measure | Value | Source |
|---|---|---|
| Trades per draft weekend | 24 (2016), 37–39 (2017), 39 (2018), 40 (2019), 25–29 (2020), 35 (2022), 43 (2023), 28–29 (2024), 35 (2025) | PFR logs, CBS, ESPN, theScore, PFF |
| Typical range | **28–40** (median ~35) | |
| Day-1 (round 1) trades | **avg 5.5 a draft (2016–25)**, high 9 (2022), 8 in 2026; 2025 had only the Giants' trade back into R1 on Thursday night | PFF, CBS |
| Trades involving picks 1–10 | avg 1.3 a draft; ≤1 in six of seven years to 2025 | PFF |
| Trades involving picks 23–32 | avg 3.5 a draft (often teams trading back into R1) | PFF |
| First-round picks that changed hands (any time) | 10 (2021), 18 (2022 record), 16 (2023), 10 (2024), 6 (2025, tied fewest in 40 drafts); typical 10–12 | NFL.com |
| Picks traded per draft (any time) | 128–148, avg 142 (just over half of all picks) | NFL.com |
| Late first round (last 10 picks) traded at least once | 46 % | NFL.com |
| Trades per team per draft, last five drafts | league avg 4.2; Chiefs/Rams/Vikings 5.8, Eagles 5.6, Chargers 1.4 | NFL.com |

**Quarterbacks drive the top-of-round trade-ups:** 11 QB trade-ups in round 1 from 2016 to 2025 (Mahomes 27→10,
Watson 25→12, Allen 12→7, Fields 20→11, Dart 34→25, etc.).

### Pick-value charts

| Chart | Shape | #1 | #16 | #32 | Used for |
|---|---|---|---|---|---|
| Jimmy Johnson (1990s) | Very steep at the top; #10 = 43 % of #1 | 3000 | 1000 | 590 | The market still trades on it (PFF; ProFootballLogic) |
| Rich Hill (2017, built from real trades) | Flatter, fits recent trades better | 1000 | ~ | ~ | Describes actual prices |
| Fitzgerald-Spielberger (OTC, built from second-contract value) | Flat in the middle; #10 ≈ 60 % of #1 | 3000 | 1595 | ~1100 | Value-based reference |
| Massey-Thaler / PFF WAR | Flattest; top picks overvalued by the market | – | – | – | Academic / surplus value |

**What teams pay vs the charts:**
- ProFootballLogic (216 pick-only trades, 2011–2018): implied values "closely match" Johnson. The market
  values #1 at about 4.5× #33, far steeper than value models.
- OTC, 17 trade-ups near the top of the 2025 draft: every team trading up paid over F-S, **mean about 40 %
  (aggregate 38 %), range 0 %–95 %**. The Giants paid +95 % for Dart, Jacksonville +53 % for Hunter at #2.
- 278 pick-for-pick packages (2011–2020) were on average within about 435 F-S points of each other, so
  trades are priced off a shared chart with a premium to the team moving up.
- Massey & Thaler (2005/2013): the market overvalues top picks. Surplus value (performance value minus pay)
  *rises* through round 1 and peaks around the early 2nd round. The #1 pick has the lowest surplus of round 1.

### Future-pick discount

| View | Discount | Source |
|---|---|---|
| Market rule of thumb | **One full round**: next year's 2nd ≈ this year's 3rd | OTC, ProFootballLogic |
| Market, measured | About 50 % of current-year value; **future 1sts below 40 %** (46 trades, 2011–18) | ProFootballLogic |
| Market, measured | Implied discount rate of about 136 % a year | Massey & Thaler |
| Market, measured | Future picks worth about one third of current ones; one example implied an 85 % discount | SIS |
| Survey of decision makers | Next year's pick 5 = 64 if this year's = 100 (36 % off) | PLOS ONE 2024 (VU) |
| Analysts (normative) | Value a future 1st at about pick 16 (OTC) or about 20 % off (pick 23–24); no discount for rounds 2–7 | OTC |

**In player trades, future 1sts carry near full value.** Stars are bought with future 1sts at
face value: Gardner (two 1sts), Parsons (two 1sts + Kenny Clark), Simmons (two 1sts), Q. Williams (a 1st +
a 2nd + Mazi Smith), A.J. Brown (2028 1st), Jordan Davis (2027 1st + 2029 2nd). Picks 2+ years out get little
further discount in the market data, but the sample is tiny (3 trades).

## 3. Player trades

**Positions (2023 PFR log, 49 player trades, main player per trade):**

| WR | OL | CB | EDGE | K | TE | QB | DL | S | RB | LB |
|---|---|---|---|---|---|---|---|---|---|---|
| 9 (18 %) | 8 (16 %) | 6 (12 %) | 5 (10 %) | 5 (10 %) | 4 (8 %) | 4 (8 %) | 3 (6 %) | 2 (4 %) | 2 (4 %) | 1 (2 %) |

WR, CB and pass rushers lead the meaningful deals. OL and kickers dominate the August cut-down swaps, where a
team with a surplus at a position sells to one short of it.

**Returns (share of player trades):**

| Return | 2024 | 2025 | 2026 |
|---|---|---|---|
| Only 5th–7th-round or conditional picks (or a pick swap) | 36 / 57 (63 %) | 40 / 63 (63 %) | 39 / 73 (53 %) |
| Involves a 1st or 2nd-round pick | 2 | 5 | ~10 |
| Player-for-player swaps | 2+ | 2 | 5 |

Other numbers:
- Trades involving any 1st or 2nd-round pick averaged 13.8 a year in 2012–16 and 20.4 a year from 2022
  on (TSN/ESPN), counting draft trades.
- Trades involving a first- or second-team All-Pro averaged **3.6 a season (2017–2025)**.
- **Conditional picks** appear in about **20–25 %** of trades (2016: 11 of 50; mostly 6th/7th picks
  that rise with playing time). They are common for rentals; a conditional pick may return if the player leaves
  in free agency.

**Typical price by player tier (recent deals):**

| Tier | Typical return | Examples |
|---|---|---|
| Elite young star (All-Pro, age 25–27, wants or has a big deal) | Two 1sts, or a 1st + a good player | Parsons 2025 (two 1sts + Clark), Gardner 2025 (two 1sts), Simmons 2026, Ramsey 2019 |
| Star past 28 or on a big contract | A 1st + extras, or a 2nd–3rd | Garrett 2026 (Verse + 1st + 2nd + 3rd), Tunsil 2025 (3rd + 2nd + 4th + 7th), Diggs 2024 (2nd), Adams 2024 (conditional 3rd), Cooper 2024 (3rd), Q. Nelson 2026 (3rd + 5th) |
| Good starter | 2nd–4th | Burns 2024 (#39 + #141 + 5th), Metcalf 2025 (#52 + #223), Bates 2026 (2nd + 5th), Pickens 2025 (3rd + 5th) |
| Veteran rental at the deadline | 3rd–6th | Montez Sweat 2023 (2nd), Chase Young 2023 (3rd), Buckner 2026 (4th) |
| Backup / August surplus / kicker | 6th–7th, conditional, or swap of late picks | most August trades |
| Starting QB (veteran) | 3rd–1st package | Rodgers 2023 (#13 + #42 + #207 + conditional 2nd), Cousins 2026 (3rd) |

**Age and contract.** No aggregate source was found. From the logs: the big deals go two ways. Young stars
(24–27) who want or just got a top extension go for 1sts. Veterans 28+, often in the last 1–2 years of a deal
and on a team out of contention, go for Day-2/3 picks. The acquiring team usually extends the star at once
(Parsons, Gardner, Burns).

## 4. Deadline behaviour

| Measure | Value |
|---|---|
| Deadline-day trades | 2015: 0; 2010–16 avg about 1 player trade; 2022: 10 (record since 1990); 2023–24: ≥6; 2025: 8; 2026: 6 |
| Deadline-week trades | 2013–16: 9 in total (~2/yr); 2017–21: avg 7.8/yr; 2022: 15; 2025: 14 |
| In-season trades | ≤11 most years to 2017; 15 (2020), 16 (2021), 22 (2022), 16 (2023), 19 (2024), 22 (2025), 18–19 (2026); 7-year avg 17.4 |

**Why it rose (CBS, TSN, ESPN):**
- The deadline moved later: after week 6 before 2012, week 8 from 2012, week 9 with the 17-game season.
  Records are clearer by then.
- Copycat "win now with picks" approach after the Rams' Super Bowl.
- Fast cap growth: $200M to $300M in four years, about 10.6 % a year, so absorbing salary is easier.
- Player leverage: trade requests, hold-ins.
- Coaching turnover and less patience (10 head coaches replaced in 2026).
- Analytics on comparable deals.

**Buyers vs sellers.** No aggregate source gives a record split. The examples follow the expected pattern:
- **Sellers** are clearly out of the race: Jets 2025 (Gardner, Q. Williams), Colts 2026 (2-7 after a
  five-game skid: Nelson, Buckner), Titans 2026 (Simmons).
- **Buyers** are mostly contenders (Colts 7-2 for Gardner in 2025, Rams, Bills, Jaguars).
- A few **middling teams buy anyway**: Cowboys at 3-5-1 for Q. Williams. Some **sellers trade players who
  aren't rentals** (Gardner, a 25-year-old on a new extension).
- Rental returns are usually **3rd round or later**. A 1st appears only for long-contract young stars.

## 5. Team and GM behaviour

| Measure | Most active | Least active | Spread |
|---|---|---|---|
| Draft trades per draft (last five drafts) | Chiefs, Rams, Vikings 5.8; Eagles 5.6; Browns 5.2 | Chargers 1.4 (7 in five drafts) | about 4× |
| Deadline-week trades 2013–2022 (per team) | Patriots 10; Broncos, 49ers, Jets 8 | Raiders, Bengals, Vikings, Colts, Panthers 1 | about 10× |
| Trades in one year | Eagles 12 (2025); Eagles tied the record of 8 trades in one draft (2023, 2024) | Chargers: no trade at all involving a 2021 pick | |

**Each GM leans one way:**
- Mostly down: Les Snead (Rams) 25 trades down / 15 up; John Schneider (Seahawks) 24 / 13; Chris Ballard
  (Colts) 15 / 5. The Patriots and Bengals have not traded up in round 1 this decade.
- Mostly up: Mickey Loomis (Saints) 20 trades up / 0 down; Brett Veach (Chiefs) 15 up; Jason Licht (Bucs)
  15 up.

**What makes a GM active** (from the sources):
1. A win-now mandate or a contending window (Rams, Eagles, Chiefs).
2. Cap flexibility, or willingness to take on dead money.
3. A "picks are currency" philosophy versus a draft-and-develop one (Ravens and Chargers rarely move their 1st).
4. Many extra picks: rebuilding teams with extra picks trade down; contenders trade up.
5. GM tenure and job security: new regimes clear out contracts in March and August.

## 6. Pick value and draft-class strength

**The evidence is weak but points the same way as the handoff:**
- **True class quality varies most in round 1.** OTC measured the average second-contract value per drafted
  player (% of cap, 2011–2019 classes):

  | Round | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
  |---|---|---|---|---|---|---|---|
  | Mean | 5.3 % | 3.2 % | 2.5 % | 1.6 % | 1.3 % | 0.8 % | 0.5 % |
  | Std dev across classes | 1.5 % (28 %) | 0.5 % (16 %) | 0.5 % (20 %) | 0.3 % | 0.2 % | 0.2 % | 0.2 % |

  Round-1 classes ranged from 2.0 % (2015) to 6.8 % (2019). In relative terms the true spread (about ±28 % for
  one standard deviation) is **wider** than the handoff's ±15 % for round 1. A perceived-value modifier that is
  smaller than the true spread is realistic, because teams can't see the truth.
- **Trade behaviour, anecdotally:**
  - In a class seen as weak, teams hold or push picks into the next year. The 2025 class was rated weak at the
    top and had the fewest first-rounders traded in 40 drafts (6). Ahead of 2026, teams "covet their 2027
    picks" (PFF), and the 2026 offseason saw many 1sts used in player deals.
  - A strong middle of round 1 with no consensus top prospects was expected to cause more trading in rounds 1–2
    (ESPN 2025 preview).
  - Strong position groups (e.g. the 2024 QB class: six QBs in the top 12) cause trade-ups at that position.
- **No study found** measures chart-price changes by class strength. Price premiums are driven mainly by
  QB need and by a team's own board (the 2025 trade-ups ranged from +0 % to +95 % over F-S).

## Recommended targets for the game (32 teams, per league year)

| Type | Target (range) | Centre | Notes |
|---|---|---|---|
| **Player trades, total** | **40–70** | 55 | Replaces 25–50. If the AI cannot reach it yet, 35 is the floor for "feels like the NFL" |
| Offseason / free agency (Mar–Apr) | 12–24 | 17 | Cap-motivated, new GMs clearing contracts, veterans for Day-2/3 picks |
| Draft weekend, player involved | 1–4 | 2 | |
| May–July | 1–5 | 3 | Holdout/trade-request resolutions |
| Cut-down (Aug, before the 53) | 15–24 | 19 | Mostly backups, OL, K for 6th/7th or a late-pick swap. ~75 % have late or conditional returns |
| In-season to deadline | 15–22 | 18 | 5–14 in deadline week, **6–10 on deadline day** |
| Cap dumps (counted separately, overlaps windows) | 2–6 | 4 | Of these, pick-attached "pay to dump" 0–2 a year |
| Star trades (top ~3 % player, All-Pro level) | 2–5 | 3.5 | |
| Player trades with a 1st-round pick going out | 2–6 | 4 | Two 1sts only for elite players aged 25–27 |
| Share of player trades with only 5th–7th / conditional returns | 50–65 % | 60 % | |
| Conditional picks in trades | 15–25 % | 20 % | Mostly late picks that rise with playing time |
| **Draft-weekend pick-only trades** | **25–40** | 33 | Replaces 15–30 |
| … of which on round-1 night | 3–9 | 5.5 | Top-10 picks: 0–3 (avg 1.3); picks 23–32: about 3.5 |
| … of which include a future pick | 3–8 | 5 | Mostly round 1 trade-backs and Day-3 swaps |
| Pre-draft pick-only trades (Mar–Apr) | 0–3 | 1 | e.g. No. 1 overall to a QB-needy team |
| **All trades** | **75–110** | 90 | |
| Spread between teams | busiest about 4× the median for draft trades; most active 8–12 trades a year, least 0–2 | | Drive from the aggressive / cautious and win-now / rebuild GM scales |

Each GM should lean one way on the draft: about 1 GM in 4 should be a heavy trader-down (2:1 down), and about
1 in 6 a trader-up (3:1 up or more).

## Pick-chart recommendation

1. **Price on a Johnson-shaped market chart** (or Rich Hill, which fits recent trades). This is the chart AI
   teams use to judge offers: real prices still follow it. Keep a flatter value chart (Fitzgerald-Spielberger
   shape) only for the reporting / "who won" view, if one is wanted.
2. **Trade-up premium:** a team trading up to take a prospect who is high on its board pays **+5 % to +25 % on
   the market chart**. Typical +10 %; QB targets up to +40 %. This matches about +38 % on F-S in 2025.
   Aggressive GMs pay more. The seller's 105 % rule, measured on its own valuation, then clears the deal.
3. **Future-pick discount** (next year; values in data):
   - **Pick-for-pick trades (draft day):** value next year's pick at its **expected slot** (from the team's
     projected finish, default mid-round) **× 0.60**. That is about one round down, the market norm.
   - **Player trades:** **× 0.85**, because future 1sts are the standard currency for stars.
   - **Two years out:** ×0.55 and ×0.80 respectively (little further discount, as in the data).
   - The GM's patience / win-now scale shifts these by ±0.10. Rebuilders value future picks more; win-now
     teams less. A future 1st then counts as about a late 1st / early 2nd on draft day, and about a mid 1st
     in a star trade.
4. **Class-strength modifiers (section 5 of the handoff): keep as written** (round 1 ±8 / ±15 %, rounds 2–3 ±5 /
   ±10 %, rounds 4–7 ±3 / ±6 %, half for next year, none 2+ years out). The real round-1 spread is larger
   (OTC ±28 % for one standard deviation), so these perceived-value nudges are on the safe side. Rounds 4–7
   could even be smaller, since late-round class value hardly varies. Suggested side effect: a team that sees
   the current class as weak or barren should prefer moving its pick into next year (trade down for a future
   pick). This matches 2025–26 behaviour and adds future-pick trades.

## Caveats
- Counts differ by outlet (draft weekend vs whole process; pick swaps in or out; "in-season" from week 1 or
  from cut-down). Figures here are from the sources below; "n/f" means no reliable count was found. 2019–2022
  full-year logs were not available. 2017 in-season includes the September cut-down.
- Position, return-tier and age patterns come from one to three seasons of logs, not a long study.
- The 2026 numbers are for the season still in progress, complete through the 10 November deadline.

## Sources
- Pro Football Rumors trade logs: [2016](https://www.profootballrumors.com/2016-nfl-trades), [2017](https://www.profootballrumors.com/2017-nfl-trades), [2018](https://www.profootballrumors.com/2018-nfl-trades), [2019](https://www.profootballrumors.com/2019-nfl-trades), [2023](https://profootballrumors.com/2023/10/2023-nfl-trades), [2024](https://www.profootballrumors.com/2024/10/2024-nfl-trades), [2025](https://www.profootballrumors.com/2025/11/2025-nfl-trades), [2026](https://www.profootballrumors.com/2026/11/2026-nfl-trades)
- NFL.com, [NFL IQ: trade trends for the 2026 draft](https://www.nfl.com/news/nfl-iq-trade-trends-and-projected-moves-for-2026-nfl-draft) (picks traded per draft, trades per team, GM up/down records)
- PFF, [Recent history of first-round trades on draft night](https://www.pff.com/news/2026-nfl-draft-examining-the-recent-history-of-first-round-trades-on-draft-night)
- Over The Cap, [Valuing the trades of the 2025 draft](https://overthecap.com/valuing-the-trades-of-the-2025-nfl-draft); [Discounting of future draft picks](https://overthecap.com/discounting-of-future-nfl-draft-picks); [Fitzgerald-Spielberger chart](https://overthecap.com/?p=15949)
- ProFootballLogic, [How teams value draft picks](https://www.profootballlogic.com/articles/how-teams-value-draft-picks/)
- Massey & Thaler, [The Loser's Curse (NBER w11270)](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf); PFF, [Revisiting the loser's curse](https://www.pff.com/news/nfl-revisiting-the-losers-curse-the-surplus-value-of-draft-picks)
- SIS, [future-pick valuation](https://www.sportsinfosolutions.com/?p=7743); [PLOS ONE 2024 (VU repository)](https://vuir.vu.edu.au/48806/1/journal.pone.0311240.pdf)
- PFF, [Have teams changed the way they value picks?](https://www.pff.com/news/draft-spielberger-have-nfl-teams-changed-the-way-they-value-draft-picks-in-trades)
- TSN / ESPN, [How the trade deadline went from quiet to exciting](https://www.tsn.ca/nfl/article/how-the-nfl-trade-deadline-went-from-quiet-to-exciting-over-the-past-decade-n1-50349677/)
- CBS Sports, [Why the deadline evolved](https://cbssports.com/nfl/news/why-nfl-trade-deadline-evolved-from-afterthought-to-hectic-new-normal); [2020 draft: all 29 trades](https://www.cbssports.com/nfl/news/2020-nfl-draft-ranking-all-29-trades-from-saints-questionable-moves-to-affordable-round-1-deals-and-more); [2023 draft record](https://www.cbssports.com/nfl/news/2023-nfl-draft-teams-set-record-with-41-trades-with-majority-coming-on-day-3)
- ESPN, [Record 43 trades, 2023 draft](https://global.espn.com/nfl/story/_/id/36323003/teams-set-record-43-trades-2023-nfl-draft-weekend); [2025 draft trade tracker](https://www.espn.com/nfl/story/_/id/44771685)
- NFL.com, [2025 deadline tracker](https://www.nfl.com/news/nfl-trade-deadline-track-every-move-since-start-of-2025-regular-season); ClutchPoints, [2026 deadline in league history](https://clutchpoints.com/nfl/nfl-stories/nfl-news-where-2026-trade-deadline-falls-league-history); [teams with most deadline deals](https://clutchpoints.com/nfl/new-england-patriots/which-teams-made-most-nfl-trade-deadline-deals-last-10-years)
- Front Office Sports, [2024 deadline vs 2023](https://frontofficesports.com/2024-nfl-trade-deadline-more-active-than-2023)
- theScore, [2017 draft trade record](https://www.thescore.com/nfl/news/1291546); [2019 record](https://www.thescore.com/nfl/news/1751063)
- Osweiler trade: [Pro Football Rumors](https://www.profootballrumors.com/2017/03/texans-trade-brock-osweiler-to-browns); [ESPN](https://www.espn.com/blog/cleveland-browns/post/_/id/21714/browns-get-creative-with-cap-space-in-brock-osweiler-trade)
- Not reachable: Spotrac transaction pages (paywalled, HTTP 402). Pro-Football-Reference has trades by team only, not league-wide.
