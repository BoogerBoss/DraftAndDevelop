# #140 Option offence — proposal

_Status: **approved 2026-12-02** (Rob: Q1–Q5 yes, Q2–Q5 with changes). From #135. Sim (the 3d session) and plays (#138's format). Research:
`research_notes/Pro defensive keys and run fits/dl_keys_and_rush.md` (the read option against pro defences),
`research_notes/Defensive keys and run fits/notes.md`. Every number is a placeholder to tune._

## What exists today (rulebook §16–17, built)
- **Zone read on inside zone:** the QB reads the unblocked backside end at the mesh (correct with a chance from his
  read; to be moved to **coverage recognition**, the #89 one-owner rule); the end crashes (the QB keeps it out the
  back side) or slow-plays (the QB gives). The end crashes 40 % of the time "because the QB run threat isn't rated".
- **An RPO** (inside zone with a bubble tag) reading the overhang.
- **Missing:** the option family beyond the zone read (the triple option with a pitch, the speed option, the QB power
  read, the inverted veer, bash), **the QB as a run threat** (his running ratings deciding how the end plays him),
  the defence's answers (#135's research: scrape exchange, a safety rolled onto the QB, slow-play, "make the QB give"),
  and the QB's injury risk as a runner.

## The design
1. **The option family as plays** (Q1), drawn in #138's format: each names its **read player** (left unblocked on
   purpose), its **second read** if any, and the runners:
   - **zone read** (as built): read the backside end; give or keep;
   - **inverted veer / power read:** the QB runs inside, the back goes outside on a sweep; read the end the other way;
   - **bash:** the back runs backside, the QB the front side;
   - **speed option:** the QB attacks the edge and pitches off the end or the force player;
   - **triple option** (a college-flavoured scheme): dive read (give to the back inside or keep), then pitch read (keep
     or pitch to the trailing back);
   - **RPO tags** on any of them (as built for the bubble, #138).
2. **The QB as a run threat** (Q2, Rob 2026-12-02): how the read player plays him comes from two things: the QB's
   **running rating** (speed, elusiveness, carrying, as the defence's scouting sees them) **and how much the option
   has been run**, in this game and this season (#97's tendency reading: a team that keeps running the zone read
   gets the end playing the QB more, so the give opens; one that never keeps gets the end crashing the give). A
   strong runner the defence has seen keep it draws the end; a weak runner who never keeps gets crashed. Replaces
   the built flat "crashes 40 %".
3. **The QB's read** (Q3): the read player's action (crash, slow-play, squeeze, widen) read by the QB's **coverage
   recognition** (#89's owner of the read option); the decision window at the mesh; a wrong read gives the ball to the
   man who's covered. **What makes the read hard** (no disguise rating; Rob asked): the read player's **aggression**
   tendency (an impulsive end commits early and is easy to read; a patient one holds the slow-play longer, so his
   real choice shows later) and his **play recognition** (he reads the mesh and can change late: the slow-play that
   crashes, the crash that widens), against the QB's coverage recognition. No new rating.
4. **The defence's answers are settings you toggle** (Q4, Rob 2026-12-02): each option answer is a defensive setting
   you can switch on or off **in the game plan** before the game and **during the game** (on the play call screen
   and in 3D before the snap); AI coordinators set theirs by scheme and adjust in game as the option hurts them. No
   install step; any defence can use any answer.
   The answers:
   - **squeeze and scrape** (the end takes the back, the scrape linebacker takes the QB: a scrape exchange);
   - **slow-play** (the end stays between both and waits);
   - **force a safety onto the QB** (a rolled-down safety becomes the QB player);
   - **make the QB give** (play the QB hard and trust the box against the back).
   The QB's read sees the end, so exchanges fool him exactly when he keeps into the scraping linebacker. 
5. **QB running** (Q5, Rob 2026-12-02: nothing special): a QB who carries a lot takes the hits any ball carrier takes,
   with the same injury and wear rules (#33, #32). It's just what happens with a lot of carries; no option-specific
   rule.
6. **Schemes:** a spread / option scheme family carries more of the family; pro schemes use the zone read, power
   read and RPO tags at pro rates; the triple option belongs to a college-style scheme the setup can offer.

## Soak checks
- Option plays gain more against defences without an option rule called, less against exchanges.
- A strong-running QB draws the end and frees the back (the give gains more); a weak runner's give is crashed.
- QBs who carry more take more hits and injuries, the same as any carrier; league-wide QB runs within a pro league's
  range.

## Interactions
Rulebook zone read and RPO (§16–17) · #89 coverage recognition (the read) · #135 keys, fronts and the edge's
calls · #138 plays as data · #139 defensive calls (option rules) · #130 identifiers · #33 injuries · #32 wear ·
schemes (a spread / option family).

## Questions for Rob
- **Q1.** The option family as plays (zone read, power read, bash, speed option, triple option, RPO tags), each naming
  its read player? _Recommend yes._
- **Q2.** The QB's running rating and how often the option's been run (this game and season) decide how defences play
  him? _Yes (Rob)._
- **Q3.** The QB reads by coverage recognition, against the read player's aggression and play recognition (no
  disguise rating)? _Recommend yes._
- **Q4.** The option answers as toggles in the game plan and during the game, no install step? _Yes (Rob)._
- **Q5.** QB carries take the same hits, injuries and wear as any carrier, nothing option-specific? _Yes (Rob)._

## Rob's answers (2026-12-02)
- **Q2:** the QB's running rating and how much the option has been run this game and season.
- **Q3:** agreed: the read player's aggression and play recognition against the QB's coverage recognition.
- **Q4:** the answers are toggles in the game plan and during the game (not an install requirement).
- **Q5:** yes, phrased as the normal result of a lot of carries.
- **Q1** yes.
