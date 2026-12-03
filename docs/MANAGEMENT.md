# Management Side — Outline

_Created 2026-11-15, rewritten 2026-11-15 into broad topics._

## How this works
- The management side is split into **8 broad topics**. Each topic is a **phase** that we fully
  scope in its own session when its build stage gets close (see [SCOPE.md](SCOPE.md)).
- Under each topic is a **pool of ideas**: everything from the original outline plus everything found
  in the research ([research/management-feature-gaps.md](research/management-feature-gaps.md)).
- **Everything is TBD** until a topic's first pass. Then every item in its pool gets reviewed:
  keep, change, later or cut.
- Tags show where an idea came from, so we know what to look at when scoping:
  `outline` = our original outline · otherwise the game(s) it was seen in.
- **Each topic gets three passes**, each recorded in the topic's own design doc (`design/NN-*.md`):
  1. **Pass 1 — broad decisions.** Every pool item gets keep / change / later / cut, and open questions
     are listed but not answered.
  2. **Pass 2 — re-review and lore.** Re-review all decisions, answer the open questions, and fill in
     the specific content (e.g. actual cities, team names, colours).
  3. **Pass 3 — final review.** Details, exact values and tweaks, done just before the build stage.
     **Pass 3 also marks a version-1 scope for every system** (what ships first vs what grows later),
     so build stages have a clear end. The topic is then **Scoped**.
- Status values: **TBD → Pass 1 done → Pass 2 done → Scoped**.
- An idea that fits two topics is listed once, under its main home, with a "see also" note.

## Already decided (from [HANDOFF.md](HANDOFF.md))
- Management depth is **great detail**, built up in stages.
- Scale: **32 teams × 53-man rosters, many seasons**.
- A **full salary cap model** at a high level (bonus spread, guarantees, cap hits when cut, rookie pay
  scale, franchise tag), free agency bidding, AI trade valuation, staff, injuries, morale.
- Fictional league, fully renamable; no NFL/NFLPA names, logos or likenesses.
- Management systems are **data-first** (SQLite or similar) with their own headless tests.
- Unplayed games are simmed by the **same engine** as played ones.

## Topics

| # | Topic | Status | First needed (guess) |
|---|---|---|---|
| 1 | League and world | **Scoped** — [design](design/01-league-and-world.md) | Stage 4 (rules as data: stage 1) |
| 2 | People | **Scoped** — [design](design/02-people.md) | Stage 4–5 |
| 3 | Building the roster | **Scoped** — [design](design/03-building-the-roster.md) | Stage 4–6 |
| 4 | Running the team | **Scoped** — [design](design/04-running-the-team.md) | Stage 3–6 |
| 5 | Locker room and story | **Scoped** — [design](design/05-locker-room-and-story.md) | Stage 6 |
| 6 | Owner and business | **Scoped** — [design](design/06-owner-and-business.md) | Stage 6+ |
| 7 | Playing vs managing | **Scoped** — [design](design/07-playing-vs-managing.md) | Stage 3–4 |
| 8 | Interface and tools | **Scoped** — [design](design/08-interface-and-tools.md) | Stage 4–7 |

---

## 1. League and world — Scoped
_The league itself: its shape, its calendar, its rules, its history._

**Pass 1 done 2026-11-15 → [design/01-league-and-world.md](design/01-league-and-world.md).** Every item
below was reviewed there (keep / later / cut). The pool is kept for reference.

**Structure and calendar**
- Conferences and divisions (e.g. 2 × 4), season length, playoff format, championship — `outline`
- League calendar: preseason, regular season, playoffs, offseason phases — `outline`
- Generated team names, cities, colours, logos; all renamable — `outline`
- Expansion — `outline`
- Relocation, tied to building a new stadium and city subsidy — `outline`, EA NHL 17
- Rebrand without relocating — EA NHL requests
- Tiered leagues with promotion and relegation as an alternative setup — Axis Football 2026, FHM 12
- City climate and weather familiarity (cold-weather teams better in snow) — Madden 26

**Rules and rule changes**
- Offseason competition committee: proposals (OT format, kickoff, roster/practice-squad size, playoff
  field, cap growth), owners vote in their own interest, your influence sways it — NBA 2K27, F1 Manager 2022, Motorsport Manager
- Rule changes announced a season ahead and actually shift how the sim plays — F1 Manager lesson
- Late-dynasty league crises grow out of this layer (labour dispute, expansion draft, cap spike,
  ownership sale) rather than arbitrary threats — Paradox critique

**History**
- Pre-generated league history so year 1 already has past champions, records and legends — OOTP, ZenGM
- "Start in an era" option — OOTP, NBA 2K Eras, ZenGM
- _See also 8 (League Almanac)_

---

## 2. People — Scoped
_Players, coaches and staff as people: who they are, how they grow, how careers end. Includes your own career._

**Pass 1 done 2026-11-15 → [design/02-people.md](design/02-people.md).** Every item below was reviewed
there. The pool is kept for reference.

**Players**
- Ratings (physical, technical, mental), position, age, height/weight, archetypes — `outline`
- Potential (hidden or scouted), development curves — `outline`
- Peak age by position; position-specific aging curves; aging and decline; retirement logic — `outline`, Madden 26
- Development-tier changes based on performance, capped at one tier per season — Madden 26
- Development-randomness slider (how far potential can swing) — OOTP
- Guardrails on generated potential (no absurd outliers, no systematic flaws) — EA FC complaints
- Career stats, awards, Hall of Fame — `outline`

**Personality and character**
- Personality (work ethic, ego, loyalty, leadership, injury proneness…) — `outline` (needs its own deep dive)
- Hidden traits behind a coarse visible label that scouts sharpen over time — Football Manager
- Traits that carry a stress cost: acting against a trait builds stress → bounded "break" event →
  coping trait; AI teams must manage this well too — Crusader Kings III, RimWorld
- AI behaviour traits separate from ratings (Risk Taker, Quick Trigger) that shape both on-field
  decisions and off-field behaviour — Madden 26/27
- Veteran mentoring that passes personality on to rookies — Football Manager, Madden 26 "Mentor"

**Staff and coaches**
- Head coach and coordinators: schemes, play-calling style, development bonuses — `outline`
- Position coaches, scouts, medical staff; GM role? — `outline`
- Hiring, firing, staff contracts — `outline`
- Coaching trees — `outline`
- Living coaching carousel: AI coaches fired or poached, new hires change team schemes, staff explain
  why they left — EA FC 26, College Football 26/27, Madden 26
- Coarse staff ratings (e.g. 1–5 stars or a few traits) that each visibly matter — F1 Manager lesson, FM27
- Coordinator trust erodes if you ignore their game-day input; job security — Madden 26
- Unstaffed departments don't function (with clear UI warnings) — Eastside Hockey Manager
- Analytics/data department producing reports — Football Manager
- Retired players become coach/scout candidates carrying their traits — Pro Cycling Manager 26
- Staff-comparison and "player factory"/alumni reports — FHM 12

**Your career (GM / coach)**
- Your reputation; board warning before firing; getting fired continues the save — FM, EA FC 26
- Rival teams approach you; apply/interview for jobs; expressing interest elsewhere hurts your
  standing — FM, Motorsport Manager, EA FC 26, College Football 27
- Open question: does your on-field star stay with the team while the GM persona can be fired?

**Legacy across generations**
- Sons of former players (including your own character) enter the draft with inherited traits — NBA 2K27 Legacy, ZenGM
- Franchise legacy points from titles, Hall of Famers developed and draft hits → permanent identity
  traits ("QB Factory"), with upkeep/decay to limit snowballing — Crusader Kings III
- Opt-in "Dynasty Heat" challenge modifiers after a first title — Hades

---

## 3. Building the roster — Scoped
_Getting players in and out: roster rules, scouting, draft, contracts, free agency, trades, and AI general managers who play by the same rules._

**Pass 1 done 2026-11-15 → [design/03-building-the-roster.md](design/03-building-the-roster.md).** Every
item below was reviewed there. Note: scheme fit was replaced by **positional fit** (affects Topic 4).

**Roster rules**
- 53-man roster, practice squad, depth chart by position and formation — `outline`
- Injured reserve, cuts, waivers, roster deadlines — `outline`
- Auto roster-role tags (Bridge QB, QB of the Future, Mentor, Day 1 Starter) — Madden 26
- Playing time judged by snap count, not just depth-chart slot; formation subs — College Football 26
- Development path for fringe players (practice squad reps, development/spring league) — F1 Manager, FHM/EHM

**Scouting and the draft**
- Generated draft classes with college stats and backstories — `outline`
- Scouts with skills and regions; scouting budget — `outline`
- Rating ranges that narrow with scout exposure; knowledge pools per region — `outline`, Football Manager
- Scouting director as a lens on all ratings (change him and every displayed rating changes) — OOTP
- Independent league-wide consensus board to compare against your scouts — OOTP
- Scouting budget split by area (pro, college regions) — OOTP, Front Office Football
- Trustworthy auto-scout, or skippable scouting — EA NHL complaints
- Scheme-fit score for prospects and signings — FM27, Madden "Fit Finder" (_see also 4_)
- Combine and pro days tied to real ratings — `outline`
- Prospect news that moves projections; AI draft logic tuned to real draft trends — Madden 26
- Living college pipeline (transfers, returning seniors, early declarations); college all-star game — FHM 12, Madden requests
- Draft day: trading picks, AI drafting by need and value, busts and steals — `outline`
- Conditional picks; draft-day AI trade offers — FHM 12, Axis Football 2026
- Undrafted free agents — `outline`
- Shareable/importable draft classes; hidden-potential toggle — NBA 2K27, Draft Day Sports, Pro Cycling Manager 26

**Contracts and the salary cap**
- Contract terms: years, salary, signing bonus spread, guarantees, incentives — `outline`
- Incentives rated likely/unlikely to be earned, with cap effects — NBA 2K27
- Cap hits, dead money, pre/post-June-1 cuts, restructures, extensions — `outline`
- Rookie pay scale, franchise/transition tags, minimum salary — `outline`
- Rising cap, rollover of unused space — `outline`
- Negotiation: agents, demands, mood, market value, holdouts — `outline`
- Transparent negotiation where offer value dominates (avoid opaque minigames) — Madden 27 lesson
- Tracked promises (role, roster moves, no-trade) plus a GM trust/credibility score — NBA 2K27, Football Manager
- Expectation anchoring: overpaying raises the next ask; dealbreakers rise as players develop — College Football 26/27
- "Risk of leaving" view for extension candidates — College Football 27
- Players open contract talks only when willing; some signal they want out — EA FC 26

**Free agency**
- Unrestricted / restricted free agents, compensatory picks — `outline`
- Player decisions (money, contention, role, location, loyalty) — `outline`
- Transparent decision factors (mood traits, team success, facilities, market) — Football GM
- Pre-free-agency pitch window with binding promises — NBA 2K27
- Staged commitment (interest → shortlist → verbal → signed), rival battles, visit budgets — College Football 26/27
- AI bidding by need and cap space — `outline`

**Trades**
- Player and pick trades — `outline`
- AI valuation = talent × need × scheme fit × age/contract × rebuild-or-contend; cornerstones rarely moved — `outline`, MLB The Show 26
- AI-initiated offers, trade deadline, rejecting lopsided deals — `outline`
- "What would make this work?" counteroffer button; untouchables list — ZenGM
- Pending offers with delays, competing bidders, rumour mill with fog of war; trade hub — MLB The Show 26
- Make the default trade AI good rather than offering a "smarter but slower" toggle — NBA 2K26 lesson

**AI general managers**
- Multi-year cap planner; AI uses every cap tool the user has — Madden failure (CPU teams over the cap after ~2 seasons)
- Weekly AI roster audits: positional quotas, IR cleanup, depth-chart sanity — Madden failure (10+ guards, IR forever)
- Need- and fit-aware drafting; guards against quantity-for-quality trade exploits — Madden failures

---

## 4. Running the team — Scoped
_The football operation week to week: strategy, practice, facilities, health._

**Pass 1 done 2026-11-15 → [design/04-running-the-team.md](design/04-running-the-team.md).** Every item
below was reviewed there. The pool is kept for reference.

**Strategy and playbooks**
- Offensive/defensive schemes and scheme fit — `outline`
- Custom playbooks — `outline`
- Weekly game plan with opponent scouting cards, playsheets, auto-suggestion — Madden 26, Front Office Football, Draft Day Sports
- Game priority tags (A–D) that drive rest and snap management — Pro Cycling Manager 26 (_see also 7_)

**Practice and training**
- In-season progress from practice and snaps played — `outline`
- Preseason camp focus programmes (development vs injury risk trade-off) — FHM 12
- Reusable training schedules; individual training — FM27

**Facilities**
- Slot-limited, upgradable buildings, each modifying a system: training facility (development),
  medical/rehab (recovery), film/analytics room (scouting, game plans), strength and conditioning
  (aging), stadium (revenue, home field) — Motorsport Manager, F1 Manager, Football Manager, XCOM
- Facilities affect free-agent and re-signing decisions — Football GM
- Upkeep and depreciation so facilities don't snowball — XCOM, research inference

**Injuries and health**
- Injury types, severity, recovery time, re-injury risk — `outline`
- Season-long fatigue, playing through injury — `outline`
- Wear and tear from real hits (our physics engine can supply this); season and career health pools;
  "keep fresh" vs "grind it out" sub strategies — Madden 26, College Football 26
- Recovery shown as a narrowing range of weeks; weekly Out/Doubtful/Questionable — Madden 26
- Medical staff/trainer quality affects recovery and in-game risk — Madden 26

---

## 5. Locker room and story — Scoped
_How people feel and what happens to them: morale, chemistry, rivalries, events, media._

**Pass 1 done 2026-11-15 → [design/05-locker-room-and-story.md](design/05-locker-room-and-story.md).**
Every item below was reviewed there. The pool is kept for reference.

**Morale and chemistry**
- Player mood: playing time, contract, winning, coach — `outline`
- Locker-room chemistry, leaders, troublemakers, trade requests — `outline`
- Locker-room hierarchy (leaders, influencers) and social groups; upsetting a leader spreads unrest — Football Manager
- Opinions as dated, decaying reasons shown in tooltips (readable, feels fair) — Crusader Kings III, RimWorld
- Named pairings (QB–WR duo, O-line continuity) and grudges after repeated playoff exits — NBA 2K27
- Code of conduct (automatic fines/discipline), strictness advised by staff — Football Manager
- Team meetings with context-sensitive reactions; rare and consequential — Football Manager
- Approval across groups: GM, staff, players, fans, media — Madden 26

**Rivalries and events**
- Tracked rivalries (team–team, player–player) that grow from close games, eliminations and trades — WWE 2K26 MyGM
- League "storyteller" that paces events (holdout, locker-room fight, viral rookie, poached
  coordinator, owner meddling) by team state and time since the last big event — RimWorld
- Selectable storyteller personalities (steady rise / calm / chaotic); events that last and overlap;
  eases off when a team is struggling — RimWorld
- Event frequency control including off; never during games — EA FC 26
- Story weight focused on a core cast of 8–12 marquee people — RimWorld principle
- Team Culture Book: hard-to-reverse philosophy choices that shape identity, with belief/friction
  meters — Frostpunk
- Goals tied to stories so the sandbox doesn't feel dead — WWE Universe lesson

**Media**
- Press conferences / media interaction: rare, short, consequential, delegable — Football Manager lesson
- News ticker and breaking news presented as decision cards; weekly recap — Madden 27 (_see also 8_)

---

## 6. Owner and business — Scoped
_The owner, the money and the fans. Originally suggested as later/cut; research suggests keeping at least a thin version._

**Pass 1 done 2026-11-15 → [design/06-owner-and-business.md](design/06-owner-and-business.md).** Business
is now **fully in scope**: your role runs football and business, answering to the owner / board.

- Owner goals and job security — `outline`
- Owner goals in tiers (primary/secondary/stretch), including goals beyond winning — EA NHL 17, OOTP
- Multi-year owner vision/philosophy; board requests that cost goodwill — Football Manager
- Budget set below revenue, split across staff, facilities and player money — OOTP, College Football 27
- Budget, ticket prices, stadium, fans, revenue — `outline`
- Each finance line can be switched off (play the business layer or skip it) — OOTP
- Sponsors with objectives and obligations that cost something (e.g. appearances take practice time) — F1 Manager 2024, Pro Cycling Manager 25
- Marketability/popularity from success and your own performance — F1 Manager (_see also 7_)
- Caution from research: ticket pricing and owner choices that change nothing are disliked — OOTP, EA NHL

---

## 7. Playing vs managing — Scoped

**Pass 1 done 2026-11-15 → [design/07-playing-vs-managing.md](design/07-playing-vs-managing.md).**
_How the on-field game and the franchise connect. Research suggests this is where we can stand out._

- Per-game choice: play the full game, key drives only, 4th quarter only, coach-only play-calling, or sim — MLB The Show, Madden 27 Coach Mode
- Drop in and out of a simmed game at any time — MLB The Show Quick Manage
- Suggestions for which games to play by hand (game priority) — Pro Cycling Manager 26
- Development XP from snaps, grades and practice — EA FC 26 Player Career
- Morale, marketability and sponsors react to your own on-field performance — F1 Manager
- Coordinator input on game day; trust if you follow or ignore it — Madden 26 (_see also 2_)
- Locked single-position career as an optional mode (not O-line) — HANDOFF decision 13
- Legacy/family tree as the long arc of a playing career — NBA 2K27 Legacy (_see also 2_)

---

## 8. Interface and tools — Scoped

**Pass 1 done 2026-11-15 → [design/08-interface-and-tools.md](design/08-interface-and-tools.md).**
_How the player sees, finds and controls everything; sim speed; saves and editors._

**Inbox, advisors and information**
- Triage inbox ("Decision / FYI / Story"), act in place, colour-coded, digests — FM27
- Advisor council whose accuracy and bias come from staff traits — research inference, Football Manager
- Offseason calendar and checklist that teaches each phase as it arrives — research inference
- "Why" tooltips on every number — Crusader Kings III
- Dense, keyboard/gamepad-friendly layouts; fixed navigation; density modes — FM27 fixing FM26

**History and presentation**
- News feed, league stories, weekly awards, rankings — `outline`
- Stat leaders, records, team history, transaction log — `outline`
- Cross-linked League Almanac: every season, transaction, record, award, feud and career — Dwarf Fortress Legends, ZenGM
- Retired numbers, ring of honour, Hall of Fame voting stories; contract history — ZenGM
- Sim-stat sanity checks against real distributions — Madden lesson (250-catch receiver)

**Simulation and automation**
- Sim a week / to a phase / a season, keeping control of key decisions — `outline`
- Fast multi-season sim with auto-management (auto-sign, auto-cut, auto-depth) — ZenGM
- "Sim to next decision point" — Football Manager pacing complaints
- Delegation matrix: hand any chore to a named staff member, results depend on their ratings;
  delegation must actually cut messages — Football Manager, MLB The Show 26

**Tools and saves**
- Editors: players, teams, league, draft class — `outline`
- God Mode / commissioner editing, multi-team control, difficulty levels — Football GM, Draft Day Sports
- Import/export of leagues, configs and draft classes; mod support — Draft Day Sports, Motorsport Manager 2
- Save/load multiple franchises — `outline`
- Week rewind; robust saves; 30+ season soak tests before major milestones (test tiers, #20) — Madden lessons (save corruption)
- Challenge/scenario starts ("rebuild a 2-15 team with no cap space") — EA FC 26, ZenGM

---

## Research lessons to apply in every phase (for review, not decided)
- **Consequential, readable, skippable:** every system should matter, explain itself, and be delegable or skippable.
- **No meaningless levers:** if it doesn't visibly move results, fans, money or morale, cut it.
- **AI plays by the same rules:** AI teams use the same cap, roster and trade rules, competently.
- **Don't remove and re-add features;** test 30+ season saves (before major milestones, per the test tiers).
- **Anti-snowball through football's own levers** (cap squeeze on second contracts, draft order,
  aging, staff poaching), narrated, not hidden. Adapt drama, never ratings (no visible rubber-banding).
- **No monetisation in the offline career.**
- Madden anti-patterns, sources and the full research: see the report linked at the top.
