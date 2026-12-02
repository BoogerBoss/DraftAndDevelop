# #12 Roster management: depth charts, keeping your changes and the roster — proposal

_Status: **approved by Rob 2026-11-21** with every question yes and the changes in "Rob's changes" below, which
override the sections they name. #39's roster scope is merged in as Part B. Group 6. Folded into 00 §13. Every number
is a placeholder to tune._

## Rob's changes (2026-11-21)
- **Names:** "pin" is retired. A placement you make is **Locked** (staff never change it, in any mode) or **Set** (a
  soft move: delegated staff may overwrite it). You choose when you move a player; Set is the default. Read "pin" in the
  sections below as Locked or Set. (Q1)
- **Injuries on the chart (replaces §2's covering):** the chart stays in your order. An unavailable player stays in his
  spot, greyed with an injury (or suspension) icon, and loses his number; everyone below moves up a number (the old #2
  shows 1, and so on). When he is available again he takes his number back. The chart needs no touching for injuries;
  it forces a review only when a player leaves the team (traded, cut, retired) or an extreme case (a position change,
  a package the scheme dropped).
- **"Head coach sets chart" button:** a full refresh to the head coach's chart (taking over a team, or a clean slate);
  the camp-opening suggestion (§6) is the same action offered once a year.
- **Pin lengths and triggers** are agreed in principle and need fleshing out (Q3, Q4). Add a preset trigger **"Up by
  21+ in the 4th quarter"**: an in-game switch, so the sim must accept a second chart and its condition from management
  (integration notes).
- **A trigger that would bench a promised starter waits for you** (Q5, yes). Resting a promised starter needs nuance (a
  rest game near the season's end must not anger him): designed in #7 (promises with conditions).

## Part B: the roster (#39, approved 2026-11-21)
- **Practice-squad protections (the pro rule, Rob 2026-11-21):** up to **4 at a time, each week**, any practice-squad
  player, no limit on how many weeks one player is protected. An unprotected player can be signed only onto another
  team's 53 (kept or paid at least 3 weeks), never onto its practice squad. **Each protection has a length:**
  **Indefinitely** (re-protected every week automatically) · **For X weeks** · **This week only**. **When you're
  asked:** with the **Wednesday** injury report (no Tuesday stop is added), for the following week's poaching window;
  only when a protection is ending or a slot is free and the staff suggest someone, otherwise nothing comes up. Staff
  suggest who (the most valuable and most at risk).
- **Cut-down day** (a hard stop): every player with the staff's keep ranking and a suggested cut list; bubble players
  marked; per player, practice-squad eligibility, the chance he's claimed on waivers (likelihood word) and the dead money
  and cap saving of a cut. **Filters by position** and a **table of player count by position against minimums** (the
  league has none on the 53 beyond game-day rules, so these are the staff's recommended counts, e.g. QB 2, OL 8, K 1,
  flagged when under).
- **Game-day call-ups:** up to 2 practice-squad players a game, 3 a season each, decided at the Saturday day-before stop with
  the game designations (09's week); staff
  suggest them from injuries; the count shows on the player.
- **IR and return designations:** IR for at least 4 games; 8 return designations a season; the camp lists (can't
  practise yet). The doctor suggests IR or keeping him active from his expected weeks out.
- **Waivers, daily** (Rob 2026-11-21): claim order by the real rules; the wire runs every day. When a scout flags a
  player worth a claim, the sim **stops** with a to-do item (1–3 players and why), which offers **Don't stop for
  waiver players for X days / forever** and **Delegate waiver claims** (staff claim by your rules and report). Unflagged
  days don't stop; the wire lives on the Waivers tab.
- **Roster-limit warnings:** a counter strip (Active 53/53 · Practice squad 15/16 · Return designations 5/8 · call-ups
  used); a move is blocked only when it is illegal, with ways to fix it.
- **The roster page:** tabs **All**, Active, Practice squad, Reserve (IR, camp lists, suspended), Waivers.
- Backlog: #58 poaching and roster games, #59 practice-squad and call-up pay.

## What exists today

**In the docs**
- **Depth chart (03 #2; 00 §13):** by position plus formation sub packages (nickel, dime, goal line, short yardage);
  **auto-filled by staff, every slot overridable**. Tags guide the staff's depth chart (03 R2). Playing time is judged by
  snaps, not depth slot (03 #5).
- **Packages and presets (04 A3):** a package is a personnel group plus who fills each slot; **variants (presets)** change
  the player type in a slot; play-callers bring signature presets; **you can make, name and edit presets**, and they appear
  in the depth chart like any package. The matching table picks the package family; the preset decides the variant.
- **Rotation (04 #21; 00 §9):** "keep fresh" vs "grind it out" per position group.
- **Ownership (08 I2):** the depth chart starts with **you** (Rob 2026-11-26: it doesn't start delegated); delegable to the head coach; modes Do it / Propose, I approve / Me;
  policies; "Delegate for X days" (09 Seg 4). **Delegation never does anything stupid** (09 6g): a weak delegate never
  leaves a starter's slot empty or breaks a policy you set.
- **Game day (09 Seg 3):** inactives suggested by staff from the doctor's Friday recommendations; halftime adjustments link
  to the depth chart. The to-do item "hole at left guard" opens the depth chart on that slot (09 Seg 1).
- **Suggestions (09 6a, 6g):** the position coach proposes "more snaps: he's ready"; Accept applies it.
- **Research:** fm26-systems-review.md #10 (FM26 removed saved line-ups; a small hole here: no named or saved
  versions, e.g. "if QB1 is out", "4-WR heavy"); genre-systems-review.md 13.8 and H14 (a rival series reset depth charts on
  roster moves; an auto-filled chart with no lock rule is a tedium risk).

**In the code (mgmt/src/depth.cpp)**
- `build_depth_chart` rebuilds a team's whole chart from scratch: **your overrides first** (`TeamDepth.overrides`,
  "package/slot" → player, "the user's choice; staff keep it while legal"), then players tagged with a start promise in
  the non-special packages, then the staff's grades (`staff_grade`: true role overall + a noise that shrinks with the
  coordinator's knowledge, fixed per season). Depth 3 per slot.
- **An override pins only the starter.** Backup order is always the staff's. An override for a player who is hurt or gone
  is skipped and silently comes back when he is available again; overrides are never cleared (a traded player's stays
  dormant), and a pin on a package that a new scheme drops is orphaned.
- Benching a start-promised player with an override in the first package breaks the promise (credibility, reputation,
  "tag_broken" log line).
- **No saved or named charts, no triggers, no "until X returns", no hysteresis** (auto starters can change whenever a
  rebuild runs).

## Principles
1. **Your choices stick.** Staff, delegated or not, never undo a manual choice because they disagree. They may only
   cover a choice that has become **impossible** (he's hurt, suspended, inactive, gone), and they put it back when it is
   possible again.
2. **Disagreement is a Suggestion, not a change** (09 6g).
3. **Saved charts are instructions, not judgement:** when staff apply one by its trigger, they are following your rule.
4. **Delegation never does anything stupid:** no empty starting slot, no illegal chart, no broken policy.
5. **No chores:** charts stay auto-filled; pins and saved charts are optional; meetings and pop-ups only when something
   changed (09 6g).

## The design

### 1. Pinned and Auto entries
- **Every entry** in the chart (starter and each backup rank, depth 3) is either **Auto** (staff fill it) or **Pinned**
  (yours). Pin by dragging a player into an entry, or with **Pin** on a player's row; unpin to give it back to staff.
  This extends today's starter-only overrides to every rank.
- **Pin length** (like Delegate for X days, 09 Seg 4): **until further notice** (default) · **this game only** ·
  **until a date** · **until <player> returns** (for "start the rookie until Smith is back").
- Pins live on the **package and slot**, so you can pin a nickel corner without touching base defence. A **"Pin across
  packages"** option pins a player to a role everywhere it appears (e.g. your QB).

### 2. The keep rule (what staff may and may not do)
| Situation | What staff do | What you see |
|---|---|---|
| Pinned player available | Nothing. The pin stands. | — |
| Pinned player **unavailable** (injured out, suspended, inactive on game day, practice-squad player not elevated) | Fill the entry from the next pinned or Auto player **for now**; keep the pin **waiting**; restore it automatically when he is available | The entry shows the fill-in with a "waiting" pin; one FYI line, rolled up ("Staff covered 2 pinned slots for injuries") |
| Pinned player **gone** (traded, released, retired) | Remove the pin; fill Auto | One FYI line |
| Pin no longer **legal** (he can't play the role after a position change, or the package was removed by a scheme change) | Remove the pin; fill Auto | One FYI line naming what changed |
| Staff think a pin is **wrong** (performance, a better player) | Make a **Suggestion** with the reason, from the head coach or position coach; quality follows his ratings | Suggestions tab on the depth chart; never more than once per pin unless something changed (new injury, a run of bad grades, a new signing) |
| Auto entries | Staff manage freely, with **hysteresis** (§5) | — |

- **Delegation modes** (08 I2) only change what happens to **Auto** entries and to Suggestions: **Do it** = staff run the
  Auto entries and cover unavailable pins without asking · **Propose, I approve** = changes to Auto starters come as
  Suggestions you Accept · **Me** = staff only cover unavailable players (they must: an empty starting slot is never
  allowed). **In every mode, staff keep your pins.** To give a slot back, unpin it.
- **Policies** (08 I2) work as standing pins: e.g. "start rookies drafted in round 1" or "QB: always Hale when healthy".

### 3. Saved depth charts
- **Save as:** a named snapshot of your pins (and the rotation setting, 04 #21), at one of four **scopes**: whole team ·
  offence · defence · special teams. Examples: "Standard", "QB1 out", "Heavy run", "Rest the starters".
- **Up to 12 saved charts** a team (placeholder).
- **Apply:** replaces the pins in that scope; Auto entries are refilled around them. **Undo** for the rest of the day.
- **Triggers (optional), applied by staff because you told them to:**
  | Trigger | Example |
  |---|---|
  | **When <player> is out** | "QB1 out" applies while Hale is out; the previous chart returns when he is back |
  | **Game type** | Preseason games; regular season; playoffs |
  | **Clinched** | When the seed can't change (rest starters; your call to make, never automatic otherwise) |
  Only these three in v1 (placeholder). When two triggers fire, the one listed higher on your saved-charts list wins.
- **Saved charts are not package presets:** presets (04 A3) define a package's personnel shape; saved charts say who
  fills the slots. A saved chart can reference a preset you made.

### 4. Promises and tags
_#40 (2026-11-21) split tags: start roles (Day 1 starter, Franchise player…) are now internal **promises**; trade tags
are messages only. The rules below apply to start promises._
- A pin that **benches a start-promised player** (Day 1 starter, Franchise player…; 03 R2) asks you to confirm and then
  breaks the promise (as today's code does).
- **Being unavailable is never benching:** covering an injured promised starter costs nothing.
- **Applying a saved chart** (by hand or by trigger) that would bench a promised starter **warns first** and never fires
  silently from a trigger: the trigger waits for you as a to-do item with a deadline (the next game).
- **#7 promises with conditions** (Group 7): a Met Start or Role promise is placed by the builder's start-promise step
  (after pins, before Auto; Build notes), not as a pin; a pin that would bench him asks first (above). _(Consistency
  review: was "can create pins"; #7 §3 places promises through the builder.)_

### 5. Auto entries: steady, not twitchy
- An Auto starter keeps his job unless a challenger is better **by 2 points or more** in the staff's grade (placeholder),
  or the starter is unavailable. Ties go to the incumbent. This stops weekly flip-flops from noise.
- The staff's grade stays fogged by the coordinator's knowledge (today's `staff_grade`); a better coordinator picks the
  right starter more often. Grades and practice reports from the week (progression.md §5d) feed it.
- Rotation (04 #21) still splits snaps between the starter and the first backup; pins don't change the rotation setting
  unless the saved chart carries one.

### 5b. Snap limit tag (added 2026-11-19 with #22, Rob)
- An optional tag per player on the depth chart: **Full · About 75 % · About half · Situational only**. The sim subs him
  out to keep near it (a player back from injury, a veteran kept fresh for the playoffs, a rookie being eased in).
  Rotation (04 #21) still sets the group's pattern; the tag only protects one player without changing the group.
- Staff keep it like a pin (§2): they never change your tag; the head athletic trainer may suggest one (a Suggestion,
  09 6g) for a player returning from injury or heavily worn (#32).
- Saved charts (§3) can carry tags. Shown as a small chip beside the name ("½"); the post-game box shows his snap share
  against it. AI teams use the same tags by the same suggestion rule.
- Practice reps are separate: #22's practice groups and rep tags.

### 6. Through the year
- **Season rollover:** pins for players still on the roster survive. At **camp opening**, the head coach gives **one**
  Suggestion: "camp depth chart" (his full chart); Accept replaces Auto entries only, or **Accept and clear pins**.
- **Cut-down and roster moves:** a new signing is Auto. A released or traded pin is removed (§2).
- **Scheme change:** packages a new play-caller drops lose their pins (§2), with one FYI line listing them.
- **Game day:** the game-day roster suggestion (09 Seg 3) never makes a **pinned** player inactive unless the doctor rules
  him out; then §2 applies.
- **In the game:** in-game injury substitutions follow the chart order (pinned first). The sim receives the chart; it
  never reads pins or triggers (00 intro: sim boundary).

## What you see
- **Depth chart screen** (Team → Depth chart and packages, 09 Seg 1): every entry shows a **pin** icon or a muted
  "Auto"; a waiting pin shows the fill-in with a small "waiting for Smith" note. The header strip names the owner and mode
  ("Head coach · Do it").
- **Sub-row** (09 Layout pills): the package views, the **Plan** view (#11), and a **chart selector**: "Chart: Standard ▾"
  with Save as · Apply · Triggers · Rename · Delete. A trigger-applied chart shows as "Chart: QB1 out (auto: Hale out)".
- **Reset to staff** per entry, per package, per scope or all, with Undo.
- **Context column:** To-do (only trigger conflicts with promises, and "hole at …" items) · Suggestions (staff
  disagreements, coach growth tips) · Needs (#11 flags).
- **Player page (6a):** "Pin" sits with the existing depth chart action.
- **Why? on a starter** (09 6e): "Pinned by you, until further notice" or "Staff: grade 74 vs Ruiz 72 (incumbent keeps
  the job)".

## AI teams
- AI teams use the same chart builder without pins, with the **same hysteresis** (§5), so their starters are steady.
- AI coaches may keep simple saved charts with the **"when <player> is out"** trigger for QB and other single-starter
  spots (their own judgement), so injury news and depth moves look sensible.
- An AI team's chart is visible to you only through your scouts (6c: fogged), and starters show publicly on game day.

## Interactions
- **#11 succession planner:** its current column is the live chart (pins included); its pencil marks never change the
  live chart.
- **#9 AI valuation:** an AI valuing your player reads his role on **its** team, not your pins (no moving a player on
  your chart to raise his price).
- **#10 league moves:** the "depth chart" channel of the AI's audit; AI moves never touch your chart.
- **Group 2 (#22 participation, #32 wear):** availability and fatigue decide when a pin is "unavailable" and how rotation
  splits snaps.
- **#26 proficiency per position or per role (Group 3):** decides which roles a player can fill, so which pins are legal.
- **04 A3 presets, 03 R2 tags, #7 promises with conditions, 09 Seg 3 game day.**
- **#24 / #30 (Groups 5 and 1):** wording of waiting pins and the Why? content.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Auto starter changes per team per season with no injury involved | ≤ 3 on average |
| Starting slots left empty at kickoff | 0 |
| Pins restored after the pinned player returns from injury | 100 % (unit test) |
| Pins changed by staff while the player was available | 0 (unit test) |
| Saves with old overrides load with each override as a rank-1 "until further notice" pin | 100 % (migration test) |

## Build notes
- `TeamDepth.overrides` ("package/slot" → player) becomes **pins**: package, slot, rank, player, length (until further
  notice / one game / date / until player X returns), "across packages" flag. Migration: each old override → a rank-1 pin.
- `build_depth_chart`: available pins first (all ranks), then start promises, then Auto with hysteresis (keep the
  incumbent unless beaten by the margin); unavailable pins kept as waiting.
- Saved charts per team: name, scope, pins, rotation, trigger, order. Trigger checks run before each game-day roster.
- Pin removal on trade / release / retire / illegal role / dropped package, with log lines (#10 reasons: "pin removed:
  traded").
- Suggestions from staff when they disagree, rate-limited per pin.
- Export pins, waiting pins and saved charts in `franchise_export.cpp`; saves migrate forward (09 7c).

## Questions for Rob
1. **Staff keep your pins in every delegation mode**; only unavailability lets them cover a pin, and they restore it.
   _Recommend yes; this is the rule the backlog asks for._
2. **Pins at every rank**, not only the starter. _Recommend yes (backup order matters for injuries and snaps)._
3. **Pin lengths**, including "until <player> returns". _Recommend yes._
4. **Saved charts with scopes and three triggers** (player out, game type, clinched). _Recommend yes; more triggers later._
5. **A trigger that would bench a promised starter waits for you** instead of firing. _Recommend yes._
6. **Hysteresis of 2 points** for Auto starters, AI teams included. _Recommend yes; tune in the soak._
7. **Camp-opening suggestion** of a fresh chart, accepted or ignored in one click. _Recommend yes (camp opening happens
   every year anyway, 05 L6)._
8. **Consistency:** #7 places a Met Start or Role promise through the builder's start-promise step, not as a pin;
   §4's line on #7 changed to match. _Recommend: yes._
9. **Snap limit tag (§5b):** Full / About 75 % / About half / Situational only per player, kept like a pin?
   _Recommend yes (Rob asked for it in the #22 review)._
