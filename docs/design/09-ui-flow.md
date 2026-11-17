# Topic 9 — UI flow (Design)

_Status: **in progress** (2026-11-17), scoped one segment at a time. Research:
[research/ui-flow/00-summary.md](../research/ui-flow/00-summary.md). Builds on Topic 8 (interface and tools) and
Topic 7 (game-day involvement)._

**Segments:** 1 Shell (done) · 2 Regular-season week · 3 Game day · 4 Offseason · 5 Deep tasks · 6 Shared cards
and pages · 7 Settings.

## Principles (from the research)
- **One dense PC layout first, controller support layered on top** (Rob, 2026-11-17). FM26 put a controller-style
  interface on PC and it became its top complaint; FM27 walked it back. Density modes must work at 1080p.
- **Menus navigate, content informs.** Cards show real information and open straight to their screen, never a
  pop-up. Every section opens on its main content.
- **Never remove an expert tool** — hide it behind a density mode instead.
- **Everything is a link** (players, teams, coaches, contracts, dates).
- **Instant screens**, skippable transitions.
- **Controller:** every button keeps the same job on every screen; button prompts always visible; no virtual mouse;
  an obvious focus highlight.
- **Time budget:** about 5 minutes of management a week for a player who sims games, 30–60 minutes with a coached
  game; simming takes seconds a week and doesn't slow as a save ages.

## Segment 1: the shell (agreed 2026-11-17)

### Home: three columns
- **Left — to-do list.** One-line items (Decision / FYI / Story) as Topic 8 I1. Each item works two ways:
  - **Act in the list** for simple decisions: Accept the recommendation · Delegate · Snooze · More info.
  - **Go to it**: opens the right screen with the context loaded (a contract item opens negotiation with that
    player; "hole at left guard" opens the depth chart on that slot; a trade offer opens the trade screen with the
    offer on the table). **Back** returns to the list where you were; a **next item** key (one press on a pad)
    jumps to the next open item.
- **Middle — a full month calendar** filling the space. Each day shows small icons by priority: **our games**
  (opponent, home / away) → **deadlines** (contracts, waivers, trade deadline, cut-downs) → **key league dates**
  (draft, free agency opens, combine) → **events** (owner meetings, press conferences, injury report days). A day
  with more than fits shows the first few plus "+N", which opens the day's full list. Selecting an icon opens that
  item. **Practice toggle:** switches the calendar to each day's practice plan, editable in place (intensity, focus,
  rest days). Month view only; a week view can come later if needed.
- **Right — section menu** (vertical): Home · Team · Scouting · Transactions · League · Business.

### Sections
| Section | Contents |
|---|---|
| **Home** | Calendar, to-do, the cards below the calendar where needed (next game, snapshot) |
| **Team** | Roster · depth chart and package presets · game plan and playbook · practice and training · injuries and medical · locker room and morale · scheme proficiency · **Staff** (coaches, scouts, front office, hiring, "who handles what") |
| **Scouting** | Draft boards and shortlists · prospects · scouting assignments · combine and pro days · **draft room** on draft day · **pro scouting** of other teams' players |
| **Transactions** | Cap table and contracts · negotiations and extensions · tags and tenders · free agency (day by day) · trades (trade finder, offers, block) · waivers and practice squad · transaction log |
| **League** | Standings · schedule and results · stats and leaders · news · awards and power rankings · other teams · history, records and almanac |
| **Business** | Owner (goals, standing) · budget · revenue · tickets and fans · facilities (linked from Team). Hidden when the business setting is off |
| **Settings** (a menu, not a section) | Delegation defaults, difficulty, alerts, density, accessibility, saves |

### Collapsing side panels
- On **Home** both side panels are open.
- On **every other screen** they collapse to thin rails: the **left rail** shows the open to-do count (red badge
  for urgent), the **right rail** shows section icons with the current one highlighted. **Hover** (PC) slides a
  panel out over the screen; moving away tucks it back. On a pad, one button press expands each rail.

### Always visible
Date and phase · next deadline · to-do count · **Continue** · **Stop** (while simming) · search.

### Continue, sim to a date, Fast-forward, Stop
- **Continue** sims ahead and stops only on urgent decisions; staff handle the rest under the delegation settings.
- **Hover over Continue (PC) / hold it (pad)** shows a preview: **what will be simmed** (e.g. "4 days: practice
  Tue–Fri, 2 waiver claims and 1 injury report handled by staff") and **the next stop** (e.g. "Sunday: game day vs
  Chicago" or "Wednesday: Smith's contract deadline — urgent").
- **Sim to a date from the calendar:** select a future day and choose:
  - **Continue** — sims toward that date but stops on urgent decisions;
  - **Fast-forward** — sims straight there; staff make every decision. Confirmation: "Are you sure? Decisions will
    be made without you", with a **"don't ask again"** checkbox. The confirmation lists what lies between (days,
    games, decisions by type).
- **Stop** is available at any time during any sim (Continue, Fast-forward, simming a week) and returns control at
  the next safe point.

### The 9-panel shortcut overlay
One button press opens a **3×3 grid of panels** instantly (no animation). A direction + confirm (or release on a
direction) picks a panel, so each direction becomes muscle memory. On PC, one hotkey then numpad 1–9 in the same
layout.

| | | |
|---|---|---|
| ↖ *Customisable* | ↑ **Team** | ↗ *Customisable* |
| ← **Transactions** | **Centre: Home** | → **Scouting** |
| ↙ *Customisable* | ↓ **League** | ↘ **Business** (default; becomes customisable when business is off) |

- The four directions and the centre are fixed.
- **Customisable slots start empty**, labelled "Customisable"; selecting one asks which screen to put there, and it
  stays until changed.
- Later idea: context sets for game day or draft night.

### Also from the research (to apply across segments)
Per-type alert settings (show / pause / mute, restore muted) · a "Why?" button opening a breakdown panel (not hover
tooltips on a pad) · a "pin to compare" tray available anywhere · labelled shortcuts / bookmarks · preset column
sets for dense tables on a pad · text readable on a TV.
