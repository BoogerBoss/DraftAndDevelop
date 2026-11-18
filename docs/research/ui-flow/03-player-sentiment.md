# 03 — Player sentiment and user-flow critiques (sports management and franchise games)

_Research 2026-11-17. Slice: what players complain about and praise in the **flow** of management games.
Builds on `../todo-delegation-advisors.md` (inbox, delegation, advisors are covered there; only new angles here)._

**Method and source caveats.** Reddit and most forums (EA forums, SI forums, sortitoutsi, fmscout, OOTP forums)
block automated fetching, so Reddit sentiment here comes through press that summarises it (Operation Sports,
FRVR, PC Gamer, Ingenuity Fantasy), Steam-review aggregation (Vaporlens), search-result excerpts of forum posts,
developer statements, and reviews. Counts from Vaporlens are AI-tagged mention counts, not votes. Marked **(GK)**
where the point is general knowledge of the games and was not checked against a source this session.
Numbers in square brackets refer to the Sources list.

---

## 0. The big natural experiment: FM26 → FM27

The single most useful data point in the genre right now. FM26 (Nov 2025) replaced FM's dense sidebar + inbox
with a top bar, a "Portal", and a **tile-and-card** system where each tile both showed a summary and was the
way to navigate (click tile → card opens) [1][2].

- Steam: ~21% positive at the aggregate; **"severe UI design flaws" was the #1 complaint theme (87 mentions)**,
  above the match engine (50) and bugs (62): cluttered, unintuitive, excessive clicks, hidden information,
  poor use of screen space [3]. PC Gamer quotes reviewers saying you "click a lot more to get the info you
  need" because "everything is separated into smaller widgets", and that too much detail was stripped [4].
- Press: reviewers called it an "interface labyrinth" that broke the desktop workflow in favour of touch [5];
  navigation "requires clicking through multiple screens to reach basic functions" [6]; one forum estimate was
  "10x more clicks" [7]. SI's suggestion to try a controller on PC was mocked ("a controller for
  spreadsheets") [7].
- Player profile: dynamics, playing time and plans less prominent or gone vs FM24; fitness harder to read
  because tiles got compact; staff attributes shown as words instead of numbers, "which makes quick
  assessments impossible" [8].
- Removing **space-bar / Continue to step through messages** caused enough outcry that Update 2 restored it
  as a "legacy" preference, and players praised that patch for it [9][10].
- SI admitted the tile system "caused more usability and accessibility problems than expected", and that a
  WhatsApp-style messaging design was abandoned late because FM "was not suited to mobile-style
  communication" [11].
- **FM27's fix** (Sept 2026) is the clearest statement of what players want [12][13][14]:
  - tiles become **information only**; navigation moves back to fixed top menus (Portal, Squad, Tactics,
    Recruitment, Training, Club);
  - screens **open on their main content** (Squad opens on the squad list), with a control panel of key
    actions at the top; cards go full-screen so there are **fewer windows to close**;
  - a toggle to **switch between sibling screens** without returning to an overview;
  - tables fill the screen vertically and horizontally; **custom views** kept;
  - **density modes** (Default / Detailed / Condensed) for 1440p+ and ultrawide;
  - **remappable shortcuts**, labelled and reorderable **bookmarks**, user-chosen **landing spot** for each
    menu, **tile swapping**;
  - messages colour-coded, scout reports inline, **act on offers without leaving the message**.
  - Director's framing: efficiency (fewer clicks), familiarity, predictability; nobody wants to "relearn
    chopsticks at every restaurant" [13].

**Lesson for us:** our decided direction (dense fixed navigation, density modes, no mail inbox but act-in-place
to-do) is exactly where FM landed after paying for the mistake. The specific traps: summary widgets used as
navigation, pop-up cards you must close, reduced density, and removing the one-key "next" habit.

---

## 1. Shell (home, navigation, persistent elements, click counts)

**Complaints**
- **Clicks to common tasks.** FM26 is the case study above. Madden historically: "obnoxious and
  counter-intuitive" franchise UI vs FIFA/NHL's box UI [15].
- **Menu lag.** Madden 24 menus had "the responsiveness of an ancient laptop" [16]; Madden 26 menus chug, a
  player card taking 5–10 s to open in places [17]; one EA forum user spent ~10 minutes releasing players
  one card at a time because each card load is a loading screen [17]. Madden 27 is "snappier" but still
  called sluggish and "dull and corporate" [18][19]. CFB 27's recruiting board lags scrolling and switching
  tabs [20]. NBA 2K16 had minute-long waits between menus [21]. Lag compounds every other complaint: a
  10-press flow at 1 s per screen is worse than a 15-press flow at 0 ms.
- **Hunting for screens.** OOTP reviewers repeatedly say sections are hard to find and the game is
  overwhelming for newcomers, though fast once learned [22][23]. FM26 youth training "difficult to find" [7].
- **Home screen nobody uses.** SI said FM's old Home screen was little used and most time was spent in the
  inbox, which is why they added search as navigation [24]. The real "home" is wherever decisions arrive.

**Praise**
- OOTP: "almost everything is a clickable link" — names, teams, stats all jump to their page [25]; sortable
  history tables [25]. Once learned, very fast [22].
- FM pre-26 (GK): persistent left sidebar, Continue button top-right, back/forward history buttons,
  bookmarks, global search. FM27 restored most of this [12].
- Draft Day Sports Pro Football 2025 sells "lightning quick screen transitions" and light/dark mode [26].

## 2. A regular-season week

**How long players expect a week / season to take**
- FM (sources informal): ~10 h/season for fast players, ~20 h typical, 30–40 h for heavy micromanagers [27].
  With ~38–46 league matches plus cups that is very roughly **15–40 min per match-week** including the match.
- OOTP: sim-a-week players finish a season in **8–12 h plus ~2 h offseason**; heavy players 10–12 h for
  only part of the schedule [28]. A pure-sim season takes minutes [28].
- Madden: anecdotal; many players report a burst of play then quitting after 1–2 seasons; repetition and
  slow menus are recurring reasons [29][17].
- CFB 26: **recruiting is the time sink**: "over an hour each season" allocating hours player by player, a
  "repetitive clicking chore"; requests to streamline weekly recruiting "so more games fit into a session" [30].
- **Implication for a 17-game NFL-style season (GK + inference):** players who play/coach games will accept
  ~30–60 min per week including the game; players who sim want the **management part of a week under
  ~5 minutes** and the whole regular season simmable in well under an hour, so that a season (with
  offseason) fits 1–3 sittings. The sim itself must be seconds per week, not minutes, and must not slow
  as the save ages (OOTP / FHM complaints of long saves slowing [28]).

**Complaints**
- Repeating the same chores every week with no bulk action (CFB recruiting hours; no "apply to all" [31]).
- Weekly mini-games forced for XP (Madden 24's drills: "funneling toward tedious minigames") [16].
- Auto-help that underperforms so the player cannot safely skip the chore (CFB auto-recruit dead last by
  week 13 [31]; see also A3 in the delegation doc).

**Praise**
- Madden 26 **Weekly Strategy**: one screen with an opponent **matchup panel** on the right showing how your
  team compares and what your chosen abilities change; loadouts for staff / playsheet / training [32].
  Reviewers called prep "deeper than ever" and training "an active part" because of wear tracking [32].
  This is a good model: a single weekly-prep screen with the opponent comparison always visible.
- CFB 26 shows **team needs at the top of the recruiting screen at all times** [33].
- OOTP: "sim a week, play only important games" is the dominant rhythm [28].

## 3. Game day

**How players use (or skip) it**
- Skipping is mainstream, not fringe. FM players used **Instant Result** skins and **Holiday** for years;
  SI made Instant Result official in FM26 and it was welcomed, while some purists still watch every match
  [34][35]. One player only used it to escape a bugged team-selection screen [34].
- OOTP: play only important games, sim the rest [28].
- Madden: SuperSim (sim to a point, then take over) is used heavily; bugs where it does not resume after
  halftime are a top franchise complaint [36]. Players ask for halftime highlights, weekly "around the
  league" recaps, and replayable post-game montages [36]. Mode request: play only key moments (Madden 17
  had "play the moments") [29].
- **Sim quality decides whether skipping is acceptable**: Madden reviewers say simmed stats "get wonky" and
  CPU teams mismanage caps [37]. If the sim result feels wrong, players feel forced to play.

**Complaints**
- Game freezes / soft locks at halftime or during penalties (FM26) [3].
- Mandatory unskippable ceremonies (CFB 27 reviewer wants Heisman ceremony skippable) [20].
- Pre-game screens that lose information when redesigned (OOTP 25 pre-game screen shows fewer stat lines,
  options panel eats space) [38].

**Praise**
- FM match analytics: shot maps, heat maps, match records [3]; FM26 match day "better" [6].
- FM's match-highlight levels and pre-match "assistant picks team / accept" flow (GK; see delegation doc P10).

## 4. Offseason

**Complaints**
- Madden: offseason drills to earn XP every year are tedious [16]; Free Agent Frenzy "fizzles out quickly"
  and feels like a black box when players sign elsewhere regardless of the offer [37].
- Salary cap screens mixing current and next season during the offseason [15].
- Long processing between phases in long saves (OOTP/FHM: offseason up to hours in a 35-year save) [28].
- FM27 drops End-of-Season Reports and fans were disappointed [39] — players like a season summary as the
  doorway into the offseason.

**Praise / wishes**
- Being told what the phase is and what matters now (our checklist decision); FM Stages screens reworked in
  26.1.2 as part of the navigation fix [40].
- Madden 16-era option to skip straight to the regular season (GK/[29]).

## 5. Deep tasks

**Contracts.** Madden 27 negotiations: player priorities shift mid-talk and options are unavailable "for no
clear reason" — feels like "the runaround" [37]. Lesson: show why an option is greyed out; keep the player's
stated priorities stable or say why they changed.

**Trades.** Most praised single tool in the genre: **NBA 2K's trade finder** — pick a player, see what each
team would offer; plus Target List / Trading Block / Untouchables lists [41][42]. Madden players have asked
for it for years ("a trade finder was described as mandatory") [15][42]. Adjustable trade-block offers
requested [42].

**Scouting / recruiting.** CFB: no bulk actions, board freezes, auto-recruit untrustworthy [31]. OOTP: players
wanted to **toggle the scouting view while looking at the draft pool** instead of opening each player [43];
OOTP 26's draft UI rework was praised as a "game-changer" [43]. FM: saved **search filters** and
**shortlists** are so central that the community trades downloadable filter/view packs [44][45].

**Free agency.** Compare a free agent against your own players at that position **without leaving the
screen** — explicit Madden 26 request [42].

**Hiring staff.** FM26 staff attributes as words killed quick comparison [8].

## 6. Shared cards and pages

**What players want from a player card**
- **Density and numbers.** Every FM26 card complaint is about less information per screen and numbers turned
  into words or bars [4][8]. OOTP 25 rating bars "not easy on the eye"; user suggests a hover pop-up [38].
- **A résumé**: contract history, stats, awards, injuries in one place ("a player's resume sheet") [15].
  This supports our career timeline view (7.10).
- **Speed**: opening a card must be instant; Madden's 5–10 s cards are the anti-pattern [17].
- **Context markers on the card** (morale, contract unrest, playing time promises) — FM24 had them visible,
  FM26 buried them [8].
- **Everything is a link** (OOTP) [25].

**Comparisons**
- FM has a side-by-side player comparison; it was expanded in a FM26 patch after complaints [8]. Fans
  build web comparison tools for FM and Madden because the in-game ones are weak or missing [46][42].
- Requested contexts: free agent vs my starter [42]; prospect vs known players [42]; trade target vs my
  player; "include own players" in a search result to compare in one table (FM search option) [45].

**History / almanac.** Madden HoF is "just a list of people who made it" [15]; OOTP's sortable 100-year
history tables are loved [25].

## 7. Settings

- **Restore old behaviours as preferences** rather than forcing one way: FM's "Continue Button Legacy
  Mode" [9], remappable shortcuts, landing spots per menu [12].
- **Density/scaling modes** per screen size [12][24].
- **Speed settings**: OOTP veterans turn off box scores/game logs for minor teams to speed sims [28] —
  sim-detail settings matter to long-save players.
- **Skins / customisation**: FM players asked for skin support (5 Steam mentions [3]); the FM modding scene
  (Instant Result buttons, info-dense skins) is effectively user UI research (GK).

---

## Features players love that are really UI

| Feature | Where | Why it lands |
|---|---|---|
| Shortlist (with import/export, auto-add on bid) | FM [45] | A personal working set that persists across screens |
| Saved search filters and custom table views | FM [44][45], OOTP (GK) | Turns a 100k-player database into "my question" in one click |
| Trade finder | NBA 2K [41] | Inverts the task: "what can I get for X?" |
| Target list / trading block / untouchables | NBA 2K [41] | Three lists that tell the AI and you your intent |
| Everything-is-a-link | OOTP [25] | No hunting; any name is a door |
| Sortable history tables | OOTP [25] | Stories emerge from sorting |
| Matchup panel during weekly prep | Madden 26 [32] | Comparison on the screen where you decide |
| Team needs pinned on recruiting screen | CFB 26 [33] | Context where you act |
| Instant result / holiday | FM [34] | Permission to skip |
| Space / Continue through items | FM [9] | One-key loop |
| Bookmarks + global search | FM [1][12] | Your own navigation |
| Act on an offer inside the message | FM27 [12] | No round trip |

---

## Top 15 complaints (ranked overall)

Ranked by how often and how loudly they recur across games and sources.

1. **Too many clicks / pop-ups to reach common info** (FM26's #1 Steam theme [3][4][5][6]; Madden [15]).
2. **Slow, laggy menus and loading screens between screens** (Madden 24–27, CFB, 2K [16][17][18][20][21]).
3. **Information split across small widgets / reduced density** (FM26 [4][8]; OOTP 25 pre-game [38]).
4. **Weekly chores with no bulk action** (CFB recruiting hours, Madden releases one by one [30][31][17]).
5. **Removing a habit players rely on** (FM26 Continue/space bar [9]; FM25 change coverage [10]).
6. **Auto/delegated help that can't be trusted, so you can't skip the chore** (CFB auto-recruit [31]).
7. **Black-box outcomes** (Madden FA signings, shifting negotiation priorities [37]).
8. **No in-place comparison** (FA vs own roster, prospect vs players [42]).
9. **Hunting for screens / steep learning curve** (OOTP, FM26 youth training [22][23][7]).
10. **Numbers turned into words or bars** (FM26 staff, OOTP 25 rating bars [8][38]).
11. **Simmed results that feel wrong, forcing players to play** (Madden [37]).
12. **Forced mini-games and unskippable ceremonies** (Madden drills, CFB Heisman [16][20]).
13. **Repetitive canned dialogue / meetings** (2K MyGM "mashing buttons to skip" [21]).
14. **Sim slowing down in long saves / long phase processing** (OOTP/FHM [28]).
15. **Weak trade tools** (no trade finder, fixed trade-block offers in Madden [15][42]).

## Top 15 praised patterns (ranked overall)

1. **Dense, fixed navigation with one-key Continue** (FM pre-26 and FM27's return to it [12][13]).
2. **Shortlists, saved filters and custom views** (FM [44][45]).
3. **Everything is a link** (OOTP [25]).
4. **Trade finder + intent lists** (2K [41]).
5. **Skip freely: instant result, sim to point, take over** (FM, OOTP, Madden SuperSim [34][28][36]).
6. **Act in place** (FM27 offers inside messages [12]).
7. **Comparison on the decision screen** (Madden 26 matchup panel [32]; FM include-own-players [45]).
8. **Context pinned where you act** (CFB team needs on recruiting [33]).
9. **Density modes / scaling for big monitors** (FM27 [12]).
10. **Bookmarks, global search, remappable shortcuts** (FM [1][12]).
11. **Rich match analytics after the game** (FM shot/heat maps [3]).
12. **Sortable deep history** (OOTP [25]).
13. **Preferences that preserve old behaviour** (FM legacy Continue [9]).
14. **Fast screen transitions as a headline feature** (DDS:PF 2025 [26]).
15. **Weekly prep with a visible effect** (Madden 26 abilities show impact in matchup panel [32]).

---

## Patterns to adopt per segment

1. **Shell:** fixed top-level menu that only navigates (never a summary tile that doubles as a link); each
   area opens on its main content; sibling-screen toggle; back/forward; global search; bookmarks; remappable
   keys and gamepad shortcuts; one "Continue" that steps through to-do items then advances time. Budget:
   **any common screen in ≤2 presses from anywhere; 0 ms perceived screen switch** (prebuild pages, never a
   loading screen between management screens).
2. **Week:** one weekly-prep screen with the opponent matchup panel always on the right and the effect of
   each choice shown; bulk actions for every repeated chore; "same as last week" default; target **≤5 min
   of management per week** for a sim-first player.
3. **Game day:** four levels already decided (7.1); make skip and take-over first-class at any snap;
   post-game screen with box score, per-play grades, drive chart, and an "around the league" recap;
   ceremonies skippable; never force a played game.
4. **Offseason:** phase calendar + checklist (8.3) with a season-in-review page as the doorway; each phase
   shows what changed and what is due; long processing shown with progress and never on the critical path.
5. **Deep tasks:** trade finder ("what would teams give for X" and "what would it take to get Y");
   target / block / untouchable lists; compare-in-place everywhere (FA vs my starters, prospect vs
   comparables, trade target vs my player); negotiations explain greyed-out options and why priorities
   moved; bulk scouting assignment.
6. **Cards:** numbers first (with our fog source/confidence), résumé / career timeline, context markers
   (mood, contract, promises) on the card, everything a link, cards open instantly, pin two cards
   side-by-side.
7. **Settings:** density modes, legacy toggles when we change a habit, sim-detail settings for long saves,
   remappable bindings.

## Anti-patterns

- **AP1 Tiles as navigation** and pop-up cards you must close (FM26).
- **AP2 Loading screens between management screens** (Madden player card).
- **AP3 Lowering density "for simplicity"** or turning numbers into words.
- **AP4 Removing a one-key habit** without a legacy option.
- **AP5 Per-item chores with no bulk action** (CFB hours, Madden releases).
- **AP6 Delegation that performs badly by default**, making the chore compulsory.
- **AP7 Forced minigames for progression** and unskippable presentation.
- **AP8 Black-box negotiations / signings** without a stated reason.
- **AP9 Mobile-chat metaphors** for a desktop data game (SI's own abandoned WhatsApp design).
- **AP10 Canned repeated dialogue** in meetings (2K) — relevant to our weekly staff briefing idea: keep it a
  list with faces, not a conversation to click through.

## Open questions for the designer

1. Our **weekly time budget**: is ≤5 min management per week (sim-first) and ~30–60 min with a coached game
   the right target? Should we instrument it in the headless soak (time-to-advance metrics)?
2. Should the weekly staff briefing (8.1 lean) be skippable entirely with Continue, given 2K's dialogue
   fatigue and FM's space-bar outcry?
3. **Compare-in-place**: a universal "pin to compare" tray (any two or three cards side by side from
   anywhere), or comparison built into each deep task screen, or both?
4. Do we ship a **trade finder** in v1, and how does it respect fog (offers based on AI's view, not truth)?
5. **Shortlists**: one global shortlist, or several named lists (targets, block, untouchable, watch) shared
   by trades, FA, and the draft?
6. Gamepad-first vs dense tables: FM26 shows touch/console-first hurt desktop players. Do we design the
   desktop dense layout first and derive the gamepad focus order, or the reverse?
7. Which rare habits do we lock in from day one so we never have to remove them (Continue key, back
   history, search)?
8. Season-in-review page as the offseason doorway: in v1 or later?

---

## Sources

1. FM26's Reimagined User Interface (SI) — https://www.footballmanager.com/features/total-football-total-control-fm26s-reimagined-user-interface
2. GosuGamers FM26 review (sidebar gone, cards and tiles) — https://www.gosugamers.net/entertainment/news/77565-review-football-manager-26-looks-good-but-its-buggy-interface-leaves-much-to-be-desired
3. Vaporlens FM26 Steam review summary — https://vaporlens.app/app/3551340/football_manager_26
4. PC Gamer, FM26 Steam reviews — https://www.pcgamer.com/games/sim/football-manager-26-launches-straight-into-a-relegation-battle-as-steam-reviews-plummet-to-mostly-negative-been-playing-since-1993-and-this-is-the-worst-one
5. Galaxus, "FM26 is floundering in an interface labyrinth" — https://www.galaxus.de/en/page/football-manager-26-is-floundering-in-an-interface-labyrinth-40507
6. AltChar FM26 review — https://www.altchar.com/reviews/football-manager-2026-review-a-disappointing-step-backwards-a6QHj3y0USb4
7. Operation Sports, FM26 controller-on-PC backlash; FRVR fix list — https://www.operationsports.com/football-manager-26-players-criticize-suggestion-to-use-a-controller-on-pc ; https://frvr.com/blog/news/9-things-football-manager-26-needs-to-fix-immediately-to-get-back-on-side
8. Profile/density criticism (sortitoutsi, Cubed3, TheSixthAxis, AltChar) — https://sortitoutsi.net/content/74393/fm26-user-interface-a-good-start-but-im-still-left-scratching-my-head ; https://www.cubed3.com/games/reviews/pc/football-manager-26 ; https://www.thesixthaxis.com/?p=465393
9. Space-bar / Continue legacy mode — https://ingenuityfantasy.com/?p=7516 ; https://www.thesixthaxis.com/?p=465870
10. Community response to FM26 update 2 — https://ingenuityfantasy.com/?p=7422 ; Dexerto FM25 change — https://dexerto.com/gaming/fm25-removes-most-used-feature-as-players-will-need-to-relearn-how-to-play-2899901
11. Inven, "FM26 developer: why we had to change the UI" — https://www.invenglobal.com/articles/23673/fm26-developer-why-we-had-to-change-the-ui
12. FM27: Clearer Interface & Smoother Navigation (SI) — https://www.footballmanager.com/fm27/features/fm27-clearer-interface-smoother-navigation
13. Inven, FM27 "chopsticks" interview — https://www.invenglobal.com/articles/27990/from-ui-rollback-to-tactical-overhaul-how-fm27-reclaimed-its-core
14. sortitoutsi, FM27 Chris AMA — https://sortitoutsi.net/content/77801/fm27-what-we-learned-from-chris-ama
15. Operation Sports, Seven Franchise Mode UI Changes Needed for Madden 18 (+ forum thread) — https://www.operationsports.com/seven-franchise-mode-ui-changes-needed-for-madden-nfl-18
16. Game Informer Madden 24 review — https://gameinformer.com/review/madden-nfl-24/unnecessary-roughness
17. Tom's Guide Madden 26; EA forums menu lag — https://www.tomsguide.com/gaming/madden-26-justifies-its-price-with-4-big-upgrades-but-its-dragged-down-by-1-flaw ; https://forums.ea.com/discussions/madden-nfl-26-general-discussion-en/madden-feedback/13263278
18. Shacknews Madden 27 review — https://www.shacknews.com/article/150366/madden-nfl-27-review-score
19. FinalBoss / CGMagazine / Realsport101 Madden 27 — https://finalboss.io/madden-nfl-27-review-better-passing-deep-franchise-familiar-friction ; https://www.cgmagonline.com/review/madden-nfl-27/
20. GamingTrend CFB 27 review — https://gamingtrend.com/reviews/ea-sports-college-football-27-review/
21. NBA 2K MyGM criticism (Game Informer 2K20, 2K25 reviews, 2K16) — https://www.gameinformer.com/review/nba-2k20/nba-2k20-review-a-game-of-runs ; https://dexerto.com/nba-2k/nba-2k25-review-nba-2k25-review-a-small-step-forward-but-not-a-slam-dunk-2978137
22. OSFTW OOTP 15 review — https://www.osftw.com/reviews/752/out-of-the-park-baseball-15
23. OOTP 12/13/18 reviews — https://www.osftw.com/reviews/611/out-of-the-park-baseball-12 ; https://www.pcgamer.com/out-of-the-park-baseball-13-review ; https://www.gamegrin.com/reviews/out-of-the-park-baseball-18-review
24. FM UI design rationale (home screen underused, search, density) via SI features — https://footballmanager.com/fm26/features/fm26s-reimagined-user-interface
25. GM Games OOTP 19 review — https://gmgames.org/out-of-the-park-baseball-ootp-19/review/
26. Draft Day Sports Pro Football 2025 store page — https://store.steampowered.com/app/4041080
27. fmscout "How people finish their seasons so quickly" — https://www.fmscout.com/q-3820-How-people-finish-their-seasons-so-quickly-.html
28. OOTP forum sim-speed threads — https://forums.ootpdevelopments.com/showthread.php?p=4039681 ; https://forums.ootpdevelopments.com/showthread.php?p=3615556
29. Game Informer Madden 16/17 franchise previews; EA forum "quit after 2 seasons" — https://gameinformer.com/games/madden_nfl_17/b/playstation4/archive/2016/06/12/the-big-rundown-of-madden-17s-franchise-mode.aspx ; https://forums.ea.com/discussions/madden-nfl-franchise-discussion-en/i-buy-madden-every-year%E2%80%A6-and-quit-franchise-mode-after-2-seasons/13339554
30. EA forums CFB 26 dynasty feedback; Gamehaus — https://forums.ea.com/discussions/college-football-26-dynasty-en/dynasty-feedback--observations-long/12365197 ; https://thegamehaus.com/how-to-improve-dynasty-recruiting-in-college-football-26/2025/03/29/
31. EA forums CFB 26 recruiting UI / auto-recruit — https://forums.ea.com/discussions/college-football-26-dynasty-en/recruiting-ui-and-ai-logic-are-unacceptable/13071098 ; https://forums.ea.com/discussions/college-football-26-bug-reports-en/ncaa-26-auto-recruiting-is-broken/12439505
32. Madden 26 Weekly Strategy (Insider Gaming, GamingTrend, EA deep dive) — https://insider-gaming.com/madden-26-review-a-mixed-bag-of-results/ ; https://gamingtrend.com/reviews/ea-sports-madden-nfl-26-review-a-top-5-draft-pick/ ; https://forums.ea.com/blog/madden-nfl-game-info-hub-en/madden-nfl-26---franchise-deep-dive/12299849
33. EA CFB 26 Dynasty upgrades — https://www.ea.com/games/ea-sports-college-football/college-football-26/tips-and-tricks-hub/cfb26-dynasty-transfer-portal-upgrades
34. FM26 instant result coverage — https://www.inkl.com/news/football-manager-26-adds-instant-result-option-for-matches ; https://www.videogamer.com/?p=1173555
35. Way Too Many Games FM26 review — https://waytoomany.games/2025/11/10/review-football-manager-26
36. EA forums Madden SuperSim / highlights requests — https://forums.ea.com/discussions/madden-nfl-26-bug-reports-en/madden-franchise-slowsim---after-halftime-bug/12532925 ; https://forums.ea.com/discussions/madden-nfl-25-general-discussion-en/re-feature-requests-for-madden-26/8814868
37. Game Informer Madden 27 review — https://www.gameinformer.com/review/madden-nfl-27/third-and-long
38. OOTP 25 pre-game / aesthetics forum threads — https://forums.ootpdevelopments.com/showthread.php?p=5086421 ; https://forums.ootpdevelopments.com/showthread.php?p=5087870
39. sortitoutsi FM27 AMA (End-of-Season Reports out) — https://sortitoutsi.net/content/77801/fm27-what-we-learned-from-chris-ama
40. Operation Sports FM26 26.1.2 navigation patch — https://www.operationsports.com/fm-26-26-1-2-patch-brings-navigation-enhancements-and-stability-fixes
41. NBA 2K trade finder / trading block guides — https://www.wepc.com/gaming/nba-2k24-trade/ ; https://sportskeeda.com/basketball/news-nba-2k22-myleague-how-trade-players-team
42. EA forums Madden UI requests (compare FA vs roster, trade finder) — https://forums.ea.com/discussions/madden-nfl-26-general-discussion-en/ui-feature-request-for-franchise-mode/12448682 ; https://forums.ea.com/discussions/madden-nfl-26-franchise-en/more-player-details-in-various-screens/12677915
43. OOTP forums draft/scouting UI — https://forums.ootpdevelopments.com/showthread.php?p=5179665 ; https://forums.ootpdevelopments.com/showthread.php?p=3933316
44. Passion4FM shortlists, views and filters — https://www.passion4fm.com/football-manager/shortlists/
45. FM Scout search / shortlist pages — https://www.fmscout.com/search_shortlist.htm ; https://www.fmscout.com/search_players.htm
46. Fan comparison tools — https://www.footballmanagerblog.org/database/fm27/players/compare
