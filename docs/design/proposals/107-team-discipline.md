# #107 Team discipline: the code of conduct's fines and benchings — proposal

_Status: **approved 2026-12-01** (Rob set the scope, answered Q1–Q7 and approved the double standard, point 4a). Group 13b (from #83). Every number is a placeholder to tune._

## Scope (Rob 2026-12-01)
- **Within-team issues only.** League matters (conduct incidents, substances, flagrant-foul fines, suspensions)
  stay with the commissioner (#83).
- The **code of conduct at the start of the year states the expected fine for each infraction**.
- **Each infraction can carry a benching** beside the fine. For example, a missed practice could be a $25,000 fine
  and 2 quarters on the bench.
- **When an infraction happens, you stick to the code or adjust the fine (and benching) up or down.**
- **Repeat offenders scale up.**

## What exists today
- **The code of conduct screen** opens camp (09: team rules and the locked weekly day off).
- **The build fines automatically.** Each week a player breaks the code by odds from his professionalism. The fines
  are late $5,000, missed meeting $15,000 and missed practice $40,000. A strict head coach fines 1.5× as much, and a
  fine is a mood reason (data/locker/culture.json).
- There are no benchings, no repeat scaling and no choice.

## The design
1. **The code sets a line for each infraction.** The camp screen gains a table, one row per infraction (Q1):

   | Infraction | 1st | 2nd | 3rd+ |
   |---|---|---|---|
   | Late (meeting, practice, treatment, travel) | $5,000 | $10,000 | $20,000 + 1 quarter |
   | Missed meeting | $15,000 | $30,000 + 1 quarter | $45,000 + 2 quarters |
   | Missed practice | $25,000 + 2 quarters | $50,000 + 1 game | $75,000 + 1 game |
   | Missed treatment or rehab | $10,000 | $20,000 | $30,000 + 1 quarter |
   | Curfew (road trips, camp) | $10,000 | $20,000 + 1 quarter | $30,000 + 2 quarters |
   | Failed conditioning or weight test (camp) | $5,000 a day until passed | — | — |
   | Conduct detrimental to the team (insubordination, a fight with a teammate, #5) | $25,000 + 1 game | $50,000 + 1 game | $75,000 + 2 games |

   - **Fines:** from $0 up to a team maximum per infraction (the CBA's schedule, checked at build time).
   - **Benching:** from none, through 1–4 quarters, to whole games, served from the next game. He's active but
     doesn't play those quarters; his backup starts.
   - **Repeat columns** fill from a ladder (Q3: about ×2, then ×3, with the benching a step longer). You can edit
     any cell.
   - **Your staff advise:** the head coach proposes a code by his coaching style (a Taskmaster's is stricter, a
     players' coach's softer), and you can accept it, edit it or hand it to him.
   - **A social media line** (#56 Q6, Rob 2026-12-01): Open · Careful (default) · Locked down. Under Locked down,
     a post against the team is an infraction with its own code row; the line's trade-off follows point 5.
   - **The code is announced at camp and stays fixed for the season** (Q6). The per-case adjustment is where you
     flex.
2. **When an infraction happens,** a decision card says: "Marcus Webb missed practice (2nd this season). The code
   says $50,000 and 1 game." You can:
   - **stick to the code** (one click; the default);
   - **adjust it down or up:** set the fine (from $0 to the maximum) and the benching (none to a few games), with a
     short reason picked from a list ("first time in years", "a family matter", "he's done this before").

   **Delegation (09 6g's Delegate button and modes):** hand cards to the head coach. He sticks to the code most of
   the time and adjusts by his coaching style. **"Apply the code without asking"** skips the card entirely (Q4).
3. **Repeat offenders:** the count is per infraction kind and runs **per season**, reset at the new league year (Q2).
   His page keeps the full history: "Fined 4 times in 3 seasons".
4. **What a decision moves** (all by odds, and through systems that exist):
   - **The player:**
     - a fine is a mood reason as today; a benching is a bigger one, bigger again for a starter or a high-ego
       player;
     - adjusting down nudges his tie with you up a little, and adjusting up nudges it down;
     - a fair call on a professional player barely stings.
   - **The room (#87 buy-in):**
     - sticking to the code is fair and slowly earns buy-in;
     - **going easier than the code upsets the professional players** (Rob 2026-12-01): a small morale reason
       ("standards") for players with high professionalism, work ethic or competitiveness, sized by their traits and
       bigger for a starter or a repeat offender; high-ego players shrug it off. A fitting reason ("a family matter")
       shrinks it;
     - **a double standard costs buy-in** (point 4a);
     - harsher than the code for a repeat offender reads as fair, and harsher on a first offence reads as harsh.
4a. **The double standard.** The team remembers how each case was handled.
   - **What's compared:** each decision against the code's line and against your earlier cases of the same
     infraction at the same offence number, this season and last.
   - **What counts as one:**
     - **favouritism:** going softer on a higher-standing player (#87 tiers: Team leaders · Locker room voices ·
       Core players · Low sway) than you went on a lower-standing one for the same thing, or than the code, when
       you held a lower-standing player to it;
     - **scapegoating:** going harsher on a lower-standing player than you went on a higher-standing one.
     The size grows with the gap (money and quarters) and the standing gap.
   - **What doesn't count:** a reason from the list that fits ("a family matter", "first time in years": the
     game checks it, so "first time" must be true); a repeat offender treated harder than a first-timer; the code's
     own repeat ladder.
   - **Who reacts:**
     - **the player who got the harsher deal** most: a morale reason and a "Wary" step with you (#5), and a small one
       toward the favoured player;
     - **his social group** and players at his standing ("rules are for the backups here");
     - **professional players** across the room, by their traits;
     - the favoured player barely notices.
   - **How it lasts:** a buy-in cost that fades over about a season; the room remembers a pattern (3+ cases)
     longer, and a pattern can tip The Room to Tense (#87). Locker voices say it out loud.
   - **The reverse:** holding a star to the code (benching a leader for a missed practice) earns a buy-in lift,
     bigger than an ordinary case ("the code applies to everyone").
   - **Delegated cases count too:** the head coach's calls are the team's (a players' coach drifts toward going
     easy on his favourites; his record is on the review).
   - **Public:** benchings are seen, so a starter benched while a star isn't for the same thing may draw a media
     question (#55).
   - **The head coach:** cards you overrule him on (when he advised) are a small mood reason for him.
   - **Media and fans:** only benchings are public, because he doesn't play. The media panel may ask why (#55, small).
     Fines stay internal unless a high-ego player complains publicly (#56, later).
5. **The code's strictness is a trade-off by personality, felt in team morale** (Rob Q5, Q7). The code's overall
   level shows on the camp screen as a word (Lenient · Standard · Strict · Iron-fisted, against the league's usual
   code), with the staff's read of how the room will take it ("your captains will like it; three players will chafe").
   - **Every player gets a standing morale reason from the code** for the season, sized by his traits (group 7's
     morale reasons):
     - **professionalism, work ethic and competitiveness** pull him toward a strict code ("standards": a plus under a
       strict code, a minus under a lenient one when slackers get off lightly, more when it's a starter);
     - **ego and low coachability** pull him toward a lenient one ("tight leash": a minus under a strict code, a plus
       under a lenient one);
     - **resilience** shrinks the reason either way, as for any bad news (mood.json's personality rule).
   - **It spreads through the room** as group 7's reasons do: within social groups and from leaders down (#87 voices),
     so a strict code with professional captains lifts the room, and one with high-ego leaders sours it. The sum shows
     in **The Room** word and in buy-in.
   - **Deterrence:** a stricter code means fewer infractions, mostly among low-professionalism players (professional
     players rarely break any code); a lenient one invites more. Professionalism stays the main driver; the code
     shifts the odds a little.
   - **Fines and benchings under a strict code sting high-ego players more** (their morale reason is bigger).
   - Not in free agency (Rob Q7): the code stays inside the building.
6. **The sim's part:** a benched player sits the stated quarters. The game-day depth chart follows its usual
   fallback, and in 3D he's on the sideline. This is the only sim hook.

## AI teams
Their head coach writes the code by his coaching style, and the head coach or GM decides cases the same way. Their
benchings show (the starter didn't play the first half); their fines don't.

## Fog
Your own players' infractions and fines are exact. Other teams' show only through benchings and news.

## Soak checks
- Infractions per team in a believable range (placeholder: a handful a season, mostly low-professionalism players).
- Benchings of starters rare (placeholder: 0–3 per team a season).
- A consistent code-follower's buy-in ends a season level or higher; a double-standard pattern's lower.

## Interactions
05 #10 code of conduct and L5 coach Influence · data/locker/culture.json · #87 buy-in and locker voices · #5 player
relationships (fights) · #7 conditional promises ("No fines for 8 weeks") · #19 joint-practice fights · 09 6g
delegation · #13 coaching styles · #55 media panel · #56 player posts · #83 league discipline (out of scope) · sim
depth-chart fallback.

## Not in scope
League discipline (#83). Team suspensions and releases for conduct (see backlog suggestions). Fine appeals.

## Rob's answers (2026-12-01)
- **Scope:** within-team only; a fine and optional benching per infraction in the code; stick or adjust per case;
  repeat-offender scaling.
- **Q1–Q4, Q6** yes (the seven infractions as listed). Going easier than the code upsets professional players
  (point 4). The double standard written out (point 4a). **Q5:** the strictness is a trade-off by personality (point 5). **Q7** no free-agency effect;
  the code moves team morale through professionalism, ego and the other traits instead (point 5).

## Backlog suggestions
- **Team suspension for conduct detrimental** (up to the CBA's limit, unpaid), for in-team cases bigger than a
  benching. It's in-team, not the league's, but heavier.
- **Fine grievances:** a player files a grievance through the players' union over a fine he thinks is above the code.
