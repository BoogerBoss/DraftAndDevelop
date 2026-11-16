# Topic 8 — Interface and Tools (Design)

_Status: **Pass 1 done** (2026-11-15) — broad decisions made; pass 2 (re-review, open questions, lore)
and pass 3 (final review, details, tweaks) to come. First needed: stage 4–7.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#8-interface-and-tools--pass-1-done)._

## Principles
- **No cliché inbox.** Information reaches you through people, places and the calendar, not a mail list.
- **Every number shows its source** (who estimated it, how confident).
- **Delegation is what makes the President role fun**, not a chore.
- **Saves never break.**

## Decisions

### A. Information and advisors
| # | Item | Decision |
|---|---|---|
| 8.1 | ~~Inbox~~ → **Alternative to the inbox** | **No traditional inbox.** Alternatives to choose from in pass 2 (see below). Whatever we pick must still sort Decision / FYI / Story and let you act in place |
| 8.2 | Advisor council | Keep: staff advice, accuracy and bias from their ratings / traits |
| 8.3 | Offseason checklist | Keep: calendar + checklist that explains each phase as it arrives |
| 8.4 | "Why" tooltips | Keep, fog-aware: source and confidence of every number |
| 8.5 | Layout | Keep: dense, fixed navigation, gamepad first, mouse / keyboard too, density modes |

**8.1 inbox alternatives (pick or combine in pass 2):**
- **Weekly staff briefing** — a short meeting each week (and at each offseason phase) where staff present
  the agenda: decisions, warnings, stories. You decide in the meeting.
- **Attention markers in context** — issues appear where they live (contract unrest on the player card,
  a depth-chart hole on the depth chart) plus one "needs you" bar.
- **Calendar deadlines** — decisions sit on the calendar with due dates; "sim to next decision" stops there.
- **Phone / messages from people** — agents, the owner and other GMs call or text; diegetic and personal.
- **Office hub** — a physical office where people come to your door. Atmospheric, but slower than lists.
- _Claude's lean: briefing + context markers + calendar deadlines, with phone calls for agents / owner /
  other GMs._

### B. History and presentation
| # | Item | Decision |
|---|---|---|
| 8.6 | News, stories, weekly awards, power rankings | Keep |
| 8.7 | Stats, records, history, transaction log | Keep |
| 8.8 | League almanac | Keep: everything cross-linked |
| 8.9 | Honours | Keep, later: retired numbers, ring of honour, HoF vote stories, contract history |
| 8.10 | Stat sanity checks | Keep, automated developer test against real-world ranges |

### C. Simulation and automation
| # | Item | Decision |
|---|---|---|
| 8.11 | Sim controls | Keep: week, to phase, to next decision |
| 8.12 | Fast multi-season sim | Keep, with auto-management for non-user teams |
| 8.13 | Delegation | **Core system** (agreed 2026-11-15: make-or-break for the President role, not an extra). Keep, central: hand any job to a named staff member; results from his ratings; must cut messages; one "who handles what" screen |

### D. Tools and saves
| # | Item | Decision |
|---|---|---|
| 8.14 | Editors | Keep, stage 7: players, teams, league, draft classes |
| 8.15 | Commissioner and difficulty | Keep: God Mode, multi-team control; difficulty split into on-field (sliders) and management (AI GM skill, fog strength, owner patience) |
| 8.16 | Import / export, mods | Import / export of leagues, rules, draft classes keep; mods later |
| 8.17 | Saves | Keep: multiple franchises, autosave, 30+ season soak tests, optional week rewind (off in ironman) |
| 8.18 | Scenario starts | **Long-term nice to have — the third game mode** (confirmed 2026-11-16) (after Franchise and Quick game), e.g. "rebuild a 2–15 team with no cap space" |
| 8.19 | Game-wide rules | Adopt the research lessons as rules for every topic (see MANAGEMENT.md) |

## Pool review (every item from MANAGEMENT.md Topic 8)
| Pool item | Result |
|---|---|
| Triage inbox | **Replaced** → inbox alternatives, pass 2 (8.1) |
| Advisor council | **Keep** (8.2) |
| Offseason calendar and checklist | **Keep** (8.3) |
| "Why" tooltips | **Keep**, fog-aware (8.4) |
| Dense gamepad-friendly layouts | **Keep** (8.5) |
| News feed, stories, awards, rankings | **Keep** (8.6) |
| Stat leaders, records, history, transactions | **Keep** (8.7) |
| League almanac | **Keep** (8.8) |
| Retired numbers, ring of honour, HoF stories | **Keep, later** (8.9) |
| Sim-stat sanity checks | **Keep** (8.10) |
| Sim week / phase / season | **Keep** (8.11) |
| Fast multi-season sim, auto-management | **Keep** (8.12) |
| Sim to next decision | **Keep** (8.11) |
| Delegation matrix | **Keep** (8.13) |
| Editors | **Keep** (8.14) |
| God Mode, multi-team, difficulty | **Keep** (8.15) |
| Import / export; mods | **Keep**; mods later (8.16) |
| Save / load multiple franchises | **Keep** (8.17) |
| Week rewind, robust saves, soak tests | **Keep** (8.17) |
| Challenge / scenario starts | **Keep — third game mode** (8.18) |

## For pass 2
- Choose the inbox alternative(s).
- Delegation screen design; which jobs can be delegated to whom.
- Scenario mode: first scenarios, how they're built (data).
- Difficulty presets for the management side.
