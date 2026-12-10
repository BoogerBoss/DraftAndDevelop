# Playtest notes (the 3D game)

What Rob wants fixed after playing, in his words, with the date. Nothing here is investigated or fixed yet unless it
says so; strike an item through (and say where it was fixed) when it's done.

## 2026-12-03 - first play with the Meshy players (`-FootballMeshyPlayer`)

1. **The ball stops dead on an incompletion.** "The ball stops immediately on an incompletion." It should carry on:
   bounce, skid, roll out, rather than freeze where it lands.
2. **Everyone stops too fast at the end of a play.** "Everyone stops very fast at the end of a play." Players should
   ease off after the whistle (slow down over a few steps, turn, jog back), not stop on the spot.
3. **The play ends before a falling player lands.** "Players fall forward but the play ends immediately, so I fell
   forward into the endzone but was technically still up." The whistle comes while the carrier is still falling: he
   was going down forward over the goal line, but the play was already over and he counted as still up short of it.
   Two parts to look at: when the sim calls him down (the fall vs the whistle) and whether a forward fall should carry
   the ball (and the spot) forward - a lunge for the goal line or the marker.

## Meshy player model - still open (from the 2026-12-03 session)

- ~~Every player wears 52: numbers need a clean texture area or a decal (art/player_meshy).~~ Done 2026-12-03: the
  printed numbers (chest, back, sleeves, shoulders) are painted out of the team mask (`art/player_meshy/clean_decals.py`,
  then `Scripts/reimport_meshy_masks.py`); the game's slot numbers (3D step 6) go on the jersey in the trim colour, and
  the jersey / trim come from the league's team colours (`SetUniform`). Shots: `art/player_meshy/game_numbers*.png`.
- ~~The Nike swoosh and NFL shield are still painted on (now in team colour): paint them out of the base texture.~~
  Done 2026-12-03 in the same pass (small marks on the jersey and on the white parts filled with the colour around them).
  Not yet seen up close in the game: the broadcast camera is too far to judge the pants and gloves.
- Gloves are a mitten (thumb lump + one finger block): fingers curl as one. Real fingers need new hand art.
- The first import, `SK_MeshyPlayer` on its own skeleton (+ its walk clip), is unused: delete it.
- ~~`-FootballMeshyPlayer` is off by default: make it the default once Rob is happy with it.~~ Done 2026-12-03: Meshy is
  the default (`MeshyLook()` in FootballPlayerVisual.cpp); `-FootballMannyPlayer` brings back the mannequin.

## MetaHuman test (2026-12-03) - dressed MH_TestPlayer in the Meshy jersey shell + Fab helmet

Scripts: `create_metahuman.py` (`MH_BUILD_ONLY=1` reassembles), `import_meshy_jersey.py`, `shot_metahuman_test.py`;
shots `art/player_meshy/mh_look*.png`.
- Look: the helmet fits the MetaHuman head well. The rest doesn't work yet: the build came out on the *female*
  base body (slim; our size targets were applied to that template), with bare legs and feet - a jersey alone isn't
  enough: a MetaHuman needs pants, pads, socks, cleats and gloves too. The shell cut from Meshy is sized for Meshy's
  bulk, so it hangs loose and has holes where Meshy painted skin tones (the back and under the pads).
- Cost (22 on the field, 1280x720, editor, GPU scene time): Manny 1.95 ms, Meshy 1.59 ms, MetaHuman + jersey +
  helmet 2.11 ms. All three ran at the editor's 120 fps cap, so CPU stayed under 8.3 ms. The face rig wasn't
  animating (no face animation in this test), and that is the MetaHuman's real CPU cost - still unmeasured.
- MetaHuman build needs memory: with other editors open, a shader worker ran out (fixed by 4 shader workers).
  Texture synthesis isn't installed ("MetaHuman Optional Content"), so skin uses the default textures.

## MetaHuman test 2 (2026-12-04) - MH_TestPlayerM: a male preset with real skin

Core Data installed (Launcher: 5.8 → Options → "MetaHuman Creator Core Data"; ~5.9 GB under the engine's
`Plugins/MetaHuman/MetaHumanCharacter/Content/Optional`: texture synthesis, 18 body types, 29 presets, hair and beards,
base clothing). `create_metahuman.py` with `MH_NAME=MH_TestPlayerM MH_PRESET=Omari,Trey,Victor,Bruce` ranked those
presets on masculine/feminine and copied Bruce (6'4", the most masculine), then set the same pro-build targets,
auto-rigged, pulled high-res textures and built. `MH_TestPlayer` (test 1) is unchanged. Shots:
`shot_metahuman_test.py` with `MH_NAME=MH_TestPlayerM MH_SKIP_TIMING=1` → `art/player_meshy/mh_MH_TestPlayerM_look*.png`.
- Look: male body, face, beard and real skin detail - the female-body problem is gone. Still slimmer than the Meshy
  player in the shoulders and chest.
- The preset's own clothing (one `SkeletalMesh` component, `MH_TestPlayerM_Outfits`: a white T-shirt) drew over the
  jersey shell. The shot script now hides it (`MH_KEEP_OUTFIT=1` shows it); with it hidden the jersey sits clean on the
  body. The white shorts left are the body's built-in underwear (test 1's grey briefs), not a garment: pants will
  cover them. Still to fix on the jersey shell: a skin-coloured flap at the back of the collar. Legs and feet still
  bare (the kit is still to make).
- Editor start with Core Data takes ~4.5 min (asset registry); opening one preset for editing ~1 min.

## MetaHuman step 2 (2026-12-04) - four position bodies (`metahuman-plan.md` step 2)

`create_metahuman.py` with `MH_POSITIONS=WR,RB,QB,OL MH_PRESET=Bruce` built `MH_Pos_WR / _RB / _QB / _OL` in one editor
session (~16 min each: rig 3, textures 1, build 8, save 3). Same Bruce face for all, so only the body differs; the
templates are `POSITIONS` in the script (inches, plus the muscularity / fat sliders). Every target was hit (the "BODY ...
after" log lines). Shots: `shot_metahuman_test.py` with `MH_LINEUP=MH_Pos_WR,MH_Pos_RB,MH_Pos_QB,MH_Pos_OL` →
`art/player_meshy/mh_lineup*.png` (left to right OL, QB, RB, WR, Meshy).
- Why test 2 came out slim: Bruce's own body was bigger than our targets (chest 48", waist 40"), so setting a 44" chest
  and 34" waist shrank him.
- Bone measurements (head bone height; upper-arm joints apart): Meshy 5'5.6", 18.3"; WR 5'4.9", 14.5"; RB 5'4.8",
  15.2"; QB 5'8.8", 15.6"; OL 5'9.6", 16.8". Meshy's shoulder joints sit wide because its pads are built into the body;
  inside the jersey shell the MetaHumans read about as wide.
- Look: heights and the lineman's bulk read; WR and RB look alike from the front (the same shell hides the torso, so
  the difference is in arms and thighs). The shell is one size: loose on the WR, snug on the OL. Linemen could go
  heavier still.
- The lineup run crashes in Python shutdown after "DONE" (after the shots are saved); harmless, not chased.
- Rob, 2026-12-04: "the shoulder skin is showing through the jersey" and "helmets are too big".
  - Helmets: the Fab helmet was at Meshy's size; MetaHuman heads are smaller. The shot script now scales it to 0.88
    (`MH_HELMET_SCALE`) and hides the scalp hair groom, which poked through. Shot: `art/player_meshy/mh_lineup_collar.png`.
  - Shoulder skin, open: `cut_jersey.py` now drops any shell face with skin in it (Meshy's own neck skin made tan flaps),
    but a tan band stays between the shell's neckline and the neck. That is the MetaHuman's trapezius, which rises
    higher than the Meshy neckline. Repainting or closing the shell's collar didn't work: the cut shell has eight
    openings, so there's no clean neck loop to close. Fixing it needs a jersey made for the MetaHuman body (plan step 3).

## MetaHuman step 3, first pass (2026-12-04) - a kit fitted to each body (`metahuman-plan.md` step 3)

A jersey with shoulder pads, pants, and socks with the feet in the second colour as stand-in cleats, made from each
MetaHuman's own surface. Shots (idle pose, left to right OL, QB, RB, WR, Meshy): `art/player_meshy/mh_lineup.png`,
`mh_lineup_34.png`, `mh_lineup_back.png`.
- How it's made (all scripted, per position):
  1. `export_metahuman_bodies.py` (full editor) writes each body and face mesh to `art/metahuman_kit/source/`.
  2. `art/metahuman_kit/make_kit.py` (Blender, headless) copies the body's faces and pushes them out along the
     normals: jersey about 3/4" off the skin, pads up to 2.5" at the shoulder caps, pants about 3/4", socks about 1/3".
     Above the body's top edge it copies the face mesh's neck and traps as the jersey's yoke, then stands a neck roll
     up from the neckline. Every kit vertex keeps the bone weights of the skin it came from.
  3. It also writes a "cut body": the body with the skin under the kit taken out.
  4. `import_metahuman_kit.py` (commandlet) brings both into `/Game/Art/MetaHumanKit/`. Colour comes from the Meshy
     player's team material, so the kit is red with gold trim.
- Why the cut body: in the idle the body's own corrective joints pushed thigh and chest skin through the kit, on one
  side only (where the idle bends more). The kit fits in the reference pose and its weights survive the trip into
  Unreal unchanged; the gap is the body's corrective rig, which a kit on the same bones can't copy. MetaHuman does
  the same under its own outfits. The cut body also has no corrective rig, so arms and legs bend only with the main
  bones. Watch for that in step 5.
- Fixed on the way: skin at the traps (the face mesh, not the body, carries the neck and the top of the traps; the
  yoke now covers it), sleeves, seam cracks, inside-out patches, and the kit standing frozen in the A-pose.
- Still rough:
  - flat glossy colour, no fabric, no numbers;
  - the neck roll barely shows, and the yoke shades dark at the front and bright at the back;
  - jagged edges at the hems (the body's triangles);
  - bare-foot cleats (gold feet with toes);
  - pads are modest;
  - no gloves.

## MetaHuman step 3, second approach (2026-12-05) - Meshy's uniform fitted to each body

Rob, on the first pass: "the uniforms look awfully rough", and why not cut the uniform shape from the Meshy model.
Done: `art/metahuman_kit/fit_meshy_kit.py` (Blender) cuts Meshy's uniform (jersey over pads, padded pants, socks,
cleats) and fits it to each position body. Shots, idle, left to right OL, QB, RB, WR, Meshy: `art/player_meshy/mh_lineup*.png`.
The shot script uses it by default (`MH_KIT=skin` for the first pass's kit).
- Cut: drops Meshy's skin (the mask's skin channel at each face's centre), head and helmet, hands and forearms.
- Fit: each bone runs from its joint to the next joint down the limb. Each uniform point moves from Meshy's bone to the
  MetaHuman's, stretching with the bone's length. Across the bone it moves out or in by the difference in build,
  capped at 0.6", so the pads keep their thickness. Then anything nearer the skin than 0.6" is pushed out. Weights come
  from the nearest MetaHuman skin.
- Cut body: skin goes where the uniform is just outside it. All leg skin below the waist goes too: Meshy's socks have
  an opening at the shin that its knee pads hid, and once fitted the opening showed skin.
- Still to check or do:
  - no gloves or wristbands (Meshy's are cut with its hands);
  - one helmet and number for everyone;
  - the OL's pads keep Meshy's width;
  - motion (plan step 5).
- Rob, 2026-12-05: helmets "way too big". Measured: the Fab helmet at full size is 12.2" wide and 15.4" tall; the
  MetaHuman heads are 8.3" wide with the ears (about 6.5" without) and 7.6" from the head bone to the crown. A real
  helmet is about 1.6x head width, so the scale went from 0.88 to 0.80 (9.8" wide), raised 1.2" so the shell clears
  the skull (`MH_HELMET_SCALE`, `MH_HELMET_UP`). Shots: `art/player_meshy/mh_lineup*.png`.

## MetaHuman step 3, third approach (2026-12-07) - Rob's Meshy "jersey over pads" fitted to each body

Rob made a jersey-over-pads model in Meshy (`art/pads/jersey_pads_source.fbx`, 2.9 million faces, no UVs). It replaces
Meshy's jersey. Meshy's uniform keeps only its pants, socks and cleats, cut at its pants top (41.5"). The jersey's hem
comes down 2.8" over that line.
- Prep, once per new model: `art/pads/prep_jersey_pads.py` (Blender) does three things and writes
  `art/pads/jersey_pads.blend`:
  - cuts it to about 10,800 faces;
  - removes the model's inner wall (it has thickness, and fitting pushed the inner wall through the outer one);
  - turns every face to face out (turned-in faces drew as dark speckles).
- Fit: in `fit_meshy_kit.py`, matched by landmarks, not one overall scale:
  - Height, piece by piece:
    - the hem 2.8" under the pants top;
    - the sleeves' lowest point a little under the armpit;
    - the pads' top 1.4" over the top of the shoulder;
    - the collar's back just above that.
  - One width and one front and back depth for the whole jersey: the loosest any height needs to clear the torso
    (arms left out) by 0.8" at the hem, rising to 1.4" at the chest. So the model keeps its own shape (the pads' flare,
    the taper to the waist).
  - Each sleeve is turned about the shoulder joint down the arm. Only the sleeve turns, not the side panel under it.
  - Anything still within 0.6" of the skin, the neck or the pants' waistband is pushed out, smoothed so no lumps.
- Colour: the jersey uses the Meshy player's own team material, primary everywhere, secondary trim at the collar and
  sleeve ends.
- Cut body:
  - Two new rules:
    - skin that can see out past the jersey stays (the chest inside the V, the tops of the shoulders), with three rings
      round it;
    - a big man's armpit is held 5.5-8" under the shoulder joint (the OL's arms rest on his sides).
  - Fixed: the kit's FBX carried an extra root bone ("root_001"), which Unreal wouldn't merge into the skeleton.
- Still to check:
  - the collar stands a little high at the back;
  - the material is glossy (Meshy's);
  - one helmet and number for everyone;
  - gloves;
  - motion (plan step 5).

## Helmet and fabric on the Meshy bodies (2026-12-07)

Rob: "this is good, try doing the helmet"; then "The metahuman route every fit has been thoroughly unusable" (the
MetaHuman kit sections above are dead: the uniform is the Meshy bodies'), and the team colours "are currently very shiny".
- Helmet: `art/player_meshy/fit_helmet.py` (Blender) fits the Fab helmet to each body by measurement: the helmet's ear hole
  over the ear (up to 1.2 in ahead or behind), then the smallest size whose shell and pads clear the skull, tilt -9..+3 deg.
  Two earlier rules (smallest that clears; crown at most 1 in from the pads) left it perched on top of the head. Results
  (`fbx/helmet_fit.json`, in `FootballPlayerVisual.cpp` SetBodyForSlot): WR 0.78 (shell 9.2 in), RB 0.83 (9.8 in), LB 0.75
  (8.9 in). Shots: `shots/helmet_<body>_*.png` (Blender), `shots/unreal_helmets_front/side.png` (`Scripts/shot_helmets.py`).
- Shine: Meshy's roughness maps put the uniform at 0.42 (skin 0.57). `Scripts/add_fabric_to_player_material.py` edits
  M_PlayerTeam: jersey roughness 0.85, pants and trim 0.75, and a knit (`art/player_meshy/make_fabric.py`, a generated
  normal + height map) at 1/5 in stitches, strength 0.35, darkening 0.08 between stitches, on cloth only. Retune without a
  rebuild: `Scripts/tune_fabric.py`. Shots: `shots/fabric_before_front.png` / `fabric_after_front.png`.
- Open: the knit's direction turns with each UV island (faint patches up close); at playing distance it fades to plain
  colour.

## Home/away and trim (2026-12-07)

Rob: "Do 1 and 2" (`uniform-plan.md`: home/away, then trim). Road whites, sleeve and pants stripes, helmet stripe, team
logos on the helmet, numbers on the sleeves and the back of the helmet; the chest and back numbers now measured per
body (they floated off the slim WR's chest, and sank into the upper back). Details and files: `uniform-plan.md` "Done".
Shots: `art/player_meshy/shots/uniforms_front/back/side.png` (DC at home, Toronto on the road).

## Printed numbers, gloves and facemasks (2026-12-07)

Rob: "The numbers can't be adhered to the body?" then "Yes ... then do step 3" (`uniform-plan.md` extras). The chest,
back, sleeve and helmet numbers are now part of the jersey and shell materials (they wrap the chest, crease with the
jersey, take the knit), gloves on the WR, RB and LB in the jersey colour, and three facemasks by position (open, standard,
the lineman's cage). The offensive line body Rob mentioned isn't on this machine (Downloads and Temp checked); the last
body download was the linebacker, which is already in. Shots: `art/player_meshy/shots/uniforms_front/back/side/masks.png`.
Look for: numbers on a moving, bending player up close; the gloves in a catch; the cage only shows once the linemen
have their own body.
