# 13 — Deep pass, area 4: play-action, pass protection and pressure (2026-11-17)

Implementation-ready rules for the play sim. Written against `docs/rulebook.md` (sections 1, 2, 10, 12, 14,
16, 17, 20), `sim/src/passplay.cpp` (`protection`, `pick_up`, `line_inputs`, `check_rush`, `qb_ai`),
`sim/src/drill.cpp` (`RushPair`) and the tuning files `docs/tuning-eleven.txt` and `docs/tuning-passrush.txt`.
Broad notes used: 03 (section 5 play-action, 7.1 hot and sight, 8 protection), 05 (3.3 stunts, 5.5-5.6),
06 (5 pressure, 10.3), 09 (4 play-action, 6 and 9.4 protection vs pressure).

Conventions are the rulebook's: x = yards downfield from the line of scrimmage (negative = backfield), y =
yards across, + = the offense's left; times in seconds from the snap (60 ticks = 1 s); ratings 0-100 and
"r" = rating / 100. "Lean side" `s` = the defense's lean (+1 left, -1 right; rulebook 1). Sources are
marked *R* (research, named), *T* (a sim choice to tune) or *E* (estimate, no public number found).

---

## 0. Summary

1. **The sim today is already a protection.** Four linemen are fixed man-on-man to the four rushers (LT-DE,
   LG-DT, RG-DT, RT-DE), the centre is a free helper who picks up the first inside blitzer, and the back
   checks for 0.3-0.9 s. That is a five-man "jet" protection with the back as a check-release. It already
   hits the base targets (pressure 30.1%, sacks 6.4%, median time to pressure 2.60 s on the coverage mix).
   **Rule 1 of this file: everything added must keep the base four-man rush at those numbers**; new
   pressure comes from *counting* problems (stunts, sims, overloads), not from stronger rushers.
2. **Protection = a count plus a declaration.** Before the snap the centre names the "Mike" (the off-ball
   defender the line owns), picks a slide direction, and the QB knows how many rushers the protection can
   absorb. After the snap each blocker plays one of two responsibilities: **zone** (a gap; take whoever
   enters it, inside first) or **man** (a named defender; if he drops, look for work). The back has an
   ordered **scan list**. Anyone left over is the QB's: **hot**.
3. **Pressure packages are rusher sets and droppers in the sim's defender slots** (DE/DT/DT/DE + D0-D6).
   Free rushers are never rolled; they emerge from protection rules meeting a rusher set: slide away from
   a fire zone and the edge blitzer is free; man protection against a creeper leaves a tackle blocking air
   while the back travels to the edge.
4. **Stunts are a timed lane exchange** (penetrator at the snap, looper after 0.25-0.40 s) and an **OL
   pass-off roll** that is easy for zone blockers (base 0.80) and hard for man blockers (base 0.50),
   modified by anticipation, unit cohesion, the looper's get-off and whether the penetrator knocked his
   blocker "off level".
5. **Play-action is a bite model**: each reading defender runs his existing run fill for
   `T_bite = bite × T_max(role)` and then resumes his pass job from wherever he got to. `bite = fake
   quality × run expectancy × role weight × (1 − 0.85 × play recognition) × aggression factor`, with noise.
   Run expectancy is situational (down and distance), not the offense's run volume (research: bite does
   not fade with PA use). Under centre sells better than gun; the QB's back is turned during an
   under-centre fake (no hot, no pressure reaction). Boot / naked hinge on one defender: the backside edge.
6. **Build order:** half-slide protection + Mike ID against today's four-man rush and existing blitzes →
   dynamic pickups and hot count → one stunt (Tex) → one creeper (Mike creeper with a DE drop) → the rest
   of the pressure menu → chip / TE / 7-man → play-action (gun first) → boot / naked → call-sheet rates.

---

## 1. What exists today (the anchor)

| Piece | As built (rulebook / code) | Kept / changed |
|---|---|---|
| Line spots | OL x −0.7, y 3.1 / 1.5 / 0 / −1.5 / −3.1; DL x 0.8, y ±4.3 (DE), ±0.9 (DT) | kept; fronts (area 2) will move the DL |
| Rush pairs | `RushPair` per DL, fixed blocker: LT→DE L, LG→DT L, RG→DT R, RT→DE R (`blocker_of = {0,1,3,4}`) | becomes **dynamic**: pairs are created by the protection when a blocker takes a rusher (section 4.6) |
| Centre | helps vs the closer DT; picks the first inside blitzer (\|y\| < 3.5, x < 3) after 6 + 12 × (1 − anticipation) ticks | becomes the slide's anchor / BOB "Mike" blocker |
| Back | checks 0.3 s; 0.3-0.9 s stays for a blitzer the centre can't take | becomes the scan list per protection |
| Hot | after 0.45 s, free blitzer within 5 yd → throw to the best window over 1.2 − 0.5 × decisions m | kept as the *reactive* hot; a *pre-snap* hot count is added (5.2) |
| Pressure / sack | any rusher within 2 yd = pressure; unblocked rusher within arm's reach (radii + 0.6 m) = sack | kept |
| Rush moves | bull, swim, spin, long arm; blocker reads after (0.34 − 0.2 × anticipation) s, counters by technique | kept; new ratings map onto it (section 6) |
| Calibration | pressure 30.1%, sacks 6.4%, sack / pressure 21%, median TTP 2.60 s, holding 3.4% | the regression target for every build step |
| Packages | Fire zone (Mike A gap), Cover 0 (D5 A gap, D6 edge, + green dog), Cover 1 robber blitz | kept as named packages in the new menu |
| Weak spots | Cover 0: 66.7% of snaps have an unblocked rusher; no DL ever drops; no stunts; no slide; no play-action | addressed below |

---

## 2. Names this area owns (shared vocabulary)

### 2.1 Protections (`enum class Protection`)

| Name | Blockers | One line |
|---|---|---|
| `Jet` | 5 (OL) | five-man man / BOB; the centre takes the Mike; QB hot for any 6th |
| `HalfSlideL` / `HalfSlideR` | 5 + RB | C + G + T zone to the slide side; G + T man on the other side; RB scans the man side ("scat") |
| `SlideL` / `SlideR` | 5 + RB | all five zone one way; RB takes the first rusher outside the backside tackle |
| `BOB` | 5 + RB | OL on the down linemen, centre on the Mike, RB on the next LB inside-out either side |
| `Seven` | 5 + TE + RB | half slide + TE on the man-side edge (or extends the slide); RB scans |
| `Max` | 5 + TE + RB + FB/TE2 | Seven + a second back; both backs double-read the two LBs; two routes |
| `JetEmpty` | 5 | Jet from empty: the QB owns everything past five |
| PA: `ZoneAction` | 6-7 | run-action steps playside; backside tackle hinges; RB fakes then fills the backside |
| PA: `Turnback` | 6-8 | the line slides away from the fake; RB fakes then takes the fake-side edge (shot plays) |
| PA: `Boot` | 6 | zone action toward the fake, backside guard (or TE) pulls to kick out the boot-side edge |
| PA: `Naked` | 5-6 | zone action toward the fake, boot-side edge left unblocked; QB reads him |

Tags on any protection: `Chip` (RB or TE chips the edge before releasing), `CheckRelease` (default for the
back), `Scan` (back stays longer: release decision at 0.9 s instead of 0.6 s).

### 2.2 Stunts (`enum class Stunt`)

| Name | Penetrator | Looper |
|---|---|---|
| `Tex` (T-E) | DT crashes outside into the tackle's inside shoulder | DE loops inside to the B / A gap |
| `Ex` (E-T) | DE crashes inside through the B gap | DT loops outside to the C gap |
| `Twist` (T-T) | one DT crashes across the centre to the far A gap | the other DT loops behind to the near A / B gap |
| `Nascar` (E-E) | later: sub-package stand-up rushers cross | |
| `Wrap` (3-man) | later | |

### 2.3 Pressure packages (`enum class Pressure`, a tag on the coverage call)

`FireMike` (exists as `FireZone`), `FireEdge` (nickel edge, DE drop), `CreeperMike` (Mike rush, DE drop),
`RatCreeper` (DT drop to the rat), `NickelSim` (nickel edge, DE drop, four rush), `MugZero`, `MugFire`,
`MugBail`, `Overload5`, `TwoHighFire`, `Zero` (exists as `Cover0`), `RobberBlitz` (exists). Section 8.

---

## 3. Interfaces

### 3.1 Needs from other areas

| From | What | Used for | Fallback until it exists |
|---|---|---|---|
| Area 1 | Offensive formation spots: TE inline (x −0.7, y ±4.7), wing (−1.5, ±5.5), FB (−4, 0), QB under centre (−1, 0), pistol QB (−4, 0) with RB (−7, 0) | TE / FB protection, under-centre play-action | today's 2x2 gun, no TE |
| Area 1 | Defensive pre-snap spots after strength / alignment rules; walk-ups (overhang on the line) | the centre's count and Mike ID | rulebook 3 spots |
| Area 1 | Offensive personnel, strength call | run expectancy (play-action), slide default | lean |
| Area 2 | Front: each DL's technique (y) and gap; gap centres A ±0.75, B ±2.3, C ±3.9, D ±5.5 | zone gaps, stunt lanes, creeper vacated gap | today's even front |
| Area 2 | Run-fit role per defender (force, alley, cutback, box, contain / boot player) | which role weight a defender bites with, who reads boot | rulebook 17 "box" set |
| Area 2 | Run blocking steps for each run concept (zone step direction, puller) | the play-action's OL action and the fake's look | inside / outside zone from `run_book()` |
| Area 2 | DL ratings in use: get_off, anchor | stunt timing, bull-rush counter | defaults 70 |
| Area 3 | Route count per concept, drop / read timing (`read_at`), the "sight" route shape and who has it | protection size, hot receiver, PA set time | `PassConcept` |
| Area 3 | Play-action concepts (boot flood, yankee, deep over, leak) and their read | PA plays | gun PA on existing concepts |

### 3.2 Gives to other areas

| To | What |
|---|---|
| Area 3 (QB) | `ProtectionState`: blockers, declared Mike, slide side, **hot side and hot receiver** (or none), the list of unaccounted threats with their **free-rusher ETA** (section 5.3); `pa_set_time` and `qb_blind_until` (under-centre fake) |
| Area 3 (receivers) | sight-adjust trigger: "your key rushed" (5.4) |
| Area 2 (fronts / run) | which DL drop on a pressure (and their landmarks); stunt lanes so a run against a stunt treats the penetrator as slanted and the looper 0.3 s late; each defender's bite state on play-action |
| Coverage (`coverage.cpp`) | a dropped DL as a zone defender with a `Job` and landmark (8.2); a mug bailing to a hook |
| Call sheet (`game.cpp`) | package and stunt weights by situation and coordinator dial (section 10) |
| Tuning output | the log fields in 11.3 |

---

## 4. Protection rules

### 4.1 Data

```
struct ProtectionCall {
    Protection kind;
    int  slide = 0;            // +1 left, -1 right, 0 none (Jet / BOB)
    int  mike = -1;            // defender slot the line owns ("Mike"), -1 none
    std::array<Resp, 8> resp;  // per blocker: LT LG C RG RT, TE, RB, FB
    int  hot_side = 0;         // side of the unaccounted threat(s), 0 none
    int  hot_receiver = -1;
    bool chip = false;
};
struct Resp { enum Kind { Zone, Man, Scan, Release, Chip } kind; Scalar gap_y; int man; std::array<int,4> scan; };
```

### 4.2 Threats, counting and the Mike (pre-snap)

Done once, on the **shown** alignment (after disguise, rulebook 3), before the snap. Uses only what the
offense can see (same principle as decision 19 for the defense).

1. **Potential rushers** (`P`): every defender with x ≤ 1.5 yd (on the line: DL, walk-ups), plus every
   off-ball defender with x ≤ 6 yd and \|y\| ≤ 6 yd (box), plus any defender within 2 yd of the line and
   outside 6 yd laterally (a walked-up edge / nickel) *E, T*.
2. **Down count** `D` = defenders on the line inside the widest blocker + 1.5 yd (y ±4.6 without a TE,
   ±6.2 with one).
3. **The line's off-ball count** = 5 − D (never below 0). With four down that is one: **the Mike**. With three
   down (odd / mint looks) the line owns two (the Mike and the next one to the slide side). With five down
   (bear, a walked-up edge) the line owns nobody off the ball ("zero Mike"): the back scans all LBs.
4. **Mike pick:** among off-ball potential rushers, the lowest score of
   `|y| + 0.3 × depth − 1.0 × (on the side with more potential rushers)`. Ties: toward the side with more
   down linemen outside the guards, then the field side (later), then the defense's shown safety rotation
   side; never the true lean (the offense can't see it).
5. **Slide direction** (half slide, slide): to the side whose potential-rusher count exceeds what that side
   could absorb with man blocks. Practically: count threats per side (`T_L`, `T_R`, the Mike counted on his
   own side, y = 0 counts to the Mike's side). Slide toward the larger count; tie → toward the Mike's side.
   The man side then has its two down linemen (or fewer) for G and T, and the back's scan for the rest.
6. **Capacity and the hot count:** `B` = blockers in the protection. `U = P − B` threats are unaccounted.
   Mark the unaccounted ones as those the rules below leave without a blocker (usually the widest on the
   slide side for a slide, or the second off-ball threat on the man side). If U ≥ 1 the protection is
   **"hot"** to the side of the first unaccounted threat (section 5).
7. **Declaration errors** (*T*; ratings from the design draft: C "pre-snap" = protection calls):
   - Chance the declared Mike or slide is not the rule's choice:
     `p_err = 0.30 × (1 − presnap_C) × look`, where look = 0.5 vs four down + one off-ball LB, 1.0 base,
     1.5 vs a mug, an overload walk-up or a late rotation (any shown-look change in the last 1.5 s).
     At presnap 75: 3.8% / 7.5% / 11%.
   - An error picks the next-best Mike (next lowest score) or flips the slide.
   - **QB override:** if the QB's pre-snap rating beats the centre's, roll again with the QB's; the QB's
     call stands if his roll is clean.
   - Until the pre-snap rating exists use C anticipation for `presnap_C`.

### 4.3 Responsibilities per protection (the man / zone / scan table)

Indices: LT, LG, C, RG, RT. "Slide side" = s_p (the slide direction). Gap y-centres from area 2
(A ±0.75, B ±2.3, C ±3.9, D ±5.5).

| Protection | Slide side OL | Man side OL | Centre | RB | TE (if in) |
|---|---|---|---|---|---|
| `Jet` | — | all four: man on the down lineman over / inside them (T on the end man, G on the next) | man on the Mike (or the uncovered down lineman with five down) | release (route) | release |
| `HalfSlide` | G zone the B gap, T zone the C gap (toward s_p) | G man on the man-side DT, T man on the man-side DE | zone the slide-side A gap | scan the man side inside-out: man-side off-ball threats by \|y\| (A, B, then C / D), then release | man side: man on the end man on the line outside the T; slide side: zone the D gap |
| `Slide` | all four zone their slide-side gap | — | zone the slide-side A gap | backside edge: first rusher outside the backside T (C / D gap), then scan inside | backside: man on the end man (the RB then scans inside) |
| `BOB` | — | four man on down linemen | man on the Mike | scan **both** sides inside-out, closest to the QB first | man on the end man |
| `Seven` | half slide | half slide | half slide | scan the man side | man side edge (man) |
| `Max` | half slide | half slide | half slide | RB scans the Mike's side LB, FB / TE2 the other LB (double read: "first from your side") | edge |
| `JetEmpty` | as Jet | | | (no back) | |

**Zone rule** (a blocker owning gap g on the slide side): from the snap he steps toward s_p and owns the
rusher who **enters g first**, read with his lag (3 + 9 × (1 − anticipation) ticks, as `RushPair`). Priority
when two arrive: the inside one (closer to the centre), because inside pressure reaches the QB sooner.
- **Empty gap:** if nobody shows in g by 0.4 s, he helps the next blocker *away* from the slide (inside
  help: he sits on the inside shoulder of that block, the existing centre-help behaviour), and picks up any
  late rusher entering g or the adjacent inside gap ("looking for work").
- **The slide-side edge:** a rusher outside the end of the slide (D gap with no TE) is **unaccounted** for
  the slide (that is why slides go *toward* the threat) unless the outermost zone blocker's gap is empty at
  0.35 s, in which case he **widens** to the widest rusher (the zone "roll").

**Man rule** (a blocker owning defender d): he sets on d (today's `blocker_input` with d). If d **drops**
(x increasing past 1.5 yd, or moving away from the QB at over 1.5 m/s for 6 ticks), he becomes free:
help inside first (nearest engaged neighbour), and pick up any unblocked rusher passing within 1.5 yd of
him, after his lag + 6 ticks (*T*: man blockers are late to new work; zone blockers are not).

**Scan rule** (the back): an ordered list of defender slots built at the declaration (man-side threats
inside-out; for BOB, all off-ball threats sorted by distance to the QB). Each tick from 0.15 s he looks
(with his lag, 3 + 10 × (1 − anticipation) ticks) for the first scan defender that **declares rush**:
x < 1.5 yd and moving toward the line faster than 2 m/s, or already past the line. He takes the first one
and stays. If none by the release time (0.6 s check-release, 0.9 s `Scan`) he runs his route, which starts
from wherever he is (late by that much). After 0.9 s he no longer stays for a blitzer (today's rule).

**Who's responsible for what (rule of thumb to test against):** OL = all down linemen + the Mike (+ the
next LB with three down); RB = the first off-ball threat from his side (man side) inside-out; QB = anyone
beyond (hot).

### 4.4 Chip, check-release, TE

| Action | Rule | Numbers |
|---|---|---|
| **Check-release** (default back) | scan list until 0.6 s, then route | release 0.6 s *T* (today 0.3-0.9 s) |
| **Scan** (6-man protection called) | scan list until 0.9 s | 0.9 s |
| **Chip** (RB or TE) | at the snap he aims at the edge rusher's outside hip (DE + (−0.5, 0.6 × side) yd). Contact within 1.2 m before 0.7 s = a chip: an impulse on the rusher toward his inside (1500 N for 6 ticks, like the stagger) and +12 ticks on the rusher's move cooldown. Then route, starting at 0.7-0.9 s. If his scan defender declares rush first, he blocks him instead (chip is a release tag, protection first) | edge pressure on the chipped side −25 to −35% *E*; route late 0.3-0.4 s |
| **TE in protection** | man on the end man outside the tackle; if none on the line, check-release on the first off-ball threat outside the tackle within 0.5 s; then route. Ratings as a blocker: pass-block power / technique / footwork (area 1 roles) | TE vs DE wins much less than a tackle: target TE vs average edge rusher win 45-55% in 2.5 s *E* |
| **Back as a blocker** | today's ratings (strength = break tackle − 20, technique = anticipation − 20, at least 30) until a "pass block" rating exists for backs | back vs LB is roughly even; back vs DL loses ~70% *E* |

### 4.5 Protection call (offense side)

The play call carries a protection. Default by concept (area 3 decides route count):

| Concept type | Default protection | Back |
|---|---|---|
| Quick game (read_at ≤ 1.0 s), 5 routes | `Jet` | route |
| Dropback, back has a route | `HalfSlide` toward the declared Mike, back on check-release | check-release |
| Dropback, 4 routes | `HalfSlide` + `Scan` | stays if threat, else late route |
| Shot / 3-route play-action | `Seven` or `Turnback` | stays |
| Two-route max (yankee) | `Max` | stays |

- **Five-man share target:** the back (and TE) released without blocking on 70%+ of dropbacks (PFF:
  every season since 2018). Most of that comes from check-releases where nobody came, so it is a
  *result*, not a call weight. Log it.
- **Situational tilts** (*T*): opponent's blitz rate ≥ 35% → 6-man calls ×1.5; 3rd and 7+ → `Scan` tag
  ×1.5; an elite edge (pass-rush overall ≥ 85) → `Chip` toward him ×2 and `Slide` toward him ×1.5.
- A coordinator data field `protectionPref` {jet, halfSlide, slide, bob, seven, max} weights (03 section 13.2).

### 4.6 Building the pairs (code shape)

- Replace the fixed `blocker_of` pairing with a **pool**: `RushPair` objects are created when a blocker
  takes a rusher (zone entry, man set, scan pickup) and retired when he lets go (stunt exchange, drop,
  throw). A blocker holds at most one active pair; a rusher may be in two only as a **double** (the
  helper sits on his inside shoulder; *later*: a "double team" split roll with the DL's double-teams rating).
- Today's man setup is the same as `Jet` with the centre's Mike = the first inside blitzer: building Jet
  first must reproduce today's numbers exactly (a regression test on the seed list).
- A late pickup (the blocker arrives after the rusher has passed his shoulder line) starts the pair with
  the rusher winning the first hand fight: `edge −0.3` in `engage()` (*T*; matches 05 section 5.6).

---

## 5. Hot, sight and free-rusher timing

### 5.1 Who is hot

| Situation | Hot receiver | Source |
|---|---|---|
| U ≥ 1 pre-snap, threat is a defender over a receiver (nickel, apex, corner on the line) | the receiver that defender aligned over (his defender is the rusher: the man-side #2 usually) | *R* 03 7.1 |
| U ≥ 1, threat is an off-ball LB / safety in the box | the designated sight receiver to that side (#2; the back in empty) | *R* |
| Two unaccounted threats on opposite sides | the side of the threat with the lower ETA (5.3) | *T* |
| Man defender whose man is the back, back blocks | green dog: he becomes a threat after the snap (U grows) | today |

### 5.2 Pre-snap hot (new) and reactive hot (today)

- **Pre-snap:** if the declaration says U ≥ 1, the QB knows the hot side with chance
  `0.55 + 0.4 × decisions` (*T*; later his pre-snap rating). If he knows it, the hot receiver's **sight
  route** (area 3: a 5-6 yd quick in / slant or seam read) is live, and the QB's first read becomes the hot
  receiver **when the threat declares rush** (crosses x < 0.5 yd) and is not picked up within 0.25 s.
- **Throw rule (pre-snap hot):** as today's hot throw, but allowed from 0.35 s and with the window bar
  0.9 − 0.4 × decisions m, chance 0.3 + 0.4 × decisions per tick (*T*: he expected it).
- **Reactive hot** (today, rulebook 10) stays for when he didn't see it coming.
- **Sight conversion (receiver):** a receiver whose key (the defender over him, or his man) rushes converts
  to his sight route if he reads it: chance `0.5 + 0.45 × anticipation`, after his lag + 6 ticks, only
  before 0.6 s and while he is shallower than 5 yd. A QB who expects the hot but a receiver who didn't
  convert (or the reverse) is a miscommunication: the QB throws the sight spot anyway with chance
  0.5 × (1 − decisions); the catch-point mismatch is a likely incompletion / interception (area 3 owns the
  throw).
- **The dropped lineman closes the hot window:** a dropped DL (8.2) aims for the hot window; that is the
  point of a creeper. No special rule: he is a zone defender who sits in it.

### 5.3 Free-rusher ETA (for the QB and for tuning)

Straight-line ETA for an unblocked rusher, QB at (−7, 0), LB / DB speed rating 75 (top speed about
7.5 m/s, about 1 s to get there) plus 0.1 s snap reaction (*E*, computed):

| Rusher start (x, y) | Path | Distance | ETA (sack range) | Throw must start by |
|---|---|---|---|---|
| Mug (1.5, ±1) | A gap → QB | 8.8 yd | about 1.6 s | 1.35 s |
| Mike (5, 0) | A gap → QB | 12.1 yd | about 2.0 s | 1.75 s |
| Cover 0 safety (4.5, 2) | A gap → QB | 11.6 yd | about 1.95 s | 1.7 s |
| Nickel walk-up (2, 5.5) | D gap → QB | 10.1 yd | about 1.75 s | 1.5 s |
| Nickel off (4, 6) | D gap → QB | 12.9 yd | about 2.1 s | 1.85 s |
| Unblocked DE (0.8, 4.3) (naked, missed pickup) | arc → QB | 9.0 yd | about 1.6 s | 1.35 s |

`ProtectionState::free_eta[i]` = distance along the path / (seen speed, floored at 5 m/s), recomputed each
tick. The QB's pre-snap hot and the AI's "get it out" both use it. A throw takes 0.25 s to come out
(rulebook 14).

---

## 6. One-on-one pass rush and pass protection: resolution inputs

The sim resolves pass rush physically (`RushPair`: physics + rolls, HANDOFF decision 20). This section
maps the agreed ratings (`docs/design/02-people.md`) onto that machinery, so the model stays and gains
inputs. Nothing here replaces a working part.

### 6.1 Rating map

| Phase | Rusher input (new rating → field) | Blocker input | Effect in `RushPair` (as built → proposed) |
|---|---|---|---|
| **Get-off** | get-off (new) | — | first movement delayed `0.18 − 0.14 × get_off` s after the snap (elite 0.05, poor 0.18) *E*; a stunt looper's wait shortens (section 7) |
| **Set** | — | pass-block footwork → `footwork` | kick-slide speed ×(0.85 + 0.3 × footwork); his set spot is today's "between rusher and QB, an arm's length off" |
| **Arc / bend** | speed rush (incl. bend) → `speed` and edge turn rate | footwork | edge arc target (`outside × 1.3`) unchanged; speed rush raises turn rate at the top ×(0.8 + 0.4 × speed rush) |
| **Hands** | technique rush → `finesse_moves`, technique | pass-block technique → `technique` | first hand fight: edge = technique difference + U(±0.3) (as built) |
| **Power** | power rush → `power_moves`, strength | pass-block power → `strength` | bull rush drive 1.05 + 0.45 × power (as built) |
| **Counters** | — | anticipation (read time 0.34 − 0.2 × anticipation s), technique (success 0.3 + 0.45 × technique − 1.2 × (skill − 0.5)) | as built |
| **Anchor** | — | anchor (exists in the design as a DL run rating; use pass-block power for OL) | the Anchor counter's drive bonus 1.25 → 1.1 + 0.3 × anchor *T* |
| **Discipline / holding** | — | discipline | hold on a tear-free: 0.12 × (1 − discipline)^1.3 (as built) |
| **Lane discipline** | "goes for sack" tendency (new) | — | chance per move to leave his lane (inside move by an edge, outside by an interior): ×(0.6 + 0.8 × tendency); a rusher out of his lane widens the QB's escape lane (used when scramble exists) |
| **QB** | — | break sack (later), pocket presence (later) | arm's-reach sack check → escape chance 0.1 + 0.3 × (break_sack − 0.5) on first contact *E*, later |

### 6.2 The time-based picture to tune against

There is no separate sack timer: pressure and sacks emerge from the pairs plus the QB's clock. Use these
as the tuning targets and the reference curve:

| Measure | Target | Source |
|---|---|---|
| Pressure, all dropbacks | 30% (28-36%) | FTN 2024 30.1%; 03 table |
| Sack rate | 6.9-7.8% of dropbacks | Rotowire 6.87%, FTN 7.8% (different denominators) |
| Sacks per pressure | 19-21% | Trapsheet 18.7%, Sharp 21.1% |
| Time to pressure | NGS mean 2.9 s; "quick" ≤ 2.5 s | NGS pressure probability |
| Sim median time to pressure (its 2-yd definition) | 2.5-2.7 s (today 2.60) | *T* |
| Pressure rate per rusher snap | about 10% | NGS 10.3% |
| Pressure vs four-man rush | 27-30% *E/C* | 06 table |
| Pressure vs 5+ rushers | 40-45% *E/C* | 06 table |
| Pressure vs five-man protection | about 40% of its snaps | PFF 2018-21 |
| Clean vs pressured YPA | 7.6 vs 3.6 | 09 section 6.2 |
| One-on-one drill, average vs average | rusher wins 30-40% in 2.5 s (today 34%) | `tuning-passrush.txt` |

**Reference cumulative pressure curve** (four-man rush, average vs average, QB still holding the ball; *E*,
shape only, used to spot a wrong timing shape): 2% by 1.5 s, 8% by 2.0, 16% by 2.5, 27% by 3.0, 38% by
3.5, 48% by 4.0. Quick pressures (≤ 2.5 s) about 35-45% of all pressures *E*, higher with blitzes.

---

## 7. Stunts and games

### 7.1 Geometry and timing (today's even front; area 2's techniques move the start spots)

Lean side shown as left (+y); mirror for right. DL start x 0.8.

| Stunt | Penetrator path | Looper path | Looper wait |
|---|---|---|---|
| **Tex** (T-E) | DT (0.8, 0.9): first step at the snap aimed at the tackle's inside shoulder, point (0.0, 2.7); then upfield-outside to (−1.5, 3.6). Goal: contact the guard *and* the tackle ("pick") | DE (0.8, 4.3): two jab steps upfield to (0.3, 4.1) to make the tackle set; at `t_loop` he comes flat inside behind the penetrator's hip with 0.7 yd clearance, through (−0.3, 2.2) (B gap), then at the QB | 0.40 − 0.15 × get_off s (0.25-0.40) |
| **Ex** (E-T) | DE crashes inside at the guard's outside shoulder, point (0.0, 2.0), then at the QB through the B gap | DT: one step to (0.5, 1.4) to occupy the guard; at `t_loop` he steps flat outside behind the DE to (−0.5, 3.9) (C gap) then at the QB | 0.40 − 0.15 × get_off |
| **Twist** (T-T) | DT on the lean side crashes across the centre to the far A gap, aiming at the far guard's inside shoulder (0.0, −1.0) | the far DT steps to (0.5, −0.6), then loops behind to the near A / B gap (−0.3, 1.2) | 0.35 − 0.12 × get_off |

- **No moves before the exchange:** the penetrator uses only bull / long arm (power) in the first 0.5 s;
  the looper uses none until he has crossed the exchange point.
- **The pick:** if the penetrator is in contact with *two* blockers at once (both within 1.05 m) for 4+ ticks,
  or drove his first blocker back 0.5 m deeper than the next blocker ("off level"), the pass-off gets the
  pick penalty below. Coaching consensus: stop the penetrator first, or nothing else matters.

### 7.2 OL pass-off (communication roll)

When the looper crosses the line between two blockers (his y passes the midpoint of their y), the blocker
who had him and the blocker whose zone he's entering roll once:

`p_clean = base + 0.30 × (mean anticipation − 0.70) + 0.20 × (cohesion − 0.50) − 0.25 × (looper get_off − 0.70) − pick`

| Term | Value | Source |
|---|---|---|
| base, both blockers zone (slide side, or a slide) | 0.80 | *T* (05 5.6 used 0.45 + 0.4 × mean; this splits by scheme) |
| base, one zone + one man | 0.65 | *T* |
| base, both man (BOB / man side / Jet) | 0.50 | *T* (man blockers chase their man across) |
| pick penalty | 0.15 | *T* |
| cohesion | team value 0-1: snaps this OL group has played together this season / 400, capped; 0.5 default | *E*, management interface |
| clamp | 0.10-0.95 | |

- **Clean:** the two blockers exchange; new pairs start normally.
- **Not clean:** 60% **late** (the looper is picked up 0.15-0.30 s late, pair starts at edge −0.3), 40%
  **free** (nobody has him; any free blocker — the centre, a man blocker whose man dropped, the back —
  may still pick him up under the normal rules).
- **The centre as a net:** in Jet / BOB the centre is often free; he sees the looper with his lag and takes
  him if within 1.5 yd. That is a real reason slides and centre help beat games.

### 7.3 Effects and calls

- **Cost:** before the loop the looper adds no pressure; a stunt's pressure arrives later (2.5-3.0 s);
  against quick game (throw before 2.0 s) a stunt does almost nothing. Rushers out of their lanes widen a
  scramble lane by about 1 yd (when scramble exists).
- **On a run:** penetrator = a slant (area 2 rule), looper 0.3 s late to his gap.
- **Call rate** (`stuntRate`, coordinator data, default 0.18 of four-man-rush dropbacks *E*): ×1.5 on 3rd and
  7+, ×1.3 in two-minute, ×0.5 on 1st and 10, ×0 with a creeper or blitz using the same DL (*later*: blitz +
  stunt). Mix default: Tex 0.45, Ex 0.30, Twist 0.25 *E* (T-E most common, 05 3.3).
- **Pairing with protection (emergent, check in tuning):** stunts beat man (Jet, BOB, the man side of a
  half slide); they lose to the slide side. The defense doesn't know the slide in advance; the AI may tilt
  stunts to the side away from the back's alignment (the likely man side) ×1.3 *T*.

### 7.4 Stunt targets

| Measure | Target | Source |
|---|---|---|
| Pressure, four-man rush, 3rd down, stunt vs none | 41.8% vs 35.8% (+6 pts) | PFF 2017 |
| Sacks, same split | 9.1% vs 6.9% | PFF 2017 |
| Unpressured YPA vs a stunt | 7.5 vs 7.1 (+0.4) | PFF 2017 |
| Stunt rate | 15-25% of dropbacks *E*; leaders 35-40% | 05 3.3 |
| Best-team stunt pressure rate | about 50% (Rams 2024 51.4%) | PFF 2024 |
| Pass-off outcomes | clean 60-75% overall; clean on the slide side 75-85%, man side 45-60% *E* | |

---

## 8. Pressure packages

### 8.1 Rusher sets and coverage behind them

Slots: DE+ / DT+ / DT− / DE− are the DL on the left / right (rulebook 1: Rush DE DT DT DE); s = lean side.
"Rush" lists rushers; "Drop" lists droppers and where they go. Coverage jobs are rulebook 3 / 4 jobs.

| Package | Rush (count) | Drop | Coverage behind | Pre-snap look |
|---|---|---|---|---|
| `FireMike` (= today's fire zone) | 4 DL + D4 Mike through the s A gap from (4.5, 1.5s) (5) | — | Cover 3: D0/D1 deep thirds, D5 post, D2/D3 seam-flat (carry 13), D6 middle hook | rulebook 3 |
| `FireEdge` (classic zone blitz) | DT+, DT−, DE(−s), D4 through the s B gap (y 2.3s), nickel (D2 or D3 on s) off the edge through the D gap (y 5.5s) (5) | DE(s) drops to seam-flat: landmark (8, 7s), band 3..14 (on his side), carry 10 | Cover 3: thirds, post; D6 middle hook; other nickel seam-flat | nickel at (4, 6s); D6 at (9, −4s) |
| `CreeperMike` (sim) | DT+, DT−, DE(−s), D4 through the s B gap (4) | DE(s) to the hook / curl window: landmark (7, 5s), band 1..10, depth cap 9 | Cover 3: thirds, post, D2/D3 curl-flat, D6 middle hook | normal; Mike may creep to (3.5, 1.5s) |
| `RatCreeper` (sim) | DE+, DE−, DT(−s), D4 through the s A gap (4) | DT(s) to the rat (low hole): landmark (5.5, 0), band ±5, depth cap 7, matches the first crosser 3-8 yd deep | Cover 3 or Cover 1 (D6 robber leaves; D5 free) | Mike at (3.5, 0.5s) |
| `NickelSim` | DT+, DT−, DE(−s), nickel(s) off the edge (D gap) (4) | DE(s) to the seam-flat (8, 7s) | Cover 3: the Mike stays at his hook | nickel walks to (2, 5.5s) late (−1.5 s) |
| `MugZero` | 4 DL + D4 and D6 from A-gap mugs (1.5, ±1.0) + green dog (6-7) | — | Cover 0: D5 rotates down to man the back from (8, 0); corners / nickels man | D4, D6 mugged, D5 single high |
| `MugFire` | 4 DL + the s-side mug (5) | other mug bails to the middle hook (10, 0), band ±10 | Cover 3: D5 post | same mug look |
| `MugBail` | 4 DL (4) | both mugs bail: D4 to hook (10, 4s), D6 to hook (10, −4s) | Cover 3 / Cover 1 | same mug look |
| `Overload5` | DE(s), DT(s), DT(−s), D4 through the s B gap, nickel(s) off the edge (5) | DE(−s) drops to seam-flat (8, −7s) on the other side | Cover 3 (fire-zone rules) | nickel walked up (2, 5.5s) |
| `TwoHighFire` | 4 DL + D4 through the s A gap (5) | — | Cover 2: D0/D1 hard flat, D2/D3 hook-curl with bands widened to the middle (−1..17 / −17..1), D5/D6 deep halves (or Cover 4 with apex nickels) | two-high shell, unchanged |
| `Zero` (= Cover 0) | 4 DL + D5 s A gap + D6 edge (−s) (6, 7 with green dog) | — | Cover 0 | rulebook 3 |
| `RobberBlitz` | 4 DL + D6 through y 2.5 (−s) (5) | — | Cover 1 | rulebook 3 |

### 8.2 Droppers (DL in coverage) and bail-outs

- **A dropping DL** is a zone defender: `Job::Hook` (or `CurlFlat` / a new `Rat`) with his landmark and band
  from the table. Timing: he takes one hard rush step (0.2 s, to x 0.3) to sell the rush — the protection
  reads that step — then turns and runs to his landmark at 0.85 × his top speed. His zone reads use the
  normal lag + 4 ticks (*T*: linemen read routes worse). Reaching 7-8 yd takes about 1.4-1.6 s *E*.
- **Coverage ratings for a DL:** zone coverage 30, man coverage 20, ball skills 30 (until the DL has
  coverage ratings) *E*. Batted / tipped balls: his catch-contest reach is the normal 1.15 m; a throw lane
  that passes within 1.0 m of a dropped DL in the first 30% of the flight is a tip chance 0.25 *E*.
- **Bail-outs (mugs):** at the snap the bailing mug takes a 0.2 s "show" step forward (0.5 yd), then opens
  and drops to his landmark at full speed. His landmark depth is 2 yd shallower than the normal hook for
  the first 1.2 s (he's late). The protection reads the show step: a blocker who owns him (man or zone)
  sets on him and then becomes free (man rule) at 0.35-0.5 s.
- **The replacement rusher** in a creeper takes the gap the dropper vacated or the next gap inside of it.

### 8.3 Who becomes free (counting tables)

Even front, Mike D4 at (5, 0), lean s = left, the back at (−5, −1.5). "HS→" = half slide toward the Mike /
threat side (the centre read it right); "HS←" = half slide the wrong way; Jet's centre has the Mike.
Expected results by rule (these are *test cases*, section 12).

**FireMike (5: DL4 + Mike A-left)**

| Protection | Free | What happens |
|---|---|---|
| Jet (C on Mike) | 0 | C meets the Mike in the A gap; on time if `center_sees` ≤ about 0.25 s |
| HS→ (left) | 0 | C zones the left A gap: Mike or DT+, LG the other; RB checks right, releases |
| HS← (right) | 0 | RB scans left: Mike first → RB on LB (an even fight) |
| BOB | 0 | C on Mike; RB releases |

**FireEdge (5: DT+, DT−, DE−, Mike B-left, nickel D-left; DE+ drops)**

| Protection | Free | What happens |
|---|---|---|
| Jet | nickel | LT's man (DE+) drops → LT free, helps inside; C takes the Mike late (B gap, 2.3 yd lateral); nickel free from the edge → hot (B, the left slot) |
| HS→ (left) | 0-1 | LT's C gap empty at 0.35 s → LT widens to the nickel (zone roll), late pair; LG takes the Mike in B; C has DT+ |
| HS← (right) | nickel | RB scans left: Mike first; nickel unaccounted → hot left; the dropped DE+ sits in the hot window |
| BOB | nickel | as Jet, RB takes the closer of Mike / nickel (Mike) → nickel free |

**CreeperMike (4: DT+, DT−, DE−, Mike B-left; DE+ drops)**

| Protection | Free | What happens |
|---|---|---|
| Jet | 0 (late) | C travels to the B gap for the Mike (late pickup); LT's DE dropped → LT helps; four on five, slight delay |
| HS→ | 0 | LG zones B: Mike; LT's C gap empty → helps; RB releases. Five block four: the creeper is wasted |
| HS← | 0 (mismatch) | RB scans left: Mike → RB on LB; LT man on DE+ who drops → LT free with nothing to do |
| BOB | 0 (mismatch) | C on Mike late or RB on Mike |

The creeper rarely makes a free rusher against a sound count; its value is **seven in coverage, a dropper in
the hot window, and mismatches / late pickups** (09 6.2). Tune it to that: creeper pressure close to a
four-man rush (+0 to +4 pts), sacks similar, interceptions slightly higher *E*.

**NickelSim (4: DT+, DT−, DE−, nickel D-left; DE+ drops; Mike stays)**

| Protection | Free | What happens |
|---|---|---|
| Jet (C on Mike) | nickel | the Mike doesn't come → C helps; LT's DE drops → LT man-free, can pick up the nickel only if he passes within 1.5 yd: about a third of the time *E* |
| HS→ (left) | 0 (late) | LT's gap empty → widens to the nickel |
| HS← (right) | 0 (late, mismatch) | RB scans left: Mike (not rushing) → nickel: a long trip, RB on the edge |
| BOB | nickel or late | RB scans by distance: nickel is the only rusher → long trip |

**Zero (6: DL4 + D5 A-left + D6 edge-right; +D4 green dog if the back blocks)**

| Protection | Free | What happens |
|---|---|---|
| Jet | D6 | C takes D5; D6 free off the right edge → hot right (≈1.9 s) |
| HS→ (left) | D4 (green dog) | slide left absorbs D5; RB scans right → D6 (edge, long trip, late); D4 sees the back block and rushes → free inside |
| HS← (right) | D6 | slide right has no room for an edge rusher outside RT; RB scans left → D5 |
| BOB | D4 or D6 | C on D5, RB on the closer of D6 / D4 |
| Seven (TE right) | D4 | TE takes D6 at the edge; RB on D5 or helps; green dog D4 free |

Cover 0 should usually leave one free: it's an even-or-plus-one bet that the ball can't come out in time.
Target unblocked rusher on 35-55% of Cover 0 snaps *E* (today 66.7%: too high, because the back is the only
flexible blocker).

**MugFire / MugZero / MugBail:** the centre must ID one mug as the Mike. HS toward the Mike handles the
s-side mug; the other mug is on the RB's scan. MugBail then wastes two blockers (5 on 4); MugFire is
picked up if the centre guessed the rushing mug's side (≈ half the time), otherwise the RB takes him from
the man side (fine) or, in Jet, he is free → hot at about 1.6 s. MugZero is Cover 0 with faster rushers.

**Overload5 (DE+, DT+, DT−, Mike B-left, nickel D-left; DE− drops):** four threats left.
HS→ handles three (A, B, C) and widens the LT only if a gap empties (none does) → nickel free → hot left.
HS← leaves the Mike *and* the nickel on the RB → one free. Jet: C on the Mike, nickel free. Slide left (full)
+ RB on the right edge (who drops) → RB free, nickel free unless the RB scans back inside-out (BOB-style
fallback for a full slide: after his edge drops, scan the other side) → late.

### 8.4 Package targets

| Measure | Target | Source |
|---|---|---|
| Blitz (5+ rushers), all snaps | 25-26% (range 18-60% by team); pass plays about 31% | Sharp / TruMedia; MatchQuarters |
| Simulated pressure, all downs | about 19.5% (2024); 1st / 2nd down 15-20% | Zone Coverage via MatchQuarters |
| Cover 0 | about 4% (4.0-4.5%) | 06 table |
| Unblocked pressure on blitzes | team range about 7-31% of blitzes (PFF "unlocked pressure rate" 2024) → league about 15% *E* | PFF |
| Exactly-five rush best per play | five-man DVOA better than four or six+ | FTN |
| Offence EPA vs blitz | slightly negative recently (2024) | 33rd Team |
| Screens vs blitz | not better (−0.15 EPA, 2024) | PFF |

---

## 9. Play-action

### 9.1 The bite formula

For each back-seven defender with a reading job (not a blitzer, not a deep player beyond his cap), once per
play-action snap:

```
bite = clamp( FQ × E × K_role × (1 − 0.85 × pr) × (0.75 + 0.5 × agg) + N(0, 0.10), 0, 1 )
T_bite = bite × T_max(role)
```

| Term | Meaning | Values |
|---|---|---|
| **FQ** fake quality | action × QB × look | `action` (table 9.2) × (0.6 + 0.4 × QB play fake) × `look`; `look` = 1.0 if the formation / personnel is one the offense runs from (area 1 run share for that formation ≥ 30%), else 0.8. QB play fake rating: until it exists use decisions |
| **E** run expectancy | the defense's belief that this snap is a run, from the situation only | `E = clamp(0.3 + 1.2 × p_run, 0.35, 1.0)`, p_run = league run share for down / distance / field (rulebook 13 table). Team tilt: × (1 + 0.1 × clamp((team run rate − league)/0.10, −1, 1)) — at most ±10% (research: bite does not track run volume) |
| **K_role** | how much his job keys the run | table 9.3 |
| **pr** | play recognition | rating / 100 |
| **agg** | aggression tendency (impulsive ↔ patient) | 0-1, default 0.5 |
| noise | read variance | σ 0.10 |

Examples (FQ for gun inside zone, QB fake 75: 0.7 × 0.9 = 0.63): Mike, pr 75, agg 0.5, on 1st and 10 (E 0.92):
bite = 0.63 × 0.92 × 1.0 × 0.36 × 1.0 ≈ 0.21 → T_bite ≈ 0.19 s. Same Mike vs under-centre outside zone (FQ 0.9):
0.30 → 0.27 s. A pr 50 Mike: 0.48 → 0.43 s. On 3rd and 8 (E 0.38): about 0.12 → barely moves.

### 9.2 Action table

| Action | `action` | Mesh / fake time | QB sets (eyes up) | QB blind | Notes |
|---|---|---|---|---|---|
| Under centre, outside zone (wide-zone PA, boot base) | 1.00 | 0.80 s | 1.8-2.0 s at 8 yd (boot: on the move) | 0.35-1.10 s | best sell (*R*: UC PA 8.5 YPA) |
| Under centre, inside zone / duo | 0.90 | 0.75 s | 1.8 s at 8 yd | 0.35-1.0 s | |
| Pistol, any zone | 0.85 | 0.55 s | 1.5 s at 7.5 yd | 0.3-0.6 s | |
| Gun, inside / outside zone mesh | 0.70 | 0.45 s | 1.3 s at 7 yd | none (faces the defense) | *R*: gun PA "severely muted" (Sharp) |
| Gun, RPO-look (no ride) | 0.55 | 0.30 s | 1.0 s | none | |
| Fake screen / jet action (later) | — | | | | |

The QB's normal reads (area 3) start at `pa_set_time` = "QB sets" instead of the concept's `read_at`.
While blind: no hot throw, no pressure reaction (he can't see the rusher), no eye manipulation (eyes are on
the back), and the pocket slide is off; a free rusher who arrives then is a sack chance at full rate.

### 9.3 Role weights and maximum hold

| Role (rulebook job / area 2 fit role) | K_role | T_max | What he does while bitten |
|---|---|---|---|
| Box LB: hook, middle hole, Tampa Mike (first steps), the Mike in any call | 1.0 | 0.9 s | his run fill (rulebook 2 "Fill"): downhill toward the line on the back's track, holding his gap |
| Man defender on the RB | 1.0 | 1.0 s | fills toward the back; if the back releases (leak / flat), he has lost him |
| Robber, apex, overhang, bracket-in | 0.8 | 0.7 s | fill to his run spot (about 3 yd) |
| Quarters / palms safety (alley player) | 0.7 | 0.6 s | alley fill: forward and inside |
| Curl-flat, hard-flat corner (force) | 0.5 | 0.5 s | force / squeeze toward the edge |
| Deep half | 0.4 | 0.4 s | trigger forward |
| Deep third, post, free safety | 0.25 | 0.35 s | one or two downhill steps |
| Spinning (rotating) safety | 0.2 | 0.3 s | already moving: hardly fooled (05 5.8) |
| Man on a receiver who fakes a stalk block | 0.6 | 0.5 s | steps up on the "blocker" |
| Man on a receiver running a route | 0.1 | 0.2 s | — |
| Blitzer, DL | 0 (see 9.5) | — | rushes his lane |

- **Sequence:** the defender plays his pass job until his run-read time (rulebook 2 table) or
  `mesh_time − 0.2 s`, whichever is later; then, if `bite ≥ 0.10`, he runs his fill for `T_bite`; then he
  "reads pass" and resumes his pass job from where he is, after his normal lag. Defenders with
  `bite < 0.10` never leave their drop.
- **OL action matters:** if the protection pass-sets (not run action: `HalfSlide` / `Seven` with a fake),
  multiply bite by 0.75 (his keys see high hats). Run-action OL may not go more than 1 yd downfield
  (ineligible man downfield); they block at the line.
- **Calibration check:** a box LB's "wasted ground" (distance travelled toward the line plus distance to get
  back to where he would have been) averages 5-8 yd on play-action (*R*: FiveThirtyEight, middle LB 7.5 yd
  of wasted ground per PA, 1,235 plays, with no relation to how often PA was used). Hook defenders are 3-5 yd
  short of their normal depth at 1.5 s (*E*, 03 section 5).

### 9.4 Play-action protection

| Protection | Rules | Routes |
|---|---|---|
| `ZoneAction` | OL step like the run (playside zone, x no deeper than −0.3 and no further than +1.0); the backside tackle **hinges** (kick-step back and out, wall the backside edge), backside guard zones his inside gap. RB fakes through the mesh, then fills the backside B / C gap (block the first rusher there) or releases to the flat by 1.2 s if nobody comes | 3-4 |
| `Turnback` | OL slide away from the fake (all zone, toward the backside), RB fakes and takes the first rusher outside the playside tackle (the fake-side edge) | 2-3 (shot plays) |
| `Boot` | zone action toward the fake; the backside guard (or the TE) pulls flat to the boot-side edge and kicks out the end man; the QB boots behind him | 3 (flood) |
| `Naked` | zone action toward the fake; nobody blocks the boot-side edge | 3 |

### 9.5 Rushers on play-action

- DL read the run action too: a DL facing run-action blocking (not a pass set) delays his rush moves by
  0.2 + 0.2 × E × (1 − pr) s, and his first 0.3 s is a run-fit step (no arc) *T*. Research: pass-rush win
  rates "drop significantly" vs play-action (PFF); the longer QB fake roughly cancels it, so PA pressure
  rates end up close to non-PA (*E*: within ±3 pts). Under-centre PA sacks cost more (the QB is deeper).
- Blitzers don't bite: a blitzer is running his lane anyway. That is why pressure that gets home during a
  long fake is the defense's best PA answer, but research says blitzing doesn't reliably beat PA (51.4%
  PA success vs blitz, MatchQuarters).

### 9.6 Boot and naked: the edge defender's read

The **boot-side edge** is the end man on the line on the side away from the run fake (area 2: his run role
is usually squeeze / chase on a run away, or "contain / boot" if the defense calls it).

1. **His read:** at the mesh he plays run (squeeze: shuffle inside toward the C / B gap following the down
   block or hinge) for `T_edge = bite_edge × 0.7 s`, with `bite_edge` from 9.1 using K_role = 0.9 (chase
   role) or 0.35 (called contain / boot player; a DC dial `bootDiscipline`), then he reads the QB's keep
   after his lag (rulebook 2 lag) and attacks the QB at full speed.
2. **QB path:** after the mesh the QB turns away, gets to 7-8 yd deep and outside the tackle (y ±5 yd) by
   about 1.6 s, then attacks the edge, staying 7 yd deep, and throws on the run.
3. **QB rule (naked):**
   - At **1.0 s** (his "peek"): if the edge defender is within 3 yd of the QB's path ahead of him, closing,
     and the flat receiver is out of his break with a window over 1.0 m → throw the flat now.
     Otherwise pull up: set at 8 yd behind the tackle and throw the over / the checkdown, or throw it away
     (chance 0.5 × decisions per tick with the defender within 1.6 m), else a sack.
   - Otherwise keep going: read the boot-side flat defender **high-low**: he widens / sinks under the over →
     throw the flat; he jumps the flat → throw the over (deep cross, 8-12 yd climbing to 15); neither open
     and the edge is clear → QB run (when scrambling exists).
4. **Boot (with a puller):** the puller meets the edge defender at about 1.1 s at (−4, ±5) *E*; a normal
   block (pulling OL vs DE uses the run block roll); the QB's peek is skipped unless the edge beats the kick-out.
5. **Throwing on the run:** placement error ×1.25 toward the run direction, ×1.45 back across his body *E*
   (03 5.1: 1.2-1.4×).
6. **Targets:** boot / naked pressure rate higher than dropback PA (+5-10 pts) but sacks about the same *E*;
   flat completions very high (75-85%), the over 55-65% *E*.

### 9.7 Play-action targets

| Measure | Target | Source |
|---|---|---|
| Share of dropbacks | about 25% (23-26%) | Sharp, PFF 2023-25 |
| EPA edge (PA − non-PA) | +0.08 (2025) to +0.17 (2019) per dropback | PFF 2025 (+0.054 vs −0.031); SIS via Sharp 2019 (+0.24 vs +0.07) |
| YPA | 7.76 vs 6.72 (+1.0) | PFF 2025 |
| Under-centre PA | 8.5 YPA, 5.6% TD rate; clearly better than gun PA | Sharp 2024 |
| Success rate, 11 personnel | under centre 47% → 52% with PA; gun: small gain | Sharp |
| Broken coverage | 63% of PA vs 60.7% of non-PA snaps | PFF |
| Middle LB wasted ground | about 7.5 yd per PA, no decline with volume | FiveThirtyEight |
| Time to throw on PA | about 0.3-0.5 s longer than non-PA *E* | 03 section 5 |
| PA pressure vs non-PA | within ±3 pts *E* | |
| Bite vs PA volume | no fading within a game or season | FiveThirtyEight; Baldwin |

---

## 10. Call sheet hooks (game.cpp)

Today: C1 .21, C2 .08, C3 .18, C3M .08, T2 .04, C4 .15, Palms .08, 2-Man .03, C0 .04, Fire .11, plus the
robber blitz on 45% of Cover 1 (≈ 9.5% of snaps) → about 24.5% of snaps with 5+ rushers.

| Change | Rule | Target |
|---|---|---|
| Fire zone family | `FireZone` call picks a package: FireMike 0.45, FireEdge 0.30, Overload5 0.25 *E* | |
| Two-high pressure | a tag on Cover 2 / Cover 4: 8% of those calls *E* (NGS: about 10% of two-high snaps are blitzes) | adds about 2% of snaps |
| Sim pressure | a tag on Cover 3 / Cover 3 Match / Cover 1 / Quarters: CreeperMike 0.4, NickelSim 0.35, RatCreeper 0.25; base 26% of eligible calls, ×1.5 on 2nd down and 3rd-and-3-to-7, ×(0.3 + 1.4 × aggression dial) | about 19-20% of snaps |
| Mug look | 15% of Cover 0 / fire / sim calls show the mug (MugZero / MugFire / MugBail) *E* | |
| Stunts | on four-man rushes without a DL drop: `stuntRate` (7.3) | 15-25% of dropbacks |
| Overall blitz | keep 5+ rushers at 25-26% of snaps after the changes (re-weight Fire and robber down by the TwoHighFire share) | Sharp / TruMedia |
| Pressure style dial | new `Team::dc.pressure_style` 0-100: low = four-man + stunts, mid = sims, high = volume (fire / zero); shifts weight among the three families at constant total aggression | 06 section 5.4 |

The offense's protection choice reads only what it sees (4.2), and the defense's call reads only the
situation (decision 19). Neither reads the other's call.

---

## 11. Data tables (all tunables, defaults, sources)

### 11.1 Protection

| Parameter | Default | Source |
|---|---|---|
| Potential rusher box | x ≤ 6, \|y\| ≤ 6 (off ball); x ≤ 1.5 (on line) | *T* |
| Mike score | \|y\| + 0.3 × depth − 1.0 (more-threat side) | *T* |
| Declaration error | 0.30 × (1 − presnap) × look (0.5 / 1.0 / 1.5) | *T* |
| Zone blocker empty-gap time | 0.35 s widen (end of slide), 0.4 s help | *T* |
| Man blocker "dropped" test | x past 1.5 yd, or moving away > 1.5 m/s for 6 ticks | *T* |
| Man blocker new-work delay | lag + 6 ticks; reach 1.5 yd | *T* |
| Late-pickup hand-fight edge | −0.3 | *T* (05 5.6) |
| Back declare-rush test | x < 1.5 and closing > 2 m/s | *T* |
| Back release | 0.6 s check-release; 0.9 s scan | *T* (today 0.3-0.9) |
| Chip contact window / impulse | before 0.7 s, within 1.2 m; 1500 N × 6 ticks, +12 ticks move cooldown | *T* |
| Pre-snap hot recognition | 0.55 + 0.4 × decisions | *T* |
| Pre-snap hot throw bar / chance | 0.9 − 0.4 × decisions m; 0.3 + 0.4 × decisions per tick; from 0.35 s | *T* |
| Sight conversion | 0.5 + 0.45 × anticipation; before 0.6 s and < 5 yd | *T* |

### 11.2 Rush, stunts, pressures, play-action

| Parameter | Default | Source |
|---|---|---|
| Get-off delay | 0.18 − 0.14 × get_off s | *E* |
| Kick-slide speed | ×(0.85 + 0.3 × footwork) | *T* |
| Anchor counter drive | 1.1 + 0.3 × anchor | *T* |
| Looper wait (Tex, Ex) | 0.40 − 0.15 × get_off s | *T* (brief: 0.25-0.40) |
| Looper wait (Twist) | 0.35 − 0.12 × get_off s | *T* |
| Pass-off base zone / mixed / man | 0.80 / 0.65 / 0.50 | *T* |
| Pass-off modifiers | +0.30 × (anticipation − 0.7), +0.20 × (cohesion − 0.5), −0.25 × (looper get_off − 0.7), −0.15 pick | *T* |
| Pass-off failure split | late 60% (0.15-0.30 s) / free 40% | *T* |
| Stunt rate / mix | 0.18; Tex .45, Ex .30, Twist .25 | *E* |
| Dropper sell step | 0.2 s to x 0.3 | *T* |
| Dropper speed / read lag | 0.85 × top speed; lag + 4 ticks | *T* |
| DL coverage ratings | zone 30, man 20, ball skills 30 | *E* |
| Tip chance near a dropper | 0.25 within 1.0 m in the first 30% of flight | *E* |
| Mug show step | 0.2 s, 0.5 yd; landmark −2 yd for 1.2 s | *T* |
| Bite noise σ | 0.10 | *T* |
| Bite threshold | 0.10 | *T* |
| Run expectancy | clamp(0.3 + 1.2 × p_run, 0.35, 1.0); team tilt ≤ ±10% | *T*, *R* (no volume effect) |
| Pass-set bite multiplier | 0.75 | *T* |
| DL rush delay on run action | 0.2 + 0.2 × E × (1 − pr) s | *T* |
| Edge bite on boot (chase / contain) | K 0.9 / 0.35; T_max 0.7 s | *T* |
| Naked QB peek | 1.0 s; edge within 3 yd and closing | *T* |
| Throw on the run | ×1.25 toward, ×1.45 across | *E* (03 5.1) |

### 11.3 New log fields (`PassReport`)

`protection`, `declared_mike`, `slide`, `declare_error`, `pressure_pkg`, `stunt`, `passoff` (clean / late /
free / none), `droppers`, `unblocked_rushers` (count, replacing the bool), `late_pickups`, `hot_expected`,
`hot_thrown`, `sight_converted`, `quick_pressure` (≤ 2.5 s), `back_released`, `te_released`, `play_action`,
`pa_action`, `max_bite`, `mike_wasted_yd`, `boot_edge_bite`.

---

## 12. Tests and tuning targets

### 12.1 Unit tests (deterministic seeds)

1. **Jet regression:** Jet with the centre's Mike = first inside blitzer reproduces today's results bit for
   bit on the existing seed list (or within 0.5 pts on pressure / sacks if the pool changes RNG order).
2. **Mike ID:** four down + D4 at (5, 0) → Mike = D4; two mugs at (1.5, ±1) → Mike = the mug on the side
   with more threats; five down → zero Mike, back scans all.
3. **Counting:** each row of the 8.3 tables gives the stated free rusher (by slot) with declaration errors off.
4. **Zone roll:** HalfSlideL vs FireEdge: LT widens to the nickel within 0.5 s on ≥ 90% of seeds.
5. **Man drop:** Jet vs CreeperMike: LT becomes free at 0.25-0.45 s and helps inside.
6. **Tex timing:** the looper crosses the exchange point at 0.55-0.85 s; pass-off rolls once per stunt.
7. **Bite:** a Mike with pr 99 never moves more than 1 yd toward the line; pr 30 with an under-centre fake
   on 1st down travels 2.5-4 yd forward.
8. **Blind QB:** no hot throw and no slide between 0.35 s and 1.0 s on an under-centre fake.

### 12.2 League tuning targets (11-on-11, coverage + package mix)

| Measure | Target | Today |
|---|---|---|
| Pressure, all dropbacks | 28-34% | 30.1% |
| Sacks / dropback | 6-8% | 6.4% |
| Sacks / pressure | 18-23% | 21% |
| Median time to pressure (sim) | 2.5-2.8 s | 2.60 |
| Pressure, four-man rush only | 26-31% | — |
| Pressure, 5+ rushers | 38-46% | — |
| Stunt vs no stunt, 3rd down four-man | +4 to +8 pts pressure, +1.5 to +3 pts sacks | — |
| Creeper vs four-man rush | pressure +0 to +4 pts; INT rate higher | — |
| Unblocked rusher, all blitzes | 10-20% of blitz snaps | Cover 0 66.7% |
| Unblocked rusher, Cover 0 | 35-55% | 66.7% |
| Five-man protection share (back and TE released) | ≥ 70% of dropbacks | — |
| Blitz / sim / Cover 0 rate | 25-26% / 19-21% / 4% of snaps | about 24.5% / 0 / 4% |
| Stunt rate | 15-25% of dropbacks | 0 |
| Pass-off clean rate | 60-75% overall | — |
| Play-action share | about 25% of dropbacks | 0 |
| PA EPA edge | +0.08 to +0.17 per dropback; YPA edge +0.7 to +1.2 | — |
| UC PA vs gun PA | UC better by 0.5-1.0 YPA *E* | — |
| PA pressure − non-PA pressure | −3 to +3 pts | — |
| Middle LB wasted ground on PA | 5-8 yd | — |
| Hot throw rate when a rusher is unaccounted | 50-70% *E* | — |

### 12.3 Protection × pressure (direction checks, from 09 section 9.4)

Positive = better for the offense than its average vs that pressure (L-grade coaching consensus; check the
sign, not the size).

| | 4-man | Stunt | Sim | Fire zone | Overload | Cover 0 |
|---|---|---|---|---|---|---|
| Jet (+ hots) | 0 | 0 | − | 0 | − | + (hot) / high variance |
| Half slide (toward) | 0 | + | − (away) | 0 | + toward / − away | 0 |
| BOB | 0 | − | −− | 0 | − | 0 |
| Seven / Max | 0 | + | 0 | + | + | + |
| Quick game | 0 | + | + | + | + | ++ |
| Play-action | + | 0 | − | − | − | −− |

Flag any cell whose measured EPA gap exceeds 0.3 over 500+ snaps as an exploit to fix in the mechanics
(00-summary item 13).

---

## 13. Build order

Each step ends with the regression check (12.2 rows 1-4 stay in range) plus its own test.

1. **Slide protection + Mike ID against the existing four-man rush.** Add `ProtectionCall`, the pre-snap
   count and Mike pick (4.2), zone / man / scan responsibilities (4.3) and the pair pool (4.6). Ship `Jet`
   (must reproduce today) and `HalfSlideL/R`. Test: unit tests 1-2; base pressure / sacks unchanged; with
   the existing FireMike, robber blitz and Cover 0, log unblocked rushers by protection (8.3 rows).
2. **Pre-snap hot count and sight conversion** (5.1-5.3) with `free_eta`. Test: hot throw rate on
   unaccounted rushers; Cover 0 unblocked drops toward 35-55% once the back and slide are smarter.
3. **One stunt: Tex** (7.1-7.2) with the pass-off roll. Test: unit 6; 3rd-down four-man stunt lift +4 to +8
   pts; pass-off clean higher on the slide side than the man side.
4. **One creeper: CreeperMike** (DE drop to the hook / curl window, Mike through the vacated B gap) — needs
   a DL as a zone defender (8.2). Test: unit 5; creeper pressure within +0 to +4 of four-man; the dropped
   DE appears in the hot window (interceptions / tips on hot throws up).
5. **Rest of the menu:** Ex, Twist; FireEdge, RatCreeper, NickelSim, Overload5, TwoHighFire, the mug family;
   BOB, Slide, `Scan`. Call sheet (section 10). Test: blitz / sim / Cover 0 / stunt rates; 12.3 signs.
6. **Rating hooks** (6.1): get-off, kick-slide footwork, anchor, lane discipline. Test: the drill table still
   ranks tiers; elite tackle vs average edge 60-95% blocker wins (today 95.7%: off).
7. **TE, chip, Seven, Max** (needs area 1's TE and FB). Test: edge pressure on a chipped side −25 to −35%.
8. **Play-action, gun first** (9.1-9.3, 9.5) on the existing runs (inside / outside zone looks) with
   `ZoneAction`. Test: unit 7; PA share, EPA / YPA edge, LB wasted ground.
9. **Under centre PA** (needs area 1's under-centre QB): blind window, `Turnback`, then **boot / naked**
   (9.6) with the edge read. Test: unit 8; UC > gun; boot pressure / completion bands.
10. **Pressure style dial and screen-vs-pressure** notes (section 14), tuning pass across everything.

---

## 14. Screens vs pressure (note only)

Screens are 11% of dropbacks at −0.08 EPA and are **not** better against the blitz in recent data (−0.15 EPA
vs blitz, PFF 2024). Don't give screens a general bonus vs pressure. The only real edge is specific: a screen
to the side a pressure vacated (a fire zone that drops the DE away from the screen, or a Cover 0 that leaves
no one over the back). When screens are built (03 section 6), let that edge emerge from the dropper and
rusher positions in section 8; the OL "release" timing (pass set 1.0-1.3 s, then release) and a rusher's
screen read (play recognition) are the inputs. Log screen EPA vs blitz and keep it within ±0.1 of screen
EPA overall.

---

## 15. Failure modes (and how to see them)

| Failure | Symptom | Detect | Fix |
|---|---|---|---|
| Pressure inflation | adding stunts / sims pushes pressure over 34% or sacks over 8% | 12.2 rows 1-2 per build step | trim base rusher win (move timing / counter chance), not the new rules |
| Protection reads the dice | the centre slides toward the defense's true lean (hidden) | test: correlation of slide side with lean > 0.6 with no shown cue | 4.2 uses the shown look only |
| Hot-throw exploit | a human always throws hot vs any blitz for big gains | EPA vs 5+ rushers above +0.1; hot completion > 80% | dropper in the window; hot bar; receiver sight conversion roll |
| Creeper too strong | sims give more pressure than blitzes | creeper pressure > 5+ rush pressure | creeper rusher speed / path; dropper's sell step |
| Creeper useless | droppers never matter (no tips / INTs, no late pickups) | log `late_pickups`, dropper target share | dropper landmark into the hot window |
| Stunt never / always picked up | pass-off clean < 40% or > 90% | `passoff` distribution | base values, pick rule |
| Stunt beats quick game | pressure vs throws under 2.0 s rises with stunts | pressure by TTT bucket | looper wait, no early moves |
| Two zone blockers on one rusher | double-teams with a rusher free next to them | count pairs per rusher > 1 while another rusher is unblocked | inside-first priority, one pair per blocker |
| Man blocker stuck on a dropper | tackle follows a dropping DE into coverage | blocker x > 1 yd | the "dropped" test |
| Back always stays | five-man share under 60% | `back_released` | scan declare-rush threshold |
| RB on DL mismatches | sacks by DTs on the back spike | sack by blocker type | RB scan only off-ball threats; DL are OL's |
| Cover 0 still free 2/3 of the time | unblocked Cover 0 > 55% | log | slide toward the count, BOB scan both sides |
| PA spam | PA EPA edge above +0.25 over 500 snaps or PA rate over 45% with no cost | game logs, human vs AI | check E (situation) and K_role; bite does not fade with volume by design, so cap via E and the pass-set multiplier, not via a usage counter |
| PA useless | EPA edge under +0.03 | log | T_max, FQ for gun |
| Deep safeties bite | post / free safety beaten deep on PA often (deep completions > 50%) | deep completion % on PA | K_role deep 0.25 is the ceiling |
| Boot always free | naked QB unpressured > 80% | boot edge bite | `bootDiscipline` dial, edge read lag |
| Blind QB sacked too often | UC PA sack rate > 12% | sack rate by action | blind window length, DL run-action delay |
| Determinism | replays diverge | hash check | every roll from the world RNG, in a fixed order (declare → bites → stunt) |

---

## 16. Assumed from areas 1-3

- **Area 1:** TE inline at (−0.7, ±4.7), wing (−1.5, ±5.5), FB (−4, 0); QB under centre (−1, 0), pistol QB
  (−4, 0) with RB (−7, 0); shotgun as today. Run share by formation exists (for `look`). Walk-up alignments
  for nickels at (2, ±5.5). Strength call; until then the lean (defense) and the back's side (offense).
- **Area 2:** gap centres A ±0.75, B ±2.3, C ±3.9, D ±5.5 (05 section 5.3); techniques set the DL y; run-fit
  roles include a "contain / boot" edge player; DL get_off and anchor ratings in use; zone run steps and
  the pulling guard for boot come from the run engine; stunts on run downs use its slant rule.
- **Area 3:** route count per concept; `read_at` per concept; a "sight" route (5-6 yd quick in / slant or
  seam read) and which receiver carries it; play-action concepts (boot flood, deep over, yankee, leak) with
  their reads; the QB read engine accepts `pa_set_time` and the pre-snap hot side.

---

## 17. Sources

Broad notes (same folder): 03-pass-game.md (sections 1, 5, 7, 8), 05-defence-fronts.md (3.3, 5.5-5.6),
06-coverage-pressure.md (5, 10.3), 09-counters.md (4, 6, 9.4). Sim: `docs/rulebook.md`, `sim/src/passplay.cpp`,
`sim/src/drill.cpp`, `docs/tuning-eleven.txt`, `docs/tuning-passrush.txt`, `docs/design/02-people.md`.

Web (paraphrased):
- FiveThirtyEight, Hermsmeyer, "Can NFL coaches overuse play action? They haven't yet" — middle LB 7.5 yd
  of wasted ground per PA (1,235 plays), no relation to PA volume.
  https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet
- Eager and Seth, "Investigating trade-offs made by American football linebackers using tracking data",
  JQAS 2023 (bite distance under expected; run-fast vs bite trade-off). https://doi.org/10.1515/jqas-2022-0091 ;
  summary https://sumersports.com/the-zone/sumersports-eager-and-seth-publish-paper-on-linebacker-analysis/
- Ferraiola, "Lateral bite distance" https://josephferraiola.substack.com/p/lateral-bite-distance-the-second
- NFL Next Gen Stats, "Introduction to pressure probability" — average time to pressure 2.9 s, quick ≤ 2.5 s,
  per-rusher pressure rate 10.3%. https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability
- NGS, "How defensive pressure defined the 2023 season" (team time-to-pressure examples).
  https://nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season
- PFF, "Unlocked pressure rate" (unblocked pressures on blitzes by team, 2024).
  https://pff.com/news/nfl-unlocked-pressure-rate-week-6
- PFF, team pressure rates from four-man rushes, blitzes and stunts.
  https://www.pff.com/news/nfl-qb-pressure-teams-with-highest-pressure-rates-from-four-man-rushes-blitzes-stunts
- Surma and Wiley, "Stunt hunting and stunt busting" (penetrator / looper from tracking, rushers within 2 yd
  of the line, stop the penetrator). https://msurma51.github.io/stunt-busters
- Glazier Clinics (Meadows), "Negate twists with these O-line pickup techniques"; Scouting Academy glossary
  "Passing off twist games"; footballnationusa "How offensive lines pass off loopers" (pass-off timing:
  neither too early nor too late; penetrator gets blockers off level).
  https://glazierclinics.com/football-coach-resources/negate-twists-with-these-o-line-pickup-techniques ,
  https://scoutingacademy.com/glossary-entry-passing-off-twist-games/
- Half-slide and scan coaching: https://queerfootballbreakdowns.substack.com/p/half-slide-protection-review-and ,
  https://www.footballnationusa.com/post/what-is-blitz-pickup-football , https://alexbyrne.substack.com/p/jet-protection ,
  https://www.viqtorysports.com/pass-protections/
- Naked / boot coaching (backside end read, gun makes the fake harder):
  https://www.glazierclinics.com/football-coach-resources/mastering-the-naked-bootleg-create-explosive-plays-from-multiple-formations-coachs-guide ,
  https://www.viqtorysports.com/running-sprint-out-and-naked-play-action/
- Sharp Football Analysis, "The best time to utilize play-action" (under centre vs gun, personnel).
  https://www.sharpfootballanalysis.com/analysis/the-best-time-to-utilize-play-action/
- Bruin Sports Analytics (simulated pressure definition: more than seven in the box, four rush).
  https://www.bruinsportsanalytics.com/post/which-quarterbacks-have-been-historically-great-against-the-blitz
- League numbers carried from the broad notes (with their sources there): FTN / Rotowire pressure and sack
  rates, Trapsheet and Sharp sacks per pressure, PFF five-man protection share, PFF 2017 stunt splits,
  MatchQuarters / Zone Coverage simulated-pressure rates, PFF play-action and screen efficiency.
