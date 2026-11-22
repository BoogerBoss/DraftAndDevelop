# Defensive call variants: design (draft for Rob)

_Sim session, 2026-11-21. Status: **phases 1 and 2 built** (Cover 6 / 8; the side, Cover 3 Buzz / Sky / Cloud, Cover 0 safeties /
double A / nickel edge: rulebook sections 3 and 12); the rest is a proposal. It answers Rob's reminder (every defensive call needs
many more variants, not just Cover 1's two) and his three push-backs. The research behind it is
`reports/NFL defensive coverage review.md` (cited as "the research"); confidence marks follow it: **A** hard data,
**B** coaching sources agree, **C** our own default (a tuning knob, not a fact)._

## 1. Your three questions

**Cover 0: always a safety double blitz?** No. You're right: in the NFL Cover 0 only means *no deep help*. Every
eligible receiver is manned up and everyone left over rushes (6, sometimes 7). Who rushes changes from call to call:
both linebackers through the A gaps, a nickel off the edge, one safety, or both. The safeties often cover the tight end
or the back instead.
The sim plays only one Cover 0:
- both safeties blitz, one through the A gap and one off the edge;
- the Mike covers the back;
- the corners and nickels take the receivers.

The one variation it has is the green dog (a defender whose man stays in to block rushes too). That is a gap, and
section 4.1 fixes it.

**Cover 3: does the right-hand safety always come down?** Yes, today. The same safety (the right one, from the
offense's view) rotates down on every Cover 3, 3 Match and fire-zone snap, whatever the formation: the tight end, trips
or the wide side of the field on the left makes no difference. Disguise only changes what he shows before the snap. In
the NFL the call says which safety comes down: toward the strength of the formation (the tight end, trips or the wide
side), away from it, or to the short side. Also, in our Cover 3 the two slot defenders play the curl-flat zones and the
down safety plays the hook. That is the version coaches call **Buzz**; Sky and Cloud don't exist yet. Section 4.3.

**The Mike creeper: its own play?** No, it is a *tag* on a Cover 3 call, not a separate call:
- What happens: the Mike rushes through the B gap, and the end on that side drops into the hook zone he left. Still
  four rushers and still Cover 3 behind, but the protection sees a linebacker coming and an end dropping.
- How often: the coordinator adds it to about 10% of Cover 3 and 3 Match calls. It is half again as likely on 2nd
  down and on 3rd and 3-7, and his aggression dial scales it.

In the NFL, "creepers" (simulated pressures: four rush, but not the expected four) are a whole family that sits on
several coverages. Section 4.7 turns ours into that family.

## 2. The idea: a call is a family plus a variant plus tags

Today a call is one of 10 coverages with a few tags. The proposal keeps the 10 (+2) **families** and gives each a list
of **variants**, each a different job list for the same 11 men. On top sit the tags we have (disguise, mug, bracket,
press-bail, stunts, fronts) and two new general settings:

- **Side.** Which way the call leans: toward the strength (tight end, trips, the wide side of the field), away from
  it, or toward the best receiver. Today nothing leans (the Cover 3 safety above, the fire-zone blitz side is a coin
  flip). Spelled out:
  - *What leans.* Most calls are lopsided: one side gets something the other doesn't. That might be the extra man in
    the box, the curl-flat defender, the Cover 2 half in Cover 6, the blitzer, the free defender or the bracket.
  - *The side the call names.* **Strong** is the side with more receivers. With equal receivers it is the tight end's
    side, and with neither, the wide side of the field. **Weak** is the other side. **Field** and **boundary** are the
    wide and short sides of the field, whatever the formation. **Star** is the best receiver's side.
  - *When it's set.* Before the snap. Motion that changes the strength moves the call with it.
  - *Examples.* "Cover 3 Sky strong" against a tight end on the left: the left safety comes down to the curl-flat at 10-12
    yards, and he is the one who sets the edge on runs to that side. The right safety takes the deep middle. "Cover 3 Sky
    weak": the right safety comes down instead. The tight-end side then has one fewer man in the box, but the safety
    is waiting on the back side for cutbacks and the backside receiver. "Cover 6 field": quarters on the wide side,
    Cover 2 on the short side. "Fire zone boundary": both blitzers come from the short side, and the end on the wide side
    drops.
  - *Who picks.* The coordinator: strong by default, weak or boundary when the variant or the matchup calls for it, and
    now and then the unexpected side as a disguise.
- **Pressure package.** Who rushes and who drops, kept apart from the coverage, so one coverage can be played behind
  several pressures. That is how NFL staffs build calls: "Cover 3 behind a nickel fire zone" or "Cover 1 behind a
  creeper".

Variants are stored as *what each defender does* (the research's advice: coaching trees use the same names for
different things, e.g. Lurk vs Hole). Almost everything reuses jobs the engine already has: deep third, deep half,
quarter reads, curl-flat, hook, robber, man, blitz, bracket. The new engine work is short and listed per family.

## 3. What is built today

| Family | Variants we play | Base share of calls* |
|---|---|---|
| Cover 0 | 1: both safeties blitz | 4% |
| Cover 1 | Robber, Rat; robber blitz tag; bracket tag | 21% |
| 2-Man | 1; bracket tag | 3% |
| Cover 2 | 1 | 8% |
| Tampa 2 | 1 | 4% |
| Cover 3 | 1 (Buzz-style, always the right safety down); creeper tag; press-bail tag | 18% |
| Cover 3 Match | 1 (longer carries) | 8% |
| Quarters | 1 (MOD: the corner stays on #1 while he's vertical) | 15% |
| Palms | 1 (2-Read) | 8% |
| Fire zone | 1: the Mike through the A gap, the weak safety drops to the hook, Cover 3 behind | 11% |
| Cover 6 / 8, Cover 9, drop-8, prevent | **none** | - |

\* Before situation, personnel, run threat and the coordinator's dials shift it.

Across all calls: disguise (30% of single-high calls show two-high, half that the other way), single and double mug,
the zone exchange, Tex / ET / twist stunts, slants, six fronts, green dog, rubs (each man defender goes over or under).

## 4. Proposed variants, family by family

Each line: what changes, when a coordinator calls it, and what it gives up. **New** = engine work beyond a new job
list.

### 4.1 Cover 0 (no deep help, all man)

| Variant | Who rushes | When | Gives up |
|---|---|---|---|
| **0 Safeties** (today's) | Both safeties, A gap + edge | 3rd and short, goal line | Quick throws to the slot |
| **0 Double A** | Both linebackers in the A gaps (often from a double mug), safeties cover the TE / back | 3rd and medium, against a weak centre | Back's routes against a safety |
| **0 Nickel edge** | Nickel off the edge plus a linebacker | Against a weak tackle or a slow-reading back | The slot (a safety takes him) |
| ~~0 All-out (7)~~ | Dropped when built: see below | | |

**Built (phase 1):** Safeties, Double A and Nickel edge, chosen by the matchup (a weak centre draws double A, a weak
tackle the nickel edge at him). **All-out was dropped:** the sim's man on the back already rushes the moment the
back stays in and covers him if he releases (the hug), so every Cover 0 is the seven-man all-out against a
blocking back. A separate call with the Mike walked up to the line only tipped it (sacks 5.5% against 35%).

### 4.2 Cover 1 (one deep safety, man under, one free defender)

Robber and Rat are built. The research lists the rest by where the free man comes from:

| Variant | The free defender | When | Gives up |
|---|---|---|---|
| Robber (built) | Box safety at 9 yd, reads crossers | Base | Rubs away from him, outside isolation |
| Rat (built) | Linebacker at 6 yd; safety takes the TE / back | Star tight end | Deeper crossers |
| **Hole** | The *strong-side* safety in the hole, linebackers in man | Strength-side crossers | Back against a linebacker |
| **Lurk** | Two linebackers "lever" the back: whoever he doesn't release to is free | Backs who run routes | A tight end against a linebacker |
| **Cross** | Robber at the first-down marker, carrying deep crossers | 3rd and 7+ | Short crossers |
| **Double** (built as a bracket tag) | Safety doubles the star; the other safety rotates to the middle | Star receiver | Everyone else one on one |
| **Double Robber** | Drop 8: a linebacker plays deep middle, both safeties sit on the seams | 3rd and long | The run, quick game |
| **Spy** | Free man shadows a running QB | Mobile QB | No help on crossers |
| **Bandit / Belly** | Two edges read the back: one takes him, the other rushes (5-man) | Pressure down | The free defender |

**New:** the lever / Lurk read (two defenders sharing the back by his release side), a spy job.

### 4.3 Cover 3 (three deep, four under), the biggest family (NFL ~30-34% of dropbacks)

| Variant | Who takes the curl-flat (and force) on the rotated side | When | Gives up |
|---|---|---|---|
| **Sky** | The rotated safety drops to the curl-flat at 10-12 yd | Base vs 11 | Seam on the safety's side |
| **Buzz** (today's, fixed) | Safety drops to the hook, the linebacker / slot bumps out to curl-flat | Base vs spread | Flat if the backer is slow out |
| **Cloud** | The corner squats in the flat, the safety rolls over him to the deep third | Against a hitch / smash team, run force by the corner | The honey hole behind the corner |
| **Match (Rip / Liz)** (today's 3 Match, no side) | Pattern-matching Cover 3, rotation away from the nickel | Base | Crossers against the carries |
| **Cover 3 Seam** | Hook players carry the seams to 15 yd | Four verticals team | Underneath middle |
| **Cover 9 / trips checks** | Match-3 adjusted against trips and quads | 3x1 sets | Rules not in the research: **needs a research pass first** |

**New:** the **side** setting for every Cover 3 (toward strength, away, field, boundary, toward the run threat). It also
fixes the run fit: today the down safety is on the right even when the offense runs left at the tight end.

### 4.4 Cover 2 and Tampa 2

| Variant | Change | When | Gives up |
|---|---|---|---|
| Cover 2 (built) | Corners hard in the flats, two deep halves | 2nd and long | Honey hole, deep middle |
| Tampa 2 (built) | Mike runs the deep middle | 3rd and long | Draws, seams outside the Mike |
| **Cover 2 Sink** | Corners sink under the outside receivers instead of squatting | Against smash and corner routes | Flats |
| **Cover 2 Invert** | Safeties drop down to the flats, corners bail to the deep halves (a disguise) | Mixed with Cover 2 | Corners need the speed |

Sink and Invert are standard coaching names but aren't in the research (**C**). A short source check comes before we build them.

### 4.5 2-Man

| Variant | Change | When |
|---|---|---|
| 2-Man (built), bracket tag (built) | Trail technique under two halves | 3rd and 7+ |
| **2-Man Spy** | Three-man rush; the extra linebacker spies the QB | Mobile QB, 3rd and long |
| **2-Man Lock** | The corners press and lock (no trail) and one safety leans to the star's side | Star receiver outside |

### 4.6 Quarters family and split field (Quarters ~14-16%, Cover 6 ~8%)

| Variant | Corner | Safety | When |
|---|---|---|---|
| MOD (built) | Man on #1 while vertical | Reads #2 | Base two-high |
| Palms / 2-Read (built) | Reads #2: vertical → deep quarter, short → jumps it | Reads #2 | Against smash, out routes |
| **MEG** | Man on #1 everywhere | #2 vertical → man, short → double #1 | Lock corners, star #1 |
| **Clamp** | MOD unless #2 goes out early | As 2-Read | Variant of Palms |
| **Switch** | Deep half if #2 runs an out | Jumps #2's out | Out-breaking #2 |
| **3x1 checks** | The backside corner alone; the backside safety helps on the third receiver | | Trips |
| **Cover 6** | Quarters toward the strength, Cover 2 to the other side | | Split field: most-used missing call |
| **Cover 8** | Flipped: Cover 2 toward the strength, quarters to the other side | | Fangio pairing |

**New:** a split-field call (each half gets its own family). That is the main new engine piece in this design, and it
is what lets a defence show one two-high shell and play Cover 3 rotation, Cover 6 or Quarters out of it, the research's
"two-high revolution".

### 4.7 Pressure packages (five rush) and simulated pressures (four rush, unexpected four)

Kept apart from the coverage, so each can sit on Cover 3, Cover 1 or Cover 0:

| Package | Rushers | Droppers | Built? |
|---|---|---|---|
| Mike A-gap fire zone | Mike | Weak safety to the hook | Built (the only one) |
| **Field / boundary fire zone** | Two from one side (Will + nickel, or Sam + safety) | End on the other side drops | No |
| **Corner fire zone (cat)** | A corner off the edge | Safety rolls to his third | No |
| **Safety fire zone** | A safety down the middle or off the edge | Linebacker to the hook | No |
| **Double A fire zone** | Both linebackers in the A gaps | Both ends drop (seam-flat) | No |
| Mike creeper | Mike (B gap) | End to the hook | Built (Cover 3 tag) |
| Zone exchange | The defender behind the edge | The edge | Built |
| **Nickel / safety creeper** | Nickel or safety | An end or tackle | No |
| **Mug creepers** | One or two of the mugged linebackers come, the rest drop | Ends / tackle drop | Half built (the mug look exists) |

**New:** a tackle dropping into coverage (today only ends and outside linebackers drop), and fire zones on the run
(early-down run blitzes, ~25% of early downs in 2023, **B**).

### 4.8 Drop-8, prevent and personnel shells

| Call | What | When |
|---|---|---|
| **Drop-8** | Three rush; eight drop into Cover 3 or Quarters with two hook players | 3rd and 15+ |
| **Prevent** | Three or four deep, everyone else soft at the sticks | End of half, protecting a lead |
| **Dime shells** | Two-high and drop-8 calls from dime | 3rd and long (dime ~10% of snaps, **A**) |

### 4.9 Man tools across every man call

- **Banjo / in-out** against bunches and stacks: two defenders on two receivers swap by release (**B**). Today each
  one chases his own man through the bunch.
- **Switch** on crossers: the "C" option in `docs/coverage-next.md`, still unbuilt.
- **Hug** rule (4.1) for every defender whose man blocks.

## 5. How the coordinator picks

1. **Family**, as today: the NFL mix shifted by situation, personnel, run threat and the dials. Cover 6 and drop-8 join
   it.
2. **Variant**, the way Cover 1's Robber and Rat already work: a base share per variant, shifted by the matchup (a
   star TE → Rat, a star #1 → MEG or Double, a running QB → Spy, a strong run game → Sky / Cloud with the force toward
   the run) and by the coordinator's play calling (a better caller leans harder on the matchup).
3. **Side**: toward the strength by default, away from it or to the boundary as the variant says, and sometimes the
   other way as a disguise.
4. **Pressure package**: from the aggression dial and the protection he sees (a weak centre draws A-gap pressure).

No new coordinator dial (Rob 2026-11-21: keep today's dials for now). A scheme-family dial (single-high, two-high
match or pressure; the research's team spread: blitz 16-40%, man 15-40%, quarters family 15-40%, **C**) stays a later
option. Everything the coordinator uses is
something a real coordinator knows before the snap (the hidden-adjustment rule, decision 19).

## 6. Build order

| Phase | What | Why first |
|---|---|---|
| 1 (**built**) | The side setting; Cover 3 Sky, Buzz, Cloud; Cover 0 rush variants | Most-used call; fixes the always-right safety and the always-safety Cover 0 you flagged |
| 2 (**built**) | Split field: Cover 6 and Cover 8 | ~8% of NFL dropbacks and we had none |
| 3 | Quarters MEG, Clamp, Switch; 3x1 checks | Quarters is ~15% and rising |
| 4 | Cover 1 Hole, Lurk, Cross, Double Robber, Spy, Bandit; 2-Man Spy and Lock | Builds on Robber / Rat |
| 5 | Pressure packages and creepers as a separate layer; run blitzes | Needs phase 1's side setting |
| 6 | Drop-8, prevent, dime shells; banjo, switch | Situational and bunch work |
| Later | Cover 9 / trips match, Cover 2 Sink and Invert | Need a research pass first |

Each phase gets the usual: tests per variant (who takes whom, a replay check), its rulebook entry, a full-game tuning run,
and the impact-grid probe for the positions it touches. The position values can move (a safety or nickel who plays
more jobs is worth more).

## 7. What we tune against

| Measure | NFL target | Source |
|---|---|---|
| Coverage played (2024) | Cover 3 30-34%, Cover 1 ~21%, Quarters 14-16%, Cover 2 11-15%, Cover 6 ~8%, Cover 0 ~4% | **A** (TruMedia, Fantasy Points) |
| Man share | 23-27% | **B** |
| Five or more rushers | 25-32% of passes | **B** |
| Two-high *shown* before the snap / *played* after | 55-63% / 33-35% | **A/B** (the gap is disguise) |
| Eight in the box | ~22% of carries | **A/B** |
| Yards a carry by box | 5 men 5.6, 6 men 4.8, 8 men 3.9 | **B** |
| How much a coverage changes the result | Little: EPA by coverage within about ±0.08 | **A** |

The last row matters most. The research is clear that coverage changes *where* the ball goes (depth of target, deep
share, which routes come open), not *whether* the offense succeeds. So each variant is judged by the hole it leaves and
the concept that beats it (the research's concept-versus-coverage table, e.g. smash beats Cover 2 but dies against
Cloud and Quarters). It is not judged by whether it makes the defence better overall.

## 8. Questions for you

1. **Order:** start with phase 1 (Cover 3 sides and Cover 0 rushers) as above, or with Cover 6 (phase 2) first? _Open._
2. **Scheme family dial:** **Rob 2026-11-21: keep today's coordinator dials for now.** No scheme-family dial. The
   variant choice uses the existing dials (aggression, man lean, disguise, bracket, play calling) and the matchup.
3. **Names in the play-by-play:** **Rob 2026-11-21: NFL names**, e.g. "Cover 3 Cloud, field", "Cover 6", "Cover 1
   Lurk", "fire zone, boundary".
