# #19 Joint practices in camp — proposal

_Status: **approved by Rob 2026-11-19** (you own booking, host at most one, softer evaluation credit; #22's joint-
practice session). Group 2 of the implementation order. Folded into 00 §10, 08 I2 and 09 Seg 4. Every number is a
placeholder to tune. Body updated to the answers 2026-12-03 (proposal review)._

## What exists today
- **Backlog #19 (00, Practice):** "Joint practices in camp." Nothing else in the design docs.
- **Research (fm26-systems-review.md, gap #23 and ranked item 9):** the pro analogue of pre-season friendlies: pick 0–2
  joint-practice partners; development and rust relief without game risk; scouting % on their roster; fight or injury
  story events; fatigue cost; delegable. Rated Medium value, Low–Medium cost.
- **Genre review §10.2:** practice fights between rival players (small injury risk, bond or grudge, leak, discipline).
- **What it plugs into:** camp rules (04 T3: one padded practice a day; 09 Seg 4 camp and preseason; #22 types), %
  scouted (03 #8: "playing a team scouts part of its roster"), coach relationships (09 5h), preseason as a self-scouting
  tool before cuts (00 §1), travel (01 #13a), the storyteller (05 L7).
- **Code:** none. Camp is a single end-of-camp lump in practice.cpp (`training_camp_end`), which #22 replaces with
  slot-by-slot camp practice.

## Principles
1. **A camp decision with a real trade-off:** better looks for your starters and your bubble players, and a read on
   another roster, against fatigue, injury risk and the chance of a fight.
2. **Not a growth shortcut:** a joint session trains exactly like full pads (#22: full pads stays the best practice);
   the gains are evaluation, scouting and sharpness without game snaps.
3. **Both teams agree** and both get the same benefits: the AI uses the same rules.
4. **Light to run:** one choice at camp opening, delegable, no new screens beyond a panel.

## The design

### 1. What a joint practice is
- **A "Full pads · Joint practice" session (#22, approved):** available only in a joint-practice week; a scrimmage
  against another team with **growth ×1.1 and injury ×1.1**, install 0.4 (you don't show your real game plan to a
  rival).
- **Held over 2 days** with one partner (two joint slots, one a day: camp's one-padded-a-day rule, 04 T3). Usually the
  week of a preseason game against that team, but any camp week works.
- **Limit (rules data):** up to **2 partners, 2 days each** per camp; **you can host at most one**, so with two
  partners you host one and travel to the other (Rob 2026-11-19). No joint practices in the regular season.

### 2. Benefits
| For | Effect |
|---|---|
| **Your own players** | a joint session gives **a little more** than a normal padded session for the practice-report reader (#28): exposure ×1.25 for that session (placeholder; was "two weeks", softened by Rob 2026-11-19). Unfamiliar opponents show a bit more; position-battle and bubble reads sharpen slightly |
| **Their players** | **% scouted** on the partner's players who practised, kept modest: +4 for starters, +6 for depth players over the two days (the ones you might claim at cut-down), × your practice-reports reader's judging (03 #8 sources) |
| **Starters' sharpness** | rust relief and full-pads training without game snaps: a team can rest starters in that week's preseason game at little cost (the real reason teams hold them) |
| **Tendencies** | none: both sides run vanilla installs; nothing is logged for tendency reading (04 P7) |

### 3. Costs and risks
- **Fatigue and injury** as the type's numbers (#22, #32), a little above full pads.
- **Travel** for the visiting team: the tier's fatigue load (#32) and its cost from the travel budget (06 O3); hosts pay
  nothing. Partners further than the **national** tier are refused (no transatlantic joint practices).
- **Fights:** each joint slot rolls a scuffle chance =
  0.10 + 0.02 × (average **dirtiness** of both rosters' starters − 10.5) ÷ 2 (1–20 scale, #27) + 0.03 if the teams are division rivals,
  × (1.2 − 0.4 × both head coaches' average **Influence** ÷ 20). A scuffle: one or two named players, a small chance of
  a Minor injury, a mood reason, possible discipline under your code of conduct (05 L8), and a **story hook**
  (news and discipline only: no cross-team grudge or respect tie, #5 §7 and its note on #19). A **brawl** (1 in 5 scuffles) ends that day's session early and makes the news.
- **Information is mutual:** the partner scouts your roster by the same rule.

### 4. Arranging it
- **When:** a to-do item at **camp opening** (09 Seg 4) — "Joint practices: the head coach suggests hosting Kansas City
  for 2 days before preseason week 2" — with Accept / Change / None / Delegate (to the head coach).
- **Who owns it:** **you**, by default (Rob 2026-11-19); **delegable to the head coach** (08 I2 gains the line). The
  practice-running duty holders schedule the sessions (#22). Delegation never books a partner the team will meet in week 1, never a transatlantic
  trip, never a division rival when tension is high.
- **Choosing partners:** the list shows teams within the national travel tier, preseason opponents first, with each
  head coach's **relationship** to yours (09 5h: liked, neutral, won't work with). A head coach who won't work with yours
  always declines.
- **AI acceptance:** yes when not already full, within the travel tier, and the coaches aren't hostile; slightly more
  likely if the coaches like each other or share a coaching tree; division rivals accept less often.
- **Host or visit:** each team hosts at most one joint practice a camp; the team asking proposes who hosts, within that
  rule; hosts lose nothing; visitors travel.

## What you see
- **Camp screen** (Offseason → training camp, 09 Seg 4): a **Joint practices** panel: booked partners, dates, host or
  visit, the head coach's suggestion, Accept / Change. In **Team → Practice and training**, joint slots appear in the
  week grid as their type.
- **After each joint day:** a one-line summary in the next-day to-do roll-up: standouts (by your coaches' reads),
  injuries, any scuffle; "Kansas City's roster: 18 players better scouted". Brawls as news (08 8.6).
- **Partner players** show the raised % scouted with the confidence meter, and "Seen in joint practice" as the source in
  the Why? panel.

## AI teams
Every AI head coach books 0–2 partners by the same rules: teams whose head coaches score high on Game preparation and
like their partner book more; teams with many bubble decisions or a new scheme to evaluate book more. AI teams then rest
more starters in that preseason game.

## Interactions
- **#22:** type 3, camp limits, participation (injured players DNP).
- **#28:** ×1.25 exposure for that session for your players' practice reports; **03 #8 / 00 §8:** % scouted on the partner.
- **#32:** fatigue, wear, rust; travel load.
- **#5 relationships, 05 L7–L8:** scuffles as story hooks, discipline.
- **09 5h coach relationships:** who agrees.
- **06 O3 travel budget.**

## Soak checks
- Share of AI teams holding joint practices (target ~40–60 %, near the real share).
- Camp injuries with and without joint practices (small difference).
- Scuffles per camp league-wide (a few) and brawls (0–2).
- Bubble-player cut accuracy for teams that held them (slightly better).

## Build notes
- **Rules `practice`:** `jointPartnersMax` 2, `jointDaysPerPartner` 2, `jointMaxTravelTier` "national".
- **practice.json:** joint type (#22); fight chance terms; scouting gains; evaluation exposure ×1.25 per joint session.
- **Code:** booking at camp opening (user and AI), mutual acceptance, slots placed in both teams' camp weeks, scouting
  and evaluation credit after each slot, scuffle roll → mood reason, discipline hook, news item.

## Questions for Rob
**Answered 2026-11-19:** Q1 up to 2 partners, 2 days each, **host at most one** · Q2 #22's joint session (growth and
injury ×1.1) · Q5 **you own it**, delegable to the head coach · evaluation credit softened (×1.25 for the session),
partner scouting modest (+4 / +6).
Q3 no transatlantic or beyond-national partners: **yes** · Q4 scuffles as story hooks, brawls end the session: **yes**
· Q6 hidden traits 1–20: **yes** · Q8 booking joins 08 I2: **yes** · **Q7 (Rob): joint practices are a great place to
create relationships across teams** — no cross-team ties are built now; **#5 (player relationships) should build this**
(noted there), subject to its Nemesis-patent check.
