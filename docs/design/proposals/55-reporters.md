# #55 Media as people (reporters) — proposal

_Status: **proposal for Rob's review (2026-11-24).** Group 7, the outward layer, after #63 (approved). Every number
is a placeholder to tune. Built on #63 (rumours), #41 (approval groups), #5 (ties), #88 C (public words), #72 (deal
grades), #10 §7 (power rankings), 05 S6 (press conferences), #53 (injury reports)._

## Where things stand
- **Built:** press conferences at big moments only (`story.cpp`: blowouts, playoff games, big trades, a star's new
  contract), 2–3 questions from a fixed pool. The **head coach's personality picks the tone**, not you. The tone moves
  media approval, a named player's morale and a rivalry. Media grades (#72) and power rankings (#10) come from **"the
  media" as one voice**. Media approval is a formula, which #41 replaces with fading event reasons.
- **Missing:** the media aren't people. There are no bylines, no track records and no memory of how you treat them;
  #63's public rumours have no reporter to come from.

## Principles
- **Reporters are people** in the one person model: personality, a few ratings, ties (#5).
- **A small cast:** enough voices to feel like a league, no more. They write in templated lines, not essays.
- **They see only what's public** (hidden ratings never leak, #72), plus what their sources tell them.
- **Odds, not caps; the same for every team.**

## Part A: the cast
| Who | How many | Beat | What they're like |
|---|---|---|---|
| **Beat writer** | one per team (32) | that team | hears the most about it (team leaks, its players and agents); his tie with that GM matters most |
| **National insider** | 2 | the whole league | best sources; breaks trades and signings first; usually right |
| **Analytics writer** | 1 | the whole league | grades by value, age curves and production; slow to hype |
| **Hot-take host** | 1 | the whole league | loud and often wrong; inflates rumours (#63 Inflated); big swings in grades |
| **Draft analyst** | 1 | prospects | mock drafts and the public draft board (#38) |
| **Columnist** | 1 | big stories | opinions on GMs, coaches and owners; moves fans most |

- **Ratings (1–20):** **Sources** (how much he hears) and **Judgement** (how often his read is right). Plus a **lean**
  (old-school, analytics, contrarian, home-team friendly) and the shared personality traits.
- **Outlets** are just names on bylines (fictional). The person carries everything.
- **Careers:** generated at league start; beat writers can move up to national jobs; people retire and are replaced.
  A move is a small news item.

## Part B: what they do
- **Break news and rumours:** they're #63's public source. Each rumour or scoop carries a **byline**, and #63's
  **track record** is per reporter ("Right on 7 of his last 10 calls").
- **Grade deals** (#72): each grader is a reporter, graded through his lean. The analytics writer and the hot-take host
  disagree, and hindsight settles it.
- **Power rankings** (#10 §7): each national voice publishes his own; the headline ranking is their consensus.
- **Preseason predictions** and the draft analyst's mock drafts, both tracked against what happened.
- **Awards voting** later (#77).

## Part C: you and the media
- **Press conferences stay big moments only.** **The head coach speaks after games; you speak after your moves**
  (big trades, signings, firings, a hire). Either can be delegated (built).
- **You pick the tone** (confident, humble, deflecting, fiery) for your own pressers; the head coach picks his by his
  personality (built). **Who's in the room shapes the questions:** a beat writer who's Wary of you asks the hard one
  ("Did you lie about his knee?").
- **Answers about players are public words** (#88 C): public praise counts more than private; public criticism is the
  "called out" reason plus a reason on his tie with you.
- **Reporters remember** (#5 ties): honest answers, scoops given (a real leak to a reporter you like), injury reports
  caught bent (#53), a lie in a presser shown up later, firing a popular coach, refusing questions.

## Part D: what coverage does
| Who | Effect |
|---|---|
| **Media approval** (#41) | reads **the reporters' ties with you, weighted by reach**: your beat writer ×3, national voices ×2, other beat writers ×0.5 (placeholders). #41's event reasons land on those ties. One model, as Staff reads staff ties. |
| **Fans** | #41's slow pull from media approval (unchanged); the columnist and hot-take host's lines carry most weight |
| **Players** | only players with a **high Media trait** (about 14+) care about coverage: "Praised in the press" or "Ripped in the press" as a small morale reason |
| **The owner** | #41's conduct line (unchanged) |
| **Coverage tone** | headlines about you are worded by the reporter's tie with you and his lean ("Bold move" vs "Desperate move"). Words only; **grades stay honest** (public value through his lean, never his tie) |
| Free agents, on the field | nothing (#41 Q5) |

## Part E: AI teams
The same: every team has a beat writer, the same press rules and the same media approval reading. AI GMs' media ties
follow their Media trait and conduct.

## Part F: what you see
- **Bylines** on every headline, rumour and grade; a reporter's name opens his person page (#71) with his beat, lean,
  track record and tie with you.
- **The press conference:** the moment, who's asking, each question with tones to pick, a likelihood word for how
  it'll land (#88's style).
- **Relationships → a Media tab** (beside How you're seen, Locker room, Staff, Agents): every reporter as a word with
  their reasons.

## Soak checks (placeholders)
- Insiders right about 75–85 % of the time, beat writers 60–75 %, the hot-take host 35–50 %.
- Media approval spreads across all five words league-wide over 20 seasons (#41's check).
- A GM caught bending injury reports reaches Wary with his beat writer within a season.
- Players' morale from coverage: a small share of unhappiness, only among high-Media players.
- Power-ranking and grade disagreement between voices: real (a typical spread of a letter or two) but not random.

## Build notes
- Reporters as people (role `media`) with Sources, Judgement, lean, beat; generation and careers in data.
- Ties in #5's store; #41's media reading switches from event reasons to weighted ties when this lands.
- #63's public rumours and #72's media grades gain a reporter id; power rankings per voice plus a consensus.
- Press conferences: who answers by moment, your tone choice, questions by asker and tie.
- Exports: bylines, reporter pages, the Media tab, press conference options.

## Questions for Rob
1. **The cast:** a beat writer per team plus six national voices (two insiders, an analytics writer, a hot-take host,
   a draft analyst, a columnist), as people with Sources, Judgement and a lean?
2. **They do the media's jobs:** bylines on #63's public rumours with per-reporter track records, their own grades
   (#72), power rankings with a consensus, predictions and mock drafts?
3. **Press conferences:** still big moments only; the head coach after games, you after your moves, delegable; you pick
   your tone; who's asking shapes the questions?
4. **Media approval reads the reporters' ties with you, weighted by reach**, with #41's event reasons landing on those
   ties (refining #41's "fading event reasons" into the one model)?
5. **Coverage matters to players only if they have a high Media trait** (a small morale reason)?
6. **A Media tab on the Relationships screen?**

## Suggested backlog items
- **Media access:** how open you are with reporters (answering, giving scoops, shutting them out) as a standing
  choice with trade-offs (also suggested with #41).
- **Season previews and the predictions table:** every voice's preseason picks tracked to the end, as a fun page.
- **Talk radio and fan call-ins:** the fans' voice as a feed beside the reporters, with #56.
