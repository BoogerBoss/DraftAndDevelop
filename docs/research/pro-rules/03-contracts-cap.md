# Pro rules check — Contracts and the salary cap

_Research date 2026-11-16. Compares the real pro CBA (2020 agreement, runs through the 2030 season) and
current league figures with our design: [03-building-the-roster.md](../../design/03-building-the-roster.md)
§D/E, Pass 2 (R11, R12), Pass 3 (B1–B10), and [02-people.md](../../design/02-people.md) P10.
All text is paraphrased. Figures are 2026 league-year values unless stated. Source keys are listed at
the end._

**Status key:** **Covered** · **Missing** · **Different on purpose** · **Later** · **WRONG** = our number /
formula disagrees with the pro rule.

| Rule / topic | How the pro rule works (1–2 lines, with current figures where relevant) | Our design | Status | Notes / suggestion | Source |
|---|---|---|---|---|---|
| **Cap: size, growth, floor, rollover** | | | | | |
| Cap amount | 2025 cap $279.2M; 2026 cap $301.2M (first time over $300M, +$22M). | B1: $300M in **2027** | **WRONG** (if pro-aligned) | Our 2027 start is below the real 2026 cap. Pro-aligned 2027 ≈ $315–330M. Either set ~$320M or say the league is deliberately smaller. | S1 |
| Cap formula / growth | Cap derives from a players' share (~48–48.8 %) of all league revenue, less benefits; recent growth 2024 +13.6 %, 2025 +9.3 %, 2026 +7.9 %. | B1: grows ~5–8 %/yr with revenue | Covered (simplified) | Fine as abstraction; allow occasional bigger jumps (media deals) and a rare flat year. | S1 |
| Cap floor (club cash minimum) | Each club must spend in **cash** at least **90 %** of the cap summed over **fixed** periods (2021–23, 2024–26, 2027–30); shortfall paid to that club's players by Sept 15. | B1: floor 89 % over a rolling 4 years | **WRONG** | 89 %/4 years is the old 2011 CBA. Use 90 %, measured in **cash** (not cap), in fixed blocks; penalty = pay the shortfall to players. | S2 |
| League-wide cash minimum | League as a whole must spend 95 % of combined caps in cash per period. | — | Missing | Low value in a game; could be a background check only. | S3 |
| Rollover (carryover) | Unused cap room may be carried into the next year with no limit, if the club notifies the league. | B1: full rollover | Covered | Make the carry amount a choice (default all). | S4 |
| Cap compliance timing / Top 51 | Clubs must be under the cap at all times from the start of the league year (March). From then until the regular season, only the **top 51 cap charges** (plus dead money) count; afterwards all contracts (53, IR, PS) count. | D22: may be **over** the cap during an offseason window, compliant by a set date | **Different** (no Top 51) | Our "grace window" is not pro. Recommend: compliance at league-year start + Top 51 rule (pro), keep grace window only as a rules option. | S4, S13 |
| **Contract structure** | | | | | |
| Contract length | No maximum length in the CBA. | B3: no maximum | Covered | — | S4 |
| Signing bonus proration | Prorated evenly over the contract, **max 5 years**; extension bonuses prorate over remaining + new years (still max 5). | B3: max 5 years | Covered | Note the extension rule explicitly. | S4 |
| Void years | Dummy years that auto-void; used to spread proration; on voiding, remaining proration accelerates. Not a CBA term but standard practice. | Not mentioned | Missing | Add as a contract option (full model), with acceleration when void triggers. | S4, S12 |
| Option bonuses | Bonus paid when the club exercises an option; counts like a signing bonus (prorated from exercise). | — | Missing | Add to full model. | S4 |
| Roster bonuses | Count in the year earned (not prorated); preseason / offseason roster bonuses treated as likely; signed late in season → treated as signing bonus. | B8 lists lump & per-game roster bonuses under incentives | Covered (categorised oddly) | Keep, but model roster bonuses as contract pay with incentive-style cap rules, not as incentives. | S4 |
| Workout / reporting / weight bonuses | Non-guaranteed ones are automatically counted as likely; guaranteed ones count as signing bonus. | B8: workout, weight bonuses | Covered | — | S4 |
| Guarantees (skill / injury / cap) | Guarantees are typed: skill, injury, cap; can be full, partial, or vest on future dates (rolling); offsets reduce owed money if he signs elsewhere. | D22: "guarantees" (no types) | Partly covered | Add the three types + vesting dates + offset flag; they drive cut decisions and dead money. | S11 |
| Salary escalators / de-escalators | Allowed, as incentives or fixed raises. | B8 | Covered | — | S4 |
| **Dead money, releases, trades** | | | | | |
| Pre-June 1 release | All remaining proration (and guaranteed salary) hits this year's cap. | D22 | Covered | — | S12 |
| Post-June 1 release / designation | After June 1: this year's proration stays, rest moves to next year. Clubs may **designate up to 2** pre-June releases as post-June 1; the cap relief only arrives on June 2. | D22: pre / post June 1 cuts | Partly covered | Add the **2-per-year designation** and the "savings land June 2" delay. | S12 |
| Trade cap effects | Trading club takes all remaining proration (split over 2 years if after June 1, no designation needed); acquiring club takes base salary and unearned bonuses only. | Trades F35 mention contract value only | **Missing** | Must exist for AI GMs to value trades correctly. | S12 |
| Restructures | Convert base salary to signing bonus, prorated over remaining years (max 5, void years often added). | D22 | Covered | — | S4 |
| Extensions | New bonus prorates over remaining + new years; current-year raises from a renegotiation only count if filed by the Monday of week 10. | D22 | Covered | Add the week-10 deadline for in-season changes. | S4 |
| Late-CBA proration limit ("Deion rule") | In the CBA's last years, proration into years after expiry is limited. | — | Later | Only matters if leagues model CBA expiry. | S4 |
| **Rookies** | | | | | |
| Rookie wage scale / pool | Each pick's value is slotted inside a total rookie pool that rises with the cap; 2026 #1 overall ≈ $57.3M / 4 yrs ($38.1M bonus), last 1st-rounder ≈ $16.8M. | B4: ~$48M for #1 … ~$4.3M last pick | **WRONG (stale)** | $48M is the 2025 #1 figure. Scale the slot table with the cap; 2027 #1 ≈ $60M+. | S11 |
| Rookie length | Draft picks: 4 years (+ option for round 1). Undrafted rookies: 3-year deals. | R11: 4 years | Partly covered | Undrafted rookies = 3 years. | S11 |
| 25 % rule | Rookie yearly raises capped at 25 % of year-1 cap number. | — | Missing | Needed for rookie contract generation. | S11 |
| 5th-year option | Round 1 only; exercise by early May after year 3; fully guaranteed when exercised. Tiers: base = avg of 3rd–25th salaries at position; playing time (75 % snaps in 2 of 3 yrs, or 75 % average, or 50 % in each year) = 3rd–20th; one original-ballot Pro Bowl = transition tag; 2+ = franchise tag. | B4: same tiers | Covered | Specify the snap thresholds and "original ballot" (alternates don't count). | S14 |
| Proven performance escalator | Rounds **2–7**, 4th-year salary rises: Level 1 (round 2: 60 % snaps, rounds 3–7: 35 %, in 2 of 3 yrs or avg) → original-round RFA tender; Level 2 (55 % every year) → that + $250K; Level 3 (a Pro Bowl) → 2nd-round RFA tender. | B8: rounds 3–7 who play a lot | **WRONG (incomplete)** | Include round 2 (60 %) and the three levels. | S5 |
| Rookie renegotiation | Drafted rookie deals can't be renegotiated until after the 3rd regular season. | P10 | Covered | — | S11 |
| **Minimums and veteran benefit** | | | | | |
| Minimum salary by credited seasons | Fixed CBA schedule, +$45K/yr. 2026: 0 $885K · 1 $1.005M · 2 $1.075M · 3 $1.145M · 4–6 $1.215M · 7+ $1.3M. **2027:** $930K · $1.05M · $1.12M · $1.19M · $1.26M · $1.345M. | B2: $0.84M … $1.26M (2025 figures), "rises with the cap" | **WRONG** | Our table is the 2025 one but labelled 2027. Use 2027 schedule; growth is a fixed step, not tied to the cap (keep "with cap" only as an option). | S8, S7 |
| Credited vs accrued seasons | Credited (3+ games on pay status) sets minimum pay; accrued (6+ games, and reporting to camp on time) sets FA status. | Service mentioned | Partly covered | Track both counters. | S7 |
| Veteran salary benefit | Players with 4+ credited seasons on a 1-year minimum deal (≤ $187,500 extra in 2026–27) count only as a 2-year player on the cap ($1.075M in 2026). | — | **Missing** | Important for realistic veteran depth signings and AI behaviour. | S9 |
| **Tags** | | | | | |
| Tag limit | One franchise **or** transition tag per club per year. | B5 | Covered | — | S10 |
| Non-exclusive franchise | Greater of: 5-year average of top-5 cap numbers at position as % of cap × this year's cap, or 120 % of prior salary. Other clubs may sign him; old club can match or take **two 1st-round picks**. 2026 QB $43.9M. | B5 formula | Covered | Add the **two-firsts compensation**. | S10 |
| Exclusive franchise | Greater of avg top-5 current salaries at the position (set after the RFA period) or the non-exclusive amount; no other club may negotiate. | B5 | Covered | Add the floor "≥ non-exclusive amount". | S10 |
| Transition tag | Same as non-exclusive but top 10; right of first refusal only, no compensation. 2026 QB $37.8M. | B5 | Covered | — | S10 |
| Consecutive tags | 2nd tag 120 % of prior salary; 3rd = greater of 144 % or the QB tag. | B5 | Covered | — | S15 |
| Tag deadlines | Tag window ~2 weeks in Feb–Mar; tagged player must sign a long-term deal by mid-July or play the year on the tag (no extension until season ends). Unsigned tagged player isn't under contract (can't be fined). | — | Missing | Add the July deadline; drives holdout behaviour. | S10, S15 |
| **RFA / ERFA** | | | | | |
| RFA eligibility | 3 accrued seasons, contract expired. | E30 | Covered | — | S7 |
| RFA tender amounts | 2026: 1st-round $8.107M · 2nd $5.811M · original round $3.674M, each **or 110 % of prior base if higher**; compensation = that round's pick. Separate ROFR-only tender $3.547M (no pick). | B6: ~$7.5M / $5.3M / $3.3M (2025 values); undrafted ROFR "at original-round amount" | **WRONG (stale) + detail** | Update to cap-scaled values; add the 110 % floor; ROFR-only is its own (lower) amount. Add upgraded-tender compensation rule. | S7 |
| ERFA | < 3 accrued seasons: club offers 1-year minimum and the player can't negotiate elsewhere. | — | **Missing** | Cheap and easy; needed for 2-year players. | S7 |
| **Incentives** | | | | | |
| LTBE / NLTBE test | Likely if achieved last season (player or team stat); counts now. Unearned likely → credit next year; earned unlikely → charge next year. | B8 | Covered | — | S4 |
| Special LTBE rules | Ranking incentives: likely/unlikely by league position bands; per-game/per-play pro rata on last season; non-guaranteed workout/reporting/weight bonuses always likely; **rookie year-1 incentives deemed likely**; in final contract year earned NLTBE counts immediately. | B8 (partial) | Partly covered | Add rookie rule and the "too many team categories" rule (beyond 8 → extras deemed likely). | S4 |
| Incentive restrictions | Only listed team / individual / honour categories; must relate to his primary position; no incentives on another player's stats; offensive player can't have defensive team incentives unless 15 %+ of those snaps; special-teams playtime only if 50 %+ last year. | B8: team incentives only paired with playing time | **Different** | The pro rule restricts by category list and position, not by mandatory pairing. Pairing is a fine simplification; add the category list and position link. | S4 |
| **Holdouts and renegotiation** | | | | | |
| Camp / minicamp fines | 2026: veteran $60K/day of camp (mandatory, can't be waived); rookie-contract $45K/day; minicamp $17,986 / $35,973 / $53,952 (≈ $108K). Unrestricted FAs also lose a week's salary per preseason game. | B10, R13: pro-style as data | Covered (Later) | Use these values; add loss of accrued season if he misses mandatory camp reporting. | S6, S7 |
| Bonus forfeiture | Clubs may recoup part of the signing bonus proration for holdouts (CBA forfeiture article). | B10 | Covered (Later) | Data. | S6 |
| Cooling-off after signing | No general pro "cooling-off" rule; pro limits are the rookie 3-season rule, tag July deadline and week-10 filing deadline. | P10: cooling-off period after any signing | **Different on purpose** | OK as design; label it as non-pro. | S4, S11 |

## Top gaps and errors
1. **Cap floor is wrong** — use 90 % in **cash**, fixed periods (2027–30 is one 4-year block), shortfall paid to players (not 89 % rolling).
2. **Minimum salaries are 2025 numbers labelled 2027** — use the CBA's fixed schedule ($930K … $1.345M for 2027), stepping +$45K/yr, not "with the cap".
3. **Starting cap $300M (2027) is below the real 2026 cap ($301.2M)** — start ~$320M if pro-aligned.
4. **Rookie scale is stale** — 2026 #1 overall ≈ $57.3M; make the slot table a share of the cap.
5. **PPE is incomplete** — rounds 2–7, three levels (60 %/35 % snaps, 55 % every year, Pro Bowl).
6. **RFA tenders stale and missing the 110 % floor**; ROFR-only tender is a separate lower amount.
7. **Offseason "over the cap" window is not pro** — add compliance at league-year start + Top 51 rule as the pro default.
8. **Trade cap rules missing** — proration accelerates to the trading club (split if after June 1).
9. **Veteran salary benefit missing** — 4+ seasons on a 1-year minimum count as a 2-year player.
10. **ERFA missing**; also add undrafted rookies' 3-year deals and the 25 % raise rule.
11. **Post-June 1 designation limit (2/yr, relief on June 2), void years, option bonuses and guarantee types** need adding to the full cap model.
12. **Tag details** — two-firsts compensation for non-exclusive, the mid-July long-term deadline, and incentive category / position restrictions.

## Sources
- S1 Over The Cap, "NFL salary cap set at $301.2 million" — https://mail.overthecap.com/nfl-salary-cap-set-at-301-2-million
- S2 CBA Art. 12 §9 (minimum team cash spending), via Over The Cap — https://overthecap.com/collective-bargaining-agreement/article/12/section/9
- S3 CBA Art. 12 §8 (league-wide cash spending) — https://overthecap.com/collective-bargaining-agreement/article/12/section/8
- S4 CBA Art. 13 §6 (cap accounting: incentives, bonuses, proration, renegotiation) — https://overthecap.com/collective-bargaining-agreement/article/13/section/6
- S5 CBA Art. 7 §4 (proven performance escalator) — https://overthecap.com/collective-bargaining-agreement/article/7/section/4
- S6 CBA Art. 42 §1 (fines, Exhibit A amounts) — https://overthecap.com/collective-bargaining-agreement/article/42/section/1
- S7 NFL Football Operations, "Types of free agents" — https://operations.nfl.com/inside-football-ops/nfl-operations/nfl-free-agency/types-of-free-agents
- S8 Over The Cap, minimum salaries — https://overthecap.com/minimum-salaries
- S9 Football Nation USA, "How the NFL veteran salary benefit works" — https://www.footballnationusa.com/post/how-the-nfl-veteran-salary-benefit-works
- S10 NBC Sports / PFT, "NFL announces franchise tag, transition tag values for 2026" — https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/nfl-announces-franchise-tag-transition-tag-values-for-2026
- S11 CBS Sports, "Agent's Take: Previewing the NFL's 2026 rookie contracts" — https://www.cbssports.com/nfl/news/2026-nfl-draft-agents-take-rookie-contracts/
- S12 Over The Cap, "Explaining the post June 1 designation" — https://overthecap.com/explaining-the-post-june-1-designation ; Pro Football Rumors post-June 1 explainers — https://www.profootballrumors.com/2022/02/the-nfls-post-june-1-cuts-explained-5
- S13 Salary cap FAQ (Top 51 rule) — https://bobstidbits.substack.com/p/nfl-salary-cap-faq
- S14 Sports Illustrated, "NFL fifth-year option explained" — https://www.si.com/nfl/nfl-fifth-year-option-explained
- S15 Over The Cap, "Franchise, transition and RFA tenders" — https://overthecap.com/franchise-transition-and-rfa-tenders

_Not independently verified from primary text this pass: exact consecutive-tag wording (S15 / prior knowledge), Top 51 treatment of dead money, signing-bonus forfeiture percentages. Spot-check at build time._
