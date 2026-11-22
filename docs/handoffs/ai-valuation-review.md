# #9 AI valuation and #10 league moves and news — review for Rob

Branch `mgmt/ai-valuation` (from main 08029cc; nothing pushed or merged). Brief:
`ai-valuation-moves-implementation.md`. Every choice made without asking is in `ai-valuation-inferences.md` (V1–V56).
Progress log: `ai-valuation-progress.md`.

## Where it stands

AV0–AV9 are built, one commit each, after the cap check carried over from the fog branch. Every milestone ended with
all tests passing, a 10-season run with 0 FAIL and no rule violations, and the reports and viewer regenerated.

**Tuning pass after your answers (2026-11-21).** All five answers are in (see "Your answers and what changed" below).
After the pass, the 10-season run has 163 checks: 0 FAIL, 24 watch (was 33), no rule violations, 262 tests passing.
Every #9 / #10 check is inside its target except FA signings near the minimum (24.9 %, target 25–35). The only new
watch item is cap dumps (6.2 a year, target 2–6), the cost you accepted for keeping stars. Over 20 seasons cap use
rose to 89.5 % (was 87.6 %) with no cap setting changed, and cap dumps settle at 2.4 a year.

## What was built, milestone by milestone

| Milestone | What you get |
|---|---|
| AV0 | The gap list (top of the progress log) |
| AV1 | One projection engine: every team projects every player four seasons ahead from its own fogged view (growth, decline, injuries, who controls him each season and the chance to keep him), plus a projected depth chart |
| AV2 | Player value is contribution over the seasons the GM cares about: horizon weights by his lean (± the owner), this season's worth (games left × playoff odds), value over the position's replacement level, the contract, the chance to keep him, read at his risk quantile. Roster decisions use the same read |
| AV3 | Trades value the roster after the trade, not a sum: a second backup adds little, roster spots cost, piles of late picks are discounted, a top-3 % player needs two real assets back (the star floor), no team trades away bodies it can't replace. Picks are priced where they'll land after the trade; conditional picks at the team's own odds; resends get the same answer and a third annoys the GM; deadline sellers come from season worth |
| AV4 | The free-agent market: a pre-pass sets prices by position and tier from supply and demand; a free agent's ask falls each day nobody bites and rises with several bidders; he signs the best offer within 3 % at the day's end (the hidden bar is gone); AI teams spend a yearly budget by their spend scale. **F72: prices follow the money teams have** (cap plus the league's mean carryover) |
| AV5 | Negotiation with memory: agents with a style and a relationship with each front office, an inflated opening ask, rounds, the gap table (close / counter / lowball / insult), walk-aways and cooling-off, a round less when he comes back. A straight fair offer is never beaten by playing games (tested). AI teams negotiate the same way |
| AV6 | GMs are people: the philosophy lives on the GM and a new GM brings his own; the analytics scale finally means something (production vs the scouts' eye, steeper age curves, a flatter pick chart); GM ratings matter (trades = judgement noise, negotiation = price, relationships = agents' starting mood). "Cutthroat" is now "Ruthless" |
| AV7 | One decision loop: a weekly roster audit per team (holes now, next season and later, with reasons in words; short groups; injured starters; surplus; dead weight; next season's cap gap) that every channel reads; a filled need closes for a week; a trade gives way to a free agent nearly as good; no weekly volume caps |
| AV8 | Every move has a reason, the GM who decided it, the philosophy lean that tipped it and a public line ("Denver add …: no starter-quality CB this season: an Aggressive GM's move"). News is judged on public profile, never ratings (fixes the leak), in headline / feed / log tiers with daily rollups; injury reports bend per #10; rumours leak from real activity with a likelihood word; the media's weekly power rankings. All exported |
| AV9 | 18 new soak checks for #9 and #10, and tuning |

## Your answers and what changed

| # | Your answer | What I did | Result (10 seasons) |
|---|---|---|---|
| 1 | Cap use: leave for now (#40's cash-floor pricing should close it) | Nothing | Week-1 cap use 93.3 % over 10 seasons; 20 seasons below |
| 2 | Deadline day: keep about 10 | Nothing | 8.7 deadline-day trades (target 6–10) |
| 3 | Stars: extend or tag more readily, and track Edge and LT too | Found two causes and fixed both (V57–V59): a tag was never turned into a long deal, and top QBs and LTs over 31–33 were let go by the re-sign age limit. Top-12 players at the five premium positions now count as stars everywhere: re-signed at up to 1.4 × market to the cap's edge, extended a year early, tagged first; on the July tag deadline a tagged player gets a long-deal try (80 %) | All five 12.4 % → **2.2 %**: QB 31 → **5**, WR 5 → **2**, CB 3 → **1**, Edge 11 → **2**, LT 12 → **1** |
| 4 | Headlines: about 8 a week | The bar from 5 to 5.5 | 11.1 → **9.2** a week (target 6–10); no low-profile headlines |
| 5 | Hauls: near half, and check that it varies by GM | The target is now 35–65 %; the check asks every team once a season (was up to 8 asks); a new check on the gap between GM halves (V60) | **51 %** accepted. Rebuilding GMs (lower half of the win-now lean) accept 63 %, win-now GMs 39 %: a 25-point gap (target 10–70). Pick-minded and player-minded GMs split about evenly |
| – | Waiver claims (no decision needed) | `claimMargin` 3 → 4 (V62) | 293 → **235** a season (about 230) |
| – | Needs filled twice in a week (no decision needed) | The roster filler's two fallbacks now prefer groups whose need is still open; the check counts healthy players only (V61) | 14 → **4.9** a season (target 0–10) |

A cost to know about: cap dumps rose from 4.0 to 6.2 a year (target 2–6). Stars are now re-signed up to the cap's edge,
so a few more teams trade away a contract to get compliant. Dead money is 13.1 % of the cap (12.9 % before; the old
watch item).

## #42 talks fixes (your "fix these", 2026-11-21)

Two places where the talks code differed from the design now match it (V65, V66), with tests:
1. **Opening day's cooling-off is 6 hours** (was a day). The world now has an hour of the day; when an agent walks
   away on opening day he takes calls again 6 hours later ("He won't take your call until 15:00"). Every other
   cooling-off is unchanged.
2. **A close offer earns an extra round** (was: the first close offer was free). The first close offer in a talk adds a
   round to what's left; later ones use a round, as before.

These change your own negotiations, not the AI league: AI GMs open within a few % of the ask and almost never walk an
agent away, so the 10-season run is identical to the tuning pass. Until a live screen steps opening day by the hour,
everything in the sim happens at hour 0 of a day.

## Soak results against the targets (final runs, after the tuning pass)

10 seasons (docs/reports):

| Check | Result | Target |
|---|---|---|
| Week-1 cap use | 93.3 % | 88–99 |
| All trades a year / player trades | 93.8 / 51.6 | 85–110 / 40–70 |
| Deadline-day trades | 8.7 | 6–10 |
| AI trade values vs truth (rank correlation) | 0.64 | 0.6–0.98 |
| Teams under 10 % odds at the deadline that sell | 100 % | most |
| Young stars sold by losing teams, a season | 0.2 | 0–2 |
| Unsigned veterans' asks after 3 weeks | down 34 % | 20–40 |
| FA spend share of room: spenders minus thrifty | +65 points (now totals by fifth, V64) | visibly more |
| Trades a season: aggressive minus cautious | +0.5 | more |
| AI in-season signings and claims per team | 12.5 | 8–20 |
| Moves with a reason | 100 % | 100 |
| Injury-report bends / Out listed healthy | 10.6 % / 0 | ~10 / 0 |
| Star-floor breaks (10 seasons) | 0 | 0 |
| Scripted hauls accepted / gap between GM halves | 51 % / 25 points | 35–65 / 10–70 |
| Top-10 QB / WR / CB / Edge / LT reaching FA | 2.2 % (5 / 2 / 1 / 2 / 1) | 0–5 each |
| FA signings near the minimum | 24.9 % | 25–35 (watch) |
| Headlines a week in season | 9.2 | 6–10 |
| Low-profile headlines (10 seasons) | 0 | 0 |
| Needs filled twice in a week, a season | 4.9 | 0–10 |
| Waiver claims a season | 235 | ~230 |
| Cap dumps a year | 6.2 | 2–6 (watch; new) |

20 seasons (docs/reports/franchise/soak-20-seasons.md): 0 FAIL, 24 watch, no rule violations. Week-1 cap use **89.5 %**
(ok; 87.6 % before this pass, with no cap setting changed: keeping stars spends the room); trades 105.8 a year, 9.95 on
deadline day; top-10 premium players reaching FA 2.0 % (QB 4.5, WR 1, CB 1, Edge 2, LT 1.5); hauls 57 % with a 15-point
gap between GM halves; headlines 9.6 a week; double fills 4.8; claims 264; FA signings near the minimum 26 %; cap dumps
2.4 and dead money 12.0 % (both ok over 20 seasons). One #9 watch item: one star-floor break in 20 seasons.

Before the tuning pass, 20 seasons gave 0 FAIL, week-1 cap use 87.6 %, trades 106.4 a year, star-floor breaks 2, hauls
45 %, top-10 QB / WR / CB reaching FA 11 %, headlines 11.5 a week.

## Inferences to look at first

1. **F72, prices follow the money (V25, V37).** Market values now price against the cap × (1 + the league's mean
   carryover share), capped at +60 %. Twenty-season cap use went 82.3 % (before) → 89.1 % (AV5) → 87.6 % (final): better,
   but short of the ~90 % target. The late-milestone drop comes mostly from the AI's free-agency budget (thrifty GMs keep
   half their room or more). Raising the budget shares or `carryPriced` is the next lever.
2. **Two older cap bugs (V36).** A minimum-benefit deal kept its "counts as the minimum" flag through a franchise tag,
   a tender or an extension. One $29.97M tag counted as $1.2M, and cutting the player later charged $30M at once. Now
   fixed.
3. **The roster value keeps 0.3 of the old age charge (V10).** The projection alone kept too many veterans.
4. **Proposers respect their own star floor (V55).** The first soak found AI proposers trading away stars that their
   own valuation vetoed.
5. **No volume caps (V45).** The caps are gone; volume comes from call chances (0.4 and 0.18) and prices.
6. **A minimal agent (V31).** There were no agents in the code: 40 of them, each with a style and a relationship.
   Backlog #42 adds the rest.
7. **Public profile (V48).** Contract share, honours, starting role and draft round. #24's public letter is a team's
   own view, so it isn't used.
8. **Premium stars (V58, V59).** A top-12 player at QB, WR, CB, Edge or LT, by his own team's read, under the
   position's age limit (QB 37, LT 34, others 32). Top-12 rather than top-10 because each team reads through its fog.
   Data: `data/contracts/negotiation.json` `starRetention.premium`.
9. **Not built:** difficulty (no setting exists; backlog #51), conditional-pick and pick-slot soak checks (the AI
   doesn't propose such deals), the talk state and audit in the export, and the #40 "how" engine (today's code stands
   in).

## Questions for Rob

All five are answered (see "Your answers and what changed"). Nothing is waiting on you except the merge, which the
management session does on your word. The original questions, for the record:

1. **The 20-season cap.** 87.6 % against about 90 %. Should thrifty GMs spend more of their room (budget 20 % → 35 %), or
   should prices lean harder on carryover (`carryPriced` 1.0 → 1.5)?
2. **Volume.** Trades sit inside the range with no caps (101 a year). Deadline day reaches 10 because sellers now shop
   up to 3 players. Is that the feel you want, or should deadline day be quieter?
3. **Stars reaching free agency.** 12.7 % of the top-10 QBs, WRs and CBs reach the market (target 0–5). Do you want the
   AI to extend or tag these more aggressively (#9 §7.7), at the cost of more cap tied up early?
4. **Headlines.** About 11 a week now. Do you want fewer, bigger headlines (raising the bar gives about 6–7)?
5. **Scripted hauls.** Real-style hauls (two firsts, two seconds and a starter) for a top-3 % star are accepted 47 % of
   the time. Should GMs take them more readily (trimming the star's price), or is a coin flip right for stars?
