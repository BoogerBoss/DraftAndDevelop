# #33 Injury impact on ratings and potential — proposal

_Status: revised 2026-11-19 with Rob's first review (potential-loss chances, injury rust, cliff as a chance, earlier
proneness, injured prospects as uncertainty, rushed returns, potential-loss notes). The injury-type list (§2) is being
rebuilt from real injury data. Group 2 of the implementation order. Not current until approved. Every number is a
placeholder to tune._

## What exists today
**Docs**
- **Rob's rules (progression.md §7, 00 §5):** serious injuries lower **current** ratings, **earned back** through
  development; **lost ratings come back faster than new growth** (about 2× the normal rate until back to the pre-injury
  number, faster with high **healing**); serious injuries have a **chance to lower rating potentials**, less likely with
  high healing; overall potential is derived from rating potentials (§2), so it falls with them; **physical and
  body-dependent technical ratings**, **mental only from concussions** (repeated concussions can cost anticipation and
  play recognition). Weeks out mean no practice or game growth; natural growth continues. Injuries are one of the three
  ways a player busts. Label **Recovering from injury** (§10). "Confirm the exact lists at implementation."
- **02 2b:** injuries add regression tied to healing and injury severity (e.g. knee → speed, acceleration, change of
  direction), less for good healers; serious injuries bring the **cliff age** forward; a whole season lost speeds decline.
  02 2c: **physios** "reduce permanent rating loss from serious injuries"; the **team doctor** judges proneness, severity
  and healing; the **head athletic trainer** decides returns and the re-injury risk of rushing.
- **04 #16–20, 00 §9:** injuries from sim contact (force, angle) + fatigue + wear + proneness, by body part and severity;
  recovery as a narrowing range; re-injury risk; medical staff set recovery speed, prevention and diagnosis accuracy.

**Code and data**
- **data/players/development.json `injury`:** `lossPerSeverity` 1.2, `healingProtection` 140, `potentialShare` 0.5,
  and `bodyParts`: knee → speed, acceleration, change of direction, agility · ankle → acceleration, agility, change of
  direction · hamstring → speed, acceleration · shoulder → strength, arm strength, tackling · back → strength, balance,
  stamina · concussion → anticipation, play recognition.
- **data/health/health.json:** body-part draw weights (knee 0.18, ankle 0.2, hamstring 0.2, shoulder 0.15, back 0.1,
  concussion 0.17); severity = games out × 9 (1–99); **`permanentFrom` 60** (≈ 7+ games); re-injury 4 weeks × 3 on the
  same part; treatment can take a game off (trainer's treatment, healing, medical centre).
- **development.cpp `apply_injury`:** at severity ≥ 60, every listed rating loses severity ÷ 10 × 1.2 × (1 − healing ÷ 140)
  **permanently**, and the single hidden **overall potential** loses half that. It also brings the cliff age forward a
  year whenever `severity >= cliff.injurySeverityForward` (7) — on the 1–99 severity scale that is every injury that
  reaches `apply_injury`, which looks unintended.
- **What changes:** "permanent" loss becomes a **recoverable** current loss plus a **chance** of potential loss; the
  single potential becomes per-rating potentials (progression.md §2); body parts become injury types with fuller lists.

## Principles
1. **Two kinds of damage.** A drop in current ratings (he can earn it back) and, sometimes, a lower ceiling (he can't).
2. **Healing is the hero rating.** It shortens recovery, speeds the comeback and protects the ceiling.
3. **The body decides which ratings.** Legs cost movement and footwork; arms and shoulders cost strength and hand
   technique; only the head costs the mind.
4. **No forced busts.** Damage comes from injuries the sim produced, sized by severity, age, healing and care.
5. **Hidden numbers stay hidden.** You see the injury, the comeback and your doctor's view. Rating potentials and his
   true overall potential are never shown (progression.md principle 9), so a potential loss never appears as a number:
   you learn of it through notes and your scouts' potential band (§8).

## The design

### 1. Severity tiers
Tiers by **true games out** (the injury's length before treatment; the team sees the doctor's range, 04 #17).
| Tier | Games out | Current-rating loss | Potential-loss chance (base) |
|---|---|---|---|
| **Minor** | 0–1 | none | none |
| **Moderate** | 2–3 | none (rust only, #32) | none |
| **Serious** | 4–8 | yes | 5 % |
| **Severe** | 9–16 | yes, larger | 25 % |
| **Major** (season-ending into next season, e.g. torn ligament, ruptured tendon) | 17+ | yes, largest | 50 % |

"Serious injuries" in Rob's rules = **Serious and above**. Today's line (≈ 7 games) moves down to 4 (tier lines
confirmed with the injury list, §2).

**Injury rust (Rob 2026-11-19):** from Moderate up, an injury adds rust on top of #32's weekly build, for the practices
he misses again and again: Moderate +0.1 · Serious +0.2 · Severe and Major +0.3 at the injury, and Limited weeks while
he plays through it clear rust at half the rate (#32).

### 2. Injury types (data; replace the six body parts; rebuilt 2026-11-19 from docs/research/injuries.md)
**How injuries happen (real-league reference, research note):** about 100 injuries a team a season counting camp,
practice and the many that cost no game; per exposure a game is about 5x as risky as practice (13x for season-enders);
camp carries a spike in muscle strains and the preseason a higher ACL rate (young players most). About 60 % of
injuries are to the legs. **Position rates** (injuries per 100 games played, as draw multipliers): WR 30 · TE 27 · DB
24 · RB 22 · LB 21 · DL 16 · OL 13 · QB 12 · K/P 5. Each type also **leans by position** (data: e.g. OL toward MCL and
tendon ruptures, QB toward AC sprains and hand injuries, DB and WR toward hamstrings).

**Time out is a spread, not one number:** each type has outcomes (e.g. MCL grade 1 / 2 / 3) with their own games out,
so many injuries cost no games and a few cost the season. **Share** = share of all injuries (draw weights; placeholders
from the research, estimates marked there). Primary ratings take the full loss (§3), secondary half; **potential
factor** scales the potential-loss roll (§6).

| Type | Part | Share | Games out (typical; range) | Primary | Secondary | Pot. factor |
|---|---|---|---|---|---|---|
| **Head and neck** | | | | | | |
| Concussion | head | 7 % | 1 (0–3) | §5 | | §5 |
| Neck strain / stinger | neck | 2 % | 0 (0–1; a rare severe tail) | Strength, Toughness | Tackling, Hit power | 0.8 |
| Herniated disc (neck or back) | spine | 0.3 % | 4 (2–6); surgery: season | Strength, Balance | Anchor, Run block power, Leg drive | 1.5 |
| **Knee** | | | | | | |
| Knee bruise | knee | 5 % | 0 (0–2) | — | — | — |
| MCL sprain | knee | 4 % | grade 1: 1 · 2: 3 · 3: 5 (0–8) | Agility, Change of direction, Balance | Block footwork ratings | 0.5 |
| ACL tear | knee | 1.8 % | season (~11 months) | Speed, Acceleration, Agility, Change of direction, Balance, Jumping reach | Routes, Coverage footwork, Flip hips, Block footwork ratings, jukes, Get-off | 1.5 |
| PCL / LCL sprain | knee | 0.4 % | 3 (2–4); surgery: season | Agility, Change of direction | Balance, Block footwork ratings | 0.8 |
| Meniscus | knee | 1.5 % | 3 (2–6); repair: season | Agility, Change of direction | Acceleration, Jumping reach | 0.8 |
| Patellar / quad tendon rupture | knee | 0.2 % | season | Speed, Acceleration, Jumping reach, Strength | Leg drive, Get-off | 2.0 |
| Multi-ligament knee | knee | 0.1 % | season and into the next | as ACL + Strength | as ACL | 2.2 |
| **Ankle and foot** | | | | | | |
| Low ankle sprain | ankle | 8 % | 0 (0–3) | — (repeats: small Agility, Change of direction) | — | 0.2 |
| High ankle sprain | ankle | 5 % | 3 (2–6) | Acceleration, Agility, Change of direction | Balance, Routes, Coverage footwork, Block footwork ratings | 0.6 |
| Ankle fracture | ankle | 0.5 % | 11 (8–17) | Acceleration, Agility, Change of direction | Balance, Jumping reach | 0.8 |
| Lisfranc (midfoot) | foot | 0.3 % | 8 (6–13) | Acceleration, Change of direction, Balance | Get-off, Release, Block footwork ratings | 1.0 |
| Turf toe | toe | 0.8 % | 3 (0–6); surgery: season | Acceleration, Agility | Change of direction, Get-off, Release | 1.2 |
| Jones fracture | foot | 0.2 % | 8 (6–12) | Acceleration, Change of direction | Speed, Routes | 0.6 |
| Plantar fascia | foot | 0.4 % | 1 (0–2); rupture 3–6 | Acceleration, Speed | Get-off | 0.4 |
| Achilles rupture | lower leg | 0.6 % | season (~11 months) | Speed, Acceleration, Jumping reach, Change of direction | Get-off, Routes, Coverage footwork | 2.0 |
| **Thigh, hip and calf** | | | | | | |
| Hamstring strain | thigh | 13 % | 2 (0–4); grade 4: 6+ | Speed, Acceleration | Deep routes, Kick power, Get-off | 0.3 |
| Quad strain | thigh | 2 % | 1 (0–4) | Kick power, Punt power, Acceleration | Speed | 0.2 |
| Groin / adductor | hip | 5.5 % | 1 (0–3) | Agility, Change of direction | Kick power, Kick accuracy | 0.2 |
| Hip flexor / hip pointer | hip | 3 % | 0 (0–2) | — | — | — |
| Sports hernia / core | abdomen | 1 % | 5 (4–6) with surgery | Agility, Change of direction, Strength | — | 0.4 |
| Calf strain | lower leg | 3 % | 2 (0–4) | Speed, Acceleration | Jumping reach | 0.2 |
| **Shoulder, arm and chest** | | | | | | |
| AC joint sprain | shoulder | 2.3 % | grade 1: 1 · 2: 2–3 · 3: 6 | Strength, Arm strength (throwing arm) | Tackling, Block power ratings, Hit power | 0.3 |
| Shoulder dislocation / labrum | shoulder | 2 % | partial 1–2 · full 6–7; surgery: season | Strength, Hit power, Arm strength (throwing arm) | Tackling, Anchor, Block power ratings, Press, Power rush | 1.0 |
| Rotator cuff | shoulder | 0.2 % | season | Arm strength, Strength | Release speed, Deep accuracy, Block power ratings | 1.5 |
| Pectoral tear | chest | 0.4 % | partial 3 (2–4); surgery: season | Strength | Block power ratings, Anchor, Power rush, Hit power, Press | 1.2 |
| Biceps / triceps rupture | arm | 0.2 % | season | Strength | Block power ratings, Anchor, Hit power, Tackling | 1.8 |
| Elbow (UCL, hyperextension, dislocation) | elbow | 1 % | 2 (1–4) | Arm strength (throwing arm) | Release speed, Deep accuracy | 0.5 |
| Hand, finger, wrist, thumb | hand | 4.5 % | 1 (0–2); wrist 2–3 | Catching, Ball security, Hand fighting | Press, Block technique ratings, Short accuracy (throwing hand) | 0.1 |
| Ribs / rib cartilage | torso | 1.5 % | 1 (0–4) | — | — | — |
| Back strain | back | 3 % | 0 (0–3) | — | Strength, Balance | 0.1 |
| **Other** | | | | | | |
| Illness | — | 3 % | 0 (0–1) | — | — | — |
| Contusions and minor knocks | any | ~16 % | 0 (0–1) | — | — | — |

- **Lasting damage concentrates** in a few types (research): Achilles, ACL, patellar tendon, multi-ligament knee,
  biceps / triceps; speed positions and players 30+ fare worst; most sprains, strains and fractures leave nothing
  measurable. The potential factors follow that.
- **Re-injury** (research-backed): hamstrings recur often (about a third, 12 % in the same season); Jones fractures and
  ACLs re-fail when rushed. The re-injury window (§7) uses a per-type multiplier (hamstring and Jones high), × 1.5 when
  he came back before the trainer cleared him.
- "Routes" = short, medium and deep routes; "block footwork / power / technique ratings" = the pass- and run-block
  ratings of that kind; "jukes" = Spin, Dead leg, Jump cut, Hurdle, Stop and go.
- **Only ratings his role uses lose much**: a rating his role barely weights takes the loss × 0.3.
- **Tier lines (§1) checked against this list:** the five tiers fit the spread (most types sit in Minor–Moderate, the
  structural ones in Severe–Major), so they stay.

### 3. Current-rating loss (recoverable)
Applied **when the injury happens**, so the comeback starts from day one.
- **Loss on a primary rating:** Serious 1–3 · Severe 2–6 · Major 3–9 (seeded draw in the range), secondary × 0.5,
  × **healing** (1.3 − 0.6 × healing ÷ 20: 1.3 for the worst, 0.7 for the best) × **age** (1 + 0.04 per year over 27) ×
  **physios** (1.1 − 0.2 × their Treatment ÷ 20, 02 2c) × **medical centre** (06 U5, × 0.95–1.05).
- Each affected rating stores a **pre-injury mark**: the value before the loss. The gap between the mark and the
  current rating is **owed**.
- **The mark follows age:** the weekly decline that would have hit him anyway (progression.md §6) lowers the mark too,
  so a 31-year-old is chasing a slowly falling target. If a rating potential falls below the mark (section 4), the mark
  drops to it.

### 4. Earning it back (feeds progression.md §5)
While a rating is owed:
- **Every growth source on that rating (natural, practice, games) × recovery multiplier = 1.6 + 0.9 × healing ÷ 20**
  (≈ 2.05× at average healing, 2.5× at the best, 1.6× at the worst). That is Rob's "about 2×, faster with high healing".
- **Owed points count as natural room even past his peak.** Without this a 29-year-old, whose natural growth has
  stopped, could only earn points back through practice and games. With it, natural growth works on the owed gap at
  the recovery multiplier until the mark is reached. (Question 3.)
- **While he is out:** no practice or game growth (progression.md §7); natural growth on the owed gap continues.
- **Targets** (tune in the soak): an average healer aged 25 gets ~75 % of a Serious loss back by the end of the next
  season and nearly all of it within two; a poor healer aged 31 gets about half back before decline wins.
- When every owed rating reaches its mark, the label leaves **Recovering from injury**.

### 5. Concussions (the only mental damage)
- Counted in a **rolling 3-season window**.
- **1st:** no rating loss.
- **2nd:** anticipation and play recognition −1 to −2 (owed, as section 3).
- **3rd and later:** −2 to −4, and a potential-loss roll (section 6) at 25 %, then 40 %; from the 3rd, a retirement
  consideration (02 #13) and a story hook (05 L7).
- Healing protects as in section 3; age does not change concussion losses.

### 6. Potential loss (permanent)
One roll per Serious-or-worse injury:
- **Chance** = tier base (5 / 25 / 50 %) × type's potential factor × **healing** (1.5 − healing ÷ 20: 1.5 → 0.5) ×
  **repeat** (×1.5 if the same body part was Serious+ in the last 3 seasons)
  × **physios** (1.1 − 0.2 × Treatment ÷ 20). Cap 90 %.
- **If it hits:** each primary rating's **potential** −1 to −3 (Serious), −2 to −5 (Severe), −3 to −8 (Major);
  secondary half.
- **Hard potentials** (size/strength/power, speed/movement): if the new potential is below the current rating, the
  current rating drops to it (that part is gone for good). **Soft potentials** (technical, mental): the +3 study margin
  (progression.md §2) now counts from the new potential.
- **Overall potential** recalculates from the rating potentials (progression.md §2); his scouted band moves only as fog
  allows (section 8).

### 7. Other lasting effects (kept from today)
- **Cliff age:** a **Severe or Major** injury has a **chance** to bring his cliff age forward a year (placeholder: Severe
  20 %, Major 40 %, × the healing factor), at most twice in a career (02 2b). This replaces today's threshold, which
  fires on every injury that reaches `apply_injury`.
- **Rushed returns** (back before the head athletic trainer cleared him): **no extra potential risk** (Rob); they raise
  the re-injury chance (×1.5 in the re-injury window, placeholder), and repeated injuries hurt his growth through
  the normal rules.
- **Lost season:** a season with no games because of injury uses today's `missedSeasonMultiplier` on decline
  (progression.md §6).
- **Re-injury window:** today's 4 weeks × 3 on the same part; Major injuries 8 weeks.
- **Rust** builds while he's out (#32).

### 7b. Proneness and healing change over a career (consistency Q11, added 2026-11-19)
Hidden traits on 1–20 (Rob 2026-11-19). Placeholders:
- **Injury proneness** +1 after each Severe or Major injury (at most +3 in a career from injuries) and **+1 from
  about 28, then +1 for every 3 years** (Rob: a bit earlier than 30). **Needs tuning.**
- **Healing** −1 for every 3 years past 30.
- Hidden as always; your doctor's read of them (02 fog) may notice ("his body is starting to break down").

### 7c. Playing through an injury (04 #19; added 2026-11-19, Rob)
**Today:** the code decides on its own (a starter with an injury of 1 game or less plays if his resilience and
competitiveness average 12+); he is listed Questionable, practises Limited (#22), and each game played hurt has a 20 %
chance to add 1–3 games. He plays as if healthy. **Changes:**
- **Eligibility:** **Minor** injuries freely; **Moderate** only when the doctor clears him as "can play, limited";
  **Serious and worse never.**
- **The playing-hurt dip** (temporary, gone when healed; placeholders): the injury's primary ratings −4 (Minor) or −8
  (Moderate), secondary half. **Toughness softens it** (× (1.25 − 0.75 × toughness ÷ 99): a very tough player loses
  about half). A back with a sprained ankle loses burst; a QB with a sore shoulder loses arm.
- **Aggravation** per game played hurt: 20 % (Minor) or 35 % (Moderate), adding 1–3 games; it can push the injury up a
  tier (§1), with that tier's losses and potential roll. Higher with heavy snaps and low energy (#32).
- **Willingness** = toughness, resilience and competitiveness (1–20 traits and the toughness rating scaled), nudged
  by mood (a happy player is more willing, #6).
- **The call is yours at the Saturday stop:** the doctor's recommendation, the player's wish ("wants to play" / "would
  rather sit"), and three choices: **Play · Play, limited snaps** (#12's snap-limit tag) · **Sit**. Delegated, the head
  coach decides under your policy (e.g. "only play hurt in must-win games", "never with Moderate injuries"). Sitting a
  player who wants to play, or playing one who wanted to sit, is a mood reason by personality (05).
- **What you see:** "Playing through: high ankle sprain" on the player and the depth chart; the rating's Why? lists it
  as a temporary effect by sign (#30); the injury report lists him Questionable (04 P3).
- **AI teams:** same rules; a win-now GM in December plays hurt players more often (#9).

### 8. Fog: what your staff know
- **The injury** (type, tier, time out) is public on the injury report; the length is the doctor's range (04 #17).
- **The loss:** your doctor's estimate in words: "should be back to full speed by next season", "may have lost a step".
  Its accuracy follows his **Diagnosis**; a weak doctor can be wrong both ways.
- **Your rating bands reopen** on the affected ratings by #25 §2's rule (to ±3, narrowing again at the normal weekly
  rate from his return to practice), so you can't read the exact loss off the screen. _(Consistency review: was "+2
  width until two Full practice weeks"; aligned with #25, which owns bands.)_
- **Potential loss is never shown as a number, but the notes matter** (Rob): when it happens, your doctor adds a note
  ("may have lost a step", "never quite the same after the knee") with a confidence meter; the chance he notices and
  gets it right follows his Diagnosis (placeholder: 85 % for a top doctor, 50 % for a weak one, with a small chance of a
  false alarm on a player who lost nothing). Scouts may add their own notes after watching him back on the field. Your
  potential band shifts as your staff re-judge him.
- **Other teams** see the injury history (public) and judge the rest through their own medical staff at a physical
  (02 fog pass: the medical team judges proneness, severity and healing at combine medicals and free-agent physicals).

### 9. Prospects with injuries (Rob 2026-11-19)
Some prospects arrive at the draft injured or with an injury history, rolled when the class is generated (#2 step 6).
| Kind | Share of a class (placeholder) | What he carries |
|---|---|---|
| **Current injury** (e.g. a torn knee ligament in his final college season) | ~2 % | The remaining time out (he may miss camp or part of his rookie year), its owed loss (§3) and the potential roll already made (§6) |
| **Injury history** (Serious college injuries) | ~6 % | Higher injury proneness (+1 to +3), sometimes a small loss already taken |
| **Concussion history** | ~1 % | Counts toward his concussion window (§5) |

- **No special draft penalty.** The injury itself (what and when) is public; what it did to him isn't. An injured
  prospect simply gets the **lowest certainty**: the widest, slowest-narrowing bands on **both overall and potential**
  (#2 §11 projection difficulty), so every team, AI included, has to guess. Some go early, some late, by each board's
  read and GM taste (#9).
- **After the draft:** he may start on the physically-unable-to-perform list or miss camp and early-season time by his
  injury; he joins with his owed loss, rehab (#22), the label **Recovering from injury**, and the normal comeback (§4).
- **Soak (#21):** injured prospects' careers against healthy ones drafted at the same value.

## What you see
- **Development label** "Recovering from injury" while anything is owed (progression.md §10).
- **Player page → Development and health** (09 6a), medical block: injury history (type, tier word, games missed),
  and per affected rating **before → now** as fogged numbers with the confidence meter, plus "Regained: about half"
  in words. The doctor's outlook line.
- **Monday recap** injuries list the tier word beside the doctor's expected time out.
- **End-of-season development report:** "Who lost ground to injury, and who got it back."
- **Front Office Handbook:** injury tiers, what healing does, why rushing a player back is a risk.

## AI teams
- Same rules for every player.
- AI decisions read their own fogged medical view: the AI valuation (#9) discounts a player by his injury history and
  its doctor's outlook; AI teams don't rush returns against their trainer's advice unless the season is on the line
  (a win-now AI GM in December).

## Interactions
- **progression.md §5, §7:** recovery multiplier and owed room inside the weekly step; rating potentials → overall
  potential.
- **#32:** fatigue, wear and energy raise injury chance and length; rust after return.
- **#22:** rehab type, DNP / Limited while injured; owed points regained through normal practice lists.
- **#28:** practice reports re-narrow the reopened bands.
- **04 #19 playing hurt:** §7c (eligibility, the dip, aggravation, your Friday call).
- **02 #13 retirement:** Major injuries and repeated concussions raise retirement chance.
- **#9 AI valuation, #20 / #21 soaks.**

## Soak checks
- Injuries per team per season by tier and type; position mix (genre review 9.2: not mostly linemen, not mostly
  simmed games).
- Share of Serious+ injuries that cut potential (target ~10–20 % overall; Major ~50 %).
- **League physical ratings don't drift down** (Rob: every physical rating, not just speed): the mean of each
  physical rating by position over 20 seasons stays flat; share of players still owed a physical rating a season after
  an injury; flag any position whose physical ratings fall season on season.
- Injuries per team per season by type and tier against the research (about 100 a team counting no-game injuries;
  hamstring the most common; ACL about 2 a team a season or fewer).
- Average overall drop at the injury and share back to the mark after 1 and 2 seasons, by age band and healing.
- Busts caused by injury vs scouting vs performance (progression.md §12).
- Concussion: players with 3+ in a window per season (rare); concussion retirements (very rare).

## Build notes
- **health.json:** `injuryTypes` (part, games range, draw weight, primary, secondary, potential factor) replace
  `bodyParts`; tier thresholds by games out; re-injury weeks per tier. The sim picks the type from contact later.
- **development.json `injury`:** loss ranges by tier, healing / age / physio / facility factors, recovery multiplier
  (1.6 + 0.9 × healing ÷ 20), potential-loss bases and factors, concussion window and table, role-weight floor (0.3). Drop
  `lossPerSeverity`, `healingProtection`, `potentialShare`.
- **Player:** per-rating **pre-injury marks** (rating index → mark); concussion dates; rushed-return flag on the injury.
- **Code:** `apply_injury` → loss + marks + potential roll on per-rating potentials; weekly step applies the recovery
  multiplier and owed room; cliff-age threshold by tier; Recovering label from marks.

## Questions for Rob
1. **"Serious" starts at 4 games out** (today ≈ 7)? _Recommend yes; 2–3-game injuries cost only rust._
2. Replace the six body parts with **~18 injury types**, each with primary and secondary ratings? _Recommend yes._
3. **Owed points count as natural room even past his peak**, so older players can earn points back without practice
   alone? _Recommend yes; otherwise a 30-year-old's loss is effectively permanent, which isn't Rob's rule._
4. The **pre-injury mark declines with age** (he chases what he'd have been, not what he was)? _Recommend yes._
5. **Concussions:** no loss for the first in 3 seasons, losses from the second, potential risk from the third?
   _Recommend yes._
6. Rushed returns: **answered (Rob): no potential effect; they raise re-injury risk**, and repeated injuries hurt growth.
7. Cliff age forward a year only for **Severe and Major** injuries, at most twice a career? _Recommend yes (fixes
   today's every-injury trigger)._
8. **Bands reopen** on injured ratings by #25's rule (±3, then the normal weekly narrowing from his return)?
   _Recommend yes._
9. **Consistency:** hidden traits on #27's 1–20 scale: this proposal was written on today's 1–99 code scale; the
   review converted the three healing formulas to ÷ 20 (shown in the text). If Rob keeps 1–99 (#27 Q1), revert.
   _Recommend: 1–20._
10. **Consistency:** band reopening after an injury was defined twice (here: +2 width until two Full practice weeks;
   #25: reopen to ±3, then the normal weekly narrowing from his return). §8 now follows #25, which owns bands.
   _Recommend: #25's rule; changed here._
11. **Consistency:** #27 says injury proneness rises after serious injuries and with age, and healing falls with age,
   "owned by #33", but this proposal has no such rule. _Recommend: add it here at build (small steps, placeholders),
   rather than #27 marking both fixed._
12. Prospects with injuries: **answered (Rob):** no slide mechanic; lowest certainty on overall and potential; may miss
    camp or rookie-year time.
13. Proneness and healing (§7b): **answered (Rob):** proneness rises from about 28, then as listed; to tune.

**Also answered 2026-11-19:** Q3 yes · Q4 yes, with a soak check that speed doesn't drift down league-wide · Q5 yes ·
Q7 a chance, not certain · Q8 yes · potential-loss chances 5 / 25 / 50 % · injury rust from Moderate.
**Open:** Q1 tier lines and Q2 the injury list (§2, rebuilt from the research) for Rob's look.
14. **Playing through injuries (§7c, Rob 2026-11-19):** Minor freely, Moderate when cleared; a temporary dip softened by
    toughness; higher aggravation for Moderate; your call on Friday (Play / limited snaps / Sit). _Approved in chat._

## Addition: nagging injuries (Rob 2026-11-22, approved)
some Minor and Moderate injuries of the lingering kinds (low and high ankle
sprain, turf toe, plantar fascia, hamstring, quad, groin and calf strains, hip pointer, core muscle, AC joint, back
strain, ribs, knee bruise, MCL sprain, hand and wrist) **are rolled as nagging when they happen**: a chance
(placeholder 30 %) raised by his injury proneness and lowered by his healing. **Each game he plays on a nagging
injury: a 50 % chance (placeholder) of adding one week** to his recovery; no cap. This is **separate from
aggravation**: aggravation is a setback into a re-injury or a new, bigger injury; nagging only makes it linger.
**Shown:** a "Nagging" tag on the injury (Day to day tab, player page, doctor's report); **no odds shown**; after the
first extension the doctor notes "may keep nagging until you rest him". AI teams decide on the same information.

Soak checks (placeholders): nagging injuries are a minority of Minor and Moderate injuries; players played through a
nagging injury miss more total time than those rested at once, on average.
**No endless loops (Rob 2026-11-22):** soak aggravation and nagging together: no player stuck injured indefinitely by
repeated extensions and setbacks while played through (check the longest Minor / Moderate spells and how often a
nagging injury turns into an aggravation); if loops appear, tune the chances, not a hard cap.
