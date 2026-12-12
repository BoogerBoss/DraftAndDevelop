# Group 13b: choices made while building (#99, #119, #100)

_Where the proposals left room, what I chose and why. Built without running tests or seasons (Rob's order: tests come
after everything is built). Proposals: `proposals/99-just-hired-and-legacy.md`, `proposals/119-hall-of-fame.md`._

## #99 a "just hired" start

- **Where it lives.** `start_just_hired` (seat.cpp) and `GameSession::start_just_hired` / `FrontOptions::start =
  "just_hired"`. You start out of work and Unproven. The AI plays the league year to Black Monday, and the save opens
  the day after (a new `JobMarket` stop). Until you're hired, the session's team is just the league's AI: its trades,
  offers and to-dos pass through or are handled by its staff.
- **3+ openings.** If Black Monday's own firings leave fewer than 3 openings, the shakiest seats are pushed open:
  lowest owner standing first, clubs whose season is over first. The news reads "the owner wants a fresh start".
  These firings don't go through `fire_gm`, so they don't count against the "warnings before every firing" soak row.
- **2+ interviews.** From Black Monday + 2, you're invited to the weakest stage-1 searches until you have 2.
- **The guaranteed offer.** It comes from the least appealing opening (owner tie at least neutral). It goes out
  when that search reaches its second close; if that search has already filled, another early-stage search makes it.
  It holds for `replyDays` = 10 (**placeholder (#99)**).
- **Declining your last offer.** If the guaranteed offer is your last one, declining it asks first ("sit out a
  season, or take this job"). Sitting out declines it and stops the search for the season.

## #119 the Hall of Fame

- **Proposal numbers used:** eligible after 5 seasons; contributors at 70; the seniors route after 25 (1 a year);
  25 semifinalists, 15 finalists, at most 4 a class at 95 % (Rob's Q5); the vote 7 days before the championship
  game; a committee of 40.
- **Placeholders (#119)** (all in `data/league/hall_of_fame.json`):
  - case weights per route;
  - the case-word thresholds (Lock 30, Strong 22, On the bubble 15);
  - each word's yes odds (.995 / .88 / .78 / .5), the lean ±.04, the waiting bonus (.003 a season, at most .03);
  - finalist noise 1.0;
  - the committee's make-up (a beat writer per market, national writers to 40, at least 4);
  - the seeded classes (from founded + 17; sizes 0–4 at .12/.25/.3/.23/.1; routes .8/.1/.1);
  - your nod (+0.2 reputation);
  - "long career" = 8+ seasons (soak);
  - the ceremony on the "summer" year event.
- **The set history has no real past**, so the seeded classes are generated names (positions weighted by
  All-League slots).
- **You** have no age, so you are eligible only after retiring (5 seasons after); while you work your page shows the
  case word, marked "still working".
- **Class year** = the vote's season + 1 (the vote in the winter, the ceremony the next summer).
- **The case words** keep the proposal's wording (Lock / Strong / On the bubble / Long shot), even though review note
  L8 (#24, ladder E) asks for one ladder. This is an exception for Rob to confirm.

## #100 the Legacy tab

- All placeholders (#100) in `data/owner/legacy.json`: the verdict rules, the deal and draft thresholds, the
  send-off templates and the table size.
- **Not built** (listed on the page as `notBuilt`):
  - the #51 difficulty badge;
  - #55 media people (the verdict is a rule's line, not a writer's);
  - Coach of the Year and coordinator unit ranks in the trees;
  - AI executives' pay before the save (their current salary only).
- Every executive (you, AI GMs in the seat, retired ones) gets the same tab. A former executive's retired page
  therefore has 5 tabs (test #71 updated).
