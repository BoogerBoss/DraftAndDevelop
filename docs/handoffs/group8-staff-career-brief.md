# Group 8 build brief: staff, your career, the person page, coach tendencies

_Design session, 2026-11-26. For the Management build session (Part M), the 3d session (Part S) and later the UI
session (Part U). Rob starts each part himself in that session. Commit only on Rob's word._

**Sources (approved; read these, this brief only orders and bounds them):**
- #13 staff loop: `docs/design/proposals/13-staff-loop.md` (Refresh S1–S12, Rob's answers 2026-11-24, Build notes)
- #16 your career: `docs/design/proposals/16-your-career.md` (Refresh R1–R14, Rob's answers 2026-11-25, Build notes)
- #71 one person page: `docs/design/proposals/71-one-person-page.md`
- #95 coach tendencies: `docs/design/proposals/95-coaching-style.md` (T1–T8, Rob's answers 2026-11-26)
- #14 analytics: its own brief, `docs/handoffs/analytics-hub-brief.md` (B1 done: the bridge is on main, 5d5497e)
- The source of truth for anything that disagrees: `docs/design/00-systems.md`.

**Also settled 2026-11-26 (don't re-ask):**
- **#66 dropped:** you have the final say on everything for your own team unless you delegate. **The depth chart
  starts with you**, not the head coach (08 I2 and #12 updated). No power coaches, no "final say" contract term.
- **#68 closed:** a background is the person's career history on the person layer. People who exist at league start
  get a short written history (1–3 past jobs) **matching their rolled numbers**; #44's GM stand-in background becomes
  his real past jobs, with the same effect.
- **Tie words** everywhere are #5's: Hostile · Wary · Neutral · Good · Close.

## Where things are today (code, main)
- `Staff` (mgmt/include/footballmgmt/staff.h) is a separate struct from `Player`: ratings, personality, mind,
  preferences, schemes, potential, ages, scout expertise and biases, **coach traits** (`traits`, data/staff/traits.json).
  No salary, contract, reputation, career history, morale or group sliders yet.
- Readers of the four traits that #95 replaces: `room.cpp` (coach fit), `talks.cpp` (Taskmaster demands), practice
  fatigue (#32), and the sim's `HeadCoach::aggression` (game.h, 0–100, which today also shifts the **pass rate**).
- GM philosophy (`gm_philosophy.cpp`) has an `aggressive` scale read by trades, the draft and contract bets.
- `owner.cpp` has `fire_gm` (generates a fresh GM) and `owner_review` at `season_end`.

## Part M: Management build

### M0. Plan first: one person, one record (before any code)
The one person model (#27) says a retired player **is the same person** as the coach he becomes: same id, personality,
mind traits, history, relationships, tendencies. Today players and staff are two structs. **Write a short plan** for the
smallest change that makes this true (e.g. a shared person id and person-layer fields carried across, or a common
`Person` both point to), with its cost and what it touches. **Rob decides before you build it.** Don't start a
large refactor without his yes.

### M1. #95 coach tendencies (first: #13 and #16 read them)
1. **Six coach tendencies, 1–20** on every coach: Aggression, Patience (the players' own tendencies), Run ↔ pass,
   Tempo, Trick plays, Coaching style. Seeded from personality and scheme as odds; drift ±1 a season at most (T2, T3).
2. **Remove the traits** Taskmaster, Player's coach, Aggressive, Conservative from traits.json; migrate saves
   (Taskmaster → style 15–18, Player's coach → 3–6, Aggressive → aggression 15–18, Conservative → 3–6; neither → rolled).
3. **Readers, now on a sliding scale** (T5): coach fit (`room.cpp`), team talks (`talks.cpp`), practice fatigue
   (×0.92 at style 1 to ×1.12 at 20), growth and morale leans, delegated depth chart (patience: benching and rookies),
   delegated game-plan dials (each coordinator's aggression sets his unit's default).
4. **GMs:** the `aggressive` philosophy scale **is** the person's Aggression tendency (same value, same name and words).
   Nothing it does changes.
5. **Players carry the coach-only four asleep** (T7), seeded at creation, drifting toward their coaches each season
   (Run ↔ pass and Tempo: his side's coordinator; Trick plays: play-caller and head coach; Coaching style: head coach
   and position coach), scaled by coachability. Hidden while he plays.
6. **Players drift toward their coach's own value** of a shared tendency (T4; defines #74 A4's coaching source).
7. **Hand the sim** the head coach's and coordinators' tendencies through `CoachingContext` / `HeadCoach` (Part S).

### M2. #13 staff loop
Build per #13's Build notes, read through the Refresh and Rob's answers:
- Staff data: group sliders (9), decimal ratings, salary and contract, reputation (#16's ladder), career history,
  morale reasons, clinic history.
- **Staff morale** as a step in the effective-rating chain (S11), shown in Why?.
- **Player ↔ coach tie sources** (S3 + scheme fit from S3b only).
- **Staff approval** = staff ties with you (3/2/1) blended with morale (S4).
- **Coach promises** through #7; raise and release requests through the shared cards with Talk (S5, S6).
- **Odds, not limits** (S7). **Contact** only after the regular season ends; joins after his team's season (answer 6).
- **The market:** salaries, offsets on, staff pay off the cap from the football staff budget, the carousel as a live
  event, fired staff stay as people in the pool.
- **Staff-hire picks:** 3 continuous seasons on your staff, any role, leaving to be a head coach or GM: two 3rd-rounders.
- **Inflow** (section 7) including **retired players** with #95 T8: every group he played counts as his own (14–18,
  placed by seasons played), and his sleeping coach tendencies wake up.
- **League-start histories** (#68): short written past jobs matching each person's rolled numbers.

### M3. #16 your career
Build per #16's Build notes, read through the Refresh R1–R14 and Rob's answers:
- **The seat** separate from the GM role; warnings first (the last 12 months), the final warning; the owner review the
  day after each club's last game; no mid-season hires for the head-of-football seat (coaches can be replaced any time).
- **Your salary** from the club budget (front-office line), asking price from reputation and the market, at most 10 %
  under it in an offer; AI GMs paid the same way. Career earnings on your page.
- **Unemployed phase and the job market** with the guarantee (an interview every cycle, an offer after two).
- **Résumé** (Deals, decision review, Awards lines), reputation, owners remember, Executive of the Year.
- **Front-office trees** (a mentor needs 3 seasons), **assistants' ambitions** with the keep-him counter.
- **Inherited promises** stand; breaking one in your first season costs half.
- **Interest in other jobs** moves the owner's **Culture** area (#15's rename of "Conduct and culture"; #15 itself is
  group 9: use the existing owner area until then and name it Culture).

### M4. #71 the person page's data
A **page model** the UI can draw for any person: the shared header (name, age, team or status, job, personality word,
**your tie** in #5's words, grade line by job, contract line by job, flags, actions by context), the four shared tabs
(Profile · Personality and relationships · Career and history · Reports), and **job tabs from his current roles**;
past jobs fold into Career and history with their numbers; two jobs show both; retired people keep the shared tabs.
The quick card's data for everyone. Your own staff show numbers; everyone else words (09 6b).

### M5. #14 Part B
Per the analytics brief, now unblocked (the bridge and A1 are on main). Can interleave with M2–M4; Rob sets the order.

### Each step
Tests, a soak with 0 FAIL (the proposals' soak checks plus #95's: league 4th-down go rate within 5 % of today,
average practice fatigue within 1 %, about 1 in 6 coaches at each end of each tendency, players' average aggression
not drifting to an end over 10 seasons), the review and inferences files, and a plain summary for Rob.

## Part S: the 3d session (sim)
Small, read-only for the sim's rules; update `docs/rulebook.md` with each change.
1. **HeadCoach aggression** comes from the tendency (1–20 → the sim's 0–100). **Move the pass-rate shift** off
   aggression onto a new **run ↔ pass** value (neutral situations, up to about ±8 % run share around the scheme).
2. **Tempo:** the play-caller's neutral pace share (huddle ↔ hurry-up, about 0–40 % hurry-up) using the existing paces.
   Two-minute and protect-a-lead logic still override it.
3. **Defensive run ↔ pass:** the DC's lean moves box count (more in the box ↔ more in coverage), small.
4. **Patience in games** and **Trick plays** wait: patience's in-game plan changes come with #97, trick plays with #47.
   Accept the values now; read nothing yet.
5. Soak: 4th-down go rate, run share and hurry-up share per team spread sensibly; league averages unchanged.

## Part U: the UI session (after M4)
The one person page and quick card on proto/ui from M4's page model; the coach Tendencies block in Profile (name and
word, the ends by job in More info); hiring shows "Fits X players, clashes with Y". **Results-only UI: no 3D.**

## Not in scope (rules)
- **No new ratings, scales or preferences** beyond the six coach tendencies.
- **No power coaches or "final say" terms** (#66 dropped). The depth chart starts with you.
- **No situational play-calling** (#97) and **no trick plays in the sim** (#47).
- **No owner-model rebuild** (#15 is group 9) and **no money limits** (#49).
- **No 3D work** in Management or UI. **No large person refactor without Rob's yes** (M0).
- **Don't touch other sessions' files**; the untracked `unreal/Football 5.8*` folders and r*.png stay as they are.

## Order
1. **M0 plan** → Rob decides.
2. **M1** (#95) with **Part S** in parallel (the sim only accepts values).
3. **M2** (#13) → **M3** (#16) → **M4** (#71 data) → **Part U**.
4. **M5** (#14 Part B) wherever Rob puts it.
