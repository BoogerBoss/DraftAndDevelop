# Management queue 15–22: choices made while building

_Started 2026-11-23 (Rob: "work through queue items 15–22 in order; commit each item when its tests and soak pass").
Branch `mgmt/people-and-grades`. Each entry is a choice the proposal left open or a placeholder number; every number is
in a data file to tune._

## #54 Plan mode (queue 15, `proposals/54-scenarios.md`)

- **Q1 A copy of the world.** A plan is never applied to the league: every view copies the world (`plan_copy`) and runs
  the pencilled moves through their normal functions (release, June-1 designation, restructure, rework, extension,
  tag, trade, claim, signing, the draft). The copy gets its own serial so no cache mixes it with the real world. It
  reads the original's league and rules, which never change mid-plan.
- **Q2 The cap effect in order.** Each line's cap effect is its change on top of the lines before it, in Make it real's
  order. In the offseason only the top 51 count, so a cut can even raise the count (the 52nd moves in); the plan shows
  what would really happen.
- **Q3 The order** (A4 "restructures and cuts before signings"): restructure, rework, cut, June-1 cut, let walk, keep,
  extend, tag, trade away, trade for, claim, sign, draft.
- **Q4 Odds** (`contracts/plan.json` `odds`; A3's Odds column as a likelihood word). Your own moves (cut, restructure,
  rework, tag, keep, let walk) are "Certain".
  - A signing or extension: logistic((offer − the staff's read of his ask) / ask / 0.06), halved when the length is
    more than a year off. The staff's read of his ask misses by up to ±8 % (A6 fog: a plan can be confidently wrong).
  - A trade: logistic(the other team's margin / 0.08), at least 55 % when it would accept and at most 45 % when not.
  - A claim: 50 % while he's on waivers (waiver order isn't known ahead).
  - A draft pick: logistic((his public rank − the team's next pick) / 8).
- **Q5 The pencilled draft pick** uses the team's next unused pick in the coming draft and that slot's rookie contract.
- **Q6 Make it real** (A4).
  - **Me lines** become queued deals on the to-do list (`World::planTodos`).
  - **Delegate lines** go to the GM now:
    - extensions through the real negotiation;
    - signings as a real free-agent offer, so the player still decides;
    - trades through the other team's real answer;
    - cuts, restructures, reworks, tags and claims directly.
  - **Meeting his ask.** The GM meets the player's ask when it's within 5 % of your terms, and reports "terms
    changed".
  - **The limits check.** For a signing, the guarantee counted against your limits is apy × years × 0.5, and anything
    over your limit comes back to you ("to you", with why).
  - **Draft lines** wait for draft day as a to-do: "take him if he's there".
  - **Dated lines** (a day after today) wait on the to-do list. Delegated ones are worked on their day; Me ones become
    due.
  - **Afterwards**, the plan empties and Plan mode switches off.
- **Q7 Saved plans:** up to 2 named alternatives (`maxSaved`); saving under an existing name replaces it.
- **Q8 Reports** are kept 60 days; due plan to-dos 30 days past their day.
- **Q9 Soak.**
  - **Plan vs reality:** each camp, every eighth team's weakest cut and a half restructure of its top base salary are
    pencilled on a copy, then made real by the delegated GM on a second copy. The cap must match exactly (a FAIL if
    not). The league itself is untouched.
  - **Comp picks:** each team's forecast (as the plan shows it) is taken at the league year, just before the award,
    and compared with the picks awarded. (First built as "the day before the league year"; that day belongs to the
    previous year's calendar, so it never fired. The league year opens the year, so nothing changes in between.)
    Two rows: forecast picks awarded (75–100 %; a 4-season run read 82 %) and awarded picks that were forecast (90–100 %;
    it read 100 %). The forecast is per team and can't see the league's yearly total of 32, which cuts the lowest-valued
    picks league-wide, so some forecast picks never come; every awarded pick was forecast.
  - **Delegated lines:** every report must carry a reason, and no delegated deal may go over your guarantee limit.
- **Not built:** the UI itself (the switch on every screen, faded and struck-through players, the side panel). The
  headless functions and the export (`franchise-plan.json`) are what the UI reads.

## #58 Poaching and roster games (queue 16, `proposals/58-poaching-roster-games.md`)

Settings: `data/roster/roster_games.json` (every number a placeholder).
- **Q1 Who poaches.** The Tuesday after each game, each AI team looks at its neediest group (below the minimum, then
  the audit's top need, then the thinnest open group). With an open need there, its target is the practice-squad
  player whose value to it beats its weakest at the group by the most, if by at least 1. It acts with odds
  0.25 × (1 + gap / 6) × the GM's lean (rebuilding GMs more: + 4 % a point of win-now below 10), at most 60 %.
  This replaces the flat 35 % weekly roll. A full 53 doesn't block an offer (the team cuts to make room if he accepts;
  the first build blocked it, and teams are always full in season). (First tuned with an open need required and a margin of 3: under one offer
  a season. The old roll gave about 3 poaches a season; real teams sign far more off other squads.) Your team never poaches by itself; "Sign off practice squad" is the same
  offer (`poach_offer`).
- **Q2 The keep window** is one day. AI teams answer at once with the staff's pick:
  - **promote** when he's worth 4+ over the weakest on its 53 (2 kept 53 % of them; target 10–45 %) and the minimum deal fits;
  - **raise** (practice-squad pay × 1.6) when he's within 2 of it;
  - **let go** otherwise.
  Your team gets a to-do with the staff's pick and why; if you don't answer, the staff's pick stands. A promotion
  that can't happen on the day (no room after trying to cut a lesser player at his group, or no cap) becomes a raise.
- **Q3 His choice.** He stays with chance promoted 85 % / raised 35 % / let go 8 %, + 2 % a point of loyalty over 10,
  + 5 % a place better on his home depth chart than at the poaching team (2–97 %). He chooses before anything is
  applied, so a player who leaves was never promoted.
- **Q4 #45 A9's automatic promotion** inside `poach_player` is gone: the keep window replaces it
  (`structure.json` `keepMargin` is no longer read; `policy.json` `poachChancePerWeek` likewise).
- **Q5 Stashing.** At the cut-down an AI team stashes its best 6 practice-squad-eligible cuts within 3 of its weakest
  kept player at their group. If he clears waivers he comes back with chance 80 % + 2 % a loyalty point − 6 % for each
  other team where he'd beat its weakest active player at his group (15–95 %); a full squad drops its least valuable
  player for him if he's worth more. A stash claimed on waivers is lost. (First built with no limit and rivals counted
  from practice squads, which are empty at the cut-down: about 890 stashes a season and 17 % back.)
  Your cut-down export shows the come-back word and up to 3 likely takers.
- **Q6 Claims by value after cost.** A claim takes on his contract, so his value counts 1.5 points less per $1M of
  cap hit over the minimum.
- **Q7 Blocking claims.** Only for a cheap player (cap hit ≤ 1.3 × the minimum), only by a team just ahead of a
  division rival in the order that wants him, with chance 15 % × (competitiveness − 10) / 10 for a competitive GM (25 % gave 6 a season).
- **Q8 Soak.**
  | Row | Target |
  |---|---|
  | Poaching offers a season | 10–60 |
  | Offers where he stayed | 10–45 % |
  | Kept by a promotion, of those who stayed | 50–100 % |
  | Cut-down claims by top-half teams with a need | 60–100 % |
  | Stashed cuts who cleared and came back | 50–95 % |
  | Stashes a season | 50–200 |
  | Blocking claims a season | 0–5 (FAIL past 15) |
- **Verified (20 seasons):** 0 FAIL, 0 violation days, 338/338 tests. Offers 33.8 a season, poached 15, kept by a
  promotion 81%, need claims 67%, stash return 63%, 190 stashes. Two rows sit at **watch**: he stayed 61% (target
  10–45) and blocking claims 7.25 a season (target 0–5). Both are softer than the proposal guessed; I left them as
  watch rows rather than tune further tonight. `keep.promoteMargin` and `claims.block` in `roster_games.json` are the
  knobs if Rob wants fewer.
- **Not built:** the UI (the keep-window to-do, Sign off practice squad, the cut-down columns). The headless functions
  and the export (`poachOffers`, the cut-down `comeBack` and `takers` columns) are what it reads. Delegation: the
  keep window follows the staff's pick when you don't answer.

## #61 Multi-team trades (queue 17, `proposals/61-multi-team-trades.md`)

Settings: `data/trades/three_team.json` (every number a placeholder). Rob's four questions were all "recommend yes";
I built them as recommended.
- **Q1 Shape.** Exactly three teams. Every team must get something, and must send something or take on a contract.
  The checks are `check_trade`'s rules over all legs at once: ownership, tradeable picks (this draft and the next 2),
  no-trade clauses, the 53 and the cap after every leg, and the trading window.
- **Q2 When the AI looks.** Only when a two-team deal it wanted failed. The hooks are where `counter_offer` gives up:
  at the deadline and in the weekly AI trade pass. Each blocked deal gets a 25 % roll (first built at 50 %: 3.3 deals a season, over the 0–3 target), and there are at most 3 deals a
  season league-wide. Two fixes are searched:
  - **salary:** the team over the cap sends one of its own contracts to a team with room. The contract must save at
    least the overage and be no top-3 % player at his spot. The taker needs room for his cap hit + 2 % of the cap and a
    role of first backup or better. If he'd be a backup there, a pick from round 5 on goes with him.
  - **asset:** the seller wants more than the buyer can add. A third team that would start one of the buyer's spare
    players (not a starter to the buyer) takes him and sends picks to the seller, the smallest first, up to 3, until the
    seller accepts.
  The search tries 3–4 contracts or players and 4 takers each. The two other teams must accept in their own view (#9's
  `evaluate_trade` on each team's side). The team whose deal it was goes ahead on an even floor: at least even in its
  own view, with no star-floor or body-count refusal (`proposerFloor` 1.0). At the two-team proposer's 0.9, 22 % of deals
  left that team behind, against the proposal's "positive for all three".
  - **Roster throw-ins:** a team that would end over its roster limit sends its least valuable spare player to a team
    in the deal with room, as two-team trades do.
  - **Tuning history:** the first build made no deals in 4 seasons. A 2-season trace found 71 blocked deals worth a
    look. 327 of the built three-team deals failed on the 53-man limit, because in season every team is full. Of the
    rest, the buyer refused on the full accept bar, which a two-team proposer never faces. Both are fixed above.
- **Q3 You.** The headless functions are what the screen will call:
  - "Add a third team": build a `ThreeTeamDeal`, then `check_three_team` and `three_team_verdicts` (a likelihood word
    per team);
  - "Find a third team": `find_third_team` on your blocked two-team offer, up to 3 suggestions;
  - "Make it": `execute_three_team`.
  An AI-built deal with your team arrives as one to-do item (`threeTeamOffers`, 2 days to answer, expiring like
  two-team offers) and is answered with `respond_to_three_team`. A delegated GM makes it himself only within your
  delegation limits (your side as a two-team proposal against `needs_approval_trade`).
- **Q4 Rare.** Target 0–3 a season (soak; FAIL past 6).
- **One deal, not three.** Each pair's assets move through the two-team trade code, so cap, dead money, depth and
  injuries stay right. The log gets one `three_team_trade` line and no `trade` lines. The deal goes to
  `threeTeamDeals` with each team's own get and give at the time. Every pair also lands in `w.trades` (kind
  `three_team`, pick-only pairs too, so they don't count as pick trades) so the trade history and pro scouts still see the players move.
- **Not built:** AI deals around the draft. Draft-weekend trades are pick-for-pick moves, which never hit the cap or a
  wanted player, so there's nothing for a third team to unblock. Also not built: the screens (three columns, the
  blocked-offer button, the news item). The export carries `threeTeamTrades` (franchise-trades.json) and
  `threeTeamOffers` with per-team verdicts (franchise-contracts.json).
- **Soak rows:** deals a season 0.2–3; made for salary or assets 90–100 %; a team at a loss in its own view 0–5 %.
- **Verified (20 seasons):** 0 FAIL, 0 violation days. 1.25 three-team deals a season, all for salary or assets,
  none at a loss to any team. One test assumed every trade record favours the side that accepted. A leg of a
  three-team deal is one-sided by nature, so it now skips `three_team` records. Every leg, pick-only ones included,
  is now recorded as `three_team`. That was a label change after the soak; the full test suite was rerun on it.

## #81 In-season free agents and tryouts (queue 18, `proposals/81-in-season-free-agents.md`)

Settings: `data/roster/fa_pool.json` (every number a placeholder). Rob approved all four questions as recommended.
- **Q1 The pool week by week.** Two of the three pieces were already built: a veteran's anchored ask fades through the
  season (`veteranAnchor`), and unsigned veterans may retire weekly after week 4 by age and competitiveness. New is
  rust. Before, unsigned players sat at full rust (the offseason's weekly rust fills to 1.0 and nothing cleared it),
  so a player signed in week 2 was as rusty as one signed in week 14. Now:
  - at the cut-down (once practice squads are set) a free agent's rust is capped at 0.4: he kept in shape on his own;
  - each week unsigned it grows 0.08;
  - once he signs, practice and games clear it as for anyone.
  He chooses among offers as before (`takes_in_season_offer`). No new "playing time weighs most" rule was needed.
- **Q2 Tryouts** run at the Monday recap: up to 4 a team a week, no cost.
  - A tryout raises the team's football % on him to 50 if it was lower, never higher; a second tryout adds nothing.
  - His rust is recorded exactly on the day.
  - Measurables: there's no separate measurables-known flag in mgmt yet. A player's combine numbers are already
    public (#36's floor), so this adds nothing new; noted for the screen.
  - AI teams try out 1.5 players for each group they're shopping at: a fresh injury to a player still out, or a group
    below its minimum. At most 2 come from each group, the emergency list's players first, only players below 50 %.
  - In a quiet week, a 20 % chance of one look at the thinnest group.
  - Your team runs your picks (`choose_tryouts`), else the staff's.
  - Each team's tryouts make one log line, e.g. "worked out 2 LB, 1 S".
- **Q3 Shortlists.** There was no shortlist structure in mgmt yet, so this builds it. Every list has an owner (Me or
  Staff); the defaults (Free agents, Prospects, Emergency list) are made on first use.
  - Staff lists are kept at every recap and at the cut-down: the emergency list holds 2 free agents a group by the
    team's own fogged value (`World::value` already reads beliefs at the GM's risk quantile, never the truth).
  - Pinned players stay. A player you add to a Staff list is pinned.
  - Flipping a list to Me keeps everything and the staff stop touching it.
  - AI signings to fill a short group now take the best available player on the emergency list first, and fall back
    to the whole pool only when the list has nobody there.
- **Q4 Futures** at season's end, replacing the fixed 10 a team:
  - candidates: the team's own practice squad and the pool;
  - age 30 or under, and within 6 of the team's weakest keeper at his group;
  - score = value, + 3 at an open need, + 2 for its own squad;
  - up to 12 a team and 3 a group, leaving 12 of the 90 for the draft;
  - teams sign in rounds, one each a round, so nobody empties the pool first; whoever isn't picked off a squad is
    released.
  Your team gets a to-do with the staff's picks (3 days; unanswered, they stand; delegated, signed at once).
- **Not built:** the screens (the Free agents tab columns, the Monday recap picker, Managed by on list headers, the
  injury report's "sign now"). The export carries what they read, in franchise-fa.json:
  - `pool`: weeks unsigned, rust word, ask, tried out by;
  - `tryouts`;
  - the sample team's `shortlists`;
  - `futuresTodo`.
- **Soak rows** (fapool):
  | Row | Target |
  |---|---|
  | In-season signings a team a season | 2–25 |
  | Tryouts a team a week | 0.2–4 |
  | Tryouts after an injury over a quiet week | 1.5+ |
  | Rust when signed in season | 0.3–1 |
  | Rust three weeks later | under 0.25 |
  | Unsigned retirements a season | 3–80, 60 %+ aged 31+ |
  | Short-roster fills by promotion | 25–85 % |
  | Short-roster signings off the emergency list | 70 %+ |
  | Futures a team | 5–12 |
  | Futures from the pool | 5–60 % |
- **First full check: one FAIL, fixed.** On the 20-season soak, "Starting slots empty at the season's end" read 0.60
  (target 0; 0.00 before #81). All of it was one team in 2036 and one in 2042. A diagnostic run showed the 2036 case:
  a 3-4 team with 5 defensive linemen (the minimum), two of them hurt for a game or two (not long enough for IR), so
  only three healthy. Its goal-line and short-yardage fronts need four, and the DT2 slot stood empty with five healthy
  edge rushers on the roster. The group-minimum fill counts hurt players, so nothing signed anyone. #81 didn't cause the
  gap; it changed rosters enough to land on it.
  The fix is in the depth chart's fallback groups (the MG22A mechanism that lets a TE play fullback):
  - the line's roles (NT, DT, LDE, RDE) fall back to an edge rusher, then a linebacker;
  - the edge roles fall back to a lineman, then a linebacker.
  A fallback player only comes in after every fit player of the role's own group, so full-strength charts don't change.
  New test: with only two healthy linemen, every defensive slot is still filled and an edge rusher plays inside. It
  fails without the fix.
- **Second full check: a cap gap, fixed.** With the fallback in, 2036 played differently, and HOU spent 185 days over
  the cap (by $0.4M on the day of its first game, $1.5M by October). That's an old gap #81 didn't cause:
  - practice-squad pay counts against the cap week by week, and a call-up earns the 53-man weekly rate;
  - HOU began the season with less room than one week of that, its big deals already restructured in March;
  - the daily "over the cap: make room" step found nothing in season.
  The fix: before each week an AI team keeps room for next week's squad pay plus its call-ups
  (`practice_squad_week_cost`). If short, it restructures first, then releases its least valuable practice-squad
  players until the pay fits. It never cuts a 53-man player for this. Your team is left to you. New test: a team
  squeezed to half a week of squad pay has room for the full week the next day.
- **Watch: unsigned retirements.** About 115 a season on 20 seasons, half under 31 (targets 3–80 and 60 %+). #81
  didn't change that rule (MG24M: weekly from age 30, by age and competitiveness); it only counts it. So it's the
  target that was guessed, not a new behaviour. Left for Rob: it's a lot of 30-year-olds retiring unsigned.
- **Verified (third full check):** tests 349 of 349; 20-season soak 0 FAIL, 0 violation days; 10-season league 0 FAIL.
  Starting slots empty: 0.00. Every fapool row is ok except the two unsigned-retirement rows above (watch).

## #82 Injured-list choices (queue 19, `proposals/82-injured-list.md`)

Settings: `data/health/injured_list.json` (every number a placeholder). The rules themselves (IR minimum 4 games, 8
returns, the 21-day practice window, PUP / NFI minimums) were already in `rules/*.json`. Rob approved the three
questions as recommended: no IR stashing, keep the legal choices, the new name.
- **No stashing.** IR now refuses a player unless the doctor's read (the middle of his visible range, not the truth)
  reaches the 4-game minimum. This applies to every team, yours too. The doctor can be wrong both ways, so some IR
  players turn out shorter than the minimum; the soak counts how often.
- **A1 IR or keep active.** `ir_advice` gives the doctor's range, whether IR is allowed, the suggestion and the cost
  line ("IR frees his spot for at least 4 games and uses a return designation if he's back this season; 6 of 8
  left"). The AI follows the same read:
  - IR when the doctor expects him out at least `irWhenOutGames`;
  - IR sooner when his group is below its healthy minimum, so the spot frees up.
- **A2 The return designation is now a real step.** Before, a player was flagged "can return" when placed on IR and
  activated the day he was healthy, so the 21-day window didn't exist. Now:
  - designating him (`designate_for_return`) opens his practice window and uses one of the 8 returns;
  - activation needs an open window and no longer uses a second return;
  - a window that runs out without an activation leaves him on IR for the season (logged "window_expired").
  - The doctor's odds he's ready inside the window are a likelihood word. While the window is open they shrink with
    the days left.
  - The AI designates when those odds reach 0.6, keeping 1 return back until week 12.
  - The staff warning ("Return designations are going fast: 3 of 8 left in week 6") fires when the share used runs
    more than a quarter ahead of the season's share and 5 or fewer are left.
- **A3 Camp lists.** A player hurt since before camp goes on PUP at the cut-down; a college injury carried into camp
  goes on NFI. Either needs the doctor to expect him out at least the list's minimum. Neither counts toward the 53 or
  uses a return. Someone hurt in camp itself goes on IR as before. He comes off once healthy and past the minimum,
  cutting the weakest at his group if the 53 is full and he's worth more. To know when and where he got hurt, a
  player's file now records the injury's day and whether it was a college injury.
- **Part B, the Injuries and medical screen.** The UI isn't built. The export carries its four tabs for the sample
  team in franchise-health.json `injuries`:
  - day to day: injury, status, practice, the doctor's range and suggestion;
  - reserve lists: returns left, counts by list, one row a player by earliest return with "practice window: day 9 of
    21", the readiness word and "available next week";
  - at risk: wear, fatigue and proneness flags with a suggestion;
  - league: other teams' published, sometimes bent, reports.
  Left out for now: rehab progress and setbacks, who's treating him, and opponents sorted first. The data for those
  isn't kept per player yet.
- **Test fix elsewhere:** #61's three-team test cut "the least valuable player" to make room. With more short-term hurt
  players now staying on the 53, that release can be refused, so the test helper moves on to the next player.
- **Soak rows** (injuredlist), 4 seasons:
  | Row | Reading | Target |
  |---|---|---|
  | Return designations per team a season | 4.28 | 1–8 |
  | Practice windows that ran out | 2.7 % | 0–30 % |
  | IR players who'd have been back inside the minimum (the doctor's read was off) | 15.4 % | 0–20 % |
  | IR placements refused a season | 0 | 0–5 |
  | Camp-list placements per team at the cut-down | 0.21 | 0.1–3 |
- **Verified:** tests 354 of 354; 4-season soak 0 violation days, only the usual two short-run career FAILs, every
  injuredlist row ok. The mood test's "every transaction scanned" check was made robust here (see #80). The 20-season
  soak ran with nagging and #80 on top (see #80's verify line).

## Nagging injuries (queue 20, `proposals/33-injury-impact.md` "Addition: nagging injuries")

Settings: `data/health/health.json` `nagging` (every number a placeholder).
- **The roll.** At the injury, a Minor or Moderate injury of a lingering type is rolled nagging. The 16 types are as
  the addition lists them: low and high ankle sprain, turf toe, plantar fascia, hamstring, quad, groin and calf
  strains, hip pointer, core muscle, AC joint, back strain, ribs, knee bruise, MCL sprain, hand and wrist.
  - Chance: 30 % × (1 + 0.5 × (proneness − 10.5) / 9.5) ÷ (1 + 0.5 × (healing − 10.5) / 9.5), at most 90 %.
  - A college injury carried into camp isn't rolled.
- **Each game he plays on it:** 50 % to add one game to his recovery, no cap. It's separate from aggravation: in a
  game where aggravation fires (the setback into more games or a worse tier), nagging doesn't roll as well.
  - Recovery still loses one game for each game played, so a nagging injury played on loses about half a game a game
    on average. It can't loop forever.
- **Shown:** a "Nagging" tag on the injury, never the odds. After the first extension the doctor notes "may keep
  nagging until you rest him". These appear in the weekly report line, the health export's player rows and #82's
  Day to day tab.
- **The AI decides on the same information.** Once the doctor's note is out, the head coach rests him half the time
  (`aiRestAfterNote`), unless the team is in a late playoff race. Your team gets the same when you leave the call to
  his policy.
- **Soak rows** (nagging), 4 seasons:
  | Row | Reading | Target |
  |---|---|---|
  | Minor / Moderate injuries rolled nagging | 23.7 % | 3–40 % |
  | Spell length per expected game, played through / rested | 1.92 | over 1.05 |
  | Extra games added when played on | 0.77 | 0.2–3 |
  | Nagging injuries that became an aggravation | 4.0 % | 0–30 % |
  | Longest Minor / Moderate spell | 6 games | 0–12 |
  The first version measured spells in calendar weeks. An injury from the last game ran through the offseason, when
  no games pass, and read as 15 "games". Spells are now counted in the team's games.
- **Verified:** tests 357 of 357; 4-season soak 0 violation days, only the usual two short-run career FAILs, every
  nagging row ok. The 20-season soak ran with #80 on top (see #80's verify line).

## #80 Team direction (queue 21, `proposals/80-team-direction.md`)

Settings: `data/ai/direction.json` (every number a placeholder). Rob approved all five questions.
- **Weights only.** A team's direction replaces its GM's win-now lean in #9's horizon weights. The lean still nudges
  them by 20 % of its own row, and this season's worth still scales the first year. Everything that reads value
  follows with no new rules: trades, free agency, cuts, the draft board and the cap planner all go through
  `World::value` / `horizon_overall` / `horizon_weights`.
  The test checks it: a Blow it up team values its youngest player against a 30+ veteran more than a Win now team does.
- **How AI teams pick** (and what your staff suggest), one score:
  - strength: the win share its roster projects, at the deadline blended half with its playoff odds;
  - age: an old roster is pushed toward the extremes (old and good goes all in, old and bad tears it down);
  - the GM's effective lean;
  - next season's cap room.
  Five bands turn the score into a direction. At most 3 AI teams on Win now and 3 on Blow it up: the strongest
  scores keep it, the rest step in one. A team changes only when its score is past the band's edge by 0.15.
  - AI teams pick on their first day, at the season review (after the GM's drift) and when the deadline weeks open.
  - Your team is never picked for you. Your staff's suggestion comes with a one-line reason ("a good roster, an old
    one: get better this year without mortgaging the future").
  - A delegated GM with no direction from you keeps his own lean, which is the same as picking by his philosophy.
- **The media's read:** yours is public; an AI team's is right 85 % of the time, else a neighbouring direction.
- **Flip-flopping:** a second change between season reviews costs owner standing (−4) and fan satisfaction (−3), and
  makes a "no plan" news line. The review starts a fresh count, so a deadline turn followed by next season's pick
  isn't flip-flopping.
- **Hooks on the same word:**
  - **Depth chart:** when the staff pick an Auto starter, a player 25 or under gets +4 on a Rebuild or Blow it up
    team (+2 on Retool). So he starts when within about 2, instead of being beaten by 2.
  - **Mood:** declaring Rebuild or Blow it up gives veterans (28+) a standing "the team is rebuilding" reason. It's
    sized by their winning preference, ×1.6 for Blow it up. Young players get "a chance to play", sized by playing
    time. Trade requests already follow mood.
  - **Owner:** a losing shortfall counts ×0.6 for a declared Rebuild for 2 seasons, ×0.5 for Blow it up for 3; then
    ×1. Contending counts it ×1.2, Win now ×1.4.
  - **Fans:** falling satisfaction moves at 0.6 of its pace while that patience lasts. Declaring Blow it up costs −6
    satisfaction, Rebuild −2.
  - **Deadline:** Rebuild and Blow it up teams sell, Win now and Contending teams buy, alongside the old worth and
    odds tests.
- **#62's buyer and seller matching** in the trade finder and AI partners is #62's to do. This item marks them and the
  deadline reads them.
- **Export** (franchise.json `directions`): labels; every team's direction, the media's read, since and history;
  your staff's suggestion and reason. Trade records now carry both sides' directions on the day.
- **Old tests made robust,** since the seeded leagues now play out differently:
  - mood: every transaction before the last day is scanned. One logged after the last day's scan, a waiver clearing,
    is read the next morning.
  - #54 plan mode and #42 agents: a generated league's first year can have no free agents at all (one, from one cap
    cut, before this change). The tests now release a vested veteran themselves.
  - #12 charts: the test helper skips slots whose starter is promised a start.
- **A real fix found by those tests:** a "player out" saved chart for a starter who was promised a start asked whether
  to break the promise, though he was hurt and couldn't play anyway. Benching a hurt starter no longer counts as
  breaking a start promise.
- **Verified (full check):** tests 361 of 361; 20-season soak 0 FAIL, 0 violation days; 10-season league 0 FAIL.
  Watch over 20 seasons:
  - directions in use fall to 3.2 of 5 in the later seasons, and Blow it up never appears;
  - only 12 % of deadline deals run from a Rebuild / Blow it up team to a Win now / Contending one (55 % over 4
    seasons);
  - deadline-day trades read 18 (target 6–10; 8–12 before #80).
  Matching buyers with sellers is #62's job (queue 22); see its review.

## #62 Trade logic: full pass (queue 22, `proposals/62-trade-logic.md`)

The write-up the plan asks for is `docs/handoffs/trade-logic-review.md`; the reports are in `docs/reports/trade-review/`.
- **Analysis switches, off by default.** `World::fogOff` makes every belief read the truth and skips trade noise;
  `World::cleanRoom` makes every GM neutral, on Retool, with no drift and no direction picks. Neither runs in a
  real game.
- **The referee's "logic" share** first counted mutual fit gains as a mistake. A trade can be good for both teams, so
  the review reports each side's edge over its partner: (its true gain − the partner's true gain) / 2.
- **The probes run on the 32-team league,** because the 8-team league prices picks off the 32-team chart (fix list 5).
  The partner is the AI team with the most cap room, so the cap doesn't block what's being probed.
  - Probe 4 ("a bad contract is refused without a sweetener") is marked as expected to fail. It documents fix
    list 1, so it stays in the suite and turns green when that fix lands.
- **Draft trades:** these were a fixed 36 a draft, the backstop cap hit every year. Now each pick is in play with
  odds 0.1 (`callScale` in `data/draft/draft.json`), and the cap is a 60 backstop. That gives 25–28 a draft, varying
  by season (the plan wants odds, not quotas).
  Scaling the size of each call didn't vary the count; gating the pick did.
- **Tried and reverted** (none moved its row; they're fix list items now):
  - a rival margin on acceptance;
  - a long-shot "hold" chance;
  - a higher floor for star trades;
  - skipping stars on deadline day.
- **Watch, not FAIL:** blockbusters, stars traded and long-shot sellers are watch rows. They run about 3× the plan's
  targets, and the levers I tried didn't move them. Whether the targets or the trade finder should give way is
  the review's open question 4.

## London fix (UI session's report; done ahead of the queue because it blocked #62's soak)

The UI session found London in 2044 at 33–38 players from March to the cut-down. That team was cap-tight and filled
its roster only on Sep 1.
- From the day after the undrafted signings to the cut-down, once a week, an AI team that is short makes room and
  signs from free agency:
  - it is short when a group is below its minimum or the team has fewer than `offseasonFloor` players (70,
    `data/roster/policy.json`);
  - it restructures for room first and never cuts to sign;
  - it signs the best free agent it can afford at the short group, else the cheapest one there.
  Your team is never touched.
- The week-1 snapshot now reads the depth charts built for the game (the report's second point). Games themselves
  were never affected.
- **Found by the full check:** the signing check let an international-pathway player join a team already at 90 even
  when its one exemption slot was used. The new weekly fill could take a team to 91 (three teams, 20 days in 20
  seasons). The exemption now applies only while the slot is free.

## #89 ratings.json change (Rob: "in the morning") — held

The change, scripted and tested:
- `finding_space` becomes `coverage_recognition` ("Coverage recognition") in the Mental group, after play
  recognition, with the same values;
- `double_teams` moves from Pass rush to Run defence;
- positions.json (6 weights) and practice.json (4 lists) read the new key.

Held, not committed. Moving two ratings changes the order the generator rolls them, so every seeded test league
comes out different. On the new leagues three test cases fail:
- **Two in the 3d session's sim-bridge tests** (`test_sim_team.cpp`). Team A's kick-return chart is three starters
  (two safeties and a receiver). The bridge takes the returner only from that chart, skipping anyone already in a sim
  role, so the sim gets no returner. That's a real gap: return charts keep 3 names and can be all starters in any
  league. I asked the 3d session (its file) for a fallback to the best returner who isn't already in a role.
- **One here** (`#54 a pencilled signing`): it assumes a free agent exists on day 5 of the league year. I'll make it
  find one when the rename goes in.

The 4-season soak on the rename was clean (0 violation days; only the usual short-run career FAILs). Next step: when
the bridge fallback is on main and Rob okays merging main here, re-apply (`r89.py`), fix the #54 test, run the
suite, commit.

## Character-risk check (Rob, 2026-11-23)

The question: do strict GMs draft fewer character risks? The findings are in the review. The soak now has diagnostic
rows for risk picks, in rounds 1–2 and in rounds 3–7:
- the drafting staff's character read at the pick;
- how many of those picks the staff saw as a risk at all;
- the mean penalty on the board.

The rows are informational and change nothing about the drafting.

## #94 Injury report rework (queue 24, `proposals/94-injury-report.md`, approved 2026-11-24)

Rob's rule: "there are no injury report lies". The doctor's Injuries section is part of the practice report, honest for
every team, with nothing for you to set.
- **What's gone:** AI teams bending about 1 in 10 lines, being "caught", the report-bending mood reactions ("left off
  the report", "labelled on the report") and their soak rows. `health.json`'s `report` block is new.
- **His real chance to play Sunday** (hidden), from two cases:
  - eligible to play hurt and called to (#33 7c, unchanged): 72 % with one game left, 20 % with two, 5 % with three
    or more (+5 points for a Minor injury);
  - not played through but one game left on a Minor or Moderate injury: 25 % that his body is ready (he then plays
    healed, with no dip);
  - otherwise 0 (a Serious injury, or more games left): Out.
  Each case adds 1 point per healing point from 10.5. Toughness plays no part here (Rob's answer 3: it softens the dip
  and feeds his willingness).
- **The doctor's read:** after each practice, his chance plus an error. The error's spread is 0.18 + 0.014 per
  Diagnosis point under 10 (a 4 reads with about 0.26, a 17 with about 0.08), wider on Wednesday (×1.4) and Thursday
  (×1.2). A read of 0.5 or more says Questionable, else Doubtful; Out is a fact the doctor knows, so it's never misread.
  Friday's word is final. When the word changes over the week, the note says "Moving better today" or "Setback: held
  back".
- **Game day** (after practice, before the charts): a roll of his real chance.
  - Ready and played through: he plays with the dip and counts as rushed (as before).
  - Ready and not played through: healed, he plays.
  - Not ready: he sits, and "not ready on game day" is logged.
- **Timeline word** for Out lines with 2+ games: "Week to week" up to 3 games, "Out N–(N+2) weeks", or
  "Season-ending" when he's out for the team's remaining games. Reserve-list players aren't on the report (the
  Injuries screen's Reserve tab has them).
- **Participation** stays as built (#22): a player played through practises Limited, one sitting does not practise.
  "How he practised" doesn't move the chance, because participation follows the call; a trainer's choice that changes
  the chance needs the per-practice stop the design dropped.
- **Exports:** every team's lines with the Wednesday/Thursday/Friday words, participation, the timeline word and
  whether he played (`reportColumns`). The Injuries screen's League tab gets every other team's public lines, and
  `opponentThisWeek` holds this week's opponent's lines for the practice report's toggle. Your doctor's range and odds
  stay in Day to day.
- **Tests** (`test_injury_report94.cpp`, 250 trials): Questionable played 73 %, Doubtful 28 %, Out never. A step off:
  Diagnosis 4 about 15–19 %, Diagnosis 17 under 1 %.

## FA-opening cap room (Rob 2026-11-25; the UI session's note)

The UI session saw almost no room when free agency opened in its test league (Cleveland $2.95M, New York $0).
- **Where:** `proto.exe` defaults to the 8-team `stage4-8` league. The 32-team league opens free agency with plenty of
  room (seed 2027, second league year: mean about $100M of a $344.5M cap, no team under $5M), on main and on this
  branch.
- **Why:** the rookie scale (`figures.json`) is written for 32 teams and was read by overall pick number. An 8-team
  draft is picks 1–56, so every rookie was paid like a first- or second-rounder. Four classes of that took 30–36 % of
  the cap, half the teams were over next season's cap at the new league year (Boston −$43.7M), and compliance cuts
  left them at about $0.
- **Fix:** a pick is priced at its 32-team equivalent, 1 + (pick − 1) × 32 / teams (`rookieScaleTeams`), for drafted
  deals, the generated league's rookie deals and Plan mode's projection. In 8 teams, pick 9 is priced as pick 33. A
  32-team league is unchanged to the dollar, so no seeded 32-team league moves.
- **After the fix** (8 teams, seed 2027, second league year): mean room at the opening stop is $73M (was −$3M), and
  teams spend it, with $44M left after opening day. Two of eight are still tight (Cleveland $1.3M, LA −$4.2M before
  compliance). Each carries a $50.2M quarterback franchise tag on top of big veteran deals: a team's own cap situation,
  not the market.
- **Not covered:** the free-agent market fix's open item (signings at or near the minimum, 17–19 % against 25–35 % in
  the 32-team soak). Room in the 32-team league was never short, so this fix doesn't touch that row; it still needs
  its own look at the bottom of the market.
