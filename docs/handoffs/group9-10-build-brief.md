# Groups 9 and 10 build brief

_Design session, 2026-11-30. Two briefs in one file, built in order: **group 9** (owner, money, facilities), then
**group 10** (cap over time, league office, changes between seasons, spring league, league identity). For the
Management build session (Part M), the 3d session (group 10 Part S) and later the UI session (Part U). Rob starts
each part himself in that session. **Commit only on Rob's word. Never merge into main without Rob confirming in that
session.** Group 8 (mgmt/group8) merges first._

# Group 9 build brief: the owner, the club's money, facilities

_Design session, 2026-11-30. For the Management build session (Part M) and later the UI session (Part U). No sim
part: nothing here changes the sim's rules. Rob starts each part himself in that session. Commit only on Rob's word._

**Sources (approved; read these, this brief only orders and bounds them):**
- #15 owner model: `docs/design/proposals/15-owner-model.md` (Refresh O1–O8, **Rob's answers 2026-11-25**, Build
  notes). Rob's answers override the Refresh, and the Refresh overrides the older sections (§1–§7).
- #49 budget and club finance: `docs/design/proposals/49-budget-and-finance.md` (B1–B9, Rob's answers 2026-11-26,
  Build notes). #29 sponsors is folded in as **B7**; `proposals/29-sponsors.md` is history only.
- #78 facilities: `docs/design/proposals/78-facilities.md` (F1–F8, Rob's answers 2026-11-26, Build notes).
- The source of truth for anything that disagrees: `docs/design/00-systems.md` (entries 15, 49, 78, 79).

**Build on group 8.** `mgmt/group8` (#95, #13, #16, #71, #14 Part B) **merges into main first.** Group 9 starts
from main after that merge. Do not build it on today's main.

**Also settled (don't re-ask):**
- **"Conduct and culture" is called Culture** everywhere (#15 Q1; #16 already uses the name).
- **No worst-area rule and no 85 cap.** Overall standing is the weighted mean. Winning weighs more than the other
  four combined (about 0.55 against 0.45). §1's weight table and §1 steps 1–2 are superseded.
- **Grace is one rule:** fireable in any year, always after a warning (#16). Missed goals count less by patience
  (year 1: 25–75 %, year 2: 60–100 %, then 100 %). Met goals count in full. §2's table is superseded.
- **Pushback is a swap** (one for one, or one for two), agreed by odds. §5's reasons and easing are superseded.
- **Words:** personality on #24's two-ended ladder (Balanced in the middle; §7's words are the scale-end data).
  Area importance on #24's amount ladder (None · Low · Some · Strong · Very strong). Goal progress: On track · Behind ·
  Met · Missed (#7). Goal results: Well above · Above · Met · Just short · Short · Well short.
- **Three budget areas only:** Players, Staff, Facilities. Running costs (travel, equipment, scouting trips,
  marketing campaigns) are the owner's, out of sight. **No budget presets.**
- **The owner's money limits (#15 O4) live in #49 B6**, inside the Players area, and differ by owner.
- **Sponsors are one choice a season** (B7). No slots, renewals, counters, jersey patch or naming rights.
- **#79 pitching a plan is dropped** (covered by the goal swap and #49's asks).
- **Facilities:** the field is a league standard, roofs stay as in the league data, one step at a time, ageing a
  step every 5 years without renovation. A new stadium and relocation are #104.

## Where things are today (code)

**On main:**
- `owner.cpp` / `data/owner/owner.json`: five personality scales 1–20 with fog (`owner_scale_seen`); two pole words
  per scale (`scaleLabels`). **One hidden 0–100 standing** moved each game week toward a target from win share
  against last season's (clamped) share plus a fan term. Labels at 80 / 60 / 40 / 20.
- `set_goals` runs at the **new league year** (`owner_new_league_year`) from `rebuildWinShare` / `contendWinShare`
  templates; win targets are `games/2` or `games/3`. Goal stakes go straight onto standing. 60+ visions (several
  are culture-like); `naming_rights` is parked ("waits for sponsors").
- The emergency meeting is "win 2 of the next 4", −8 if missed. `owner_talk` conditions are always "win half + 1".
- The owner approval group already has one writer: `owner_week` sets `approval["owner"]` (#41). #15's gap 6 is
  closed.
- `business.cpp` `set_budget`: revenue × (1 − owner's share by motive, 15–32 %); player cash taken first as the
  cap's worth; the rest split over **seven areas** in `business.json` (`football_staff`, `scouting`, `medical`,
  `facilities`, `travel`, `marketing`, `business_staff`) by weight inside min and max, `spenderMaxBonus` lifting
  the maximums; `offBudgetM` when the layer is Off. An accepted review pitch adds `pitchAmountM` to facilities.
  **Nothing limits spending:** player cash is checked only against the cap and the cash floor (`contracts.cpp`
  `cash_floor_pace`, the floor shortfall payments).
- Readers of the seven areas: `scoutjobs.cpp` `scouts_funded` (scout count from the scouting budget, 3–6 college,
  1–2 pro), `business.cpp` fan satisfaction (marketing), `facilities_budget` (facilities). Medical, travel and
  business staff have no readers.
- No sponsor code. The marketing director exists as a business-staff role (`role_term`, `marketing_mult`).
- `health.cpp` / `data/facilities/facilities.json`: **five types** (training, medical, film, strength, amenities),
  levels 1–5, any level bought directly (`buy_facility_level`), cost 12 × level^1.6, 10 weeks a level, condition
  decline 0.25 a year without upkeep (1.5 × level). `facilities_new_league_year` runs decline, upkeep and the AI's
  upgrade from `facilities_budget`. Readers of `facility_effect`: development coaching (`coaching_input`),
  treatment (`health.cpp`), film (`practice.cpp`, `reports.cpp`), lifting wear (`practice.cpp`), free-agent pull
  (`free_agency.cpp`); `business.cpp` `amenities()` feeds family and corporate fans and suite demand.
- Travel load and penalty: `practice.cpp` `travel()`, `health.cpp` `travel_penalty`. Home crowd: `atmosphere_edge`
  into home-edge points (`franchise.cpp`).
- Exports: `franchise-owner.json` (owners, goals, standing, reviews, talks, firings), `franchise-health.json`
  (facilities).

**On `mgmt/group8` (merges first):**
- **The seat** (`seat.cpp`, `seat.h`): `owner_review_team` runs each club's review **the day after its last game**
  (`seat_reviews_due`). `OwnerState` gains `inSpell`, `spellWarned`, `finalSeason/finalWins/finalGames`, `lines`,
  `reviewedSeason`, `nextVision`. A firing needs a warning in this spell; a review that would fire without one
  gives a **final warning** (`owner/career.json` `warning`: win 6 of the first 10). `fire_gm` now hands over to
  `seat_fired`. Your tenure starts at 0 (`start_your_career`); AI GMs keep `startTenure`.
- **`owner_culture(team, size, text)`** adds straight to standing with a "Culture" line (interest in other jobs,
  listening, declining publicly). `owner_big_move` (an interview condition). `seat_contract_review`.
- `goal_met` "profit" reads `projected_operating_result` (the review now runs before the books close).
- **Staff pay** (#13): `staff_life.cpp` `budget_room_m`, `staff_requests.cpp`, `av_soak.cpp` read
  `budget["football_staff"]`. **Your salary** is added to staff payroll (`staff_career.cpp` `staff_payroll_m`).
- Staff approval (#13 S4) blends ties and morale in `culture.cpp`.

## Part M: Management build


### M1. #15 owner model (first: #49 reads standing and the Money area)
Build per #15's Build notes, read through Rob's answers 2026-11-25 and the Refresh:
1. **Five areas** (Winning, Development, Culture, Goals, Money), each its own hidden 0–100 score, a 5-step label and
   an arrow. Inputs per §1's table and O2 (Culture: broken promises, #87 buy-in, #41 staff and media approval,
   incidents, unhappy / checked-out / holdout players, the interview panel, interest in other jobs, culture goals).
   Development reads **visible facts only**.
2. **Overall** = the weighted mean. Winning about 0.55, the other four 0.45; personality shifts the four among
   themselves and nudges Winning a little. No cap, no worst-area rule. `standing` stays as a derived field for saves
   and the approval group.
3. **Feed #16, don't duplicate it.** `owner_culture` writes the **Culture area** instead of overall standing. Firing,
   the spell, `spellWarned`, the final warning and `seat_fired` stay as group 8 built them; only **overall** fires.
4. **Meetings:** overall falls to Low (as now), **or any single area falls to Very low** (a warning about that area
   only, no firing risk unless overall is also Low or Very low). The condition comes from §6's table by area; −8 in
   that area if missed. At most one meeting a season. The **final warning's condition** also comes from the table
   (replaces `career.json`'s fixed win 6 of 10).
5. **Grace** per Rob's Q2: missed goals discounted by patience in years 1–2; met goals in full. Remove
   `minSeasons`. The first season's expectation is judged on the inherited roster (§3).
6. **The yearly expectation** (§3): the blend, market and owner terms, clamp 0.25–0.75, the headline ladder, a Why?.
   Roster projection from the public power ranking; until that exists, `team_strength` rank with noise. The Winning
   area's weekly target uses it. First read at the review, fixed at camp opening.
7. **Scaled goals** (Q3): steps from the target; below, the full amount a step (win goal 4, secondary and stretch 2,
   culture 1); above, half a step, then a quarter, then flat; playoff wins about +1 step each. Stakes land in Goals
   (culture goals in their own area).
8. **Goals set at the review** (`owner_review_team`), not at the new league year. New `owner_season_start` at the
   `camp` event: fix the expectation and targets, draw **culture goals** (0–2 by involvement, filtered by the club's
   situation; the vision may add one), open the swap.
9. **The swap** (Q5): one goal a season at camp; one for one (he offers 2–3) or one for two; odds by fit and
   standing; a refusal costs a little, an accepted swap nothing; never for meeting or talk conditions. The owner may
   reopen a goal himself at no cost (§5). AI GMs swap by #44's aggressive ↔ cautious scale (O7).
10. **Talks:** the condition matches the topic (§6). **Business layer Off:** Money greyed, its weight spread.
11. **Hot seat** news only through #63's leaks, at Low or below (O5). Other teams' standing is never shown.
12. **Data:** `owner.json` blocks `areas`, `grace`, `expectation`, `cultureGoals`, `pushback` (the swap),
    `meeting`, `scaleWords` (replaces `scaleLabels`). **Export:** areas, expectation, culture goals, swaps,
    warnings. **Save migration:** every area starts at the old standing; the expectation at the next camp.

### M2. #49 budget: three areas, the letter, moves, limits
Build per #49's Build notes:
1. **Three areas** in `business.json` (Players, Staff, Facilities); the other operating areas become the owner's
   running costs. `set_budget` becomes the owner's letter: total (forecast revenue × (1 − his share) × goodwill),
   each area's **floor and ceiling**, his **starting split** by personality (B2). The Players floor covers the
   league's cash floor.
2. **Committed and Free** per area in `BusinessState`, and the **next 3 years'** commitments per area against a
   forecast. Next year's commitments over its ceiling stand; that area takes nothing new until it fits.
3. **Moves** (B3): any free money, any time, within the source floor and the target ceiling. No cost, no delay.
4. **Every money action checks its area:** player cash at every signing (`contracts.cpp`, free agency, extensions,
   UDFA, waivers); staff hires and raises against Staff (replace `football_staff` in `staff_life.cpp`,
   `staff_requests.cpp`, `av_soak.cpp`); facility starts against Facilities. A deal that doesn't fit can't be offered,
   with the "$6M free, this needs $14M" line.
5. **Ask the owner** over a ceiling (B3): straight up, or a share of next year (up to 100 %); Yes · No · Counter
   with a bigger share; odds by spending, motive, standing, a pride owner, a star, a recent no. A to-do Decision.
   The payback is its own line in next year's letter.
6. **The comfort line** (B6, #15 O4): guaranteed money and its length against a line from spending, motive and
   revenue; over it needs his OK by odds; the cash floor raises it. Your delegated GM never asks; it comes to you.
7. **Growth** (B4): goodwill from standing at the review, about −5 % (Very low) to +5 % (Very high), on the total,
   floors and ceilings alike. A new GM's first year uses neutral goodwill.
8. **Unspent money** (B5): back to the owner; he keeps a share (20–60 %) by personality and performance, which
   feeds #15's **Money** area; the rest goes into next year.
9. **Scouts:** a hard cap on scouting personnel (placeholder 6 college + 2 pro), paid from Staff. `scouts_funded`
   stops reading a scouting budget; a short Staff area stops new scout hires, it never fires scouts.
10. **Business layer** (B8): Off keeps the areas, floors, ceilings and moves, with the simple success rule (+3 % a
    playoff season, +6 % a title, −3 % a losing season, inside a band). Delegate: budget moves stay with you.
11. **AI teams** (B9): the same rules; moves by #44 philosophy and #54 plan before free agency and the staff
    carousel.

### M3. #49 B7 sponsors: one choice a season
1. Right after the letter, before free agency: the **marketing director** brings **three one-year offers**, two with
   a cost and one safe, drawn from the **pool of 21** (S1–S3, C1–C18) in a new data file. Turning all down is
   allowed.
2. His quality scales the offers **and** the truth of his risk words ("a slight / some / a good chance"). Never a
   number on screen.
3. Each cost uses an existing system: fan losses as fan revenue on the fitting type, back over about 3 seasons;
   morale, workload, programme slots, camp quality, media approval, Culture, next year's budget. Discounts are fixed
   amounts (C1). C5 locks Facilities for the year. C13 and C14 settle at the season's end.
4. Generated fictional sponsor names only. You decide unless delegated to the marketing director; AI teams pick by
   owner and GM leanings. Off: the choice still happens.

### M4. #78 facilities
Build per #78's Build notes:
1. **Groups and sub-facilities** (F1): Stadium, Training facilities, Player amenities, Player services, each
   sub-facility with its own level, word, projects and upkeep. Migrate the five types: training → practice field,
   medical → medical centre, film → team rooms, strength → weight room, amenities split into the player and stadium
   sides (`business.cpp` reads the stadium side).
2. **Effects** (F3): today's effects with the last step smallest; every new sub-facility's job uses an existing
   reader (fans by type, revenue streams, atmosphere, fatigue and travel in `practice.cpp` / `travel_penalty`,
   injury odds, mental growth, room cohesion #87, morale, #13 candidates' interest, free-agent pull). Team charter
   and road hotels move from the owner's running costs into Facilities.
3. **Projects** (F4): one step at a time, each step dearer (today's curve); build time by size band; works at its
   old level while built; one project per facility at a time; **renovate** resets the clock. Paid from Facilities
   **over the build** (#49 committed money). C1's discount on one project that reaches its size. Replaces
   `buy_facility_level`'s direct jump.
4. **Upkeep and ageing** (F5): upkeep committed first at the new league year, higher at each step; a step lost every
   5 years since the last renovation or upgrade, never below the lowest. Replaces the condition decline.
5. **Words and arrows** (F2) on #70's ladder, a Why?; a **league ranking** 1–32 overall and per facility (F6).
6. **AI teams** (F7): by owner spending and GM plan; renovate before upgrading; ask their owner the same way.
7. **Export:** words, arrows, ranks, projects, upkeep for the UI. **Save migration:** each new sub-facility starts
   at the level of the type it came from, or the league's start range.

### Each step
Tests, a soak with 0 FAIL, the review and inferences files, and a plain summary for Rob. The soak checks:
- **#15:** GMs fired a year 2–7; firings with no warning in that spell 0; mean tenure at firing 3–6 seasons;
  firings where the worst area was not Winning 10–35 %; end-of-season overall labels Very high 5–15 % · High
  20–35 % · Neutral 30–45 % · Low 10–20 % · Very low 3–10 %; expectation accuracy ≤ 2.5 wins; teams above / in /
  below their band about 35 / 25 / 40 %; swaps accepted 35–60 %; culture goals met 40–65 %; emergency meetings 4–10
  a season; GMs fired in their first season only after a warning, rare (under about 5 % of firings).
- **#49:** big free-agent bonuses no team above about 4, league average 1–2; no team with more than about half its
  roles elite; budget after a title about +8 %, after a losing season about −5 %, then back toward the market's
  level; richest vs poorest spread doesn't widen beyond today's by more than 10 % over 20 seasons; no team stuck
  under a floor; downward loops (three losing seasons recover within about 4; none below about 70 % of its market's
  level); hoarding (a year of no spending funds no more than about one big project); every team meets the cash
  floor.
- **#78:** every word in use, no drift to all State of the art or all Outdated over 20 seasons; a poor market can
  hold Good or better in 3 of 6; best vs worst facilities noticeable on wins but smaller than a good coaching
  staff's; no AI team going broke on projects.

## Part U: the UI session (after M2 for money, after M4 for facilities)
On proto/ui from the exports. **Results-only UI: no 3D.**
- **Business → Owner** (#15 "What you see"): header strip (personality words with the fog meter, overall label and
  arrow, tenure, the grace tag); "Where you stand" by area with importance words and Why? (+ / − lines only); "This
  season" (the expectation line with Why?, the goals table with progress words, culture goals marked); the vision;
  the band history chart; the context column. Home card; the camp check-in Decision (Accept / Swap); the review's
  per-area report-card lines.
- **Club → Budget** (#49): three bars with floor and ceiling marks, Committed and Free, the Move control, 3 years'
  commitments, Why? on the total; the owner's letter; the ask-the-owner Decision; "free money in this area" on every
  offer, hire and project; the sponsor choice (three cards, the director's words).
- **Club → Facilities** (#78): group cards opening to sub-facility cards (word, arrow, one-line job, league rank,
  upkeep, Upgrade · Renovate with cost and time before you commit); facility rank and owner words on the team page.

## Not in scope (rules)
- **No new ratings, owner scales or preferences** (#15, #49, #78).
- **No worst-area rule, no 85 cap, no slower area pace** (Rob's Q1, Q2).
- **No re-build of #16:** the seat, firing, warnings, the job market and your salary stay as group 8 built them;
  #15 only feeds them.
- **No accounting:** no running-cost areas, no budget presets.
- **No sponsor slots, renewals, counters, jersey patch, naming rights or real brands.** Stadium names stay fixed.
- **No new stadium, relocation (#104), season tickets (#105), field surfaces, roofs or weather in practice.**
- **No owner budget news (#103) or ribbon-cutting news (#106)**; backlog.
- **No cap or contract counting changes** (#40, #17). **No sim rule changes.**
- **No 3D work** in Management or UI. No NFL names.
- **Claude writes all C++. Commit only on Rob's word. Don't touch other sessions' files**; the untracked
  `unreal/Football 5.8*` folders and r*.png stay as they are.

## Order
1. **Group 8 merges into main** (Rob's word).
2. **M1** (#15) on the merged main.
3. **M2** (#49 areas and limits) → **M3** (sponsors) → **M4** (#78, needs M2's Facilities area).
4. **Part U** after M2 (owner and budget screens), the facilities screen after M4.

## Settled by the design session (2026-11-30; these were the draft's open points)
1. **Your salary** stays where group 8 built it: the front-office line of the Staff area (00 entry 49 and #16 win
   over #49 B1's older wording).
2. **The marketing budget's fan lean** moves to the **marketing director's rating** (he's paid from Staff); there is no
   marketing money for you to set.
3. **Scout cap:** 6 college + 2 pro (placeholder), paid from Staff; a short Staff area blocks new hires only.
4. **No review pitch:** #79 was dropped after #49 and #78 were written; the camp swap and #49 B3's ask replace it.
5. **#15's first-season soak target** becomes "only after a warning, rare" (above).
6. **00-systems §14** is refreshed to match #15, #49 and #78 (done in the design session).
7. **Four facility groups** (Stadium, Training facilities, Player amenities, Player services), per 00 entry 78; no
   surface or roof projects.
8. **No build disruption:** a facility works at its old level while built (F4); the project shows cost and time only.
9. **Retire the `naming_rights` vision** (B7 has no naming rights).

---

# Group 10 build brief: the cap over time, the league office, the spring league, changes between seasons, league identity

_Design session, 2026-11-30 (draft). For the Management build session (Part M), the 3d session (Part S) and later the
UI session (Part U). Rob starts each part himself in that session. Commit only on Rob's word._

**Sources (approved; read these, this brief only orders and bounds them):**
- #17 cap changes: `docs/design/proposals/17-cap-changes.md` (sections 1–7, AI teams, Rob's answers 2026-11-27, Build notes)
- #83 the league office: `docs/design/proposals/83-league-office.md` (design 1–5, Rob's answers 2026-11-27)
- #18 changes between seasons: `docs/design/proposals/18-between-seasons.md` (sections 1–11, Rob's answers 2026-11-27, Build notes)
- #84 other leagues: `docs/design/proposals/84-other-leagues.md` (design 1–6, Rob 2026-11-28)
- #23 league identity: `docs/design/proposals/23-league-identity.md` (sections 1–5, Rob's answers 2026-11-27, Build notes)
- Soak targets: `docs/design/proposals/20-soak-register.md` (rows #17, #18, #23, #83, #84; all "no system" or "missing" today).
- The source of truth for anything that disagrees: `docs/design/00-systems.md` (entries 17, 18, 23, 83, 84).

**Also settled (don't re-ask):**
- **#17:** no phase-in (a TV jump lands in full); the cap never falls; no league-wide 95 % minimum (each team's 90 % is
  the only floor); the floor is cash; streaks are odds, no hard guard; the minimum salary grows with the cap; Fixed %
  growth is a Custom option. Pro timing: a December range, the exact cap on cap day in late February.
- **#17 Q9 / #18 Q11:** the extra game starts the season after its vote like any change; passing it during TV talks
  only nudges the deal's odds.
- **#18:** just a vote. Top 3 proposals, a Yes / No toggle each; no lobbying, swaps, leanings or own proposals; no
  Off / Slow / Normal setting. 3/4 of teams to pass. In force the season after the vote. Overriding a result switches
  the save to Commissioner mode. The cap, contracts and sliders are never voted. At most 20 games.
- **#83:** just a commissioner. No appeals, no coach or team fines, no contract disputes, no tampering. He changes only
  by retirement or an owners' vote.
- **#84:** just the spring league, results only (no 11v11 sim). Players can leave for an FLA deal at any time.
  No allocating your own players.
- **#23:** a rebrand is your decision (no owner talk); no blockers on names you type; the stadium name changes only at
  team creation or with a relocation (#104), never in a rebrand; the founding year stays the slot's; the shipped
  history is shown at setup, never generated; "generate fresh" is for your team only. AI rebrands are in.

## Where things are today (code)

**Main**
- **Cap:** `rules/classic-pro.json` `leagueAndCap`: `capAmount` 325,000,000, `capGrowthPercent` 6.0,
  `capFloorPercent` 90, `capFloorBlockYears` [2024, 2027, 2031], `leagueCashFloorPercent` 95, `capRollover`.
  `business.cpp` `business_new_league_year` fixes caps for s and s+1 and sets s+2 from league revenue growth
  (clamped by `business.json` `capGrowth` 0–10 %), **only when the business layer is not Off**; otherwise
  `contracts.cpp` `league_cap` projects a flat 6 %. `inflation()` = `revenueGrowth` 0.06 compounded, read by every
  money figure. The floor shortfall is paid to players at block end (`contracts.cpp` ~1208); the 95 % league line is
  computed there too. AI tools exist: `ai_front_load`, `ai_make_cap_room`, `ai_resign_standin`, flat `raisePerYear`.
  The Off setting is league-wide: with it Off no team's revenue is computed at all.
- **Discipline:** `culture.cpp` `league_discipline_week` (after each game, playing teams only), `league_discipline_daily`
  (ruling after `investigationDays` 14; conduct 1–3 games, PED ladder 6 · 10 · 17, recreational fine; **an appeal roll,
  `appealChance` 0.3**), `flagrant_fouls` (weights by 20 − professionalism, fines doubling), `conduct_week` (team fines).
  Professionalism today is a linear `lowProf` factor below 10. No commissioner, no offseason rolls.
- **Rules:** `load_rules` reads one preset (with `extends`, the patch mechanism #18 reuses) into `League::rules` once at
  league load; no rules history by season. **The sim bridge never passes management's rules to the sim:**
  `sim_bridge.cpp` builds `fsim::GameSetup` with the sim's own default `fsim::Rules` (`sim/include/footballsim/game.h`).
  `seasonGames` 16 (classic; modern-pro doesn't change it), `preseasonGames` 4 (modern 3), `playoffTeams` 12,
  `playoffByes` 2. The schedule generator reads `seasonGames`. No neutral-site games.
- **Calendar:** `data/league/year.json` has the league year, draft (day 1 for #23's unveiling), UDFA, combine,
  season end, awards. **No** December projection, cap day, TV talks, annual meeting, Black Monday or spring league dates.
- **Teams:** `data/league/teams.json` keyed by team id (no slot id; the id stands for the slot), `founded` read by
  `business.cpp` (old clubs' hardcore fans). `cities.json` covers the default 32 only. No set history, no almanac, no
  setup flow in mgmt (the league comes from `generate_league` and a config); proto/ui reads the export.
- **Pool and scouting:** free agents in `fa_pool.cpp`; unsigned veterans retire (`franchise.cpp`
  `unsigned_veterans_retire`); game growth in `development.cpp` reads game share; scout jobs in `scoutjobs`; tape reads in `fog.cpp`.
- **Schemes:** `schemes.json` `weight` sets how often a generated coordinator runs a scheme. No trend or counter code.
- **Owners:** `owner.cpp` has standing and the five scales incl. **motive** (Pride ↔ Profit, `owner.json`).

**Branch mgmt/group8 (not merged; worktree `.claude/worktrees/topics-1-2`, 8 commits ahead of main)**
- M1 #95 coach tendencies (the GM `aggressive` scale is the person's **Aggression**), M2 #13 staff loop with **the
  carousel** (`staff_life.cpp`: hiring score `club_read`, permission, firing), salaries and reputation, M3 #16 your
  career (`seat.cpp`), M4 #71 person page, M5 #14 Part B. `person.h` holds the shared person pieces (career jobs,
  mood reasons). `business.cpp` gains `projected_operating_result`.
- Group 10 reads it: Aggression (#17 AI planning, #18 AI votes), the carousel's hiring score (#18 trend and fashion
  terms), coach salaries (#18 hot profiles), the person layer (#83's commissioner), staff cap management (#17 projection).

**Group 9 (#15 owner model, #49 budget and club finance, #78 facilities) is built before group 10.** Group 10 reads:
- #49: the three areas (Players, Staff, Facilities) and the owner's letter (the Players floor must cover the cap floor,
  #17 guardrail 3); operations are the owner's (he pays a missed floor and the rebrand, outside your budget); team
  sponsors are local revenue (#17 local term); the marketing director softens a rebrand's fan dip (#23); league revenue
  feeding next year's budget.
- #15: owner motive in AI votes (profit owners favour revenue items, #18), the Money standing (#17 guardrail 5),
  owners' votes at the annual meeting (#83's commissioner).
- #78 / #104: stadium openings as dated events on the same timeline (hook only).

## Part M: Management build
Start from main once mgmt/group8 and group 9 are merged (merges on Rob's word).

### M1. The league timeline and rules by season (first: #17, #18 and #23 all add dated events; #18 changes rules)
1. **One league timeline:** dated league events in the save (#18 section 10): TV talks and deals, cap projection and
   cap day, proposals published, annual meeting, rule and schedule changes with their effective seasons, rebrand
   unveilings, spring league dates. New calendar entries in `year.json` (annual meeting late March, after the new
   league year; the December projection; cap day late February; Black Monday if group 8 has none).
2. **Rules by season:** the active `Rules` gets a dated history; pending changes apply as a patch over the base at the
   new league year (the same mechanism as Modern pro's `extends`). The schedule generator reads the season's games.
3. **Hand the season's rules to the sim** through the bridge (`fsim::GameSetup::rules`), mapping every key the sim reads
   (Part S lists them). Until a key is mapped and documented in `docs/rulebook.md`, it is not votable (#18 section 5).
4. Versioned save migration (09 7c).

### M2. #17 cap changes (before #18: TV talks carry revenue items; before #23: the price index prices a rebrand)
Build per #17's Build notes, read through Rob's answers:
- **Year types** (Flat 15 % 0–2 %, Normal 65 % 3–6 %, Big 20 % 7–10 %), last year's type ×1.5 then renormalised;
  growth drawn evenly in the band; the cap rounded to $0.1M; it never falls.
- **League price index** replaces `revenueGrowth`: grows by each year's base growth; `inflation()` reads it.
- **Local term** (last season's league local revenue growth − index growth) × local weight, clamped ±1.5 points.
- **TV deals:** length 5–11 (weighted 7–9); the save's running deal has 1–8 seasons left; jumps Modest +4–8 % (35 %),
  Solid +9–15 % (40 %), Blockbuster +16–28 % (20 %), Disappointing 0–3 % (5 %); fan confidence, international fans
  and games per season shift a category; talks open at the start of league year E−1; signed on a random date October
  E−1 to February E; the jump hits the cap for E+1, in full.
- **Timing:** December range (your staff narrow it by the best cap management among GM, assistant GM and president of
  business operations: 20 → about a third of the public range, 1 → the public range, with a small bias); cap day late
  February exact. Nothing fixed further ahead (today's code fixes two ahead).
- **The cap step runs whatever the business layer is** (principle 6); AI teams run their business as Delegate.
- **Floor:** 90 % of the block's caps in cash; remove `leagueCashFloorPercent` and the league-wide line; a missed floor is
  paid by the owner (not the players), against your Money standing (#15). The other guardrails: floor tracker data
  (cash so far, yearly spend needed, On track / Behind / Short), staff warning and a to-do in a block's last two years,
  the owner's Players floor covers it (#49), Plan mode shows it (#54).
- **AI:** plan with this year's and next year's exact caps and their staff's projection after; Aggression picks the
  low end or the midpoint; flat year → front-load more (`frontLoad` useShare toward 1.0), fewer restructures and void
  years; big year or jump → extend core players before it, back-load; `raisePerYear` becomes the projected growth;
  players prefer shorter deals before a jump (length term, by financial ambition); AI fixes a floor miss inside the block.
- **Setting:** `capGrowthModel` revenue (default) | fixed (Custom only; locks at save start).
- Events and news: December projection, cap day, TV talks open, deal signed. A commissioner quote once M3 exists.

### M3. #83 the league office (before #18: he sets the ballot)
1. **The commissioner:** a person on the person layer (#27, group 8) with **Strictness** (lenient ↔ strict) and
   **Consistency** (erratic ↔ consistent) as words. Changes on retirement or an owners' vote at the annual meeting.
2. **Rulings:** keep each range; strictness picks the point, the player's history and media heat (#55) push it, consistency
   adds noise. **Remove the appeal roll.** Rulings are news with a quote; yours are to-dos.
3. **Who gets in trouble:** professionalism multiplier ×0 (20), ×0.1 (17), ×0.4 (15), ×0.9 (12), ×1.3 (10), ×5 (7),
   ×10 (5), ×20 (3), ×36 (1), smooth between (data). Base rates halved: conduct 0.0125 %, recreational 0.02 %, PED
   0.0075 % a player-week; team conduct 0.15 %. The same curve for team conduct fines and flagrant fouls.
   **Offseason weeks** roll league incidents at half rate (today they roll only after games); team conduct fines stay
   in-season and in camp.
4. **The ballot hook** for M4: the commissioner picks the top 3 and gives a stance (strict leans to safety items).
5. League office card data: commissioner, his two words, recent rulings; the almanac keeps each era.

### M4. #18 changes between seasons
Build per #18's Build notes, read through Rob's answers:
- **Calendar:** proposals drafted Black Monday → combine; published at the combine (FYI); vote at the annual meeting
  (a stop only with a ballot); in force the next league year's season; "New this season" and the Handbook update.
- **Catalogue** (`rules/committee.json`): rule keys, steps, triggers, who-benefits tags, role value nudges, league
  stance, ratchet flag, cooldown (a failed proposal waits 2 years; a narrow fail returns likelier). 2–4 proposals a
  year, ballot of 3, supermajority `ceil(0.75 × teams)`. **Only keys the sim reads (M1.3) enter it.**
- **Triggers** from league stats over 2 seasons (scoring below 20 or above 26 points a team, injuries, kick returns
  under ~40 %, coin-toss winner over ~60 % in overtime, a team or tactic far above the league, replay overturns,
  revenue items during TV talks).
- **AI votes:** roster and scheme at the affected roles, head coach's Aggression, a dynasty is a target, the
  commissioner's stance, owner motive (#15), a little noise. **Override** asks, then switches to Commissioner mode
  (permanent badge; Commissioner mode doesn't exist in code yet: add the flag and badge).
- **Valuation:** analytics-end GMs (#44) apply role nudges at the announcement, old school after one season; after the
  first season the measured effect replaces the nudge.
- **Schedule changes:** +1 game (preseason −1; at most 20), only proposed during TV talks; a second bye at 18+ games;
  international games (default 2 a season) at neutral cities, volunteers then rotation (once in 4 seasons; the 4
  European teams' home games count), refusing needs a reason once in 4 years; playoff field 12 → 14 with byes 2 → 1.
  Travel rules hold (no back-to-back transatlantic trips). Bye spread waits for 01 Q3b.
- **Scheme trends:** share and success per family (champion counts double); a trend term in coach hiring (group 8's
  hiring score), new coaches' scheme `weight` drifting to hot schemes, role demand by scheme share (#9); counters when an
  offensive family passes ~35 % (a counter table in `schemes.json` from football-philosophy/09-counters.md); fading
  after 2 seasons of lower success.
- **Carousel trends:** a fashion term for profiles like recent successful hires; champions' coaches most asked for;
  hot profiles ask for more (#13 salaries).
- **State of the League report** data (one a year, after awards) and almanac eras.

### M5. #84 the spring league (independent; can run beside M4)
- 8 fictional teams in US cities without an FLA team (names as data), March to June, inside the FLA offseason; results
  only: scores, standings and stat lines from ratings and role.
- Who goes: undrafted rookies and cut players unsigned after a few weeks, by age, ask and where he'd start.
- Reps count toward growth like an FLA backup's (late bloomers); new tape narrows scouts' reads (#25); a pro scout can
  be assigned to the league.
- He can leave for an FLA deal any time through normal free agency (#40, #81); the unsigned stay in the pool with this
  spring's tape. AI teams scout and sign by philosophy (#44) and need.
- Other leagues page data (standings, leaders, top FLA prospects), stats on player pages, news.

### M6. #23 league identity (last: reads #17's price index, #49's marketing director and fans)
1. **Slots and identities:** split `teams.json` into slots (slot id, city, division position, rival slot, founding year,
   history key) and identities (name, colours, logo id, stadium local name, concept); configs reference slots; each slot
   keeps an identity list by season. Keep the export's team fields so proto/ui still reads it (add the slot id).
2. **Build your own team** (a setup option in mgmt for the UI's step 4): any slot; a typed city name over the slot's
   place data; name, colours (contrast check within the division), a library logo, stadium name; Continue or Relaunch
   (display only); optionally generate your team's players and staff fresh with the league generator.
3. **Rebrand:** offseason (season end to the draft), unveiled on draft day, in force next season; name, colours, logo,
   concept (not city, history or stadium name); $8M (2027 prices, grows with the price index) paid by the owner; hardcore
   and core fans dip by the old identity's age and titles (more again within 5 seasons), casual, family and
   international rise; merchandise bump 1–2 seasons; throwback at half cost, liked by hardcore fans, smaller bump.
4. **AI rebrands:** about one every 10–15 seasons league-wide, from a hand-made fictional pool per city (build the pool now: Rob 2026-11-27, "AI rebrands: in").
5. **Logos library** and name checks for shipped and pool names. Set history display waits for the history loader
   (stage 5–6); store the Continue / Relaunch choice now.

### Each step
Tests, a soak with 0 FAIL, the review and inferences files (`docs/handoffs/mgmt-group10-review.md`,
`mgmt-group10-inferences.md`), and a plain summary for Rob. Add each check as a #20 register row:
- **#17** (50 seasons × several seeds): mean cap growth 5–7 %, sd 3–5 points, flat 10–20 %, big 15–25 %, 3 of a kind
  in a row under 2 % of runs, never falls, no two seasons equal to 0.1 %; TV deals every 5–11 seasons, all four sizes
  seen; teams over the cap after compliance 0; floor shortfalls ≤ 2 teams a block; dead money in band through flat
  years; top-5 FA APY share within ±15 % across jumps; more core extensions before a jump than after, more front-loads
  before flat years.
- **#83:** suspension lengths spread across each range, strict eras measurably longer; league incidents a season in a
  band (set with #20); no incident at 18+ professionalism.
- **#18** (30 seasons × several seeds): proposals 2–4 a year, passed 3–8 a decade, some years none, flip-backs within
  5 years under 1 per 30 seasons; scoring stays in band; return rate and returner value follow the kickoff rule; no
  offensive family above 50 % for 5+ straight seasons, 3+ families with 3+ teams every season, champion's scheme share
  rises then falls within ~6 seasons; dynasty measures (targets with #20); travel rules never broken.
- **#84:** a few players a season return to the FLA; a few start within 3 seasons; late bloomers a handful a decade.
- **#23:** a 20-season run with a rebrand in year 3: history, records and almanac continuous, fans recover in ~2–3
  seasons, merchandise bump visible; every shipped and pool name passes the name check.

## Part S: the 3d session (sim)
Small; no new rules logic. Update `docs/rulebook.md` with each change.
1. **Take the season's rules from management:** confirm which `fsim::Rules` fields correspond to management's rule keys
   (kickoff touchback spot, two-point spot, overtime length, play clock, timeouts and so on) and list, per #18 catalogue
   row, whether the sim reads it today. Only those rows become votable. Rules the sim doesn't read stay off the ballot
   (no new sim code for them in this group, #18: "Rule changes need no new sim code by design").
2. **Neutral-site games** for international games: a `GameSetup` flag with no home side (home edge with #90 later).
3. Soak: league averages unchanged when the passed rules equal today's defaults.

## Part U: the UI session (after M2–M6)
On proto/ui from the export. **Results-only UI: no 3D.**
- Cap table: season columns ("2028 $346.2M · Normal", "2029 projected $359–371M"), the TV marker, the floor tracker
  with its word; cap day and December to-dos.
- League → News: the League office card; rulings to-dos.
- The ballot page (Yes / No per proposal, what it changes for you), results with the tally and Override (warns about
  Commissioner mode); Handbook "Coming next season" and rule history; State of the League report.
- League → Other leagues page; spring stats on player pages.
- Setup step 4: Build your own team (slot, city, identity, history) with a live card preview. The Brand view on
  Business → Tickets and fans (usable when the business layer is Off: a rebrand is your decision; the owner only pays), the "New identity unveiled" to-do, identities
  by season on the team History tab.

## Not in scope (rules)
- **No CBA, lockouts or a falling cap** (league crises, later). **No phase-in.** No league-wide 95 % rule.
- **No lobbying, own proposals or rule-change setting.** Never vote the cap, contracts or sliders.
- **No appeals, coach or team fines, contract disputes or tampering.**
- **No spring league 11v11 sim, own drafts or finances, no allocating your own players, no league abroad.**
- **No expansion, relocation or new stadiums** (hooks only; #104). **No empty expansion roster, fantasy draft, new
  cities' place data or imported logos.** **No set history generation** at setup.
- **No new player ratings.** No new sim rules logic (Part S only maps and flags).
- **No NFL or NFLPA names, teams, logos or likenesses**; shipped and AI names stay fictional and checked.
- **Keep the sim free of Unreal.** No 3D work in Management or UI. **Claude writes all C++.**
- **Commit only on Rob's word.** **Don't touch other sessions' files**; the untracked `unreal/Football 5.8*` folders and
  r*.png stay as they are.

## Order
1. Merge mgmt/group8, then build group 9 (Rob's word on each).
2. **M1** timeline and rules by season, with **Part S** 1–2 in parallel (the mapping decides what M4 may vote on).
3. **M2** (#17) → **M3** (#83) → **M4** (#18). **M5** (#84) beside M4 or after.
4. **M6** (#23) last.
5. **Part U** after the M steps it draws.

## Settled by the design session (2026-11-30; these were the draft's open points)
1. **00-systems §13** no longer mentions a 95 % league-wide floor (fixed in the design session).
2. **Modern pro is 17 games** (00-systems: Classic 16, Modern 17); add `seasonGames` 17 to `modern-pro.json`. #18's
   extra game takes Modern from 17 to 18.
3. **AI rebrands are built now** (M6.4), from the hand-made fictional pool.
4. **The Brand view works with the business layer Off** because a rebrand is your decision (#23 Rob's answer); fix
   #23's "owner decision" wording when you touch it.
5. **#17's local term is 0 when the business layer is Off** (no team revenue is computed); the cap then grows by the
   year type and TV deals only.
6. **#84 cities:** names with a region and a market size are enough (results only); a fictional-safe list of US cities
   without an FLA team as data.

## Decided by Rob (2026-11-30)
- **The owners' vote on the commissioner (#83):** called at the annual meeting only when the owners' approval of
  him is very low (unpopular rulings, falling revenue, a long tenure); it needs 3/4 of owners, like rules; at most
  once every 3 seasons.
- **Votable rules (#18):** let the voting list grow. No minimum list first; a rule becomes votable once the sim
  reads it (M1.3).
