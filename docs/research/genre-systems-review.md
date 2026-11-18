# Broad genre research: gaps and holes against 00-systems

_2026-11-18. Baseline: `E:\football\docs\design\00-systems.md` (cited as §N). This report leaves out items from `docs/research/management-feature-gaps.md` (2026-11-15) unless 00 still lacks them; where it repeats one, it says "(repeat: 00 still lacks)". Football Manager is mentioned only in passing._

## Evidence key

- No tag: the page was fetched and read.
- **(snippet)**: the claim was seen only in a search-engine summary because the site blocked fetching (Reddit, Operation Sports, EA forums, OOTP forums, Paradox forums, Prima). Treat these as lower confidence.
- **(unverified)**: no source could confirm it.
- Forum items reflect a handful of posters, not a measured consensus.

## Status key

- **HAVE**: 00 covers it.
- **PARTIAL-HOLE**: 00 covers part of it; the missing part is named.
- **MISSING**: 00 has nothing for it.
- **Fit**: how well it suits a realistic pro-football front office (good / ok / poor).

---

## 1. Systems found, grouped by 00 section

### §1 League and world

**1.1 Scheduled-events timeline and editor.** Dated league changes such as expansion, contraction, realignment and award changes. The editor checks that a change doesn't break later events.
- Game: ZenGM (Oct 2026). https://zengm.com/blog/2026/10/scheduled-events-editor/
- Status: **PARTIAL-HOLE**. Expansion and crises are "Later" in §1, and there is no timeline that would carry them.
- Fit: good. It is a cheap backbone for expansion, cap spikes and CBA events.

**1.2 League arcs with phases and catalysts.** Each phase changes the rules. Catalyst actions push the arc toward its next phase. Players report arcs stalling when no one can trigger a catalyst.
- Game: CK3 Struggles. Dev diary 94 (snippet): https://admin-forum.paradoxplaza.com/forum/developer-diary/crusader-kings-3-dev-diary-94-anatomy-of-a-struggle.1522115
- Football translation: CBA expiry → negotiation → lockout risk → settlement. Each phase changes cap growth or practice limits.
- Status: **PARTIAL-HOLE**. "League crises" are Later in §1, with no mechanism.
- Fit: good. **No 2025–26 sim we found models CBA bargaining or lockouts.** The only hit was a fan browser game: https://mlb-strike-sim-2qv.pages.dev/learn/mlb-lockout-2027

**1.3 Owner votes with swing delegates and deals.** Votes are For, Against or Hesitant. You negotiate deals for support, and breaking a deal costs reputation with that faction.
- Game: Frostpunk 2 council. https://www.digitaltrends.com/gaming/frostpunk-2-best-laws-council-guide
- Also: NBA 2K27 lets you vote on unlimited offseason rule proposals. https://newsroom.2k.com/news/nbar-2k27-mynba-answers-the-community-with-a-back-to-basics-franchise-overhaul-and-modern-cba-rules
- Status: **PARTIAL-HOLE**. Committee votes are "later" (⚠ C7) and have no mechanism.
- Fit: good. Use a 24-of-32 threshold, show AI owners' leanings, and let you trade vote support.

**1.4 Era-based cap growth and finances.**
- Game: NBA 2K26. https://nba.2k.com/2k26/courtside-report/mynba/
- Status: **PARTIAL-HOLE**. The cap rises with revenue, but nothing covers TV-deal spikes.
- Fit: good.

**1.5 Draft-order and anti-tank rule options** (e.g. carry-over lottery allocation).
- Game: ZenGM changelog, 2026-02-19. https://zengm.com/changelog/
- Status: **MISSING** as a rules setting.
- Fit: ok. The pro default is straight reverse order.

**1.6 Promotion and relegation tiers.**
- Game: Axis Football 2026. https://store.steampowered.com/app/3219190
- Status: **MISSING** (repeat).
- Fit: poor for a realistic league.

**1.7 Talent-pool strength settings** for draft and free-agent pools.
- Game: Axis Football 2026. https://store.steampowered.com/app/3219190
- Status: **PARTIAL-HOLE**. Class-strength swings exist (§6) but aren't a setting.
- Fit: ok.

### §2 Calendar

**2.1 Pro days, all-star or bowl week, private workouts and visits** as fog-reducing actions.
- Seen in: requests on TheGamer (https://www.thegamer.com/madden-5-problems-franchise-mode-features-need-return/) and WhatCulture (https://whatculture.com/gaming/madden-21-10-ways-ea-can-improve-franchise-mode).
- Status: **PARTIAL-HOLE**. Only the combine is a calendar stop.
- Fit: good.

**2.2 Standings-driven AI trade timing.** Sellers and buyers emerge as the season goes on. OOTP 27 toned down a burst of early-season AI trades.
- Sources: Madden 27 franchise page, https://www.ea.com/games/madden-nfl/news/madden-27-franchise-mode ; OOTP forums (snippet), https://forums.ootpdevelopments.com/showthread.php?p=5217305
- Status: **PARTIAL-HOLE**. 00 has the deadline but no seasonal trade-activity model.
- Fit: good.

### §5 Growth, aging, retirement

**5.1 Projections.** Projected ratings and stat lines one to three years out (current, future, peak). OOTP players build external spreadsheets and Python tools to get them.
- Source (snippet): https://forums.ootpdevelopments.com/showthread.php?p=5174486
- Status: **PARTIAL-HOLE**. 00 has trend words and a potential band. Doc 09 mentions a "peak and decline projection" on the player page, but 00 does not.
- Fit: good, as long as projections are fogged through your staff.

**5.2 Offseason development programmes with a chance of failure, midterm reports and progress bars.**
- Game: OOTP 25/26 Development Lab. https://www.ootpdevelopments.com/?p=36695
- Status: **PARTIAL-HOLE**. The §10 programme has no feedback during the programme and no chance of failure.
- Fit: good.

**5.3 Retired players become coaches and scouts.**
- Game: PCM 26. https://store.steampowered.com/app/3936530/Pro_Cycling_Manager_26/
- Status: **PARTIAL-HOLE** (repeat). It is "Keep" in 02 #23 and N6 but appears in neither §5 nor §7.
- Fit: good.

**5.4 Talk a player out of retirement / un-retirement events.** Game Informer's best moment in Madden 27 was persuading a player to keep playing.
- Source: https://www.gameinformer.com/review/madden-nfl-27/third-and-long
- Status: **PARTIAL-HOLE**. 00 has a retirement announcement but no response to it.
- Fit: good.

### §6 Personality, preferences, prospects

**6.1 Relatives and family lines.** In ZenGM about 2% of new players are sons of former players and 2% are brothers. 2K27's Legacy mode runs a 100-year family tree.
- Sources: https://zengm.com/blog/2018/05/relatives-fathers-sons-and-brothers/ ; 2K27 newsroom (above)
- Status: **MISSING** (repeat: 00 still lacks).
- Fit: good, and cheap.

**6.2 Named likes and dislikes ("won't play with X").** In JA3 a disliked teammate costs morale and can make a merc ask for more money or refuse to join. In JA2 a merc with a hated teammate won't extend unless a liked one is present.
- Sources: https://commonsensegamer.com/jagged-alliance-3-merc-relationships-and-affinities-full-guide/ ; JA2 FAQ (snippet), https://www.scribd.com/document/48520052/JA2-FAQ
- Status: **PARTIAL-HOLE**. "Playing with friends" is a preference, but there are no named dislikes and no "stays only if X stays".
- Fit: good.

**6.3 Per-prospect stories and backgrounds.** Players complain of scouting "lacking compelling prospect storylines".
- Sources: TheGamer (above); EA forums (snippet), https://forums.ea.com/discussions/madden-nfl-26-franchise-en/franchise-mode-suggestions/13363877
- Status: **PARTIAL-HOLE**. We have scout notes and hidden prospect types, but no bio, interview anecdotes or character-flag stories.
- Fit: good.

**6.4 A linked, simulated college league that feeds draft classes.**
- Game: Draft Day Sports College ↔ Pro (snippet). https://wolverinestudios.com/games/draft-day-sports-pro-football
- Status: **PARTIAL-HOLE**. We have no college seasons or stats. College stats are a classic way to mislead scouts.
- Fit: ok, but costly.

### §7 Staff and coaches

**7.1 Staff mood model with inputs and effects.** In F1 Manager 2024, pay, results, facilities and the calibre of hires drive staff mentality, which affects development and contract patience. One review called it "more bark than bite" (snippet).
- Sources: https://traxion.gg/f1-manager-2024s-mentality-system-set-to-shake-up-staff-relationships/ ; review (snippet), https://www.thexboxhub.com/f1-manager-2024-review/
- Status: **PARTIAL-HOLE**. Coaches have preferences and burnout, but no mood inputs or effects outside burnout.
- Fit: good, but only if the effects are visible.

**7.2 Staff training, promotion and raise loop.** In Two Point Hospital, training takes the staff member off duty. Promotion brings a raise request. Ignored requests lead to "threaten to resign within 90 days".
- Sources: https://www.gamewatcher.com/two-point-hospital-staff-training ; https://www.ludo.guide/guide/two-point-hospital/staff-happiness-staff-threats
- Football translation: offseason clinics (the coach is away during OTAs) or in-house mentoring (costs workload); "ready for promotion" pay requests.
- Status: **PARTIAL-HOLE**. Coach growth is passive only.
- Fit: good.

**7.3 Staff salary curve.** In EU4 an advisor's monthly salary scales with skill as 1/4/9/16/25, and older advisors cost less to hire.
- Source (snippet): https://www.fandomspot.com/eu4-advisors/
- Status: **PARTIAL-HOLE**. 00 never says how coaches are priced.
- Fit: ok.

**7.4 Coordinator job security / hot seat.**
- Game: Madden 26. https://www.ea.com/games/madden-nfl/madden-nfl-26/news/madden-26-gridiron-notes-franchise-deep-dive
- Status: **PARTIAL-HOLE**. Doc 09 has hot-seat flags; 00 has none.
- Fit: ok. Skip Madden's goals-and-XP layer.

**7.5 League-wide staff rankings and an alumni "factory" ranking.**
- Game: FHM 12. https://store.steampowered.com/app/3739670
- Status: **MISSING** (repeat).
- Fit: good. It feeds team identity ("QB factory").

**7.6 Minor support posts** (sports psychologist, nutritionist, player-engagement director, chaplain). Each has one rating and a small mood or culture effect.
- Analogue: CK3 court positions (snippet). https://primagames.com/gaming/crusader-kings-3-royal-court-positions-guide
- Status: **PARTIAL-HOLE**.
- Fit: ok. Watch the screen count.

**7.7 Coach inflow model.** In FM24 long saves the staff pool shrinks and is filled with generated filler (snippet).
- Source: https://community.sports-interactive.com/bugtracker/football-manager-2024-early-access-bugs-tracker/all-other-issues/crazy-lack-of-players-retiring-as-staff-and-the-option-to-send-players-on-coaching-courses-dissappears-in-longer-term-saves-r22151
- Status: **MISSING**. 00 says nothing about where new coaches come from (retired players, college ranks).
- Fit: good. It is a long-save requirement.

### §8 Scouting

**8.1 Scouting as busywork.** CFB 26 hour-assignment is called "a repetitive, mindless clicking chore… over an hour every single season" (snippet). Madden 27 scouting is "very monotonous".
- Sources: https://forums.ea.com/discussions/college-football-26-dynasty-en/dynasty-feedback--observations-long/12365197 (snippet); https://realsport101.com/article/madden-27-review-a-step-forward-for-franchise-mode-but-gameplay-still-fumbles
- Status: **HAVE** by design (scouts and budget, no per-prospect points). Keep it that way.

**8.2 Scouted outputs that lose their spread.** A Madden 25–26 bug showed every fully scouted prospect as "Top 5" (snippet).
- Source: https://forums.ea.com/discussions/madden-nfl-26-franchise-en/scouting-bug/12850531
- Status: **HAVE** in principle (verdicts, bands). Add a test that verdict distributions stay spread.

**8.3 Hard-mode trade screen with no "make this work" or AI hints.**
- Game: OOTP 24. https://manuals.ootpdevelopments.com/index.php?man=ootp24
- Status: **PARTIAL-HOLE**. The §11 difficulty settings don't touch information aids.
- Fit: ok.

### §9 Health

**9.1 Transacting injured players:** injury settlements, waived/injured status, trading injured players (snippet).
- Source: https://forums.ea.com/discussions/madden-nfl-26-bug-reports-en/cut-or-trade-injured-players/13117167
- Status: **PARTIAL-HOLE**. 00 doesn't state these rules (they may be in 03).
- Fit: good.

**9.2 Injury mix realism.** Madden 26 had too few long-term injuries, mostly to linemen, and almost all in simmed games (snippet).
- Source: https://www.inkl.com/news/how-frequent-are-injuries-in-madden-26-franchise-mode
- Status: **HAVE** (one sim). Add distribution targets for injuries by position and severity to the soak tests.

### §10 Practice

**10.1 Game priority levels and season planning.** PCM 26 has four race-priority levels and generates a season plan at the start.
- Source: https://store.steampowered.com/app/3936530/Pro_Cycling_Manager_26/
- Status: **MISSING** (repeat). It matters for resting starters late in the season, the preseason, and which games to play by hand.
- Fit: ok.

**10.2 Practice fights.** In RimWorld an insult has a 4% chance of starting a fight, rising sharply as opinion falls. Fights cause minor injuries, and the pair either bond (+38 opinion) or deepen the rift (−22) for 20 days.
- Source: https://rimworldwiki.com/wiki/Social_fight
- Football translation: on padded and shells days, rival pairs can scuffle → small injury risk, bond or grudge, possible leak, discipline.
- Status: **MISSING**.
- Fit: good.

### §11 Strategy and game day

**11.1 Win-probability graph and power rankings that set point spreads.**
- Game: FOF 9. https://store.steampowered.com/app/2633170
- Status: **MISSING**. It is also the natural tool for judging the head coach's 4th-down and challenge calls.
- Fit: good.

**11.2 Advanced stats catalogue.** FOF 9 has 190 individual and 143 team categories (air yards, YAC, red zone and more). FBGM added OL and block-win stats.
- Sources: https://store.steampowered.com/app/2633170 ; https://zengm.com/changelog/
- Status: **PARTIAL-HOLE**. 00 has per-play grades but defines no stats set. The physics sim can produce pressure rate, separation and EPA-style stats.
- Fit: good.

**11.3 AI teams adapt their playbook to their personnel** after losing a key QB, RB, WR or TE. EA also said "playbooks have had too much influence on sim outcomes".
- Source: Madden 27 franchise page (above)
- Status: **PARTIAL-HOLE**. In 00 the scheme follows the play-caller only, and personnel never shifts it.
- Fit: good.

**11.4 Unit cohesion.** FOF 9 rewards position groups that have played together, especially offensive lines. NBA 2K27 forms Dynamic Duo and Big 3 pairs from friendship.
- Sources: https://store.steampowered.com/app/2633170 ; 2K27 newsroom (above)
- Status: **PARTIAL-HOLE**. §12 chemistry is mood and team-wide. There is no on-field cohesion for the OL, QB–WR or QB–OC.
- Fit: good.

**11.5 Custom play and playbook designer.**
- Game: DDS Pro Football 2025. https://store.steampowered.com/app/3323590
- Status: **PARTIAL-HOLE**. 00 has only a stock playbook. The designer is in 04 (later) but not in 00.
- Fit: good.

**11.6 Auto-stop at key moments** (3rd down, red zone, two-minute drill). Users want to call plays only in the moments that matter (snippet). This is our suggestion, building on the earlier "key drives" item.
- Sources (snippet): https://forums.ea.com/discussions/madden-nfl-25-general-discussion-en/please-add-a-ncaa14-style-coach-mode/8857119 ; https://www.operationsports.com/2550-2
- Status: **PARTIAL-HOLE**. §11 allows jumping in at any snap, but has no automatic stop rule.
- Fit: good.

### §12 Locker room and story

**12.1 Player-to-player opinions and grudges.** In Dwarf Fortress, grudges form more readily between opposite personalities and needn't be mutual.
- Source: https://dwarffortresswiki.org/index.php/Grudge
- Status: **MISSING**. 00 has group mood spread but no pairwise relationships.
- Fit: good.

**12.2 Collective action: factions with an ultimatum.** In CK3 a faction gathers members until it reaches 80% of the liege's strength. Discontent then builds, and at 100% it sends an ultimatum.
- Source: https://www.gamewatcher.com/crusader-kings-3-faction
- Football translation: unhappy players pool influence around one cause ("pay the star", "keep the coach") → public statement, group sick-out from voluntary work, or mass trade-request leak.
- Status: **PARTIAL-HOLE**. Boiling points are per player only.
- Fit: good.

**12.3 Memories that events cite.** CK3 memories record what happened, when and with whom, and events reference them. Relationship tooltips show how a relationship started.
- Source: https://devtrackers.gg/crusader-kings/p/2a45f27a-dev-diary-105-1-7-bastion-update
- Status: **PARTIAL-HOLE**. 00's mood reasons fade, and there is no permanent memory record that agents, players and AI GMs quote back ("you cut him the day after surgery").
- Fit: good.

**12.4 Break tiers, personal thresholds and catharsis.** RimWorld has minor, major and extreme breaks at 35%, 20% and 5% mood, shifted by traits. A break is followed by a +40 "Catharsis" thought for 3 days.
- Source: https://rimworldwiki.com/wiki/Mental_break
- Status: **PARTIAL-HOLE**. 00's boiling point has no severity tiers, no per-person threshold and no relief after an event.
- Fit: good.

**12.5 Positive events for happy players ("inspirations").** In RimWorld only pawns above 50% mood can get one, and higher mood brings them faster.
- Source: https://rimworldwiki.com/wiki/Inspiration
- Football translation: film-room breakthrough, helps recruit a free-agent friend, a leader moment.
- Status: **PARTIAL-HOLE**. Happy is only +1 in 00. Mood has almost no upside.
- Fit: good.

**12.6 Constituency clout.** In Victoria 3, interest groups have clout (Powerful, Influential, Marginalized) and their traits switch on when they are happy or angry. A powerful group's effects are amplified; a marginalized group's do nothing.
- Source: https://www.gamewatcher.com/news/victoria-3-dev-diary-6-interest-groups-political-parties
- Status: **PARTIAL-HOLE**. 00's approval groups (§12) have labels and trends but no weighting and no effects that trigger at thresholds.
- Fit: good.

**12.7 Team-wide tension meter.** Faction fervour feeds city Tension, which leads to unrest.
- Game: Frostpunk 2 (snippet). https://twinfinite.net/guides/frostpunk-2-tension-explained-how-to-decrease-tension-what-it-does/
- Status: **PARTIAL-HOLE**. 00 has buy-in (support for you) but no "the room is fraying" state.
- Fit: ok. It overlaps 12.2.

**12.8 "Prove them wrong" respect.** In FM, overriding a player's objection and then winning earns respect. Newcomers form their own group first.
- Source: https://gameinformer.com/b/features/archive/2017/11/06/the-sports-desk-inside-the-dynamics-of-football-manager-2018.aspx
- Status: **PARTIAL-HOLE**. 00 doesn't track decisions made against staff or leader objections.
- Fit: good.

**12.9 Holdout escalates to a public trade demand,** with other teams making offers. CPU teams generate these situations too.
- Source: Madden 27 franchise page (above)
- Status: **PARTIAL-HOLE**. 00 has holdouts but no next stage.
- Fit: good.

**12.10 Chained, data-driven storylines.** OOTP's Storyline Engine chains articles into "trees" spanning days to years, with interactive endings, moddable XML, and an off switch.
- Source: https://www.ootpdevelopments.com/newsletters/nl0094/
- Status: **PARTIAL-HOLE**. 00 doesn't specify an event content format, chaining or modding.
- Fit: good.

**12.11 Rule-database event selection.** Pick the most specific matching line, with generic fallbacks.
- Source: Valve / Elan Ruskin, GDC 2012, https://www.blog.radiator.debacle.us/2012/07/rule-databases-for-contextual-narrative.html
- Status: **PARTIAL-HOLE**. This is an authoring model for the storyteller, news, press questions and agent dialogue.
- Fit: good.

**12.12 Storylet salience testing.** Emily Short: salience weights are "almost always a trial and error process", so test with many randomised runs.
- Source: https://emshort.blog/2016/04/12/beyond-branching-quality-based-and-salience-based-narrative-structures/
- Status: **MISSING**. Use the fast multi-season sim as a story-coverage harness.
- Fit: good.

**12.13 Favours owed to you (the reverse of promises).** CK3 hooks are weak (one use) or strong (reusable). A character on a strong hook can't join a faction against you.
- Sources: Prima (snippet), https://primagames.com/gaming/crusader-kings-3-intrigue-schemes-hooks-secrets ; https://www.gamewatcher.com/crusader-kings-3-faction
- Football translation: an agent owes you for taking a problem client → his client gives "first look" or skips a holdout.
- Status: **MISSING**. 00 tracks only what you owe others.
- Fit: good. Avoid blackmail framing.

**12.14 Post-game credit choice.** After each game in Retro Bowl you praise the fans or the team. A coordinator trait stops a toxic player's morale spreading.
- Source: https://gamingonphone.com/guides/retro-bowl-the-complete-seasons-mode-guide-and-tips
- Status: **PARTIAL-HOLE**.
- Fit: ok. It could be a one-click line on the Monday recap.

### §13 Building the roster

**13.1 Market-clearing contract demands.** ZenGM runs a mock free agency repeatedly. Players who go unsigned lower their asks, contested players raise theirs, and a deep class in a cap-tight year drives asks down.
- Source: https://zengm.com/blog/2020/08/smarter-contract-generation/
- Status: **PARTIAL-HOLE**. 00 has "performance drives asks" but no supply and demand.
- Fit: good.

**13.2 Draft-pick value from a simulated projection of the season.** It covers the rest of the current season and the range of slots a pick could land in. ZenGM also fixed an exploit: pick value is now computed from the team's strength after the trade.
- Sources: https://zengm.com/blog/2026/10/draft-pick-trade-value/ ; https://zengm.com/blog/2023/01/ai-draft-pick-valuation/
- Status: **PARTIAL-HOLE**. 00 never says how picks are valued. Conditional picks ("any condition") make this urgent.
- Fit: good.

**13.3 Trade Finder: shop a player to every team.** A guide warns that 2K's version uses "simple overall ratings".
- Sources: https://nba2k.fandom.com/wiki/Front_Office ; https://www.wepc.com/gaming/nba-2k24-trade/
- Status: **PARTIAL-HOLE**. 00 has a "For sale" tag and an AI-offers system, but no action to shop a player on demand.
- Fit: good.

**13.4 Multi-team trades.** 2K27 allows up to 4 teams and 9 assets.
- Source: 2K27 newsroom (above)
- Status: **MISSING**.
- Fit: ok. Three-team trades are rare in the pro game.

**13.5 Contract instruments.** Madden 27 has void years, no-trade clauses, guarantees, custom structures, extending with years left, and rumours of players "willing to restructure".
- Source: Madden 27 franchise page (above)
- Status: **PARTIAL-HOLE**. Restructures and guarantees are in 03 and 09, and option bonuses and NTCs in 09, but none of them reach 00.
- Fit: good.

**13.6 "Risk of leaving" view and a last-chance list.**
- Game: CFB 27. https://www.ea.com/games/ea-sports-college-football/college-football-27/news/college-football-27-dynasty
- Also: ZenGM shows the **probability he re-signs** on the roster. https://zengm.com/blog/2020/09/player-mood/
- Status: **MISSING** (repeat: 00 still lacks).
- Fit: good. It can be fogged.

**13.7 Withdraw-and-re-enter negotiation reset.** Madden 27 patched this exploit: withdrawing an offer now cuts interest and patience, and the player may refuse to talk.
- Source: https://www.ea.com/games/madden-nfl/madden-nfl-27/news/madden-nfl-27-title-update-september-16
- Status: **PARTIAL-HOLE**. 00 has anchoring and credibility but no patience or walk-away rule.
- Fit: good.

**13.8 Depth chart preserves manual choices.** Madden reset the depth chart on roster moves and later added an auto-reorder toggle (snippet).
- Source: https://forums.ea.com/discussions/madden-nfl-franchise-discussion-en/madden-23---franchise-mode-update/8936969
- Status: **PARTIAL-HOLE**. 00 says "auto-filled", with no lock rule.
- Fit: good.

**13.9 AI roster hygiene pass.** The Madden 27 patch made AI teams target several players at a need, recheck needs hourly, stop once a need is filled, and cut overpaid low performers at the start of the offseason.
- Source: Madden 27 Sept 16 update (above)
- Status: **PARTIAL-HOLE** (repeat area). The specific routine isn't in 00.

**13.10 Trade news that explains AI–AI trades.**
- Game: FHM 12. https://store.steampowered.com/app/3739670
- Status: **PARTIAL-HOLE**. Why? covers only your own numbers.
- Fit: good. It makes AI GM personalities readable.

### §14 Owner, money, fans

**14.1 Owner grace period, capped components and a trajectory chart.** In ZenGM, wins, playoffs and finances are each capped at +1, finances can fall to −3, you're fired below −1, and you get 2 grace years.
- Source: https://zengm.com/blog/2019/09/owner-messages-revamp/
- Status: **PARTIAL-HOLE**. 00 has no honeymoon and no component breakdown, which risks one area masking another.
- Fit: good.

**14.2 Firm vs stretch goals, rising standards, renegotiating goals.**
- CFB 27: school demeanour (patient, balanced, reactionary); goals mix firm and stretch; standards rise as you improve. Source: CFB 27 page (above).
- OOTP: you can ask the owner for a different goal. https://manuals.ootpdevelopments.com/index.php?man=ootp24&page=ownership
- Status: **PARTIAL-HOLE**.
- Fit: good.

**14.3 Expectations that ratchet.** Game Dev Tycoon scores reviews against your own past, without telling you. One designer argues hiding this makes the game feel unfair.
- Source: https://dshen6.github.io/posts/clarity-in-game-dev-tycoon
- Status: **PARTIAL-HOLE**. 00 doesn't say how the fan and owner expectation baseline is set. Show it in Why?.
- Fit: good.

**14.4 Situations with deadlines.** Victoria 3 journal entries track goals or disasters with progress bars and timers (snippet).
- Source: https://forum.paradoxplaza.com/forum/developer-diary/victoria-3-dev-diary-31-journal-entries.1508059/post-28039462
- Football translation: "QB prime window: 2 seasons", "Lease expires in 3 years", "Cap crunch next March".
- Status: **PARTIAL-HOLE**. 00 has season goals and no multi-season arcs.
- Fit: good.

**14.5 Suggested-vs-actual spending benchmark,** with automatic modes.
- Game: CFB 27. Source above.
- Status: **PARTIAL-HOLE**.
- Fit: ok.

**14.6 Your own job market and life after being fired.**
- CFB 27: express interest in up to 6 jobs, each lowering stability. Source above.
- CK3 Roads to Power: a landless "between jobs" mode (snippet). https://www.paradoxinteractive.com/media/press-releases/press-release/chart-new-royal-paths-in-roads-to-power
- Status: **PARTIAL-HOLE** (repeat: 00 still lacks). It is "Keep" in 02 #25, but 00 says only "fired".
- Fit: good.

### §15 Front office interface

**15.1 Compare more than two players,** with best and worst highlighted and shortcuts (top 5 award candidates, prospects, free agents).
- Game: ZenGM. https://zengm.com/blog/2024/03/compare-players/
- Status: **PARTIAL-HOLE**. 00 caps compare at 2.
- Fit: good.

**15.2 Filters and sorts persist across screens.** A FOF 9 Steam thread complains filters reset when you go back.
- Source: https://steamcommunity.com/app/2633170/discussions/0/4032473436328480481
- Status: **PARTIAL-HOLE**. Not stated in 00.
- Fit: good.

**15.3 Transactions log and news wire.** Madden 27's log misreported extensions and restructures until patched.
- Source: Madden 27 Sept 16 update (above)
- Status: **MISSING** in 00.
- Fit: good.

**15.4 Draft-room pick tracker and reaction layer.** Madden 27 hides earlier picks until the draft ends, and its draft is "bland".
- Sources: https://finalboss.io/madden-nfl-27-review-better-passing-deep-franchise-familiar-friction ; realsport101 review (above)
- Status: **PARTIAL-HOLE**.
- Fit: good.

**15.5 Spectator mode (the AI runs every team) and challenge toggles** (no draft, no free agents, no trades, no visible ratings).
- Sources: https://zengm.com/blog/2020/08/spectator-mode/ ; https://zengm.com/blog/2020/06/league-creation-options/ (title seen in search)
- Status: **PARTIAL-HOLE**.
- Fit: ok.

**15.6 Two quick-sim tiers:** instant result vs full engine without visuals.
- Game: PCM 26. https://store.steampowered.com/app/3936530/Pro_Cycling_Manager_26/
- Status: **PARTIAL-HOLE**.
- Fit: ok. Note that the fast tier must not use dumber valuation (see anti-patterns).

**15.7 In-game help and onboarding.**
- Game: FHM 12. https://store.steampowered.com/app/3739670
- Status: **PARTIAL-HOLE**. Why? explains numbers, not systems.
- Fit: good.

**15.8 Save data retention.** OOTP almanac data grows about 425 MB a year in a 64-team league, and keeping every box score slows saves "considerably" (snippet).
- Source: https://forums.ootpdevelopments.com/showthread.php?p=2239409
- Status: **MISSING**. 00 has no retention policy.
- Fit: good.

### New areas (no section fits)

**N1 League almanac, Hall of Fame voting, award races, record book, milestones, retired numbers, banners, jersey numbers.**
- Sources: https://zengm.com/blog/2026/09/extremely-customizable-awards/ ; FOF 9 (40+ record categories), https://store.steampowered.com/app/2633170 ; 2K26 banners, https://nba.2k.com/2k26/courtside-report/mynba/
- Status: **PARTIAL-HOLE** (repeat: 00 still lacks). §1 ships set history and §2 has "awards", but the ongoing almanac, Hall of Fame and records are in 02, 08 and 09 only.
- Fit: good.

**N2 Your career record / résumé.**
- Sources: 2K26 GM Legacy menu (above); ZenGM team history filtered to the seasons you controlled, https://zengm.com/changelog/ (2026-10-30)
- Status: **MISSING**.
- Fit: good.

**N3 Named memorabilia with provenance** (record game balls, a legend's jersey).
- Analogue: Dwarf Fortress artifacts. https://dwarffortresswiki.org/index.php/Artifact
- Status: **MISSING**.
- Fit: ok. It is flavour.

**N4 Multiplayer.**
- Madden multi-user franchise (above); OOTP online leagues, https://manuals.ootpdevelopments.com/index.php?man=ootp24&page=ootpb_online_leagues ; ZenGM hot-seat multi-team.
- Status: **MISSING** in 00 (08 has multi-team under Commissioner, stage 7).
- Fit: ok. Hot-seat is cheap; online is costly. FOF 9 sells as single-player only.

---

## 2. Ranked shortlist: most valuable MISSING or HOLE items

Value and effort are rough judgements, not measured demand.

**1. Player-to-player relationships and memories** (12.1, 12.3, 6.2)
- Why: the critique of Levine's Passions says relationship bars "don't have a memory", and that player-to-NPC ties turn out to be the most boring ones (https://www.gamedeveloper.com/design/stepped-on-a-narrative-lego). JA3 and CK3 show these ties driving refusals and stories.
- Design note: one relationship store feeds "won't sign while X is here", grudges and practice fights.
- Value: Very high. Effort: Medium.

**2. AI valuation correctness** (13.1, 13.2, plus conditional picks at fog probability)
- Why: trade and cap AI is the top credibility killer, and ZenGM documents specific pick-valuation exploits.
- Value: Very high. Effort: Medium.

**3. Long-save health targets in the soak tests** (§3 below)
- What: league rating distribution, age pyramid, stat calibration, injury mix, coach inflow, data retention.
- Why: talent inflation (CFB 27, https://www.ea.com/games/ea-sports-college-football/college-football-27/news/follow-up-and-title-update-july-16th-2026), deflation (OOTP, snippet), and Madden "cap hell" all appear by years 3–5.
- Value: Very high. Effort: Low–Medium.

**4. Collective locker-room action, tiered breaks and positive events** (12.2, 12.4, 12.5, 12.9)
- Why: Game Informer found Madden 27 "still doesn't capture the drama". Today our mood system has only downside, and events come from one player at a time.
- Value: High. Effort: Medium.

**5. Owner model completion** (14.1–14.3)
- What: grace period, capped components, firm vs stretch goals, an expectation baseline you can see.
- Why: it removes "gotcha" firings and the OOTP habit of switching firing off.
- Value: High. Effort: Low.

**6. Your career: job market, life after firing, résumé** (14.6, N2)
- Why: players asked for it, and 02 #25 already says "Keep", so 00 is simply missing it.
- Value: High. Effort: Medium.

**7. Almanac, Hall of Fame, record book, transactions log, news wire** (N1, 15.3, 13.10)
- Why: this is the "high score" of a fictional league, and it makes AI behaviour readable.
- Value: High. Effort: Medium.

**8. Analysis tools** (5.1, 11.1, 11.2, 15.1, 13.3, 13.6)
- What: projections, win probability, a stats catalogue, multi-player compare, shopping a player, re-sign odds.
- Why: OOTP users build these tools outside the game, and FOF's audience buys the game for the stats.
- Value: High. Effort: Medium.

**9. League arcs on an event timeline: CBA, lockout, TV-deal cap spike, votes with deals** (1.1–1.4)
- Why: no current sim does it, it gives late saves new problems, and it carries committee votes.
- Value: Med–High. Effort: Medium–High.

**10. Staff loop** (7.1, 7.2, 7.3, 7.7)
- What: staff mood with visible effects, training clinics, raise and resign pressure, a priced market, coach inflow.
- Value: Medium. Effort: Medium.

**11. On-field cohesion and personnel-driven scheme adaptation** (11.3, 11.4)
- Value: Medium–High. Effort: Medium (it touches the sim boundary).

**12. Favours owed to you** (12.13)
- Value: Medium. Effort: Low–Medium.

---

## 3. Holes inside our existing systems

These come from patterns across the games above, even where no single game names them.

**H1 Mood has almost no upside.**
- Happy is +1 and Content is 0, while the downside runs to −10 with loafing (§12).
- Players will treat morale purely as damage control. ZenGM warns mood should not need micromanaging (https://zengm.com/blog/2020/09/player-mood/).
- Fix: add inspirations (12.5) or management-side perks for happy players. Do not add on-field buffs.

**H2 Promises and credibility run one way.**
- We track what you owe but not what others owe you (12.13), and nothing remembers *why* someone distrusts you beyond fading reasons (12.3).
- Long-term consequences fade too evenly.

**H3 The boiling point is personal and flat.**
- There are no severity tiers, no per-person threshold, and no relief after an event.
- RimWorld's catharsis (https://rimworldwiki.com/wiki/Mental_break) exists to stop the same pawn breaking every week. Without it, our storyteller risks re-firing the same player.

**H4 Asking prices have no market.**
- "Performance drives asks" plus anchoring will inflate if nothing pulls down unsigned players' asks.
- Madden 27's patch notes name a compounding salary-cap multiplier as a cause of CPU cap trouble (https://www.ea.com/games/madden-nfl/madden-nfl-27/news/madden-nfl-27-title-update-september-16).
- Fix: anchor asks to % of the current cap, never compound them, and clear the market (13.1).

**H5 Conditional picks with "any condition" are an exploit surface.**
- The FM "naive AI" exploit was a set of transfer terms the AI always accepted (PC Gamer, header only; the exact terms are unverified): https://www.pcgamer.com/football-manager-players-are-exploiting-a-bug-in-its-naive-ai-to-buy-the-best-players-in-history-for-less-than-1-of-their-value
- The AI must price each condition at its fog-based probability, and value picks using the team's strength after the trade (https://zengm.com/blog/2023/01/ai-draft-pick-valuation/).

**H6 No quantity-for-quality guard.**
- 00's value formula doesn't say that roster spots cost something, so two 70s could still buy an 85.
- Madden players called lopsided quantity trades "fairly common knowledge" (snippet): https://madden-school.com/5-crazy-trades-that-the-cpu-accepts-in-madden-21-franchise-mode

**H7 Negotiation has no patience.**
- Without a walk-away rule, you can withdraw and re-offer forever (13.7).

**H8 AI valuation must never read the listed position or the headline overall.**
- Changing a position to change trade value is a known Madden exploit (snippet): https://madden.fandom.com/wiki/Trade
- 00 is mostly safe, because the overall is per role and display only. Make the rule explicit.

**H9 Soak tests have no stated targets.**
- 00 mentions soak tests but names no metrics.
- Suggested targets:
  - 90+ players per position over 30 years
  - league age pyramid
  - QB yardage and sack distributions vs real data
  - injury mix
  - scheme diversity, since FM managers reportedly converge on one formation (unverified)
  - coach pool size
  - AI cap health
  - share of rookies who get snaps (FM AI aged its squads, snippet: https://community.sports-interactive.com/bugtracker/previous-versions/football-manager-2023-bugs-tracker/757_medical-and-development-centre-training-and-finances/ai-are-not-developing-youngsters-filling-squads-with-older-players-r11172)
  - story coverage (12.12)

**H10 Dynasty drag-back isn't stated.**
- The cap, cliffs, poaching and comp picks each pull a dominant team back, but 00 never says what stops a 3–5-year runaway.
- Players report "your team just gets too damn good after 3–5 years" (snippet): https://forums.operationsports.com/forums/madden-nfl-football/982828-key-having-fun-long-lashing-franchise-3.html
- The CFB "prestige snowball" is the free-agency analogue (snippet).
- Suggestion: make the "playing time / role" preference strongly repel free agents from stacked depth charts.

**H11 "Same cycle every year."**
- A Madden poster says he quits after 2 seasons (snippet): https://forums.ea.com/discussions/madden-nfl-franchise-discussion-en/i-buy-madden-every-year%E2%80%A6-and-quit-franchise-mode-after-2-seasons/13339554
- With committee votes, crises and expansion all "later", the v1 league never changes structurally.
- At minimum, ship the event timeline (1.1) and one league arc.

**H12 The scheme follows coaches only.**
- AI teams that lose their QB keep running a scheme that no longer fits (11.3).
- Players can't grow past the coach's scheme proficiency, so a poor coach–roster fit can lock a team into a bad scheme.

**H13 Approval groups are labels without teeth.**
- They need weighting and threshold effects (12.6), or they become the "meaningless lever" anti-pattern.

**H14 The depth chart is auto-filled with no lock rule.** This is a tedium risk (13.8).

**H15 Owner firing has no grace period or component caps.** A new hire can be judged on the team he inherited (14.1).

**H16 The expectation baseline is hidden or undefined.** Game Dev Tycoon shows that a hidden, ratcheting bar feels unfair (14.3).

**H17 Delegation output quality is fine, but has no audit trail.**
- Madden 27's delegated re-signings came in high, which a reviewer accepted as "a fair price for laziness" (https://finalboss.io/madden-nfl-27-review-better-passing-deep-franchise-familiar-friction).
- Show what delegation cost against your own policy so the trade-off is visible.

**H18 Save bloat.** There is no data-retention tiering (15.8).

**H19 Story arcs can stall.**
- CK3 struggles can get stuck when no catalyst can fire (snippet): https://steamcommunity.com/app/1158310/discussions/0/3818544693871774453
- Every multi-phase story or league arc needs a time-based fallback.

---

## 4. Anti-patterns to avoid

- **Coach skill trees and XP loadouts, especially monetised ones.**
  - CFB 27 ties coach archetypes to pre-orders and the MVP+ membership; Madden 27 gives pre-order owners 200 Staff Points (CFB 27 and Madden 27 pages above).
  - Forum posters say every team reaching the same top abilities erases team identity (snippet): https://forums.ea.com/discussions/madden-nfl-26-franchise-en/madden-26-franchise-feedback-review-for-madden-27/13257294
  - Keep coaches as ratings plus traits.
- **XP or skill-point player progression.**
  - Posters say it has been "horrible for years" (snippet): https://forums.ea.com/discussions/madden-nfl-franchise-discussion-en/get-rid-of-xp-progression/8948785
  - Operation Sports calls it a "rotten foundation" (snippet): https://www.operationsports.com/how-maddens-progression-system-in-franchise-mode-gets-things-entirely-backwards
  - We are safe here: §5 calculates growth.
- **Per-prospect scouting points.**
  - "Mindless clicking chore" (CFB 26, snippet; 8.1).
- **Negotiation meters with shifting priorities.**
  - Game Informer says Madden 27 talks feel "like you're getting the runaround" (https://www.gameinformer.com/review/madden-nfl-27/third-and-long).
- **Systems that are more bark than bite.**
  - F1 Manager 2024's mentality system (snippet; 7.1).
  - Sylvester: Ultima Online's ecology was removed and "literally no-one ever noticed" (https://gamedeveloper.com/design/the-simulation-dream).
- **A fast-sim tier that values assets more crudely.**
  - 2K26's "Faster" sim may skip pick protections and swaps when valuing assets (https://nba.2k.com/2k26/courtside-report/mynba/).
  - 2K's Trade Finder uses overall ratings only.
- **Storylines that read as dice rolls.**
  - OOTP players switch off "career-ending" storylines they see as random (snippet): https://forums.ootpdevelopments.com/showthread.php?p=3436532
  - Tie every event to visible state.
- **Randomness that clusters unfairly.** RimWorld's Randy storyteller: https://rimworldwiki.com/wiki/AI_Storytellers
- **Goal trackers that are passive or have no stated "why".** Victoria 3 dev diary 88 (snippet): https://admin-forum.paradoxplaza.com/forum/developer-diary/victoria-3-dev-diary-88-voice-of-the-people-narrative-content-improvements.1588003
- **Owner goals that never change, so players turn firing off.** OOTP forums (snippet): https://forums.ootpdevelopments.com/showthread.php?p=5146479
- **Recruiting and portal AI that ignores context.** Seniors transfer to sit on the bench, and AI teams can't fill their rosters (snippet): https://forums.ea.com/discussions/college-football-26-dynasty-en/transfer-portal-logic-flaws/12369519
- **Mood inputs without clear causal windows.** ZenGM had to fix trades after free agency started changing a player's willingness to sign (snippet): https://zengm.com/blog/2026/04/trades-free-agent-mood
- **Legal: the Nemesis system patent.**
  - WB's patent was granted in 2021 and is reported to run to about 2035–36 (snippet): https://www.techradar.com/gaming/shadow-of-mordors-nemesis-system-will-remain-warner-bros-property-until-2036
  - Get a legal check before building rival hierarchies that remember the player.
- **Thin yearly updates.**
  - A review called OOTP 26's new-feature list "pretty light" (snippet): https://30-30.club/2025/12/12/baseball-games-of-2025-the-year-in-review/
  - Steam reviews show PCM 2025 career-mode disappointment (snippet): https://www.gamepressure.com/games/pro-cycling-manager-25/z26dc5
- **Dated UIs that bury a deep sim.**
  - Operation Sports on FOF 8 (snippet): https://operationsports.com/front-office-football-8-review-pc
  - Axis 2026 franchise is "a toolset more than a finished experience" (snippet): https://www.thexboxhub.com/axis-football-2026-review/

## Conflicts with 00 raised by this research

These need Rob's call.

- **Personality change from events.** A Dwarf Fortress-style "core memory" that shifts personality by 1 would break §6 "events never change personality". Source (snippet): https://dwarffortresswiki.org/index.php/Memory_(thought)
- **Declared team stances.** RimWorld-style precepts (https://rimworldwiki.com/wiki/Precepts) on playing hurt or load management would conflict with §12 "identity is never declared". They could sit beside earned identity as head-coach and owner stances.

## Coverage gaps in this research

- No verifiable current feature documentation was found for Eastside Hockey Manager, Kenshi, or Stellaris and HOI4 advisors.
- Draft Day Sports and FHM 11 detail is limited, because the Wolverine blog rate-limited fetches.
- Reddit, Operation Sports and the EA, OOTP and Paradox forums blocked fetching, so those items are search snippets only.
- No GDC talk specific to OOTP, FM or Madden franchise mode was found. The closest design writing used is Ruskin (GDC 2012), Sylvester and Emily Short.
