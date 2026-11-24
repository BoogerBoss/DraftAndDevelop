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

## Character-risk check (Rob, 2026-11-23)

The question: do strict GMs draft fewer character risks? The findings are in the review. The soak now has diagnostic
rows for risk picks, in rounds 1–2 and in rounds 3–7:
- the drafting staff's character read at the pick;
- how many of those picks the staff saw as a risk at all;
- the mean penalty on the board.

The rows are informational and change nothing about the drafting.
