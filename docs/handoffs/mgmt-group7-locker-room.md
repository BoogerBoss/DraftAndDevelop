# Management brief: group 7, the locker room (#5, #87, #7, #88, #8, #6, #41)

_From the design session, 2026-11-24. All seven proposals are **approved by Rob**. Every number is a placeholder
to tune. Rob approves this brief in your session before you start. Queue item 23 (`mgmt-queue.md`)._

## Read first
1. `docs/design/proposals/group7-locker-room-overview.md`: the end goal, the layers and the on-field budget.
   **#87 overrides it where they differ.**
2. The seven proposals in `docs/design/proposals/`: `05-player-relationships.md`, `87-room-measures.md`,
   `07-conditional-promises.md`, `88-talks-and-meetings.md`, `08-mentoring.md`, `06-locker-room-escalation.md`,
   `41-approval-groups.md`. In #7, #8 and #6, **the Refresh section overrides the older sections where they differ.**
   Each proposal's "Questions for Rob" records his answers; the answer wins over the body text.
3. `docs/design/00-systems.md` (backlog entries #5, #6, #7, #8, #41, #87, #88) and `docs/design/05-locker-room-and-story.md`.

## What you're replacing
Built today (`mood.cpp`, `locker.cpp`, `culture.cpp`, `story.cpp`, `room.json`): team chemistry as one number, the
QB–WR and O-line bonuses, today's buy-in formula, the hierarchy formula and counts, simple promises resolved at season
end, mentoring as a multiplier, the stand-in staff and media approval formulas. **Morale stays as built** (#87 F1),
with #87 F2's new reasons and F4's two spread channels. "Morale" replaces "mood" in new names; code names change
only when you touch them.

## Rules that hold everywhere
- **One person model:** one relationship store for every pair of people (#5 on #42's store); no second number for
  one thing. Approval groups are readings, not stores (#41).
- **Odds, not caps.** Every old cap in these proposals is now odds, cool-offs or dilution (#7 R6, #8 M3, #6 E3).
- Events change morale and relationships, **never personality** (personality moves only by drift, M11).
- Words, never numbers, in every export; every change carries a visible reason (Why?).
- **The same rules for AI teams.** No new weekly chores for the player.
- Nemesis patent: follow #5 A8 (no avatar encounters, nobody gains standing from a tie, no generated rivals).

## Milestones (in order; one commit each, tests and soak green)
**G1. #5 Relationships and memory.** Extend #42's store to every person pair (player, coach, GM, agent, you, the
team), not mutual, with dated reasons and their fades, including the year-by-year schedules (nothing permanent;
the heaviest last about 6 years). How ties form (A3), what you do to players (A4), practice fights with a cool-off
(A5), what ties change (A6), the four voice links (A6b), fog (A7). Players remember you at **full weight** if you move
teams. **P19 moves into this store:** the GM–agent relationship is one pair in it, and agents read their clients'
ties with you (#42). Exports for the player page, the Locker room's ties and negotiation lines.

**G2. #87 Chemistry, buy-in, voices and the Room**, plus morale's new reasons and spread (F2, F4).
- The pair store (A1) seeded at league creation; group, side and team chemistry; the per-player ratings adjustment.
- **Buy-in** from #5's ties (player ↔ head coach, player ↔ you), voice-weighted, with its two lines (coach, you).
- **Turn on buy-in in P41:** coaching pull = blended Influence (head coach 40 %, his side's coordinator 40 %,
  position coach 20 %; a vacant role's share goes to the others in proportion) × coachability × **buy-in** (it reads
  1.0 today).
- Standing and tiers (C1, C2) replace `room.json`'s `tiers`; the Room with its build-up and stickiness (D).
- Hustle is moved by buy-in only, not morale.
- **Freelancing** odds per player from buy-in; **loafing** odds from morale (never at professionalism 14+). Expose
  both as management functions and note their names in `docs/handoffs/sim-integration-notes.md`. **Don't edit
  `sim_team.h`:** the 3d session owns it for #89. The sim side is built (#89 step I, d9bb475: odds a play in percent, 0 changes
  nothing); the 3d session adds the bridge line once your functions exist.
- Run #87 Part E's team budget test (a great room about +1 point a game, a broken one about −2 to −3).

**G3. #7 Promises with conditions.** Commitments R3; start promises over a window (R4); close-enough delivery with
tolerance (R9); costs as reasons on his tie with you, morale and credibility (R5); belief instead of caps (R6);
a weekly check replacing the season-end `resolve_promises`; a manual depth change that would break a promise asks
first; per-game grades stored on `PlayerFile`. Trade tags are messages to other GMs only, with no cost.

**G4. #88 Talks and meetings.** One-on-ones only when something changed (A1), six approaches shown as sentences with
a likelihood word (A2, A2b), words wearing thin through credibility, team meetings you call (B2), leaders first (B3),
public words (C), AI and delegated head coaches (D). Rename "Exit interview" to **End-of-season interview** in
`mood.json` and `culture.json`.

**G5. #8 Mentoring and the personality drift limits.** Groups with dilution (M3), standing multipliers (M9), the
growth factor from overall (M10), the heir problem ×0.5, staff flagging a bad influence through the Character read.
**Build the shared personality-drift budget here** (M11): mentor, room (about 40 % of a mentor, voice-weighted 4·2·1·0)
and team pulls, all inside the per-season limits by age (22 and under ±1.25 · 23–24 ±1.0 · 25 ±0.5 · 26–27 ±0.25 ·
28–30 ±0.15 · 31+ ±0.05 a trait), no career limit. No scheme-learning bonus.

**G6. #6 Upside and escalation.** Good events as each player's odds (E3), break tiers with venting and a cool-off
in odds, causes that need a Team leader or two Locker room voices behind them to reach an ultimatum, the holdout
ladder and mood under #40's rules (E6), cards answered with Talk (#88) · Promise (#7) · the card's own options (E4).
**Build only the causes section 3 lists;** Rob wants more kinds of cause designed later. Breaks don't move the Room
by themselves (E7).

**G7. #41 Approval groups.** Players reads buy-in's "you" line; Staff reads the staff's ties with you (head coach ×3,
coordinators ×2, others ×1; #13's mood joins later); Media becomes fading event reasons (like morale; when #55's reporters are built later, those reasons land on their ties with you and media approval reads the ties, weighted by reach) from press
answers, leaks, incidents and results; owner and fans unchanged. Effects as Part B (coaches leaving,
hiring interest, the owner's staff-harmony and conduct lines, leak tone, a slow monthly pull on fans). **No group
touches free agents.** Remove the stand-in staff and media formulas.

**G8. Screens (exports only, headless) and the full soak.**
- **New Relationships screen** (Rob 2026-11-24), tabs: **How you're seen** (the five groups: word, arrow, Why?) ·
  **Locker room** (#5's notable ties on your roster, filters "Bad ties only" and "Starters only") · **Staff** (staff
  ties with you) · **Agents** (#42). Each group's Why? links to the tab behind it (Players → Locker room,
  Staff → Staff).
- **Team → Locker room** keeps Overview · Hierarchy and groups · Morale; its ties view is the Relationships screen's
  Locker room tab (one view, linked from both).
- Player page → Personality and morale (#5 Part B); Promises view; talk and meeting options; the Mentoring view.
- Run every proposal's soak checks together over 20 seasons and report each against its target.

## Not in this brief
#63 rumours, #55 reporters, #56 players' posts (still in design; #41's media reasons leave hooks for them), #13 staff
mood, #90 momentum, #93 in-game injuries, more #6 causes, targets without promises (#7 Q6).

## Git and logs
- A new branch from main after the management merge (`mgmt/group7`), in your worktree. A commit at the end of each
  milestone, once Rob has approved the brief in your session. Never push or merge into main; never commit build output.
- Don't change `sim/` or `unreal/`; sim needs go in `sim-integration-notes.md`.
- Log every choice the design leaves open in `docs/handoffs/mgmt-group7-inferences.md` (question, choice, why,
  design reference). Keep `mgmt-group7-progress.md` current so a fresh session can resume.
- At the end, write `mgmt-group7-review.md` for Rob: what was built, the soak table, the choices to confirm, and
  anything the design got wrong.
