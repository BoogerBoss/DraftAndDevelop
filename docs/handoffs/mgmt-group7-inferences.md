# Group 7, the locker room: inferences

_Queue item 23 (`docs/design/proposals/group7-locker-room-overview.md` and its seven proposals). Each entry is a
choice the design left open: the question, what I chose, why, and the design reference. Every number is a placeholder
in `data/locker/*.json`._

**Branch:** `mgmt/group7` starts from `mgmt/people-and-grades` (after #62 and the London fix), not from `main`. The
brief says "from main after the management merge", but main doesn't have items 15–22 yet. Rob asked to merge main
only when he says, so I branched from the work it builds on.

## G1 #5 Relationships and memory

- **One store** (`World::ties`, "from|to"): #42's agent ↔ GM pairs are entries in it, so `agentRelations` is gone
  (P19). A tie is #42's running score (agent events) plus #5's dated reasons, each with its fade.
  - Reasons with a year-by-year schedule follow it.
  - Others fade linearly over their seasons.
  - Formation reasons (same college, countrymen, a season in a group) have neither. They fade only while the two are
    apart, at the season review (`apartFade`).
  - Nothing is permanent; the heaviest last 6 years. (05 A2, A3)
- **Who "you" is:** for your team, "you"; for an AI team, its GM's staff id (`decision_maker`). So a player who
  moves to an AI team remembers the GM who cut him, and remembers you at full weight wherever you go (brief G1).
  Reasons also land on his tie with the team ("team:XXX").
- **Notable ties only:** each player keeps his 4 strongest good and 3 strongest bad player ties, at 15 or more either
  way. Weaker ones are trimmed at the season review, which keeps the store small over 20 seasons. (05 A3: "a few
  notable ties", sizes mine)
- **How ties form:**
  - same college within 3 years of age +30, both ways;
  - countrymen +25, only when their country is under 10 % of the roster (as #28's social groups read country);
  - +6 for a season in the same social group;
  - +8 for a season as a QB–WR duo or on an unchanged line;
  - a title together, on a 20 → 5 schedule;
  - −3 a month for the player losing out in a close job battle (more with ego);
  - −2 a month in one group with a 8+ gap in work ethic or professionalism.
  Seeded when two players first share a roster.
- **Cut while hurt** reads the doctor's shown games out at the cut: serious from 6 games or on IR (−40 on the
  6-year schedule), moderate from 2 (−15 → −3). Under 2 games it's an ordinary cut.
  - **The settlement:** the player's agent accepts with odds (base 0.75, plus his tie with you, minus financial
    ambition). It halves the reason, and blocks re-signing for the settled weeks + 6.
  - AI GMs settle at odds from their ruthlessness. (05 A4)
- **Agents count their clients' ties with you at a quarter weight** (`clientWeight` 0.25), so a cut-while-hurt costs
  you with every client of that agent. A player's ask is multiplied by his ties with the team and with you: Close
  discounts, Hostile adds. (05 A4, A6)
- **Free agency:** each friend on a roster raises his interest there. A Hostile teammate there lowers it sharply
  (about ×0.45) but never to zero: odds, not a wall. The negotiation "friends" preference now reads real ties.
  (05 A6)
- **Practice fights** on contact days (shells and full pads), camp ×1.5:
  - the odds per pair a day rise with the tie (Wary ×2, Hostile ×4), low professionalism, high ego, unhappiness and
    the day's intensity;
  - a head coach's Influence lowers them, and a Team leader in the group keeps the peace;
  - after a fight, the pair's odds are cut for a cool-off;
  - a fight clears the air (35 %, the tie +20), deepens it (50 %, −20) or escalates (15 %: a $25k fine);
  - some fights leak to the media.
  Odds and cool-offs only, no caps (brief: "odds, not caps"). (05 A5)
- **Morale reasons ties carry**, as standing reasons refreshed weekly: friends on the team (+), a Hostile teammate in
  the room (−1; −2 in his own social group), being on the wrong side of a Team leader (−2), and losing a friend (−2, one-off). (05 A6)
- **Social groups:** friends lean together (+2 similarity) and Hostile pairs apart (−6). The existing spread rule
  needs no change. (05 A6)
- **Fog:** for a tie between two of your players, the word shown is your staff's read. It is as good as their morale
  read (head coach's Influence); a weak staff shows Neutral for ties they can't see. (05 A7)
- **Nemesis patent (05 A8):** no generated rivals, no standing from ties, no avatar encounters.
