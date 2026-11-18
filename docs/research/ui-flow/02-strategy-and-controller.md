# 02 — Strategy / management games and controller-first dense UIs

_Research note, 2026-11-17, for the UI-flow scoping brief ([BRIEF.md](BRIEF.md)). Read-only research; no design
doc was changed. Builds on [todo-delegation-advisors.md](../todo-delegation-advisors.md) (inboxes, delegation,
advisors are **not** repeated here)._

**How reliable this is.** Sources are developer diaries (good), console reviews (fair; many are short and
written at launch), and forum threads (anecdotal). Several Paradox forum and review pages refused automated
fetches (HTTP 403/500), so some points rest on search-result summaries of those pages; they are marked
**(snippet)**. Lines marked **(GK)** are general knowledge of the games, **not** checked against a source this
session. Press counts are only given where a source states them or where they follow directly from a described
mapping.

**Segments used:** 1 Shell · 2 Regular-season week · 3 Game day · 4 Offseason · 5 Deep tasks · 6 Shared cards and
pages · 7 Settings. This slice speaks mostly to 1, 2, 5, 6 and 7.

---

## 1. Game by game

### Crusader Kings III — PC and Console Edition (PS5 / Xbox Series, 2022)
**PC (the dense baseline).**
- **Nested, hyperlinked tooltips** are the signature. Every game term in a tooltip is highlighted; hovering it
  opens a further tooltip, and you can move the mouse into an open tooltip to go deeper [1]. New concepts and
  traits are linked into the tooltip system and the encyclopedia automatically [1]. Reviewers credit tooltips +
  encyclopedia as the main onboarding tool; one said their screen was "covered" in nested tooltips in the first
  hours [1]. Limit: they explain *what* a concept is, not *when* or *why* to act [1].
- **Breakdowns everywhere (GK):** any number (opinion, income, levies) opens a tooltip listing every
  contributing modifier with its value and source. This is the model for our fog-aware "why" tooltips (8.4).
- **Shell (GK):** map is the home screen; a fixed left/right bar of top-level windows (Realm, Military, Council,
  Court, Intrigue, Faith, Dynasty); top bar with resources and date/speed; an "Issues/alerts" row of icons that
  each open the relevant place; an outliner (pinned characters, armies) on the right.

**Console Edition — how the density was adapted** [2][3][4]:
- **Rejected a virtual mouse.** The team explicitly ruled out using the stick as a mouse over the PC UI [2].
- **Shoulders for top-level menus, bumpers for sub-menus** (the "Command Bar"); prompts for the current context
  always shown along the bottom of the screen [2]. The PC sidebar moved to the top of the screen [4].
- **Triggers do double duty:** a tap cycles the top menus; a **hold opens a radial** — one for character /
  dynasty actions, one for map modes [3][4]. The Map View radial can be opened from anywhere [2].
- **D-pad freed for navigation**, not menu opening — "popular in user research" [2].
- **Controls tied to functions, not heavily context-sensitive** [2] — the same button means the same thing
  everywhere.
- **"Switching focus"** between open panels and the map instead of full-screen menus that "break immersion";
  the goal was to keep PC's fast flicking between menus, map and pop-ups [2]. Porting partner describes
  **splitting single PC windows into several screens** and using radials to consolidate actions [5] (snippet).
- **Time:** DualSense touchpad swipe changes game speed [4].
- **Quick Access Bar, Hints, Notifications** named as console QoL features [2].
- **Nested tooltips on a pad — the weak point.** Some descriptions open automatically on highlight; to go
  deeper you hold the left stick to enter a "tooltip mode" and move a cursor over terms. Reviewer: "notably more
  cumbersome" than PC, and the main reason PC is still better for newcomers [4]. Patch notes show tooltip
  closing moved to the right face button and an "Advanced Tooltip Mode" window-position fix [6] (snippet).
- **Reception:** radials praised as "more accessible and logically arranged" than some PC menus [4]; others found
  it menu-heavy and still hard on a TV [3] (snippet); larger UI scale keeps it mostly legible [3] (snippet).

**Lessons:** fixed function-to-button mapping; hold-for-radial on triggers; never a virtual mouse; tooltip depth
must be a first-class pad action, not a cursor mode bolted on.

### Victoria 3 (PC) and Europa Universalis V (PC)
- **Victoria 3 Dev Diary #29 (UX)** made nested tooltips a core tool, borrowed from CK3, to break down numbers
  and explain concepts "without writing a novel in each tooltip"; it discussed **how a tooltip locks** (mouse
  tendency, timer lock, or action lock) and the principle of "the right information at the right time" with
  optional depth [7] (snippet; page refused fetch).
- **DD #74 (patch 1.2) [8]:**
  - **Notification overload** was the top complaint: a new Message Settings window sets, per notification type,
    how it shows and whether it **auto-pauses**; new defaults cut notifications by about **50%**.
  - **Nested tooltips were hard to reach** because moving toward one opened another; layouts and tooltip
    positions were reworked.
  - **Outliner** gained pinnable goods and characters, and shows a key number per row (interest-group approval,
    state labour) so it is readable at a glance.
  - **Tables:** sortable lists, grouping, and filters ("exclude routes you don't own").
  - **Cross-links:** panels link straight to related panels; all shortcuts became rebindable.
- **DD #104 (1.6):** outliner split into **tabs** (Pinned / Economy / Politics / Diplomacy / Military / All);
  prototype of **tables inside tooltips**, called the "Holy Grail of Tooltips UX" [9] (snippet).
- **EU V (2025):** the recurring launch complaint was **alert spam** along the top bar early in a campaign, plus
  window clutter and nested windows [10][11]. 1.1 "Rossbach" added **permanent mute per alert with a recovery
  menu**, **pinned filters that persist per screen**, collapsible unit windows, and mass/automated actions to cut
  babysitting [10][11]. Some players wanted to switch nested tooltips **off**; tutorial-hint tooltips firing too
  often were a complaint [11] (snippet). A reviewer reduced outliner clutter by hiding a whole outliner tab [11]
  (snippet).

**Lessons:** every alert type needs a per-type "show / pause / mute" setting with a way back; outliner = pinned
things + one key number each, tabbed by department; filters must persist; tooltip lock behaviour matters as much
as tooltip content.

### Stellaris — Console Edition (PS4 / Xbox One, 2019)
- UI split into **four main sections you move between on the d-pad** [12] (snippet); controls "natural" but the
  menus a steep learning curve and navigation "a bit on the slower side" [12] (snippet).
- Post-launch, a **radial / cycle menu** on View / touchpad lets you **cycle through fleets, planets and starbases**
  "at the touch of a button", later extended to new object types [13] (snippet).
- Reviewer note: based on an older PC build — console editions lag content [12] (snippet).

**Lesson:** a "cycle through my X" button (next unhappy player, next expiring contract, next injured starter) is
cheap and loved.

### Civilization VI (console / Switch) and Civilization VII (console + PC)
- **Civ VI console:** mixed. Complaints: mouse speed lost when crammed onto buttons; the Civilopedia hard to
  search; **the top info bar can't be reached with a controller**; no map search; many context-specific
  mappings that take long to learn [14]. Counterpoints: some players found unit movement and the console UI
  better than mouse [14]; Kotaku called couch play "exactly the same" apart from AI-turn waits [14].
- **Civ VII (2025):** shipped with a **radial menu for the most-used HUD systems** on console [15] (snippet).
  Reviewers liked it — "most of the main screens are accessed from a radial menu" that "seems to work well most
  of the time"; faster than PC for some tasks, slower for picking units or long scrolls [15] (snippet).
  Complaints: **hard to see what is currently highlighted** with button navigation; Civilopedia and trade screen
  poor on pad [15] (snippet). On PC, players complained the UI looked console-first and thin on information;
  Firaxis made "improving the UI" its top priority, citing unintuitive interactions, map readability and
  formatting [16]. Players also missed notifications, hard-to-find information and removed key commands [16].

**Lessons:** a **visible focus indicator is non-negotiable**; every top-bar number must be focusable; a shared
PC/console UI must not drop PC density — use density modes instead (our 8.5).

### XCOM 2 (console 2016; PC controller patch)
- Firaxis said getting the controller scheme right "took a long time" and that console fixes went back to PC
  [17] (snippet). Reviewers: controls intuitive because the battlefield is a grid [17] (snippet).
- **Avenger hub (GK):** the base is a cross-section "ant farm"; a **bottom shortcut bar** (Research, Engineering,
  Armory, Command, Geoscape…) is reachable by bumpers/d-pad from anywhere in the base, so any department is one
  or two presses away. Rooms are a spatial hub but **you never have to navigate spatially**.
- **Geoscape time (GK):** "Scan" advances time continuously and **auto-stops on events** (research done, new
  mission, Dark Event, supply drop). The top shows days left on the Avatar project and other countdowns — a
  "sim to next decision" with the deadlines always on screen.
- Some Avenger options activate on hover with a mouse — a sign of a pad-first UI [17] (snippet).

**Lessons:** a spatial hub is fine as flavour only if a shortcut bar gives direct access; continuous time that
stops on events; countdowns always visible.

### Frostpunk (1) and Frostpunk 2 (console 2025)
- **Frostpunk 2 console:** UI rebuilt with **two radial menus on the triggers**, **button-cycling between
  districts/zones**, no cursor in menus [18] (snippet). Reviews split: "navigation and menus work flawlessly" and
  a good controller tutorial vs. "inconsistent" menu navigation, several menus and prompts to find simple things,
  and **text too small** [18] (snippet). The same scheme is used on PC whenever a pad is connected [18] (snippet).
- **Frostpunk (GK):** the **Book of Laws** is a tree where each law shows its effect and a cooldown; time
  controls (pause / 1x / 2x / 3x) and a **day / hour clock with temperature forecast** dominate the top bar;
  discontent / hope meters are always visible. Frostpunk 2's Council vote shows **predicted votes per faction
  before you call the vote** (GK) — a strong "preview before confirm" pattern.

**Lessons:** show the forecast (weather / storm countdown = our deadlines) in the shell; preview outcomes before
the irreversible action; test text size at TV distance.

### Two Point Hospital / Campus / Museum (console)
- Hospital: sticks move a cursor, triggers zoom, bumpers rotate, face buttons select / open menus [19]. Generally
  praised ("menu systems work perfectly"), but some found it took **too many steps to reach the overview**, and
  "tiny font-itis" [19] (snippet).
- Campus: reviewers say **every element is reachable in a couple of presses**, each UI section mapped to a face
  button or d-pad press [20] (snippet); a few menus (room building) finicky [20] (snippet).
- **Museum players' thread** [21]: Staff management and Lenses (lower-left menu) take too many presses. One player
  proposes a hold-Square radial with 12 slots in three groups; another prefers **L1/R1 tab-jumping as in
  Hospital/Campus — "I keep pressing the shoulder buttons"** expecting it; a third asks for a **customisable
  quick-access pop-up** for frequent tabs. Dev said they were reviewing it.

**Lessons:** players build muscle memory for bumper = tabs; frequency of use should decide distance; let players
pin their own shortcuts.

### Cities: Skylines (console / Remastered)
- Original console edition widely praised: "the best switch to controller for a game of this type, maybe ever",
  uses every button "harmoniously" [22] (snippet). The most felt loss in one review was **fast-forward** [22]
  (snippet) — time controls matter even in a sandbox.
- **Info views (GK):** a radial / list of map overlays (traffic, pollution, happiness) — the same idea as CK3's map
  mode radial.

### Anno 1800 Console Edition (2023)
- Built almost entirely on **radial menus** [23][24]. Praise: they "work quite well on controller" [23]
  (snippet). Complaint: **too many nested radials** — building a sawmill means build radial → farmer radial →
  wood production → pick in a side menu [24]. Menu styles also vary, so players keep readjusting; the reviewer
  asks to stick to radials *or* consistent hotkeys [24].
- **Accessibility options** [25]: set the **maximum entries per radial**; select without holding the stick;
  **two taps instead of hold** for any hold action; larger text/icons for couch distance; no-italics / sans-serif
  option; wide cursor hit area; adjustable cursor and camera speed; remapping; **per-category notification
  toggles**; control scheme always viewable from the pause menu.

**Lessons:** radials ≤ 2 levels deep, ≤ 8 entries; hold-vs-tap option; pause-menu control reference.

### Jagged Alliance 3 (console 2023)
- Port called polished by some, PC-first by others; **cursor imprecision** in battle and fiddly free targeting;
  inventory management weak on pad; **largest UI scale still small on a 77" TV**; no rebinding [26] (snippet).

**Lesson:** inventory-like grids (our depth chart, roster) are where pad ports hurt most; design them as lists
with focus, not as drag targets.

### Football Manager — Console editions (FM23/24 Console, FM26 Console)
- FM24 Console: Push Square found the menus and spreadsheets "much slower" on a controller with "inconsistencies";
  a reader pointed out **L3 turns the pad into a mouse** as a workaround [27] (snippet). TouchArcade found it "very
  good for a controller" [27] (snippet). FM23 Console was praised for **mapping frequently used selections to
  buttons** [27] (snippet). SI added adaptive sliders and **controller induction screens** in onboarding [27].
- FM26 Console: "built for controllers" with a **streamlined navigation bar** and a Portal with **"fewer panels per
  screen for faster pad control"** [28]; customisable **Bookmarks** at the top as shortcuts to key areas [29];
  new controller shortcuts between match highlights for touchline changes [29]. Coverage says the triggers cycle
  the six primary sections (snippet, unverified). FM26 overall had a rough launch with controller-option
  complaints (source page now gone; not verified).
- **Tables on pad (GK):** FM's console squad view uses a column-set switcher (bumpers/a button cycle preset views:
  General, Contract, Attributes, Scouting) instead of horizontal scrolling, and a sort/filter overlay on a face
  button.

**Lessons for us (closest genre match):** bookmarks you can pin; fewer, larger panels per screen on pad; switch
column *sets* rather than scroll columns; a pad-as-mouse fallback is a sign the focus model failed — don't need one.

### Persona 3/4/5, Metaphor: ReFantazio (calendar-driven loop)
- Days split into fixed **time blocks** (after school / evening; weekends daytime / evening) and each block takes
  one action [30]. A Persona 3 study reads this "daypart" structure as the core of the design [30] (snippet).
- **Day transition (GK):** a full-screen calendar flips to the next date with weather and the time block; it is
  short, skippable, and shows the next few days (and their weather / events) so you plan ahead. Deadlines
  ("X days left" for the current dungeon) are on the calendar and in the menu; Metaphor shows "Days left: 6" on
  the mission screen [31] (snippet).
- **Availability on the map (GK):** icons on locations show who is available today and whether a relationship can
  progress; P5 Royal's phone lists available confidants.
- **Reception:** some players dislike being on a schedule; others finish with 20–30 days to spare — the director
  said the system evolved so players need not fear missing things [31] (snippet). Persona 5: The Phantom X
  dropped fixed dates; the team found it "very difficult" to give the calendar up [32].

**Lessons for the week loop:** a fixed, visible set of slots per week; a short, skippable "next day / next week"
transition that previews what's coming; countdowns to deadlines on the calendar itself; availability shown where
you choose, not in a separate list.

---

## 2. Cross-cutting findings

### Shell / navigation patterns on a pad (ranked by how well they're received)
| Pattern | Who | Verdict |
|---|---|---|
| **Bumpers = top tabs, triggers = sub-tabs (or vice versa), fixed everywhere** | CK3 console, Two Point, FM console | Best liked; becomes muscle memory [2][21] |
| **Hold-trigger radial for actions / map modes** (1 level, ≤ 8 slots) | CK3, Civ VII, Frostpunk 2 | Liked when shallow [4][15][18] |
| **Nested radials (3+ levels)** | Anno 1800 | Disliked: "cumbersome" [24] |
| **Spatial hub + shortcut bar** | XCOM 2 Avenger (GK) | Fine because the bar bypasses the space |
| **Cycle-through-my-things button** | Stellaris console | Liked [13] |
| **Player-pinned bookmarks / quick access** | FM26, Two Point request | Wanted [21][29] |
| **Virtual mouse cursor over PC UI** | rejected by CK3; FM L3 fallback | Workaround, not a design [2][27] |

### Keeping presses low
- Fixed function per button, prompts always on screen [2].
- Frequency decides distance: daily tasks ≤ 2 presses from anywhere [20][21].
- Cross-links between panels so you never back out and re-enter [8].
- Filters and sort persist per screen [10].
- "Next item" cycling (Stellaris cycle; FM's spacebar flow in the advisors note).

### Nested "why" tooltips on a pad
- PC hover-nesting doesn't translate; CK3's hold-stick "tooltip mode" is the most criticised part of the port [4].
- Vic3 shows lock behaviour is a design decision (timer / action / mouse tendency) [7].
- Better pad model (synthesis, not from a source): a dedicated **"Why?" button** on the focused number opens a
  **breakdown panel** (focusable list of contributors, each a link) with a breadcrumb; **back** pops one level.
  This is Vic3's "tables inside tooltips" [9] turned into a pad-native panel.

### Calendars and time controls
- Always-visible date + next deadline/countdown (XCOM 2, Frostpunk forecast, Persona) (GK).
- Continuous time that **auto-stops on events**, configurable per event type (XCOM 2 GK; Vic3 auto-pause per
  message type [8]).
- Losing fast-forward was the biggest complaint about an otherwise praised port [22] (snippet).

### Dense tables on a gamepad
- Switch **column sets** with a button rather than scroll horizontally (FM console, GK).
- Sort / filter / pin in an overlay on one face button; filters persist [8][10].
- Focus must be obvious [15]; grid inventories and drag-and-drop are the weakest pad experiences [26].
- Text size at couch distance fails in many ports even at max scale [19][26][18] — test on a TV.

---

## 3. Mapping to our seven segments

**1. Shell**
- Bumpers cycle the fixed top-level sections (e.g. Home / Team / Staff / League / Office); triggers cycle sub-tabs.
  Same everywhere.
- Persistent strip: date + phase, next deadline countdown, to-do count with "needs you" marker, sim buttons
  (week / to phase / to next decision) on one dedicated button (e.g. Start/Options).
- One hold-radial (≤ 8 slots) for global jumps: to-do list, search, depth chart, delegation screen, calendar,
  almanac, cap sheet, player search — user-pinnable (FM26 bookmarks, Two Point request).
- A "next item" button that walks the to-do list in place (Stellaris cycle + FM spacebar flow).

**2. Regular-season week**
- Present the week as fixed slots (Persona) — e.g. Mon review · Tue–Thu practice/game plan · Fri injury report ·
  Sat travel · Sun game — with the calendar strip showing which slots have open decisions.
- "Advance" plays a short, skippable transition that previews next week's opponent and deadlines.
- Sim stops automatically on decisions, configurable per item type (Vic3 auto-pause per message type).

**3. Game day** — little from this slice; Civ / CK3 lesson: keep AI-turn / sim waits short and visible.

**4. Offseason** — XCOM 2 / Persona: phases as a calendar with countdowns always visible; Frostpunk-style
preview before irreversible steps (e.g. cutting a player).

**5. Deep tasks** (contracts, trades, draft)
- Each one screen with large panels (FM26 "fewer panels per screen"), cross-linked to the player card.
- Preview the outcome before confirm (Frostpunk 2 vote prediction, GK).
- Draft board / trade builder as focusable lists, not drag-and-drop grids (JA3 lesson).

**6. Shared cards and pages**
- Every number has a "Why?" breakdown (contributors + source + confidence), opened by one button, nestable with a
  breadcrumb; every term links to the encyclopedia ("More info" in the to-do list = this).
- Tables: column-set switcher, persistent sort / filter, pinning.

**7. Settings**
- Per-alert-type settings: show / pause sim / mute, with restore (Vic3, EU V).
- Pad accessibility (Anno): radial size, tap instead of hold, text size for TV, sans-serif, remapping, stick and
  cursor speeds, control reference in pause menu.

---

## 4. Patterns to adopt per segment
1. **Shell:** bumpers = sections, triggers = sub-tabs, fixed meaning per button with on-screen prompts; one
   pinnable hold-radial (≤ 8 slots, 1 level); persistent date / deadline / to-do / sim strip; "next item" button;
   daily tasks ≤ 2 presses from anywhere; no virtual mouse.
2. **Week:** fixed weekly slots; calendar shows open decisions per day; short skippable advance transition with
   preview; sim auto-stops per item type.
3. **Game day:** keep CPU/sim waits short and show progress.
4. **Offseason:** phase calendar with always-visible countdowns; preview before irreversible steps.
5. **Deep tasks:** one large-panel screen per task, cross-linked; outcome preview before confirm; lists over grids.
6. **Cards / pages:** "Why?" button → breakdown panel with breadcrumbs; encyclopedia links on every term; table
   column sets, persistent filters, pins; strong focus highlight.
7. **Settings:** per-alert show / pause / mute with recovery; pad accessibility set (Anno list); UI scale tested at
   TV distance.

## 5. Anti-patterns
- Nested radials 3+ deep (Anno 1800).
- Tooltip depth via a hold-stick cursor mode (CK3 console).
- Unreachable top-bar info on pad (Civ VI); unclear focus highlight (Civ VII).
- Context-sensitive mappings that change per screen (Civ VI console vs. CK3's fixed mapping).
- Alert spam with no per-type mute (EU V launch, Vic3 1.0).
- Filters that reset each visit (EU V before 1.1).
- Inconsistent menu styles within one game (Anno 1800, Frostpunk 2).
- Text too small at max scale on a TV (JA3, Frostpunk 2, Two Point).
- Dropping PC density for a shared console-look UI (Civ VII PC reaction) — use density modes instead.
- Drag-and-drop grids as the only way to manage rosters (JA3 inventory).

## 6. Open questions for the designer
1. What are the 4–6 top-level sections the bumpers cycle, and is the to-do list a section or an overlay on
   every screen?
2. Is the global quick-access radial fixed or player-pinnable (and how many slots)?
3. "Why?" breakdown: inline expanding panel or a side panel with breadcrumbs? How deep can nesting go?
4. Should the week be shown as fixed day slots (Persona-like) or as a checklist with due dates?
5. Which to-do item types stop the sim by default, and is that set per type on the settings screen or from the
   item itself ("Don't stop for this again")?
6. Is there a short advance-week transition with a preview, and can it be turned off?
7. Tables on pad: preset column sets only, or user-built column sets too?
8. Minimum TV text size target (e.g. legible at 3 m on a 55" set at default scale)?

---

## Sources
1. CK3 tooltips / encyclopedia: GamingOnLinux, https://www.gamingonlinux.com/2020/10/crusader-kings-iii-is-quite-a-joy-to-learn-even-if-youre-not-particularly-smart/page=1/ ; PC Gamer, https://pcgamer.com/the-crusader-kings-3-team-is-working-hard-to-make-the-game-easier-to-learn ; GameWatcher, https://www.gamewatcher.com/crusader-kings-3-tutorials-highlighted-text-encyclopedia
2. CK3 Console Dev Diary #3 (UI/UX and controls), https://www.paradoxinteractive.com/games/crusader-kings-iii/news/ck3-console-dev-diary-3-uiux-and-controls
3. The Sixth Axis, CK3 console review / preview, https://thesixthaxis.com/2022/03/29/crusader-kings-3-console-review ; Empire, https://empireonline.com/gaming/reviews/crusader-kings-iii-console-edition (snippets)
4. Wccftech, CK3 console impressions, https://wccftech.com/crusader-kings-iii-console-ps5-xbox-series-x-impressions/
5. Room 8 Group case study, https://room8group.com/cases/crusader-kings-iii-bringing-the-biggest-console-expansion-yet-to-xbox-and-playstation/ (snippet)
6. CK3 Console Edition update notes, https://devtrackers.gg/crusader-kings/p/082e2861-console-edition-update-4-may-16-2022 (snippet)
7. Victoria 3 Dev Diary #29 (User Experience), https://forum.paradoxplaza.com/forum/developer-diary/victoria-3-dev-diary-29-user-experience.1506484/ (snippet)
8. Victoria 3 Dev Diary #74 (UX Improvements), https://www.paradoxinteractive.com/games/victoria-3/news/dev-diary-74-ux-improvements
9. Victoria 3 Dev Diary #104 (QoL in 1.6), https://admin-forum.paradoxplaza.com/forum/developer-diary/victoria-3-dev-diary-104-quality-of-life-improvements-in-1-6.1622790/ (snippet)
10. FinalBoss, EU5 Rossbach 1.1, https://finalboss.io/europa-universalis-5-rossbach-1-1-tackles-ui
11. GameWatcher, EU5 1.1 hidden alerts, https://www.gamewatcher.com/news/europa-universalis-5-rossbach-update-1-1-hidden-alerts-army-navy-templates-quality-of-life-changes ; Steam discussion, https://steamcommunity.com/app/3450310/discussions/0/604155654554287067 ; Paradox forum UI thread, https://admin-forum.paradoxplaza.com/forum/threads/ui-issues-and-feedback.1747407/latest (snippets)
12. Stellaris Console Edition reviews: God is a Geek, https://godisageek.com/reviews/stellaris-console-edition-review/ ; The Sixth Axis, https://www.thesixthaxis.com/2019/02/22/stellaris-console-edition-review/ (snippets)
13. Stellaris Console Edition Dev Diary #38, https://admin-forum.paradoxplaza.com/forum/developer-diary/console-edition-development-diary-38-qol-console-unique-improvements.1520492 (snippet)
14. Civ VI console: CGMagazine, https://www.cgmagonline.com/reviews/civilization-vi-ps4-review/ ; Kotaku, https://kotaku.com/civilization-vi-on-ps4-and-xbox-one-works-its-fine-1839974035 ; CivFanatics, https://forums.civfanatics.com/threads/playstation-versus-pc.669402/ ; The AU Review, https://www.theaureview.com/?p=102997 ; Nintendo World Report, https://nintendoworldreport.com/review/49010/civilization-vi-switch-review (snippets)
15. Civ VII console: Push Square, https://www.pushsquare.com/reviews/ps5/sid-meiers-civilization-vii ; Root Nation, https://root-nation.com/en/games-en/games-review-en/en-civilization-vii-review ; Gamer Matters, https://gamermatters.com/how-does-civilization-vii-run-on-ps5 ; Gameranx, https://gameranx.com/updates/id/519479/article/civilization-vii-reveals-new-gameplay-trailer-and-ps5-control-scheme/ (snippets)
16. CGMagazine, Firaxis acknowledges Civ VII UI problems, https://www.cgmagonline.com/news/civilization-vii-quality-of-life-updates
17. XCOM 2 console: MCV, https://mcvuk.com/business-news/xcom-2-developer-firaxis-on-the-games-console-invasion/ ; Trusted Reviews, https://www.trustedreviews.com/xcom-2-review ; NeoGAF thread, https://www.neogaf.com/threads/xcom-2-ot-be-aggressive-be-be-aggressive.1179647/post-194298452 (snippets)
18. Frostpunk 2 console: The Sixth Axis, https://www.thesixthaxis.com/2025/09/17/frostpunk-2-console-review/ ; ComicBook, https://comicbook.com/gaming/review/frostpunk-2-ps5-review ; CogConnected, https://cogconnected.com/?p=372715 ; Gematsu, https://www.gematsu.com/2025/07/frostpunk-2-for-ps5-xbox-series-launches-september-18 ; Steam Deck HQ, https://steamdeckhq.com/?p=38101 (snippets)
19. Two Point Hospital console: Worthplaying, https://worthplaying.com/article/2020/3/31/reviews/118773-ps4-review-two-point-hospital/ ; Gamereactor, https://www.gamereactor.eu/two-point-hospital-on-console/ ; Empire, https://empireonline.com/gaming/reviews/two-point-hospital ; outnow.ch, https://outnow.ch/en/Games/2018/TwoPointHospital/Review/ (snippets)
20. Two Point Campus: Windows Central, https://windowscentral.com/gaming/xbox/two-point-campus-xbox-review ; Film Stories, https://filmstories.co.uk/?p=83506 ; Press Start, https://press-start.com.au/reviews/2022/08/04/two-point-campus-review/ (snippets)
21. Two Point Museum controller UI thread, https://community.twopointcounty.com/two-point-studios/two-point-museum/forums/13-general-discussion/threads/2532-controller-ui-suggestion-for-two-point?page=1
22. Cities: Skylines console: Windows Central, https://www.windowscentral.com/cities-skylines-xbox-one-review ; Thumbsticks, https://www.thumbsticks.com/cities-skylines-playstation-4-review/ ; The Sixth Axis, https://www.thesixthaxis.com/?p=286828 (snippets)
23. Anno 1800 Console reviews: God is a Geek, https://godisageek.com/reviews/anno-1800-console-edition-review/ ; PC Games, https://www.pcgames.de/Anno-1800-Spiel-61247/Tests/Review-Aufbaukoenig-Console-Edition-Video-1415411/2/ (snippets)
24. But Why Tho, Anno 1800 Console Edition review, https://butwhytho.net/2023/03/review-anno-1800-console-edition/
25. Ubisoft, Anno 1800 Console Edition accessibility spotlight, https://news.ubisoft.com/en-us/article/6xDLQxuay1FASfTGQyquJl/anno-1800-console-edition-accessibility-spotlight
26. Jagged Alliance 3 console: Impulse Gamer, https://www.impulsegamer.com/jagged-alliance-3-console-port-ps5-review/ ; Push Square, https://www.pushsquare.com/reviews/ps5/jagged-alliance-3 ; MP1st, https://mp1st.com/reviews/jagged-alliance-3-review-mercenaries-for-hire ; Xbox Tavern, https://www.xboxtavern.com/jagged-alliance-3-review/ (snippets)
27. FM24 Console: Push Square, https://pushsquare.com/reviews/ps5/football-manager-2024-console ; TouchArcade, https://toucharcade.com/2023/11/14/football-manager-2024-review-touch-vs-mobile-vs-ps5-vs-pc-steam-deck-features-save-controller-console/ ; Jump Dash Roll FM23 Console, https://www.jumpdashroll.com/article/football-manager-2023-console-review ; SI, https://www.footballmanager.com/features/football-manager-2024-console-new-features-unveiled (snippets)
28. All Things How, FM26 Console, https://allthings.how/football-manager-26-console-xbox-ps5-whats-new-and-how-to-play/
29. Xbox Wire, FM26 Console tips, https://news.xbox.com/en-us/2025/11/21/football-manager-26-console-tips-guide/
30. Persona calendar structure: SuperCheats, https://www.supercheats.com/persona-5/walkthrough/game-structure ; First Person Scholar, https://www.firstpersonscholar.com/?p=6899 (snippets)
31. Metaphor: ReFantazio calendar: Gamer Matters, https://gamermatters.com/how-metaphor-refantazio-calendar-and-time-system-works/ ; Steam discussion, https://steamcommunity.com/app/2679460/discussions/0/597399819832552207 (snippets)
32. PC Gamer, Persona 5: The Phantom X calendar, https://www.pcgamer.com/games/rpg/persona-5-the-phantom-x-had-a-hard-time-doing-away-with-the-series-iconic-calendar-system-it-was-very-difficult-to-convince-the-team (headline only)
