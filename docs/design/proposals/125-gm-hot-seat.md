# #125 GM hot-seat behaviour — proposal

_Status: **approved 2026-12-02** (Rob: Q1–Q6 yes; each response a scaled valuation shift); body updated to the answers 2026-12-03 (proposal review). Group 13b (Rob 2026-12-01, from the review of whether owner standing touches AI
GMs). AI behaviour, with one rule that also applies to you: a rebuild declared under pressure buys less patience
(Q6, design 2). Every number is a placeholder to tune._

## What exists today
- **Owner standing (#15, approved):** every GM, yours and the AI's, has a standing with his owner (five areas, a
  5-step word, trend arrow); a warning (the emergency meeting at Low), then firing after a spell at Very low or a
  severe miss. **Same rules for AI GMs.**
- **Hot-seat news (#15 O5):** "GM on the hot seat" appears only through a real leak (#63) when his standing is Low or
  below. Other teams' standing is never shown.
- **Team direction (#80):** each AI team picks a direction (Win now … Blow it up) at the season review and the
  deadline; the direction is only horizon weights in #9's value. A **declared rebuild** buys owner and fan patience
  (Rebuild 2 seasons, Blow it up 3).
- **GM philosophy (#44):** seven scales (Win now ↔ Rebuild, Aggressive ↔ Cautious and others), seeded from traits;
  **drift** each season, including the owner pulling win now toward his wishes.
- **Owner approval of big deals (06 O2, #15):** an AI GM asks his owner the same way you do.
- **Missing:** a GM about to be fired behaves exactly like one with a safe job. Standing changes his fate, never his
  moves.

## The design
1. **Pressure, from his own standing** (Q1): a GM feels the hot seat when his standing is **Low or Very low**, or
   after the emergency meeting, and more in the last year of his contract. Pressure is gone when standing recovers
   to Fair or he's fired.
2. **How he responds: three ways, by personality and odds** (Q2). Rolled once when pressure starts, re-rolled at the
   next season review if it lasts:

   | Response | Who leans to it | What changes | Odds (placeholder) |
   |---|---|---|---|
   | **All in** | competitive, aggressive, high ego, older or late in his career | horizon shifts hard to this season (on top of his direction, about Win now's weights); risk tolerance up; deadline buyer; trades future picks and young players for veterans; signs older free agents; pays more | about 30 % |
   | **Hold steady** | professional, patient, secure (a long contract, a past title) | keeps the plan, apart from the small win-now lean every GM under pressure has (point 3) | about 55 % |
   | **Play it safe** | cautious, low ego, younger | avoids anything that can look bad: no big trades, no risky contracts, keeps his picks, favours sure things | about 15 % |

   A fourth path, **the reset:** a GM on the hot seat whose roster projects poorly may declare a **Rebuild** (#80) to
   buy the owner's patience instead, when his owner is patient and he's early in his tenure (odds, not a rule).
   - **What it buys** (#80, the same for you): for 2 seasons, losing costs his standing less, by the owner's
     patience and time horizon. It **doesn't lift** his standing: it slows the fall, so a GM already near the edge
     can still be fired.
   - **Declared under pressure, it buys less** (Q6): at Low, the patience counts half; at Very low, a quarter ("too
     late to call it a rebuild"). Same rule for you, so a rebuild declared to save your job is worth less than one
     declared with a secure job.
   - Then his response becomes Hold steady on Rebuild's horizon **without the win-now lean** (Rob 2026-12-03: a
     rebuild and a push for this season pull against each other).
3. **Every response is a valuation shift, scaled** (Rob 2026-12-02; Q3): each of the three moves #9's value the same
   few levers by its own full-size shift, and how much of it he applies is a **scale from 0 to 1**:
   - **scale = pressure × his lean:** pressure 0.5 at Low, 1.0 at Very low, +0.25 in his contract's last year (at most
     1); his lean 0.5–1 by how strongly his traits point to that response (a barely-competitive GM who rolled All in
     goes half as far as a fierce one).

   | Lever (#9, #10) | All in (full shift) | Hold steady (full shift) | Play it safe (full shift) |
   |---|---|---|---|
   | Horizon weights | toward Win now's 60/25/10/5 by the scale | a quarter of the way to Win now | a quarter of the way to Win now |
   | Risk quantile | +0.15 (prices the upside) | none | −0.15 (prices the downside) |
   | Own future picks | valued × (1 − 0.3 × scale) | × (1 − 0.05 × scale) | × (1 + 0.1 × scale) (he keeps them) |
   | Trade and FA activity odds | × (1 + 0.6 × scale), a deadline buyer | none | × (1 − 0.5 × scale); big moves need a clearly better deal |

   So even Hold steady leans a little to this season (every GM under pressure wants wins now), and the strength of
   any response grows as standing falls. These are the only changes: no new rules. The owner still approves big
   deals (06 O2), so an owner can stop a desperate GM's worst idea.
4. **What you see** (Q4):
   - his moves' public why lines (#10) say it: "All in: veterans for picks", "Playing it safe at the deadline";
   - hot-seat news only through leaks, as #15 O5 (never his standing itself);
   - the media's read (#80) calls it ("desperate", "buyers");
   - **your pro staff's note** on that GM in trade talks: "under pressure; overpaying for veterans" when they've
     seen it in his moves (fogged, can be wrong).
5. **The trade angle** (Q5): an All-in GM values veterans now and his own future picks less, so he's someone you
   can sell to. Nothing makes him dumb: he still values players by his own view; only his horizon is shorter.
6. **After:** fired GMs leave the trace (bad contracts, missing picks) for the next GM (#16's job market, #72's
   grades judge it). A survivor's response lands in his #44 drift (All in that worked pushes win now up).

## AI teams
This is AI teams. Your delegated GM never feels pressure (he follows your direction and limits).

## Soak checks
- GMs on the hot seat at any time: a handful league-wide.
- Of those: All in about a third, most hold steady, a few play it safe, the reset rare.
- All-in teams: more deadline buys, fewer future picks held; their records next season worse on average than
  steady ones (desperation costs).
- No team stripped of its whole future (owner approval and #9's values keep it sane).

## Interactions
#15 owner standing · #80 team direction · #44 GM philosophy and drift · #9 value (horizon, risk) · #10 decision loop
and why lines · #63 leaks · #55 media · #16 job market · #72 grades · 06 O2 owner approval · #40 trades.

## Not in scope
Your own GM's pressure (you feel it yourself); coaches' hot seat (#13's carousel).

## Questions for Rob
- **Q1.** Pressure from his own standing at Low or below (or after the emergency meeting), stronger in his
  contract's last year? _Recommend yes._
- **Q2.** Three responses by personality and odds (All in about 30 %, Hold steady 55 %, Play it safe 15 %), plus a
  rare reset into a declared rebuild? _Recommend yes; edit the odds._
- **Q3.** Each response a valuation shift (horizon, risk, own picks, activity odds), scaled by pressure × his lean,
  with Hold steady a small win-now lean, and owner approval still in force? _Recommend yes; edit the numbers._
- **Q4.** Shown through why lines, leaked hot-seat news, the media's read and your pro staff's fogged note?
  _Recommend yes._
- **Q5.** A desperate All-in GM as a trade partner who values veterans now and future picks less? _Recommend yes._
- **Q6.** The reset buys #80's patience (smaller standing hits for 2 seasons, never a lift), but declared under
  pressure it counts half at Low and a quarter at Very low, for you too? _Recommend yes._

## Rob's answers (2026-12-02)
- Each response is a valuation shift, scaled (design 3 rewritten to it).
- **Q1–Q6** yes.

## Backlog suggestions
- **Coach hot seat:** the same pressure for head coaches (play-calling going conservative or aggressive, playing
  veterans over rookies) under #13's carousel.
