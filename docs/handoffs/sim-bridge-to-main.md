# The sim bridge on main (Rob: bridge to main, 2026-11-25)

_Unblocks #14 B1 (docs/handoffs/analytics-hub-brief.md, "Order" step 1): management's games played by the real sim,
with box scores (`SimBoxScore`, `SimEngine::boxes`) and season stats._

## What moved (ported, not cherry-picked)

The bridge came in over five proto/ui commits, each mixed with UI work, so it was ported from proto/ui's tip (23675ac):

| File | How |
|---|---|
| `mgmt/include/footballmgmt/sim_bridge.h`, `sim_tracker.h`, `mgmt/src/sim_bridge.cpp`, `mgmt/tests/test_sim_bridge.cpp` | copied unchanged from proto/ui |
| `season.h` | `GameRequest` (a game handed to an outside engine) |
| `world.h` | the one hook the bridge needs, `World::gameEngine` (empty = the placeholder results, as before) |
| `franchise.cpp` | a week's games and each playoff game go to `gameEngine` when it is set |
| `mgmt/CMakeLists.txt` | the `footballmgmt_play` library (sim_bridge.cpp only), linked into the tests with the bridge's test |

**Stays on proto/ui:** the game session, the front, save/load, `tools/proto`, the Unreal front end, and the UI hooks
(`tradeGate`, `threeTeamGate`, `planHook`, `draftStop`, `faOfferHold`) with their lines in trades, trade3, draft and
free agency.

## Nothing changes unless the engine is installed

`gameEngine` is empty in every existing tool, so the league, the soaks and seeded leagues play exactly as before: the
league tool's 4-season soak and 4-year franchise run on main and on this branch (same seed) wrote identical reports.

## For the UI session: merging main into proto/ui after this

The bridge's four files are identical on both sides and merge cleanly. Three files conflict, and in each **proto/ui's
side already holds everything main adds**, so keep proto/ui's side:

- `mgmt/CMakeLists.txt`: proto/ui's play library lists game_session and front too, and its test list is longer.
- `mgmt/include/footballmgmt/world.h`: proto/ui has `gameEngine` plus the UI hooks.
- `mgmt/src/franchise.cpp`: proto/ui has the same engine code plus `planHook`.

Then build and run the tests as usual.
