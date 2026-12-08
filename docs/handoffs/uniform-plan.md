# Uniform plan (the Meshy bodies)

Rob, 2026-12-07: the MetaHuman kit route is dropped ("every fit has been thoroughly unusable"; `metahuman-plan.md` step 3
and the MetaHuman sections of `playtest-notes.md` are history). The game's players are Meshy bodies with the uniform
built in, recoloured by `M_PlayerTeam` (mask: R jersey, G pants and trim, B skin).

## Done
- WR, RB and LB bodies re-skinned onto the mannequin (`art/player_meshy/reskin_to_mannequin.py`), blank-uniform masks
  (`make_blank_masks.py`), in game by slot with real heights (`FootballPlayerVisual::SetBodyForSlot`). Every other slot still
  wears the first Meshy player.
- Helmet fitted by measurement on each body (`fit_helmet.py`), shell in the jersey colour, facemask in the trim.
- Matte cloth and a jersey knit (`make_fabric.py`, `Scripts/add_fabric_to_player_material.py`, retune with
  `Scripts/tune_fabric.py`).
- Home and away (2026-12-07): home in its primary, the road side in white with its primary as the trim (pants, stripes,
  numbers) - unless the home jersey is light (luminance > 0.5), when the road side wears its colour
  (`FootballTeams::UniformJersey`, `FootballGameDirector::Dress`). The helmet stays the team's either way.
- Trim (2026-12-07): `art/player_meshy/make_trim.py` measures each body (two sleeve stripes 0.55-0.95 in and 1.35-1.75 in in
  from the sleeve's hem, a 1.4 in pants stripe down the outside of each leg; `textures/T_<BODY>_Trim.png`), the chest and
  back numbers' distance off the body (the furthest point under each number) and the sleeve numbers' spots (on the
  shoulder, centred 3 in above the hem, 2.75 in tall); `fbx/trim.json`. Sleeve stripes in the trim colour, the pants stripe
  in the jersey colour. Helmet: a 1.9 in centre stripe in the facemask colour, the team's logo on both sides (the league's
  logos.json marks, `Scripts/make_logo_atlas.py` -> one texture), a 2.5 in number low on the back. Materials:
  `Scripts/add_trim_and_logos.py`. Check: `Scripts/shot_uniforms.py` (two teams dressed by the game's own code;
  `shots/uniforms_front/back/side.png`).
- Fixed on the way: the 3D game read the league's teams from the old `teams.json` layout ("teams"); since #23 it is
  "slots" + "identities", so every game fell back to plain blue and orange. `FootballTeams::All` reads both now.
- Fixed: the numbers' colour went through an sRGB step twice (dark trims came out pale).
- Numbers printed on (Rob 2026-12-07: "the numbers can't be adhered to the body?"): the chest (8 in), back (10 in) and
  sleeve (2.75 in) numbers are drawn into the jersey material, projected onto each body in its rest pose
  (PreSkinnedLocalPosition), so they bend, stretch and crease with the jersey and take its knit and folds; no more
  floating, sinking or edge-on cards. Digits: `Scripts/make_digit_atlas.py` (`textures/T_Digits.png`, a block face, two
  digits about 1.3x as wide as tall); materials: `Scripts/add_numbers_to_materials.py`; spots per body from `trim.json`
  (`AFootballPlayerVisual::PlaceNumbers`). The helmet's back number is drawn on the shell the same way. The text cards
  stay only for the mannequin look.
- Extras (2026-12-07): **gloves** on the bare-handed bodies (WR, RB, LB) in the jersey colour, from a 1 in cuff past the
  wrist (`make_trim.py`, the trim texture's blue; road whites wear white gloves). **Facemasks by position**
  (`football-helmet/tools/make_facemasks.py`, `Scripts/import_facemasks.py`): open (QB, receivers, DBs - the two short
  verticals out), standard (RB, TE, LB), the lineman's cage (a centre bar and the verticals run up to the brow bar;
  slots 13+). Check: `Scripts/shot_uniforms.py` -> `shots/uniforms_masks.png`.

## Next (in order)
1. **The rest of the bodies:** QB, TE, OL, DL from Meshy (Rob: generate and download each Auto-Rigged so it has fingers,
   with a higher-poly export to end the faceting). The LB is in (2026-12-07). No offensive line download has reached
   this machine yet (checked Downloads and Temp, 2026-12-07). Claude: re-skin, mask, trim, helmet, import - and the
   linemen get the cage.
2. **Roster numbers:** each player's number from management instead of the slot's (the roster passed into the 3D game).

## Known gaps
- The first Meshy body (every slot without a new body: QB, TE, OL, DL) wears its own built-in helmet: no team logo,
  stripe, helmet number or facemask style (so the lineman's cage isn't seen in a game yet), and its colour comes from
  the jersey (white on the road). Goes away with the new bodies.
- Watch mode and the drills use the plain Home / Away colours; league teams come through Play Now and game day.
- Gloves are flat colour (the hands' own shading is the skin's, so it is not used); no glove texture or palm.

## Future options (Rob, 2026-12-07: keep for later)
Today the folds and ripples are painted into each body's textures: every copy of a body has the same folds, and they
stretch with the body but never form or go flat.
- **A. Folds that react to movement:** a second set of fold maps per body (bunched stomach, creased armpits, knees)
  faded in by joint angle (spine bend, arm raise, knee bend). Cheap to run; the fold maps are made per body.
- **B. Variety between players:** each player's folds a little stronger or weaker and shifted, so two WRs side by side
  don't match. Cheap; variety only, the folds still don't move.
- Not planned: cloth simulation of the jersey (too costly for 22 players, wrong for a tight jersey).
