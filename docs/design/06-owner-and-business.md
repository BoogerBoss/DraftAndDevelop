# Topic 6 — Owner and Business (Design)

_Status: **Pass 1 done** (2026-11-15) — broad decisions made; pass 2 (re-review, open questions, lore)
and pass 3 (final review, details, tweaks) to come. First needed: stage 6+.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#6-owner-and-business--pass-1-done)._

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
| 7 | Budget | **Owner sets the total and a minimum per area** (staff, scouting, medical, facilities, travel, marketing, etc.). **You allocate everything above the minimums** wherever you see fit — facilities, a free agent's bonus, more scouts. Minimums protect you from starving a department. **Massive funds must not go to one area**: facility upgrades go **one level at a time and take build time** (about a season), so spending spreads out |
| 8 | Cash vs cap | Keep (full cap model): signing bonuses cost real cash up front from your budget; the owner's total can sit below the cap |
| 9 | Revenue | **Keep, full, not thin.** Tickets, merchandise, media, sponsors, concessions etc., driven by market size, winning, fan approval, stars, stadium **and your business staff**: a **business lead (CFO / president of business ops)** with sub-roles (e.g. **marketing**, ticketing / sales, partnerships) who are hired staff with ratings (Topic 2) and **actually move revenue**. Delegable. **Business staff have distinct strengths and drawbacks**, e.g. a marketer great at retaining fair-weather fans but poor at selling tickets; a CFO who gets discounts on facility costs but has a drawback elsewhere. Rating lists in pass 2 |
| 10 | Ticket prices and business levers | **In scope, fully, in detail.** Ticket pricing, merchandise, marketing campaigns and other business levers are yours. Each must have a real trade-off. **Ticket pricing uses a real demand model** (price vs attendance vs fan approval vs home-field atmosphere), so "always max price" never wins |
| 11 | Business layer setting | **Keep:** off / light / full at league setup, so a player who only wants football can hand business to the business staff or switch it off |
| 12 | International teams | One currency; local taxes as an FA factor TBD in pass 2; international markets have their own traits |

### C. Fans and popularity
| # | Item | Decision |
|---|---|---|
| 13 | Fans | Keep: winning, stars, rivalries, your behaviour. **More factors in pass 2, e.g. marketing**, ticket prices |
| 14 | Player popularity | Keep: marketability drives fans and merchandise |
| 15 | Sponsors | **TBD later.** Obligations may cost something (e.g. practice time). **Sponsors can affect the fan base positively or negatively** (a popular local brand vs an unpopular one) **Stadium naming rights (agreed 2026-11-16, Topic 1 pass 2):** sponsor stadium names change when deals end; you (or business staff) can sell naming rights, even on a local-name stadium — revenue vs fan unhappiness |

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
| Sponsors with obligations | **TBD later**, can move the fan base (15) |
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
- **No massive funds in one area:** facility upgrades are one level at a time with build time (#7).
- **Business layer setting kept** (#11).
- **Ticket demand model:** agreed (#10).
- **Scope:** business builds after core football management (stage 6+); **how full it gets is decided
  then**.

## For pass 2
- End-of-season owner review format; can you negotiate budget there?
- One-off owner conversations (e.g. going over budget for a free agent): when allowed, what it costs.
- Is there also a per-area maximum, or are build times enough?
- Budget areas and how minimums are set (owner personality, market size).
- Revenue model and every business lever with its trade-offs.
- Business staff roles and ratings, each with strengths and drawbacks.
- Fan factors incl. marketing; sponsor effects on fans.
- Local taxes as an FA factor.
