# Topic 5 — Locker Room and Story (Design)

_Status: **Scoped** (2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(L1–L8). **Pass 3 done (S1–S9, F1–F4, v1 scope) — Scoped.** First needed: stage 6.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#5-locker-room-and-story--scoped)._

## Principles
- **You always see the direction, never the exact size.** Mood reasons show as + or −; how big each one
  is comes from your coaches' read, which can be wrong (the fog of war again).
- **Coaches shape morale.** Coaching ratings (maybe a future *discipline* rating) change how strongly
  players react, for better or worse.
- **Personality drives everything.** The same event lands differently on different people.
- **Bad morale shows on the field**, and very bad morale shows a lot.

## Decisions

### A. Morale
| # | Item | Decision |
|---|---|---|
| 1 | Mood model | Factors: playing time / snaps, role vs promises, contract, winning, coaches and teammates, how you've treated him (injury report, promises, trade shopping), location. **Shaped by personality and personality traits**, e.g. "Home-team player" (happier near home / with his original team), "Warm-weather player" (unhappy in cold cities). Trait list in pass 2 |
| 2–3 | Reasons and visibility | **Dated, fading reasons shown as + / ++ or − / −− only — never a number** (two levels: #30, Rob 2026-11-19). You can always see *how* a player reacted to something, but **how much it matters is your coach's estimate, and it can be wrong**. Accuracy from position coach, captains and staff relationships; a guarded player can hide unhappiness |
| 4 | What mood affects | Negotiation willingness, trade requests, holdouts, influence on teammates, development — **and on-field performance, scaling exponentially with bad morale**: slightly upset ≈ −2, completely checked out = a major hit. **Possible on-field behaviours** from a mix of mood and personality: not sprinting / loafing, freelancing or not following the play call. Detail in pass 2 |
| 4a | **Coaches modulate morale** | **New.** Coaching ratings affect how positive or negative a morale reaction is (a great motivator softens bad news and boosts good news). A dedicated **discipline** rating is TBD |

### B. Chemistry and the locker room
| # | Item | Decision |
|---|---|---|
| 5 | Hierarchy | Keep: leaders, influencers, social groups; upsetting a leader spreads unrest |
| 6 | Pairings and continuity | Keep: QB–WR duos, O-line continuity (small boosts). Playoff grudges later |
| 7 | Troublemakers, trade requests | Keep |
| 8 | Captains | Keep (new): named by you or the HC; amplify leadership; your window into the locker room |
| 9 | Stress and break events | Keep, build later (from Topic 2 #18) |

### C. Discipline and management
| # | Item | Decision |
|---|---|---|
| 10 | Code of conduct | Keep: automatic fines / discipline, strictness advised by staff, delegable to the HC |
| 11 | Team meetings | Keep rare, consequential meetings **plus scheduled meetings: opening of camp, weekly post-game, and end of season** (all can be delegated). Format in pass 2 |
| 12 | Approval | Keep: owner / board, staff, players, fans, media |

### D. Story and events
| # | Item | Decision |
|---|---|---|
| 13 | Rivalries | Keep: team–team and player–player, from close games, eliminations, trades, FA departures |
| 14 | Storyteller | **Keep.** A director that builds events from real league state (players near boiling point, contract years, poachable coordinators, rivals) and fits them to the team's situation. Every event has a traceable cause. **It is not a shield for a poorly managed team** — bad things can come in spurts, and a badly run team earns its trouble |
| 15 | Storyteller settings | Keep: personalities steady / calm / chaotic; frequency incl. off; never during games. **Pacing is a slider**: from "events come whenever the state says so (spurts allowed)" to "strongly spaced out". The "ease off when struggling" behaviour is part of that slider, not forced on **In the settings menu this is called "Events"** (Topic 9 7a: event frequency, style, pacing). **Like every setting, Events lock at save start; changing them switches the save to Commissioner mode** (Rob 2026-11-18). |
| 16 | Core cast | Keep: story weight on 8–12 marquee people |
| 17 | Culture book | Merged into behavioural reputation (Topic 3 #26) — culture is earned. _Declared philosophies replaced by earned **team identity** (pass 3, S8)_ |
| 18 | Goals tied to stories | Keep |
| 19 | Tone of off-field events | Realistic, not lurid; arrests / suspensions TBD in pass 2 |

### E. Media
| # | Item | Decision |
|---|---|---|
| 20 | Press conferences | Keep: rare, short, consequential, delegable |
| 21 | News | Keep: news feed, breaking-news decision cards, weekly recap, player social posts hinting at mood. UI in Topic 8 |

## Pool review (every item from MANAGEMENT.md Topic 5)
| Pool item | Result |
|---|---|
| Player mood factors | **Keep + personality traits** (1) |
| Chemistry, leaders, troublemakers, trade requests | **Keep** (5, 7) |
| Hierarchy and social groups | **Keep** (5) |
| Dated, decaying reasons in tooltips | **Changed** — + / ++ / − / −− only, size estimated by coaches (2–3) |
| Named pairings; playoff grudges | **Keep**; grudges later (6) |
| Code of conduct | **Keep** (10) |
| Team meetings | **Keep + weekly post-game meeting** (11) |
| Approval across groups | **Keep** (12) |
| Tracked rivalries | **Keep** (13) |
| League storyteller | **Keep**, not a shield for bad management (14) |
| Storyteller personalities, frequency, never in games | **Keep + pacing slider** (15) |
| Core cast of 8–12 | **Keep** (16) |
| Team Culture Book | **Merged** into behavioural reputation (17) |
| Goals tied to stories | **Keep** (18) |
| Press conferences | **Keep** (20) |
| News ticker, decision cards, recap | **Keep** (21) |

Added during scoping: personality traits in mood (1), +/− reasons with coach-estimated size (2–3),
exponential on-field morale effects and on-field behaviours (4), coaches modulate morale (4a), captains
(8), camp-opening / weekly post-game / end-of-season meetings (11), storyteller pacing slider (15),
social posts as mood hints (21).

## What this means for code
- The on-field sim needs **hooks for morale effects** (rating modifiers, effort / sprint intensity,
  chance of ignoring an assignment) from stage 3, even if they're switched off until stage 6.
- Mood is a list of dated reason records with true weights; the UI shows only the sign plus your
  coaches' estimate.

## Pass 2 (done 2026-11-16)
From Topic 2 pass 2: the 9 personality traits shape every mood reaction; culture sits with the head
coach; **events change mood and behaviour, never personality**.

| # | Item | Decision |
|---|---|---|
| L1 | **Preferences** (was "home-team / warm-weather" traits) | **Every player has the full list of preferences**, each rated **1–20 from unimportant to highly important** (changed from 1–5). Preferences with a direction carry both (e.g. climate: **warm, 16/20** — _stored like this, **shown as words** (Rob 2026-11-18, Topic 9 numbers-vs-words rule)_; market: big stage or quiet town). **Importance shifts slowly over time** (e.g. veterans care more about winning). They affect **interest in negotiations** and **general happiness with a team**. Draft list: hometown, original team, climate (warm / cold), market size (big stage / quiet town), scheme, home country (international players), **taxes / take-home pay** (added 2026-11-16, Topic 6). **Coaches have preferences too** (used when hiring / negotiating with staff). Fogged. **Full detail in pass 3** |
| L2 | Morale on the field | 5 levels, exponential: Happy (+1) · Content (0) · Unsettled (−2 key ratings) · Unhappy (~−5, occasional loafing on backside plays) · Checked out (−10 or worse; loafing, freelancing, ignoring play calls). High professionalism limits the dip and blocks loafing; low professionalism + low resilience worsen it |
| L3 | Spotting loafing | Yes — film and practice reports show it, and that clears the fog on his mood |
| L4 | Teammates on the field | A little: a checked-out WR lowers the QB's trust (fewer targets); an upset leader spreads unrest through his social group. **Only between players in the same social group, or from a player high in the hierarchy** (Rob 2026-11-18). Small, works **both ways** (a happy, influential veteran lifts his group), and shown in the Why? panel as a mood reason (e.g. "unsettled by WR1, same group −"); its on-field effect is the morale level's temporary modifier on the rating's Why? (− only). No hidden rating is named and no number shown (#30, 2026-11-19) |
| L5 | Coach influence | _Pass 3 (Topic 2 P9): discipline and motivation are merged into one coach rating, **Influence** (motivation, discipline, man management, culture)._ It enforces the code of conduct, cuts loafing and penalties, softens bad news, lifts effort and scales morale reactions (#4a); strict coaches can still irritate high-ego players (personality). Head coach counts most; position coaches for their rooms |
| L6 | Meetings (all delegable) | **Camp opening:** one tone-setting message ("Championship or bust", "Development year", "Earn your spot") that sets expectations. **Weekly post-game:** 1–2 talking points (praise / criticise team or individuals, call out effort). **End of season:** **end-of-season interviews with the captains and any player who requests one** (he may ask for a new role next year, etc.), plus a team review **Topic 9 6g (Rob 2026-11-18): meetings appear only when something changed, never as a forced weekly click — except camp opening and end-of-season interviews, which happen every year (Rob 2026-11-18).** |
| L7 | Storyteller events | Contracts, locker room, media, staff, off-field, on-field (milestones, streaks, slumps), league |
| L7b | Boiling point | Hidden pressure per player, built from negative mood reasons; low resilience / professionalism fill it faster; thresholds let the storyteller fire events |
| L7c | Pacing slider | 1 (calm: at most one major event every ~4 weeks) to 5 (state-driven, bursts allowed); default 3 |
| L8 | Arrests and suspensions | In, realistic: league suspensions (conduct, banned substances), rare minor arrests, never lurid; earned through low professionalism; storyteller setting to turn them off |

## Pass 3 (done 2026-11-16) — Scoped
| # | Item | Decision |
|---|---|---|
| S1 | Preference list (1–20, some with a direction) | **Players:** winning (contender now / doesn't care), playing time / role, money (top dollar / right fit), contract length (security / short "prove it"), hometown, loyalty to original team, climate (warm / cold), market (big stage / quiet town), scheme fit, home country (international players), taxes / take-home pay, coaching style (player's coach / disciplinarian), playing with friends (college teammates, countrymen). **Coaches:** winning, money, job security, control (say in roster moves), scheme freedom, market, climate, hometown |
| S2 | Generating preferences | Most low, **2–4 that matter a lot** (clear profile). Shift slowly with age (veterans: winning up; young players: money and playing time). Fogged; revealed by scouting and conversations |
| S3 | Mood reasons fade | Each reason has a size and a fade time (e.g. benching ~4 weeks, broken promise a season, being shopped until moved or re-signed). Numbers ⚙ build time |
| S4 | **Hierarchy and social groups** | **Hierarchy tiers** (Football Manager model): **Team leaders** (1–3) · **Highly influential** · **Influential** · **Other players**. Tier from reputation, tenure on the team, age / experience, importance on the field (starters rank higher) and personality (leadership, professionalism). New signings start low and climb; a star signing can enter high. **Social groups:** about 3–5 per team, **each player in exactly one group**, plus loners in "Others". Formed by position group, age, college, tenure on the team and similar personality; **home country only counts when those players are a minority on the team**. Groups re-form over time. A leader's mood pulls his group with him |
| S4b | **Team chemistry** (replaces "cohesion") | How well the roster has gelled. Grows with time together, **drops with heavy roster turnover** (many signings / departures in one offseason). Includes the pairings (#6) |
| S5 | League discipline | In L8. Process: incident → investigation (possible paid leave) → ruling → appeal. Post-game fines for flagrant fouls, doubling for repeats. Substances: recreational = treatment programme + fines; PEDs = suspension ladder. Amounts / ladder checked at build time |
| S6 | Press conferences | **Big moments only** (playoff games, blowouts, trades, big signings, firings). 2–3 questions, answered in a tone (confident, humble, deflecting, fiery). Moves media approval, named players' mood, the opponent's motivation |
| S7 | Approval display | Owner, staff, players, fans, media: a 5-step label (very low → very high) plus trend arrow, never a number |
| S8 | **Team identity** (replaces declared philosophies) | **Never declared — earned over years.** The league reads what a team actually does (e.g. wins while rarely paying free agents and hoarding picks → **"Built through the draft"**). Each identity has an **intensity that grows or shrinks** with how well the team keeps fitting it. Joins behavioural reputation (Topic 3 #26). **Identities:** Built through the draft · Big spenders · Win-now (trades picks for veterans) · Defensive powerhouse · Offensive juggernaut · Ground and pound · QB factory · Players' team (treats players well) · Cutthroat (cuts / trades without sentiment) · Perennial loser. **Effects:** which free agents are interested (young players like developers, veterans like win-now), fan and media expectations, storyteller material. Shown as a label plus strength (emerging / established / defining) |
| S9 | Parked | Playoff grudges, stress / break events: later |
| F1 | **Locker room buy-in** (from Football Manager's "managerial support") | How much the players back you (GM and head coach). Built from results, promises kept, time in charge and meetings / talks; **leaders' opinions weigh most**. This is the "players" approval group (#12) |
| F2 | Leaders take sides | Leaders who back you damp unrest when a player speaks out against you; leaders against you spread it through the room |
| F3 | Locker room atmosphere | One overall team mood, shown as a team-level summary label |
| F4 | Groups on the field; team bonding | Players in the same social group get a small chemistry boost. **Optional team-bonding event** in camp: costs money and practice time, helps groups gel and raises chemistry |

### Version-1 scope
| System | Version 1 | Later | Stage |
|---|---|---|---|
| Mood (dated reasons, +/− only, coach-estimated) | Full | Tuning | 6 (sim hooks from 3) |
| Morale on the field (5 levels, loafing, freelancing) | Full | — | 6 |
| Preferences (players and coaches) | Full | — | 6 |
| Hierarchy tiers, social groups, troublemakers, trade requests | Full | — | 6 |
| Team chemistry, pairings, group boost, team bonding | Full | Playoff grudges | 6 |
| Locker room buy-in, atmosphere, leaders taking sides | Full | — | 6 |
| Captains | Full | — | 6 |
| Coach Influence on morale | Full | — | 6 |
| Code of conduct, league discipline, suspensions | Full | — | 6 |
| Meetings (camp opening, post-game, end-of-season interviews) | Full | — | 6 |
| Approval (5 groups) | Full | — | 6 |
| Team identity | Full | More identities | 6 |
| Rivalries | Team vs team | Player vs player | 6 |
| Storyteller (boiling point, pacing slider, core cast) | Contracts, locker room, media, on-field events | Staff, off-field, league events | 6 → 7 |
| Press conferences | Big moments only | More types | 6 |
| News feed, recap, decision cards | Full | Player social posts | 6 |
| Stress / break events | — | Later | — |

## For pass 2
- Personality traits that affect mood (home-team, warm-weather…).
- Morale → on-field curve; which behaviours (loafing, freelancing) and how they're triggered.
- Discipline rating for coaches; how coaching ratings scale reactions.
- Meeting formats: camp opening, weekly post-game, end of season.
- Storyteller details: event list, how "boiling point" is measured, pacing slider range.
- Arrests / suspensions: in or out?

## Open questions (TBD, not blocking)
- ~~Can a player's on-field loafing be spotted by coaches / film, and does it clear fog on his mood?~~ **Answered (L3): film and practice reports log loafing, which clears the fog on his mood.**
- ~~Do teammates' moods affect each other on the field (e.g. a checked-out WR upsets the QB)?~~ **Answered (L4, Rob 2026-11-18): yes, only within a social group or from an influential player; small, both ways.**
