# Stadium plan: more accurate, better looking

Written 2026-12-11. Based on main at 679d68c (`unreal/Football/Source/Football/FootballField.cpp`) and web sources listed at the end.
Nothing in the repo was changed.

> Copied 2026-12-11 from `origin/research/bible-proposals:research/bible-proposals/stadium-plan.md`.
> **Built so far (2026-12-11, steps 1-2):** `FootballField::SpawnGame` paints the turf with `M_Turf`
> (`unreal/Football/Scripts/make_turf_material.py`), its marks from `art/stadium/make_field_marks.py` (every Rule 1 mark in the
> table below, NFL or college hashes), mowing bands every 5 yd, wear, wetness, grass or artificial; orange pylons; padded
> goalposts; the coaches' line yellow. Grass: Poly Haven "Leafy Grass" (CC0). Switches: `-FootballOldField`,
> `-FootballCollegeHashes`, `-FootballTurf=artificial`, `-FootballWear=`, `-FootballWet=`, `-FootballStripes=`. Shots:
> `docs/reports/stadium/`. Not yet: the end-zone names and midfield name are still text actors; no crown; no ribbons.
> **Step 3 (2026-12-11):** `FootballLighting` - day / dusk / night presets on the map's sun, sky light, fog and bloom; two 60 m
> soft rect lights on the upper deck's rims and one over the field (7000 K) for the banks; glowing fixtures on the rims and
> towers (`M_Glow`); a video board over each end showing the score bug (`M_Board`, a render target redrawn when it changes).
> `-FootballMegaLights` turns each rim into 24 spot lights. Switches in CLAUDE.md; shots and frame times in `docs/reports/stadium/`.
> **Step 4 (2026-12-11):** `FootballCrowd` - about 47,500 fans (a seat every 55 cm, 88% full) in place of the boxes. Three
> low-poly near fans (slim, heavy, slim in a cap; 230-260 vertices) in the lower deck and a boxy far fan (88) in the upper
> deck stand in for impostors. Seven clips (sit, sit and clap, stand, stand and clap, cheer, arms up and jumping, hands on
> head) are made and baked to vertex animation textures in Blender (`art/stadium/crowd/make_fans.py`; hand-posed rigid
> parts, not the engine's AnimToTexture, which needs a skeletal mesh and clips the project doesn't have). `M_Fan`
> (`Scripts/make_crowd_assets.py`) plays each fan's clip with its own phase and speed. Shirts come from the fan's side
> (home, or the visitors' corner), skin, trousers and caps from a per-fan random number. Each side's mood
> (`MPC_Crowd`: dismay, calm, into it, wild) comes from the game director: a touchdown or a 20+ yard play makes the
> scoring side wild and the other in dismay for a few seconds; third down before the snap brings the defence's fans up
> clapping; momentum 3+ brings a side into it. The section behind one end zone stands. A change ripples through a section
> over a third of a second. Switches: `-FootballOldCrowd`, `-FootballCrowdSeat=<cm>` (43 gives about 60,000),
> `-FootballCrowdFill=`, `-FootballCrowdStill`, `-FootballCrowdMood=H,A|cycle`, `-FootballCrowdCam=side|away|end`.
> **Step 5 (2026-12-11):** the bowl in `FootballField::SpawnStadium` - three decks: the lower bowl (26 rows, rake 20 to 28
> degrees), a club deck (8 rows, 26-30) and the upper deck (22 rows, 30-34), each row a little steeper than the one below.
> 54,177 seats (a pan and a back each, a dark shade of the home colour) every 55 cm, an aisle every 14 m (radial on the
> corners). Behind the club deck a ring of suites: two storeys of glass, mullions every 4 m, lit strips. Ribbon boards
> (`FootballLighting::DressRibbons`, one repeating panel with the score and clock) on the lower deck's back wall and the
> upper deck's front. A press box across from the home bench over the club deck's back rows. A players' tunnel under the
> -X end, lit inside. Legs and a catwalk under the end-zone video boards. The upper rim is about 3.3 m higher and
> as far back as before. `-FootballOldBowl` builds the two straight decks as before; `-FootballCrowdCam=press|tunnel`
> for review. Not yet: vomitories, stair rails, roof, seat colours per team (step 6 data).
> **Step 6 (2026-12-12):** each team's ground from data. `data/stadiums/<slot>.json` (32 files, format in its README) holds
> the look: two or three decks, suites or none, seat colours (a team colour, a hex, or mixed), the facade, the end zones
> (each team's colour as before, or both the home colour; the names, or the city in one end and the name in the other),
> the home logo or name at midfield (`M_FieldLogo`, `Scripts/make_field_logo.py`, from the helmet logo atlas), the video
> board (both ends, one end, or four faces hung over midfield; its width), the lights (rims, towers or both), what's
> around it (city, trees, hills, mountains, water, desert, plain) and the crowd (the visitors' share, how loud, which
> ends stand). Roof, surface and capacity stay in `league/teams.json`, which management reads: the surface sets the turf,
> the capacity the number of rows (the bowl adds upper and lower rows until its seats reach it: 58,000 to 82,500), the
> roof is built - a canopy over the upper deck with the lights under its front edge, a dome's lid, a retractable's rails
> and panels (shut, or parked open over the ends) - and under a shut roof the game uses an indoor light preset (banks
> at full, no sun). `FootballStadiums.cpp` reads it; the game director, the menu backdrop and Play Now use the home
> team's ground. A team without a file, and `-FootballOldBowl`, get the plain ground (step 5's). Switches:
> `-FootballStadium=<slot>|plain`, `-FootballRoof=open|closed`, `-FootballHome=<slot> -FootballAway=<slot>` (watch games).
> **Bowl extras (2026-12-12):** vomitories - a portal in the middle of every other section on the straights, six rows
> deep in the lower deck's middle and four in the upper deck's front, a dark mouth to the field and a rail round the top
> (24 in the plain ground); a handrail up the middle of every aisle with a post every fourth row. Fixed: the corner
> aisles drifted from row to row (the spacing's phase); they now run straight up the slope as step 5 meant.
> **Leftovers (2026-12-12):** the press box's strip reads by day (a brighter strip under its eave and a lit ceiling behind
> the glass); a city or waterfront ground's towers have lit windows at dusk and night (a third of each floor's quarters);
> the end-zone and midfield names are paint on the turf from one atlas of every team name and city
> (`art/stadium/make_field_names.py` -> `T_FieldNames`, index `data/stadiums/field-names.json`; `M_FieldName` by
> `Scripts/make_field_logo.py`; a name not in it stays text); and a game played from the franchise fills the stands from
> management's gate for it (`home_game_quote`, the business model's price and demand before the game): a sellout looks as
> before (88% of seats with a fan in them), fewer sold leaves the upper deck emptiest (each deck's share of the shortfall:
> lower and club 0.4, upper 1.6). Not built: the upper-deck impostors (not needed: New York's 73,000 fans run at 7.9 ms),
> a crowned field.

## The answer

Keep the stadium built in code and driven by data, and swap the grey cubes for a few real pieces in order of payoff:

1. **The field first.** It fills most of the frame behind the QB camera, and today it is missing marks every real field has
   (hash marks, 1-yard ticks, the 6 ft border, arrows, pylons). One turf material with mowing stripes and painted lines
   fixes accuracy and looks better in the same step. Small job, biggest gain.
2. **Lighting second.** Stadium-light glare and a night look do more for "real" than more geometry.
3. **Crowd third.** Replace one box per fan with low-poly people that move, baked into textures so 60,000 of them stay cheap.
4. **Stands and set dressing last.** A small modular kit (seat row, stair, rail, facade panel, scoreboard, tunnel), placed by the
   same code that lays out the bowl today, with team colours and stadium variety in a data file.

## 1. What a real field and stadium look like (and where ours differs)

### Field markings (NFL Rule 1 unless noted)

| Item | Real spec | Ours today |
|---|---|---|
| Field | 360 x 160 ft, 10-yd end zones | Correct |
| Line width | 4 in; goal line 8 in | Yard lines ~4 in, goal line ~10 in: fine |
| Sidelines / end lines | Solid white border **6 ft** wide (narrower allowed in college) | 15 cm stripe: too thin |
| Hash marks | NFL 70 ft 9 in from each sideline (18 ft 6 in apart, same as the goalposts); college 60 ft (40 ft apart); 4 in x 2 ft | **Missing** |
| 1-yard ticks | 2 ft ticks every yard along each sideline and at the hashes | **Missing** |
| Numbers | Every 10 yd, 6 ft tall, tops ~9 yd in from the sideline (sources differ by a yard on the exact spot) | Right size and spot, but drawn as flat unlit text in a default font |
| Arrows | White arrow beside each number except the 50, long sides 36 in, cross side 18 in, pointing to the nearer goal | **Missing** |
| Try line | NFL 3 ft line on the 2; college a mark on the 3 | **Missing** |
| Goalposts | Uprights 18 ft 6 in apart, crossbar 10 ft, NFL uprights at least 35 ft above the bar (college 20-35), yellow, on the end line, gooseneck; ribbons on top | Correct dimensions; plain boxes, no padding or ribbons |
| Pylons | Orange, at the inside edge of the lines at the four corners of each end zone (and goal line) | **Missing** |
| Coaches' area | Solid yellow 8 in line 6 ft behind the border | A white strip 4 yd off: should be yellow |
| Benches | Anywhere between the 30s; nothing rigid within 10 yd of the sideline; benches at least 30 ft 4 in back | Between the 32s, 4-14 yd back: close enough |
| Crown | Fields are crowned (~1 in 48 from each sideline on high-school guidance) | Flat (fine to skip; the sim is flat) |

### The bowl

- **Capacity:** NFL stadiums seat 60,108 (Highmark) to 82,500 (MetLife). Our bowl at a seat every 75 cm holds about
  **39,500 seats, ~35,000 fans** at 88%. Real seat centres are about 50 cm (FIFA minimum), which would give ~59,000 seats in the
  same bowl: the right ballpark without changing its shape.
- **Rows:** row depth about 80 cm minimum (FIFA); ours is 85 cm, good. Steps between rows are usually limited to ~54 cm before a
  rail is needed. Our lower deck rises 42 cm a row (about 26°), fine; the **upper deck rises 62 cm a row (about 36°)**, steeper
  than real stands go. Real bowls also curve: each row a little steeper than the one below (a parabola), which is what makes them
  look right in silhouette.
- **Tiers:** most NFL bowls are three bands, lower bowl, club level with a ring of suite glass, upper bowl, often with a
  ribbon video board on the club fascia. Ours has two decks and no suite ring.
- **Roof:** of 30 NFL stadiums, 20 are open-air, 2 fixed domes, 5 retractable, 3 translucent canopy. 16 natural grass, 14
  artificial. So roof and turf type should be per-stadium data.
- **Lights:** NCAA asks for about 125 foot-candles (~1,350 lux) on the field for big stadiums, colour temperature at least
  3,600 K. In practice that means bright, even, slightly cool light with almost no harsh shadow, from banks on the roof rim or
  towers, not four corner poles.
- **The "signature" pieces:** EA says what makes each of College Football 25's 150+ stadiums recognisable is the video board, the
  press box, end-zone art and the surroundings, while stairs, entrances and tunnels are generated by a toolkit.

## 2. How other games and Unreal projects do it

### Turf

- **One material, not boxes.** Football and soccer games paint the lines into the turf material (a mask texture, or Unreal's
  Runtime Virtual Texture, which renders lines, logos and decals into the turf's own texture so they light like grass). Boxes
  floating 2.6 cm up read as stickers.
- **Mowing stripes** are a stripe mask by world position (every 5 yd) that flips the grass's tint and roughness, like light
  hitting grass mown in opposite directions. Cheap and very readable from the broadcast angle.
- **Wear and weather:** a wear mask between the hashes and in front of the benches (browner, flatter), and a wetness value
  that darkens and makes the turf shinier. Madden shows rain soaking the sidelines and snow on the sideline floor.
- **Grass blades** only near the camera (Unreal's grass tool or a few cards). From the game camera a good material beats
  geometry.

### Crowds (the expensive part)

| Approach | What it is | Cost | Notes |
|---|---|---|---|
| Boxes (ours) | One instanced box per fan | Very cheap | Reads as Lego from any distance under ~40 m |
| Instanced meshes, still | Low-poly person meshes, instanced, colour per instance | Cheap | Big step up, but a frozen crowd looks dead at big moments |
| **Vertex animation textures (VAT)** | Cheer/sit/clap clips baked into textures; the GPU plays them on instanced static meshes | Cheap | Unreal's AnimToTexture plugin (experimental) does the bake; City Sample used an earlier version. An indie UE 5.6 game draws **18,000** animated spectators this way with 3 LODs. Known catch: everyone cheering in sync, so offset each fan's clip start and mix several clips |
| Impostors / billboards | Pre-rendered pictures of a fan from many angles on flat cards | Cheapest | Unreal's Impostor Baker plugin. A 2025 study found impostors the cheapest and most scalable for far crowds, while real meshes still win up close |
| Skeletal meshes | Full animated characters | Expensive | Only for the front rows near the field and the sideline people |
| Instanced skinned meshes / Mass | Unreal's newer instanced skinned mesh + animation banks, used with Mass | Unclear | Little documentation; forum reports of bugs and a GPU memory leak in 5.8. Not ready to build on |

What the big games add on top: Madden places each fan individually and uses that placement for sound ("one-to-one placement
data"), has contextual reactions to big moments, and lets you celebrate into the crowd in 13 stadiums. College Football 25 has
student sections that stand all game and are louder, crowds that grow with winning, 220+ chants and gestures, and real crowd
audio from 41 games.

**Budget:** use LODs by distance. Front rows: a few hundred full characters or the best VAT mesh. Lower bowl: VAT meshes.
Upper deck and far end: impostors or the lowest VAT LOD. That keeps 60,000 fans to a few thousand cheap draws through
instancing.

### Stands

- **Procedural from a kit** is what EA moved to (the Stadium Toolkit generates stairs, entrances, tunnels; artists spend their
  time on the unique parts). Our code already lays out the bowl procedurally, so it only needs real pieces to place.
- **Fab packs** exist (for example a 500-piece modular "football stadium" kit, stylised low-poly, soccer-looking; several soccer
  arena kits with animated fans). Most are soccer, so they'd need an American-football pass (no end-zone shape, wrong benches,
  wrong goals). Useful for props (seats, rails, floodlights, scoreboard, tunnel) rather than whole stadiums.

### Lighting

- **Lumen** for bounce light and the night sky; one directional sun for day games.
- **Stadium lights** are the hard part: real stadiums have hundreds of fixtures. Unreal's **MegaLights** (experimental) exists for
  exactly this, many shadowed lights at a mostly fixed cost, but it needs hardware ray tracing. The cheap path that works on any
  card: two or three big soft shadowed lights standing in for the light banks, plus emissive panels and a glare/bloom effect on
  the fixtures so they look on.
- **Video boards** as emissive screens that show the score, replays and team colours: a large part of what reads as "NFL".

## 3. Recommended path for this project

Rob reviews by playing, Claude writes the C++, and the sim stays Unreal-free, so: keep building in code, use a handful of
assets where code can't make something look good (people, seats), and drive everything else from data.

| Step | What | Code or assets | Effort | Gain |
|---|---|---|---|---|
| 1 | **Field accuracy:** hash marks (NFL/college from the league's rules), 1-yd ticks, 6 ft border, arrows, try line, pylons, yellow coaches' line | Code (current method) | Small: a session | High: it's what fills the screen |
| 2 | **Turf material:** one turf plane with a line/number mask (or Runtime Virtual Texture), mowing stripes every 5 yd, a proper number font, wear and wetness values; artificial vs grass per stadium | Material built by script, a font texture | Small-medium | High |
| 3 | **Lighting pass:** day / dusk / night presets, light banks on the roof rim with glare, emissive video boards showing the score | Code + 1-2 materials | Medium | High |
| 4 | **Crowd v2:** 2-3 low-poly fan meshes (body types, caps, jerseys tinted by team colour per instance), 4-6 baked clips (sit, stand, clap, cheer, arms up, groan) via AnimToTexture, staggered starts; reactions driven by the existing crowd-sound state (momentum, down, scoring plays); a student/home section that stands; impostors for the upper deck | Assets: fan meshes (Fab or Mixamo-style) + code | Medium-large | High at big moments |
| 5 | **Bowl accuracy:** seats every ~50 cm, curved rake (lower ~20-28°, upper ≤ ~34°), three bands with a suite ring, tunnel, press box, end-zone video board | Code, modular pieces | Medium | Medium |
| 6 | **Stadium variety from data:** a `data/stadiums/*.json` per team | Data + code | Small once 1-5 exist | Medium, every team feels different |

Suggested data fields for step 6: capacity, roof (open / dome / retractable / canopy), surface (grass / artificial), decks,
suite ring yes/no, seat colours, end-zone art and midfield logo, team colours, video board size and place, light style
(towers / rim), surroundings (city, trees, mountains), crowd home/away share and how loud. The management side already
has a stadium proposal (104-stadium-and-season-tickets), so capacity and attendance can come from there.

Things to check before building:
- Whether Rob's PC has a ray-tracing GPU (decides MegaLights vs the cheap light path).
- Frame time with 60k fans: test step 4 with the impostor fallback ready.
- The stadium is moved to follow each snap (`PlaceStadium`), so baked lighting is out; everything above is dynamic.
- Fab assets cost money and need a licence check: nothing should be bought without Rob's yes.

## Stadium v2 (2026-12-12)

Rob asked for a v2 that upgrades what's there rather than polishing it: eight steps in order, a commit after each, the
current stadium filmed first as the before (`docs/reports/stadium/v2/before/`, by `unreal/Football/Scripts/stadium_set.py`:
the same 14 stills and frame times again at the end as the after). Shader Model 5, no ray tracing, nothing bought.

1. **Real skyline (done).** One building material (`M_Building`, `Scripts/make_city_materials.py`): walls in a colour with a
   window grid on every face, glass by day, a share of windows lit at dusk and night (brighter with distance so a far
   skyline still reads), worked out in each building's own space so they stay put as the stadium slides and turns. A street
   grid out past downtown (140 m blocks, 18 m streets) with street lights and moving traffic at dusk and night
   (`M_Traffic`), a parking plaza with parked cars round the bowl, blocks built up by distance from a downtown (setbacks,
   roof boxes, masts with red lights), parks, lower towers out to the haze. Each city's shape is data (`skyline` in
   `data/stadiums/<slot>.json`: tallest tower, density, downtown's bearing and distance), downtowns near enough (700-1,100 m)
   to show over the rim. Two old bugs fixed on the way: the land under a city was 8 km and a single box (made 8 km plus a
   frame of tiles to 30 km: one 60 km box ruins the depth near the camera), and a waterfront's water lay under the land.
2. **Stadium structure (done).** The outside: a skin of concourse glass from the ground to the rim (the building material's
   curtain wall: dark glass by day, softly lit at dusk and night), piers every 9 m and a floor band at each concourse level
   standing proud of it, a spiral ramp at each corner up to the main concourse with a bridge across; open grounds get a lip
   over the top rows and a fascia. The rim light banks (which stood 3-6 m outside the back wall with nothing under them) on six
   steel columns from the ground, a lattice of braces and struts back to the wall's top. `-FootballCrowdCam=outside` looks
   at it from 300 m off. (A dome's outside stays dark: under its roof the game uses the indoor light, no sun.)
3. **Live video boards (done).** The main board between plays: both teams in their colours with scores, timeouts left and the
   ball; the period and clock, the down and distance on a bar in the offense's colour, and where the ball is. A home moment
   (touchdown, field goal, extra point, interception, fumble, sack, first down) takes the main board and the ribbons over: the
   team's colour, bars sweeping across, a strobe for the first second and a half, chase lights round the edge, the word
   sliding in, then the new score. The away team's score gets a plain card (the home boards don't cheer for them); its other
   moments none. A replay shows the replay card: a blinking red dot, the moment or the gain, a running tape bar. The cards
   animate at 15 frames a second; the scoreboard redraws only when it changes. `-FootballBoardCard=<WORD>[,away|replay]`.
4. **Sideline life (done).** From the crowd's people (`M_Fan`; its side 2 is new: always calm, for the crew): on each team area
   30 players standing at the front of the mat (thickest round midfield) and 16 on the benches, in the team's jersey colour,
   and six coaches on the front edge; the home cheerleaders, two rows of six near each end on both sidelines; three camera
   operators behind each end line. The players and cheerleaders react with their side's crowd mood (a home touchdown: the
   home bench jumps). Each snap the chain crew on the visitors' sideline (the rear rod 10 yards short of the line to gain, the
   forward rod at it, the chain on the ground between, the down box at the ball with its number; goal to go: the box only) and
   two sideline camera operators either side of the ball (`FootballField::SpawnChains`).
5. **Weather and sky (done).** Each game at an open ground rolls its weather from the city's climate (`climate` in
   data/stadiums, README there for the chances) on the game's seed; a shut roof: always clear. Rain and snow fall round the
   camera (three shells of streaks or wobbling flakes, `M_Precip`); under them the sun goes behind cloud (soft shadows, the
   fog thicker and grey). Fog: the far stands fade. Haze: volumetric fog whenever the banks carry the field outdoors (dusk,
   night) or the weather's in, so the banks glow through it. `-FootballLight=sunset`: late-afternoon sun at kickoff, dusk a
   quarter in, night by the third quarter, the city and bowl windows and the fixtures brightening as it falls. Presentation
   only: the sim plays the same in any weather.
6. **Crowd v3 (done; no student section: this is the pros).** Every play gets a reaction: a turnover or a sack sets the
   defence's fans off (the others in dismay), a first down or a third- or fourth-down stop gets its side up and clapping, on
   top of the touchdowns and big gains. About one fan in 70 holds up a sign (mostly white with a line of writing; some in the
   side's colour), flags wave on poles in the standing sections and here and there (`M_Flag`), and at night phones flash in
   the stands, a burst on a big moment (`M_Flash`). A thin house empties as a real one does: the upper deck first, the ends
   before the sidelines, whole sections emptier than their neighbours, so a losing team's empty seats come in patches. A
   blowout sends the losing side's fans home: from 17 points down, half of them gone at 31, a fifth of that through the third
   quarter, the rest across the fourth; visiting fans leave at 0.6 the rate; the sideline people stay. (Fixes: the fans now
   react with `-nosound`, and `-FootballCrowdMood=H,A` reads past its comma.)
7. **Turf v2 (done).** The end zone and midfield names are painted with a dark outline round the letters (`M_FieldName`:
   the mask widened by 6 texels of its atlas, kept inside the name's own cell). The turf wears as the game goes: under half
   the wear at kickoff, half as much again as the old fixed amount by the final gun, between the hashes, in the goal mouths and
   before the benches. Rain soaks in over the game (darker and shinier); snow lies white over the field and the end zones,
   trampled through to the grass where it wears (so the middle of the field shows more as the game goes) and swept off the
   lines so the yard lines and numbers still read. `-FootballWear=` / `-FootballWet=` still fix them for the whole game.
   (Fix: the names were drawn with the texture across the plane the wrong way round, as streaks; they now read from the
   field of play.) Not done: snow on the apron outside the turf box stays green.
8. **Team identity (done).** Each team's stadium file now says more about the club. Seats in several colours get a pattern:
   scattered, a colour a deck, the sections taking turns, or rows fading up each deck (13 grounds have one). A roof has a
   style: grey steel, white fabric, glass panels on a close grid of trusses, or steel in the team's colour. The club's title
   years hang as banners at the tunnel end, under the roof's front edge or on posts along the rim, and a ring of honour (four
   to eight names and numbers, fewer at the young clubs) runs along the upper deck's front on the side the main camera
   faces. The banners and names are fictional dressing; the league's own history (management) doesn't feed them yet.

## Sources

- NFL Rulebook, Rule 1: https://operations.nfl.com/the-rules/nfl-rulebook/
- American football field (Wikipedia): https://en.wikipedia.org/wiki/American_football_field
- List of current NFL stadiums (Wikipedia): https://en.wikipedia.org/wiki/List_of_current_NFL_stadiums
- FIFA Stadium Guidelines, seating and standing areas: https://publications.fifa.com/es/football-stadiums-guidelines/technical-guideline/stadium-guidelines/seating-and-standing-areas/
- Sightline (architecture) (Wikipedia): https://en.wikipedia.org/wiki/Sightline_(architecture)
- NCAA lighting standards (copy hosted by Mt. SAC): https://www.mtsac.edu/construction/reports-and-publications/images-pdfs/2015-fmpu-pep-seir/I-6_NCAA_Lighting_Standards_030116.pdf
- EA, American football tech (Stadium Toolkit, 150+ stadiums): https://www.ea.com/news/american-football-tech-ai-machine-learning
- EA, Madden NFL 21 gameday presentation deep dive: https://www.ea.com/en-us/news/gridiron-notes-madden-nfl-21-next-level-gameday-presentation-deep-dive
- esports.gg, College Football 25 crowds: https://esports.gg/news/gaming/college-football-25-crowds-dynamic-use-real-world-audio/
- Epic, MegaLights: https://dev.epicgames.com/documentation/unreal-engine/megalights-in-unreal-engine
- Epic, Runtime Virtual Texturing: https://dev.epicgames.com/documentation/unreal-engine/runtime-virtual-texturing-in-unreal-engine
- Epic forums, AnimToTexture community tutorial: https://forums.unrealengine.com/t/community-tutorial-baking-out-vertex-animation-in-editor-with-animtotexture/778222
- Creative Bloq, 18,000 VAT spectators in UE 5.6: https://www.creativebloq.com/3d/video-game-design/you-wont-believe-how-many-characters-are-real-time-rendered-in-this-unreal-engine-5-gladiator-game
- Epic, Impostor Baker plugin: https://dev.epicgames.com/documentation/unreal-engine/impostor-baker-plugin-in-unreal-engine
- Perceptual evaluation of crowd LODs (arXiv 2510.20558): https://arxiv.org/html/2510.20558
- Epic forums, Instanced Skinned Mesh Component in 5.6: https://forums.unrealengine.com/t/has-anyone-tried-the-instanced-skinned-mesh-component-in-unreal-engine-5-6/2657299
- Fab/forum, LP Architects Football Stadium modular kit: https://forums.unrealengine.com/t/lp-architects-football-stadium-full-modular-500-assets/2876616
