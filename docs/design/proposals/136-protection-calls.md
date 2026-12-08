# #136 Protection calls by front — proposal

_Status: **approved 2026-12-02** (Q1–Q6 yes; Q5 on by default, a play can override), revised the same day after a former pro QB's protection breakdown
(`research_notes/Pass protection QB view/notes.md`, from Rob's video). From #131. Sim (the 3d session). Also:
`research_notes/Drops and line sets/notes.md`, `reports/Pre snap triggers and motion.md`. Every number is a placeholder
to tune._

## What exists today (rulebook §10–13, built)
- **The count:** potential rushers; the **Mike** (the off-ball threat the five linemen own); **the slide toward the
  side with more threats**; wrong calls by the centre's pre-snap (worse against mugs, overloads and disguised
  shells), the QB re-rolling with his own.
- **Protections:** Jet, half slide, full slide, BOB, Seven, Max; tags scan and chip; an AI call weighting them by the
  look, the drop and the edge mismatch; Max against a zero look.
- **The hot:** the unabsorbed threat makes that side's slot the hot; the pre-snap hot is thrown on about 20 % of the
  snaps the QB expected it (target 50–70 %).
- **Missing:**
  - **how many linemen slide** (today a side, not a count from the front);
  - **man protection (5-0)** for covered fronts;
  - **the back's two-man read** and **hot to that side**, **sight adjustments** to the slide side;
  - **adjustments**: redirecting the slide, kicking it inside (a "base" call), flipping only the back (a "Tom"
    call), squeezing against A-gap pluggers;
  - **protection tied to the concept** (the QB's eyes and his hot on the same side).

## The principles (from a former pro QB's breakdown)
1. **Numbers, not five one-on-ones:** protection aims for 2-on-1, 3-on-2 and 4-on-3 doubles; five one-on-ones holds
   only briefly.
2. **No one is supposed to run free through the A or B gaps:** every protection is designed to account for the four
   inside gaps, so by design a free rusher comes from outside and the QB knows where he's hot. Miscalls, blown blocks
   and stunts still let rushers through; the design just doesn't plan for it.
3. **The Mike call is the first step:** the centre names the Mike (the QB can re-declare, "Mike 52") and the QB
   points out the back's two-man read, for the back and the receivers. Everything follows from those two names.

## The design
1. **The slide size comes from the front** (Q1): count from **the first uncovered lineman** toward the slide:
   - **even front** (centre uncovered): a **three-man slide** (centre, guard, tackle), the other side man-on;
   - **odd front** (guard uncovered): a **four-man slide**;
   - **bear front** (centre and both guards covered; only a tackle uncovered): a **full slide** (poor: the back ends
     up on a defensive end) or **man (5-0)**: five one-on-ones, the tackles on the widest rushers, the back on a
     two-man read. Defences shift in and out of bear to attack this;
   - **wide-9 edges:** the tackles' vertical sets (#131), the back's chip toward the wider rusher.
   Every family is designed to account for the A and B gaps.
2. **The slide's target and its adjustments** (Q2): the slide goes to a named linebacker (the Mike call), starting
   with the first dangerous threat on that side (a defender who must cover a receiver isn't one; against a Cover 0
   look, don't slide out to a man who must cover). Then, by the QB's and centre's pre-snap:
   - **redirect:** point the slide to another number (a creeping safety becomes the target);
   - **kick it inside:** the line takes the linebackers and the back takes the defensive back (the line shouldn't
     slide out to block a DB);
   - **flip the back only:** one word to the back sends him to the other side, instead of redirecting all six;
   - **squeeze:** against A-gap pluggers, the line pinches to keep the inside gaps.
   Each scheme names these its own way (data per scheme); some schemes lack the back-only flip and lean on sight
   adjustments instead.
3. **The back's two-man read, the hot and the sight adjustment** (Q3): in six-man protection the back has **two**
   defenders (e.g. the Mike and the Sam). If **both come**, the QB is **hot to that side** (the receiver there runs
   his hot route, the QB throws quickly); if **one too many comes outside the slide side**, it's a **sight
   adjustment** to the slide side. **How hot** depends on where the extra man starts: from the line, almost no time;
   from depth (a defensive back), more. This replaces "the unabsorbed threat's side" as the built hot rule.
4. **Formation matters** (Q4): 3x1 slides to the weak side almost always (the back on the Mike and the field nickel),
   so two field blitzers are its weakness; 2x2 can be hot on both sides.
5. **Tie the protection to the concept** (Q5): the play (or the QB's check) slides **away from the first read**, so
   his eyes and his hot are on the same side; the QB prefers to be hot on one side only.
6. **Man protection (5-0)**: each lineman takes the man over him, nobody helps; quick to call, weak against twists,
   so it's mainly for bear and double-covered fronts and the quick game.
7. **The zero alert:** against a zero look (as built) the QB checks to a quick concept or Max, and the hot is called
   before the snap.
8. **Who calls it:** the centre's pre-snap (as built), the QB's pre-snap overruling and adjusting; a veteran centre
   and QB pair (chemistry) miscall less.

**What you see and control** (Q6, Rob asked how it reaches the player): the same rules, shown simply:
- **Play art:** each pass play shows its protection: the slide arrow and how many slide, the back's two men circled,
  the hot route and any sight adjustment marked (#138 carries them as play tags).
- **Before the snap in 3D** (playing QB, #112's rule display): the Mike marker the centre named, the slide arrow, the
  back's two men, and **which side you're hot** (and how hot: red for a blitzer from the line, amber from depth).
- **A protection view toggle** (Rob 2026-12-02): one button before the snap shows the whole protection as it stands
  now: **the current Mike call**, **a line from each blocker to the man or gap he's assigned** (the slide linemen to
  their gaps, the man side to their men, the back to his two), and **every defender in the box nobody is assigned to**
  (ringed as unblocked). It updates live as the defence shifts or you change the call; toggle it off for the clean
  view. Shown as the call understands the defence: if your centre misread the Mike, the view shows his (wrong) call,
  so a sharp player can spot it and fix it.
- **Your pre-snap buttons** (playing QB): re-name the Mike, flip the slide, flip only the back, kick it inside,
  squeeze, and the zero check to Max or a quick concept. Each costs play clock (#98 Q4); a call your centre and QB
  disagree with can be miscommunicated (their pre-snap, chemistry). Not playing QB, the centre and QB make these
  calls by their ratings.
- **Game plan:** a protection lean per opponent (more slides and hots, or more six- and seven-man protection), and
  "slide away from the first read" on or off.
- **After the play:** the replay and box score say why a sack happened: a miscall (wrong Mike, wrong slide), a blown
  block (the lineman lost his man), the QB held it (he was hot and didn't throw), or nobody's fault (a stunt beat a
  correct call). The commentary uses the same words (#110).
- **A short protection help page** in plain words (the Mike, the slide, the two-man read, hot and sight), the
  rulebook for players.

**Pro and college** (for reference): pro offences make these calls at the line and protect with six and seven more
often; college offences lean more on sideline-called protections, see more covered three-down fronts against spread
(man protection), and use the QB's run threat as the extra blocker. Our league plays the pro way; the college flavour
comes through schemes and the rules data.

## Soak checks
- Unblocked rushers through the A or B gaps come mostly from miscalls, blown blocks and stunts, rarely from a correct
  call.
- The hot thrown on most snaps where both of the back's men come (the built 20 % rises toward the 50–70 % target by
  the play, not a dial).
- Man protection on most snaps against bear fronts, rarely otherwise; twists beat it more than slides.
- Sacks and pressure by front within the league's range (pressure 10.3 % of rushes overall).

## Interactions
Rulebook protection (§10–13) · #131 drops and sets · #135 fronts and gap rules · #130 identifiers and alerts · #89
pre-snap (centre and QB) · #98 sight adjustments and hot routes · #129 option routes (the hot as a drawn branch) ·
#134 cut blocks · #138 plays as data (protection tags, hot and sight routes) · #139 call sheets (pressures and
overloads).

## Questions for Rob
- **Q1.** The slide size from the first uncovered lineman (three-man against even, four-man against odd, full slide or
  man against bear), each designed to account for the A and B gaps? _Recommend yes._
- **Q2.** The slide target from the Mike call, starting at the first dangerous threat, with redirect, kick-inside,
  back-only flip and squeeze adjustments, named per scheme? _Recommend yes._
- **Q3.** The back's two-man read: both come means hot to that side; one too many outside the slide means a sight
  adjustment; how hot by where the extra man starts? _Recommend yes._
- **Q4.** 3x1 slides weak; 2x2 can be hot both sides? _Recommend yes._
- **Q5.** The protection slides away from the concept's first read, so the QB's eyes and his hot match? _Recommend
  yes._
- **Q6.** What you see and control: protection in the play art, the pre-snap display (Mike, slide, the back's two, hot
  side and how hot), a protection view toggle (the current Mike call, every blocker's assignment, unblocked box
  defenders ringed, as your centre understands it), pre-snap buttons when playing QB, a game-plan protection lean, sack blame in the replay and box
  score, and a help page? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1–Q6** yes. Q5: slide away from the first read on by default (game-plan toggle), a play can override.
