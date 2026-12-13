# Uniforms (jersey v2 step 4)

One file per team slot (`<slot>.json`, the slot ids of `league/teams.json`): the team's three uniform sets in the 3D game.
Like the stadiums, the look belongs to the slot. The 3D game reads them (`FootballUniforms.cpp`); a team without a file wears
the old look (its primary at home, white on the road, its colours as trim). `//` comments are allowed. The first files were
invented by `tools/uniforms/make_uniform_data.py` (Rob 2026-12-13: "invent uniforms"); edit the json from here on.

**Which set is worn.** The home side wears `home` (the dark set); the road side wears `away` (usually white). The home side
wears its `alternate` in about one game in eight, picked from the game's seed and the home team. If the two jerseys are too close to tell
apart, the road side switches to whichever of its other sets differs most. `-FootballUniform=home|away|alternate` forces
the home side's set (for review).

Colours: `primary` / `secondary` (the team's colours from `league/teams.json`, so a recolour carries through), `white`,
`black`, or `#rrggbb`. `none` where a field allows it.

| Field | Values | What it does |
|---|---|---|
| `slot` | the team slot | (must match the file name) |
| `font` | `block`, `condensed`, `serif`, `modern` | the numbers' and the name's lettering, all three sets |
| `jersey` | colour | the jersey's body and sleeves |
| `numbers` | colour | the numbers (front, back, sleeves) and the name on the back |
| `outline` | colour or `none` | an outline round the numbers |
| `pants` | colour | the pants |
| `pantsStripe` | colour or `none` | a 1.25 in stripe down the outside of each leg |
| `socks` | colour | the socks |
| `sockStripe` | colour or `none` | a 1 in band round the calf |
| `sleeves.style` | `none`, `single`, `double`, `triple`, `tv`, `sash`, `fade` | the sleeve stripes: one band near the cuff; two; three; `tv`: a stripe over the top of the shoulder and a cuff band; `sash`: a diagonal band; `fade`: the sleeve shading into the colour toward the cuff |
| `sleeves.colour` / `colour2` | colour | the stripes' colours (the second for double, triple's middle, the tv cuff band, the sash's edge, the fade's cuff end) |
| `collar` | colour | the collar band |
| `nameplate` | colour or `none` | a bar behind the name on the back |
| `helmet.shell` / `facemask` | colour | the shell and the facemask |
| `helmet.stripe` | `none`, `single`, `double`, `wide` | the centre stripe (`double` draws as a thin single stripe for now) |
| `helmet.stripeColour` | colour | the stripe and the logo's second colour |
| `helmet.logo` | `true` / `false` | the team logo on both sides |
| `helmet.finish` | `gloss`, `matte`, `chrome` | the shell's shine |
