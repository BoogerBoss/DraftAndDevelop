# #58 Poaching and roster games — proposal

_Status: **approved by Rob 2026-11-22** (all six; both backlog items as #81 and #82). Every number
is a placeholder to tune; real-league counts still to source._

## Where things stand (built on main)
- **Poaching:** each week (Tuesday after the game) an AI team rolls a flat chance; if it wins, it takes another team's
  practice-squad player whose value beats its own second-worst rostered player plus a margin. A poached player must stay
  on the 53 for 3 weeks; a team can't poach from next week's opponent within 6 days. The original team gets no say.
- **Protections:** 4 a week by the pro rule (#12; mgmt queue item 7 moves the code to it).
- **Waivers:** a daily wire, claim order by the real rules (draft order early, then standings), claims from teams that
  register interest; a claim needs roster room.
- **Practice squads:** after the cut-down, AI teams fill them, favouring young players.
- **#45 (approved):** poaching offers are real 53-man contracts the player chooses by value and opportunity; a team
  can pay a practice-squad player more to keep him.
- **#12 (approved):** the cut-down screen shows each player's chance of being claimed; waivers stop only when a scout
  flags someone.
- **Not designed:** keeping a poached player, the player's choice, deliberate stashing through the cut-down, why AI
  teams claim or don't, claims to block a rival, and what you see.

## Principles
1. **Reasons, not dice:** teams poach and claim because of a need and a value gap (#10's needs list, #9's value),
   with odds on top, not a flat weekly roll.
2. **Every side has a say:** the original team can try to keep him, and the player chooses.
3. **Same rules for you and AI teams.**
4. **No chores:** decisions reach you only when something real is at stake, and you can delegate them.

## Part A: the engine

### A1. Poaching
- **Who poaches:** a team with a need at his position (#10) whose value of him beats its weakest player at that
  position by a margin (placeholder), with odds by the GM's philosophy (#44: development-minded GMs poach more).
  Replaces the flat weekly chance.
- **The offer:** a real 53-man contract (#45), at least the minimum and 3 weeks on the 53.
- **Keeping him** (pro rule plus #45): the original team has until the next day (placeholder) to **promote him to its
  53** (making room) or **raise his practice-squad pay**. Promotion usually keeps him; a raise only sometimes.
- **The player chooses** by #45's value plus opportunity (where he'd sit on each depth chart) and loyalty: most take a
  53-man spot, some stay for a better path or a team they like.
- **For you:** a to-do item when one of yours is targeted ("Denver wants to sign Reyes off your practice squad"), with
  your staff's recommendation (promote, raise, let him go) and the cost of each; or **Delegate** (staff decide by
  your rules). You can poach the same way from any practice squad (Make a trade style "Sign off practice squad").

### A2. Stashing through the cut-down
- **The move:** cut a player you'd like to keep, hoping he clears waivers, then sign him to your practice squad.
- **The risk is real twice:** another team may **claim** him on waivers (A3), and if he clears he's a **free agent**:
  other teams can offer him their practice squad, and he chooses by opportunity, pay and how you've treated him.
- **The cut-down screen (#12)** shows, per player, the chance he's claimed and the chance he comes back to your
  practice squad if he clears, as likelihood words, with your staff's read of who might take him.
- **AI teams stash the same way:** they weigh the chance he clears against his value on the practice squad.

### A3. Waiver claims
- **Why a team claims:** his value to them beats their weakest player at the position by a margin, after the cost of
  his contract (claiming takes it on; #40's cap planner prices it), and they have a need or room.
- **Claim order** stays the real rules. Order matters most at the cut-down, when many good players hit the wire.
- **What a team knows:** teams that scouted him before the draft or saw him in a joint practice know him better
  (#36's tracks), so they claim the right players more often.
- **Blocking claims:** a team occasionally claims a player mainly to keep him from a division rival just behind it in
  the order. Rare: only when he's cheap, the rival clearly wants him, and the GM is competitive (odds by #44).
  - **The blocker guesses, it never knows** (Rob 2026-12-02; the build read the rival's real claim decision, which
    broke A4): it judges "the rival wants him" the way your staff would, from the rival's visible needs (#11's
    projection of the rival's roster: depth at his position, injuries) and its own pro scouts' read of him (#36; a
    team that knows him badly misjudges more), and blocks only when that guess reads **likely** or better. So a team
    sometimes blocks a player the rival never wanted (a wasted roster spot, shown as a misjudgement) and sometimes
    misses a real one. Your own claims are never visible to AI teams before the wire clears.
- **For you:** as #12: waivers stop when a scout flags a player; delegated claims follow your rules.

### A4. Fog
- You never see other teams' interest directly; your staff estimate it from their pro scouting (#36) and the needs
  lists they can see (#11's projections of other rosters).

## Part B: screens
- **To-do:** "practice-squad player targeted" with promote / raise / let go and the staff's pick, or delegate.
- **Cut-down screen (#12):** adds "comes back if he clears" beside "chance he's claimed", and who might take him.
- **Player rows:** "Sign off practice squad" on other teams' practice-squad players.
- **News:** poaches and notable claims.

## Soak checks
| Check | Target (placeholder; to source) |
|---|---|
| Practice-squad players poached a season, league-wide | to source (real leagues: a few dozen) |
| Poached players the original team keeps | a minority, mostly by promotion |
| Waiver claims at the cut-down | to source; most claims by teams near the top of the order with needs |
| Stashed players who return | most, but not all |
| Blocking claims | rare, a handful a season at most |

## Build notes
- Replace the flat poach chance with need × value gap × philosophy odds (#10's loop, #9's value).
- A poach becomes an offer with a short keep window; the original team's AI chooses promote, raise or let go by value;
  the player chooses by #45's value and opportunity.
- Waiver interest from value, contract cost and need, with knowledge from #36; blocking claims as rare odds.
- **Blocking claims fix (Rob 2026-12-02):** `register_waiver_interest` / `blocking_claim` stop reading the rival's entry in
  `waiverInterest`; the blocker estimates the rival's want from the rival's visible needs and its own pro-scouting
  read, and blocks at "likely" or better. Check that the human team's claims are never read by AI. Soak: blocks a
  season stay 0–5, with some wasted (the rival never wanted him).
- Stash odds on the cut-down export. Headless first.

## Questions for Rob
1. **Poaching by need and value** (with philosophy odds), replacing the flat weekly chance? _Recommend yes._
2. **The original team can keep him** by promoting him or raising his pay, by the next day? _Recommend yes._
3. **The player chooses** between staying and the poaching offer, by value, opportunity and loyalty? _Recommend yes._
4. **Stashing has two risks** (claimed on waivers, or he signs elsewhere after clearing), shown on the cut-down
   screen? _Recommend yes._
5. **Waiver claims by value after contract cost and need,** with better-informed teams claiming better? _Recommend
   yes._
6. **Rare blocking claims** against a rival? _Recommend yes._

## Suggested backlog items
- **In-season free agents and tryouts:** the pool of street free agents, weekly tryouts and workouts (teams bring in
  players to look at), and emergency signings after injuries.
- **Injured-list gamesmanship:** timing of return designations, keeping a player on IR to stash him, and the league
  checking abuse.
