# NFL safeties' and corners' run keys and run support

Research notes, 2026-12-02. They build on `research_notes/Defensive keys and run fits/notes.md` (§3.2–3.3, §4, §6), `reports/NFL zone defender rules.md` and `reports/NFL man coverage technique.md`. Material already there is not repeated: quarters safety keys #2 and plays flat-footed, crack-replace mechanics and failure modes, the Cover 2 corner as force, and "force = flat owner". This file adds NFL-specific depths, coach and film sources, the measured context that could be found, and the gaps.

**Source caveats.**
- Most NFL-specific DB run-fit teaching in public is Matt Bowen's. He is a former NFL safety (7 seasons), and the pieces used here are from 2010–2014 (National Football Post and Bleacher Report "NFL 101").
- MatchQuarters (Cody Alexander), X&O Labs, Read Optional (Fangio book part II), Glazier and Bleeding Green Nation's Fangio series were paywalled or blocked (403). Only their visible text or search snippets are used.
- I found **no public tracking study** that measures DB run-trigger time, safety depth at the handoff, or explosive runs tied to late safety fits. Every timing number below is therefore an estimate and is marked as one.

---

## Q1. Quarters / Cover 6 safeties: keys, flat-foot read, run-pass conflict, how NFL offences attack it

### Takeaway
At NFL level the quarters safety sits at about 10–12 yds, on the inside eye of #2. He reads #2 flat-footed and fills downhill when #2 blocks. That makes him a run fitter **and** the defender play-action is built to beat. NFL offences answer it with "Pin" (post-dig) and play-action that pulls him down, and this is why NFL staffs drifted toward Cover 6 and split-field shells. Some staffs key the tackle rather than #2. The key depends on the scheme, not on universal rule.

### Cited Findings
- NFL quarters safeties align at **10–12 yds**. The strong safety sits on the **inside eye of #2** and uses a "**flat-foot read (no backpedal)**" while reading his run/pass keys. Against the run he fills downhill. He pattern-matches #2's vertical past about 12 yds. If #2 is not vertical, both safeties look outside to bracket #1 (curl, dig, post) — [Bowen-era B/R "NFL 101: Cover 4" (2014)](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)
- **"Push" call** vs slot looks: the strong safety reads the TE's release first, then works to the open side to rob a smash or curl — [B/R Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)
- **Alternative key (tackle)**: one quarters study keys the safety on the **offensive tackle**. If the tackle "breaks the plane" (low, drive block) the safety plays run. If he only "bumps" it (pass set), the safety plays pass. Search snippet only; the level is not stated, so it is probably college — [X&O Labs, Kuchar quarters study (snippet)](https://www.xandolabs.com/?p=13568)
- A DB-camp source says safeties start every play with their "eyes on your run-pass key: usually a guard or the near tackle". This is generic coaching, not NFL-specific — [All Eyes DB Camp](https://alleyesdbcamp.com/how-safeties-can-identify-run-vs-pass-in-under-1-second/)
- **How offences attack it**:
  - "Play action … baits the safeties, leaving the corners exposed". The author says this is why he sees more Cover 6 on NFL tape — [B/R Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)
  - **Pin (post-in)**: #2's dig pulls the strong safety downhill, and the post beats the corner's outside leverage with no inside help. A "dino" stem by #1 widens the corner further. NFL example: in the Chiefs–Colts Wild Card game (2013 season), the Colts used T.Y. Hilton's dig to remove the safety, and Luck hit the deep post — [B/R Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)
  - **Scissors** (corner + post) makes the strong safety chase the 7 route. The defensive answer is the "Zorro" check: the corner sits outside on the TE's 7 route and the safety takes the WR's post — same source.
- **Cover 6 (quarter-quarter-half)**: quarters goes to the passing strength and halves away from it. Split-field shells let a defence put its best run support toward the formation strength without giving up deep coverage on the backside. The strong-side safety sits close enough to attack the run, the corner has the deep quarter, and the weak-side corner takes the flat (cloud) — [Read Optional, Book of Fangio II (visible part)](https://www.readoptional.com/p/the-book-of-fangio); summary of [Bleeding Green Nation, Fangio 101 pt 2 (search snippet; page 403)](https://www.bleedinggreennation.com/2024/8/15/24211869/vic-fangio-defense-101-part-2-mfo-coverages-eagles-defensive-coordinator-scheme-nfl)
- Fangio's quarters ("Trix") vs 3x1: the backside safety reads #3 and #2 to the trips side for verticals or deep crossers, and the backside corner plays man. Forcing a safety into the box pre-snap "can open up other potential play action or matchup issues". Heavier personnel can make a safety tackle only after the run has already gained yards — [Read Optional](https://www.readoptional.com/p/the-book-of-fangio)
- NFL trend: the share of pass attempts facing two-high looks rose from **44% (2019) to 63% (2024)**. This measures pass attempts, not runs — [NFL Football Operations / NGS](https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024)
- MatchQuarters gives league yds/carry of **4.20 (2023), 4.44 (2024) and 4.36 (2025)**. It describes defences stabilising light-box run defence and using simulated pressure from two-high on early downs. The figures are not split by shell — [MatchQuarters, early-down run pressures (snippet)](https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots)

### Inferences
- For the sim, the quarters safety's key should be a **scheme flag**: `rec2` by default, with `EMOL/tackle` (and the guard or triangle when there is no #2, already in notes §4.3) as alternatives. A #2 key resists RPOs better and loses to play-action with #2 blocking. A tackle key has the reverse weakness: honest on the OL picture, but fooled when #2 releases behind a run-blocking tackle.
- The Pin and scissors beaters should come out of the existing quarters rules without scripting. A dig by #2 that pulls the safety downhill leaves the post on a corner with outside leverage. A Zorro or "solo" check is the defensive counter-call.
- The 10–12-yd depth combined with the zone report's +0.15 s per yard means a quarters safety fills roughly 0.5–1.0 s earlier than a Cover 2 safety at 15–18 yds **[estimate]**.

### Gaps
- No NFL tracking measure of how far quarters safeties bite on PA. The LB bite data (Ferraiola, in notes §2.5) is the nearest proxy.
- No public split of NFL run EPA, YPC or explosive rate by one-high vs two-high shell. Galina's PFF chart is an image only (see Q4).
- X&O Labs, MatchQuarters ("belly-key", overhang protection) and Glazier ("Run Fits in Quarters vs 2x1") are paywalled.

---

## Q2. Single-high safeties: post safety, rotated/robber safety, buzz/sky, when the free safety fills

### Takeaway
In one-high the rotated or "cheat" safety (sky force, buzz inside fitter, or robber) is the fast run fitter keyed on #2/TE. The post safety is the last line, and he fills only after the ball declares, from the inside out. NFL teams still play one-high on most early downs in some systems (the Lions: 55% Cover 1/3), and play-action gains almost a yard more against closed-post looks.

### Cited Findings
- From 2018–19, **just over 65%** of NFL 1st/2nd-down snaps were one-high (MOFC). One-high frees the second safety to enter the box, while two-high removes a run fitter. **61 of 64** team-seasons had negative EPA/play vs the run on early downs (only 10 of 64 vs the pass). Galina's conclusion is that most teams stop the run regardless of shell, and the question is pass defence — [Seth Galina, PFF 2020](https://www.pff.com/news/nfl-how-nfl-defenses-can-steal-early-downs)
- The Lions (recent season; the article is undated in the visible text) play Cover 1 or 3 on **~55%** of early downs. Cover 1 is 25% (4th in the NFL) and quarters 21%. Kerby Joseph is the post safety, using a post technique against crossers. Brian Branch plays 38% of snaps from depth and over 50% in or around the box, and handles the TE or slot on early downs. **NFL offences gain almost a full yard more vs closed-post looks on play-action** — [MatchQuarters, Lions cheat safety (visible text)](https://www.matchquarters.com/p/lions-cheat-safety-cover-3-mechanics)
- Cover 9 (weak-rotated Cover 3) vs 3x1: the down safety rotates to the RB when the back is away from trips. With the "Site" adjustment, if the back is likely to block, the LB takes him and the down safety becomes the third "up" player — [Read Optional](https://www.readoptional.com/p/the-book-of-fangio)
- In Cover 1 the strong safety reads #2 for run/pass, and a defender on a blocking TE becomes a run fitter ("man-to-run") — [Bowen, B/R Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1) (already in notes; referenced, not repeated)
- The free safety's run technique is to "run the alley", attacking the carrier **inside-out** with the head across. "Safeties that can't tackle in the open field are a liability." An NFL coach (unnamed) wants safeties who will **take on a pulling guard on Power O**. A safety over the TE who keeps looking into the backfield has a key problem, and an NFC DB coach is quoted asking of a safety beaten on fakes, "Is it his eyes? What are his keys?" — [Bowen, NFP "Inside the film room: the safety position" (2011)](https://www.nationalfootballpost.com/2026/05/29/inside-the-film-room-the-safety-position)
- Eagles–Steelers film review and Seahawks notes (Emmanwori walking down to create a 3-4 look) show NFL safeties being used as box fitters by alignment — [The Ringer, 2026 wk 7 notebook (snippet)](https://www.theringer.com/2026/10/27/nfl/ball-knowers-notebook-week-7-vikings-jj-mccarthy-seahawks)

### Inferences
- Sim rule **[C]**: the post safety's key = QB/backfield, and his commit window ends only when the ball crosses the LOS or the QB hands off and the OL shows low hats. He then takes an inside-out pursuit angle to the alley. He should never be the first fitter, which matches notes §3.2.
- Rotated (sky) safety = force with a #2/TE key. Buzz = inside fitter, often the A or B gap vs play-action (zone report). Robber = middle-hole player with a triangle or TE key and run-fit-second duty. All three should carry higher PA bite than the post safety.
- The "almost a yard more" PA gain vs closed-post looks is a good tuning target for play-action vs one-high **[A-ish, single source, season unclear]**.

### Gaps
- No measured NFL post-safety fill timing or tackle depth.
- No frequency data on buzz vs sky vs robber rotation in the NFL. PFF and NGS coverage labels exist but are not public at this granularity.

---

## Q3. Corners in the run game: Cover 2 / cloud force, crack-replace, corner tackling; how often corners are force

### Takeaway
NFL corners are the force player in Cover 2, cloud and Cover 6 half-side calls. They also become force through crack-replace when #1 blocks inward. In Cover 3, quarters and man they are pass-first and fit late. Public data grade corner run defence (PFF run-defence grade, stops, run-stop %, Run-Defense Win Rate; SIS Run Defense Points Saved). No public source says how often NFL corners are the force player.

### Cited Findings
- **Cover 2 corner (NFL)**: the corner is "rolled up" and #1's block on him is the safety's run key. The safety is a **secondary** force player who should "not try to stop the run at the line". When the corner does his job, an alley opens for the safety to make a form tackle. On run away, the safety trails and checks cutbacks through the middle — [Bowen, NFP "Inside the Cover 2 safety" (2010)](https://www.nationalfootballpost.com/2026/05/29/coaching-session-inside-the-cover-2-safety)
- **Cover 6 cloud side**: the weak-side corner takes the flat (force), and the quarters-side corner plays the deep quarter (no early fit) — [Read Optional](https://www.readoptional.com/p/the-book-of-fangio); [BGN Fangio 101 pt 2 (snippet)](https://www.bleedinggreennation.com/2024/8/15/24211869/vic-fangio-defense-101-part-2-mfo-coverages-eagles-defensive-coordinator-scheme-nfl)
- **Cover 8 ("Penny Sam 8")**: a cloud corner plays over #1 and can be "aggressively shallow to intermediate" — [Read Optional](https://www.readoptional.com/p/the-book-of-fangio)
- **Quarters corners**: 7–8 yds off with an outside shade, matching #1's vertical. Checks ("cut", "box", "lock") change their duty. They have no run duty until #1 shows run — [B/R Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)
- **Crack-replace**: an exchange at the perimeter. When a receiver blocks inward on the force defender, the corner or next outside defender becomes force. Banjo sorts routes and crack-replace sorts run force — [Football Nation USA](https://www.footballnationusa.com/post/what-is-crack-replace-how-corners-restore-the-edge) (mechanics already in notes §4.1–4.2)
- **Measured corner run defence**:
  - PFF tracks a corner's **run-stop %** and tackling efficiency — [PFF Signature Stat Spotlight: CB](https://pff.com/news/pro-signature-stat-spotlight-cornerbacks)
  - Trae Waynes led corners with **7 run stops** in 2017. This shows how small corner run-stop counts are per season — [PFF CB spotlight (snippet)](https://pff.com/news/pro-cornerback-spotlight-top-five-in-pff-signature-statistics)
  - Devon Witherspoon had a **90.1 PFF run-defence grade** in 2025 and **24 stops**, 1st among qualifying corners. He is a slot/nickel-heavy player, which suggests slot corners dominate corner run-stop counts — [PFF highest-graded CBs 2025](https://www.pff.com/news/nfl-highest-graded-cornerbacks-2025-nfl-season)
  - PFF **Run-Defense Win Rate** = % of plays a defender disrupts or stops a run (min 75 snaps) — [PFF run defense win rate](https://www.pff.com/news/nfl-run-defense-win-rate-week-7)
- SIS **Run Defense Points Saved** includes YAC and broken tackles. Safety leaders in 2019 were Landon Collins (**65 run tackles, 25 points saved**) and Budda Baker (57 tackles, 15) — [SIS via search snippet](https://www.sharpfootballanalysis.com/analysis/tackles-dont-matter-evaluating-run-defense-through-statistics/amp/) (the source page attribution is uncertain; the figures were seen in a snippet)

### Inferences
- If the leading wide corner has about 7 run stops a season, against roughly 400+ team rush attempts, perimeter corners make the stop on about 1–2% of runs, and slot corners on several times that **[estimate]**. The sim should give perimeter corners low run involvement and give nickel/slot corners near-overhang run duty.
- Corner-as-force frequency **[estimate]** comes from coverage mix: roughly equal to the share of run snaps in Cover 2, cloud/Cover 6 half side, Cover 8, plus crack-replace events. With two-high rising (Q1), that is probably a minority but a growing share of NFL runs, maybe 15–30%. Tune it rather than trust it.

### Gaps
- No public count of how often NFL corners are the designated force or how often crack-replace occurs.
- No public corner missed-tackle rate split by run vs pass.

---

## Q4. Reaction and fit timing from tracking data; explosive runs when safeties fit late

### Takeaway
**No public NFL tracking study measuring safety run-trigger time or safety depth at the handoff was found.** Big Data Bowl material has the right tools (10 Hz tracking, handoff event frames, tackle probability, missed-tackle attribution), but no published result isolates safety run fits. The best usable anchors are depth conventions and missed-tackle definitions. The trigger times below are estimates.

### Cited Findings
- NGS tracking is 10 Hz with event frames (snap, handoff, first contact, tackle) — [NFL Ops, Big Data Bowl recap](https://operations.nfl.com/stats-central/stats-articles/2020-big-data-bowl-recap); [arXiv 2403.14769](https://arxiv.org/html/2403.14769v1)
- The 2024 Big Data Bowl (tackling) winning approach credits a **missed tackle** when a defender's tackle probability stays **above 75% for at least 0.5 s** and then drops without him or a teammate making the stop. The "SPEED" entry integrates defender-to-carrier distance from the handoff onward. It starts at the handoff specifically so DBs are not penalised for coverage movement — [arXiv 2403.14769 and related BDB write-ups (search summary)](https://arxiv.org/html/2403.14769v1)
- A 2025 BDB "Safety Entropy" entry (Brill et al.) measures safety **creep**, the change from his position at the snap to his position at OL set. That is a pre-snap disguise metric. The slides could not be text-extracted — [Brill et al. slides](https://ryansbrill.com/pdf/talks/slides_BigDataBowl2025_SafetyEntropy.pdf)
- A 2026 BDB write-up, "First Step Matters: Early Safety Triggering and Explosive YAC", ties early safety movement after the release to explosive YAC on **passes**. The body was not retrievable — [Kaggle](https://www.kaggle.com/competitions/nfl-big-data-bowl-2026-analytics/writeups/new-writeup-1765939974519)
- **NFL depth anchors (coach-sourced)** for Cover 2 safeties:
  - Lovie Smith and Perry Fewell: **15 yds** at the snap.
  - Gregg Williams (Washington): sometimes **12 yds** so his safeties could react to the run.
  - Bowen played about **18 yds** vs Randy Moss.
  - The safety first takes **three shuffle steps** with his eyes on #1 to decide run/pass.
  — [Bowen, NFP Cover 2 safety](https://www.nationalfootballpost.com/2026/05/29/coaching-session-inside-the-cover-2-safety)
- PFF's early-down team splits (2018–19) show run defence is negative-EPA for almost every team regardless of shell (61/64) — [Galina, PFF](https://www.pff.com/news/nfl-how-nfl-defenses-can-steal-early-downs)

### Inferences
- Three shuffle steps are about 0.4–0.6 s at NFL tempo. Combined with snap-to-handoff (≈0.6–1.0 s on most runs), a Cover 2 safety at 15 yds starts downhill after roughly 0.5–0.7 s, and a quarters safety at 10–12 yds reading #2 after about 0.3–0.5 s **[estimate]**. The coaching-depth trade-off is explicit: Williams moved the safeties to 12 yds to be faster on the run, at a cost in deep coverage.
- Explosive runs from late fits **[estimate]**: an alley defender who arrives late leaves the space between the force player and the box defended by nobody. A 15–18 yd safety covers about 10 yds of depth before he can tackle, so runs that bounce past the force at 5–7 yds should become 12–20+ yard gains about as often as the fitter's tackle fails. Use the BDB missed-tackle definition (>75% tackle probability for 0.5 s, then lost) to calibrate open-field tackle failure by rating.

### Gaps
- Safety trigger time, depth at the handoff, and explosive-run rate vs safety fit timing: **not found in any public source**. This is the main data gap. The 2026 BDB write-up (pass-focused) and the Brill entropy slides might help if read in full.
- No public NGS "safety distance to ball carrier at handoff" leaderboard.

---

## Q5. NFL player and coach quotes and film breakdowns on DB run reads

### Takeaway
The quotable NFL material is about **eye discipline** (keys vs backfield), **toughness to take on pullers**, and **inside-out alley tackling**. Bowen's NFP and B/R pieces are the best primary source by a former NFL safety. Big-name current breakdowns (Kollmann, Nguyen, Lee, The 33rd Team) could not be retrieved with DB run-read content.

### Cited Findings
- On play-action, Bowen says that players beaten on fakes mostly have **eye-placement** problems, which is a discipline issue. He quotes an NFC DB coach: "Why is this kid always getting beat on play fakes? Is it his eyes? What are his keys?" — [Bowen, NFP (2011)](https://www.nationalfootballpost.com/2026/05/29/inside-the-film-room-the-safety-position)
- An older NFP film study calls poor eye discipline "the No.1 reason defenses get beat at any level". The context is RG3 / the read option, around 2012 — [NFP, eye discipline vs RG3](https://nationalfootballpost.com/film-study-its-all-about-eye-discipline-vs-rg3)
- Bowen on the read option: with LBs attacking the LOS "plus safeties failing to read their keys", the middle of the field opens for the slant, seam, skinny post and dig — [Bowen, B/R 2013 (snippet)](https://bleacherreport.com/articles/1750917-nfl-2013-why-stopping-the-read-option-isnt-as-easy-as-you-think)
- Cover 2 safety coaching: plant and go when the QB takes his **top hand off the ball**. Only elite players like Ed Reed break in front of the receiver. Breaking laterally rather than downhill is a sign of bad depth. After a turnover ("sudden change"), expect play-action deep shots between the 40s — [Bowen, NFP Cover 2 safety](https://www.nationalfootballpost.com/2026/05/29/coaching-session-inside-the-cover-2-safety)
- Eddie Jackson has an NFL Film Session on safety run fits. It was listed, but no transcript was found — [Youth Inc.](https://www.youth.inc/learn/youth-inc-recommends-five-developmental-resources-for-defensive-backs)

### Inferences
- An **eye-discipline** rating should drive DB play-action bite. A safety who "keeps looking into the backfield" from a #2 or TE alignment is the archetype who gets beaten by fakes. An **aggression / tackling** rating drives willingness to take on a puller and open-field finish.

### Gaps
- No retrievable NFL DB-coach interview with explicit run keys. Kollmann, Nguyen and Lee material is mostly video or X threads that search did not return. 33rd Team and Inside the Pylon pieces were not found for this topic.

---

## Sim recommendations (estimates, tune against targets)
1. **DB key table** (adds to notes §7.1):

   | Role | Key | Bite when |
   |---|---|---|
   | Quarters safety | `rec2` (or `EMOL/tackle` by flag) | PA with #2 blocking |
   | Cover 2 safety | `rec1` release, 3 shuffle steps | Run key fooled by a #1 stalk or crack-and-go |
   | Post safety | `QB` / backfield | Low bite, late fit |
   | Rotated / buzz / robber | `rec2/TE` or triangle | High bite |
   | Cover 2 / cloud corner | `rec1` + EMOL | Crack-and-go, flat release |
   | Off corner (Cover 3 / quarters / man) | `rec1`, pass-first | Run fit only after #1 blocks |

2. **Depth → fit-time** (keep the zone report's +0.15 s per yard):
   - Quarters at 10–12 yds: ~0.3–0.5 s to trigger.
   - Cover 2 at 15 yds (12 aggressive, 18 vs a deep threat): ~0.5–0.7 s.
   - Post safety: after the ball declares.

   All of these are **[estimate]**.
3. **Defensive checks**: Zorro and solo in quarters, and Site in Cover 9. They act as counters to Pin, scissors and RB-release.
4. **Tuning targets**:
   - PA gains about +1 yd/play more vs one-high than vs two-high (MatchQuarters).
   - Most NFL team defences are negative-EPA vs early-down runs (Galina).
   - The top perimeter corner makes ~7 run stops a season, while a slot corner can reach ~24.

### Suggested backlog items
- (g) **Safety key-type flag per coverage call** (`rec2`, `EMOL`, `tackle`, `guard`), so quarters variants differ in RPO vs PA vulnerability.
- (h) **Coverage checks as data** (Zorro, Solo, Lock, Cut, Box, Site) in the coverage rows, triggered by formation and route stems.
- (i) **Nickel/slot corner run-role profile**, overhang-like and distinct from perimeter corners.
- (j) **Open-field tackle model** calibrated to the BDB missed-tackle definition, by DB rating and closing speed.
- (k) A **data-mining task** if the team can access Big Data Bowl data: measure safety trigger time and depth at the handoff by shell, and how they relate to explosive runs. This is the biggest gap.
