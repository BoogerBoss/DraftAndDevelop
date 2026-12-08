# Offence pre-snap identifiers: what the QB, centre/OL, receivers and backs read on the defence

Scope: what each offensive player reads before the snap, the thresholds coaches teach, the if-then actions, and how reliable each tell is. Pro and major-college, 2010-2026; older material is tagged **[older]**. Compiled 2026-12-02.

This builds on `E:\football\research_notes\Pre-snap reads catalogue\catalogue.md` (sections 1.2-1.4, 1.7, 4.2) and does not repeat its lists. The catalogue already holds the headline disguise and shell numbers: two-high on 63% of pass attempts in 2024, disguise on about 30% of snaps, safety rotation on 30.2% in 2025, blitz on about 33% of dropbacks. This file adds numeric thresholds, a decision order, and reliability data.

**Source-quality warning.** Almost all numeric alignment thresholds in public sources come from coaching blogs, playbooks and slide decks. Many are high-school or small-college material that describes what the *defence is coached to do*. No public NFL source publishes a "QB rule: safety at X yards means Y". Where a threshold below is a defensive alignment rule, the inferred offensive read is labelled as an inference. Several sources (X&O Labs) returned HTTP 403 and were seen only as search snippets; these are marked "(snippet)".

---

## Q1. Safety identifiers: depth, width, tilt, rotation; MOFO vs MOFC

### Takeaway
Every framework found starts the QB with the safety shell (one-high vs two-high, i.e. MOFC vs MOFO) and treats it only as a hypothesis to confirm after the snap. Numeric depth and width figures exist only as *defensive* alignment rules: two-high safeties sit about 10-14 yds deep, on or 1-3 yds inside the hash. Coaching frameworks pair the shell with a "safety in the box" rule (an eighth man in the box points to Cover 1 or Cover 3 families), and with tilt or lean as a rotation cue.

### Cited Findings
- **Moorhead's four-point checklist** (Joe Moorhead, as described by Coach & Coordinator, 2020s), run on every snap:
  1. **Shell:** one-high or two-high. It is a starting point and does not guarantee the post-snap structure.
  2. **Eyes:** man eyes (on the coverage key) vs zone eyes (into the backfield). When the rest of the defence gives no clean read, the nickel is "the most reliable indicator".
  3. **Front:** three-down vs four-down, and where the techniques sit.
  4. **Safety and linebacker depth, leverage, tilt and skew:** tilt and skew are where coverage and pressure "leak through".
  - No numeric cutoffs are given. — [Coach & Coordinator, "Coverage Before Concept: Joe Moorhead's QB Pre-Snap Framework"](https://coachandcoordinator.com/?p=14600)
- **The "string" principle (Moorhead).** Movement links defenders:
  - A safety leaning toward the boundary "usually means a corner is rotating somewhere".
  - A linebacker walking out usually means a safety is dropping down to replace him. — [Coach & Coordinator](https://coachandcoordinator.com/?p=14600)
- **Moorhead's worked example (3x1).** One-high, all second- and third-level defenders with man eyes, a four-down front with the 3-technique to the boundary, linebackers level with no pressure indicator. Read: "high probability of Cover 1", held as a hypothesis. — [Coach & Coordinator](https://coachandcoordinator.com/?p=14600)
- **USA Football coverage formula:**
  - The QB first decides single-high (MOFC) or two-high (MOFO).
  - The boundary (short-side) corner then confirms the safety read, because the ball is on a hash most of the time.
  - Post-snap, the first key is the weakside or free safety: if he moves to the middle, single-high is confirmed. — [USA Football blog, "Follow this formula to identify pass coverages"](https://blogs.usafootball.com/blog/697/follow-this-formula-to-identify-pass-coverages)
- **Cover 2 safety position.** The QB sees both safeties near their hash landmarks and with more depth than the corners just before the snap. — [USA Football blog via search snippet](https://blogs.usafootball.com/blog/697/follow-this-formula-to-identify-pass-coverages) (snippet)
- **"Box D.E.A." framework:** Men in the **B**ox, **D**epth of corners, **E**yes of the DBs, **A**lignment of the DBs. Its rule:
  - A safety in the box means the defence is in Cover 1, Cover 3 or Cover 3 Squat.
  - No safety in the box means Cover 0, 2, 4 or 5.
  - (Source is a coaching slide or blog surfaced in search; the exact host was not confirmed by a fetch.) — [search results incl. USA Football "Teach your quarterback how to read defenses"](https://blogs.usafootball.com/blog/730/teach-your-quarterback-how-to-read-defenses) (snippet)
- **Two-high depth figures (defensive alignment rules).** Two-high safeties align at about 10-14 yds, on or within about 1-3 yds of the hash:
  - One Cover 2 rule: safeties 12 yds deep and 2 yds off the hash.
  - Another: a two-high shell held pre-snap with safeties at 10-12 yds and the boundary safety 1 yd inside the hash.
  - A "Base" Cover 2: safeties at 12-14 yds, 2-3 yds near or on the hash, corners at 7-9 yds with outside leverage.
  - A squat Cover 2 playbook: free safety 10-12 yds off, inside the hash to the passing strength.
  - Attribution among these results is from search snippets only: [X&O Labs, "Defending Hot Reads and RPOs from a Cover 2 Structure"](https://www.xandolabs.com/?p=20200); [USA Football, Rip/Liz coverage](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage); [Scribd "2 Shell Coverage"](https://www.scribd.com/document/348173658/2-Shell-Coverage-pdf) (snippets; mostly HS or small-college **playbooks, not NFL**)
- **Cover 3 disguise (Bowen).** Defences often show a two-deep look pre-snap to disguise Cover 3. In Cover 3 Buzz the strong safety shows two-deep or quarters, then drops to the middle hook. The buzz depth is situational: tighter on 3rd-and-2 to 6, near the sticks on longer 3rd downs. No numeric free-safety depth is given. — [Matt Bowen, Bleacher Report "NFL 101: Cover 3" (May 2014) **[older]**](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- **Pressure tells tied to safety position (snippet sources):**
  - A safety rolled down directly behind an outside linebacker means "alert edge pressure".
  - A safety creeping far off the hash toward the boundary means "alert weak corner blitz". — [search snippets, QB-reads coaching material](https://www.scribd.com/doc/225841391/QB-READS) (snippet; host uncertain)
- **Rotation rate (two-high to one-high on early downs).** About 13% of early-down snaps in 2020 began two-high and rotated to single-high, the second-highest rate PFF had charted. That was 2 points above 2019 (so about 11%, derived). Early-down MOFC pre-snap looks: 53.9% (2018), 57.6% (2019), 48.6% (2020). — [PFF, Galina, "Why two-high defenses are poised to take over the NFL"](https://www.pff.com/news/nfl-galina-why-two-high-defenses-are-set-to-take-over-the-nfl) (2021) **[older than the 2025 figures in the catalogue]**

### Inferences
These are the inferred thresholds for the sim. They are synthesised from the defensive alignment figures above and are **not** a published QB rule.

- **Two-high / MOFO.** Two safeties each at least 10 yds deep and within about 3 yds of their hash (or wider). Confidence is higher when the safeties are deeper than the corners.
- **One-high / MOFC.** One safety deep between the hashes and the other at 8 yds or less, or in the box. The "safety in the box" rule then narrows the coverage to the Cover 1 or Cover 3 family.
- **Rotation suspect.** Treat the shell as suspect when:
  - the two safeties sit at unequal depth (a gap of about 2 yds or more); or
  - one safety tilts or leans toward one side; or
  - a safety is off the hash toward the boundary; or
  - a linebacker walks out (the string principle).
  - Expected outcome: a rotation toward the lower or tilted safety's side.
- **Late creep.** A safety still moving downhill late in the clock is a pressure or rotation flag. It is stronger when he is single-high.
- **Sim ruleset (pass plays):**

| Shell | Starting read |
|---|---|
| MOFO | Middle-of-field throws (seams, benders, dig/over between safeties). |
| MOFC | Outside-leverage or isolation throws; crossers away from the rat or robber. |

### Gaps
- No public NFL QB-school document giving "X yards means Y coverage" rules. The commonly quoted "12+ yds and outside the hash = two-high" and "rolled safety at 7-9 = robber or sky" figures were not found in a citable primary source. They are coaching consensus only.
- No public split of disguise rates by shell type for 2024-26 (e.g. "% of two-high shown that rotates"). The latest public direct figure is about 13% on early downs in 2020 (PFF). The catalogue holds the broader 2025 rotation rate of 30.2%.

---

## Q2. Corner identifiers: depth, leverage, eyes, relation to the safety

### Takeaway
Coaching sources agree on the man and zone tells, all directional and none numeric:
- Corner eyes on the QB, outside leverage, a wider stance with hips angled to the ball, and a cushion point to **zone**.
- Eyes on the receiver, a tight or inside alignment, low "Zs in the knees" crouch and square feet point to **man**.

Depth figures come only from defensive alignment rules:
- Cover 3 corners off at about 7-8 yds, or press-bail.
- Base Cover 2 corners at about 7-9 yds with outside leverage.
- Squat Cover 2 corners about 1x7 outside shade, "squat" (the 1x7 meaning was not explained in the snippet).

### Cited Findings
- **USA Football man/zone tells:**
  - **Eyes:** on the QB means zone; locked on the WR means man.
  - **Posture:** man defenders crouch lower ("Zs in knees").
  - **Alignment:** a tighter alignment means man, especially inside alignment against crossers. Outside leverage means zone, because the defender has inside help.
  - **Stance:** feet close together and square to the line means man; wider feet with hips angled to the ball means zone.
  - **Blitz tell:** the short-side corner's body language is a listed corner blitz indicator. — [USA Football blog](https://blogs.usafootball.com/blog/697/follow-this-formula-to-identify-pass-coverages)
- **Cover 3 corners** align off at about 7-8 yds, or in press using "bail" (open and sink before or at the snap to reach the outside third). Leverage is outside with a cushion. — [Bowen, Bleacher Report (2014) **[older]**](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- **Cover 2 corners:**
  - Base Cover 2: corners at 7-9 yds with outside leverage on No. 1.
  - Squat Cover 2: corners at "1x7 outside shade" — [search snippets, Cover 2 playbooks/coaching](https://www.xandolabs.com/?p=20200) (snippet; HS or college playbooks)
  - Disagreement: the catalogue's 4.2 says the Cover 2 corner squats at 5-7 yds. The snippets above give 7-9 for a "base" corner and about 7 for a squat. Corner depth alone therefore cannot separate Cover 2 from Cover 3. Width relative to the safety and the leverage are needed, which supports Moorhead's multi-cue approach.
- **Disguise of corner tells:** sources list "man eyes hiding zone, zone eyes hiding man" as standard disguises. — [search summary of QB coverage-recognition material](https://www.scribd.com/presentation/368092646/QB-CoverageRecognition) (snippet)
- **Corner technique detail** (press, off, trail mechanics) is already covered in `research_notes\NFL man coverage technique\press_off_trail_mechanics.md`; not repeated here.

### Inferences
- **Sim corner tells** (probabilistic, not deterministic):

| Corner look | Read |
|---|---|
| Press (0-2 yds), inside shade, eyes on the WR | Man, often Cover 1 with help. |
| Off (7+ yds), outside shade, eyes in, with a single-high shell | Cover 3. |
| Off at 5-7 yds, outside leverage, with a two-high shell and the safety outside or wide of the hash | Cover 2 (cloud) corner. |
| Off at 7-9 yds, outside leverage, with a two-high shell and the safeties at 10-12 yds | Quarters. |

- **Receiver action from corner leverage** (inferred from route-conversion rules in the existing reports):
  - Inside leverage: break out or go vertical outside.
  - Outside leverage: break in (slant or dig).
  - Press: fade, back-shoulder or slant release plan.
  - Off cushion of 7+ yds: hitch or quick out available.

### Gaps
- No source quantifies how reliable corner eyes or leverage are as tells (e.g. the % of "man eyes" snaps that are actually man).
- No 2015+ NFL source with published corner-depth norms by coverage. Tracking data (NGS or Big Data Bowl) could give them, but no published table was found.

---

## Q3. Linebacker and box identifiers: box count, creep, mugs, overhang, Mike ID, blitz vs bluff

### Takeaway
Box count is taught as defenders inside a box running from about tight end to tight end (or about 2 ft outside the tackles), about 5 yds deep, counted against the offence's blockers:
- If the defence's box number is at or below the offence's blockers, the call is the run.
- The extra defender (the "+1", the "seventh fitter" vs six blockers) is owned by the QB's read or the pass option.

Blitz identification rests on a safety creeping, linebackers mugged in gaps, the short-side corner's body language and press alignment. Two-high largely removes the blitz alert, while single-high triggers a further pressure check.

The Mike-ID ("point") convention: the centre names the first linebacker-type defender in the box to the call side, and other linebackers are named relative to him.

### Cited Findings
- **Box definitions differ by source.** One defines the box as about 2 ft outside the offensive tackles. Another defines it as tight end to tight end, 5 yds deep. If the defence has an even or smaller number than the offence, the run is the call. — [search summary of RPO coaching sources incl. X&O Labs and AFCA](https://www.afca.com/?p=12057) (snippet; two definitions **disagree on width**)
- **Hat-on-hat.** Five OL plus a TE against six box defenders is "hat-on-hat"; outside zone then gains about 4-5 yds. Making the QB a runner turns -1 into hat-on-hat, and hat-on-hat into +1. — [same search summary; RPO coaching material](https://emorywilhite.substack.com/p/when-rpos-are-necessary) (snippet)
- **Post-snap refinement.** Watch the plus-one defender. If he can make the tackle for less than about 4 yds, pull and throw; otherwise run. — [Coach & Coordinator RPO coaching points](https://coachandcoordinator.com/?p=13935) (snippet)
- **Light-box trap.** Defences show a light box to force a handoff, then fit the overhang players and a hybrid "joker" safety into the run. — [search summary](https://bengretch.substack.com/p/how-rpos-are-changing-the-projection) (snippet)
- **Emory Wilhite's pre-snap RPO process:**
  1. Identify MOFO or MOFC first ("the easier way to count the box").
  2. Then identify man or zone.
  3. The blocking scheme sets how many defenders are blocked (11 personnel with the TE in the scheme = six blockers).
  4. Any defender beyond the blocked count is the "seventh fitter", owned by the QB or the pass option.
  - The if-then rules:

| Look | Action |
|---|---|
| MOFO, no immediate seventh fitter | Hand off. |
| MOFO, the seventh fitter is a deep safety | The play works, because depth makes him fit late. |
| MOFO, field safety fits early | No good answer. |
| MOFC, seventh fitter in or near the box | Ball out quickly. |
| MOFC, man coverage | Limited space; man-beater or QB run. |
| MOFC, zone coverage | More space to handle the extra fitter. |
| MOFC, run not wanted | Abandon the run and throw the quick option without going through the mesh. |

  - Hitches are weak against man. — [Emory Wilhite, "How the Pre-Snap Process Helps the QB with RPOs"](https://emorywilhite.substack.com/p/how-the-pre-snap-process-helps-the)
- **Blitz indicators** (coaching consensus across several sources):
  - a safety prowling toward the line;
  - the short-side corner's body language;
  - a linebacker creeping into a gap;
  - linebackers mugging gaps;
  - defenders pressed on the line;
  - pressure from depth (if read pre-snap it is "much less likely to succeed").
  - A safety who is coming tends to creep **earlier** than one who is dropping.
  - Two-high "eliminates any pressure/blitz concern"; single-high prompts the search for more blitz indicators. — [USA Football](https://blogs.usafootball.com/blog/697/follow-this-formula-to-identify-pass-coverages); [search summary incl. X&O Labs "Beating the Blitz" and Jon Svec's checklist](https://www.xandolabs.com/?p=5416) (snippet)
  - **Disagreement:** "two-high = no blitz concern" conflicts with modern NFL practice. The NGS disguise definition includes a "spin to Cover 0" from split-safety (catalogue S22), and simulated pressures from two-high shells are common. Treat it as a high-school or college teaching simplification.
- **Mike ID / "point":**
  - The centre "points" the first linebacker-type defender in the box to the call side; other linebackers are named relative to him (Utica College OL coach).
  - In another manual (Pace University) the centre owns front and box ID and the blitz-recognition calls, while the guards handle combo calls and twist pickups.
  - A Mike's alignment widening toward a 5-technique stack can signal pressure from his side.
  - Sources: [Ciocci, Pace University OL manual (SlideShare)](https://www.slideshare.net/slideshow/steven-ciocci-pace-university-offensive-line-manual/59607870); [Pass Protection Schemes (SlideShare)](https://www.slideshare.net/slideshow/pass-protection-schemes/3425073); [X&O Labs, "Identifying and Blocking Pressure in 6-Man Protection Schemes"](https://www.xandolabs.com/?p=82241) (403; snippet only) — all college or lower level, mostly **[older]** (2010s)
- **Stacked box metric (NGS).** Next Gen Stats' "8+ defenders in the box" is the share of a rusher's carries facing at least eight box defenders at the snap. (A secondhand description of the nflreadr NGS dictionary; the official glossary was not fetched.) — [Football Nation USA](https://www.footballnationusa.com/post/stacked-box-count-run-scheme-fantasy-football) (secondhand)

### Inferences
- **Sim box rule:**
  - Count defenders inside the box (inside the TEs, or about 2 yds outside the tackles if there is no TE) at 7 yds deep or less.
  - Compare with the blockers in the called run (5 OL + TE/FB + 1 if the QB is a run threat).
  - Box at or below the blockers: run. Box = blockers + 1: run only with a read on the +1, else throw. Box at blockers + 2 or more: kill to a pass or quick game.
  - Use the shell to predict a late fitter: MOFO means a later fit, MOFC means an earlier one.
- **Sim blitz/bluff weighting.** Treat each indicator as raising P(blitz):
  - mug in an A-gap, linebacker toes at about 1-2 yds;
  - a single-high safety creeping;
  - a press corner to the boundary with eyes in;
  - a nickel inside or tight.
  - Timing matters: indicators shown early in the clock are more often bluffs; "comes earlier" per the snippet is ambiguous, so treat timing as weak evidence.
- **Mike ID rule for the sim.** The centre points the first box linebacker to the slide side. QB override if the QB has a high-IQ rating.

### Gaps
- No public data on bluff vs real rates for A-gap mugs or for walked-up linebackers.
- No consistent public "+1 rule" for NFL; the box geometry differs between sources.
- The X&O Labs 6-man protection article (the most relevant for Mike ID) was blocked (403).

---

## Q4. Defensive line identifiers: techniques, stance, wide-9

### Takeaway
Technique numbering is well documented:
- Even numbers are head-up on a blocker; odd numbers are shades.
- 0 = over the centre; 1 = centre shade; 2i = inside the guard; 3 = outside the guard; 4i = inside the tackle; 5 = outside the tackle; 7 = inside the TE; 9 = outside the TE. Labels for 7 and 9 vary between staffs.
- Wide-9 puts the end well outside the end man on the line for rush leverage.

OL coaches stress telling a 2i from a 2 because it can signal a stunt or blitz. I found no citable source on DL stance (heavy vs light hand) as a pass/run tell read by the offence.

### Cited Findings
- **Technique numbers** (as listed above). The 7 is called 7, not "6i", by convention, and 7/9 definitions are not universal. — [Wikipedia, "Gap (American football)"](https://en.wikipedia.org/wiki/Gap_(American_football)); [PFF, "Defensive Line Techniques – The Prototypes"](https://www.pff.com/news/defensive-line-techniques-the-prototypes)
- **Wide-9:** ends set out past the end man on the line for better pass-rush leverage (Eagles example). — [search summary of DL technique sources](https://en.wikipedia.org/wiki/Gap_(American_football)) (snippet)
- **Alignment precision:** a 2i vs a 2 technique can signal a stunt or blitz, so linemen must tell alignments apart. If linemen cannot define alignments clearly, "the front and the scheme can break down". — [OL manual search summary (SlideShare/Pace)](https://www.slideshare.net/slideshow/steven-ciocci-pace-university-offensive-line-manual/59607870) (snippet)

### Inferences
- **Sim DL reads by the offence:**

| DL look | Offence response |
|---|---|
| 3-technique side | Sets inside-zone or run-direction checks (catalogue 1.4). |
| Head-up 0 on the centre | The line cannot slide easily; "man" or BOB protection check (catalogue S24). |
| Wide-9 end | Speed rush; slide or chip to that side, and quick game to that side, since the edge is wide and run lanes inside are bigger. |
| Tight 4i / 2i | Inside slant or stunt risk; "lock" or "gap" calls. |

- A stance tell (DL weight forward means run fit or slant; light means rush) should be a low-reliability, player-specific tell keyed to film study. It should not be a general rule.

### Gaps
- No citable source on DL stance tells read by the offence (heavy or light hand, staggered stance), and no data on how reliable such tells are.

---

## Q5. If-then checks: run checks, pass checks, hot/sight, protection slides

### Takeaway
The documented if-then chain runs: shell, then man or zone (eyes and nickel), then box or seventh fitter, then pressure indicators. Run checks key on box vs blockers; pass checks key on shell and leverage. Hot and sight answers handle the unblocked rusher. Protection slides go toward the identified threat, with the back to the other side (catalogue 1.3). Public sources give clear if-then rules for RPO and box decisions, but only general guidance for pass checks.

### Cited Findings
- **RPO and run if-then:** see the Emory Wilhite table in Q3. — [Emory Wilhite](https://emorywilhite.substack.com/p/how-the-pre-snap-process-helps-the)
- **Box even or fewer means run; plus-one tackle test of less than 4 yds means pull or throw.** — [Coach & Coordinator](https://coachandcoordinator.com/?p=13935) (snippet)
- **Shell-first blitz filter:** two-high means low pressure concern; single-high means look for more indicators. — [USA Football](https://blogs.usafootball.com/blog/697/follow-this-formula-to-identify-pass-coverages)
- **Route targeting by shell (2020).** Deep crossers were targeted on about 3% of throws vs two-high and about 6% vs single-high. Over routes ranked 14th-most targeted vs two-high and 6th vs single-high. This is evidence that QBs shift concepts by shell. — [PFF, Galina (2021)](https://www.pff.com/news/nfl-galina-why-two-high-defenses-are-set-to-take-over-the-nfl)
- **Moorhead:** pre-snap you "can eliminate certain things and give yourself tips and clues"; the post-snap phase confirms or corrects. — [Coach & Coordinator](https://coachandcoordinator.com/?p=14600)

### Inferences
**Suggested sim decision order per snap** (synthesis):

1. **Shell (MOFO/MOFC)**, with a rotation-suspect flag (see Q1).
2. **Man or zone** from corner and nickel eyes, alignment and stance. Motion confirms (catalogue 1.6).
3. **Box vs blockers.** Run: keep, flip direction, or kill to the pass call.
4. **Pressure count:** potential rushers vs protectors.
   - If rushers exceed protectors: slide toward the threat, keep the TE or RB in, or set the hot or sight receiver.
   - If the safety count is zero: zero alert (fade, slant or max protect).
5. **Leverage per receiver:** option or conversion routes.
6. **Mismatch check.**

Each step's tell has a reliability weight (Q6). A defender's disguise skill should lower that weight, and the offensive player's IQ should raise the chance he reads it correctly.

### Gaps
- No public league data on how often each check type happens (run kill, protection change, hot). This is already noted as a gap in the catalogue (S20).

---

## Q6. Reliability: disguise rates and how often pre-snap reads hold

### Takeaway
Pre-snap reads are explicitly taught as hypotheses. Public numbers:
- Two-high pre-snap rotating to single-high was about 11% (2019) and about 13% (2020) of early-down snaps (PFF).
- Mid-2020s disguise on about 30% of snaps; safety rotation on 30.2% in 2025 (catalogue S5, S6).
- Team extremes are wide: PHI 87% two-high disguise (the measure is unclear) and CAR 41.5%, the second-highest disguise rate (MatchQuarters, paywalled).
- NGS has a pre-snap vs post-snap coverage model, but its disguise rate is not public.

The shell tell is therefore roughly 70-87% "honest" league-wide by these figures. Eyes and stance tells have no public reliability data.

### Cited Findings
- **Early-down two-high to single-high rotation:** just under 13% (2020), about 2 points above 2019. — [PFF, Galina (2021)](https://www.pff.com/news/nfl-galina-why-two-high-defenses-are-set-to-take-over-the-nfl)
- **Team disguise figures (paywalled newsletter):**
  - PHI led two-high disguise at 87% (1,012 plays). The definition is unclear and may mean "pre-snap open alignment rate" rather than a rotation rate.
  - CAR second-highest disguise usage at 41.5%. These two figures may not use the same definition. — [MatchQuarters, Fangio Cover 9 / Eagles](https://www.matchquarters.com/p/fangio-cover-9-eagles-two-high-disguise); [MatchQuarters, Panthers disguise](https://www.matchquarters.com/p/panthers-defense-disguise-entropy-safety-steals) (snippets; paywalled; dates unclear)
- **Two-high on pass attempts:** 44% (2019) to 63% (2024), measured pre-snap. NFL.com notes the analysis "does not account for post-snap rotations". — [NFL Football Operations](https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024) (snippet)
- **NGS pre-snap model.** NGS models what the QB sees pre-snap and compares it with the post-snap classification. Disguise includes "spin to Cover 0". — [NFL.com NGS 2025 metrics](https://www.nfl.com/_amp/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season) (snippet)
- **Pre-snap is a hypothesis:** "A pre-snap read may indicate a certain coverage only to have it change right after the snap"; standard disguises include two-high rotating to one, man eyes hiding zone, zone eyes hiding man. — [QB coverage-recognition material, search summary](https://www.scribd.com/presentation/10597489/Coverage-Recognition) (snippet)

### Inferences
- **Sim baseline reliability** (to tune):

| Tell | P(honest) | Basis |
|---|---|---|
| Shell | About 0.70 league average | From the 30% disguise figure. |
| Shell, high-disguise team (PHI/CHI-type) | 0.50-0.60 | |
| Shell, low-disguise team (MIA-type, CTD 6.5%) | 0.90+ | |
| Two-high showing that spins to one-high specifically | About 0.85-0.87 honest on early downs | 2020 data (about 13% spin); likely higher spin now given the 2025 rotation rate of 30.2%. |
| Box count | Higher than shell | Inference only: defenders must physically be near the box to fit, but the joker/overhang trap reduces it. |
| Eyes and stance tells | 0.6-0.7 placeholder | **Estimate, no data.** |

- Tempo cuts disguise: the 2025 rotation rate fell in the regular season partly due to tempo (catalogue S6). The sim should raise P(honest) when the offence snaps quickly.

### Gaps
- No public 2023-26 rotation rate by pre-snap shell, by down, or by tell type.
- No data on the reliability of corner eyes, linebacker creep or mug tells.
- MatchQuarters definitions are paywalled. NGS disguise figures are not public.
- **Search-limit note:** the research stopped at about 18 tool calls. Pages not reached included Greg Cosell's "What to watch before the snap" (Yahoo; redirect not followed) and X&O Labs protection articles (403). These are the best next sources for Mike ID and NFL-level tells.
