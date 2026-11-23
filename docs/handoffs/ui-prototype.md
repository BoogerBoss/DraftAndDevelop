# Handoff: the basic UI prototype (2026-11-22)

_Written by the design session at Rob's request. Goal: **play a season of the management game through a window**:
the weekly flow with its stops, the core screens, and every game played by the real sim engine in fast mode (no
2D or 3D view of the game, just the result). Rob chose **a quick C++ window** (Dear ImGui) over Unreal: it proves the
flow fast and is replaced later. **Only the window is throwaway**; the sim bridge and the stops-and-commands layer are
what the Unreal UI will use later, so build them properly._

**Rules (same as every brief):** Claude writes all C++. Keep the sim free of Unreal (and free of management code:
management reads the sim, never the other way, as `mgmt/include/footballmgmt/sim_coaching.h` already does). Your own
branch cut from `main` (suggest `proto/ui`); commit each milestone only when Rob says so in your session; no pushes or
merges; never commit build output; tests and the 10- and 20-season soaks green at each commit; log choices in
`docs/handoffs/ui-prototype-inferences.md` without stopping for questions; a review for Rob at the end
(`docs/handoffs/ui-prototype-review.md`). Explain any manual step Rob must do as numbered steps with exact menu
paths (there should be none: dependencies come in through CMake like raylib and doctest).

**Sharing the code:** the management session is working in `mgmt/` on its own branch (contracts, #40 + #45) and the
3d session owns `sim/` and `unreal/`. Keep your changes in `mgmt/` small and in new files where you can (a bridge
file, a session file); touch existing management files only for hooks (e.g. `play_game_day` choosing the sim instead
of `placeholder_score`), so the later merge stays easy. Don't change `sim/`; if the sim needs something, write it
down for the 3d session in the review.

## What to read
- `docs/design/09-ui-flow.md`: **The layout**, **Segment 1** (the shell: to-do, Continue, next-stop box, hard
  stops), **Segment 2** (the week: default stops Monday recap / Saturday when needed / game day; the Monday recap's
  four views). Build the parts named in the milestones, not everything.
- `docs/handoffs/sim-integration-notes.md`: what the sim reads from management (ratings, depth charts, game plan,
  coaching, fast mode §3.8, packages, special teams).
- `docs/design/00-systems.md` for anything else.

## Milestones
1. **Gap check:** what management already exposes (the franchise day loop in `franchise.cpp`, exports), what the sim
   needs per game, what's missing. Short note in the inferences file.
2. **The sim plays management's games.** A bridge in `mgmt/` that builds each game's `fsim::GameSetup` from the
   teams' people, ratings, depth charts, coaching (`sim_coaching.h`), tendencies where seeded, and plays it in
   **fast mode** (§3.8; a week's games can run in parallel); results back into management: the score, the box score
   and player stats, and the style lines (`Game::style`). **Injuries stay management's for now** (health.cpp's
   rolls). A setting keeps `placeholder_score` available. Soak: a 20-season run with the sim playing every game; report
   scoring, standings spread and the time a season takes.
3. **Stops and commands** (headless, tested): a game session that **advances to the next stop** and pauses: the
   default stops (Monday recap, Saturday when something needs you, game day) and the **hard stops** (draft, free
   agency opening, trade deadline, cut-down, playoffs); the **next-stop** line ("Next stop: Sun, game day vs …");
   the **to-do list** (items needing you, with the staff's recommendation and Accept / Delegate); and **commands**
   the UI sends: advance, set the depth chart, sign / release a free agent, accept or reject a trade offer, propose a
   simple trade, act on a to-do item. One team is yours; every other team stays AI. Everything not yet built stays
   delegated to staff (they make the call and log it).
4. **The window:** a desktop app in `tools/` (suggest `tools/proto`) using **Dear ImGui** (on raylib through rlImGui,
   since raylib is already in the build, or another backend if simpler; pin versions in CMake like the others) linked
   straight to the management library. The frame from 09: **top bar** (date and phase, the next-stop box, **Continue**),
   **command sidebar** (To-do and the seven sections; Business hidden), **main area** with the screen row,
   **context column**. Start a new league (pick your team), save and load if management already can.
5. **Core screens:** Home (to-do list and a simple list or month calendar of upcoming days); **Monday recap** (Our
   game, Scores, Standings, Around the league); **Roster**; **Depth chart** (move players); **Player page** (ratings,
   contract, stats, injuries); **Schedule and results** with a **box score**; **Standings**; **News**; **Free
   agents** (sign); **Trades** (incoming offers, a basic two-team offer); **Injuries** (Day to day). Plain tables are
   fine: it's for testing the flow, not the look.
6. **Offseason pass** (if time allows, else list it as next): the stops for re-signing, free agency, the draft
   (pick or let staff), the cut-down, each as a simple screen or a staff-handled summary.
7. **Review for Rob:** how to build and run it (exact steps), what a week and a season feel like (how many stops,
   how long the sim takes), what's delegated because it isn't built, and suggested next screens.

Split or merge milestones as the code suggests; log why.
