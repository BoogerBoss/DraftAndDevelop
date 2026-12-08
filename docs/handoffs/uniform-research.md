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
