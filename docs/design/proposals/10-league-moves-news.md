# #10 League moves and news — proposal

_Status: **approved by Rob 2026-11-20** with every question yes and these changes: channels compete on value (§1); no
weekly volume cap (§1); deadline buyers and sellers from #9's season worth; #10 decides whether, when and why, #40 how
(§1); ~~injury-report bending odds and a relationship cost when caught (§2)~~ (dropped 2026-11-24, #94); rumours from any real activity (§6);
power rankings blend results, public roster view, form and expectation (§7); words per #24 (§3, §4, §6). Group 6.
Folded into 00 §16. Body updated to the answers 2026-12-03 (proposal review). Every number is a placeholder to tune._

## What exists today

**In the docs**
- **News (05 #21; 08 8.6; 00 §16):** a news feed, breaking-news decision cards, a weekly recap, weekly awards, power
  rankings (a view of Standings, 09 Seg 1 "League"). Player social posts later (05 v1 table).
- **Records (08 8.7, 8.8; 00 §16):** stats, records, history and a **transaction log**; the almanac, everything cross-linked.
- **Storyteller (05 #14, L7–L7c; 00 §12):** builds events from real state with a traceable cause; decision cards; pacing
  1–5; categories contracts, locker room, media, on-field (v1), staff, off-field, league (later).
- **Where news already appears (09):** Home's news card (Seg 1) · League → News screen (Seg 1) · the Monday recap's
  **Around the league**: 1–2 story headlines, **notable injuries (upcoming opponents first)** and **notable transactions of
  the week** (Seg 2) · trades around the league in the trade screen's ticker (5b) · the deadline-day **live league feed**
  (5c) · free agency's **Moves** tab and ticker (5f) · the UDFA signings feed (5d) · Black Monday's firings list (5h) ·
  media draft grades the day after the draft (5e) · juniors returning to school (5g) · a team page's recent moves and
  rumours (6c) · a player's transactions (6a). **Rumours** are separate, fogged, can be stale or planted, and calling the
  team tests one (5b). _Planting and testing since cut by #63 (2026-11-24)._
- **AI GMs (03 #39):** same rules and tools, **weekly roster audits**, multi-year cap planning. The injury report is
  published league-wide and AI teams bend theirs (04 P3; 00 §9). _Bending since dropped by #94 (2026-11-24)._
- **The to-do list doesn't flood** (09 6g): same-kind FYI items roll up. Player alerts (6d) arrive as FYI items.
- **Nothing says** what makes AI teams trade, sign, cut or claim, on what cadence, or how a move becomes a headline with
  a reason. fm26-systems-review.md #6 and #12, genre-systems-review.md 13.9, 13.10 and 15.3 flag this as a hole.

**In the code (mgmt/src)**
- **A daily loop already exists** (`franchise.cpp` `advance_day_checked`) and calls the AI with a cadence:
  - **Daily:** `ai_roster_daily` (long injuries to IR, IR returns, `fill_active_roster` from the practice squad or free
    agents, a weekly practice-squad poach), waivers (`process_waivers`), free-agency decisions in the FA period
    (`fa_daily`), holdouts, unsigned veterans retiring, `ai_cap_compliance` last thing every day.
  - **Trade days:** Tuesdays in season before the deadline, weekly in the first 8 offseason weeks, 3 weeks before the
    cut-down, cut-down day and deadline day. `ai_trade_week` runs deadline sellers → cap dumps → depth trades → need
    trades (`trades.cpp`).
  - **Phase events:** re-signing at the negotiating window (`ai_resign`), tags, FA opening, comp picks, the draft, UDFA
    (`ai_offseason_fill`), camp (tags, core extensions, front-loading, holdouts), cut-down (`ai_cutdown`), practice squads,
    season end (pick conditions, promises, reputation, owner review).
- **Injuries** for every team after every game (`injuries_after_game`: a per-team Poisson placeholder weighted by
  fatigue, wear and re-injury windows, until the sim's contact model drives it; 00 §9).
- **Transaction log:** `Transaction {day, team, kind, player, detail, otherTeam}`, written by `log_tx` everywhere. **No
  reason field.** Trades also keep a `TradeRecord` with what each side gave and got in its own valuation.
- **News:** `story.cpp` `news_scan` turns log entries into one-line headlines by kind, **filtered by the player's true
  overall** (`story.json` news.kinds, e.g. signings 80+, trades 75+, releases 82+). `story_week` fires storyteller
  events, press conferences and a `WeekRecap` (the three biggest margins plus the closest game). Star extensions, big
  trades and the core cast are also picked by **true overall**.
- **Export:** `franchise_export.cpp` writes the transactions, trades with each side's valuation, the storyteller's
  events, the news feed (last 400) and recaps for Unreal. (`export.cpp` is the new-league report, with no news.)
- **Not built:** power rankings, rumours, a reason for any move, notable injuries in the recap.

**Problems to fix:** news thresholds on **true overall leak hidden ratings** (a headline proves a player is 80+); AI
moves carry no "why"; the loop's channels are spread over many functions with no shared needs list, so a team can sign a
free agent and trade for the same need in one week.

## Principles
1. **One AI GM decision loop**, the same for every AI team and for your delegated GM: one needs list, several channels,
   one valuation (#9), the same tools you have.
2. **Every move records its real reason when it is decided**, never invented afterwards. The "why" is the top term of the
   decision that made it, said in words.
3. **News is a view of what happened**: the transaction log, results, published injuries, the storyteller's events and
   awards. It creates nothing.
4. **News never leaks hidden truth.** What is newsworthy is judged on **public** profile (consensus, contract, honours,
   starting role), and injuries are reported as the team published them.
5. **The storyteller keeps stories and decision cards** (05 L7); news reports them. **Rumours** stay a separate, fogged
   channel (09 5b), fed by real AI talks.
6. **No flood:** small moves roll up; the to-do list gets news only through your alerts.
7. **Cheap enough to sim a season in about a minute** (08 X7).

## The design

### 1. The AI GM decision loop
Each AI team runs the same steps. Your team runs them only for jobs you delegate (08 I2), under your policies.

**Step 1 — Roster audit (weekly; daily in live events).** Build the **needs list** from the team's projected depth chart
(the #11 engine, its own fogged view): each need has a position, a season (now / next / later), an urgency and a
reason ("starting LT out 6 weeks", "no starter-quality CB after this season", "over the cap by $4M next March"). Also
list **surplus** (a fourth starter-quality guard) and **dead weight** (overpaid low performers, genre-systems-review.md
13.9).

**Step 2 — Pick a channel per need.** Every channel open at that moment is a candidate, valued with #9: how much
better the team gets, minus what it costs (money, picks, a roster spot, its waiver priority). **The best value wins**
(Rob 2026-11-20): a waiver claim much better than the backup beats the depth chart; a slightly better one doesn't. The
order below only breaks near-ties and sets which channels are searched first; philosophy (03 B9) shifts how much cost
a GM accepts for an upgrade:

| Need | Channels in order (default) | Philosophy shifts |
|---|---|---|
| Injury hole now | Depth chart → practice-squad elevation or promotion → free agent → waiver claim → trade | Win-now GMs reach for a trade sooner |
| Weak starter, this season | Free agent (in FA) → trade → depth chart competition | Aggressive and win-now: trade; cautious: wait |
| Future hole | Draft (board need marker) → extension → next FA → trade | Builds through the draft vs trades picks away |
| Cap trouble | Restructure → cut → trade (cap dump) | Ruthless cuts earlier; loyal restructures |
| Surplus | Trade for a late pick (cut-down window) → cut | — |
| Dead weight | Cut at the start of the offseason, or trade with a sweetener | Ruthless sooner |

**Step 3 — Act through the normal tools** (sign, trade, claim, cut, extend, tag), valued by #9, inside the cap and
roster rules. A need, once filled, leaves the list (13.9: no double-filling).

**#10 and #40 (Rob 2026-11-20):** #10 decides **whether, when and why** (the audit, the needs list, valuing each open
channel, the recorded reason); **#40's engine** does **how** (building and raising a free-agent bid, structuring an
extension or restructure, June-1 timing, tag or let walk, waiver priority). #40 prices the options #10 compares:
- *"Starting LT leaves after this season":* #10 lists the need; #40 prices extend now, next year's market and the
  draft; #10 picks "extend now: cheaper than the market" and records it; #40 builds the offer and runs the talks.
- *"Over the cap by $4M next March":* #10 spots it; #40's cap planner prices restructure X, cut Y (with dead money)
  and trade Z; #10 picks the best and records "cut for cap space".

**Deadline buyers and sellers** come from #9's **season worth** (games left × playoff odds), not a separate seller
rule; young stars keep their price (#9 §10).

**Cadence** (existing timing kept; placeholders):

| When | What runs |
|---|---|
| Every day | Cap compliance; IR moves and returns; filling an empty roster spot; waiver claims; FA decisions in the FA period |
| Tuesday in season (after the claims) | Roster audit; injury replacements; practice-squad poaching; trade calls until the deadline |
| Offseason weeks 0–8 after the league year | Roster audit; cap cuts and dead-weight cuts; trades |
| Re-signing window, tags, FA, draft, UDFA, camp | As built (re-sign, tags, offers, picks, extensions) |
| 3 weeks before the cut-down, and its day | Surplus trades, then cuts to 53, waivers, practice squads |
| Deadline week and day | Buyers and sellers (existing deadline sellers) |
| Black Monday | Staff firings and the carousel (09 5h) |

**Volume is never capped** (Rob 2026-11-20: odds, not guardrails). It comes from needs, #9's prices and the season
worth, and the soak checks it against trade-patterns.md's league targets (40–70 player trades a year, in three bursts:
pre-draft, cut-down, deadline; about 90 trades a season counting pick-only deals, management's tuned figure).

### 2. League-wide injuries
- **Where they come from:** games (the sim's contact model for every game, played or simmed, 00 §9; today's Poisson
  placeholder until then), **practice** (by practice type and participation, Group 2 #22 / #32), and **off-field**
  suspensions (05 L8). Every team, same model.
- **How the league learns:** through each team's **published injury report** (04 P3), and through IR moves in the
  transaction log. Reports are honest: news says what the team's doctors listed (#94).
- **Dropped (Rob 2026-11-24): there are no injury-report lies.** Every team lists each player's true status as its
  doctors read it (#94 reworks the report). The two struck bullets below are kept for reference only.
- ~~**How often they bend** (Rob 2026-11-20: rarely; placeholders): about **1 in 10** listed players is shown one step
  better than the truth; two steps about 1 in 100; an Out player is never listed healthy. The chance rises with the
  stakes (a playoff race, a star, a division rival) and a ruthless GM or coach, and falls after being caught. Research
  real "Questionable" play rates before tuning.~~
- ~~**The cost of being caught** is relationships, not money (a league fine is too small to matter): a caught bend
  lowers the team's relationship with other GMs and with opposing coaches and coordinators. Scoped in detail in
  backlog #5 (relationships). Applies to you too.~~
- **Recap and news:** notable injuries are ranked by public profile, **upcoming opponents first** (09 Seg 2), then your
  division, then the rest.

### 3. The "why": reasons recorded at decision time
**Where the why shows:** the Transaction log's Why column, every headline and feed item, live-event tickers, the
trade card, the team page's recent moves and the player page's transactions.

Every transaction gains four fields: **reason** (a code from a data catalogue), **decider** (the GM, or you, or a staff
member you delegated to), **lean** (the philosophy scale that tipped it, if any) and **public line** (the words). The
reason is the decision's real top term from #9 or the audit, never a number.

| Move | Reason codes (examples) | Public line, AI team (examples) |
|---|---|---|
| Trade, selling | out of contention · building for later · surplus at position · cap relief | "Denver (2–7) moves a veteran for a 2028 3rd: building for 2029" |
| Trade, buying | contending, need at position · injury replacement · star available | "Columbus add a starting CB: their top corner is out for the year" |
| Draft-day trade | up for a target · down for more picks · weak class, moving to next year | "Phoenix trade down twice: their GM sees the class as thin at the top" |
| Signing | fill a need · injury cover · upgrade · bargain (ask fell) | "Vet LB signs a 1-year deal after three weeks unsigned" |
| Re-signing / extension | core player · star kept early · bridge | "Boston extend their LT a year early" |
| Cut | cap savings · roster squeeze · declining · overpaid · made room | "Cut for cap space: $9M saved, $3M dead" |
| Waiver claim | need at position · upside | "Claimed: short at safety after two injuries" |
| Tag | keeping a star at a premium position | "Franchise-tagged while talks go on" |
| Staff | results · scheme change · promotion elsewhere | (09 5h firings list reasons) |

- **The lean** turns into a phrase when it decided the move: "a typical Ruthless move" (the AI GM label #24 Q7 renames from Cutthroat), "the Patient builder holds his
  picks" (03 B9 labels), so AI GM personalities become readable (genre-systems-review.md 13.10).
- **Facts in the line are public** (record, contract figures, injury status, round). Judgements are the deciding GM's own
  ("declining", "upside"), so they can be wrong; that is his view, not the truth.
- **Your own moves:** the log records **your** reason when you choose one from a short optional list when confirming (or
  none); news then prints the **media's read** from public facts ("clearing cap space?"). Your delegated GM records his
  real reason, which you see in the Transaction log.

### 4. From the log to news
**Sources:** the transaction log · game results and stats (milestones, records, standout performances) · published
injury reports · the storyteller's events (05 L7) and press conferences · awards and weekly awards · the draft and
media draft grades · the coaching carousel · league rulings (05 S5) · prospects returning to school (09 5g).

**Newsworthiness** (placeholders): score = **public profile** × **move size** + **relevance to you**.
- Public profile: the consensus tier of the player (the public / media view, 00 §8 "consensus"), honours, contract size,
  starting role, draft round for rookies, membership of the core cast (05 #16, which should also be picked on public
  profile). **Never true ratings.** The player's tier is his **public letter** (#24's letters for players not on your
  team): e.g. B or above can headline, C+ goes to the feed (placeholder cut-offs).
- Move size: trade > signing (by contract share of the cap) > extension > cut > claim; injury by weeks out.
- Relevance: your team, your division, your next two opponents, players on your shortlists or alerts, your former
  players and staff.

**Tiers:**
| Tier | Where it shows | Volume target (placeholder) |
|---|---|---|
| **Headline** | Home news card, top of League → News, Around the league, live-event tickers | 6–10 a week in season; up to 15 on deadline day and 25 on FA opening day |
| **Feed** | League → News (filterable), team and player pages | Everything newsworthy |
| **Log only** | Transactions → Transaction log | Every transaction |

**Rollups:** small moves of one kind on one day become one line ("Tuesday: 11 depth signings and 4 waiver claims
around the league"), expanding on click (09 6g).

**Headline form:** one line, what happened + the why, every name a link (09 principles): "**Columbus acquire CB
R. Ellery from Denver** for a 2028 3rd: Denver (2–7) are building for 2029." The full trade card opens from it.

### 5. Where you see it (all existing places, now fed by one source)
- **League → News** (09 Seg 1): filters by type (trades, signings, cuts, injuries, stories, staff, draft, awards), team,
  "my division", "my shortlists"; newest first; each item links to the trade, player, team or game.
- **Home news card:** the top 3–5 headlines (Home's cards, 09 Seg 1).
- **Monday recap → Around the league** (09 Seg 2): 1–2 headlines, notable injuries (opponents first), notable
  transactions of the week.
- **Live events:** the trade ticker (5b), deadline live feed (5c), FA ticker and Moves (5f), UDFA feed (5d), draft pick
  ticker (5e): the same items filtered to the event.
- **Transactions → Transaction log:** every move, filterable, with a **Why** column (the public line) and, for your own
  team, the decider.
- **Team page (6c):** recent moves with their whys. **Player page (6a):** his transactions with whys.
- **To-do:** never for league news; only your **player alerts** (6d) and shortlist rules, rolled up as FYI.

### 6. Rumours from real activity
_Superseded by #63 (approved 2026-11-24): the rumour system lives there. Rumours are real leaks only (True, Stale or
Inflated); nobody plants them and there's no testing; accuracy comes from the source and its track record._

Any real activity, ongoing or failed, can leak as a **rumour** (09 5b; Rob 2026-11-20): trade talks open or dead,
players shopped (For sale, or surplus in the audit), free-agent interest and visits, extension talks stalling,
holdouts, coach and GM interviews, cut candidates. Each carries a **likelihood word** and the meter (#24 ladder E:
"Columbus shopping CB Ellery: Likely"). the chance rises with the deadline and the offseason, and the **accuracy** of what reaches you
depends on the source (#63: your pro scouts, your ties with other GMs, agents, reporters). Some rumours are stale or
inflated; none are planted (#63). A rumour that comes true becomes news.

### 7. Weekly recap and power rankings
- **Recap:** as agreed in 09 Seg 2 (Our game, Scores, Standings, Around the league). The code's `WeekRecap` lines become
  the Scores view's data; Around the league uses §4.
- **Power rankings** (a view of Standings, 09 Seg 1): the **media's** weekly ranking from public facts only, like real
  writers' lists (Rob 2026-11-20; placeholder weights): **results** (record, point differential, strength of
  schedule), the **public view of the roster** (star power, the QB, key injuries), **recent form**, and the preseason
  expectation fading to 0 by week 8, plus a small seeded **narrative lean** (a hot team jumps a little too far). Each row: rank, movement arrow, record and a one-line blurb from that team's top headline of the week.
  It's opinion, not your staff's view, so it carries no confidence meter.

### 8. The storyteller's boundary
- The **storyteller** (05 L7) decides **events** (speaks out, holdout, hot seat, contract year…) and **decision cards**.
  News only reports them.
- The **decision loop** decides **moves**. A move can be raw material for the storyteller (a star traded → press
  conference, exists; a former player returning → a story) but never the other way: the storyteller never forces an AI
  transaction, except where 03 R6 already says a story knocks a prospect into the supplemental draft.
- League-category events (05 L7, "later") come from here when built: e.g. a record number of deadline deals.

## What you see
(Section 5 lists every place.) Two new visible pieces:
- A **Why** line on every transaction and headline, in words, linking to the deciding GM's page where his philosophy
  label shows (6b / 6c).
- **Power rankings** with movement arrows and blurbs.

## AI teams
The decision loop **is** the AI. Your delegated GM runs the same loop for the jobs you hand him, inside your policies,
and never does anything stupid (09 6g: never cuts your starting QB, never leaves a starter's slot empty, never breaks a
policy). Every AI move goes through the same tools and rules as yours (03 #39).

## Interactions
- **#9 AI valuation:** decides every trade, signing and cut; supplies the reason code.
- **#11 succession planner:** the needs list is the AI's planner (same engine, its own view).
- **#12 depth charts:** the audit's "depth chart" channel uses saved-chart rules; AI teams keep starters steady.
- **05 L7 storyteller, 05 S6 press conferences:** report and react; unchanged ownership.
- **03 R4 behavioural reputation, 05 S8 team identity:** read the log's reasons (e.g. "cut for cap" vs "cut, injured")
  more precisely than today's kinds.
- **#5 player relationships (Group 7):** a former teammate or a grudge raises relevance.
- **#18 changes between seasons:** committee votes and carousel trends become news.
- **#24 / #30 (Groups 5 and 1):** wording, and how much Why? reveals about an AI team's reasons.
- **#20 soak:** checks below.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Player trades a year, by window | 40–70 (pre-draft ~30 %, cut-down ~33 %, in-season ~32 %), trade-patterns.md |
| Deadline-day trades | 6–10 |
| AI in-season signings and claims per team a season | 8–20 |
| Injuries per team per season, by severity | as the injury model's targets (Group 2 #32 / #33) |
| Transactions with a reason code | 100 % |
| Headlines a week in season | 6–10 (≤ 15 deadline day) |
| Headlines naming a player whose public tier is below "starter" without a relevance reason | 0 |
| Trade and signing volume by team and window (no cap; emerges from needs and prices) | in the targets above |
| Needs filled twice in one week by the same team | 0 |
| Sim time per season with the audit on | within the 08 X7 budget |

## Build notes
- `Transaction` gains `reason`, `decider`, `lean`, `line`; `log_tx` callers pass them; a reason catalogue in data
  (`data/ai/reasons.json` with line templates).
- A weekly `ai_roster_audit(team)` building the needs list from the #11 projection; the existing trade, FA, waiver and
  roster functions read it instead of their own `need_gap` / `neediest_group` counts.
- `news_scan` and the storyteller's star thresholds (`story.json` news.kinds, star_extension, bigSigningOverall, cast) move
  from true overall to **public profile** (consensus tier, contract share, honours, starter status).
- Published injury status feeds news, not the true injury.
- Power rankings computed weekly; rumours from failed AI calls (store attempts with a leak roll).
- Export (`franchise_export.cpp` franchise-story.json and franchise.json): add reason, decider and line to transactions
  and news; add power rankings. Saves migrate forward (old entries get reason "unknown").

## Questions for Rob
_All eight settled yes on 2026-11-20._

1. **One decision loop with a shared weekly needs list** for every AI team and your delegated GM. _Recommend yes._
2. **News judged on public profile, never true ratings** (fixes today's leak). _Recommend yes._
3. **AI moves show their real reason in words**, with the philosophy label when it decided the move. _Recommend yes._
4. **Your own moves:** news prints the media's read from public facts; you may record your own reason privately.
   _Recommend yes._
5. **Injuries in news as published** by each team ~~(bent reports included)~~. _Recommend yes; it's 04 P3's point._
   _Bending dropped 2026-11-24 (#94): published reports are true._
6. **Rumours fed by real failed AI talks.** _Recommend yes._
7. **Power rankings by the media, public facts only** (point differential and record, fading preseason expectation).
   _Recommend yes._
8. **Volume targets** (6–10 headlines a week; rollups for small moves). _Recommend yes; tune in the soak._
