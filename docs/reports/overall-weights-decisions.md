# #92 weight decisions (for Rob, 2026-12-02; revised after the realistic run)

Two measurements of every weighted rating, in points a game for the man in that slot over a 20-point rise:
- **flat**: everyone at 75 (`docs/reports/overall-formula-review.md`);
- **realistic**: every slot at its position's level for speed, balance, strength, jumping reach and weight - a corner
  at 91 speed, a guard at 55 - with each rating moved 10 either side of that (`overall-formula-review-realistic.md`).

A change is recommended only where **both runs agree** and the effect is clear of the noise. Ranges are about two
standard errors either way.

## Recommended changes (7)

| # | Role | Rating | Now | Proposed | Flat | Realistic | Why |
|---|---|---|---|---|---|---|---|
| 1 | QB | coverage recognition (the card's "play recognition") | 3 | **5** | +1.56 (±0.70) | +2.52 (±0.85) | his single biggest rating in the realistic run: reading the coverage and seeing the help defender (since today's one-owner change) |
| 2 | Third-down back | speed | 3 | **4** | +1.41 (±0.78) | +1.92 (±1.06) | the back's biggest rating in both runs, even against defenders at their real speed |
| 3 | Slot WR | speed | 2 | **4** | +1.36 (±0.71) | +1.28 (±0.88) | separation on crossers and yards after the catch, against a 91-speed nickel |
| 4 | MIKE | anticipation | 2 | **4** | +1.28 (±0.68) | +1.13 (±0.93) | his reaction to what he sees: the read steps, the drop, breaking on the ball |
| 5 | Outside CB | anticipation | 2 | **3** | +0.71 (±0.45) | +0.53 (±0.60) | the read before the break; weaker in the realistic run, so one step |
| 6 | Flex TE | jumping reach | 2 | **3** | +0.33 (±0.08) | +0.32 (±0.09) | contested balls, his main job; small but steady |
| 7 | Gadget WR | ball security | 3 | **2** | +0.10 (±0.05) | +0.05 (±0.04) | worth little on his few touches |

## Dropped from my earlier list (the realistic run didn't confirm them)

| Role | Rating | Flat | Realistic | |
|---|---|---|---|---|
| LDE / RDE / OLB | acceleration | +1.28 | +0.16 (±1.05) | only big because every blocker was a 75; against 55-speed linemen it's noise |
| Box S / Big nickel S | speed | +0.71 | -0.12 (±0.62) | gone once everyone is at real speed |

## Keep the weight, fix the sim (the sim reads them less than real football says they matter)

| Role | Rating | Weight | Realistic | Why the sim is the problem |
|---|---|---|---|---|
| QB | short accuracy | 5 | +0.82 | short completions are a QB's living; deep accuracy (+2.4) dwarfs it in the sim |
| QB | medium accuracy | 5 | +0.46 | as above |
| QB | progressions | 5 | +1.56 | already big; "3" only because coverage recognition sets the scale |
| QB | throw under pressure | 4 | +0.16 | the pressured throw's accuracy costs too little |
| QB | pocket presence | 4 | +0.58 | clear, below his weight |
| HB, Goal-line back | balance | 4 | +0.22 | yards after contact barely use it |
| HB, Goal-line back | ball security | 4 / 5 | +0.40 | fumbles are rare but costly; the goal-line back measured on all carries |
| Boundary WR | ball tracking | 4 | +0.09 | the deep ball's tracking costs too little |
| Slot WR | catch in traffic | 4 | +0.29 | the hit coming over the middle costs too little |
| LG / RG | run block power | 5 | +0.33 | one lineman barely moves anything in the sim (the whole line, 3 slots: +2.4) |
| MIKE | tackling | 5 | +0.40 | a miss costs little: the next man is close |
| DT | anchor | 3 | +0.10 | the DT's ratings barely move anything; his tackling and shedding aren't sent to the sim |

Smaller suggestions I'd also leave alone (small, or a thin sample): Mike speed 3 (+0.92, ±0.71), corner tackling 1
(+0.32), single-high safety tackling 2 (+0.25), Will / Sam man coverage (+0.24), box safety zone coverage 3 (+0.36),
RDE anchor 2 (+0.14), inline TE catch in traffic 3 (+0.27).

## Position values per player (realistic run, QB = 1), beside #34

QB 1.00 · RB 0.63 · WR 0.45 · Edge 0.38 · TE 0.32 · CB 0.25 · LB 0.23 · DL 0.20 · S 0.14 · OL 0.09 each.
#34: RB 0.36, WR 0.22, Edge 0.44, TE 0.47, CB 0.16, LB 0.30, DL 0.22, S 0.20, OL 0.18. Backs and receivers still count
more in the sim than in #34 (and real football), linemen less - a sim matter, not a weight.

After any change: overall keeps its scale (an average starter about 75), and the management session re-checks pay by
position, the draft and cuts (proposal #92, point 5).
