# Overnight, 2026-11-24 to 25: the sim session's summary for Rob

The whole queue is done. Every step has its tests, rulebook entry and a passing Unreal build. Nothing is pushed.
Nothing has been played with a controller.

## What's built

| Commit | What | In plain words |
|---|---|---|
| fd9df65 | Long snap (#89 30) | A good snapper gets the ball to the punter faster (0.70 s at 99, 0.90 s at 50). A poor one gets punts and kicks blocked more often, and under 75 he snaps the odd one away (a 50: 1 in 133). |
| 34ce2b8 | Returns (#89 31) | The returner's returns rating now sets how often he muffs it and how well he judges the fair catch. A poor judge (35) fair-catches 29% of the punts he gets to, a good one 16%. It's no longer mixed into his vision and jukes. |
| 67474cf | Jukes (#89 32) | Each tackle attempt uses the move the moment calls for: spin while spinning, hurdle over a man going low, stop-and-go against a man from the side or behind, jump cut (slow) or dead leg (at speed) against a man in front. |
| 06fe746 | Hand fighting, route squeeze (#89 28-29) | On a vertical, a corner on his man's hip fights him for the track every half second. When the corner wins, the receiver can't outrun him (capped at 93% of the corner's speed). |
| 6f8f77f | Per-player stats | Every player's box-score line for a game: passing, rushing and receiving yards and touchdowns, targets, tackles and assists, sacks, pressures, pass breakups, interceptions, missed tackles, forced fumbles, snaps. A team's lines always add up to its totals. |
| e5731e6 | Playoff overtime | A playoff game can't end tied: 15-minute periods until someone scores to win. The scoreboard shows OT2, OT3. |
| 49155da | Plan update and the bubble report | Below. |

## The numbers
- **Tests:** all 329 sim test cases and all 327 management test cases pass. Every Unreal build passed.
- **Rating effect** (one player +20, 4,000 game pairs):

  | Rating | Effect | Verdict |
  |---|---|---|
  | Long snap | 0.019 fewer missed field goals a game (t 2.6) | Moves |
  | Dead leg | +0.07 yards a carry | Moves |
  | Stop-and-go | +0.06 yards a carry | Moves |
  | Spin | +0.01 yards a carry | Moves |
  | Returns | - | Moves nothing at game level |
  | Jump cut | - | Moves nothing at game level |
  | Route squeeze | - | Moves nothing at game level |

  The three that move nothing have reasons in the questions below.
- **League check** (200 games): exactly as before the night.
  - **On target:** 22.6 points, 66.4% completion, 7.03 yards an attempt, 35.7 pass attempts.
  - **Still a little low** (as you said, reported, not retuned): sacks 2.15 a game (target 2.2-2.8) and yards a
    carry 3.97 (target 4.2-4.6).
  - **Why nothing moved:** the test teams don't send the new ratings, so this also confirms every new rule falls
    back exactly to the old one.

## Open questions for you
1. **The bubble screen** (docs/handoffs/bubble-screen-look.md). It gains 1.3 yards a try because the catcher stands
   still behind the line after the catch and a lineman runs him down. His blockers arrive late or block someone
   on the other side of the field. The report lists four fixes (the carrier runs off his blocks, the #1 blocks the
   corner, the backside blocks its own man, the catch on the move). Shall I build them? We'd also need a research
   pass for a real NFL yards figure first.
2. **Jump cut moves nothing.** Near the line, a tackler arrives under control and the miss chance sits at its 2%
   floor, so no carrier rating shows there. I'd fold the jump cut into the movement step (agility, change of
   direction, acceleration) as the cut in the hole. That step still waits on your design calls.
3. **Route squeeze only matters against a faster receiver.** With even speeds the corner mirrors his man. The plan
   also mentioned pinning him to the sideline; I built only the speed cap. Is that enough?
4. **Still held for you** (not started, as asked): the movement ratings (13-15), the pump fake, how much busts
   should hurt, and the defence's check against motion.

## For the other sessions
- **Management build / UI:** `Game::player_line(team, person)` is ready for the box score, player pages and #14's
  data hub, indexed by person like the style lines (`record_style_lines` in sim_team.h shows the pattern). Kicks
  and returns aren't in the lines yet.
- **Playoff ties:** a playoff game played by the sim (`GameSetup::playoff`) never ends tied now, so the bridge's
  tie-settling for playoff games can go.
