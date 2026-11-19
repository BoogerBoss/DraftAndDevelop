# #33 Injury impact on ratings and potential — proposal

_Status: proposal for Rob's review (2026-11-18). Group 2 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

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
5. **Hidden numbers stay hidden.** You see the injury, the comeback and your doctor's view, never a potential number.

## The design

### 1. Severity tiers
Tiers by **true games out** (the injury's length before treatment; the team sees the doctor's range, 04 #17).
| Tier | Games out | Current-rating loss | Potential-loss chance (base) |
|---|---|---|---|
| **Minor** | 0–1 | none | none |
| **Moderate** | 2–3 | none (rust only, #32) | none |
| **Serious** | 4–8 | yes | 10 % |
| **Severe** | 9–16 | yes, larger | 30 % |
| **Major** (season-ending into next season, e.g. torn ligament, ruptured tendon) | 17+ | yes, largest | 55 % |

"Serious injuries" in Rob's rules = **Serious and above**. Today's line (≈ 7 games) moves down to 4.

### 2. Injury types (data; replace the six body parts)
The sim picks the body part and type from the contact (04 #16); until then the draw uses these weights. **Primary**
ratings take the full loss, **secondary** half.

| Type | Part | Games out | Primary | Secondary | Potential factor |
|---|---|---|---|---|---|
| Ankle sprain | ankle | 0–3 | — | — | — |
| High ankle sprain | ankle | 3–8 | acceleration, agility, change of direction | balance, route running, coverage footwork, block footwork | 0.6 |
| Hamstring strain | thigh | 1–6 | speed, acceleration | deep routes, kick power, get off | 0.5 |
| Groin strain | hip | 1–4 | agility, change of direction | kick power, kick accuracy | 0.4 |
| Knee sprain | knee | 2–8 | agility, change of direction, balance | block footwork, coverage footwork, routes | 0.7 |
| Meniscus | knee | 3–8 | agility, change of direction | acceleration, jumping reach | 0.8 |
| Torn knee ligament | knee | 30–45 | speed, acceleration, agility, change of direction, balance, jumping reach | routes, coverage footwork, flip hips, block footwork, jukes, get off | 1.5 |
| Foot (midfoot, toe) | foot | 2–12 | acceleration, change of direction, balance | get off, release, routes, block footwork | 0.8 |
| Ruptured Achilles | lower leg | 35–50 | speed, acceleration, jumping reach, change of direction | get off, routes, coverage footwork | 2.0 |
| Shoulder sprain | shoulder | 1–6 | strength, hit power | tackling, block power ratings, arm strength (throwing arm) | 0.5 |
| Shoulder dislocation / labrum | shoulder | 6–17 | strength, hit power, arm strength (throwing arm) | tackling, anchor, block power, press, power rush | 1.2 |
| Pectoral tear | chest | 10–17 | strength | block power, anchor, power rush, hit power, press, arm strength | 1.2 |
| Hand / wrist fracture | hand | 1–6 | catching, ball security, hand fighting | press, block technique ratings, short accuracy (throwing hand) | 0.3 |
| Elbow | arm | 1–6 | arm strength (throwing arm) | release speed, deep accuracy | 0.5 |
| Back | back | 1–8 | strength, balance | stamina, anchor, run block power, leg drive | 0.7 |
| Neck | neck | 2–17 | strength, toughness | tackling, hit power | 1.0 |
| Ribs | torso | 1–3 | — | — | — |
| Concussion | head | 0–4 | see section 5 | | |

- "Route running" = short, medium and deep routes; "block footwork / power / technique" = the pass- and run-block
  ratings of that kind; "jukes" = spin, dead leg, jump cut, hurdle, stop and go.
- **Only ratings his role uses lose much**: a rating his role barely weights (02 role weights) takes the loss × 0.3,
  so a guard's knee costs footwork, not routes.
- The exact lists are confirmed at implementation (progression.md §7).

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
- **Chance** = tier base (10 / 30 / 55 %) × type's potential factor × **healing** (1.5 − healing ÷ 20: 1.5 → 0.5) ×
  **repeat** (×1.5 if the same body part was Serious+ in the last 3 seasons) × **rushed return** (×1.3 if he came back
  before the head athletic trainer cleared him, 02 2c) × **physios** (1.1 − 0.2 × Treatment ÷ 20). Cap 90 %.
- **If it hits:** each primary rating's **potential** −1 to −3 (Serious), −2 to −5 (Severe), −3 to −8 (Major);
  secondary half.
- **Hard potentials** (size/strength/power, speed/movement): if the new potential is below the current rating, the
  current rating drops to it (that part is gone for good). **Soft potentials** (technical, mental): the +3 study margin
  (progression.md §2) now counts from the new potential.
- **Overall potential** recalculates from the rating potentials (progression.md §2); his scouted band moves only as fog
  allows (section 8).

### 7. Other lasting effects (kept from today)
- **Cliff age:** a **Severe or Major** injury brings his cliff age forward a year, at most twice in a career (02 2b).
  This replaces today's threshold, which fires on every injury that reaches `apply_injury`.
- **Lost season:** a season with no games because of injury uses today's `missedSeasonMultiplier` on decline
  (progression.md §6).
- **Re-injury window:** today's 4 weeks × 3 on the same part; Major injuries 8 weeks.
- **Rust** builds while he's out (#32).

### 7b. Proneness and healing change over a career (consistency Q11, added 2026-11-19)
Hidden traits on 1–20 (Rob 2026-11-19). Placeholders:
- **Injury proneness** +1 after each Severe or Major injury (at most +3 in a career from injuries) and +1 for every
  3 years past 30.
- **Healing** −1 for every 3 years past 30.
- Hidden as always; your doctor's read of them (02 fog) may notice ("his body is starting to break down").

### 9. Prospects with injuries (Rob 2026-11-19)
Some prospects arrive at the draft injured or with an injury history. Rolled when the class is generated (#2 step 6).
| Kind | Share of a class (placeholder) | What he carries |
|---|---|---|
| **Current injury** (e.g. a torn knee ligament or a ruptured Achilles in his final college season) | ~2 % | The injury's remaining games out (may miss part or all of his rookie year), its owed current-rating loss (§3), and the potential-loss roll already made (§6) |
| **Injury history** (one or more Serious college injuries) | ~6 % | Higher injury proneness (+1 to +3), sometimes a small loss already taken (a lower rating potential on the affected ratings) |
| **Concussion history** | ~1 % | Counts toward his concussion window (§5) |

- **Draft value:** true draft value (fog.json) reads his real outlook; boards read **their** doctor's view, so injured
  prospects slide, and a team with a good medical staff finds steals and avoids busts.
- **Combine and pro-day medicals** (02 fog pass, 03 combine): each team's **team doctor** examines him; his
  **Diagnosis** sets how clearly he sees the injury's outlook and the proneness: a strong doctor reads it close to the
  truth; a weak one may miss a red flag or scare you off a healthy player. Shown as the doctor's words ("knee should be
  fine by camp", "medical red flag: degenerative knee") with a confidence meter. Teams that skip a prospect's medical
  see only the public injury history.
- **Projection difficulty:** a serious college injury makes him harder to project (#2 §11): wider, slower-narrowing
  potential band.
- **After the draft:** he joins with his owed loss and rehab (#22), the label **Recovering from injury**, and the
  normal comeback rules (§4). Rookies are young, so they usually earn most of it back.
- **AI teams** read prospects through their own doctors (§8), so they make medical mistakes too; a win-now GM avoids
  injured prospects more than a rebuilding one (#9).
- **Soak (#21):** share of injured prospects by round, their careers against healthy players drafted at the same
  value, and how often the medical read was wrong by doctor quality.

### 8. Fog: what your staff know
- **The injury** (type, tier, time out) is public on the injury report; the length is the doctor's range (04 #17).
- **The loss:** your doctor's estimate in words: "should be back to full speed by next season", "may have lost a step".
  Its accuracy follows his **Diagnosis**; a weak doctor can be wrong both ways.
- **Your rating bands reopen** on the affected ratings by #25 §2's rule (to ±3, narrowing again at the normal weekly
  rate from his return to practice), so you can't read the exact loss off the screen. _(Consistency review: was "+2
  width until two Full practice weeks"; aligned with #25, which owns bands.)_
- **Potential loss is never shown as a number.** If it happened, scouts and the doctor may add a note ("never quite the
  same after the knee"), sometimes wrongly; your potential band shifts only as your staff re-judge him.
- **Other teams** see the injury history (public) and judge the rest through their own medical staff at a physical
  (02 fog pass: the medical team judges proneness, severity and healing at combine medicals and free-agent physicals).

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
- **04 #19 playing hurt:** aggravation adds games and can push an injury into a higher tier (with its losses).
- **02 #13 retirement:** Major injuries and repeated concussions raise retirement chance.
- **#9 AI valuation, #20 / #21 soaks.**

## Soak checks
- Injuries per team per season by tier and type; position mix (genre review 9.2: not mostly linemen, not mostly
  simmed games).
- Share of Serious+ injuries that cut potential (target ~15–25 % overall; Major ~50 %).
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
6. **Rushed returns** raise the potential-loss chance (×1.3)? _Recommend yes; it gives the trainer's advice teeth._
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
12. **Prospects with injuries (§9, Rob 2026-11-19):** about 2 % of a class arrive injured, 6 % with an injury
    history, 1 % with concussions; read through each team's doctor at the combine medicals? _Recommend yes._
13. **Proneness and healing over a career (§7b):** small steps as listed, answering Q11? _Recommend yes._
