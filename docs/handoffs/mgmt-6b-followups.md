# Handoff: the rest of group 6b, after #40 + #45 (2026-11-22)

_Written by the design session for the management session, at Rob's request. Start after the `mgmt/contracts` work
(`mgmt-40-45-implementation.md`) is done and reviewed. Same rules as your earlier briefs: your own branch (suggest
`mgmt/people-and-grades`, cut from wherever Rob has merged the contracts work), commit each milestone only when Rob
says so in your session, no pushes or merges, tests and the 10- and 20-season soaks green at each commit, choices
logged in an inferences file without stopping for questions, a review for Rob at the end. Each design's "Rob's
review" section, where there is one, overrides the sections below it._

**The designs (all approved; read in full):** the proposal files below and their summaries in
`docs/design/00-systems.md` (§3, §13). These are mgmt-queue items 10–14, in order.

## Milestones
1. **Gap check** for all five against the branch you start from.
2. **#44 GM philosophy** (`proposals/44-gm-philosophy.md`, queue 10): philosophy seeded from the person (a stand-in
   background until #68), positional sliders that move money (±8 %), draft method through #9's value, scheme leans,
   one or two labels, drift at most ±1 a season, the Philosophy tab export.
3. **#42 agents as people** (`proposals/42-agents-as-people.md`, queue 11): about 120 agents as people with
   Negotiation and Relationships, traits driving behaviour, per-person relationships (Hostile to Close) with reasons
   and fading, the opening ask's hooks (Close −4 %, Hostile +6 %, hometown discount), shopping, honest or inflated
   "considering" lists, steering, leaks, holdout and trade-request odds, the Shopping to-do, Agent page and list
   exports. (#65 agency business is parked; clients don't switch agents.)
   **Also (Rob 2026-11-22, #60 dropped):** no tampering anywhere; in the weeks before the negotiating window each
   player heading for free agency exports an interest word for your team from your staff and agents (clearer with a
   Close agent; 00 §13).
4. **#12 roster management** (`proposals/12-saved-depth-charts.md`, queue 12): Locked / Set entries, unavailable
   players greyed with numbering moving up, saved charts and triggers, "Head coach sets chart", the cut-down table,
   daily waivers that stop when a scout flags a player, roster tabs (headless + export).
5. **#74 tendencies, management side** (`proposals/74-qb-styles.md`, queue 13): tendencies on 1–20 in the person
   model; seeding as odds (personality, measurables, background; never ratings or best role; about 1 in 4 players
   against type somewhere); off-season drift with all six pushes, capped ±1; the unit game-plan dials and each
   player's effective tendency (his coachability × the game-plan coach's game preparation, with freelancing odds)
   handed to the sim; the style label read from tendencies only, just the name; scout notes on style; scheme fit by
   style in #9's value; style stats from the sim's export. The sim's side is built on main (62ca530, bd32bd1,
   3101815, 9afe61e, dc44268, e0693ba; review `docs/handoffs/sim-tendencies-review.md`). Match its input names:
   - **Scale:** the sim keeps tendencies on 0..100; convert from 1..20 with `fsim::tendency_100`
     (`footballsim/tendency.h`); `tendency_shift` applies a dial.
   - **Fields:** `SkillRatings` ball_hawk, hit_or_wrap, seeks_contact, over_middle, bounce, patience, fair_catch (plus
     aggression, shoots_gaps, reach_for_it, willingness); `QbRatings` throws_deep, scramble, throw_away,
     seeks_contact, aggression; `LinemanRatings` goes_for_sack.
   - **Dials:** `Team::plan` (`GamePlanDials` qb / defence / carriers / returners, −3..+3) applies straight to the
     whole unit. Compute each player's effective lean (coachability × the game-plan coach) and pass that in instead.
   - **Style stats:** `Game::style(team, person)` returns a `StyleLine` per player per game (QB dropbacks, throws,
     depth and time-to-throw sums, scrambles, throwaways; defenders' targets and big plays allowed, interceptions,
     missed tackles, forced fumbles; backs' carries, outside runs, yards before contact; returners' punts fielded and
     fair catches) for the box score and the export.
   - **Expect a little less scoring** once real tendencies are seeded (the sim's soak after evening the ends: 21.3
     points a team with random tendencies against 22.1 at 10); report the league's scoring after seeding so the sim
     can re-centre.
6. **#72 contract grades and hindsight** (`proposals/72-contract-grades.md`, queue 14): grades at signing for every
   contract and trade by staff, media and fans (A+ to F, each grader's view and lean), season grades and a
   whole-deal grade that locks at the end, your staff's grade of an offer before sending, best and worst lists,
   contract records, the GM Deals tab export, and the hooks into reputation, GM drift, news, fans and player mood.
7. **Soak checks and tuning** from each proposal's table; the review for Rob.

Split or merge milestones as the code suggests; log why.
