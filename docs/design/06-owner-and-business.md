# Topic 6 — Owner and Business (Design)

_Status: **Scoped** (2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(O1–O9). **Pass 3 done (U1–U10, v1 scope) — Scoped.** First needed: stage 6+.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#6-owner-and-business--scoped)._

## Principles
- **You run everything; the owner holds you accountable.** As President of Football Operations you have the
  powers of a CEO / CFO / GM combined — football *and* business. The owner and board give you a budget
  and goals, and judge you on results. That's where the stakes come from.
- **No requests, no begging.** You don't ask the owner for things during the year. You hit your goals
  with what you're given, and you choose how to spend it.
- **Business choices must matter.** Ticket prices, marketing, staff — every lever visibly changes revenue,
  fans or the team (no pointless knobs).
- **Guardrails, not hand-holding.** Budget minimums per area stop you ruining a department through
  ignorance or dumping everything into one area.

## Decisions

### A. The owner
| # | Item | Decision |
|---|---|---|
| 1 | Owner as a person | Keep: generated owner with personality (patient / impatient, frugal / spender, win-now / long-term, hands-off / meddling, pride / profit). Can change via team sale (later crisis) |
| 2 | Owner goals | Keep: tiered primary / secondary / stretch each season + multi-year vision; goals beyond winning (develop the QB, playoffs, profit, fan approval, drafting) |
| 3 | Job security | Keep: standing with the owner, warning before firing; patience from personality and market size |
| 4 | ~~Requests to the owner~~ → **End-of-season owner review** | **No in-season requests.** You're the one who decides how to spend. **Left open:** an **end-of-season review** with the owner — performance against goals, where goals go next, and possibly the place to ask for more money. **Also left open: specific one-off conversations with the owner**, e.g. asking to offer a free agent more than the budget allows. Detail in pass 2 |
| 5 | Owner meddling | Keep: through the storyteller (pacing slider applies) |
| 6 | Owner mode | **Out.** Your role already has all the owner's operating responsibilities; you stay answerable to the owner / board so there are stakes |

### B. Money
| # | Item | Decision |
|---|---|---|
| 7 | Budget | **Owner sets the total and a minimum per area** (staff, scouting, medical, facilities, travel, marketing, etc.). **You allocate everything above the minimums** wherever you see fit — facilities, a free agent's bonus, more scouts. Minimums protect you from starving a department. ~~Facility upgrades one level at a time~~ → _pass 3 (U5): you can jump straight to any level, but the cost rises steeply, so a big jump is a heavy financial burden_ |
| 8 | Cash vs cap | Keep (full cap model): signing bonuses cost real cash up front from your budget; the owner's total can sit below the cap |
| 9 | Revenue | **Keep, full, not thin.** Tickets, merchandise, media, sponsors, concessions etc., driven by market size, winning, fan approval, stars, stadium **and your business staff**: a **business lead (CFO / president of business ops)** with sub-roles (e.g. **marketing**, ticketing / sales, partnerships) who are hired staff with ratings (Topic 2) and **actually move revenue**. Delegable. **Business staff have distinct strengths and drawbacks**, e.g. a marketer great at retaining fair-weather fans but poor at selling tickets; a CFO who gets discounts on facility costs but has a drawback elsewhere. Rating lists in pass 2 |
| 10 | Ticket prices and business levers | **In scope, fully, in detail.** Ticket pricing, merchandise, marketing campaigns and other business levers are yours. Each must have a real trade-off. **Ticket pricing uses a real demand model** (price vs attendance vs fan approval vs home-field atmosphere), so "always max price" never wins |
| 11 | Business layer setting | **Keep:** off / light / full at league setup, so a player who only wants football can hand business to the business staff or switch it off **Topic 9 7a: now Off / Delegate / Full, switchable any time.** |
| 12 | International teams | One currency; local taxes as an FA factor TBD in pass 2; international markets have their own traits |

### C. Fans and popularity
| # | Item | Decision |
|---|---|---|
| 13 | Fans | Keep: winning, stars, rivalries, your behaviour. **More factors in pass 2, e.g. marketing**, ticket prices |
| 14 | Player popularity | Keep: marketability drives fans and merchandise |
| 15 | Sponsors | **In (Rob 2026-11-18)**, to be designed with staff and marketing (00 design backlog #29). Obligations may cost something (e.g. practice time). **Sponsors can affect the fan base positively or negatively** (a popular local brand vs an unpopular one) **Stadium naming rights (agreed 2026-11-16, Topic 1 pass 2):** sponsor stadium names change when deals end; you (or business staff) can sell naming rights, even on a local-name stadium — revenue vs fan unhappiness |

### D. Stadium and relocation
| # | Item | Decision |
|---|---|---|
| 16 | Stadium projects | Later: long owner / city projects, revenue, can change stadium profile |
| 17 | Relocation | Later (Topic 1 #17) |

### E. Principle
| # | Item | Decision |
|---|---|---|
| 18 | No pointless knobs | Keep, game-wide rule |

## Pool review (every item from MANAGEMENT.md Topic 6)
| Pool item | Result |
|---|---|
| Owner goals and job security | **Keep** (2–3) |
| Tiered owner goals | **Keep** (2) |
| Multi-year vision; board requests costing goodwill | Vision **keep**; requests **changed** → end-of-season review (4) |
| Budget below revenue split across areas | **Changed** — owner minimums per area, you allocate the rest (7) |
| Budget, ticket prices, stadium, fans, revenue | **Keep, full detail** (9–10, 13, 16) |
| Each finance line switchable off | **Keep** (11) |
| Sponsors with obligations | **In**, design pending (15), can move the fan base |
| Marketability / popularity | **Keep** (14) |
| Caution: knobs that change nothing | **Keep as a rule** (18) |

Added during scoping: you as combined football + business head (principles), end-of-season owner review
(4), owner mode out (6), per-area minimums (7), business staff with real impact (9), full ticket /
business levers (10), marketing as a fan factor (13).

## What this means for code
- A finance model (revenue streams, expenses, budget areas with minimums) in the management data layer,
  tested headless like everything else.
- Business staff use the same people / development model as football staff (Topic 2).
- Attendance and atmosphere could feed home-field advantage in the sim (via a match-context value).

## Pushback — resolved 2026-11-15
- **Role name:** combined into **President of Football Operations** (updated across docs).
- **No massive funds in one area:** ~~facility upgrades one level at a time~~ → _pass 3 (U5): any level can be bought directly, at a steeply rising cost; per-area maximums (O3) still apply._
- **Business layer setting kept** (#11).
- **Ticket demand model:** agreed (#10).
- **Scope:** business builds after core football management (stage 6+); **how full it gets is decided
  then**.

## Pass 2 (done 2026-11-16)
Already answered: all USD (Topic 1 #13b — replaces #12's currency note); stadium naming rights (#15).

| # | Item | Decision |
|---|---|---|
| O1 | Owner review | **End of season:** report card vs goals, owner's verdict (standing up / down), next season's goals (you can suggest emphasis), next year's budget from revenue + personality; **one pitch for extra money in a specific area** (rejected pitch costs a little standing). **Mid-season: when your standing drops to "low", the owner calls an emergency meeting** (Rob 2026-11-18, as U4) — repeated or severe underperformance can **get you fired** |
| O2 | One-off owner conversations | Only at key moments (FA, trade deadline, a star's extension, a facility opportunity); **max 2 per season**; answer yes / no / yes-with-a-condition, and the condition becomes a goal; missing it costs standing |
| O3 | Per-area limits | **The owner sets a minimum and a maximum per area**, plus build times and diminishing returns |
| O4 | Budget areas | Football staff, scouting, medical and performance, facilities, travel and operations, marketing, business staff, player cash (signing bonuses). Owner personality sets the total and the limits, adjusted for market size |
| O5 | Revenue and levers | Tickets (price per tier, season vs single — demand model incl. home-field atmosphere) · premium seating / suites (money vs a quieter crowd) · concessions (profit vs experience) · merchandise (pricing, campaigns, star jerseys — trading a star hurts sales) · media (league TV deal shared equally; no lever) · sponsors (money vs obligations and fan reaction; naming rights) · playoff revenue |
| O6 | Business staff (skills 1–20, a strength and a drawback each) | **President of business operations / CFO** (lead: cost control, forecasts, budget talks) · **Marketing and sales director** (combined: brand, fan retention, campaigns, ticket and premium sales; **also partnerships — sponsors, naming rights**, pass 3) · **PR / communications director** (crises, media relations, players with a high media trait). Skill lists: pass 3 |
| O7 | Fan base | **Seven fan types** (based on Football Manager's supporter profile, FM23): **Hardcore** (most loyal; identity, rivalries, effort; season tickets, loudest atmosphere) · **Core** (winning over a few years, fair prices; bulk of tickets / merch) · **Family** (patient; affordable tickets, family-friendly stadium; concessions, merch, grow into core fans) · **Fair-weather** (follow results now; big swings) · **Corporate** (premium seating, facilities, brand; suites revenue, quiet crowd) · **Casual** (stars, entertainment, marketing; merch spikes) · **International** (follow from abroad; merchandise and TV, rarely tickets — matters for the European and Mexico City teams; **grown by games played abroad and by international players on the roster, especially a foreign star**). Each team's mix comes from market size, set history and region; your decisions shift it (prices, suites, winning, trading stars). **Fan confidence** meter beside owner standing; home **atmosphere** comes mostly from hardcore and core fans and feeds home-field advantage |
| O8 | Sponsors | Offers with value, length, obligations (e.g. appearances cost practice time) and fan reaction; a good marketing and sales director brings better offers (partnerships merged into that role, pass 3 U2) |
| O9 | Local taxes | Each city has a tax level (data): none / low / medium / high. **Taxes are a player and coach preference** (Topic 5 L1): how much take-home pay matters to him in negotiations. All USD |

## Pass 3 (done 2026-11-16) — Scoped
| # | Item | Decision |
|---|---|---|
| U1 | Business staff ratings | **Use the existing 5 business ratings** (negotiation, cap management, trades, relationships, organisation) — no new rating group (staff total was 24; **33 since the coaching group sliders, Topic 2 P9**) |
| U2 | Business roles | **Three roles:** **President of business operations / CFO** (organisation, negotiation, cap management for budgets) · **Marketing and sales director** (absorbs the partnerships director: brand, fans, tickets, suites, merchandise, sponsors, naming rights — relationships, negotiation, organisation) · **PR / communications director** (relationships, organisation). Each has **one strength and one drawback** (e.g. "Discount hunter": cheaper facility costs, weaker sales) that set them apart beyond ratings |
| U3 | Owner personality | 5 scales, stored 1–20, **shown as words** (Rob 2026-11-18): patience · spending (frugal ↔ spender) · time horizon (win-now ↔ long-term) · involvement (hands-off ↔ meddling) · motive (pride ↔ profit). Generated per team, a little fogged at first |
| U4 | Owner standing | 5-step label (very low → very high) plus trend arrow. Emergency meeting at "low"; fired after a spell at "very low" or a severe miss. Patience and market size set how fast it moves |
| U5 | **Facilities** | **Training facility** (development) · **medical centre** (recovery, injury prevention) · **film and analytics room** (game preparation, fog) · **weight room / performance centre** (physical growth, wear) · **stadium amenities** (revenue, family and corporate fans). Levels 1–5. **You can buy any level directly** (e.g. 1 → 5 at once), but **cost rises steeply with each level jumped**, so a big jump is a heavy financial burden you usually can't afford (it must fit the facilities budget or need a one-off owner talk, O2). Building takes time (~a season). **Facilities decline progressively over time no matter what you spend** — they age and need reinvestment to stay at their level |
| U6 | Budget from revenue | Revenue minus the owner's share (profit-minded owners keep more) = total budget. League rule: player cash spending must meet the 90% cash floor (pro rules review), whatever the owner's personality |
| U7 | Business layer setting (#11) | **Off:** fixed budget, no revenue screens. **Light:** business staff run the levers; you set priorities (e.g. "fill seats" vs "maximise profit"). **Full:** everything is yours. **Topic 9 7a (Rob 2026-11-18): renamed Off / Delegate / Full, switchable any time; Delegate runs through the normal delegation system (business jobs owned by the president of business operations / CFO)**. **When Off, the Business section still shows, with the parts that are off greyed out; owner and facilities stay usable** (Rob 2026-11-18) |
| U8 | Rising cap | The cap grows with league-wide revenue (rules data) |
| U9 | Parked | Team sale / owner change, stadium projects, relocation: later |
| U10 | Numbers ⚙ | Ticket demand curve, budget sizes, revenue mix, facility costs and decline rate: tuned at build time |

### Version-1 scope
| System | Version 1 | Later | Stage |
|---|---|---|---|
| Owner (personality, goals, standing, firing) | Full | Team sale | 6 |
| End-of-season review, emergency meeting, 2 one-off talks | Full | — | 6 |
| Budget areas with min / max | Full | — | 6 |
| Facilities (5 types, any-level purchase, build time, decline) | Full | More types | 6 |
| Revenue streams and levers | Tickets, suites, concessions, merchandise, TV, playoffs | Sponsors and naming-rights deals | 6 → 7 |
| Ticket demand model | Full | Tuning | 6 |
| Business staff (3 roles, strengths / drawbacks) | Full | — | 6 |
| Fan types (7), fan confidence, atmosphere → home field | Full | — | 6 |
| Business layer setting (off / delegate / full, Topic 9 7a) | Full | — | 6 |
| Local taxes | Full (data + preference) | — | 6 |
| Stadium projects, relocation, team sale | — | Later | 7+ |

## For pass 2
- End-of-season owner review format; can you negotiate budget there?
- One-off owner conversations (e.g. going over budget for a free agent): when allowed, what it costs.
- Is there also a per-area maximum, or are build times enough?
- Budget areas and how minimums are set (owner personality, market size).
- Revenue model and every business lever with its trade-offs.
- Business staff roles and ratings, each with strengths and drawbacks.
- Fan factors incl. marketing; sponsor effects on fans.
- Local taxes as an FA factor.
