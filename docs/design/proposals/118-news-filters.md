# #118 News filters — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q4 yes; search added to this item). Group 13b (from #101). Small: most of it already exists in #10. Every number is a
placeholder to tune._

## What exists today
- **#10 (approved 2026-11-20):** League → News is one feed, newest first, every item linked. It already filters by
  **type** (trades, signings, cuts, injuries, stories, staff, draft, awards), **team**, **"my division"** and **"my
  shortlists"**. Headlines (6–10 a week) also reach the Home news card, the Monday recap and live-event tickers.
- **Since #10, new kinds of news were designed** that the type list doesn't name:
  - owner budgets (#103), new stadiums and relocations (#104), season tickets (#105), ribbon-cuttings (#106);
  - player posts (#56), rumours (#63), agency moves (#65);
  - benchings and team discipline (#107), league discipline (#83);
  - fans' reactions (#121) and community work (#122), when built.
- **#101** added following anyone and any team, with FYI alerts.

## The design
1. **One type list, grouped.** #10's types become ten groups, each with its kinds inside (tick a group or open it):

   | Group | Kinds |
   |---|---|
   | **Trades** | trades, trade rumours |
   | **Signings and contracts** | free agency, re-signings and extensions, tags, holdouts, agency moves (#65) |
   | **Cuts and waivers** | releases, waiver claims, practice squad |
   | **Injuries** | injuries, returns, injured reserve |
   | **Draft** | picks, draft trades, prospects' agents, UDFA |
   | **Staff** | hires, firings, retirements, coaching carousel |
   | **Discipline** | benchings (#107), league suspensions and fines (#83) |
   | **Business and facilities** | owner budgets (#103), stadiums and relocations (#104), season tickets (#105), ribbon-cuttings (#106) |
   | **Voices** | player posts (#56), press conferences (#55), fans (#121), community (#122) |
   | **Results and awards** | stories, milestones, records, weekly and season awards, power rankings |

   Rumours sit with their topic (a trade rumour under Trades) and carry #63's likelihood word.
2. **A "Following" filter** (#101) beside "my division" and "my shortlists": only news about people and teams you
   follow.
3. **Filters are remembered** between visits, with **"Reset"** to show everything.
4. **Muting for the headline spots** (Q3): a short setting, "Keep out of my headlines", where you untick groups
   (for example Business and facilities, or Voices). Muted groups still fill the feed; they just don't take a slot on
   the Home card, the Monday recap or tickers. Your own team's news is never muted.
5. **Search** (Rob 2026-12-01): one search box at the top of League → News that also covers the Transaction log and
   History (records, almanac, past seasons). Type a name, a team or a season; results are grouped (people, teams,
   news, transactions, seasons), each linked. Public information only, as everywhere in the news.
6. **Nothing else changes:** #10's newsworthiness, volumes and rollups stay; to-do items stay alerts only.

## AI teams
Nothing: this is your view of the news.

## Interactions
#10 league news · #101 follow · #24 public letters · #63 rumours · #55, #56 voices · #83, #107 discipline ·
#103–#106 business news · #121, #122 · 09 Seg 1 Home cards and Seg 2 recap.

## Not in scope
New news kinds; newsworthiness rules (#10).

## Rob's answers (2026-12-01)
- **Q1–Q4** yes. Search added here (point 5) instead of a backlog item.

## Questions for Rob
- **Q1.** #10's type list regrouped into the ten groups above, with the newer kinds added? _Recommend yes._
- **Q2.** A "Following" filter for people and teams you follow? _Recommend yes._
- **Q3.** A "Keep out of my headlines" setting that mutes groups from the Home card, recap and tickers (never your own
  team's news), while the feed keeps everything? _Recommend yes._
- **Q4.** Filters remembered between visits, with a Reset? _Recommend yes._
