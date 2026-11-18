# 07 — Special teams (modern pro; kickoffs 2024+, everything else 2015+)

Researcher notes, 2026-11-17. Feeds the play sim (`docs/rulebook.md`, which today *rolls* every kick, section 19) and
management (coordinators, scheme library, game plan). Rules baseline: `docs/research/pro-rules/01-on-field.md`
(dynamic kickoff, 2026 setup-zone counts, fair catch on kickoffs allowed and dead at the spot).
Numbers carry year + source tag (see list at the end). **[est]** = my estimate, not sourced.

## Summary

Special teams is now two different games. **Kickoffs** were rebuilt in 2024 into a set-piece "scrimmage play":
kicker at his 35, ten coverers frozen at the receivers' 40, nine receivers in a 30–35 setup zone, two returners
in a goal-line-to-20 landing zone, nobody but returners moves until the ball lands or is touched. With the
touchback at the 30 (2024) teams still kicked out the back (TB 65%, return rate 32.8%); once the touchback moved
to the 35 (2025) kickers attacked the landing zone and the return rate jumped to **74.5%**, average start to a
record **~own 31**, 40+ yard returns to 2.8 per team. The kicking game became a contest of *placement and hang
time* (line drives, knuckle bouncers, corners, avg hang down 3.86 → 3.37 s) against *return blocking schemes*
(man, doubles, pullers, overloads) — essentially a run play vs a run fit. Onside kicks are declared, telegraphed
and nearly dead (6% in 2024, ~5% early 2025). **Punting** is shrinking (4.2 → 3.8 → 3.5 punts/team/game,
2023–25, as 4th-down aggression rises) but is still the biggest hidden-yardage lever: gross ~47.5, net ~41–42
yards, returns short (~9–10 yds) and fair catches common; the matchup that decides it is **gunner vs vise**.
**Field goals** keep getting longer: 50+ made at ~70–72% in 2024 (best ever), 60+ went 4/15 in 2024 and 12/22 in
2025; PAT from the 15 ~94–96%; 2-pt ~48% long-run (41% in 2024). Fakes are rare (<1% of punts) and succeed far
more on punts than on field goals. A special-teams coordinator's philosophy reduces to a handful of dials:
**kick aim (touchback vs landing zone vs short corner), return aggression (return vs fair-catch/kneel thresholds),
punt-return mode mix (return / holdup / block / safe), punt style (distance vs hang/direction), fake appetite, and
coverage style (lane vs leverage-fit with spies)**, plus how many starters he is allowed to use. For the sim, the
first build should make kickoffs and punts **live 22-man plays** reusing the run-game blocking and tackling code,
with field goals/PATs as a protection-plus-kick roll.

---

## 1. The modern kickoff (dynamic kickoff, 2024–26)

### 1.1 Identity and why it exists
- Goal (league): bring the return back while cutting the high-speed collisions (old kickoff = 40-yard run-ups,
  ~4× concussion rate of scrimmage plays). Built from the XFL model. Players start 5 yards apart and can't move
  until the ball lands, so collisions start at jogging speeds — it plays like a **run play from a frozen front**.
- Coaches' framing: "more like offense-defense" (Rams STC Chase Blackburn); kicking side wants the ball "on the
  ground away from the returners as quick as possible" (Chiefs STC Dave Toub). [RAMS25, ESPN24]

### 1.2 Set-up (our rules = 2026 pro, see 01-on-field)
| Item | Value |
|---|---|
| Kick spot | Kicking team's 35 (safety kick from own 20, tee allowed) |
| Coverage line | 10 coverers on the receivers' 40 (kicking team's 60); usually ~4 outside each hash, 2 inside; ≤5 each side |
| Kicker | May not cross midfield until ball lands / is touched |
| Setup zone | Receivers' 30–35. ≥9 receivers in it; **2026: 5 on the restraining line (35), up to 4 "floaters" off it, may not all overload one side** (2024–25: 7 then 6 on the line, two outside hashes) |
| Returners | ≤2 deep, inside the landing zone; only players allowed to move before the ball lands |
| Landing zone | Receivers' goal line to the 20 |
| Release trigger | Everyone else frozen until ball hits ground or a player in the landing zone |
| Outcomes | In-air into end zone (or out the back / goalpost) → TB at **35** (30 in 2024). Lands in LZ, then into end zone and downed / out the back → **20**. Short of the LZ, or out of bounds → **40** (25 yds from kick spot; 30 on a safety kick). Kick from the 50 after a penalty: TB → 20 (2026). Fair catch (our game) → dead at the spot |
| Onside | Must be declared; traditional alignment; 2026: may be declared at any time (2024: 4th qtr trailing; 2025: any time trailing) |

### 1.3 Results by season
| Season | Rule | Return rate | Touchback rate | Avg start (all KOs) | Avg return | Hang time | Source |
|---|---|---|---|---|---|---|---|
| 2023 | Old kickoff, fair catch inside 25 = 25 | **21.8%** (record low) | ~73% | ~25 | <22 | 4.00 s (two seasons pre) | PFT26, AP24, SN25 |
| 2024 | Dynamic, TB at 30 | **32.8%** | **65%** | 30.2 (PFF) / ~29.6–30 (NFL/AP) | 26.6 | 3.86 s | PFF26, SIS25, NFL25 |
| 2025 | Dynamic, TB at 35 | **74.5%** | ~17% (wks 1–4); full season ~20% [est from PFF: Rams led at 56.3%, ~20 pts clear of #2] | **31.0** (record) | 25.4 | 3.37 s | PFT26, SIS25, PFF26 |
| 2026 | 5 on line + 4 floaters; onside any time | in season; not gathered | — | — | — | — | — |

Other 2025 facts: returned kicks averaged a start at the **~29** (same as 2024; SIS25); 40+ yard returns **2.78 per
team** (most since 2012), six players with 40+ returns; 28% of kicks had "non-normal" hang (outside 3.3–3.8 s) vs 7%
in 2024 — kickers deliberately vary trajectory; points per drive after a dynamic kickoff 2.27 (2025) vs 2.02
(2024) [NFL25]. Kickers made 15 (2023), 19 (2024), 17 (2025 through wk 7) tackles — the kicker is a real last-line
tackler [NFL25]. 2025 drive outcomes by kick result (PFF26): after a return 39.8% scoring drives / 23.4% TD; after
a touchback (35) 38.6% / 25.5%; after a short kick (40) 53.1% / 34.0%. Starting at own 35+ → 49.5% scoring vs
33.6% from inside the 35.

**Takeaway for modelling:** under the 35 touchback the average return start (~29) is ~6 yards worse than a
touchback, so landing-zone kicks are +EV for the kicking team *unless* the return unit is good (tail of 40+ returns)
or the kick is poorly placed. Short of the landing zone (→ 40) is a disaster. That is the whole strategic triangle.

### 1.4 Kick types (kicking-team menu)
| Kick | Aim | Hang | Purpose / risk |
|---|---|---|---|
| **Deep / touchback** | Through the end zone in the air | high | Concede the 35, zero return risk. Used vs elite returner, bad weather, protecting a lead late, or kicker lacks placement. Rams 2025: 56% TB rate, returners avg 20.1 vs them [PFF26] |
| **High landing-zone ("sky / hang")** | Inside the 10, ideally 2–8, toward a numbers/corner | 4.0+ s | Coverage released at landing; long hang lets the 40-line close; returner fields cleanly though |
| **Line drive / knuckle bouncer** | Lands ~10–20 and bounces | 3.0–3.4 s | Forces scoop on a short hop (muff risk), triggers coverage release *early* while returner is still moving forward to the ball; 2025's dominant trend [SIS25, RINGER24] |
| **Directional / corner** | Near a sideline in the LZ | any | Uses the sideline as a 12th defender; risk = out of bounds → 40. Works against units that can't re-angle blocks [RINGER24] |
| **Squib** | Driven low, bounding through the setup zone into the LZ | low | Late-half clock and anti-return; must still reach the LZ or it's the 40 |
| **Onside** | Declared; 10–15 yds | — | 2018–23 8.7%; 2024 3/50 (6%); 2025 1/21 (4.7%) through wk 7 (one later source: 6/46 = 13% full season — unconfirmed); 2026 0/22 per one in-season source [CBS25, NFL25, RG26] |
- Short-kicking into the LZ near the 20 with a bounce *backward* toward the goal line is ideal for the kicking team:
  returner must field a rolling ball (if it rolls into the end zone and he downs it → 20).
- Surprise onside is gone (must declare). The 4th-and-15/20 alternative was proposed and **not adopted** (keep as
  Custom-rules option).

### 1.5 Coverage scheme (kicking team)
- **Alignment**: 10 across the 40 in fixed lanes, numbered from the kicker out (L1–L5 / R1–R5; L5/R5 = widest).
- **Rules** (Sumer XFL study + coaching clinics [SUMER24, XANDO]): it's a **run fit**, not lane-running.
  - Each coverer has a **gap/leverage** responsibility (inside or outside shoulder of his blocker) and must keep it
    — like a two-gap run defender. Lose leverage → seam.
  - Edge players (L5/R5, L4/R4) **set the edge / force** the ball inside; interior (L1–L3/R1–R3) **spill / fold**.
  - **Stunts**: two- or three-man crosses to break man-blocking assignments.
  - **Overlap / stagger**: fold outside players inside after contact to create a second level.
  - **Spies**: 1–2 coverers (most often L1/R1) hold back a beat as a second wall; more spies late in close games.
  - **Kicker = safety** (last line; may not cross the 50 before landing).
- XFL tackle distribution: spread across lanes; L4 most (39), kicker primary tackler 14 times [SUMER24].
- Coverage reacts to placement: kicking to a corner lets the far side squeeze; middle kicks need balanced fits.

### 1.6 Return scheme (receiving team)
- **Wedge-less** by rule (old 3-man wedge banned since 2009; on the dynamic kickoff "wedges" are illegal,
  double-teams by setup-zone players are legal — Rams describe doubles). [RAMS25; confirm exact double-team wording
  vs `01-on-field` "kickoff wedge and illegal double-team (15)" before coding.]
- **Setup depth** (XFL charting, net return yards / avg ball spot) [SUMER24]: *Shuffle* (0–2 yds off the line,
  square up) 21.1 / 28.9 — most common; *Shuffle-drop* (2–4 yds) 19.1 / 26.8; *Drop* (4+ yds, like LBs dropping)
  21.2 / 28.8.
- **Blocking schemes** (same study): *Man* ("none") 20.0 / 27.9 (most common, basic); **Pull** (a front blocker
  crosses inside-out to the play side) **26.5 / 34.2 — best by a distance**; Double 21.5 / 29.3; X (crossing
  blocks) 19.0 / 26.1; Trap 15.7 / 24.6 (timing fails); Power (n=3). Reverse / fake reverse exist.
  NFL 2024–25 adds: overload one side with three backside players working across; "double-double" toward the
  sideline [RAMS25].
- **Direction**: middle return (pin both sides out) vs **sideline return** (wall to the boundary). Returners who
  ran **straight downhill gained ~2 net yds more** than those who cut/danced — inside pressure arrives fast because
  coverage starts only 5 yds from blockers [SUMER24]. On boundary kicks the returner chooses "take it up the near
  side with the blocks" vs reverse field; most teams take the near side [RAMS25].
- **Second returner**: second ball-handler (reverse/pitch), lead blocker (most common), or decoy.
- **Who plays**: XFL linemen too slow in space → NFL return units use backup TEs, LB3/LB4, RBs, safeties, CBs
  outside [SUMER24]. Returners 2024 wk 1: RB 36/70, WR 26, CB 5, FB 2, TE 1, S 1 [RINGER24].

### 1.7 Returner decisions (kickoff)
Order of checks [analysis; rules from 01-on-field]:
1. **In the air, will land in the end zone** → let it go / down it = 35. Returning from the end zone is almost
   always worse (avg return start ~29) unless the clock or score demands a big play.
2. **Will land in the LZ** → must be played. Field it on the fly or on the hop; a ball rolling into the end zone
   and downed = 20 (bad) → **always field bouncers short of the goal line**.
3. **Fair catch** (allowed in our rules, dead at the spot): right only when the catch spot is *better* than the
   expected return (e.g. catching at the 25+) or **to save clock** at the end of a half (clock starts only on a
   legal touch in the field; a fair catch stops it). Rare otherwise.
4. **Will land short of the LZ** → don't touch it (receivers get the 40).
5. **Will go out of bounds** → let it (40).
6. Return: hit the called lane downhill; bounce only if the play-side is sealed off.

### 1.8 What counts as good (ratings)
- Kicker: **placement accuracy** (hit a 5×10-yd target), **trajectory control** (hang time choice), **power** (only
  matters for touchbacks and wind), tackling (last line).
- Coverers: acceleration, speed, **block shedding**, leverage discipline (recognition / "play recognition"),
  tackling in space, pursuit.
- Return blockers: **blocking in space** (not the same as OL pass pro), sustain, angle/positioning, speed to reach a
  pull/double.
- Returner: vision, acceleration, speed, ball skills (fielding bouncers), ball security, decision-making.

---

## 2. Punting

### 2.1 Identity
Field-position trade: give the ball away in exchange for ~40 net yards. Modern priority order: (1) don't get
blocked, (2) don't give up a big return (hang + coverage), (3) distance/placement. "Net average" replaced gross as
the measuring stick. Fewer punts each year because of 4th-down aggression: **4.2 (2023) → 3.8 (2024) → 3.5 (2025)
punts per team per game**, record low; 837 4th-down tries in 2025, most ever [PFT25, AP25]. 137 fewer punts in 2025
than 2024 [PFT26].

### 2.2 Spread punt formation (NFL standard)
```
 G                 W [T G LS G T] W                 G      line: LS, 2 guards, 2 tackles; wings just off the line
                         PP  (~5 yds deep, offset)          behind/outside the tackles; gunners split wide
                         P   (~14–15 yds)
```
- 11 = punter, long snapper, 2 guards, 2 tackles, 2 wings, personal protector (PP), 2 gunners.
- **Only the end men on the line (gunners) may go downfield before the kick** (pro rule 9-1-2); interior players
  release at the kick. College's shield punt (3 shield blockers in front of the punter, everyone releases at the
  snap) is not the pro norm.
- **Protection** (zone/"slide", inside-out): line steps inside, closes the A/B gaps; wings take the edge; **PP is the
  quarterback of the unit** — counts rushers, identifies the "4 and 5" threats, makes the call (e.g. which way the
  snapper slides / "Ace / Deuce" side), picks up the free man and is the last obstacle to the punter. [XANDO,
  FOURVERTS] Snapper is protected (no direct contact by a lined-up-over defender until he can protect himself) —
  model as "snapper blocks only with one step".
- **Operation time**: snap ~0.75–0.85 s over 14–15 yds; snap-to-kick ("get-off") **~2.0–2.1 s** good, 2.2+ blockable
  [est, standard coaching benchmarks].
- **Coverage**: gunners (released at snap) aim to beat the vise, reach the returner as the ball arrives (they cover
  ~45 yds in ~4.5 s), force a fair catch or turn him inside. Interior covers in lanes with **two safeties**: the PP
  and the punter (punter is last line). Contain = wings/tackles to outside lanes.

### 2.3 Punt types
| Type | When | Notes |
|---|---|---|
| **Distance ("spiral / bomb")** | Own territory | Gross 47–50, hang 4.4–4.8 s [est]. Long + low = outkicks coverage (net suffers) |
| **Directional** | Vs dangerous returner; anywhere | Aim at numbers/sideline, gunner to that side squeezes; gives up distance |
| **Pooch / "coffin corner" / "plus-territory"** | From ~opponent's 40–50 | Aim to land inside 10 with backspin / end-over-end "nose-over" so it stops; gunners down it. Touchback = 20 (failure). Rugby-style roll punt also used |
| **Rugby / rollout** | Some punters; also vs heavy rush | Moving punt, delays rush, ball rolls; lower hang |
| **Sky / "hang"** | Wind, vs elite returner | Max hang, short distance, near-certain fair catch |
- Hang vs distance: the coverage-time rule of thumb is **hang time (s) ≈ distance (yds)/10 + 0.5** for a
  well-covered punt (e.g. 45 yds → 5.0 s ideal; most NFL punts 4.2–4.7 s) [est, coaching benchmark]. Every 0.1 s of
  hang ≈ ~1 yard of return removed [est].

### 2.4 Norms (league)
| Metric | Value | Source / note |
|---|---|---|
| Gross average | ~47.5 (2024), ~47.1–47.4 (2025) | PFR league rows (via search snippet; columns not fully verified) |
| Net average | ~41.1–41.6 (2024–25) | same; best teams ~46–51 net (Colts 51.0 in 2025, small sample) [SK25]; record net season 46.0 (Hekker 2016) |
| Punts returned | ~40–45% of punts [est] | |
| Fair caught | ~25–30% [est] (NFL fair catches rose from ~477/season 2006–10 to ~607/season 2011–15 [FI16]; college >33% by 2020 [538]) | |
| Touchback | ~7–10% [est] | |
| Downed / out of bounds | ~15–20% [est] | |
| Avg punt return | ~9–10 yds [est] | |
| Punt return TD | ~0.5% of punts [est] | |
| Blocked punt | ~0.3–0.6% [est] | |
| Inside-20 rate | ~40% of punts [est] (higher from midfield) | |
These [est] rows should be pinned from nflverse play-by-play before tuning (one pass over 2022–25 `play_type ==
"punt"` with `punt_fair_catch`, `punt_downed`, `touchback`, `punt_out_of_bounds`, `return_yards`).

### 2.5 Ratings
- **Punter**: power (distance), **hang time** (separate from power), directional accuracy, pin/pooch touch,
  operation speed (catch-to-kick), handling bad snaps, tackling (last line, low). Composure.
- **Long snapper**: snap velocity + accuracy (laces/spot), **consistency** (bad-snap rate), blocking after the
  snap, coverage speed (snapper covers and often makes tackles). 1 roster spot, long careers.
- **PP**: recognition (counts the rush), pass-pro technique, strength; often a backup LB/S/FB; must also be a
  credible runner/passer for fakes.
- **Gunner**: speed, acceleration, **release vs press** (beat 1–2 vises), tracking the ball, open-field tackling,
  play strength (vs physical vise), hustle. Elite: Matt Slater-type, often a WR/CB who isn't a starter.
- **Wings/linemen** on punt: pass-pro technique, then speed in coverage — typically LB/TE/S types, not OL.

---

## 3. Punt return / punt rush

### 3.1 Modes (receiving side calls one per punt)
| Mode | Alignment | Goal | When |
|---|---|---|---|
| **Return (wall right/left/middle)** | 2 vises on each gunner (or 1+1), 5–6 rushers who **hold up** then peel to build a wall | Return yardage | Normal punt, good returner |
| **Holdup / "punt safe-hold"** | Rushers jam the linemen at the line to delay coverage, vises on gunners | Slow coverage, guarantee a clean field | Default for many teams |
| **Block (max rush)** | 8–10 rush, 1 vise per gunner or none | Block/rush the punt; accept no return | Opponent backed up, slow operation, weak PP |
| **Safe / "punt safe"** | Defensive personnel, man on eligibles | Stop the fake | 4th-and-short, fake-prone opponent, midfield |
| **Fair-catch / "peter"** | Returner and up-man only | Secure possession | Inside own 10–15, poor returner |

- **Vise vs gunner**: single vise = more rushers/blockers available; double vise (outside + inside leverage) = gunner
  neutralised but one fewer for the wall/rush. Rates vary widely: 2019 Dolphins doubled at least one gunner on 62%
  of punts, Saints 20% [NFLOPS19 via search]. Vises are the most physical DBs (they can contact before the kick,
  CBs can't in coverage).
- **Return walls**: rushers come off the line at the kick and run to landmarks along a sideline (spaced ~5 yds,
  ~12–15 yds from the boundary), turn and block the coverage man who arrives (*man-on-the-wall*, not specific
  assignment). Middle returns use **two-way** pin-in blocking.
- **Punt block schemes**: overload one side ("6 vs 5"), A-gap surge to push the snapper/guards back toward the PP,
  edge speed rushers aiming at the **block point** (~1 yd in front of where the punter's foot meets the ball; the
  punter catches at ~14–15 yds and kicks at ~12–13 yds, so the block point is ~11–12 yds behind the line) [est]. Rule: no leaping over the line, no running into the
  kicker (5) / roughing (15).

### 3.2 Returner decisions (punts)
- **Field or let it go?** Inside the ~10: let it bounce (hope for touchback) unless it's short and coming back;
  inside the 5 never field going backward. Beyond the 10–15: field it.
- **Fair catch vs return**: fair catch when the nearest gunner/coverer will arrive within ~1–1.5 yds/0.5 s of the
  catch, or the ball is short/high with coverage on top; return when the vise has won and there's a cushion of
  5+ yds [est threshold; teams teach "if the gunner is within 5 yards when you look, fair catch"]. Muff risk rises
  with wind, short hops, and being crowded.
- **Never touch a ball that's being downed / bouncing among coverers** (muff = kickers can recover).
- Returners now average a lot of fair catches ("you see guys fair catch at the 7 now" — punter on trend) [FOX16].

---

## 4. Field goals and PATs

### 4.1 Formation and protection
- Unit: LS, 2 guards, 2 tackles, 2 ends (TEs), 2 **wings** (just behind/outside the ends, set at a 45° angle),
  holder at **7–7.5 yds**, kicker. Pure man-on-gap: everyone protects **inside gap first** (inside-out), wings take
  the edge rusher and hinge. Snapper is protected (no one may line up directly over him in pro rules; he's not
  allowed to be contacted while vulnerable).
- **Operation**: snap ~0.35–0.40 s; snap-to-kick **1.25–1.35 s** standard; above ~1.40 s the edge block window opens
  [est, coaching standard].
- Kick launch angle and the line height decide block risk: low line drives get blocked at the middle; wide edge
  rushers block at the kicker's plant foot.

### 4.2 Field-goal block schemes (defense)
- **Middle surge**: big DTs (3-tech / nose types) drive the guards back to raise the line; a tall/long player at
  the middle jumps with arms up (leaping *over* the line is illegal since 2017; no pushing teammates).
- **Edge overload**: fastest DB/edge from outside the wing, aimed at the kick point ~7–8 yds deep; 6 on one side
  max (pro rule: ≤6 on either side of the snapper at the snap).
- **Safe**: a return man deep for the short kick; DBs on eligibles vs fake.
- Blocked FG rate ~1–2% of attempts; most blocks are on 45+ (lower trajectory) [est]. Blocked kick behind the line is
  a live ball, either side may advance.

### 4.3 Make rates by distance (league)
| Distance | Make % | Year / source |
|---|---|---|
| PAT (33 yds, from the 15) | **~94%** 2015–24 avg; ~96% in 2024 | AP26 / COVERS / UWM24 (pre-2015 2-yd PAT 99.2%) |
| 20–29 | ~97–99% [est] | |
| 30–39 | ~91–94% [est] | |
| 40–49 | **76.9%** (2024), 79.6% (2023), 80.4% (2022), 77.6% (2021), 80.5% (2020) | CBS24 (2024 through wk 11) |
| 50+ | **71.7%** (2024; FOX says 69.9% full season, best since ≥1991), 68.6% (2023), 68.7% (2022), 65.9% (2021), 63.0% (2020) | CBS24, FOX25 |
| 60+ | **4/15 (2024), 12/22 (2025)**; 26 of 49 all-time 60+ makes came 2021–25 | PFT26, PAINE25 |
| All FGs | ~85% every year 2020–24 | CBS24 |
| Q4 FGs | 80–87% (no strong clutch effect) | CBS24 |
- 50+ attempts rose from ~230 (2023) to ~290+ (2024 pace) [ANALYST24]; record 68-yd FG (2025). Brandon Aubrey 14
  made 50+ in 2024 (record) [GWR].
- **Kicker range model** [suggested, fits the table]: `p(make) = 1 / (1 + exp((d - d50) / s))` with d = kick
  distance (LOS + 17 for FG; PAT = 33), **d50 ≈ 58–60 yds for a league-average kicker** (where make = 50%),
  **s ≈ 5.5–6.5**. Check: d = 33 → ~98% (raw; trim to ~95% with operation failures: bad snap/hold/block ~1.5%),
  d = 45 → ~90%, d = 52 → ~78%, d = 60 → ~50%. That over-shoots 40–49 slightly (real ~78%) because of angle/hash
  and pressure — add a **hash/angle penalty** and a **miss floor** of ~2–3% at all distances.
  - Map ratings: `d50 = 48 + 0.18 × kick_power` (power 60 → 58.8, 90 → 64.2); `s = 9 − 0.05 × kick_accuracy`
    (accuracy 60 → 6.0, 90 → 4.5). Weather: headwind −1 yd d50 per 3 mph, tailwind +, cold (< 40°F) −2, altitude
    (Denver) +3. [all est; tune against the table]
  - **Max attempt range** for game management = distance where p ≈ 35–40% (situational).
- Clock: a field goal takes ≤5 s off (01-on-field).

### 4.4 PAT vs 2-point
| Metric | Value | Source |
|---|---|---|
| PAT (from the 15) | ~94% 2015–24; 96% (2024) | COVERS, UWM24, AP26 |
| 2-pt success | ~48% 2015–24 avg; 56.5% (2023), **~40–41% (2024)** lowest since 2008 | AP26, FOX24, UWM24 |
| 2-pt attempt rate | **9.8% of TDs (2024)** | UWM24 |
- Break-even: 2-pt is worth it at ≥47–48% success; the long-run league rate sits right at break-even, so
  **the choice is driven by the chart, not EV**. Standard chart uses: go for 2 when down 2, 5, 8 (late, analytics
  case: down 8 late → go for 2 after the first TD), up 1, 5, 12 (late); kick when it ties/leads by the right number.
  Down 8 late "go for 2 first" is now mainstream (AP26 explainer).
- Run vs pass on 2-pt: QB runs / designed runs convert better than drop-back passes [est, multiple analyses];
  2-pt play menu = red-zone goal-line package.

---

## 5. Fakes and trick plays
| Fake | Frequency | Success | Notes |
|---|---|---|---|
| Fake punt (all) | ~0.8% of punts (177 fakes in ~22,000 punts, multi-season sample) | ~55–60% overall [est]; **4th-and-1 runs >85%** in one small-sample analysis | RPUBS22. PP direct snap run, punter pass, snap to up-back; Lions 2024 faked from own 20 and converted; Cowboys 2024 uptick [DMN24] |
| Fake FG | rarer than fake punts, ~0.3–0.5% of FG attempts [est] | low (~30–40% [est]); "extremely unsuccessful" vs fake punts | RPUBS22. Holder run/pass, shovel to kicker |
| Surprise onside | — | gone (must be declared) | pre-2018 surprise onsides ~60% [historic, one line] |
| Kick return trick (reverse/throwback) | rare | — | XFL: reverses + fake reverses used |
- What triggers a fake (coordinator logic): punt-return unit shows **return/holdup with 2 vises per gunner** (only
  ~6–7 in the box), short yardage (≤2–3), midfield, opponent's tendency film, a mismatch on the gunner or the PP.
  Rising 4th-down aggression means more "real" go-for-it calls and fewer fakes needed [analysis].
- Defensive counter: **punt safe** personnel on 4th-and-short; vises stay home on gunners (gunner fake pass).

---

## 6. Special-teams personnel and roster
- **Specialists (3)**: K, P, LS. Kickoff specialist rare now (accuracy matters more than power under the dynamic
  kickoff). Holder usually the punter.
- **Core special teamers ("core 4–6")**: backup LB, S, CB, WR, TE, RB who play 3–4 phases (KO, KR, punt, PR) and
  15–25 ST snaps/game. Often 2–3 Pro Bowl-level ST players are non-starters (gunner/core). **Phases ≈ 18–22% of
  plays** (≈ 25–30 ST snaps per team per game in 2025 with more kick returns, fewer punts) [est].
- **Returner(s)**: KR (now heavier usage: avg ~69 returns per team in 2025 vs 32 in 2024 and 20 in 2023 [PFF26]) —
  RB-style runners with vision/contact balance suit the dynamic kickoff; PR — WR/CB with hands, decision-making,
  short-area quickness.
- **Starters on ST**: coordinators fight for them; most teams keep starting QB/OL/DL off; starting DBs/WRs as
  returners is a conscious risk choice (injury exposure).
- Positional mapping (fits positions.json `extraRoles`): Returner (RB/WR/CB/S), Gunner (WR/CB/S/LB), Holder
  (QB/P). **Missing roles**: *Vise/jammer*, *Personal protector*, *Core coverer* (KO/punt lane player),
  *Return blocker* — see Data suggestions.

### Key ratings (by ST role)
| Role | Primary | Secondary |
|---|---|---|
| K | kick_power, kick_accuracy | kickoff placement/hang control, composure, tackling |
| P | punt_power, punt_accuracy | **hang time**, directional/pin touch, operation speed, ball handling |
| LS | long_snap (velocity + accuracy + consistency) | pass blocking, speed in coverage, tackling |
| Holder | catching, ball handling (laces) | composure |
| Returner (KR) | vision, acceleration, speed, ball security | contact balance, fielding bouncers, decision |
| Returner (PR) | catching/fielding (judging punts), decision (fair catch), ball security | agility, change of direction, vision |
| Gunner | speed, acceleration, release (vs press) | tackling, pursuit, tracking, play strength |
| Vise / jammer | press/jam technique, mirror (man coverage), speed | play strength, blocking in space |
| PP | recognition, pass-pro technique, strength | ball skills/runner (fakes) |
| Core coverer | acceleration, block shedding, tackling, pursuit, leverage discipline | speed, hustle |
| Return blocker | blocking in space, positioning/angle, play strength | speed |
| FG protector | pass-pro anchor (strength), technique | height/arm length (end/wing) |
| FG block (middle / edge) | power/push (DT), get-off + speed (edge), height/length | timing |

---

## 7. The special-teams coordinator's philosophy (what to store)
A coordinator is a vector of these dials (each 0–100 or enum), plus traits:
1. **Kickoff aim** distribution: touchback / high LZ / line-drive bouncer / corner / squib. Situational
   overrides (elite returner → touchback; leading late → touchback or squib; wind).
2. **Kickoff coverage style**: *lane* (simple, few busts) vs *leverage-fit with stunts/spies* (more stops, more
   busts if players are low-recognition); number of spies; kicker as safety.
3. **Kick-return aggression**: return from the end zone? (almost never), fair-catch threshold, preferred scheme
   (man / doubles / pull / overload), direction (middle vs sideline), reverse frequency.
4. **Punt style**: distance vs hang/direction (directional vs centred), pooch/coffin-corner use from the plus-50,
   rugby use.
5. **Punt coverage**: release rules (gunner release vs double), contain discipline.
6. **Punt return mode mix**: return / holdup / block / safe; **double-vise rate** (20–62% range across teams,
   2019); punt-block appetite.
7. **PR fair-catch threshold**: safe (fair catch whenever in doubt; "never field inside the 10") vs aggressive.
8. **Fake appetite**: fakes per season (0–3 typical), conditions (yardage ≤ X, field zone, opponent unit look).
9. **FG/PAT**: max-range trust (shared with HC 4th-down logic), 2-pt chart adherence (shared with HC).
10. **Personnel policy**: starters allowed on ST (none / some / all), returner = starter?
11. **Teaching traits**: improves coverage tackling, return blocking, specialist technique (a "Specialist whisperer"
    variant of the T1 coach traits).
- Real archetypes (examples only): *Aggressive return* (e.g. Cowboys/Bills 2025 — most returns), *Field-position
  conservative* (Rams 2025 — 56% touchbacks, allowed 20.1/return), *Fake-happy* (Cowboys 2024, Lions 2024),
  *Block-oriented punt rush* (historic Ravens/Patriots style).

---

## 8. Counters (quick table)
| If the opponent... | Answer |
|---|---|
| has an elite KR | touchback (cost: 35) or high-hang corner kick + extra spy |
| kicks line-drive bouncers | drop/shuffle-drop setup, returners play short, practice short hops |
| kicks to corners | have both sides' blocks pre-built ("double-double toward the sideline"); returner takes the near side |
| doubles both gunners | fake (6-man box), or punt-block threat answered by quick operation; rugby punt |
| single-vises | gunner release battle; directional punt to the gunner's side |
| holdup rushes | longer protection (fewer gunners free) → sky/directional punt |
| shows safe on 4th-and-short | punt for real |
| middle surge on FGs | higher launch, snapper/guard down blocks; faster operation |

---

## 9. What the sim needs (first version, per unit)

Today (rulebook §19): kicks are rolls — punt net 42 ± 8 (TB to the 20), kickoffs start at the 30 ± 6, XP 95%, FG
make by distance. §20 lists "live kicking plays" and "two-point tries" as not built. Priority order:

**P1 — Rolls updated to modern numbers (cheap, now):**
- Kickoff roll under 2025+ rules: TB 20% → 35; return 74% with start ~N(29, 7) and a fat right tail (P(40+ yd
  return) ≈ 4%, return TD ≈ 0.3–0.5% [est]); short / OOB 2–3% → 40; muff/fumble ~1%. Kicking-coordinator dial
  shifts TB vs LZ share. Mean start ≈ 31.
- Punt roll split by outcome: return / fair catch / downed / OOB / TB / block, with distance from punter power and
  net from coverage. Pooch logic from the plus-50.
- FG roll from the logistic in §4.3 with kicker ratings; PAT = 33-yd FG; **2-pt try** = one goal-line play from the
  2 (offense uses its red-zone run/pass; ~48%).
- Onside roll: declared, ~6–8% (data), only when the rules allow.

**P2 — Live kickoff (22 players; reuses run blocking §16–17 and tackling §18):**
- Alignment from rules data (kick spot, cover line, setup zone 30–35, counts 5 on line + ≤4 floaters, ≤2 returners).
- Kick flight: aim point (x,y), hang time, bounce model (line drive = 1–3 bounces, knuckle = random hop), accuracy
  error from kicker accuracy; spin/wind later.
- **Release trigger**: everyone frozen until ball lands or is touched in the LZ (one event, then all go).
- Outcome table from where it lands/ends (35 / 20 / 40 / fair catch spot).
- Returner AI: the decision list in §1.7; then follow the called lane (middle/left/right) with "downhill first".
- Return blocking: man assignment by count from outside-in (blocker n ↔ coverer n), with optional doubles and a
  puller (the scheme library sets it); blocks are run blocks in space (no wedge: >2 shoulder-to-shoulder = foul).
- Coverage: each coverer has a lane + leverage (inside/outside) and fits like a run defender (spill/force);
  optional stunt pairs and 1–2 spies; kicker as last line.
- Fouls to model: holding (by either side, 10), block in the back (10), illegal block above the waist? (n/a),
  offside on the kickoff (5), kick out of bounds (40), kick-catch interference (15) on fair catches.

**P3 — Live punt:**
- Spread punt alignment; snap time ~0.8 s, get-off ~2.05 s (rating-scaled); punt flight (distance, hang, direction,
  bounce/roll; pooch backspin flag).
- Protection: slide/zone with PP counting rushers; block chance if a rusher reaches the block point before the kick.
- Gunners released at snap vs 1–2 vises (press/release duel using man-technique code §7); interior releases at
  the kick.
- Return modes: return-wall (rushers peel to wall landmarks), holdup, block, safe.
- PR decision: let bounce / fair catch / return using §3.2 thresholds; muff chance from catching + wind +
  crowding; first-touching and downing rules (kickers can't advance; first touching → receivers' option).
- Penalties: roughing/running into the kicker (15/5), illegal formation / ineligible downfield, holding.

**P4 — Live FG/PAT:**
- Protection line + wings; snap/hold quality (LS + holder ratings) → operation time; rushers (middle surge, edge)
  → block probability by operation time and trajectory; then kick roll from §4.3 with hash angle.
- Blocked kick = live ball, advance by either team; missed FG → spot of kick (or 20).

**P5 — Fakes**: fake punt (PP run, punter pass), fake FG (holder run/pass) as plays in the ST library, called
by the coordinator AI when the look and situation qualify.

---

## 10. Data suggestions

### 10.1 Rules data (extend `fsim::Rules` / Kickoffs)
```
kickoff: { style: "dynamic", kickSpot: 35, safetyKickSpot: 20, coverLineFromKickSpot: 25 (opp 40),
  setupZone: [30,35], setupMinPlayers: 9, onRestrainingLine: 5, maxFloaters: 4, noOverloadAllFloaters: true,
  maxReturners: 2, landingZone: [0,20], touchbackInAir: 35, touchbackBounceIn: 20,
  shortOrOobOffset: 25, safetyKickShortOffset: 30, touchbackWhenKickedFrom50: 20,
  fairCatch: "spot", wedgeMaxShoulderToShoulder: 2,
  onside: { declare: true, allowedWhen: "any" | "trailing" | "q4trailing", sideMax: 5 } }
punt: { touchback: 20, onlyEndMenReleaseEarly: true }
fg: { patSnapFrom: 15, twoPointFrom: 2, defMaxOneSideOfSnapper: 6, leapingFoul: true, missedFgSpot: "kick-spot-or-20" }
```

### 10.2 Scheme library — special teams (one entry per coordinator style; mirrors schemes.json shape)
```
{ "id": "st_field_position", "label": "Field-position (conservative)",
  "kickoff": { "aim": {"touchback": 45, "highLZ": 25, "bouncer": 15, "corner": 15, "squib": 0},
               "coverage": "lane", "spies": 1 },
  "kickReturn": { "scheme": {"man": 50, "double": 30, "pull": 20}, "direction": {"middle": 60, "side": 40},
                  "returnFromEndZone": false, "fairCatchMinSpot": 25, "reverseRate": 0 },
  "punt": { "style": "hangDirectional", "poochFromOpp": 45, "rugby": false, "doubleGunnerRelease": "standard" },
  "puntReturn": { "modes": {"return": 35, "holdup": 50, "block": 5, "safe": 10}, "doubleViseRate": 40,
                  "fairCatchCushionYds": 6, "neverFieldInside": 10 },
  "fakes": { "puntFakePerSeason": 0.5, "fgFakePerSeason": 0.1, "maxYardsToGo": 2 },
  "fgPolicy": { "rangeTrust": -2 /* yds vs kicker's 50% line */ },
  "personnel": { "startersOnST": "some" } }
```
Other preset styles: **Aggressive return** (aim LZ-heavy; return pull/overload, fairCatchMinSpot 35, holdup 30 /
return 60), **Block-and-pressure** (puntReturn block 30, edge FG block), **Gadget** (fakes 2–3/season, reverses,
rugby punts), **Balanced**.

### 10.3 Game plan (weekly) — special-teams section
- Kick-to/away-from: kick away from returner X (directional), touchback vs this KR (yes/no).
- Their KO tendencies (scouted): aim mix, coverage style → our return call bias.
- Their punt return tendencies: double-vise rate, block rate → our protection call / fake trigger ("fake if they
  show 6-man box on 4th-and-≤2 between our 35 and their 45").
- Their punt team: punter hang, gunner quality → our PR mode and fair-catch cushion.
- Our FG max range this week (weather/venue adjusted), PAT/2-pt chart overrides.
- ST depth chart by phase: KO (11), KR (11), punt (11), PR (11), FG/PAT (11), FG block (11), plus "safe" units.

### 10.4 Position data (positions.json additions)
- `extraRoles` add: **Vise** (CB/S/WR), **Personal protector** (LB/S/RB/FB), **Core coverer** (LB/S/CB/WR/TE/RB),
  **Return blocker** (TE/LB/RB/FB/S).
- New ratings (or derive): `hang_time` (P, separate from punt_power), `kickoff_placement` (K), `fielding`
  (judging/catching kicks for returners, or reuse catching + a decision rating), `block_shed`, `blocking_space`
  (vs `pass_block`/`run_block`), `release` (exists for WR) and `press` (CB) reused for gunner/vise.
- Role weights (suggested): Vise {press 5, man_coverage 4, speed 3, strength 2, blocking_space 2}; PP {awareness 5,
  pass_block 4, strength 3, carrying 1}; Core coverer {acceleration 4, speed 4, block_shed 4, tackling 4, pursuit 3,
  awareness 2}; Return blocker {blocking_space 5, awareness 3, strength 3, speed 2}.

---

## 11. Rulebook gaps (priority order)
1. **Kick rolls are pre-2024**: kickoff "30 ± 6" should be the 2025+ triangle (TB 35 / return ~29 / short 40), mean
   ~31; XP 95% fine; punt roll has no fair catch/return split; no blocked kicks. (Rolls are cheap — do first.)
2. **Two-point tries** missing (§20) — needed before any late-game chart AI.
3. **4th-down chart** uses "FG if ≤57 yds" fixed; should be the kicker's rating-based range (+ weather) and the
   go/punt decision should see expected punt net.
4. **No live kickoff**: needs frozen-start alignment, landing trigger, landing-zone outcome table, returner decision
   AI, return blocking (man/double/pull) and coverage fits. Reuses §16–18 blocking/tackling.
5. **No live punt**: protection with PP, gunner vs vise duel, return modes, PR fair-catch logic, muffs/first touching
   /downing.
6. **No live FG/PAT**: operation time, block chance, blocked-kick live ball.
7. **Kick penalties** not modelled: roughing/running into kicker, KCI, illegal wedge, ineligible downfield on punts,
   leaping, defensive >6 on one side.
8. **Fakes** absent (punt/FG fake plays + coordinator trigger).
9. **Onside** as structured data (declared, allowed when) and the onside alignment.
10. **Clock**: kickoff clock starts only on a legal touch in the field (fair catch → no time off); FG ≤5 s.
11. **Weather** (wind/cold/altitude) on kick distance and accuracy.
12. **ST roles & ratings** missing in data (vise, PP, core coverer, hang time).

---

## Sources
- [PFT26] https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/nfl-had-74-5-percent-of-kickoffs-returned-in-2025-after-only-32-8-percent-in-2024 — 2025 return rate 74.5% vs 32.8%; 137 fewer punts.
- [PFT26b] https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/nfl-kickers-went-12-for-22-on-field-goals-60-yards-and-longer-in-2025 — 60+ FGs 12/22 (2025), 4/15 (2024).
- [PFF26] https://www.pff.com/news/the-data-behind-the-nfls-kick-return-revolution — returns per team 20/32/69 (2023–25), avg start 30.2/31.0, 40+ returns, drive outcomes by kick result, Rams 56% TB.
- [SIS25] https://www.sportsinfosolutions.com/?p=8292 — 2024 TB 65%, 2025 wk1–4 TB 17%, hang time 3.86→3.37 s, non-normal kicks 7%→28%, return start 29.
- [NFL25] https://www.nfl.com/news/nfl-sees-surge-in-returns-with-new-dynamic-kickoff-onside-kicks-remain-concern — 2025 midseason returns 79%, onside <5%, kicker tackles.
- [RINGER24] https://www.theringer.com/nfl/2024/9/12/24242868/nfl-2024-new-dynamic-kickoff-definitive-guide — alignment, week-1 2024 data, knuckle bouncers, directional kicks, returner positions.
- [RAMS25] https://www.therams.com/news/nfl-dynamic-kickoff-continues-to-evolve-how-rams-special-teams-is-adapting-with-it — Blackburn on doubles, overloads, boundary returns.
- [SUMER24] https://sumersports.com/the-zone/the-new-nfl-kickoff-rule-xfl-kickoff-study/ — XFL charting: setups, schemes (pull best), coverage fits/stunts/spies, kick zones.
- [ESPN24] https://africa.espn.com/nfl/story/_/id/40647523/nfl-kickoff-rules-changes-do-coaches-players-expect — coaches' expectations (Toub quote).
- [SN25] https://sportsnaut.com/new-nfl-kickoff-rules-return-stats-week-1 — touchback ~73% baseline, early 2025 TB 63.5% (first 15 games).
- [CBS25] https://www.cbssports.com/nfl/news/nfl-plans-to-boost-onside-kick-success-rate-after-all-time-low-excitement — onside 2018–23 8.7%, 2024 3/50.
- [RG26] https://rg.org/news/football/nfl-onside-kicks-0-for-22-no-recovery-2026-dynamic-kickoff — 2026 onsides 0/22 (search snippet only; page blocked).
- [AP24] https://www.washingtontimes.com/news/2024/sep/3/new-rules-led-to-more-kickoff-returns-and-no-hip-d/ — 2023 return rate 21.8%, 2024 avg start ~30.
- [CBS24] https://www.cbssports.com/nfl/news/nfl-kickers-missing-more-field-goals-than-normal-in-2024-comparing-current-numbers-to-previous-seasons — FG% 40–49 / 50+ / overall 2020–24.
- [FOX25] https://www.foxsports.com/stories/nfl/after-historic-long-fg-rate-will-nfl-kickers-punished-success — 50+ 69.9% in 2024, best since 1991.
- [ANALYST24] https://theanalyst.com/2024/10/nfl-kickers-matter-more-than-ever-before-in-2024 — 50+ attempt volume rising.
- [PAINE25] https://neilpaine.substack.com/p/nfl-kickers-just-keep-getting-better — 60+ history; 68-yd record.
- [GWR] https://www.guinnessworldrecords.com/world-records/102249-most-field-goals-converted-50-yards-or-more-nfl-season — 14 made 50+ in a season.
- [UWM24] https://bracketology.engr.wisc.edu/nfl-analytics-recap-of-the-2024-regular-season/ — 2024 2-pt ~40%, 9.8% attempt rate, PAT 96%.
- [FOX24] https://www.foxsports.com/stories/nfl/why-nfls-two-point-conversion-rate-15-year-low — 2-pt 41% (2024), 47.5% long-run, PAT 94%.
- [COVERS] https://www.covers.com/nfl/key-numbers — PAT 94.1% since 2015 vs 99.2% before.
- [AP26] https://www.ksat.com/sports/2026/11/04/the-math-behind-why-some-teams-go-for-2-when-down-8-in-the-nfl/ — since 2015: PAT 94.4%, 2-pt 48%; down-8 logic.
- [PFT25] https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/punts-are-at-an-all-time-low-with-nfl-teams-averaging-3-5-punts-per-game — punts 4.2/3.8/3.5 per team-game.
- [AP25] https://www.castanetkamloops.net/news/NFL/591808/NFLs-fourth-down-revolution-and-new-rules-lead-to-record-low-punts-in-2025 — 3.54 punts/game, 837 4th-down tries (snippet).
- [SK25] https://www.sportskeeda.com/nfl/team-stat/net-average-punt-yards-leaders — 2025 team net punting leaders.
- [GWR-NET] https://www.guinnessworldrecords.com/world-records/87745-highest-net-punting-average-season — net record 46.0 (2016).
- [FI16] https://fantasyindex.com/2016/06/14/factoid/punt-return-touchdowns — NFL fair catches ~477 → ~607 per season.
- [538] https://fivethirtyeight.com/features/is-college-football-abandoning-the-punt-return/ — college fair-catch >1/3 of punts by 2020.
- [FOX16] https://www.foxsports.com/stories/nfl/how-nfl-return-men-became-an-endangered-species — returner decline, fair-catch culture.
- [PFFGV] https://www.pff.com/news/specialists-week-gunner-vs-vise — gunner vs vise matchup, double-vise trade-off.
- [NFLOPS19] https://operations.nfl.com/stats-central/stats-articles/visualizing-the-special-teams-gunner — double-vise rates (Dolphins 62%, Saints 20%, 2019; via search snippet, page now 404).
- [XANDO] https://www.xandolabs.com/?p=11751 — spread punt protection / PP calls (coaching blog); also "Gung Ho" kickoff fit scheme https://www.xandolabs.com/?p=59591.
- [FOURVERTS] https://fourvertsfootball.com/what-is-a-personal-protector-in-football/ — PP role.
- [RPUBS22] https://rstudio-pubs-static.s3.amazonaws.com/991536_2ca400d45f744347bd6fac7537718ce8.html — fake punt/FG conversion analysis (small samples).
- [DMN24] https://dallasnews.com/sports/cowboys/2024/11/21/whats-led-to-cowboys-fake-punt-uptick-heres-the-reasoning-behind-special-teams-gambles — Cowboys fake-punt reasoning.
- Rules: `E:\football\docs\research\pro-rules\01-on-field.md` (DK24, DK25, RC26, FZ26 there).
