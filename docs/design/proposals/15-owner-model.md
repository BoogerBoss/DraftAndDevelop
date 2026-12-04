# #15 Owner model — proposal

_Status: **approved 2026-11-25** (written 2026-11-18, refreshed 2026-11-25). Group 9 of the implementation order.
Rob's answers override the Refresh, and the Refresh overrides the older sections where they differ. The money limits
(O4) moved to #49. Every number is a placeholder to tune. Body updated to the answers 2026-12-03 (proposal review)._

## Refresh (2026-11-25)
**Approved since 2026-11-18 that this builds on:** #5 relationships, #6 locker room, #7 promises, #13 staff loop, #14
analytics, #16 your career, #24 wording, #40 trades and contracts, #41 approval groups, #44 GM philosophy, #63 rumours,
#87 room measures, and the consistency review.

**O1. Already settled elsewhere** (old questions 11–17 drop):
- **Review timing:** each club's review is on the day after its last game (Black Monday if it misses the playoffs).
  Goals and the expectation's first read are set there and fixed at camp opening. _#16 Q5, approved._
- **Warnings:** you're fired only after a warning in your current spell at Low or Very low: the emergency meeting, or
  a final warning at the review whose condition comes from §6's area table. _#16 Q4, approved._
- **Interest elsewhere** (listening, asking, declining) moves **Culture**. _#16 §6, approved._
- **One "Fans" value**, on #24's attitude ladder; the Money area reads it. _#24 Q3._
- **Personality words:** #24's two-ended ladder: Very [low end] · [low end] · **Balanced** · [high end] · Very [high
  end], each scale naming its ends in data (e.g. Very impatient · Impatient · Balanced · Patient · Very patient).
  §7's table becomes the scale-end data. _#24._
- **Area importance words:** #24's amount ladder (None · Low · Some · Strong · Very strong), replacing "Matters most
  …". _#24._
- **Progress words:** On track · Behind · Met · Missed, the same as #7 (§3's "At risk / Off track" go). _#7 Q9._

**O2. The Culture area's inputs** (renamed from "Conduct and culture", Rob 2026-11-25), updated to what's approved:
- **Broken promises** (#7). Broken tags drop: tags are only messages to other GMs since #40 and cost nothing.
- **Players** = #87's buy-in (the locker room's view of you, #41).
- **Staff** = #41's staff approval (replaces "staff harmony").
- **Media** = #41's media approval.
- **League incidents; unhappy, checked-out or holdout players** (#6).
- **Ignoring the owner on the interview panel** (09 5h).
- **Interest in other jobs** (#16).
- **Culture goals** (§4).

**O3. Standing and the owner's tie with you are different things** (#5, #16). Standing is his judgement of your work
this spell; it fires you. His tie with you is #5's memory ("fired him", "won us a title"); #16's hiring reads it.
Neither feeds the other.

**O4. The owner's money limits** (from #40, Rob 2026-11-21: "whether he will pay big signing bonuses and guarantees up
front, limits on the size or length of guarantees, deals that need his OK, and how this sits with the league's cash
floor").
- **What it covers:** **cash paid up front**: signing bonuses and fully guaranteed money. Not the cap, which #40
  already handles. Player cash is already one of the budget's areas (00 §14).
- **No new rating.** It comes from his **spending** scale, his **motive** (a pride owner pays for stars) and the
  club's **revenue** (big markets have more to spend), not from a wealth rating.
- **His comfort line:** each deal's guaranteed money and length is measured against a line set by those three.
  - **Inside the line:** you just do the deal. Nothing changes.
  - **Over the line:** the deal needs **his OK** before you can offer it, as a to-do Decision. He answers **Yes · No ·
    Yes, if** (a condition such as "only if we make the playoffs", which becomes a goal like any O2 condition).
  - **The odds** of a yes rise with his spending scale, your standing, a pride owner and a star player, and fall after a
    recent no on the same player. Odds, not a hard cap: even a tight-fisted owner sometimes says yes.
  - Asking costs nothing. Going around him isn't possible: the deal can't be offered without the yes.
- **Length:** a guarantee longer than his line (e.g. 3+ years for a frugal owner) also needs his OK.
- **The cash floor** (the league's 90 % minimum spend): when the club is heading under the floor, his line rises by the
  shortfall. He'd have to pay it anyway, the same logic as #40's planner.
- **What you see:** the owner card and the contract screen show his line in words and money, e.g. "Comfortable up to
  $40M guaranteed, 2 years". A deal over it shows **Needs the owner's OK**.
- **AI teams:** the same rules. An AI GM's free-agency spending (#44) works inside his owner's line and asks the same
  way.
- **Delegation:** your delegated GM never asks the owner. Over-the-line deals come to you (#40's limits).

**O5. Hot-seat news goes through rumours** (#63: only real leaks). "GM on the hot seat" appears when an owner's
standing for his GM is Low or below and a leak happens. Other teams' standing is never shown (old Q9).

**O6. Simplify the overall standing:** drop the **85 cap** on each area. Rob (2026-11-25) also dropped the worst-area
rule: overall is the weighted mean, with Winning weighing more than the other four combined (§1).

**O7. AI pushback** uses #44's **aggressive ↔ cautious** scale (was 03 B9's "aggressive GMs").

**O8. A new hire** includes you after taking a new job through #16 (approved). The grace period (§2) applies.

### Questions (refreshed; these replace the old list at the end)
1. **Standing by five areas** (Winning, Development, Conduct and culture, Goals, Money), each shown as a word and an
   arrow with how much it matters to this owner. Overall is the weighted mean, **at most one step above the worst area
   that matters**, and the 85 cap is dropped (O6)? _Recommend: yes._
2. **The grace period:**
   - in year 1 you're never fired, and misses count half;
   - in year 2 only the review can fire you;
   - your tenure at the start of a save is 0, while AI GMs are staggered.

   _Recommend: yes._
3. **A visible yearly expectation** ("8–9 wins: compete for the playoffs") with a Why?, from the **public power
   ranking**, not true strength. A first read at the review, fixed at camp opening? _Recommend: yes._
4. **Culture goals:** the owner sets 0–2 by personality ("Play young players", "Keep our stars"…), with small stakes in
   their own area. Missing one never fires you on its own? _Recommend: yes._
5. **Pushing back:** one goal a season at camp opening, with a reason. The owner agrees, meets you halfway or refuses,
   by odds. A small cost is always paid, halved for a valid reason. The vision can be pushed back only when a new one is
   drawn? _Recommend: yes._
6. **The emergency meeting's condition comes from the worst area** (e.g. a bad locker room: no incident and no new
   Unhappy player for 6 weeks)? _Recommend: yes._
7. **Business layer Off:** the Money area is greyed and its weight spread over the others? _Recommend: yes._
8. **The owner's money limits (O4):** a comfort line on guaranteed money and its length from his spending, motive and
   the club's revenue. Over the line needs his OK, decided by odds. The cash floor raises the line, and AI teams follow
   the same rules? _Recommend: yes._

### Rob's answers (2026-11-25)
- **Q1, the areas: changed.**
  - **"Conduct and culture" is renamed Culture** (name only; same inputs, O2). The rename also applies in #16.
  - **"Winning cures all"**: Winning outweighs the others, in both directions. A winning season keeps you safe with
    poor other areas; a losing season sinks you with good ones.
    - Winning's weight is **more than the other four combined** (about 0.55 against 0.45; tune). Personality still
      shifts the other four among themselves and nudges Winning only a little.
    - **The worst-area rule is dropped**, along with the 85 cap (O6). Overall is the weighted mean.
  - **The emergency meeting** is called when overall falls to Low (as before), **and also when any single area falls
    to Very low.** That second kind is a warning about that area, with its condition from §6's table and the usual −8
    in that area if missed. It carries no firing risk: it isn't the pre-firing warning unless overall is also Low or
    Very low.
- **Q2, the grace period: changed.** One grace rule (no slower area pace):
  - **You can be fired in any year** (always after a warning, #16).
  - **Missed goals count less**, by the owner's patience:
    - year 1: 25 % (very patient) to 75 % (very impatient);
    - year 2: 60 % to 100 %;
    - year 3 on: 100 % for everyone.
  - **Met goals always count in full.**
  - **You start a save as a new hire** (tenure 0); AI GMs stay staggered.
  - This replaces §2's table (no "never fired in year 1", no review-only year 2, no pace multipliers). The expectation's
    first-season basis (§3: judged on the inherited roster) stays.
- **Q6, the meeting's condition from the area:** yes. **Q7, business layer Off:** yes.
- **Q8, money limits: moved to backlog #49** (budget allocation and balance), which needs more detail. O4 is kept
  here as the starting point only.
- **Q3, the expectation: yes, with scaled outcomes** (Rob 2026-11-25). Every goal is measured in **steps** from its
  target, and each step counts.
  - **The win goal:** one step = one win outside the band. Each step below costs **4** points of standing (tune) and
    keeps counting at full size. Above the band, success **tapers** (Rob's example, band 8–9):

    | Wins | Result | Extra above "met" |
    |---|---|---|
    | 9 | Met (full) | 0 |
    | 10 | Above | +2 (half a step) |
    | 11 | Well above | +3 (+1 more) |
    | 12+ | Same as 11 | +3 |

  - **Playoff wins** add on top (about +1 step each; tune).
  - **Grace** discounts misses only (Q2).
  - **The review shows it in words:** Well above · Above · Met · Just short · Short · Well short.
  - **Other goals** use the same shape (a full miss per step below; half, then a quarter, then flat above) with their
    own steps and **smaller amounts** (confirmed by Rob 2026-11-25): the win goal 4 points a step, secondary and
    stretch goals 2, culture goals 1. Winning stays what matters most.
- **Q4, culture goals: approved.** They come from his personality (which kinds he cares about; involvement sets how
  many: 0–2) filtered by the club's situation (e.g. "Develop a quarterback" only with a young QB, "Keep the room
  together" after a season with unhappy players). Picked at the review, fixed at camp; his vision can add one.
- **Q5, pushback: agreed, as a swap.** At camp, for one goal a season, you may ask to swap it:
  - **one for one:** he offers 2–3 replacements he'd accept, built from his personality and your situation;
  - **one for two:** two smaller goals that together ask about as much.

  He agrees by odds: higher when the replacement fits what he cares about and when your standing is good. A refusal
  keeps the original and costs a little; an accepted swap costs nothing. It never applies to conditions agreed in
  meetings or talks. This replaces §5's reasons and easing.


**Owner's impact on team building and financing (Rob 2026-11-21, from #40):** the owner places restrictions on
how you build the team: whether he will pay big signing bonuses and guarantees up front (cash, not cap), limits on
the size or length of guarantees, deals that need his OK, and how this sits with the league's cash floor. #40 only
carries out deals inside his limits. _Superseded by backlog #49 (2026-11-25): the details are designed there; O4 is
the starting point (his spending scale, motive and the club's revenue, not a wealth rating)._

## What exists today

### In the docs
- **The owner as a person (06 #1, U3; 00 §14):** generated per team, personality on 5 scales (patience · spending
  frugal ↔ spender · time horizon win-now ↔ long-term · involvement hands-off ↔ meddling · motive pride ↔ profit),
  **stored 1–20, shown as words** (Rob 2026-11-18), "a little fogged at first".
- **Goals (06 #2; 00 §14):** tiered primary / secondary / stretch each season, plus a multi-year vision; goals
  beyond winning (develop the QB, playoffs, profit, fan approval, drafting).
- **Job security (06 #3; 02 #25):** standing with the owner, **a warning before firing**, patience from personality
  and market size; being fired continues the save (the job market after a firing is backlog #16).
- **Standing (06 U4; 00 §14; 05 S7):** a **5-step label (very low → very high) plus a trend arrow, never a number**
  (Rob 2026-11-18). **Emergency meeting at "low"** (06 O1, U4; Rob 2026-11-18). Fired after a spell at "very low" or a
  severe miss. The owner is one of the five approval groups (05 S7). Owner standing's Why? shows **+ / ++ or − / −− only**
  (09 6e; two levels since #30, 2026-11-19).
- **Season review (06 O1):** report card vs goals, verdict, next season's goals (**you can suggest emphasis**), next
  year's budget, **one pitch for extra money** (a rejected pitch costs a little standing).
- **One-off conversations (06 O2):** max 2 a season at key moments; yes / no / yes-with-a-condition, and the
  condition becomes a goal.
- **Meddling (06 #5)** runs through the storyteller; **a meddling owner may fill interview slots, and sits on the
  interview panel** — ignoring him costs standing (09 5h).
- **Difficulty (08 I3; 09 7a):** "owner patience" is one of the management difficulty dials.
- **Setup (09 7b step 4):** each team card shows "owner personality and expectations".

### In the code (mgmt `owner.cpp`, `data/owner/owner.json`, MG31)
| Built | How it works now |
|---|---|
| Personality | 5 scales rolled 1–20 (mean 10.5, sd 4). Fog: the GM's read is truth ± 3 / 2 / 1 / 0 by seasons known (`owner_scale_seen`). Only two pole words per scale in data (`scaleLabels`). |
| Standing | **One hidden 0–100 number.** Each game week it moves toward `55 + 110 × (win share − expected) + fan term`, where **expected = last season's win share clamped 0.3–0.7** (never shown). Pace `0.12 × (1.4 − patience/20) × market`. Labels at 80 / 60 / 40 / 20. |
| Goals | `set_goals` at the **new league year** (not at the review): three templates picked from last season's win share (≥ .6 contend, ≤ .4 and long-term rebuild, else middle). Win targets are `games/2` or `games/3`. Secondary from horizon / motive. |
| Vision | 60+ data-driven visions with filters, 5 counting modes, staggered at league start. Many are culture-like already (draft_pipeline, get_younger, clean_house, happy_room, win_with_our_own). |
| Review | Goal stakes (primary +10 / −18, secondary +5 / −7, stretch +8 / 0, vision ±15) **added straight to standing**. The AI pitch; −2 if rejected. |
| Meeting | First fall to Low (or Very low) in a season: "win 2 of the next 4"; −8 if missed. |
| Firing | After `6 + patience/5` game weeks at Very low, or at the review at Very low with the primary missed. **`minSeasons: 2`** means no in-season firing before year 3 and no review firing before the end of year 2. |
| Tenure | At league start **every GM, the user's included**, has served 0–6 seasons at random (`startTenure`), so the user may start with no protection. |
| Talks | Condition is always "win at least half + 1". |

### Gaps and disagreements
1. **No grace period in the docs** (genre review 14.1, H15). The code has one (`minSeasons`), undocumented, and
   it doesn't apply to the user at league start (random tenure).
2. **One number decides everything.** Winning drives the weekly target; money, conduct and development reach
   standing only through goals at the review. A winning team can hide a broken locker room or a loss-making club
   (genre review 14.1; FM's board-confidence breakdown, fm26 review #50).
3. **The expectation baseline is hidden** and is just last season's record (genre review 14.3, H16).
4. **No culture goals and no pushback** (fm26 review #49 and recommendation 7; genre review 14.2). 06 O1's "suggest
   emphasis" isn't built.
5. **Timing:** 06 O1 sets next season's goals at the review; the code sets them at the new league year.
6. **Two writers for owner approval:** `culture.cpp approval_week` moves an owner target, and `owner_week` then
   overwrites `approval["owner"]` with standing. Standing should be the only source.
7. **No guaranteed warning:** the code can fire after a Very-low spell without a meeting in that spell, but 06 #3
   requires a warning.

## Principles
1. **Judge the job, not the luck of the draw.** A new hire is judged lightly on the roster he inherited, then fully
   on what he built.
2. **Winning cures all** (Rob 2026-11-25). Winning outweighs the other areas combined, in both directions: a winning
   season keeps you safe with poor other areas, and a losing season sinks you with good ones. The other areas still
   move standing and can call a meeting of their own (§6).
3. **The bar is visible.** You always know what the owner expects this year, in plain words, and what set it.
4. **Words, never numbers** for standing and personality (00 §14; 09 6g). Goals and win targets are targets, so
   they show as counts.
5. **Owners differ.** Personality decides what he weighs, how fast he judges, which culture goals he sets, and
   how he takes a goal swap.
6. **No chores.** One season-start check-in, one review, meetings only when something changed (09 6g; 00 §12).
7. **Same rules for AI GMs** (00 §13).

---

## The design

### 1. Standing by area
Standing has **five areas**. Each area keeps its own hidden 0–100 score (like today's standing) and shows a 5-step
label and an arrow. **Overall standing** is built from the areas and is still the one label the rest of the game
reads (firing, the meeting, the owner approval group, 05 S7).

| Area | What moves it | When |
|---|---|---|
| **Winning** | Win share against **the yearly expectation** (§3), playoff progress against it | Each game week; playoff rounds |
| **Development** | Young players' (25 or under) **game grades and snaps** (07 G2), own picks in years 1–3 starting, young players' awards and Pro Bowls, the end-of-season development report (progression.md §10) | Weekly (small), mostly at the review |
| **Culture** | The inputs in O2: broken promises (#7), players' buy-in (#87), staff approval and media approval (#41), league incidents, unhappy, checked-out or holdout players (#6), ignoring the owner on the interview panel (09 5h), interest in other jobs (#16 §6), culture goals (§4) | Weekly and on events |
| **Goals** | Primary / secondary / stretch goals, the vision, conditions from talks (06 O2) and meetings | At the review; when a condition is settled |
| **Money** | Operating result against the owner's share (today's `profit` test), revenue against the forecast, **Fans** (the one value on #24's attitude ladder; moves here from today's weekly fan term) | Weekly (fans), at the review (books) |

- **Development reads visible facts only** (grades, snaps, starts, awards), never true ratings, so the owner's view
  can't leak hidden growth (progression.md principle 9).
- **The Goals area moves at the review**, so in-season it shows each goal's progress instead (§6).
- **Business layer Off:** the Money area is greyed out ("Off: not judged") and its weight spreads over the
  others. The owner stays usable when Off (00 §14). Delegate and Full are judged the same way; the CFO and
  marketing director are your staff.

**Area weights by personality** (placeholders). **Winning cures all** (Rob 2026-11-25): Winning weighs **more than
the other four combined**, about 0.55 against 0.45. Personality nudges Winning only a little and shifts the other four
among themselves; the other four are then renormalised to sum to 1 − Winning.

| Area | Base | Shifts |
|---|---|---|
| Winning | 0.55 | +0.03 win-now (horizon 1–4), +0.02 pride (motive 1–8), −0.03 long-term (horizon 17–20) |
| Development | 0.10 | +0.05 long-term (horizon 17–20), +0.03 horizon 13–16 |
| Culture | 0.10 | +0.03 meddling (involvement 13–20), +0.03 pride |
| Goals | 0.15 | — |
| Money | 0.10 | +0.05 profit (motive 13–20), +0.03 frugal (spending 1–8) |

The screen shows each weight as a word on #24's amount ladder (None · Low · Some · Strong · Very strong; O1).

**Building overall standing:** the **weighted mean** of the area scores. No cap and no worst-area rule (O6, Rob
2026-11-25).

Each area moves toward its own target at today's pace (`0.12 × (1.4 − patience/20) × market`; 06 U4) with the
difficulty's owner-patience dial (08 I3). Overall is computed from the areas and is not smoothed again.

### 2. The grace period (new hire)
A **new hire** is you at the start of a save, you after taking a new job (#16), or an AI GM hired after a firing.

One grace rule (Rob 2026-11-25), with no slower area pace:

| | Year 1 | Year 2 | Year 3 on |
|---|---|---|---|
| Missed goals count | 25 % (very patient) to 75 % (very impatient) | 60 % to 100 % | 100 % for everyone |
| Expectation (§3) | Inherited roster only, minus a 1-win grace margin; last season ignored | Last season counts half | Full |
| Firing | **Any year**, always after a warning (#16, §6) | Same | Same |
| Meeting | As normal | As normal | As normal |

- **Your tenure at the start of a save is 0** (a new hire). AI GMs keep their staggered 0–6 seasons
  (`startTenure`), so the league's clocks don't all run out together.
- **Met goals always count in full.** Grace softens misses only, so a strong first year still lifts standing.
- Today's `minSeasons: 2` protection goes.
- **The screen says so:** a "First season: the owner is judging you on the roster you inherited" tag on the Owner
  screen and the Home card.

### 3. The yearly expectation (visible)
Each season the owner states one expectation: a **win band plus a headline**, e.g. **"8–9 wins: compete for the
playoffs."**

**When:** a first read at the season review (06 O1), **fixed at camp opening** (00 §2), once free agency and the draft
have shaped the roster. Camp opening is the **season-start check-in**, where you can ask to swap a goal (§5).

**Expected win share** (placeholders):
`e = 0.45 × roster projection + 0.30 × last season's win share + 0.25 × 0.5`
then + **market** (+0.01 per market step above 3, −0.01 below; big markets demand more, 06 #3)
+ **owner** (+0.02 win-now or very impatient; −0.02 long-term and patient)
− **grace** (§2), clamped to **0.25–0.75**.
- **Roster projection** = the **public preseason power ranking** (00 §16; the league consensus, like the draft
  consensus board in 00 §8) mapped from rank 1 = .75 to rank 32 = .25. Until power rankings exist, use
  `team_strength` rank with noise. The owner reads the media, not true ratings.
- **Win band** = expected wins (e × games) shown as two whole numbers (e.g. 8.4 → "8–9").

**Headline ladder** (by e; works for 16 or 17 games, 00 §1):

| e | Headline | Default primary goal |
|---|---|---|
| ≥ .70 | Contend for the title | Make the playoffs (stretch: win the championship) |
| .60–.69 | Win the division | Make the playoffs (stretch: win the division) |
| .50–.59 | Compete for the playoffs | Win at least {low} games (stretch: make the playoffs) |
| .40–.49 | Be competitive | Win at least {low} games (stretch: a winning record) |
| < .40 | Show progress | A development goal, e.g. "3 of our young players start 8+ games" (secondary: win at least {low}) |

- This **replaces** `set_goals`' hard-coded thresholds and the `games/2`, `games/3` win targets.
- The secondary goal still comes from horizon and motive (today's code). Your "suggested emphasis" at the review
  (06 O1) tilts which secondary or culture goal is drawn, at no cost.
- **The Winning area's weekly target** uses e in place of today's hidden "last season clamped".
- **Why? on the expectation** lists its factors as + or − lines: "Media rank us 9th +", "Last season 6–11 −", "Big
  market +", "Win-now owner +", "First-season grace −".

**Scaled outcomes** (Rob 2026-11-25, Q3 in Rob's answers): every goal is measured in **steps** from its target. Each
step below costs a full amount; above the target, success tapers (half a step, then a quarter, then flat). Amounts a
step: the win goal 4, secondary and stretch goals 2, culture goals 1; playoff wins add about +1 step each. Grace (§2)
discounts misses only. The review shows it as Well above · Above · Met · Just short · Short · Well short. This
replaces the code's fixed stakes (primary +10 / −18 and so on).
_Open: which area takes each goal's points (the Goals area, or Winning for the win goal), and what a "met" goal itself
is worth._

### 4. Culture goals (optional, owner-set)
Some owners care **how** you win. Each season the owner may set **0–2 culture goals** (Rob 2026-11-25): his
personality picks which kinds he cares about, his involvement sets how many, and the club's situation filters them
(e.g. "Develop a quarterback" only with a young QB, "Keep the room together" after a season with unhappy players).
Picked at the review, fixed at camp; his vision can add one. Data; most reuse existing vision metric kinds:

| Culture goal | Metric (existing kind where one exists) | Area | More likely when |
|---|---|---|---|
| Play young players | Snap share of players 25 or under ≥ 35 % (new) | Development | Long-term |
| Draft well | Own picks in years 1–3 starting 8+ games ≥ 2 (`drafted_starters`) | Development | Long-term, frugal |
| Build through the draft | Share of the top 22 drafted by us ≥ 40 % (`homegrown_share`) | Development | Long-term, frugal |
| Develop a quarterback | Young QB 75+ (`develop_qb`) | Development | Long-term |
| Stay out of trouble | No league incidents (`incidents`) | Culture | Meddling, pride |
| Keep the room together | No Unhappy players at season end (`unhappy_players`) | Culture | Patient |
| Keep our stars | No 85+ player lost in free agency (`stars_lost`) | Culture | Spender, pride |
| Keep the payroll lean | Cap use ≤ 90 % (`frugal_playoffs` without the playoffs part) | Money | Frugal, profit |
| Stand by the coach | No head-coach change (`hc_changes`) | Culture | Patient |
| Grow abroad | International players ≥ 3 (`international_players`) | Money | Teams abroad |

- **Count:** hands-off owners (involvement 1–6) usually set none; meddling owners (15–20) usually set two.
- **Stakes are small** (1 point a step, the scaled shape in §3) and land in **their own area**, not in Goals. That's
  why they are "optional": missing one never fires you on its own, but ignoring the owner's culture year after year
  drags that area down.
- They are not standing rules on your hands: nothing is blocked. You can ask to swap one like any goal (§5).

### 5. Swapping a goal (season start)
Rob 2026-11-25: pushback is **a swap**, replacing the old reasons and easing. At the **camp-opening check-in** (§3)
you may ask to swap **one** goal a season: primary, secondary, stretch or a culture goal. It never applies to a
condition agreed in meetings or talks (06 O2).

1. **Pick the goal and the swap:**
   - **one for one:** he offers 2–3 replacements he'd accept, built from his personality and your situation;
   - **one for two:** two smaller goals that together ask about as much.
2. **The owner answers by odds:** higher when the replacement fits what he cares about and when your standing is
   good. _Open: the odds' terms and sizes._
3. **The cost:** an accepted swap costs nothing. A refusal keeps the original goal and costs a little. _Open: how much
   a refusal costs, and in which area._

- **The vision** can be swapped only when a new one is drawn. That uses the season's one swap.
- **The owner reopens a goal himself, at no cost**, when something big changes mid-season (the starting QB lost for
  the year before week 6). One to-do line: "The owner has eased this year's target to 7–8 wins." It's not a
  meeting.

### 6. The emergency meeting, warnings and firing
- **Emergency meeting** (06 O1, U4), two kinds (Rob 2026-11-25):
  - **Overall:** the first time in a season that **overall falls to Low**. Its condition comes from the worst area.
  - **Area:** when **any single area falls to Very low**. A warning about that area, with that area's condition. It
    carries no firing risk: it isn't the pre-firing warning unless overall is also Low or Very low.

  Conditions by area (placeholders):

  | Area | Condition |
  |---|---|
  | Winning | Win 2 of the next 4 (today's rule) |
  | Development | Start or give 40 %+ snaps to two named young players for 4 weeks |
  | Culture | No league incident and no new Unhappy player for 6 weeks |
  | Money | Keep Fans from falling for 6 weeks; no new budget overrun |
  | Goals | Put one primary goal back on track by the next check |

  A missed condition costs **−8 in that area** (today's −8). _Open: how many meetings a season (today's rule is at
  most one; with area meetings, whether the cap is overall, per kind or per area)._
- **Warning before firing (06 #3):** you can be fired only after a **warning** in your current spell at Low or Very
  low. A warning is an overall meeting, or a "final warning" at the review. This closes the gap the code has now. #16
  uses the same rule; a final warning's condition comes from the area table above.
- **Firing rules** stay as built, in any year (§2; `minSeasons` goes): a spell of `6 + patience/5` game weeks at Very
  low overall, or the review at Very low with the primary goal missed. Only **overall** standing fires you; areas reach
  it through the weighted mean.
- **One-off talks (06 O2)** keep their cap of 2. Their condition now matches the topic: a facility opportunity's
  condition is a Money or Development target, not always "win half + 1".

### 7. Owner personality, shown as words
Stored 1–20 (06 U3). **Every person carries these five scales (#163, Rob 2026-12-03); owners are the ones who read
them**, and where #27 maps one onto an existing trait or scale, that one is used instead. Shown in five bands, using the same cut points as scheme proficiency (1–4, 5–8, 9–12, 13–16,
17–20; 04 A2). Final wording waits on the one wording standard (#24).

| Scale | 1–4 | 5–8 | 9–12 | 13–16 | 17–20 |
|---|---|---|---|---|---|
| Patience | Very impatient | Impatient | Even-tempered | Patient | Very patient |
| Spending | Tight-fisted | Frugal | Balanced | Free-spending | Lavish |
| Time horizon | Win now at any cost | Win now | Balanced | Long term | A builder |
| Involvement | Hands-off | Light touch | Interested | Involved | Meddling |
| Motive | All about pride | Pride first | Pride and profit | Profit first | All about profit |

- **Fog** stays as built: the read is truth ± 3 / 2 / 1 / 0 by seasons known, so an early word can be one band off.
  It carries the standard **4-block confidence meter** (09 6g) until it is exact.

**What each scale does** (✔ built, ✚ this proposal):

| Scale | Effects |
|---|---|
| Patience | ✔ standing pace, firing spell length, vision filters · ✚ grace on missed goals (§2), culture-goal choice |
| Spending | ✔ pitch and talk acceptance, budget maximums (business.json `spenderMaxBonus`) · ✚ Money weight, culture goals |
| Time horizon | ✔ goal templates, visions · ✚ area weights (Winning vs Development), expectation bias |
| Involvement | ✔ visions; meddling in hiring (09 5h) · ✚ number of culture goals, Culture weight |
| Motive | ✔ owner's share of revenue, AI business priority, profit goals · ✚ Money and Culture weights |

---

## What you see
**Business → Owner** (09 Business section). It stays usable when the business layer is Off (00 §14).
- **Header strip:** owner name · five personality words (with the meter while fogged) · **overall standing label +
  arrow** · your tenure · the grace tag in years 1–2.
- **Main area, top: "Where you stand"**, one row per area: area · label · arrow · how much it matters (word) · the
  top two things that moved it ("Bell's suspension −", "Rookies starting +"). Clicking a row opens Why? (+ / −
  lines only; 09 6e). The Money row is greyed when the business layer is Off.
- **Main area, middle: "This season"**: the **expectation line** ("2027: 8–9 wins — compete for the playoffs")
  with its Why?, then the goals table: tier · goal · status word (**On track · Behind · Met · Missed**, O1)
  · area. Culture goals are marked "Culture". An **Ask to swap** button shows on the camp-opening check-in only.
- **Main area, bottom: "The vision"**: label, seasons left, progress ("1 of 2 playoff trips").
- **History:** a band chart of the overall label by week over the seasons (labels, no axis numbers).
- **Context column:** the owner's to-do items · next owner date (review, check-in) · an active meeting condition
  with progress.

**Elsewhere:**
- **Home card "Owner":** overall label + arrow, the expectation line, and the worst area if it's Low or below
  ("Locker room: Low ↓").
- **Season-start check-in** (camp opening): one to-do Decision line, "The owner's goals for 2027 — Accept / Ask to
  swap". It is always yours (todo-delegation-advisors: owner requests are "Me (always)"). If you miss the deadline,
  you accept.
- **Season review** (06 O1): the report card gains one line per area (label before → after, the main reasons).
- **Front Office Handbook → Systems → Owner standing:** the five areas, what moves each, Winning's
  weight, the grace period, as factors and directions only (09 6f).
- **Other teams' owners:** the team page header (09 6c) shows owner personality words, fogged. Their standing is
  never shown; when it's Low or below, the news may say "GM on the hot seat" when a leak happens (#63, O5).

## AI teams
- **Same rules** for every AI GM: areas, grace, expectation, culture goals, meetings, firing (00 §13).
- **Swaps:** an AI GM asks to swap when a goal's win target sits 2+ wins above his own projection. GMs at the
  aggressive end of #44's **aggressive ↔ cautious** scale ask more (O7).
- **Culture goals in AI decisions:** used only as **tie-breaks inside a small margin** (e.g. "Play young players":
  between two players within 1 overall on the depth chart, the younger starts). Never a bad decision (00 §15
  "delegation never does anything stupid").
- **Delegation for you:** the owner's goals show up in staff suggestions ("the owner wants young players: start
  Diaz"), quality by the suggester's ratings (09 6g).

## Interactions
| System | How |
|---|---|
| **#16 Your career after a firing** | Firing hands over to it. A new job starts the grace period. The owner's personality words are what you "read" in owner interviews. |
| **#29 Sponsors** | Sponsor revenue feeds Money. The parked vision `naming_rights` switches on. A pride owner counts selling a local stadium name against Culture. |
| **#13 Staff loop** | Staff approval (#41) and coach changes feed Culture; "Stand by the coach" culture goal. |
| **#5, #6 Locker room** | Unhappy players, collective demands and public trade demands move Culture. |
| **#7 Promises with conditions** | Owner conditions (talks, meetings, eased goals) use the same tracked-condition component and progress bar. |
| **#10 League moves and news, #63 rumours** | "Hot seat" stories only through real leaks (#63); firings with the owner's real reason. |
| **#24 Wording / #30 Why?** | Personality word ladders; the Why? shows area + / − lines, never the score or the weights' numbers. |
| **Progression (progression.md)** | Development reads grades and snaps, which also drive growth, so playing youngsters well pleases a long-term owner. |
| **05 S7 approval** | The owner approval group = overall standing (one writer: owner.cpp). |
| **08 I3 difficulty** | Owner patience scales area pace, firing spell length and grace on missed goals. |
| **#20 Soak** | New checks below. |

## Soak checks
| Check | Target (placeholder) |
|---|---|
| GMs fired a year (existing check) | 2–7 |
| GMs fired in their first season | rare: well below the year-3-on rate (firing is allowed in any year since 2026-11-25) |
| Firings with no warning in that spell | 0 |
| Mean GM tenure at firing | 3–6 seasons |
| Firings where the worst area was not Winning | 10–35 % |
| End-of-season overall labels, league-wide | Very high 5–15 % · High 20–35 % · Neutral 30–45 % · Low 10–20 % · Very low 3–10 % |
| Expectation accuracy: mean abs(actual wins − band midpoint) | ≤ 2.5 wins |
| Teams above / in / below their band | about 35 / 25 / 40 % |
| Goal swaps: share accepted | 35–60 % |
| Culture goals met | 40–65 % |
| Emergency meetings a season, league-wide | 4–10 |

## Build notes
**Data (`owner.json`)** — new blocks; existing blocks keep their meaning:
- `areas`: ids, base weights (Winning above the rest combined), personality shifts, per-area target formulas'
  coefficients.
- `grace`: missed-goal share by year and patience (§2), expectation margin; `startTenure` applies to AI teams only.
  `minSeasons` goes.
- `goalSteps`: amount a step by goal tier, the taper above the target, playoff-win steps (§3).
- `expectation`: blend weights, market and owner terms, clamp, rank → share map, headline ladder with default
  goal templates (replaces `contendWinShare` / `rebuildWinShare`).
- `cultureGoals`: list (id, label, kind, target, area, stakes, `when` filters as visions use), count by
  involvement.
- `swap`: how replacement goals are built (one for one, one for two), odds terms, refusal cost, reopen triggers.
- `meeting`: conditions by area; the Very-low area trigger.
- `scaleWords`: five words per scale (replaces the two-pole `scaleLabels`).

**Code (`owner.cpp`, `world.h`)**:
- `OwnerState`: `areas` and `areasWeekAgo` (map → 0–100), `expectation` {share, low, high, headline},
  `cultureGoals`, `swapUsed`, `warned`. `standing` becomes derived (kept as a field for saves and approval).
- `owner_week`: move each area and compute overall (weighted mean). An overall meeting picks its condition from the
  worst area; an area meeting fires when an area reaches Very low. Firing needs `warned` (any year).
- `owner_review`: score goals in steps (§3) and route them (culture goals to their own area), add the Money and
  Development review terms, grace on misses, final warning. Set next season's goals here (06 O1) instead of in
  `owner_new_league_year`.
- New `owner_season_start` at the `camp` event (`franchise.cpp`): fix the expectation and win targets, draw culture
  goals, open the swap. New `owner_swap(team, goal, replacement)`.
- `owner_init`: the user's team gets tenure 0. `culture.cpp approval_week` stops writing the owner group.
- `owner_talk`: the condition matches the topic.
- Export (`franchise_export.cpp` franchise-owner.json): areas, expectation, culture goals, swaps, warnings.
  Soak (`franchise_soak.cpp`): the checks above.
- **Save migration:** every area starts at the old standing; the expectation is computed at the next camp.

## Questions for Rob (2026-11-18; replaced by the refreshed list at the top)
1. **"Optional" culture goals:** owner-set (0–2 by personality, small stakes in their own area), or goals you opt
   into? _Recommend owner-set: it gives owners character, and small stakes keep them optional in effect._
2. **Year-2 firing:** keep the built rule (in year 2 only the review can fire you; in-season firing from year 3)?
   _Recommend yes; year 1 is fully protected as you asked._
3. **Worst-area rule:** overall at most one step above the worst area that matters? _Recommend yes; it's the
   simplest way to stop one area hiding another, and it uses labels, not numbers._
4. **Goal timing:** goals set at the review (06 O1, moving the code), win band fixed and pushback at camp opening?
   _Recommend yes; the roster is known by camp._
5. **Pushback on the vision:** only when a new vision is drawn, using that season's pushback? _Recommend yes._
6. **Business layer Off:** Money area greyed and its weight spread over the others? _Recommend yes._
7. **Your tenure at save start:** always 0 (a new hire), with AI GMs staggered 0–6? _Recommend yes; today you can
   start with no protection._
8. **Expectation source:** the public power ranking (media view), not true team strength? _Recommend yes; owners
   read the papers, and it keeps true ratings hidden._
9. **Other teams' owner standing:** hidden, with only "hot seat" news at Low or below? _Recommend yes._
10. **Personality words:** the five-band ladders in §7, final wording under #24? _Recommend yes._
11. **Consistency:** owner review timing: #16 Q4 moves each club's review to the day after its last game (Black
   Monday if it misses the playoffs), which fits 00 §2's order (review, then Black Monday); #15 sets next season's
   goals at the review. _Recommend: yes, one rule in both: goals and the expectation's first read at that review,
   fixed at camp opening (#15 §3)._
12. **Consistency:** warnings: #16 now uses this proposal's rule (a warning in the current spell at Low or Very low)
   and takes a final warning's condition from the §6 worst-area table. _Recommend: yes._
13. **Consistency:** #16's "interest elsewhere" lines now land in **Conduct and culture** (added to the §1 table).
   _Recommend: yes._
14. **Consistency:** fan confidence vs fans approval (#24 Q3 left it to this proposal): _Recommend: one value,
   "Fans", on #24's attitude ladder; the Money area reads it._
15. **Consistency:** personality words: §7's middles (Even-tempered, Balanced, Interested, Pride and profit) differ
   from #24's two-ended ladder. _Recommend: #24's structure with Balanced in the middle; §7's words as scale-end
   data._
16. **Consistency:** area weight words ("Matters most …"): #24 uses ladder D (None · Low · Some · Strong · Very
   strong) for importance. _Recommend: ladder D._
17. **Consistency:** progress words for tracked conditions differ: #7 promises (On track · Behind · Met · Missed …),
   #15 goals (On track · At risk · Off track · Met · Missed), #17 cap floor (On track · Behind · Short), and #15 says
   owner conditions reuse #7's component. _Recommend: one set, **On track · Behind · Met · Missed** (Short = Missed),
   with Kept / Broken / Void kept for promises only._
