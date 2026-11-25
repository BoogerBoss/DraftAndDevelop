# Second queue, 2026-11-25: the sim session's summary for Rob

Two items done. Nothing is committed: you haven't answered the commits question yet, so it's all left for you to
look at. Nothing is pushed. Nothing has been played with a controller.

## 1. Kicks and returns in the per-player stats
- **The kicker's line:**
  - field goals made and tried, in all and by distance (0-19, 20-29, 30-39, 40-49, 50+), and the longest;
  - extra points.
- **The punter's line:** punts, gross yards, net yards, the longest, inside the 20, touchbacks, blocked.
- **The returner's line:** kickoff and punt returns, their yards and touchdowns, fair catches.
- **Where they live:**
  - The kicker and punter aren't among the people the sim tracks on the game-day roster, so their lines are separate:
    `Game::kicker_line(team)` and `punter_line(team)`.
  - Returns go on the returner's own line (`player_line`).
- **Checks:**
  - A new test across 12 games: field goals, punts, net yards and kickoff returns add up to the team's totals.
  - All 330 sim test cases pass, all management tests pass, and the Unreal build passes.
  - The rulebook's "Per-player stats" entry (section 32) has the new parts.
- **Not in it yet:** tackles by the kick coverage units.
- **Files (uncommitted):**
  - `sim/include/footballsim/game.h`
  - `sim/src/game.cpp`
  - `sim/tests/test_player_stats.cpp`
  - `docs/rulebook.md`

## 2. Why sacks and yards a carry run low (report only, nothing retuned)
Full report: `docs/handoffs/sacks-and-yards-a-carry.md`.
- **Sacks (2.1-2.15 a game, target 2.2-2.8):**
  - Pressure only reaches 24% of dropbacks (NFL 31-34%), because the QB throws at 2.37 s on average (NFL 2.8 s).
  - When pressure gets there, it becomes a sack slightly more often than in the NFL.
  - On 3rd and long, where the QB holds the ball longer, pressure and sacks are right on NFL levels.
  - The fix is the QB timing change the pass timing research already recommended.
- **Yards a carry (4.0-4.1, target 4.2-4.6):**
  - Backs go down too soon after first contact: 2.35 yards after contact against the NFL's 2.94. This is the
    biggest piece.
  - Too many runs are stuffed: 22% against about 16%. Most stuffs are linemen getting into the backfield.
  - Backs actually get *more* yards before contact than NFL backs, and long runs are slightly more common than in
    the NFL.
- Each fix is a tuning change, so none was made.

## Dropped, as you asked
- **Animation step 1** (the floatiness fix and the motion-matching plan): not started, so there are no changes to
  look at.
- Still waiting on you, untouched:
  - the bubble screen fixes
  - the jump cut / movement step (13-15)
  - the route squeeze
  - the pump fake, busts and the motion check
  - whether last night's commits were OK
