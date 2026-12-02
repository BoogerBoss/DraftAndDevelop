# Group 9: what the build inferred

_Management build session, from 2026-11-30 (Rob: "Do 9 then 10 / Then merge"). Each milestone lists the calls the
brief and proposals left open and how the code answers them. Built on `mgmt/group9-10` (from `mgmt/group8` with main
merged); the brief's "group 8 merges first" becomes one merge at the end, on Rob's word._

## M1: #15 the owner model

**Five areas, one overall.** Each area is a hidden 0-100 score with its own label and arrow; overall is their
weighted mean and is the only thing that fires (`standing` stays as the derived field, and the owner approval group
reads it). Weights:
- Winning 0.65 (tuned up from 0.55 so the labels spread to the targets), nudged up a little by a win-now (+0.03) or pride (+0.02) owner;
- the other four share the rest after their personality shifts (long-term owners weigh Development more, meddling
  and pride owners Culture, profit and frugal owners Money);
- Business layer Off: Money's weight is 0 and every area is renormalised (Winning's share grows with the rest).

**What moves each area** (weekly toward a target at the standing pace, plus events):
- **Winning:** `winBase` 52 + 300 x (win share - the expectation's share) above the expectation; below it the
  shortfall is squared (1950 x gap squared), so a game or two under the band costs little and a collapse costs a lot;
  a declared rebuild's losing still hurts less (#80). Playoff wins add at the review. (`winPrior` blends in last
  season; tried and set to 0, it squeezed the ends.)
- **Development** (visible facts only): 50 + 80 x (young players' (25 or under) share of the club's starts minus
  the league's mean share). At the review: own picks in years 1-3 starting 8+ games and young Pro Bowlers (capped).
  There is no per-game grade in management yet, so starts and snaps stand in for "game grades".
- **Culture:** player (#87 buy-in), staff and media approval; unhappy, checked-out and holding-out players; league
  incidents. Events: interest in other jobs (#16), broken promises (new: a broken promise costs Culture by how much
  of it was broken), meeting misses. The interview-panel input waits for that feature (09 5h isn't built).
- **Goals:** moves only at the review (goal points x `goalsScale` 3, so a season's goals move the area as much as
  the other areas' weekly drift) (the goals' stakes, the vision) and on events (a refused swap, a direction
  flip-flop: that moved from overall standing to Goals).
- **Money:** fan approval against the league's mean fan approval (so a league-wide mood doesn't move every owner),
  weekly; the books at the review (the owner's share delivered against 80 %).

**The expectation.** The roster projection is the public roster rank (the same read as the power rankings: the top
24 public profiles), mapped from rank 1 = .75 to last = .25. First read at the review for next season, fixed at
camp (`owner_season_start` at the camp event). A GM's first season ignores last season (its weight goes to the
projection) and takes one win off as grace. The band is the floor of e x games and one more ("8-9").

**Goals from the headline row.** The ladder's rows set the primary and stretch kinds (`expectation.ladder`); the
secondary still comes from horizon and motive except on "show progress" seasons (secondary: win at least {low}).
Goals are now drawn at the review (for next season) and only re-targeted at camp (the win goals take the fixed
band). The judged goals are kept as `lastGoals` (the GM-philosophy drift and the reputation pass read them).

**Scaled goals** (Rob's Q3 table): a count goal measured in steps (wins; young starters; culture goals' counts, with
5-point steps for percentages); met = the tier's `met` points; above the band's top half a step then a quarter more;
playoff wins add a step each to the primary win or playoff goal; a yes-or-no goal missed counts 2 steps. The
"Met" amounts (primary 8, secondary 4, stretch 4, culture 3) are placeholders; the brief gives only the per-step
amounts.

**Grace** is the missed-goal multiplier (year 1 25-75 %, year 2 60-100 % by patience) and the firing rule of #15
section 2: `firing.minSeasons` 2 means never fired in year 1 (a review at Very low gives a final warning), in year 2
only at the review (a missed final-warning condition waits for it), in-season spells from year 3.

**Culture goals:** 0-2 at camp by involvement (hands-off rarely, meddling usually two), weighted 3x toward the ones
his scales lean to, filtered by the club's situation (a young QB, unhappy players now, an 85+ star in his last year,
a club abroad, the business layer for the payroll goal). Two new metric kinds: `young_snap_share` and
`cap_use_pct`. Not built: the vision adding one.

**The swap** (one a season, camp until the first game): the owner offers one-for-one replacements (a development
goal, the culture goal he leans to most, a fans or profit goal) and one one-for-two (the same goal a step easier
plus a smaller development goal, both a tier smaller). The odds read how much he cares about the new goals' areas
against his other four areas' mean (Winning always outweighs them, so it can't be the yardstick), standing and
involvement. A refusal costs 1 in Goals. AI GMs ask when their own (true-rating) projection sits 2+ wins under the
win goal, more often the more aggressive they are. The owner eases the win goal himself (no cost) when the starting
quarterback is out for the year in the first six games.

**The worst area** is the one costing the most: weight x (50 - score), not the lowest score (a Money area at 30
matters less than a Winning area at 38).

**Meetings:** overall to Low (the pre-firing warning, condition from the worst area), or one weighted area to Very
low (a warning about that area only). One a season either way. Conditions are judged in games (the code runs the
owner after each game): Winning 2 of 4, Development 8 young starts in 4, Culture no incident and no new Unhappy for
6, Money fans not falling for 6, Goals the primary back on track in 4. The final warning at the review takes the
worst area's condition over the first 10 games of next season (Winning keeps career.json's 6 of 10).

**Talks** pick the condition from the topic's words: facilities, stadium or business -> keep the fans with us;
draft or young -> young starters; anything else -> win half + 1.

**Hot seat:** at Low or below, a weekly chance of a "GM on the hot seat" rumour through #63's leak roll.

**No review pitch** (#79 dropped): `pitchAccepted` and `extraBudgetM` stay in the save but are never set; M2
replaces the budget readers.

**Saves** replay commands, so there is no migration step: a loaded save rebuilds the areas as it plays.

## M2: #49 the budget

**Three areas replace seven.** Players, Staff and Facilities live in `business.json` `areas`. Ticket operations,
travel, equipment, scouting trips and marketing campaigns become the owner's running costs (`runningCostsM` 45 in 2027
prices, out of sight). The marketing money's fan lean moved to the marketing director's rating (settled point 2).

**The letter** (`budget_letter`, at the start and at each new league year): total = (forecast revenue x (1 - his
share) - running costs) x goodwill + last year's carry-over - an advance being repaid. His share runs 15-35 % by
motive (pride low, profit high). Each area's floor and ceiling come from his spending scale and grow with prices:
- **Players:** the floor is what the league's cash floor still needs this year. The ceiling is the cap x 1.25-1.45
  (+8 % pride, -5 % profit). The starting share is the cap x 1.10.
- **Staff:** floor $22M, ceiling $42-70M. The starting share is what's signed x 1.12 (+8 % for a free spender). Your
  salary is its front-office line (settled point 1).
- **Facilities:** floor $15M, ceiling $55-90M, starting share $45M (+6 for a profit owner).
- The Staff and Facilities floors never sit under what's already signed (contracts, money owed to fired staff,
  upkeep); without that, a short year could hand Staff less than its own payroll.
- His starting split is scaled to the total and fitted inside the floors and ceilings. Floors win a short year (he
  pays). A total over every ceiling stays with him.

**Committed and free** are worked out, not stored:
- **Players:** cash paid so far + what's still due this league year (salaries, bonuses, guarantees, the practice
  squad).
- **Staff:** every hired person's pay (business staff too), money owed to fired staff, clinics.
- **Facilities:** spent so far.
- **Free:** the area's money minus what's committed. The 3-year outlook reads each year's contract cash and staff pay
  against a forecast total (revenue growing at the price rate).

**Every money action checks its area.** A signing, extension bonus, undrafted signing or claim checks Players' free
money. A deal whose cash this year is at most 1.2 x the minimum salary never waits on the budget, so rosters always
fill. Staff hires and raises check Staff. An AI club that's short first moves free money in, then asks its owner for
the rest with half out of next year, then gives up. Your club gets the "Players: $6M free, this needs $14M. Move
money in, or ask the owner." line.

**A seat that must be filled is filled.** A fired person's buyout, a replacement head coach or GM, a re-signing: these
are paid even when Staff is short. Each day the club makes room the usual way, and the owner covers whatever is still
short (logged as "the owner covers $XM in Staff"). This keeps "no area overspent" true without leaving a seat empty;
the soak counts how often he covers.

**Asking the owner** (B3): the chance of a yes is 15 % + spending + standing + the share of next year you offer back
(x 0.45) + pride (Players only) + a star (85+), minus a recent no on the same player within 180 days, clamped to
3-95 %. A no comes as a counter 40 % of the time, at your share + 35 points. The payback is its own line in next
year's letter.

**The comfort line** (B6): a deal needs his OK, by odds, when its guaranteed money is over the cap x (10 % + spending
+ pride + market) or it runs longer than 2-4 years (frugal to free-spending). The cash floor raises the line by its
shortfall. Your delegated GM never asks: such a deal comes to you.

**Goodwill** (B4): -5 % (Very low) to +5 % (Very high) on the total, floors and ceilings; neutral in a new GM's first
year.

**Unspent money** (B5): he keeps 20-60 %: less for a pride owner after a good season, more for a profit owner after a
poor one. What he keeps moves your Money area (0.6 points per 1 % of the total, at most 6). The rest carries over,
**capped at 6 % of the total** (Rob's hoarding check: a year of no spending funds at most about one big project).
Past the cap it's his too.

**Scouts** (B1, settled point 3): a hard cap of 6 college and 2 pro scouts plus the director, paid from Staff. A short
Staff area stops new hires; it never unfunds a scout already there. A scout past the cap can't take a job.

**Off** (B8): the areas, floors, ceilings and moves stay. The total grows +3 % a playoff season and +6 % a title, and
falls 3 % after a losing season, inside 85-120 % of its starting level.

**AI moves** (B9), before free agency, by #44 philosophy: a win-now 13+ club moves half of Staff's and Facilities'
free money into Players; a win-now 8-or-less club moves 40 % of Players' free money into Staff and Facilities.

**The soak's budget change after a title or a losing season** is read against the league's mean change that year, so
revenue growth and prices are taken out.
## M3: #49 B7 sponsors

**The draw.** Right after the letter (after the facilities' upkeep, before free agency), each club's marketing
director brings three offers: one safe (S1-S3) and two with a cost (C1-C18), all different, in a random order, each
from a generated two-word firm. The pool, amounts and odds are in `data/business/sponsors.json`.

**His quality** is his fit for the role, read 0-1 (no director reads as a weak one, 0.25):
- the money x 0.85-1.15;
- a downside's size and odds x 1.15-0.85;
- his risk word reads the true odds plus noise (sd 0.22 for a weak director, 0.02 for a great one): under 0.20 "a
  slight chance", under 0.42 "some chance", else "a good chance". Only fan hits (C2, C17) and the shaky firm (C16)
  carry a word; the other costs are certain and described plainly.

**Your choice** waits 7 days; then the director takes his own pick. "Delegate to the marketing director" makes it at
once. Turning all three down is allowed. AI clubs pick at once.

**How a club (or your director) picks.** Each offer gets a value in $M: the money, plus a stream's rise priced
against last season's stream, less each cost priced in money:
- a fan hit: its odds x its revenue over the three seasons;
- a programme slot $3M, camp away $4M, player appearances $3M, coach appearances $2.5M;
- media duties $2M x how badly the club is doing;
- a pride owner's displeasure $3M;
- C6's repayment at face value.

Costs are weighed 1.5x (a sure thing is worth more). An aggressive GM (#44) or a pride owner shrugs off risk a
little; a profit owner minds it more. The highest value wins. An "any area" offer goes to Players for a contender and
to Facilities for a rebuilder (win-now 8 or less).

**Each cost runs through an existing system:**
- **Fan hits** (C2, C17): fans of that type stay away. The club loses that share of its fan revenue (tickets, suites,
  concessions, merchandise) in full the first season, two-thirds the next and a third the third. That makes the cost
  money you can weigh against the gain (C2 about $23M if it lands, C17 about $13M, in 2027 prices).
- **C3**, player appearances: a "Sponsor appearances" mood reason (-2, fading over 12 weeks) for players whose media
  trait is under 9.
- **C4**, coach appearances: +3 duty load on the head coach and both coordinators for the year.
- **C5:** nothing moves out of Facilities this year.
- **C6:** +$10M now, $12M off next year's letter.
- **C7, C8, C11:** merchandise +12 %, tickets +4 %, suites +10 % this year, so next year's letter is bigger. The
  grumble: casual fans' satisfaction -8, family -10, home atmosphere -3 points.
- **C9, C18:** a programme slot: offseason programme attendance x 0.88.
- **C10:** the training facility counts two levels lower during camp (development's training factor).
- **C12:** a pride owner (motive 8 or under) loses 3 in Culture; others don't care.
- **C13:** +$20M into next year's letter if you make the playoffs, -$8M if not.
- **C14:** +$1.5M a win into next year's letter. C13 and C14 settle at the season's end; the letter shows "last
  year's sponsor adds / takes $XM".
- **C15:** from week 4, each week the team's win share is under .400, a 25 % chance of a -4 media-approval reason
  (fading over 6 weeks).
- **C16:** a 40 % chance the firm pays only 25-40 % (by his quality).
- **C1:** a fixed $10M off a project of $40M or more (both grow with prices), used once. Today it applies to
  `buy_facility_level`; M4's projects take it over.
- **C18:** family and core fans' share x 1.03, the fan base x 1.009, +$2M to one area.

**Sponsor money sits on top of the owner's limits:** the area's ceiling rises by the same amount.

**Off:** the choice still happens. Stream rises and fan hits change nothing without the revenue model, so the money
and the football costs are what count.

**Not built:** the screen. Part U reads `sponsor_view` in the business export: the three offers with what each pays
and the director's word, the choice, and its terms.

## Fix: tags and the market

- **Comparables:** `market_table` reads veteran and extension deals only. Franchise and transition tags (and
  tenders, already left out) are formulas, not prices.
- **Tag fit:** `ai_tags` takes a tag only when its amount is at most next year's cap room plus `tagRoomShort` (0.05)
  of next year's cap, in `data/ai/valuation.json` expiring. The 5 % is what ordinary moves (cuts, restructures of
  others) clear without dumping anyone. It holds for each kind (exclusive, franchise, transition), checked in that
  order.
- **Your club** is not limited: you may tag past your room and deal with it.

## M4: #78 facilities

- **Parts and groups** are data (`data/facilities/facilities.json` `subs`, `groups`). Each part has a size (small,
  medium, large, services) that sets its build weeks, cost and upkeep, and a list of effects.
- **A step's effect:** size x `steps[level-1]` = -0.8, -0.4, 0, 0.7, 1.0 (Good is neutral; the last step the
  smallest).
- **Cost:** `cost` 12 x size costScale x ((L+1)^1.6 - L^1.6), in 2027 $M, x prices and the club's cost terms. Build
  weeks run from the size band's low end (the first step) to its high end (the last). One project per part.
- **Renovate:** 12 % of the next step's cost (the last step's at the top), 3 weeks; it resets the ageing clock.
- **Ageing:** a step lost every `ageYears` (5) since the last upgrade or renovation, never below Outdated.
- **Upkeep:** 1.5 x the size's upkeep x level ($M), committed at the new league year before the owner's letter.
- **Start:** a new league rolls each part 2-4; stadium parts +1 in a size-5 market, -1 in a size-1 market, half the
  time. An old save takes each part from the old type in its `from`.
- **AI:** up to 2 projects a year, renovations first (parts due to age), then the weakest part of the plan's list
  when this year's share fits Free money, asking the owner at half.
- **The old five effects** (`facility_effect`: training, medical, film, strength, amenities) still read the same
  way, from the part each became, so practice, health and free agency didn't change their formulas.
- **Sponsor C1** ($10M off a $40M+ project) now applies to M4's projects.
- **Seating capacity** scales the stadium's seats (+6 % at the top step); suites and concessions add to their
  revenue shares.
- **Still not built:** the pride owner's Culture lean on finished projects (F6, held over from M3).
- **Not built:** the screen. Part U reads `facilities_view` in the health export: groups, words, arrows, ranks,
  projects with their cost and weeks, upkeep.
