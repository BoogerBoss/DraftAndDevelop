# Topic 5 — Locker Room and Story (Design)

_Status: **Pass 2 done** (2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(L1–L8). Pass 3 (final review, details, tweaks, v1 scope) to come. First needed: stage 6.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#5-locker-room-and-story--pass-1-done)._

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
| 2–3 | Reasons and visibility | **Dated, fading reasons shown as + or − only — never a number.** You can always see *how* a player reacted to something, but **how much it matters is your coach's estimate, and it can be wrong**. Accuracy from position coach, captains and staff relationships; a guarded player can hide unhappiness |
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
| 15 | Storyteller settings | Keep: personalities steady / calm / chaotic; frequency incl. off; never during games. **Pacing is a slider**: from "events come whenever the state says so (spurts allowed)" to "strongly spaced out". The "ease off when struggling" behaviour is part of that slider, not forced on |
| 16 | Core cast | Keep: story weight on 8–12 marquee people |
| 17 | Culture book | Merged into behavioural reputation (Topic 3 #26) — culture is earned; declared philosophies TBD later |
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
| Dated, decaying reasons in tooltips | **Changed** — + / − only, size estimated by coaches (2–3) |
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
| L1 | **Preferences** (was "home-team / warm-weather" traits) | **Every player has the full list of preferences**, each rated **1–20 from unimportant to highly important** (changed from 1–5). Preferences with a direction carry both (e.g. climate: **warm, 16/20**; market: big stage or quiet town). **Importance shifts slowly over time** (e.g. veterans care more about winning). They affect **interest in negotiations** and **general happiness with a team**. Draft list: hometown, original team, climate (warm / cold), market size (big stage / quiet town), scheme, home country (international players), **taxes / take-home pay** (added 2026-11-16, Topic 6). **Coaches have preferences too** (used when hiring / negotiating with staff). Fogged. **Full detail in pass 3** |
| L2 | Morale on the field | 5 levels, exponential: Happy (+1) · Content (0) · Unsettled (−2 key ratings) · Unhappy (~−5, occasional loafing on backside plays) · Checked out (−10 or worse; loafing, freelancing, ignoring play calls). High professionalism limits the dip and blocks loafing; low professionalism + low resilience worsen it |
| L3 | Spotting loafing | Yes — film and practice reports show it, and that clears the fog on his mood |
| L4 | Teammates on the field | A little: a checked-out WR lowers the QB's trust (fewer targets); an upset leader spreads unrest through his social group |
| L5 | Coach influence | _Pass 3 (Topic 2 P9): discipline and motivation are merged into one coach rating, **Influence** (motivation, discipline, man management, culture)._ It enforces the code of conduct, cuts loafing and penalties, softens bad news, lifts effort and scales morale reactions (#4a); strict coaches can still irritate high-ego players (personality). Head coach counts most; position coaches for their rooms |
| L6 | Meetings (all delegable) | **Camp opening:** one tone-setting message ("Championship or bust", "Development year", "Earn your spot") that sets expectations. **Weekly post-game:** 1–2 talking points (praise / criticise team or individuals, call out effort). **End of season:** **exit interviews with the captains and any player who requests one** (he may ask for a new role next year, etc.), plus a team review |
| L7 | Storyteller events | Contracts, locker room, media, staff, off-field, on-field (milestones, streaks, slumps), league |
| L7b | Boiling point | Hidden pressure per player, built from negative mood reasons; low resilience / professionalism fill it faster; thresholds let the storyteller fire events |
| L7c | Pacing slider | 1 (calm: at most one major event every ~4 weeks) to 5 (state-driven, bursts allowed); default 3 |
| L8 | Arrests and suspensions | In, realistic: league suspensions (conduct, banned substances), rare minor arrests, never lurid; earned through low professionalism; storyteller setting to turn them off |

## For pass 2
- Personality traits that affect mood (home-team, warm-weather…).
- Morale → on-field curve; which behaviours (loafing, freelancing) and how they're triggered.
- Discipline rating for coaches; how coaching ratings scale reactions.
- Meeting formats: camp opening, weekly post-game, end of season.
- Storyteller details: event list, how "boiling point" is measured, pacing slider range.
- Arrests / suspensions: in or out?

## Open questions (TBD, not blocking)
- Can a player's on-field loafing be spotted by coaches / film, and does it clear fog on his mood?
- Do teammates' moods affect each other on the field (e.g. a checked-out WR upsets the QB)?
