# Player progression — proposal (design backlog #1, with #2)

_Status: **proposal for Rob's review** (2026-11-18). Built from Rob's answers in the 2026-11-18 progression
discussion. Nothing here is current until Rob approves it; then it moves into 02 and 00 §5 and this file is
retired. All numbers are placeholders to tune._

## What this replaces
- **Timing:** today development runs **once a year** at the league-year rollover (mgmt development.cpp
  `develop_one_year`). 00 §5 already says weekly; the code never did. This proposal makes it **weekly**.
- **Granularity:** today one growth number per area (physical / technical / mental) is added to every rating
  in that area. This proposal works **per rating**.
- **Development archetypes and prospect types** (02 2b) are folded into one **prospect profile** (where he
  arrives and where he can grow) plus a **growth curve** (when natural growth happens) and an **aging type**
  (how he declines). Existing names are reused where they fit.
- **Per-play grades** (07 7.5) finally feed development, and a new **weekly practice grade** does the same
  for practice.

## Principles (Rob, 2026-11-18)
1. Growth happens **every week**, all year. The offseason is not a boost, just more opportunity (no games,
   no game fatigue, so more strength and conditioning work fits in).
2. Growth is worked out **per rating**.
3. **Every point costs more the higher the rating** and the less room he has left to his ceiling.
4. **Full pads is the best practice**: it trains every rating, with extra growth for contact skills, at the
   highest fatigue and injury cost (CBA cap: 14 a season).
5. **Decline runs from day one** but is outweighed early; it hits athleticism hardest.
6. **Development separates organisations.** The same 50-rated rookie reaches ~75 with a good environment and
   smart reps, or ~62 buried on the depth chart with low work ethic and bad grades.
7. **Playing badly limits growth.** Grades count, more on the negative side.
8. **Potential is fixed** (only serious injuries lower it).
9. Hidden numbers stay hidden: no XP bar, nothing to spend, no per-rating ceilings on screen.

---

## 1. Rating columns
Four columns describe a player's profile and decide which rules a rating follows.

| Column | Ratings | Ceiling |
|---|---|---|
| **Size, strength and conditioning** | strength, stamina, recovery, toughness; body weight (a measured fact that moves with this column) | **Hard** |
| **Speed and movement** | speed, acceleration, agility, change of direction, balance, jumping reach | **Hard** |
| **Technical** | every position skill: passing, ball carrying, receiving, blocking, pass rush, run defence, coverage, kicking | **Soft** |
| **Mental (processing)** | anticipation, play recognition, scheme discipline, pre-snap | **Soft** |

- **Power skills use hard ceilings** even though they sit in technical groups: arm strength, kick power,
  punt power, hit power, trucking. Practice can sharpen how they're used, but nobody trains a stronger arm
  past his limit. (Open: confirm this list.)
- **Height, arm length and hand size never change.**
- **Leadership and hustle sit outside the matrix** (section 9): they come from personality, age and
  experience, not from study.

## 2. The prospect profile (the matrix)
For each column a profile sets two things independently:
- **Arrival:** High / Mid / Low (where his ratings in that column start, relative to his position).
- **Room:** Big / Some / Little (how far the column's ceilings sit above where he arrives).

So "arrives skinny, can't add strength" (Low / Little) and "arrives skinny, frame to fill out" (Low / Big)
are different profiles. Individual ratings vary around the cell, so two players with the same profile never
look identical. **Default room:** physical columns Little, technical and mental Some — unless the profile says
otherwise.

### Proposed profiles (24)
Columns: **SS** size/strength · **SM** speed/movement · **T** technical · **M** mental. Each cell is
Arrival / Room.

| Profile | SS | SM | T | M | Scouts see / notes |
|---|---|---|---|---|---|
| **Blue chip** | High / Some | High / Some | High / Some | Mid / Big | Ready now and still growing; rare |
| **Pro-ready** | High / Little | Mid / Little | High / Little | High / Little | Close to a finished product |
| **Raw athlete** | Mid / Some | High / Little | Low / Big | Low / Big | Elite tools, needs coaching; big boom-or-bust |
| **Workout warrior** | High / Little | High / Little | Low / Some | Low / Some | Combine star; athletic ceiling already reached |
| **Technician** | Low / Some | Low / Little | High / Little | Mid / Some | Polished technique, limited athlete |
| **Film junkie** | Mid / Little | Low / Little | Mid / Some | High / Some | Sees the game early; physical limits |
| **Frame to fill out** | Low / Big | Mid / Some | Mid / Some | Mid / Some | Skinny now; the weight room will change him |
| **Maxed-out frame** | Low / Little | Mid / Some | Mid / Some | Mid / Some | Skinny and will stay that way |
| **Needs to drop weight** | High / Little | Low / Big | Mid / Some | Mid / Some | Speed and agility come as he slims (weight falls) |
| **Size prospect** | High / Some | Low / Little | Low / Big | Low / Some | Measurables you can't teach; very raw |
| **Small-school gem** | Mid / Some | Mid / Some | Low / Big | Low / Big | Dominated weak competition; big jump to the pros |
| **Overachiever** | Low / Little | Low / Little | High / Little | High / Little | Gets the most out of limited tools |
| **System product** | Mid / Little | Mid / Little | Mid / Little | Low / Some | College numbers inflated by the scheme; a few technical ratings arrive overrated by scouts |
| **College veteran** | High / Little | Mid / Little | High / Little | High / Little | Older; earlier peak ages |
| **Late bloomer** | Low / Big | Low / Some | Low / Big | Low / Big | Little now, lots later (pairs with late curves) |
| **Position convert** | Mid / Some | High / Little | Low / Big (at the new position) | Low / Big | Athlete learning a new spot |
| **Young for class** | Low / Big | Mid / Some | Low / Big | Low / Big | Long runway; peak ages a year later |
| **Two-sport athlete** | Mid / Some | High / Some | Low / Big (odd highs in unusual skills) | Low / Big | Raw, surprising skills |
| **International** | High / Some | Mid / Some | Low / Big | Low / Big | New to the game; mental grows slowest |
| **One-trick** | Low / Little | Low / Little | one skill High / Little, the rest Low / Little | Low / Little | One elite skill (speed, a pass-rush move, hands), little else |
| **Physical only** | High / Some | High / Some | Low / Little | Low / Little | Athlete who never quite learns the position |
| **Early peaker** | High / Little | High / Little | High / Little | Mid / Little | Good early, flat soon; early peak ages |
| **Balanced** | Mid / Some | Mid / Some | Mid / Some | Mid / Some | No standout strength or weakness |
| **Balanced developer** | Mid / Some | Mid / Some | Mid / Big | Mid / Big | Solid all round with real upside in skill and reads |

- **Where profiles come from in a class** (item #2): blue chips and pro-ready players cluster in round 1;
  raw, frame, small-school and project profiles fill rounds 2–7 and arrive in the **50s and 60s**. Frequencies
  live in the draft-class data and are tuned by the draft soak (#21).
- **Scouting** shows the profile as notes ("frame to add strength", "elite tools, raw technique", "won't get
  faster"), fogged and sometimes wrong. The visible groups from 02 (Traits-based, Production-based, Polished,
  Project) stay as the headline. The exact profile appears only in hindsight.
- **Veterans and free agents** keep their profile for life; it describes what room is left.

## 3. Growth curves (when natural growth happens)
Each player gets a hidden curve at generation, independent of his profile (but some pairings are more likely,
e.g. Late bloomer profile → late curves). A curve is the **share of his total natural growth that lands in
each pro year** up to his peak ages. Shares below are for a 4-year run to the peak; data stretches them to
each player's real runway.

| Curve | Y1 | Y2 | Y3 | Y4+ | Feels like |
|---|---|---|---|---|---|
| **Year-one leap** | 50 % | 20 % | 15 % | 15 % | Arrives raw, big jump as a rookie (a 50 → ~75 at best) — prominent, not dominant |
| **Steady climb** | 25 % | 25 % | 25 % | 25 % | Even growth to his peak |
| **Second-year leap** | 20 % | 40 % | 20 % | 20 % | Quiet rookie year, breaks out in year 2 |
| **Late bloomer** | 10 % | 10 % | 25 % | 55 % | Little for two years, then grows into it |
| **Fast finisher** | 65 % | 30 % | 5 % | — | Gets where he's going fast, then flat |
| **Slow burn** | 15 % | 20 % | 25 % | 40 % | Long runway to a late peak (common for QBs) |
| **Stall and break** | 5 % | 5 % | 60 % | 30 % | Nothing, then a sudden jump — or (20 %) the break never comes and the rest is lost |
| **Early plateau** | 40 % | 20 % | — | — | Stops short: only ~60 % of his natural growth ever arrives (a bust shape) |
| **Lifelong learner** | 20 % | 20 % | 20 % | 40 % | Technical and mental keep inching up past the usual peak |
| **Boom** | 30 % | 30 % | 20 % | 20 % | Natural growth runs ~25 % over his usual landing (a hit shape); his overall potential band was set too low |

- **Natural growth closes about 80 % of the room to each ceiling** by the peak (rated by the curve's total);
  invested growth (practice, games, focus) can close the rest. Early plateau and Boom move that share.
- **Physical timing:** profiles with physical room (Frame to fill out, Needs to drop weight, Late bloomer)
  land most of it in **years 2–3**, whatever the curve, because that's when the body changes.
- **Potential (the scouted band)** = his role overall at his natural landing point. That's why Boom and Early
  plateau surprise: the band was honest about the profile but not the curve.

## 4. The weekly calculation
Every week of the year, for every rating:

**Growth = (natural + practice + games) × cost(room, level)**, then **minus decline**.

### 4a. Natural growth
This year's natural budget (curve share × room) spread evenly over the year's weeks. Within a column it goes to
ratings **in proportion to their room** (a rating near its ceiling gets almost nothing). Scaled a little by
practice quality (a terrible environment wastes some of it; ×0.8–1.0).

### 4b. Practice growth
- **Each practice type has a training list** (backlog #22, ~20 types): which ratings it trains and how
  strongly. **Full pads trains every rating, with extra for contact skills**, and is the most effective type.
  Shells: technique. Walkthrough and film: mental. Conditioning: stamina and recovery. Weight-room sessions:
  size and strength.
- **The week's practice adds up what he actually did** (participation: full / limited ≈ half / none).
- **Individual focus is not extra growth:** it **moves a larger share** (~40 %) of his practice growth to the
  chosen ratings; the rest get less. Extra training in the third slot (willing players) is extra volume at a
  small injury cost, part of the same one system (C14).
- **× practice quality** (4d) **× column multipliers** (4e) **× practice grade factor** (4f).

### 4c. Game growth
- **Snaps train the ratings his role uses**, weighted like his role's overall (a pass-rusher's snaps grow his
  rush moves far more than his coverage). Special-teams snaps train their own ratings.
- **× game grade factor** (4f). A season of bad games means little growth.

### 4d. Practice quality (one number, ~0.5–1.5)
Rob's list, multiplied together, each ~×0.85–1.15:
- **Personality:** work ethic, professionalism, coachability (how much coaching sticks).
- **Coaching skill:** the effective rating of whoever holds his group's duty (position coach, group slider,
  workload) and his side's coordinator.
- **Team morale and his own mood.**
- **Scheme understanding** (his proficiency in the scheme being run; item #3).
- **Fatigue, wear and injury** (item #32): above a fatigue threshold quality falls; practising hurt lowers it.
- **Randomness:** held until #31 defines it (Rob told the sim session to hold).

_Snap share and individual focus were in Rob's list too; they work as their own growth source (4c) and as a
share of practice (4b) rather than as quality, so they aren't counted twice._

### 4e. Column multipliers (each counted once)
| Input | Affects | Range |
|---|---|---|
| **Learning** (hidden trait 1–20) | technical, mental (also scheme knowledge and position proficiency speed) | ×0.8 → ×1.2 |
| **S&C coach** (effective rating on the S&C duty) | size/strength, speed/movement | ×0.85 → ×1.15 |
| **Weight room** (level 1–5) | size/strength (full), speed/movement (half) | ×0.9 → ×1.15 |
| **Training facility / practice fields** (1–5) | all practice growth | ×0.95 → ×1.08 |
| **Film and analytics facility** (1–5) | mental | ×0.95 → ×1.08 |
| **Staff stability** (years with his position coach: 1st, 2nd, 3rd+) | technical, mental | ×0.95 / ×1.0 / ×1.05 |
| **Season wear** (#32) | size/strength, speed/movement | down to ×0.8 when heavily worn |
| **Mentor** (#8, placeholder) | mental | up to ×1.1 |
| **Medical staff** | no direct effect: fewer and shorter injuries mean more practice weeks; smaller permanent injury losses | — |

### 4f. Grades
- **Weekly practice grade** (new): one per player per week, **on the same 0–100 scale as game grades**, from
  his practice quality, participation and a little noise. Reported at the **Friday stop** (injury report and
  doctor's recommendations). Feeds practice growth, fog (coaches watching), depth-chart decisions and mood.
- **Grade factor** (practice and games), harsher on the bad side:

| Grade | 85+ | 70 | 60 (average) | 50 | 40 | 30 or less |
|---|---|---|---|---|---|---|
| Factor | ×1.3 | ×1.15 | ×1.0 | ×0.7 | ×0.45 | ×0.25 |

A player who grades badly all season gains little beyond natural growth, so young players need to be put in
positions to succeed.

### 4g. Cost: room and level
Every source above is multiplied by:
- **Room factor** = room ÷ (room + k), where room = ceiling − current. 80 with a ceiling of 95 grows far
  faster than 78 with a ceiling of 79.
- **Level factor** = (99 − r) ÷ (99 − r + taper). Near 99 everything is slow; 98 → 99 costs far more than
  50 → 51.

### 4h. Ceilings
- **Hard (size/strength, speed/movement, power skills):** growth stops at the ceiling. A 95-speed rookie with
  a 96 ceiling never reaches 97.
- **Soft (technical, mental):** past the ceiling, growth runs at a small share and each point costs steeply
  more, **capped at +3 per rating**. Players can study their way a little past their natural limit, never far.
- **Overall safety rail:** overall never ends more than **+3 above potential**; the soak checks it.

## 5. Decline
- **Every week from day one, small**, so early growth outweighs it.
- **Per-column ages** (replacing the 3-area ages): peak and peak end for each of size/strength,
  speed/movement, technical and mental, plus the existing **cliff age** (one per player). Order: speed and
  movement peak and fall first and hardest; size and strength hold a little longer; technical later; mental
  last and gentlest.
- **Aging type** (hidden, kept from today's development archetypes): Normal · **Ageless** (late, gentle
  physical decline) · **Burner** (early, steep physical decline) · **Iron man** (wear builds slowly). Rolled
  independently of profile and curve.
- **Practice and playing time slow decline** after the peak end (as today). Out of the league or a lost season:
  much faster (as today).
- **Injuries:** serious injuries still cost the ratings they touch and lower that column's ceilings; weeks out
  mean no practice or game growth (natural growth continues).

## 6. The offseason
The same weekly calculation. Offseason programme activities count as practice types; **attendance** (driven by
work ethic and professionalism, lowered by holdouts) sets how much he takes part. **No boost:** the offseason
simply has no games and no game fatigue, so more weight-room and conditioning sessions fit in. That's why the
big physical changes usually show up between years 1–2 and 2–3, not because the rules change.

## 7. What you see
- **Trend word**, updated weekly: Rising fast · Rising · Steady · Stalled · Declining · **Falling fast** (now
  six labels; settles C29).
- **Each rating's Why?** shows recent changes and where they came from ("+0.4 route running this month:
  individual focus, WR coach, two good games").
- **Weekly practice grade** at the Friday stop.
- **Practice reports:** "close to a jump", "stalled", "frame filling out", "maxed out physically".
- **End-of-season development report** for the team: who grew, who didn't, and why.
- **Scout notes** for profile and curve hints; exact profile and curve only in hindsight.

## 8. AI and valuation
- AI teams develop players by exactly these rules (they invest less deliberately).
- **AI valuation (item #9):** a player is worth what he contributes over the years the team cares about. A
  win-now team weights this year; a rebuild weights years 2–4. An 80 with 85 potential beats a 60 with 87 for
  nearly everyone; higher overall also means less bust risk. Prospects are valued on overall **and** their
  scouted profile and curve hints.

## 9. Leadership and hustle
Outside the matrix. **Leadership** grows slowly with years in the league, starting experience, captaincy and
professionalism, and declines late. **Hustle** follows work ethic and competitiveness, dips with low mood, and
falls with age only late. Neither is helped by film or practice type.

## 10. Checks for the soak (feeds #20 and #21)
Rookie overall by round (non-blue-chips mostly 50s–60s) · year-1 change distribution · share reaching potential
by profile · bust and boom rates by round · physical change by year (most players flat, a few big) · overall
past potential (≤ +3) · 90+ players per position · league mean overall drift · age at peak by position (keep the
current targets).

## Open points
1. Power skills with hard ceilings: confirm the list (arm strength, kick power, punt power, hit power, trucking).
2. How many weeks the year has for natural growth (all 52, or league weeks only).
3. The ~20 practice types and their training lists (#22).
4. Rust, fatigue and wear numbers (#32), mentors (#8), randomness (#31).
5. Whether proficiency is per position or per role (#26) changes which ratings "his role uses" in 4c.
6. Build: replaces `develop_one_year` with a weekly step; needs per-rating ceilings, profile, curve and aging
   type on every player, and a migration for the 1946–2026 set history.
