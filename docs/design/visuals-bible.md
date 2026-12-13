# The Visuals Bible (bible 22; [index](bibles-index.md))

Everything the game looks like: player models and animation, team identity and logos, uniforms, stadiums and graphics.

**Status: stub** (created 2026-12-10, Rob). Nothing here is ruled yet. A rule counts as settled only when it is
reviewed and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs
and the proposals are what's built, not what's ruled.

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- **Player models:** bodies built from the person's measures (height, weight, arm length, hand size); the MetaHuman pipeline. *Stub.*
- **Animation:** every on-field action, and how sim bodies map to animated bodies (the player capsules). *Stub.*
- **Team identity:** names, colors, logos. *Stub.*
- **Uniforms and helmets:** uniform sets and the helmet. *Stub.*
- **Stadiums and fields:** venues, turf, markings. *Stub.*
- **Graphics:** broadcast graphics, banners, menus' art, the look of the screens. *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date.

### Terms

- None captured yet.

### Rules

- The player capsules (proposals/player-capsules.md, the player model session's): how sim bodies map to 3D bodies. (2026-12-10)
- The uniform plan (docs/handoffs/uniform-plan.md, not this session's file). (2026-12-10)
- The helmet is prepped in the 3D pipeline; the jersey is next (UE 5.8, MetaHuman, Blender). (2026-12-10)
- Team identity sits with League and World's teams and Owner, Business and Fans' brand; ownership of the look is here (Rob 2026-12-10). (2026-12-10)
- Jersey v2 (Rob 2026-12-13, built on jersey/v2; `-FootballJerseyV1` the old look): step 1, the cut by position - the pads' size (how far the jersey stands off over the shoulder caps) and the cut (how far the torso and sleeves hang off, + loose / - snug) by slot, in inches: receivers and DBs 0.43 / -0.24, the back 0.79 / -0.08, the QB 0.63 / 0, linebackers 1.1 / +0.12, tight ends 1.0 / +0.16, the fullback 0.94 / +0.08, both lines 0.94 / +0.47; the jersey tucked into the pants at its hem (`AFootballPlayerVisual::PlaceFit`, `Scripts/add_jersey_fit.py`). Placeholder values, picked by eye. (2026-12-13)
- Jersey v2 step 2, real fabric (`Scripts/add_jersey_fabric.py`): the jersey's body panels an athletic mesh (a hole every 0.18 in, staggered), the shoulders and sleeves above the pads' line (the yoke) a plain knit, the pants a twill with a little sheen; stitched seams (side, shoulder, raglan, collar band, waistband) as double rows of short dashes. Faded out by distance so far away the cloth reads plain. (2026-12-13)
- Jersey v2 step 3, numbers and names (`Scripts/add_jersey_lettering.py`, atlas `Scripts/make_glyph_atlas.py`): four team fonts (0 block, 1 condensed, 2 serif, 3 modern); numbers front, back and on both sleeves with up to two outlines; the player's surname on the back in 2.5 in letters 1.25 in above the number, narrowed to fit 11 in across when long, an optional name plate behind it. Lettering is sewn on: solid, no mesh through it. Placeholder rule until step 4's team data: outline in the other team colour on road whites, white on a dark jersey, near black on a light one. Kick units and substitutes wear no name (the director knows only the starters' slots). (2026-12-13)
- Jersey v2 step 4, team sets from data (`data/uniforms/<slot>.json`, format in its README; `FootballUniforms.cpp`, `Scripts/add_jersey_kit.py`): every team has a home, away and alternate set - jersey, numbers, outline, pants and pants stripe, socks and sock stripe, sleeve stripes (none, single, double, triple, tv, sash, fade), collar, name plate, helmet shell, facemask, stripe, logo and finish - in colour words (primary / secondary / white / black / #hex) so a recolour carries through. Which set is worn: the home side wears its home (dark) set, its alternate in about one game in eight (from the seed); the road side its away set, or whichever of its sets parts most from the home jersey when the two are too close. The 32 looks were invented (Rob 2026-12-13, "invent uniforms"). A team without a file wears the old look. (2026-12-13)
- Jersey v2 step 5, pose-driven wrinkles (no cloth physics; `Scripts/add_jersey_wrinkles.py`, `AFootballPlayerVisual::UpdateWrinkles`): each frame the skeleton gives each arm's raise (0 hanging as at rest, 1 straight up), the bend forward (1 at 60 degrees between chest and pelvis) and each knee's bend (1 at 100 degrees). Arms down: soft folds gathered under the arms. An arm raised: the jersey pulled tight over that pad (the cut taken in on that side, the underarm folds smoothed) with tension lines running from the pad down and in. Bent over: folds across the belly. Knee bent: folds across the pants above and behind the knee. Folds are drawn in the normal only (a bump), the pull in the fit's offset. (2026-12-13)
- Jersey v2 step 6, wear and weather (`Scripts/add_jersey_wear.py`; `AFootballPlayerVisual::TickDirt` / `PushWear`; `FootballField::PlayersWet`): each player's dirt (front, back, knees, all over; 0..1) builds while he's on the ground - face down his front, on his back his back, his knees either way, about 2 seconds down to fill a side - and stays with him all game (the director keeps it by side and number when bodies change hands). The game's own share on top: everyone 0.18 all over by the end, linemen's knees 0.6 and fronts 0.3. Stains are patches from a cloudy noise (more dirt, more patches), smeared along the body; green grass going to brown mud as the field soaks, black crumb on artificial turf; they show strongly on whites, faintly on dark jerseys. Rain soaks the players faster than the turf (0.45 wet at kickoff to 1 by the end; snow 0.25 to 0.5): the cloth darker (light colours most), a slight sheen. The alternate set's pick mixes the home team into the seed. (2026-12-13)
- Jersey v2 step 7, gear by player (`Scripts/add_jersey_gear.py`; `AFootballPlayerVisual::SetGear`): each player's gear is rolled from his side and number, so it's the same all game and two team-mates seldom match. Gloves: his jersey's colour (4 in 10), the numbers' (1 in 4), white (1 in 5) or black. Arm sleeves (skill players about 1 in 2, linemen 1 in 5, the rest 1 in 3): both arms, the forearms, or one arm, in the jersey's colour, black or white, over the skin from the jersey's cuff (forearms from the elbow) to the wrist. Cleats: black (half), white (3 in 10) or the numbers' colour. A towel tucked in at the front of his waist on the right, hanging about 9 inches down the thigh (QBs 8 in 10, skill players 1 in 3, the rest 1 in 10; white, now and then the jersey's colour), drawn on the pants so it moves with the leg. A smoked visor behind the facemask (linemen 1 in 10, the rest 1 in 4); `-FootballVisorAll` puts one on everyone for review. `-FootballJerseyV1` turns it all off. (2026-12-13)
- Jersey v2 step 8, close-up (`Scripts/add_jersey_twill.py`): numbers and names are tackle twill sewn on - no mesh holes or printed knit through them, their own fine diagonal weave, a soft satin shine, and a raised edge (about a millimetre) that catches the light; the folds still run across them. The lettering reports its coverage (Cover) to the fabric's roughness and normal; so nothing on the lettering's colour path may read the pixel normal (the pants' sheen uses the vertex normal). Arm sleeves get a fine compression rib and a hem at each end. (2026-12-13)

### Measures

- None captured yet.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Person (body measures), Game Day Bodies (what the bodies do), League and World (the teams). Pointed to from: 3D Gameday, Owner, Business and Fans, Game Modes, Menus and Saves.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-10: created as a stub (Rob, the bible reorganization).
