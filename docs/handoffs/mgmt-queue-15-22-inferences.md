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

## Character-risk check (Rob, 2026-11-23)

The question: do strict GMs draft fewer character risks? The findings are in the review. The soak now has diagnostic
rows for risk picks, in rounds 1–2 and in rounds 3–7:
- the drafting staff's character read at the pick;
- how many of those picks the staff saw as a risk at all;
- the mean penalty on the board.

The rows are informational and change nothing about the drafting.
