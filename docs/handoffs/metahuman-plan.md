# MetaHuman players - the side plan

Goal (HANDOFF decision 21, SCOPE "Look"): the football players are MetaHumans. This is a side track: everything is built
and judged in a throwaway test level, and the game keeps the Meshy player until step 7 makes the switch something Rob
can try with one command-line switch. The final call between MetaHuman and bought models is still M5's (HANDOFF section 8).

Status 2026-12-04: tests 1 and 2 done, steps 2 and 3 first passes built (`playtest-notes.md`, "MetaHuman test" sections). Nothing here is committed yet.

## What we have

- **Engine side:** MetaHuman Creator plus **Core Data**, installed through the Launcher (5.8 → Options → "MetaHuman
  Creator Core Data"; ~5.9 GB in the engine's `Plugins/MetaHuman/MetaHumanCharacter/Content/Optional`):
  - texture synthesis (real skin);
  - 18 body types (male/female × short/medium/tall × under/normal/overweight);
  - 29 presets;
  - hair, beards and eyebrows;
  - base clothing and the setup for fitting clothes to body shapes.
- **Needs Epic:** auto-rigging runs on Epic's cloud, so the editor must be signed in to the Epic account.
- **Scripts** (`unreal/Football/Scripts`):
  - `create_metahuman.py`: makes a character, either from scratch or by copying a preset. It sets body measurements,
    auto-rigs, pulls skin textures and builds the result to `/Game/MetaHumans/<name>`.
  - `shot_metahuman_test.py`: dresses the character in the Meshy jersey shell and the Fab helmet, hides the preset's
    clothes, shoots it beside the Meshy player and times 22 of them on the field. With `MH_LINEUP` it dresses each
    position body in its fitted kit and cut body (step 3) and shoots the row.
  - The kit pipeline (step 3), per position: `art/pads/prep_jersey_pads.py` once per new jersey model (Blender,
    `-- <abs art/pads>`) → `export_metahuman_bodies.py` (full editor) → `art/metahuman_kit/fit_meshy_kit.py`
    (Blender: `blender -b --factory-startup --python fit_meshy_kit.py -- <source/X_Body.fbx> <fbx/SKM_MeshyKit_X.fbx>`;
    the older `make_kit.py` the same way) → `import_metahuman_kit.py` (commandlet).
- **Characters:**
  - `MH_TestPlayer` (test 1): the female base body, which came out wrong.
  - `MH_TestPlayerM` (test 2): the Bruce preset with a male body, real skin, a beard and a 6'2" pro build. The jersey
    now sits clean on him.
- **Animation:** everything stays on the UE5 mannequin skeleton (`animation-step1-plan.md`), so our clips can play on
  a MetaHuman by retargeting. Test 1 already played the mannequin idle on the MetaHuman body.
- **Roster data:** every player has a height, weight, arm and hand length (`mgmt` `Player::body`). Those are the
  inputs for step 2.

## Known problems

- **Body:** test 2 was slim because the targets were smaller than the Bruce preset's own body; step 2's templates
  fix that. The jersey shell is one size, so it hides most torso differences between positions.
- **Kit:** Meshy's uniform fitted per body: real pads, numbers, padded pants and cleats; no gloves yet. The cut body
  has no corrective rig, so check its joints in step 5.
- **Speed:** editor start with Core Data takes ~4.5 min, and opening one preset for editing takes ~1 min. Building
  many characters has to run in batches, unattended.
- **Unmeasured:** the face rig's CPU cost. The GPU cost was fine in test 1: 2.11 ms for 22 players against 1.59 ms
  for Meshy.

## The steps

1. ~~Install Core Data; rebuild on a male body with real skin.~~ Done 2026-12-04 (`MH_TestPlayerM`).
2. **Body by position.** First pass built 2026-12-04 (`MH_Pos_*`, playtest-notes "MetaHuman step 2"); waiting on
   Rob's look.  Four body templates:
   - WR/DB: 6'0", 195 lb, lean;
   - RB/LB: 6'0", 230 lb, thick;
   - QB/TE: 6'4", 245 lb;
   - OL/DL: 6'5", 315 lb, heavy.

   Start each from the closest stock body (male tall/overweight for linemen). Then set its measurements from the
   roster's height and weight, so a player's look follows his card. Check side by side against the Meshy player,
   and judge linemen on their own.
3. **The kit.** Now Rob's Meshy jersey over pads (`art/pads`, prepped by `prep_jersey_pads.py`, 2026-12-07) over
   Meshy's pants, socks and cleats, all fitted to each body by `art/metahuman_kit/fit_meshy_kit.py`
   (`MKIT_JERSEY=0`: Meshy's own jersey, 2026-12-05). Rob found the first pass, `make_kit.py`'s pushed-out skin, too
   rough. Each is worn over a "cut body" with the skin under the uniform removed (playtest-notes "MetaHuman step 3"
   sections). Next: gloves, a motion check. Target:
   our own art, fitted to the MetaHuman body (Core Data's clothing-fit setup is the alternative):
   - jersey with the pad shape built in, so no separate pad mesh (decision 21);
   - pants, socks, cleats and gloves.

   Team colours and numbers come through the same material setup as the Meshy player (`M_PlayerTeam`, `SetUniform`).
   The helmet we already have.
4. **Faces and skin.** Enough variety that a 53-man roster doesn't look cloned. Skin tone, hair and beard should
   come from the player's own data. Mostly seen on the sideline, in replays and on the management screens.
5. **Animation and cost.** Retarget our clips (run, cuts, tackles, the QB throw) and check where they break: hands,
   feet, the ball in the palm. Measure 22 players with the face rig running. Decide on LODs, and whether the face rig
   runs only in close-ups.
6. **Build pipeline.** One unattended run that makes a team's characters from the roster data. It needs a time
   limit, and it builds in the background, not at game start.
7. **Swap-in.** `-FootballMetaHumanPlayer`, next to `-FootballMannyPlayer`, so Rob can play a real game with it.
   It only becomes the default when Rob says so.

## Open questions for Rob

1. **Detail level.** Tests used the cheap build (Optimized / Medium). Is that enough for the broadcast camera, with
   something better only for close-ups and replays? Suggested: Medium for the field, decided at step 5 by the timing.
2. **Faces.** Generate one per player from his data, or hand-make a set (say 30) and reuse it? Suggested: a hand-made
   set first (faster, controlled), generated faces later if the set shows repeats.
3. **Linemen.** Is a decent heavy body good enough at first, with a custom lineman shape later?
4. **Order.** Body and kit first (steps 2-3: what the camera sees every snap) or face and skin first (step 4)?
   Suggested: body and kit first.
