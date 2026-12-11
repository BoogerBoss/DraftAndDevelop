# Player contact, active ragdolls and flying limbs: industry practice

Researched 2026-12-11 for the football game (UE 5.8, Chaos). Sources are listed at the end, by number.
Where a point is my own inference rather than something a source states, it says "(inference)".
The current-setup notes come from other sessions' reports and were not checked against the code.

## 1. The short answer

- **Nobody ships pure physics or pure animation for contact.** The current best practice (Madden's BOOM Tech, Epic's own Game Animation Sample, Frostbite's driven ragdolls) is a sandwich: animation chooses the approach, a physics-driven ("powered") ragdoll handles the moment of impact, and animation takes back over for the result (stumble, fall, recovery, get-up), picked to match the pose and momentum physics left behind. [1][2][3]
- **Physics is a short window, not a constant state.** Bodies follow animation almost all the time; strength drops, or physics weight rises, only around a hit, then ramps back. Epic's own documented hit-reaction workflow is exactly that: start sim from the hit bone, ramp blend weight up, back down, stop sim. [4]
- **Flying limbs are almost always one of five things:** overlapping shapes pushed apart with no speed cap, a kinematic-to-simulated switch that turns a position jump into a huge velocity, joint limits the current pose already violates, big mass ratios between linked bodies, and drive gains too high for the time step. Each has a standard fix (section 4).
- **Gameplay contact should not depend on physics hit events.** Sports games decide contact in the gameplay layer and use physics to show it. For this game that fits the design: the sim already decides every tackle and block, so the sim's contact facts should drive the physics window, and Chaos hits are only cosmetic. (inference, consistent with [1])

## 2. How shipped games do it

### Madden NFL 25: BOOM Tech (EA, Frostbite) [1]
- Built on FieldSENSE (physics solver introduced in Madden 23).
- Pipeline per interaction: **N-Teract** picks a starting animation from position, destination and nearby players → **Driven Ragdoll** drives the character through physics to attempt the move → physics resolves the collision → **PTM / n-PTM** picks follow-up animations (fall, stumble, recovery) from the physical result. This loop can repeat several times in one play.
- Tackles (hit stick, truck, stiff-arm): pre-impact = driven ragdoll, impact = physics, resolution = animation chosen from the physics outcome. Momentum decides one-on-one results, and follow-ups account for body position and momentum.
- Physics-driven ball-carrier balance and recovery: the carrier can be knocked off balance and recover rather than playing a canned stumble.
- Takeaway: physics is the "middle" of the contact, framed by motion-matched animation on both sides.

### Frostbite "Physics-Driven Ragdolls and Animation" (GDC, Jalpesh Sachania, "From Sports to Star Wars") [2]
- Same family of tech used across EA sports titles and Star Wars Jedi.
- Themes: improving how closely the ragdoll follows animation, cutting cost, **reducing bad output poses**, feeding ragdoll results back into the animation system, and using ragdolls to generate motion so animators don't have to author every reaction.
- A summary of the Star Wars Jedi work notes they used **velocity drives** for stability in a climbing case. [11]

### Epic's Game Animation Sample (updated for UE 5.8) [3]
- The closest official reference for this exact engine version.
- Uses the **Physics Control Component** (linear and angular motors on a physics asset) with Physics Control Assets holding profiles.
- Has a ragdoll pawn with a "powered ragdoll" state (fall protection, injury, flailing, rolling) driven by joint motors.
- **Tackles ragdoll both characters**; shoves ragdoll the target; takedowns have standing, walking and running variants covering all approach angles.
- Uses **multi-character motion matching** (Pose Search Interaction Assets with motion warping) for paired moves, and **motion-matched get-ups** that blend from the ragdoll pose back into animation.
- Worth downloading and copying settings from: it is Epic's tuned answer to the same problem on 5.8.

### Backbreaker (NaturalMotion, 2010) and Euphoria [5][6][7]
- Euphoria simulates body, muscles and a motor "nervous system" to synthesize reactions live, so no two tackles look the same. Used in GTA IV, Red Dead Redemption, The Force Unleashed and Backbreaker.
- Reviews praised the hits; the game's problems were elsewhere (AI, rules). Lesson: full procedural tackling can look great, but it is a large, specialised investment. Modern games get most of the look with driven ragdoll plus animation.

### Naughty Dog, Uncharted 4 (GDC 2017, Michal Mach) [8]
- Talk is about driving physics with animation "more predictably", reducing distortion and keeping artistic control. Detailed notes are behind GDC Vault.

### Ubisoft La Forge: DReCon and SuperTrack [9]
- Research tier: motion matching produces the target pose, and a learned controller makes a fully simulated character track it with small corrections. Responsive, keeps mocap quality, low runtime cost. Not needed here, but it shows where the field is going: physics character tracking a motion-matched target.

### Other sports
- NBA 2K21's "Impact Engine" handles airborne contact so players no longer warp or slide into position. [10]
- EA FC 25 describes contact through animation logic (tackles, shoulder challenges, shielding tied to fatigue) rather than raw physics. [12]

## 3. Active ragdoll practice in Unreal

### Which tool
- **Physics Control Component** (plugin, used by the 5.8 Game Animation Sample) is Epic's current direction. Each control has linear and angular strength, a **damping ratio** (1 = critically damped, below 1 wobbly), extra damping, **max force / max torque**, a **target-velocity multiplier** (1 = also match the animation's velocity, 0 = damp in world space), and an **acceleration drive mode** (default on: strength acts as acceleration, so light and heavy bodies respond the same; switching it changes strength a lot). Controls can be **world space or parent space**, and can disable collision between parent and child. [13]
- **Physical Animation Component** (older): per-bone profile with **IsLocalSimulation** (targets in local vs world space), orientation strength, angular velocity strength, position strength and velocity strength (the last two only in world space), and max linear and angular force. [14]

### Settings that matter
1. **World space for the core, parent space for limbs.** Parent-space (local) drives only hold each bone relative to its parent, so error adds up down the chain and gravity sags the whole body. World-space drives on pelvis, spine and head keep the trunk upright against gravity and hits. You can mix per joint. [11][13][14] (The sag claim is my inference from how local drives work.)
2. **Damping ratio about 1, use the velocity term.** Critical damping stops overshoot; matching the animation's velocity (target-velocity multiplier 1) stops the body lagging behind fast clips. [13]
3. **Cap force and torque** (max force / max torque, max linear / angular force). An uncapped motor can put unlimited energy into a body when the target jumps. [13][14]
4. **Acceleration drive mode on**, so hands and feet don't get flung by the same strength that holds the pelvis. [13]
5. **Gains vs time step.** Ordinary PD drives go unstable at high gain unless the step is small; at 1/60 s a test went unstable from a gain of 3000. Either keep gains moderate, substep, or use stable-PD style drives. [15]
6. **Mass ratios.** Keep linked bodies within about 2:1 where you can; 10:1 causes jitter. [16] Realistic segment masses (hand vs pelvis) can be 20:1 or more, so many games even out the physics masses and keep realism in the drives. (inference)
7. **Solver iterations.** Unity's guidance (same PhysX lineage): 10 to 20 position and velocity iterations fix ragdoll jitter and bad bounces. In Chaos, per-body position and velocity iteration counts exist (0 position iterations means penetration never resolves), and project settings have Iterations, Push Out Iterations and joint pair iterations. [16][17][18]
8. **Joint limits.** Very small non-zero cone limits (under about 5 to 15 degrees) are unstable; lock the axis instead. Knees and elbows as hinges with twist locked. [16][19]
9. **Collision between neighbours off.** Disable collision between each pair of linked bodies (thigh and calf, pelvis and thigh) in the physics asset, and between the mesh and the character's own capsule. [19][20]
10. **Projection and shock propagation** stiffen chains at low iteration counts. Projection works well only when the chain isn't touching other things; shock propagation is recommended for ragdolls. [20]
11. **Substepping or async fixed tick** for contact-heavy scenes (marked experimental in project settings). [18]
12. **Keep transform scale at 1** on anything with bodies or joints. [16]

### Getting in and out of physics
- **In:** carry the animated velocity into the bodies. Chaos may start a newly simulated ragdoll with no momentum; the usual workaround is to read the velocity just before the switch and apply it as an impulse right after. [21] Move any body that is about to start simulating with **teleport** so no velocity is inferred from the jump. [22]
- **Out:** freeze the ragdoll's final pose with **Pose Snapshot** and blend from it into a get-up, or pick the get-up by motion matching against that pose as the 5.8 sample does. [3][23] Inertialization blends avoid pops on the way back. [24]
- **During:** ramp physics weight or strength up over a few frames and back down; never switch it from 0 to 1 in one frame. [4]

## 4. Flying limbs, explosions and stretched meshes

| Cause | What happens | Standard fix |
|---|---|---|
| Shapes overlapping when collision turns on (feet in the ground, limbs inside another player) | Solver pushes them apart at whatever speed it takes | **Cap Max Depenetration Velocity** (project setting; 0 means no cap) and/or Chaos **Collision Max Push Out Velocity** (0 = no limit); per-body override with *Override Max Depenetration Velocity*. Better still, don't switch collision on while overlapping. [17][18][16] |
| Kinematic body moved by a big step, then switched to simulated | The engine infers velocity from the distance moved, so a large jump becomes a huge velocity | Move with **teleport** (keeps velocity, depenetrates only); set velocity from the animation explicitly at the switch. [22] |
| Root or first body snapping to the origin when sim starts | Whole mesh jumps | `KinematicBonesUpdateType` = *SkipSimulatingBones* rather than *SkipAllBones* (reported fix on 5.4/5.5). [25] |
| Animated pose already past the physics joint limits | Solver snaps it back inside in one step, adding energy | Fit limits to the animation set (check the clips' ranges); clamp the pose into limits before handing over. (inference from [16][20]) |
| Adjacent bodies overlapping each other | Constant fighting, then a pop | Disable collision between linked bodies. [19][20] |
| Large mass ratios across a joint | Jitter, light limbs whipped around | Keep ratios near 2:1, at worst a few to one. [16] |
| Drives too stiff for the step, or uncapped | Overshoot, energy added every frame | Damping ratio about 1, max force and torque caps, moderate gains or substeps. [13][15] |
| Linear limits stretching at high speed | Joints pull apart, skin stretches between them | Projection on (linear and angular), more iterations, substeps; Unity also recommends projection for this exact case. [16][20] |
| No speed limit at all | One bad frame sends a part across the field | **Max Angular Velocity** (project and per body, degrees per second); clamp linear speed in code if needed. [17][18] |

### Stretched streaks specifically
- On a skinned mesh, if one body ends up far from its neighbours for even one frame, triangles weighted between them stretch across the gap. That is real geometry, from the causes above.
- Motion blur and TSR can add a second streak: skinned meshes write per-bone motion vectors from the previous frame's bones, so a bone that jumps far in one frame draws a long smear. [26] To tell the two apart, turn motion blur off for a capture; if the streak shrinks to a stretched mesh, it's geometry; if it disappears, it was the velocity buffer. (inference)

## 5. Making body-to-body contact register

- **Decide contact in the sim, not in Chaos.** Physics hit events between characters are unreliable in practice (forum reports of skeletal meshes not getting hit events from simulated bodies, and of hits only firing when one side simulates). [27][28] The sim already knows who hit whom, where, and how fast; send that across as the trigger for the physics window and as the impulse direction and size. (inference)
- If Chaos contacts are wanted for visuals:
  - The character **capsules** usually block each other (Pawn vs Pawn), so the bodies inside never touch. The common setup is capsules that ignore other players' capsules, or a smaller capsule, while the physics bodies block each other. [29]
  - The mesh's collision must be **Physics** or **Collision Enabled**, not Query Only (Query Only bodies can't take part in simulation). [30] Check the mesh's collision preset; in default engine config the CharacterMesh preset is Query Only and ignores Pawn (from memory of BaseEngine.ini; verify in the project).
  - Set *Simulation Generates Hit Events* on the bodies that should report. [17]
  - Kinematic-against-kinematic pairs typically produce no contact response; at least one side must be simulating. Bodies driven fully by keyframes may have collision turned off by Physics Control body modifiers. [11][28]
  - Bodies simulating at a 12% blend still collide at full weight in physics; the blend only changes what is drawn. (inference)

## 6. How this applies to the current setup

Current state (from other sessions' reports, not verified):
- UI session (0f528c4): muscles pull the whole body to the animation; pelvis pinned while upright, freed on contact; muscles weaken briefly on a survived hit; a fall fades to a brace; joint limits doubled; damping fixed. Problems: forward hunch, arms fling, hands 7 to 10 in off on catches.
- 3d build session: muscles always simulate; 12% shown away from contact, ramp to 100% over 0.15 s near contact, down over 0.3 s; ball contact 56%; players within 2 ft 65%; bumps and falls 100%. No body-to-body hits reported. Bug: at fall start hips and feet fly at 100 to 140 mph and skinned meshes draw long streaks.
- Ragdoll session's first theory: leg collision turns back on while feet are inside the turf (turf top about +2 cm, BlockAll).

What the research says about each:

1. **The structure is right.** Proximity-driven ramps (3d build) and "pinned until contact, free on contact" (UI) both match the industry sandwich. The missing piece is the third layer: after the physics window, pick a recovery, stumble or fall animation from the resulting pose and momentum (Madden's PTM, the 5.8 sample's motion-matched get-ups), rather than only fading muscles back up.
2. **The fall-start fling matches cause #1 exactly.** Feet inside a BlockAll turf surface plus uncapped push-out produces sudden 100+ mph launches. Fixes, in order of effort:
   - Cap Max Depenetration Velocity and Chaos Collision Max Push Out Velocity project-wide (start around 1 to 3 m/s for characters; a guess to tune).
   - Make the turf's collision top match where the animation plants the feet (or put the collision a little below the visual turf), so feet aren't inside it.
   - Before re-enabling leg collision, check for overlap and wait, or lift the bodies out by teleport.
   - Also check the pelvis release: if the pinned pelvis was moved by a big kinematic step, releasing it can carry an inferred velocity (cause #2). Use teleport and set its velocity from the animation.
   - "Joint limits doubled" is fine for stability, but confirm the clips never pose past them, or the solver will snap at the switch (cause #4).
   - Add per-body Max Angular Velocity and a linear speed clamp as a safety net.
3. **The forward hunch** fits drives in parent (local) space with the pelvis pinned: the spine sags under gravity and nothing holds the trunk upright in world terms. Put world-space drives on spine, chest and head (or at least the chest), keep parent space on limbs.
4. **Arms flinging** fits light arms on the same strength as the torso, with no force cap: switch to acceleration drive mode, damping ratio about 1, max torque on arms, and even out masses toward about 2:1 across shoulder and elbow.
5. **Hands off by 7 to 10 inches on catches**: physics can't track a hand that precisely. Standard practice is to drop physics weight on the arms to 0 for the catch (or make hands kinematic), or run hand IK after the physics step so the ball contact is exact. The 3d build's 56% when the ball touches a player should probably go the other way for the arms.
6. **No body-to-body hits reported** most likely means the capsules keep the bodies apart, or the mesh is Query Only, or hit events aren't switched on (section 5). But the sim's own contact facts are the better trigger anyway.
7. **Download the 5.8 Game Animation Sample** and copy its Physics Control profiles, tackle setup and get-up blending as the starting point. It is Epic's tuned version of exactly this feature on this engine version.

## Sources

1. EA, "BOOM Tech in EA SPORTS Madden NFL 25": https://www.ea.com/en-us/news/boom-tech-ea-sports-madden-nfl-25
2. GDC Vault, Jalpesh Sachania (Frostbite), "Physics-Driven Ragdolls and Animation at EA: From Sports to Star Wars": https://gdcvault.com/play/1025210/Physics-Driven-Ragdolls-and-Animation
3. Epic tech blog, "Download the latest Game Animation Sample project, now updated for UE 5.8": https://www.unrealengine.com/tech-blog/download-the-latest-game-animation-sample-project-now-updated-for-ue-5-8
4. Epic docs, "Physics Driven Animation in Unreal Engine": https://dev.epicgames.com/documentation/unreal-engine/physics-driven-animation-in-unreal-engine?lang=en-US
5. Wikipedia/Wikiwand, "Euphoria (software)": https://www.wikiwand.com/en/articles/Euphoria_(software)
6. Wikipedia, "Backbreaker (video game)": https://en.wikipedia.org/wiki/Backbreaker_(video_game)
7. Kotaku, "Backbreaker Review: The Challenger Crashes": https://kotaku.com/backbreaker-review-the-challenger-crashes-5553825
8. 80.lv, "GDC: Physics Animation in Uncharted" (Michal Mach, Naughty Dog): https://80.lv/articles/gdc-physics-animation-in-uncharted ; GDC Vault: https://gdcvault.com/play/1024087/Physics-Animation-in-Uncharted-4
9. Ubisoft La Forge, "DReCon: Data-Driven Responsive Control of Physics-Based Characters": https://www.ubisoft.com/en-us/studio/laforge/news/VjEIwquaIyEZZSw5RZI0V/drecon-datadriven-responsive-control-of-physicsbased-characters ; SuperTrack: https://www.ubisoft.com/en-us/studio/laforge/news/7fMzaMaDgnd0gqPsCaJZYb/supertrack-motion-tracking-for-physically-simulated-characters-using-supervised-learning
10. Game Informer, "Visual Concepts talks NBA 2K21 movement and contact for new gen": https://gameinformer.com/2020/10/14/visual-concepts-talks-nba-2k21-movement-and-contact-for-new-gen
11. Borui Liao, "What is physics-based character animation in games, using Unreal Engine's approach as an example" (Medium): https://boruiliao.medium.com/what-is-physics-based-character-animation-in-games-using-unreal-engine-approach-as-an-example-571560376e4c
12. EA, "Pitch Notes: FC 25 gameplay deep dive": https://ea.com/games/ea-sports-fc/fc-25/news/pitch-notes-fc-25-gameplay-deep-dive
13. Epic Python API, PhysicsControlData: https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/PhysicsControlData
14. Epic Python API, PhysicalAnimationData: https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/PhysicalAnimationData
15. Tan, Liu, Turk, "Stable Proportional-Derivative Controllers": https://faculty.cc.gatech.edu/~turk/my_papers/stable_pd.pdf
16. Unity manual, "Joint and Ragdoll stability": https://docs.unity.com/en-us/engine/6000.7/manual/physics-section/physics-overview/ragdoll/ragdoll-stability
17. Epic Python API, BodyInstance (Max Depenetration Velocity, Max Angular Velocity, solver iteration counts, hit events): https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/BodyInstance ; Physics Bodies reference: https://dev.epicgames.com/documentation/en-us/unreal-engine/physics-bodies-reference-for-unreal-engine
18. Epic docs, "Physics Settings in the Unreal Engine Project Settings": https://dev.epicgames.com/documentation/unreal-engine/physics-settings-in-the-unreal-engine-project-settings
19. Epic forums, "How I spent weeks fighting UE5 physics to create a GTA 4 / RDR2 style active ragdoll" (community, unverified): https://forums.unrealengine.com/t/how-i-spent-weeks-fighting-ue5-physics-to-create-a-gta-4-rdr2-style-active-ragdoll-and-the-exact-blueprint-to-do-it/2851065
20. Epic docs, "Physics Constraint Reference": https://dev.epicgames.com/documentation/unreal-engine/physics-constraint-reference-in-unreal-engine?lang=en-US
21. Epic forums, "UE 5.0 Physics Inertia Persistence - major change from UE 4.26": https://forums.unrealengine.com/t/ue-5-0-physics-inertia-persistence-major-change-from-ue-4-26/253561
22. Epic blog, "Moving Physical Objects" (teleport flag): https://www.unrealengine.com/blog/moving-physical-objects
23. Epic docs, "Animation Pose Snapshot": https://dev.epicgames.com/documentation/unreal-engine/animation-pose-snapshot-in-unreal-engine
24. Epic API, FAnimNode_Inertialization: https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/FAnimNode_Inertialization
25. Epic forums, "Ragdoll teleport issue with UE 5.5": https://forums.unrealengine.com/t/ragdoll-teleport-issue-with-ue-5-5/2161268
26. Epic UDK docs, "Motion Blur Skinning" (per-bone velocity from previous bone transforms): https://docs.unrealengine.com/udk/Three/MotionBlurSkinning.html
27. Epic forums, "Physics simulating objects do not generate hit events": https://forums.unrealengine.com/t/physics-simulating-objects-do-not-generate-hit-events-and-poorly-generate-overlap-events/2005301
28. Epic forums, "Is it possible to get Hit Events from kinematic (non-simulated) collisions?": https://forums.unrealengine.com/t/is-it-possible-to-get-hit-events-from-kinematic-non-simulated-collisions/370745
29. Epic forums, "Character with 2 capsule collisions, 1 for environment only, 1 for other characters only": https://forums.unrealengine.com/t/character-with-2-capsule-collisions-1-for-environment-only-1-for-other-characters-only/686932
30. Epic docs, "Collision Response Reference": https://dev.epicgames.com/documentation/unreal-engine/collision-response-reference-in-unreal-engine
