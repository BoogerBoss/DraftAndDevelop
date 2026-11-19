# #27 Align personality traits and hidden traits for players and coaches — proposal

_Status: proposal for Rob's review (2026-11-18). Group 3 of the implementation order. Not current until approved._

## What exists today

**Players**
- **Personality (02 2b; 00 §6):** 9 hidden traits, 1–20: work ethic · professionalism (incl. temper) · coachability ·
  ego · loyalty · competitiveness · resilience · financial ambition · media. Shown as a derived **personality
  archetype** plus scout notes (02 P8, F8). Drifts slowly toward the staff's personality within a per-season cap;
  **events never change it** (02 #19, 2b).
- **Hidden ratings (02 2a; 00 §3):** consistency · injury proneness · injury severity · healing · clutch ·
  concentration · learning · adaptability · penalty proneness · dirtiness · potential. Shown only as scout notes
  (02 F6). 02 2a also lists position proficiency here; it is now a fogged rating (00 §4, #26).
- **Potential is now per rating** (progression.md §2): every rating has a hidden potential; overall potential is
  derived. The prospect profile, growth curve and per-column peak, peak-end and cliff ages are also hidden
  (progression §3, §4, §6).
- **Leadership and hustle** are visible mental ratings (02 2a) but sit outside the growth columns, driven by
  personality, age and experience (progression §9).
- **Tendencies** (02 2a, P2) are playstyle sliders, separate from personality (02 #17).
- **Preferences** (05 L1): the full list, importance 1–20, shown as words.

**Staff**
- **33 ratings, 1–20** (02 P9; 00 §7), incl. the 9 group sliders.
- "Plus for everyone: **9 personality traits**, preferences, potential / peak ages, 1–2 special traits" (02 P9). "Coaches
  have the same personality traits as players" (02 2b).
- **Learning is a hidden trait outside the 33** (02 #21; 00 §7, Rob 2026-11-18): raises growth, slows decline,
  speeds slider drift, keeps play-calling and game preparation current.
- **Coach traits** (04 T1): 1–2 each (QB whisperer … Recruiter).
- **Scouts' biases** (02 P6): 1–2 hidden each. **Preferred schemes** (04 A2): hidden until scouted, then shown.
- **AI GMs** have 7 philosophy scales (03 B9); **owners** 5 personality scales (06; 00 §14).

**Scales disagree.** progression.md §5e calls learning a "hidden trait 1–20"; the code stores all 11 player hidden
ratings at **1–99** (`Player::hidden`, generator mean 50, sd 16), and the sim notes say "11 hidden ratings 1–99"
(sim-integration-notes §2). 02 2a gives no scale.

**Code today** (E:\football\mgmt): players have `hidden` (11, incl. one `potential`), `tendencies`, `personality` (9);
management reads only learning, healing, injury proneness and potential. Staff (`staff.h`) have 24 ratings (the 9
sliders aren't built), the 9 personality traits, preferences, **one** potential (1–20, "ceiling of his fit for his
role"), career ages and coach traits; **no learning** and no preferred schemes per coach.

**What's missing:** one list saying which kind each item is, which scale it uses, who has it, how it changes and
how it is shown. The words "hidden rating" and "hidden trait" are both in use for the same kind of thing.

## Principles
1. **Four kinds, one meaning each:**
   - **Ratings** — skills that are trained and grow (0–99 players, 1–20 staff). Visible through fog.
   - **Personality** — who he is as a person. Same 9 traits for everyone; drifts slowly; events never change it.
   - **Hidden traits** — how his body and mind work. Never trained, never shown as numbers.
   - **Labels** — categories shown as words: personality archetype, coach traits, philosophies, preferences.
2. **Same name, same meaning, same scale** for players and staff where both have it.
3. **Every item must be read by the sim or management, or it is cut** (02 2a rule, applied to staff too).
4. Hidden numbers stay hidden; words for personality and categories (09 6g).

## The design

### 1. Names and scales
- Call the hidden items **hidden traits** everywhere (00 §3 "Hidden" and 00 §7 "hidden trait" become one term).
  "Rating" means a trainable skill only.
- **All hidden traits and personality traits use 1–20**, players and staff alike. They are coarse "how much" values;
  1–99 adds false precision, and learning must be one scale on both sides (progression §5e already says 1–20). The
  sim reads them through its adapter, so only the conversion changes (old ÷ 5, rounded, for saves).
- Potential leaves the hidden-trait list: it is a **development profile** (below), not one number.

### 2. The one list

| Item | Kind | Scale | Players | Staff | Changes | Read by |
|---|---|---|---|---|---|---|
| Work ethic | Personality | 1–20 | Yes | Yes | Slow drift (02 #19) | Players: practice grade (progression §5d), offseason adherence (04 P2), extra training, hustle (§9). Staff: slows the fade of teaching with age (02 #21 "80-hour weeks"), burnout tolerance |
| Professionalism | Personality | 1–20 | Yes | Yes | Slow drift | Players: practice grade, morale floor and loafing (05 L2), conduct and temper (05 L8). Staff: conduct, how he handles losing his job or duties |
| Coachability | Personality | 1–20 | Yes | Yes | Slow drift | Players: practice grade, drift toward staff (2b), tendency coaching (#4), scheme learning (#3). Staff: how willing he is to take the head coach's direction; chance his preferred scheme shifts (04 A2) |
| Ego | Personality | 1–20 | Yes | Yes | Slow drift | Players: role acceptance, demands (2b), resisting tendency changes (#4). Staff: wants control (coach preference), friction when duties move (04 A4) |
| Loyalty | Personality | 1–20 | Yes | Yes | Slow drift | Contracts, re-signing, reaction to rumours; staff: openness to interviews elsewhere |
| Competitiveness | Personality | 1–20 | Yes | Yes | Slow drift | Winning preference, hustle (§9); staff: winning preference, walking away on top (02 #21) |
| Resilience | Personality | 1–20 | Yes | Yes | Slow drift | Boiling point (05 L7b), mood recovery; staff: hot seat, losing streaks, burnout |
| Financial ambition | Personality | 1–20 | Yes | Yes | Slow drift | Negotiation, holdouts (03 R13); staff: salary demands |
| Media | Personality | 1–20 | Yes | Yes | Slow drift | Stories, press (05 S6) |
| **Learning** | Hidden trait | 1–20 | Yes | Yes | Fixed | Players: technical and mental growth ×0.8–1.2, scheme and position proficiency speed (progression §5e), rookie readiness, settling after a move. Staff: growth, decline, slider drift, staying current (02 #21), scheme proficiency growth (#3) |
| Adaptability | Hidden trait | 1–20 | Yes | No | Fixed | New city or country, travel fatigue (00 §9) |
| Consistency | Hidden trait | 1–20 | Yes | No | Fixed | Sim: play-to-play variance |
| Clutch (was composure) | Hidden trait | 1–20 | Yes | No | **Grows a little with big-game experience** (Rob 2026-11-19): about +1 per two seasons of real playoff and late-and-close snaps, at most +3 in a career, never past 20 | Sim: **two-sided** in big moments, about −5 to +5 (#31, Rob 2026-11-19); reverting to old habits under pressure (#4) |
| Concentration | Hidden trait | 1–20 | Yes | No | Fixed | Sim: lapses (drops, busts); busts also scale with scheme knowledge (#3) |
| Penalty proneness | Hidden trait | 1–20 | Yes | No | Fixed | Sim: how often flags |
| Dirtiness | Hidden trait | 1–20 | Yes | No | Fixed | Sim: which kind of flag |
| Injury proneness | Hidden trait | 1–20 | Yes | No | Rises with serious injuries and age (#33, #32) | Injury model (00 §9) |
| Injury severity | Hidden trait | 1–20 | Yes | No | Fixed | Injury model |
| Healing | Hidden trait | 1–20 | Yes | No | Slowly falls with age (#33) | Recovery speed, potential loss (progression §7) |
| Development profile | Hidden | — | Rating potentials, prospect profile, growth curve, per-column ages, cliff age (progression §2–6) | Potential and career ages (02 #21) — see question 3 | Rating potentials only through injuries (progression §7) | Growth and decline |
| Scheme proficiency | Rating-like (fogged) | 1–20 per scheme | Yes | Yes | Grows and fades (#3) | Sim, learning period |
| Leadership, hustle | Rating (outside the columns) | 0–99 | Yes | No (Influence is the staff equivalent) | Progression §9 | Sim, hierarchy, mentors |
| Tendencies | Playstyle | 0–99 | Yes | No | Coaching (#4) | Sim AI |
| Coach traits | Label | 1–2 each | No | Coaches | Fixed (a new one is a later idea) | 04 T1 effects |
| Scout biases | Hidden | 1–2 each | No | Scouts, director of player personnel | Fixed | Scouting grades (02 P6) |
| Preferred schemes | Label | 1 offence + 1 defence | No | Every coach | Can shift (04 A2) | Hiring, fit, play-callers' schemes |
| GM philosophy | Label | 7 scales (03 B9) | No | GMs | Slow | AI GM decisions |
| Preferences | Label (importance 1–20, shown as words) | — | Player list | Coach list | Slow with age | Mood, negotiation |

**Notes on the overlaps** (kept apart on purpose, each with its own job):
- **Clutch vs resilience:** clutch is in the moment (hidden); resilience is afterwards (personality), as 2b says.
- **Concentration vs consistency:** concentration = lapses (a dropped ball, a blown assignment); consistency = how
  much his level swings play to play and game to game.
- **Coachability vs learning:** coachability is **willingness** (personality, can drift); learning is **capacity**
  (fixed). Progression already reads them in different places (practice grade §5d vs column multiplier §5e).
- **Professionalism vs penalty proneness:** off-field and temper vs on-field flags.
- **Staff "Influence" vs personality:** Influence is a trained rating (how well he motivates and disciplines);
  personality is who he is and what players drift toward.

### 3. Who has what, in short
- **Both:** the 9 personality traits, learning, preferences (own lists), scheme proficiency, a development profile.
- **Players only:** the 9 other hidden traits (adaptability, consistency, clutch, concentration,
  penalty proneness, dirtiness, injury proneness, injury severity, healing), tendencies, leadership and hustle.
- **Staff only:** the 33 ratings, coach traits, preferred schemes, scout biases, GM philosophy.
- **Coaches don't get the on-field or body traits**: nothing reads them for a coach (game management already covers
  decisions under pressure; health is a retirement reason with no rating, 02 #21).

### 4. How each kind changes
- **Personality:** players as 02 #19 and 2b (drift toward staff, culture, age; per-season cap; events never).
  **Coaches: drift only with age, slower than players**, never toward players; events never change it.
- **Hidden traits:** fixed for life, except injury proneness (up after serious injuries and with age) and healing
  (slowly down with age), both owned by #33 / #32.
- **Labels:** archetypes are recalculated from current traits (02 P8); coach traits fixed; preferred schemes can
  shift (04 A2).

### 5. Coaches' personality label
09 6b shows a "personality label" on the coach header. The player archetypes (Captain, Diva, Coaster,
Locker-room cancer…) read wrong for coaches. Use the same derivation (closest profile of the 9 traits, 02 P8) with a
**coach list**, e.g. Workaholic (work ethic) · Company man (loyalty, professionalism) · Climber (ego, financial
ambition) · Showman (media, ego) · Steady hand (resilience, professionalism) · Firebrand (competitiveness, low
professionalism) · Mercenary (financial ambition, low loyalty). Names must not repeat a coach trait (04 T1, e.g.
"Player's coach"). Placeholder list.

## What you see
- **Personality** (players and staff): the archetype label plus notes, words only, fogged (02 F8; 09 6g).
- **Hidden traits:** scout notes only, never numbers, **for your own people too** (00 §3): "picks things up quickly",
  "plays tight in big games", "has kept up with the game" (a coach's learning). Players: scouts' mental and
  character skills and the medical staff judge them (02 2a scouts section). **Coaches' learning:** shown through
  interview notes and his history (scheme history, how his play-calling has aged).
- **Coach traits and preferred schemes:** labels once scouted (04 A2, T1).
- **Staff ratings:** numbers for your own staff, words for others (00 §7, 09 6b); learning is not one of them.
- **Front Office Handbook** (09 6f): one page listing the four kinds and what each does.

## AI teams
Same lists, same rules. AI GMs and AI hiring read the same fogged notes you do.

## Interactions
- **progression.md:** learning ×0.8–1.2 (§5e) on the 1–20 scale; personality in the practice grade (§5d); per-rating
  potentials (§2) replace the single potential.
- **#3 scheme knowledge:** learning and coachability set learning speed; concentration scales busts.
- **#4 tendencies:** coachability and ego set how far and how fast; clutch sets reverting under pressure.
- **#8 mentoring, #13 staff loop:** personality drift and coach growth read this list.
- **#33 injuries:** owns how injury proneness and healing change.
- **#24 wording:** the word ladders for notes and labels.

## Build notes
- **Data:** `ratings.json` hidden list drops `potential`, rescales to 1–20, gains a short `drives` text per trait
  (as personality has); `staff.json` gains `learning` (hidden) and the coach archetype list; preferred schemes per
  coach (with #3).
- **Code:** `Player::hidden` 1–20 (migration ÷ 5); potential becomes per rating (progression build); `Staff` gains
  learning and preferred schemes; the generator rolls staff learning (mean 10.5, sd ~3.4 like free traits).
- **Sim hand-off:** sim-integration-notes §2 updates the hidden list and scale.
- **Docs to tidy on approval:** 00 §3 (term and scale), 00 §7, 02 2a hidden list (potential, proficiency), 02 P9
  ("special traits" = coach traits).

## Questions for Rob
1. **One scale, 1–20, for every hidden and personality trait (players and staff)?** Recommended: **yes**; matches
   progression §5e and the staff scale.
2. **Coaches get learning only, not the other hidden traits (adaptability, clutch, etc.)?** Recommended: **yes**;
   nothing would read them.
3. **Staff potential per rating like players** (04 A2 already implies a knowledge-rating potential)? Recommended:
   **yes in principle; design it with #13 staff loop**, keeping one potential until then.
4. **Coaches' personality drifts only with age?** Recommended: **yes**.
5. **A separate coach personality-label list (Workaholic, Company man, Climber…)?** Recommended: **yes**, built from
   the same 9 traits.
6. **Hidden traits fixed for life except injury proneness and healing?** Recommended: **yes**.
7. **Consistency:** #19, #31, #32 and #33 were written on today's 1–99 hidden scale; the review converted their
   formulas to 1–20 (÷ 20) to match this proposal and progression §5e. _Recommend: 1–20 (Q1); if Rob keeps 1–99,
   revert those four._
8. **Consistency:** injury proneness and healing changes are "owned by #33 / #32" here, but neither defines them.
   _Recommend: #33 adds them (see its consistency question)._
9. **Clutch** (renamed from composure, two-sided): **grows a little with big-game experience** — answered (Rob
   2026-11-19): about +1 per two seasons of real playoff and late-and-close snaps, at most +3 in a career, never past 20.
