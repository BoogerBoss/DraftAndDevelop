# #70 Labels and names: full review — proposal

_Status: **approved 2026-11-30** (Rob: Q1 combined, Q2 yes, Q3 only Veteran leader and Mr. Fundamentals, Q5 no
habits, Q6 yes). Group 12 (first item; unparked now that #37 and #108 have settled
play styles and roles). #24 set how things show (numbers, words, letters); this sets the lists themselves. Word
choices are placeholders for Rob to edit._

## The rule (from the backlog entry)
1. **Read from the numbers, never set.** A label describes what the numbers already say; nobody picks it. (Your own
   roster tags, your choices in talks and meetings, and owners' goals are choices, so they're exempt.)
2. **No word clashes.** One word means one thing everywhere in the game.
3. **One tone:** plain football words a fan would use, short, no jokes, no real-league names.

## What exists today (every list in `data/`)
| Family | Where | Today's words |
|---|---|---|
| **Play styles** (#108: how he's built; on the card) | positions.json (to be rebuilt per #108) | QB Pocket passer · Conductor · Gunslinger · Extender · Dual threat; RB Between the tackles · Elusive · Pass-catching back · Workhorse · Speed · Every down back; FB Lead blocker · Receiving fullback · Short-yardage runner; WR Deep threat · Possession · Route runner · Contested catch · YAC threat; TE Traditional TE · Pass catcher · Move TE; OL Road grader · Pass protector · Zone mover · Technician; DL Run stuffer · Penetrator · Power rusher; Edge Speed rusher · Power rusher · Edge setter · Outside linebacker; LB Run stopper · Coverage backer · Sideline chaser · Green dot; CB five coverage styles; S Centre fielder · Split safety · Box safety · Big nickel |
| **Tendency styles** (#74: what he chooses) | tendencies.json `styles` | QB Gunslinger · Scrambler · Game manager · Field general (default Pocket passer); RB Home-run hitter · Power back · Patient runner (Balanced back); WR Contested catcher · Perimeter receiver (Route runner); TE Seam threat · Blocker (Balanced tight end); DL Penetrator · Run stuffer (Two-gapper); Edge Speed rusher · Power rusher (Edge setter); LB Thumper · Blitzer · Coverage backer (Run-and-chase); CB Ball hawk · Physical corner · Shadow (Cover corner); S Ball hawk · Enforcer (Centre fielder) |
| Player personality | personality.json | **Personality types per #37 (Rob 2026-12-03: #37 rules):** Natural leader · Professional · Grinder · Competitor · Mentor · Mercenary · Diva · Wildcard · Free spirit · Coaster · Me first · Loyalist · Showman · Stubborn · Hungry · Student · Sensitive · Private, or Balanced (was Captain, Hothead, Locker-room cancer, Steady) |
| Development shape | development-archetypes.json | Prime athlete · Ageless athlete · Cerebral · Technician · … — **being dropped** (#2's build: development archetypes go) |
| Coach traits | staff/traits.json | QB whisperer · Technician · Teacher · Motivator · Scheme guru · Evaluator · Innovator · Recruiter — **Taskmaster, Player's coach, Aggressive, Conservative already removed by #95** (they became the coaching-style slider and the aggression tendency); #35 (parked) proposes cutting QB whisperer, Technician and Motivator too |
| Coach personality | #27 point 5 (not in data yet) | _Superseded by #37 Q4: staff get the same personality types as players._ Was: Workaholic · Company man · Climber · Showman · Steady hand · Firebrand · Mercenary (placeholder list) |
| Business staff traits | business.json | Fan whisperer · Closer · Brand builder · Crisis manager · Spin doctor · Community face · Discount hunter · Owner whisperer · Forecaster |
| GM labels and themes | ai/philosophies.json | Gambler · Moneyball · Old guard · Patient builder · All in · Ruthless · Draft trader · Aggressive mover; Builds in the trenches · Quarterback first · Speed and space · Defence first · Ball control |
| Team direction | ai/direction.json | Win now · Contending · Retool · Rebuild · Blow it up |
| Team identity | locker/culture.json | Built through the draft · Big spenders · Win-now · Defensive powerhouse · Offensive juggernaut · Ground and pound · QB factory · Players' team · Cutthroat · Perennial loser |
| Team reputation | contracts/reputation.json | Pays its own · Lets stars walk · Keeps its word · Breaks promises · Cuts the injured · Revolving door · Hard-ball negotiator · Tag-happy · Plays its kids · Trades veterans at 30 · Caught tampering |
| Ladders (#24) | display/ladders.json and others | amount, attitude, likelihood, risk, morale, locker mood, knowledge, class strength, coach load, identity, quality (F–A+), verdicts (Camp body · Backup · Starter · Pro Bowl · All-Pro), wear, rust, relationships (Hostile · Wary · Neutral · Good · Close), mentoring fit (Poor fit … Elite fit), room pairs (Poor · Fair · Good · Very good · Excellent), talk odds |

## Problems found
1. **Two "style" labels with the same words** (two approved decisions that now conflict, so this needs your call,
   not a re-proposal). #74 (2026-11-22) made the style label "read from tendencies only";
   #37 and #108 (2026-11-28/30) then built **play styles** from ratings (with a little tendency, e.g. Gunslinger's
   aggression), shown on the card. Both lists are live, and share **Gunslinger, Pocket passer, Field general, Route
   runner, Power back, Run stuffer, Penetrator, Speed rusher, Power rusher, Edge setter, Coverage backer, Centre
   fielder**. A QB could be a "Conductor" by play style and a "Gunslinger" by tendency on the same page.
2. **Real-league names:** the verdict ladder and fog verdicts use **"Pro Bowl"** and **"All-Pro"**, and honours,
   free-agency anchors, mentoring and owner goals talk of Pro Bowls (honours.json already has **All-League** for the
   first team). Against the standing rule.
3. **Same word, different things:**
   - **Technician:** a coach trait and an OL play style (the development shape of the same name is already being
     dropped by #2).
   - **Aggressive:** the GM scale's end (aggressive ↔ cautious, about risk), the aggression tendency (players and,
     since #95, coaches) and the GM label "Aggressive mover" (about trading up).
   - **Ball hawk:** a tendency (ball_hawk), a CB and an S tendency style, and #108's ball-hawk flag.
   - **Win now / Win-now:** a team direction and a team identity; **All in** a GM label meaning nearly the same.
   - **Recruiter:** a coach trait (draws free agents) and a player's good moment (recruits free agents): the same
     meaning on two kinds of person, which is fine, but worth confirming.
   - **Mentor:** a personality and the "Veteran leader (mentor)" tag.
   - **Mercenary:** a player personality and on #27's coach personality list; the same meaning (money over loyalty),
     so fine.
   - Already settled, not clashes: **Cutthroat** stays the team identity (#24 Q7 renamed the GM label to Ruthless);
     **Pocket passer** as both a QB role and a play style is on purpose (#108: a style may overlap a role).
4. **One meaning, several ladders:** #24 set one quality ladder (Poor · Average · Good · Great · Elite) and #8's
   mentoring fit uses it, but room pairs still grade on Poor · Fair · Good · Very good · Excellent; mood levels and
   the morale ladder are the same list kept twice; fog verdicts and the verdict ladder too.
5. **Thin tendency style lists:** two or three names a position (FB, OL and specialists none), no names for mixes or
   against-type players (Rob 2026-11-22 asked for fuller lists).

## The design
1. **One play style per player: #108's, exactly as Rob defined it** (Rob Q1, 2026-11-30: "they should be combined";
   then "I defined all the play styles by ratings literally today. Don't overwrite anything or change anything").
   The play-style names and weights in 108-roles-review.md stay as they are, including the tendencies Rob already
   put in them (e.g. Gunslinger's aggression). #74's separate tendency style list leaves the data, so there's one
   style name per player.
   **Tendencies themselves** still show as today (#74: each as words on the
   two-ended ladder, fogged, with scout notes, including against-type notes) and style stats; no extra phrase list
   (Rob Q5: no habits). Scheme fit keeps reading the tendencies directly.
2. **No real-league names** (Q2): today's "Pro Bowl" is a per-conference honour (honours.json: spots per conference
   by position group), so it becomes **All-Conference**; "All-Pro" becomes **All-League** (already the first team's
   name in honours.json). The verdict ladder: **Camp body · Backup · Starter · All-Conference · All-League**.
   Honours, the fifth-year option trigger, owner goals, the free-agency honours anchor, mentoring and commentary
   follow. ("All-Star" is avoided: the college all-star game in the draft process, #36 and #38, already has it.)
   Every other list checked: teams, stadiums, colleges, agencies, cities and conferences are original.
3. **Each word once** (Q3):
   - **Technician** stays the OL play style; the coach trait becomes **Mr. Fundamentals** (Rob 2026-11-30; if #35
     keeps it).
   - **Kept as they are** (Rob Q3): the GM label "Aggressive mover", the team identity "Win-now" and the GM label
     "All in".
   - **Ball hawk** stays the tendency and #108's flag; it's no longer a style name (point 1).
   - **Recruiter** kept for coach and player (same meaning). **Mentor:** the personality stays; the tag becomes
     **Veteran leader**.
4. **Housekeeping, no decision needed:** mood levels and the morale ladder are one list kept twice, and fog verdicts
   and the verdict ladder too; each becomes one list. Room pairs' words (Poor · Fair · Good · Very good · Excellent)
   are a unit's **chemistry** (how gelled it is, #87), a different meaning from #24's quality ladder, so they stay.
5. **Tone check** on what's left, no changes proposed: personality (_superseded: #37's names rule, so it's **Me first**, Rob 2026-12-03_; the old line read "Locker-room cancer stays: it's how fans and
   reporters say it"), coach personality (#27, now #37's types), business traits, reputation lines, GM themes, direction words,
   practice and package names.
6. **Where each family shows** (one place each, so they don't crowd):
   - card: overall · position · play style (#108);
   - person page header: personality word, or the coach or GM label for staff;
   - Profile: tendencies (words and scout notes), style stats;
   - team page: direction, identity (with its strength), reputation lines, GM label and theme.
7. **Build notes:** tendencies.json `styles` leaves the data; the play-style weights (positions.json, rebuilt for
   #108) unchanged; every renamed word is changed in one pass (data, UI text, commentary
   lines), with a test that no label appears in two families.

## AI teams
Labels are display only. Nothing an AI decides reads a label word (scheme fit reads tendencies; valuation reads
ratings and roles).

## Soak checks
- Play styles still spread with tendencies added (#113's check: no style empty or above about half the group).
- The no-clash test passes (each word in one family).

## Interactions
#108 and #37 play styles and roles · #74 tendencies and style stats · #24 the wording standard · #27 personality ·
#44 GM labels · #42 agents · #36 fog (tendencies seen through tape) · #110 commentary (renamed words, All-Conference) ·
#71 person page · #69 next (valuation).

## Not in scope
Play-style names and weights (settled in #108). Personality traits themselves (#27). Person names and generators.

## Rob's answers (2026-11-30)
- **Q1** combined: one play style per player, #108's as defined, unchanged; the tendency style list goes (point 1).
- **Q3:** the coach trait Technician becomes **Mr. Fundamentals**.
- **Q4** was a misread: room pairs are unit chemistry, not fit; it's housekeeping now (point 4).
- **Q5** no habits.
- **Q2** yes: All-Conference and All-League.
- **Q3:** only the tag changes (Veteran leader); Aggressive mover and Win-now stay.
- **Q6** yes.
