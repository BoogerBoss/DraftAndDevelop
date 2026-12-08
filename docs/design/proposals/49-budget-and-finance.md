# #49 Budget and club finance — proposal

_Status: **approved 2026-11-26** (Rob: "Yes, approve #49", C13 as drafted). Body updated to the answers 2026-12-03 (proposal review). Group 9. Covers all the club's money **except player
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

### B1. Three areas (Rob 2026-11-26)
| Area | What it pays |
|---|---|
| **Players** | Cash paid to players this league year: salaries, **signing bonuses** (all up front), roster and option bonuses, guarantees that fall due, the practice squad, dead money paid |
| **Staff** | Every hired person's salary: coaches, scouts, doctors and trainers, analysts, front-office assistants, **and the business staff** (president of business operations, marketing director, PR director); clinics (#13); buyouts of fired staff |
| **Facilities** | Projects (paid over the build, not at once) and upkeep (#78) |

- **Operations and business running costs** (travel, equipment, supplies, scouting trips, marketing campaigns) are
  **the owner's, out of sight** (Rob 2026-11-26: "I don't want to be doing accounting"). They come off before your
  budget and you never manage them. **Exception (#78, approved 2026-11-26):** the team charter and road hotels are
  player services you upgrade, paid from your Facilities money, not the owner's running costs. **People are in:** every hire, business staff included, is paid from Staff. The
  business layer's revenue levers (tickets, suites, merchandise) still run as 06 says.
- **Scouts:** a **hard cap on the number of scouting personnel** (Rob 2026-11-26; specifics TBD, today's 6 college + 2
  pro is the placeholder). Their pay comes from Staff.
- Your own salary (#16) comes from the owner's side, not an area: it never competes with players or coaches.

### B2. The owner dictates the year's budget
At the **new league year**, right after his review (#15), the owner sends **"Your budget for 2027"**:
- **The total:** forecast revenue × (1 − his share), times his **goodwill** (B4).
- **Each area's floor and ceiling.** Floors protect a department (06's guardrail; the Players floor is at least what
  the league's cash floor requires this year). Ceilings come from his spending scale and motive: a pride owner's
  Players ceiling is high, a profit owner's low; a frugal owner keeps every ceiling tight.
- **His starting split**, by his personality (a pride owner leans Players, a profit owner Facilities, which hold their value). You start there.
- It isn't negotiable then. The review's existing **one pitch** for extra money in one area is the place to argue.

### B3. Moving money
- **Any time**, any amount of an area's **free** money, into another area, within the floor of the one you take from
  and the ceiling of the one you add to. One control: "Move $8M from Facilities to Players". No cost, no delay.
- **Committed vs free:** each area shows Committed (signed salaries, bonuses due, started projects) and Free.
- **A deal that doesn't fit** can't be offered: the offer screen says "Players: $6M free, this needs $14M. Move money
  in, or ask the owner." The same for hiring a coach out of Staff and starting a project out of Facilities.
- **Over a ceiling: ask the owner** (Rob 2026-11-26), for that deal, as a to-do Decision. Two ways to ask:
  - **Straight up:** extra money this year. Lowest odds.
  - **Out of next year's budget:** you choose how much of it comes back off next year, **any share up to 100 %**. The
    more you take from next year, the better the odds; 100 % is the likeliest yes.
  - **He answers Yes · No · Counter.** A counter asks for **a bigger share from next year** (e.g. you asked straight
    up or for 25 %, he offers it at 60 %); you accept or walk away. Odds and counters by his personality (spending,
    motive), your standing, a pride owner and a star; a recent no lowers them.
  - Next year's letter shows the payback as its own line ("Repaying 2027's advance: −$9M from Players").
- **Future years:** contracts and projects commit next years' money too. The screen shows the next 3 years'
  commitments per area against a forecast, so a bonus-heavy spree or a stack of elite coaches is visible before you
  sign. Next year's commitments over next year's ceiling just stand; that area takes nothing new until it fits.

**Why it bites (the intent):** a top free agent's signing bonus is paid in full this year, so cap room alone isn't
enough: how many big signings fit **depends on the situation** (the owner's ceiling, what's already committed, how
much you move in, what you borrow from next year). **No count is a rule.** An elite coordinator might cost three times
an average one; filling every role with elite coaches means moving Facilities money into Staff, and Facilities has a
floor.

### B4. Growth with success
- **Revenue** already grows with winning (ticket demand, merchandise, playoff gates, fan base and confidence); next
  year's total is built from it.
- **The owner's goodwill:** his standing in you at the review moves the total by about **−5 % (Very low) to +5 % (Very
  high)** and raises or lowers the ceilings by the same lean. A title run also adds the playoff money.
- **Bad years shrink it, floors included** (Rob 2026-11-26): if the owner cuts the total 10 %, every floor and ceiling
  drops 10 % too. A new GM's first year uses neutral goodwill (#15 grace).
- **No endless downward loop** (Rob: needs testing): a smaller budget means weaker staff and facilities, more losses,
  a smaller budget again. The soak checks that bad teams recover (B4's goodwill and revenue settle back toward the
  market's level; the cap keeps rosters level).
- **Big and small markets:** goodwill is a percentage of each club's own revenue, so a winning small market grows
  faster than it shrinks, but a big market still has more money. The cap keeps rosters level; cash only limits how
  fast you can spend.

### B5. Unspent money
At the year's end, free money **goes back to the owner** (Rob 2026-11-26):
- **He keeps a share**, set by his personality (a profit owner keeps more, a pride owner less) and your performance
  (placeholder: 20–60 %).
- **What he keeps helps your Money standing** (#15).
- **The rest is added to next year's budget**, split by his letter.
- **Why:** spending nothing for a year can't bank enough to rebuild every facility the next; part of the saving is
  always lost to him. Shares to be tested.

### B6. The owner's money limits (#15 O4, moved here)
**Approved (Rob 2026-11-26: "yes, depending on owner"):** each owner's line differs by his personality. His comfort line on guaranteed money and its length from spending, motive and revenue; over it needs
his OK by odds; the cash floor raises it. It now sits inside the Players area: a deal must fit both the free money and
his line.

### B7. Sponsors: one choice a season (Rob 2026-11-26; replaces #29)
**The choice.** Right after the owner's budget letter (and before free agency), the **marketing director** brings
**three one-year sponsor offers**; you take one. Each offer names the area it pays into and has one upside and one
downside. Turning all three down is allowed (rarely sensible, since one offer is always safe).
- **Always:** **two offers with a real cost** (varying in size and kind) and **one safe offer** (small, no downside).
- **One year only:** no slots, renewals, counters, obligations calendar, jersey patch or naming rights. The same
  kind of offer can come back next year. Each sponsor has a generated fictional name for flavour; no real brands.
- **The marketing director** is a hired employee, paid from Staff. His quality scales the offers **and** the truth of
  his read on the risk: a great director brings bigger upsides and smaller downsides and calls the odds right; a weak
  one brings smaller deals and may call a big risk "small" (the fog).
- **Opportunity cost is the cost:** a conditional offer you can't use just pays nothing; there's no other penalty.
- **Discounts are fixed amounts**, never an open percentage of any project.
- **Fan hits** land on the fan type that fits the sponsor, by odds, and come back over about 3 seasons. Sizes are
  examples to test against the economy (e.g. 15 % of corporate fans, or 5 % of core).
- **Who decides:** you, unless you delegate it to the marketing director. **AI teams** pick by their owner's and GM's
  leanings. **Business layer Off:** the choice still happens (it's budget money).

**The pool: 21 offer types** (placeholders; each uses only systems that already exist).

_Safe (one is always offered):_
| # | Upside | Downside |
|---|---|---|
| S1 | +$1M to each of Players, Staff, Facilities | none |
| S2 | +$3M to one area of your choice | none |
| S3 | +$2M Players, +$1M Staff | none |

_With a cost (two are drawn):_
| # | Upside | Downside |
|---|---|---|
| C1 | A **fixed discount on a project of at least a fixed size**, sized above your base (e.g. Facilities base $20M: "$10M off a project of $40M or more") | You only gain if you commit to a project far bigger than the base, so you must move money into Facilities to use it |
| C2 | +$15M Players | Controversial brand: **"a slight / some / a good chance"** of losing corporate or family fans, in the director's words only (no numbers shown); his wording hints at the size, and his quality sets how true it is. **Under the hood** the loss is **fan revenue** so it measures against the gain: e.g. a slight hit ≈ −$10M, a big one ≈ −$40M over the seasons it takes fans to come back |
| C3 | +$8M Staff | Player appearances: a morale hit for low-media-trait players |
| C4 | +$8M Players | Coach appearances add workload to the head coach and coordinators |
| C5 | +$10M Facilities | That money and Facilities' base are locked: nothing moves out of Facilities this year |
| C6 | +$10M to any area now | −$12M from next year's budget (money now costs more later) |
| C7 | Merchandise revenue up (next year's budget) | Higher jersey prices: casual-fan satisfaction down |
| C8 | Ticket revenue up (next year's budget) | Family-fan satisfaction down |
| C9 | +$8M Staff | An offseason programme slot goes to the sponsor's events |
| C10 | +$10M Facilities | Training camp away at the sponsor's site: camp quality down that year |
| C11 | Suite revenue up (next year's budget) | Hardcore fans grumble: home atmosphere down a little |
| C12 | +$10M Players | A pride owner dislikes it (Culture, small) |
| C13 | +$20M Players next year if you make the playoffs | **−$8M from next year's budget if you miss them** (a real bet, not a free ticket) |
| C14 | +$1.5M into next year's budget per win | Little if the season goes badly |
| C15 | +$10M Staff | Media duties: odds of a media-approval dip if the team struggles |
| C16 | +$18M to any area from a shaky firm | Odds it doesn't pay the full amount; **how much it pays** (and how well the risk is read beforehand) depends on the marketing director |
| C17 | +$10M Players | Alcohol brand: odds of losing family fans |
| C18 | Family and core fans grow | Small money (+$2M one area) and one offseason programme slot for community events |

**Every offer above is an example: amounts, odds, fan-revenue losses and the pool itself all need testing and
tweaking against the economy later** (Rob 2026-11-26). The rule they share: every cost is measured in money or a
known system, so it can be compared with the gain.

**What #29 loses:** slots, the jersey patch, obligations in practice time beyond single offers, counters, deal lengths,
mid-deal exits, stadium naming rights and the sponsor company system beyond a name. Stadium names stay fixed (lore).

### B8. Business layer
- **Full:** you run revenue levers and the budget. **Delegate:** the president of business operations runs the levers;
  **budget moves stay with you** unless you delegate them too (08 I2 "Who handles what"; Rob: you have the final say
  on your own team unless you delegate).
- **Off:** no revenue screens, but **the three areas, floors, ceilings and moves still apply** (the budget is the point).
  The total grows by a simple success rule instead of revenue (placeholder: +3 % a playoff season, +6 % a title, −3 %
  a losing season, inside a band).

### B9. AI teams
The same rules. The owner sets their budget the same way; the AI GM moves money by his plan (#44 philosophy, #80
team direction): a contender moves into Players before free agency, a rebuilder into Staff and Facilities. An AI team can't
outspend its cash either.

## What you see
- **Club → Budget:** three bars, each with the floor and ceiling marks, Committed and Free, the Move control, and the
  next 3 years' commitments. Why? on the total: revenue, his share, goodwill.
- **The owner's budget letter** at the new league year, with his split and one line on why ("A good season: I'm giving
  you a little more").
- **Every money action** (offer, hire, project) shows the free money in its area and what it would leave.

## Interactions
#13 staff salaries · #15 owner (goodwill, review, pitch, Money) · #16 your salary · #29 sponsors · #40 contracts (the
cap stays there) · #44 and #80 AI spending · #78 facilities · #79 pitching a plan.

## Soak checks
| Check | Target |
|---|---|
| Big free-agent bonuses per team per offseason | no team above about 4; league average 1–2 |
| Elite coaches (top 10 % by rating) per team | none with more than about half its roles elite |
| Budget after a title vs after a losing season | about +8 % vs about −5 %, then back toward the market's level |
| Spread of totals, richest vs poorest, over 20 seasons | doesn't widen beyond today's by more than 10 % |
| Teams stuck under a floor | none |
| Downward loops (Rob) | a team with three losing seasons in a row gets back to about its market's budget level within about 4 seasons of better results; no team falls below about 70 % of its market's level |
| Hoarding (Rob) | a team that spends nothing for a year can't fund more than about one big facility project from the carry-over |
| Players cash vs the league floor | every team meets it |

## Build notes
- Replace the seven areas with three in `business.json` (the other four become the owner's operating costs); keep `set_budget` as the owner's split, adding floor, ceiling
  and goodwill; add committed/free and moves to `BusinessState`.
- Check player cash against the Players area at every signing (`contracts.cpp`, free agency, extensions, UDFA,
  waivers); staff hires against Staff (#13's market); facility starts against Facilities.
- AI moves by plan before free agency and the staff carousel.

## Not in scope
- The cap, contracts and cap counting (#40, #17).
- New ratings or owner scales.
- Your own salary competing with areas.

## Questions for Rob (first round; answered below)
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

**Backlog suggestions:** owner budget news (added as #103); budget presets (dropped by Rob).

## Rob's answers (2026-11-26)
- **Three areas, not five:** Players, Staff, Facilities. Operations and business are handled by the owner out of sight.
- **No count is a rule:** how many free agents fit depends on the situation.
1. **Scouts:** a hard cap on the number of scouting personnel; specifics TBD.
2. **Yes:** the owner's letter sets the total, floors, ceilings and starting split; free money moves any time.
3. **Floors move with the total:** a 10 % cut lowers every floor 10 %. Test that bad seasons don't become endless
   downward loops (soak check added).
4. **Yes, with two ways to ask:** straight up, or a share of next year's budget (up to 100 %); more from next year =
   better odds; he may counter with a bigger share. (B3.)
5. **Unspent money:** back to the owner; he keeps a share by personality and performance, which helps your Money
   standing; the rest goes into next year's budget. To be tested (hoarding check added).
6. **Yes:** Off keeps the areas and moves, with a simple success rule.
7. **No:** #29 replaced by **one choice a season** (B7): the marketing director brings three one-year offers after the
   budget letter (two with a cost, one safe), from a pool of 21; his quality scales the offers and his read of the
   risk; opportunity cost only; fixed discounts; fan hits by odds on the fitting type, back over ~3 seasons (economics
   to test); no naming rights; the marketing director is a hired employee paid from Staff; turning all down allowed.
8. **Yes, depending on owner.**
- **Backlog:** owner budget news is in (#103). **No budget presets.**
- **Approved 2026-11-26** (Rob: "Yes, approve #49"), including C13 as drafted (−$8M next year if you miss the playoffs).
