# #13 Staff loop — proposal

_Status: **approved by Rob 2026-11-24** (see Rob's answers; written 2026-11-18, refreshed 2026-11-24). The Refresh section below fits it to
what's been approved since (#5, #7, #24, #41, #44, #60, #63, #87, #88, #89, the consistency review) and **overrides
the older sections where they differ**. Group 8, first item. Every number is a placeholder to tune. Body updated to
the answers 2026-12-03 (proposal review)._

## Refresh (2026-11-24)
**S1. Words.** "Staff mood" is **staff morale** (one word for players and staff, 2026-11-22): morale reasons adding up
to a level, Happy · Content · Unsettled · Unhappy · Checked out (consistency review 15). Reputation uses #16's ladder for
every person: Tarnished · Unproven · Respected · Highly rated · Elite (consistency review 16).

**S2. Morale vs his tie with you (#5, #87).** As for players: **morale** is how he feels now (fades in weeks to a
season); **his tie with you** is what he thinks of you (lasts). Section 1's table splits:
| Reason | Becomes |
|---|---|
| Team results, workload, scheme freedom, location, pride | morale only |
| Control (promise kept or broken, play-calling given or taken, overruled), respect (raise given or refused, extension), career (passed over, permission refused, clinic granted) | **both**: a short morale part and a lasting reason on his tie with you, sized together (#87's rule) |
| Colleagues (liked or disliked people on the staff) | **coach-to-coach ties** in #5's store; a Hostile colleague is a morale reason |

**S3. Player ↔ coach ties get their sources now** (overrides old Q13 "later"): #87's buy-in reads every player's tie
with the head coach, so those ties need sources in v1. Sources (placeholders, on #5's scale):
- **Coach fit** (#87, built into #5): his coaching-style preference against the head coach's style.
- **Played for him:** a slow + each season together, more if he started.
- **Developed him:** his position coach's group grew well and he grew with it (+).
- **Scheme fit** (Rob 2026-11-24, from S3b): a coordinator whose scheme uses his strengths (+) or misuses him (−),
  from his role fit in the scheme (#3, #26).
- **Fairness:** benched while playing well, or a favourite kept ahead of him (−), from the depth chart (whoever set it:
  the head coach if delegated, else you, so the reason lands on the right person's tie).
- **A coach he liked is fired:** a reason on **his tie with you** (−), by how close he was to that coach.
- Head coach ties feed buy-in (#87); position coach and coordinator ties feed only that player's morale (a small
  reason) and his re-signing interest.

**S4. Staff approval (#41, approved).** Staff approval reads the **staff's ties with you**, weighted head coach ×3,
coordinators ×2, others ×1, **blended with their morale** (half each, placeholder) now that #13 builds morale. This
replaces old Q8's "influence-weighted mood".

**S5. Coach promises use #7's model** (#7 Q7, approved). Commitments for coaches: play-calling, hiring control, first in
line for the next rung, a budget or facility item. Judged, kept and broken as #7 (R5's costs on his tie, morale and
credibility; R9's tolerance).

**S6. Requests use the shared cards (#6 E4, #88).** A raise request's answers: **Pay · Negotiate · Promise (#7) · Talk
(#88) · Decline**. A release request: **Release · Keep · Talk**. Talk is #88's one-on-one with its approaches and
likelihood word.

**S7. Odds, not caps (Rob's rule).**
- **Raise requests:** no "once a season" limit; after a request his odds of asking again drop sharply and recover over
  about half a season, unless a new trigger appears.
- **Release requests:** a Checked-out coach's odds of asking at each window (Black Monday, after the draft) instead of
  "once a year"; a cool-off after each request.
- **Clinics:** no "one per person per year"; the budget limits them, and a second clinic for the same person in a year
  grows him half as much (dilution, as #8 M3).

**S8. Contact with other clubs' staff (#60 dropped tampering).** No contact at all during the regular season and no
back-channel feelers (section 6's tampering line goes). What survives from #60: a pre-window interest word for your
team and permission to interview after the regular season (as section 6).

**S9. Rumours about other clubs' staff (#63, #55).** "Their OC is unhappy" reaches you through #63's sources (your ties
with that GM, his agent) and public headlines from #55's reporters, not "your GM's relationship rating".

**S10. AI scales (#44, #80).** The "AI teams" section reads the GM's **philosophy dimensions** (#44, eight on the
person) in place of the old `fa_spender`, `ruthless` and `loyal` scales, and **team direction** (#80) for clinics (a
rebuilding team sends young coaches).

**S11. What staff morale touches (one chain, consistency review 24).** The effective-rating chain is **group slider →
workload stretch → morale → scheme (play-calling and game plan, per coach) → average across sharers**; evaluation
readers (#28) skip the slider and scheme steps. Because **Influence** is in the chain, an unhappy head coach loses a
little grip on everything Influence drives: P41's coaching pull, how fast buy-in moves (#87), and the room absorbing
bad news. No separate rule.

**S12. Personality.** Events change staff morale and ties, never personality (#8 M11's drift limits by age leave
coaches, all 30+, almost fixed).

**S13. Unchanged:** clinics' kinds and growth (section 3), salaries and the coach market (section 4), promotion
readiness (section 5), the contact calendar and permissions (section 6, less tampering), long-save inflow (section 7),
what you see, soak checks and build notes, read through S1–S12.

### Questions (refreshed; these replace the old list at the end)
1. **Staff morale as a step in the effective-rating chain** (×0.88 Checked out → ×1.03 Happy), shown in Why?
2. **Player ↔ coach ties get their sources now** (S3: coach fit, played for him, developed him, fairness, a liked coach
   fired), because buy-in needs them?
3. **Staff approval = staff ties with you (3/2/1) blended with staff morale** (S4)?
4. **Coach promises use #7**, and raise and release requests use the shared cards with Talk (S5, S6)?
5. **Odds instead of limits** for raise requests, release requests and clinics (S7)?
6. **Contact:** closed through the regular season with no back channels; permission to interview after it; coach trades
   only when both clubs' seasons are over (S8, section 6)?
7. **The rest as first recommended:** offsets on (a fired coach's new salary reduces what you owe him), "developed by
   you" = 2 of his last 3 seasons, staff pay off the cap from the Football staff budget, promotion requests as an FYI
   with Extend or Promise?

### Suggested backlog items (added by Rob 2026-11-24 as #95 and #96)
- **#95 Coaching style slider:** the 1–20 Taskmaster ↔ Player's coach style that #87 left to #35, read by coach fit.
- **#96 Assistant coaches' own ambitions:** coordinators angling for head jobs (interviewing publicly, leaking), with #16.

### Rob's answers (2026-11-24)
1. **Yes:** staff morale as a step in the effective-rating chain.
2. **Yes,** plus **scheme fit** from S3b (Rob 2026-11-24); S3b's other suggestions are not taken.
3. **Yes:** staff approval = staff ties with you (3/2/1) blended with staff morale.
4. **Yes:** coach promises use #7; requests use the shared cards with Talk.
5. **Yes:** odds instead of limits.
6. **Contact once the regular season is over, as in the pros:** any club's coach under contract can be contacted (with
   permission) as soon as the regular season ends, including a coach whose team is still in the playoffs; **he can't
   join until his own team's season is done**. No contact before that. (As section 6, confirmed.)
7. Offsets on: **yes**. Staff pay off the cap: **yes**. Promotion requests as an FYI with Extend or Promise: **yes**.
   **Staff-hire picks, edited by Rob:** a person who has been on your staff for **3 continuous seasons** and then
   leaves to become a **head coach or GM** elsewhere earns you **two 3rd-round picks**. Any role on your staff counts
   (in practice coordinators, directors of player personnel and assistant GMs). Replaces "2 of his last 3 seasons"
   (section 5, old Q4) and 03 B7's definition. No diversity condition (our fictional league's rule). **#13 approved.**

**S3b. More player ↔ coach tie sources (proposed 2026-11-24; Rob took scheme fit only):**
- **Coached him before** (college or another club, from career histories, #68): starts the tie from that history.
- **Scheme fit:** a coordinator whose scheme uses his strengths (+) or misuses him (−), from his role fit in the
  scheme (#3, #26).
- **Public words:** what the head coach says about him at a post-game press conference he's delegated (#55, #88 C).
- **Playing hurt:** made to play hurt when he'd rather sit, or sat when he wanted to play (#33 7c, built), on the tie
  with whoever made the call.
- **Practice intensity:** a hard-driving camp wears on low work-ethic players (−) and earns respect from high ones (+)
  (#22).
- **A title together:** #5's lasting reason, for coaches too.

## What exists today

**Designed (docs):**
- **Ratings and roles:** 33 ratings 1–20 (24 shared + 9 group sliders; every person carries them, players included, #163), personality, preferences, potential and
  ages, 1–2 traits, hidden learning (00 §7; 02 P9, P9b, 2c; 04 T1).
- **Growth and career:** sliders grow by coaching a group and drift up toward the head coach and coordinators until
  about 35. Career curve: growth into the 30s, peak about 40–60, slow decline from about 60. Play-calling and game
  preparation fall behind unless learning keeps him current. He retires from age, burnout, health or success
  (00 §7; 02 #21, P9). The career ladder is QC coach → position coach → coordinator → head coach (02 2c, #21).
- **Workload and burnout:** above about 150 % load he gets worse mood, more game-management mistakes, and becomes
  more likely to retire and more open to interviews (04 A4; 00 §7).
- **Market:** a living carousel (Black Monday, two-phase interviews, an interview panel, AI teams competing day by
  day). Contracts are fully guaranteed, and firing pays out the rest. Promises (play-calling, hiring control…) are
  tracked like player promises. Head coach and coordinators are required; position coaches are optional (09 5h).
  Promotions can't be blocked (02 E2; 09 5h). Developing a coach or exec who becomes a head coach or GM elsewhere
  earns two 3rd-round picks (03 B7).
- **The poaching rule (Rob 2026-11-18; 00 §7; 02 E2):** other teams' coaches under contract can't be approached
  until the regular season ends, and then only with permission. Trades for coaches happen only outside the season.
  Out-of-contract coaches can be approached any time. Your own staff can be promoted any time into an open role, or
  into one whose holder you fire.
- **Relationships:** each coach has people he likes and people he won't work with. Hiring liked people helps
  harmony; hiring disliked ones causes friction (09 5h; 00 §7).
- **Coach preferences:** winning, money, job security, control, scheme freedom, market, climate, hometown (00 §6;
  05 L1).
- **Approval:** a 5-step "staff" approval group (05 #12, S7).
- **Coach page:** header flags include burnout risk, expiring, hot candidate and open to interviews elsewhere. The
  Staff to-do has one-click Extend at his current ask, and Rumours offer Extend or Promise (09 6b).

**Built (code, E:\football\mgmt):**
- `staff.cpp` / `staff.json`: **24 ratings, not 33.** The loader rejects any count other than 24, so the group
  sliders aren't built. It holds the role map (P9b), a generator (ratings, age, a career peak about 50 and end about
  62, personality, preferences, potential, scout expertise and biases), and 17 staff per team (including only 2
  position coaches).
- **Not built:** salary, contract, mood, growth, aging (staff ages never change), retirement, a free-agent staff
  pool, the carousel, permission requests and coach trades.
- `owner.cpp fire_gm` clears the fired GM's (and sometimes the head coach's) team and generates a fresh one. The
  fired person stays in `st.staff` but is never hired again.
- `draft.cpp award_staff_hire_picks` exists, but nothing calls it.
- `culture.cpp approval_week`: the staff approval target is a formula (25 + 0.5 × buy-in + 30 × (win share − 0.5)).
  It doesn't read any staff member.
- Budget: the "Football staff" area has min $35M and max $80M (`business.json`, 06 O4). No salaries draw on it yet.

**Missing:**
- Staff mood with effects you can see, apart from burnout.
- Any active way to develop a coach (growth is only passive).
- Raise requests.
- How salaries are priced.
- Where new coaches come from in a long save.
- A spelled-out timeline for the poaching rule.

## Principles
1. **Staff are people like players.** They use the same mood machinery: dated + / − reasons that fade, shaped by
   preferences and personality. **Events change mood, never personality.**
2. **Mood has visible, modest effects.** It shows on the duty's effective rating (with a Why?), in contract talks,
   and in who listens to other clubs. It is never a hidden swing large enough to dominate the 33 ratings.
3. **The staff talk to you only when something changed** (09 6g): a raise request, a permission request, a release
   request. There are no weekly staff meetings.
4. **No XP, nothing to spend.** A clinic is a choice that costs money and absence. It buys a chance to grow, scaled
   by his learning and age, and the outcome is never shown as points.
5. **Prices come from the market.** That means reputation and perceived quality, never true ratings. Undervalued
   young coaches are bargains for whoever spots them first.
6. **The pool never runs dry or fills with filler.** Every new coach arrives with a real-looking career: retired
   players, college coaches and young entrants, each with a history.
7. **AI teams follow the same rules** for mood, raises, clinics, permissions, trades and pricing.

## The design

### 1. Staff mood
**Levels:** the player words (05 L2), so one ladder serves both: **Happy · Content · Unsettled · Unhappy · Checked
out**. Shown as a word plus a trend arrow, never a number (09 6g, words for states).

**Reasons:** dated, fading, + / ++ or − / −− only (as 05 #2–3; #30). Each reason is weighted by the matching coach preference
(00 §6) and his personality.

| Reason | Driven by | Preference / trait that scales it | Fades over |
|---|---|---|---|
| Team results | win share vs expectation, playoffs | winning; competitiveness | ~6 weeks |
| Pay vs market | salary ÷ his market value (§4) | money; financial ambition | while it lasts |
| Security | contract years left; head coach on the hot seat (owner standing Low) | job security | while it lasts |
| Control | promises kept / broken (09 5h); play-calling given or taken; overruled on the interview panel (09 5h) | control; ego | a season (broken promise), ~8 weeks (others) |
| Scheme freedom | his preferred scheme run or not (only the play-callers' schemes run, 04 A2) | scheme freedom | while it lasts |
| Location | market, climate, hometown, taxes | those preferences | static |
| Workload | Overloaded / burnout (04 A4); **Light load for an ambitious coach** ("not given enough") | — ; ego, competitiveness | while it lasts |
| Colleagues | liked / disliked people on the staff (09 5h) | — | while it lasts |
| Career | passed over (an outside hire into a role he was ready for, §5); permission refused (§6); clinic granted (§3) | ego, competitiveness; age | a season |
| Pride | his group grew well; a player he coached made the Pro Bowl | — | a season |
| Respect | raise refused / given (§2); extension given | financial ambition, loyalty | a season |

**Effects** (all placeholders):

| Level | Duty effectiveness | Contract and market | Other |
|---|---|---|---|
| Happy | ×1.03 | asks −5 %; listens less to rival interest | small + to his group's morale (as 04 A4's "good coach" effect) |
| Content | ×1.00 | — | — |
| Unsettled | ×0.98 | — | — |
| Unhappy | ×0.94 | asks +10 %; flag **Open to interviews elsewhere** (09 6b) | small − to his group's morale; may leak to the media (media trait) |
| Checked out | ×0.88 | asks +15 %; **asks to be released** at the next window (§2) | head coach: more game-management mistakes (as burnout) |

- **Where it applies:** a new step in the effective-rating chain (approved, refreshed Q1). The order is **group
  slider → workload stretch → morale → scheme (play-calling and game plan, per coach) → average across sharers**;
  evaluation readers (#28) skip the slider and scheme steps (S11). The Why? shows it as, e.g., "calling plays like a
  13.8 (stretched, unhappy)".
- **Professionalism limits it** (as 05 L2). At professionalism 16+, the distance from ×1.00 is halved.
- **Staff approval** (05 #12, #41) reads the **staff's ties with you**, weighted head coach ×3, coordinators ×2,
  everyone else ×1, **blended with their morale** (half each, placeholder; S4, refreshed Q3). This replaces the
  code's buy-in formula. The same 5-step label and arrow are shown.
- **Burnout** (04 A4) stays as specified. It is a strong − reason plus its own risks to retirement and leaving.
- **Other clubs' staff:** their morale is fogged. It reaches you only as Rumours ("their OC is unhappy") through
  #63's sources (your ties with that GM, his agent) and public headlines from #55's reporters (S9).

### 2. Raises, extensions and release requests ("raise or resign")
**A coach asks only when something changed.** No once-a-season limit: after a request his odds of asking again drop
sharply and recover over about half a season, unless a new trigger appears (S7).

| Trigger | Check |
|---|---|
| He has outgrown his pay | market value ≥ 125 % of his salary (checked at Black Monday and on each new trigger) |
| More responsibility | he took on play-calling, a coordinator's game plan, or a second big duty (04 A4 "duties move, jobs stay") |
| Rival interest | a permission request for him arrived (§6) |
| A breakout | his group ranks in the league's top 5 for growth, or he won an honour |

- **The request:** a to-do **Decision** with a deadline (14 days in the offseason, 7 in season). Options:
  - **Pay**: one confirm line with the figures, as in 09 6b.
  - **Negotiate**: lightweight talks with an agent, as in 5a.
  - **Promise** something instead, using #7's model (S5): play-calling, hiring control, first in line for the next
    rung, a budget or facility item.
  - **Talk**: #88's one-on-one (S6).
  - **Decline**.
- **Declined:** the mood reason "− raise refused" lasts a season. He becomes more open to interviews. If he is
  Unhappy or worse when his contract ends, he leaves at expiry.
- **Release request (the "resign" pressure):** a **Checked-out** coach has odds of asking to be let go at each
  window (Black Monday, after the draft), with a cool-off after each request (S7).
  - **Release:** he leaves, no payout, and the job is open.
  - **Keep:** the "Checked out" effects stay, a − reason "kept against his will" is added, and his odds of asking
    again at a later window stay.
  - **Talk:** #88's one-on-one (S6).
  - No once-a-year limit (S7). Retirement (02 #21) is separate.
- **Delegation:** staff contracts default to the **GM** (front office) and the **head coach** (assistants), as in
  08 I2. Policies cover "raises up to X % within the staff budget" and "never let a coordinator walk over less than
  $Y". Delegation never does anything stupid: ratings decide how well (the price paid), never whether he lets a key
  coach walk over a small sum the budget can cover.

### 3. Coaching clinics (staff development)
A clinic sends one staff member away for a short course. It is offseason only, **from the day after the draft until
camp opens** (the OTAs and minicamp weeks, 00 §2). He is away 1–2 weeks. While he's away, his offseason-programme
duties run without him: shared coaches cover them, or they run uncovered (04 A4).

| Clinic | Grows (target ratings) | Who it suits |
|---|---|---|
| Position clinic (choose a group) | that group's slider, plus that teaching rating (Technical / Mental / Physical) | position coaches, QC coaches |
| Scheme study (choose a scheme; a visit to a college or pro staff that runs it) | proficiency in that scheme (related schemes a little, 04 A2) | coordinators, anyone moving systems |
| Game clinic | play-calling, game preparation, game management ("keeping current", 02 #21) | coordinators, head coaches 50+ |
| Leadership course | influence | head coaches, coordinators |
| Medical / performance conference | diagnosis, treatment, prevention, conditioning | medical staff, S&C |
| Scouting seminar | the 5 scouting ratings (the chosen one most) | scouts, director of player personnel, analysts |

- **How much it grows:** a clinic adds **about +0.6 to each target rating, spread over the next 12 months**. It is
  scaled by **learning** (×0.8–1.2, the same multiplier as progression.md §5e), by **age** (full to 35, half at 50,
  little after 60, the same taper as the slider drift in 02 P9) and by **room to his potential**. A coach can't pass
  his side knowledge (04 A2) or potential.
- **Limits:** no per-person limit and no team cap (S7). The football staff budget limits it: a clinic costs
  **$25k–$100k** (by type and length, data). A second clinic for the same person in a year grows him half as much
  (dilution, as #8 M3).
- **Mood:** an ambitious young coach sent to a clinic gets a + reason. A veteran who doesn't want to go (low work
  ethic, age 55+) gets a small −.
- **What you see:** the coach's Development tab shows "Edge +0.5: Edge clinic, 2028" in its sources list, worded like
  the other growth sources (09 6b). No points, no bar.
- **Suggestions:** the head coach (or that side's coordinator) suggests clinics in the Staff context column after the
  draft ("send Ruiz to the pass-rush clinic: he's coaching Edge at 9"), with **Accept** (09 6g). Clinics are not
  to-do items unless the window is about to close with an Accepted suggestion still unbooked.

### 4. Salaries and the coach market
**Staff pay is off the salary cap** and comes from the **Football staff** budget area (06 O4). That area also covers
support staff the game doesn't model, which is why its minimum ($35M) sits above a typical modelled staff (about
$25–35M with the table below).

**Market value = role curve(market rating) × adjustments.**

**Market rating (1–20)** = 0.5 × **perceived fit** + 0.5 × **reputation**.
- **Perceived fit** is the league's view of his role fit: the middle of his letter band for that role, not his true
  number (other clubs see letters, #24 Q1, #36).
- **Reputation (1–20, stored, shown as words)** (one ladder for every person, #16's: Tarnished · Unproven · Respected
  · Highly rated · Elite; consistency review) is a lagging score from his record:
  - head coaches: win share against the roster's expected share, playoff results;
  - coordinators: their unit's league rank;
  - position coaches: their group's growth;
  - scouts: hindsight hit rate;
  - everyone: honours and tree (people he developed who rose).
  It moves about a third of the way toward his recent record each season, so a rising young coach is underpriced
  for a year or two and a fading name is overpriced.

**Role curve** (2027 dollars, $M a year): value = floor + (top − floor) × ((M − 1) ÷ 19)^2.2. The 2.2 makes the curve
convex, so stars cost far more (genre review 7.3).

| Role | Floor | Typical (M ≈ 12) | Top |
|---|---|---|---|
| Head coach | 3.0 | 8 | 20 |
| General manager | 1.5 | 4 | 10 |
| Offensive / defensive coordinator | 0.8 | 2.3 | 6 |
| Special teams coordinator | 0.6 | 1.2 | 2.5 |
| Assistant GM | 0.5 | 1.0 | 2.0 |
| Director of player personnel | 0.4 | 0.8 | 1.5 |
| Position coach (QB coach × 1.3) | 0.25 | 0.6 | 1.6 |
| Strength and conditioning coach | 0.3 | 0.6 | 1.2 |
| Team doctor / head athletic trainer | 0.2 | 0.45 | 1.0 |
| Director of team operations | 0.2 | 0.35 | 0.6 |
| Director of analytics (#14) | 0.25 | 0.5 | 1.2 |
| Quality control coach, scout, physio, analyst | 0.06 | 0.12 | 0.3 |

**Adjustments** (multiply, placeholders):
- **Demand:** the carousel's openings for his role against available candidates, ×0.85–1.2. This is set at Black
  Monday and moves daily during the carousel (09 5h).
- **His money preference and financial ambition:** ±10 %.
- **Interest in you** (None → Very strong, #24 ladder D): ×1.10 → ×0.92.
- **Taxes and market** (06 O9): high-tax city +5 %.
- **Age:** 62+ ×0.9. A coach first entering a role (first-time head coach) is priced at his reputation, not a
  premium.

**Contracts:**
- **Fully guaranteed** (09 5h).
- **Lengths:** head coach 4–5 years, GM 4–5, coordinators 2–3, position coaches and others 1–3 (data).
- **Interim** head coach: his salary is raised to the head coach floor for the interim period.
- **Offset (recommended, a rules setting):** a fired coach's new salary reduces what his old club still owes him (Q2).

**What you see:** the hiring screen's salary-range column (09 5h) shows the ask as a value with the confidence meter.
Its Why? explains it with up to 5 contribution lines (role, reputation, demand, interest in you, money preference),
+ / ++ / − / −− only, never dollars per line (#30).
For your own staff, Staff → People has a "Contracts" view with each person's salary, years left and current ask.

### 5. Promotion readiness and the career ladder
- **Ready for the next rung:** his role fit for the next role is at least the threshold, he has served the minimum
  years, and he is under the age cap.

  | Next role | Fit | Years in the current rung | Age cap |
  |---|---|---|---|
  | Position coach | 9 | 2 as QC | 45 |
  | Coordinator | 12 | 3 as position coach | 62 |
  | Head coach | 13 | 2 as coordinator | 65 |
  | Director of player personnel | 12 | 4 as scout | 62 |
  | GM | 13 | 2 as AGM or director of player personnel | 65 |

  Thresholds are data. The Development tab's "career path" (09 6b) shows **Ready / Nearly ready / Not yet** as words.
- **Ambition:** a ready coach with high ego or competitiveness wants the next job. If he's stuck (no opening, or an
  outsider is hired over him) he gets "− passed over". Others don't mind.
- **Promoting your own staff:** any time into an open role, or into one whose holder you fire (00 §7). The promoted
  coach's mood takes + "promoted". The colleague passed over takes −, if he was also ready.
- **Staff-hire picks (03 B7; Rob 2026-11-24, refreshed Q7):** a person who has been on your staff for **3 continuous
  seasons** and then leaves to become a **head coach or GM** elsewhere earns you **two 3rd-round picks**. Any role on
  your staff counts (in practice coordinators, directors of player personnel and assistant GMs). Only head-coach and
  GM hires count. No diversity condition. Replaces "2 of his last 3 seasons" and 03 B7's definition.

### 6. Approaching other clubs' staff (the new rule, Rob 2026-11-18)
**"The season"** for a club runs from its first regular-season game to its last game (its playoff exit, or the
championship).

| Who | When | How |
|---|---|---|
| **Your own staff** | Any time | Promote into any open role, or into one whose holder you fire |
| **Out-of-contract staff** (the free-agent pool) | Any time | Interview and hire (09 5h) |
| **Other clubs' staff under contract**: during the regular season | First regular-season game → last regular-season game | **No contact at all**, no back-channel feelers (S8; #60 dropped tampering). Requests are refused automatically. A pre-window interest word for your team survives from #60 |
| **Other clubs' staff under contract**: after the regular season | The day after the last regular-season game → the day before the next one | **Talks with permission.** For a coach whose team is still in the playoffs: first (virtual) interviews only; the second interview and the hire wait until his team is out (09 5h) |
| **Trades for staff under contract** | Only when **both clubs' seasons are over**, and before the next regular season | Picks (and / or a coach coming back) for the coach (02 2c) |

**Permission:**
- **Promotions can't be refused** (02 E2; 09 5h). A promotion is a move to a higher rung: QC → position coach →
  coordinator → head coach; scout → director of player personnel → AGM → GM. The request still reaches you as an
  FYI with **Extend** or **Promise**, so you can try to keep him. He decides, by his mood, ambition and what you
  offer.
- **Lateral or lower moves:** the employer may **Allow**, **Refuse** or **Ask for compensation**. Asking for
  compensation turns the move into a coach trade.
  - Refusing gives the coach "− blocked a move". It is mild if he's Content, strong if he's Unhappy.
  - The AI allows when the coach is Unhappy or not key to it. It refuses when he is key and Content. Its GM's
    aggression scale (03 B9) sets how often it asks for compensation.
- **Trade value** (placeholders, AI side): head coach of fit 15+ about a 1st-round pick; a top coordinator a
  3rd–5th; others rarely traded. A coach's years left and salary count. The AI prices coaches with its own fogged
  view (backlog #9's rule).
- _Tampering: superseded by #60 (S8, 2026-11-24): #60 dropped tampering and there is no contact in the regular
  season, so this section's tampering line goes._

### 7. Where new staff come from (long-save inflow)
League staff is about 32 teams × ~30 football staff ≈ 950 people, plus a free-agent pool. Exits (retirements plus
coaches who drop out of the pool) are roughly 7–9 % a year (placeholder), so **about 70–90 people enter each year**
from four streams:

_Since #163 (Rob 2026-12-03) a retired player already carries every job rating, scale and job trait from generation:
the retired-player values below are where his playing career has moved them by retirement (#166), and the switch
starts using them rather than creating them. Until #166 is designed, the ranges are the targets that drift should reach._

| Stream | About a year | Enters as | Seeded how |
|---|---|---|---|
| **Retired players** (02 #23; 00 §5) | 10–20 | QC coach (most), assistant / position coach (rare: veterans with high leadership), scout | Chance at retirement: base 4 %, ×2 leadership 75+, ×1.5 mental ratings 75+, ×1.5 eight or more seasons, ×1.3 competitiveness 15+, ×0.5 professionalism ≤ 8. Keeps his name, career and **personality and learning unchanged** (02 N6; same 9 traits, 02 2b). **His group slider 14–18** for every group he played (#95 T8, 2026-11-26: where in 14–18 set by seasons played), nearby groups 8–12. Side knowledge 7–11. Teaching 5–10. Influence + for career success. **Scheme proficiency carried over from his playing proficiencies** (capped by side knowledge, 04 A2). Age 30–40 |
| **College coaches** (fictional colleges, 02 N4) | 25–35 | QC, position coach, coordinator; a few college head coaches as head coach candidates | Staff generator with a college career history ("DC at a mid-level school, 4 seasons"); wide quality spread; age 30–60; they arrive in the free-agent pool on Black Monday |
| **Young entrants** ("graduate assistants", "scouting assistants") | 25–35 | QC coach, scout, analyst | Age 24–29; ratings 4–9; potential spread wide; high variance in learning |
| **Other staff** | 5–10 | medical, S&C, team operations | Generated with a history |

- **Growth up the ladder** does the rest. QC coaches grow by coaching a group and by drift (02 P9) and are promoted
  (§5). Over a long save most coordinators and head coaches should be people the league developed, not people the
  generator made.
- **Exits:**
  - retirement, a yearly chance by age from about 58, raised by burnout, health and success (02 #21);
  - **dropping out of the pool** after 2 seasons unhired (more likely with age);
  - a few leave for "college jobs" (flavour exits from the pool).
- **Pool floor:** at Black Monday each role's free-agent pool is topped up to **at least 2 candidates per opening**
  (head coach: 3) with generated people who have full career histories. The soak watches how often the top-up fires;
  it should be rare.
- **Quality stability:** stream sizes and seed quality are tuned so the league's mean role fit per role stays flat
  over 20 seasons (§ Soak checks).

## What you see
- **Coach page (09 6b):**
  - The header adds **mood** (word plus arrow). Clicking it opens Why? with + / − reasons only, as for players.
  - Flags are unchanged: burnout risk, expiring, hot candidate, open to interviews elsewhere. "Open to interviews"
    now comes from mood.
  - The **Development** tab adds clinic history and "career path: Ready for coordinator" as a word, plus a **Send to
    clinic** action in the offseason window.
  - The **Career and relationships** tab adds reputation (word) and salary history.
- **Staff chart, By coach view:** a mood column beside the load bar.
- **Staff → People:** pills **Mood** (mood, reasons summary, flags) and **Contracts** (salary, years left, current ask
  with meter). Both use the shared table (6d).
- **Staff to-do** (context column, 09 Layout), all with their action in place:
  - **raise request** (Pay · Negotiate · Promise · Talk · Decline);
  - **permission request**: for a promotion, an FYI with Extend · Promise; for a lateral move, Allow · Refuse · Ask
    for compensation;
  - **release request** (Release · Keep · Talk);
  - existing items: expiring contracts, uncovered duties, overloaded coaches (09 6b).
  Same-kind items roll up (09 6g).
- **Suggestions:** clinic suggestions after the draft; the head coach's or GM's view on a raise ("pay him: our DL
  development falls apart without him").
- **Hiring (09 5h):** salary range with its Why?; availability column adds "trade only" and "promotion: can't be
  refused".
- **Black Monday firings list:** unchanged, plus a role toggle for front office (so GM changes show; #16).
- **Front Office Handbook (6f):** Systems entries for staff mood, clinics and the coach market (factors and direction,
  not formulas).

## AI teams
- **Same mood rules.** AI staff can be unhappy, ask for raises, ask to be released and be poached.
- **Raises:**
  - Read the GM's philosophy scales (#44, S10): Thrifty GMs (Spends in FA ↔ Thrifty) and Ruthless ones (Ruthless ↔
    Loyal) refuse more often.
  - Loyal ones pay their own (the same spirit as `negotiation.cpp`'s ruthless and loyal re-sign rules for players).
  - Win-now GMs pay coordinators to keep a contender together.
- **Clinics:** booked by the owner's spending scale and **team direction** (#80, S10): a rebuilding team sends young
  coaches; a thrifty GM rarely sends anyone.
- **Hiring:** the AI ranks candidates by its fogged view (letters) and relationships (09 5h), within its staff budget.
  The AI head coach hires his assistants (08 I2) and prefers his tree.
- **Permission and trades:** the rules in §6, by the GM's scales.

## Interactions
- **#14 Analytics:** analytics staff use this loop (mood, pricing, clinics: scouting seminar or game clinic).
  _The "forced to follow the analytics chart" control reason is removed: #14 dropped the analytics policy (#16 R14)._
- **#16 Your career:** the same reputation and résumé machinery covers GMs, and so you. The front-office market (AGM,
  director of player personnel, GM) follows §6's permission rule.
- **#15 Owner model:** the owner's reaction to firing a coach (09 5h); the hot-seat reason reads owner standing.
- **#8 Mentoring:** player mentoring only. Staff "mentoring" stays as the drift in 02 P9.
- **#5 Relationships:** coach ties (09 5h; the Colleagues reason above) live in #5's one relationship store.
- **#10 League moves and news:** the carousel's firings, hires, trades and release requests become news with a real
  "why".
- **#18 Changes between seasons:** carousel trends (e.g. a run on young offensive coordinators) can come from the
  market's demand factor.
- **#20 Enhanced soak:** coach pool size and quality is already listed there. The checks below feed it.
- **#24 Wording / #30 Why?:** mood and reputation are words. Market value is a number with a meter.
- **#27 Traits:** learning stays hidden. Clinics read it.
- **03 B7 staff-hire picks:** wired up via §5's definition.
- **Progression (progression.md §5e staff stability):** staff turnover now has a real cost, since "years with his
  position coach" resets.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Head coach changes a year | 4–8 |
| Coordinator changes a year | 15–30 |
| Mean head coach age; first-time head coach median age | 50–56; 42–48 |
| Head coaches who were pro players | 20–40 % |
| Mean role fit per role, drift a season | within ±0.05 |
| Free-agent pool per opening at Black Monday (head coach / coordinator / position coach) | ≥ 3 / ≥ 2.5 / ≥ 2 |
| Pool top-ups (generated fill) a year | ≤ 10 people |
| Inflow by stream (retired players / college / young entrants) | 10–20 / 25–35 / 25–35 |
| Raise requests per team a year | 1–4 |
| Release requests per team a year | ≤ 0.5 |
| Staff leaving through mood (released or walked at expiry) a year, league | 10–30 |
| Clinics per team a year (AI) | 1–5 |
| Mean salary per role vs the table's typical | within ±20 % |
| Teams over the football staff budget | 0 |
| Required roles unfilled at camp | 0 |
| Staff-hire picks awarded a year | 2–8 |

## Build notes
- **Data:**
  - `staff.json`: 33 ratings (add the 9 group sliders; the 24-count check goes); learning hidden; role list per
    00 §7 (8 position coaches, QC coaches, AGM, director of analytics and analysts from #14).
  - New `staff/market.json`: role curve, adjustments, contract lengths, offset rule.
  - New `staff/mood.json`: reasons, weights, fades, level effects.
  - New `staff/clinics.json`: types, targets, cost, weeks, growth.
  - New `staff/inflow.json`: streams, chances, seeds, pool floor, exits.
  - Readiness thresholds.
- **Staff struct:** decimal ratings (growth needs them, as players); salary, contract years and end date,
  reputation, career history (club, role, years, results), mood reasons, clinic history, `developedBy` seasons.
- **Weekly staff step** (with progression's weekly step): growth (02 P9, #21, clinics), mood, burnout. Yearly: age,
  retirement, pool exits, inflow.
- **Carousel as a live event** (09 6g step = 1 day): firings at Black Monday, permission requests, interviews, offers,
  coach trades. AI teams act on the same calendar.
- **Fired staff stay as people** in the pool. `fire_gm` stops generating a fresh person and hires from the pool
  (see #16).
- **Wiring:** `award_staff_hire_picks` called on head coach and GM hires per §5 (3 continuous seasons). The staff
  approval group reads the staff's ties with you blended with morale (`culture.cpp`, S4).
- **The sim:** the effective rating handed over in `CoachingContext` (sim-integration-notes §3.7) includes the mood
  step. Nothing else crosses the boundary.

## Questions for Rob (2026-11-18; replaced by the refreshed list at the top)
1. **Add mood as a step in the effective-rating chain** (slider → stretch → mood → share), at ×0.88–1.03?
   _Recommend: yes. It's small, shows in Why?, and makes mood visible without dominating ratings._
2. **Offsets:** does a fired coach's new salary reduce what you still owe him? _Recommend: yes, as a rules setting,
   default on (the pro norm)._
3. **The contact window:** closed only during the regular season (the literal rule), so open with permission through
   the playoffs, offseason, camp and preseason? _Recommend: yes, literal. Coach trades also open from the moment both
   clubs' seasons end until the next regular season._
4. **"Developed by you" for staff-hire picks (03 B7):** at least 2 of his last 3 seasons on your staff? _Recommend:
   yes._
5. **Clinics:** offseason only (draft → camp), one per person per year, limited by budget rather than a team cap?
   _Recommend: yes._
6. **Release requests:** a Checked-out coach asks to be released once a year at Black Monday? _Recommend: yes. It's
   the "resign" half of the loop, rare by design (≤ 0.5 per team a year)._
7. **Staff pay off the cap,** from the Football staff budget? _Recommend: yes (real-world practice, and 06 O4 already
   has the area)._
8. **Staff approval = influence-weighted staff mood** (head coach ×3, coordinators ×2), replacing the current
   formula? _Recommend: yes._
9. **Promotion requests:** shown to you as an FYI with Extend / Promise even though you can't refuse? _Recommend: yes.
   You get one chance to keep him, and he decides._
10. **Reuse the player mood words** (Happy → Checked out) for staff? _Recommend: yes, one ladder (backlog #24)._
11. **Consistency:** reputation words: #16 defines **Tarnished · Unproven · Respected · Highly rated · Elite** for
   you; #13 gives coaches a reputation "shown as words" with no ladder. _Recommend: one ladder for every person (you,
   GMs, coaches), #16's; added to #13's text and #24's state table._
12. **Consistency:** one effective-rating chain for staff duties: **group slider → workload stretch → mood (#13) →
   scheme factor (#3; play-calling and game plan only, per coach) → average across sharers**; evaluation readers
   (#28) skip the slider and scheme steps. _Recommend: yes; #3 and #28 text updated to this order._
13. **Consistency:** player–coach ties: #5 Q3 defers them "with #13", and this proposal doesn't design them.
   _Recommend: later (after v1); coach–coach ties stay in #5's store (Interactions updated)._
14. **Consistency:** Q10 (morale words for staff): #24 put staff mood on its attitude ladder; #24 now uses the morale
   words. _Recommend: morale words._
