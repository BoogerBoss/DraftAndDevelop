# To-do lists, delegation and advisors in management games

_Research note, 2026-11-17. Feeds Topic 8 items **I1** (to-do list), **I2** (who handles what), **X3** (to-do details), **X4** (advisor council) and milestones **MG36–MG37** in [topics-7-8-implementation.md](../handoffs/topics-7-8-implementation.md). Read-only research; no design doc was changed._

**How reliable this is.** The sources are a mix of developer posts and patch notes (good), reviews (fair), and fan forums and guides (anecdotal, across many game versions). Lines marked **(GK)** come from general knowledge of the games and were **not** checked against a source this session. Front Office Football / Draft Day Sports, Motorsport Manager and Frostpunk had little useful material online; their sections are short for that reason.

---

## 1. Game by game

### Football Manager: inbox, then Portal (FM25/26)
- **What the user sees.** For about 20 years FM used an email-style inbox as the main screen, with must-respond items flagged in red that blocked "Continue". In FM26, SI merged Home and Inbox into a **Portal** with four filters (**All / New / Tasks / Unread**) and an action panel made "clearer when your team needs you to take a decision" [1]. SI's reasoning: the inbox metaphor is out of date [2].
- **Priority and actions.** Blocking items stop time until you deal with them. Everything else piles up. Each news item has buttons that jump to the relevant screen.
- **Love / hate.**
  - **Spam from following players.** Shortlisting or following players fills the inbox with contract and transfer news. One user reported about 80 mostly irrelevant messages; another reported 100+ a day. The fix is hidden in per-player subscription settings [3][4].
  - **The FM26 redesign was criticised for losing signals and adding clicks.** Must-reply items were no longer red. "Go to Press Conference" opens a screen with a second "Start" button. The spacebar shortcut that advanced through messages was removed, and SI promised a "legacy preference" to bring it back [5]. Players care more about **getting through items quickly and seeing which ones are urgent** than about how the screen looks.
- **Copy:** a hard "needs you" state that blocks Continue; a Tasks filter; the one-key "next item" flow.

### Football Manager: Staff Responsibilities (in detail)
- **Screen.** Staff > Responsibilities, grouped by category: Staff, Advice and Reports, Scouting, Transfers and Contracts, Media, Training, Tactics, Match Day (category filter since FM22) [6]. Each task has an owner drop-down (Me or a named staff member). Some areas can be split, for example general training to you and individual training to the assistant [6]. There is a **"Delegate all to recommended"** button that lets the game assign each job to the best-fitting staff member [6]. Results depend on the staff member's attributes (judging ability, negotiating, and so on) [7].
- **Controls.** Mostly a single on/off owner choice per task. Some tasks have extra options; older versions had a "confirms player signings" option, and players asked where it went [8].
- **Love / hate.**
  - **Delegation that acts silently and badly.** A Director of Football finished transfers "with no chance to refuse". A delegated youth signer brought in 1–2.5-star players. A DoF stopped doing any transfers after one duty was taken away [8].
  - **Mixed results are possible.** One player counted a DoF's youth deals and found a £48.8m profit over 7 seasons [8].
  - **The core complaint** is that players can't see, before it happens, what the delegate will do, and can't set rules for it (budget, age, minimum quality).
- **Copy:** grouping by category, one recommended-owner button, splitting one area into sub-jobs. **Fix:** add policies, a preview of what will happen, and a log of what was done.

### Football Manager: assistant advice, staff meetings, Data Hub, touchline
- **Advice.** Backroom advice used to arrive as inbox messages. FM22 replaced these with a scheduled **Staff Meeting** (weekly, fortnightly or monthly). Players can ask for an inbox summary instead if they want fewer meetings [9]. The pre-match team-selection item let you **accept all, none or some** of the staff's lineup suggestions [9]. FM26 added an **Advice drop-down** covering coaching, recruitment, development and staffing [1].
- **Quality shown through staff ratings.** Star ratings for players come from whoever is set to judge them, so **changing the assessor changes the stars** [10]. Scouts and coaches can disagree because their judging attributes differ. A written report can call a player "terrific" while the stars say average [10]. This is the closest thing in the genre to an advisor council driven by fog, but it is never presented as two people disagreeing.
- **Love / hate.**
  - Assistant advice is widely seen as **useless or repetitive**: the same lines, obvious problems missed. Players keep only small things they like, such as yellow-card reminders [11].
  - Staff meetings are called "the worst part of FM" because "there's simply no way to know what the right thing to say is" [12].
  - The Data Hub is useful when you **start from a question** and tedious if you go through every chart [13].
  - The touchline shouts were removed in FM26, which caused a backlash, and were then restored. Even a thin interaction matters if it is the player's only lever at that moment [14].
- **Copy:** accept all / none / some of a recommendation; advice that depends on who the advisor is. **Avoid:** generic advice that repeats; meetings with hidden "right answers".

### Out of the Park Baseball
- **What the user sees.** An inbox with league, team, scouting and transaction news, a filter of tick-boxes by news type, and a customisable Manager's Office home page [15][16].
- **Delegation.** In the Manager's Office settings, each duty can be handed to the assistant GM or manager or kept by you: minor leagues, drafting, scouting, "Initiate / React to Trades", "Setting Lineups & Depth Charts" [17]. Your role (GM only, manager, or both) decides your defaults. A GM-only player has lineups delegated to the head coach automatically [17].
- **Love / hate.**
  - A manager with a big reputation **overrode the user's lineups**. Players turned on the "legacy" global setting to stop it [17]. This is a delegate ignoring the boss without saying so.
  - Mail builds up: one save had 30,513 stored messages and the news screen slowed down until history was cut to 2 years [16].
  - The type filter is all or nothing; turning it down also hides useful mail [16]. Players asked for a separate scouting sub-tab [15].
- **Copy:** handing off each duty separately with role-based defaults; an assistant who takes over the minor leagues. **Avoid:** a delegate who overrides your explicit choice; unlimited message history.

### Front Office Football / Draft Day Sports Football
- Little documentation was found. Forum posts show the same need: players ask how to stop the CPU **signing free agents for them** [18]. **(GK)** FOF is text-heavy, with offseason stages and a staff draft; delegation is mostly whole-team auto-play.
- **Lesson:** in deep sims, auto-play is all or nothing, and users want **finer control per job**. This supports I2.

### Madden franchise (22 → 27) and College Football dynasty
- **Madden 22–26:** weekly strategy and practice tasks, weekly goals that earn staff XP, and a weekly summary of goals met and XP earned [19][20]. Reviews kept calling off-field tasks a **chore** and the loop repetitive [19].
- **Madden 27:** the weekly flow is replaced by **Emergent Actions**: items that ask for a decision (a player wants to talk about his role; a contract situation is heating up). They appear because of what happened in your league that week, and are driven by each player's personality ("Persona DNA") [21]. **You can delegate them to staff, and "you will see exactly what your staff plans to do before you confirm"** [21]. CPU teams use the same system. EA's help pages say an action left unhandled when you advance is resolved by your delegation settings or the staff recommendation [22]. **This is very close to I1 + I2 + X3** and confirms the design.
- **College Football 25/26 dynasty recruiting.** Weekly hours are spread across recruits. Auto-recruit is called a "delete team" button that overwrites manual work, and manual recruiting is called tedious [23].
- **Copy:** Madden 27's preview-before-confirm; items that arise from what happened rather than from a fixed weekly list; auto-resolve on advance using the delegation settings. **Avoid:** auto-help that **overwrites manual work**; weekly items that look the same every week.

### NBA 2K MyGM
- Owner and player "conversations" and demands, often in conflict with each other. Players complained the owner sends **"nagging messages"** and punishes you for something you already did [24].
- **Lesson:** a request from a character has to be **checked against the real state of the game** (don't ask for something already done) and has to feel tied to that person, not like generic nagging.

### Motorsport Manager
- Little found on its messages. Staff ratings drive results, and driver–mechanic chemistry grows over time [25]. **(GK)** Race-weekend prompts come in a fixed order with staff reports. The lesson is to **group items by the moment they belong to** (before the race, after the race).

### Crusader Kings 3: council and alerts
- **Council.** Five seats, each tied to a skill, plus your spouse. Each councillor gets a **task**, and how well it works scales with his skill and traits. A disloyal councillor (above all a spymaster) is a risk; skilled vassals expect a seat, and skipping them hurts their opinion [26]. A progress bar and a monthly chance are shown on the task **(GK)**, so the player sees **likelihood, not a promise**.
- **Alerts.** Icons across the top for things you can act on (a claim to press, an unspent perk). Players miss CK2's **per-message settings for popup, log or pause**. The game auto-pauses when a council task finishes or fails [27].
- **Copy:** each job has an owner whose skill visibly drives a success rate; loyalty and agenda as a source of bias; staff appointments with political cost.

### Victoria 3 / Europa Universalis: outliner, alerts, automation
- **Victoria 3 Dev Diary 74.** A **Message Settings window** sets how each notification is shown and whether it auto-pauses. A clean-up pass gave **"reasonable defaults"**: the price report was turned off by default, trade routes were split into significant (on) and minor (off), and some alerts were limited to cases you're committed to. The result was **about 50% fewer notifications** [28]. Later updates let you choose which alert types sit inside the "Important Actions" bubble, and added tabs to the outliner (Pinned / Economy / Politics / Diplomacy / Military / All, plus a custom tab) [29].
- **EU5.** A per-area **Automation** menu (economy, trade, army and navy building, diplomacy) [30]. Guides advise automating repetitive jobs and **keeping decisions that shape the game's direction** [30].
- **Copy:** a Message Settings table with a show-as and pause choice per item type; off-by-default for minor types; measuring notification counts and setting a target. This is the most directly useful set of patterns for **X3**.

### Stellaris: situation log, sectors, planet automation
- **Situation log.** Started as a quest log of special projects [31]. Dev Diary 417 (2026) redesigned it because it had become **bloated**: dozens of first contacts at the top and a critical deficit at the bottom. Entries are now **grouped into collapsible categories ordered by urgency**. A **"Findings"** tab holds entries that arrive in bulk, and pinning moves entries into a Priority group [32].
- **Sectors / planet automation.** Long-standing distrust: it "makes the most random decisions", "the sector AI is just trash", and sectors **add work** instead of saving it. Defenders say it works if you **set the planet's designation first** [33].
- **Lesson:** automation is trusted only if (a) the player sets the intent (designation = policy) and (b) the player can see why the automation did what it did.

### Civilization (IV → VII)
- Old games used full-screen advisor characters. Civ VI had build recommendations that were "a bit of a nudge", ignored your victory plan, and almost never suggested a builder [34].
- **Civ VII (2025):** Firaxis asked for feedback on advisor warnings. Players asked for **per-warning toggles**, **"don't remind me again"**, an advisor setting separate from the tutorial setting, and adjustable collapsing. They complained that collapsed alerts hid important events and that warnings fired when they didn't apply, such as a "behind in civics" warning early in the game when everyone is behind [35].
- **Copy:** "don't remind me again" for each item type; recommendations that know the player's stated goal (here, the club's direction).

### Frostpunk / Two Point Hospital / Cities: Skylines
- **Frostpunk 2:** a constant stream of notifications covering both city-wide failures and single citizens; pressure is intended, but the noise is heavy [36].
- **Two Point:** the advisor keeps raising complaints (for example prices) even when they hardly matter. The community advice is to ignore him or turn notifications off. Two Point Museum added an **Advisor Filter** (show all / reduce) after complaints [37][38].
- **Cities: Skylines II:** Chirper is a flavour feed that can be turned off; problem icons over buildings were seen as clutter, and players asked to hide them [39].
- **Lesson:** flavour and story content must be **optional and separate** from items you have to act on. An advisor who repeats a low-impact warning teaches the player to ignore every warning.

### RimWorld: letters and alerts
- **Letters** are envelopes on the right of the screen, colour-coded: **blue good, grey neutral, yellow bad, red threat**. Some events pause the game and **force a choice** in a pop-up. Persistent **alerts** (for example someone needs rescue, low food) stay until the condition clears **(GK)**. Settings let you pause on minor or major threats. Players asked for control over what triggers red alert [40][41].
- **Copy:** colour plus icon by severity; a split between one-off **letters** (FYI or story) and **conditions** that stay while they are true; auto-pause per severity.

---

## 2. Patterns to adopt (mapped)

| # | Pattern | Seen in | Maps to |
|---|---|---|---|
| P1 | **One-key "next item"**: Enter or Space opens the top item, acts, and moves on. Removing it caused a backlash in FM26 | FM [5] | I1 |
| P2 | **Hard blocking state** only for real decisions with a due date; shown as a distinct icon and colour, never only colour | FM red items, RimWorld [5][40] | I1, X3 |
| P3 | **Group by urgency first, then type**, in collapsible groups; bulk arrivals (e.g. 40 scouting reports) go into one "Findings" roll-up line | Stellaris DD417 [32] | I1, X3 |
| P4 | **Per-type settings table**: show as Decision / FYI / Story / Log only / Off, plus a pause toggle. Ship **minor types off by default**, and benchmark the noise | Vic3 DD74 [28][29], CK2 [27] | X3 |
| P5 | **"Don't show this kind again"** on FYI/Story lines, next to "Delegate this kind" on decisions | Civ VII requests [35] | I1 |
| P6 | **Preview before confirm** in Propose mode: "Your GM plans to: re-sign X, 3 yrs / $4.1M. [Approve] [Edit] [Reject]" | Madden 27 [21] | I2 |
| P7 | **Auto-resolve on deadline using the owner + policies**, then a "what he did" line with the result and a link | Madden 27 help [22]; already X3 | X3 |
| P8 | **"Recommend owners" button** with the fit score shown (ratings vs job) | FM "Delegate all to recommended" [6] | I2 |
| P9 | **Split jobs** (contracts: re-sign vs FA vs extensions; practice: team vs individual) | FM [6], OOTP [17] | I2 |
| P10 | **Accept all / some / none** of a recommendation that has several parts (depth chart, cuts, practice squad) | FM pre-match selection [9] | I1, X4 |
| P11 | **Advice depends on who gives it**: change the scouting director and the board and grades change | FM star ratings [10] | X4 |
| P12 | **Likelihood, not promises**: a delegate shows "Likely / Toss-up / Long shot" for outcomes | CK3 task progress (GK) | I2, X4 |
| P13 | **Intent first, then automation**: set the job's direction ("rebuild", "win now", "develop youth") as a policy every delegate reads | Stellaris designations [33] | I2 |
| P14 | **Items come from events and personality**, not a fixed weekly checklist; same system for AI teams | Madden 27 [21] | I1 |
| P15 | **Ask a question, then see data**: "More info" opens a short explanation and the one chart that matters, not a hub | FM Data Hub advice [13] | I1 |
| P16 | **Conditions vs letters**: "Roster at 54/53 — cut one" stays while true; FYI letters fade | RimWorld [40] | I1, X3 |
| P17 | **Group items by moment**: before the game / after the game / offseason phase | Motorsport Manager (GK), FM meetings [9] | I1 |

## 3. Anti-patterns to avoid

- **A1 Spam from following.** Never create a to-do line per followed or shortlisted player per event. Roll them up, one line per day at most ("3 of your targets moved — view") [3][4].
- **A2 Silent override.** A delegate must never undo an explicit user choice (OOTP lineups [17]) and never act outside his mode (FM DoF "no chance to refuse" [8]). Every delegated action writes a log line.
- **A3 Auto-help that wipes manual work** (CFB auto-recruit [23]). When the user edits something a delegate owns, ownership of **that item** switches to Me until the user hands it back.
- **A4 Always-right or always-useless advice.** If advice is always right, the player stops thinking. If it is generic and repetitive (FM assistant [11]), the player ignores it. Its quality has to vary with ratings and bias, and the player has to be able to learn that over time.
- **A5 Hidden right answers** (FM meetings [12]). If a response has consequences, show the likely effect or the advisor's read on it before the player commits.
- **A6 Nagging that ignores the game state** (2K owner [24]; Two Point price warnings [37]). Check the condition again before showing an item; drop any item that has already been resolved.
- **A7 Unlimited history** (OOTP 30k messages [16]). FYI and story lines expire (X3 already says one week). Keep a compact log, not mail.
- **A8 Extra clicks to act** (FM26 press conference [5]). "Act in place" (I1) must really put the action on that line, or one click away.
- **A9 Mixing flavour into the action list** (Chirper, Frostpunk [36][39]). Story lines are opt-out and visually quieter.
- **A10 Alerts that collapse and hide critical items** (Civ VII [35]). Never fold a Decision into a summary.

## 4. Proposed default to-do item types and urgency rules

Urgency levels: **U3 Blocking** (stops all sim advancing), **U2 Due** (stops "sim to next decision" when within the warning window), **U1 Open** (no stop; listed), **U0 Log** (shown only in the owner's summary or the log).

| Type | Kind | Default urgency | Deadline / rule | Default owner (I2) | Default show |
|---|---|---|---|---|---|
| Roster illegal (over limit, short at a position, cap overage) | Decision (condition) | **U3** at the cut-down or game lock | Clears when legal; auto-fix by owner at lock | HC (roster) / GM (cap) | On |
| Contract expiring / re-sign window | Decision | U1 → **U2** 7 days before deadline | Window end | GM + policy | On |
| Trade offer received | Decision | U2 | Offer expiry (AI sets 1–3 days) | GM; your approval above value | On |
| Free-agent / waiver claim chance | Decision | U2 | Claim deadline | GM + policy | On if fits a need; else roll-up |
| Draft pick on the clock | Decision | **U3** | Pick timer | GM (board from DPP) | On |
| Holdout / player wants to talk / role demand | Decision | U2 | Escalates after N days (morale) | HC (role) / GM (money) | On |
| Injury report and replacement | Decision | U2 before game lock | Game lock | Team doctor → HC | On |
| Owner / board request | Decision | U2 | Owner sets it | Me (always) | On |
| Staff vacancy / contract | Decision | U1 → U2 | Phase end | GM (front office) / HC (assistants) | On |
| Pricing / sponsor / budget review | Decision | U1 | Phase end | Marketing / CFO | On, summary |
| Delegated action done | FYI | U0 | — | — | Owner summary line, one per job per week |
| Scouting reports in | FYI | U0 roll-up | — | DPP | Roll-up "Findings" |
| League news (trades, signings elsewhere) | Story | U1 | Expires 7 days | — | On, quiet |
| Milestones / records / media stories | Story | U1 | Expires 7 days | — | On, quiet |
| Followed-player events | FYI | U0 roll-up | Daily digest | — | Digest |

Rules:
1. **Recheck when shown**: drop any item whose trigger no longer holds (A6).
2. **Snooze** only up to the warning window of the deadline (X3). It can't hide a U3.
3. **Missed deadline → the owner decides** within policy, and a "what he did" line is written (X3, P7). If the owner is Me and nobody can act, the rule-safe default is used (e.g. a contract lapses into free agency).
4. **Cap on Decision lines**: if more than N (suggest 7) are open, propose delegating the most common type ("You've had 5 waiver decisions this week — let the GM handle waivers?").
5. **Dedupe by subject**: one line per player or deal; later events update the line instead of adding new ones.

## 5. Delegation policy types worth supporting (I2)

Grouped by shape, so each one is data, not code:

1. **Thresholds**: money ("re-sign if ≤ $X/yr", "no guarantees above $Y"), length ("max 3 yrs for age ≥ 30"), value ("trades above value V need approval").
2. **Protection lists**: "never trade first-round picks", "never cut / trade [player tags: franchise, rookie, captain]", untouchables.
3. **Age / profile rules**: "nobody over 30 on long deals", "prefer players under 26", "need minimum scout grade B".
4. **Direction** (P13): Win now / Balanced / Rebuild / Develop youth. Every delegate's choices are weighted by it.
5. **Budget envelopes**: "FA spend this offseason ≤ $Z", scouting budget split.
6. **Approval routing**: ask me if [value > V] or [involves a starter] or [age > A]; otherwise Do it.
7. **Need priorities**: positions to fill first (the GM proposes a list; the user can reorder it).
8. **Timing**: "act only in the final 48 h of the window" vs "act early" (affects the market).
9. **Exceptions per player**: "always ask me about [player]".
10. **Limits on how often**: "at most N roster moves per week" (prevents churn).

Rules: a policy is a **hard limit** (a delegate can never break it; tested), and its direction is **weighting** (the ratings decide how well he follows it). When a policy blocks the best move, the owner's summary says so: "Wanted to sign X, blocked by 'nobody over 30'". That tells the player what the policy costs.

## 6. Advisor reliability without exposing the truth (X4 + fog)

The player should **learn** who to trust from track record and from visible traits. The game should never show "accuracy 72%".

- **Confidence in words, from the advisor's own judging rating, not from the truth:** "Sure / Fairly sure / Hunch". A weak scout can be sure and wrong. Spread that confidence takes is driven by judging rating; bias moves the centre.
- **Visible bias tags** from personality (Topic 5/6 staff traits): "Loves speed", "Old-school — trusts veterans", "Cap hawk", "Protects his guys" (HC favours his own players). These say **which way** he leans, not how much.
- **Disagreement is the signal** (X4): "Ask staff" shows 2–3 views only when they differ by more than a threshold. Each view has a one-line *why* that comes from that advisor's lens ("GM: cap space in 2028"; "HC: he's our only nickel"). Agreement isn't shown, so a shown disagreement means something.
- **Track record, seen through the same fog**: a "past calls" list per advisor (last 10 recommendations: followed / ignored → result after 1 season, judged by **observed** stats and grades, not hidden ratings). This lets players build trust with true information that is noisy and delayed, and never shows true ratings.
- **Agreement with other evaluators** as a soft hint: "Scouts agree / split on this player", without saying who is right.
- **Seniority doesn't mean accuracy**: a famous name with poor judging stays poor. Media reputation and real judging are kept separate.
- **Advisors aren't neutral**: an advisor whose job is at risk or whose former player is involved has a "conflict" flag ("He drafted this player").
- **No hindsight message saying "he was right" until the result is known**, and then only through observed stats.

## 7. Metrics for a headless soak (MG36–MG37, MG43)

Per user team, per season, split by phase (preseason / regular / playoffs / offseason):

| Metric | Why | Starting target (to tune) |
|---|---|---|
| Decision items created per game-week | Noise | ≤ 5 in season; ≤ 12 per offseason phase |
| FYI + Story lines per week | Clutter | ≤ 10 visible after roll-ups |
| Share auto-resolved by delegates (Do it) | Delegation is working | ≥ 60% with I2 defaults |
| Share reaching the deadline with owner = Me (missed) | Bad urgency or too much load | ≤ 5% with the scripted user; report by type |
| Share of items dropped on recheck (stale) | A6 guard working | Logged; spikes flag a generator bug |
| Repeat items (same subject + type within 7 days) | Dedupe | 0 |
| Followed-player events not rolled up | A1 guard | 0 |
| Policy violations by delegates | Hard limits hold | **0** (test fails otherwise) |
| Delegate overrode a user-set value | A2/A3 guard | **0** |
| Blocking (U3) stops per season | "Sim to next decision" pace | ≤ 1 per week in season |
| "Sim to next decision" stops per season, and mean days between | Feel of pace (X7) | Report |
| Recommendation quality vs owner rating (correlation of rec value with true value) | Advice quality follows ratings | Positive, monotonic by rating band |
| Spread of "Ask staff" disagreement rate | X4 is not always on / never on | 10–40% of Decision items |
| Delegated outcome quality vs owner rating (e.g. contract surplus value, draft value over pick) | Results follow ratings | Monotonic by band; good owner > poor owner |
| Policy-blocked best move count | Policy cost visible | Logged with reason |
| Items by type histogram | Generator balance | Report; no type > 40% of Decisions |

Soak checks to add to tests: (1) **zero delegated actions outside policy or mode**; (2) **every auto-resolved item has a "what he did" log line**; (3) **no Decision line older than its deadline**; (4) **FYI and Story lines expire at 7 days**; (5) **the same seed gives the same item stream** (determinism).

---

## Sources
1. [FM26's Reimagined User Interface — footballmanager.com](https://footballmanager.com/fm26/features/fm26s-reimagined-user-interface)
2. [FM25 to remove Inbox, introduce Portal — AltChar](https://www.altchar.com/game-news/football-manager-25-developers-to-remove-inbox-feature-will-introduce-new-one-called-portal-aomEo7q9akK3)
3. [FM2019 inbox flooded — Steam discussion](https://steamcommunity.com/app/872790/discussions/0/3647273545685361167)
4. [Flooded with messages on shortlisted players — FM Scout](https://www.fmscout.com/q-34088-How-to-change-portal-messages-settings--getting-flooded-with-messages-on-my-shortlisted-players.html)
5. [FM26 is floundering in an interface labyrinth — Galaxus](https://www.galaxus.de/en/page/football-manager-26-is-floundering-in-an-interface-labyrinth-40507); [FM26 community frustrations — Operation Sports](https://www.operationsports.com/fm26-community-frustrations-grow-as-basic-features-remain-unfixed); [9 things FM26 needs to fix — FRVR](https://frvr.com/blog/news/9-things-football-manager-26-needs-to-fix-immediately-to-get-back-on-side)
6. [How to assign tasks to your staff in FM26 — inkl](https://www.inkl.com/news/how-to-assign-tasks-to-your-staff-in-football-manager-26); [FM27 beginner tips — games.gg](https://games.gg/football-manager-27/guides/football-manager-27-beginner-tips-new-club-checklist/); [Staff responsibilities guide — Passion4FM](https://www.passion4fm.com/football-manager-staff-responsibilities-backroom-advices-explained/)
7. [Delegating success in FM26 — footballmanager.com](https://www.footballmanager.com/the-dugout/delegating-success-football-manager-26)
8. [DoF completes signings on his own — FM Scout](https://www.fmscout.com/q-25112-Director-of-Football-completes-signings-on-his-own-.html); [Staff signing players (not delegated) — FM Scout](https://www.fmscout.com/q-24302-Staff-Signing-Playersnot-delegated.html); [DoF not signing players — FM Scout](https://www.fmscout.com/q-24382-Director-of-Football-Not-Signing-Players.html)
9. [FM22 review (staff meetings) — FM Scout](https://www.fmscout.com/a-football-manager-2022-review.html?pg=7); [FM20 backroom staff features — FM-Base](https://ghost.fm-base.co.uk/fm20-fm20-headline-features-backroom-staff)
10. [FM26 best coach for star ratings — sortitoutsi](https://sortitoutsi.net/content/75753/fm26-how-to-choose-the-best-coach-for-star-ratings-and-reports); [Star ratings guide — Passion4FM](https://www.passion4fm.com/football-manager-guide-star-ratings/)
11. [Tired of their assistant manager — VideoGamer](https://videogamer.com/features/someone-got-so-tired-of-their-assistant-manager-they-made-their-own-one); [Assistant Managers — FM Scout](https://www.fmscout.com/q-21246-Assistant-Managers.html)
12. [Meetings — FM Projects (Substack)](https://fmprojects.substack.com/p/meetings)
13. [FM24 data analytics guide — FootballGPT](https://footballgpt.co/blog/football-manager-dominate-with-data-analytics-fm24-stats)
14. [FM26 players react to removal of shouts — Operation Sports](https://www.operationsports.com/fm26-players-react-to-the-removal-of-touchline-shouts); [FM26 update brings back shouts — TheSixthAxis](https://www.thesixthaxis.com/?p=466696)
15. [OOTP forum — scouting subtab request](https://forums.ootpdevelopments.com/showthread.php?p=3947750)
16. [OOTP forum — 30,513 messages / news logs](https://forums.ootpdevelopments.com/showthread.php?p=3352247); [OOTP forum — message filter](https://forums.ootpdevelopments.com/showthread.php?p=5043835)
17. [OOTP forum — Manager's office delegation](https://forums.ootpdevelopments.com/showthread.php?p=5125022); [OOTP forum — legacy lineup control](https://forums.ootpdevelopments.com/showthread.php?p=4923961); [OOTP forum — assistant GM tasks](https://forums.ootpdevelopments.com/showthread.php?p=4273072)
18. [Front Office Football Central — CPU auto-signing FAs](https://forums.operationsports.com/fofc/showthread.php?p=2781512)
19. [Madden 22 review — GamesRadar](https://www.gamesradar.com/uk/madden-nfl-22-review); [Madden 24 review — Push Square](https://www.pushsquare.com/reviews/ps5/madden-nfl-24)
20. [Madden 26 franchise deep dive — EA forums](https://forums.ea.com/blog/madden-nfl-game-info-hub-en/madden-nfl-26---franchise-deep-dive/12299849)
21. [Madden 27 Franchise Mode — EA](https://www.ea.com/games/madden-nfl/news/madden-27-franchise-mode)
22. [Franchise Hub — EA Help](https://help.ea.com/en/articles/madden-nfl/franchise-hub/) (auto-resolve detail via search summary of the localized page; not fetched directly)
23. [Recruiting UI and AI logic — EA forums (CFB26)](https://forums.ea.com/discussions/college-football-26-dynasty-en/recruiting-ui-and-ai-logic-are-unacceptable/13071098); [CFB25 devs respond — Dexerto](https://dexerto.com/gaming/college-football-25-devs-respond-to-dynasty-sim-logic-and-recruiting-issues-2833755)
24. [NBA 2K17 MyGM frustrations — WhatCulture](https://whatculture.com/gaming/nba-2k17-8-most-frustrating-things-in-mygm); [NBA 2K16 wish list — Game Informer](https://gameinformer.com/b/features/archive/2015/06/09/nba-2k16-wish-list.aspx); [2K20 MyGM — Operation Sports](https://operationsports.com/nba-2k20-mygm-and-myleague-the-more-things-change-the-more-they-stay-the-same)
25. [Motorsport Manager review — Autosport](https://www.autosport.com/gaming/feature/7139/motorsport-manager-full-game-review)
26. [CK3 vassal management and council — Guild Order](https://guildorder.com/games/ck3/wiki/vassal-management-and-council)
27. [CK3 message settings discussion — Steam](https://steamcommunity.com/app/1158310/discussions/0/2943620809066050826); [The case for message settings — Paradox forum](https://forum.paradoxplaza.com/forum/threads/the-case-for-message-settings.1564203/)
28. [Victoria 3 Dev Diary #74 — UX Improvements](https://www.paradoxinteractive.com/games/victoria-3/news/dev-diary-74-ux-improvements)
29. [Victoria 3 Dev Diary #104 — QoL in 1.6](https://admin-forum.paradoxplaza.com/forum/developer-diary/victoria-3-dev-diary-104-quality-of-life-improvements-in-1-6.1622790)
30. [EU5 optimal automation settings — dtgre](https://www.dtgre.com/2025/11/europa-universalis-5-optimal-automation-settings-guide.html); [All automations in EU5 — Sportskeeda](https://widgets.sportskeeda.com/esports/automations-features-uses-guide-eu5)
31. [Stellaris Dev Diary 8 — Situation Log](https://admin-forum.paradoxplaza.com/forum/developer-diary/dev-diary-8-the-situation-log-and-special-projects.890612)
32. [Stellaris Dev Diary #417 — Situation Log Updated](https://patched.gg/games/stellaris/stellaris-dev-diary-417-situation-log-updated)
33. [Stellaris planet automation complaints — Steam](https://steamcommunity.com/app/281990/discussions/0/2448217320143034452); [Planet automation discussion — Paradox forum](https://admin-forum.paradoxplaza.com/forum/threads/planet-automation-discussion-thread.1537925)
34. [Civ VI review — GameSkinny](https://www.gameskinny.com/reviews/civilization-6-review-is-it-what-weve-been-waiting-for/); [Turn off recommendations — CivFanatics](https://forums.civfanatics.com/threads/turn-off-recommendations.667176)
35. [Thoughts on advisor warnings (Civ VII) — CivFanatics](https://forums.civfanatics.com/threads/happening-this-thursday-may-15-we-want-to-hear-your-thoughts-on-advisor-warnings.698158/)
36. [Two types of news in Frostpunk 2 — PC Gamer](https://pcgamer.com/games/city-builder/theres-two-types-of-news-in-frostpunk-2-bad-news-and-good-news-that-you-slowly-realize-is-actually-bad-news)
37. [Two Point Hospital advisor — Steam](https://steamcommunity.com/app/535930/discussions/0/1770385542765130889)
38. [Two Point Museum advisor filter — Steam](https://steamcommunity.com/app/2185060/discussions/0/603024075879670845)
39. [Cities: Skylines II notification icons — Steam](https://steamcommunity.com/app/949230/discussions/0/3937895474111100542); [How to turn Chirper off — GameSkinny](https://www.gameskinny.com/tips/cities-skylines-2-how-to-turn-chirper-off/)
40. [RimWorld Events — RimWorld Wiki](https://rimworldwiki.com/wiki/Events)
41. [RimWorld red alert discussion — Steam](https://steamcommunity.com/app/294100/discussions/0/1743346190292597004)
