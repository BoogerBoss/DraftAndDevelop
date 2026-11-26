# #49 Budget and club finance — proposal

_Status: proposal for Rob's review (written 2026-11-26). Group 9. Covers all the club's money **except player
contracts, the cap and the cap side of bonuses** (#40). #29 Sponsors is folded in (Rob 2026-11-26). Every number is a
placeholder to tune._

**Rob's intent (2026-11-26, verbatim points):**
- Separate budgets for **player bonuses, staff and facilities** (and any other area worth having), where you can **move
  x percent out of one area into another easily, at any time**, but **every area has a floor and a ceiling**.
- **It has to matter:** "you can't just sign 20 high level free agents in one offseason because you won't have the cash
  flow. Likewise you can't hire elite coaches at every role unless you commit a significant budget to that."
- **It grows with success.** **The owner dictates the budget to you to start the year.**

## What exists today
- **Design (06 O3, O4, U6, U7):** revenue minus the owner's share = the budget; the owner sets a minimum and maximum
  per area; you allocate above the minimums; the league's 90 % cash floor; the business layer Off / Delegate / Full.
- **Code (`business.cpp` `set_budget`, `data/business/business.json`):** the owner's share from his motive (15–32 %);
  player cash is taken first as the cap's worth; the rest is split over **seven operating areas** (football staff,
  scouting, medical, facilities, travel, marketing, business staff) by fixed weights inside min and max, the
  owner's spending scale raising the maximums. **You can't move money yet**, and **nothing stops spending**: player
  cash isn't checked against anything but the cap, and staff have no salaries (#13 adds them).
- **#15 O4** (moved here): the owner's comfort line on guaranteed money and its length, over it needs his OK by odds.
- **#13:** staff salaries from the market, paid off the cap from the football staff budget. **#78** facilities need
  their money from here. **#29** sponsors bring revenue.

**Gaps:** money doesn't limit anything; there's no player-cash pot (signing bonuses are cash); no moving between
areas; growth with success is only indirect (last season's revenue).

## Principles
1. **Cash is the second limit.** The cap limits what a roster *counts*; the budget limits what the club can *pay this
   year*. Both must fit.
2. **The owner gives, you move.** He sets the total and each area's floor and ceiling; inside them the money is yours.
3. **Committed money can't move.** Only the free part of an area moves. Signing someone commits money.
4. **Odds, not caps, at the owner's door:** a ceiling is firm for you; only the owner can lift it, and he answers by
   odds (O4).
5. **Success pays, a year late.** Winning grows revenue and the owner's goodwill; next year's budget shows it.

## The design

### B1. Five areas
| Area | What it pays | Today's areas it replaces |
|---|---|---|
| **Players** | Cash paid to players this league year: salaries, **signing bonuses** (all up front), roster and option bonuses, guarantees that fall due, the practice squad, dead money paid | today's "player cash" block |
| **Staff** | Every person's salary: coaches, scouts, doctors and trainers, analysts, front-office assistants; clinics (#13); buyouts of fired staff | football staff, scouting (people), medical (people) |
| **Facilities** | Projects (paid over the build, not at once) and upkeep (#78) | facilities |
| **Operations** | Travel, equipment, medical and performance supplies, scouting trips, analytics tools | travel, scouting (trips), medical (supplies) |
| **Business** | Marketing campaigns and the business staff's pay | marketing, business staff |

- **The number of scouts** (up to 6 college + 2 pro) is now set by how many you can pay out of Staff, not a separate
  scouting budget.
- Your own salary (#16) comes from the owner's side, not an area: it never competes with players or coaches.

### B2. The owner dictates the year's budget
At the **new league year**, right after his review (#15), the owner sends **"Your budget for 2027"**:
- **The total:** forecast revenue × (1 − his share), times his **goodwill** (B4).
- **Each area's floor and ceiling.** Floors protect a department (06's guardrail; the Players floor is at least what
  the league's cash floor requires this year). Ceilings come from his spending scale and motive: a pride owner's
  Players ceiling is high, a profit owner's low; a frugal owner keeps every ceiling tight.
- **His starting split**, by his personality (a pride owner leans Players, a profit owner Business). You start there.
- It isn't negotiable then. The review's existing **one pitch** for extra money in one area is the place to argue.

### B3. Moving money
- **Any time**, any amount of an area's **free** money, into another area, within the floor of the one you take from
  and the ceiling of the one you add to. One control: "Move $8M from Facilities to Players". No cost, no delay.
- **Committed vs free:** each area shows Committed (signed salaries, bonuses due, started projects) and Free.
- **A deal that doesn't fit** can't be offered: the offer screen says "Players: $6M free, this needs $14M. Move money
  in, or ask the owner." The same for hiring a coach out of Staff and starting a project out of Facilities.
- **Over a ceiling:** only the owner can lift it, once, for that deal: a to-do Decision answered **Yes · No · Yes, if**,
  by odds (O4's rule: his spending, your standing, a pride owner and a star raise them; a recent no lowers them).
- **Future years:** contracts and projects commit next years' money too. The screen shows the next 3 years'
  commitments per area against a forecast, so a bonus-heavy spree or a stack of elite coaches is visible before you
  sign. Next year's commitments over next year's ceiling just stand; that area takes nothing new until it fits.

**Why it bites (the intent):** a top free agent's signing bonus is paid in full this year. With a Players ceiling of
about 110–125 % of the cap (placeholder), a team can sign two or three big bonuses, not twenty, even with cap room.
An elite coordinator might cost three times an average one; filling every role with elite coaches means moving most
of Facilities and Operations into Staff, and those have floors.

### B4. Growth with success
- **Revenue** already grows with winning (ticket demand, merchandise, playoff gates, fan base and confidence); next
  year's total is built from it.
- **The owner's goodwill:** his standing in you at the review moves the total by about **−5 % (Very low) to +5 % (Very
  high)** and raises or lowers the ceilings by the same lean. A title run also adds the playoff money.
- **Bad years shrink it**, but floors protect each area, and a new GM's first year uses neutral goodwill (#15 grace).
- **Big and small markets:** goodwill is a percentage of each club's own revenue, so a winning small market grows
  faster than it shrinks, but a big market still has more money. The cap keeps rosters level; cash only limits how
  fast you can spend.

### B5. Unspent money
At the year's end, free money **goes back to the owner** and counts as profit in his **Money** area (#15): a frugal year
pleases a profit owner. Nothing carries over.

### B6. The owner's money limits (#15 O4, moved here)
Kept as drafted: his comfort line on guaranteed money and its length from spending, motive and revenue; over it needs
his OK by odds; the cash floor raises it. It now sits inside the Players area: a deal must fit both the free money and
his line.

### B7. Sponsors (#29 folded in)
Sponsor money is revenue, so it grows next year's total; obligations cost team time and morale as #29 says. #29's
refreshed design (proposals/29-sponsors.md, Refresh P1–P8 and its 7 questions) stands as recommended unless Rob
says otherwise.

### B8. Business layer
- **Full:** you run revenue levers and the budget. **Delegate:** the president of business operations runs the levers;
  **budget moves stay with you** unless you delegate them too (#66's rule).
- **Off:** no revenue screens, but **the five areas, floors, ceilings and moves still apply** (the budget is the point).
  The total grows by a simple success rule instead of revenue (placeholder: +3 % a playoff season, +6 % a title, −3 %
  a losing season, inside a band).

### B9. AI teams
The same rules. The owner sets their budget the same way; the AI GM moves money by his plan (#44 philosophy, #54
plans): a contender moves into Players before free agency, a rebuilder into Staff and Facilities. An AI team can't
outspend its cash either.

## What you see
- **Club → Budget:** five bars, each with the floor and ceiling marks, Committed and Free, the Move control, and the
  next 3 years' commitments. Why? on the total: revenue, his share, goodwill.
- **The owner's budget letter** at the new league year, with his split and one line on why ("A good season: I'm giving
  you a little more").
- **Every money action** (offer, hire, project) shows the free money in its area and what it would leave.

## Interactions
#13 staff salaries · #15 owner (goodwill, review, pitch, Money) · #16 your salary · #29 sponsors · #40 contracts (the
cap stays there) · #44 and #54 AI spending · #78 facilities · #79 pitching a plan.

## Soak checks
| Check | Target |
|---|---|
| Big free-agent bonuses per team per offseason | no team above about 4; league average 1–2 |
| Elite coaches (top 10 % by rating) per team | none with more than about half its roles elite |
| Budget after a title vs after a losing season | about +8 % vs about −5 %, then back toward the market's level |
| Spread of totals, richest vs poorest, over 20 seasons | doesn't widen beyond today's by more than 10 % |
| Teams stuck under a floor | none |
| Players cash vs the league floor | every team meets it |

## Build notes
- Replace the seven areas with five in `business.json`; keep `set_budget` as the owner's split, adding floor, ceiling
  and goodwill; add committed/free and moves to `BusinessState`.
- Check player cash against the Players area at every signing (`contracts.cpp`, free agency, extensions, UDFA,
  waivers); staff hires against Staff (#13's market); facility starts against Facilities.
- AI moves by plan before free agency and the staff carousel.

## Not in scope
- The cap, contracts and cap counting (#40, #17).
- New ratings or owner scales.
- Your own salary competing with areas.

## Questions for Rob
1. **Five areas** (Players · Staff · Facilities · Operations · Business) replacing today's seven, with the scout count
   set by Staff money? _Recommend yes._
2. **The owner's letter** at the new league year sets the total, every floor and ceiling and his starting split; you
   then move any free money any time, at no cost, within the limits? _Recommend yes._
3. **Growth:** revenue plus his goodwill (−5 % to +5 % by standing), with floors protecting bad years? _Recommend yes._
4. **Over a ceiling** only with the owner's yes for that deal, by odds (O4)? _Recommend yes._
5. **Unspent money** goes back to the owner and counts for Money, no carry-over? _Recommend yes._
6. **Business layer Off** keeps the five areas and moves, with a simple success rule for growth? _Recommend yes._
7. **Sponsors:** #29's seven refreshed questions all as recommended? _Recommend yes._
8. **O4 the comfort line** on guarantees as drafted, inside Players? _Recommend yes._

**Backlog suggestions (cheap, visible):**
- **Budget presets:** one click to "Win now", "Build", "Balanced" splits, within the limits.
- **The owner's letter as a news story:** a line in the league news when an owner opens or tightens his wallet.
