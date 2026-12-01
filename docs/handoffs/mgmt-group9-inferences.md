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

