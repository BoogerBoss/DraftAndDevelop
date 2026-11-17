# Real NFL free-agent and contract prices by position (2021–2026), compared with our market

Researched 2026-11-17 to check `data/contracts/market.json` and the 10-season soak. All figures are **APY as % of that league year's salary cap**, unless a dollar figure is given.

**Where the numbers come from (read this first)**
- **[OTC]** Over The Cap positional pages: contracts in force, Nov 2026.
- **[OTC-H]** Over The Cap contract-history pages ("APY as % of cap at signing"). Every contract signed that year: extensions, tags and free agency (FA).
- **[SPT]** The Spotrac FA tracker (`spotrac.com/nfl/free-agents/_/year/YYYY`). It lists the players who reached free agency, with old and new team, age and years. For 2021–2025 the money columns are behind Spotrac Premium. The rank order (sorted by APY), ages, years and teams are still visible, so I used those. 2026 is complete. "Re-sign" means the old team and the new team are the same.
- **[calc]** My own calculation from the sources above.
- **[approx]** Free-agent APYs for 2024–25 that I put together from reported deals and the Spotrac rank order (OTC-H cross-checks where a deal appears there). Expect errors of about ±0.5 pt.
- The OTC free-agency tracker returned 403 (Wordfence) and the Spotrac back-years are paywalled, so a full per-signing FA dataset exists **only for 2026**.

## Salary cap by league year (verified)

| Year | 2021 | 2022 | 2023 | 2024 | 2025 | 2026 |
|---|---|---|---|---|---|---|
| Cap | $182.5M | $208.2M | $224.8M | $255.4M | $279.2M | **$301.2M** (NFL, announced 27 Feb 2026) |

## Summary

1. **Our market model's top shares are about right for the whole market. The soak's free-agent prices are not.** In the real league the best players at premium positions almost never reach free agency (2025 had only two franchise tags, the fewest since 1994, because teams extend early instead). Real top-5 FA APY is therefore well below top-5 contract APY at every premium position. The soak's FA top end looks like the extension market for QB, WR and CB, but like a depressed market for Edge.
2. **Real top-5 FA APY (avg 2024–26, % of cap) [calc/approx]:** Edge ~6.8, OL ~6.0, QB ~5.5, DL ~5.4, WR ~5.0, CB ~4.8, S ~4.1, LB ~3.7, RB ~2.8, TE ~2.4, FB ~1.0, P ~1.0, K ~0.8, LS ~0.5.
3. **The soak's biggest misses:**
   - QB 12.0 vs ~5.5 real (about 2x too high).
   - WR 7.5 vs ~5.0 (too high).
   - CB 7.1 vs ~4.8 (too high).
   - TE 3.8 vs ~2.4 (too high).
   - Edge 4.2 vs ~6.8 (too low). Edge is the single richest real FA market: 2026 Phillips 9.96%, Hendrickson 9.3%, Oweh 8.0%.
   - LS 0.3 and FB 0.5 sit below the real veteran-minimum floor (~0.4–0.45% of cap).
4. **The 2026 contract tops (all deals, % of $301.2M) [OTC/calc]:**

   | Position | Top contract | Top-5 mean |
   |---|---|---|
   | QB | 21.2 | 19.2 |
   | Edge | 16.6 | 14.8 |
   | WR | 14.0 | 12.5 |
   | DL | 12.6 | 11.3 |
   | CB | 11.2 | 10.6 |
   | LT | 10.0 | 9.0 |
   | G | 8.3 | 7.8 |
   | S | 8.4 | 7.3 |
   | RB | 7.5 | 7.1 |
   | LB | 7.0 | 6.4 |
   | TE | 6.3 | 5.9 |
   | K | 2.3 | 2.2 |
   | P | 1.4 | 1.3 |

   Against these, `topShare` is low for Edge (0.132 vs ~0.15–0.165), DL (0.10 vs ~0.11–0.125), WR (0.128 vs ~0.135–0.14), CB (0.098 vs ~0.105–0.11), S (0.070 vs ~0.075–0.08), and RB after the 2026 Gibbs/Robinson/Taylor reset (0.060 vs ~0.07). QB, TE, LB and P are about right.
5. **The FA market is mostly cheap one-year deals.** In 2026, 78% of FA signings were one-year deals, 29% were at or near the minimum (≤ $1.3M, about 0.43% of cap) and 61% were ≤ $2M. Per-position medians are 0.43–0.66% of cap. Only ~10% of signings were above 3% of cap [SPT/calc].
6. **Top FA deal shape:**
   - **Length.** The top-10 FA deals per position average 1.4 years (QB) to 2.9 years (OL, Edge). Almost nothing goes beyond 4 years, and the five-year FA deal is essentially extinct.
   - **Guarantees.** About 55–70% of the total is guaranteed. At signing, the guarantee is ≈ 2 years of APY for the top deals: Phillips $60M on $30M APY, Linderbaum $60M on $27M, Oweh $50.6M on $24M, Willis $45M on $22.5M. That matches `fullyGuaranteedYears.star = 2`.
7. **Age.** The median age of the top-10 FA signings is about 28 at most positions, about 27.8 at RB and S, and 30–31 at QB, DL and the specialists. Above 3% of cap, prices fall steeply after 27–28. RBs over 28 essentially never get >2.1% of cap in FA (2026: 10 RBs aged 28–30 topped out at 2.03%; only one RB over 30 signed, at 0.43%). Older stars still get paid when elite: Hendrickson at 31.9 got 9.3%, Franklin-Myers at 30.1 got 7.0%, Evans at 33.2 got 4.7%.

---

## 1. Contracts signed each year: top / top-5 / top-10 APY as % of cap (all deals, incl. extensions and tags) [OTC-H, calc]

Format: `top / top-5 mean / top-10 mean`. OL is split into LT (the OTC left-tackle page) and G. The center and right-tackle pages were not pulled; Linderbaum's 2026 C deal is 8.96%. The extraction read the first ~100k characters of each OTC-H page (sorted by % of cap), so a stray qualifying deal may be missing. Treat ±0.3 pt as noise.

| Pos | 2021 | 2022 | 2023 | 2024 | 2025 | 2026 | 6-yr avg top | avg top-5 | avg top-10 |
|---|---|---|---|---|---|---|---|---|---|
| QB | 23.6/14.6/9.9 | 24.1/22.2/16.6 | 24.5/22.3/18.1 | 23.5/21.6/15.2 | 19.7/15.7/10.4 | 21.2/17.0/11.5 | 22.8 | 18.9 | 13.6 |
| RB | 6.7/4.5/3.3 | 3.4/3.0/2.1 | 6.2/5.1/4.1 | 7.4/5.1/4.3 | 7.4/4.9/3.5 | 7.5/6.5/5.4 | 6.4 | 4.8 | 3.8 |
| WR | 9.9/9.3/7.9 | 14.4/12.8/11.8 | 6.7/5.3/4.6* | 13.7/12.6/11.4 | 14.4/11.7/10.2 | 14.0/11.5/9.8 | 12.2 | 10.5 | 9.3 |
| TE | 7.8/6.9/5.4 | 8.2/6.3/5.4 | 7.3/5.6/4.3 | 6.7/4.8/3.7 | 6.8/5.4/4.4 | 6.2/5.3/4.6 | 7.2 | 5.7 | 4.6 |
| LT | 12.6/9.5/7.3 | 8.9/8.3/6.6 | 11.1/7.2/4.7 | 10.8/9.1/6.9 | 10.2/8.5/7.3 | 10.0/7.0/4.2 | 10.6 | 8.3 | 6.2 |
| G | 9.9/8.8/6.5 | 9.6/7.3/5.3 | 9.1/6.6/4.7 | 8.2/7.4/5.9 | 8.6/7.7/6.2 | 8.3/6.6/5.5 | 9.0 | 7.4 | 5.7 |
| DL (IDL) | 11.5/8.9/6.8 | 7.9/6.2/5.2 | 10.7/10.2/8.9 | 12.4/10.3/9.4 | 9.3/7.9/6.6 | 12.6/11.2/9.3 | 10.7 | 9.1 | 7.7 |
| Edge | 15.3/10.1/8.8 | 11.3/9.6/8.4 | 15.1/10.7/8.5 | 11.1/10.1/8.8 | 16.7/14.9/12.3 | 16.6/11.8/9.8 | 14.3 | 11.2 | 9.4 |
| LB | 10.8/8.1/5.7 | 7.2/5.3/4.2 | 8.9/6.3/4.7 | 5.4/4.5/3.9 | 7.5/5.7/4.6 | 6.7/5.5/4.6 | 7.8 | 5.9 | 4.6 |
| CB | 10.6/7.0/5.6 | 10.1/8.4/6.6 | 8.6/6.1/4.8 | 9.4/8.5/8.0 | 10.8/9.0/7.6 | 11.2/9.8/7.3 | 10.1 | 8.1 | 6.6 |
| S | 9.6/7.8/6.0 | 9.1/7.4/6.1 | 7.1/5.5/4.3 | 8.2/6.8/5.4 | 9.0/6.8/5.8 | 8.4/5.4/4.7 | 8.6 | 6.6 | 5.4 |
| K | 2.5/2.2/– | 2.9/2.0/– | 2.5/2.2/– | 2.5/2.3/– | 1.9/1.3/– | 2.3/2.1/– | 2.4 | 2.0 | – |
| P | 2.0/1.6/– | 1.7/1.4/– | 1.3/1.0/– | 1.2/1.0/– | 1.5/1.3/– | 1.4/1.2/– | 1.5 | 1.3 | – |

\*2023 was a gap year for WR extensions (the Jefferson, Lamb and St. Brown deals landed in 2024).

**The market in force, Nov 2026 (OTC position pages, % of $301.2M) [calc]:**

| Pos | #1 (player, APY) | Top-5 mean | Top-10 mean | `topShare` |
|---|---|---|---|---|
| QB | 21.2 (Mahomes $64M) | 19.2 | 18.5 | 0.180 |
| Edge | 16.6 (W. Anderson $50M) | 14.8 | 13.0 | 0.132 |
| WR | 14.0 (Smith-Njigba $42.15M) | 12.5 | 11.6 | 0.128 |
| DL | 12.6 (J. Carter $38M) | 11.3 | 10.2 | 0.100 |
| CB | 11.2 (C. Gonzalez $33.75M) | 10.6 | 9.4 | 0.098 |
| LT | 10.0 (Tunsil $30.1M) | 9.0 | 8.3 | 0.088 (all OL) |
| C | 9.0 (Linderbaum $27M) | – | – | ″ |
| G | 8.3 (Skoronski $25M) | 7.8 | 7.2 | ″ |
| S | 8.4 (D. James $25.2M) | 7.3 | 6.3 | 0.070 |
| RB | 7.5 (Gibbs $22.5M) | 7.1 | 6.0 | 0.060 |
| LB | 7.0 (Warner $21M) | 6.4 | 5.7 | 0.066 |
| TE | 6.3 (Kittle $19.1M) | 5.9 | 5.1 | 0.062 |
| K | 2.3 (Boswell/Aubrey $7M) | 2.2 | 1.9 | 0.019 |
| P | 1.4 (Stout $4.1M) | 1.3 | 1.2 | 0.012 |

LS and FB tops were not pulled. The 2026 FA tops were Ricard (FB) at 1.27% and Cardona (LS) at 0.57%.

## 2. Unrestricted free-agent signings by offseason [SPT, calc]

### 2026 (complete data, 549 signings with money, 415 to new teams)

New = signed with a different team. Re-sign % = share of that position's FA-pool signings who went back to the old team during the FA window. Extensions signed before the market opened are *not* in this pool.

| Pos | Signings | New team | Re-sign % | Top-1 new | Top-5 new | Top-10 new | Top-5 all (incl. re-sign) | Median (all) | Share of FA $ (all) | Share of FA $ (new) |
|---|---|---|---|---|---|---|---|---|---|---|
| QB | 29 | 23 | 21 | 7.47 | 3.24 | 1.96 | 4.60 | 0.60 | 6.1% | 4.8% |
| RB | 36 | 28 | 22 | 4.76 | 3.02 | 2.04 | 3.15 | 0.43 | 5.2% | 5.3% |
| FB | 6 | 4 | 33 | 1.27 | 1.05 | – | 0.94 | 0.85 | 0.8% | 0.8% |
| WR | 55 | 45 | 18 | 5.81 | 4.54 | 3.25 | 6.25 | 0.49 | 11.0% | 9.9% |
| TE | 40 | 28 | 30 | 4.43 | 2.89 | 2.00 | 3.48 | 0.61 | 6.5% | 5.4% |
| OL | 80 | 57 | 29 | 8.96 | 5.63 | 4.44 | 5.69 | 0.53 | 15.2% | 15.2% |
| DL | 49 | 37 | 24 | 6.97 | 4.35 | 3.32 | 4.35 | 0.66 | 9.4% | 10.4% |
| Edge | 59 | 49 | 17 | 9.96 | 7.84 | 5.85 | 7.84 | 0.56 | 15.2% | 16.8% |
| LB | 53 | 37 | 30 | 4.65 | 4.15 | 3.54 | 4.15 | 0.47 | 9.7% | 9.9% |
| CB | 65 | 49 | 25 | 6.42 | 5.02 | 3.50 | 5.02 | 0.47 | 10.8% | 10.7% |
| S | 51 | 41 | 20 | 4.45 | 3.59 | 2.72 | 3.59 | 0.49 | 7.7% | 8.6% |
| K | 7 | 5 | 29 | 1.49 | 0.68 | – | 0.72 | 0.49 | 0.7% | 0.7% |
| P | 12 | 8 | 33 | 1.36 | 0.97 | – | 1.10 | 0.64 | 1.4% | 1.2% |
| LS | 7 | 4 | 43 | 0.57 | 0.48 | – | 0.54 | 0.49 | 0.6% | 0.4% |

Total 2026 FA APY: $1.97B. The top 2026 new-team deals were:
- Phillips (Edge) 9.96
- Hendrickson (Edge, 31.9) 9.30
- Linderbaum (C) 8.96
- Oweh (Edge) 7.97
- Willis (QB) 7.47
- Franklin-Myers (DL, 30.1) 6.97
- Mafe (Edge) 6.64
- A. Taylor (CB) 6.42
- W. Robinson (WR) 5.81
- Doubs (WR) 5.64

The biggest in-window re-sign was Pierce (WR, IND) at 9.46.

### 2021–2025 (Spotrac lists: counts, re-sign share, age, years. Money columns paywalled)

| Year | FA signings listed | To new team | 1-year deals | Median age |
|---|---|---|---|---|
| 2021 | 707 | 75% | 86% | 28.3 |
| 2022 | 501 | 74% | 77% | 28.4 |
| 2023 | 598 | 66% | 76% | 28.3 |
| 2024 | 532 | 72% | 75% | 28.7 |
| 2025 | 555 | 72% | 78% | 29.1 |
| 2026 | 550 | 76% | 78% | 28.9 |

Pooled 2021–26 per position: signings per year, re-sign share and the age and years of each year's top-10 deals.

| Pos | Signings/yr | Re-sign % | Top-10 median age | Top-10 mean years | Top-10 aged 30+ |
|---|---|---|---|---|---|
| QB | 29 | 21 | 31.0 | 1.5 | 60% |
| RB | 40 | 33 | 27.8 | 1.9 | 13% |
| FB | 5.5 | 45 | 29.2 | 1.3 | 36% |
| WR | 64 | 24 | 28.1 | 2.2 | 32% |
| TE | 34 | 23 | 28.3 | 1.9 | 30% |
| OL | 87 | 28 | 28.9 | 3.0 | 33% |
| DL | 58 | 30 | 30.3 | 2.3 | 53% |
| Edge | 60 | 25 | 28.5 | 2.5 | 30% |
| LB | 54 | 27 | 28.3 | 2.2 | 27% |
| CB | 70 | 28 | 28.2 | 2.5 | 22% |
| S | 46 | 29 | 27.8 | 2.3 | 25% |
| K | 9.5 | 25 | 30.3 | 1.3 | 55% |
| P | 9.3 | 25 | 30.2 | 1.8 | 57% |
| LS | 7.5 | 49 | 33.5 | 1.4 | 84% |

(2021–22 position labels were coarser. DE/OLB were mapped to Edge, which leaves a little noise in DL/Edge.)

### Top-5 FA APY (new-team signings) by year, % of cap [approx for 2024–25; calc for 2026]

| Pos | 2024 | 2025 | 2026 | ~avg |
|---|---|---|---|---|
| QB | 6.4 (Cousins 17.6) | 6.6 (Darnold 12.0) | 3.2 (4.6 incl. Rodgers re-sign) | ~5.5 |
| RB | 3.7 (Barkley 4.9, Jacobs 4.7) | ~1.8 | 3.0 | ~2.8 |
| WR | ~4.7 | 5.9 (Adams 7.9, Diggs 7.6) | 4.5 (6.3 incl. Pierce) | ~5.0 |
| TE | ~2.0 | ~2.4 (Engram 4.1) | 2.9 | ~2.4 |
| OL | 6.1 (Hunt 7.8) | 6.2 (D. Moore 7.3) | 5.6 | ~6.0 |
| DL | ~5.5 (Wilkins 10.8) | 6.3 (M. Williams 9.3) | 4.35 | ~5.4 |
| Edge | ~7.1 (Hunter 9.8) | ~5.5 (Sweat 6.8) | 7.8 | ~6.8 |
| LB | ~4.0 (Queen 5.4) | ~2.8 | 4.15 | ~3.7 |
| CB | ~3.5 | ~6.0 (C. Davis 7.2) | 5.0 | ~4.8 |
| S | ~3.7 (McKinney 6.6) | 5.1 (Moehrig 6.1) | 3.6 | ~4.1 |
| K / P / FB / LS | – | – | 0.7 / 1.0 / 1.05 / 0.5 | same |

Spending share by position in 2026 FA [calc]: Edge 15–17% and OL 15% lead. WR, CB, LB and DL get ~10% each, S 8%, QB 5–6%, TE 5–6% and RB 5%. Specialists and FB together get ~3%.

## 3. How often top-10 players reach free agency

**Current top-12 APY at each position (OTC, Nov 2026): how the deal was obtained** [my classification from known transactions, approximate]

| Pos | Top-12 deals signed as a genuine new-team FA | Notes |
|---|---|---|
| QB | 0 | All extensions or trade-and-extend. Mayfield and D. Jones re-signed. Cousins (2024) was the last top-tier QB to change teams in FA. |
| WR | 0 | All extensions or trade-and-extend (Metcalf, Brown). |
| CB | 0 | Extensions or trade-and-extend (McDuffie, Gardner, Ramsey). |
| Edge | ~2 | Phillips (2026 FA). Hunter and Greenard first moved in 2024 FA, then extended or traded. |
| DL | ~1 | Milton Williams (2025 FA). |
| LT / G | ~1 / ~2 | Dan Moore (2025). Hunt (2024), Banks (2025). |
| TE | ~2 | Likely (2026), Schultz. |
| S | ~4 | McKinney (2024), Moehrig, Holland, Bynum (2025). |
| LB | ~5 | Queen, Al-Shaair, Brooks (2024). Lloyd, Walker (2026). |
| RB | ~4–5 | Barkley, Jacobs, Henry (2024). Walker, Etienne (2026). |

**Franchise/transition tags per year:**

| Year | Tags |
|---|---|
| 2021 | ~9 |
| 2022 | ~8 |
| 2023 | 6 |
| 2024 | 8–9 (incl. Dugger's transition tag) |
| 2025 | 2 (Higgins, Trey Smith; fewest since 1994) |
| 2026 | 4 (Pickens WR, Pitts TE, Hall RB, D. Jones QB transition) |

2022–24 totalled 22. Tags are rare and falling. Teams prefer early extensions, and most tagged players are extended within the year.

**Takeaway:** at QB, WR and CB, a top-10 player effectively never reaches the open market (≈0–5% per year). At Edge, DL and OL it is rare (≈5–15%; usually a non-elite starter or an older star such as Hendrickson or Hunter). At RB, LB and S it is common (≈30–40% of the current top-12 came via FA), because teams will not pay a second contract at market rate.

## 4. Age and APY [SPT 2026, calc]

All non-specialist 2026 FA signings, by age bucket:

| Age | Signings | Mean % cap | Signings ≥3% cap | Top-10 mean % cap | Mean years |
|---|---|---|---|---|---|
| <26 | 11 | 2.05 | 3 | 2.2 | 1.8 |
| 26–27.9 | 169 | 1.45 | 23 | 7.3 | 1.4 |
| 28–29.9 | 163 | 0.95 | 11 | 4.3 | 1.3 |
| 30–31.9 | 103 | 1.13 | 10 | 4.8 | 1.3 |
| 32+ | 71 | 1.31 | 8 | 4.0 | 1.15 |

Best deal by position and age (2026, top-1 % cap):
- **RB:** 26–28 → 4.76 · 28–30 → 2.03 · 30+ → 0.43
- **WR:** 26–28 → 9.46 · 28–30 → 5.64 · 30–32 → 1.66 · 32+ → 4.69 (Evans)
- **CB:** 26–28 → 6.42 · 28–30 → 5.64 · 30–32 → 4.07 · 32+ → 0.66
- **S:** 26–28 → 4.45 · 28–30 → 3.65 · 30–32 → 0.76
- **TE:** 26–28 → 4.43 · 28–30 → 1.45 · 30–32 → 1.00 · 32+ → 3.98 (Kelce re-sign)
- **Edge/DL:** stays high past 30 for elite players (Hendrickson 9.3 at 31.9, Franklin-Myers 6.97 at 30.1, Hargrave 3.8 at 33.8).
- **QB:** no age decline (Rodgers 7.47 at 42.9, Cousins 3.75 at 38).

Pattern: value peaks at a first FA around 26–28. RB, S and TE lose about half by 28–30. WR and CB lose ~40% by 28–30 and most of the rest by 31. Edge, DL, QB and OL hold up into the early 30s if still good. This is selection: the mean is propped up by elite veterans while average veterans fall to the minimum.

## 5. Contract length and guarantees for FA deals [SPT 2026, calc]

| Pos (top-10 new-team) | Mean years | Total gtd % | At-signing gtd % of total value |
|---|---|---|---|
| QB | 1.4 | 69 | 69 |
| RB | 2.0 | 63 | 63 |
| WR | 2.2 | 72 | 68 |
| TE | 2.2 | 62 | 61 |
| OL | 2.9 | 66 | 57 |
| DL | 2.0 | 64 | 62 |
| Edge | 2.9 | 67 | 61 |
| LB | 2.7 | 66 | 65 |
| CB | 2.3 | 58 | 54 |
| S | 2.2 | 60 | 60 |
| K / P / LS | 1.2 / 2.0 / 1.25 | 14 / 52 / 46 | – |

- The top FA deals are 3–4 years (Phillips 4, Hendrickson 4, Oweh 4, Linderbaum 3, Willis 3). The five-year FA deal has essentially disappeared since 2021 (Dupree, Thuney). Lengths of 5+ years now come only from extensions of players under 27.
- The at-signing guarantee for the top FAs is ≈ 2.0–2.2 × APY: Phillips 60/30, Linderbaum 60/27, Oweh 50.6/24, Franklin-Myers 42/21, A. Taylor 42/19.3, Willis 45/22.5.
- Mid-tier deals (2–5% of cap) are usually 2–3 years with ~1–1.5 × APY guaranteed. One-year deals for veterans are mostly fully guaranteed or carry little guarantee at all.

## 6. Minimum and veteran-minimum share [SPT 2026, calc]

- **29%** of 2026 FA signings were at ≤ $1.3M APY, i.e. the minimum tier (2026 minimums run $0.885M–$1.3M by accrued seasons; the common $1.005M is the 1-year-vet minimum). 61% were ≤ $2M, 71% ≤ $3M and 82% ≤ $5M. Only 48 of 549 (9%) were above $10M (3.3% of cap).
- **78%** were one-year contracts.
- Minimum share by position: RB 53% · CB 38% · WR 35% · TE 33% · QB 31% · LB 32% · Edge 29% · LS 29% · DL 24% · OL 24% · P 17% · S 14% · K 0%.
- Minimum share by age: <27: 23% · 27–29: 32% · 30+: 28%.
- Per-position median APY is **0.43–0.66% of cap** (about $1.3M–$2.0M). The typical FA is a near-minimum depth signing.

---

## Comparison with our soak (top-5 FA APY, % of cap)

"Real FA" is the 2024–26 average of new-team top-5 (2026 exact, 2024–25 approx). "Real all-deals" is the 6-year average top-5 of all contracts signed that year (§1), included to show what the soak seems to be imitating.

| Pos | Sim (1 season) | Real FA top-5 | Real all-deals top-5 | Verdict |
|---|---|---|---|---|
| QB | 12.0 | ~5.5 (range 3.2–6.6) | 18.9 | **Too high, ~2x.** Elite QBs never reach FA. A real FA QB pool is bridge starters and veterans. |
| WR | 7.5 | ~5.0 | 10.5 | **Too high** (~1.5x). |
| CB | 7.1 | ~4.8 | 8.1 | **Too high** (~1.5x). |
| DL | 6.6 | ~5.4 | 9.1 | Slightly high. |
| OL | 5.9 | ~6.0 | LT 8.3 / G 7.4 | **OK.** |
| S | 4.2 | ~4.1 | 6.6 | **OK.** |
| Edge | 4.2 | ~6.8 | 11.2 | **Too low, ~0.6x.** Edge is the richest real FA market every year. |
| TE | 3.8 | ~2.4 | 5.7 | Too high (~1.6x). |
| LB | 3.6 | ~3.7 | 5.9 | **OK.** |
| RB | 1.8 | ~2.8 (1.8–3.7) | 4.8 | Slightly low (2025-like). OK-ish. |
| K | 0.7 | ~0.7–0.9 | 2.0 | OK. |
| P | 1.0 | ~1.0 | 1.3 | OK. |
| FB | 0.5 | ~1.0 | – | Low. Below the real vet-min floor relative to cap. |
| LS | 0.3 | ~0.5 | – | **Too low.** Under the real veteran minimum (≈0.33–0.43% of cap). |

The soak's ordering (QB > WR > CB > DL > OL > …, Edge mid-pack) looks like a market where the best players at the glamour positions hit FA at full value. The real ordering is Edge > OL ≈ QB ≈ DL > WR ≈ CB > S > LB > RB > TE.

## Recommendations for `market.json` (not applied)

1. **The biggest fix is not in `topShare`. It is who reaches FA.** Real top-5 FA prices are low at QB, WR and CB because those players are extended (or tagged) before they reach the market. If the sim lets 85+ QBs, WRs and CBs hit FA, prices will look like the soak however the curve is set. Add per-position early-extension and tag propensity (high for QB, WR, CB, Edge, LT; low for RB, LB, S, TE) in the AI GM logic. Expected real rates: a top-10 QB, WR or CB reaches FA at ≈0–5% a year, Edge, DL or OL ≈5–15%, RB, LB or S ≈30–40%. Re-check the soak's "share of FA $" against §2: Edge ~16%, OL ~15%, WR, CB, LB and DL ~10% each, QB ~5%, RB ~5%.
2. **Raise these `topShare` values** to match 2026 tops (top-5 in force ≈ the price of a 94-overall player):
   - Edge 0.132 → **~0.150**. Real #1 16.6%, top-5 14.8%. Also the main lever for the low Edge FA number.
   - DL 0.100 → **~0.115**. Real #1 12.6%, top-5 11.3%.
   - WR 0.128 → **~0.135**. Real #1 14.0%, top-5 12.5%. Only once item 1 is in, or WR FA will get worse.
   - CB 0.098 → **~0.105**. Same caveat.
   - S 0.070 → **~0.075**.
   - RB 0.060 → **~0.068**. 2026 reset: Gibbs 7.5, Robinson 7.4, Taylor 7.3.
   - K 0.019 → **~0.022**. FB 0.012 → ~0.015 if FB tops matter.
   - Keep QB 0.180 (real #1 21.2, top-5 19.2, top-10 18.5: 0.18 ≈ a top-10 QB, fine with overall ≤ 94). Keep TE 0.062, LB 0.066, P 0.012 and LS 0.006.
   - Consider splitting OL into **LT/RT ~0.095** and **G/C ~0.083**. The single 0.088 underprices LTs (#1 10.0%, top-5 9.0%) and slightly overprices guards in the middle tier.
3. **Add a minimum-salary floor in cap-share terms** (e.g. `minShare` ≈ 0.0029 for 0 accrued seasons up to ≈ 0.0043 for 7+). LS 0.3% and FB 0.5% top-5 means the sim pays specialists below the real veteran minimum. Make sure no contract can fall below it.
4. **`curve` 1.7 looks reasonable.** Real FA medians are 0.43–0.66% of cap with ~29% at the minimum and ~60% ≤ $2M, so a steep convex curve is right. If the 5-season sim table shows medians above ~0.8% of cap or fewer than ~25% of signings at the minimum, steepen it (~1.9–2.0). If FA top-10 means fall below about half of top-5 means, flatten it.
5. **Age:**
   - `runningBackFrom: 27` is supported, but the drop is steeper than 9%/yr. Real RB FA value roughly halves from 27 to 29 and is near the minimum by 30. Consider an RB-specific `perYear` of ~0.20.
   - S and TE show a similar early drop (from ~28). WR and CB decline from ~29.
   - QB, K, P and LS barely age-discount until 35+. Consider `from: 34` and a gentle slope for these.
   - Edge and DL keep value to ~32 if production holds, so the current `from: 30` at 9% is OK there.
6. **Contract shapes:**
   - `yearsByAge [25→5, 27→4, 29→3, 31→2, 99→1]` is right for extensions but long for FA. Real top FA deals are 3–4 years at 26–28 and 1–2 years after 30, and 78% of all FA deals are one year. Use FA-specific lengths: ≤27 → 4, 28–29 → 3, 30–31 → 2, 32+ → 1. Depth/minimum players → 1.
   - `fullyGuaranteedYears.star = 2` matches the real at-signing guarantee (≈2 × APY).
   - `starter = 1` matches mid-tier deals (≈1–1.5 × APY).
   - The real total-guaranteed share for top FA deals is 55–70% of total value. With a 3–4-year deal and 2 years fully guaranteed plus 1 year injury-guaranteed, `bonusShare.star 0.42` gives about that. OK.

## Sources

- NFL.com, *NFL announces 2026 salary cap set at $301.2 million per team*: https://www.nfl.com/news/nfl-salary-cap ; PFT: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/the-2026-salary-cap-will-be-301-2-million
- Over The Cap positional market pages (QB, RB, WR, TE, LT, G, IDL, Edge, LB, CB, S, K, P): https://overthecap.com/position/quarterback (and `/running-back`, `/wide-receiver`, `/tight-end`, `/left-tackle`, `/guard`, `/interior-defensive-line`, `/edge-rusher`, `/linebacker`, `/cornerback`, `/safety`, `/kicker`, `/punter`)
- Over The Cap contract history ("APY as % of cap at signing"): https://overthecap.com/contract-history/wide-receiver (and `/quarterback`, `/running-back`, `/tight-end`, `/left-tackle`, `/guard`, `/interior-defensive-line`, `/edge-rusher`, `/linebacker`, `/cornerback`, `/safety`, `/kicker`, `/punter`)
- Spotrac NFL free agents tracker by year: https://www.spotrac.com/nfl/free-agents/_/year/2026 (2021–2025 pages used for rank order, ages, teams and years only; money is paywalled)
- PFF, *2026 NFL Free Agency: 5 biggest contracts*: https://pff.com/news/nfl-2026-nfl-free-agency-biggest-contracts
- NFL.com, *Big Money Monday: Raiders, Titans lead $2.3 billion free agency kickoff*: https://www.nfl.com/news/big-money-monday-raiders-titans-lead-2-3-billion-free-agency-kickoff
- NFL.com 2026 free agency tracker: https://www.nfl.com/news/2026-nfl-free-agency-tracker-latest-signings-trades-contract-info-for-all-32-teams
- Franchise tag counts: National Football Post, *Only two players receive franchise tag, lowest since '94*: https://www.nationalfootballpost.com/nfl/only-two-players-receive-franchise-tag-lowest-since-94/ ; Sharp Football Analysis 2025/2026 tag trackers: https://sharpfootballanalysis.com/analysis/nfl-franchise-tag-tracker-free-agency/ ; CBS Sports, *Agent's Take: franchise and transition tags*: https://www.cbssports.com/nfl/news/franchise-transition-tags-nfl-free-agency-all-you-need-to-know/ ; NBC franchise tag tracker 2026: https://www.nbcsportsboston.com/nfl/nfl-franchise-tag-tracker-list-players-deadline/772364/
- Not accessible: the OTC free-agency tracker (403, Wordfence) and Spotrac 2021–25 contract values (Premium).
