# NFL injury research notes (for the management game's injury system)

Compiled 2026-11-19. Sources: NFL Player Health & Safety / IQVIA releases, peer-reviewed NFL studies (AJSM, OJSM, Sports Health, etc., abstracts via Europe PMC), and the Footballguys injury tables (2017-22 skill positions). Full texts were mostly paywalled, so most figures come from abstracts.

**Confidence tags:** **[H]** a direct figure from NFL EHR/IQVIA data or a large peer-reviewed study. **[M]** a peer-reviewed figure built from public injury reports, or a small cohort. **[E]** my own estimate or derivation; the reasoning is shown.

**Converting days to games:** in season, 1 game is about 7 days. "Days missed" in NFL EHR studies counts calendar days to full participation. If an injury happens late in the season or offseason, the day count runs far ahead of games missed. For the game, model **in-season** games missed.

---

## 1. Overall rates, the game/practice split, and the preseason spike

| Metric | Value | Conf. | Source |
|---|---|---|---|
| Time-loss lower-extremity (LEX) injuries, league-wide | **~2,006 per season** (2015-18), stable. That is a 41% one-season risk per player and ~56,700 player-days lost per season | H | Mack et al. AJSM 2020 (PMID 32485114) |
| Share of LEX injuries that happen in games | **58.7%** (the rest happen in practice or conditioning) | H | same |
| LEX game rate, preseason vs regular season | 11.5 vs 9.4 per 10,000 player-plays | H | same |
| Total time-loss injuries, all body parts | **~3,300 per season league-wide, about 100 per team per season** (includes camp and practice) | E | derived: 2,006 LEX ÷ LEX share of ~60% (Lawrence 2015: LEX = 62% of listed injuries) |
| Older NFLISS totals | 23,806 injuries over 1997-2006 (~2,380 per season); 35,324 over 2000-11 (~2,940 per season, ~92 per team) | M | Feeley 2008 hip study; elbow dislocation study (PMC5824914) |
| Regular-season injury-report listings (2012-14) | 4,284 in 2 seasons, about **4.35 injuries per team per game**. Only **2.3%** of team-games had no injury | M | Lawrence et al. OJSM 2015 (PMC4622347) |
| Players listed per team per week (2010) | 3.2 → 3.7 new injuries per team per week (NFLPA). 13% of injuries led to injured reserve (IR) | M | AP/Washington Times 2011 |
| Mean games missed when an injury costs at least 1 game | ~3.1 games | E/M | Pro Football Logic 2015 analysis (secondary source) |
| Game vs practice injury rate (training camp) | **64.7 vs 12.7 per 1,000 athlete-exposures** (5x). Season-ending injuries: 5.4 vs 0.4 per 1,000 (13x) | H | Feeley et al. AJSM 2008 (PMID 18443276) |
| Training camp | ~73 injuries per year reported in camp (1998-2007); weeks 1-2 worse than weeks 3-5. Most common: knee sprain > hamstring strain > contusion | H | same |
| LEX strains in the 2-week camp window | **19%** of all time-loss strains. The preseason-practice + regular-season-game peaks are 27% and 26% of strains | H | Mack/Hodgson AJSM 2023 (PMID 37259957) |
| Camp strains after the 2022 acclimation ramp | 288 (2021) → 215 (2022) → 186 (2023). Recurrent regular-season strains fell from 22 to 11 per year | H | AJSM 2026 (PMID 41934369) |
| Hamstrings in the 7-week preseason (1989-98) | **51.3%** of all hamstring strains. Preseason practice rate was 4.5x the regular-season practice rate | H | Elliott et al. AJSM 2011 |
| ACL tears, preseason vs regular season | 6.1 vs 2.7 per 10,000 player-plays in games | H | Bullock/Mack AJSM 2021 (PMC9310443) |
| Missed games in recent seasons | 2023 had 700 fewer missed player-games than 2022. 2025: injury rates "stable"; LEX strain rate is half its 2018-22 level | H | NFL 2023 and 2025 takeaways |

**Design takeaways for the sim.**
- An injury is about **5x more likely per exposure in a game than in practice**.
- **Preseason and camp are a clear spike**, especially for soft-tissue strains (hamstring, groin, calf) and ACL tears in young players.
- Players in their **first 3 seasons** have about 2x the preseason ACL rate (9.6 vs 5.1 per 1,000 player-seasons).
- Kick and punt plays carry the highest strain and ACL rates. Punt plays: 14.9 strains per 1,000 plays, against 4.3 on pass plays and 2.6 on run plays.

### Share by body region

| Region | Share | Source / conf. |
|---|---|---|
| Lower extremity (all) | **~60-62%** of all injuries | Lawrence 2015 [M] |
| Knee | **17.8%** of all; 29.3% of LEX | Lawrence 2015 [M]; Mack 2020 [H] |
| Ankle | **12.4%** of all; 22.4% of LEX | same |
| Thigh (hamstring, quad) | hamstring alone 8.7% of all; thigh 17.2% of LEX | same |
| Foot / toe | ~5-6% of all; 9.1% of LEX | Mack 2020 [H], derived [E] |
| Shoulder | **6.7-8.4%** | Lawrence 2015; J Sports Med Phys Fitness 2025 (6,732 injuries, 2019-22) [M] |
| Head / concussion | **~7%** | Lawrence 2015 [M] |
| Hip / groin / core | ~3% hip (NFLISS 1997-2006), plus ~5% adductor/core | Feeley 2008 [H]; [E] |
| Hand / wrist / fingers | ~4-5% | Mall 2008 (139 per year at hand, thumb, fingers) [M]; [E] |
| Upper extremity (all) | ~18-20% | Lawrence 2015 (UE injuries in 50% of team-games vs LEX in 91%) [E] |
| Axial (neck, back, ribs, chest, abdomen) | ~10-12% | Lawrence 2015 (axial injuries in 34% of team-games) [E] |
| Illness | not reported in the surveillance papers; ~2-4% of "out" designations is an educated guess | [E, low] |

### Injury rate by position (all causes, 2012-14 regular season, per 100 team-game positions)

| Position | WR | TE | DB | RB | LB | DL | OL | QB | K/P |
|---|---|---|---|---|---|---|---|---|---|
| Rate | 30.3 | 27.4 | 23.6 | 21.9 | 21.5 | 15.9 | 12.9 | 12.1 | 4.9 |

Source: Lawrence 2015 [M]. Per player, skill players are injured about 2x as often as linemen and 6x as often as kickers.

---

## 2. Injury-by-injury catalogue

Columns:
- **Share** = approximate share of all time-loss injuries.
- **Games** = in-season games missed, given as typical (range).
- **C/NC** = contact / non-contact.
- **Lasting** = whether the injury causes lasting loss of athletic ability.

### Head / neck

**Concussion**
- **Share:** ~6-8%. League totals in practices + games: 275 (2015), 244 (2016), ~281 (2017), 214 (2018), 224 (2019), 219 (2023), **182 (2024, record low)** [H, NFL/IQVIA]. That is about 6-8 per team per season.
- **Games:** **1 (0-3)**.
  - Median 9 days, mean 15 days.
  - **59% miss at least 1 game**; only 38% of players concussed on a Sunday play the next Sunday [H, Clin J Sport Med 2022, PMID 36315827].
  - League-wide, ~255 games missed per year, so about 1.1 games per concussion.
  - Footballguys averages 1.4-2.6 weeks by position.
  - 2017-22: DL had the most games missed per concussion (3.97) [M, Cureus 2023].
- **Positions:**
  - By count: DB 27%, WR 15%, OL 14%, TE 12%, RB 11%.
  - By rate: TE > WR > DB > RB. QB rate is moderate. Kickers are near zero [M, Lawrence 2015].
  - Kickoffs are high risk per play. The 2025 dynamic kickoff saw concussions rise from 8 to 35 as returns doubled [H].
- **C/NC:** contact, ~100%.
- **Practice vs game:** mostly games; 44 occurred in practice in 2024 [H].
- **Re-injury:** prior concussion raises risk (general literature). After a concussion, upper-body musculoskeletal injury hazard is 1.8x [M, Brain Inj 2026]. Lower-extremity risk is not significantly raised (HR 1.12) [H, BJSM 2024].
- **Lasting:**
  - Short-term performance after return: **no measurable drop** (PFF grades) [M, AJSM 2014].
  - Long-term: chronic traumatic encephalopathy (CTE) / retirement risk. Model this as a career-level flag or "retire" pressure after multiple concussions, not a ratings hit.

**Neck strain / stinger / burner (brachial plexus)**
- **Share:** ~2%. Neck injuries were 23.5 per 10,000 team-plays; 464 listed in 6 seasons, ~77 per year [M, BMC MSK 2023].
- **Games:** **0-1**. Non-season-ending cases (88%) averaged **9.2 days**. Of the rest, 7.8% were season-ending (~379 days to return) and **4.5% career-ending**.
- **Positions:** defense 61%; **DB 24%**; then LB and OL. Mechanism: head-to-head contact or head-down tackling.
- **C/NC:** contact.
- **Lasting:** a small but real career-ending tail (cervical stenosis, fusion). After cervical surgery, return to play (RTP) is 47-72% [M, Cureus 2025; Spine 2016].

### Knee

**ACL tear**
- **Share:** **~1.5-2%**. 62 per year (2015-19) [H, AJSM 2021]; 57 (2018), 47 (2019), 52 (2023); 2025 is down 25%, tying a 7-season low [H]. Roughly 1.5-2 per team per season. One-season risk per player is 1.9%.
- **Games:** **season-ending**. Return to a game takes ~10-12 months (WR mean 10.9 months; average RTS 49.7 weeks after surgery). If torn in camp, the player misses the whole season; if torn mid-season, the rest of that season plus part of next.
- **Positions:**
  - **WR highest**; then TE and backs/LB.
  - Perimeter linemen are lowest. Specialists are significantly lower.
  - Special-teams snaps have the highest per-play rate (7.6 per 10,000).
  - Young players have a higher preseason rate [H/M].
- **C/NC:** in games, **32% non-contact, 42% indirect contact, ~26% direct contact**; 46% happen during change-of-direction while decelerating at high speed [H, AJSM 2025]. 67% happen in games.
- **Re-injury:** in 2010-13, 12% of ACL tears were re-tears of the same knee and 7% were contralateral [M]. **18%** of NFL ACL reconstructions (ACLR) need revision; 56% of those re-injuries come within 10 weeks of returning [M, Arthroscopy 2019].
- **Lasting: YES, major.**
  - RTP **56-76%**: 55.8% (2013-18); 75.5% (2017-24); team-surgeon series 73%.
  - **Only ~51% of returners get back to 90% of prior performance** [M, 2026, SIS points above replacement (PAR)]. Rushing and pass coverage stay depressed for 2 years.
  - Approximate value (AV) for returners: 4.3 → 1.5. Only 28.5% are still in the league 3 years later [M, OJSM 2022].
  - **WRs: careers end 1.9 seasons earlier**, with fewer than half the games of matched controls.
  - **Linemen and QBs fare best**: OL do not differ from controls, and QB RTP is 93%.
  - **Game suggestion:** a permanent hit to speed, agility and acceleration (about -1 to -3 on a 0-99 scale), plus a 1-season "rust" penalty. Scale it larger for WR/RB/CB and smaller for OL/QB.

**MCL sprain / tear**
- **Share:** **~3.5-4%**. 132 (2018), 109 (2019) across preseason + regular season [H, NFL via Kryk/Postmedia 2020]. The 5th most common LEX injury [H].
- **Games:** **Grade 1: 1 (0-2). Grade 2: 3 (2-5). Grade 3: 5 (4-8).**
  - Footballguys mean 3.0-3.9 weeks (RB 3.8, WR 3.0, TE 3.9) [M].
  - The commonly quoted NFL norm is 2-4 weeks.
  - Collegiate data: grade 1 = 10.6 days, grade 2 = 19.5 days [M].
- **Positions:** OL (isolated MCL is the most common major knee injury for unbraced OL [M]), plus DL, TE, LB.
- **C/NC:** mostly contact (valgus hits, "rolled up on").
- **Lasting:** minimal if isolated. Combine data shows no negative career effect for isolated MCL injury [M]. Combined injuries do worse.

**PCL**
- **Share:** <0.5% [E]. 3% of Combine players had evidence of one.
- **Games:** isolated, non-operative: **2-4 (1-6)** [E, low]. Surgical or combined: season-ending.
- **Positions:** RB, OL (20% each of Combine cases) [M].
- **C/NC:** contact (dashboard or fall onto a flexed knee).
- **Lasting:** about half have residual laxity; usually a minor effect [M].

**LCL / posterolateral corner (PLC)**
- **Share:** <0.3% [E].
- **Games:** isolated grade 3: non-operative ~2 weeks; surgical 14.5 weeks, out for the season [M, AJSM 2010].
- **C/NC:** contact (varus).
- **Lasting:** surgical PLC → fewer starts early in a career [M]. Multiligament knee: RTP **64%**, ~13 months; knee dislocation ~20 months with 50% RTP [M].

**Meniscus tear**
- **Share:** ~1-2% [E]. Commonly found alongside ACL tears.
- **Games:** partial meniscectomy: **3 (2-6)** [E, M]. Repair: **season-ending** (4-6 months).
- **Positions:** OL/DL (big bodies), RB.
- **C/NC:** mostly non-contact twisting.
- **Lasting: YES, for career length.** Meniscectomy cut NFL careers (5.6 vs 7.0 years; 62 vs 85 games) [H/M, AJSM 2009]. Lateral meniscectomy RTP is only 61% [M, AJSM 2014]. Meniscus damage is the main driver of later knee osteoarthritis; 32% of retirees report a meniscal tear [M]. Use it as a career-length or durability modifier.

**Knee contusion / bone bruise / "knee" (non-specific)**
- **Share:** ~5-8% of report listings [E]. The knee is 17.8% of listed injuries; ligament tears are a minority.
- **Games:** **0 (0-2)**. Footballguys "knee injury" is 2.0-3.8 weeks, but that bucket includes sprains.
- **C/NC:** contact.
- **Lasting:** no.

**Patellar tendon / quadriceps tendon rupture**
- **Share:** rare. ~4 patellar + ~2 quad tendon tears per year [M, OJSM 2025: 56 + 24 over 14 seasons].
- **Games:** **season-ending (96%)**.
- **Positions:** **OL/DL**. Risk factors: BMI ≥31, age ≥26.
- **C/NC:** non-contact eccentric load.
- **Lasting: SEVERE.** RTP is only **55% (patellar) / 58% (quad tendon)**; older AJSM series give 50% for quad tendon. Treat it as one of the worst injuries.

### Ankle / foot

**Low (lateral/inversion) ankle sprain**
- **Share:** **~7-9%** [E]. The 2nd most common LEX injury after hamstring [H]; by rank between ~440 hamstrings and ~195 adductors, so about 250-300 per year.
- **Games:** **0-1 (0-3)**.
  - Single team: 6.5 days mean [M, Orthopedics 2013].
  - Footballguys inversion sprain: 1.8-2.7 weeks mean; 39-47% of skill players miss 0 weeks [M].
- **Positions:** RB, WR, TE, OL, DL (all high).
- **C/NC:** often non-contact (torsion) or indirect contact.
- **Re-injury:** high. Chronic instability is common; 53% of Combine players already have an ankle injury history [M].
- **Lasting:** **moderate.** After NFL ankle injuries, the power rating per game fell **14% in year 1 and 17% in year 2** [M, OJSM 2022; all ankle types]. Multiple ankle injuries → concussion risk OR 2.9 [M].

**High ankle (syndesmosis) sprain**
- **Share:** **~4-6%** [E]. The 4th most common LEX injury [H]; publicly reported rate 1.75 → 2.49 per 10,000 exposures and rising (2009-19) [M].
- **Games:** **3 (2-6)**; with fracture or deltoid tear, out for the season.
  - EHR + MRI study (2017-19): "simple" syndesmosis median **27 days** (18-46). With complete deep deltoid tear or diastasis: 175 days. With fracture: 250 days [H, Sports Health 2025].
  - Footballguys: RB 3.5 weeks, **WR 4.9 weeks (44% miss 5+)**. Public-data mean RTP 80 days, skewed by surgical cases [M].
  - Tightrope (suture-button) surgery: NFL mean ~190 days, 100% RTP [M].
- **Positions:** offense 57% (RB, WR, OL); DL.
- **C/NC:** direct contact / external rotation (rolled up on).
- **Re-injury:** moderate.
- **Lasting:** mild to moderate. RTP 90%; older players are less likely to return. Isolated high ankle sprains are rare (13%), so the "spectrum" matters.

**Ankle fracture (distal fibula ± bimalleolar)**
- **Share:** ~0.5% (16 per year) [H, NFLISS 2000-14].
- **Games:** **8-17**. Non-operative mean 75 days (~8-10 games). Surgical (54% of cases) mean 124 days, usually season-ending. Combined patterns 132 days.
- **Positions:** spread across all; overrepresented on kickoffs.
- **C/NC:** contact.
- **Lasting:** mild. Usually a full return.

**Lisfranc (tarsometatarsal) injury**
- **Share:** <0.3%; ~3-5 per year publicly reported [M]. Likely undercounted.
- **Games:** **8-9 (6-13)**. Median 8.5 regular-season games missed and 11.1 months to return. Non-operative ~7 games; operative ~10 games [H/M, AJSM 2016].
- **Positions:** OL 24%, RB 21%, DL.
- **C/NC:** usually indirect (axial load on a plantarflexed foot, stepped on).
- **Lasting: moderate.** RTP 82-93%. AV fell from 6 to 5 at 1 year [M, OJSM 2023]. Pre-NFL Lisfranc with >2 mm residual displacement means far fewer games [M]. Footballguys WR "midfoot/Lisfranc" averaged 7.5 weeks.

**Turf toe (1st MTP sprain)**
- **Share:** ~0.5-1% (~18 per year publicly reported) [M].
- **Games:** **2-3 (0-6)**; high-grade surgical cases are season-ending.
  - Mean **3.2 games** (71 injuries, 2011-14) [M].
  - Low-grade cases are often played through.
  - Same-season returners average 37-43 days [M].
  - High-grade non-operative ~76 days. Surgical **221 days**, no same-season return [M].
  - Footballguys: RB 2.1, WR 3.4 weeks.
- **Positions:** RB, WR, OL, DL (push-off). Turf and grass are about equal.
- **C/NC:** non-contact or indirect (hyperdorsiflexion).
- **Re-injury:** moderate; chronic stiffness.
- **Lasting:** non-operative cases show no performance drop. **After surgery only 27% of skill players regained prior level, vs 78% non-operative** [M, FAO 2020].

**Jones fracture (5th metatarsal)**
- **Share:** ~0.2% (~7 per year) [M].
- **Games:** **8 (6-12)**; RTP after screw fixation ranges 6-27 weeks [M review].
- **Positions:** **WR most**, then TE (most common at the Combine).
- **C/NC:** non-contact; partly a stress injury.
- **Re-injury: HIGH, and timing matters.** Refracture is 4-12% overall. **Returning in under 10 weeks: 9 of 15 needed a second surgery and performance dropped 53%; returning after more than 10 weeks: 4 of 27** [M, OJSM 2017]. Strong case for a "rushed back" mechanic.
- **Lasting:** low if healed. Combine Jones history means lower performance scores [M].

**Other foot fracture / navicular**
- **Share:** rare.
- **Games:** navicular: season-ending (stress fracture, surgery).
- **Lasting: high.** 73% of navicular-fracture prospects went undrafted. Talonavicular arthritis [M].

**Plantar fascia strain / rupture**
- **Share:** <0.5% [E].
- **Games:** partial **0-2**; full rupture **3-6** [E, low]. Footballguys "foot injury" is 2.8-5.9 weeks overall.
- **Positions:** OL/DL, RB.
- **C/NC:** non-contact.
- **Lasting:** low. A rupture often "releases" chronic fasciitis.

**Achilles rupture**
- **Share:** **~0.5-0.7%**.
  - 77 ruptures in games over 2018-24 (~11 per year in games) [H, AJSM 2026].
  - Practice and camp add more; ~15-25 per year total [E]. 676 players over 2009-24 [M].
  - Camp and preseason are the danger zone.
- **Games:** **season-ending**. ~11 months to return.
- **Positions:** **LB 19%, WR 12%, RB 9%**. Defense and veterans with >3 years have higher rates.
- **C/NC:** **64% non-contact**, 35% indirect. Low speed, push-off or "rock back".
- **Re-injury:** contralateral risk exists (low data).
- **Lasting: SEVERE, the worst of the common injuries.**
  - RTP **66-81%**.
  - **Only 27-50% regain pre-injury performance.**
  - AV falls 20.7% beyond normal aging.
  - **Career-end hazard is 1.68x**; 1.4 fewer seasons over 10 years.
  - Pass-rush production is still down in year 2 [M, multiple 2024-26 studies].
  - Game suggestion: a permanent -3 to -6 hit to speed, acceleration and agility, plus a big age interaction (players aged 30+ often don't return).

### Thigh / hip / groin / core

**Hamstring strain**
- **Share:** **~12-15%**, the most common time-loss injury.
  - Of 5,780 LEX strains in 2015-19, 54.7% were hamstrings, 69% of strains were time-loss → ~440 time-loss hamstrings per year [H].
  - All severities: 1,098 hamstring strain injuries (HSIs) in 2018-19 [H].
- **Games:** **2 (0-4)**. LEX strains overall: median 12 days [H]. Report-listing mean 2.4 weeks [M].
  - **BAMIC grade 1:** 0-1.
  - **Grade 2:** 1-3. Grade 2 = 46% of imaged cases; single team: ~26 days, 2.7 games without PRP.
  - **Grade 3:** 2-5.
  - **Grade 4 (complete / tendon):** 6+ or season-ending. Complete tears are 0.6% of HSIs.
  - Severity is correlated with missed time [H/M, AJSM 2024]. Grade mix in imaged cases: 46% grade 2, 26% grade 3, 18% grade 4.
- **Positions:**
  - **DB, WR, LB, special teams.** By rate, LB 2.0x and DB 1.6x. OL/DL are below average.
  - DBs account for 27% of time-loss LEX strains [H].
- **C/NC:** **non-contact** (sprinting 43%; trunk flexion during acceleration or contact 39%).
- **Practice vs game:** games and preseason are over-represented. Historically 51% fell in the 7-week preseason.
- **Re-injury: HIGH.**
  - **33-38% of players re-injure; 12% within the same season** [M, 2009-20 public data].
  - **Returning within 2 weeks carries the highest recurrence risk (13.4%).**
  - Also more likely: WRs, lower BMI, in-game injury.
- **Lasting:** low for single grade 1-2 injuries; recurrent injuries are a chronic nuisance. Model recurrence, not rating loss.

**Quadriceps strain**
- **Share:** ~2% (8.3% of strains, ~65 time-loss per year) [H].
- **Games:** **1-2 (0-4)**. Footballguys: RB 1.8, WR 2.3 weeks; 25-35% miss 0.
- **Positions:** **kickers/punters**, RB, WR, DB.
- **C/NC:** non-contact (kicking, sprinting). Contusions ("charley horse") are contact, with 0-1 games missed.
- **Lasting:** no.

**Groin / adductor strain**
- **Share:** **~5-6%** (24.1% of strains, ~195 time-loss per year; the 3rd most common LEX injury) [H].
- **Games:** **1 (0-3)**. Footballguys 1.4-1.7 weeks.
- **Positions:** DB, WR, LB, RB, K.
- **C/NC:** non-contact (cutting).
- **Re-injury:** moderate. Persistent adductor strain can hide a labral tear (the "sports hip triad") [H, Feeley 2008].
- **Lasting:** low.

**Hip flexor strain / hip pointer (iliac crest contusion)**
- **Share:** ~3% (hip = 3.1% of NFLISS injuries) [H].
- **Games:** **0-1 (0-2)**. Mean 12.3 days lost per hip injury; most hip injuries return in under 2 weeks [H]. Footballguys: hip 1.5-2.0 weeks, ~50% miss 0.
- **Positions:** RB, WR, TE, DB.
- **C/NC:** contact gives a pointer (contusion); non-contact gives a strain.
- **Lasting:** no. Intra-articular labral tears cost much more time.
- Posterior hip dislocation is very rare (~1 per year), costs ~117-143 days, and is most often seen in TEs.

**Sports hernia / core muscle injury (athletic pubalgia)**
- **Share:** ~1% [E]. 4.2% of Combine players had already had the repair.
- **Games:** non-operative: played through, 0-2 games. **Surgery: 4-6 (3-8)**. Footballguys WR core/abdomen: 5.6 weeks.
- **Positions:** OL (most likely to show pathology), WR, DB, RB.
- **C/NC:** non-contact, chronic (cutting, twisting).
- **Lasting:** RTP 95%. Performance scores are unchanged, but post-surgery players had shorter careers and fewer games per season (12.0 vs 14.0) [M].

**Calf (gastrocnemius / soleus) strain**
- **Share:** ~3% (12.6% of strains, ~100 time-loss per year) [H].
- **Games:** **2 (0-4)**. Single team: 17.4 days mean (3-62) [M]. Footballguys 1.8-2.6 weeks.
- **Positions:** defense more often; older players.
- **C/NC:** non-contact.
- **Re-injury:** moderate.
- **Lasting:** low. A calf strain may precede an Achilles injury in older players [E].

### Shoulder / arm

**AC joint sprain (separated shoulder)**
- **Share:** **~2-2.5%** (74 time-loss per year, 2015-21) [H, Sports Health 2026]. 29% of all shoulder injuries [H].
- **Games:** **Grade 1: 1 (0-2). Grade 2: 2-3. Grade 3: 6.** Mean days: 9.7 / 17.8 / 41.4; overall mean 15.2 days. Only 1.7% are surgical (~56 days).
- **Positions:** **QB** (highest incidence; QBs lose the most time, 17 days), RB, TE, WR, special teams.
- **C/NC:** contact (landing on the shoulder). 64% happen in regular-season games.
- **Lasting:** no.

**Shoulder subluxation / dislocation / labrum**
- **Share:** ~2% (~67 missed-time instability events per year) [H, OJSM 2021].
- **Games:** **subluxation: 1-2 (median 13 days); dislocation: 6-7 (median 47 days)**. Labral repair surgery: season-ending (median 265 days, RTP 86.5%) [M, 2026].
- **Positions:** DB most by count; **QB highest per-play rate**; OL (posterior instability from blocking).
- **C/NC:** contact (85-91%).
- **Re-injury: HIGH.** Recurrent instability is classic; many play in a harness. Consider a "recurring" flag until surgery.
- **Lasting:** mild. Offensive PFF grade trends slightly lower after repair.

**Rotator cuff tear**
- **Share:** rare; ~1-2 per year publicly reported [M].
- **Games:** **season-ending** in practice (~198 days to return).
- **Positions:** mixed; QB is the worst case.
- **C/NC:** contact / overload.
- **Lasting:** RTP 79%. Players older than 30 are much less likely to return [M]. A pre-existing tear means a shorter career [M].

**Pectoral (pectoralis major) tear**
- **Share:** ~0.4% (~12 per year on average, up 40% over 22 seasons; 0.6 per 10,000 exposures) [M].
- **Games:** partial: 2-4. **Full / surgical (49%): season-ending, ~4-6 months** [M/E].
- **Positions:** **defense 65% (DL, LB, DB)**; bench-press-type strength players.
- **C/NC:** eccentric load (arm tackling, blocking).
- **Lasting:** low to moderate after repair [E].

**Distal biceps rupture**
- **Share:** rare; ~2 per year [M].
- **Games:** **season-ending**; ~351 days to return.
- **Positions:** **defense 73%**.
- **C/NC:** eccentric (tackling).
- **Lasting:** RTP 73-94%. **Only 53% regain prior performance**; many retire within a few seasons (2-year "survival" 56%) [M].

**Triceps rupture**
- **Share:** rare; ~2-4 per year [H, NFLISS].
- **Games:** **season-ending** (165 days mean).
- **Positions:** **linemen 86%**; offense 58%.
- **C/NC:** blocking or being blocked (78%).
- **Lasting:** RTP 71%. **Only 41% regain prior performance** [M].

**Elbow: hyperextension / UCL sprain**
- **Share:** ~1% [E].
- **Games:** hyperextension / UCL sprain: **1-3** [E]. QB UCL: non-operative ~98 days (includes offseason); reconstruction ~359 days [M].
- **Positions:** QB (UCL, half non-contact), linemen.
- **C/NC:** mixed.
- **Lasting:** older QBs show a performance decline after UCL injury [M].

**Elbow dislocation**
- **Share:** ~0.2% (5 per year, 0.17% of all NFLISS injuries) [H].
- **Games:** **3-4**. Non-operative mean 25 days (median 23); surgery 47-74 days.
- **Positions:** LB, DL; defense 65%; tackling.
- **C/NC:** contact.
- **Lasting:** no; not career-ending [H].

### Hand / wrist / ribs / back

**Hand / finger / metacarpal / wrist fracture; thumb**
- **Share:** **~4-5%** [M].
  - 139 hand, first-ray and finger injuries per year (1996-2005).
  - 13.8% of players had a hand injury over 11 seasons.
  - Hand injuries fell 66% after rule changes.
- **Games:** **0-2**. Mean **1.7 games** missed [M, 2024]. **Wrist is worst** (mean 2.5 games; 29% placed on IR). Many fractures are played with a club cast. Thumb UCL surgery: RTS 96%, ~132 days, no performance loss [M].
- **Positions:** **QB** (most likely, and the most severe), OL/DL (metacarpals), WR/DB (fingers: proximal interphalangeal (PIP) dislocations). Tackling causes 28%.
- **C/NC:** contact.
- **Lasting:** no. For QBs, the throwing hand matters (Footballguys QB hand/thumb mean 3.6 weeks; 35% miss 5+).

**Rib fracture / rib cartilage**
- **Share:** ~1-2% [E]. Costal cartilage injuries run ~1 per team per year [M].
- **Games:** **1-2 (0-4)**. Cartilage: 2-4 weeks [M]. Footballguys ribs 1.1-2.2 weeks (QB 2.2).
- **Positions:** QB (hits while throwing), RB, WR.
- **C/NC:** contact.
- **Lasting:** no. Players often return with a nerve block or flak jacket.

**Back strain / spasm**
- **Share:** ~3% [E].
- **Games:** **0-1 (0-3)**. Footballguys back 1.1-2.9 weeks.
- **Positions:** OL, DL, TE.
- **C/NC:** non-contact or overload.
- **Re-injury:** recurrent.
- **Lasting:** no.

**Lumbar herniated disc**
- **Share:** rare; ~5 per year treated (public data) [M].
- **Games:** non-operative: **2-6**. **Surgical: season-ending.**
- **Positions:** OL, DL.
- **C/NC:** non-contact (load).
- **Lasting:** moderate. RTP 61-74%. PFF grade is unchanged, but **contract value drops** [M]. A pre-existing lumbar diagnosis lowers draft odds [M].

**Cervical disc herniation / neck fusion**
- **Share:** rare.
- **Games:** season-ending or career-ending.
- **Positions:** OL, DL, LB.
- **C/NC:** contact.
- **Lasting:** severe. RTP after cervical surgery is 47-72%; performance falls ~6% [M].

### Other

**Illness (flu, gastrointestinal (GI), etc.)**
- **Share:** ~2-4% of "out" designations [E, low; not in the surveillance papers].
- **Games:** **0-1**.
- **Positions:** any.
- **C/NC:** N/A.
- **Lasting:** no.
- Tends to cluster in teams and in winter; a team-level contagion mechanic fits.

**Contusions (thigh, shin, hip)**
- **Share:** ~5% [E]. Contusion is the 3rd most common camp injury [H].
- **Games:** **0-1**.
- **Positions:** any.
- **C/NC:** contact.
- **Lasting:** no.

**Abdominal / oblique strain**
- **Share:** ~1% [E].
- **Games:** 1-3 [E].
- **Positions:** QB, K/P.
- **C/NC:** non-contact.
- **Lasting:** no.

**Tibia / fibula shaft fracture, leg fracture**
- **Share:** rare, ~0.2% [E].
- **Games:** season-ending.
- **Positions:** any; often from being rolled up on.
- **C/NC:** contact.
- **Lasting:** mild to moderate.

**Knee dislocation / multiligament**
- **Share:** ~0.1% (~3-5 per year).
- **Games:** season-ending, often 12-20 months.
- **Positions:** any.
- **C/NC:** contact (80% direct).
- **Lasting:** severe. RTP 50-64%.

---

## 3. Lasting-effect ranking (best evidence first)

Ordered from most to least damaging to future ability or career:

1. Knee dislocation / multiligament: RTP 50-64%.
2. Patellar or quad tendon rupture: RTP ~55%.
3. **Achilles rupture:** RTP 66-81%; only 27-50% regain performance; career-end hazard 1.68x.
4. **ACL** (or ACL + meniscus): RTP 56-76%; ~51% return to performance; WR/RB/CB hit hardest, OL/QB least. A combined ACL + meniscectomy history is worse than either alone.
5. Triceps / biceps rupture: RTP 70-94%; only 41-53% regain performance.
6. Cervical surgery: RTP 47-72%.
7. Navicular, Lisfranc with residual displacement, surgical turf toe (27% of surgical skill players regain level).
8. Meniscectomy: shorter career rather than an immediate drop.
9. Repeated ankle injuries: ~14-17% per-game production drop for 2 seasons; chronic instability.
10. Recurrent hamstring or shoulder instability: no rating loss, but high recurrence.
11. Most sprains, strains, contusions, hand fractures, concussions (single), AC sprains: no measurable lasting performance loss.

## 4. Re-injury / recurrence summary

| Injury | Recurrence | Source |
|---|---|---|
| Hamstring | **33-38% of players re-injure; ~12% in the same season**; highest risk if back within 2 weeks | Sports Med Phys Fit / Phys Sportsmed 2023; OJSM 2024 [M] |
| LEX strains (all) | "High rate of recurrence"; recurrent regular-season strains ~22 per year before the 2022 ramp → 11 per year after | AJSM 2026 [H] |
| ACL | 18% of NFL ACLRs revised; 12% re-tear + 7% contralateral in the 2010-13 cohort | Arthroscopy 2019; OJSM 2016 [M] |
| Jones fracture | 4-12% refracture; **60% (9/15) if returned within 10 weeks** | OJSM 2017 poster [M] |
| Shoulder instability | high (subluxations recur; posterior instability builds up from microtrauma) | OJSM 2021 [H] |
| High ankle (stable) | ~10% recurrence in a small series | OJSM 2013 poster [M] |
| Concussion | prior concussion → raised risk of another (general literature); post-concussion upper-body injury HR 1.8 | [M] |
| Ankle (multiple) | 2+ ankle injuries → concussion OR 2.9 (a proxy for general "fragility") | FAO 2023 [M] |

## 5. Contact vs non-contact summary

- **Mostly non-contact:** hamstring, groin, quad, calf strains; Achilles (64% NC); ACL (only ~26% direct contact); patellar/quad tendon; Jones fracture; turf toe (indirect); core muscle; plantar fascia; low ankle sprain (torsion).
- **Mostly contact:** concussion, neck/stinger, MCL, PCL, LCL/PLC, high ankle (rolled up on), ankle fracture, AC sprain, shoulder instability (85-91%), hand/finger, ribs, contusions, hip pointer, elbow dislocation, triceps/biceps (blocking/tackling), pectoral.

## 6. Implementation suggestions (my synthesis, not from sources)

- **Base rate:** ~100 time-loss injuries per team per season including camp and practice; ~60% in games. That means roughly 3-4 new time-loss injuries per team per game week plus practice injuries. Regular-season report listings run ~4 per team per game, including play-through injuries.
- **Exposure multipliers:**
  - Game ×5 vs practice.
  - Preseason game ×1.2-2.3 (×2.3 for ACL).
  - First 2 weeks of camp ×2-3 for soft-tissue strains.
  - Special-teams snaps ×2-3 for ACL and strains.
- **Position multipliers:** use the all-cause per-player rates (WR 30 : TE 27 : DB 24 : RB 22 : LB 21 : DL 16 : OL 13 : QB 12 : K 5), then the injury-type tilts noted above (e.g., OL → MCL, triceps, patellar tendon; DB/WR → hamstring; QB → AC, hand, shoulder instability).
- **Severity is a distribution, not a point value:** many injuries have a large share of 0-game cases (e.g., 39-47% of inversion sprains, 22-25% of concussions, 50% of hip injuries). This suggests a 3-tier outcome per injury type: questionable/plays, misses 1-3 games, long-term.
- **Lasting effects:** apply permanent attribute loss mainly to Achilles, ACL, patellar tendon, multiligament, biceps/triceps and surgical turf toe, scaled by position (speed positions hurt more) and age (30+ → lower RTP).

---

## Sources

**NFL / IQVIA**
- 2025 season takeaways: https://www.nfl.com/playerhealthandsafety/health-and-wellness/injury-data/2025-season-key-takeaways
- 2024 concussion historic low: https://www.nfl.com/playerhealthandsafety/resources/press-releases/concussions-decrease-to-historic-low-in-2024-nfl-season
- 2023 season takeaways: https://www.nfl.com/news/2023-season-key-takeaways
- 2020 preseason data: https://www.nfl.com/news/2020-preseason-injury-data-key-takeaways
- 2018-19 ACL/MCL counts (Kryk/Postmedia): https://norfolkandtillsonburgnews.com/sports/football/nfl/kryk-nfl-concussions-slightly-up-but-knee-ligament-tears-drop-17
- ESPN ACL counts 2012-13: https://www.espn.com/blog/nflnation/post/_/id/115268/inside-slant-the-nfls-acl-numbers

**Epidemiology**
- Mack 2020, LEX 2015-18: https://pubmed.ncbi.nlm.nih.gov/32485114/
- LEX strains 2015-19: https://pubmed.ncbi.nlm.nih.gov/37259957/
- Acclimation ramp: PMID 41934369 (doi 10.1177/03635465261430924)
- Lawrence 2015, all-cause 2012-14: https://pmc.ncbi.nlm.nih.gov/articles/PMC4622347/
- Feeley 2008, training camp: https://pubmed.ncbi.nlm.nih.gov/18443276/
- Elliott 2011, hamstrings: AJSM 39:843
- Hip / labral, Feeley 2008: AJSM 36:2187
- Mall 2008, hand: AJSM 36:1938

**Concussion**
- RTFP 2015-20: https://pubmed.ncbi.nlm.nih.gov/36315827/
- 2017-22 epidemiology: https://pmc.ncbi.nlm.nih.gov/articles/PMC10802889/
- Performance after concussion: https://pubmed.ncbi.nlm.nih.gov/25008256/
- Subsequent injury: PMID 39122368, 42206651

**ACL**
- Epidemiology 2015-19: https://pmc.ncbi.nlm.nih.gov/articles/PMC9310443/
- 2010-13: https://pmc.ncbi.nlm.nih.gov/articles/PMC4780097/
- Tracking/change of direction: PMID 40828740
- RTP 2013-18: https://pmc.ncbi.nlm.nih.gov/articles/PMC8905068/
- WR: https://pmc.ncbi.nlm.nih.gov/articles/PMC8129483/
- Linemen: https://pmc.ncbi.nlm.nih.gov/articles/PMC5480637/
- Advanced analytics 2026: PMID 42953817
- Revision: PMID 30611344
- 2012-22: PMID 40639845

**Knee (other)**
- Multiligament: https://pmc.ncbi.nlm.nih.gov/articles/PMC6204640/
- LCL: PMID 19966106
- PCL Combine: PMID 29225016
- Meniscectomy career: PMID 19875359
- Lateral meniscectomy: PMID 24914032
- Patellar/quad tendon: https://pmc.ncbi.nlm.nih.gov/articles/PMC11806464/
- MCL Combine: https://pmc.ncbi.nlm.nih.gov/articles/PMC6066829/

**Achilles**
- Video analysis 2018-24: PMID 42227647
- Advanced-stats RTP: PMID 43042073
- Matched cohort: PMID 42206389
- Systematic review (Butler): https://www.f6publishing.com/FeaturedArticleDetail?id=111108
- ISAKOS abstract: https://www.isakos.com/2025/Abstract/20426

**Ankle / foot**
- Syndesmosis spectrum (EHR): https://pmc.ncbi.nlm.nih.gov/articles/PMC11569699/
- High ankle public data: PMID 33906554
- Syndesmosis vs lateral (single team): PMID 24200441
- Ankle performance: https://pmc.ncbi.nlm.nih.gov/articles/PMC9168861/
- Distal fibula: https://pmc.ncbi.nlm.nih.gov/articles/PMC5593228/
- Lisfranc: PMID 27166291 and https://pmc.ncbi.nlm.nih.gov/articles/PMC10087650/
- Turf toe: PMID 35697653; https://pmc.ncbi.nlm.nih.gov/articles/PMC8705118/; https://pmc.ncbi.nlm.nih.gov/articles/PMC7047292/
- Jones: https://pmc.ncbi.nlm.nih.gov/articles/PMC10819528/ and https://pmc.ncbi.nlm.nih.gov/articles/PMC5542311/
- Navicular: https://pmc.ncbi.nlm.nih.gov/articles/PMC5565004/
- Combine ankle: https://pmc.ncbi.nlm.nih.gov/articles/PMC6052500/

**Hamstring**
- 12-year review: https://pmc.ncbi.nlm.nih.gov/articles/PMC11624564/
- Recurrence 2009-20: PMID 34878369
- BAMIC/MRI: PMID 39175417
- Position: https://pmc.ncbi.nlm.nih.gov/articles/PMC9708442/
- Video scenarios: https://pmc.ncbi.nlm.nih.gov/articles/PMC12516985/
- PRP: https://pmc.ncbi.nlm.nih.gov/articles/PMC8822049/

**Calf, hip, core**
- Calf: https://pmc.ncbi.nlm.nih.gov/articles/PMC5298443/
- Hip/core non-operative: PMID 34488522
- Posterior hip: https://pmc.ncbi.nlm.nih.gov/articles/PMC8727838/
- Sports hernia: https://pmc.ncbi.nlm.nih.gov/articles/PMC5400145/

**Shoulder / arm**
- AC 2015-21: PMID 42725570
- AC (Lynch 2013): AJSM 41:2904
- Instability: https://pmc.ncbi.nlm.nih.gov/articles/PMC8113962/ and https://pmc.ncbi.nlm.nih.gov/articles/PMC10568991/
- Labral repair: https://pmc.ncbi.nlm.nih.gov/articles/PMC13338510/
- Rotator cuff: https://pmc.ncbi.nlm.nih.gov/articles/PMC10328757/
- Pectoral: https://pmc.ncbi.nlm.nih.gov/articles/PMC8365205/
- Biceps/triceps: https://pmc.ncbi.nlm.nih.gov/articles/PMC11840200/
- Biceps: PMID 33373682, 32650082
- Triceps: https://pmc.ncbi.nlm.nih.gov/articles/PMC4622311/
- Elbow dislocation: https://pmc.ncbi.nlm.nih.gov/articles/PMC5824914/ and https://pmc.ncbi.nlm.nih.gov/articles/PMC8642167/
- QB UCL: https://pmc.ncbi.nlm.nih.gov/articles/PMC11480804/
- Thumb UCL: https://pmc.ncbi.nlm.nih.gov/articles/PMC6760080/

**Hand, ribs, spine, neck**
- Hand 2009-20: PMID 37994029
- Hand RTS: PMID 42836229
- Rib cartilage: https://pmc.ncbi.nlm.nih.gov/articles/PMC4753355/
- Neck: https://pmc.ncbi.nlm.nih.gov/articles/PMC10474715/
- Spine surgery: https://pmc.ncbi.nlm.nih.gov/articles/PMC12244281/
- Lumbar disc: https://pmc.ncbi.nlm.nih.gov/articles/PMC13101341/
- Cervical disc: PMID 27749509

**Fantasy / secondary (use with care)**
- Footballguys 2023 injury report (2017-22 skill-position weeks missed): https://www.footballguys.com/article/2023-footballguys-injury-report
- NFLPA 2010 rates: https://www.washingtontimes.com/news/2011/jan/28/nflpa-says-injuries-up-in-2010/
- Rotowire man-games 2025: https://www.rotowire.com/football/article/most-injured-nfl-teams-of-2025-102815

**Gaps / caveats**
- Not found: NFL-wide counts per specific diagnosis beyond ACL, MCL, concussion and strains. The Mack 2020 table is paywalled; shares for lateral and high ankle sprains are derived from its rank order.
- No good NFL data found for illness, plantar fascia, PCL, or knee bone bruise.
- Public-database studies (Pro Football Reference, injury reports) undercount minor injuries and overstate "days" when injuries happen late in the season.
- Jeff Budoff / Sports Injury Predictor were not used (no accessible primary tables). The fantasypoints glossary is paywalled.
