# Topic 3 — Building the Roster (Design)

_Status: **Scoped** (pass 3 done 2026-11-16; pass 2 done 2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(R1–R15). Numbers / formulas (cap amounts, minimums, comp formula, AI GM philosophies, incentive types)
are pass 3. Pass 3 (final review, details, tweaks, v1 scope) to come. First needed: stage 4–6.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#3-building-the-roster--scoped)._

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
| 1 | Roster sizes | Set by rules preset; default 53 roster / **48 game-day actives (47 unless 8 OL active) + emergency 3rd QB** (pro rules review, 2026-11-16) / practice squad ~10–16 incl. some veterans. **Pass 2: explore a restricted vs unrestricted practice squad** |
| 2 | Depth chart | By position + formation sub packages (nickel, dime, goal line, short yardage); auto-filled by staff, every slot overridable |
| 3 | IR, cuts, waivers, deadlines | Keep, pro style (waiver order by standings, cut-down deadlines, IR return designations) |
| 4 | Roster role tags + public designations | _Pass 2: merged into one tags list, always public — see R2._ **Keep role tags** (Bridge QB, QB of the future, Mentor, Day 1 starter) — feed promises and morale. **New: public team designations** you set and the whole league can see — e.g. **For sale / Not for sale / Future starter / Cornerstone**. They change how AI GMs approach the player: *For sale* → more offers but lower; *Future starter* → fewer offers, but the ones that come are what they judge a fair price given your label. Exact list and effects in pass 2 |
| 5 | Playing time | Judged by snap count, not depth-chart slot |
| 6 | Fringe development | Practice-squad reps now; development league later (possible international tie-in) |
| 7 | Preseason self-scouting | Keep. **How much fog clears is based on a blend of snaps played and performance** (and other factors TBD), not just "played in preseason" |

### B. Scouting
| # | Item | Decision |
|---|---|---|
| 8 | Fog model | Ratings shown as ranges that narrow with exposure; per-team knowledge by region. **Range behaviour must be tailored to many scenarios** (age, position, region, scout quality, time on team, etc.) — **pass 2**. Agreed shape (2026-11-15): **the fog varies a lot and much of it clears quickly** — a single scouting report can reveal "injury prone" and "unhappy in his current situation". **Passive scouting:** playing a team scouts X% of its game-day roster; **starters league-wide get gradually scouted** as the season goes on (on TV, easy to watch); **stars and veterans start ~80–90% scouted** (everyone knows the league's best QB is good); established players may have an **overall band as tight as 80–84**, so the fog is about specifics. **% scouted (agreed 2026-11-15, Topic 1 pass 2 Q1):** every player in the game has a **% scouted** per team. Players enter training camp and preseason with a starting % — **low for unknown young players** (e.g. undrafted free agents), **high for veterans long on the team**. Through camp and preseason a further X% is **revealed passively** (learning from practice and games); **snaps and performance earn extra %** on top. **For established, scouted players, misses on current ratings are small** (typically ~3 points: fast vs very fast, not fast vs slow). **An unscouted rookie or prospect can have a wide variance on current ratings too.** Beyond that, **the big bands are on potential.** **Confidence and hindsight reports** show how sure your staff are and, later, how far off they were |
| 9 | Scouts | People (Topic 2). **Individual skills rated 1–20** (was 1–10; changed in Topic 2 pass 2); overall shown as a word grade** (good, average, poor…). **Positional expertise and failings** (great at judging OL, poor at DBs). Biases (e.g. overrates speed) |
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
| 22 | Cap model | **Two cap models (rule setting):** **(a) Full pro-style**, fully scoped — years, base, bonus spread (max 5 years), guarantees, dead money, pre / post June 1 cuts, restructures, extensions, rookie scale, tags, minimum salary by service, rising cap, rollover. **(b) Simple** — each year's salary *is* the cap hit; no rollover, no dead money. **Offseason cap window:** teams may be over the cap without penalty during part of the offseason, as long as they're compliant by a set date (date as data). _**Pro rules review (2026-11-16): replaced by the pro rule as the default** — under the cap when the new league year / free agency opens, with **only the top 51 cap hits counting** until the regular season; the compliance-date window remains a non-default rule option._ |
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
| 35 | Trades | Players and picks, **future picks up to 3 drafts out** (pro rule; changed from 5 in the pro rules review, 2026-11-16). AI valuation = talent × need × fit × age / contract × rebuild-or-contend, plus your public designations (#4). Cornerstones rarely moved. AI offers, deadline, lopsided deals rejected |
| 36 | Counteroffers, untouchables | Keep ("what would make this work?") |
| 37 | ~~Trade hub / rumour mill~~ → **Head pro scout report** | **Replaced:** your head pro scout reports back on the lay of the land — who's available, who's shopping, what's rumoured — and gives **recommendations and potential targets**. Quality follows his ratings and biases. _Rob 2026-11-18: written by the **director of player personnel**, who covers both the college board and the pro report (Topic 9, 5g)_ |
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
| Player and pick trades; AI valuation; AI offers | **Keep**, picks 3 drafts out (35) |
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

## Pass 3 — final review and v1 scope (done 2026-11-16)
All numbers are **rules data** (Topic 1 #20), starting values for a 2027 league; pro-aligned per the
current pro CBA (2020). **Figures verified 2026-11-16** — see [contract-figures-check.md](../research/contract-figures-check.md).

| # | Item | Decision |
|---|---|---|
| B1 | Salary cap | **~$325M in 2027** (placeholder: 2026 was $301.2M, 2025 $279.2M; 2027 not announced, projections $320–330M); grows with league revenue; **cap floor = 90 % of the cap in cash per team over fixed blocks (pro: 2024–26, then 2027–30; team shortfall paid to its players at block end) + a 95 % league-wide cash minimum**; full rollover (pro rules review) |
| B2 | Minimum salary by service | **Pro fixed schedule by credited seasons** (a season = 3 games on full pay; accrued seasons, 6 games, govern free agency) — 2027: 0 yrs $0.93M · 1 $1.05M · 2 $1.12M · 3 $1.19M · 4–6 $1.26M · 7+ $1.345M; ~~+$45K a year (not tied to the cap)~~ **grows with the cap** (Rob's MG24P change, confirmed in #45 2026-11-21) |
| B3 | Contract limits | **No maximum length (pro rule)**; signing bonus prorated over **at most 5 years** (**4 for rookie deals**). Rookie deals: **4 years drafted, 3 years undrafted**, 5th-year option for 1st-rounders; **no annual raise above 25 % of year-one salary** (minimum-salary-only deals exempt) |
| B4 | Rookie scale | Slotted by pick within a rookie pool (**~$57M / 4 yrs for #1 overall** in 2026 terms … ~$4.5M for the last pick; #1 was ~$48.75M in 2025). **5th-year option (1st-rounders), pro tiers:** base = average of the 3rd–25th highest salaries at the position; **playing-time level** (≥ 75 % of snaps in 2 of his first 3 seasons, or ≥ 75 % average over all 3, or ≥ 50 % in each) = 3rd–20th; **one Pro Bowl** = transition-tag amount; **two or more Pro Bowls** = franchise-tag amount (Pro Bowls on the original ballot only; position = where he played most snaps in year 3). Exercising it guarantees the option year (skill, injury, cap) and any unguaranteed year-4 salary |
| B5 | Franchise / transition tags | One tag (franchise **or** transition) per team per year. **Non-exclusive franchise:** 5-year average of the top 5 cap hits at the position as a share of the cap, applied to this year's cap — or 120 % of his last salary if higher. **Exclusive:** the greater of the non-exclusive amount and the average of this year's top 5 salaries at the position (or 120 %). **Compensation:** non-exclusive franchise = two 1st-round picks; transition = right of first refusal only. **Long-term deal deadline for tagged players: July 15** (next Monday if on a weekend). **Transition:** same formula with the top 10. **2nd tag on the same player:** 120 % of last salary; **3rd:** 144 % or the QB tag, whichever is higher |
| B6 | RFA tenders | 2026 values: 1st round $8.107M · 2nd round $5.811M · original round $3.674M — **each or 110 % of last year's salary if higher**; compensation = a pick in his original round; **right of first refusal** tender (its own flat amount, $3.547M, **no 110 % option, no pick**) for undrafted players; offer-sheet flow (offer sheets due mid-April before the draft, 5 days to match); **ERFA** (< 3 accrued seasons): one-year minimum-salary tender, can't talk to other teams. **Unsigned-UFA June 1 tender:** 110 % of last salary by June 1; if he's unsigned by July 22 (or the first camp day, whichever is later) his old team gets exclusive rights until the Tuesday after week 10, then he sits out the season |
| B7 | Compensatory picks | **Only unrestricted FAs whose contracts expired** (not players cut), signed before a spring deadline (after the draft, not June 1). Value from new salary, snaps and honours → tiers for rounds 3–7; signings cancel losses in the same tier; net losses earn picks. **Max 4 per team; 32 formula picks league-wide per year** (topped up to 32 at the end of round 7 if short — unconfirmed); awarded at the end of rounds 3–7; tradable. **Staff-hire picks:** when a coach / executive you developed becomes a head coach or GM elsewhere, you get **two 3rd-round picks, one in each of the next two drafts**, outside the 32 (pro rule ties this to minority hires; ours applies to any developed staff — pro rules review section B) |
| B8 | Incentives (pro-style) | **Types:** offseason workout bonus (programme attendance) · ~~weight clauses~~ (dropped, Rob 2026-12-06: person-bible.md weight) · per-game active-roster bonuses · lump roster bonuses · playing-time (% of snaps) · statistical thresholds · honours (Pro Bowl, All-Pro, MVP) · team-performance (only paired with a playing-time threshold) · salary escalators / de-escalators · **proven performance escalator** (pro: **rounds 2–7**, mandatory; raises the **4th-year salary** to an RFA-tender-based amount; **Level 1:** ≥ 35 % of snaps in 2 of the first 3 seasons or 35 % cumulative · **Level 2:** ≥ 55 % cumulative or 60 % in 2 of 3 (sources differ slightly) · **Level 3:** a Pro Bowl (original ballot) in years 1–3; only the highest level reached applies; exact amounts checked at build). **Cap rule:** "likely to be earned" if he hit it last season (workout and per-game roster bonuses follow their own pro rules) → counts now; "not likely" doesn't; the difference is settled the next year |
| B10 | Holdout fines | Low priority — pro style (daily camp / minicamp fines, bonus forfeiture), as rules data |
| B9 | AI GM philosophies | **Seven sliding scales:** win now ↔ rebuild · analytics ↔ old school · loyal ↔ ruthless · aggressive ↔ cautious · **builds through the draft ↔ trades picks away** · **spends in free agency ↔ stays thrifty** · positional values (**Rob, 2026-11-17: a GM's traits shift the draft value per position group by a
small amount, e.g. a run-first GM rates RBs 0 or −1 instead of −2; the shifts are data and tuned with
example players**; plus a smaller **per-role shift** so e.g. slot receivers and nickel corners are worth
less than boundary ones — see `handoffs/topics-1-2-review-decisions.md`). Labels emerge (Gambler, Moneyball, Old guard, Patient builder); Topic 2 personality and ratings on top |

### Version-1 scope (agreed 2026-11-16)
| System | v1 | Later | Stage |
|---|---|---|---|
| Roster rules (53 / 48 actives / PS, IR and reserve lists, waivers and timing, cut-downs) | Full, pro rules (pro rules review) | — | 4–6 |
| Depth chart with formation packages | Full | — | 4 |
| Tags (always public) | Full, AI teams react | — | 6 |
| Draft (7 rounds, two boards, UDFA, juniors returning) | Full | — | 5 |
| Draft-day trades, conditional and comp picks | Full | — | 6 |
| Supplemental draft | **In** (Rob 2026-11-18; entrants from story events, R6) | — | 5–6 |
| Contracts | Stage 5: simple cap model + basic incentives; stage 6: full pro model (proration, dead money, June 1, restructures, rookie scale and option, tags, RFA / ERFA, top-51, cash floor) | — | 5 → 6 |
| Negotiation, behavioural reputation, holdouts | Full | Agents as people | 6 |
| Free agency in days, verbal agreements | Full | Visits | 6 |
| Trades, AI valuation, head pro scout report | Full | — | 6 |
| AI GMs with philosophies | Full | — | 5–6 |
| Practice squad poaching and season-long protections | Full | — | 6 |
| Development league, shareable draft classes, college all-star game | — | Later | — |

## Pass 2 (done 2026-11-16)
Answered by Topic 2 pass 2: fog display (F1–F12), scouts (5 judging skills 1–20, small bias, one pool
hired into pro / college roles, **no regions** — #8 / #11 / #18 "region" wording is superseded),
positional fit → **position proficiency per position** (#26: best role grade at a position among the roles your schemes use; improves with practice to 90, games past it), interviews (personality only).

| # | Item | Decision |
|---|---|---|
| R1 | Practice squad | 16 spots: **10 restricted** (≤ 2 accrued seasons) + **6 unrestricted**; other teams can sign your PS players to their active roster, **but you designate 4 PS players as unpoachable for the whole season**; 3 game-day call-ups per player per season; **+1 international slot** outside the 16. All rules data |
| R2 | **Tags (one list, always public)** — _superseded 2026-11-21 by #40: split into public **trade tags** (Untouchable, Not for sale, Listening, For sale; messages to other GMs, no credibility cost) and internal **promises** (the rest; #7 reworks them). See 00 §13._ | Role tags and public designations are **merged into one tags list**, and **every tag is public** (Rob 2026-11-16): the player's agent spreads the word, so a promise is also a signal to the league — e.g. promising a starting role next year deters other teams from trading for him. Each tag sets the player's expectations / promises, guides your staff's depth chart, reps and development focus, and changes how AI teams approach him. **Tags:** Franchise player · Cornerstone · Day 1 starter · Future starter · Developing · Bridge · Veteran leader (mentor) · Not for sale · Listening · For sale. AI effect, e.g. For sale → many lower offers, Franchise player → only a king's ransom; player effect, e.g. Cornerstone → morale / loyalty up, For sale → mood dips. Breaking a tag (benching a "Day 1 starter", trading a "Not for sale") costs credibility. **Untagged players are baseline** — no promise, no message; AI teams value them normally. Tags are for **a select few** players you want to make a promise to or send a public message about, not the whole roster |
| R11 | Rookie contracts | **Slotted by pick, 4 years; 5th-year option for first-rounders** |
| R12 | Tags and RFA | **In:** franchise tag (exclusive / non-exclusive), transition tag, RFA tenders (1st round / 2nd round / original round) |
| R13 | Holdouts vs hold-ins | **Either, depending on the player's situation and personality** (stays away with fines and missed practice, or shows up and won't practise) |
| R14 | Draft class lead time | Classes generated **2 years ahead**. **Juniors appear in the current year's class**, and **some decide to go back to school** (you may have scouted a player who then withdraws) |
| R15 | Waivers after the deadline | **Match pro rules** (e.g. vested veterans exempt) |
| R3 | Draft boards | **Two boards:** the **consensus board** = the public standing of all draft prospects (media / league consensus), shown **beside** **your director's board** (Rob 2026-11-18) (his version, with your pins). Each scout's own board one click away. AI teams have their own boards under their own fog. Live on draft day; GM suggests trade up / down |
| R4 | Behavioural reputation | Tracked patterns (trading veterans at 30, letting stars walk, paying your own early, honouring promises, cutting injured players, churn, hard-ball, repeated tags, tampering caught, playing rookies) → agents' demands, FA interest, AI GM caution, media stories. Shown as front-office reputation tags |
| R5 | Staged FA | FA runs in days; players review offers daily; you improve offers; fogged "teams he's considering" list; verbal agreement before signing (can fall through); visits later |
| R6 | Supplemental draft | Late-eligible players (academic, transfer / injury rulings, late international entries, two-sport athletes); held in summer; bid a round, forfeit that round next year. **Where they come from** (Rob 2026-11-18): a **storyteller event** knocks a prospect out of the main draft (grades, an eligibility ruling, an off-field incident); he may be someone you already scouted, and his report gains a **big character concern** (or similar) from the event. **Rare:** about 0–2 a year, some years none (to tune) |
| R7 | Pro scout report and cap trouble | Yes, as hints ("Team X must clear ~$12M"); accuracy from his ratings |
| R8 | Scouting budget | Split pro / college (international inside college: costlier, slower) |
| R9 | Compensatory picks | From net FA losses; rounds 3–7; max 4 per team per year; tradable; formula in pass 3 |
| R10 | Conditional picks | Any condition (snaps, starts, stats, playoffs, re-signing); a pick can move up / down a round; checked at season end |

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
- ~~Can positional fit improve with practice (Topic 4)?~~ **Answered: retraining at a new position (Topic 4 #7), driven by the position coach's group slider (A4).**
- ~~Does a public "Not for sale" label hurt you if you trade the player anyway (reputation)?~~ **Answered (R2, Rob 2026-11-18): yes. Every tag is public, so trading a "Not for sale" player costs credibility, most of all with that player and his agent.**
- ~~Supplemental draft: who's eligible in a fictional college world?~~ **Answered (R6, Rob 2026-11-18): players are created by storyteller events that knock a prospect out of the main draft.**
- ~~Does the head pro scout's report cover other teams' cap trouble (hinting at cuts and trades)?~~ **Answered in Topic 9 5g: the director of player personnel's pro report includes cap-trouble hints.**
