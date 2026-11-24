# #36 What scouting reveals, and how fast — proposal

_Status: **approved by Rob 2026-11-20** (three tracks; Organisation speed, judging accuracy; letters for everyone not
on your team; unlock ladders; the 100 % payoff; scouting jobs, searches and queues; access; coverage targets). Folded
into 00 §8. All numbers are placeholders to tune._

## What exists today

**Docs**
- **00 §8 / 03 #8:** every player has a **% scouted per team**; stars and veterans start ~80–90 %; camp and preseason
  reveal more; snaps and performance earn more; playing a team scouts part of its roster; starters league-wide get
  scouted gradually (TV).
- **02 F1:** a reveal ladder for the football side: 0–25 % a few letters and "?"; 25–50 % a verdict ("Day 3"); 50–75 %
  rounds ("4th–5th"); 75 %+ "Late 4th"; pros get number bands, more ratings appearing as % rises.
- **02 F6:** hidden ratings and tendencies are **scout notes** only, and can be wrong. **F8:** personality is revealed
  by scouting slowly and **by interviews at a much greater rate**. **F10:** injury flags from medicals, character
  flags from interviews and background, legacy flags public.
- **02 scouts:** five judging skills (athleticism, technique, mental, potential, character); **Organisation** sets
  coverage (how fast % rises); position expertise.
- **09 5g:** college scouts on assignments (player, shortlist, group, region, part of the draft, hidden gems); film
  only. Combine: top 300 invited, **45 formal interviews per team**; pro days; **30 visits per team**, each "a lump gain
  in % scouted" (one figure, to tune).
- **#25 (approved 2026-11-20):** the S-curve on the potential band (0–25 % essentials, 25–75 % fundamental
  evaluation, 75–100 % fine tuning), public floors by player type, own players start at your % and reach 100 % after
  a year, others' % falls ~25 at the league year but never below the floor.

**Code** (`fog.json`, `scouting.cpp`)
- Prospects start at combine 10 + director 3 + college prestige. Other teams' veterans: 4 per year pro, max 36.
- A scout on a player adds **4 + 0.35 × Organisation** a week (Organisation 10 → 7.5 %).
- Letters appear for a share of ratings = % × 1.35. Scout lines from 25 %. Personality archetype guess from 50 %.
- Notes: a hidden rating or trait past its threshold is noticed with chance % × (0.5 + skill ÷ 40); 3 % false notes.
- **One %** covers everything: tape, character and medicals.

**Gaps:** one % can't tell "we've watched all his tape" from "we've never spoken to him"; no gain figures for
interviews, visits, pro days, games against him or TV; no medical side; nothing says when traits, hidden ratings,
tendencies and preferences can appear.

## Principles
1. **Different questions, different sources.** Tape shows how a man plays, not who he is or what his knees look
   like. So knowledge splits into **three tracks**, each with its own %.
2. **% is how much you've looked; skill is how well you see.** % (from time and access) decides what *can* be
   revealed; the scout's matching judging skill decides whether he picks it up and how right it is.
3. **One stage shape on every track** (#25): 0–25 % the absolute essentials, 25–75 % the fundamental evaluation,
   75–100 % fine tuning.
4. **Every revealable thing has an unlock %** on one track, in data, so nothing appears by accident.
5. **Public knowledge is free and shared** (the public floors); private work is yours alone.
6. **AI teams follow the same rules.**

## The design

### 1. Three tracks (simplified, Rob 2026-11-20)
| Track | Answers | Speed | Accuracy (how right the read is) |
|---|---|---|---|
| **Football** | How he plays: ratings, potential, archetype, hidden traits that show on tape, tendencies, proficiency, scheme | The scout's **Organisation** | His **Athleticism, Technique and Mental** judging, each for its own ratings; **Projection** for potential and career arc |
| **Character** | Who he is: personality, leadership, coachability, learning, adaptability, what matters to him, red flags, ties | **Organisation** | His **Character** judging |
| **Medical** | His body: history, proneness, severity, healing, wear | **Organisation only**: the scout gathers records, he isn't a doctor | Records are facts; only **your own doctors** (Diagnosis, at a visit or physical) read lingering damage |

**Speed vs accuracy.** % (how much you've looked) sets how wide the band or letter range is and what can unlock.
The judging skill sets how far his read sits from the truth inside that, and whether he notices a note. A weak judge
with 90 % has a narrow range that can sit in the wrong place ("B+" on a true C+), and misses notes a good judge would
catch: confidently wrong (02 F1). Speed never makes a read more right; skill never makes it faster.

**Rename (Rob 2026-11-20):** the scout's "potential" judging rating becomes **Projection**.

**Letters for everyone not on your team (Rob 2026-11-20):** other teams' players, free agents, prospects, and other
clubs' coaches, free-agent coaches and candidates show **letters F → A+** with the meter; overall potential as a
**letter range** ("B to A−", one letter at the floor). Your own players show numbers and bands (#25); your own staff
exact numbers (#24). A player or coach switches the day he joins or leaves you. This replaces #25's "others ±2 number
bands" (now the tightest letter) and #24's quality words for other clubs' staff.

The player page shows the three as facts: **"Scouted: Football 62 % · Character 30 % · Medical 50 %"**. #25's bands
read the football %.

### 2. What each % unlocks
"From" means it **can** appear; whether it does depends on the matching judging skill (chance each week = % × (0.5 +
skill ÷ 40)), and it can be wrong. Strong cases unlock before subtle ones. **75–90 % finds the last kinds of
information; 90 → 100 % adds certainty, not new kinds** (Rob 2026-11-20).

**Football**
| From | Stage | Unlocks |
|---|---|---|
| 0 % | — | Public facts: position, school, background facts, measurables, stats, draft slot. Everything else "?" |
| 10 % | Essentials | Letters on his 2–3 most obvious ratings (best and worst); body notes |
| 25 % | Fundamental | **Verdict**; the three area letters; **potential letter range**; first scout lines; **projection difficulty reason** ("inconsistent tape", #2); letters on about a third of ratings |
| 40 % | Fundamental | **Play-style archetype** and best role; **strong tendencies**; **scheme knowledge** (his college scheme, how well he'd know yours, #3) |
| 50 % | Fundamental | Letters on all **key ratings** (leadership sharpened by character 50); verdict to a round range; **strong hidden notes** (≥ 17 or ≤ 4: clutch, concentration, consistency, penalties, dirtiness); **proficiency at his main position** (#26) |
| 75 % | Fine tuning | Letters on **every** rating; verdict to "Late 4th"; **subtle hidden notes** (15–16 or 5–6); milder tendencies; **proficiency at other positions** |
| 90 % | Fine tuning | Peak and decline hints for pros (Projection); the tightest range his year allows |

**Character**
| From | Stage | Unlocks |
|---|---|---|
| 0 % | — | Public: legacy flag, public incidents |
| 10 % | Essentials | **Red flags** if there are any |
| 25 % | Fundamental | **Strongest personality traits** (≥ 17 or ≤ 4) as words; **current happiness** ("unhappy in his situation") |
| 50 % | Fundamental | **Personality archetype**; leadership and coachability; **top preference**; likelihoods (risk of leaving, will he declare, will he reach the market) |
| 75 % | Fine tuning | Most traits; **learning and adaptability** (Rob 2026-11-20); all preferences with importance; **ties to people** (#5); locker-room fit |
| 90 % | Fine tuning | Subtle traits; preference directions (warm climate, contender) |

**Medical**
| From | Stage | Unlocks |
|---|---|---|
| 0 % | — | Public injury history; public injury report status |
| 25 % | Essentials | Full history with diagnoses; current injuries; **season wear and fatigue** for pros (#32) |
| 50 % | Fundamental | **"Injury prone"**, **"injuries tend to be serious"**, red medical flags |
| 75 % | Fine tuning | Healing speed; recurrence risk |
| 90 % | Fine tuning | Everything in the records |
| — | Your doctors only | Lingering damage (#33 owed losses, lost potential tier): a visit or your physical |

New traits (#35) each get an unlock % here when designed. Other clubs' coaches use the football and character tracks
with their own sources (interviews, staff who worked with him, seasons facing him; #13).

**The 100 % payoff** (per track, Rob 2026-11-20):
- **Football 100 %, "Complete report":** every note this scout is able to find is found (no more chance rolls; what's
  missing is what he can't see, and a better scout might); letters and ranges at their tightest; prospects get a
  precise slot ("Late 2nd").
- **Character 100 %, "We know him":** every preference and its importance known; in negotiations the Why? shows his
  full list, so no walk-away reason surprises you; red flags settled; a locker-room fit forecast.
- **Medical 100 %, "Full records":** the whole history, proneness, severity and recurrence risk; **needs your own
  physical** (scouting alone stops at 90 %).
- A **"Fully scouted" mark** per track on boards.

### 3. How much % each source gives
A scout covers about **2 + Organisation ÷ 4 players a week** (4–5 at Organisation 10); each covered player gains
about **4 + 0.35 × Organisation** (7.5 at 10), split by the job's **focus**:
- **Full workup** (default): football 60 % · character 25 % · medical 15 % of the gain
- **Tape:** football only · **Background:** character only · **Records:** medical only
- **Every job starts on Full workup** (Rob 2026-11-20); another focus applies only when you pick it for that job, so
  nobody spends weeks on records by accident and wonders why nothing else unlocks. The job row always shows its focus.
  **All focus splits and gains are placeholders to tune.**

| Source | Football | Character | Medical |
|---|---|---|---|
| A scout's week on a player | by focus | by focus | by focus |
| All-star game week (attendees) | +25 % coverage that week (tune) | | |
| The combine (invitees) | in the public floor | | **+50, shared with every team** |
| A formal interview (45 a team) | +3 | **+25** | |
| Pro day you attend | +5 | | |
| A visit (30 a team) | +15 | **+30** | **+30** (your doctors) |
| A staff member who worked with him | | +15 (+25 if close) | |
| Games against him (pros) | +3 a game at 20+ snaps, +1 fewer | | |
| TV (starters) | +1 a week, up to the starter floor | | |
| Free-agent talks | | +10 on preferences | |
| Your physical (signed, traded, claimed) or a visit's exam | | | **to 100 %**; without your own physical, medical **caps at 90 %** (Rob 2026-11-20). The scouting report shows it as a requirement: "Medical 90 %: needs our physical for 100 %" |
| Your own player | camp +8 a week; season +3 (by exposure) | camp +6; season +2; camp-opening meeting and end-of-season interview +10 each | 100 % |

**Access (Rob 2026-11-20, to tune):** how easy it is to gather film and information on him multiplies **scout weeks
only** (tape, background, records):

| Situation | Scout-week gain |
|---|---|
| Major program | ×1.0 |
| Small school (weaker opponents, fewer TV games, worse film) | ×0.75 |
| International or new to the game | ×0.5 |
| Short career (one season starting, a junior, a position convert) | ×0.8 |
| Injured or missed season | ×0.7 (replaces the separate low-certainty multiplier, #33) |

Factors stack with a floor of about ×0.4. **Interviews, visits, pro days and workouts are never slowed**: direct
access is how you beat it, which is why the sleepers others miss cost you more. Access (how fast % rises) stays
separate from #2's readability (how much each % tells you).

### 3b. Scouting jobs (Rob 2026-11-20)
**A Scouting page lists every job:** who is doing it, what it covers, progress and an ETA ("Martinez · Minnesota
roster · week 1 of 2"; "Okafor · shortlist (10) · 6 done, 4 next week").

1. **You make a job:** a player, a list (pick players or your shortlist), a team's roster, a **search**, a region, a part
   of the draft or hidden gems.
2. **Assigning:** the page **presents the scouts who fit** (group sliders, Projection for prospects, current load and
   ETA) and you **pick one, or press Auto-assign**. Any single player in a job can be handed to a specific scout.
3. **Each scout has a queue:** a scout covering 4 a week who is given 5 does the 5th next week. You can reorder it.
4. **Each week's results** roll into one scouting report, new unlocks flagged; no pop-ups.
5. **Overload** (more than his capacity for weeks) slips his Concentration, as #28's workload.
6. **Staff recommend searches** (Rob 2026-11-20): your scouts, director and coaches suggest a search when a group is
   weak ("All your guards grade below Starter: search for guards?"), a contract is ending or an injury opens a hole,
   with the filters filled in. One click makes the job.

**Job size decides depth vs breadth:**
| Job | Per player | Also |
|---|---|---|
| **A few players or a list** | A solid chunk: ~7.5 % a week each, by focus | — |
| **A team's roster** (~1–2 weeks) | Small, by playing time: starters ~+6, rotation ~+3, backups ~+1, practice squad 0 | **Team knowledge:** scheme family and how well they run it, play-caller tendencies, real depth chart, team needs (who they'll draft, trade or sign for). Feeds opponent prep, trades and the pro report |
| **A search** ("tall boundary receivers under 25") | Small for each found (~+5, tune), then added to a list for individual jobs | **Built from filters** (Rob 2026-11-20): position, role, age, height, weight, play-style archetype, verdict, contract status, years left, team, school level and more; the scout finds the players matching them. **Prospects or pros, not both from one scout** |
| **A region, part of the draft, hidden gems** | Small for each, spread by the director's priorities | Surfaces names you didn't know |

### 3c. Coverage targets by draft day (average budget and staff; placeholders to tune)
A class is ~384 prospects. Capacity is deliberately short of covering everyone well, so **where you point your scouts
is the decision**. With an average college staff (about 8 scouts at Organisation 10, a season of ~32 weeks: roughly
1,100 % points per scout), an average team should reach about:

| Depth by draft day (football %) | Prospects | Share of the class |
|---|---|---|
| Deep, 75 %+ (your real targets) | ~50 | ~13 % |
| Fundamental, 50–75 % | ~120 | ~31 % |
| Light, 25–50 % (sweeps, searches, regions) | ~140 | ~36 % |
| Floor only | ~75 | ~20 % (where hidden gems hide) |

_Rob 2026-11-20: fewer deep, more fundamental and light than the first draft (80 / 100 / 120 / 85)._

- **Character:** ~75 prospects at 50 %+ (45 interviews and 30 visits; Background jobs add more); most of the rest
  under 25 %.
- **Medical:** the ~300 combine invitees at 50 % for everyone; ~30 visit players at 80 %+; non-invitees near 0 unless
  you send a Records job.
- **What's left for you to target:** which ~50 to go deep on, which groups to sweep, which searches to run, the focus
  of each job, who gets the 45 interviews and 30 visits, which pro days to attend, and how much to let the director
  decide. A thin budget or weak Organisation drops every row; a strong department adds about a third.
- The engine's gain figures are tuned to hit these rows (soak checks).

### 4. Public floors and the league-year fall
- **Football floors:** #25's table (prospects ~5–40 %, drafted rookies ~25–60 %, backups ~40 %, starters ~50 → 75 %,
  established ~80 %, stars ~90 %).
- **Character floors:** prospects ~0–10 %; pros ~20 % (media profiles), stars ~35 %.
- **Medical floors:** prospects 0 % (combine invitees 50 % after the combine); pros ~25 % (public injury history).
- **League-year fall** for players who aren't yours: football −25, **character −10** (people change slowly),
  medical −25 (new injuries possible); never below the floor.

### 5. Worked examples
| Player | Football | Character | Medical | What you see |
|---|---|---|---|---|
| Round-1 prospect, two scouts on him 6 weeks, combine interview, a visit | floor 40 + 2 × 6 × 7.5 + 15 + 3 = **~100** | 25 + 30 + ¼ film ≈ **~75** | 50 + 30 = **80** | Every letter, tight-as-allowed potential band, most traits, injury notes |
| Day-3 prospect, one group assignment, combine only | floor 25 + ~12 = **~37** | ~3 | 50 | Verdict, area letters, a wide potential band, "?" on character |
| Small-school sleeper on a hidden-gems scout, pro day, no combine | floor 10 + 5 + ~30 = **~45** | ~8 | 0 | Verdict and archetype, no medicals at all |
| Another team's starting corner, no scout, season of TV, played him once | 50 → 75 + 3 = **~78** | 20 | 25 | Bands on every rating, subtle notes possible; character barely known |
| Same corner after 4 weeks of a pro scout (Org 12) | **~100** | ~28 | 25 | Fine tuning on tape; still mostly "?" on character |
| Free agent you sign without any scouting | his floor → 100 after a year | floor → camp brings it up fast | **100 at the physical** | |

### 6. What you see
- **Player page header:** the three %s as facts, each with a small "next unlock" hint ("Character 30 % · archetype at
  50 %").
- **"What would raise it"** (Why? drawer, #30) names the source that moves the right track: "Interview him at the
  combine (Character +25)", "Schedule a visit (Character +30, Medical +30)", "Assign a pro scout (Football ~7 a week)".
- **Boards and tables:** a column per track, sortable; filter "Character under 25 %" to find who you still need to
  interview.
- Unlocked items appear with the 4-block meter (#24); "?" until unlocked.

## AI teams
Same tracks, same sources, same limits (45 interviews, 30 visits). AI teams spend them on the players their board
ranks highest; their decisions read their beliefs, never the truth (#9).

## Interactions
- **#25:** the football % drives the current and potential bands; the public floors are #25's.
- **#24:** words and the meter for unlocked items; the % values are facts.
- **#27 / #35:** traits and personality: which are revealable and their thresholds; new traits (#35) get an unlock %
  here.
- **#2:** scout lines start at 25 %; projection difficulty slows potential narrowing, not the % itself.
- **#33:** lingering damage shows only to your own medical staff.
- **#5 relationships:** staff who know him give a character lump.
- **#28:** practice reports are the own-player source for football and character.
- **09 5g:** adds the **Background** assignment focus; visits give per-track lumps (replacing "one figure").

## Soak checks
- Coverage by draft day per team against §3c's rows (deep ~50, fundamental ~120, light ~140, floor ~75), by budget.
- Mean football / character / medical % by player type at the draft and at season end (targets: round-1 prospects
  ~80 / 50 / 70; Day-3 ~40 / 15 / 50).
- How often each unlock appears by % and scout skill (strong notes picked up ~90 % of the time by 75 % with an
  average scout).
- Interviews and visits used per team (45 / 30 caps respected, AI uses most of them).
- False notes ~3 % overall, more for weak judges.

## Build notes
- **Data (`fog.json`):** `tracks` block: unlock table per track (item, from %, strong/subtle thresholds), source gains
  per track, floors per track and player type, league-year falls; replaces `prospectBase`, `proBase`, `ownPlayers`
  pct fields and `personalityGuessAtPct`.
- **Code:** the knowledge layer stores three % values per team per player instead of one; `assess` reads the football
  % for bands and letters, the character % for trait and preference notes, the medical % for medical notes; visits,
  interviews, physicals and games add per-track lumps; the weekly scout step gains a focus (Tape / Background).
- **Saves:** today's single % becomes the football %; character and medical start at their floors (plus 100 medical
  for own players).

## Questions for Rob
**Answered 2026-11-20:** three tracks yes, simplified (Organisation is the speed on every track; judging skills set
accuracy; medical by Organisation only); unlocks yes with the additions in §2 and learning at 75 %; 90 % is the last
new information and 100 % is certainty plus the mark; letters for everyone not on your team, potential as a letter
range; scouting jobs with presented options or Auto-assign, queues, team jobs with team knowledge, searches instead of
league-wide group jobs (prospects or pros per scout); all-star week +25 %; Projection rename. New backlog #37
(archetypes) and #38 (draft board, draft day, early-season board movement, risers and fallers).

Also answered 2026-11-20: gains yes (placeholders, to tune); character −10 at the league year yes; medical caps at
90 % without your physical, shown as a requirement; team-job coverage yes (placeholders, to tune); search +5 yes (to
tune); searches built from filters, and staff recommend searches.

Full workup split 60 / 25 / 15 yes (to tune); every job defaults to Full workup. **All questions answered.**
