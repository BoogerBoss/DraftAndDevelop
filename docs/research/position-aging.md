# Aging by position: tuning targets (2026-11-17)

Rob asked for every position's ages to be tuned against real data, not only the QB fix. Three research
passes found the data. Their notes, with sources, are in [aging/](aging/):
[offence-skill.md](aging/offence-skill.md) · [lines-defence.md](aging/lines-defence.md) ·
[league-specialists.md](aging/league-specialists.md).

**How much to trust this:** there is no clean public data on how individual abilities age. Most curves
come from production (Approximate Value, fantasy points, PFF grades), which mixes ability with playing
time. Every curve has **survivorship bias**: only good players are still playing at 33, so published
late-career numbers look better than reality. For example, the tackle study gives 68 % of peak at 34
counting survivors only, but 40 % when retired players count as zero. **Our decline should be steeper
than the published curves.** Confidence is noted per row.

## 1. Recommended ages: [peak, peak end] per area

Peak = natural growth stops in that area. Peak end = decline outweighs practice after this.
"Now" = the build's current values after MG18D (`data/players/positions.json`).

| Group | Physical | Technical | Mental | Target overall peak | First soak | Confidence |
|---|---|---|---|---|---|---|
| QB | **26/30** (now 27/32) | 31/36 | **34/39** (now 33/38) | **30–32** (prime 27–34) | 29.5 | Medium-high |
| RB | **23/27** (now 24/27) | 25/29 | 27/31 | 25–26 | 26 | High |
| FB | 25/29 | **28/32** (now 27/31) | 29/33 | 27–29 | — | Low (no data) |
| WR | 25/29 | 27/31 | **28/32** (now 29/33) | 26–27 | 28 (1 yr late) | Medium-high |
| TE | 25/29 | 28/32 | 30/34 | 27–29 | 28 | Medium |
| OL | 26/30 | 28/33 | **30/36** (now 30/35) | 27–29 | 29 | Medium |
| DL (interior) | **26/30** (now 25/29) | **28/32** (now 27/31) | **29/34** (now 29/33) | 27–29 | 27 | Low-medium |
| Edge | **25/28** (now 25/29) | **27/32** (now 27/31) | **28/33** (now 29/33) | 26–28 | 28 (1 yr late) | Low-medium |
| LB | **24/27** (now 24/28) | 26/30 | **28/33** (now 28/32) | 25–27 | 28 (2 yrs late) | Medium |
| CB | **24/27** (now 24/28) | 26/30 | 28/32 | 26–27 | 27 | Medium |
| S | **25/28** (now 25/29) | 27/31 | **29/34** (now 29/33) | 27–28 | 29 (1 yr late) | Low-medium |
| K | **26/34** | **28/38** | **30/40** | Long flat prime, 27–36 | (ST 27/33 · 29/36 · 31/38) | Medium |
| P | **26/33** | **28/37** | **30/39** | Long flat prime | as above | Low |
| LS | **26/33** | **28/38** | **30/40** | Oldest group (mean age ~31) | as above | Low-medium |

**Bold** = a change from now. Specialists are one group (`ST`) today; K, P and LS need their own ages
(a per-role override is enough).

## 1b. Cliff age (Rob's idea, 2026-11-17)

A third age per player: **peak → peak end → cliff**. After the peak end decline is steady; from the
cliff it is steep. This matches the data (QBs that collapse after 36, RBs falling off at 29–30, DL rarely
beating their average after 32) and is the strongest fix for an old league that drifts up, because
veterans stop hanging on at near-peak ratings.

| Phase | Overall change per year (target) |
|---|---|
| Before peak | growth (as now) |
| Peak → peak end | roughly flat (practice and playing time hold it) |
| Peak end → cliff | **−2 to −3** |
| From the cliff | **−5 to −7** (physical ratings hit hardest) |

Suggested cliff ages (group default; each player varies ±1–2, development archetypes shift it, a serious
injury can bring it forward):

| QB | RB | FB | WR | TE | OL | DL | Edge | LB | CB | S | K | P | LS |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 36–38 (random start, see §2.2) | 29–30 | 31–32 | 32–33 | 33–34 | 33–34 | 31–32 | 31–32 | 30–31 | 30–31 | 32–33 | 40–42 | 38–40 | 38–40 |

The cliff is hidden like the other ages; the fog shows only the trend ("Declining", then "Falling
fast"). The per-year amounts are data and tuned by the soak targets in §3.

## 2. Changes beyond the age numbers

These matter as much as the ages, and some are better levers:
1. **QB: lower the weight of physical ratings in the QB overall** (20 % or less). That moves the overall
   peak later more cleanly than pushing the ages out, because QBs lose their legs at 26–27 but keep
   improving as passers. Arm strength starts to go around 35.
2. **QB late-career split:** of QBs with a strong season at 36+, about 4 in 10 declined gently and 6 in 10
   collapsed or retired. Add a **random early-decline chance from about 36**, rather than one smooth curve.
3. **Steep decline after peak end for RBs** (about 8–12 % of peak a year from 29; only about a quarter
   of real 100-carry backs are still playing at 30). **Gentle tails for specialists** (physical −1 to −2 a
   year), so a few kickers play into their 40s.
4. **LB overall:** if LBs still peak late after the age change, lower the weight of mental ratings in it.
5. **Rookie TEs start further below their potential** than WRs (real rookie TEs produce about a third of
   their career level).
6. **CB → S move:** real corners often move to safety at 30–33 and gain 3–5 seasons. Let the staff (and
   AI teams) suggest it once a CB's physical ratings fall below his technical and mental ratings.
7. **Serious injuries permanently cost physical ratings** (already in the design). This gives the real
   "stable, then sudden drop" shape and spreads peak ages out.
8. **Retirement must not be driven by age alone** (a common complaint about another franchise mode: stars
   rated 90+ retiring at 32 because of an age cap). Ours already mixes age, rating, contract and
   personality; keep it that way.

## 3. Sanity targets for the long test runs (MG23, MG33)

On 53-man rosters. The first 10-season run gave a mean age of **28.2**, about 1.7 years too old.

| Measure | Target | Fail if |
|---|---|---|
| League mean age | 26.2–26.9 (real: 26.4 in Week 1 2026) | > 27.3 |
| Starters' mean age | 26.8–27.6 | |
| Share aged 30+ | 14–19 % | > 24 % |
| Share 33+ | 3–6 % | |
| Share 35+ | 1–2.5 % | |
| Oldest active | 40–43 | |
| Players 40+ | 1–4 | |
| Youngest / oldest group | RB mean 25–25.8 / LS 30–31.5 | |
| Median overall peak age | 26–28 (per group as in §1) | |
| Median retirement age (everyone who played) | 27–29 | > 30.5 |
| Median career (1+ game played) | 3–5 seasons | > 6 |
| Mean career | 4.5–6 seasons; 6.5–8 for players who lasted 3+ | |
| Rookies and first-year players per team | about 9 a season | |

**Why the league runs old today:** the placeholder roster logic keeps veterans too long. Contracts,
cuts and free agency (MG18–MG21) should fix most of it, so **re-check at MG23 before changing ages
further**. If the league is still old then, look first at how many young fringe players get cut and
replaced each year, not at the aging curves.

## 4. What other games teach

- One club-football management game: physical ratings peak around 24–28 and mental around 28–32, with a
  slow slide to about 31 and then a sharp drop. Hidden per-player traits spread the outcomes.
- One baseball management game: aging is set in the league settings. Slowing aging inflates league
  talent over a long save.
- Complaints to design against: **everyone peaking at the same age**, **cliffs at a fixed age**,
  **retirement by age alone**, **ratings creeping up over long saves**. Our design already has per-player
  ages, development archetypes and the soak checks for this; the soft ceiling (+3) must be watched for creep.
