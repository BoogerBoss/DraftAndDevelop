# Pro rules review — summary and decision sheet

_2026-11-16. Five parallel research passes compared current pro rules (2024–2026) with our design.
Detail tables, with sources, are in [pro-rules/](pro-rules/):
[01 on-field](pro-rules/01-on-field.md) · [02 game operations](pro-rules/02-game-operations.md) ·
[03 contracts and cap](pro-rules/03-contracts-cap.md) · [04 roster transactions](pro-rules/04-roster-transactions.md) ·
[05 league and discipline](pro-rules/05-league-discipline.md)._

**Caveat:** several official pages wouldn't load, so some facts rest on search summaries, team sites
and news reports. Items marked "(verify)" in the detail files — and every dollar figure — must be
spot-checked against the rulebook / CBA before coding. Our game copies how rules work, never their
wording or names.

**2026-11-17:** the on-field, game-operations and replay rows were re-checked against the full 2026
rulebook ([rulebook-2026-check.md](rulebook-2026-check.md)). Nine statements were corrected in 01 / 02 and many missing
rules were added; see section D.

**Overall:** most of the on-field rules and the league structure are already covered. The biggest
problems are in contracts (an outdated cap floor and stale figures) and a few places where our design
contradicts the pro rule.

## Decisions (Rob, 2026-11-16)
- **A3:** future picks tradable **3 drafts out** (pro).
- **A1, A4, A6, A7, A8, A9:** match the pro rule.
- **A2:** **keep ours** — 4 practice-squad players protected for the whole season (Rob's choice; different on purpose).
- **A5:** **match pro** — every team must be under the cap when the new league year / free agency opens, counting only the top 51 cap hits until the regular season; then everyone counts. Our old compliance-date window stays only as a non-default rule option.
- **B:** add **all** missing rules as rules data with pro defaults.
- **C:** keep the intentional differences.

## A. Where our design contradicts the pro rule (decide each)
| # | Item | Ours | Pro | Recommendation |
|---|---|---|---|---|
| A1 | Game-day actives | 46 | 48 (47 unless 8 OL active) + emergency 3rd QB who doesn't count | Match pro |
| A2 | Practice-squad protection | 4 unpoachable for the whole season (Rob's choice) | 4 protected **per week** | Keep ours — different on purpose |
| A3 | Future picks tradable | 5 years out (Rob's choice) | 3 drafts | Rob's call |
| A4 | Cap floor | 89 % over rolling 4 years | **90 % in cash** over fixed blocks (shortfall paid to players) + a **95 % league-wide cash minimum** | Match pro |
| A5 | Offseason cap | Over the cap allowed until a compliance date | Under the cap from day one of the league year, but **only the top 51 cap hits count** until the season | Rob's call (pro = top-51 rule) |
| A6 | Figures | Cap $300M (2027); 2025 minimums, rookie #1 ~$48M, 2025 RFA tenders | 2026 cap $301.2M → ~$320M in 2027; fixed minimum schedule ($930K → $1.345M, +$45K / yr); #1 pick ~$57M; 2026 tenders $8.1M / $5.8M / $3.7M with a "110 % of last salary" floor; separate lower right-of-first-refusal tender | Match pro |
| A7 | Proven performance escalator | Rounds 3–7 | **Rounds 2–7**, three levels (snap shares, +$250K, Pro Bowl → 2nd-round tender) | Match pro |
| A8 | Coach challenges | Extra challenge after 2 wins | Extra after **1** win (max 3); a lost challenge costs a timeout | Match pro (Modern pro preset) |
| A9 | Tiebreakers | One chain | **Separate division and wild-card procedures** (wild card: conference record before common games, min. 4 common games, one club per division first, head-to-head only as a sweep, restart at step 1 when a club drops out) | Match pro, lock all steps now |

## B. Missing rules (recommendation: add all as rules data, pro defaults)
**On-field (01):** out-of-bounds clock rule (clock restarts except last 2:00 of the 1st half / last 5:00 of the game) · penalty enforcement data (spot, half-the-distance, loss of down, accept / decline, carry-over on scores) · untimed down after an accepted defensive foul · kickoff detail (touchback spots 35 / 20, short or out of bounds = 25 yards from the kick spot, landing zone, safety-kick spot) · hip-drop tackle ban (on in Modern pro) · defenseless-player rule · late-game / 4th-down fumble rule and fumbles out of the end zone · ineligible-downfield distance (1 yd pro, 3 college) · current onside-kick rules.

**Game operations (02):** coin toss and choices (AI weighs wind) · injury runoff and the injured player sitting out a down · overtime detail (OT timeouts, two-minute warning, safety ends it) · expanded replay scope · **an official error-rate setting** (otherwise replay has nothing to fix) · automatic ejection after 2 unsportsmanlike fouls (ties to the emergency QB) · **who decides timeouts / challenges / the toss at each involvement level** (AI head coach in AI-run modes).

**Contracts and cap (03):** top-51 rule (if A5 goes pro) · bonus acceleration on trades and cuts · veteran salary benefit (cheap cap hit for veterans on minimum deals) · ERFA tenders · 3-year undrafted rookie deals and the 25 % raise cap · max two post-June 1 designations a year · void years, option bonuses, guarantee types with vesting dates · franchise-tag compensation (two 1st-round picks) and the mid-July tag-extension deadline.

**Roster transactions (04):** accrued season defined (6 games on full pay) · RFA offer-sheet flow (5-day match, pre-draft deadline) and ERFA · reserve lists (PUP, NFI, suspended, exempt, did not report, retired) · IR numbers (min. 4 games, 8 returns + 2 in playoffs, 2 per player, 21-day practice window, IR before the cut = season over) · no trades from the deadline to the new league year; after the deadline all cuts go through waivers · waiver order (draft order through week 3, then standings; 24-hour claims) · termination pay for vested veterans · poached PS players get 3 weeks' active pay · 2 elevations per game · 90-man offseason roster and reserve / future contracts · offseason phases, OTAs, rookie minicamp · draft clock per round, playoff teams ordered by elimination round, comp picks topped up to 32, pick forfeiture for tampering · supplemental draft conditional and rare.

**League and discipline (05):** reseed vs fixed bracket setting · "division winners guaranteed top seeds" setting (a ready-made committee vote) · coach-hiring windows tied to playoff rounds (coaches still playing can only be interviewed) · comp picks when your developed staff are hired as head coach / GM elsewhere · post-game league fines for flagrant fouls (doubling for repeats) · substances: recreational = treatment and fines, PEDs = suspension ladder · discipline process (incident → investigation / paid leave → ruling → appeal) · Thursday short weeks and rest-day fatigue · 8 home / 8 away, bye window · calendar sub-phases (league meeting for votes, OTAs, waivers / PS day, tag deadline) · award names consistent with the set history.

## C. Different on purpose (keep, already decided)
16 games + bye and a 12-team playoff · teams based abroad (not US teams visiting) · 4th-and-long onside alternative only as a Custom option · officials and the replay office not modelled as people · team-performance incentives simplified (paired with playing time) · contract cooling-off period (our own rule, labelled as such).

## D. 2026 rulebook check (2026-11-17)
Read the full 2026 rulebook against 01 and 02. Same decision as B applies: everything becomes rules data with pro defaults.
- **Corrected:** 10-second runoff starts at the two-minute warning (not the last minute) · injury after the two-minute
  warning charges the team's own timeout first · tripping is 15 · end-zone DPI from inside the 2 = half the distance ·
  replay-ordered ejection costs 15 yards · replay-assist list (no illegal contact / ineligible downfield) ·
  regular-season OT is a hard 10:00 cap · kickoff short / out of bounds = 25 yards from the kick spot · two-minute fumble
  rule covers tries and both teams · ineligible downfield has no "crosses the line" condition · enforcement method is
  "three-and-one".
- **Decided:** fair catch on kickoffs is allowed (Rob, 2026-11-17): dead at the spot of the catch.
- **Added:** penalty enforcement model, clock triggers, catch / throwing-motion definitions, OT chance-to-possess and
  turnover rules, replay outcomes, challenge edge cases, kick details, jersey ranges, substitution hold.
  Lists in [01](pro-rules/01-on-field.md#2026-rulebook-additions-checked-2026-11-17) and
  [02](pro-rules/02-game-operations.md#replay-outcomes-and-other-2026-rulebook-additions-checked-2026-11-17).
