# Uniform research pass (2026-12-07)

Rob: research how to make the jersey's materials, the helmet's size and fit and the jersey's details more accurate,
cleaner, better aligned and better looking; then an hour in each of three directions from commit 1b45166, shown side by
side for Rob to pick one.

## What real kit is
- **Jersey build:** polyester body knit, breathable **mesh side panels** (under the arms, down the sides), a shinier
  "**dazzle**" fabric on the shoulders on many cuts, a **rib-knit / lycra collar**, the league shield stitched at the neck.
  ([Nike](https://www.nike.com/help/a/nfl-jersey), [Wooter](https://wooter.com/products/pro-tackle-twill-football-jerseys-football))
- **Numbers:** on-field jerseys use **tackle twill**: twill cut-outs zig-zag stitched on, raised and with a different
  sheen from the body, usually with an outline layer; cheaper jerseys screen-print them flat.
  ([owayo](https://www.owayo.com/hockey/tackletwill-us.htm), [Fanatics](https://www.fanatics.com/nfl-jerseys-faq/x-117))
- **Helmet fit:** the front edge about **1 in above the eyebrows**; **ear holes centred on the ears**; snug all round
  (it moves with the head); the back rim covers the base of the skull; the facemask about **two finger-widths (~1.5 in)
  from the nose**. ([CDC Heads Up](https://www.cdc.gov/headsup/pdfs/helmets/HeadsUp_HelmetFactSheet_Football_v5.pdf),
  [Xenith](https://xenith.com/blogs/the-huddle/how-to-properly-fit-a-football-helmet),
  [USA Football](https://tshq.bluesombrero.com/portals/27055/docs/usafootball%20helmet%20guide.pdf))

## What Unreal gives
- The **Cloth shading model** (Fuzz Colour + Cloth amount) adds the thin fibre sheen a knit has at grazing angles; 0 is
  the default diffuse. ([Epic docs](https://dev.epicgames.com/documentation/en-us/unreal-engine/shading-models-in-unreal-engine))
  Known quirk: the fuzz is added on top of the diffuse ([forum](https://forums.unrealengine.com/t/incorrect-cloth-shading/2607782)), so keep it subtle.

## What ours does today (1b45166)
- One knit everywhere on the jersey, matte; numbers flat (screen-print look) in one colour.
- Meshy's baked shading (ShadeTex x 2) carries its blotches and painted folds; up close, white jerseys look noisy.
- The helmet is placed by the ear hole and the smallest scale that clears the skull; the brow line and the facemask's
  distance from the nose are not checked.

## The three directions
- **A - Real construction:** jersey zones as real jerseys are made (dazzle shoulders, mesh side panels, rib collar),
  the cloth sheen, tackle-twill numbers (raised, stitched outline), the helmet fitted to the fitting guide's landmarks.
- **B - Clean read:** the baked noise taken out (smoothed shading, flat clean panels), bold outlined numbers, crisp
  trim, a glossier helmet with a stronger silhouette: a cleaner, broadcast-game look.
- **C - Tailored alignment:** the current look kept, but everything sits right: numbers centred on each chest and back
  panel and sized to it, stripes square to the sleeves, a collar trim band, the helmet tight to each skull with the
  logo and stripe centred, the facemask's gap to the nose checked.

## Direction B - the clean read (branch `uniform/b-clean`, shots `art/player_meshy/shots/uniforms_B_*.png`)
- **The facets were the bodies, not the paint.** Meshy's bodies are about 10,000 triangles and their normal map was
  baked to hide the flat faces; under a low sun the arms and jersey still showed triangles. Turning the normal map
  down made it worse (that ruled out the textures), and so did re-importing with different normals. Fix:
  `art/player_meshy/subdivide_body.py` splits every triangle once (60,000 triangles a body) and lifts the new points
  onto a curved surface (Phong tessellation; the original points stay put, so the body keeps its size: height changes
  by under 0.01 in). A Catmull-Clark smooth was tried first: it shrank the surface and the layers under the jersey
  poked through as dark wedges. The skin weights and UVs carry over, so the masks, numbers and stripes land as before.
- **Meshy's normal map** is turned down to 30% on cloth and 70% on skin (ClothNormal 0.7 / SkinNormal 0.3 toward flat)
  before the knit goes on top: on the rounder bodies the full map overshoots.
- **Knit lighter:** KnitStrength 0.35 -> 0.22, KnitShade 0.08 -> 0.05: the panels read as one clean colour.
- **Bold outlined numbers:** one flat outline 5% of the height each side, in the trim (or the helmet trim when the
  face is already the trim; black or white when it would vanish); no stitching, no shadow.
- **Gloves cover the nails** (the glove now takes every non-cloth texel of the hand).
- **Glossier helmet shell:** roughness 0.25 -> 0.16 (painted and clear-coated).
- `clean_shade.py` (smoothing the baked shading) changed little on these bodies (their shading is nearly blank); kept.
- To rebuild: Blender `subdivide_body.py` per body, then in Unreal `reimport_meshy_meshes.py`, `add_trim_and_logos.py`,
  `add_numbers_to_materials.py`, `add_clean_read.py`; build the editor (the outline colour is set in C++).

## Direction C - tailored alignment (branch `uniform/c-tailored`, shots `art/player_meshy/shots/uniforms_C_*.png`)
The 1b45166 look kept; everything measured on each body (`make_trim.py`, `fit_helmet.py`) and placed to it.
- **Numbers placed by panel:** the front number's top 2.5 in under the collar's V, the back's 5 in under the back of the
  collar (room for a name bar), 8 in / 10 in tall (the panels are 20-24 in wide, so no body needed them smaller). They
  were already centred across (within 0.1 in); they now sit 1/2 in (WR front) to 2 in higher than before, where real
  numbers sit. The old QB body (`SKM_MeshyPlayer`) doesn't measure cleanly and keeps its old spots.
- **Sleeve stripes parallel to the hem:** the hem is cut on a slant (4-11 degrees off square to the arm); the stripes
  now follow its best-fit plane instead of running square to the bone.
- **Collar band:** the jersey within 3/4 in of the neck, round the whole collar and down the V, in the trim colour.
- **Helmet logo centred:** in the side's clear patch, the point furthest from the ear hole, the vents, the rim, the
  straps and the facemask mounts: 1/3 in further back and 1/2 in lower than before, 4.2 in across (was 4.6 in, which
  touched the strap or a vent).
- **Helmets tighter:** the ear hole may sit up to 0.4 in above or below the ear and the facemask must stand at least
  1.25 in off the nose (the guide's ~1.5 in): RB shell 0.83 -> 0.80 (facemask 2.0 -> 1.5 in off the nose), LB 0.75 ->
  0.74 and 0.4 in lower (skull-to-pad gap 1.65 -> 1.2 in, facemask 1.6 -> 1.45 in). The WR's fit doesn't change (its
  facemask stays 2.1 in off the nose: a smaller shell would hit his nose first).
- Not done: the baked shading's blotches stay (that is B's work), no outline on the numbers.
- To rebuild: Blender `make_trim.py` and `fit_helmet.py`, then Unreal `add_trim_and_logos.py`; build the editor.
