# Stadiums (stadium plan step 6)

One file per team slot (`<slot>.json`, the slot ids of `league/teams.json`): how the team's ground looks in the 3D game.
The ground belongs to the slot (the franchise), so it stays when a team is renamed. The build facts are not here: the
**roof**, **surface** and **capacity** are the slot's `"stadium"` in `league/teams.json`, which management reads too, and the
stadium's name is the identity's `stadiumName`. The 3D game reads both (`FootballStadiums.cpp`). A team without a file
plays in the plain ground (the step 5 bowl). `//` comments are allowed.

| Field | Values | What it does |
|---|---|---|
| `slot` | the team slot | (must match the file name) |
| `decks` | `2` or `3` | 3: lower bowl, club deck, upper deck; 2: lower and upper |
| `suites` | `true` / `false` | a ring of glass suites behind the club deck (3 decks) or between the two decks |
| `seats` | `primary`, `secondary`, `#rrggbb`, `mixed` | the seats' colour (a team colour is darkened to read as plastic; a `#` colour is used as given); `mixed`: primary, secondary and black scattered |
| `facade` | `#rrggbb` | the deck fronts, back walls and towers |
| `concrete` | `#rrggbb` | the steps (default grey) |
| `endZones.colour` | `teams`, `primary`, `secondary`, `#rrggbb` | `teams`: each end zone in its defending team's colour (the plain ground); otherwise both end zones the home colour |
| `endZones.text` | `teams`, `name`, `city-name`, `none` | `teams`: each team's name in its own end zone; `name`: the home name in both; `city-name`: the city in the home team's end, the name in the other |
| `midfield` | `logo`, `name`, `none` | the home logo (from `league/logos.json`) or name at midfield |
| `board.place` | `ends`, `one-end`, `centre` | the video boards: one over each end, one over the far (+X) end, or a four-sided board hung over midfield (needs a roof; an open ground gets `ends`) |
| `board.width` | metres, 20-70 | the end boards' width (a centre board's long faces are 0.6 of it) |
| `lights` | `rim`, `towers`, `both` | the field lights on the stand rims (or under the roof's front edge), on four corner towers, or both (the plain ground) |
| `around` | `city`, `trees`, `hills`, `mountains`, `water`, `desert`, `plain`, `none` | what's beyond the stadium (seen only from high, wide views) |
| `seats` (list) | e.g. `["primary", "secondary", "black"]` | (stadium v2 step 8) several seat colours (words as above, `black`, or `#rrggbb`), laid out by `seatPattern` |
| `seatPattern` | `mixed`, `decks`, `sections`, `fade` | several colours: scattered seat by seat (default), one a deck (lower, club, upper: the first, second, last), the sections between the aisles taking turns, or bands of rows up each deck |
| `roofStyle` | `steel`, `white`, `glass`, `team` | (v2 step 8) a roof's look: grey steel (default), white fabric, pale glass panels on a close grid of trusses, steel in the team's colour |
| `banners` | list of years | (v2 step 8) a title banner each, at the -X end: hung under a roof's front edge, else on the rim on two posts; the team's colour, the year and CHAMPIONS in its second colour (dressing: the league's own history doesn't feed it yet) |
| `ringOfHonour` | list of `{"name", "number"}` | (v2 step 8) the ring of honour: a band in the team's colour under the upper deck's ribbon boards on both sides, the names and numbers along the +Y side (fictional, as dressing) |
| `climate` | cold, wet, mild, warm, dry | (stadium v2 step 5) the weather an open ground's games roll from, each game by its seed: cold - rain 12%, snow 10%, fog 4%; wet - rain 30%, fog 8%, snow 2%; mild - rain 14%, fog 5%, snow 1%; warm - rain 10%, fog 2%; dry - rain 3% (default mild; a shut roof: always clear; `-FootballWeather=` overrides) |
| `skyline.tallest` | metres, 40-500 | (city and water grounds) the tallest tower downtown (default 220) |
| `skyline.density` | 0.3-1.5 | how built-up the blocks are: more and taller low-rise buildings, fewer parks (default 1) |
| `skyline.downtown` | degrees | downtown's bearing from midfield: 0 beyond the +X end, 90 off the +Y sideline (its mirror through midfield too: the stadium turns with the ball) (default 90) |
| `skyline.distance` | metres, 500-3000 | midfield to downtown's middle (default 1200) |
| `crowd.away` | 0-0.4 | the visitors' share of the lower seats (one block in the far corner) |
| `crowd.loud` | 0.5-1.5 | the crowd's sound, times |
| `crowd.standing` | `home-end`, `both-ends`, `none` | which lower-deck ends stand all game |
| `roofClosed` | `true` / `false` | a retractable roof shut (default open); `-FootballRoof=open|closed` overrides |

Roofs (from `teams.json`): `open` none; `canopy` a ring of roof over the upper deck, the lights hung under its front edge;
`retractable` the canopy, two rails over the field and the roof's panels (shut: over the field; open: parked over the
ends); `dome` a fixed roof. Under a shut roof the game uses the indoor light (the banks at full, no sun).

Capacity sets the size: the bowl adds or takes away rows (lower and upper decks) until its seats come to the capacity.

Review switches: `-FootballStadium=<slot>` plays in that team's ground (`plain` the plain one); `-FootballHome=<slot>
-FootballAway=<slot>` (watch and drill games) set the teams; `-FootballRoof=open|closed`.
