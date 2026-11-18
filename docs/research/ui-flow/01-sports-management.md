# UI flow research 01: sports management and franchise games

_Research note, 2026-11-17. Slice: sports management and franchise games. Read-only research for Topic 8 (interface
and tools) and Topic 7 (playing vs managing). Builds on [todo-delegation-advisors.md](../todo-delegation-advisors.md),
which already covers inboxes, delegation screens and advisors in FM, OOTP, FOF, Madden, CFB and 2K. Those findings are
not repeated here; this note covers **flow and navigation**._

**How reliable this is.** Football Manager 26 and 27 are well documented (SI's own feature posts, patch notes,
reviews, a director's statement). Madden 27, College Football 26/27 and NBA 2K are covered by EA / 2K posts and
reviews but rarely at the level of "which button goes where". OOTP, Front Office Football / Draft Day Sports,
Eastside / Franchise Hockey Manager, Motorsport Manager and Pro Cycling Manager have little UI-specific writing
online; their sections lean on **(GK)** lines (general knowledge, not checked this session). Press counts are only
given where a source states them or the flow is simple enough to count; otherwise they are estimates marked (GK).

**Timeline note.** FM27 came out on **10 November 2026**, a week before this note [F1][F3]. Patch 27.1.0 was
announced on 16 November and was due "later this week" [F3]. FM27 reception below is therefore **launch-week
reviews and early forum reaction only**. Treat it as provisional.

---

## 1. Football Manager: FM24 → FM26 → FM27 (the main case study)

### 1.1 What FM24 was (the baseline players compare against) (GK)
- **Shell.** Left-hand vertical sidebar with every area (Home, Inbox, Squad, Dynamics, Tactics, Data Hub, Training,
  Medical, Scouting, Transfers, Club Vision, Finances, Staff…). Top bar: back / forward arrows, search, date,
  **Continue** button top right. Continue turns into a blocking state ("Respond to …") when an item needs you.
  The sidebar never moves, so every area is **one click from anywhere**.
- **Density.** Tables with user-chosen columns ("views"), saveable, sortable, filterable. A new player can be
  compared by sorting a column. Right-click context menus on any player name (offer contract, shortlist, scout,
  compare). Keyboard shortcuts (spacebar = continue / next message).
- **Why it matters for us.** FM24 is the "dense fixed navigation" that our 8.5 decision describes. Every complaint
  about FM26 below is measured against it ("interface is better than 26 but worse than 24" [F5]).

### 1.2 FM26 (released November 2025): the redesign
**What SI said it was doing** [F7]:
- Three stated principles: **efficiency** (fewer clicks), **familiarity**, **predictability**.
- Built from **tiles** (summary boxes) that open **cards** (detail pop-ups). One UI shared across PC, console and
  tablet, adjusted per platform.
- **Portal** = old Home + Inbox in one hub: news, fixtures, results, a **two-week calendar**, four message filters
  (All / New / Action / Unread), an action panel and an advice drop-down. Rationale: SI's telemetry said Home was
  under-used and players lived in the inbox.
- **Navigation moved from the left sidebar to a top bar** of six sections, each with a drop-down.
- **Search** widened to screens, tiles, messages, news and guides, not just people and clubs.
- **FMPedia**: an in-game glossary reached by an icon or search (financial fair play, board confidence, etc.).
- **Bookmarks**: six default shortcuts, chosen from a list of 24.
- **Accessibility**: bigger text, better contrast (SI called this the most important change).

**Console edition (FM26 Console, PS5 / Xbox)** [F8][F9]:
- Controller **triggers jump between the six top-bar sections**; each has a drop-down.
- Portal shows **fewer tiles per screen** than PC.
- Match screen: **floating controller shortcuts** let you make touchline changes and **accept backroom advice with
  one press**; a 2D pitch view on the overview.
- Bookmarks, FMPedia, search and tutorials all present. Pressing the left stick gives a free cursor (per review
  summary [F9]).
- FM26 Touch (Switch / tablet) was described as "significantly different" (a separate, slimmer game) [F8].

**What players and critics hated** [F4][F6][F10][F11][prior note 5]:
- **More clicks, not fewer.** "You have to click a lot more to get the info you need"; "everything is separated into
  smaller widgets, when everything could have been on one screen" [F4]. Tiles did double duty as information and
  navigation, so you clicked through a tile to get somewhere [F2].
- **Information stripped out.** League tables and top scorers behind a panel → tab → dashboard. Penalty-taker
  selection shows no attributes, so you open each player's window, where you used to sort a column in 10 seconds.
  Recruitment filters and comparisons "clunkier or missing"; **staff comparison gone**; pass maps / heat maps gone;
  lineup saving, cup draws, "where are they now" gone [F6].
- **Controller-shaped PC layout.** "Menus are larger, information density is lower, and controller-friendly blocks
  replace mouse-friendly lists" (review summary) [F9]. One review said the redesign helps controller and Steam Deck
  players "though the traditional setup suffers" [F9].
- **Lost signals and extra steps** (from prior note): must-reply items no longer red; "Go to press conference" leads
  to a second "Start" button; spacebar flow removed.
- **Training**: drag-and-drop replaced by click-deep pick lists per slot [F6].
- **Live match**: attributes not viewable mid-match, so substitutions became guesswork; touchline shouts and team
  talks thinned or removed [F6].
- **Buttons that don't look like buttons**; overlapping elements; screen transitions that slowed every move [F6][F12].
- Steam reviews fell to "Mostly Negative" at launch [F4].

**What some players liked** [F4][F6]:
- The **tactics screen**: two tabs (in possession / out of possession), quick to set up; **roles with plain-English
  descriptions, key behaviours and a small 2D animation**. This "explain the thing where you choose it" was praised
  across the board.
- Newer players found it easier to get into; some veterans said it "takes some time to get used to but looks much
  better" [F4].

**What SI walked back during FM26's life** [F12][F13][prior note 14]:
- A **legacy preference to advance messages with the spacebar** (restored within weeks).
- A preference to **turn off or slow screen transitions**.
- **Touchline shouts returned** (Update 4 changelist).
- Later patch (26.1.2): "navigation enhancements", redesigned screens, restored functionality; SI said it was
  re-evaluating removed features such as pass maps.
- **Director's admission (11 May 2026):** Miles Jacobson said the UI redesign aimed for a smoother, unified
  experience but "was ultimately detrimental to some of your experiences", and that FM26 "failed to meet the
  expectations of many". He named **UI navigation** as a focus for future releases [F13].

### 1.3 FM27 (released 10 November 2026): the correction
SI framed FM27 as an evolution of the FM26 design language that **brings back familiar behaviours**, aimed at
"significantly fewer clicks", after internal reviews and user testing [F1][F2]. **Not walked back: the top bar
stays** (no return to the left sidebar) and the tile/card system stays. What changed [F1][F2]:

| Area | FM26 | FM27 |
|---|---|---|
| Role of tiles | Information **and** navigation | **Mostly information**; "almost all the navigation you need is in the primary and secondary menus" |
| Primary menu | Six sections | Renamed: **Portal, Squad, Tactics, Recruitment, Training, Club**; each opens straight to its core content (Squad → your squad) with a drop-down (Squad: overview, first team, youth, dynamics, loans) |
| Secondary nav | Weak signposting; back out to the overview to switch | Better signposting; **toggle re-introduced** to flip between screens in one area |
| Actions | Spread across screens | A **control panel** at the top of core areas gathers key actions (team meeting, adjust transfer budget) |
| Cards | Pop-ups everywhere | Many become **full-screen**; fewer windows to close |
| Messages | Open → open again for detail → go elsewhere to act | **Content inside the message** (scout report in the message), offers for one player **grouped**, **act in place**, colour-coded |
| Landing spots | Fixed | **Choose which sub-screen each section opens on** |
| Shortcuts | Removed / fixed | **Keyboard remapping returns** (SI presents it as restoring old functionality) |
| Bookmarks | Icons you had to memorise | **Text labels**, rearrangeable |
| Tiles | Fixed | **Tile swapping**: replace a tile with another of the same size, including on match day ("start of a longer-term project") |
| Density | One scale | Preferences: **Default / Detailed / Condensed** scaling (only at 1440p and up); tables show more rows and use full width; ultrawide support |
| Branding | — | Club colours in the top bar |

Patch 27.1.0 (announced 16 Nov 2026) [F3]: attribute-border transparency slider; information-display settings from
1080p up; **optional extra tiles at 4K** (injuries, transfer history, shortlists, youth); tactics screen sorted by
position by default; yellow cards in the match events tile; live table highlights your team; AI formation changes
shown between highlights; match UI tiles spaced evenly; a "maximise tactical understanding" quick action per player.

**FM27 reception (launch week, provisional)** [F5][F14][F15][F16]:
- **Praise.** Cleaner navigation with the main sections "within easier reach"; priority information highlighted so
  you handle developments **without jumping between screens**; training redesign more accessible and **schedules
  can be copied** (less repeated setup); customisable screens, bookmarks and shortcuts; "mostly tamed". Critic
  scores roughly 7.5–8.5.
- **Complaints.** Still "a little thick" and too much navigation in places; **staff attributes shown as words, not
  numbers**; top bar instead of a sidebar; end-of-season review, social feed and average-positions view still
  missing; no light skin; sluggish scaling on a MacBook. A Steam reviewer argued scores are inflated by comparison
  with FM26; a Metacritic user: "better than 26 but worse than 24". An SI forum thread titled roughly "insisting on
  the current interface in FM27 is killing our love for the game" shows a vocal group still wants the old layout
  (page not readable this session) [F17].
- **Console:** FM27 is on PS5 / Xbox Series; **dropped from Switch and Xbox One** [F1]. No review found that
  covers the FM27 controller UI specifically.
- One commentator's key line, paraphrased: the problem was never that you could not *find* things, it was that the
  route to each task had too many steps, **repeated over hundreds of hours** [F2].

### 1.4 FM by segment (FM27 unless stated)
1. **Shell.** Top bar of six sections + drop-downs; Portal home (news, fixtures, two-week calendar, filtered message
   list with actions); Continue top right; search; bookmarks; FMPedia. Press counts: any section = 1 click / 1
   trigger; a sub-screen = 2 (section + drop-down) or 1 if set as landing spot.
2. **Week.** No fixed weekly structure (GK): Continue advances day by day and stops for blocking items, match days,
   meetings. Staff meeting cadence is configurable (prior note).
3. **Game day.** Pre-match: team selection (accept all / some / none of staff suggestions), opposition report,
   team talk. In-match: highlight levels, swappable tiles (FM27), touchline shouts, quick advice acceptance (console
   one-press). Post-match: ratings, analysis (pass maps were the casualty).
4. **Offseason.** No phase walkthrough; the calendar and messages carry it (transfer windows, pre-season friendlies,
   board meetings). FM26 lost the end-of-season review; still missing in FM27 [F14].
5. **Deep tasks.** Contract talks with agent (offer screen, agent responses, promises); transfers via offer screen;
   scouting via recruitment focuses and reports; staff hiring via search with (FM26) no comparison. FM27's grouped
   offers and in-message scout reports cut steps.
6. **Shared cards.** Player profile with tabs; FM27 moves many cards to full screen. Staff attributes as text words
   is a live complaint.
7. **Settings.** Staff responsibilities (prior note); preferences for transitions, legacy spacebar, scaling,
   landing spots, shortcuts, tile swaps.

---

## 2. Out of the Park Baseball (OOTP 26 / 27) and Franchise Hockey Manager (same engine)

1. **Shell** (GK unless cited). A **top menu bar** of drop-downs (Game, League, Team, Manager, etc.) plus an **icon
   bar** of shortcuts (27.1.52 added a button to hide the icon bar [O1]); back / forward arrows; a **Play / sim
   button with a drop-down** (one day, one week, one month, to a date, to the next phase or event) — the FHM manual's
   page keys confirm "auto play until", "auto play to event" and "continue draft" screens [O2]. **Manager's Office /
   Manager Home** is the home page: a grid of panels you can resize (1×1 up to 2×5) through a "screen setup" menu at
   top right [O1]. Widgets have to be unlocked in Options [O1]. Practically every player name is a link; right-click
   on a name opens an action menu (trade, release, scout…) (GK).
2. **Week.** No weekly loop; baseball is daily. The day's lineup/rotation is set once and delegated (prior note).
3. **Game day.** Three levels (GK): play every pitch (text/3D), quick-sim, or auto. "Manager" role games put lineup
   setting on you each day.
4. **Offseason.** Phases advance via the sim button's "to next event" (GK): awards, arbitration, free agency, draft
   (MLB draft runs as a timed event with a draft log), Rule 5. OOTP 27's store page claims "improved calendars"
   [O3].
5. **Deep tasks** (GK). Trade screen shows the AI's interest as a meter and the AI can "propose" a counter; draft
   pool table with your scouts' grades; contract offer with years/amount/options; **scouting accuracy** (OSA vs your
   scout) changes the ratings you see — a fog model like ours.
6. **Shared cards.** Player profile page with many tabs (ratings, stats, history, contract, injuries, scouting report);
   OOTP 27 promises improved player pages [O3].
7. **Settings.** Per-duty delegation to assistant GM (prior note); huge league-setup options.
- **Density verdict.** OOTP is the densest UI in the genre. A Steam summary says the UI is "clunky and unintuitive"
  [O4]; diehards accept it because **every table is sortable and every name is a link** (GK). FHM12 users call the
  same UI a "throwback to the 1990s" and single out trades, scouting and roster management as inefficient [O5].
  Bugs at 1080p (widgets misaligned on the Manager's Office) [O1] show the cost of hand-placed dense layouts.
- **Copy:** sim drop-down with "to next event"; customisable home grid; everything cross-linked. **Avoid:** menus as
  the only map (dozens of screens with no hub to tell you what matters now).

---

## 3. Front Office Football 8 and Draft Day Sports: Pro Football 2026/27

- **Shell.** Menu-driven PC windows; reviewers call the interface outdated and cluttered, with front-office work in
  three menus: simulation, depth chart and game plan [D1]. DDS: Pro Football 2026 (Oct 2025) and Pro Football 27
  (adds draft-class import from the college game) exist; no review of their UI found [D2]. 2016's DDS football was
  "simple, clean and functional" [D2].
- **Week** (GK). Set depth chart → game plan (team-wide philosophy, or let coordinators handle it, or call every play
  [D1]) → sim. Older FOF had a "weekly tasks" window with a few buttons for what you can do this week [D1].
- **Game day.** Text play-by-play with play art; you can call every play and see each receiver's targets and catches
  before calling [D3]. **Hated:** no depth-chart changes during a game [D3].
- **Offseason** [D3] (GK for ordering). Staged, each stage a screen you advance through: coaching carousel → re-sign
  → **free agency in multiple rounds, each with stages** (adjust offers between stages; holdouts; loyalty and
  popularity traits) → combine numbers → draft (scout potential, "volatility", medical history, contract wishes) →
  late-summer cuts pick-ups. Reviewers praise the **info-to-decision balance** [D3].
- **Copy:** staged free agency with rounds you can see; volatility as a visible uncertainty number; three levels of
  play-calling. **Avoid:** locking depth-chart changes in-game.

---

## 4. Madden NFL franchise (26 → 27)

1. **Shell.** Madden 26 hub: **tabs across the top** (cycled with bumpers): Game Day, Weekly Hub, Manage Roster,
   Coach Central, League, Settings [M1]. Madden 27 adds a **Roster Management centre** (roster, depth chart, free
   agency, scouting, trades in one place), a **News Center reachable from any franchise screen with one button**,
   and a **persistent news ticker** on every screen [M2]. Reviewers: UI "cleaner and easier to navigate than in
   years prior" (26) [M3]; 27 "a bit snappier" but "dull and corporate" [M4].
2. **Week.** Madden 26: **Action Cards** in the Weekly Hub surface decisions (injuries, contracts, weekly strategy);
   if there are none, the hub shows none [M1]; playsheets and a weekly recap [M3]. Madden 27: **Emergent Actions**
   replace the fixed weekly flow; the weekly task list is rebuilt as **about a dozen prioritised cards**; and
   **simulating the week is presented as "delegate to GM", with your GM's face** [M2][M5]. Delegation shows the
   staff's plan before you confirm (prior note).
3. **Game day** (GK + [M2]). Pre-game: game plan / matchup, then Play, Coach Mode (call plays only), Supersim, or Sim.
   Dynamic weather can change mid-game so you may re-plan [M2]. Post-game: recap, stats, injuries, XP.
4. **Offseason** [M2][M5]. Stages advanced one by one (GK): re-sign / tags → **Free Agent Frenzy** (a live 12-hour
   window advanced hour by hour; about an hour of in-game time) → draft with a **live ticker of league picks** and
   CPU trades → a **second frenzy for undrafted rookies** → camp. **Hated:** draft night shows only the current
   round; "you cannot look back at who you took last round" [M5].
5. **Deep tasks.** Contract talks show ratings, persona and stats **on the same screen** so you don't back out [M2];
   negotiations are slower, accepted as the price of depth [M5]. Trades via a trade block / finder (GK).
6. **Shared cards.** Roster spreadsheet and player card show Persona DNA [M2].
7. **Settings.** Delegation of emergent actions; unhandled actions on advance resolved by delegation settings
   (prior note).
- **Controller lesson.** Madden keeps **one decision per card** and a **short prioritised list**, which is easy with a
  pad; deep tables are the weak point (GK).

---

## 5. College Football 25 / 26 / 27 Dynasty

1. **Shell** (GK). Dynasty hub with tab rows; a weekly "to do" area; **Advance** button.
2. **Week** (GK + [C1][C2]). Each week: **recruiting** (spend a weekly hour budget on board prospects: scouting,
   DMs, calls, visits, offers; NIL in 27) → set depth/strategy → play or sim → advance. In 27 the funnel stages are
   Open → Top 5 → Top 3 → Verbal → Hard commit, with weekly NIL influence bonuses [C3].
   - **Hated:** spending "over an hour every single season just to assign hours to individual players"; the loop is
     "too methodical and mechanical"; requests to "remove friction during the year with weekly recruiting" [C1].
     Auto-recruit overwrites manual work (prior note).
   - **CFB26 fixes that were liked** [C2]: **team needs pinned at the top of the prospect list** (no screen switch);
     the board shows **your rank on each recruit's list, up/down movement and stage without opening each recruit**;
     more search filters (max stars, pipeline, stage); weekly summary shows who is visiting this week (title update)
     [C4].
3. **Game day.** Play, or sim; wear and tear and auto-sub strategies ("Keep fresh", "Grind it out") [C2].
4. **Offseason** (GK). Explicit stage screens: players leaving → transfer portal (≈2,000 players a year [C2]) →
   position changes → signing day → training results. CFB26 shows the **coaching carousel on screen as it
   happens** instead of a separate tab, and a staff-moves screen says **where a coach went and why** [C2].
5. **Deep tasks.** Recruiting board (above); NIL offers visible per prospect, Top Classes shows NIL spent [C3].
6. **Shared cards.** Player card with season and career health bars [C2]; trophy room and record books back to 1869
   [C2].
7. **Settings.** Coach XP speed as three named presets (Career 1.0× / Simulation 1.25× / Casual 1.5×) replacing
   sliders; online-dynasty commissioner sets it [C5]. Holding a face button on the roster screen auto-progresses
   players [C2].
- **Controller lesson.** The weekly allocation of a resource across 30+ rows is the single most-hated controller
  chore in the genre. Pinning context to the list and showing deltas inline are the fixes that worked.

---

## 6. NBA 2K MyNBA / MyGM (2K26–27)
- Sources this session cover features, not layout [N1]. MyNBA (GK): hub tabs (Play / Team / League / Settings),
  calendar with sim-to-date, trade finder, league office. MyGM is the story-led version.
- 2K26 added 30 team-specific offseason storylines (98 conversations) starting after the lottery and Finals [N1].
- **Sim type changes AI behaviour**: the "Smarter" sim weighs 5,000+ trade assets per deal; the "Faster" sim
  doesn't consider all possibilities [N1]. Worth noting: a speed setting that silently changes AI quality.
- Prior note: owner messages nag about things already done.
- **Copy:** scenarios as a start mode (matches our 8.18). **Avoid:** sim-speed options that quietly degrade AI.

---

## 7. Eastside Hockey Manager and Franchise Hockey Manager
- **EHM** (FM-derived, by SI's heritage) (GK): left sidebar + Continue, FM-style tables. PC Gamer called it a
  browser-like interface where you can only look at **one thing at a time**, in a **tiny, resolution-locked window**,
  which makes it "unpleasantly click-heavy" [E1]. Users find it hard at first, intuitive once learned [E1].
- **FHM 12** (OOTP engine): "outdated, unintuitive and inefficient", worst in trades, scouting and roster work [O5].
- **Lesson:** "one thing at a time" + fixed small window = clicks; side panels / split views fix it (GK).

---

## 8. Motorsport Manager (and F1 Manager for controller comparison)
- **Shell** (GK). Mobile-origin design (Playsport): big, clean tabs for HQ, Car, Team, Drivers, Rivals; a calendar
  strip and a single Continue. Reviewers: menus "clean and fluid", "easy to use", hides depth behind an
  easy interface [R1].
- **Week / between races** [R2]: design parts (reliability vs performance, rule-break risk), staff allocation,
  sponsors with revenue targets, hiring, driver demands, voting on rule changes. Parts take weeks — no quick fixes.
- **Race weekend** [R2]: practice (short runs) → set-up with a **guidance bar** showing the effect on straight speed
  / corners, plus **driver feedback rated poor / average / good** telling you how far to trust the set-up →
  qualifying (out-lap pace, tyre and brake temps) → race setup (compound, fuel) → race (driving style and engine mode
  per car, pit calls). Practice sessions are too short to verify set-up (disliked) [R2].
- **F1 Manager 2023** (related game, console): UI "works well on console and TV", race UI can be cluttered;
  **a back button cycles through drivers** during a race weekend [R1].
- **Copy:** feedback-as-confidence (driver says how sure he is), guidance bars that preview effects; a single button
  that cycles the units you control.

---

## 9. Pro Cycling Manager (25 / 26)
- **Shell** (GK). Calendar-centred PC UI with mailbox and **multi-panel office screen** [P1]; PCM 2024's interface
  scored 70% [P1]. PCM 25 had "more fluid menus" [P1].
- **Season planner (PCM26, June 2026)** [P2]: complete redesign. Races grouped by importance; roster split into
  leaders and domestiques; **fitness peaks mapped under each race**. Old system: assign riders to races through
  objectives. New: manage every peak per rider per race. Reviewer: objectives page cluttered, ranking pages of little
  use, peak management "fiddly" — "a mess and a real problem". It also delayed the launch (critical planner bug).
  Some reviewers call the new planning the most approachable entry point the series has had [P1] — opinion split.
- **Race day** (GK): 3D race with per-rider orders (attack, follow, lead-out); detailed vs quick sim (PCM26 added a
  more realistic detailed sim) [P2]. Setting up lead-outs got easier [P2].
- **Lesson for our offseason planner:** a grid of *every unit × every event* is powerful on paper and fiddly in
  practice. Give a default plan and edit exceptions.

---

## 10. Dense PC interface vs controller: what the genre shows
| Approach | Example | Result |
|---|---|---|
| One UI, controller-shaped, also on PC | FM26 | PC players lost density and gained clicks; heavy backlash; partly reversed in FM27 [F4][F9][F13] |
| One UI, PC-shaped, with density modes and customisation | FM27 | Better received; density modes only at 1440p+ [F1] |
| Separate slim game for touch / console | FM Touch, FM Console | Works as a separate product; fewer tiles per screen on console [F8] |
| Console-first card hub, short prioritised list | Madden 26/27, CFB | Fine on pad; fails on list-allocation chores (recruiting hours) [C1][M5] |
| PC-only dense tables | OOTP, FOF, FHM, PCM | Loved by experts, called clunky / 1990s by others [O4][O5][D1] |
| Mobile-origin big tabs | Motorsport Manager | Praised as clean; depth hidden but present [R1] |

**Controller mechanics that worked:** triggers / bumpers jump between top-level sections (FM26 Console, Madden);
one-press "accept advice" floating shortcuts on match day (FM26 Console); a button that cycles units (F1 Manager);
a held button for a bulk action (CFB auto-progress); free cursor on the stick as a fallback (FM26 Console).

**What PC players need that controller layouts dropped:** sortable columns as the main comparison tool; attributes
visible inside choosers (penalty takers, substitutions); keyboard shortcuts and remapping; content inside messages;
using the full screen at high resolutions.

---

## Patterns to adopt per segment

**1. Shell**
- **Navigation is for going places; screens are for information** (FM27's core fix [F1][F2]). Don't make summary
  tiles the route to screens.
- A fixed top-level menu (6–8 sections), each opening **straight to its core content**, with a drop-down for the
  rest. One press / trigger to any section; ≤2 to any sub-screen.
- **User-set landing spots** per section, **labelled bookmarks**, **remappable shortcuts** (FM27).
- Sim button with a drop-down: day / week / to next event / to next decision (OOTP + our 8.11).
- Home = to-do list + calendar strip + news; the to-do list carries its content and acts in place (FM27 messages,
  Madden Action Cards).
- Search that finds screens and help, not only people (FM26 search + FMPedia).
- Density modes that also work at 1080p (FM27 limits them to 1440p+; complaint risk).
- A persistent ticker for league news (Madden 27) — cheap, ambient, not a mailbox.

**2. Regular-season week**
- **Short prioritised cards that arise from events** (Madden 27 Emergent Actions), not a fixed checklist that looks
  the same every week.
- **"Sim the week" framed as delegating to a named staff member** (Madden 27 "delegate to GM" with his face) — a
  direct fit for our President role.
- Repeatable plans: copy last week's practice / game plan (FM27 training schedules).
- Any weekly resource allocation must default sensibly and show only exceptions (CFB recruiting pain).

**3. Game day**
- Explain options where you pick them (FM26 role descriptions + 2D animation — the most-praised FM26 element).
- In-game: attributes and fatigue visible inside the substitution / depth chooser (FM26's loss).
- One-press "accept staff suggestion" (FM26 Console; accept all / some / none from the prior note).
- Allow depth-chart changes during a game (FOF's gap).
- Post-game: keep the analysis views; removing pass maps hurt FM26.

**4. Offseason**
- Explicit stages, each a screen with a clear "what this is" (FOF stages, CFB stage screens, our 8.3).
- Live events with a ticker and visible clock: free-agency opening, draft (Madden 27 frenzy and draft ticker).
- **Draft history visible at all times** during the draft (Madden 27's hidden prior rounds were criticised).
- Show staff/coach movement as it happens with the reason (CFB26 carousel).
- An end-of-season review screen (its absence is still a complaint in FM27).

**5. Deep tasks**
- Negotiation screen with ratings, personality and stats **on the same screen** (Madden 27).
- Multi-round free agency with visible rounds (FOF).
- Group all offers for one player (FM27).
- Lists pinned with the context you need to decide (CFB26 team needs pinned at the top; rank and movement inline).
- Staff hiring with a comparison view (FM26 lost it; players noticed).
- Uncertainty shown as a number or grade (FOF "volatility", MM driver confidence, OOTP scout accuracy) — matches
  our fog-aware "why" tooltips.

**6. Shared cards**
- Every name is a link (OOTP); right-click / one button for an action menu on any person.
- Full-screen profiles rather than stacked pop-ups (FM27).
- Health / workload shown on the card (CFB26).
- Staff ratings as numbers (or grade + number) — words only is a live FM27 complaint.

**7. Settings**
- Named presets instead of raw sliders where possible (CFB27 XP speed: Career / Simulation / Casual).
- "Legacy" preferences when you change a habit (FM26 spacebar, transitions toggle).
- Transitions off / fast option from day one.

## Anti-patterns
- **Redesigning for a controller and shipping the result to PC** (FM26). Density loss is felt every session.
- **Tiles that are both information and navigation**: every summary becomes a detour [F2].
- **Removing tools experts rely on** (column sort in choosers, comparisons, pass maps, lineup saves) in the name of
  simplicity; you will put them back under pressure.
- **Open → open again → go elsewhere to act** message flows.
- **Animated transitions with no off switch.**
- **Hidden urgency**: losing the red / blocking signal on must-do items.
- **Per-unit × per-event planning grids with no defaults** (PCM26 planner, CFB hours).
- **Auto-help that overwrites manual work** (CFB auto-recruit, prior note).
- **One-thing-at-a-time windows at a fixed small resolution** (EHM).
- **Live events that hide history** (Madden draft night).
- **Sim-speed settings that silently weaken AI** (2K "Faster" sim).
- **Density modes gated to high resolutions only** (FM27).

## Open questions for the designer
1. **Top bar or left sidebar?** FM moved to a top bar and players still complain [F14]; a left rail suits PC and
   wide screens, a top bar suits triggers. Can we do a left rail on PC and trigger-driven top tabs on pad over the
   same sections?
2. **Separate controller layout or one layout?** FM's lesson suggests one PC-dense layout with density modes, plus a
   controller focus model on top — not a controller layout pushed to PC. Do we commit to that?
3. **Landing spots and bookmarks**: do we let users set where each section opens and pin labelled shortcuts in v1?
4. **"Sim week = delegate to <staff>"**: do we adopt Madden 27's framing for our President role?
5. **Weekly allocations** (practice reps, scouting assignments): default plan + exceptions, or full grids?
6. **Draft and free agency as live events** with a ticker and clock (Madden 27), or turn-based stages (FOF)? Both?
7. **Staff ratings display**: numbers, grades, or words? (FM27's words-only is disliked; our fog rules may argue for
   grades with confidence.)
8. **Minimum supported resolution for dense mode** — 1080p should get it (FM27 lesson).
9. **End-of-season review screen** — a must for v1?
10. **Do we ever remove an expert tool?** Proposed rule: never remove; hide behind a density mode instead.

---

## Sources
**Football Manager**
- [F1] [FM27 Deep Dive: Navigation Upgrades — footballmanager.com](https://www.footballmanager.com/fm27/features/fm27-clearer-interface-smoother-navigation)
- [F2] [Is FM27 going to make Football Manager slightly less faffy? — The FFM](https://theffm.co.uk/fm27-ui/)
- [F3] [FM27 Update 27.1.0 changelist — Ingenuity Fantasy](https://ingenuityfantasy.com/feature-articles/fm27-update-27-1-0-changelist/); [FM27 27.1.0 — SoccerGaming](https://soccergaming.com/football-manager-27-reveals-major-changes-coming-in-update-27-1-0/)
- [F4] [FM26 Steam reviews plummet — PC Gamer](https://www.pcgamer.com/games/sim/football-manager-26-launches-straight-into-a-relegation-battle-as-steam-reviews-plummet-to-mostly-negative-been-playing-since-1993-and-this-is-the-worst-one)
- [F5] [FM27 reviews — Metacritic](https://www.metacritic.com/game/football-manager-27/); [FM27 — Steam reviews](https://steamcommunity.com/app/4530370/reviews/?browsefilter=toprated); [FM27 — OpenCritic](https://opencritic.com/game/21676/football-manager-27)
- [F6] [After 70 hours with FM26: best matches yet, worst menus in years — Final Boss](https://finalboss.io/after-70-hours-with-football-manager-26-im)
- [F7] [FM26's reimagined user interface — footballmanager.com (Korean edition read)](https://www.footballmanager.com/ko/fm26/features/total-pusbol-total-keonteulol-fm26ui-jaetansaenghan-sayongja-inteopeiseu); [English edition](https://footballmanager.com/fm26/features/fm26s-reimagined-user-interface)
- [F8] [FM26 Console: new features — footballmanager.com](https://www.footballmanager.com/fm26/features/football-manager-26-console-new-features-unveiled)
- [F9] Search summaries of FM26 console / UI reviews: [Jump Dash Roll](https://www.jumpdashroll.com/article/football-manager-26-review), [CogConnected](https://cogconnected.com/?p=375263), [AltChar](https://www.altchar.com/reviews/football-manager-2026-review-a-disappointing-step-backwards-a6QHj3y0USb4), [GamerMatters](https://gamermatters.com/football-manager-26-impressions/)
- [F10] [FM26 review: fun to play, awful to look at — AOL](https://www.aol.com/articles/football-manager-26-review-fun-100115198.html)
- [F11] [FM26's Steam score is brutal — Final Boss](https://finalboss.io/football-manager-26s-steam-score-is-brutal-heres)
- [F12] [FM26's next major update brings UI changes — Operation Sports](https://www.operationsports.com/fm-26s-next-major-update-brings-ui-changes-fixes-and-stability-improvements); [SI responds to backlash — inkl](https://www.inkl.com/news/sports-interactive-responds-to-fm26-launch-backlash-promises-continued-fixes); [Update 4 changelist — Bleeding Cool](https://bleedingcool.com/games/football-manager-26-released-content-improvement-update); [Transitions preference — Football Gaming Zone](https://footballgamingzone.com/?p=2708)
- [F13] [FM26 director admits game failed to meet expectations — Operation Sports (11 May 2026)](https://www.operationsports.com/football-manager-26-director-admits-game-failed-to-meet-expectations-in-candid-statement/)
- [F14] [FM2027 review — Wccftech](https://wccftech.com/review/football-manager-2027-review-tactically-effective-and-getting-better/)
- [F15] [FM27 review — GamingBolt](https://gamingbolt.com/football-manager-27-review-back-in-form)
- [F16] [FM27 review — Gaming Couch Potato](https://www.gamingcouchpotato.co.uk/2026/11/review-football-manager-27-on-pc.html); [FM27 review — Softpedia](https://www.softpedia.com/reviews/games/pc/football-manager-27-review-538333.shtml) (both via search summary)
- [F17] [SI forum: insisting on the current interface in FM27 — SI Community](https://community.sports-interactive.com/forums/topic/612315-insisting-on-the-current-interface-in-fm-27-is-killing-our-commitment-to-and-love-for-the-game/) (title only; page returned 403)

**OOTP / FHM**
- [O1] OOTP forum posts on home-screen boxes, widgets, icon bar, 1080p bug: [p=5085688](https://forums.ootpdevelopments.com/showthread.php?p=5085688), [p=5259626](https://forums.ootpdevelopments.com/showthread.php?p=5259626), [p=5218595](https://forums.ootpdevelopments.com/showthread.php?p=5218595), [p=5254473](https://forums.ootpdevelopments.com/showthread.php?p=5254473) (via search summary)
- [O2] [FHM12 manual index — OOTP Developments](https://manuals.ootpdevelopments.com/index.php?man=fhm12)
- [O3] [OOTP 27 — Steam](https://store.steampowered.com/app/4045750/Out_of_the_Park_Baseball_27)
- [O4] [OOTP 26 review summaries — Phenixx Gaming](https://phenixxgaming.com/2025/03/31/out-of-the-park-baseball-26-review); [OOTP 26 — Steam](https://store.steampowered.com/app/3116890)
- [O5] [FHM12 user-review summary — Gamebrain](https://gamebrain.co/game/franchise-hockey-manager-12)

**FOF / DDS**
- [D1] [FOF8 review — OSFTW](https://osftw.com/reviews/853/front-office-football-eight); [FOF8 review — Operation Sports](https://operationsports.com/front-office-football-8-review-pc)
- [D2] [DDS Pro Football 2026 — GM Games](https://gmgames.org/?p=19720); [DDS Pro Football 2026 — Steam](https://store.steampowered.com/app/4041080); [DDS Pro Football 2016 review — GM Games](https://gmgames.org/?p=6130)
- [D3] [Digging into the offseason with FOF8 — Game Informer](https://gameinformer.com/b/features/archive/2017/02/27/the-sports-desk-digging-into-the-offseason-with-front-office-football-8.aspx)

**Madden**
- [M1] [Franchise Hub — EA Help](https://help.ea.com/en/articles/madden-nfl/franchise-hub/) (via search summary; direct fetch timed out)
- [M2] [Madden 27 Franchise Mode — EA](https://www.ea.com/games/madden-nfl/news/madden-27-franchise-mode)
- [M3] [Madden 26 reviews — CogConnected](https://cogconnected.com/review/madden-nfl-26-review/), [Insider Gaming](https://insider-gaming.com/madden-26-review-a-mixed-bag-of-results/), [MP1st](https://mp1st.com/?p=293191) (via search summary)
- [M4] [Madden 27 review — Shacknews](https://www.shacknews.com/article/150366/madden-nfl-27-review-score) (via search summary)
- [M5] [Madden 27 review — Final Boss](https://finalboss.io/madden-nfl-27-review-better-passing-deep-franchise-familiar-friction)

**College Football**
- [C1] EA forums (CFB26 dynasty feedback): [frustratingly buggy](https://forums.ea.com/discussions/college-football-26-bug-reports-en/dynasty-mode-in-cfb-26-is-frustratingly-buggy/12517362), [feedback & observations](https://forums.ea.com/discussions/college-football-26-dynasty-en/dynasty-feedback--observations-long/12365197); [How to improve dynasty recruiting — The Game Haus](https://thegamehaus.com/how-to-improve-dynasty-recruiting-in-college-football-26/2025/03/29/) (via search summary)
- [C2] [CFB26 dynasty deep dive — CBS Sports](https://www.cbssports.com/college-football/news/ea-sports-college-football-26-dynasty-mode-deep-dive-exploring-the-biggest-changes-and-updates)
- [C3] [CFB27 recruiting funnel — Dynasty Central](https://dynastycentral.gg/college-football-27/dynasty-guides/cfb-27-recruiting-funnel); [Recruit in Dynasty — EA Help](https://help.ea.com/en/articles/ea-sports-college-football/recruit-in-dynasty-mode/) (via search summary)
- [C4] [CFB26 title update, Sept 11 — EA](https://www.ea.com/games/ea-sports-college-football/college-football-26/news/campus-huddle-title-update-september-11th) (via search summary)
- [C5] [CFB27 title update, July 16 2026 — EA](https://www.ea.com/games/ea-sports-college-football/college-football-27/news/follow-up-and-title-update-july-16th-2026)

**Others**
- [N1] [NBA 2K26 MyNBA — 2K Courtside Report](https://nba.2k.com/2k26/courtside-report/mynba/); [MyNBA & MyGM features — RealSport101](https://realsport101.com/article/nba-2k26-mynba-mygm-all-the-new-features-explained) (via search summary)
- [E1] [The PC finally has a hockey game again — PC Gamer](https://www.pcgamer.com/the-pc-finally-has-a-hockey-game-again) (via search summary; page body not readable); [EHM — Gamebrain](https://gamebrain.co/game/eastside-hockey-manager)
- [R1] Motorsport Manager reviews: [Stuff](https://www.stuff.tv/game-reviews/motorsport-manager/review), [Cubed3](https://www.cubed3.com/games/reviews/pc/motorsport-manager); F1 Manager 2023 on console: [TheSixthAxis](https://thesixthaxis.com/2023/07/27/f1-manager-2023-review), [TheXboxHub](https://www.thexboxhub.com/f1-manager-2023-review/) (via search summary)
- [R2] [Motorsport Manager full review — Autosport](https://www.autosport.com/gaming/feature/7139/motorsport-manager-full-game-review)
- [P1] [PCM 2024 review — Tech-Gaming](https://www.tech-gaming.com/pro-cycling-manager-2024/); [PCM 26 reviews — OpenCritic](https://opencritic.com/game/20878/pro-cycling-manager-26/reviews); [PCM 25 — Vaporlens](https://vaporlens.app/app/2511310/pro_cycling_manager_25) (via search summary)
- [P2] [PCM 26 review: new planner divides opinion — Velora Cycling](https://veloracycling.com/tech/pro-cycling-manager-26-review-race-planner-2026)
- "Prior note" = [todo-delegation-advisors.md](../todo-delegation-advisors.md) and its numbered sources.
