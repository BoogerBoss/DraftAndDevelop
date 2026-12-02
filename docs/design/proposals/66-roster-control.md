# #66 Roster control: head coach vs GM — proposal

_Status: **dropped 2026-11-26.** Rob: "The user has final say on everything for his own team unless delegated." The
depth chart starts with you, not the head coach. Kept as a record only. (Written 2026-11-26.) Group 8 of the implementation order. Not current until
approved. Every number is a placeholder to tune._

## What exists today
- **You are the head of football** (08 8.13, #16). Any job can be handed to a named staff member on the "Who handles
  what" screen (08 I2) with Do it · Propose, I approve · Me.
- **The head coach already owns** the depth chart by default (#12; you can pin players, and he makes Suggestions when
  he thinks a pin is wrong) and game day (#14: he does what he wants; the analytics advice is yours to read).
- **The cut-down to 53** is a hard stop with its own screen (00 §12, #39).
- **Coach moods** (#13): the Control mood moves with promises kept or broken, play-calling given or taken, and being
  overruled on the interview panel. **Coach promises** (#13 S5, #7) already include "hiring control".
- **Coach preferences** (#13): winning, money, job security, **control**, scheme freedom…
- **#16 R13:** the interview question "Our head coach?" stays; a power coach's demands wait for #66.

**Gaps:** nothing says who wins when you and the head coach want different players on the 53; no coach ever asks for
more say; overruling him on players costs nothing; AI clubs all work the same way.

## Principles
1. **One new idea only: "final say on the 53"**, a contract term a head coach can hold. Everything else uses what
   exists (promises, the Control mood, Suggestions, delegation).
2. **You always own the money:** contracts, trades, the draft and free agency stay yours. Final say is about who is
   kept and who plays, not who is brought in.
3. **Odds, not rules:** who asks for it, and whether he budges, are odds from his personality and his tie with you.

## The design

### R1. Without final say (the default)
- At the **cut-down** and whenever a roster spot is decided, the head coach sends his list as a **Suggestion** (keep,
  cut, practice squad), as #12 does for the depth chart.
- You accept it or change it. Each change against his wish is **overruling him**: a Control mood hit sized by how much
  he cared (a starter he wanted: large; the 53rd man: small).
- The depth chart works as today (#12).

### R2. A power coach asks for final say
- **Who asks:** a head-coach candidate asks for it as a hiring demand when his **reputation is high** and his
  **control preference is high**. Odds, e.g. a third of top-reputation coaches with a strong control preference;
  almost never an unproven coach.
- **When:** in the hiring talk (#13), as one of his demands beside money and play-calling; or at an extension.
- **Your answer:** Yes (it's a promise, #7) · No (he may walk: odds from how much he wants the job) · Yes, if (a
  condition such as "until we miss the playoffs", which ends it).

### R3. With final say
- **The 53 and the depth chart are his.** The cut-down, practice-squad moves and the depth chart follow his list. You
  can't overrule him there.
- **You can ask him** to keep or play a player: he agrees by odds (his tie with you, how much he cares about that
  player). A no stands.
- **Going over his head** is possible but **breaks the promise** (#7's cost: Control mood, his tie with you, and the
  locker room hears).
- **Bringing players in stays yours.** But a player you sign may not make his 53 or his depth chart.
- **The "Who handles what" screen** shows the 53 and depth chart rows as **"Head coach (final say)"**, locked.

### R4. How a power coach builds a roster
He leans **win now**: he keeps proven veterans over young players with upside, and plays them. His scheme fit counts
more than in your rankings. That's the visible trade-off: an experienced coach with control, at the cost of youth.

### R5. When it ends
- With his contract, or when he's fired or leaves.
- At an extension he may ask to keep it. Refusing makes him likelier to leave.
- A "Yes, if" condition ends it when it's met.

### R6. Your job and the owner
- **Job offers** (#16) may come with **"Our head coach has final say on the 53"** when the club's head coach holds it.
  You see it on the offer and can still take the job. The interview's "Our head coach?" answer can't remove it while
  his contract runs.
- **Owners** don't grant it themselves. It only comes from the head coach's contract.

### R7. AI clubs
The same rules. An AI GM's #44 philosophy decides whether he gives it (a cautious GM rarely does). Clubs with a power
coach show it on the team page and keep older rosters, which makes the league more varied.

## Not in scope
- **Final say on the draft, trades or free agency.** It stays yours.
- **A new rating.** It uses reputation, the control preference and #44's scales.
- **Game day.** The head coach already runs it (#14).

## Soak checks
| Check | Target |
|---|---|
| Clubs with a power coach | about 3–6 of 32 |
| Their rosters' average age vs the league | older, by about 1 year |
| A power coach saying yes when you ask | about 30–50 % |

## Questions for Rob
See the condensed list sent 2026-11-26.
