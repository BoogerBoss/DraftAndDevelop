# Screen outline (draft, 2026-12-02)

Every management screen the design calls for, by section, with each screen's tabs (the pills under it). Sources:
Topic 9 (`09-ui-flow.md`, the agreed UI flow) plus every approved proposal since (#n). Organised for the top-bar
layout chosen on 2026-12-02 (`docs/handoffs/ui-prototype-review.md`, "The look").

Marks: **✓** built in the UI prototype · **◐** built in part (or with different tabs) · no mark = not built yet.

## Top bar (on every screen)
- Club badge (opens your team page) · the sections · search (players, staff, teams, Handbook) · next stop ·
  Plan mode switch (#54) · save · to-do bell · **Continue**
- A menu on your name: Your page · Front Office Handbook · Settings
- During live events, a live event bar under it (clock, sim to the next thing that needs me, sim to end, delegate)

## Home
- **Overview** ✓: next game, needs you, your club, this week, last game, division, your director, the league (cards customisable)
- **Calendar** ◐: Month · Practice (each day's plan, editable) · sim to a date
- **To-do** ◐: All · Decisions · FYI · Story · Shopping · Delegated
- **Recap** ◐: Our game · Scores · Standings · Around the league · Win probability ✓

## Team
- **Roster** ✓: All · Active · Practice squad · Reserve · Waivers (#12); views Ratings · Contracts · Stats · Development
- **Depth chart** ◐: Offence · Defence · Special teams (5 units, #48) · Packages · Plan (succession, #11) · Practice groups; saved charts (#12)
- **Game plan** ◐: Offence · Defence · Special teams · Playbook · Scheme proficiency (#3) · Situations and trick plays (#47) · Self-scout (#14) · Opponent
- **Practice**: Week planner · Presets · Individual training · Practice reports (#28) · Joint practices (camp, #19)
- **Injuries** ◐: Day to day · Reserve lists · At risk · League (#82, #94)
- **Locker room**: Morale · Pressure and causes (#6) · Relationships (#41: How you're seen · Locker room · Staff · Agents) · Mentoring (#8) · Promises (#7) · Leaders · Code of conduct (#107)
- **Reports** ✓: Opponent · Practice (the director's reports, #14)

## Staff
- **Staff chart** ◐: By duty · By coach · Coverage
- **Who handles what**: delegation by area, press-conference switches (#55)
- **People**: Coaches · Front office · Scouts · Medical · Analysts (#14) · Mood · Contracts (#13) · Scouting staff review (#111)
- **Hiring**: Candidates · Interviews · Firings (Black Monday) · Coach shortlists; the carousel as a live event
- **Staff log** ✓

## Scouting
- **College**: This year's draft · Next year's draft · Director's board (#38) · Consensus and mock drafts (#38, #109) · Assignments · Combine and pro days · Visits · Hindsight
- **Pro**: Director's pro report · League players · Trade block and rumours · Upcoming free agents · Assignments
- **Shortlists**: My lists · Free agents · Prospects · Emergency list (#81) · Alerts
- **Draft room** ◐ (live event): My board · Staff board · Consensus · Picks
- **Draft results** ✓: Draft recap · Draft grades (#76)
- Combine week (live event)

## Transactions
- **Contracts**: All contracts (grades, #72) · Cap table (with scenarios) · Expiring and extensions ◐ · Tags and tenders · Options (#40)
- **Free agency** ◐ (live event): Market · My offers · Moves
- **Trades** ◐: Make a trade (third team, #61) · Offers · Trade finder ✓ · Trade block
- **Waivers and practice squad**: Wire · Claims · Practice squad
- **Transaction log** ✓: filters and search (#86, #118)
- Live events with their own tabs: **Deadline day** (Offers · Shopping list · Buyers and sellers · Trade block), **UDFA scramble**, **Cut-down day** (Keep ranking · Claim chances · By position; #12, #58)
- **Negotiation** ◐: a task screen opened from a player (offer builder, cap table, the agent), not a tab

## League
- **Standings** ✓: Division · Conference · Playoff picture · Power rankings
- **Schedule and results** ✓: by week; box scores ✓
- **News** ◐: Headlines · Rumours (#63) · Posts (#56) · League office (#83); filters and search (#118)
- **Awards**: Season · Weekly
- **League office**: Ballot · Vote results · State of the League (#18)
- **History**: Almanac (seasons, eras, #123) · Year in review (#124) · Records · Hall of Fame (#119)
  - Year in review: Your team · The season · Players · Coaches and front offices · Records and milestones · Farewells · Trends · Predictions
- **Other leagues** (#84)

## Data hub (#14)
- **Stats** ✓: Leaders · Players · Teams · Game logs · Splits · Box scores
- **Advanced** ✓: Player card · Team card · Metrics · Tidbits · Saved views

## Business (greyed parts when business is off)
- **Owner** (#15): Where you stand · This season (goals, push back) · The vision · History
- **Budget** (#49): Football · Business · Facilities (move money) · Budget letter · Sponsor
- **Revenue**
- **Tickets and fans**: Season tickets (#105) · Prices · Fans' voices (#121) · Brand (#23)
- **Facilities** (#78): Stadium · Training · Amenities (projects)

## Pages (open from anywhere, over the screen, with a trail back)
- **Player** ◐ (6a): Profile · Development and health · Stats and history · Contract · Personality and morale · Reports
  (the prototype's tabs today: Ratings · Contract · Stats · Game log · Card · Injuries)
- **Coach and staff** (6b): Profile · Duties and workload · Development · Career and relationships · Reports
- **Team** (6c): Overview · Roster and depth chart · Cap and contracts · Staff and front office · Season · Transactions (#86) · History
- **Agent** (#42, #65): Clients · Deals · Relationship · History
- **GM and front office** (#44, #72, #80): Philosophy · Deals · Direction
- **Box score** ✓ · **Game** (play-by-play, win probability)
- Conversation screens: **Talk** and **Team meeting** (#88), **Press conference** (#55)
- Every person page shares one base (#71): Profile · Personality and relationships · Career and history · Reports

## You (the menu on your name)
- **Your page** (#16, #100): Résumé · Reputation · Career timeline · Job market · Legacy
- Event screens: **Final warning**, **Fired**, **Job interview** (#16), **Just hired** start (#99)

## Game day (full screen during play)
- **Pre-game**: Game (inactives, injuries, weather, plan summary, involvement) · Game management
- **During**: instant result · watched sim · play-call screens (3D)
- **Halftime**: Our game · Adjustments
- Then the Monday recap

## Front Office Handbook
- Key dates · Rulebook · Concepts · Ratings · Contract helper (#45) · Systems

## Settings
- **League** · **Game** · **App**; **New league setup** (7 steps); **Saves**; Commissioner mode and editors (later)

## Shared pieces (not screens)
- Quick card (ⓘ) · Why? drawer · Compare (2 at most) · Delegate panel · shortlist selector · table views · Plan mode strip

## Regrouped (proposal, 2026-12-02): fewer, richer screens
About 40 screens become 26. Every section's **first screen is its hub**: the area's key numbers and **its own
to-do strip** across the top, then the main content. (Rob's note: the top-bar layout lost the to-do rundown the
context column gave every screen; the hub strips bring it back per area, and Home's Overview carries the full list.)

- **Home** (the week, 2026-12-03): This week (the game with Go to game day / Sim the game, a This week checklist (game plan, depth chart,
  practice, injury report, opponent report), Needs you a line an area, the week's practice, Sunday's starters, the
  injury report, Add players or staff: trades, free agents, waivers, hiring, the draft) · Game plan (Opponent) ·
  Practice · Calendar · Recap
- **Team**: Overview · Roster (Everyone · Injured · Practice squad · Reserve · Waivers) · Depth chart (Offence · Defence ·
  Special teams · Packages · Succession plan) · **Scheme and development** (Playbook · Scheme proficiency · Self-scout · Individual training · Practice reports) ·
  Locker room (Overview · Relationships · Mentoring and promises · Code of conduct)
- **Staff**: Staff chart (By duty · By coach · Coverage · Who handles what) · People (filters; Mood and Contracts as
  views; the staff log) · Hiring (Candidates · Interviews · Firings)
- **Scouting**: **Draft** (Board · Consensus and mocks · Assignments · Combine and visits · History: results, grades,
  hindsight; the draft room during the draft) · Pro (Report · League players · Trade block · Upcoming free agents ·
  Assignments) · Shortlists
- **Transactions** (trades and free agents first, 2026-12-03): Overview · Trades (Make a trade · Offers · Finder ·
  Block) · **Free agents and waivers** (Market · My offers · Waiver wire · Practice squad) · Cap and contracts (Cap
  table · All · Expiring · Tags and options) · Log
- **League**: Standings (with playoff picture, power rankings, award races) · Schedule and scores · **Stats** (the
  data hub: Stats · Advanced) · News (Headlines · Rumours · Posts · League office) · History (Almanac · Year in
  review · Records · Hall of Fame · Other leagues)
- **Business**: Owner · Finances (Budget · Revenue · Sponsor) · Fans and facilities (Tickets · Fans · Brand · Facilities)

Seven sections again (the data hub inside League; #14 approved it as its own entry, so that one is Rob's call).

## Open questions for the new layout
1. **Eight sections** (Home, Team, Staff, Scouting, Transactions, League, Data hub, Business) fill the top bar at
   1600 px; Handbook, Settings and Your page move to the menu on your name.
2. **The context column** (status, ticker, to-do, suggestions, needs, rumours) has no home in the top-bar layout.
   Proposal: a right panel only on decision screens (negotiation, trades, free agency, the draft, deadline day,
   UDFA, hiring); everything else full width, with to-dos on the bell.
3. **Reports** could fold into Game plan (Opponent) and Practice (Practice reports), saving a screen.
4. **Negotiation** leaves the Transactions tabs: it's a task you open on a player.
5. The **player page** needs reshaping to the agreed six tabs.

## Second pass (2026-12-03): the week first
Rob: what a player prioritises is the week - practice, the depth chart and the game - and someone who just wants to
play next week's game should be able to move the week and go. So Home is the week: the game with **Go to game day**
(practice runs as planned, the staff handle the rest) and **Sim the game**, a This week checklist, named for every week, game or not (game plan,
depth chart, practice, injury report, opponent report), each a click away. Game week's screens (Game plan, Practice)
move under Home; Team keeps the long view. Transactions leads with trades and free agents; the cap is a strip under
them. Every landing tile opens its screen when clicked (its foot link goes to the same place). Mock-ups:
`docs/handoffs/ui-proto-shots/landing-*.png`.

## Third pass (2026-12-03): one layout
The prototype had two layouts at once: the landing pages (new sections) and the built screens (old sections), and a
click flipped between them. Now there is one: the seven sections across the top, each opening on its overview, and
each section's tabs are the regrouped ones; a built screen sits under its tab (Game plan and Reports under Home's Game
plan; Roster and Injuries under Team's Roster; Draft room and results under Scouting's Draft; Stats and Advanced under
League's Stats; Expiring contracts and Negotiation under Transactions' Cap and contracts; the staff log under Staff's
People). A tab over two screens shows them as small tabs beside it; an unbuilt tab says so. Back and forward arrows sit
left of the club badge. Continue's weekly stops (Saturday, game day, Monday's recap) come back to Home's This week; the
big events open their own screens. On game day Home's one button is Play the game. The player page shows a silhouette,
not initials. The game plan and practice to-dos belong to Home (Team's "Next game" became "Young core").
