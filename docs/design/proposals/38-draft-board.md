# #38 Draft board, draft day, consensus movement, risers and fallers — proposal

_Status: **approved 2026-11-28** (Rob: "Commit and on to 57"). Group 10b. Every number is a placeholder to tune._

## What exists today
- **The consensus board barely moves.** It's the true draft value plus one fixed noise roll per prospect
  (`publicBoardNoise` 4.5 draft-value points, `fog.json`), the same all year. That's about a round off on draft day,
  which is fine, but it's the same in August, and it never moves. That's the problem #38 names.
- **Draft value** is 0.6 × overall + 0.4 × potential. The round cut-offs are 74 · 70 · 67 · 64 · 61 · 58 · 55, so a
  round is about 3–4 points (wider at the top).
- **The truth is fixed for the draft year.** Classes are generated at draft-day truth (#2 §6). Only injuries change a
  prospect during his final college year.
- **Draft-process events exist as scouting sources** (#36): the all-star game (35 days before the combine), the combine
  (300 invitees, 45 interviews a team), pro days (top 100, 30 days before the draft) and visits. They feed your
  scouts, but they don't move the public board.
- **Your director's board** is built from your scouts' knowledge (#36), with your pins. AI teams pick by their own
  board plus their GM's method (#44: position sliders, need, scarcity, character and small-school costs).
- **Draft day** runs 7 rounds with pick trades, a "trade up" AI, conditional, comp and staff-hire picks, and the
  undrafted (UDFA) scramble.
- The pundits rate position groups as elite, deep, normal, weak or barren from a separate noisy board.

## The idea
The public board is **a crowd that learns**. It starts as a rough guess and moves on what the public sees: games,
the all-star game, the combine and pro days. It gets closer to the truth by April, but **keeps the public's blind
spots**, so your scouting still finds an edge on draft day. The truth doesn't move; the read does.

## The design
1. **The consensus is a rolled gap per prospect** (Rob 2026-11-28). Each prospect has a true rank (by draft value).
   He rolls a **gap band**, then an exact gap inside it, up or down 50/50 (the blind spots in point 2 tilt the
   direction). His public rank is his true rank plus the gap, sorted against the class. So most players are close and a
   few are way off, instead of everyone being about a round off.
   - **Draft-day bands (base odds):**
     | Band | Chance | What it means | True 35 shows at | True 150 shows at |
     |---|---|---|---|---|
     | ±0–2 | 20 % | The public has him right | 33–37 | 148–152 |
     | ±3–5 | 22 % | Close | 30–40 | 145–155 |
     | ±6–10 | 23 % | Noticeably off, same part of the round | 25–45 | 140–160 |
     | ±11–20 | 18 % | Off by over half a round | 15–55 | 130–170 |
     | ±21–40 | 11 % | Off by about a round | ~1–75 | 110–190 |
     | 41 or more | 6 % | Way off | round 1 to round 6 | top 50 to Unranked |
   - **The 41-or-more band fades:** about half land 41–60 off, about 80 % within 41–90; 150+ is very rare; never
     more than 200 (41 + an exponential with mean 30, capped).
   - **Talent multipliers** on every band over ±5; what they take away goes to ±0–2:
     | True rank | Multiplier | Within ±2 | More than ±10 off |
     |---|---|---|---|
     | 1–10 | ×0.4 | ~55 % | ~14 % |
     | 11–32 | ×0.6 | ~43 % | ~21 % |
     | 33–64 | ×0.8 | ~32 % | ~28 % |
     | 65–128 | ×1 | 20 % | 35 % |
     | 129+ | ×1.1 | ~14 % | ~39 % |
   - **August bands** (wider, same multipliers): ±0–2 8 % · ±3–5 12 % · ±6–10 20 % · ±11–20 25 % · ±21–40 22 % ·
     41 or more 13 %.
   - **Through the year:** each prospect rolls both gaps. His rank moves from the August gap to the draft-day gap in
     steps on the public calendar: small through the college season, more at the all-star game, the most at the
     combine, a little at pro days.
   - **Monthly wobble only** (Rob): once a month a small shift around his path, re-rolled each month so it never
     builds up: about ±1–2 spots in the top 32, ±2–4 for 33–100, ±3–6 for 101–200. No weekly movement.
   - **Real shocks** come on top: a college injury, a medical flag at the combine, a red flag in interviews (by
     professionalism, #83).
   - **Consensus top 200 only** (Rob): the public board ranks 1–200. Everyone below is **Unranked**, listed
     **alphabetically** (filterable by position), with no hint of talent; for late rounds and undrafted players your
     scouts are the only read. Every prospect's full rank is tracked underneath, so a player who climbs past 200
     appears on the board ("new") and another drops off ("dropped off"). The game's own uses of the full rank stay
     hidden (declarations, combine invites, public scouting floors).
   - **Example run** (384 prospects; UR = Unranked):
     | True | Aug | Oct | Dec | All-star | Combine | Pro days | Draft |
     |---|---|---|---|---|---|---|---|
     | 5 | 12 | 9 | 9 | 5 | 4 | 7 | 7 |
     | 20 | 17 | 16 | 16 | 16 | 12 | 15 | 17 |
     | 48 | 58 | 50 | 48 | 40 | 35 | 32 | 30 |
     | 80 | 2 | 2 | 7 | 19 | 48 | 67 | 74 |
     | 112 | 164 | 157 | 148 | 142 | 115 | 110 | 104 |
     | 144 | 146 | 144 | 144 | 141 | 132 | 126 | 126 |
     | 176 | 189 | 190 | 188 | 190 | 191 | 187 | 188 |
     | 208 | UR | UR | UR | UR | UR | UR | UR |
2. **The public's blind spots stay at the draft** (odds, not rules):
   - **Production:** big college stats lift him, even when they come from his scheme or a weak conference.
     **Prospects have no college stats today.** This needs season stat lines made from his ratings, role, college
     scheme and school strength (results-only, like the spring league, #84).
   - **Measurables:** a combine standout (a fast 40, a big jump) rises more than his tape earns ("workout warrior").
   - **School:** big programmes are read higher than small schools and internationals.

   Your scouts aren't fooled by these as much: their judging ratings (#36) see past them. That's where your edge
   comes from.
3. **Risers and fallers:** a list on the draft page after each monthly refresh and after each event, of the biggest
   consensus moves (including moves on and off the top 200), each with its reason
   ("4.38 at the combine", "medical flag: knee", "3 interceptions vs a ranked team"). The draft analyst (#55) writes
   the big ones as news.
4. **Mock drafts:** the draft analyst publishes a first-round mock monthly from October and after the combine
   (Rob Q4: yes; how mocks pick, with positional value and team need, is its own item, #109),
   with his own track record (#55). On draft day, the mock is graded against what happened.
5. **Your director's board** (already built from your scouts; additions):
   - **Tiers:** the director groups players into round grades (1st, 2nd, … 7th, priority free agent, don't draft).
     You can move a player between tiers or pin him.
   - **Versus consensus:** each player shows how far your board is from the public's ("+23", "−15"). Big gaps are
     where you think you know better, and the Why? panel says why (which scout, which track).
   - **Scout split:** a marker when your scouts disagree a lot on a player; one click shows each scout's read.
   - **Needs overlay:** your needs (#44's horizon) shaded by position; a filter for best player at a need.
   - **Don't draft:** a flag that the auto-pick respects (red flags, medicals, scheme misfits).
6. **Draft day room** (one sitting, **with a clock you can pause**, and an untimed setting, as settled in 09 Segment 5;
   the live event bar counts down each pick):
   - Pick by pick. Each pick shows the team, the player, and **reach or steal** against the consensus (**Unranked**
     for a player outside the top 200), and **against your board** for players you ranked ("you had him 18th")
     (Rob Q6).
   - **Your board stays live:** players taken are greyed out; the top 5 still on your board are always shown.
   - **Trades:** AI teams call with offers to move up or down (by #44's pick values and the player they want).
     You can ask for offers on your pick or shop for a pick.
   - **Sim to my pick**, **sim the round**, or **let my director pick** (your board, pins and don't-draft flags).
   - **Rumours before the draft:** reporters (#55) leak who teams like, some true, some smokescreens, each with that
     reporter's track record.
7. **AI teams see what you see** (Rob): the public top 200 only, plus their own scouts' reads. Below 200 they rely
   on their scouts too. They fall for the same blind spots in proportion to their scouting staff, so a workout
   warrior can go a round early.

## Soak checks
- The gap mix at the draft matches the band table by tier (within a few points); August likewise.
- The consensus top 32 shares clearly fewer names with the true top 32 in August than at the draft.
- A few combine risers a year move 30+ places; most of them are worse than their new rank (hindsight, #76).
- A team with stronger scouts than average beats the consensus on draft value over 5 drafts.
- Every pick still gets made (no stalls) and AI trade-ups stay at a realistic rate (a few a round).

## Interactions
#2 classes · #36 scouting sources · #25 bands · #44 GM method · #55 the draft analyst and reporters · #76 grades and
hindsight · #33 medical flags · #83 professionalism · #57 rating ranges (measurables).

## Not in scope
Draft grades and hindsight (#76). Prospects' college seasons played as games (stat lines only). How mock drafts
are built (#109).

## Build notes
Replace the fixed `publicBoardNoise` with two stored rolled gaps per prospect (August, draft day; bands and talent
multipliers in data), the calendar steps between them, the monthly wobble and event shocks; cut the shown board at 200;
add the three bias terms (production, measurables, school) to the public read and give AI scouts a weaker share of
them. Store the monthly consensus ranks (risers and fallers, mock drafts). The director's tiers come from his round
grades. The draft room gains the trade call and the reach or steal tag.

## Questions for Rob
- ~~Q1~~ settled: the rolled gap bands, top 200, monthly wobble, AI sees the top 200 only (Rob 2026-11-28).
- **Q2** yes: the blind spots stay at the draft; better scouts see past them.
- **Q3** yes: the truth stays fixed in his final college year (only injuries change it).
- **Q4** yes, with how mocks are built as its own item (#109).
- **Q5:** a clock you can pause, plus the untimed setting (as settled earlier).
- **Q6** yes: tag each pick against the consensus and against your board.

## As built (2026-12-11, worktree agent-a014; measured at batch end)
- **Code:** `mgmt/src/consensus.cpp` (`consensus.h`); settings `data/draft/consensus.json`. Every number there is this
  proposal's, or marked placeholder (#38).
- **The consensus** is each prospect's true rank plus a rolled gap. The gap band comes from the August and draft-day
  tables; the talent multipliers (top 10 x0.4 ... past 128 x1.1) move odds from the far bands to the near one. The "41
  or more" tail is a capped exponential (mean 30, cap 200). The public rank walks from the August gap to the draft-day
  gap as the path weights add up: Oct-Jan 4 % each, all-star 20 %, combine 44 %, pro days 20 % (pro days: placeholder).
  A monthly wobble (1-2 places in the top 32, 2-4 to 100, 3-6 past) runs until pro days. Shocks (college injury,
  medical flag, red flag) push a prospect down.
- **Blind spots:** workout warriors (speed z) and school size tilt the gap's direction. A director carries the same
  tilt at half strength (scoutShare .5, placeholder), less as his judging rises. **Production is skipped** (no college
  stats, #160).
- **Refreshes** on the 1st of each month (August to April) and the day after the all-star game, the combine and pro
  days; big movers make the news. The shown board is the top 200; the rest is Unranked, alphabetical.
- **Your board:** `director_rows` gives tiers (round grades; 8 = priority free agent, 9 = don't draft), the consensus
  rank beside yours, a scout-split marker (first 150 rows) and pins first. Pins and don't-draft flags steer your
  staff's pick and the AI's selection. Each pick is tagged reach or steal against the consensus and your board.
- **Session:** `public_board`, `board_movers`, `director_board`, `scout_reads`, `board_tier` / `board_pin` /
  `board_dont_draft` (journalled), `pick_tags_of`. Proto: Tier and vs columns in the draft room; tags on the picks.
- **Not built:** draft-room trade calls to you, pre-draft rumours (#63).
