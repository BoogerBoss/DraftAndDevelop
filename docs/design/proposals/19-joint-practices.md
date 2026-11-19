# #19 Joint practices in camp — proposal

_Status: proposal for Rob's review (2026-11-18). Group 2 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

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
- **Practice type 3 in #22:** padded, live, 120 field minutes, fatigue 0.16, injury weight 1.15, rust −0.5, the full-pads
  training list, install 0.4 (you don't show your real game plan to a rival).
- **Held over 2 days** with one partner (two joint slots, one a day: camp's one-padded-a-day rule, 04 T3). Usually the
  week of a preseason game against that team, but any camp week works.
- **Limit (rules data):** up to **2 partners, 2 days each** per camp. No joint practices in the regular season.

### 2. Benefits
| For | Effect |
|---|---|
| **Your own players** | each joint slot counts as **two weeks of evaluation** for the practice-report readers (#28): facing unfamiliar opponents shows more than another day against your own scout team. Position battles and roster-bubble reads sharpen |
| **Their players** | **% scouted** on the partner's players who practised: +8 for starters, +12 for depth players (the ones you might claim at cut-down), × your pro scouts' and coaches' judging (03 #8 sources) |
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
- **When:** a to-do item at **camp opening** (09 Seg 4) — "Joint practices: the head coach suggests 2 days with
  Kansas City before preseason week 2" — with Accept / Change / None / Delegate.
- **Who owns it:** the **head coach** (a new default owner to add to 08 I2's list; 08 I2's "practice plan → head
  coach" line is stale, #22 Q9; the running-practice duty holders schedule the slots, #22). Delegation never books a partner the team will meet in week 1, never a transatlantic
  trip, never a division rival when tension is high.
- **Choosing partners:** the list shows teams within the national travel tier, preseason opponents first, with each
  head coach's **relationship** to yours (09 5h: liked, neutral, won't work with). A head coach who won't work with yours
  always declines.
- **AI acceptance:** yes when not already full, within the travel tier, and the coaches aren't hostile; slightly more
  likely if the coaches like each other or share a coaching tree; division rivals accept less often.
- **Host or visit:** the team asking chooses; hosts lose nothing; visitors travel.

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
- **#28:** extra evaluation weeks for your players; **03 #8 / 00 §8:** % scouted on the partner.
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
- **practice.json:** joint type (#22); fight chance terms; scouting gains; evaluation weeks per joint slot.
- **Code:** booking at camp opening (user and AI), mutual acceptance, slots placed in both teams' camp weeks, scouting
  and evaluation credit after each slot, scuffle roll → mood reason, discipline hook, news item.

## Questions for Rob
1. **Up to 2 partners, 2 days each**, camp only? _Recommend yes (matches real practice; enough to matter)._
2. Joint practice **trains exactly like full pads**, its value being evaluation, scouting and rest for preseason games?
   _Recommend yes, so full pads stays the best practice._
3. **No transatlantic or beyond-national-tier** partners? _Recommend yes._
4. **Scuffles** as story hooks, with brawls ending the session? _Recommend yes; small and rare._
5. Owned by the **head coach** by default, booked at camp opening as one to-do item? _Recommend yes._
6. **Consistency:** hidden traits on #27's 1–20 scale: this proposal was written on today's 1–99 code scale; the
   review converted the scuffle chance's dirtiness term to ÷ 20 (shown in the text). If Rob keeps 1–99 (#27 Q1),
   revert. _Recommend: 1–20._
7. **Consistency:** scuffles no longer create cross-team grudge or respect ties: #5 §7 keeps ties within teams to
   stay clear of the Nemesis patent, and #5 recommends exactly this for joint practices. They stay news, mood and
   discipline. _Recommend: yes; changed here._
8. **Consistency:** the head coach's ownership no longer cites 08 I2 (its "practice plan → head coach" is stale, #22
   Q9); booking joint practices is a new default owner for 08 I2's list. _Recommend: yes._
