# Offensive Concepts vs NFL Defensive Coverages (and Run Fits by Shell)

Scope note: Throw Deep Publishing film examples are mostly **college** cut-ups (flagged [COLLEGE]); they are used only for concept mechanics, which carry over to the NFL. Quantified NFL data comes from PFF, Fantasy Points Data Suite (via FFToday), TruMedia (via CBS), and NFL Next Gen Stats. Items in "Inferences" that are standard coaching consensus but were not directly confirmed by a fetched source are labelled **[uncited consensus]** so a sim programmer knows which rules are soft.

---

## 1. Structural weaknesses ("holes") of each coverage

### Takeaway
Every shell trades one space for another: two-high shells (2, Tampa 2, 4, 6) give up underneath/in-breaking space and light boxes for the run game; single-high shells (1, 3) give up seams, flats and isolated perimeter matchups but add a box defender; pressure (0, fire zones) gives up quick/hot throws in the vacated zones. In 2024 offenses saw Cover 3 most (29.9%), then Cover 1 (22.2%), Cover 2 (15.2%), Cover 4 (14.2%), Cover 6 (8.0%), Cover 0 (3.7%).

### Cited Findings
**Usage rates (calibration targets for a sim's defensive play-caller)**
- 2024 coverage usage (Fantasy Points Data Suite): Cover 0 3.7%, Cover 1 22.2%, Cover 2 15.2%, Cover 3 29.9%, Cover 4 14.2%, Cover 6 8.0% (Cover 2-Man/Cover 5 not broken out) — [FFToday, "Cover Beaters" 2025](https://fftoday.com/articles/orth/25_cover_beaters.html)
- 2024: 10,905 Cover 3 snaps league-wide (fewest since 2020, declining two straight years); 24 teams used Cover 3 on ≥25% of snaps and 25 teams used it more than any other coverage; 7,740 Cover 1 snaps (most since 2021, below 2019–20 levels); 9 teams ran Cover 1 on ≥25% of snaps — [PFF, schematic lessons 2024](https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season)
- Teams play roughly 60% zone / 40% man — [PFF data study, man vs zone](https://www.pff.com/news/nfl-pff-data-study-passing-performance-against-man-and-zone-coverage)
- Two-high safety rate (through Week 3 each year): 16.8% (2017), 17.4% (2018), 26.8% (2019), 29.2% (2020), 31.1% (2021), 32.5% (2022), 34.2% (2023), 34.9% (2024). Light-box rate over same span: 52.5% → 57.7% → 58.4% → 58.3% → 58.6% → 58.8% → 62.4% → 61.3% — [CBS Sports (TruMedia data)](https://www.cbssports.com/nfl/news/return-of-power-running-backs-is-a-key-part-of-this-years-rushing-resurgence)
- Cover 3 has been played at <40% of non-blitz reps every season since 2020 — [The Ringer](https://www.theringer.com/nfl/2024/9/27/24255624/nfl-week-4-what-happened-to-passing-offense) (search snippet only)

**Cover 2 / Tampa 2**
- Cover 2 soft spots: "the sideline 15–20 yards downfield and the deep middle of the field" — [Glazier/AFM smash material via search](https://www.americanfootballmonthly.com/Arena/NS_Magazine/Current/smash.html); same idea in [Throw Deep: Five Plays that Beat Cover 2](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-2-diagrams-and-video)
- In Cover 2 the corner is the flat defender, so he is stretched between the flat and a deeper route (high-low on the corner) — [Throw Deep Cover 2](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-2-diagrams-and-video) [COLLEGE film]
- Two deep safeties cannot cover three/four vertical stretches; "four verticals are a must-have against Cover 2," with three verticals to one side stressing the strong safety — same source [COLLEGE]
- Sideline "hole shot" behind a corner who keys #2's out-breaking route and in front of a safety who is too deep — same source [COLLEGE]
- Space over the top of run-action-frozen linebackers while safeties play high and wide — same source [COLLEGE]

**Cover 3 (and fire-zone 3-under/3-deep)**
- "The seams and flats are the weakness of the coverage" — [Throw Deep: Five Plays that Beat Cover 3](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-3)
- Deep-third corner can't cover two verticals in his third (post-wheel); bailing corner leaves the boundary flat/quick out open; free safety bailing to the post opens the middle for crossers — same source [COLLEGE film]
- Fire zone (5-man pressure, 3-under/3-deep) called "relatively unsound in the immediate flat areas, the deep seam, and in the middle of the field between 15 and 20 yards"; the seam-curl-flat (SCIF) dropper is the key — throw opposite whatever he does — [X&O Labs (Erxleben)](https://www.xandolabs.com/?p=16402); [X&O Labs](https://www.xandolabs.com/?p=20354) (search-snippet level; paywalled detail)
- In fire zones the seam-flat player cushions #2 vertically while driving any flat throw once he reads pressure; coverage is rolled, so a late-rotating safety can break on the throw — [search summary of X&O Labs / MatchQuarters fire-zone pieces](https://www.matchquarters.com/p/fire-zone-masterclass-5-man-pressure-rpo-solves)

**Cover 1**
- Free safety + low-hole (robber) defender protect the middle; attack the perimeter away from the deep safety; perimeter DBs are "left on an island" — [Throw Deep: Five Plays That Beat Cover 1](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters) [COLLEGE film]
- Routes that catch on the move (deep crossers, wheels, outs) are favorable vs man because a CB tackles a stationary receiver easily; double moves exploit DBs who break fast; crossers create natural picks/rubs — same source
- Mesh: two shallow crossers cross tight so man defenders have trouble trailing; popularized in NFL by Chip Kelly's Eagles — [Coach Kou Football](https://coachkoufootball.substack.com/p/nfl-pass-concepts-mesh-dagger-variation)

**Cover 4 / Quarters and Cover 6**
- Quarters keeps both safeties in position to come downhill on runs; weak points are "quick underneath routes, well-timed RPOs, and run schemes that stress safety fits" — [Viqtory Sports Cover 4 guide](https://www.viqtorysports.com/cover-4-in-football-coverage-guide/)
- Cover 4 can be beaten by unbalancing the defense (trips formations) — [Win With The Pass, Cover 4 beaters](https://winwiththepass.com/?p=1562)
- 2024 receiver data: Cover 4 leaves gaps underneath, favoring in-breaking routes and quick slot receivers; Cover 6 favors seam-running TEs and in-breaking/short routes — [FFToday](https://fftoday.com/articles/orth/25_cover_beaters.html) (author's qualitative analysis of Fantasy Points data)
- Smash is "bad against cloud coverage that traps the hitch with safety help over the corner, and Cover 4 match rules" — [search summary of smash coaching guides (Win With The Pass)](https://winwiththepass.com/smash/)

**Cover 0**
- 2024 Cover 0 winners mostly had aDOT under 10 yards (quick game), though big/deep receivers also won isolated — [FFToday](https://fftoday.com/articles/orth/25_cover_beaters.html)

### Inferences
- Simple "hole map" for a sim (each coverage, pre-snap → typical void) **[mostly uncited consensus, consistent with sources above]**:
  - **Cover 0** (man, no deep help, 6+ rushers): any quick throw beats the free rusher; any single win vertically is a TD because there is no safety. Hot routes = slants, quick outs, screens, sight adjusts.
  - **Cover 1** (man + FS + often robber/hole player): isolation routes outside (go, back-shoulder, out-and-up, comeback), rubs/picks, mesh and deep crossers running away from leverage; robber kills the dig/shallow at 8–12 yds in middle.
  - **Cover 2** (5 under/2 deep, corners squat flat): honey hole (sideline 15–22 yds between squatting CB and the half safety), deep middle between safeties (bisect/post), seams (4 verts), and corner high-low (smash).
  - **Tampa 2**: MIKE carries the deep middle, closing the post/bisect hole; the seams (outside the MIKE, inside the halves) and the honey hole remain; MIKE's drop also lightens the box vs draw.
  - **2-Man** (man under, two-deep halves): underneath man defenders trail with inside help over top, so crossers/in-breakers get undercut; best answers are QB scrambles (defenders turned away), out-breaking routes (out, corner), and rubs; seams between safeties still exist.
  - **Cover 3** (4 under/3 deep): seams (4 verts: FS can only take one), curl-flat conflict (hook/curl defender cannot take both the curl and the flat), flats vs Sky/buzz rotations, deep third vs two verticals (post-wheel), deep dig/middle at 15–20 when FS is pulled. **Cloud (corner squats)** shuts the flat but reopens the hole between corner and half-field safety like Cover 2.
  - **Cover 4/Quarters** (pattern-match): safeties read #2 — vertical #2 gets carried, so underneath to flat and curl areas open; the flat player (OLB/nickel) is in conflict between #2 out and #1 in; run fits rely on safeties, so play-action and RPOs that put safeties in conflict are effective. Weak spot vs 3x1 trips (backside isolated, or the "solo"/"MOD" checks).
  - **Cover 6** (quarter-quarter-half): 2 to the half side, 4 to the quarters side — attack the Cover 2 side's honey hole, and run/RPO away from the half side where the safety is wider.
  - **Fire zone** (5 rush, 3 under/3 deep): the 3 underneath droppers can't cover 5 eligibles horizontally; hot throws go to the area vacated by the blitzer (usually seam/flat or the hook), and the SCIF player is the read key; deep 15–20 middle between hook/seam droppers and deep thirds.

### Gaps
- No public 2024–25 table of **EPA/play or completion % allowed by each coverage** was retrievable (MatchQuarters end-of-season data is paywalled/image-only: [MatchQuarters](https://www.matchquarters.com/p/2025-nfl-weekly-data-download-end-of-season-2025)). Sharp Football's coverage-scheme page and PFF premium hold these; not accessed.
- Cover 2-Man and Tampa 2 are not separately counted in the public usage numbers found.

---

## 2. Classic concepts: what they beat, what they struggle against, and the QB read key

### Takeaway
Nearly every zone beater is a **high-low or horizontal stretch of one designated "read key" defender** (corner in Cover 2 = smash; flat/curl defender in Cover 3 = curl-flat, stick, snag, dagger; free safety = four verts/seams). Man beaters rely on **leverage, rubs, and catch-on-the-move routes** away from the free safety/robber. A sim should model each concept as: (target defender) → (his two choices) → (throw opposite).

### Cited Findings
- **Smash** (hitch by #1, corner by #2, optional backside post): QB reads the Cover 2 corner — corner sits on hitch → throw corner; corner bails → throw hitch. The play-side safety is also in conflict between the corner route and the post. QB holds the safety on the hash with his eyes. Weak vs Cloud (hitch trapped with safety over top) and Cover 4 match rules — [AFM Smash](https://www.americanfootballmonthly.com/Arena/NS_Magazine/Current/smash.html); [Glazier: Smash](https://www.glazierclinics.com/football-coach-resources/basic-passing-concepts-smash-concept); [Win With The Pass: Smash](https://winwiththepass.com/smash/) (all via search summary; college/HS coaching sources)
- **Dagger** (seam/clear by #1 or #3, dig behind it): high-low on the flat/hook defender in Cover 3; QB holds the FS with his eyes and throws off the nickel — [Throw Deep Cover 3](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-3) [COLLEGE]. Mesh-dagger keeps the dagger read with a shallow underneath — [Coach Kou](https://coachkoufootball.substack.com/p/nfl-pass-concepts-mesh-dagger-variation)
- **Square out–seam** / seam concepts: attack seams and the edge; flat defender must honor the out; QB looks off the FS to open the seam — [Throw Deep Cover 3](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-3)
- **PA Y-cross** (PA power, Y cross, Z curl): corner and FS bail to the post, opening the middle for the crosser; curl-flat is the outlet — same source
- **Post-wheel**: deep-third corner faces two verticals once the flat defender is held low (pump/bubble) — same source
- **Boot / sprint-out flat + quick out**: RB gets a head start to the flat vs a bailing Cover 3 corner — same source
- **Four verticals**: the Cover 2 must-have; vs Cover 3 the QB reads the FS (great read vs Cover 3) — overhangs carry the seam to a degree unless the defense is in true "Country Cover 3" — [Throw Deep Cover 2](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-2-diagrams-and-video); [Emory Wilhite, 4 verts](https://emorywilhite.substack.com/p/the-number-one-thing-that-makes-4)
- **Mesh / shallow cross**: crossing routes create picks and make trailing man defenders struggle — [Coach Kou](https://coachkoufootball.substack.com/p/nfl-pass-concepts-mesh-dagger-variation); [Throw Deep Cover 1](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters)
- **Scissors (post-corner) / snag-wheel** in red zone: natural pick vs Cover 1 — [Throw Deep Cover 1](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters) [COLLEGE]
- **Double moves (out-and-up)** vs man DBs who break fast; Missouri disguised Tampa 2 to beat it in the example (i.e., double moves die vs disguised two-high zone) — same source
- **Fade / slot fade with QB eyes holding FS** vs Cover 1 — same source
- **Screens**: 2024 screen success rate 29.68% (best in three years); WR screens 29.2% (up from 26.63% in 2023) — [PFF 2024 lessons](https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season)
- **Go routes**: 2024 go-route target rate 12.6% (lowest since PFF began tracking) and 199 big-time throws on go routes (fewest since 2019) — consistent with two-high shells taking away verticals — [PFF 2024 lessons](https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season)
- Receiver archetypes by coverage, 2024 YPRR (Fantasy Points data): Cover 1 led by A.J. Brown 4.90 YPRR (53.5% first-read rate); Cover 3 by Ja'Marr Chase 3.86; Cover 4 by Drake London 3.65; Cover 2 by Justin Jefferson 2.83; Cover 6 by Trey McBride 3.12 (seam TE). Qualitatively: Cover 1 = alpha "isolation" WRs and quick separators; Cover 2 = elite route-runners and seam TEs; Cover 3 = alpha WRs plus slots/TEs on seams and deep overs; Cover 4 = in-breakers, quick slots; Cover 6 = seam TEs and in-breakers — [FFToday](https://fftoday.com/articles/orth/25_cover_beaters.html). Note the YPRR leaders are lower vs Cover 2 than vs Cover 1/3, in line with Cover 2 being the stingier shell for WRs.

### Inferences
Concept matrix for a sim **[definitions/reads are uncited coaching consensus unless sourced above]**. "Read key" = defender put in conflict. ✔ beats, ~ neutral/depends, ✘ struggles.

| Concept | Read key / conflict | Cover 0 | Cover 1 | Cover 2 | Tampa 2 | 2-Man | Cover 3 | Cover 4 | Cover 6 | Fire zone |
|---|---|---|---|---|---|---|---|---|---|---|
| Four verticals | FS (1-high) / safeties (2-high); seams | ~ (too slow vs pressure) | ~ (iso go) | ✔ (seams split safeties) | ~ (MIKE carries 1 seam) | ~ | ✔ (FS can take only 1 seam) | ✘ (safeties carry #2 vertical) | ~ | ✔ seams if protected |
| Y-seam / seam-bender | FS / hook | ~ | ~ | ✔ (bend between safeties) | ✘ middle (MIKE) | ~ | ✔ | ✘ | ~ | ✔ |
| Smash (hitch-corner) | CB (Cover 2), PS safety | ✘ | ~ (corner vs man good) | ✔✔ | ✔ | ✔ corner is out-breaker | ~ (hitch open) | ✘ (match rules) | ✔ to Cover 2 side | ~ |
| Flood / sail (3-level) | Flat/curl defender & CB | ✘ | ✘ | ✔ | ✔ | ~ | ✔✔ | ~ | ~ | ✔ |
| Curl-flat | Curl/flat (OLB/nickel) | ✘ | ~ | ~ (CB squats flat) | ~ | ✘ | ✔✔ | ✔ (flat player conflict) | ~ | ✔ |
| Snag (corner-snag-flat triangle) | Flat defender + hook | ✘ | ✔ (rub) | ✔ | ✔ | ~ | ✔ | ✔ | ✔ | ✔ |
| Stick (stick-flat) | Flat/hook defender | ✔ quick | ✔ (leverage) | ~ | ~ | ~ | ✔✔ | ✔ | ✔ | ✔ hot |
| Slant-flat | Flat defender (high-low inside) | ✔✔ | ✔ | ✘ (squat CB) | ✘ | ✘ undercut | ✔ | ✔ | ~ | ✔ hot |
| Mesh / shallow cross | Man trail; hook defenders | ✔ | ✔✔ (rub) | ~ (sit in zone holes) | ~ | ✘ (undercut + help) | ~ | ✔ | ~ | ✔ |
| Dagger (seam-dig) | Hook/flat defender, FS | ✘ (slow) | ~ (robber sits on dig) | ✔ (dig behind LB) | ~ | ✘ | ✔✔ | ✔ (safety carries seam → dig open) | ✔ | ✔ 15–20 void |
| Levels (in-in) | Hook defender | ~ | ~ | ✔ | ✔ | ✘ | ✔ | ✔✔ | ✔ | ✔ |
| Y-cross (deep cross + post/curl) | FS/hook; crossing on the move | ✔ | ✔✔ | ✔ | ~ | ✘ | ✔✔ | ~ | ~ | ✔ |
| Drive (shallow + dig) | Hook (MIKE) | ✔ | ✔ | ✔ | ~ | ✘ | ✔ | ✔✔ | ✔ | ✔ |
| Spacing (5-wide hooks) | Underneath droppers | ✔ | ~ | ✔ | ✔ | ✘ | ✔ | ✔ | ✔ | ✔✔ (3 droppers) |
| Post-wheel | Deep-third CB / flat defender | ~ | ✔ (wheel on the move) | ~ | ~ | ~ | ✔✔ | ✘ | ~ | ✔ |
| Choice/option (slot reads leverage) | Slot defender | ✔ | ✔✔ | ✔ (sit in hole) | ✔ | ✔ (break away) | ✔ | ✔ | ✔ | ✔ |
| Screens (RB/WR/tunnel) | Rush & DBs' depth | ✔✔ | ~ | ~ (RB screen ok; squat CB hurts WR screen) | ~ | ~ | ✔ (soft CBs) | ✔ (deep CBs, light box) | ~ | ✔✔ |

### Gaps
- No public **concept-level** NFL data (completion %, EPA per concept vs coverage) was found; NGS/PFF track route types, not concepts, in public material. SIS has route-concept data (paid; not accessed).
- Snag, stick, levels, drive, spacing, choice definitions were not confirmed from a fetched source in this pass (smartfootball.com did not surface in search).

---

## 3. Performance data: man vs zone, single-high vs two-high

### Takeaway
League passing EPA was ~0.06/pass play (2019). Splits by man/zone are large for individual QBs/teams but **barely stable**: man-minus-zone difference has ~zero split-half correlation; overall QB quality predicts coverage-specific performance better than the coverage split itself. For a sim, QB skill should dominate; coverage should modulate, not determine, outcomes. Two-high shells suppress explosives but invite efficient underneath/run play.

### Cited Findings
- League average ~0.06 EPA/pass play (2019 early season) — [PFF man vs zone study](https://www.pff.com/news/nfl-pff-data-study-passing-performance-against-man-and-zone-coverage)
- 2019 Week 5 Colts vs Chiefs: Colts in man on 75.5% of 49 dropbacks (Cover 1 on 34); Mahomes vs man 12/32 (37.5%), 186 yds, 4 sacks in 37 dropbacks, −0.20 EPA/play; vs zone 9/10, +0.49 EPA/play — same source
- Mahomes 2019 first five games: +0.59 EPA/play vs zone (league best) vs +0.19 vs man; 2018 Chiefs: zone 0.30, man 0.38 EPA/play — same source
- Stability (QBs since 2014, ≥150 dropbacks vs both): PFF grade more stable than EPA; overall performance predicts coverage-specific performance better than prior coverage-specific performance; zone performance predicts man performance better than prior man performance; man-minus-zone difference ~0 correlation between season halves — same source
- Defenses allowed 10.4% less EPA/play and 22.8% less WPA/play in zone vs man (2019-era, non-PFF outlet) — [search summary, Squarespace blog "Man vs. Zone Defense"](https://sphere-violet-aj87.squarespace.com/blog/man-vs-zone-defense-which-one-is-most-efficient-against-passing-plays) (low-confidence source)
- Two-high early-down usage ~34% in 2022 vs single-high ~53%; EPA/play vs two-high −0.005 in early-2022 sample vs ~+0.05 across 2016–21 (author argued gap not unusual for sample size) — [FiveThirtyEight (search summary; page now redirects)](https://fivethirtyeight.com/features/nfl-offense-is-dead-but-its-unlikely-two-high-coverage-is-the-guilty-party)
- Single-high needs a strong post safety to stop seams; split-safety looks eliminate open seams — [Greg Cosell via inkl (search summary)](https://www.inkl.com/news/the-xs-and-os-with-greg-cosell-why-are-quarterbacks-struggling-against-two-deep-coverage)
- Deep throws (15+ air yards) vs two-high produced 0.65 EPA/dropback in 2024 sample, best since at least 2019 (TruMedia) — [CBS Sports (search summary)](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed/amp)
- League throw EPA 0.17 (2018) → 0.11 (2024, through Week 3); rush EPA −0.08 → −0.04 — [CBS Sports](https://www.cbssports.com/nfl/news/return-of-power-running-backs-is-a-key-part-of-this-years-rushing-resurgence)

### Inferences
- A sim should give man coverage higher variance (more sacks, incompletions, but bigger plays when beaten) and zone lower variance (more completions, fewer explosives) — consistent with Mahomes 37.5% vs man / 90% vs zone game and zone's lower EPA allowed, but this is an inference from limited samples.
- Two-high vs single-high: two-high should lower explosive-pass probability and raise underneath completion %, while giving the run game a lighter box (see §4).

### Gaps
- No current league-wide EPA/completion % table by individual coverage (0/1/2/3/4/6) retrievable publicly; Sharp Football coverage pages and PFF premium hold it.

---

## 4. Run defense by shell: box counts, gap control, force/alley players, YPC vs box

### Takeaway
Single-high shells (Cover 1/3) rotate a safety down to make an 8-man box (plus-one fitter); two-high shells (2/4/6) play 6–7 in the box and rely on safeties fitting late (Quarters: safeties are primary alley/fit players; Cover 2: corners are force). YPC falls steadily as box count rises: ~6.6 (1–4 in box) → 5.58 (5) → 4.84 (6) → 3.86 (8) for RBs in 2020. Light boxes are now the norm (~61% of snaps in 2024).

### Cited Findings
- 2020 RB YPC by box count: 6.60 (1–4 defenders), 5.58 (5), 4.84 (6), 3.86 (8); "5–6 defenders is the sweet spot, but 8 is the breaking point" (backs fall below 4 YPC at 8+) — [FTN Fantasy (search summary; page 403 on fetch)](https://ftnfantasy.com/?p=6368). The 7-man bucket was not in the snippet.
- NGS "stacked box" = 8+ defenders; league-average stacked-box rate 22% of carries in 2024 — [RotoBaller NGS review](https://www.rotoballer.com/running-back-next-gen-stats-review-fantasy-football-outlooks-2025/1584239) (search summary)
- Best NFL backs vs 8+ boxes: Ajayi 6.36 YPC (2016, NGS, non-red-zone); leaders range 4.5–6.4 — [NFL.com](https://www.nfl.com/news/jay-ajayi-leads-top-10-rbs-against-stacked-boxes-0ap3000000772651); Gurley 3.4 YPC vs 8+ in 2019, Drake 6.5 on 54 attempts — [PFF 2019](https://www.pff.com/news/nfl-top-runners-stacked-boxes-2019-derrick-henry-lamar-jackson)
- Light box rate 52.5% (2017) → 61.3% (2024); yards per rush up the middle 3.8 (2017) → 4.5 (2024); league 4.43 YPC in 2024 at Week 3 (highest that point since 1958) — [CBS Sports](https://www.cbssports.com/nfl/news/return-of-power-running-backs-is-a-key-part-of-this-years-rushing-resurgence)
- 2024 rushing success rate 30.13% (vs 28.84% 2023); 1,513 explosive (15+) runs (vs 1,437); 2.94 YAC/carry, best since 2006 — [PFF 2024 lessons](https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season)
- Defenses "caught up and stabilized light box run defenses" in 2023, especially vs 11 personnel — [MatchQuarters](https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots) (search summary)
- Quarters keeps both safeties able to come downhill in the run; run schemes that stress safety fits and RPOs are its weak point — [Viqtory Sports Cover 4](https://www.viqtorysports.com/cover-4-in-football-coverage-guide/)
- Cover 3 can add a box fitter by rotating a safety down into the flat/alley; in Cover 3 Sky the outside corners and the high safety aren't in run fits — [search summary of Viqtory/civil.gg](https://civil.gg/tips/cfb-27-coverage-run-defense-impact) (civil.gg is a video-game (CFB) guide — low authority)
- Force player defined as the widest underneath defender outside the run box; "alley" term is loose and depends on coverage — [AFCA: Simplifying 2nd-level run fits](https://www.afca.com/simplifying-your-2nd-level-run-fits/); one scheme has Will set the corner as force and SS as alley, FS force to the weak side — [Coaches Insider Cover 4 from 4-2-5](https://coachesinsider.com/football/cover-4-from-the-4-2-5-defense-article/) (college/HS)
- Run action holding LBs low opens space behind them vs two-high — [Throw Deep Cover 2](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-2-diagrams-and-video)

### Inferences
Run-fit model by shell **[uncited coaching consensus; consistent with sources above]**:

| Shell | Typical box (vs 11 pers.) | Force (contain/turn ball in) | Alley / fill | Deep-run safety | Comment |
|---|---|---|---|---|---|
| Cover 0 | 8–9 | CB/OLB by man assignment | everyone fits, no deep | none | Any run that breaks the 2nd level is a TD |
| Cover 1 | 7–8 (+robber) | Rotated SS / OLB | Robber/low-hole safety | FS late (cutback/alley) | Strong vs inside runs; weak to perimeter if the force player is in man on a WR |
| Cover 3 (Sky/strong rotation) | 8 | Rotated safety (Sky) or nickel/OLB | LB/rotated safety | FS (alley late) | Corners in deep thirds = not in fits; 8-man front, 1-gap |
| Cover 3 Cloud | 8 | Corner (Cloud side) | Rotated safety | FS | Corner force to cloud side |
| Cover 2 / Tampa 2 | 6–7 | Corner (squats, hard force) | Safety (alley, late from 10–12 yds) | n/a | Light box; strong vs outside runs (corner force) but inside runs face 6–7 hats; Tampa MIKE drop further lightens middle on run-action |
| Cover 4/Quarters | 7 ("7-man front with safeties at 8–10") | OLB/nickel or corner depending on call | Safeties are alley players (read #2: run → fill) | n/a | Fast safety fits make it stout vs run but vulnerable to PA/RPO that tags #2 route behind a downhill safety |
| Cover 6 | 7 | Quarters side: OLB/safety; half side: CB | Quarter safety alley; half safety late | — | Run toward half-side safety (wider) for lighter fit |
| Fire zone | 8 (5 rush + dropper) | Dropper/edge per blitz | Blitzing LB/nickel in gap | 3-deep, FS late | Slants/gap exchange; strong vs run if the blitz hits the run gap, cutbacks vs gap left by the blitz |

- Gap control: 1-gap (attacking, one gap per defender; most NFL fronts, especially in single-high with 8th man) vs 2-gap (DL controls both sides of a blocker, used to let 7 defenders cover 8 gaps — common in light-box two-high structures). Light-box two-high defenses depend on DL holding blocks/2-gapping and safeties fitting late; the FTN YPC data (6-man box 4.84 vs 8-man 3.86) gives a ~1 YPC swing to tune.
- Sim tuning targets: league YPC ~4.3–4.5 overall (2024); light box ~61% of snaps; stacked box ~22% of carries; YPC vs 8+ ~3.9; vs ≤6 ~4.8+.

### Gaps
- No public NGS table of YPC/EPA by **box count by season** retrieved (FTN 2020 numbers only as search snippet; 7-man bucket missing).
- No quantified data found on run success by **coverage shell** (single-high vs two-high run EPA); TruMedia/SIS would have it.
- 1-gap vs 2-gap usage rates in the NFL not found.
