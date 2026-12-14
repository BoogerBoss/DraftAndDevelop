# Unreal animation for the football game: best practices, samples and how shipped sports games do it

Researched 2026-12-13 for the football game (UE 5.8, C++ only, sim-driven, SM5, Windows). Builds on `contact-physics-best-practices.md` (active ragdolls, flings) and `contact-ownership-design.md` (who owns what during contact); it does not repeat them.
Sources are listed at the end in three groups: **[E#]** engine docs and talks, **[S#]** samples, packs and licenses, **[G#]** shipped games and studio talks. Every source was fetched and read by the research. "(inference)" marks a point that is my reading, not a source's statement. "Unverified" marks what couldn't be confirmed. Epic's docs site now serves pages labelled UE 5.9; a few details may be a step ahead of 5.8.
The current-setup notes in section 8 come from the local repo copy at `dbb0c45` (Dec 10), which may be behind Rob's PC.

## 1. The short answer

- **The game is already on the right track.** It motion-matches with Pose Search over the Game Animation Sample's (GASP) sparse locomotion, feeds the search the sim's own path (last second from the sim, next second from the look-ahead), holds the clip's root in place and pins feet with its own IK, all in a C++ anim instance with no Animation Blueprint. That is close to Epic's recommended pattern and better than gamepad prediction (section 8).
- **Biggest cheap wins, in order:**
  1. Inertialization instead of crossfades for every clip change.
  2. Stride and orientation warping driven by sim speed and facing-vs-velocity, so backpedals, shuffles and kick-slides don't slide.
  3. Choosers that switch databases by job (route running, backpedal, pass set, carry, pursuit).
  4. The Animation Budget Allocator plus never-skip flags for the ball-side players.
  5. A vertex-animated crowd (AnimToTexture).
- **For contact, copy Madden's loop at small scale**: the sim picks the outcome, Unreal picks a short opening clip by situation, physics or the clip plays it, then a follow-up clip is picked from the sim's result. GASP 5.8's tackles, takedowns, powered ragdoll and motion-matched get-ups are the starting asset set for this.
- **Nobody sells a full American football mocap set for the UE5 mannequin.** The two football packs on Fab are thin. The library will be GASP 5.8 + generic athletic and stumble packs + free sports mocap + Rob's own captures (Rokoko already, plus a two-person method for line play and tackles).
- **Licenses:** everything Epic-made (GASP, Lyra, City Sample, Paragon) is fine in a commercial Unreal game but treat it as Unreal-only and never ship raw files. Fab Standard packs are commercial-OK in any engine. Mixamo is royalty-free in games. Avoid the non-commercial research sets (LAFAN1, Bandai Namco) in the shipped game.

## 2. Unreal systems and best practices (UE 5.4 to 5.8)

### 2.1 Where animation logic runs
- **Keep animation work off the game thread.** Epic calls Event Graph logic "the most expensive part" of an AnimBP; do the work in the thread-safe update, read game state through Property Access, and pull data in rather than push it [E8][E9]. In C++, the equivalent is an anim instance proxy updated on the worker thread, which is what the game's `FFootballAnimProxy` already is (section 8).
- **Root-motion extraction forces the anim update onto the game thread**, because character movement isn't multithreaded [E8][E30]. The sim owns position, so never extract root motion into actor movement. Keep root motion enabled on the clips as data: motion matching and stride warping need it [E13][E25].
- **Multithreaded animation update** must be on at project level for parallel update to run [E12] (tentative forum answer; check the setting in the project).
- **Linked anim layers** (Lyra's `ALI_ItemAnimLayers`) swap whole behaviours per item; layers blend only by inertialization [E10][E11][E31]. The game has no AnimBP, so this applies only as a pattern: one behaviour set per role (carrier, QB, lineman stance, defender).
- **UAF / AnimNext (Unreal Animation Framework)** is Experimental. In May 2026 Epic staff said not to use it in production, nothing is scheduled for 5.8, general use is about a year away, there are no docs, and **montages are not supported** [E5]. **Don't plan on it before UE6** [E5][E21].

### 2.2 Motion matching (Pose Search), Choosers, Mover
- **Setup:** a Schema sets the channels (Pose, Trajectory, Velocity, Heading, Phase and others); a Database holds the clips; the search costs the sum of its channels, so use few channels and samples. Epic's example weights Trajectory 3.0 against Pose 1.0. Locomotion clips must have root motion [E13].
- **Speed settings:** PCAKDTree search (VPTree is experimental), Data Padding, Search Throttle Time, the Should Search flag, notify filtering; *Block Transition* and *Exclude From Database* notifies control where the search may enter a clip [E13].
- **Cost:** one community profile (UE 5.7) measured ~0.25 ms per character for the search vs ~0.008 ms for a state machine, but total animation time per character was close (0.50 vs 0.43 ms) because other nodes dominated [E22]. For 22 players that's about 5.5 ms of worker time unthrottled (inference): throttle searches and use the budget tools.
- **Sparse beats dense for a small team.** Epic's Dustin DeVoe argues for small, sparse databases plus warping, and introduces "Stitching" [E23]. GASP 5.7 added a smaller ~400-clip locomotion set [E1].
- **Choosers** (Experimental) pick which databases to search by context; 5.8 adds an improved Pose Match column and one Chooser can hold several databases [E2][E19]. GASP forces an interrupt when the core state changes [E14].
- **Trajectory from something other than CharacterMovement:** `IPoseSearchTrajectoryPredictorInterface` (Predict, GetCurrentState, GetVelocity, GetAngularVelocity, GetGravity) lets any object supply the future path [E15][E16]. It runs on the anim worker thread, so the predictor must only read an immutable snapshot (Mover's own predictor crashed by mutating state there) [E17].
- **Multi-character Pose Search Interaction** (shoves, tackles, takedowns from every angle, searched with *Motion Match Multi*) shipped in GASP 5.8 [E2], but its function library is marked experimental, "may be removed without notice", not for production [E18][G42].
- **Mover** is still Experimental (it missed Beta in 5.8) and is meant to replace CharacterMovement [E20][E21]. **Not needed here: the sim is the movement system.**

### 2.3 Warping: making clips fit the sim's speed and direction
- **Stride Warping** scales foot spacing to the body's speed (needs root-motion clips) [E25].
- **Orientation Warping** turns the legs toward the travel direction while the spine keeps the upper body facing forward, up to 180° from one forward clip [E25]. Facing-vs-velocity from the sim is exactly the input for DB backpedals and shuffles and linemen's kick-slides (inference).
- **Slope Warping** is still in development (test only) [E25]. Not needed on a flat field.
- **Offset Root Bone** lets the mesh drift from the capsule and settle back [E14][E28]. Its settling is **frame-rate dependent** (Epic reproduced jitter in 5.7.3, UE-367301, and won't fix the AnimBP node) [E27], and URO reportedly breaks motion-matching rotation with it [E29]. Use your own fixed-timestep spring for any visual offset (inference from [E27]).
- **Motion Warping component:** root-motion montages with warp windows filled by `AddOrUpdateWarpTarget`; Skew Warp lands the character at a target, Facing only turns it [E26]. Epic's examples: a vault ending at hand contact, a punch ending at impact [G40].
- **Root motion vs in-place, for this game:** keep root motion as data, run in Ignore or No Extraction, and draw the body at the interpolated sim position. For paired contact, take Motion Warping's idea rather than the component: pick the clip and start time so contact lands on the sim's contact frame, then apply a small visual offset that decays to zero (inference; matches the contact design's "warping only on the approach").

### 2.4 Blending
- **Inertialization** is a post-process node: once its blend starts the outgoing pose is no longer evaluated, so it's cheaper than a crossfade and handles abrupt changes well. Place it before additives and IK. Repeated interruptions degrade it [E31].
- **Dead Blending** (Daniel Holden, UE 5.3) extrapolates the outgoing pose; better for very different poses and frequent switches but still Experimental [E31][E32].
- **Sync markers** on left and right foot plants keep jog, run and sprint in step when blended by speed; use *Always Leader* for starts and stops [E36].
- **Montages and slots:** a new montage in a slot group interrupts the active one; use *Layered blend per bone* for upper-body actions over locomotion legs [E34][E35].
- **Blend spaces:** leave grid snapping off, use per-axis spring smoothing, watch for thin red triangles after auto-placement [E33].
- The sim causes sudden state changes (snap, contact, a juke flipping direction), so **inertialization should be the default transition everywhere** (inference).

### 2.5 Control Rig, IK Rig and the Retargeter
- **Full Body IK** is a "procedural adjustment tool" for ground alignment and reaching; cost rises with iterations [E37]. 5.7 added a Foot Placement Control Rig node; GASP pins feet with a Leg IK node [E1][E14]. Community cost: ~0.08 ms per character [E22].
- **5.8:** Control Rig Physics moved to Beta, with a new particle Dynamics solver quoted as five times faster [E3].
- **Retargeter (5.6+):** an op stack (Pelvis Motion, FK Chains, Root Motion, Remap Curves, Run IK Rig, plus Retarget Pose, Pin Bones, Stretch Chains and others; IK sub-ops Floor Constraint, Speed Plant, Stride Warp) [E38]. **Override Sets replace Retarget Profiles**, can be driven at runtime and apply to batch export [E39]. Auto-retarget generates the IK Rig and retargeter from a biped template; Mixamo isn't named, so expect to fix chains and T-pose vs A-pose by hand [E40].
- **For this game:** players are already on the mannequin, so new libraries are retargeted **offline in batch**, never at runtime. Runtime IK only for contact cosmetics near the ball (hands on the ball, arms on the carrier, foot plants) (inference).

### 2.6 Performance: 22 players and a stadium crowd
- **Animation Budget Allocator** (plugin): `USkeletalMeshComponentBudgeted`, `a.Budget.BudgetMs` (default 1.0 ms, set per scalability level), `SetComponentSignificance` with flags like never-skip and force-interpolate, debug with `a.Budget.Debug.Enabled`. Epic recommends it over plain URO [E42][E8].
- **URO** (update rate optimization): ~15 Hz or lower at distance [E8]; watch the motion-matching rotation issue [E29].
- **Significance Manager** only scores objects; it doesn't save time by itself [E43].
- **Equipment (helmet, pads):** Leader Pose is cheapest on the game thread; Copy Pose runs a graph per part; Mesh Merge is cheapest to render but loses morphs [E45][E46].
- **LODs:** bones to remove per LOD, max bone influences; check with `FORCESKELLOD` [E47]. ACL compression is default since 5.3 and over 30% smaller [E48][E49].
- **Because the sim decides everything, a lower anim update rate costs only smoothness, never results** (inference). So: never-skip for ball carrier, QB, the player you control and current contact participants; let far-side linemen interpolate.
- **Crowds:**
  - **Vertex animation textures via AnimToTexture** (City Sample's distant crowd is vertex-animated static meshes driven by Mass) is the proven, low-risk route; Epic staff still call it "the recommended solution for large-scale character animation" [E50][E51][E53][G47]. Bake 16-bit, power-of-two textures to avoid stepping [E50].
  - One UE5 indie shows up to 18,000 VAT characters with 3 LODs at about 1 to 2 fps cost on an RTX 2060 [G48].
  - **Mass + Instanced Skinned Mesh** (5.6+, MetaHuman Crowds in 5.8) is the newer path; Experimental, no AnimBPs, may have bugs [E52][E54]. Prototype only if close-up crowd variety is wanted.
  - **Animation Sharing plugin** evaluates a few shared state buckets and copies poses to many followers [E44]; an option for sideline people and front rows.

### 2.7 Getting out of physics, from the animation side
- **Pose Snapshot** after physics has run, then blend into a get-up; the snapshot is taken at the current LOD [E55].
- **Motion-matched get-ups** blend from the ragdoll pose into animation in GASP 5.8 [E2]. Recipe for this game (inference): snapshot the settled pose → motion-match from a "lying" database → inertialize into the next sim-driven state. (The contact design's step 14 already plans this.)

## 3. How shipped sports games and leading studios do it

### 3.1 Madden NFL and College Football
- **The architecture is a loop:** a selector (N-Teract) picks an opening clip from positions, intended direction and nearby players → Frostbite's driven ragdoll attempts it → bodies collide → a second selector (PTM) picks the follow-up (fall, stumble, recovery); it can repeat in one interaction. EA names "N-Teract, PTM, and motion matching" as the selectors [G4]. "Nothing is visually scripted" is marketing [G4].
- **Content comes in situation-keyed families, in big numbers:**
  - Madden 23 "Hit Everything": 3,500+ new animations (hitting the pile, stand-up tackles, mid-air knockouts, add-on blocks); 360° cuts at any moment [G5].
  - Madden 24 rebuilt the skeleton (SAPIEN), which upgraded old clips at once; 1,700+ tackles added or adjusted; **tackle choice by defender size, strength and momentum** (small defenders take legs, big men wrap and drive); blockers join gang tackles and double teams on the fly [G6].
  - Madden 26: 700+ new tackles; physics-driven catch tackles, stiff arms and trucks; pass blockers get their own locomotion; **a leverage system picks block clips from who has head position in the gap**; play-action blocking reuses run-block targeting so fakes look like runs; **AI defenders must turn their head to the ball before a catch attempt** (fewer "psychic" picks); 500+ QB animations in 40 QB "recipes" (3 base arm slots, 9 ball holds, signature off-platform throws only for matching players and situations); 4,000+ celebration "elements" across 20 celebrations [G1][G2].
  - Madden and College Football share one locomotion tuning set: top speed matched to real 40 times ("a 4.2 is a 4.2"), ratings drive acceleration and change of direction [G1].
  - College Football 25: 400 blocking clips; wear-and-tear get-ups by body part and severity; one-foot sideline catches; walk-to-the-line clips [G8]. College Football 26: 700+ clips for block steering; impact blocks by weight class, ratings and momentum; **QBs under 60% health show it before the snap** (shoulder roll, arm shake, kicking out a sore leg); DBs without eyes on the ball react late [G9].
- **Capture method for Madden is not public** in what was found; EA films live college games as reference [G11][G12].

### 3.2 EA FC (FIFA)
- HyperMotion (FIFA 22): full 11v11 matches in Xsens suits; ML-Flow learned from 8.7 million frames to generate stride and cadence adjustments in real time (no technical detail; partly marketing) [G13].
- HyperMotionV (FC 24): volumetric capture from stadium cameras across 180+ real matches; "over 11,000" animations; AI Mimic recreates signature running for about 1,200 players [G14][G15].
- **AcceleRATE assigns acceleration archetypes** (Explosive, Lengthy, blends) from Acceleration, Height, Agility and Strength; Kinetic Shielding is a reusable two-player contact family whose strength scales with the Strength gap [G14].

### 3.3 NBA 2K
- ProPLAY (since 2K24) turns broadcast footage into animations; 2K25 counts 9,000 animations including 1,300 off-ball clips with 150 signature motion styles; the dribble engine replaced "manually programmed, pre-scripted transitions" with "one holistic, dynamic piece of motion" [G16].
- 2K26: "dynamic lower-body pose matching" plants feet to kill skating on launches, plants and cuts; collisions are now "system-driven rather than scripted" [G17]. Motion styles change acceleration, gated by ratings [G18].

### 3.4 Others worth copying
- **WWE 2K:** interactions are authored per relative position (attacker at the head, left arm, right leg; face-up and face-down sets). "If they're not shot well, moves will start in one spot and end in a different spot." [G21]
- **Maximum Football (UE5, small team):** clips kept deliberately short so they never take control away; big hits go to ragdoll with chosen joints stiffened, ragdoll ends after the body lands and bounces, then a de-penetration pass; tackle clips picked from velocity, weight, direction and attributes, then adjusted by physics; constrained ragdolls on dozens of players are "really heavy" even on PS5, so physics is a toggle [G23][G24].
- **Football Simulator (Refactor Games, Unity):** captures its own tackles, dives, catches and celebrations with a 12-sensor Sony mocopi kit, about 20 minutes from recording to testing in game; stock packs "hit a creative ceiling" [G25]. Which code of football isn't stated (unverified).
- **Rematch (Sloclap, UE5 soccer):** hand-crafted animation for weight and momentum, blended by context; "credible" beats rulebook-accurate [G28].

### 3.5 Motion matching lessons from the studios that built it
- **For Honor (Simon Clavet, 2016):** state machines with hand-cut start/loop clips don't scale; cost each candidate frame against predicted future trajectory plus pose and velocity; match only a few bones (feet); a kd-tree for speed; trajectory warping and foot locking clean up [G29].
- **Dance cards** (Kristjan Zadziuk, Ubisoft): a scripted capture routine at walk, jog and run covering starts, stops, turns, accelerations and snaking; "the fewest moves that provide the most coverage"; first test used 10 to 15 minutes of data [G30].
- **O3DE:** sustained high match cost means missing data, so record more; search a few times a second and don't jump if the current clip is close to the best [G31].
- **Learned Motion Matching (Ubisoft La Forge):** replaces databases with three small networks, ~590 MB → ~17 MB; motion matching doesn't combine clips, and transitions need inertialization [G32].
- **The Last of Us Part II:** Naughty Dog's own abstract describes early excitement, then frustration and "serious concern" before shipping [G33].
- **Sim vs animation reconciliation (Daniel Holden)**, the most relevant piece for this game: options range from doing nothing (motion matching drifts back toward the trajectory) through snapping, damped velocity-limited correction and clamping max deviation, to foot IK. Recommendation: velocity-limited adjustment plus a clamp, position and rotation tuned separately; a little foot sliding is less visible than broken poses [G34].

### 3.6 Paired and interaction animation
- The basic technique is align then play one shared clip [G43]. Pitfalls: a clip per combination for multi-target hits, clips that can't be interrupted, and clipping when they are [G43]. Best when the outcome is fixed anyway, which is true here because the sim already decided it (inference).
- **Unreal options:** Motion Warping windows [G40]; the Contextual Animation plugin (roles, one montage per role, selection by cone and distance, motion warping to scene points; server-authoritative, as of 5.3) [G41]; Pose Search Interaction (experimental) with "islands" and hysteresis so starting an interaction is harder than staying in one [G42].
- **Variant counts in shipped titles:** Madden 3,500 (Hit Everything), 1,700+ (24), 700 (26); College Football 400 blocking (25), 700+ block steering (26); WWE ~2,000 a year on a multi-year library [G1][G5][G6][G8][G9][G21]. Selection keys seen publicly: relative position and facing, size and weight class, momentum, leverage, ratings, and whether the player can see the ball.

### 3.7 Stadium crowds
- Public AAA detail is thin. Madden 21 places crowd members one-to-one from seat data (also used for spatial audio), and sideline people react and dodge [G44]. Film practice (Ferdinand's bullring, 15,000+ seats): cull against a padded frustum, bucket by distance, lock each agent's detail tier once it appears during a camera move [G50].

## 4. Samples, packs and mocap sources, with licenses

License notes are summaries of the pages read, not legal advice. Prices change: check live.

### 4.1 Epic's free samples

| Source | What you get | Fit | License for a commercial UE game |
|---|---|---|---|
| **Game Animation Sample (GASP), 5.8 update** | 500+ motion-matched clips (original) plus ~400 more in 5.7; 5.8 adds shoves (target ragdolls), **tackles (both ragdoll)**, takedowns (standing, walking, running, all approach angles), a powered-ragdoll pawn (fall protection, injury, flailing, rolling) on the Physics Control Component, **motion-matched get-ups**, slope locomotion, Pose Search Interaction assets, a Chooser Pose Match column [S1][S2][S3] | **Very high**: locomotion is already in use; the contact set is the core loop | Epic Content License: ship cooked inside the project (§3a), no raw/source redistribution (§4) [S6]. Whether GASP carries the Unreal-only designation is unverified (its Fab page showed no label) [S5]; **treat it as Unreal-only**. GASP's blog says indies are free to use the animations with or without the Blueprints [G35] |
| GASP docs | Database chooser, traversal, retargeting to your mesh from `UEFN_Mannequin` with an `ABP_GenericRetarget` entry [S4] | High, as the reference setup | As above |
| **Lyra Starter Game** | Linked anim layers, thread-safe update with Property Access, distance matching into stride warping, orientation warping, turn in place [S12] | High as a pattern | Epic sample content; a non-staff forum reply says usable in sold UE projects [S11]; Unreal-only status unverified |
| **City Sample** | Mass crowds: animated MetaHumans near, vertex-animated static meshes far [S13] | Stadium crowd pattern | Listed as "UE-Only Content" [S9]; MetaHuman content is Unreal-only [S6] |
| Paragon assets | Fantasy characters and animations | Low (some hit reactions) | Commercial in UE projects, no Paragon IP or names; treat as Unreal-only [S9][S10] |
| Fab limited-time free content | Partner packs free every two weeks [S15] | Occasional | Per listing |
| Content Examples, Stack O Bot | Not checked | – | Unverified |

**Epic Content License in short** [S6]: object-code distribution inside a project is fine; rendered video and images are free to share; no source-format redistribution except to your own contractors; content designated Unreal-only (MetaHumans, Megascans under a UE plan) stays in Unreal products; "NoAI"-tagged content can't go into AI training sets; no attribution needed. **No sports-betting clause was seen.** The catch: never re-export Epic content to another engine or ship it as raw FBX (for example in a modding kit).

### 4.2 Fab and Marketplace packs

**Fab Standard License (third-party content)** [S7][S8]: commercial use allowed, "usage is not limited to Unreal Engine", no resale or free redistribution, no credit required; Personal tier at ≤ $100k revenue in the last 12 months, Professional above. A NoAI tag exists. Fab listing pages, as fetched, showed no price and an empty license field: read the live page.

| Pack (seller) | What you get | Fit |
|---|---|---|
| White American Football Player Animated (Code This Lab) | 22 clips: throw, catch, snap, kickoff, evades, run with ball, strafes, 180° turns, celebrations. **No tackles or stances.** 3ds Max Biped, "Rigged To Epic Skeleton: No" [S21] | Low to medium |
| American Football Player MegaPack Modular (Evin Store) | 60 unnamed clips on the Epic (UE4) skeleton [S22] | Unknown: ask the seller for the clip list |
| Mocap Actions & Balance Pack (Howlghoul) | 159 clips on unmodified UE5 Manny: loss of balance and recovery, pushes, sprint starts and stops, root motion and in-place, 60 fps [S27] | **Medium to high** for stumbles after contact |
| Mobility Pro (MoCap Online) | 223+ locomotion clips with retargeters to Manny, source FBX [S28] | Medium (base locomotion) |
| Ultimate Soccer-Football Motion Set (Maxdesign-3D) | 150+ soccer clips; listing says "Generated with AI: Yes" [S24] | Medium for kicks; judge quality |
| Action Animation (Vicon Mocap) (Gamma Studio) | 138 clips incl. 58 deaths and 26 paired attacker/defender clips [S26] | Low to medium (paired structure, falls) |
| Motion Matching Male Locomotion Set | 86 root-motion clips built for motion matching [S30] | Medium, old |
| Stridecraft / Vertexcraft (FilipeTessaro) | GASP locomotion on any mesh; a vertex-animation baker for GPU crowds (5.6 to 5.8) [S19][S20] | Tooling; Vertexcraft for the crowd |
| "GASP Animations Retargeted to UE5 Mannequin" (unaffiliated uploader) | ~1,378 GASP clips already on Manny [S18] | Saves retargeting, but it's redistributed Epic content: check against §4 before relying on it [S6] |

No rugby pack could be verified, and a forum request for American football animations got only "try Mixamo" [S23].

### 4.3 Mocap libraries, datasets and tools

| Source | Fit | License for a commercial game |
|---|---|---|
| **Mixamo** | Medium (catches, taunts, celebrations; the current throw fallback) | Official FAQ: royalty-free in commercial projects including games; needs an Adobe ID [S35]. A community FAQ (not Adobe staff) says no raw-file redistribution and no ML training [S36]. Ship cooked only |
| **Xsens / Movella free sports data** | **High**: lists American Football among the sports [S62][S63] | **Unverified**: neither page states terms. Read the download's terms before shipping |
| **Anderson Rohr free packs** (Gumroad) | Medium: soccer (21 clips) and basketball (23 clips) on UE5 Manny, 60 fps [S59][S60][S61] | Free for personal and commercial use, no attribution, no standalone redistribution |
| Rokoko Motion Library / 12 free sports clips | Medium | Library clips usable in commercial projects; license lasts while the account is active; no redistribution; no AI training [S41][S42][S44] |
| **Rokoko Vision 3.0** (video AI mocap) | Single performer drills (stances, kicks, jukes); no multi-person; exports to Manny [S43] | You keep rights to your content, but Rokoko may use it to improve services [S41]; commercial use per tier not spelled out, **check before buying** |
| **Move.ai** | Move One (iPhone, single person): Standard $50/month ($35 annual) is the **cheapest commercial tier**; Personal is non-commercial. Multi-person only in Move Pro Enterprise [S45][S46] | Move AI owns the output and licenses it to you royalty-free; no training on output; Move may train on your videos; games not named explicitly [S47]. **Check before buying** |
| **Plask** | Video mocap with **multi-person on all plans** ($18 to $50/month) [S55] | Commercial terms not on the pricing page: unverified |
| DeepMotion | Video mocap, multi-person job type | Free tier non-commercial; paid plan for commercial [S53] |
| Radical | Video mocap | Unverified [S54] |
| **Cascadeur** | **High** for hand-keyed tackles, dives and catches with physics assist, and cleaning mocap | Free: non-commercial; **Indie $96/year: commercial under $100k revenue**; Pro $396/year [S56] |
| MoCap Online | 2,000+ clips; **Stadium Crowd pack: 108+ cheers, claps, reactions, $34.99** [S31][S34] | Commercial games OK if clips can't be extracted; a Commercial License needed at $1M gross or 1M users; no AI use [S32][S33] |
| Reallusion ActorCore | Large store; "FootballMoves" is soccer [S40] | Commercial games OK if compiled; no AI training under Standard [S37][S38] |
| CMU mocap database | Low (old, noisy, no football) [S50] | Commercial products OK, no reselling the data [S48][S49] |
| Truebones free library | Unknown [S58] | Unverified |
| **Bandai Namco Motiondataset** | Reference only | **CC BY-NC 4.0: not for a commercial game** [S51] |
| **Ubisoft LAFAN1** | Good reference for falls, get-ups, push and stumble | **CC BY-NC-ND 4.0: not for a commercial game** [S52] |

**AI and data clauses:** no ML training on assets from Mixamo (community FAQ), Rokoko, Reallusion, MoCap Online or Move outputs [S36][S41][S38][S32][S47]. Rokoko and Move.ai may use your uploaded videos to improve their systems [S41][S47]. No "no sports-betting" clause was found in any page read (full EULAs weren't read for every vendor).

### 4.4 Open-source references
- **GASP Refactored** (Spr-Aachen): C++ rework of GASP, MIT code, UE 5.6 [S64]. Useful as a C++ motion-matching reference; Epic-derived content stays under Epic's terms.
- **ALS-Refactored** (Sixze): C++ Advanced Locomotion System, MIT code, UE 5.7 [S65].
- No maintained open-source American football UE project was found.

## 5. What fits this game best

1. **Keep the C++ anim instance and the sim-fed trajectory.** It already does what top studios recommend (trajectory from the real future path, root held, feet pinned) [E15][G29][G34]. Don't move to AnimBPs, UAF or Mover.
2. **Inertialization everywhere.** The anim instance crossfades over 0.2 s today. A crossfade evaluates two poses and blurs sudden changes; an inertial blend (or Holden's dead blending, whose method is published [E32]) is cheaper and suits the sim's abrupt state changes [E31]. With no AnimBP graph, this is a small C++ blend in the proxy (inference).
3. **Warping from sim facts.** Stride warping with sim speed; orientation warping with sim facing vs velocity. Covers backpedals, shuffles, kick-slides and ratings-driven speeds without new clips [E25].
4. **Choosers by job.** Separate databases for route running, DB backpedal and break, pass set, carry, pursuit and lineman stance, picked by the sim's job [E19][G36]. Force a re-search on job change.
5. **Contact as Madden's loop, using GASP 5.8.** Sim decides → short opening clip picked by sim facts (size, momentum, angle, leverage, sees the ball) → physics window (contact design) → follow-up clip picked from the sim's result → motion-matched get-up [G4][S1]. Keep clips short (Maximum Football) [G23].
6. **Budget and LOD early.** Budgeted skeletal mesh components, never-skip for the ball-side players, URO at distance, Leader Pose for helmet and pads, bone reduction on far LODs [E42][E45][E47].
7. **Crowd by vertex animation.** MoCap Online's Stadium Crowd pack baked with AnimToTexture or Vertexcraft, 3 LODs, groups offset in time, swap clips on big plays [S31][E50][G48].
8. **Cheap tells that sell the sim:** pre-snap injury tells, walk-to-the-line, head turn before a catch attempt, signature motion gated by ratings [G1][G9][G14][G18].
9. **Self-capture the football verbs nobody sells** (stances, line engagement, wrap tackles, diving catches): Rokoko for single performers (as now), Plask or Move Pro for two people, Cascadeur Indie to key or fix the rest [S45][S55][S56][G25]. Use a dance-card routine for any new locomotion [G30].

## 6. Suggested order to adopt it

Each step is small and filmable. It slots around the contact design's build order (that document owns contact; this one owns locomotion, blending and content).

| # | Step | Why first | How to judge it |
|---|---|---|---|
| 1 | **Measure:** animation time per player and in total at the game camera (Unreal Insights), plus the anim instance's own search and switch counters | Every later step is judged against it | A number per frame with 22 players |
| 2 | **Inertial blends** in the anim instance for locomotion switches and action clips | Cheap, removes blur on cuts and contact | Side by side on a juke and a snap, same seed |
| 3 | **Stride and orientation warping** from sim speed and facing | Kills foot slide on backpedals and kick-slides | DB backpedal and lineman pass-set clips, feet planted |
| 4 | **Budget Allocator + significance** (never-skip for ball-side players), URO at distance, Leader Pose for equipment | Frees time for physics and crowd | Step 1 number drops; no visible pops near the ball |
| 5 | **Choosers by job** and a few new databases (backpedal, pass set, carry) | Better picks with small data | Search cost and "high match cost" frames down [G31] |
| 6 | **Bring in GASP 5.8 contact content** (tackles, takedowns, get-ups) as the clip set for the contact design's steps 11 to 15 | Ready-made, tuned on this engine version | Contact design's own checks |
| 7 | **Vertex-animated crowd** (AnimToTexture, MoCap Online crowd pack) | Independent, big visual win | Crowd on screen with a frame-time cost under ~1 ms (target to tune) |
| 8 | **Content passes:** stumble pack (Howlghoul), Xsens football data once its license is confirmed, Rohr packs; self-capture of stances, line engagement and wrap tackles | Fills gaps the match cost shows | Variety per 100 plays; match cost |
| 9 | **Tells and signature motion** (injury tells, head turn before catch, rating-gated motion styles) | Sells the sim cheaply | Visible in a 10-play capture |
| 10 | **Later:** Pose Search Interaction for paired clips, once Epic marks it production | Experimental today | – |

## 7. Nonstandard game names
- "Look-ahead": the game's own copy of the sim run 1.5 s ahead (`FootballLookAhead.h`); it supplies the future trajectory to motion matching.
- "Action clip": the anim instance's name for a clip played over locomotion (throws, catches, contact), set with `SetAction`.
- "Sparse databases": the GASP sparse locomotion databases the game loads from `/Game/Characters/UEFN_Mannequin/Animations/MotionMatchingData/Databases/Sparse/`.

## 8. How this applies to the current setup

From the local repo copy at `dbb0c45` (Dec 10); later branches may have moved on.
- **What's there:** `UFootballAnimInstance` with `FFootballAnimProxy` (C++, no Animation Blueprint, `FootballAnimInstance.h:13-20`). It motion-matches with `UPoseSearchLibrary::MotionMatch` over GASP's sparse databases split by gait (walk, run, sprint), with the trajectory set from the mesh path (sim history plus look-ahead, `FootballPlayerVisual.cpp:1147`); holds the clip root in place; sets play rate from body speed; pins planted feet with two-bone IK; plays action clips over locomotion; mirrors for left-handers; scales arm length and hand size per player. Plugins on: PoseSearch, Chooser, AnimationWarping, MotionWarping, AnimationLocomotionLibrary (`Football.uproject`).
- **Matches best practice:** worker-thread proxy (2.1), trajectory from the sim's real future (2.2; better than any engine predictor), root motion as data only (2.3), sparse databases (2.2).
- **Gaps against best practice (inference from the code read, to confirm on Rob's latest):**
  - Clip changes crossfade (`MatchBlendSeconds = 0.2f`, `LockBlendSeconds = 0.1f`); no inertialization.
  - Play rate stands in for stride warping; no orientation warping, though the plugin is enabled.
  - Databases are chosen only by gait, not by job; no Chooser in use though the plugin is enabled.
  - No Animation Budget Allocator, URO or significance found in the Unreal source.
  - No crowd animation system found.
- HANDOFF 4.2 plans root-motion windows for committed moves (spin, juke, stiff arm, dive, tackle). Root-motion extraction moves the anim update to the game thread [E8][E30]; the contact design already narrows this to visual-only warping on the approach. The same applies to jukes: keep root motion as data, offset visually (inference).

## 9. Uncertain
- Whether GASP and Lyra carry Epic's Unreal-only designation (no Epic staff statement found; treat as Unreal-only).
- The Xsens/Movella free sports data license (pages state no terms).
- Fab prices and filled license fields (listing pages showed none as fetched).
- Commercial terms for Plask, Radical, Truebones and Rokoko Vision per tier.
- Madden's capture method and how much it uses motion matching (one mention in [G4]).
- NBA 2K ProPLAY's footage-to-animation pipeline (undisclosed).
- `NativeThreadSafeUpdateAnimation` signature, `FAnimNode_OffsetRootBone` details and the 5.7/5.8 release-notes pages (came back empty).
- A 5.8 ISKM GPU-memory leak report (title only).
- The current setup notes are from `dbb0c45`, not Rob's latest branches.
- Content Examples and Stack O Bot weren't checked.

## Sources

### Engine docs, Epic posts and talks [E]
1. Epic, "The Game Animation Sample Project has been updated for UE 5.7": https://www.unrealengine.com/tech-blog/explore-the-updates-to-the-game-animation-sample-project-in-ue-5-7
2. Epic, "Download the latest Game Animation Sample Project, now updated for UE 5.8": https://www.unrealengine.com/tech-blog/download-the-latest-game-animation-sample-project-now-updated-for-ue-5-8
3. Epic, "Unreal Engine 5.8 is now available": https://www.unrealengine.com/news/unreal-engine-5-8-is-now-available
4. Epic forums, "Unreal Engine 5.8 Released": https://forums.unrealengine.com/t/unreal-engine-5-8-released/2729274.md
5. Epic forums, "General questions on UAF" (Epic staff, May 2026): https://forums.unrealengine.com/t/general-questions-on-uaf/2729521.md
6. Epic forums, "UAF (Anim Next) explorations": https://forums.unrealengine.com/t/uaf-anim-next-explorations/2649236
7. Talk, "Unreal Animation Framework in The Witcher 4 Unreal Engine 5 Tech Demo" (Unreal Fest Orlando 2025): https://forums.unrealengine.com/t/talks-and-demos-unreal-animation-framework-in-the-witcher-4-unreal-engine-5-tech-demo-unreal-fest-orlando-2025/2674003
8. Epic docs, Animation Optimization: https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-optimization-in-unreal-engine
9. Epic docs, Property Access: https://dev.epicgames.com/documentation/en-us/unreal-engine/property-access-in-unreal-engine
10. Epic docs, Animation Blueprint Linking: https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-blueprint-linking-in-unreal-engine
11. Epic docs, Animation in Lyra: https://dev.epicgames.com/documentation/unreal-engine/animation-in-lyra-sample-game-in-unreal-engine
12. Epic forums, "Blueprint Thread Safe Update Animation function not running": https://forums.unrealengine.com/t/ue5-blueprint-thread-safe-update-animation-function-not-running/516374/6
13. Epic docs, Motion Matching: https://dev.epicgames.com/documentation/en-us/unreal-engine/motion-matching-in-unreal-engine
14. Epic docs, Game Animation Sample Project: https://dev.epicgames.com/documentation/en-us/unreal-engine/game-animation-sample-project-in-unreal-engine
15. Epic Python API, PoseSearchTrajectoryLibrary: https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/PoseSearchTrajectoryLibrary
16. Epic Python API, PoseSearchTrajectoryPredictorInterface: https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/PoseSearchTrajectoryPredictorInterface
17. Epic forums, "Mover/PoseSearch GetPredictedTrajectory is not thread safe": https://forums.unrealengine.com/t/mover-posesearch-getpredictedtrajectory-is-not-thread-safe-setgravityoverride-causes-crash-on-simulated-proxy-when-called-from-animation-worker-thread/2717658
18. Epic API, UPoseSearchInteractionLibrary: https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/PoseSearch/UPoseSearchInteractionLibrary
19. Epic docs, Dynamic Asset Selection (Chooser and Proxy Tables): https://dev.epicgames.com/documentation/unreal-engine/dynamic-asset-selection-in-unreal-engine?lang=en-US
20. Epic docs, Mover: https://dev.epicgames.com/documentation/en-us/unreal-engine/mover-in-unreal-engine
21. Epic forums, "Any roadmap updates on Mover?": https://forums.unrealengine.com/t/any-roadmap-updates-on-mover/2833898
22. Epic forums (community), "State Machine vs. Motion Matching - Demo Performance Analysis Share": https://forums.unrealengine.com/t/state-machine-vs-motion-matching-demo-performance-analysis-share/2721152
23. Talk, "Embracing Motion Matching: Using a Little to Get a Lot" (Dustin DeVoe, Unreal Fest Bali): https://forums.unrealengine.com/t/talks-and-demos-embracing-motion-matching-using-a-little-to-get-a-lot/2705269
24. Talk, "Motion Matching and the Game Animation Sample in UE 5.4" (Unreal Fest 2024): https://forums.unrealengine.com/t/talks-and-demos-motion-matching-and-the-game-animation-sample-in-ue-5-4-unreal-fest-2024/1992933
25. Epic docs, Pose Warping: https://dev.epicgames.com/documentation/en-us/unreal-engine/pose-warping-in-unreal-engine
26. Epic docs, Motion Warping: https://dev.epicgames.com/documentation/en-us/unreal-engine/motion-warping-in-unreal-engine
27. Epic forums, "Motion Matching: FPS instability causes jittering when using the root offset node": https://forums.unrealengine.com/t/motion-matching-fps-instability-causes-jittering-when-using-the-root-offset-node/2709076.md
28. Epic forums, "AttributeBasedRootMotionComponent and tick order": https://forums.unrealengine.com/t/attributebasedrootmotioncomponent-and-tick-order/2697117
29. Epic forums, "Update Rate Optimization break the rotation of motion matching": https://forums.unrealengine.com/t/update-rate-optimization-break-the-rotation-of-motion-matching/2577470/4
30. Epic docs, Root Motion: https://dev.epicgames.com/documentation/unreal-engine/root-motion-in-unreal-engine
31. Epic docs, Animation Blueprint Blend Nodes (Inertialization, Dead Blending): https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-blueprint-blend-nodes-in-unreal-engine
32. Daniel Holden, "Dead Blending Node in Unreal Engine": https://www.theorangeduck.com/page/dead-blending-node-unreal-engine
33. Epic docs, Blend Spaces: https://dev.epicgames.com/documentation/en-us/unreal-engine/blend-spaces-in-unreal-engine
34. Epic docs, Editing Animation Montages: https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-montage-editor-in-unreal-engine
35. Epic docs, Animation Slots: https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-slots-in-unreal-engine
36. Epic docs, Animation Sync Groups: https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-sync-groups-in-unreal-engine
37. Epic docs, Control Rig Full Body IK: https://dev.epicgames.com/documentation/unreal-engine/control-rig-full-body-ik-in-unreal-engine
38. Epic docs, Retargeting Operation Stack in UE 5.8: https://dev.epicgames.com/documentation/en-us/unreal-engine/retargeting-operation-stack-in-unreal-engine-5-8
39. Epic docs, IK Rig Animation Retargeting: https://dev.epicgames.com/documentation/unreal-engine/ik-rig-animation-retargeting-in-unreal-engine?lang=en-US
40. Epic docs, Auto Retargeting: https://dev.epicgames.com/documentation/en-us/unreal-engine/auto-retargeting-in-unreal-engine
41. Talk, "The Future of Animation Retargeting in Unreal Engine" (Unreal Fest Orlando 2025): https://forums.unrealengine.com/t/talks-and-demos-the-future-of-animation-retargeting-in-unreal-engine-unreal-fest-orlando-2025/2672452
42. Epic docs, Animation Budget Allocator: https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-budget-allocator-in-unreal-engine
43. Epic docs, Significance Manager: https://dev.epicgames.com/documentation/en-us/unreal-engine/significance-manager-in-unreal-engine
44. Epic docs, Animation Sharing Plugin: https://dev.epicgames.com/documentation/unreal-engine/animation-sharing-plugin-in-unreal-engine?lang=en-US
45. Epic docs, Working with Modular Characters: https://dev.epicgames.com/documentation/en-us/unreal-engine/working-with-modular-characters-in-unreal-engine
46. Epic forums, "Performance of Set Leader Pose Component Node" (Epic staff): https://forums.unrealengine.com/t/performance-of-set-leader-pose-component-node/2727611
47. Epic docs, Skeletal Mesh LODs: https://dev.epicgames.com/documentation/en-us/unreal-engine/skeletal-mesh-lods-in-unreal-engine
48. Epic docs, Animation Compression Library: https://dev.epicgames.com/documentation/unreal-engine/animation-compression-library-in-unreal-engine
49. Nicholas Frechette, "The Animation Compression Library in Unreal Engine 5.3": https://nfrechette.github.io/2023/09/17/acl_in_ue
50. Epic forums (community tutorial), "AnimToTexture Plugin: vertex animation textures for crowds": https://forums.unrealengine.com/t/community-tutorial-animtotexture-plugin-how-to-use-it-to-make-vertex-animation-textures-for-crowds/746648
51. Epic docs, City Sample Project: https://dev.epicgames.com/documentation/en-us/unreal-engine/city-sample-project-unreal-engine-demonstration
52. Epic forums, "AnimBank and Instanced Skinned Mesh Component" (Epic staff, 5.8): https://forums.unrealengine.com/t/animbank-and-instanced-skinned-mesh-component/2734825
53. Epic forums, "Instanced Skeletal Mesh & Animation Bank Example?" (Epic staff, 5.6): https://forums.unrealengine.com/t/instanced-skeletal-mesh-animation-bank-example/2655952
54. Epic docs, MetaHuman Crowds: https://dev.epicgames.com/documentation/metahuman/metahuman-crowds-in-unreal-engine
55. Epic docs, Animation Pose Snapshot: https://dev.epicgames.com/documentation/unreal-engine/animation-pose-snapshot-in-unreal-engine

### Samples, packs and licenses [S]
1. https://www.unrealengine.com/tech-blog/download-the-latest-game-animation-sample-project-now-updated-for-ue-5-8
2. https://www.unrealengine.com/blog/game-animation-sample
3. https://www.unrealengine.com/tech-blog/explore-the-updates-to-the-game-animation-sample-project-in-ue-5-7
4. https://dev.epicgames.com/documentation/unreal-engine/game-animation-sample-project-in-unreal-engine
5. GASP on Fab: https://fab.com/s/46a85e1ef0c5
6. Epic Content License: https://www.unrealengine.com/eula/content
7. Fab, Licenses and pricing: https://dev.epicgames.com/documentation/fab/licenses-and-pricing-in-fab
8. Fab EULA: https://www.fab.com/eula
9. Epic forums, "Fab UE-only content licensing": https://forums.unrealengine.com/t/fab-ue-only-content-licensing/2082870
10. Epic forums, "Can I use Paragon assets for my game and earn income from it": https://forums.unrealengine.com/t/can-i-use-paragon-assets-for-my-game-and-earn-income-from-it/2564592.md
11. Epic forums, "Can I use Lyra game assets for my game": https://forums.unrealengine.com/t/can-i-use-lyra-game-assets-for-my-game/737723
12. Epic docs, Animation in Lyra: https://dev.epicgames.com/documentation/unreal-engine/animation-in-lyra-sample-game-in-unreal-engine
13. Epic docs, City Sample Project: https://dev.epicgames.com/documentation/en-us/unreal-engine/city-sample-project-unreal-engine-demonstration
14. Epic docs, Free Epic Games content: https://dev.epicgames.com/documentation/unreal-engine/free-epic-games-content-for-unreal-engine
15. Fab free content: https://www.unrealengine.com/fabfreecontent
16. Epic docs, Motion Matching: https://dev.epicgames.com/documentation/unreal-engine/motion-matching-in-unreal-engine
17. Epic, Agora Studio animation sample projects: https://www.unrealengine.com/news/explore-agora-studios-new-animation-sample-projects-for-unreal-engine
18. Fab, GASP animations retargeted to UE5 Mannequin: https://www.fab.com/listings/259f8545-f820-47b3-8fc1-e8ec5458214d
19. Fab, Stridecraft: https://www.fab.com/listings/746765df-ea8b-4668-9dd1-ab4f4b35c773
20. Fab, Vertexcraft: https://www.fab.com/listings/9f92be47-1ea1-4f08-be97-8b8d3db50282
21. Fab, White American Football Player Animated: https://www.fab.com/listings/c670df11-1da7-4848-ae43-091086b9e374
22. Fab, American Football Player MegaPack Modular: https://www.fab.com/listings/06ee4f39-150b-42af-8d89-f93dd3cdf92c
23. Epic forums, "Need American football animations help": https://forums.unrealengine.com/t/need-american-football-animations-help/504825
24. Fab, Ultimate Soccer-Football Motion Set: https://www.fab.com/listings/a273e2ac-554f-4d90-b0ed-9ac4b9cb65b0
25. Epic forums, Jane Gintsar Football Moves Pack: https://forums.unrealengine.com/t/jane-gintsar-football-moves-pack/2713312
26. Fab, Action Animation (Vicon Mocap) bundle: https://www.fab.com/bundles/a7aa059d-f132-45b1-97dc-27d804a00940
27. Fab, Mocap Actions & Balance Pack: https://www.fab.com/listings/201339db-08fc-4b6a-a332-0c9142bbb430
28. Fab, Mobility Pro: https://www.fab.com/migrated-listing/b5afb033c1ae4795b92fad262f10a2cb
29. Fab, MoCap Online Free Animation Pack: https://fab.com/s/70f5ca18b360
30. Marketplace, Motion Matching Male Locomotion Set: https://docs.unrealengine.com/marketplace/ja/product/motion-matching-male-locomotion-set
31. MoCap Online, Stadium Crowd pack (itch.io): https://mocaponline.itch.io/crowd-anims
32. MoCap Online license: https://mocaponline.com/pages/license
33. MoCap Online legal updates: https://mocaponline.com/blogs/mocap-news/legal-updates
34. MoCap Online collections: https://mocaponline.com/collections
35. Adobe, Mixamo FAQ: https://helpx.adobe.com/creative-cloud/faq/mixamo-faq.html
36. Adobe community, Mixamo FAQ (licensing): https://community.adobe.com/questions-696/mixamo-faq-licensing-royalties-ownership-eula-and-tos-589400
37. Reallusion content license: https://www.reallusion.com/license/content.html
38. Reallusion EULA: https://www.reallusion.com/Content/EULA/EULA.htm
39. Fab, ActorCore Sample Motions: https://www.fab.com/listings/4776b9fa-7776-4f1c-be4f-39dea70d4bfc
40. Reallusion, G3 Motions FootballMoves: https://reallusion.com/ContentStore/CTA/Pack/G3-Motions-FootballMoves
41. Rokoko terms of use: https://www.rokoko.com/studio-term-of-use
42. Rokoko pricing: https://rokoko.com/pricing/
43. Rokoko Vision: https://www.rokoko.com/products/video
44. Rokoko, 12 free sports animations: https://rokoko.com/resources/rokoko-mocap-12-free-sports-animations
45. Move.ai pricing plans: https://docs.move.ai/knowledge/move-ai-pricing-plans-credits
46. Move.ai pricing: https://www.move.ai/pricing
47. Move One EULA: https://www.move.ai/move-one-eula
48. CMU mocap database: https://mocap.cs.cmu.edu/
49. CMU dataset mirror with terms: https://data.4tu.nl/datasets/0448aab2-3332-449f-a8e2-d208cb58c7df/1
50. CMU category list: https://gist.github.com/lasagnaphil/95aa9cc93addd0bff25dc280fe33551e
51. Bandai Namco Research Motiondataset: https://github.com/BandaiNamcoResearchInc/Bandai-Namco-Research-Motiondataset/blob/master/README.md
52. Ubisoft LAFAN1: https://github.com/ubisoft/ubisoft-laforge-animation-dataset
53. DeepMotion FAQ: https://deepmotion.com/faq
54. Radical (third-party directory): https://www.toolmage.com/en/tool/radicalmotion/
55. Plask pricing: https://plask.ai/pricing
56. Cascadeur plans: https://cascadeur.com/plans
57. Cascadeur licensing FAQ: https://cascadeur.com/blog/general/cascadeurs-new-licensing-structure-comprehensive-faq
58. Truebones free library: https://truebones.gumroad.com/p/new-truebones-free-unreal-engine-complete-mocap-library-in-fbx-format
59. Anderson Rohr soccer pack: https://andersonrohr.gumroad.com/l/mocap_pack5
60. 80.lv, free soccer mocap pack: https://80.lv/articles/get-this-free-soccer-mocap-animation-pack-with-dribbles-juggling-more/
61. 80.lv, free basketball mocap pack: https://80.lv/articles/get-this-free-pack-of-motion-capture-data-for-creating-basketball-player-animations
62. Movella, free Xsens sports data: https://movella.com/resources/free-xsens-motion-capture-animation-assets/sports-data
63. Xsens free animation assets: https://www.xsens.com/entertainment/free-xsens-motion-capture-animation-assets
64. GASP Refactored: https://github.com/Spr-Aachen/Unreal-MotionMatchingSystem
65. ALS-Refactored: https://github.com/Sixze/ALS-Refactored

### Shipped games and studio talks [G]
1. EA, Madden 26 gameplay deep dive: https://www.ea.com/es/games/madden-nfl/madden-nfl-26/news/madden-26-gridiron-notes-gameplay-deep-dive
2. EA, Welcome to Madden 26: https://www.ea.com/games/madden-nfl/madden-nfl-26/news/gridiron-notes-welcome-to-madden-26
3. EA, Welcome to Madden 25: https://ea.com/ea-studios/motive/news/gridiron-notes-welcome-to-madden-25
4. EA, BOOM Tech in Madden NFL 25: https://www.ea.com/technology/news/boom-tech-ea-sports-madden-nfl-25
5. Xbox Wire, FieldSENSE in Madden NFL 23: https://news.xbox.com/en-us/2022/06/27/introducing-fieldsense-in-madden-nfl-23/
6. EA, Madden 24 gameplay: https://www.ea.com/news/madden-24-gameplay
7. EA, 2024 EA Sports tech innovations: https://www.ea.com/news/2024-ea-sports-latest-tech-innovations
8. EA, College Football 25 gameplay deep dive: https://www.ea.com/news/college-football-25-gameplay-deep-dive
9. EA, College Football 26 gameplay deep dive: https://www.ea.com/games/ea-sports-college-football/college-football-26/news/college-football-26-campus-huddle-gameplay-deep-dive
10. EA, American football tech, AI and machine learning: https://www.ea.com/cs/news/american-football-tech-ai-machine-learning
11. EA, markerless motion capture: https://careers.ea.com/playtesting/news/ea-markerless-motion-capture
12. EA, UCF football as a living lab: https://www.ea.com/ea-studios/ea-orlando/news/ucf-football-a-living-lab-for-ea-sports-research
13. 80.lv, EA uses machine learning for animations in FIFA 22: https://80.lv/articles/ea-uses-machine-learning-for-animations-in-fifa-22
14. EA, FC 24 gameplay deep dive: https://ea.com/games/ea-sports-fc/news/fc-24-gameplay-deepdive
15. Trusted Reviews, What is HyperMotion V: https://www.trustedreviews.com/explainer/what-is-hypermotion-v-4352934
16. Microsoft, NBA 2K25 ProPLAY: https://developer.microsoft.com/en-us/games/articles/2024/09/closer-look-at-nba-2k25-proplay-system/
17. 2K, NBA 2K26 Courtside Report, gameplay: https://nba.2k.com/2k26/courtside-report/gameplay/
18. Operation Sports, motion styles in NBA 2K26: https://www.operationsports.com/what-effect-will-motion-styles-have-on-gameplay-in-nba-2k26
19. PlayStation Blog, MLB The Show 26: https://blog.playstation.com/?p=414719
20. Push Square, MLB The Show 21 fielding overhaul: https://www.pushsquare.com/news/2021/03/mlb_the_show_21s_fielding_has_seen_a_complete_overhaul
21. Vice, WWE 2K17 animation system: https://www.vice.com/en/article/wwe-2k-17-improved-animation-system
22. GDC Vault, Animation Bootcamp: UFC Animation: https://www.gdcvault.com/play/1021795/Animation-Bootcamp-UFC-Animation
23. SI, Maximum Football deep dive: https://videogames.si.com/features/maximum-football-deep-dive
24. Digital Trends, Maximum Football interview: https://digitaltrends.com/gaming/maximum-football-interview
25. Sony XYN, Refactor Games case study: https://xyn.sony.net/en/case/refactor-games
26. Insider Gaming, Axis Football 26 interview: https://insider-gaming.com/interview-axis-football-26-with-creator-danny-jugan/
27. 80.lv, Mutant Football League 2: https://80.lv/articles/digital-dreams-entertainment-on-creating-mutant-football-league-2-and-arcade-sports-games
28. Epic, Rematch developer interview: https://www.unrealengine.com/developer-interviews/rematch-reinvents-football-using-unreal-engine-5
29. Game Developer, most inspiring animation tech talks of 2016: https://gamedeveloper.com/programming/most-inspiring-game-animation-tech-talks-of-2016
30. DualShockers, Ubisoft introduces motion matching: https://www.dualshockers.com/ubisoft-introduces-motion-matching-the-first-step-to-next-gen-animation/
31. O3DE, motion matching blog: https://docs.o3de.org/blog/posts/blog-motionmatching/
32. Ubisoft La Forge, Learned Motion Matching: https://www.ubisoft.com/en-us/studio/laforge/news/6xXL85Q3bF2vEj76xmnmIu/introducing-learned-motion-matching
33. GDC Vault, Motion Matching in The Last of Us Part II: https://gdcvault.com/play/1027118/Motion-Matching-in-The-Last
34. Daniel Holden, "Code vs Data Driven Displacement": https://www.theorangeduck.com/page/code-vs-data-driven-displacement
35. Epic, Game Animation Sample blog: https://www.unrealengine.com/blog/game-animation-sample?lang=en
36. Epic docs, Game Animation Sample (Japanese page): https://dev.epicgames.com/documentation/unreal-engine/game-animation-sample-project-in-unreal-engine?lang=ja
37. Epic docs, Motion Matching: https://dev.epicgames.com/documentation/en-us/unreal-engine/motion-matching-in-unreal-engine
38. Unreal Fest 2024 GASP talk: https://forums.unrealengine.com/t/talks-and-demos-motion-matching-and-the-game-animation-sample-in-ue-5-4-unreal-fest-2024/1992933
39. Unreal Fest Bali, "Using a Little to Get a Lot": https://forums.unrealengine.com/t/talks-and-demos-embracing-motion-matching-using-a-little-to-get-a-lot/2705269
40. Epic docs, Motion Warping: https://dev.epicgames.com/documentation/en-us/unreal-engine/motion-warping-in-unreal-engine
41. Vorixo, Contextual Animation plugin: https://vorixo.github.io/devtricks/contextual-anim
42. Third-party code reading, UE Motion Matching Interaction architecture: https://atri2333.github.io/2026/04/30/UE-MotionMatchingInteraction%E6%9E%B6%E6%9E%84%E5%88%86%E6%9E%90/
43. Critical Points, "What is paired animation": https://critpoints.net/2020/03/24/what-the-fuck-is-paired-animation/
44. EA, Madden NFL 21 gameday presentation: https://www.ea.com/en-us/news/gridiron-notes-madden-nfl-21-next-level-gameday-presentation-deep-dive
45. Polycount, in-game crowd techniques: https://polycount.com/discussion/71901/in-game-crowd-techniques-such-as-fifa-10
46. Epic forums, AnimToTexture tutorial: https://forums.unrealengine.com/t/community-tutorial-animtotexture-plugin-how-to-use-it-to-make-vertex-animation-textures-for-crowds/746648
47. Epic forums, instanced skeletal mesh and animation bank: https://forums.unrealengine.com/t/instanced-skeletal-mesh-animation-bank-example/2655952
48. Creative Bloq, UE5 gladiator game crowds: https://www.creativebloq.com/3d/video-game-design/you-wont-believe-how-many-characters-are-real-time-rendered-in-this-unreal-engine-5-gladiator-game
49. NME, FIFA 23 crowds: https://www.nme.com/news/gaming-news/fifa-23-will-improve-matchday-experience-with-better-crowds-and-flashier-replays-3285320
50. SIGGRAPH 2017, Populating the crowds in Ferdinand: https://history.siggraph.org/wp-content/uploads/2022/09/2017-Talks-Mourino_Populating-the-Crowds-in-Ferdinand.pdf
