# #24 One wording standard across all rating displays — proposal

_Status: **approved by Rob 2026-11-20** with the answers under Questions (letters replace the quality words; None added; one Fans value; Atmosphere and Home-field advantage; owner goals in words; own staff exact with banded potential; media approval only; likelihood words; consistency fixes). Q7 waits on backlog #40. Folded into 00. Cut points are placeholders to tune. Body updated to the answers 2026-12-03 (proposal review)._

## What exists today

**The rule is settled; the ladders are not.**
- **Numbers vs words (09 6g; 00 §15):** numbers (with the 4-block confidence meter) for skill and quality scales;
  words for states, personality and categories, where a number would add false precision. 6g's list of things that
  stay words: scheme proficiency, negotiation preferences, personality traits, morale, injury status, prospect
  verdict, archetype and best role, locker-room role, agent style, owner personality, team identity,
  relationships, interest in you, visit results, fan mood and media pressure.
- **Own staff numbers, others words (09 6b "Showing staff ratings"; 00 §4, §15; Rob 2026-11-18):** your own staff
  show 1–20 and effective numbers ("OL coaching 14.1"); other clubs' staff, free-agent coaches and hiring
  candidates show words; scouting sharpens the words, never into numbers. Hiring shows key ratings as words (09 5h).
- **Confidence (09 6g):** one 4-block meter (? then 1–4) beside every fogged value, one accent colour; the range
  lives in the Why? drawer. Plain facts (height, contract figures, stats) carry no meter.

**What the docs and data already use** (every word ladder found in 00–09, progression.md and E:\football\data):

| Scale | Words today | Steps | Where |
|---|---|---|---|
| Scheme proficiency (1–20) | Unfamiliar 1–4 · Learning 5–8 · Competent 9–12 · Proficient 13–16 · Expert 17–20 | 5 | 04 A2; 00 §4; 09 6g |
| Scout overall grade | Poor · Average · Good · Great · Elite | 5 | 02 2a "Scouts' own ratings"; 03 #9 ("good, average, poor…"); data staff.json `scoutGrades` (cuts 8 / 11 / 13.5 / 16) |
| Game grade colour band (0–100) | elite · good · average · poor · bad | 5 | 07 V3 |
| Staff chart coverage | a number plus a word, e.g. "Edge development 8.2: weak" | none defined | 09 6b |
| Other clubs' staff ratings | "words" | **none defined** | 09 6b, 5h |
| Owner standing | very low → very high, "low" named | 5 (only 3 named) | 06 U4; 00 §14. Code: Very low · Low · Neutral · High · Very high (owner.json, cuts 20 / 40 / 60 / 80) |
| Approval (owner, staff, players, fans, media) | very low → very high + arrow, never a number | 5 | 05 S7; 00 §12. Code: same five as standing (culture.json) |
| Fan confidence | a "meter" beside owner standing | — | 06 O7. 09 6g calls it "fan mood" (words). Code: a 0–100 number |
| Interest in you | Low · Some · Strong · Very strong | 4 | 09 6g |
| Their GM's interest (trades) | "interest meter" | none defined | 09 5b |
| Morale | Happy · Content · Unsettled · Unhappy · Checked out | 5 | 05 L2; 00 §12; mood.json |
| Locker-room atmosphere | "a team-level summary label" | none in docs | 05 F3. Code: Electric · Positive · Calm · Tense · Toxic (room.json) |
| Home atmosphere (crowd) | none | — | 06 O7. Code: a 0–100 number |
| Team identity strength | emerging · established · defining | 3 | 05 S8; culture.json |
| Class strength per group | weak · deep · elite · barren (+ normal) | 5 | 02 2b "Class-strength swings"; draft.json `levels`: barren · weak · normal · deep · elite. Whole-class roll strong / normal / weak (3) |
| Coach load | Light · Full · Stretched · Overloaded | 4 | 04 A4; 09 6b (thresholds not defined) |
| Development label | Room to grow · Nearing his ceiling · In his prime · Starting to decline · Declining · Recovering from injury | 6 | progression.md §10 (replaces 02 D1's trend words) |
| Old trend words | Rising fast · Rising · Steady · Stalled · Declining (+ Falling fast) | 5–6 | 02 D1 (superseded); still in fog.json `trend` |
| Prospect verdict | Day 1 / Day 2 / Day 3 / Priority FA → rounds → "Late 4th" | — | 02 F1; fog.json |
| Pro verdict | Backup / Starter / Pro Bowl… | open-ended | 02 F1. Code: Camp body · Backup · Starter · Pro Bowl · All-Pro (fog.json) |
| Letter grades | per rating F → A+; area grades F → A | 13 / 12 | 02 F1. Code: one F → A+ scale for both (fog.json) |
| Owner personality (1–20) | "shown as words" | **none defined** | 06 U3. Code: end words only (Impatient / Patient…) |
| Preference importance (1–20) | "shown as words" | **none defined** | 05 L1; 09 5a. Code: end words per preference (preferences.json) |
| Risk of leaving; chance of reaching the market; will he declare | "estimate behind the fog" | **none defined** | 03 #28; 09 5g |
| Injury game status | Out · Doubtful · Questionable | 3 | 04 #17a, P3 |
| Practice participation | did not practise · limited · full | 3 | 04 #17a |
| Practice intensity | Light · Normal · High | 3 | 04 P1b |
| Hierarchy tier | Team leaders · Highly influential · Influential · Others | 4 | 05 S4 |
| Prospect visible profile | Traits-based · Production-based · Polished · Project | category | 02 F9; progression §3 |

**Inconsistencies found**
1. **The backlog's own example is stale.** 00 backlog #24 says 09 uses "Novice → Expert"; 09 6g now says
   "Unfamiliar → Expert, as Topic 4 A2". No "Novice" remains in 00–09. The 00 wording needs tidying.
2. **04 A2 still says "the number stays hidden like other staff ratings"**, with the later own-staff rule patched
   in beside it. Needs tidying to one sentence.
3. **02 F1 still shows confidence by colour (red → green)**; 09 6g replaced it with the one-colour meter. 00's
   "stale text" list names 08 X5 but not 02 F1.
4. **Two quality ladders for one idea:** scouts are Poor · Average · Good · Great · Elite (02); game grades are
   bad · poor · average · good · elite (07 V3); the staff chart uses "weak" (09 6b).
5. **Other clubs' staff, owner personality and preference importance must be words, but no words exist.**
6. **Interest has 4 steps**, every comparable ladder has 5, and there is no word for "won't consider you".
7. **Approval and owner standing never name their middle steps** in the docs; the code uses Neutral and High.
8. **Approval shown as numbers in the owner's goals.** owner.json goal texts read "player approval {target}+",
   "media approval {target}+", "fan confidence {target}+", "atmosphere {target}+", against 05 S7 "never a number".
   One goal already uses words ("fan approval Neutral or better").
9. **Fan confidence vs fans approval vs fan mood:** 06 O7 has a fan-confidence meter, 05 #12 has a fans approval
   group, 09 6g says "fan mood", and the code stores fan confidence and fans approval separately.
10. **Two different things called "atmosphere"**: the locker room's (05 F3) and the home crowd's (06 O7).
11. **"Media pressure"** (09 6g) has no system behind it anywhere else.
12. **Pro verdicts** are open-ended in 02 F1; the code has five.
13. **Letter scales differ** (F → A+ vs F → A) between 02 F1's two uses.
14. **"Cutthroat" is both a team identity** (05 S8) **and an AI GM label** (data ai/philosophies.json), which
    would read as the same thing in the UI.
15. **Old trend words** (02 D1) are superseded by the development label (progression §10) but remain in fog.json.
16. **Coach load words have no thresholds**, although 04 A4 defines capacity and the 150 % burnout line.

## Principles
1. **Numbers where the number is a skill or quality you compare** (09 6g). Words where a number is false
   precision: states, personality, attitudes, likelihoods, categories.
2. **Your own staff show numbers; other clubs' staff, free-agent coaches and candidates show letters** (Rob
   2026-11-18; letters from Q1 and #36). Scouting narrows the letter range (the meter fills); it never turns into a
   number.
3. **One ladder per kind of scale, used everywhere that kind appears.** Five steps where possible. A ladder may
   have fewer steps only when each step is a real mechanical threshold (load, identity strength).
4. **The meter is the only confidence mark.** Words and numbers both carry it when fogged; facts never do.
5. **Words are a display layer only.** The management code stores numbers; the sim never sees words (00 header).
6. **A word or letter means the same everywhere.** "A+" is the top quality step on every quality scale; "Very high"
   is the top attitude step on every attitude scale.

## The design

### 1. What shows as what
| Kind | Shown as | Examples |
|---|---|---|
| **Skill and quality, your players** | Number (+ meter if fogged) | Ratings 0–99, overall and role overall, position proficiency 1–100, potential band, unit grades |
| **Skill and quality, everyone else's players** | Letter + meter (#36) | Ratings and overall as letters F → A+; potential as a letter range ("B to A−") |
| **Performance** | Number | Game and season grades 0–100, practice grade 0–100 (own players only) |
| **Skill and quality, your staff** | Number, exact, no meter; potential banded (Q6) | 33 ratings 1–20, effective ratings ("OL coaching 14.1"), scheme proficiency 1–20, group grid, load (12 / 10) |
| **Skill and quality, everyone else's staff** | Letter + meter (Q1, #36) | Same ratings as letters; potential as a letter range; scheme proficiency as its knowledge word |
| **Facts** | Number, no meter | Measurables, stats, money, cap, ages, % scouted, facility level 1–5 |
| **Attitudes** (how someone regards you) | Attitude word + arrow | Owner standing, approval groups (Fans is one value, Q3), agent relationship |
| **Amounts** (how much of something) | Amount word | Interest in you, their GM's interest, preference importance, chemistry |
| **Likelihoods** (will it happen) | Likelihood word + meter | Risk of leaving, chance of reaching the market, will he declare, rumour reliability |
| **Two-ended styles** | Bipolar word | Owner personality, AI GM philosophy scales, tendencies, directional preferences |
| **States** | Their own fixed words | Morale, injury status, participation, development label, load |
| **Categories** | Names | Archetype, role, personality archetype, identity, tags, hierarchy tier, profile group |
| **Hidden ratings and traits** | Scout notes only | "Slow learner", "injury prone" (02 F6); never a number, never a ladder word |

### 2. The canonical ladders
All cut points are **placeholders to tune**; they live in one data file (Build notes).

**A. Quality — the letter scale F → A+** (13; Rob 2026-11-20, Q1)
- Letters, not quality words: ladder A **is** the letter scale (I), used everywhere a quality word was: scout
  grades, other clubs' staff, free-agent coaches and candidates (#36), the summary beside your own staff's numbers,
  and game-grade bands. Replaces the scout words Poor · Average · Good · Great · Elite (02; staff.json) and 07 V3's
  bad · poor · average · good · elite.
- **1–20 scales** (any staff rating, effective rating or scout overall; Rob 2026-12-03, placeholders): F under 4 ·
  D− 4 · D 5 · D+ 6 · C− 7 · C 8–10 · C+ 11 · B− 12 · B 13 · B+ 14 · A− 15 · A 16–17 · A+ 18+ (keeps today's elite
  line at 16 and the 8–11 average band).
- **0–100 grade bands** (game, season and practice grades; 60 is average, progression §5f; Rob 2026-12-03,
  placeholders): F under 35 · D− 35–39 · D 40–44 · D+ 45–49 · C− 50–54 · C 55–64 · C+ 65–69 · B− 70–74 · B 75–79 ·
  B+ 80–84 · A− 85–89 · A 90–94 · A+ 95+ (a wider C, where most grades fall).
- **Summary letter beside a number is allowed** (staff chart coverage: "Edge development 8.2" with its letter;
  replaces "weak").

**B. Knowledge — Unfamiliar · Learning · Competent · Proficient · Expert** (5)
- Scheme proficiency only, cuts as 04 A2 (1–4 · 5–8 · 9–12 · 13–16 · 17–20). Unchanged. Own staff: the
  number; players (yours and others') and other clubs' staff and free-agent coaches: the word (00 §4; Rob
  2026-11-18; #3 Q4).
- _Consistency review: this proposal first gave players the number; changed to the word to match 00 §4 (only your
  own staff show the number) and #3 Q4. #3 (Group 3) fixes how it behaves; this proposal fixes the words._

**C. Attitude — Very low · Low · Neutral · High · Very high** (5), always with a trend arrow
- Owner standing (06 U4), the five approval groups (05 S7; players = buy-in, 05 F1), agent relationship (09 5a).
  Fan confidence and fans approval are **one "Fans" value** (Q3; #15 settles it). Adopts the code's words; the docs gain the two missing names.
- Never a number anywhere a player can see it, including **owner goal texts** ("player approval High or better",
  not "58+").

**D. Amount — None · Low · Some · Strong · Very strong** (5)
- Interest in you (09 6g), their GM's interest (09 5b), visit results (09 5f: the new interest word with ▲ / ▼),
  preference importance ("what matters to him": Money — Very strong), chemistry (05 S4b), rivalry intensity.
- Adds **None** below 09 6g's four steps: a free agent who won't consider you, a GM who won't deal. ("None" reads
  as "Not interested" where the column is interest.)

**E. Likelihood — Very unlikely · Unlikely · Possible · Likely · Very likely** (5)
- Risk of leaving (03 #28), chance of reaching the market (09 5g Pro), will he declare (09 5g College), a verbal
  agreement holding (09 5f), rumour reliability (09 5b). Fogged, so they carry the meter.
- Words, not percentages: a "37 %" from a fogged estimate is the false precision 6g warns about.
- **Not for game situations** (consistency review, with #14): win probability, expected points and the analytics
  department's estimated chance of a game-day option working stay numbers with the meter, because they come from the
  league's public models (#14 §2–3). Ladder E is for people's choices and fogged events (leaving, declaring, signing,
  a condition being met).

**F. Bipolar (two styles) — Very A · A · Balanced · B · Very B** (5)
- Owner personality (06 U3: "Very impatient · Impatient · Balanced · Patient · Very patient"), AI GM philosophy
  scales (03 B9), tendencies when revealed (02 tendencies; behaviour scales read **Strongly A · Leans A · Balanced · Leans B ·
  Strongly B**, #4: same five positions, same middle word), preferences with a direction (climate: Warm, importance
  Strong). Each scale names its two ends in data (today's owner.json `scaleLabels` and preferences.json already do).
- Scout notes keep their free wording ("leans gunslinger", 02 F6); the ladder is for tables and pages.

**G. Risk — Very low · Low · Moderate · High · Very high** (5)
- The attitude words with **Moderate** in the middle, because "Neutral" means nothing for a risk. Injury risk and
  re-injury risk (04 #17), burnout risk (04 A4), decline risk (#11). Fatigue, wear and rust are states with
  #32's own words (H), not risks (consistency review). Flags show from High.

**H. States with their own words (unchanged, each tied to a mechanic)**
| State | Words | Steps | Thresholds |
|---|---|---|---|
| Morale (players and staff) | Happy · Content · Unsettled · Unhappy · Checked out | 5 | 05 L2 (mood.json); staff mood uses the same words (#13 Q10) |
| Atmosphere (locker room) | Electric · Positive · Calm · Tense · Toxic | 5 | room.json; keeps the name "Atmosphere" (Q4) |
| Home-field advantage (stadium) | uses ladder C (Very low → Very high) | 5 | renamed from "home atmosphere" (Q4) |
| Coach load | Light · Full · Stretched · Overloaded | 4 | Light < 80 % of capacity · Full 80–100 % · Stretched 100–150 % · Overloaded > 150 % (the burnout line, 04 A4) |
| Fatigue (#32) | Rested · Fine · Tired · Exhausted | 4 | #32 §2 (added by the consistency review) |
| Season wear (#32) | Fresh · Some wear · Worn · Heavily worn · Beaten up | 5 | #32 §3 (added by the consistency review) |
| Rust (#32) | Sharp · A little rusty · Rusty · Very rusty | 4 | #32 §4 (added by the consistency review) |
| Reputation (people: you, GMs, coaches) | Tarnished · Unproven · Respected · Highly rated · Elite | 5 | #16 §5, shared with #13 (added by the consistency review; Q) |
| Development label | progression §10's six labels | 6 | progression.md (approved) |
| Team identity strength | Emerging · Established · Defining | 3 | 05 S8 (culture.json) |
| Class strength (per group) | Barren · Weak · Normal · Deep · Elite | 5 | draft.json; whole-class roll Weak · Normal · Strong (3) |
| Injury game status | Out · Doubtful · Questionable | 3 | pro report terms (04 P3) |
| Practice participation | Did not practise · Limited · Full | 3 | pro report terms (04 #17a) |
| Hierarchy tier | Team leaders · Highly influential · Influential · Others | 4 | 05 S4 |

**I. Verdicts and letters**
- **Prospect verdict:** Day 1 · Day 2 · Day 3 · Priority FA, honing to rounds and then "Late 4th" (02 F1). Unchanged.
- **Pro verdict:** **Camp body · Backup · Starter · Pro Bowl · All-Pro** (5; today's fog.json). Replaces 02 F1's
  open-ended list.
- **Letters:** one scale **F · D− · D · D+ · C− · C · C+ · B− · B · B+ · A− · A · A+** for every letter (per-rating
  scout grades, the four profile grades in 09 6a, team unit grades in 09 6c) and, as ladder A, every quality scale
  (Q1). For your own players letters are a fogged stage of a number; for everyone not on your team they are the
  display (#36).

**Dropped:** 02 D1's trend words (superseded by progression §10), and "media pressure" as a separate display
(09 6g): media approval (ladder C) is the one media reading (Q8).

### 3. Own staff vs everyone else's staff
| | Your staff | Other clubs' staff, free-agent coaches, candidates |
|---|---|---|
| 33 ratings | Number 1–20, exact | Letter (ladder A) + meter; "?" until scouted (#36) |
| Effective ratings, group grid | Numbers ("OL coaching 14.1", "TE 12.5") | Letters, shaded; no effective numbers (you don't know his duties there) |
| Potential | Banded, the only fogged part of your own staff (Q6). _Open: band width and how it narrows._ | Letter range ("B to A−", #36) |
| Scheme proficiency | Number 1–20 | Knowledge word (ladder B) + meter |
| Preferred schemes | Shown | Hidden until scouted (04 A2), then shown |
| Load | Number and state word | Not shown |
| Personality, coach traits | Archetype, traits, notes (fogged as players, 02 F8) | Same |
| Hidden learning | Scout note only (02 #21) | Scout note only |

- **What sharpens a letter:** interviews (first and second, 09 5h), the interview panel's reads, reports from staff
  who worked with him (relationships, 09 5h), and seasons watching him work against you. Each fills the meter; the
  Why? shows the letter range ("B to A−") and what would narrow it.
- **The switch:** on the day he joins you, his ratings show as exact numbers. When he leaves, they return to letters
  with a full meter, then fade as he grows and drifts elsewhere.
- **Your own staff are exact** (no meter), except potential, which is banded (Q6): you work with them every day.
  Players' ratings stay fogged even on your roster (seasonal bands, 04 #11); staff ratings are not part of that band
  system.
- **Same letters everywhere:** a letter shown for another club's coach uses the same cut points as the summary
  letter beside your own coach's number, so you learn what "B+" means from your own staff. The letters are coarse on
  purpose; the cut points are not secret.

### 4. Rules every screen follows
1. A value is a number **or** a word or letter in a given context, never both forms of the same value (a summary
   letter beside a number is fine: "8.2" with its letter).
2. Sorting a word column sorts by the hidden step, then by the meter.
3. A ladder word is always the same word: no synonyms in news, reports or dialogue for a ladder step (the news may
   write "the owner is losing patience" in prose, but any label reads "Owner standing: Low").
4. A trend arrow (▲ ▼ –) only on ladder C (attitudes) and on interest after a visit.
5. "?" is the empty state for every fogged value, number or word.

### 5. The reference table (single source)
| Scale | Stored | Your own | Others / free agents / prospects | Ladder | Meter |
|---|---|---|---|---|---|
| Player ratings | 0–99 decimal | Number | Letter (#36) | A / I Letters | Yes |
| Overall, role overall | derived | Number | Letter (#36) | A / I Letters | Yes |
| Potential | per-rating hidden; overall derived | Band | Letter range (#36) | — | Yes |
| Position proficiency | 1–100 | Number | _Open: letter or number (#36 unlocks it but doesn't say)_ | — | Yes |
| Scheme proficiency, players | 1–20 | Word | Word | B Knowledge | Yes |
| Scheme proficiency, staff | 1–20 | Number | Word | B Knowledge | Others |
| Staff ratings (33), effective | 1–20 decimal | Number (+ summary letter) | Letter | A Quality (letters) | Others |
| Staff potential | hidden | Band (Q6) | Letter range (#36) | — | Yes |
| Scout overall grade | derived | Number + letter | Letter | A Quality (letters) | Others |
| Game / season grade | 0–100 | Number (+ band letter) | Number when scouted (07 G2b) | A Quality (letter band) | Others |
| Practice grade | 0–100 | Number (the staff's reading, #28) | Not shown | A Quality (letter band) | Yes (#28) |
| Letter grades | derived | Letter | Letter | I Letters | Yes |
| Prospect verdict | derived | Words | Words | I Verdict | No (vagueness does it, 02 F1) |
| Pro verdict | derived | Words | Words | I Verdict | No |
| Hidden ratings, personality traits | 1–20 hidden | Notes, archetype | Notes, archetype | — | Notes show source |
| Tendencies | slider hidden | Bipolar word once revealed | Notes | F Bipolar | Yes |
| Preferences (importance, direction) | 1–20 | Amount word + direction | Same | D Amount, F | Yes |
| Morale | mood score | Morale word, reasons + / − | Morale word (fogged) | H Morale | Yes |
| Atmosphere (locker room) | derived | Word | Word (fogged) | H | — |
| Chemistry | derived | Word | Word (fogged) | D Amount | Others |
| Owner standing | 0–100 | Word + arrow | — | C Attitude | No |
| Approval (5 groups; Fans is one value, Q3) | 0–100 | Word + arrow | Other teams' words where public | C Attitude | No |
| Home-field advantage | 0–100 | Word | Word | C Attitude | No |
| Owner personality | 1–20 ×5 | Bipolar words | Bipolar words | F Bipolar | Yes (06 U3 "a little fogged") |
| AI GM philosophy | 7 scales | — | Bipolar words + emergent label | F Bipolar | Yes |
| Interest in you, GM interest | derived | Amount word | — | D Amount | Yes |
| Risk of leaving, reach the market, declare | derived | Likelihood word | Likelihood word | E Likelihood | Yes |
| Injury / burnout / decline risk | derived | Risk word | Risk word (fogged) | G Risk | Others |
| Fatigue, wear, rust | state | State words (#32) | State words (fogged) | H | Others |
| Injury status, participation | state | Words | Words (reports can be bent, 04 P3) | H | No |
| Coach load | load ÷ capacity | Number + state word | — | H Load | No |
| Development label | derived weekly | Word | Word (fogged) | H | Others |
| Team identity | intensity | Label + strength | Label + strength | H | No |
| Class strength | modifier | Word (fogged, pundits) | — | H | Yes |
| Facilities | level 1–5 | Number | Number | — | No |
| Money, cap, stats, measurables, % scouted | facts | Number | Number | — | No |

## What you see
- **Tables (09 6d):** a word column shows the word plus meter, sorts by step; a number column shows number plus
  meter. The hiring market's rating columns are letters; your staff list's are numbers.
- **Coach page (09 6b):** your coach: numbers, the group grid in numbers, scheme proficiency numbers, potential as a
  band. Another club's coach: the same layout with letters, shaded by step; "?" where unscouted.
- **Staff chart:** coverage summary as number plus summary letter ("Edge development 8.2" with its letter); load bar
  with the load state.
- **Owner and approval cards:** word plus arrow; the owner's goals in words.
- **Front Office Handbook (09 6f) → Ratings:** one entry per ladder listing its steps in order and what each
  means in plain terms; for letters, the cut points behind each letter; the Why? definition links here.

## AI teams
- The AI never reads words. Each AI team acts on its own knowledge layer (numbers with its own fog), as today
  (00 header; 02 code notes).
- **Same rules, same fog:** an AI GM's knowledge of another club's coach is as uncertain as a letter range with that meter
  would be (a fogged estimate, sharpened by interviews and time), never the true rating. Its own staff it knows
  exactly, like you.
- News and pundits use the ladder words for anything they label (approval, identity, class strength).

## Interactions
- **#30 Why? scope:** the Why? drawer follows this table: a word's Why? shows a word span, never the number behind
  it; attitude and mood contributions stay + / − (30-why-scope.md).
- **#3 scheme knowledge (Group 3):** fixes how players' scheme proficiency behaves; this proposal fixes its words.
- **#13 staff loop:** staff mood uses the morale words (H); **#15 owner model:** standing by area uses ladder C per area, and
  holds the one "Fans" value (Q3); **sponsors (#49 B7, which replaced #29 on 2026-11-26):** fans' standing uses C.
  _#29's three-word offer label (Fans like it · Mixed · Fans won't like it) went with #29; B7 names each offer's
  upside and downside instead._
- **#32 rust, fatigue and wear:** their states use #32's own words (H); only injury risk uses G.
- **#10 league moves and news:** news text uses ladder words for labels.
- **#25 when a rating becomes exact:** an exact own-player rating keeps its number and shows four full blocks (#25
  §4, its Q9); "no meter" stays for facts and your own staff. _(Consistency review: this line first said exactness
  removes the meter.)_
- **#27 traits alignment:** decides which traits are hidden; hidden ones stay notes here.

## Soak checks
- **Spread of words and letters (league-wide, each season):** share of all coaches per quality letter (_Open: target
  shares per letter; the old five-word target Poor 25 % · Average 35 % · Good 25 % · Great 10 % · Elite 5 % needs
  re-basing on the 13 letters once the cut points are set_); share of players per pro verdict; approval and
  owner-standing steps across 32 teams; morale steps. Catches a ladder where everyone lands on one word (the
  "every prospect is Top 5" bug, genre review 8.2).
- **Owner standing vs firings:** time spent at Very low before a firing, by owner patience.
- **No leaks (a unit test, not a soak):** the player-facing export holds no numeric staff rating for another club's
  staff, no hidden rating, and no approval or standing number.

## Build notes
- **One data file, `data/display/ladders.json`:** every ladder (id, words in order, cut points per source scale,
  middle-word variant for risk). Moves today's scattered labels into it: owner.json `standing.labels`, culture.json
  `approval.labels` and identity cuts, staff.json `scoutGrades` (becomes ladder A's letter cuts), fog.json `roleVerdicts` and `letterScale`,
  room.json `atmosphere`, draft.json `levels`, owner.json `scaleLabels` (as bipolar end words).
- **One lookup:** `label_for(ladderId, value)` in mgmt replaces `standing_label` (owner.cpp) and
  `approval_label` (culture.cpp); the viewer reads the same file.
- **Remove** fog.json `trend` (02 D1 words) when progression's development label lands.
- **Owner goal texts** (owner.json): replace numeric approval, fans and atmosphere targets with ladder
  steps ("High or better"); the check still compares numbers inside.
- **Export:** the player-facing knowledge export carries letters (and the step index for sorting) for other clubs'
  staff, never their numbers. The dev "truth" export (export.cpp staff.json) is unchanged.
- **Rename** the AI GM label "Cutthroat" to **"Ruthless"** in ai/philosophies.json (Q7; decided in #40).
- **Doc tidy after approval:** 00 §4 and backlog #24 text; 02 F1 (meter, verdicts, letters); 04 A2 line on hidden
  numbers; 05 S7 (name the five steps), F3 (atmosphere words); 06 U3 (bipolar words), U4, O7 (one Fans value,
  home-field advantage); 07 V3 (letter bands); 09 6b (coverage letter, others' staff as letters), 6g (interest gets
  None; drop media pressure).

## Questions for Rob
**Answers 2026-11-20 (Rob):**
- Q1: **letters, not quality words.** Everyone not on your team shows letters (#36); the quality ladder A becomes the
  letter scale everywhere it was used (scout grades, the summary beside your own staff's numbers, game-grade bands).
- Q2: **add None.** Q3: **one "Fans" value** (agreed; #15 settles it).
- Q4: **"Atmosphere" stays for the locker room; the stadium becomes "Home-field advantage".**
- Q5: **words** in owner goals. (The + / ++ / − / −− signs are #30's Why? contribution marks, approved 2026-11-19;
  they stay for Why? factors, not for goals.)
- Q6: **yes, your own staff exact; only their potential is banded.**
- Q7: **waits on a full review** of trades, contracts and AI GMs (backlog, see below).
- Q8: **media approval only.** Q9: **words.** Q10: **agreed.**

1. **One quality ladder: Poor · Average · Good · Great · Elite** (today's scout words) for every quality word,
   including other clubs' staff, the staff chart and game-grade bands? _Recommend: yes._ _Answered: letters instead
   (Q1 above)._
2. **Interest gets a fifth step, None** (Not interested), giving None · Low · Some · Strong · Very strong? _Recommend:
   yes._
3. **Fan confidence and fans approval:** one value or two? _Recommend: one, shown as "Fans" on the attitude ladder;
   settle it in #15 (owner model)._
4. **Rename the two atmospheres:** locker room → "Locker-room mood", stadium → "Home crowd"? _Recommend: yes._ _Answered: "Atmosphere" stays;
   stadium → "Home-field advantage" (Q4 above)._
5. **Owner goals in words** ("player approval High or better") instead of numeric thresholds? _Recommend: yes, as
   05 S7 already requires._
6. **Your own staff exact, with no meter?** _Recommend: yes; fog stays on players and on other clubs' people._
7. **Rename the AI GM label "Cutthroat"** (clashes with the team identity) to "Ruthless"? _Recommend: yes._ _Answered by #40: "Ruthless" replaces "Cutthroat"._
8. **Drop "media pressure"** as its own display; media approval is the media reading? _Recommend: yes._
9. **Likelihood words** (Very unlikely → Very likely) for risk of leaving, reaching the market and declaring,
   instead of percentages? _Recommend: yes._
10. **Consistency:** exact ratings: this proposal said exactness removes the meter; #25 keeps four full blocks.
   Changed here to #25's rule. _Recommend: four full blocks (#25 Q9)._
11. **Consistency:** players' scheme proficiency: this proposal showed it as a number; 00 §4 (only own staff show the
   number) and #3 Q4 say words. Changed here to words. _Recommend: words._
12. **Consistency:** practice grade: this proposal had no meter; #28 shows the staff's grade with reading error and a
   meter. Changed here. _Recommend: meter._
13. **Consistency:** staff mood: this proposal put it on ladder C; #13 uses the player morale words (#13 Q10).
   Changed here to the morale words. _Recommend: morale words (a state, not an attitude)._
14. **Consistency:** fatigue, wear and rust: this proposal put them on risk ladder G; #32 defines them as states with
   their own words. Changed here (states in H; G keeps injury, burnout and decline risk). _Recommend: yes._
15. **Consistency:** game-situation probabilities: ladder E's "words, not percentages" would turn #14's win
   probability and conversion odds into words. Added a carve-out: public-model probabilities stay numbers with the
   meter; E is for people's choices and fogged events. _Recommend: yes._
16. **Consistency:** two-ended phrasing: #4's tendencies read "Strongly X · Leans X · Balanced"; added as ladder F's
   behaviour phrasing. _Recommend: yes (same five positions, same middle word)._
17. **Consistency:** owner personality: #15 §7 uses its own five words per scale with different middles
   (Even-tempered, Balanced, Interested, Pride and profit). _Recommend: ladder F's structure with **Balanced** in the
   middle everywhere; #15's words become the scale-end data where they fit._
18. **Consistency:** importance words: #15 shows owner area weights as "Matters most · Matters a lot · Matters ·
   Matters a little"; this proposal puts importance (preferences) on ladder D. _Recommend: ladder D for both ("what
   matters to him")._
19. **Consistency:** reputation words: #16 defines **Tarnished · Unproven · Respected · Highly rated · Elite** for
   you; #13 gives coaches a reputation "shown as words" with no ladder. _Recommend: one ladder for every person (you,
   GMs, coaches), #16's; added to #13's text and #24's state table._
20. **Consistency:** #29's offer label (Fans like it · Mixed · Fans won't like it): this proposal said fan reaction
   uses C. _Recommend: keep #29's three-word label for an offer and C for the fans' standing; changed here._
21. **Consistency:** new word sets in other proposals to add to the §5 reference table: #5 ties, #6 pressure and
   causes, #7 / #15 progress statuses, #13 career readiness, #18 vote leanings, #29 owner stance, #8 mentor fit (see
   00-consistency-review.md). _Recommend: yes, in this proposal's data file._
