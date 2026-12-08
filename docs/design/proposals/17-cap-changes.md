# #17 Cap changes — proposal

_Status: **approved 2026-11-27** (Rob: "Yes"; written 2026-11-18, refreshed 2026-11-27 against #15, #44, #49, #80, #95).
Group 10 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today

**Docs**
- **03 B1 / 00 §13:** cap **~$325M in 2027** (placeholder), "grows with league revenue"; cap floor = **90 % of the
  cap in cash per team over fixed blocks** (pro: 2024–26, then 2027–30; a team's shortfall is paid to its players at
  block end) **+ a 95 % league-wide cash minimum**; **full rollover**.
- **06 U8:** "The cap grows with league-wide revenue (rules data)." **06 O5:** the league TV deal is shared equally
  and has no lever. **06 U6:** budget = revenue minus the owner's share; player cash must meet the 90 % floor.
- **01 E22:** league crises (lockouts, cap spikes) are "later / TBD". **00 backlog "Dropped":** CBA and lockouts.
- **research/contract-figures-check.md:** real growth was +13.6 % (2024), +9.3 % (2025), +7.9 % (2026); its advice:
  "allow occasional bigger jumps (media deals) and a rare flat year". **genre-systems-review.md 1.4:** "nothing
  covers TV-deal spikes".
- **01 Rules (League and cap group):** "cap amount, growth and floor; rollover" are rule settings.

**Code and data (E:\football\mgmt, E:\football\data)**
- `data/rules/classic-pro.json` → `leagueAndCap`: `capAmount` 325,000,000 (2027), `capGrowthPercent` 6.0 ("until
  league revenue drives it"), `capFloorPercent` 90, `capFloorBlockYears` [2024, 2027, 2031] (then 4-year blocks),
  `leagueCashFloorPercent` 95, `capRollover` true.
- `data/business/business.json`: `revenueGrowth` 0.06 (**every** money figure, including TV, grows 6 % a year);
  `tvM` 520 (TV money per team, $M at 2027 prices); `capGrowth` { min 0.0, max 0.10 }.
- `business.cpp` `business_new_league_year`: at the start of league year *s* it fixes the caps for *s* and *s+1*
  and sets **s+2** = cap(s+1) × (1 + league revenue growth, clamped 0–10 %). So caps are known **two** years ahead.
  **If the business layer is Off, nothing is set** and `contracts.cpp` `league_cap` projects a flat
  `capGrowthPercent` (6 %).
- **Result today: the cap grows ~6 % every year.** A 6-season franchise run (seed 2027, measured 2026-11-18):
  2030 $387.1M → 2031 $410.7M (+6.1 %) → 2032 $436.4M (+6.3 %) → 2033 $461.6M (+5.8 %) → 2034 $490.8M (+6.3 %);
  2028–30 were exactly +6 % (the fallback). This is the "same every year" Rob wants gone.
- Everything priced as a **share of the cap** already scales: rookie scale, tags, tenders (`figures.json`), the
  market's asks (`market.json` `topShare`), and the **minimum salary** (`minimumGrowsWithCap: true`, MG24P).
  ⚠ **Docs disagree with code:** 03 B2 says the minimum rises "+$45K a year (not tied to the cap)"; the code comment
  says Rob chose cap-linked (MG24P). See Q7.
- **AI cap behaviour that exists:** `ai_front_load` (MG24P) moves later base salary into this year when a team is
  well under the cap before camp (`frontLoad` roomShare 0.06, useShare 0.8); `ai_make_cap_room` restructures, then
  cuts, then dumps contracts; `ai_resign_standin` extends when next year's committed cap + the ask stays under 97 %
  of next year's cap; new deals rise a flat `raisePerYear` 0.06.
- **Cash floor:** settled per team at each new block (`contracts.cpp`). The **95 % league-wide minimum is read but
  never enforced** (`(void)leagueCash`).

**Missing:** varied growth, TV deals, an announcement date and projection, AI planning around future caps, and
a cap that keeps working when your business layer is Off.

## Principles
1. **The cap follows league revenue.** Players get a fixed share of it (no CBA, so the share never changes); the cap
   moves only because revenue moves (06 U8).
2. **Never the same twice.** Normal growth varies by year type (flat / normal / big) and within its band; TV deals
   add jumps of different sizes at irregular intervals.
3. **Known on cap day (pro timing, Q1).** Next season's cap is a range from December and exact on cap day in late
   February; nothing is fixed further ahead.
   Planning is a skill, not luck.
4. **No crises here.** No CBA, no lockout, the cap never falls (a fall belongs to "league crises", 01 E22, later).
5. **Same rules for everyone.** AI teams plan with the same announcement and projection you see (their own staff's
   accuracy), and use the same tools (front-loading, restructures, rollover).
6. **The league runs whatever your business layer is.** League revenue and the cap never depend on whether *you*
   run the business (06 U7, 00 §14).

## The design

### 1. League revenue in three parts
League revenue for a season = **TV deal** + **other league revenue** (league sponsors, licensing, merchandise
share) + **local revenue** (every team's tickets, suites, concessions, local merchandise, playoffs; 06 O5).

The cap for season Y = cap(Y−1) × (1 + **league revenue growth** for Y), so the players' share stays constant and
no absolute calibration is needed (today's code already works by growth ratio).

**League revenue growth for Y = base growth (year type) + TV jump (if a new deal starts in Y) + a small
local term**, then the smoothing and floor rules (section 4).

### 2. Base growth: the year type
Each season gets a **year type**, drawn when it is announced (section 3). It describes the league's business
climate: in-deal TV escalators, sponsors, prices.

| Year type | Base chance | Base growth (drawn evenly in the band) | Feels like |
|---|---|---|---|
| **Flat** | 15 % | 0 – 2 % | A tight year; extensions get harder |
| **Normal** | 65 % | 3 – 6 % | The usual climb |
| **Big** | 20 % | 7 – 10 % | Room appears; free agency heats up |

- **Streaks are odds, not rules** (Rob 2026-11-27): the previous year's type has its chance ×1.5 (then
  renormalised), so eras can form. No hard guard; the soak checks long runs stay rare.
- **Never identical:** growth is a continuous draw within the band; the cap is rounded to $0.1M (as today).
- Average base growth ≈ 4.8 %; with TV jumps (section 5) the long-run average is ≈ 6 %, matching today's data.
- **The year type also drives prices.** The 6 % `revenueGrowth` used for every money figure (`business.json`,
  `inflation()`) becomes a cumulative **league price index** that grows by each year's base growth. Ticket prices,
  concessions, suites and TV money all move with the climate, so revenue and the cap stay consistent.

### 3. The local term (the sim's results matter)
Local revenue is the one part the league plays for. At each announcement:
**local term = (last season's league-wide local revenue growth − the price index growth) × local weight**,
clamped to **±1.5 points**. A league that filled stadiums, raised fan confidence and drew big playoff crowds
earns a slightly bigger cap; a league of empty seats a slightly smaller one. (Local weight ≈ local revenue's share
of league revenue; from data.)

### 4. Smoothing and the floor
- **The cap never falls.** Growth below 0 is set to 0.
- **No phase-in** (Rob 2026-11-27: "flooding teams with open space is a real thing"): a TV jump lands in full in
  its first season.

### 5. TV deals
The league holds **one national TV deal** (06 O5: shared equally, no lever).

| Item | Rule (placeholders) |
|---|---|
| **Deal length** | 5–11 seasons, weighted to 7–9. **The deal running at the save's start has 1–8 seasons left (random per save)**, so the first jump comes at a different time in every save |
| **In-deal growth** | Inside the year type's base growth (escalators are part of the climate) |
| **Jump size** (extra growth in the first season of the new deal) | **Modest** +4–8 % (35 %) · **Solid** +9–15 % (40 %) · **Blockbuster** +16–28 % (20 %) · **Disappointing** 0–3 % (5 %) |
| **What shifts the odds** | League-wide **fan confidence** and **international fans** (06 O7) over the deal's last 3 seasons, and the number of **games per season** (an extra game sold with the deal, #18): each moves weight one category up or down. Small, not a lever |
| **Timeline** | Deal ends after season E. **Talks open** at the start of league year E−1 (news; public projection range). **Deal signed** on a random date between October of E−1 and February of E (news; size and new length known). The jump applies to the **cap for E+1**, which is announced in March E (section 6) |

So every jump is known **at least a year before it hits**, and its rough size is rumoured a year before that.

### 6. The announcement: when and what (pro timing, Rob 2026-11-27)
- **December: the projection.** The league office sends every team a **range for next season's cap** (the year-type
  spread, plus the TV deal if one is signed or in talks). Your staff narrow it (below).
- **Cap day, late February** (a few weeks before the new league year and free agency): **next season's cap is
  announced exact**, with its year type ("2029 cap: $372.4M — a Normal year"). Last season's revenue is closed by
  then (`business_season_end` runs after the playoffs), so the local term uses real numbers.
- **Further out:** the season after that is only a wide public projection until its own December.
- **Change from today:** the code fixes two seasons ahead (s+2 at the start of s). Now nothing is exact until its
  cap day; you plan next year's deals on a range.
- **Your own projection:** your staff narrow the public range. Width from the **best cap management rating**
  (02 P9 job ratings, 1–20; everyone carries it, #163) among your GM, assistant GM and president of business operations: rating 20 →
  about a third of the public range, rating 1 → the public range. It can be wrong in the usual way of staff
  reads (a small bias, like scouts' biases, 02 P6). AI teams get the same from their own staff.

### 7. Cap floor interplay
- **The floor is 90 % of the sum of the block's caps** (03 B1), so a jump or a big year **inside a block raises
  that block's floor**. Because each cap is announced on cap day, before its league year starts, a block's final-year floor
  is exact when that year begins: no surprise shortfalls.
- **The floor is cash**, so front-loading (bonuses, front-loaded base) is the natural way to meet it in a flat year.
- **No league-wide minimum** (Rob 2026-11-27: if you hit 90 % you're done; a league-wide rule only confuses).
  Remove `leagueCashFloorPercent` (read today but never enforced).
- **Rollover** (full): banked room carries forward, so teams that front-load before a flat year carry room into it.
- **It's cash, not cap** (Rob asked 2026-11-27): the floor counts money actually paid in the block (salary, bonuses
  paid that year), so a signing bonus counts in full the year it's paid even though its cap hit is spread.
- **Guardrails so a rebuild can't trap you** (Rob 2026-11-27: add all five):
  1. **Floor tracker** on the cap screen: cash so far vs the block's floor, the yearly spend still needed, and a word
     (On track / Behind / Short).
  2. **Staff warning** when you fall behind pace; a to-do at each new league year in the block's last two years.
  3. **The owner's budget always covers it** (#49): the Players area's floor in the owner's letter is never below
     what the cap floor needs.
  4. **Plan mode** (#54) shows the floor when you plan a rebuild.
  5. **A missed floor is paid by the owner** outside your budget, and counts against your Money standing with him.

## What you see
Follows 09's layout rules: money is shown as numbers; year types and outlooks as words (09 6g).

| Where | What |
|---|---|
| **Cap table** (Transactions → Contracts → Cap table, 09 Sections; the negotiation screen, 09 5a; the planner, #11) | A **TV marker** on the column of a new deal's first season ("New TV deal", with its size once signed; "TV talks" while open) (Rob 2026-11-27). Season columns read: "**2028** $346.2M · Normal" (announced) and "**2029** projected $359–371M" (your staff's range; Why? shows the public range and whose rating narrows it). Later columns: "projected, wide" |
| **To-do (FYI)** on cap day | "2029 cap set at $372.4M (Normal year, +5.2 %)." In December: "2029 cap projected $362–380M (your staff: $368–376M)." |
| **News** | Cap day; "TV talks open (deal ends after 2031)"; rumours during talks with a range; "New TV deal: 9 seasons, a Solid jump — the 2032 cap rises about 12 %" |
| **Front Office Handbook** (09 6f) | Key dates: cap day, the TV deal's end season, block years for the floor; a concept page "How the cap grows" (factors and direction, no formulas, 00 §15) |
| **Cap floor** | Context column on the cap screen: "Block 2027–30: cash so far $X of the $Y floor" with a word state (On track / Behind / Short) |
| **Pro report** (03 #37) | Cap-trouble hints now include "Team X is set up badly for a flat year" |

No new screen; no new stop. Cap day and the December projection are to-do items.

## AI teams
AI GMs plan with **this year's cap (exact), next year's (their staff's range until cap day, then exact) and the
year after (the wide public projection)**,
the same information you have (principle 5). Their **Aggression** tendency (#44's scale, now the person's tendency, #95) picks where in the
projection they plan: cautious at the low end, aggressive at the midpoint.

| Situation | AI behaviour (all exist as tools; this sets when they're used) |
|---|---|
| **Flat year announced** | Front-load more now (raise `frontLoad` useShare toward 1.0) to bank rollover; fewer restructures and no void years (they push money into a tight year); extend fewer non-core veterans; cut or trade an ageing big contract a year early rather than in the flat year |
| **Big year or TV jump announced** | **Extend core players before the jump** (asks are anchored to a share of the cap, so a deal signed before the jump is cheaper in cap share); back-load new deals (raises follow the projected cap growth); restructure more freely; thrifty GMs still bank some room |
| **Contract raises** | `raisePerYear` (flat 0.06 today) becomes **the projected cap growth for those years**, so a deal's share of the cap stays steady. Win-now GMs back-load a little more; rebuilders front-load |
| **Players and agents** | Before a known jump, players prefer **shorter deals** (re-enter the market after it); before a flat year, longer security. A small term in the length preference (05 S1 contract length), weighted by financial ambition |
| **Cap floor** | At each new league year an AI team checks block cash to date + committed cash vs the floor; if it will miss, it front-loads or pays roster bonuses inside the block rather than handing the shortfall to players for nothing |
| **Business layer** | AI teams always run their business as Delegate (business.json); none of this depends on yours |

**Delegation never does anything stupid** (00 §15): your GM, when delegated, uses the same rules, at his cap
management rating's accuracy.

## Interactions
- **#18 Changes between seasons:** an extra regular-season game, more international games or a larger playoff are
  **revenue proposals** usually tied to TV talks; passing one moves the TV jump odds up a category (section 5)
  and adds gate revenue. International games grow international fans (06 O7), which feed the next deal.
- **#9 AI valuation:** market-clearing free-agent asks stay anchored to a **share of the current cap**, never
  compounded (genre review, Madden lesson). A big year raises prices in proportion; a flat year makes the market
  tight.
- **#11 Succession planner:** shows announced and projected caps beside future contracts.
- **#15 Owner model:** owners see "the cap jumps next year" and may set a season-start goal around it.
- **#49 Budget (refresh 2026-11-27):** the owner's letter at the new league year, a few weeks after cap day, sets the club budget
  knowing the cap; TV money
  reaches revenue in the season the cap jumps, so the Players area and the 90 % cash floor stay affordable. A TV jump
  is revenue, so it grows next year's budget through #49's growth rule. Team sponsors (#49 B7) are local revenue
  (they feed the local term).
- **#80 Team direction:** a contender spends into a big year; a rebuilder banks room before one.
- **#83 League office:** cap day and the TV deal are its announcements (a commissioner quote in the news).
- **#20 Enhanced soak:** adds the cap checks below.
- **Rules (01 E20):** `capGrowthPercent` stays as the **Fixed** option of a new rule setting (below); the
  committee never votes on cap rules (#18).

### Settings
- **Cap growth: Revenue (default) / Fixed %.** Fixed keeps today's flat rate for players who want it (Custom
  preset only). Locks at save start; changing it later means Commissioner mode (00 §15).

## Soak checks (feed #20)
Run 50 seasons × several seeds:
- Mean cap growth 5–7 %; standard deviation 3–5 points; flat years 10–20 %; big years 15–25 %; 3 of a kind in a row
  rare (under 2 % of runs); the cap never falls; no two consecutive seasons with the same growth to 0.1 %.
- TV deals every 5–11 seasons; jump sizes spread across all four categories over the seeds.
- AI cap health: teams over the cap after compliance = 0; teams paying a floor shortfall per block ≤ 2; dead money
  share of league cap stays in band through flat years (no "cap hell" spiral after a flat year).
- Top-5 free-agent APY as a share of the cap stays within ±15 % across jumps (prices scale, don't explode).
- More core extensions in the season before a jump than the season after; more front-load moves before flat years.

## Build notes
- **Data:** `business.json`: replace `revenueGrowth` with `yearTypes` (chance, band), `streakFactor`,
  `localTermMax`, `tvDeal` (length weights, jump categories and odds, odds shifters,
  talks and signing windows). `rules leagueAndCap`: add `capGrowthModel` ("revenue" | "fixed").
- **State (save):** league price index; per-season year type and growth; the TV deal (start, end, per-team value,
  status, signed date); projection ranges. Versioned save migration (09 7c).
- **Code:** move the cap step out of the business layer check (it must run when your layer is Off);
  `league_cap` reads announced caps and returns the projection midpoint (or the AI's chosen end) beyond them;
  `inflation()` reads the index; `ai_front_load`, `ai_resign_standin`, market raises and length preferences read the
  outlook; remove the unused league-wide 95 % setting.
- **Events:** December cap projection, cap day (late February), TV talks open, TV deal signed (dated, seeded per save).

## Questions for Rob
1. **Next season's cap fixed one year ahead, the season after only projected** (today's code fixes two ahead)?
   _Recommended: yes — it's what you asked for, and the projection keeps planning a skill._
2. **The cap never falls** (a fall waits for league crises, later)? _Recommended: yes._
3. **Phase-in: no more than +15 % in one year, the rest carried?** _Recommended: yes — big deals land over 2–3
   seasons, as real ones did._
4. **Include a rare "Disappointing" TV deal (0–3 %, 5 %)?** _Recommended: yes — it makes the TV wait a real gamble._
5. **Local term from the league's actual local revenue, ±1.5 points?** _Recommended: yes — small, but the sim's
   crowds and playoffs feed the cap._
6. **League-wide 95 % shortfall paid by the teams under 95 %, pro rata?** _Recommended: yes (today it isn't enforced)._
7. **Minimum salary: grows with the cap (code, MG24P) or +$45K a year (03 B2)?** _Recommended: grows with the cap;
   fix 03 B2 and 00 §13._
8. **Keep "Fixed %" cap growth as a Custom rule option?** _Recommended: yes, Custom only; Revenue is the default._
9. **Consistency:** extra regular-season game timing: #17 says the extra game is "sold with" the TV deal and shifts
   its jump odds; #18 votes it at the annual meeting and applies it the season after the vote, so a game voted while
   talks are open (March E−1) would start in season E, a year before the new deal's money (cap E+1). _Recommend: an
   extra-game vote is held while talks are open, raises the jump odds, and takes effect with the new deal's first
   season (E+1): the one exception to "the season after the vote"._

## Rob's answers (2026-11-27)
- Year types and streaks as odds only, no hard guard; the local term ±1.5 points (Q5) yes; a TV marker on the cap
  table; the five floor guardrails; the floor is cash.
- Q2 the cap never falls: yes. Q3 phase-in: **no**, jumps land in full. Q4 Disappointing deals: yes. Q7 the minimum
  grows with the cap. Q8 Fixed % as a Custom option: yes.
- Q1 **pro timing:** a December range, the exact cap on cap day in late February; nothing fixed further ahead.
- Q6 **dropped:** no league-wide 95 % minimum; each team's 90 % is the only floor.
- Q9 **dropped:** the extra game starts the season after its vote, as #18 has it; passing it during TV talks still
  nudges the deal's odds.
