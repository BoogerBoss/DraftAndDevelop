# #29 Sponsors — proposal

_Status: **replaced** by #49 B7, one sponsor choice a season (Rob 2026-11-26: "less overly complex"). Kept as a record only. Earlier: **folded into #49 Budget and club finance** (Rob 2026-11-26: "I don't think this should be its own
section"). Kept as the starting point for #49's sponsor part; its open questions are answered there. Written
2026-11-18, refreshed 2026-11-26. Group 9 of the implementation
order. Not current until approved. The Refresh overrides the older sections where they differ. Every number is a
placeholder to tune._

## Refresh (2026-11-26)
**Approved since 2026-11-18 that this builds on:** #13 staff loop, #15 owner model, #22 practice, #24 wording, #41
approval groups, #63 rumours, #66 dropped (you decide unless you delegate), #87 room measures, #95 coach tendencies.

**P1. Already settled** (old questions drop):
- **Q10 the offer label:** #24 agreed (Fans like it · Mixed · Fans won't like it for an offer; the fans' standing uses
  #24's attitude ladder as one "Fans" value).
- **Q8 stage 7:** the stages became the implementation groups; this is group 9 (after #49 budget, which sponsors' money
  feeds).
- **The 09 "Hidden when Off" line:** 00 wins, the Business section shows greyed out.

**P2. The owner (#15, approved).** "Conduct and culture" is now **Culture**. A pride owner selling the city's name
costs standing in **Culture**; a profit owner counts the money in **Money**. Winning outweighs everything (#15), so a
naming deal is a small nudge, never a firing matter. His money limits went to #49; sponsor income is revenue there.

**P3. Morale, not mood** (#13 S1). Appearances add a short **morale** reason by the player's media trait (+ for high,
− for low), as §4 says. No tie with you is touched.

**P4. Odds, not rules** (Rob's rule). §6's counter: "a second push loses it" becomes **odds**: each counter has a chance
to succeed (his fit with you, the director's negotiation) and a chance the sponsor walks; a second counter has lower
odds and a higher walk chance.

**P5. Drop the "Rainmaker" trait** (§7). The director's existing ratings already set offers (relationships), value
(negotiation) and scheduling (organisation); #35 owns any new traits. Simpler, and no new trait.

**P6. Rumours and news** (#63, #55): sponsor exits and scandals are public news; a sponsor thinking of leaving reaches
you only through real sources.

**P7. Delegation** (#66's rule): you decide everything unless you hand sponsors to the marketing director, which is the
**default** (08 I2), with "keep our local stadium name" on.

**P8. Still open:** #17 cap changes isn't approved, so old Q11 stays as a rule to apply if #17 lands as drafted.

### Questions (refreshed; these replace the old list at the end)
1. **Slots:** stadium naming, training-centre naming, a jersey patch (a league rule, on by default) and up to 8
   category partners? _Recommend yes._
2. **Obligations cost team time** (in season the third practice slot on allowed days, in the offseason a programme
   slot; never the day off), coach appearances cost workload, and hospitality seats cost suite revenue? _Recommend yes._
3. **No owner veto** on selling a local stadium name: his stance shows as a word, and he reacts through Culture (pride)
   or Money (profit)? _Recommend yes._
4. **A lore pass:** a local fallback name for each of the 10 sponsor-named stadiums, and a new name for "Brazos
   Petroleum" (an exact real-name clash)? _Recommend yes._
5. **Business layer Off:** deals freeze (money in the fixed budget, no obligations, no renames)? _Recommend yes._
6. **Casino and gaming** as the main family-fan negative category, and no tobacco or similar? _Recommend yes._
7. **Counters by odds** (P4) and **no Rainmaker trait** (P5)? _Recommend yes._

## What exists today

### In the docs
- **Sponsors are in** (Rob 2026-11-18), **designed with staff and marketing** (00 §14 Revenue; 06 #15; backlog
  #29, placed beside the owner model #15).
- **06 #15:** obligations may cost something (e.g. practice time). **Sponsors can move the fan base positively or
  negatively** (a popular local brand vs an unpopular one). **Stadium naming rights** (agreed 2026-11-16): sponsor
  stadium names change when deals end; you or the business staff can **sell naming rights even on a local-name
  stadium** (revenue vs fan unhappiness).
- **01 B3 / 00 §1 (01 C14):** local stadium names are permanent; sponsor names use **fictional companies** (checked
  against real ones). 10 of the 32 stadiums carry sponsor names today: Northway Air Centre, Cuyahoga Steel
  Field, Tidewell Insurance Stadium, Kessler Motoren Arena, Halvorsen Motors Dome, Heartland Grain Stadium, Aurelian
  Casino Dome, Brazos Petroleum Stadium, Starfall Pictures Stadium, Quantix Field.
- **06 O5:** sponsors are a revenue lever: money vs obligations and fan reaction; naming rights.
- **06 O8:** offers with **value, length, obligations** (e.g. appearances cost practice time) and **fan reaction**;
  **a good marketing and sales director brings better offers**.
- **06 O6, U2:** partnerships (sponsors, naming rights) sit with the **marketing and sales director** (relationships,
  negotiation, organisation). Every business staffer has one strength and one drawback (since #163 every person carries the business traits; business jobs read them).
- **08 I2:** the default owner of "sponsors, naming rights" is the marketing and sales director.
- **Business layer (06 U7; 09 7a; 00 §14):** **Off / Delegate / Full, switchable any time**. When Off, **the
  Business section still shows with the off parts greyed out** (Rob 2026-11-18). Delegate runs through the normal
  delegation system.
- **06 version-1 scope:** "Sponsors and naming-rights deals" are **Later, stage 6 → 7**.
- **Practice rules (09 Seg 2):** the weekly day off may only hold injured players' treatment and QB coaches'
  meetings, so **sponsor work can't be required on the day off**. It has to use team time, which is why 06 O8 says
  appearances cost practice time. The third slot holds individual work (00 §10).
- **Research:** sponsors with obligations that cost something (F1 Manager 2024; management-feature-gaps.md §12).
  Sponsor names were checked once (name-collision-check.md §3). "Halcyon Pictures" was a major clash, since replaced
  by Starfall Pictures. **"Brazos Petroleum" is still an exact-name minor clash** with small real Texas operators.
  The to-do research lists "Pricing / sponsor / budget review" as a Decision for the marketing director / CFO
  (todo-delegation-advisors.md).

### In the code
- **`business.cpp` / `business.json` (MG32) have no sponsors.** `BusinessBooks` revenue = tickets, suites,
  concessions, merchandise, TV, playoffs. `projected_revenue` adds a flat `40 × inflation` that no books line
  carries; it looks like a stand-in for other income.
- The marketing and sales director already moves tickets, suites, merchandise and fan growth (`marketing_mult`,
  `perPoint` 0.012 per role-fit point). There are 3 traits per role, picked by a hash of the staffer's id.
- `teams.json` stadiums carry `naming: local | sponsor`. The name is fixed data, so nothing can change it.
- `owner.json` has a parked vision, `naming_rights` ("waits for sponsors", weight 0).
- **Doc conflict:** the 09 sections table says the Business section is "Hidden when the business setting is Off".
  00 §14 and 09 7a (both Rob 2026-11-18) say it always shows, greyed out. 00 wins; the 09 line is stale.

## Principles
1. **Every deal is a trade-off** (06 #18 "no pointless knobs"): money against practice time, player mood, coach
   time and fans. Max money never wins by default.
2. **The marketing and sales director matters.** He brings more offers, better terms and smarter scheduling of
   obligations.
3. **Fans notice.** Who you partner with, and above all selling a local stadium's name, moves fan satisfaction by
   type (06 O7).
4. **Fictional companies only**, generated from invented name parts and checked against a block list. No real
   brands.
5. **No chores.** Offers come in a couple of windows and roll up into one to-do line. Delegation handles the rest
   by policy and never does anything stupid (00 §15).
6. **Same rules for AI teams.** They run as Delegate, with a priority from the owner's motive (business.json).

---

## The design

### 1. Deal slots
Each club sells a fixed set of **slots** (data):

| Slot | Count | Length (years) | Value a season, 2027 $M (placeholder) | Notes |
|---|---|---|---|---|
| **Stadium naming rights** | 1 | 5–15 | 8–30 | Renames the stadium. Selling a local name costs fans (§5). |
| **Training-centre naming** | 1 | 3–6 | 2–6 | The training facility (06 U5) carries the name. Little fan effect. |
| **Jersey patch** | 1 | 2–5 | 5–18 | Only if the league rule allows it (Question 1). Hardcore fans dislike it a little. |
| **Official partners** | up to 8, one per category | 1–3 | 1–6 each | Categories: airline, automotive, bank, beverage, brewery, insurance, telecoms, grocery, healthcare, energy, casino and gaming, tech (data). |

- **Exclusivity:** one partner per category. A naming-rights sponsor blocks its own category in partner slots.
- **Total:** about **$25–90M a season** per club, roughly 4–12 % of revenue. It matters, but it's less than
  tickets.
- **Payment** comes in weekly instalments into a new books line, `sponsorsM`. It counts as revenue, so it flows to
  the budget through the owner's share (06 U6).

### 2. Sponsor companies (generated, fictional)
- **A league-wide pool** is made at league start and saved with the save: about 40 **national** companies, 12
  **international** ones (mostly European and Mexican, for the clubs abroad and international fans), and 4–8
  **local** firms per city.
- **Each company has:** a generated name · industry (one category) · scope (local / national / international) ·
  home city or country · **wealth** (how much it can pay) · **image with each fan type** (−2 … +2 steps; e.g. a
  local grocer +1 with family and core fans, a casino −2 with family fans) · **what it wants** (exposure, winning,
  stars, a family image) · **loyalty** (renewal bias).
- **Names:** `invented stem + industry word` ("Varrow Bank", "Kestline Air", "Tallmere Mutual", "Ondra Telecom",
  "Bellcroft Grocers", "Solvane Energy"; examples only, to check). Local firms may use a **region word from the
  city data**, but only from a reviewed list. "Cuyahoga Steel" shows the clash risk.
  - **Every stem and region word is checked at build** against a block list of real companies, the way
    name-collision-check.md §3 did. The block list ships in the data.
  - **No real brands.**
- **Existing stadium sponsors** (01 B3) join the pool as companies with **running naming deals**, with years left
  staggered 1–12 so they don't all end in one winter (the same idea as the owners' staggered tenure). "Brazos
  Petroleum" needs a new name first (see above).
- Later, not v1: companies grow or fold, and new ones appear.

### 3. Offers
**When:**
- **Main window:** from the owner season review to camp opening (00 §2 offseason order). Every open slot gets
  offers, and deals in their final year get a **renewal offer** from the incumbent.
- **In-season:** only when a slot opens (a sponsor exits, §6) or after a **big moment** (clinching the playoffs, a
  star signing). Then one or two "top-up" offers arrive for an open slot.

**How many:** per open slot, `1 + director relationships term`, so **1–3 offers** (placeholder). A poor director
brings one middling offer; a good one brings three, one of them strong.

**Value per season** = slot base × market × appeal × obligations × director × inflation × noise, where:

| Factor | Range (placeholder) | From |
|---|---|---|
| Market | × 0.6 (market 1) … × 1.35 (market 5) | city data (01 C11–C15) |
| Winning | × 0.85 … × 1.2 | the last two seasons' win share (as `ticket_form`) |
| Fans | × 0.85 … × 1.15 | fan base size and fan confidence (06 O7) |
| Stars | × 1.0 … × 1.12 | players 85+ (as merchandise) |
| Exposure | × 1.0 … × 1.08 | prime-time and international games this season |
| Conduct | × 0.9 … × 1.0 | league incidents last season (05 L8) |
| International fans | × 1.0 … × 1.2 | international sponsors only (06 O7 international type) |
| Director | × (1 + 0.012 × (role fit − 10)) | today's `perPoint`, from the director's **negotiation** |
| Obligations | + per obligation, §4 | — |

- **Lengths** come from the slot table. Each deal has a yearly **escalator of +3 %** (placeholder).
- **Renewals** offer the current value × winning and fans factors × **1.05 loyalty**. A sponsor whose club has
  collapsed may offer less, or nothing.

### 4. Obligations (the costs)
Each offer lists its obligations. More obligations mean more money.

| Obligation | What it costs you | Value bump (placeholder) |
|---|---|---|
| **Offseason player appearances** (N) | One **offseason programme slot** for 1–2 players each. Cheap, since programme work is lighter (00 §10). | +2 % each |
| **In-season player appearances** (N) | Takes **slot 3** on a chosen day for 1–2 players: that slot's session and that day's extra training (#22 §5) are lost for him (progression.md §5b); the individual-training shift is unaffected. Not allowed on the locked day off or the day before a game (09 Seg 2). | +4 % each |
| **Named star** | Your best player must do some of the appearances. If he leaves (trade, release, free agency), the deal's value drops × 0.8 for the years left, or the sponsor may exit. | +8 % |
| **Coach appearances** (N) | **+1 workload** for the head coach that week (00 §7 duties table; over-capacity stretch applies). | +3 % each |
| **Hospitality seats** | A block of premium seats given each home game, so those seats bring no suite revenue (06 O5). | about covers itself + 5 % |
| **Branding** (signage, patch, ads) | Fan reaction only (§5). | — |
| **Performance bonus** | Extra money for playoffs or a winning season. Costs nothing. | paid if met |
| **Morality clause** | The sponsor may exit after a featured player's suspension or a run of league incidents (05 L8). | standard on every deal |

- **Player mood:** appearances use the **media** personality trait (00 §6). High-media players like them (a small
  mood +). Low-media players mind them (a small mood −, a dated mood reason that fades in about 2 weeks, 05 S3).
- **Scheduling:** whoever owns sponsors (the marketing director by default, 08 I2) places appearances. He uses the
  cheapest slots (offseason first, then bye weeks, Monday or Thursday slot 3), picks **willing, healthy players with
  a high media trait**, and avoids young players in their individual-training block. Slots go in the practice
  planner and the calendar as events (09 Home calendar).
- **The planner enforces it:** an appearance can't be placed where it would break a practice limit (00 §10).

### 5. Fan reaction
- **While a deal runs,** each step of the sponsor's image with a fan type moves that type's **satisfaction target**
  by **±1.5 points** (placeholder; `fan_target` in business.cpp). A popular local brand lifts hardcore, core and
  family fans a little. A casino partner costs family fans.
- **Selling a local stadium's name** (06 #15): hardcore −8, core −5, family −2 to their targets (placeholders),
  **fading to a third over 3 seasons** (fans get used to it). The **local-name sponsor's own image** adds or softens
  it: a well-liked local firm hurts less.
- **Stadium name back to local** when a naming deal ends with no successor: +2 hardcore and core for a season.
- **Every offer shows a fan-reaction word: Fans like it · Mixed · Fans won't like it.** The Why? shows the reaction
  by fan type as + or − lines.

### 6. Deals over time
- **Accept, decline or counter once:** ask for **more money (+10 %)**, **one fewer obligation**, or a **different
  length**. The sponsor's answer depends on how much it wants you (its fit) and the director's negotiation rating.
  A counter that fails leaves the original offer on the table this time; a second push loses it.
- **Stadium names:** the stadium's name follows the deal. When a naming deal ends with no successor, the stadium
  goes back to its **local name** (new data: every sponsor-named stadium needs one). The almanac records each
  season's name (00 §16).
- **Exits:**
  - **The sponsor** may exit through the morality clause, the named-star clause, or (later) by folding.
  - **You** may end a deal early by paying **half the remaining value**.
  - Story events (05 L7, pacing applies): a sponsor scandal makes its fan image worse until you end the deal; a
    sponsor in trouble stops paying. Both are v1-optional; the deal mechanics don't need them.

### 7. Staff
| Who | Effect |
|---|---|
| **Marketing and sales director** (owner of the job, 08 I2) | **Relationships:** number of offers. **Negotiation:** value and counter success. **Organisation:** how cheaply he schedules obligations (fewer in-season slots, better player choice). Recommends Accept / Decline / Counter, quality from his ratings (09 6g Suggestions). |
| New trait for him (data) | **"Rainmaker"**: sponsor offers 10 % richer; drawback: ticket demand 3 % lower (placeholders). It joins the 3 existing traits. |
| **PR director** | His `mediaShield` also softens fan-image hits from a sponsor scandal. |
| **President of business operations / CFO** | Folds sponsor income into the forecast and the budget (06 U6). No direct sponsor effect. |
| **Head coach** | Carries coach appearances (workload). His Influence softens low-media players' mood dip (05 L5). |

### 8. The business layer
| Mode | Sponsors |
|---|---|
| **Full** | You decide offers, renewals, counters and naming rights. Appearances are placed by the director unless you move them. |
| **Delegate** | The marketing director runs it under **policies** (08 I2): "keep our local stadium name" (**on by default**), "no in-season appearances", "never use [player]", "no [category]" (e.g. casino and gaming), "minimum value". Modes: Do it / Propose, I approve / Me. He never accepts a deal whose fan cost outweighs its money for your priority (fill seats / balanced / profit). |
| **Off** | The Sponsors screen shows greyed out (00 §14). **Running deals freeze**: same money inside the fixed budget, **no obligations**, no name changes, renewals automatic. Switching back on resumes from the frozen state. |

### 9. The owner
- Sponsor income counts in the owner's **Money** area through the books (#15 §1).
- **Selling a local stadium's name:** a **profit** owner (motive 13–20) counts it as + in Money. A **pride** owner
  (motive 1–8) counts it as − in Conduct and culture ("selling the city's name"). **No veto** (06 principles: "You
  run everything; the owner holds you accountable"). His stance shows as a word on the naming-rights offer: "The
  owner would like this · doesn't mind · won't like this".
- The parked vision **`naming_rights`** switches on (weight about 1.0, needs the business layer, motive 12–20).
  Its metric: a naming deal signed or renewed in the window.

---

## What you see
- **Business → Sponsors**, a new screen in the Business screen row (09 Sections), after Revenue:
  - **Main area: slots table:** slot · sponsor · value a season · years left · obligations (icons + count) · fan
    reaction word · status (Running / Final year / Open / Offers in). Click a row for the deal page: terms,
    payments, obligations used / left, the sponsor's image by fan type (Why?).
  - **Below: Offers**, grouped by slot: sponsor · scope · value · length · obligations · fan reaction · the owner's
    stance (naming rights only) · the director's recommendation · **Accept · Counter · Decline**.
  - **Context column:** Business to-do · the director's suggestion · this season's appearances (used / left, next
    scheduled) · sponsor income this season against the forecast.
  - **Off:** greyed with one line, "Business layer is Off: deals run unchanged, no obligations."
- **To-do (08 I1):** offers **roll up** into one Decision line per window ("4 sponsor offers — director recommends 2;
  decide by camp"). Renewals in a deal's final year get their own line. Delegated work shows one summary line a
  week.
- **Practice planner and calendar:** appearances appear as events in slot 3 ("Sponsor appearance: Okafor —
  Kestline Air"); you can move them within the rules.
- **Revenue screen:** a **Sponsors** line in the books.
- **Stadium:** the team page header and the almanac show the current name. The news reports naming deals (#10).
- **Front Office Handbook → Systems:** a "Sponsors" entry (factors and directions, 09 6f).

## AI teams
- **Same generator, same offers, same obligations.** AI teams run as **Delegate**, with a priority from the owner's
  motive (`priority_for` in business.cpp).
  - **Profit** owners take the richest deals and allow in-season appearances.
  - **Pride and fill-seats** owners avoid negative-image sponsors and **keep local stadium names**.
  - **Balanced** owners sit in between.
- **Local names are sold rarely:** only by profit owners (motive ≥ 14, placeholder) and only for a strong offer.
  Over 20 seasons a few local stadiums change name, and some sponsor stadiums go back to local names.

## Interactions
| System | How |
|---|---|
| **#15 Owner model** | Money area; Conduct and culture for a pride owner selling the name; the `naming_rights` vision. |
| **#22 Practice types and schedule** | Appearances use slot 3 (or a programme slot); the planner's legality checks apply. |
| **Progression (progression.md §5b)** | A lost slot 3 removes that slot's practice or individual-training share for the player that week. |
| **#13 Staff loop** | The marketing director's value is visible in sponsor income; coach appearances add workload. |
| **Mood (05 S3) and personality (02 2b)** | The media trait sets how players take appearances. |
| **Discipline (05 L8)** | Morality clauses; conduct lowers offer values. |
| **Fans (06 O7)** | Satisfaction targets by sponsor image; naming-rights reaction. |
| **#10 League moves and news** | Naming deals, sponsor exits and scandals as news. |
| **#17 Cap changes** | Under #17 the cap grows by year type and TV jumps plus a small **local term** from league-wide local revenue (±1.5 points); team sponsors are local revenue (#17 Interactions). So **an existing save's first season with sponsors must not count them in the local term** (see Build notes). |
| **#24 Wording** | Fan-reaction and owner-stance words. |

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Sponsor income, share of club revenue | 4–12 % |
| Sponsor income, best club / worst club | 2–4 × |
| Slots filled, league-wide | 70–95 % |
| Sponsor-named stadiums (of 32), each season | 8–14 |
| Local stadium names sold, per decade | 0–3 |
| In-season player appearances per club a season | 2–8 |
| Fan confidence change in the first season after selling a local name | −2 to −6 |
| Deals ended early by morality clauses, a season | 0–3 league-wide |

## Build notes
**Data**
- New `data/business/sponsors.json`:
  - slots (count, length range, base value, fan effect), categories, market factors, value factors;
  - obligations (cost, value bump), fan image scale, windows, counter rules, early-exit fee;
  - name generation: invented stems, industry words, reviewed region words, a **block list** of real companies;
  - pool sizes, AI policies by priority.
- `business.json`: the "Rainmaker" trait; `marketing` block gets sponsor terms; drop or relabel the flat 40 in
  `projected_revenue` once sponsors carry real income.
- `teams.json`: a `localName` for every sponsor-named stadium, and the starting naming deal (company, years left).
  This needs a lore pass, plus a new name for "Brazos Petroleum".
- `owner.json`: un-park `naming_rights`.

**Code**
- `LeagueState`: the sponsor pool.
- `BusinessState`: deals (slot, company, value, years, escalator, obligations used / left, clauses) and open
  offers. `BusinessBooks`: `sponsorsM`, counted in `revenue()`.
- `business.cpp`:
  - `sponsor_window` (review → camp) and in-season top-ups;
  - deal accept / counter / exit; weekly payments in `fans_week`;
  - fan image terms in `fan_target`; naming deals rename the stadium for the season (the stadium name becomes
    per-season state, not fixed data);
  - AI policies.
- `practice.cpp`: appearances take slot 3 or a programme slot. `staff.cpp`: coach appearance workload. Mood: a dated
  reason from the media trait.
- Layer Off: freeze deals, no obligations.
- **Cap growth:** the first league year with sponsors (in a save made before them) compares revenue without
  `sponsorsM`, so the cap doesn't jump.
- Export (business file: deals, offers, names by season) and soak (checks above).
- **Stage:** keep 06's version-1 scope: sponsors at **stage 7** after the stage-6 business core.

## Questions for Rob (2026-11-18; replaced by the refreshed list at the top)
1. **Slots:** stadium naming, training-centre naming, a jersey patch and up to 8 category partners, with the jersey
   patch as a league rule (on by default)? _Recommend yes; the patch is a big slot, and a rule lets a Classic league
   switch it off._
2. **Appearances cost team time** (slot 3 in season, a programme slot in the offseason), never the day off, as the
   09 Seg 2 day-off rule requires? _Recommend yes; it's what 06 O8 asks for and stays legal._
3. **No owner veto on selling a local stadium name**; his stance shows as a word and he reacts through standing?
   _Recommend yes; it follows "you run everything, the owner holds you accountable"._
4. **Local fallback names:** add a local name for each sponsor-named stadium (a lore pass), used between deals?
   _Recommend yes; otherwise a stadium has no name when a deal ends._
5. **Business layer Off:** deals freeze (money in the fixed budget, no obligations, no renames)? _Recommend yes._
6. **A casino and gaming category** (Las Vegas already plays in the Aurelian Casino Dome) as the main
   negative-image example for family fans? _Recommend yes; no tobacco or similar._
7. **Delegate default policy "keep our local stadium name" on?** _Recommend yes; delegation never makes the most
   unpopular choice by default._
8. **Stage:** sponsors at stage 7, as 06's version-1 table says? _Recommend yes._
9. **"Brazos Petroleum":** rename it now, since it's an exact-name clash (name-collision-check.md §3)? _Recommend
   yes, in the same lore pass as question 4._
10. **Consistency:** fan-reaction label on offers (Fans like it · Mixed · Fans won't like it): #24 said fan reaction
   uses its attitude ladder. _Recommend: keep this label for offers (#24 now agrees); fans' standing uses #24's
   ladder._
11. **Consistency:** #17 replaces today's cap growth with year types, TV jumps and a small local term; the
   Interactions row now says the first sponsor season must not count in that local term. _Recommend: yes._
