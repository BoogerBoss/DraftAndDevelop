# #07 Promises with conditions — proposal

_Status: proposal for Rob's review (2026-11-18), **refreshed 2026-11-23**: the "Refresh" section below fits it to
what's been approved since (#40's internal-only promises, #45's contract roles, #5 relationships, #87 room measures,
#88 talks) and **overrides the older sections where they differ**. Group 7. Not current until approved._

## Refresh (2026-11-23)
**R1. Internal only (Rob 2026-11-21, #40).** A promise is between you and the player, never public (his agent may
still leak it, #42). **Trade tags** (Untouchable, Not for sale, Listening, For sale) are messages to other GMs only.
**Roles offered in contract talks are #45's lever** (a role in the contract, −15 on his tie with you if not kept), not
a promise; promises cover everything outside the contract.

**R2. The old tags (03 R2), reviewed:**
| Old tag | Becomes |
|---|---|
| Day 1 starter | a **Start** promise |
| Future starter | **Start next season**, or **Start when X leaves** (a succession promise, shown on #11's future chart) |
| Franchise player, Cornerstone | dropped as tags; a **No trade** promise and/or **Extension talks**; telling him he's valued stays a talk (#88, the built "Told he's a cornerstone" morale reason) |
| Developing, Bridge | dropped (descriptions, not commitments) |
| Veteran leader | dropped (voices come from standing, #87) |

**R3. Commitments (revised list):** Start · Role (a position or job outside the contract, e.g. move to LT) · Snap
share · Start next season · Start when X leaves · Extension talks · Extension · No trade · Keep a teammate (#5 friend).

**R4. Start promises judged over a window, not game by game (Rob 2026-11-21, #12):** kept when he starts about **85 %**
(placeholder) of the games he's **available** for across the window. **Excused, never counted as benching:** injury,
a snap limit after injury, a suspension, rest after the team clinches, the 4th quarter of a blowout. **Telling him
first** (a one-on-one, #88) makes a rest land as nothing; not telling him costs a small grumble for big egos and
players in a contract year (a morale reason, never a break).

**R5. What keeping and breaking cost: reasons, not a separate system (#5, #87):**
| Outcome | His tie with you (#5) | Morale | Credibility | Spreads |
|---|---|---|---|---|
| Kept | +20 → +10 → +5 → +2 → 0 (4 years) | +5 (a season) | +4 | his friends a little |
| Broken | **−25 → −12 → −6 → −2 → 0** (gone after 4 years; Rob 2026-11-23) | −8 (a season) | −12 | down the tiers if he's a Team leader or Locker room voice; his agent's clients at a quarter (#42) |
| Broken after he met it | **−40 → −30 → −20 → −15 → −10 → −5 → 0** (gone after 6 years; Rob 2026-11-23) | −10 | −18 | as above, larger |
| Missed (he fell short) | nothing | "Fell short" −1 for big egos | nothing | — |
Buy-in moves through his tie with you (#87), so a broken promise to a leader costs buy-in without a separate rule.

**R6. No fixed caps (replaces section 3's 2-per-player and 12-per-team limits):** promises are worth **belief**, and
belief falls as you promise more: each open promise to the same slot or job lowers every holder's belief in his, and
a team with many open promises (and a low credibility) sees every new promise valued less in talks. Promising
everything is allowed; it just stops working. Two unconditional Start promises for one slot are allowed with a warning
("you'll have to break one").

**R7. Where promises are made:** contract talks (#42, #45, beside the contract's role), **one-on-ones and exit
interviews (#88)**, and the decision cards of #6 (breaks, ultimatums, holdouts, trade requests). Delegated staff follow
section 5's limits.

**R8. Unchanged from below:**
_(see R9 for close-enough delivery)_

**R9. Close enough: tolerance and a slope (Rob 2026-11-23).** For promises that can be measured (snap share, start
rate, Role, the extension offer against his ask band; No trade and Extension are yes or no):
- **Shortfall** = how far you came in under what was promised, as a share (63 % of snaps against 65 % = 3 % short).
- **His tolerance** (placeholders): base about **5 %**; morale Happy +5 · Content +2 · Unsettled 0 · Unhappy −3 ·
  Checked out −5; professionalism and loyalty raise it, ego lowers it; raised when the team is winning (and he values
  winning), when you told him first, when he played poorly; lowered in his contract year and when he met a condition.
- **Outcome:** inside his tolerance → **Kept**, full credit; past it → a **partial break**, its cost growing with the
  gap and reaching the full break at about **25 % short**; far short → the full break.
- It spirals both ways: happy rooms forgive small misses, unhappy players hold you to the letter.
- **Shown:** progress plus a tolerance word from your staff's read ("He'll accept a little less" / "He's counting every
  snap"); near the deadline "Behind, but he's fine with it" or "Behind, and he'll take it badly". AI teams the same.
 commitment + condition + window + deadline; conditions only on visible measures
(grades, stats, weight, conduct); keeping it early pays at once; injuries never decide a promise; staff honour met
promises; a manual depth change that would break one asks first; AI teams under the same rules; the soak checks.


**Resting a promised starter (Rob 2026-11-21, from #12):** a start promise needs nuance, so resting him for a game
near the season's end doesn't make him angry. To design here: promises judged over a window (starts or snap share
across the season), not game by game; excused absences that never count as benching (injury, rest after a clinch,
a snap limit after injury, the 4th quarter of a blowout); telling him first (a short talk, his personality and mood
deciding how he takes it); and players with a big ego or a contract year who may still grumble.

## What exists today

**Docs**
- **Tracked promises and a credibility score** (03 #26; 00 §13), with **behavioural reputation** for patterns
  (03 R4: "honouring promises" is tracked).
- **Negotiation promises** (09 5a): starting role, no-trade, future extension. **Broken promises hurt the agent
  relationship and the team's reputation** (09 5a; 03 #26). The **pitch window** allows binding promises (03 #32).
- **Mood:** "role vs promises" is a mood factor (05 #1); a broken promise fades over **a season** (05 S3; 00 §12).
- **Buy-in** is built partly from **promises kept** (05 F1).
- **Tags carry promises** (03 R2): Franchise player, Cornerstone, Day 1 starter promise a start; Not for sale
  promises a stay; **breaking a tag costs credibility**.
- **Exit interviews:** a player may ask for a new role next year (05 L6).
- **Coach promises** (09 5h) are "tracked like player promises" (out of scope here, but they should reuse this).
- **Per-play grades** (07 G2, G2b, V3; 00 §11): every action −2…+2, game grade 0–100, season grade snap-weighted;
  **you always see your own team's grades**. **Weekly practice grade** 0–100 on the same scale (progression §5d).
- **Research:** FM24's targets and conditional promises ("start if grade ≥ 70 over 4 games"; "keeping a promise
  early satisfies immediately"); FM's broken-promise frustration — **every promise must show its condition,
  deadline and progress** (fm26-systems-review ranked item 2 and the "promise traps" anti-pattern).

**Code (mgmt)**
- `negotiation.cpp`: three kinds — `start`, `no_trade`, `extension` — each with a **due season**, checked **once at
  season end** (`resolve_promises`): start = started at least half his active games; no-trade = still here (a release
  isn't a trade); extension = under a contract running past this season. Kept: credibility **+4**; broken: **−12**
  and the `breaks_promises` pattern (`negotiation.json promises`: start credibility 60).
- In talks, a promise lowers his ask by its value × credibility ÷ 100 (start 5 %, no-trade 4 %, extension 3 %).
- `trades.cpp`: trading a player breaks his open no-trade promise at once. `depth.cpp`: the chart puts tag-promised
  starters first; **overriding one breaks the tag** (credibility −2 × the tag's break cost) without a warning.
- `mood.cpp`: `promise_kept` +5 and `promise_broken` −8, both fading over 52 weeks (`mood.json`).
- **No conditions, no progress, no in-season checks, no game grades in mgmt yet** (results are placeholders;
  `SeasonLine.production` stands in until the 11v11 sim hands back grades).

## Principles
1. **Every promise is checkable.** It names what you give, what he must do (if anything), and by when, and shows
   progress in numbers he and you both see.
2. **He has to earn conditional promises; you have to deliver once he does.** Missing his target costs you nothing.
   Not delivering after he met it costs you the most.
3. **Keeping it early pays at once** (FM24's fix).
4. **Injuries never decide a promise.** Games he misses hurt don't count, and a season-ending injury voids it.
5. **No chores.** Staff honour met promises automatically (delegation never does anything stupid, 00 §15); you're
   only asked when you are about to break one.
6. **Built on what exists:** the same credibility, the same mood reasons, the same reputation pattern, the same
   promise list; today's three kinds become conditionless cases of the new model.

---

## The design

### 1. What a promise is
**Promise = commitment + (optional) condition + window + delivery deadline.**

**Commitments (what you give):**

| Commitment | Kept when | Notes |
|---|---|---|
| **Start** | He starts in the base package whenever healthy, for N games or the rest of the season | Exists (season-end check today); now checked weekly |
| **Role** | He plays a named role or position (e.g. LT, slot, nickel) as a starter for N games | Uses the depth chart |
| **Snap share** | ≥ X % of his unit's snaps over N games | For "more playing time" asks |
| **Extension talks** | You make an extension offer **inside his ask band** before the deadline | Kept even if he turns it down |
| **Extension** | A new deal signed before the deadline | Exists |
| **No trade** | Not traded before the date (a release isn't a trade) | Exists |
| **Tag** | He gets a named tag (e.g. Day 1 starter) by the date | Then the tag's own promise applies (03 R2) |
| **Keep a teammate** | A named teammate (#05 friend) is re-signed or kept | For "Pay him" / "Keep him" causes (#06) |

**Conditions (what he must do) — only measures he and you can both see:**

| Measure | Example | Source |
|---|---|---|
| **Game grade** average over his next N games (games with ≥ 20 % of snaps count) | "Start if your grade is 70+ over 4 games" | 07 G2 |
| **Season grade** by a date | "Extension talks if you grade 75+ this season" | 07 G2, V3 |
| **Practice grade** average over N weeks | "Earn the LT job: practice grade 65+ for 3 weeks" | progression §5d |
| **Stat** total by a date | "Extension talks at 8+ sacks" | box-score stats (exact) |
| **Body weight** reached or kept by a date | "Move to LT at 315 lb" | measured fact (progression §1) |
| **Conduct** | "No fines for 8 weeks" | code of conduct (05 #10) |

No condition can use a hidden or fogged number (ratings, overall, potential, personality).

**Window:** N games he plays (injury games don't count, and the window extends by the games missed, up to double
its length) or a date. **Delivery deadline** once the condition is met: Start / Role / Snap share → **the next
game**; Extension talks → **21 days** (or before the league year ends); Tag → **at once**.

### 2. Statuses
**On track · Behind · Met — deliver by [date] · Kept · Broken · Missed · Void** (words; 09 6g states).

| Status | Means | Effect (placeholders) |
|---|---|---|
| **Kept** | Delivered, or an unconditional promise held to its end | Credibility **+4** (today's keptGain); mood "A promise kept" (+5, 52 weeks, exists); "Promise kept" memory (#05, Major good); `keeps_word` pattern |
| **Broken (no condition)** | As today | Credibility **−12**; mood −8; `breaks_promises`; memory Major bad |
| **Broken after he met it** | He did his part, you didn't deliver | Credibility **−18** (× 1.5); mood **−10**; **Defining** bad memory (#05) with his agent and close friends; buy-in −2 |
| **Missed** | He didn't meet the condition in the window | **No credibility change.** Mood: nothing, or "Fell short" (−1, 4 weeks) for ego ≥ 14. He may ask again at the exit interview |
| **Void** | Season-ending injury, he left the team (released, retired), or the league blocked it | Nothing |

**Early delivery:** met with games to spare? Deliver now and it's **Kept** at once (FM24). A "rest of the season"
start promise is kept at season end, but the Met → started step already counts as "deliver on time".

### 3. While it's open
- **His mood:** a standing **"Promised a chance"** (+1, × playing-time importance) while On track or Behind;
  replaced by the outcome.
- **Staff honour it automatically:** once a Start or Role promise is Met (or is unconditional), the depth-chart
  builder puts him in (as it already does for tag starters, `depth.cpp`). **A manual change that would break it asks
  first:** "Benching him breaks your promise to T. Hill (credibility −18). Bench anyway?" Today's code breaks
  silently.
- **Conflicts:** the builder refuses two **unconditional** Start promises for one starting slot. Two **conditional**
  ones for the same slot are allowed with a warning ⓘ ("both could meet it; you'd have to break one").
- **Limits (placeholders):** at most **2 open promises per player** and **12 per team** (stops spam and keeps the
  list readable).

### 4. What a promise is worth in talks
Today: ask × (1 − value × credibility ÷ 100). Conditional promises are worth less because he might not meet them:

**value = base value × credibility ÷ 100 × his belief he'll meet it.**

- **Belief** = his recent form against the target (e.g. his last 4 game grades vs 70), shifted by ego (×(1 + 0.03 ×
  (ego − 10)); egos overrate themselves), clamped 0.1–1.0.
- Base values stay as today (start 5 %, no-trade 4 %, extension 3 %); new kinds get their own (role 4 %, snap share
  3 %, extension talks 2 %, tag 3 %, keep a teammate 2 %). All placeholders.
- The agent says it plainly: "He values the chance, not the guarantee."

### 5. Where promises are made
| Place | Who can promise |
|---|---|
| **Negotiation** (09 5a) and the **pitch window** (03 #32, binding) | You; the GM if delegated, within a policy ("may offer conditional starts") |
| **Exit interviews** (05 L6) | You; the head coach if delegated |
| **Decision cards** (#06: breaks, ultimatums, holdouts, trade requests) | You; the owner of that card if delegated |
| **Player page** (Personality and morale), **only when he has an open grievance** (a break, a request) | You |

Delegated staff never make a promise that conflicts with an open one, and never promise a Start to a player their own
depth chart wouldn't play if he met the target.

### 6. Tags and existing promises
- **Tags stay unconditional** (03 R2): a tag is a public message; a conditional promise is private (but his agent may
  leak it, like any promise, 03 R2 "a promise is also a signal").
- A conditional promise **can promise a tag** ("Day 1 starter next season if you grade 70+").
- **Migration:** today's `start`, `no_trade` and `extension` promises become conditionless promises with a date
  (end of the due season). Behaviour is the same except the Start check runs weekly.

---

## What you see
- **Locker room screen → Promises** (a sub-row pill): every open promise — player, **commitment**, **condition**,
  **progress in numbers** ("avg grade 71.8 over 3 of 4 games", "6.5 of 8 sacks", "309 of 315 lb"), **deadline**, and
  the **status word**. Filters: open / met — act now / closed this season. Grades and stats are numbers (09 6g:
  quality scales); statuses are words.
- **Player page:** the promise line on the **Contract** tab (promises made in talks) and on **Personality and
  morale** (all promises to him), with history (kept / broken / missed).
- **To-do:** **"Met: start T. Hill by Sunday"** as a Decision with a deadline (Accept = the staff do it); **"At risk"**
  FYI one week before a deadline you're on course to miss; outcomes as rolled-up FYI.
- **Monday recap → Our game:** a small line under top performers when a promise moved ("Hill 74.1 — 3 of 4 games
  done").
- **The promise builder** (in 5a, cards and exit interviews): pick a commitment, add a condition, set the window; it
  shows **his belief** as a likelihood word (#24 ladder E: Very unlikely → Very likely) and the **credibility at stake** if broken after he
  meets it. Greyed options carry an ⓘ (09 5a).

## AI teams
- Same rules. AI GMs offer conditional promises in talks when they want to cut a price without a guarantee, and use
  them to answer breaks and ultimatums (#06).
- **AI teams honour met promises** through the same depth-chart rule. A ruthless GM (03 B9) may still break one for a
  trade or a cut when the value is large enough, paying the same credibility and memory costs.

## Interactions
- **#05 Memories:** kept → Major good; broken → Major bad; broken after met → **Defining** bad, shared with his agent
  and close friends.
- **#06 Escalation:** Promise is an answer on every break, ultimatum, holdout and trade-demand card.
- **Per-play grades (07 G2):** conditions need per-game grades stored per player (mgmt has none yet).
- **Progression (§5d):** practice-grade conditions; a Start promise gives snaps, so growth (§5c).
- **Coach promises (09 5h):** reuse this model when #13 (staff loop) lands.
- **#11 Succession planner:** open Start / Role promises show on the future depth chart.

## Soak checks
- Promises per team-season by kind and by status (made, kept, broken, broken after met, missed, void).
- AI "broken after met" rate: low (≤ 5 % of met conditional promises).
- Credibility spread across teams after 10 and 20 seasons (no collapse to 0 or pile-up at 100).
- Share of conditional promises met (aim 40–60 %: a real target, not a formality).

## Build notes
- **Data:** `contracts/negotiation.json promises` grows: commitment kinds (base value, delivery days), condition
  measures, limits, window rules, credibility deltas (kept, broken, broken after met), belief formula.
  `mood.json`: `promise_open` (+1), `fell_short` (−1), `promise_broken_met` (−10).
- **Code:** `Promise` gains commitment parameters, a condition (measure, target, window, minimum snap share),
  progress, status and delivery deadline; a **weekly check** after games (beside `mood_week`) replaces the
  season-end-only `resolve_promises`; `depth.cpp` asks before breaking (UI) and places Met promises; `PlayerFile`
  stores **per-game grades** (placeholder grade from production until the sim provides them).
- **Export:** open promises with progress, for the Promises view and the to-do.

## Questions for Rob
1. **Missing his own target costs you no credibility?** Recommend **yes**: he didn't earn it.
2. **Breaking a promise after he met the condition costs 1.5× a normal break and writes a Defining memory?**
   Recommend **yes**: it's the most visible betrayal in the game.
3. **Conditions only on visible measures (grades, stats, weight, conduct), never ratings or overall?** Recommend
   **yes**: no hidden numbers leak, and the player can see his own progress.
4. **Ask before a manual depth change breaks a promise (today it breaks silently)?** Recommend **yes**.
5. ~~Limits of 2 open per player and 12 per team?~~ **Replaced by R6:** no caps; belief falls as you promise more.
   _Recommend yes._
11. **R2 the old tags:** Day 1 starter → Start; Future starter → Start next season or Start when X leaves; Franchise
    player and Cornerstone → No trade and/or Extension talks; Developing, Bridge and Veteran leader dropped?
    _Recommend yes._
12. **R4 start promises over a window** (about 85 % of available games), with excused absences and "tell him first"?
    _Recommend yes._
13. **R5 costs as reasons** on his tie with you, morale and credibility (broken after met −40 over 6 years)?
    _Recommend yes._
6. **Targets with no promise attached (FM's "set a target" with only praise)?** Recommend **not in v1**: promises
   already carry the drama; targets alone would add chores.
7. **Should coach promises (09 5h) move to this model with #13?** Recommend **yes**.
8. **Consistency:** which practice grade counts for a promise condition (#7) and for the depth chart: the true grade
   (#31) or the grade your staff report (#28, with reading error)? _Recommend: the shown grade: it is what he and you
   both see, and #28 already says the shown grade drives decisions._
9. **Consistency:** progress words for tracked conditions differ: #7 promises (On track · Behind · Met · Missed …),
   #15 goals (On track · At risk · Off track · Met · Missed), #17 cap floor (On track · Behind · Short), and #15 says
   owner conditions reuse #7's component. _Recommend: one set, **On track · Behind · Met · Missed** (Short = Missed),
   with Kept / Broken / Void kept for promises only._
10. **Consistency:** his belief now uses #24's likelihood words (Very unlikely → Very likely) in place of Doubtful /
   Hopeful / Confident. _Recommend: yes._
