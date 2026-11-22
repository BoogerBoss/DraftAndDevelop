# #60 Tampering and early contact — proposal

_Status: **dropped by Rob 2026-11-22: tampering is out of the game.** Kept for the record only. What survives: a
pre-window interest word for your team (00 §13), permission to interview staff (#16), and the league office as
backlog #83 without tampering. Every number
is a placeholder to tune._

## Where things stand
- **02 E3 (approved):** before free agency, **back-channel feelers through agents carry no risk; actual negotiation
  does**: you choose how far to go and so how much risk to take (fine, lost pick or voided deal if caught).
- **03 #32:** in-season sounding out (tampering risk), then a formal pitch window before free agency with binding
  promises.
- **#40 (approved):** a legal negotiating window before free agency opens, verbal agreements that can fall through,
  the expiring-contracts stop; "tampering later".
- **Reputation (03 R4):** tampering is one of the tracked behaviours, shown as a front-office tag.
- **#42 (approved):** agents' professionalism (honesty) and media trait (leaks); relationships with your GM and you.
- **#53 (not designed):** the "caught" model for injury reports, meant to share this one.
- **Not designed:** what counts as each level of contact, its benefit, the chance of being caught, the penalties, AI
  teams tampering, being the victim, and coaches and staff.

## Principles
1. **A choice with odds:** going further gets you more and risks more; you see the risk before you act.
2. **Caught by someone, for a reason:** a complaint, a leak, a league check, never a hidden dice roll.
3. **Relationships first, then the league:** the people you crossed remember; the league punishes the serious cases.
4. **Same rules for AI teams,** so you can be the victim too.

## Part A: the engine

### A1. The contact ladder
| Level | What it is | What you get | Risk if caught |
|---|---|---|---|
| **Legal** | free agents in the negotiating window; requested interviews with staff; trade talks with teams | normal talks | none |
| **Feeler** | asking his agent whether he'd be interested, before the window | an interest word for your team (fogged) | none (02 E3) |
| **Early terms** | talking numbers with his agent before the window | a head start: a verbal agreement ready when the window opens, a place on his "considering" list | warning to a lost late pick |
| **Direct contact** | talking to a player under contract about joining you (in season or before the window) | his interest in you rises; his mood toward his own team may drop | fine and a lost pick; a voided deal if it led to one |

Each tampering action shows a **risk word** before you do it (#24's risk ladder: Low → High), from A3's odds.

### A2. Who tampers
- **You:** the Feeler and Early terms options sit on the player's page and the free-agency board before the window;
  Direct contact only on players under contract you're scouting. Your delegated GM never tampers unless you allow it.
- **AI teams:** by the GM's personality (low professionalism, high competitiveness and financial ambition tamper
  more, #44), the size of the prize (stars), and how desperate the need is (#10). Most AI GMs stay at Feeler.
- **Agents help or refuse:** a Close agent (#42) helps quietly; an honest one (high professionalism) refuses early
  terms; a leaky one (media trait) makes being caught likelier.

### A3. Getting caught
Each tampering contact can be found out by (placeholders):
- **A complaint:** his current team notices (he signs with you minutes after the window opens with a full deal; he
  goes quiet in extension talks) and files, by odds from their GM's competitiveness and their relationship with you.
- **A leak:** the agent or player talks, by their media trait; the media (#55) report it.
- **A league check:** deals agreed suspiciously fast are reviewed by odds.
- **Repeats:** each further case in a short span raises the odds for the next.
Being caught isn't certain even then: the league needs evidence (odds by the level of contact).

### A4. The cost
- **Relationships first:** the wronged team's GM drops (#9 §9 GM relationships), and its coaches; the agent too if
  he was dragged in against his will.
- **League penalties** by severity and repeats: **warning → fine → lost late pick → lost higher pick → voided deal**
  (only for direct contact that led to a deal). Lost picks come from the next draft.
- **Reputation:** a "Tampers" front-office tag (03 R4) that agents, free agents and AI GMs read.
- **The owner (#15):** lost picks and fines count in his review.
- **News** for every ruling.

### A5. Being the victim
- When another team tampers with one of yours, his interest in leaving rises and talks with him get harder.
- Your staff may **suspect it** (pro scouts, media, his agent's behaviour); you get a to-do: **file a complaint** or
  let it go. A complaint the league can't prove costs you a little with that GM.

### A6. Coaches and staff
- **Legal:** request permission to interview another team's coach or executive (the existing job-market rules, #16).
- **Tampering:** approaching them without permission, by the same ladder, catch odds and costs.
- AI teams do the same when they hire.

### A7. Fog
- You see your own risk word and what you learned; you never see AI teams' tampering unless it's caught or your staff
  suspect it.

## Part B: screens
- **Player page and free-agency board (before the window):** Feeler and Early terms actions with their risk word.
- **To-do:** "Your staff think Dallas has been in touch with Reyes" with file a complaint / let it go.
- **News:** rulings and penalties.
- **Front office page:** your tags, including "Tampers".

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Tampering rulings a season | a few, mostly warnings and fines; a lost pick every season or two |
| Deals agreed at the window's opening | many, as in real leagues (early terms are common and rarely punished) |
| Voided deals | very rare |
| GMs who tamper often | caught more over 10 seasons |

## Build notes
- Contact level per pair (team, player) with dates; catch rolls from complaints, leaks and league checks on their own
  seeded stream; penalties applied in the off-season pass or at once for voided deals.
- Hooks: #9 GM relationships, #42 agent traits, #44 GM personality, 03 R4 tags, #15 owner review, #16 staff
  permission.
- Export: risk words, rulings, tags. Headless first.

## Questions for Rob
1. **The contact ladder** (Legal, Feeler, Early terms, Direct contact) with what each gets and risks? _Recommend yes._
2. **A risk word before you act,** and your delegated GM never tampers unless allowed? _Recommend yes._
3. **AI teams tamper by GM personality, prize and need,** helped or refused by agents? _Recommend yes._
4. **Caught by a complaint, a leak or a league check,** needing evidence? _Recommend yes._
5. **Costs:** relationships first, then penalties from warning to voided deal, a "Tampers" tag, the owner and news?
   _Recommend yes._
6. **Being the victim:** your staff suspect it and you choose whether to file? _Recommend yes._
7. **Coaches and staff** on the same model, with permission to interview as the legal route? _Recommend yes._

## Suggested backlog items
- **The league office as an actor:** a commissioner and league staff who investigate (tampering, injury reports #53,
  agent discipline), rule, fine and suspend, and propose rule changes between seasons (#18); its own consistency
  and leanings.
- **Agent discipline:** the league fining or suspending agents for tampering or misleading teams (from #65, now
  parked; belongs here with the league office).
