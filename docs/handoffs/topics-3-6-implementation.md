# Handoff: finish Topics 1–2, then implement management Topics 3–6 (v1)

_Written 2026-11-17 for an autonomous Claude Code run. Read this whole file first. It continues
[topics-1-2-implementation.md](topics-1-2-implementation.md): same architecture, rules and logs, extended to
Topics 3–6. Where this file is silent, that one applies._

## 1. Goal
Three parts, in order, working **without stopping for questions**:
- **Part A: finish Topics 1–2.** Apply the catch-up as milestone **MG15** on `mgmt/topics-1-2`.
- **Part B: review pack.** Prepare Topics 1–2 for Rob's review. **Don't merge.**
- **Part C: build Topics 3–6.** Build the **v1 headless scope** of Topics 3 (building the roster), 4 (running the
  team), 5 (locker room and story) and 6 (owner and business) on a new branch `mgmt/topics-3-6`. Each topic
  gets reports and viewer pages.

When the design is silent or ambiguous, **make a reasonable choice, log it, and keep going**.

Rob doesn't read C++. He reviews by:
- opening the viewer (`docs/reports/index.html`)
- reading the Markdown reports
- reading the test results
- reading the inference log

Make all four clear.

## 2. Sources of truth
**Read the design docs from `main`, not from your branch.** Your branch was cut before several design updates.
The main working tree is `E:\football`, which another session works in. **Read only**, e.g. `E:\football\docs\design\…`,
or `git show main:docs/design/03-building-the-roster.md`.

In priority order:
1. **"Pass 3" sections and the "Version-1 scope" tables** of these design docs:
   - `docs/design/03-building-the-roster.md`
   - `04-running-the-team.md`
   - `05-locker-room-and-story.md`
   - `06-owner-and-business.md`
2. The **Pass 2** sections of the same docs.
3. The pass 1 decision tables.
4. **Topic 1 rule settings (#20)** in `docs/design/01-league-and-world.md`, and the pro rules detail files:
   - `docs/research/pro-rules/03-contracts-cap.md` (contracts and cap)
   - `04-roster-transactions.md`
   - `05-league-discipline.md`
5. **Contract figures:** `docs/research/contract-figures-check.md`. Use the figures in Topic 3 pass 3, B1–B8.
6. `docs/HANDOFF.md`, `CLAUDE.md`.

Later sections override earlier ones. Where two docs disagree, follow the more recent decision and log it.
Topics 7–8 are context only (involvement levels, UI, difficulty). Don't build them.

## 3. Part A: MG15 catch-up (branch `mgmt/topics-1-2`)
Apply `docs/handoffs/topics-1-2-catch-up.md` (read it from `main`) as **MG15**, with tests. It covers:
- **Topic 1 rules data:**
  - tiebreakers
  - challenges
  - the top-51 rule
  - the missing pro rules
  - **the 2026 rulebook additions** (item 4b)
  - league sliders
- **Topic 2:**
  - route squeeze
  - hand fighting
  - the redefined aggression
  - the final preference list
  - staff ratings staying at 24
- **Lore:**
  - Timberline League
  - Corey Ashbrook
  - a block on real player names

Regenerate the reports and viewer, then commit `MG15: catch-up`.

## 4. Part B: review pack for Topics 1–2 (no merge)
Write **`docs/handoffs/topics-1-2-review.md`** on `mgmt/topics-1-2`, with:
1. **What to open first:** exact commands and which viewer views to check, in order. Point to the screenshots.
2. **Top 10 inferences to review:** pick from `topics-1-2-inferences.md`, sorted by how much they shape play or
   would be costly to change later. For each, give one line on what was chosen and what the alternative would be.
3. **Sanity numbers from the 10-season soak:**
   - rating spread by position
   - ages at peak
   - retirement ages
   - draft-class quality spread
   - tiebreaker steps used

   Flag anything that looks unrealistic.
4. **Known gaps and anything skipped.**

Commit it as `MG15R: review pack`. **Never merge into `main`.** Merging is Rob's call.

## 5. Part C scope: Topics 3–6, v1 headless
Branch **`mgmt/topics-3-6` from the tip of `mgmt/topics-1-2`** after MG15R. Build only what each topic's
"Version-1 scope" table marks as v1. **Anything that needs the real 11v11 sim** is built as a **hook**:
- a clear interface
- a placeholder model driven by ratings and seeded RNG
- a note in `docs/handoffs/sim-integration-notes.md`

This applies to injuries from contact, morale on the field, home-field atmosphere, game-plan effects and
in-game substitutions. The season runner keeps using placeholder game results, which may now read
depth charts, injuries, fatigue, morale and atmosphere so the management layers feel real.

### Topic 3: building the roster
- **Roster rules:**
  - 53 roster, 48 actives (47 unless 8 OL), emergency 3rd QB
  - practice squad with veterans, poaching, 4 players protected all season, 2 elevations a game
  - IR and reserve lists (PUP, NFI, suspended, exempt, did not report, retired)
  - waivers with order and timing
  - cut-downs to 53, 90-man offseason roster, reserve/future deals
  - trade deadline, transaction log
  - every limit is a rule setting
- **Depth chart** by position and formation package (nickel, dime, goal line, short yardage). Staff fill it
  automatically; any slot can be overridden. **Tags** are always public and AI teams react to them.
- **Contracts and cap:**
  - **Two cap models (rule setting):**
    - simple: salary = cap hit
    - full pro: bonus proration (max 5 years), dead money, June 1 designations, restructures, void years,
      option bonuses, guarantee types with vesting dates, veteran salary benefit
  - **Rookie contracts:** rookie scale, 5th-year option tiers, undrafted deals 3 years, 25 % raise cap,
    proven performance escalator
  - **Tags and tenders:** franchise / transition / exclusive tags with the July 15 deadline; RFA / ERFA / ROFR
    tenders, UFA June 1 tender
  - **Cap rules:** top-51 offseason rule, cash floor blocks, rising cap, rollover, minimums by credited
    seasons, accrued seasons for free agency
  - **Legality check every day.** Figures come from Topic 3 B1–B8.
- **Draft:**
  - generated classes 2 years ahead; juniors declare or return
  - two boards (public consensus and the scouting director's)
  - AI drafts by need + value + philosophy
  - draft-day pick trades and AI trade offers
  - conditional picks
  - comp picks: formula, rounds 3–7, max 4, tradable, plus staff-hire picks (two 3rd-rounders over two drafts)
  - undrafted free agency
- **Negotiation:**
  - asks driven by player preferences (Topic 5 S1–S2, fogged)
  - behavioural reputation of the team and GM
  - promises
  - holdouts
  - a cooling-off period (our own rule)
- **Free agency in days:**
  - verbal agreements
  - AI bidding
  - player decisions weighting preferences (money, winning, role, location, taxes…)
  - RFA offer sheets with a match window
- **Trades:**
  - AI valuation (positional draft value, contract value, age, fit)
  - AI GMs with philosophies
  - AI-initiated offers
  - a head pro scout report
  - no trades from the deadline to the new league year

### Topic 4: running the team
- **Schemes as data:** scheme families and the roles each uses; player value = position proficiency in those roles.
- **Playbooks:** a stock playbook per scheme (data, play names and concepts only).
- **Game plan model:**
  - focus, featured players, blitz / coverage tendencies, substitution policy
  - in-game recommendations go through hooks
  - opponents read your tendencies (P7)
- **Practice week:**
  - day types (off / walkthrough / shells / full pads), intensity and focus per day
  - practice limits as rules data
  - **rust**: ratings-only dip from missed snaps / pads practice / returning from injury, with a cost to
    recovery-only weeks (T2)
  - effects on development, fatigue and injury risk
- **Training:**
  - individual training and position retraining, quality from the **position coach and coordinator**
  - offseason programme with adherence from personality, offseason phases (T4)
  - training camp
- **Health:**
  - injuries (placeholder generator until the sim supplies contact): body part, severity, recovery **ranges**
    behind the fog, re-injury risk
  - the Wednesday injury report, playing through injury
  - season wear; rotation ("keep fresh" vs "grind")
  - travel fatigue with simple tiers
- **Coaches and fog:**
  - **seasonal fog bands**: every player opens each year with a band that narrows over the season, so
    regression is hidden
  - **12 coach special traits** (T1)
  - fog numbers (T5) as data
- **Facilities:** 5 types, levels 1–5, any level bought directly at a steep cost, build time, progressive
  decline, effects (U5 / Topic 4 C).

### Topic 5: locker room and story
- **Mood:**
  - dated reasons that fade (S3), shown as + / − only, size estimated by coaches (can be wrong)
  - shaped by personality and preferences (S1–S2)
  - **5 morale levels** with on-field hooks (loafing, freelancing)
  - coach influence on morale
- **The locker room:**
  - **hierarchy tiers** (team leaders / highly influential / influential / other)
  - **one social group per player** (home country counts only for a minority)
  - troublemakers, trade requests, captains
- **Team chemistry** (S4b), pairings (QB–WR, OL continuity), group chemistry boost, optional team-bonding event.
- **Locker room buy-in (F1)**, leaders taking sides (F2), **locker room atmosphere (F3)**.
- **Discipline:** code of conduct with fines, league discipline and suspensions (S5).
- **Meetings:** camp opening, post-game, exit interviews.
- **Approval:** 5 groups with 5-step labels (S7).
- **Team identity:** earned over time, with intensity that grows or shrinks (S8).
- **Rivalries:** team vs team.
- **Storyteller:**
  - events built from real league state, each with a traceable cause
  - pacing slider and core cast
  - contracts, locker room, media and on-field events
  - **press conferences only for big moments** (S6)
- **News feed, recaps, decision cards.**

### Topic 6: owner and business
- **Owner:**
  - personality on 5 scales (U3), goals (tiered + vision), **standing as a 5-step label** (U4)
  - warning, then firing
  - end-of-season review, emergency meeting, 2 one-off talks
- **Budget:**
  - built from revenue with the 90 % cash floor (U6)
  - areas with minimums / maximums
  - **business layer setting off / light / full** (U7)
- **Revenue:**
  - tickets, suites, concessions, merchandise, TV, playoffs
  - **ticket demand model** (price vs attendance vs approval vs atmosphere, so max price never wins)
- **Business staff:** 3 roles (CFO; marketing and sales director; PR director), using the existing 5 business
  ratings, with strengths and drawbacks (U1–U2).
- **Fans:**
  - 7 fan types, fan confidence
  - atmosphere → home-field hook
  - local taxes (data + preference)
  - rising cap (U8)

### Out of scope (don't build)
- **Not built:**
  - Unreal or any `unreal/` change
  - wiring anything into `sim/` (notes only)
  - Topics 7–8
  - supplemental draft, development league, agents as people, FA visits
- **Sponsors and naming rights:** not built.
- **Team-level:** player-vs-player rivalries, stress / break events, stadium projects, relocation, team sale.
- **Content:** custom playbooks, play designer.
- **Not in this run:** expanding the college list or alternate-city names.

## 6. Architecture and rules
- Same as Topics 1–2: everything goes in `mgmt/`, `data/`, `tools/league/` and `docs/`.
  - Pure C++20, doctest, no Unreal headers.
  - PCG32 seeds: same seed → byte-identical output (hash tests).
  - **Data-first:** every number, list, recipe and weight goes in `data/`.
- **The fog stays a separate knowledge layer.** Contracts, morale sizes, injury recovery and owner patience
  are all seen through it where the design says so. Nothing in the fog changes true values.
- **AI GMs play by exactly the user's rules** with the same tools. Test that an AI team's actions all pass the
  same legality checks.
- **Invariants checked every simulated day in tests:**
  - every team cap-legal (under the active cap model)
  - roster sizes legal per phase
  - no player on two teams
  - every contract year accounted for
  - dead money matches the contract math
- **Topics 1–2 viewer rules apply:** vanilla JS, no CDN, inline SVG.
  - The JSON export is a **versioned contract**. Bump `schemaVersion` and update `docs/reports/json/SCHEMA.md`.
  - **Add viewer pages:**
    - cap table per team (true vs what other teams see)
    - contract detail
    - transaction log
    - draft room replay
    - FA day-by-day
    - trade log with AI valuations
    - depth chart
    - practice week
    - injury report (true vs reported)
    - morale and locker-room map (tiers, groups, chemistry, buy-in, atmosphere)
    - storyteller event log with causes
    - approval
    - owner standing and goals
    - budget and revenue
    - fan types and attendance curve
- **Shared files:** no changes outside those folders, except new subdirectories in the root `CMakeLists.txt`
  if needed. The sim session owns `sim/`, `unreal/`, `tools/tune/` and `docs/tuning-*`.

## 7. Milestones (each ends green: builds, all tests pass, reports and viewer regenerated)
| # | Milestone | Done when |
|---|---|---|
| MG15 | Catch-up (Part A) | Every item in the catch-up note applied with tests |
| MG15R | Review pack (Part B) | `topics-1-2-review.md` written |
| MG16 | Roster rules | Roster, actives, PS (poaching, protections, elevations), IR / reserve lists, waivers, cut-downs, 90-man offseason roster, transaction log; legality tests |
| MG17 | Depth chart + tags | Packages, staff auto-fill, overrides, public tags; AI reacts to tags |
| MG18 | Contracts and cap | Simple and full models, every B1–B8 rule; worked-example tests for proration, dead money, June 1, restructure, tags, tenders, options, escalator, top-51, cash floor |
| MG19 | Draft | Classes 2 years ahead, **class-strength swings per position group (02-people.md, prospect types, added 2026-11-17)**, two boards, AI drafting, pick trades, conditional and comp picks, UDFA; draft-room report showing class strength by group across seasons |
| MG20 | Negotiation | Asks from preferences, reputation, promises, holdouts, cooling-off |
| MG21 | Free agency | Day-by-day FA, verbal agreements, AI bidding, player decisions, RFA offer sheets |
| MG22 | Trades and AI GMs | Valuation, philosophies, AI-initiated offers, deadline, pro scout report |
| MG23 | Topic 3 soak | 10 seasons of full offseasons and seasons; invariants hold every day; Topic 3 viewer pages |
| MG24 | Schemes, playbooks, game plan | Data, proficiency-based value, game plan model, tendency reading; sim hooks noted |
| MG25 | Practice, rust, training | Week planner, limits, rust, individual training / retraining, offseason programme and phases, camp |
| MG26 | Health, fog bands, coach traits, facilities | Injury placeholder, recovery ranges, Wednesday report, playing hurt, wear, rotation, travel fatigue, seasonal bands, 12 traits, facilities; Topic 4 viewer pages |
| MG27 | Mood and morale | Dated fading reasons, coach estimates, 5 levels with hooks, coach influence |
| MG28 | Locker room | Tiers, groups, chemistry, pairings, buy-in, leaders taking sides, atmosphere, captains, troublemakers, trade requests |
| MG29 | Discipline, meetings, approval, identity, rivalries | All v1 items with tests |
| MG30 | Storyteller and news | Events with causes, pacing slider, core cast, press conferences for big moments, news feed, decision cards; Topic 5 viewer pages |
| MG31 | Owner | Personality, goals, standing, reviews, warning and firing |
| MG32 | Business | Budget, revenue, ticket demand, business staff, fans, taxes, layer setting; Topic 6 viewer pages |
| MG33 | Full soak + review pack | 20-season soak with every system on; stability and sanity checks; `topics-3-6-review.md` |

If a milestone gets stuck after a real effort:
1. log what's failing in the progress log
2. make the smallest safe choice
3. move on

Never skip silently.

## 8. Git
- Work in the **existing worktree `E:\football\.claude\worktrees\topics-1-2`**, never in `E:\football` itself:
  - Part A and B on `mgmt/topics-1-2`.
  - Then `git switch -c mgmt/topics-3-6` for Part C.
- **Rob authorises a commit at the end of each milestone** on those branches. Message style: `MGn: <what>`, with
  the session's Co-Authored-By line.
- **Never push, never merge into `main`, never rewrite history, never commit build output.**

## 9. Logs
- **Inference log:** `docs/handoffs/topics-3-6-inferences.md` (same columns as Topics 1–2). Flag choices Rob
  might disagree with. **Expect many in contracts, AI valuation, mood and revenue.** Prefer data over code.
- **Progress log:** `docs/handoffs/topics-3-6-progress.md`. After each milestone record:
  - what was built
  - the test count
  - the commit hash
  - anything skipped or failing
  - the exact next step
- **Sim integration notes:** add every hook (injury contact input, morale on-field effects, atmosphere,
  game-plan / substitution inputs, rust and fatigue ratings adjustments).

## 10. Finish
When MG33 is done (or everything left is blocked), write **`docs/handoffs/topics-3-6-review.md`** with:
- the exact commands to regenerate reports
- which viewer pages to open first
- the **top 15 inferences** to review, sorted by impact
- 20-season soak sanity numbers:
  - cap use
  - dead money
  - FA prices by position
  - holdouts per year
  - trade volume
  - injury rates
  - morale distribution
  - owner firings
  - attendance and revenue spread
- known gaps

Put a short summary at the top of the progress log.
