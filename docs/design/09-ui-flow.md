# Topic 9 — UI flow (Design)

_Status: **all 7 segments agreed** (2026-11-18), scoped one segment at a time. Research:
[research/ui-flow/00-summary.md](../research/ui-flow/00-summary.md). Builds on Topic 8 (interface and tools) and
Topic 7 (game-day involvement)._

**Segments:** 1 Shell (done) · 2 Regular-season week (done) · 3 Game day (done) · 4 Offseason (done) · 5 Deep tasks (done) · 6 Shared cards
and pages (done) · 7 Settings (done).

## Principles (from the research)
- **One dense PC layout first, controller support layered on top** (Rob, 2026-11-17). FM26 put a controller-style
  interface on PC and it became its top complaint; FM27 walked it back. Density modes must work at 1080p.
- **Menus navigate, content informs.** Cards show real information and open straight to their screen. **No pop-up
  instead of a screen** (consistency pass, Rob 2026-11-18): confirmations, warnings and the quick card are fine;
  anything you'd browse is a screen or a to-do item. Every section opens on its main content.
- **Never remove an expert tool** — hide it behind a density mode instead.
- **Everything is a link** (players, teams, coaches, contracts, dates).
- **Instant screens**, skippable transitions.
- **Controller:** layered on later; all pad notes live in the **Controller layer appendix** at the end.
- **Time budget:** about 5 minutes of management a week for a player who sims games, 30–60 minutes with a coached
  game; simming takes seconds a week and doesn't slow as a save ages.

## The layout (agreed 2026-11-18)
_Every screen uses this frame. The segments below only say what fills it._

**Frame, left to right:** **command sidebar · main area (~70 %) · context column (~30 %)**, under a slim **top bar**.
Navigation lives only on the left; the right side only holds information.

### Top bar
Date and phase · a **wide search** (players, staff, teams, Handbook entries) · the **next-stop box** · **Continue** in
the top-right corner (**Stop** while simming), so you read the next stop right before you press. Behaviour of
Continue, the next-stop box and hard stops: Segment 1.

### Command sidebar (all navigation)
- Top to bottom: **To-do** (red count; opens the list over the main area) · **Shortcuts** · the seven **sections**
  (Home · Team · Staff · Scouting · Transactions · League · Business) · **Handbook** and **Settings** at the bottom.
- **Collapsed by default on every screen** (about 56 px, icons). A small **▸ triangle in its top corner** opens it
  (about 200 px, labels; ◂ closes it); a key does the same, and the choice is remembered.
- Collapsed, clicking a section icon shows its screens in a small **flyout**; clicking the same icon twice goes to
  the screen you last used there. Open, the current section lists its screens. Flyouts close on a pick or a click
  elsewhere. **Nothing opens on hover.**
- **Shortcuts:** this phase's 3–4 screens, chosen automatically (game weeks: Depth chart · Game plan · Practice ·
  Injuries; carousel: Hiring · Staff chart · Firings; re-signings: Expiring · Tags · Cap table; free agency: Free
  agency · Contracts · Shortlists; draft: Draft room · Shortlists; camp and cut-down: Depth chart · Roster ·
  Waivers), then below a thin line **your pins** (any screen, kept in every phase). Collapsed, one icon with a
  flyout. **Phase items are swappable** (Rob 2026-11-18): replace any for that phase; it's remembered every season,
  other phases are untouched, and "reset to default" restores the game's picks.
- A section opens on **the screen you last used there** (its first screen on the first visit).

### Main area: screen row, view sub-row, header
- **Screen row** (top of the main area, **underlined tabs** = "go to another screen"): the section's screens, e.g.
  Team: Roster · Depth chart · Game plan · Practice · Injuries · Locker room. Any sibling is one click, even with the
  sidebar collapsed.
- **View sub-row** (under it, **coloured pills** = "change what this screen shows"): the screen's own views,
  filters or tabs (Roster: Ratings · Contracts · Stats · Development · saved views; Game plan: Offence · Defence ·
  Special teams · Playbook · Scheme proficiency). Only shown when the screen has some.
- **Header strip** (optional, under the rows): what the task is about, e.g. negotiation's player header, the trade
  screen's cap and roster before / after.
- **Pages** (player, coach, team, opened from anywhere): the **screen row stays** with the screen you came from
  underlined; a **trail** under it ("← Roster / #72 Okafor") takes you back; the page header follows; the page's own
  tabs are **pills** under the header (a tab's sub-views are pills too). The context column becomes the page's.

### Context column (supporting information)
- **Fixed order, top to bottom:** (1) **status**: who you're dealing with or where you stand (the agent, the other
  GM, your cap, your picks, roster count, vacancies) · (2) **ticker**: what's happening around you · (3) tabs
  **To-do · Suggestions · Needs · Rumours**.
  - **To-do on every screen** (Rob 2026-11-18): your to-do items **for this area** (Staff screens: staff items;
    roster: roster items…), each with its one-click action in place (Assign, Fix, Extend, Promote, Accept). The same
    item as in the main to-do list; handling it in either place clears both. **When the area has no to-dos, the tab
    is hidden** and the column opens on Suggestions; otherwise it opens on To-do.
  - **Needs** means **position needs** only ("RT: starter 33, expiring"): information that guides choices, not tasks.
    Shown where roster decisions happen (roster, free agency, draft, trades, deadline day, UDFA, scouting).
  - Suggestions, Needs and Rumours appear only where the screen uses them.
- A click **collapses** it so dense tables get the full width; remembered per screen.
- **Only Home's is customisable** (choose and order its cards); every other screen's is fixed.

| Screen | (1) Status | (2) Ticker | (3) Tabs |
|---|---|---|---|
| Home | Your chosen cards (next game, snapshot, standings, cap, injuries, news, owner, alerts) | — | — |
| Roster and tables | Roster count, cap | — | To-do · Suggestions · Needs |
| Player page | Compare with my starter, his alerts | — | To-do · Suggestions |
| Negotiation (5a) | The agent: style, rounds left, gap meter, response, Submit / Walk away | Other teams' interest | To-do · Suggestions |
| Trades (5b) | Their GM: interest, response, "What would make this work?" | Trades around the league | To-do · Suggestions · Needs · Rumours |
| Free agency (5f) | Cap strip (now and after pending offers) | Latest signings, next decision round | To-do · Suggestions · Needs · Rumours |
| Draft room (5e) | Your picks | Pick ticker (expands to every pick so far), Offers | To-do · Suggestions · Needs · Rumours |
| Deadline day (5c) | Your cap and roster | Live league feed | To-do · Suggestions · Needs · Rumours |
| UDFA scramble (5d) | Your pending offers, budget left | Signings feed | To-do · Suggestions · Needs |
| Scouting (5g) | Scout workload | New reports | To-do · Suggestions · Needs |
| Staff screens (5h, 6b) | Staff budget, vacancies | Other clubs' hires and firings | To-do · Suggestions · Rumours |

### Live events
Free-agency window, opening day and daily rounds, trade deadline day, the UDFA scramble, the draft, the combine week
and the coaching carousel.
- A **live event bar** sits under the top bar: the clock and countdown, plus **Sim to the next thing that needs me**
  · **Sim to end** · **Delegate**.
- **Continue is the same button**: inside a live event it advances one step of the event's clock, and the next-stop
  box shows the step ("Next: +1 hour"). Steps: half a day (window), 1 hour (opening day, deadline day), 1 day (daily
  rounds, carousel, combine), 1 round (UDFA), 1 pick (draft).
- The **screen row holds the event's tabs** (draft room: My board · Staff board · Consensus · Picks) and the
  **sub-row its filters**. A player opened here takes the main area; the clock and context column stay put.

### Drawers, cards and pop-ups
- **Drawers only for short reference you read without leaving the screen:** the **Why? panel** and **comparable
  contracts**. One drawer at a time, over the context column. Anything with tabs or long tables is a page.
- **Quick card:** the ⓘ after any name, for a look without leaving the screen.
- **No pop-up instead of a screen:** confirmations, warnings and the quick card only.

### Exceptions
- **Game-day play screens** (play-call, the field, the pause menu; Topic 7) are full screen; the frame returns
  after the game. Pre-game, halftime and the recap use the frame.
- **Settings** and the **Front Office Handbook** are screens in the frame (their parts form the screen row).

### Clicks
1 to any screen in the current section (screen row), any shortcut or any section; 2 to any other screen.

## Segment 1: the shell (agreed 2026-11-17)

### Home
- **To-do list** (opens from the command sidebar's To-do). One-line items (Decision / FYI / Story) as Topic 8 I1. Each item works two ways:
  - **Act in the list** for simple decisions: Accept the recommendation · Delegate · Snooze · More info.
  - **Go to it**: opens the right screen with the context loaded (a contract item opens negotiation with that
    player; "hole at left guard" opens the depth chart on that slot; a trade offer opens the trade screen with the
    offer on the table). **Back** returns to the list where you were; a **next item** key
    jumps to the next open item.
- **Calendar** (Home's main area): a full month calendar. Each day shows small icons by priority: **our games**
  (opponent, home / away) → **deadlines** (contracts, waivers, trade deadline, cut-downs) → **key league dates**
  (draft, free agency opens, combine) → **events** (owner meetings, press conferences, injury report days). A day
  with more than fits shows the first few plus "+N", which opens the day's full list. Selecting an icon opens that
  item. **Practice toggle:** switches the calendar to each day's practice plan, editable in place (intensity, focus,
  rest days). Month view only; a week view can come later if needed.
- Home in the frame (Rob 2026-11-18): the **calendar** is the main area and the **cards** (next game, snapshot) are
  its context column; navigation is the command sidebar (see **The layout**).
- **Home's cards are customisable** (Rob 2026-11-18), **only on Home**: choose which cards show and their order
  (e.g. next game, snapshot, standings, cap, injuries, news, owner standing, shortlist alerts). Every other screen's
  context column is fixed, so each screen always looks the same.

### Sections (Rob 2026-11-18, replaces the original list)
Clicking a section opens its main screen (**the screen you last used there**; Roster etc. on first visit). The
**screen row** at the top of the main area lists the section's screens (one click to any sibling), with the screen's
own views in a **sub-row** beneath it (see **The layout**).

| Section | Screens |
|---|---|
| **Home** | Calendar, to-do, cards |
| **Team** | Roster · Depth chart and packages · Game plan and playbook (**scheme proficiency** as a tab) · Practice and training · Injuries and medical (tabs: Day to day with an "Include reserve lists" check box · Reserve lists, the same view as Roster's Reserve tab · At risk · League; #82) · Locker room and morale |
| **Staff** | **Staff chart** (opens here) · Who handles what · People · Hiring (live carousel view during the carousel; the Black Monday firings list opens here) |
| **Scouting** | College · Pro · Shortlists (with the alerts list) · the draft room and combine week as events |
| **Transactions** | **Contracts** (tabs: Cap table · Expiring and extensions · Tags and tenders) · Free agency · Trades · Waivers and practice squad · Transaction log |
| **League** | Standings (with a **power rankings** view) · Schedule and results · Stats and leaders · News · Awards · History, records and almanac. **No "other teams" screen**: every team name links to its team page (6c) |
| **Business** | Owner · Budget · Revenue · Tickets and fans · Facilities (here only; Team links to it). Hidden when the business setting is Off |

### Continue, sim to a date, Fast-forward, Stop
- **Continue** sims ahead and stops only on urgent decisions; staff handle the rest under the delegation settings.
- **Next-stop box** (Rob 2026-11-18, replaces a hover preview): a small always-visible box beside Continue in the top
  bar shows **the next stop** in one line ("Next stop: Wed, Smith's contract deadline (urgent) · 3 days"); clicking
  it expands the detail: **what will be simmed** (e.g. "4 days: practice
  Tue–Fri, 2 waiver claims and 1 injury report handled by staff") and **the next stop** (e.g. "Sunday: game day vs
  Chicago" or "Wednesday: Smith's contract deadline — urgent").
- **Sim to a date from the calendar:** select a future day and choose:
  - **Continue** — sims toward that date but stops on urgent decisions;
  - **Fast-forward** — sims straight there; staff make every decision. Confirmation: "Are you sure? Decisions will
    be made without you", with a **"don't ask again"** checkbox. The confirmation lists what lies between (days,
    games, decisions by type).
- **Major events are hard stops** (Rob 2026-11-18): the draft, free-agency opening, trade deadline day, the UDFA
  scramble, cut-down, Black Monday and the playoffs. **Continue always stops at them, whatever the settings**; the
  only ways past are **Fast-forward** (its confirmation lists the major events you'll skip) or **delegating that
  event itself** beforehand. The next-stop box labels them ("Next stop: Draft (major event)"). **Continue ignores
  clicks for about half a second after any stop**, so a double-click can't skip one.
- **Long processing** (Rob 2026-11-18; season end, generating the draft class): the next-stop box becomes a
  **progress strip** ("Processing season end: development 3 of 6…"); the game **stays browsable read-only** while it
  works and never looks frozen. Target remains a whole-league season in about a minute (Topic 8 X7).
- **Stop** is available at any time during any sim (Continue, Fast-forward, simming a week) and returns control at
  the next safe point.

### The 9-panel shortcut overlay
One button press opens a **3×3 grid of panels** instantly (no animation). A direction + confirm (or release on a
direction) picks a panel, so each direction becomes muscle memory. On PC, one hotkey then numpad 1–9 in the same
layout.

| | | |
|---|---|---|
| ↖ **Staff** | ↑ **Team** | ↗ *Customisable* |
| ← **Transactions** | **Centre: Home** | → **Scouting** |
| ↙ *Customisable* | ↓ **League** | ↘ **Business** (default; becomes customisable when business is off) |

- The four directions, ↖ Staff (Rob 2026-11-18) and the centre are fixed; ↗ and ↙ are customisable. The two
  customisable slots **mirror your first two pins** (Rob 2026-11-18): one list to manage.
- **Customisable slots start empty**, labelled "Customisable"; selecting one asks which screen to put there, and it
  stays until changed.
- Later idea: context sets for game day or draft night.

### Also from the research (to apply across segments)
Per-type alert settings (show / pause / mute, restore muted) → **done in 7a** · a "Why?" breakdown panel → **done
in 6e** (click to open a drawer, no hover) · a "pin to compare" tray → **replaced by Compare (6d, 2 players at
most)** · labelled shortcuts / bookmarks (the 9-panel overlay above) · preset column sets → **saved table views
(6d)** · text readable on a TV → _dropped for now: PC-first layout; revisit with controller support_.

## Segment 2: the regular-season week (agreed 2026-11-17)

### Practice structure
- **Three blocks a day (#22, approved 2026-11-19; proposals/22-practice-types.md).** Blocks 1–2 hold sessions,
  **block 3 is always extra work**. Fixed shapes: game day walkthrough · game · post-game; domestic travel day
  walkthrough · travel · travel; transatlantic flight day travel × 3. A session is **two clicks: level** (full pads ·
  shells · helmets · walkthrough · classroom · strength and conditioning · recovery) **then focus** (Red zone,
  Two-minute, Inside run, 7-on-7, … or Standard), each session half the level's Standard and half the focus. The
  **limits bar** sits across the top of the planner. Rep plans and practice groups (the depth chart's Practice toggle)
  split team snaps. Scheduling more than the defaults costs fatigue and morale.
- **Weekly day off (CBA):** players get at least one full **24-hour day off** every calendar week (Sun–Sat); on it
  a team may only require **injured players' treatment** and **QB coaches' meetings** (CBA Art. 35 §2–3). A day of
  recovery + film + off does not count.
  - **The off day is announced in the code of conduct at the start of camp** (Rob 2026-11-18) (Topic 5 team rules) and is then
    **locked** for practice scheduling. Default **Tuesday**.
  - **Thursday-game weeks:** there is **no day off between the Sunday and the Thursday game** — the CBA's 3 days off
    after the Thursday game satisfy that week, so the locked off day is lifted (Tuesday becomes a walkthrough day).
    Real teams barely practise in a short week (Monday recovery, Tuesday and Wednesday walkthroughs; the injury
    report is an estimate), so the short-week preset defaults to recovery and walkthroughs only.
  - **Bye weeks:** at least 4 days off in a row including Saturday and Sunday (unless the team plays the Thursday
    after the bye); practice is possible on the other days.
- **Other CBA limits tracked by the planner:** 14 padded practices a season (11 in the first 11 weeks, 3 in the last
  6; at most one a week, two in one week once in the first 11); on-field time at most 3 hours a day (+30 minutes of
  position-coach work; helmet-less walkthroughs don't count). The planner warns and won't confirm an illegal week.
- **Individual work:** block 3 is **extra work** on the focus you assign; how much he gets from it (about 20–95 % of
  its benefit) is his personality. **No fatigue cost, a slight injury risk** (Rob, 2026-11-17; #22).
- **Practice presets:** built and named by the user; "same as last week" always available; **delegation with
  rules** (e.g. "Standard week unless we play Thursday, then Short week").

### The standard week (Sunday game)
| Day | Slot 1 | Slot 2 | Slot 3 | What happens | Stop |
|---|---|---|---|---|---|
| Mon | S&C · weight room (fatigue scales its value) | Classroom · own film | Extra work | **Post-game recap** | ✅ |
| Tue | **Day off** (locked) | | | Free agents / practice squad can be signed | — |
| Wed | Classroom · install | Full pads · Standard (the week's padded session) | Extra work | **Opponent scouting report, game plan goes in, injury report (set by the user)** | ✅ |
| Thu | Classroom · opponent film | Shells · Red zone | Extra work | Injury report (delegated) | — |
| Fri | Walkthrough · Situational | Helmets · Two-minute | Extra work | Injury report (delegated) | — |
| Sat | **Walkthrough** (locked) | Classroom (home) / **Travel** (away, locked) | Extra work (home) / Travel (away) | **The day-before stop:** doctor's recommendations, **game designations** (published league-wide today), **practice-squad call-ups** | ✅ |
| Sun | Walkthrough | **Game** | Post-game | **Game day** (Segment 3): inactives, then the game | ✅ |
| Any day | | | | **Waivers, daily** (below) | when a scout flags a player |
| Any day | | | | **Shopping, daily** (below) | never (highlighted when scouts like a player) |

- **One day-before stop (Rob 2026-11-21):** everything before the game sits on **Saturday** (the doctor's
  recommendations, game designations, call-ups), so there is one pre-game decision day and Friday's practice counts.
  Every team's designations (and #10's bent injury reports) publish Saturday; the real league publishes Friday, a
  deliberate change. Inactives stay on game day, the first thing before kickoff (Segment 3), delegable. Short weeks
  move the day-before stop to the day before the game (Thursday game: Wednesday, with Tuesday taking Wednesday's
  scouting report, game plan and injury report; Monday night: Sunday).
- **Waivers are daily** (Rob 2026-11-21; the real league's 24-hour claim period, busiest Monday and Tuesday). The wire
  runs every day. When a scout flags a player worth a claim, **the sim stops** with a to-do item listing the 1–3 players
  and why. The item offers **Don't stop for waiver players for X days / forever** and **Delegate waiver claims** (staff
  claim by your rules and the item reports what they did). Days with nothing flagged don't stop.
- **Shopping is daily too** (Rob 2026-11-21, #42): players offered to you by agents and AI teams collect in a
  **Shopping** to-do category you can brush past. When your scouts like one, the item is **highlighted** with the
  scout's one-line reason. It never stops the sim; mute or delegate it like waivers.
- **Default stops: Monday (recap), Saturday when something needs you, and game day** (complaint review, Rob
  2026-11-18; Saturday replaces Friday 2026-11-21). **Wednesday and Saturday stop only when something needs you** (an injury call, a game-plan decision, a
  designation the staff won't make alone); otherwise staff handle them and they show as summary lines. A setting
  restores the Monday / Wednesday / Saturday stops for hands-on players. Every stop can be delegated, down to game
  day only. The ✅ marks in the table above are the hands-on setting.
- The game plan lives on the **Game plan screen** with the opponent matchup panel in its context column.
- **The day before every game is locked** (Rob, 2026-11-17): **home games → walkthrough; away games in North America
  → walkthrough + travel.** Transatlantic trips use the chosen flight day instead.
- **Travel:** games in North America follow the **standard cadence automatically** (fly the day before the game,
  every trip; Rob 2026-11-18) — nothing to set. **Only transatlantic trips
  let the user pick the flight day:** early in the week (less travel fatigue and jet lag, limited practice access
  at the away site) or late (most of the week's practice, more fatigue).
- **Short weeks** get their own presets: Thursday game (Mon recovery / film; Tue scouting report, game plan, injury
  report; Wed the day-before stop: doctor's recommendations, designations, call-ups; Thu game), Monday night (everything one day later),
  late-season Saturdays, international trips, after the bye.
- Non-practice events land on the calendar on their day: team meetings and player conversations, press
  conferences (big moments), owner check-ins, captain meetings. Weather prep (e.g. outdoor practice before a cold
  road game) is a practice focus.

### Monday post-game recap (agreed 2026-11-17)
Four views as pills in the sub-row; opens on Our game; Continue moves on from any tab; stays reachable from that
game's calendar icon; on a bye week it opens on Scores; fully delegable (then just a calendar entry).
1. **Our game:** score by quarter + total (the familiar post-game layout); team stat comparison (total yards,
   passing / rushing, turnovers, third downs, time of possession, penalties); **top performers for each team**, side by side
   broadcast-style (one team left, the other right; no highlight; details at implementation) with grade + game and season stats; injuries with the doctor's expected time out (fogged); a
   **key-plays strip** (scoring drives, turnovers, big plays). Replays from the strip are a later nice-to-have.
2. **Scores:** every game with quarter-by-quarter scores and the total, plus **one top performer per team** (grade +
   stats) beside each game; tags for upsets and standout performances. Selecting a game **unfolds it in place** to a
   small version of Our game (only if it fits on the same screen; otherwise it opens that game's box score).
3. **Standings:** division and conference views with movement arrows; a **playoff picture** view (seeds if the
   season ended today, in the hunt, clinched / eliminated) that **appears from the halfway point of the season**
   (data setting).
4. **Around the league:** one or two story headlines, **notable injuries** (upcoming opponents first) and **notable
   transactions of the week**.

## Segment 3: game day (agreed 2026-11-17)

### Pre-game (Sunday's stop)
- **Game** (pill view):
  - **Game-day roster:** from the 53 plus up to 2 practice-squad call-ups, declare the inactives so **48 are active
    (47 unless 8 are offensive linemen)**, plus the emergency third QB (2026 rules). The doctor's Saturday
    recommendations pre-mark who can't play; staff suggest the inactives; confirm or delegate.
  - Final injury statuses, weather and field.
  - **Game plan summary: minor tweaks only.** Large last-minute changes leave the team **less prepared** (an install
    penalty scaled by how big the change is and how late it comes).
  - **Involvement for this game:** defaults to the usual level set in settings; changeable here.
- **Game management** (pill view; the niche "let the head coach decide" settings): coin toss preference, timeouts,
  challenges, 4th downs, 2-point tries, clock / kneel-downs, onside kicks. Each: decide yourself, or let the head
  coach decide (his game-management rating and aggression).

### During the game
- **Instant result:** jumps straight to the result, no stops.
- **Sim (watched):** a drive tracker at speed; **jump in at any snap**. **Stops at halftime** with no separate screen,
  just the option to continue.
- **Call-and-result / Coach / Play:** the play-call screen (personnel → formation → play, coordinator suggestion,
  situational filters, first read on the play art), the pause menu (timeouts, challenges, substitutions, game-plan
  adjustments, involvement switch, stats) and the context screen on every jump-in, as in Topic 7.
- **In-game injuries:** the doctor reports. **Minor injuries can return, with a higher injury risk** for the rest of
  the game; **major injuries can't return.** The return decision is the user's or delegated.
- **Halftime screen** (in Call-and-result, Coach and Play): two pill views: **Our game** = the Monday recap's "Our game" view (score by
  quarter, team stats, top performers, injuries, key plays); **Adjustments** = coordinators' suggestions and high-level
  adjustments, with a link to the depth chart.
  A **scoreboard strip of the other games** sits on the halftime screen. A live in-game ticker is a later
  nice-to-have.

### After the game
- **Jump straight to Monday** (the recap). Press conferences only for big moments (Topic 5).

## Segment 4: the offseason (agreed 2026-11-17)
- **Phases follow the pro calendar** (Rob 2026-11-18: align to the real pro order; order and dates checked against the pro rules files at build time). Shown on
  the calendar Home as **coloured bands**; the to-do list shows the current phase's checklist.
- **Each phase opens with an intro card** (what it is, deadlines, what's yours, what staff do if you delegate), with
  **"don't show again"**. All cards also live in the **Front Office Handbook** (Key dates, 6f).
- **Bulk tools** wherever a chore repeats (re-signings, cut-down, practice squad). Every stop can be delegated; the
  whole offseason can run on Fast-forward.

| Phase (pro order) | Key screens | Default stop |
|---|---|---|
| Season end + awards, season review | Season review, awards, retirements | ✅ |
| Owner season review | Goals, standing, budget (Topic 6) | ✅ |
| **Black Monday** + staff hiring and firing | Most coach firings the day after the regular season; the kick-off for the carousel (5h): interviews, scheme fit, relationships | ✅ |
| Combine (and the tag window) | Measurables, prospect updates | ✅ |
| Re-signings, tags and tenders | Expiring contracts with staff recommendations, bulk actions | ✅ |
| Free agency (negotiating window → opening day → daily rounds → quiet weeks) | One live screen (5f): negotiating window in half-day steps, opening day hourly, then daily rounds | ✅ window opens |
| Offseason programme opens | Practice presets, attendance, scheme install and learning period | ✅ |
| Draft | Draft room (Segment 5) | ✅ |
| **UDFA** | **Its own screen / mini-game** (a live signing scramble, like trade deadline day; Segment 5) | ✅ |
| Rookie minicamp | — | — |
| OTAs and mandatory minicamp | Practice presets, attendance, install | ✅ |
| **Code of conduct — at the start of camp** | Team rules, including the locked weekly day off | ✅ |
| Training camp + preseason (game count set at league setup, 7b; default 4) | Joint practices booked at camp opening (#19: up to 2 partners, host one) · position battles, roster-bubble watch; **each preseason game can be played like any regular game** (involvement chosen as usual) | ✅ each game |
| Cut-down to 53 | Bulk cut tool with recommendations, waivers, practice squad | ✅ |

- **Delegate for X days** (Rob, 2026-11-17): any job can be handed to its staff owner **for a set number of days or
  until a date**, then it returns to you automatically (e.g. sign the big free agents yourself in the first three
  days, delegate filling the bottom of the roster for a week, then you're back in charge). Applies everywhere, not
  only free agency; the to-do list shows the delegation and when it ends.

## Segment 5: deep tasks (agreed 2026-11-18)

### 5a. Contract negotiation (agreed 2026-11-17)
Entry: an expiring-contract to-do item, "Negotiate" on a player card, or the free-agency board.

**Layout:** the standard frame (see **The layout**).
- **Player header** across the top of the main area (compact, always visible): name, position, age, overall /
  grades (fogged), current deal; **what matters to him** in words, each with the confidence meter; **comparable
  contracts** open in a drawer.
- **Main area:** the **offer builder** with **Simple / Advanced** (Simple = years, per year, total guaranteed, the
  structure filled in by the cap manager; for bottom-of-roster re-signings. Advanced = per-year base, signing
  bonus, roster / workout bonuses, incentives, escalators, full / injury guarantees). **Promises:** starting role,
  no-trade, future extension. Directly below: the **live cap table** (each year's cap hit, cap room, **dead money if
  cut**) with a **Scenarios** toggle (cut before / after June 1, restructure, extend, trade).
- **Context column:** (1) **the agent**: name and style, **rounds left**, a gap meter (ask vs offer), his response in
  one or two lines with reasons, **Submit** and **Walk away** · (2) other teams' interest in free agency (fogged) ·
  (3) To-do · Suggestions.

**Negotiation rules.**
- **You negotiate with the player's agent**, not the player. The player's preferences drive what he wants; the agent
  is the voice and the style.
- **Rounds left are variable:** a close offer earns more rounds, an extreme lowball can leave only one. The agent's
  style sets the base. When rounds run out he walks for now and a cooling-off period starts.
- Lowballs and broken promises hurt the agent relationship and the team's reputation (Topic 3 #26).
- Delegation: the **Delegate** button (6g), e.g. the GM negotiates within limits (max per year, years, guarantees).
- Bulk re-signing: "use the staff's recommended offer" in the re-signing table.
- Quick actions, no negotiation: rookie-scale deals, tags and tenders, fifth-year options.
- **Greyed-out options carry an ⓘ** (Rob 2026-11-18, same as the quick card's ⓘ): clicking it explains why, e.g.
  "No-trade clause: only for players with 5+ years of service", "Can't offer 6 years: over the maximum for his age".
- **Priority shifts are explained** (Rob 2026-11-18): when what matters to him changes between rounds, the agent's
  response says why ("Security matters more to him now: another team offered 4 years guaranteed") and the changed
  words in the player header briefly highlight.

**Agents (lightweight now, Rob 2026-11-17; supersedes Topic 3 #24 "agents as people later" for these parts):**
each player has an agent with a **name**, a **style** (e.g. tough, fair, quick-closer: sets base rounds, how hard he
pushes, guarantees vs total money) and a **relationship score with your front office**; one agent represents
several players. **Later:** bundling clients, agent-driven holdouts, steering free agents to favoured teams.

### 5b. Trades (agreed 2026-11-17)
The standard frame, like negotiation.
- **Header strip:** both teams' cap room and roster count before / after.
- **Main area: trade board** — your side and their side as asset columns (players with contract summaries; picks
  showing your view of that class tier, e.g. "Round 1: Deep"; a conditional-pick builder); below, an **impact panel**:
  cap effect for both teams now and in future years, **dead money** from trading him, and **depth-chart impact**.
- **Context column:** (1) **their GM**: name and philosophy tag, interest meter, response with reasons, **"What would
  make this work?"**, link to your pro scout's report · (2) trades around the league · (3) To-do · Suggestions · Needs ·
  Rumours.
- **Ways in:** **Make a trade** (#40): from the Trades screen or any player or team page, opens this board with a
  team you pick (empty, or with that player added); **Offer trade** sends it. A **trade finder** in v1 (target a player / position → likely partners and packages; shop your player →
  likely offers), using your staff's valuations (fog); public trade tags (Untouchable, Not for sale, Listening, For sale; #40); incoming offers
  as to-do items (Accept / Counter / Decline in place).
- **Trade block:** a league-wide list of every player with a chosen public tag, filterable by position, age, contract
  and team status (buyer / seller); selecting one opens the trade board with him added. **Rumours** are their own
  **toggle / filter**: untagged players your sources say may be available. Each rumour shows its **source** (pro scouts,
  front-office relationships rating, news leaks) and **confidence**; rumours can be stale, overhyped or planted (better
  scouts and relationships → more accurate), grow more frequent near the deadline and in the offseason, and fade.
  Calling the team tests a rumour (their GM's real response).

### 5c. Trade deadline day (agreed 2026-11-17)
A **live event** (see **The layout**): the live event bar shows the **countdown**; **Continue moves one hour**. Screen
row: **Offers** (calls and offers queue; offers expire) · **Shopping list** (targets and players you're shopping,
with status) · **Buyers and sellers** · **Trade block** (with rumours). Context column: (1) your cap and roster ·
(2) the **live league feed** of trades · (3) To-do · Suggestions · Needs · Rumours. **Delegate** lets the GM work the phones
within your policies, with a summary of what he did.

### 5d. The UDFA scramble (agreed 2026-11-17)
A **live event** right after the draft's last pick (Continue moves one round). **Main area:** the undrafted pool ranked by your board, with position
needs, an **opportunity indicator** ("clear path at LB" / "buried") and scheme fit. **Context column:** (1) **your pending
offers** with short countdowns and the UDFA budget left · (2) a live feed of signings · (3) To-do · Suggestions · Needs. Players choose on **bonus**, **guaranteed salary**,
opportunity, fit and reputation; other teams' offers are fogged; decisions come in rounds over a short window; signings
must fit the 90-man roster. **Tryout invites** at rookie minicamp. **Delegate** hands the scramble to the scouts
with your priorities.
- **UDFA money (real rule, CBA Art. 7 §1(i) "Undrafted Rookie Reservation"):** each team has an **undrafted signing-bonus
  budget**, shared across all its undrafted signings — defined as **about 0.088 % of the salary cap** (the 2021
  reservation of $160,000 ÷ the 2021 cap; about $265,000 at the 2026 cap). **Guaranteed base salary is open** (counts
  against the cap). Undrafted contracts: 3 years, no performance escalator, no option bonuses, no renegotiation before
  the end of year 2.
- **Drafted rookies keep the rookie wage scale** (each slot a share of the cap; Rob 2026-11-17). No full rookie pool /
  team allocations: the real pool mostly stops teams overpaying rookies, and the fixed scale already does that.

### 5e. Draft day: the draft room (agreed 2026-11-17)
**One sitting:** all seven rounds run in one go (one offseason stop, not three nights). **No announcement moments**,
not even for round 1.

**Live event bar:** current round and pick, who's on the clock, the countdown; **Continue moves one pick**. Your next
pick and every pick you own (comp and conditional picks included) head the context column.

**Screen row: the boards** (Rob 2026-11-17):
- **My board = your shortlists.** Opens on the default **prospect shortlist** (ranked / tiered all season in
  Scouting), with a selector to **toggle to any of your shortlists** (see "Shortlists" below). Optional: if you don't
  build one, the staff board does the job.
- **Staff board** (your director's) and **Consensus** (media and pundits).
- **Picks:** all picks of **one round** as a full-size table: made picks (player, position, school) and upcoming slots
  (the team picking, traded picks marked with the original owner), the current pick highlighted, your picks marked.
  **◀ / ▶ round arrows** step back to earlier rounds or ahead to see where teams pick later; opens on the current
  round.
- **Every board's sub-row** has the shortlist selector, a position filter and an "available only" pill, replacing a separate best-available tab.
  Drafted players drop out or grey out, **team-need markers**, **class-tier tags**, grades through the fog.
  Selecting a prospect opens his **player page in the main area** (the clock and context column stay; Back returns to the board) (profile, measurables, scout / medical / interview notes,
  comparable players, how sure the staff are).

**Context column** (the war room), in the standard order: **your picks** first, then:
- **Pick ticker** (small): the last 3 picks and the next 3 on the clock, so you can follow the draft from any board
  tab. **It expands in place into a scrolling list of every pick so far** (complaint review, Rob 2026-11-18: earlier
  rounds are never hidden); the Picks tab still shows full rounds.
- **Offers:** trade offers for your pick (badge when new ones arrive) and **"call teams"** to trade up or down; pick
  values follow your view of the class tier. Expands when you're on the clock.
- **Suggestions** (scouts vs coaches can disagree) · **Needs** · **Rumours** (who likes whom, fogged), as tabs under
  Offers.

**Flow and sim controls.** The draft **never sims on its own**, so you can always trade up before your pick. Controls:
- **Continue** (advance exactly one pick, whoever's it is)
- **Sim to pick X**
- **Sim to my next pick** (the live bar's "Sim to the next thing that needs me")
- **Sim to end of draft**

Simming past one of your own picks **warns first** that the staff will make the pick from their board (or yours, if
built). **Delegation:** any portion of the draft (a range of picks or rounds, e.g. 4–7) can be handed to the staff
with your priorities (needs, positions to avoid, best available vs need).

**The clock:** when you're on it, a **real countdown** with offers arriving; if it runs out, the pick is auto-made
from your board (else the staff's). A setting makes it **untimed for you** (AI teams' picks still paced).

**After the last pick:** a **draft recap** screen (every pick by round and by team, yours highlighted, your class on
one panel), then straight into the **UDFA scramble** (5d). Media draft grades arrive the next day as a news item.

### 5f. Free agency (agreed 2026-11-17)
**One live screen for the whole period** (a live event), a precursor and then the main event:
1. **Negotiating window** (the 2 days before the league year, the real legal tampering period): you enter the live
   view, and **each Continue moves about half a day**. You can make offers, and a player who likes one gives a
   **verbal agreement** (window only). **Nothing is signed until the league year opens**; verbal agreements then
   become signings if they still fit the cap. **They can fall through before then** (Rob 2026-11-17): a rival tops
   your offer, the player has second thoughts, or his agent shops the deal; the chance depends on the gap to the
   rival offer, his personality (loyalty, professionalism) and the agent's style. Breaking one costs the player and
   agent some reputation; you can break yours too (with a relationship hit). **Needs tuning and scoping later** (Rob
   2026-11-17): the costs must be big enough that breaking an agreement isn't simply worth it.
2. **Opening day: hourly steps** (Continue = +1 hour), like deadline day. The big names decide fast.
3. **Daily rounds** (about 2 weeks): each morning players with offers decide.
4. **Quiet weeks:** the market thins, leftover veterans' prices drop; some wait for camp or injuries.

**Player responses** (Rob 2026-11-17; verbal agreements exist **only in the negotiating window**):
- **Accept:** he signs on the spot (in the window: a **verbal agreement** instead, as above).
- **Reject.**
- **Negotiate:** he asks for more (opens the 5a negotiation).
- **Close to deciding:** he's near a choice, with the teams considered (fogged). His **agent may reveal what he'd sign
  for with another team and give you the chance to outbid** (by agent style and relationship; the figure can be
  inflated by a hard-bargaining agent).

**Screen row:**
- **Market:** every free agent; the sub-row has a **position filter**, an "available only" pill and the **shortlist
  selector** (opens on the default free-agent shortlist). Columns: age, role overall (fogged), asking range, interest in you, teams considering
  (count), status. Tags: UFA, RFA (tender and compensation owed), **comp pick impact** (signing him cancels one of
  your projected comp picks).
- **My offers:** each offer, its status, the player's latest response, when he decides next.
- **Moves:** who went where and on what terms, sortable.
Selecting a player opens his **player page in the main area** (6g grid) with a **quick offer** in the context column; "Negotiate" opens 5a.

**Context column:** (1) **cap strip** (space now and after pending offers; the 5a Scenarios toggle) · (2) **ticker**
(latest signings, time to the next decision round) · (3) **To-do · Suggestions · Needs · Rumours**.

**Offers and the cap:** you may **over-commit** pending offers with a warning. If an acceptance doesn't fit, you get
until the next step to clear space (cut, trade, restructure), otherwise the deal falls through and the agent
relationship takes a hit.

**RFA offer sheets:** his team has **5 days to match** (real rule); the draft-pick compensation shows before you send.

**Visits (simple version now):** invite a free agent to visit (limited slots per day); the visit **raises or lowers
his interest** (facilities, coaches, scheme fit, team mood, reputation), shown afterwards as a word.

**Delegation:** the **Delegate** button for X days, as agreed (e.g. big names yourself on opening day, then the GM fills the bottom
of the roster within a budget and priorities).

### 5g. Scouting (agreed 2026-11-18)
**Auto-scouting** ("trustworthy", roster scoping #13): if you never touch assignments, the **director of player
personnel** assigns the scouts sensibly (likely top of the class, your needs, your shortlists, each scout on his strengths).
Trustworthy means sensible choices, not accurate reports: accuracy still follows your staff's ratings.

**One director of player personnel** (the existing role all scouts report to) writes both the college board and
the pro report (Rob 2026-11-18; replaces a separate head pro scout as the report's author). The Scouting section's screens are **College**, **Pro** and **Shortlists**; College and Pro each use
only the scouts hired into that role. **3 college and 3 pro scouts per team for now (needs tuning).**

#### College
Sub-row: **This year's draft** · **Next year's draft** · **Assignments** · **Combine & pro days** · **Visits** ·
**Hindsight**.
- **Boards (main area):** position filter, shortlist selector, tags "Undeclared" / "Returned to school". Columns: %
  scouted, verdict (Day 1 / Day 2 / Day 3 / Priority FA), staff projected range vs the public mock, flags (injury,
  character, legacy), depth-chart fit. **Context column:** (1) scout workload · (2) new reports (a **weekly batch**, rolled up in
  the to-do list) · (3) To-do · Suggestions · Needs.
- **Juniors who go back to school** (Rob 2026-11-18): before the **early-entry deadline (mid-January)** eligible juniors
  carry an "Undeclared" tag with the staff's (fogged) estimate of whether he'll declare; personality and interviews
  sharpen it. At the deadline a news item and a to-do list who returned. A returning junior (occasionally a
  third-round talent) **drops off this year's board** ("Returned to school") and **moves to next year's board keeping
  your scouting** (a head start on teams that ignored him). He then develops for a year (ratings and measurables can
  rise or fall), so the **changeable parts of what you know widen a little** until re-scouted; personality and
  character notes stay. Next year's board also holds underclassmen eligible next year (scoutable early, but they'll
  change).
- **Assignments:** one row per college scout; target = a **player**, a **shortlist**, a **position group**, a
  **region** (Rob 2026-11-18: geographic college regions plus international), a **part of the draft** (Rob
  2026-11-18: **Day 1**, **Day 2**, **Day 3 – undrafted**, by the consensus range) or **hidden gems** (prospects
  ranked low or unranked by the consensus, so the scout digs for players others are missing), or **"director
  decides"** (default).
  Each scout's strengths shown; his organisation rating sets how many players he covers a week. **Film only** (no
  live trips); the deep dives are combine interviews and visits.
- **Combine** (a live event week): **the top 300 prospects are invited** (Rob 2026-11-18; close to the real combine's
  about 320–330). Results stream in, a risers / fallers board updates. **45 formal interviews per team**
  (the real limit since 2020, down from 60); informal chats aren't modelled. Pro days on the calendar; choose which
  to attend; non-invitees are measured only there.
- **Visits:** between the combine and the draft, **30 visits per team** (the real "top 30" limit): interview,
  medical and drills. **A visit gives a lump gain in % scouted for that player** (one figure, to tune; Rob
  2026-11-18), on top of the personality and medical detail. Visits are the main deep dive before the draft.
- **Hindsight:** after each season, each scout's hits and misses and his track record.

#### Pro
Sub-row:
- **Director's pro report** (home): who's available, who's shopping, cap-trouble hints, recommendations.
- **League players:** every player on other teams, filters and shortlists (trade targets, future free agents).
- **Rumours:** the **trade block** and **rumoured available** players (as in 5b, with the Rumours filter), so you can
  scout players who might be had.
- **Upcoming free agents:** next year's class, with each player's chance of reaching the market.
- **Assignments:** pro scouts; target = a player, a team, a position group, a shortlist or "director decides".

#### The player page (prospects and pros, opens from anywhere)
_Superseded by **6a** (one page for every player, six tabs). Kept for the scouting detail; the "Draft profile" tab
below became a sub-tab of 6a's Reports tab. The draft room and free agency open the 6a page in the main area (6g)._ Original 5g version — Header: verdict, % scouted, projected range vs the mock (prospects), flags, profile type. Tabs: **Report** (grades
at the level the fog allows) · **Scouts** (each scout's report, confidence, track record, disagreements) ·
**Measurables** (combine, pro day, private workouts side by side) · **Production** (stats with strength of
opposition) · **Personality** · **Medical** · **Comparables** · **Fit**. Actions: add to a shortlist, assign a
scout, interview, visit.
- **Pros also get a "Draft profile" tab** (Rob 2026-11-18): his combine and pro day numbers and **your club's
  scouting report from his draft year** (frozen as it was, with the verdict and projected range you had), plus where
  he actually went. If your club never scouted him, only the public numbers and the consensus rank. A common way to
  look at league players, and it feeds the hindsight reports.

### 5h. Hiring a coach (agreed 2026-11-18)
**The coaching carousel runs on a calendar** (Rob 2026-11-18):
- **Black Monday:** the day after the regular season's last game (the same moment every year, not a fixed date),
  when **most head coach, coordinator and position coach firings happen** (yours and the AI's). It is the
  **kick-off date for coach hiring** and an offseason stop. **Black Monday arrives as a to-do item** (Rob 2026-11-18, replaces a pop-up) that opens
  the **firings list** (team, coach, role, record, reason) with a **toggle by coaching role** (head coaches,
  coordinators, position coaches, all), linking to each coach's card and the new vacancies.
- **In season:** you can fill any open position at any time (from free agent coaches or by promoting your own;
  in-season firings make an interim coach from your staff). **Free-agent coaches can be interviewed and hired any
  time. Requests to interview coaches employed by other teams are denied in season** (Rob 2026-11-18); near the end
  of the season and in the playoffs only back-channel interest is possible (early negotiation E1–E3) until the real
  windows open.
- **Real-style timeline for other teams' coaches** (rules data; the league memo changes yearly, so these are close
  to the recent rules): first interviews (virtual) from a couple of days after Black Monday; coaches on **playoff
  teams** can only have first interviews while their team is alive, **second (in-person) interviews and the hire
  wait until they're eliminated**. Promotions can't be blocked; lateral moves need permission or a trade (E2).
- Almost all head coach and coordinator movement happens in the weeks after Black Monday; AI teams compete for the
  same candidates in daily steps.

**Hiring screen** (Staff → Hiring, standard frame). Main area: candidates with a **role filter** (head coach, coordinators, position coaches,
front office and scouts, medical), the **shortlist selector**, columns: current job, age, **preferred schemes**
(fogged until scouted), **proficiency in your current schemes** (word), key ratings (**words**; scouting sharpens them, 6b), reputation and tree,
**relationships** (people on your staff or candidates he'd want, or won't work with), availability (free /
promotion only / needs permission / in the playoffs), interest in you, salary range. Context column: (1) **vacancies** and the
**staff budget** · (2) other clubs' hires and firings · (3) To-do · Suggestions (with **scheme impact**: "moves your
offence to West Coast, learning period about half a season") · Rumours. The full staff chart is one click away.

**Two-phase interviews, limited slots** (Rob 2026-11-18): a set number of **first interviews** (virtual), then
fewer **second interviews** (in person) per search; numbers to tune. Interviews reveal his preferred schemes,
personality, some ratings and **what he wants** (play-calling, hiring control, keeping or replacing coordinators,
roster input). **A meddling owner may suggest candidates and fill one or two of your interview slots** with them
(by owner personality), reducing your flexibility.

**The interview panel** (Rob 2026-11-18): your **head coach, GM and owner sit in on interviews** (the head coach
not when you're hiring his replacement). After each interview each gives a **recommendation with reasons**: shared
relationships, similar scheme, similar personality, ratings, fit with the staff ("I worked with him in Denver",
"same defence we run", "too soft for this room"). Their reads are fogged by their own ratings and biases. **Going
against them has a cost:** the more stubborn the person (personality), the stronger the reaction to being
disregarded (mood, his relationship with you, friction with the new hire; for the owner, standing).

**Relationships** (Rob 2026-11-18; replaces simple head coach recommendations): every coach has **relationships
with people he has worked with**: ones he likes and would want you to bring in (his tree, former colleagues) and
ones he won't work with. After a hire he **recommends** his people for open jobs. Hiring people he likes helps staff
harmony and shares philosophy (shorter learning periods); hiring people he dislikes causes friction.

**Offer and promises** (Rob 2026-11-18): contracts are **fully guaranteed** (firing = paying out the rest from the
staff budget). To land big-name coaches you can add **promises**: play-calling, control over hiring his assistants,
keeping or bringing named coordinators, roster input, contract length, facility upgrades, a QB plan ("we'll
add a starting QB"). Promises are tracked like player promises: honoured or broken, they feed your front-office
reputation (R4) and future candidates' interest. Lightweight agents as in 5a.

**Required roles** (Rob 2026-11-18): the **head coach and the coordinators are mandatory**. **Position coaches are
optional**: you can go without one to save money or by choice; that group's development and practice reports
suffer, but it never blocks you.

**Coach workload:** see Topic 4 A4 (capacity, load per duty, effectiveness; load bars on the staff chart).

**Assistants:** by default **you** hire them; the job can be delegated to the **head coach** (who uses his
relationships) or the **GM**, via the delegation screen (and "Delegate for X days").

**Firing:** from the staff page or on Black Monday: the rest of the contract is paid, the owner reacts, and players
loyal to the coach react (morale).

### Shortlists (Rob 2026-11-17, applies everywhere)
- **Unlimited shortlists of your own creation** (e.g. "trade targets", "2028 QBs"), each rankable and tierable.
- **Three defaults:** a **free-agent shortlist**, a **prospect shortlist** (the draft "My board") and the **Emergency list** (#81).
- **"Managed by" toggle on every shortlist: Me or Staff** (#81, Rob 2026-11-22). Staff lists are kept by your staff (pin a player to keep him); flip to Me to take one over (contents kept). The emergency list starts on Staff, every other list on Me.
- Any player can be added to any list from his card or any table (one press).
- **A shortlist selector toggles through all your lists** in the Draft room, Free agency and Scouting (and the trade
  finder). Full design of the shared component in Segment 6.

## Segment 6: shared cards and pages (agreed 2026-11-18)
The pieces that open from everywhere (everything is a link). Parts: **6a** player page and quick card · **6b** coach
and staff page, staff chart · **6c** team page · **6d** tables, shortlists and compare · **6e** the "Why?" panel ·
**6f** Front Office Handbook (intro cards, More info, rulebook, concepts, search).

### 6a. Player page and quick card (agreed 2026-11-18)
**One page for every player** (yours, other teams', free agents, prospects); the tabs fill by context. Everything
follows the fog rules (Topic 2 F1–F12): you see what your staff believe. Replaces the 5g player page's tab list.

**Layout:** the standard frame (see **The layout**): the page in the main ~70 %, and a **context column** (~30 %) with his
**Suggestions**, **Compare with my starter**, and his **alerts** (bell, "remind me"). Same width wherever it opens.

**Header (always visible):** name, number, position, best role, archetype, age, years in the league, team; overall
and potential at the fog's level; contract line (cap hit, years left); status flags (injury, contract unrest, trade
block, morale, expiring). **Actions:** shortlist, compare; yours: extend, release, trade block, individual
training, depth chart; others: trade for, scout; free agents: offer.

**Six tabs** (pills under the header):
| Tab | Contents |
|---|---|
| **Profile** | **Staff verdict** at the top: a one-line verdict ("starting-calibre LT, high floor, limited ceiling") · **letter grades: Athleticism · Technique · Mental · Potential** (same scale and confidence markers as scouting reports, F1; each grade weighs only the ratings that matter at his position) · up to **3 strengths and 3 weaknesses** as phrases (from key ratings vs his position, e.g. "top 10 % pass-block footwork among LTs") · **role fit** (best role, fit in your scheme, other positions). Written by the position coach (yours) or scouts (others), so fogged. Then **every rating by group**: **key ratings for his position bold**, the rest dimmed, toggle **Key only / All**; viewing him at another position moves the highlighting |
| **Development and health** | Potential range, this season's growth and its sources (snaps, practice, training, **coaching by name**, e.g. "OL coaching 14.1"), scheme familiarity, peak and decline projection · **individual training set here**: focus (rating group or retraining at a new position), the coaches on that duty and their effective rating, expected effect · offseason programme and how well he sticks to it · **medical**: current injury, history, wear, risk · **Suggestions** (Rob 2026-11-18): the position coach (or HC) proposes ways to speed his growth, e.g. "more snaps: he's ready", "individual training on hand technique", "try him at guard"; **Accept** applies it in place; quality follows the coach's ratings |
| **Stats and history** | Season, career, game log, splits · transactions, awards, milestones |
| **Contract** | Year by year, guarantees, dead money if cut or traded, agent, extension eligibility, contract history (hidden for prospects) |
| **Personality and morale** | Traits (fogged), character, morale and its reasons, relationships, mentor, locker-room role |
| **Reports** | Sub-views (pills): **Summary** first (consensus, disagreements, whose track record is better), then one per report. Yours: **practice report** (the latest full evaluation, then the weekly notes; #28) · draft profile. Other teams': each pro scout · director of player personnel's pro report · draft profile. Prospects: each scout · director of player personnel · measurables (combine, pro day, workouts) |

Prospects use the same slots: Profile holds report grades, fit and comparables; Development and health the
medicals; Stats and history college production; Reports the scouts and measurables.

**"Why?" on a rating** (Topic 8.4): selecting a rating opens a panel with its **source** (practice report or which
scout, and when), **confidence** (band width and why, e.g. "±3: OL coach 14.1, 2 seasons with us"), **what changed
it** this season as a **net change** ("+2 this season, as your staff see it") with a link to the Development page,
where growth sources show by sign only (#30, 2026-11-19; progression §10), and a **small career graph**. Shared look
in 6e.

**Quick card:** a small **ⓘ** after a player's name everywhere opens it; the name itself opens the full page. Shows the header line, his 6 key ratings, contract
line, flags and "Open page", to check a player without leaving the screen.

### 6b. Coach and staff page, staff chart (agreed 2026-11-18)
**Coach page**, same shape as the player page.
- **Header:** name, role, age, team, **preferred offensive and defensive schemes** (Rob 2026-11-18), personality label, contract line (salary, years left; fully
  guaranteed). Flags: burnout risk, expiring, hot candidate, open to interviews elsewhere. **Actions:** yours: assign
  duties, extend, promote, fire; others: request interview (when the rules allow), shortlist.

| Tab | Contents |
|---|---|
| **Profile** | **Verdict line plus up to 3 strengths and 3 weaknesses in words** (as players, e.g. "elite QB developer", "weak with linemen", "slow to adjust in-game"), then ratings in groups: Knowledge (offence, defence, special teams) · Teaching (technical, mental, physical) · Game (play-calling, game preparation, game management) · Influence · **Organisation · Conditioning** (Rob 2026-11-18); **key ratings for his role bold** (Topic 2 P9b). Then the **position-group grid**: 9 cells (QB, RB, WR, TE, OL, DL, Edge, LB, DB), each showing his **effective** Technical / Mental / Physical for that group (raw slider only in the Why?), shaded strong to weak |
| **Duties and workload** | His duties and loads, load bar, effectiveness, the effective rating per duty with Why? (slider → stretch → shared average), burnout risk |
| **Development** | Potential, growth this season, **where slider growth came from** ("QB +1: coaching QBs; Edge +1: learning from the DC"), career path (ready for coordinator / HC?) · **Suggestions** (Rob 2026-11-18): the HC (or his side's coordinator) proposes ways to grow him, e.g. "move him to the defensive side to round him out", "give him Edge alongside the DL coach"; **Accept** applies it |
| **Career and relationships** | Past jobs and records, coaching tree, players he developed, people he likes / won't work with, scheme history |
| **Reports** | Sub-views as players: what your staff and others think of him (mostly for hiring) |

Scouts, medical and front-office staff use the same page with their own rating groups and no duties tab
(their assignments live in Scouting and Medical).

**Showing staff ratings** (Rob 2026-11-18, consistency pass): **your own staff show numbers** (1–20, and effective
numbers such as "OL coaching 14.1"). **Other clubs' staff, free-agent coaches and hiring candidates show words**
(Rob 2026-11-18; scouting them sharpens the words, not into numbers). Replaces Topic 4's "the number stays hidden".

**Staff chart (the Staff section):**
- **By duty** (sub-row view, the default): each duty a row with up to 3 coaches, the effective rating, **red when uncovered**, and "covered
  by the OC at 75 %" for situational duties. Drag a coach onto a duty to add him (up to 3), off to remove.
- **By coach** (sub-row view): one row per coach with his load bar (Light / Full / Stretched / Overloaded) and
  duty chips; drag chips between coaches.
- **Coverage summary for every duty** (Rob 2026-11-18): the effective rating of each duty (game plans,
  situational, practice, film, scout team, special teams, S&C and every position group), shaded, e.g. "Edge
  development 8.2: weak"; each links to hiring for that role.
- **Suggestions** (context column): the HC suggests a layout; Accept or tweak.
- **One-click fixes in the Staff screens' context column** (Rob 2026-11-18): their **To-do** tab lists the staff
  problems, each with its fix in place: an **uncovered duty** (red) → **Assign** (a dropdown of coaches who could take it, with
  their effective rating and the load it adds); an **overloaded coach** → **Fix** (applies the staff's suggested
  move, with **Undo**); an **expiring staff contract** → **Extend** at his current ask after **one confirm line with
  the figures**, or **Negotiate**; a **position group with no coach** (softer colour than red: allowed, but that
  group's development suffers) → **Assign** or **Find candidates**. **Status** lists vacancies with **Promote** (a
  dropdown of internal candidates) and **Find candidates** (Hiring filtered to that role). **Rumours** ("Denver
  asked about your OC") offer **Extend** or **Promise** to head off a poach.

### 6c. Team page (agreed 2026-11-18)
One page for **any club, including yours** (yours is the same read view with links into the Team section, where
editing happens). **Fogged** for other clubs: grades, roster and depth chart are your scouts' view.
- **Header:** name, logo, record, division place, streak, owner, GM, HC, scheme each side, cap space, team identity
  (lore). Actions: trade with them, their trade block, compare with your team.

| Tab | Contents |
|---|---|
| **Overview** | **Unit letter grades** (QB, run game, pass game, OL, pass rush, run D, coverage, special teams; fogged) · **key people** (Rob 2026-11-18): the 5 most important members, players **or coaches** (e.g. 4 players and the HC, or a stud OC) · **needs** given enough room to be useful: the top needs with position, how urgent, and why ("LT: starter 34, expiring") · next game, recent results, recent moves, rumours |
| **Roster and depth chart** | Roster and depth chart (fogged for others), position filter |
| **Cap and contracts** | Cap table year by year, dead money (figures are public, plans aren't) · **expiring contracts for players and coaches** (Rob 2026-11-18) |
| **Staff and front office** | Coaches, front office, scouts (links to 6b pages), hot-seat flags |
| **Season** | Schedule and results, team stats with league ranks, injuries |
| **History** | Season records, titles, playoff runs, records, retired numbers, ring of honour, all-time greats, past coaches and GMs, draft history |

### 6d. Tables, shortlists and compare (agreed 2026-11-18)
**The shared table:** every list of players or coaches is one component (rosters, free agents, boards, search,
trade finder). PC-first like the rest of the layout (controller layered on later, per the principles).
- **Columns:** pick, reorder, resize; **saved views** per screen (Ratings, Contracts, Scouting, Stats) plus your own.
- **Filter bar:** position, age, team, contract status, availability (free agent, trade block, expiring), range on
  any column. Sort by any column; fogged ratings show the **plain value with the confidence meter**, the range only in Why? (Rob 2026-11-18).
- ⓘ quick card on every name; key ratings for the filtered position bold.
- **"Vs my starter" column** (complaint review, Rob 2026-11-18): the default views of the free-agency market, draft
  boards and trade finder show your current starter at that position beside each player (his overall and the
  difference), so you compare where you decide.
- **Multi-select** (Rob 2026-11-18): **Ctrl-click** adds or removes rows, **Shift-click** selects everything between
  two rows; then add to a shortlist, compare, assign a scout.
- **Where it's used:** every list of players, contracts or staff: roster, injuries, practice squad, draft boards,
  prospect lists, combine results, the draft room boards, the free-agency market and offers, the UDFA scramble, trade
  finder and trade block, waivers, expiring contracts, **the cap table and stats leaders** (Rob 2026-11-18: shared
  table for now; **review later whether they need their own layouts**), other clubs' rosters, shortlists, search
  results, the hiring market and staff lists. Not tables: depth chart, staff chart, calendar, to-do, the draft
  ticker and Picks tab, standings, game day, player and coach pages.

**Shortlists:** drag to rank, tier dividers, tags; rename, merge, delete; the selector on the draft, free agency,
scouting and trade screens (as agreed). Coach shortlists work the same for hiring.
- **Notes and tags follow the player** (Rob 2026-11-18), not the list: a note written while scouting him shows
  again when he reaches free agency.

**Player alerts** (Rob 2026-11-18): **set per player** (a bell on his page, card or row): released, trade block,
free agency, injured, plus **"remind me about him in X days"**. They arrive as FYI items on the to-do list. A
setting (Segment 7) can turn chosen alerts on for **every shortlisted player** (e.g. always tell me when one is cut).

**Compare: 2 at most** (Rob 2026-11-18), side by side: aligned rating bars with the chosen position's key ratings
bold, letter grades, contract, stats, age curve; the better value in each row highlighted. "Compare with my
starter" on every player page. Coaches compare by their group grids; **team compare** uses the same layout (unit
grades, cap, key people).

### 6e. The "Why?" panel (agreed 2026-11-18)
One shared look for every explained number (ratings, overall, grades, morale, contract asks, cap figures, effective
coach ratings, owner standing, staff recommendations).
- **Click the number to open it; no hover** (Rob 2026-11-18). It opens in a **drawer on the right**, so you never
  leave the screen. In tables, clicking a cell opens it and clicking a column header sorts.
- **Key values look clickable (#30, Rob 2026-11-19):** key words and numbers on cards, headers and summaries (overall,
  development label, morale, owner standing, fans, contract asks, cap space, dead money, grades, verdicts, staff
  effective ratings) carry a **Why? link style (dotted underline)**, distinct from ordinary links to a page (names,
  teams, contracts). Table cells stay plain but still open on click; plain text isn't styled, except Handbook terms on
  first use in a report.
- **What it may show:** the rules per kind of number are in proposals/30-why-scope.md (approved 2026-11-19; 00 §15):
  named factors and signs, never the engine's arithmetic, except your own staff's effective ratings and cap rules.
- **Top to bottom:**
  1. **Definition** (Rob 2026-11-18): what this is in one or two lines (e.g. toughness: playing through pain and
     knocks, how quickly he's back from minor hits) and a **More info** link to its Front Office Handbook entry.
  2. **The number and its confidence:** the band or letter and why it's that wide.
  3. **Source:** who says so and when ("OL coach, practice report, 2 days ago"; "pro scout, week 9").
  4. **How it's built:** **up to 5 contribution lines**, then **Show all**. **Every non-skill number shows named
     factors as + / ++ or − / −−, never a size** ("playing time −−, contract −, winning +"; Rob 2026-11-18 for morale
     and standing, extended to all kinds by #30, 2026-11-19), ordered biggest first by your staff's estimate.
  5. **What changed recently** and why.
  6. **A small history graph** where it makes sense.
  7. **What you can do:** a staff suggestion with **Accept** (reuses 6a / 6b suggestions).
- Every line links to its thing: the coach, the game, the contract, the Front Office Handbook entry.

### 6f. The Front Office Handbook (agreed 2026-11-18)
The game's one reference (was "encyclopedia"; "almanac" stays the League section's history and records). Every
**More info** link and every Why? definition points into it.
- **Getting in:** the Handbook icon in the command sidebar, More info links, and the global search
  (which returns players, coaches, teams and handbook entries together). Most people will arrive by following a
  rating's Why? down the rabbit hole. Opens as its own screen in the frame: its sections form the screen row and their
  subtabs the sub-row (pills); **Back** returns you.
- **Search box on every section** searching the whole handbook; results jump straight to the entry, even in a
  subtab. Everything is cross-linked (a coverage links to the ratings that beat it, a rule to its calendar
  deadline). A **New / changed** marker when a rule changes or a system unlocks.

| Section | Subtabs and contents |
|---|---|
| **Key dates** | **Regular season · Playoffs · Offseason**: timelines in date order, current phase highlighted. Each entry: this year's date, what happens, what you need to do, and its **intro card** (saved here after you first see it) |
| **Rulebook** | Plain language, **generated from the active rule settings**, each rule with a one-line "why it matters to you". **Changes** (first): **only rule changes voted in by the league**, newest first, old rule vs new and the year · **On-field** (scoring, timing, play rules) · **Penalties** (each foul, yardage, what triggers it) · **Roster** (sizes, practice squad, injured lists, waivers) · **Cap and contracts** (cap, minimums, tags, RFA, rookie scale, plus **Terms explained**: guarantees, signing-bonus proration, void years, dead money, offsets) · **Draft** · **Discipline** |
| **Concepts** | Football only, with **simple diagrams in version 1** (e.g. a Cover 3 drawing; animated plays later): **Offence** (personnel, formations, schemes, routes, run concepts) · **Defence** (fronts, coverages, pressures) · **Special teams** · **Roles and archetypes** |
| **Ratings** | **Player ratings** (grouped as Topic 2) · **Staff ratings** (coaching, group sliders, scouting, medical, business): definition, what it affects, which positions or roles use it. The source of the Why? definitions |
| **Contract helper** (Rob 2026-11-21, #45) | **Common contract methods and cap moves**, each with what it is, when to use it, what it costs later and a small worked example with a before / after cap table: front-loading and back-loading, signing bonus and proration, void years, restructures, extensions vs reworks, June-1 cuts, guarantees (full, injury, vesting), roster and workout bonuses, incentives (likely / not likely, the true-up), escalators, team and player options and option bonuses, offsets, tags and tenders, the 5th-year option, rollover, the cash floor. Every part in the negotiation builder, the quick-offer shapes and the Contract tab actions carries an **ⓘ that links to its entry** |
| **Systems** | No subtabs, a list down the side of the main area (about 10–15: development, morale, fog of war, chemistry, coach workload, owner standing…). Shows **the factors and which way each pushes, not formulas** (keeps some mystery; numbers stay free to tune) |

### 6g. Shared patterns (consistency pass, Rob 2026-11-18)
Rules every screen follows, so the same job always looks and works the same.
- **Live event frame:** every live event (free-agency window, opening day and daily rounds, trade deadline day, the
  UDFA scramble, the draft, the combine week, the coaching carousel) uses the live event layout (see **The layout**): the
  live event bar with the clock, **Sim to the next thing that needs me** · **Sim to end** · **Delegate**; **Continue**
  advances one step; **Stop** while simming. Each event only sets its **step size** (half a day
  in the window, an hour on opening day and deadline day, a day in daily rounds, the carousel and the combine, one
  pick in the draft, one round in the UDFA scramble). "Sim to the next thing that needs me" means hourly steps never
  mean clicking through empty hours.
- **One Delegate button** everywhere (replaces "let the GM work the phones", "let the scouts run the scramble",
  "let the GM negotiate within limits", delegating draft picks): it opens the same panel: **who owns the job**, the
  **mode** (Do it / Propose, I approve / Me), the **policies** (limits, priorities), and **for how long** (until
  further notice, X days, a range of picks).
- **Suggestions are the only staff-advice component** (Rob 2026-11-18): who suggests it, the reason, **Accept**.
  The to-do list's "Accept the recommendation" is a suggestion, and **"Ask staff" becomes a suggestion** (wherever
  this doc says Ask staff, read Suggestions; Topic 8 X4's 2–3 dissenting views are dropped).
- **Back** (Rob 2026-11-18): always returns to the previous screen **with its tab, filters and scroll position kept**;
  if a drawer is open, Back closes the drawer first.
- **Shortlists live in Scouting** (Rob 2026-11-18): a third screen beside College and Pro, holding every player
  shortlist and the **alerts list** (every bell and "remind me" date). Free agency, trades and the draft keep the
  shortlist selector. Coach shortlists stay with hiring (Staff → Hiring).
- **The frame, context column, pages and drawers:** see **The layout** at the top of this doc.
- **One confidence mark: a 4-block meter** (Rob 2026-11-18). Four small rectangles **stacked vertically** beside every
  fogged value (ratings, grades, staff ratings once scouted, asks, interest), filling from the bottom as your staff
  get surer: **?** (no idea, no number shown) → 1 block → 2 → 3 → 4 (as sure as you can be). Plain facts that aren't
  fogged (height, contract figures, stats) carry no meter. The value itself stays plain text in one colour, so
  tables read cleanly; the exact range is in the Why? drawer. Blocks use one accent colour (never red / yellow /
  green, which read as quality). Replaces dots, bands and confidence words across the docs. **Clicking the meter**
  (Rob 2026-11-18) opens the Why? drawer at its **confidence** part: the range behind the number, who reported it and
  when, how many looks your staff have had, and **what would raise it** ("one more practice report", "assign a pro
  scout", "a visit"), with the action one click away. **Numbers vs words** (Rob 2026-11-18): **numbers (with the meter) for
  skill and quality scales; words for states, personality and categories**, where a number would add false
  precision. Stay words: **scheme proficiency** (Unfamiliar → Expert, as Topic 4 A2; **your own staff show the number**, Rob 2026-11-18), **negotiation preferences** ("what matters to
  him"), personality traits, morale, injury status (Questionable / Doubtful / Out, weeks), prospect verdict,
  archetype and best role, locker-room role, agent style, owner personality, team identity, relationships, **interest
  in you** (Low / Some / Strong / Very strong), visit results, fan mood and media pressure.
- **Delegation never does anything stupid** (complaint review, Rob 2026-11-18; extends 5g's "trustworthy"
  auto-scouting to every delegated job): staff ratings decide how **well** a delegated job is done (judgement,
  accuracy, value), never whether it's **sensible**. A weak GM overpays or misjudges; he never cuts your starting
  QB, leaves a starter's slot empty or breaks a policy you set.
- **The to-do list doesn't flood** (complaint review, Rob 2026-11-18): FYI and story items of the same kind **roll up
  into one line** ("3 shortlisted players cut today", "5 new scouting reports"), expanding on click. **Suggestions
  live on their pages and in the context column**, not as to-do items, unless they come with a deadline.
- **Meetings and dialogue only when something changed** (complaint review, Rob 2026-11-18): weekly meetings, press
  conferences and agent lines appear when there's news (a losing streak, a contract issue, a big win), not on a
  fixed schedule, and never as a forced weekly click (Topic 5 L6). **Exception: camp opening and end-of-season interviews
  happen every year** (Rob 2026-11-18).

## Segment 7: settings (agreed 2026-11-18)
Parts: **7a** the settings menu · **7b** new league setup · **7c** saves.

### 7a. The settings menu (agreed 2026-11-18)
A screen in the frame: **League · Game · App** form the screen row and each one's categories the sub-row (pills);
each option has a one-line description and a **More info** link into
the Front Office Handbook; a search box and **Reset to default** per section. The three:

**1. League** (this save)
- **Rules:** preset (Classic pro / Modern pro / Custom) and every rule group (Topic 1). **Lock at setup.**
- **Business layer: Off / Delegate / Full** (Rob 2026-11-18), **switchable any time**. Off = fixed budget, no
  business sim; **the Business section still shows, with the parts that are off greyed out** (owner and facilities
  stay usable; Rob 2026-11-18); **Delegate** = the business staff (president of business operations / CFO) run it
  through the normal delegation system, you set priorities; Full = everything is yours.
- **Difficulty:** on-field (opponent AI level) and management (Easy to Brutal, or Custom: AI GM skill, fog strength,
  owner patience, negotiation toughness).
- **Realism sliders:** injury rate, penalty rate, fatigue, rust, official error rate (only lowerable); weather on/off
  is a nice-to-have. _No luck setting (#31 Consistency, approved 2026-11-19): outcomes come from ratings plus seeded draws; consistency gives off days._
- **Gameplay sliders** (per skill, you and CPU; Topic 1): **apply only to snaps played at the Play level**; coach,
  call-and-result and simmed snaps ignore them, and grades, development and value use the unadjusted result
  (Rob 2026-11-18).
- **Events** (was "storyteller", Rob 2026-11-18): **event frequency** (off → rare → normal → frequent), **event
  style** (steady / calm / chaotic), **event pacing**, and the switch to turn off arrests.
- **Everything on the League tab locks at setup** (Rob 2026-11-18, replacing the earlier staged rule lock): rules,
  difficulty, realism sliders and events are read-only once the save starts. Rules then change through
  **competition committee votes** or Commissioner mode. The one exception is the **business layer**, which stays
  switchable because it's a delegation choice.
- **Commissioner override** (Rob 2026-11-18: this is the only override; it is no different from starting the save
  in Commissioner mode): turning on **Commissioner mode** (Topic 8.15: the optional sandbox to edit players,
  teams and rules, control several teams, force moves) unlocks the League tab. A prompt warns first that **the save
  gets a permanent Commissioner badge**.

**2. Game** (this save, any time)
- **Delegation defaults:** a link to **Staff → Who handles what**, where they live (also reached from any
  to-do item's **Delegate**).
- **Game day:** usual involvement level (Play / Coach / Call and result / Sim), the HC's game-management defaults.
- **Simming:** what stops **Continue** (urgent only, all decisions, or chosen types); Fast-forward speed.
- **Alerts:** show / pause / mute each type, restore muted; the shortlist rule (chosen alerts on for every
  shortlisted player).
- **Draft and free agency:** untimed draft for you; free-agency step length.
- **Save points** (7c).

**3. App** (all saves)
- Display (density mode, text size, UI scale, resolution, 3D graphics) · audio · controls (key bindings) ·
  accessibility (shapes alongside colours, subtitles) · language (later).
- **Units: yards and pounds** (Rob 2026-11-18); metric maybe much later.

### 7b. New league setup (agreed 2026-11-18)
A short step-by-step setup; every step has defaults and a **Start with defaults** button.

| Step | What you set |
|---|---|
| **1. You** | Your name as President of Football Operations. _Background traits / badges: nice to have later_ |
| **2. League** | **League presets** (Rob 2026-11-18: Classic, Modern, plus your saved custom leagues) or Custom: size, alignment, **number of regular-season games**, playoffs, **number of preseason games** (Rob 2026-11-18). **Classic:** 16 games + bye, 4 preseason · **Modern:** 17 games + bye, 3 preseason (current real format) · both presets **to be tuned later** (Topic 1 #1–7); the team list (hand-made teams), **rename any team**. _Whether the set history appears here: open (00 C9)_ |
| **3. Rules** | Preset (Classic pro / Modern pro / Custom); a note that **rules lock when the save starts** (7a) |
| **4. Your team** | A grid of every club with a team card: market size, owner personality and expectations, cap space, roster grade, key people, a tag ("Rebuild", "Contender", "Cap hell"); **Random team**. _Build your own team: 00 design backlog #23 (Rob 2026-11-18)_ |
| **5. Your experience** | Difficulty (on-field, management), realism sliders, Events, business layer (all but the business layer lock when the save starts) · **Start point** (Rob 2026-11-18): **After the championship game** (a full offseason to rebuild: combine, tags, re-signings, free agency, draft) or **Start of preseason** (roll with the roster as it is and make tweaks) |
| **6. Delegation** | Starting preset: **Hands-on / Balanced / President** (staff handle most, you approve big calls); fine-tune later in Who handles what |
| **7. Summary** | Everything on one page with Edit links. On **Continue**, if anything was customised, a prompt to **save it as a preset** for future leagues |

- **Start point:** a choice in step 5 (above). Considered and not used: the new league year in mid-March (skips
  tags, combine, re-signings). Black Monday for non-playoff teams only is a possible later option (adds the coaching
  cycle and a "you've just been hired" story).

### 7c. Saves (Rob 2026-11-18)
- **No week rewind.** The game **autosaves after every major event** by default (the end of each game, the end of
  each offseason phase such as free agency or the draft, and on quit), so **you live with your results**: you can't
  load back to before something went wrong.
- **Save points are a setting** (Game tab) a player can change, e.g. to save more often or allow manual saves; by
  default you're locked in.
- One save per franchise; versioned files that migrate forward; "saves never break" enforced by tests (Topic 8 X6).

## Controller layer appendix (for later)
PC first; controller support is layered on later (principles). Notes collected from the segments:
- Every button keeps the same job on every screen; button prompts always visible; no virtual mouse; an obvious
  focus highlight.
- To-do list: a **next item** button jumps to the next open item.
- Command sidebar: one button opens and closes it (the triangle's job).
- Continue: holding it expands the next-stop box's detail.
- The 9-panel overlay: a direction + confirm (or release on a direction) picks a panel (Segment 1).
- Screen row and pills: shoulder buttons cycle the screen row, triggers cycle the pills.
- Negotiation: shoulder buttons move between the offer builder, cap table and the agent block; Submit keeps one button.
- Quick card: focus the name and press the info button.
- Tables: shoulder buttons jump between columns; one button opens the filters.
- Why? and other explanations open by a button, never by hovering.
- Text readable on a TV: revisit when controller support is built.

## Notes for later segments
- **1080p mock-up before building** (complaint review, Rob 2026-11-18): check a live screen with the command sidebar, the
  70 / 30 grid, the context column and the Why? drawer all open at 1920 × 1080, so density holds where most players
  are (FM27 limited density modes to 1440p+ and drew complaints).
- **Trade deadline day needs its own system** (Rob, 2026-11-17): a dedicated deadline-day flow (live offers and
  calls, a countdown, other teams' moves as they happen, buyers / sellers). Scope in Segment 5 (deep tasks).
- **Encyclopedia** (Rob, 2026-11-17): _done: the Front Office Handbook, 6f._
- **UDFA scramble** gets its own screen / mini-game like trade deadline day. Scope both in Segment 5.
- **Rulebook and concepts** (Rob, 2026-11-17): _done: sections of the Front Office Handbook, 6f._
