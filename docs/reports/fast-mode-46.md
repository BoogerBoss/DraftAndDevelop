# #46 Fast mode revisit: the retest

_2026-12-02, measured on main 2dfebac (this worktree: `claude/fast-mode-46-27d5af`). Proposal:
`docs/design/proposals/46-fast-mode.md` (approved 2026-11-29). Fastcheck tables: `docs/tuning-fastmode.txt`._

## The short answer

- **The full engine meets every budget for the games themselves, with room to spare.** A week's games take 0.4 s,
  a season's about 8 s and 10 seasons' about 80 s. Fast mode would save 0.1 s a week and about 3 s a season.
- **Two budgets are missed, and the engine isn't the cause:** a whole season (100–400 s against 60 s) and 10
  seasons ahead (about 50 minutes against 10). Management's own work (staff decisions, contracts, the off-season) is
  over 95% of that time, and it grows every season. Fast mode cannot fix either miss; it would save about 30 s of
  the 50 minutes.
- **A week is on the line:** about 3.5 s from one game day to the next (two Continues of about 1.7 s each), against
  3 s. Again, the games are only 0.4 s of it.
- **Fast mode no longer matches the full engine** on today's engine. It passes 1 of the 3 named seed sets (it
  passed 2 of 3 on 2026-11-22). Its passing game now runs about 3% cold and it draws about 7% more penalties.

**Recommendation (as the proposal says when the engine fits):** every game in a save runs the full engine; fast
mode stays for tools only. It isn't recalibrated, because nothing in a save would use it. The season and sim-ahead
misses go to management as a speed problem of their own.

## How it was measured

- **The machine:** the build machine is a Ryzen 9 9950X (16 cores / 32 threads). Every timed run was pinned to
  cores 0–7 with both hardware threads each (an **8-core / 16-thread PC**), at high priority so the other sessions'
  jobs couldn't take those cores, with `--threads 16`. The fastcheck ran on the other 8 cores.
- **A typical 8-core PC** is slower per core than a 9950X, about 1.5 times slower for a mid-range one and up to 2
  times for an older one. The "typical PC" column below multiplies by 1.5. That is an estimate, not a measurement.
- **The runners:**
  - `proto_cli --walk 1 [--full] --threads 16`: a league year through Continue, as the window plays it. It now
    also prints how much of each Continue was the sim's games (a small addition to `tools/proto/cli.cpp`).
  - `proto_cli --soak 10 [--full] --threads 16`: seasons fast-forwarded, the staff deciding everything, as a
    sim-ahead does. Time limit 50 minutes; the full-engine soak reached 9 of 10 seasons in it. The fast-mode
    soak was stopped after 3 seasons, enough to compare the games' time.

## The budgets

| Action | Budget | Full engine: games | Fast mode: games | All of it (full engine) | Typical PC (×1.5) | Verdict |
|---|---|---|---|---|---|---|
| Advance a week | 3 s | 0.4 s | 0.3 s | about 3.5 s (2 Continues: game day about 1.7 s, recap about 1.7 s) | about 5 s | Engine met; the week **missed**, by management |
| Sim a season | 60 s | about 8 s | about 5 s | 99 s in year 1, rising to 399 s by year 9 | 150–600 s | Engine met; the season **missed**, by management |
| Sim 10 seasons | 10 min | about 80 s | about 50 s | about 50 min (9 seasons in 44 min) | about 75 min | Engine met; 10 seasons **missed**, by management |

Every "games" figure is wall time spent in the sim's games: a week's 15–16 games in parallel. A week is
bounded by its slowest game, so more cores barely help it. In fast mode the first three seasons took 90, 153 and 197 s (the games 4.7–5.1 s), against 99, 166 and 213 s in the full engine. The games account for 3 s of that gap; the rest is the leagues drifting apart (different results lead to different decisions).

### Where a week goes (full engine, one league year through Continue)
- A regular-season week is two Continues: **game day** (management's week, no games: 1.4–1.9 s, 3.8 s at the
  trade deadline) and **the recap** (the games 0.3–0.4 s, plus management's results: 1.6–1.9 s).
- The off-season stops are slower than any week, all of it management: the expiring contracts 11.8 s, the
  cut-down 7.8 s, the first game day after the cut-down 10.0 s and free agency's opening 2.8 s.
- The whole year: 99 s in the full engine, 97 s in fast mode; the games were 8 s and 5 s of it.

### Seasons fast-forwarded (full engine)
| Season | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 |
|---|---|---|---|---|---|---|---|---|---|
| All (s) | 99 | 166 | 213 | 273 | 320 | 377 | 384 | 391 | 399 |
| Games (s) | 7.7 | 7.8 | 7.9 | 9.2 | 8.1 | 8.6 | 8.4 | 7.9 | 8.0 |

Management's own 20-season soak (`docs/tuning-ui-proto-soak.txt`, fast mode, 32 threads) shows the same growth: 74 s
rising to about 200 s, with the games about 7 s throughout. So the season's time is management's, and it grows with
the league's history.

The league looked right in the full engine: 22.4–23.4 points a team-game, a win % spread of 0.17–0.21, home teams
winning 49–55%, and no tied playoff games for the bridge to settle.

## The fastcheck (`tune --fastcheck 400 --reps 20`, the three named seed sets)

| Seeds | Result | What failed |
|---|---|---|
| 0 | matches | (2 game metrics past 2, the most allowed) |
| 5000000 | does not match | 6 game metrics past 2 (yards a play, yards an attempt, explosives, penalties, 3rd down, red zone); max protection's sacks +4.0 |
| 9000000 | does not match | 5 game metrics past 2; play-action pressure +4.7; 10+ yard runs against Cover 3 match −3.6 |

The same lean shows on all three sets:
- Fast mode's yards an attempt are 0.20–0.23 lower.
- Its penalties are 0.24–0.28 a team-game higher (+7%).
- Its Cover 0 pressure is 4–6 points higher.
- Max protection gives up more sacks.

On 2026-11-22 the lean went the other way: fast mode's passing game ran 1.5% hot. The engine has moved since then
(league pressure is down from 33% to 21% of dropbacks), and fast mode's calibration (the arm at engagement, holding)
no longer fits.

Speed on 8 cores / 16 threads: full 58–60 games a second, fast 97–106 (×1.7).

## What's next

1. **Done (Rob said yes, 2026-12-02):** every game in a save runs the full engine. `SimEngine::fast`
   (`sim_bridge.h`), `SessionOptions::fast` (`game_session.h`) and `FrontOptions::fast` (`front.h`) now default to
   false; `proto_cli --fast` asks for fast mode (`--full` is still accepted). A save started before the switch keeps
   fast mode, because a save replays its journal on load and must replay the same games.
2. **Management's speed** (for the management session): the season and sim-ahead budgets are missed by 2–7 times,
   and the season's time grows year on year. The likely places are the off-season stops and whatever scales with
   the league's history.
3. **Fast mode as a tool:** it no longer matches. If tools keep using it for anything that judges ratings or league
   numbers, it needs recalibrating, or those tools should switch to the full engine (about 1.7 times slower).
