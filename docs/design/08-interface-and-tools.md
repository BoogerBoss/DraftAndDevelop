# Topic 8 — Interface and Tools (Design)

_Status: **Scoped** (2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(I1–I4). **Pass 3 done (X1–X8, v1 scope) — Scoped.** First needed: stage 4–7.
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#8-interface-and-tools--scoped)._

## Principles
- **No cliché inbox.** A to-do list of one-line actions, not a mail list (pass 2).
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
| 8.4 | "Why" tooltips | Keep, fog-aware: source and confidence of every number **Topic 9 6e: a click-to-open "Why?" drawer, not hover tooltips.** |
| 8.5 | Layout | Keep: dense, fixed navigation, gamepad first, mouse / keyboard too **(superseded by Topic 9: one dense PC layout first, controller layered on top)**, density modes. **Full layout: Topic 9 "The layout" (2026-11-18): command sidebar, screen row and pills, context column.** |

**8.1 inbox alternatives (pick or combine in pass 2):**
- **Weekly staff briefing** — a short meeting each week (and at each offseason phase) where staff present
  the agenda: decisions, warnings, stories. You decide in the meeting.
- **Attention markers in context** — issues appear where they live (contract unrest on the player card,
  a depth-chart hole on the depth chart) plus one "needs you" bar.
- **Calendar deadlines** — decisions sit on the calendar with due dates; Continue (Topic 9) stops there.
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
| 8.11 | Sim controls | **Replaced by Topic 9 Seg 1** (Continue, next-stop box, sim to a date / Fast-forward, hard stops; Rob 2026-11-18) |
| 8.12 | Fast multi-season sim | Keep, with auto-management for non-user teams |
| 8.13 | Delegation | **Core system** (agreed 2026-11-15: make-or-break for the President role, not an extra). Keep, central: hand any job to a named staff member; results from his ratings; must cut messages; one "who handles what" screen |

### D. Tools and saves
| # | Item | Decision |
|---|---|---|
| 8.14 | Editors | Keep, stage 7: players, teams, league, draft classes |
| 8.15 | Commissioner and difficulty | Keep: God Mode, multi-team control; difficulty split into on-field (opponent AI level, Topic 7 V4 — _pass 3 X1_) and management (AI GM skill, fog strength, owner patience) |
| 8.16 | Import / export, mods | Import / export of leagues, rules, draft classes keep; mods later |
| 8.17 | Saves | Keep: multiple franchises, autosave, 30+ season soak tests, ~~optional week rewind (off in ironman)~~ **no rewind, no ironman (Topic 9 7c)** |
| 8.18 | Scenario starts | **Long-term nice to have — the third game mode** (confirmed 2026-11-16) (after Franchise and Quick game), e.g. "rebuild a 2–15 team with no cap space" |
| 8.19 | Game-wide rules | Adopt the research lessons as rules for every topic (see MANAGEMENT.md) |

## Pool review (every item from MANAGEMENT.md Topic 8)
| Pool item | Result |
|---|---|
| Triage inbox | **Replaced** → inbox alternatives, pass 2 (8.1) |
| Advisor council | **Keep** (8.2) |
| Offseason calendar and checklist | **Keep** (8.3) |
| "Why" tooltips | **Keep**, fog-aware (8.4); click-to-open drawer (Topic 9 6e) |
| Dense gamepad-friendly layouts | **Keep** (8.5); PC-first since Topic 9 |
| News feed, stories, awards, rankings | **Keep** (8.6) |
| Stat leaders, records, history, transactions | **Keep** (8.7) |
| League almanac | **Keep** (8.8) |
| Retired numbers, ring of honour, HoF stories | **Keep, later** (8.9) |
| Sim-stat sanity checks | **Keep** (8.10) |
| Sim week / phase / season | **Keep**, as Topic 9's controls (8.11) |
| Fast multi-season sim, auto-management | **Keep** (8.12) |
| Sim to next decision | **Keep**, as Topic 9's Continue (8.11) |
| Delegation matrix | **Keep** (8.13) |
| Editors | **Keep** (8.14) |
| God Mode, multi-team, difficulty | **Keep** (8.15) |
| Import / export; mods | **Keep**; mods later (8.16) |
| Save / load multiple franchises | **Keep** (8.17) |
| Week rewind, robust saves, soak tests | **Keep** (8.17); **rewind dropped (Topic 9 7c)** |
| Challenge / scenario starts | **Keep — third game mode** (8.18) |

## Pass 2 (done 2026-11-16)
| # | Item | Decision |
|---|---|---|
| I1 | Inbox (8.1) | **Inbox is back — as a to-do list, not mail.** Nobody reads full emails, so every item is **one line with an action**: decisions with due dates first, then short FYI and story headlines (sorted Decision / FYI / Story). Act in place (each item opens where it lives — the player card, the depth chart); done items disappear; delegated jobs only add a summary line. Deadlines feed "sim to next decision". **Every decision item carries three helpers:** (1) **a recommendation** from the staff member who owns that job (quality follows his ratings), (2) **"More info"** — a plain explanation of what this is and why it matters (e.g. what the supplemental draft is), and (3) **"Delegate"** — hand this item, or this whole kind of item, to the staff member from now on (sets the job's mode on the delegation screen) |
| I2 | Delegation screen | One "Who handles what" screen. Each job has an owner and a mode — **Do it** (summary only) / **Propose, I approve** / **Me** — plus policies (e.g. "re-sign under $X", "never trade first-round picks", "nobody over 30 on long deals"); results follow that person's ratings. Defaults: depth chart → **you** (delegable to the head coach; Rob 2026-11-26) · meetings → head coach · practice plan → the running offence / defence practice duty holders (04 #9, #22) · joint practices → you (delegable to the head coach, #19) · game plan, play-calling → coordinators · injury report → team doctor (or HC) · scouting assignments, draft board → director of player personnel · draft picks, contracts, re-signings, FA, waivers, practice squad → GM (with your policies) · trades → GM, your approval above a set value · front-office hiring → GM · assistant coaches → HC · press → PR director · ticket prices, marketing → marketing and sales director · sponsors, naming rights → marketing and sales director (partnerships merged in, Topic 6 pass 3) · budget allocation → CFO |
| I3 | Management difficulty presets | Easy / Normal / Hard / Brutal / Custom across AI GM skill, fog strength, owner patience and negotiation toughness; on-field difficulty = opponent AI level (Topic 7 V4); realism sliders separate (X2) |
| I4 | Scenario mode | Long-term nice to have; first scenarios and data format deferred to pass 3 or later |

## Pass 3 (done 2026-11-16) — Scoped
| # | Item | Decision |
|---|---|---|
| X1 | Difficulty in one place | Setup has two pickers: **on-field** = opponent AI level (Topic 7 V4); **management** = Easy–Brutal presets (I3). Replaces the old "on-field sliders" wording |
| X2 | League sliders (not difficulty) | Realism settings under Custom: injury rate, penalty rate, fatigue, **rust strength** (Topic 4 T2) and **official error rate — which can only be lowered from realistic** (fewer errors, never more); weather on/off is a nice-to-have. **Per-skill gameplay sliders (Topic 1) apply only to snaps played at the Play level and never change grades, development or value** (Rob 2026-11-18). Defaults are realistic |
| X3 | To-do list details | Urgent items stop Continue (Topic 9); **snooze** up to the deadline; FYI and story lines clear after a week; filters Decision / FYI / Story / department. A missed deadline → the owning staff member decides, and you see what he did |
| X4 | Advisor council | Each item's recommendation comes from the job's owner; **"Ask staff"** shows 2–3 other views when staff disagree (e.g. GM vs HC on a trade), each from that person's ratings and biases **Topic 9 6g (Rob 2026-11-18): advice is one Suggestions component; "Ask staff" becomes a suggestion and the 2–3 dissenting views are dropped.** |
| X5 | Accessibility | **Low priority:** shapes / icons alongside confidence and grade colours, text size, full remapping, subtitles |
| X6 | Saves | One save per franchise, set history stored per save (Topic 1). **Changed (Topic 9 7c, Rob 2026-11-18): no week rewind and no ironman mode; autosave after every major event (end of a game, end of each offseason phase) so you're locked into results by default; save points are a setting.** _Was: 3 rotating autosaves, week rewind (off in ironman)._ **Versioned save files that migrate forward**; "saves never break" enforced by tests |
| X7 | Sim speed target ⚙ | Whole-league season in about a minute or less; 30-season soak overnight at most. Measured at build time |
| X8 | Scenario mode | Long-term nice to have. First ideas: rebuild a 2–15 team with no cap space · one last run with an ageing QB · fix a toxic locker room · new owner wants a winner now. Built as a saved league + goals + constraints (data) |

### Version-1 scope
| System | Version 1 | Later | Stage |
|---|---|---|---|
| To-do list (recommendation / more info / delegate, snooze, filters) | Full | — | 4–5 |
| Delegation screen with policies | Full | More policy types | 5 |
| Advisor council ("Ask staff", now **Suggestions**, Topic 9 6g) | Full | — | 5 |
| Offseason calendar and checklist | Full | — | 4 |
| "Why" tooltips (fog-aware) | Full | — | 5 |
| Layout (dense, PC first, controller layered on, density modes) | Full | — | 4–7 |
| Accessibility | Basics | Full set (low priority) | 7+ |
| News, stories, weekly awards, power rankings | Full | — | 6 |
| Stats, records, history, transaction log, almanac | Full | — | 4–6 |
| Honours (retired numbers, ring of honour, HoF stories) | — | Later | 7 |
| Stat sanity checks (developer tests) | Full | — | 3 |
| Sim controls, fast multi-season sim, auto-management | Full | — | 4–5 |
| Difficulty pickers, league sliders | Full | — | 4–6 |
| Saves (versioned, autosave after major events; no rewind or ironman, Topic 9 7c) | Full | — | 4 |
| Editors (players, teams, league, draft classes) | Full | — | 7 |
| Import / export (leagues, rules, draft classes) | Full | Mods | 7 |
| Commissioner / God Mode, multi-team control | Full | — | 7 |
| Scenario mode | — | Long-term nice to have | 8+ |

## For pass 2
- Choose the inbox alternative(s).
- Delegation screen design; which jobs can be delegated to whom.
- Scenario mode: first scenarios, how they're built (data).
- Difficulty presets for the management side.
