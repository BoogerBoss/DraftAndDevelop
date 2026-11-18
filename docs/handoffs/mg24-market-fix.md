# MG24P: market fix (Rob, 2026-11-17)

After MG24M. Cap use is about 70 % at equilibrium (target 88–99 %), and top-5 free-agent prices run well above
real at several positions, because elite players around 30 still reach free agency and get paid there, while
teams under-pay their own stars on extensions. Real figures: `docs/research/fa-contract-prices.md`.

**Build: one milestone, "MG24P: market fix", before MG25.** Log each item as a design decision.

| Position | Our top-5 FA (% of cap, 2032–36) | Real top-5 FA (new team, 2024–26) |
|---|---|---|
| QB | 12.4 | about 5.5 |
| WR | 8.7 | about 5.0 |
| Edge | 9.0 | about 6.8 |
| DL / OL | 6.9 / 7.0 | about 5.4 / 6.0 |
| CB | 6.3 | about 4.8 |
| TE | 4.0 | about 2.4 |
| S, LB, RB, K, P, FB | close | — |
| LS | 0.37 | about 0.5 |

## Changes
1. **Top of market = real contracts in force** (`market.json` `topShare`, % of cap for the best player at the
   position): QB 0.21 · Edge 0.16 · WR 0.14 · DL 0.125 · CB 0.11 · tackles 0.10 · guards / centre 0.083 · S 0.084 ·
   RB 0.075 · LB 0.07 · TE 0.063 · K 0.023 · P 0.014 · LS / FB keep theirs. **Split OL** into tackle and interior
   for pricing. This mostly lands on **extensions and re-signings of a team's own stars**, which is where real cap
   money goes.
2. **Steeper age discounts, by position** (market value and free-agent asks): RB from 27 at about 20 % a year;
   WR / CB / S / TE / LB from 29–30; Edge / DL / OL from 31; QB, K, P, LS gentle and late (from 33–35). So 30+ stars
   cost less on the open market.
3. **Free-agent contract length by age:** ≤ 27 → up to 4 years; 28–29 → 3; 30–31 → 2; 32+ → 1. Top FA deals
   3–4 years with 55–70 % of the total guaranteed (matches the current guarantee shape).
4. **Minimum salary grows with the cap** (a share of the cap per credited-season step) instead of a fixed +$45K
   a year; this also lifts LS / FB to the real floor.
5. **Teams spend:** if a team is well under the cap after extensions and FA, the AI front-loads deals and banks
   space (real teams use the cash floor and roll-over); the cap floor rules stay as they are.

## Done when (20-season run, last 5 seasons)
- Mean cap use **88–99 %**; no team below the cap floor's cash requirement over its block.
- Top-5 free-agent APY within about **1.5× of real** at every position (table above).
- Top contracts in force by position within about ±20 % of the new top shares.
- The MG24T age and talent targets and the MG24M trade / holdout targets still hold; 0 violations.
