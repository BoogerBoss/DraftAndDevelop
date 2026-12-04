# #55 The media: reporters as people — proposal (third draft)

_Status: **Rob 2026-11-24: Q1, Q2, Q3 yes; Q4 the light version (ties with you); Q5 yes (both press conference kinds at big moments only). Approved.** Third draft; body updated to the answers 2026-12-03 (proposal review). Rob's feedback so far:
- the first draft (555998e, 38 reporters with ties, a Media tab) was too much, so simplify;
- **post-game and big-move press conferences are separate, each delegable, and both start with you;**
- **"there are no injury report lies"**, so nothing here reads them (the report itself is being reworked in #94);
- **add people back for accuracy:** public rumours should be as accurate as the reporter who carries them, not one
  fixed number;
- **no new ratings:** reporters use what every person already has.

Group 7, the outward layer, after #63 (approved). Every number is a placeholder to tune._

## Where things stand
- **Built:** press conferences at big moments (`story.cpp`) with the head coach's tone; deal grades (#72) and power
  rankings (#10) from "the media" as one voice; media approval as a formula (#41 replaces it with fading event
  reasons).
- **#63 (approved)** needs a public source for headlines, with a track record per source.

## Principles
- **Reporters are people** in the one person model, for **what they hear and how right they are**, plus a **light tie
  with you** (Rob, Q4): it words his headlines about you and sets how hard his questions are. No Media tab, no new
  screen.
- **A small cast** writing templated lines.
- **They see only what's public** plus what leaks to them. Hidden ratings never leak.

## Part A: the cast
| Who | How many | Covers | What he's like |
|---|---|---|---|
| **Beat writer** | one per team (32) | his team | hears most of what leaks from that team; average judgement |
| **National insider** | 2 | the league | the best sources; breaks trades and signings first; rarely wrong |
| **Analytics writer** | 1 | the league | grades by value, age curves and production |
| **Old-school columnist** | 1 | the league | grades by big names, results and toughness; moves fans most |
| **Hot-take host** | 1 | the league | loud; repeats rumours bigger than they are; big swings |
| **Draft analyst** | 1 | prospects | mock drafts and the public draft board (#38) |

- **No new ratings (Rob 2026-11-24).** He uses what every person already has:
  - **What he hears** = the existing **Relationships** rating (02 P9: "agents, GMs, FA appeal, media"): how much
    leaks to him, and how early.
  - **How right he is** = his **professionalism** trait: a careful reporter tells a real story from an agent talking
    it up or an old one; a careless one runs it as he hears it. **Ego** makes him run it bigger.
  - His **lean** comes from what he carries like every person (#163): old-school ↔ analytics is his own Analytics ↔
    Old school scale (#44); a hot take comes from high ego and low professionalism; neutral is the middle of both.
  - The cast is generated to fit: insiders high Relationships and professionalism; the hot-take host high ego, low
    professionalism.
- Outlets are only names on bylines (fictional). Reporters are generated, can move up (beat writer → national) and
  retire.

## Part B: public rumours and their accuracy (#63)
- **A leak reaches a reporter, and he decides whether and how to run it.** Who hears it: the beat writer of the teams
  involved and, by their Relationships, the insiders.
- **Accuracy = the leak × the reporter.** The leaker sets what's underneath (#63: a front office's own leak is
  usually true; an agent's may be inflated; an ended talk is stale). The reporter's **professionalism** decides how much of
  that gets through: a good insider spots an agent talking it up and runs it straight or not at all; the hot-take
  host runs it bigger (#63 Inflated).
- **Bylines and track records:** every public rumour shows who reported it ("Per J. Marsh"), and #63's track record is
  per reporter ("Right on 7 of his last 10"). Your staff's likelihood word reads that record (#63 C).

## Part C: grades and power rankings
The three takes come from three people: the **analytics writer**, the **old-school columnist** and the **hot-take
host**. Each grades deals (#72) and drafts (#76) and ranks teams (#10 §7) through his lean; the headline ranking is
their consensus. Hindsight (#72) shows who called it.

## Part D: press conferences (Rob 2026-11-24)
| Kind | When | Default | Can delegate to |
|---|---|---|---|
| **Post-game** | big games only (built): blowouts, playoff games, rivalry games | **you** | the head coach |
| **Big move** | big trades, big signings, firings, a head coach hire | **you** | the head coach or the PR director |
- **Whoever speaks picks the tone:** you choose (confident, humble, deflecting, fiery); a delegate picks by his
  personality, and a good PR director rarely picks one that backfires.
- 2–3 questions, each with the tones and a likelihood word for how it'll land (#88's style).
- **Effects as built:** media approval, a named player's morale, an opponent's rivalry. Answers about players are
  **public words** (#88 C).
- Each kind has its own switch on the delegation screen.

## Part E: ties with you and media approval (Rob, Q4)
- **Each reporter holds a tie with you** in #5's store (one person model), moved by your press answers, how you treat
  players and coaches, incidents and firing a popular coach.
- **What the tie does:** it words his headlines about you and sets how hard his press questions are. It never changes
  what he hears, how right he is or his grades.
- **Media approval reads these ties, weighted by reach:** your beat writer ×3, national voices ×2, other beat writers
  ×0.5 (placeholders), like Staff reads staff ties. #41's fading event reasons land on the ties.

## Part F: AI teams
The same rules: AI teams' leaks reach the same reporters, AI GMs read the same bylines and track records through their
own staff, and their press conferences work the same way.

## Part G: what you see
- Bylines on headlines, public rumours, grades and rankings.
- A reporter's name opens his person page (#71): beat, lean, track record and his tie with you.
- No new screen.

## Soak checks (placeholders)
- Share of public rumours that come true: insiders about 75–85 %, beat writers 60–75 %, the hot-take host 35–50 %.
- Insiders break a real deal before it's announced in about half of big trades.
- The three graders differ by a letter or two on a typical deal, and none is right most often over 20 seasons.

## Build notes
- Reporters as people (role `media`) with the existing Relationships rating and personality, a lean and a beat; generation and careers in data.
- #63: a public rumour gains a reporter; accuracy from the leak, his professionalism and ego; track records per reporter.
- Reporter ties with you in #5's store; media approval (#41) as their reach-weighted reading; headline wording and
  question difficulty read the tie.
- #72, #76 and power rankings computed per grader, plus a consensus.
- Press conferences: two kinds with their own triggers and delegation (default: you), your tone, the PR director as a
  delegate for big moves.
- Exports: bylines, reporter pages (with the tie), three grades and rankings.

## Questions for Rob
1. **The cast:** a beat writer per team plus six national voices, as people using the existing Relationships rating
   (what he hears) and professionalism and ego (how right he is), plus a lean from the job?
2. **Accuracy = the leak × the reporter:** what's underneath comes from the leaker (#63), and the reporter's professionalism
   decides how straight it reaches the public; bylines and per-reporter track records?
3. **The three graders are people** (analytics writer, old-school columnist, hot-take host), each grading and ranking
   through his lean, with a consensus ranking?
4. **No ties with you:** reporters don't remember how you treat them; media approval stays #41's event reasons?
5. **Post-game press conferences for big games only** (blowouts, playoffs, rivalries; about 3–6 a season)?

## Suggested backlog items
- **Reporters' memory:** reporters who remember how you treat them (access, honest answers). _Q4's light ties cover
  the core; access stays a backlog idea._
- **Season predictions table:** each voice's preseason picks tracked to the end.
- **Talk radio and fan call-ins:** the fans' voice as a feed, with #56.

## Rob's answers (2026-11-24)
1. **Yes:** a beat writer per team plus six national voices.
2. **Yes:** accuracy = the leak × the reporter, with bylines and per-reporter track records.
3. **Yes:** the three graders are people; the consensus is the headline ranking.
4. **The light version:** each reporter holds a tie with you in #5's store (one person model), moved by your press
   answers, how you treat players and coaches, incidents and firing a popular coach. It words his headlines about you
   and sets how hard his questions are; it never changes what he hears, how right he is or his grades. **Media
   approval reads these ties, weighted by reach** (your beat writer ×3, national voices ×2, other beat writers ×0.5,
   placeholders), like Staff reads staff ties; #41's event reasons land on the ties. Each reporter's page shows his
   tie with you. No new screen. **Overrides the Principles' "no ties" and Part E.**
5. **Yes, and big moves too:** both kinds of press conference happen only at big moments (big games; big trades,
   signings, firings, a head coach hire).

