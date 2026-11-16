# Football Sim — One-Page Scope

_Last updated: 2026-11-15. Detail lives in [HANDOFF.md](HANDOFF.md); this page is the shared picture._

## The game
A **realistic American football game** in a **fictional pro league**. You **play on the field** with a
controller and **run the franchise in depth**: scouting, draft, contracts, salary cap, trades.
PC, gamepad first. Single-player; multiplayer is a "maybe later" (the sim stays deterministic so it
remains possible).

## Two halves, one sim
| On the field (you play) | Off the field (you manage) |
|---|---|
| 11v11, pro rules. Control one player at a time and **switch freely** (Madden-style): QB → ball carrier on offense, any defender pre-snap and in play on defense. Optional locked single-position mode is a nice-to-have (not O-line) | 32 teams × 53-man rosters, many seasons |
| Passing: tap the receiver's button | Scouting, draft, development, aging |
| Line play: physical movement, ratings decide the result (below) | Contracts and a full salary cap model |
| Tackles: sim decides, animation + partial ragdoll show it | Free agency, AI trades, staff, injuries, morale |
| Committed moves: juke, spin, stiff-arm, dive | Unplayed games simmed by the **same engine**, faster |

## How it's built
- **Sim core in pure C++, no Unreal.** It's the source of truth for every outcome. Fixed 60 Hz,
  seeded RNG, deterministic. It runs live for your games and headless (much faster) for everything else.
- **Unreal Engine 5.8 only shows it:** characters, animation, camera, HUD, audio. It never decides results.
- **Ratings are the foundation.** Every system reads the same player ratings, so parts can be swapped
  (e.g. how a block is resolved) without touching the rest.
- Claude writes the C++. Rob reviews by building and playing.

## Line play — current leader
**Physics for movement, dice for the result.**
- Bodies push, lean, drive and get driven with real forces, so the pocket and run lanes *move* realistically.
- **Who wins each block is a ratings-based roll** (technique, strength, footwork, balance, the move
  used, angle, fatigue). This is easy to tune to real-world targets (pressure ~30–35%, sacks ~6–7%).
- The line-play resolver is a swappable component. Options kept open:
  full dice (fallback) · full physics (upgrade) · physics near the ball only.

## Look
Realistic, not ultra high-end. Fictional teams and players, fully renamable; **no NFL names, logos or
likenesses**. Characters: **MetaHumans**, helmets on a head socket, jerseys modelled with the pad
silhouette built in. One helmet and jersey per team, coloured by material parameters.

## Build stages (each one playable)
1. **One play — 7v7 passing** on a flat field, shapes not models (**first target**)
2. Contact: ball carrier vs tacklers, 1v1 line drill in Unreal
3. Full 11v11 game: line play, basic playbook, AI both sides
4. Short season: 8 teams, rosters, depth chart, stats
5. Franchise loop: multiple seasons, draft, development, simple contracts
6. Full scale: 32 teams, full cap, free agency, trades, staff, injuries, morale
7. Production: final art, mocap, stadiums, presentation, saves, editors

## Status
- **Done:** UE 5.8 + Blender installed; Unreal project at `unreal/Football`; helmet imported with
  team-colour materials; MetaHuman started (needs the MetaHuman install option + Epic sign-in).
- **Next:** Git / Visual Studio / CMake setup, then the sim skeleton and the 7v7 passing play.

## Open
Presentation (commentary, broadcast cameras, replays) — leave for stage 7 · Asset budget ·
Management detail: 8 broad topics, all TBD, each a phase scoped in full before it's built; every idea from the outline and research is pooled under them ([MANAGEMENT.md](MANAGEMENT.md)).
