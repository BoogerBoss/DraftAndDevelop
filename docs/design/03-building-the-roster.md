# Topic 3 — Building the Roster (Design)

_Status: **Pass 1 done** (2026-11-15) — broad decisions made; pass 2 (re-review, open questions, lore)
and pass 3 (final review, details, tweaks) to come. First needed: stage 4–6.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#3-building-the-roster--pass-1-done)._

## Principles
- **Scout heavy.** Almost everything you know about a player is an estimate from your staff, and your
  staff have biases (Topic 2 fog of war).
- **The detail Madden skips is the point.** Conditional and compensatory picks, supplemental drafts,
  cap compliance windows, incentives — these are in, not "later".
- **Reputation is earned by behaviour.** How you treat players over years shapes how agents, players and
  other GMs deal with you.
- **AI GMs play by exactly your rules**, with every tool you have.
- All sizes, rules and numbers are rule settings (Topic 1 #20).

## Decisions

### A. Roster rules
| # | Item | Decision |
|---|---|---|
| 1 | Roster sizes | Set by rules preset; default 53 roster / 46 game-day actives / practice squad ~10–16 incl. some veterans. **Pass 2: explore a restricted vs unrestricted practice squad** |
| 2 | Depth chart | By position + formation sub packages (nickel, dime, goal line, short yardage); auto-filled by staff, every slot overridable |
| 3 | IR, cuts, waivers, deadlines | Keep, pro style (waiver order by standings, cut-down deadlines, IR return designations) |
| 4 | Roster role tags + public designations | **Keep role tags** (Bridge QB, QB of the future, Mentor, Day 1 starter) — feed promises and morale. **New: public team designations** you set and the whole league can see — e.g. **For sale / Not for sale / Future starter / Cornerstone**. They change how AI GMs approach the player: *For sale* → more offers but lower; *Future starter* → fewer offers, but the ones that come are what they judge a fair price given your label. Exact list and effects in pass 2 |
| 5 | Playing time | Judged by snap count, not depth-chart slot |
| 6 | Fringe development | Practice-squad reps now; development league later (possible international tie-in) |
| 7 | Preseason self-scouting | Keep. **How much fog clears is based on a blend of snaps played and performance** (and other factors TBD), not just "played in preseason" |

### B. Scouting
| # | Item | Decision |
|---|---|---|
| 8 | Fog model | Ratings shown as ranges that narrow with exposure; per-team knowledge by region. **Range behaviour must be tailored to many scenarios** (age, position, region, scout quality, time on team, etc.) — **pass 2**. Agreed shape (2026-11-15): **the fog varies a lot and much of it clears quickly** — a single scouting report can reveal "injury prone" and "unhappy in his current situation". **Passive scouting:** playing a team scouts X% of its game-day roster; **starters league-wide get gradually scouted** as the season goes on (on TV, easy to watch); **stars and veterans start ~80–90% scouted** (everyone knows the league's best QB is good); established players may have an **overall band as tight as 80–84**, so the fog is about specifics. **% scouted (agreed 2026-11-15, Topic 1 pass 2 Q1):** every player in the game has a **% scouted** per team. Players enter training camp and preseason with a starting % — **low for unknown young players** (e.g. undrafted free agents), **high for veterans long on the team**. Through camp and preseason a further X% is **revealed passively** (learning from practice and games); **snaps and performance earn extra %** on top. **For established, scouted players, misses on current ratings are small** (typically ~3 points: fast vs very fast, not fast vs slow). **An unscouted rookie or prospect can have a wide variance on current ratings too.** Beyond that, **the big bands are on potential.** **Confidence and hindsight reports** show how sure your staff are and, later, how far off they were |
| 9 | Scouts | People (Topic 2). **Individual skills rated 1–10; overall shown as a word grade** (good, average, poor…). **Positional expertise and failings** (great at judging OL, poor at DBs). Biases (e.g. overrates speed) |
| 10 | Scouting director | Keep as the lens on all displayed ratings. **He is a scout with more responsibilities**, so he has **his own biases**, which can counteract or amplify his scouts' biases |
| 11 | Scouting budget | Split by area (pro, college regions, international); owner sets the total (Topic 6) |
| 12 | Consensus board | Keep. **Lots of detail in pass 2** |
| 13 | Auto-scouting | Keep, trustworthy, delegated to the scouting director; quality follows staff ratings |
| 14 | ~~Scheme fit~~ → **Positional fit** | **Replaced by positional fit**: each player has a fit level at every related position — e.g. a defensive lineman rated for DT, NT, DE and EDGE, each with its own fit. Also behind the fog. Detail TBD |
| 15 | Combine, pro days, interviews | Measurables exact; drills hint at ratings. **Interviews: you can interview players — no UI or gameplay, it's an action that unlocks scouting of their personality** |
| 16 | Prospect news | Keep; moves projections and the consensus board |
| 17 | College pipeline | Classes generated a couple of years ahead (scout juniors early), with college stats and backstories, early declarations, returning seniors. College all-star game later |
| 18 | International prospects | Keep as a scouting region (rawer, cheaper) |

### C. The draft
| # | Item | Decision |
|---|---|---|
| 19 | Format | 7 rounds by record; pick trades and AI trade offers on draft day; AI drafts by need and value; busts and steals come out of the fog |
| 19a | **Conditional picks, compensatory picks, supplemental draft** | **Keep — important.** This is detail Madden skips. Conditional picks (e.g. "3rd becomes 2nd if he plays 60% of snaps"), compensatory picks from FA losses, and a supplemental draft for late-eligible players |
| 20 | Undrafted free agents | Keep; short competitive signing window after the draft |
| 21 | Hidden development traits | **No toggle needed: all development traits are hidden until scouted**, and **young players have wide ability and potential ranges**. Shareable / importable draft classes later |

### D. Contracts and the salary cap
| # | Item | Decision |
|---|---|---|
| 22 | Cap model | **Two cap models (rule setting):** **(a) Full pro-style**, fully scoped — years, base, bonus spread (max 5 years), guarantees, dead money, pre / post June 1 cuts, restructures, extensions, rookie scale, tags, minimum salary by service, rising cap, rollover. **(b) Simple** — each year's salary *is* the cap hit; no rollover, no dead money. **Offseason cap window:** teams may be over the cap without penalty during part of the offseason, as long as they're compliant by a set date (date as data) |
| 23 | Incentives | **Build with the first pass of the cap** (likely / unlikely to be earned, with cap effects) |
| 24 | Negotiation | Transparent: offer value dominates; agent demands and mood adjust it. **Your GM's (staff) abilities affect negotiations.** Agents as people later |
| 25 | Holdouts | Keep |
| 26 | Promises and reputation | Keep tracked promises + credibility score. **Also behavioural reputation:** patterns in how you operate build a team / front-office reputation that affects negotiations — e.g. always trading players at 30, always trading rather than paying big contracts. Detail in pass 2 (and Topic 5) |
| 27 | Asking price | Keep anchoring and rising dealbreakers. **Performance affects pay:** an 83-rated receiver with 100 catches asks for more than an 83-rated receiver with 40 catches the same season |
| 28 | "Risk of leaving" | Keep, as an estimate behind the fog |
| 29 | Willingness to talk | Keep; some players signal they want out |

### E. Free agency
| # | Item | Decision |
|---|---|---|
| 30 | UFA / RFA, comp picks | Keep (comp picks also in 19a) |
| 31 | Signing factors | Money, contention, role, coach / scheme, location / market / climate, loyalty, home country. **Team reputation is a big part of it**, and it's shown in each team's **overview when you pick a team at the start of franchise mode**. Weights per player partly hidden by personality fog |
| 32 | Early contact + pitch window | Merged with Topic 2 #23: in-season sounding out (tampering risk), formal pitch window before FA with binding promises |
| 33 | Staged commitment | Keep, **revisit in pass 2** (visit budgets later) |
| 34 | AI bidding | Keep: need, cap space, AI GM philosophy |

### F. Trades
| # | Item | Decision |
|---|---|---|
| 35 | Trades | Players and picks, **future picks up to 5 years out**. AI valuation = talent × need × fit × age / contract × rebuild-or-contend, plus your public designations (#4). Cornerstones rarely moved. AI offers, deadline, lopsided deals rejected |
| 36 | Counteroffers, untouchables | Keep ("what would make this work?") |
| 37 | ~~Trade hub / rumour mill~~ → **Head pro scout report** | **Replaced:** your head pro scout reports back on the lay of the land — who's available, who's shopping, what's rumoured — and gives **recommendations and potential targets**. Quality follows his ratings and biases |
| 38 | One trade AI | Keep: one good default, no "smarter" toggle |

### G. AI general managers
| # | Item | Decision |
|---|---|---|
| 39 | AI GMs | Keep, non-negotiable: same rules and tools, multi-year cap planning, weekly roster audits, need / fit drafting, exploit guards. AI GMs are people (Topic 2) with a **philosophy** (rebuild / win now, analytics / old school, loyal / ruthless) |

## Pool review (every item from MANAGEMENT.md Topic 3)
| Pool item | Result |
|---|---|
| 53-man roster, practice squad, depth chart | **Keep** (1–2); restricted / unrestricted PS in pass 2 |
| IR, cuts, waivers, deadlines | **Keep** (3) |
| Auto roster-role tags | **Keep + public designations** (4) |
| Playing time by snaps, formation subs | **Keep** (2, 5) |
| Fringe development path | **Keep** PS now, dev league later (6) |
| Generated classes with stats and backstories | **Keep** (17) |
| Scouts with skills and regions; budget | **Keep / changed** (9, 11) |
| Rating ranges narrowing; regional knowledge | **Keep**, pass 2 (8) |
| Scouting director as lens | **Keep + own biases** (10) |
| Consensus board | **Keep**, pass 2 (12) |
| Budget split by area | **Keep** (11) |
| Trustworthy auto-scout | **Keep** (13) |
| Scheme-fit score | **Changed → positional fit** (14) |
| Combine and pro days | **Keep + interviews** (15) |
| Prospect news, AI draft logic | **Keep** (16, 19) |
| Living college pipeline; college all-star game | **Keep**; all-star game later (17) |
| Draft-day pick trades, AI drafting, busts and steals | **Keep** (19) |
| Conditional picks; draft-day AI offers | **Keep — important** (19, 19a) |
| Undrafted free agents | **Keep** (20) |
| Shareable classes; hidden-potential toggle | Shareable **later**; toggle **cut** — dev traits always hidden until scouted (21) |
| Contract terms incl. incentives | **Keep** (22–23) |
| Incentives LTBE / NLTBE | **Keep, with first cap pass** (23) |
| Cap hits, dead money, June 1, restructures | **Keep** (22) + simple cap alternative |
| Rookie scale, tags, minimum | **Keep** (22) |
| Rising cap, rollover | **Keep** (22) |
| Negotiation: agents, demands, mood, holdouts | **Keep** (24–25) |
| Transparent negotiation | **Keep** (24) |
| Tracked promises + credibility | **Keep + behavioural reputation** (26) |
| Expectation anchoring | **Keep + performance-based pay** (27) |
| Risk of leaving | **Keep** (28) |
| Players open talks only when willing | **Keep** (29) |
| UFA / RFA, comp picks | **Keep** (30, 19a) |
| Player FA decisions; transparent factors | **Keep + team reputation** (31) |
| Pre-FA pitch window | **Keep, merged** (32) |
| Staged commitment, visits | **Keep**, pass 2; visits later (33) |
| AI bidding | **Keep** (34) |
| Player and pick trades; AI valuation; AI offers | **Keep**, picks 5 years out (35) |
| Counteroffer button; untouchables | **Keep** (36) |
| Trade hub, rumour mill | **Changed → head pro scout report** (37) |
| One good trade AI | **Keep** (38) |
| AI cap planner, roster audits, fit drafting, exploit guards | **Keep** (39) |

Added during scoping: public designations (4), supplemental draft (19a), interviews (15), positional fit
(14), simple cap model and offseason cap window (22), behavioural reputation (26), performance-based pay
(27), team reputation in team overview (31), AI GM philosophies (39).

## What this means for code
- **Stage 4:** roster, depth chart, practice squad, waivers; fog-of-war knowledge layer (per team, per
  player, per rating) — never read by the sim.
- **Stage 5:** draft (incl. conditional / comp picks, supplemental), simple contracts → **simple cap
  model first** is a natural stepping stone, then the full model.
- **Stage 6:** full cap model + incentives + offseason compliance window; FA; trades; AI GMs; reputation.
- Positional fit is a per-player, per-position value read by depth-chart AI, valuation and the sim.

## For pass 2
- Restricted vs unrestricted practice squad.
- Public designations: full list and exact effect on AI offers.
- Fog range behaviour across scenarios; how preseason snaps + performance clear it.
- Consensus board in detail.
- Positional fit: positions, fit levels, how fit is learned or trained.
- Behavioural reputation: what patterns are tracked and what they change.
- Staged commitment in FA.
- Scout ratings list, word grades, positional expertise, how director and scout biases combine.

## Open questions (TBD, not blocking)
- Can positional fit improve with practice (Topic 4)?
- Does a public "Not for sale" label hurt you if you trade the player anyway (reputation)?
- Supplemental draft: who's eligible in a fictional college world?
- Does the head pro scout's report cover other teams' cap trouble (hinting at cuts and trades)?
