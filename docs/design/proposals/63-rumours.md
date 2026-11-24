# #63 Rumours as one system — proposal

_Status: **Rob's answers 2026-11-24: Q1, Q2, Q6 yes; Q4 no (no testing: rumours are headlines you read); Q5 no (no planting by anyone: only real leaks); Q3 yes (keep both). Approved.** See "Rob's answers" at the end; they override Parts E and F. Group 7, the outward layer: #63 first, then #55 reporters and
#56 players' posts, which plug into it as sources. Every number is a placeholder to tune. Built on #10 §6 (rumours from
real activity), #42 (agent leaks), #5 (ties), #41 (media approval), #24 (likelihood words), 09 5b (the trade block's
Rumours filter), 02 E4 (poisoning the water)._

## Where things stand
- **Built (`news.cpp add_rumour`, `rumour_week`; AV8):** real activity leaks as a rumour by a chance per kind
  (shopping, cut candidate, free-agent interest, holdout, extension stalled, agent leak), higher in the offseason.
  Each has a **fixed** likelihood word set by its kind. Agents' leaks (#42) can be inflated.
- **Missing:** everyone sees the same rumours with the same word. Accuracy doesn't depend on who told you. Rumours never
  fade, can't be tested, aren't tracked as right or wrong, and do nothing to anyone. Planting is only a backlog line
  (02 E4, nice to have).
- Rumours are scattered across #9 §9, #10 §6, #42, #55 and 02 E4. #42 A8 gave the system to this item and kept only
  agent leaks as a source.

## Principles
- **A rumour is a report about something real.** Every rumour comes from real activity, ongoing or ended, or from a
  person planting it on purpose. Nothing is invented at random.
- **Who told you matters more than what they said.** Accuracy belongs to the source, a person where possible (the
  one person model): your scouts, another GM, an agent, a reporter (#55), a player (#56).
- **The word you see is your staff's read, not the truth.** Words, never numbers.
- **Odds, not caps.** The same rules apply to AI teams, which act on rumours too.

## Part A: what a rumour is
One store (extending today's `Rumour`):
| Part | What it holds |
|---|---|
| **Claim** | team, player, other team, kind ("Columbus shopping CB Ellery") |
| **Truth (hidden)** | **True** (the activity is live) · **Stale** (it was true and has ended) · **Inflated** (real, but bigger than it is: "interested" told as "close to a deal") · **False** (planted) |
| **Source** | who started it, plus how it reached you |
| **Reach** | **Private** (told to you only) or **Public** (everyone: other GMs, players, fans) |
| **Your read** | a likelihood word (#24 ladder E) from your staff |
| **Age** | when it started; it fades |

**New kinds** beyond the built six: trade talks open or dead, a player who wants out, extension close, coach and GM
interviews, an injury worse than reported (#53), and locker-room trouble (a public break or a demand, #6).

## Part B: sources and how accurate each is
| Source | Reach | Accuracy comes from | Can inflate or plant |
|---|---|---|---|
| **Your pro scouts / director of player personnel** (the pro report) | private | their Scouting ratings, as for every report | no |
| **Other GMs** | private | **his tie with you** (#5): Good or Close GMs tell you true things; Wary or Hostile ones may steer you wrong | yes (AI GMs, by their Media trait) |
| **Agents** (#42, built) | private or public | his **honesty** and his tie with you | yes (built) |
| **Media** | public | a single league-media source until #55 makes reporters people with track records | inflate (hot-take outlets, #55) |
| **Players** (#56, later) | public | hints from posts | no |
| **Leaky front offices** | public | a team's own people leak its activity (the owner's and staff's Media trait) | no |

- **Your own team leaks too.** Your talks can go public through your staff, the other team or the agent.
- **"The GM's Relationships rating" in 09 5b** becomes **your ties with other GMs**. The rating seeds those ties (one
  person model).
- **Accuracy is odds:** a better source delivers more True and fewer Stale or Inflated rumours. A source's
  **track record** builds up as its rumours come true or fall apart ("His tips have been right about half the time").

## Part C: your read (the word you see)
- Your staff's likelihood word combines the source's track record with **corroboration**. Two independent sources add
  a lot; the same source repeating itself adds little.
- **Fog:** a poor director of player personnel reads a Stale rumour as Likely. A good one spots it ("Old news: they
  talked in March").
- The word is shown with its source and age ("Columbus shopping CB Ellery · Likely · from a GM you're close to · 3 days
  ago").

## Part D: spread and fade
- **Private → public:** a private rumour can go public each week, more likely near the deadline and in the offseason
  (built boost), and more likely through leaky sources.
- **Fade:** a rumour that isn't refreshed fades over about **2–4 weeks** (placeholder) and drops off the feed. A fresh
  report on the same claim renews it.
- **Resolution:** a rumour that **comes true becomes news** (built) and marks its source right. One whose activity
  ended without it happening becomes **Stale**, and is marked wrong once the window shuts (the deadline passes, he
  signs elsewhere).

## Part E: testing a rumour
- **Call the team** (built in 09 5b): their GM's real answer, coloured by his honesty and his tie with you. A GM can
  deny a true rumour as a bargaining stance ("We're not shopping him", while he is), so a denial is a word, not proof.
- **Ask the agent** (#42): honest agents confirm or deny; others play it for leverage.
- **Have your scouts dig:** a pro-scout assignment (09 5g) on the claim. It takes days, costs scout time and returns a
  better read.
- **A test can leak** ("Denver called about Ellery"). That's a rumour about you.
- No money cost and no caps.

## Part F: planting (poisoning the water, 02 E4)
- **Who plants:** agents (built), AI GMs (by their Media trait and philosophy, at low odds), and **you**, through a
  **"Leak to the press"** action with a short list of claims: interest in a free agent, shopping a player to test the
  market, "we're happy with our starter", or a rival's cap trouble.
- **What it costs:** each plant has **odds of being caught**, higher the more false it is and the better the reporters
  (#55). If caught: a media approval reason (#41, "caught planting stories"), a reason on the ties with the player it
  was about (#5), and credibility with agents (#42).
- A true leak (you really are shopping him) is never "caught". It just costs what any public rumour costs (Part G).

## Part G: what rumours do
| Who | Effect | Through |
|---|---|---|
| **The player** | a public rumour that he's shopped or a cut candidate gives a morale reason ("Heard he's on the block"), sized by ego and loyalty; **talking to him first** (#88) softens it | morale (#87 F2) |
| **Teammates** | a public rumour about a leader leaving touches his friends a little | #5 spread |
| **Fans** | a public star-trade rumour dips fan confidence a little | MG32 |
| **AI GMs** | they read public rumours and their own private sources like you do, so calls follow rumours | #10 decision loop |
| **The market** | a public "teams interested" rumour raises a free agent's ask a little (agents use it) | #42, #45 |
| **Media approval** | caught plants and caught lies | #41 media reasons |
| On the field | nothing | — |

## Part H: what you see
- **News → Rumours:** a feed with claim, word, source and age; filters (about my team, my targets, deadline). **Test it**
  opens the call, agent or scout options.
- **Trade block → Rumours toggle** (09 5b, unchanged) now shows each one's source and word.
- **Pro report:** the director's rumour section with his read ("Old news", "Agent talking it up").
- **Player page:** "Rumours about him".
- **Sources:** each source's track record as words on its person page (#71).

## Part I: AI teams
The same rules. AI GMs get private tips through their own ties and scouts, read public rumours with their own staff's
fog, test them by calling, and plant by their Media trait.

## Soak checks (placeholders)
- Rumours a team-week: about 1–3 in season and 3–6 around the deadline and in the offseason.
- Share True by source: good scouts and Close GMs about 70–85 %; Hostile GMs and loose agents about 30–50 %; overall
  about 55–65 %.
- About 40–60 % of completed trades were rumoured first.
- Morale hits from rumours: a small share of the league's unhappiness (#87 F5: no single reason dominates).
- Caught plants: you reach Low media approval only if you plant often.

## Build notes
- `Rumour` gains truth, source person, path, reach, first and last seen, a resolved state and your read. Fade and
  resolution are checked weekly.
- A per-source track record on the person.
- Private delivery by source (scouts and ties), going public by odds, testing actions (call, agent, scout
  assignment), planting with catch odds, and the effects in Part G as reasons in existing systems.
- `rumours.json`: kinds, leak odds, source accuracy, fade, corroboration, catch odds, effect sizes.
- Exports: the feed, the trade block's toggle, the pro report section, player page, track records.

## Questions for Rob
1. **Rumours only from real activity or deliberate plants**, never invented at random?
2. **Accuracy by source, with a track record**, and the GM source read through your tie with that GM, replacing
   "the GM's Relationships rating"?
3. **Private vs public:** your scouts', GMs' and agents' tips are yours alone until they leak; media rumours everyone
   sees?
4. **Testing** by calling the team, asking the agent or sending a scout, where a GM can deny a true rumour?
5. **You can plant** through "Leak to the press", with odds of being caught and costs to media approval, ties and
   credibility? (02 E4 called this nice to have; it could wait.)
6. **Rumours do things:** a morale reason for a player who hears he's shopped (softened if you talked first), a small
   dip in fan confidence, AI calls following rumours, and free agents' asks rising a little?

## Suggested backlog items
- **Reporter credibility rankings:** a public league table of which reporters' calls come true, with #55.
- **Deadline-day and draft-day rumour mill:** a live rumour ticker during the live events (09 5c), with #38.
- **Denials and "no comment":** your public answers to rumours about your team, as part of #55's press questions.

## Rob's answers (2026-11-24)
1. **Yes:** rumours come only from real activity.
2. **Yes:** accuracy by source with a track record; GM tips read through your tie with that GM.
3. **Yes, keep both:** private tips reach only you (your scouts' report, GMs you're close to, agents) until they leak;
   public headlines reach everyone and are the only ones that move morale and fans. AI GMs get their own tips the same way.
4. **No testing.** Part E is cut: rumours are **headlines** you read, with their source and word. Ordinary trade calls
   and talks with agents still happen as they do now; they're not a rumour tool.
5. **No planting by anyone** (you, AI GMs). Part F is cut, and with it the **False** truth. Rumours are **real leaks
   only**: True, Stale, or Inflated (an agent talking it up, built in #42; later a hot-take outlet, #55).
6. **Yes:** the effects in Part G (morale, fans, AI calls, free agents' asks). "Caught plants" leaves #41's media reasons.

