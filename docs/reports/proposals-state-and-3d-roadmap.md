# Proposals: where they stand, and the road to a playable 3D game

_Written 2026-12-03. Every file in `docs/design/proposals/` (134 files) was read in full, and each backlog number was
checked against git: a build commit, and whether it is on main or still on a branch. "Built" means a build commit
exists and the code is there. It does not mean the screen exists in Unreal: almost no management screen does._

## 1. The count

About 150 backlog numbers, in 134 files. 3D GAME = on the field, the sim's football or Unreal; MANAGEMENT = the
front office and its screens; TOOLING = tests, soaks and reviews. Items with both sides are counted on their larger side.

| | Built | Partly built | Approved, not built | Proposed / parked | Dropped or merged |
|---|---|---|---|---|---|
| **3D game** | 6 | 12 | 11 | 4 | 0 |
| **Management** | about 45 | 9 | about 40 | 1 | 7 |
| **Tooling** | 3 | 5 | 4 | 0 | 0 |

**Built but not on main** (your merge is the only step left):
- `mgmt/group9-10`, 18 commits: #15 owner, #49 budget and sponsors, #78 facilities, #17 cap changes, #18 changes between
  seasons, #83 league office, #84 spring league, #23 league identity, and #95's tendencies reaching the sim.
- `claude/play-calling-97-eb8429`: #97 play-calling intelligence (callers at 90 give +1.0 points a game; target +1.5).
- `claude/hidden-traits-91-ba725d`: #91 hidden traits (part) and the energy retune.
- `claude/fast-mode-46-27d5af`: #46.
- `proto/ui`: the ImGui UI prototype, 23 commits ahead and 59 behind main.

## 2. Management side

**The engine is far along. The screens are not started in Unreal.**

Built (engine): draft classes (#2), relationships, locker room, promises, mentoring (#5–#8, #87, #88), AI valuation and
league moves (#9, #10), depth charts (#12), staff (#13), analytics (#14), owner, career, cap, seasons (#15–#18, branch),
practice, wear, injuries, consistency (#19, #22, #28, #31–#33), fog and scouting (#25, #36), contracts, trades, agents,
GM philosophy, FA (#40–#45, #54, #58, #61, #72, #80, #81), injuries list and report (#82, #94), facilities and budget
(#49, #78, branch), labels standard (#24).

Partly built: #11 succession planner (engine only, no Plan view or flags), #26 proficiency (still per role, not per
position), #27 one person model (Q6 still open), #30 Why? payload (no single payload yet), #63 rumours (old version
only), #71 person page (data only), #4 tendencies (waits on #137), #3 scheme knowledge (management built; never reaches
the field).

Approved, not built (about 40): #38 draft board, #55 reporters, #56 posts, #57 rating ranges, #65 agency business, #69
valuation review, #70 labels and names, #76 draft grades, #85 exploit pass, #86 trade history, #99–#109 (just-hired start,
legacy, follow, compare staff, budget and ribbon news, stadium and relocation, season tickets, discipline, roles
review, AI draft and mock drafts), #111 scouting review, #114 AI cuts, #118 news filters, #119 Hall of Fame, #121–#126
(fans, community, eras, season in review, hot seat, betting), #128 offseason plans, #132 schedule, #133 training,
#137 tendency drift, #145, #146. Parked: #35 traits. Dropped or merged: #29, #60, #66, #68, #73, #37 (into #108), #79.

**The big hidden job:** every built system still needs its Unreal screen. Unreal has a bare Slate front end (league
pick, team pick, a season screen with Continue). The spec is the ImGui prototype and `09-ui-flow.md`; you chose Common
UI and C++.

## 3. 3D game side

**The football is deep. The video game around it is barely started.**

Built: #31 consistency, #32 energy, #46 fast mode (branch), #74 tendencies read by the sim, #89 ratings wiring, #116
paired test.

Partly built:
- #34 position impact: done, but management doesn't read it yet.
- #48 special-teams units: the sim has the units; kick-return schemes, real fakes and the long snapper are still to do.
- #90 momentum: built in the sim; no crowd sound or celebrations.
- #91 hidden traits: on a branch; no personal fouls.
- #93 in-game injuries: pop-up only; no injuries on kicks.
- #97 play calling: on a branch, below its target.
- #98 player intelligence: look-offs, pump fakes and play-action bite only; most of the list is left.
- #110 commentary booth: text done; voice, crowd and cameras not.
- #112 coverage actions: zone reads only; the named match rules are left.
- #136 protection: the basics only.
- #138 plays as data: 24 plays ported, the rest parked.
- #3 scheme knowledge: never reaches the field.

Approved, not built: #47 trick plays and packages, #57 rating ranges (sim centres), #127 camp theme, #129 option routes,
#130 pre-snap reads, #131 drops and line sets, #134 cut blocks, #135 defensive keys and run fits, #140 option offence,
#147 AI calling from the data.

Proposed or parked: #148 play-select screen (proposed, four questions open), #149 pre-play visuals (scope first), #139
defensive playbooks (parked), #51 difficulty (parked, last).

**What no proposal covers at all:** main menu, pause menu, settings, a score bug or any real HUD (it is all debug text),
audio (there is none: no files, no code), a stadium or crowd, replays, a game map (the project opens on the engine's
template map), and a packaged build. These are the gap between "the sim plays football" and "this feels like a video
game", and only `09-ui-flow.md` designs any of it.

## 4. Roadmap: the most direct way to a game that feels like a video game

Goal: launch it, pick two teams, play a full game at a normal pace with a controller, call plays from a screen with
pictures, hear the hits, see a score bug, finish with a final screen. Everything not on that path waits.

**Step 1 — A real game launch (small).**
- A proper map: the field with yard numbers and painted end zones, a simple bowl of stands, sky and lighting.
- It is the startup map, and the game runs without command-line switches.
- A packaged build that runs.

**Step 2 — Menus and HUD in Common UI (medium).**
- Main menu: Play Now (pick home and away team, quarter length), Franchise (today's front end), Settings, Quit.
- Pause menu: resume, timeout, restart, settings, quit.
- Score bug (teams, score, quarter, clock, timeouts), a down-and-distance banner, a play clock, and result banners
  (gain, first down, touchdown).
- A halftime screen and a final screen with the box score.
- This replaces every line of debug text.

**Step 3 — Pace like a real game (medium).**
- Quarter length as a setting (5-minute quarters with a running clock, as football games do).
- After the whistle: players ease off and jog back (playtest note 2), then the play-call screen, then they break to the
  line with the play clock running.
- The ball bounces on incompletions (note 1); a carrier falling forward counts (note 3).
- 4th down: punt, field goal or go for it from the call screen; the kicks already animate.
- The AI snap waits for the play clock instead of 1.2 s.

**Step 4 — The play-call screen, first slice of #148 (medium–large).**
- Offence: the 24 plays already in `data/plays`, grouped by formation, three diagrams across, drawn from the play data
  (routes, blocks, motion).
- Defence: a short call list (Cover 0/1/2/3/4, a blitz or two) with simple diagrams.
- Leave the coordinator's suggestions, the "?" pop-ups and favourites for later. This needs your answers to #148's
  four questions first.

**Step 5 — Minimal audio (small–medium).**
- Whistle, cadence and snap, pads on tackles (louder on big hits), the catch, the kick.
- A crowd bed that swells on big plays (#90 momentum already gives the signal).
- UI clicks and menu music.
- Sounds from a free sound pack or Fab; you install them, and I write the steps.

**Step 6 — Presentation basics (medium).**
- The Meshy player as the default, with jersey numbers and team colours, and the logos removed.
- An instant replay of the last play. The sim is deterministic, so replaying from the play's record is cheap.
- A short camera cut on touchdowns and kickoffs.

**Step 7 — Play it and tune the feel (ongoing).**
- You play full games with a controller; I fix what feels wrong. Short captures for each change.

**Leave for after:** management screens beyond today's front end, the on-field depth items (#47, #129–#140, #147, the
rest of #138), and every management proposal not built. None of it is needed for a game that feels like a video game,
and all of it is easier to judge once the game is playable.

**Decisions needed from you:**
1. #148's four questions (layout, "?" text, the sub prompt, defence mirrors offence), or "first slice only, as above".
2. The default quarter length.
3. Where the sounds come from (a free pack, Fab, or your own).
4. Whether to merge the waiting branches first: groups 9-10, #97, #91, #46.
