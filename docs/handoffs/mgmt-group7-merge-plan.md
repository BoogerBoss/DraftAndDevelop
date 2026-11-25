# Merge plan: `mgmt/group7` into main (Rob: "Merge 7", 2026-11-25)

_Written 2026-11-25. Every check below was a trial: `git merge-tree` (no checkout touched) and a scratch build of the
combined tree outside the repo. Nothing was merged, pushed or committed to main or proto/ui._

## What would merge

`mgmt/group7` is 19 commits ahead of main. They are the queue items not on main yet, then group 7, then this
session's last two:

| Commits | Work |
|---|---|
| 3192e33 … faeb78f | Queue 15–21: #54 Plan mode, #58 poaching, #61 multi-team trades, #81 in-season free agents, #82 injured list, nagging injuries, #80 team direction (branch `mgmt/people-and-grades`) |
| 9f4b575, 76c3b18 | The London fix and #62's trade logic pass |
| 4c60920 … 56219bc | Group 7, G1–G8 (#5, #87, #7, #88, #8, #6, #41, the screens and soak) |
| (after this merge) | Item 24 (#94 the honest injury report) and the FA-opening cap-room fix: in their full check, committed on the branch when green, and to main on Rob's word |

Main is 64 commits ahead of the fork point (7e4f198). On the management side it changed only the 3d session's
`sim_team.h` and `test_sim_team.cpp`; the rest is sim, docs and design proposals. No data file changed on main.

## Conflicts

**With main as it stands: none.** The trial merge is clean.

**With proto/ui (7 commits ahead of main): two, both small.** They appear whichever order the merges happen in.

1. `mgmt/include/footballmgmt/world.h`: group 7 added the shortlist and tryout records (#81) where proto/ui added a
   forward declaration (`struct TradeProposal;`). Keep both.
2. `mgmt/src/trades.cpp`: #61 split `execute_trade` into the check plus `execute_trade_leg`, and #62 records the
   referee's views at the start of a leg. proto/ui put its user gate (`w.tradeGate`, "held for the user") at the top of
   the old function. Put the gate in `execute_trade`, after the check and before the leg, so it runs once per trade.
   - **Also needed:** a three-team trade runs its legs directly (`trade3.cpp`), so it would skip the gate. The UI
     session should gate the three-team executor too (one line), or say three-team offers never involve the user's
     team without its own screen.

**proto/ui's uncommitted work** (game session, sim bridge, free agency's `faOfferHold`, save/load tests) touches nothing
group 7 changed, apart from `world.h` (above) and one line in `free_agency.cpp`'s AI offers, which group 7 didn't touch.
It uses none of the names this branch removed or renamed (the injury report's truth / reported / bent / fined fields,
`reportCaught`, `player_buy_in`).

**Trial build of the combined tree** (group 7 + main + proto/ui's commits, the two conflicts resolved as above; sim,
management, proto/ui's game-session library and every management test): **builds with no errors; 426 of 426 tests
pass**, including proto/ui's game session, sim bridge and save/load tests and the 3d session's `sim_team` test. (#62's
probe 4 is marked as an expected failure, as on this branch.) The trial didn't include #94 or the cap fix (not
committed then), nor `proto.exe` itself (it needs the window libraries); the UI session rebuilds that in step 3.

## Things that change behaviour across the merge

- **proto/ui saves will replay differently.** A save is the seed plus every command. #94 (the readiness roll, healed
  Doubtful players) changes every season's games from week 1, and the rookie-scale fix changes the 8-team league from
  its first day (rookie deals cost less, so cap room and free agency differ). Old saves load, and the load check will
  say the game has changed. That is expected; nothing to fix.
- **32-team seeded leagues** move with #94 (injury availability), not with the rookie-scale fix (exact at 32 teams).
- **The #89 ratings.json rename** (coverage_recognition, double_teams to Run defence) waits for you and needs main
  merged first. It reshuffles every seeded league, so it goes after this merge, as its own change.

## Order I'd suggest

1. **On `mgmt/group7`, merge main in** (a merge commit on the branch, no rewrite). Build everything (sim, management,
   tools), run all tests (management and sim), and run the full check: 20-season soak and 10-season league, 0 FAIL.
2. **On your word, merge `mgmt/group7` into main** (a fast-forward of main to the branch's merge commit, or a merge
   commit; no push unless you say).
3. **The UI session merges main into proto/ui** and resolves the two conflicts as above, adds the three-team gate,
   and rebuilds `proto.exe`. Its uncommitted work should be committed first.
4. Then the #89 rename, on main, on your word.

The 3d session's work needs nothing: its files are untouched by group 7, and the merge keeps them as they are on main.
Steps 1–2 take about 2.5 hours, mostly the 20-season check.
