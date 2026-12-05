# Topic 1 — League and World (Design)

_Status: **Scoped** (pass 3 done 2026-11-16; pass 2 done 2026-11-16) — pass 1 done 2026-11-15; pass 2: 1a (re-review, open questions,
cities, College preset) and 1b (FLA, set history, default-32 names, colours, alignment, history,
stadiums) done; alternate-city teams deferred. Pass 3 (final review, details, tweaks, v1 scope) to come. First needed: stage 4 (rules as data: stage 1).
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#1-league-and-world--scoped)._

## Principles
- **Everything structural is data.** Team count, alignment, schedule length, playoff size, rules and
  calendar phases are settings with defaults, not code. The defaults below are "classic pro style".
- **Configurable at setup, editable later.** A new-league screen exposes the main values; deeper edits
  live in the God Mode / editors (Topic 8).
- **Fictional league, real places.** Fictional team names, logos and players; real city names are fine.

## Decisions

### A. Structure
| # | Item | Decision | Configurable |
|---|---|---|---|
| 1 | League size | **32 teams** | 8–40 |
| 2 | Alignment | **2 conferences × 4 divisions × 4 teams**; names, counts and alignment editable | Yes |
| 3 | Season length | **16 games + 1 bye** (17 weeks) | 8–20 games; **chosen at league setup** (Topic 9 7b, Rob 2026-11-18; league presets Classic 16 games, Modern 17, both to tune later). **Classic is the default; season length lives in the league preset, and setup shows every preset rule to confirm or edit (pick Classic, then change one rule)** (Rob 2026-11-18) |
| 4 | Schedule formula | **Pro-style rotation**: division opponents twice, rotate through one division in each conference, remaining games set by last season's division finish | Formula is data |
| 5 | Playoffs | **12 teams** (6 per conference), classic pro format: 4 division winners + 2 wild cards; **top 2 seeds get a bye**; wild card → divisional → conference championship → neutral-site championship game. Higher seed hosts until the final | Size and byes |
| 6 | Tiebreakers | **Pro-style chain** (head-to-head, division record, common games, conference record, strength of victory, strength of schedule, … coin flip), defined as data | Yes |
| 7 | Preseason | **4 games**; **a preseason week runs like an in-season game week**, at your usual involvement level (Rob 2026-11-18). Purpose: a **self-scouting tool** — see your own fringe players and rookies in action before cuts. Sim option available. _Detail TBD (Topic 3/4)_ | Count, sim default; **count chosen at league setup** (Topic 9 7b, Rob 2026-11-18; Classic 4, Modern 3, both to tune later) |
| 8 | All-star game | **Low priority.** Not in the plan until the core exists | — |

### B. Calendar
**9. Year order** (each phase is a calendar entry defined as data, so phases can be added or moved). **Follows the
real pro order (Rob 2026-11-18); full stop list in Topic 9 Seg 4.**

1. Season end, awards, owner season review
2. Black Monday: staff hiring and firing
3. Combine, with the tag window
4. Re-signings, tags and tenders
5. Free agency, opening with a pitch window
6. Offseason programme opens
7. Draft
8. Undrafted free agents
9. Rookie minicamp, then OTAs and mandatory minicamp
10. Training camp (opens with the code of conduct) and preseason games (4 in Classic, 3 in Modern)
11. Final cuts to 53
12. Regular season — 16 games, 17 weeks in Classic, trade deadline around mid-season (default after week 8; data)
13. Playoffs (4 rounds)

**10. Time step:** _Replaced by Topic 9's sim controls (Continue, next-stop box, Fast-forward, hard stops; Rob
2026-11-18)._

### C. Teams and identity
| # | Item | Decision |
|---|---|---|
| 11 | Team source | **Hand-made fictional league**: designed teams (city, name, colours, logo, stadium name) for every city in [Cities](#cities-pass-2) — default and alternates. **Each new league varies** by the slot rules there, so no two leagues are identical. Everything renamable |
| 12 | Cities | **Fictional teams in real big cities.** 32 slots: **25 US**, **2 Canada**, **1 Mexico City** (or a US city), **4 Europe**. Full list and slot rules in [Cities](#cities-pass-2). Real city names are fine; real team names and logos are not |
| 13 | Climate and weather | **Keep.** Each city has a climate profile driving weather (and altitude: Denver, Mexico City, Salt Lake City…). Small home edge in home conditions via the sim's traction / ball-handling effects |
| 13a | Travel | **Travel matters at almost every level** (pass 2). Disadvantage scales in steps by trip length — short trips minuscule, longer trips a step up, transatlantic the most (_the exact steps and hours are illustrative, to be set when tuning_). This **builds home-field advantage in by default**: it's always a bit hard on the travelling team. Effects go through fatigue (Topic 4). Tiers and sizes are data. Schedule rules (data): no back-to-back transatlantic trips; optional bye after one |
| 13b | Currency | **All USD, all the time** (pass 2) — no exchange rates or currency effects for international teams |
| 14 | Stadiums | **Basic profile now**: name, capacity, roof (open / dome / retractable), surface (grass / turf). Building and economics in Topic 6 |
| 15 | Market size | **Keep as data** (small / medium / large). Feeds FA appeal, revenue and owner patience later |

### D. Changing the league
| # | Item | Decision |
|---|---|---|
| 16 | Expansion | **Later, but planned for.** Data must allow team count to change mid-save; expansion draft comes with it. (The set history's 2014 / 2020 expansions are handled by the internal dev tool, not the game — #23) |
| 17 | Relocation | **Later.** Needs new stadium + city deal; ties to Topic 6 |
| 18 | Rebrand (no move) | **Design backlog (00 #23, Rob 2026-11-18)**, together with creating your own team at save start |
| 19 | Promotion / relegation | **Cut.** Doesn't fit pro American football |

### E. Rules and the competition committee
| # | Item | Decision |
|---|---|---|
| 20 | Rules as data | **Keep, now — and go well beyond Madden.** Madden mostly exposes quarter length, penalty toggles/frequency and a few franchise switches (injuries, cap, trade deadline). We expose the **actual football rules** too: every rule the sim uses is a rule setting read by the sim, never hard-coded. Full list in [Rule settings](#rule-settings-20). **Affects sim code from stage 1** |
| 21 | Committee votes | **Keep, build later.** Each offseason a few proposals; teams vote in their own interest; supermajority to pass; you lobby with influence from reputation; changes announced a season ahead |
| 22 | League crises | **Later / TBD.** Lockouts, cap spikes, ownership sales growing out of this layer. Revisit once the core exists |

### F. History
| # | Item | Decision |
|---|---|---|
| 23 | Pre-generated history | **Changed (pass 2, 2026-11-16) → one set history.** A single official history of the **FLA, 1946–2026**, made once at development time (internal tool: the sim + hand curation) and **shipped as data** — every new league starts from the same past: champions by year, awards, Hall of Fame, records, retired legends, franchise stories. **Stored per slot, not per team:** whichever team fills a slot (after swaps / random draws) inherits that slot's history and founding year under its own name and identity (the founding year stays the slot's: it drives the fan mix; #23). **Current players are generated per league**, with past stats that fit under the fixed records. **Nice to have:** "generate a new history" option (sim N past seasons) for replay variety |
| 24 | Start in an era | **Cut.** The set history covers it for a fictional league |
| 25 | League customisation at setup | **Keep.** New-league screen exposes 1–7, 20 and 23 with defaults; advanced editing in Topic 8 God Mode |

## Rule settings (#20)
One `Rules` data set per league. It ships with **presets**: *Classic pro* = default, *Modern pro*, *Custom*, and
*College* (**nice to have**, see [below](#college-preset-nice-to-have)). It's editable at setup (#25), in Commissioner / God Mode (Topic 8), and later through the
competition committee (#21). **Lock (Topic 9 7a, Rob 2026-11-18):** rules lock when a save starts; after that the
committee or Commissioner mode can change them (overriding a setting means switching the save to Commissioner mode,
with its permanent badge; Rob 2026-11-18). Exact values and defaults are decided when each system is built. The list is
the minimum to support, not a cap. **Pro rules review (2026-11-16): every "Missing" rule in
[research/pro-rules-review.md](../research/pro-rules-review.md) section B is added as a rule setting with the pro value as default. 2026 rulebook check (2026-11-17): the rules
found in [research/rulebook-2026-check.md](../research/rulebook-2026-check.md) are added below the same way.**

| Group | Settings |
|---|---|
| **Game timing** | Quarter length; accelerated clock (runoff between plays); play clock (40/25) **with the reset table (30 after a runoff, 40 after a reversal / defensive time-saving foul, minimum 10)**; two-minute warning on/off (**at the end of the last down snapped before 2:00**); timeouts per half; clock stops on first down (on/off); **clock start/stop triggers as data** (out-of-bounds windows and change-of-possession restart, restart on snap after fouls in protected windows and after offensive pre-snap fouls in Q4/OT, stop after free kicks and changes of possession, kickoff clock starts on legal touch, FG max 5 s); 10-second runoff rule (**from the two-minute warning**; list of time-saving acts; replay-reversal and illegal-substitution runoffs; defensive foul in the last 40 s ends the half); **injury timeout after the two-minute warning** (own timeout charged first, exemptions); untimed down (offence's option; several in a row possible); **switch ends after Q1 / Q3**; **defensive substitution hold before the two-minute warning** |
| **Overtime** | Format (sudden death / modified first-possession / both teams possess / alternating college-style); OT length; ties allowed in regular season (**hard cap: game can end tied mid-drive**); playoff OT format separate (**drive carries into the next period; loser of the toss chooses at period 3 unless the winner deferred; fresh toss after period 4**); **OT timeouts (regular 2 / playoff 3 per two-period half) and OT two-minute warning**; **chance to possess counts only on kicking plays**; **a turnover after the first team scored plays out** |
| **Kickoffs and kicking** | Kickoff spot; **touchback spots: in-air / goalpost → 35, bounce-in → 20, short or out of bounds = 25 yards from the kick spot (30 on a safety kick), kick from the 50 touchback → 20**; landing-zone depth; kickoff style (classic / modern set-up alignment, **with lane and setup-zone counts as data**); **kickoff wedge / double-team limits**; onside kick rules (allowed when; **alignment; untouched past the onside zone = 15**; incl. alternative 4th-and-long play option); fair catch on kickoffs (**on: dead at the spot of the catch**, Rob 2026-11-17) / fair-catch-for-touchback on/off (Classic pro: inside the 25 → 25); PAT distance; missed-FG spot; **punt gunners; first touching; blocked-kick advance** |
| **Scoring** | Points for TD / FG / safety / PAT / 2-pt; 2-pt spot; defensive return of PAT / 2-pt on/off; **1-point safety on a try; try fouls (carry to the kickoff or replay); skip the try when it can't change the result** |
| **Downs and field** | Number of downs; yards to gain; touchback spots (punt, turnover); spot of foul rules; **hash-mark width** (pro narrow / college wide — changes field geometry, so the sim reads it); **safety vs touchback by impetus; momentum exception; fumble-advance restriction (from the two-minute warning and on tries, both teams; 4th down offence only)** |
| **Catch and passing rules** | Feet in bounds (1 or 2); **down by contact required** (pro) vs down when a knee touches (college); **catch order (control → feet → football act or time for one), carried-out catch, simultaneous catch → offence**; **throwing-motion rule (hit during the motion = pass)**; intentional-grounding strictness; pass interference as spot foul or fixed yardage; illegal contact distance (**only while the QB is in the pocket with the ball**); **ineligible-downfield distance (no "crosses the line" condition)** |
| **Penalties** | Each penalty on/off, with frequency, yardage and enforcement data, **keyed by a foul-code catalogue modelled on the rulebook's ~60 codes (our own names)**. **Automatic first down is the default for defensive fouls with an exception list; loss of down for exactly 7 fouls; basic spots (three-and-one for runs, previous spot for pass plays, post-possession fouls on kicks); double / multiple fouls (one per team, 15 beats 5, clean hands on turnovers); dead-ball and between-downs fouls; fouls carried to the try or next kickoff, refusing points.** Full list: [01-on-field](../research/pro-rules/01-on-field.md#2026-rulebook-additions-checked-2026-11-17) (tripping is 15) |
| **Player safety** | Roughing-the-passer strictness; helmet-contact / targeting rules with ejections on/off; **defenseless-player list; hip-drop ban; two-foul ejection (punch/kick, abusive language, taunting); league-office ejections (15 yards even if not flagged)** |
| **Replay and challenges** | Coach challenges per game; **extra challenge after one success (max 3); a lost challenge costs a timeout** (pro rules review); **timeout + lost challenge = 2 timeouts; challenge with no timeouts = 15 yards**; booth review scope (last 2 min / scoring plays / turnovers / tries / failed 4th downs / DQs / kick recoveries / OT); **"clear and obvious" standard; reversal outcomes (who gets the ball, clock reset, runoff, time added never removed)**; **replay assist (remove-only foul list)**; **not-reviewable list** |
| **Roster rules** | Roster size (53); game-day actives; practice squad size + veterans allowed; IR rules (min. games, number of return designations); emergency 3rd QB rule; **jersey-number ranges by position (2026) and reporting eligible / ineligible** |
| **League and cap** | Cap on/off; **cap model (full pro-style / simple: salary = cap hit)**; **offseason cap rule: pro top-51 (default) or over-cap window + compliance date (option)**; cap amount, growth and floor; rollover; rookie scale on/off; tags (franchise / transition) on/off; max contract length; trade deadline week; waiver rules; preseason games count; season length; playoff size and byes |
| **Simulation realism** | Injuries on/off + frequency; fatigue on/off + rate; weather on/off (nice-to-have); gameplay sliders per skill, separately for user and CPU (accuracy, pass blocking, tackling, etc.) — **these apply only to snaps played at the Play level; coach, call-and-result and simmed snaps ignore them, and grades, development and value use the unadjusted result** (Rob 2026-11-18) |

**Rules vs sliders:** *rules* change the game being played (and the committee can vote on them).
*Sliders* only tune difficulty and realism. Both are data, but they're stored and shown separately.

### College preset (nice to have)
Agreed in pass 2 as a **nice to have**, alongside Classic pro and Modern pro:
- **Passing and contact:** one foot in bounds; defensive PI capped at 15 yards; down when the knee
  touches; targeting ejections.
- **Field:** wide hash marks.
- **Clock:** brief clock stop on first downs, only in the last 2 minutes of each half.
- **Overtime:** alternating possessions from the 25; 2-pt try required from the 3rd OT; 2-pt plays only
  from the 5th.
- **Kicking:** kickoff from the 35, touchback to the 25; fair catch inside the 25 = touchback.
- **Scoring:** PAT snapped from the 3; defence can return a PAT / 2-pt try for 2 points.

## Cities (pass 2)
Market size: **L**arge / **M**edium / **S**mall. ❄ = cold-weather city. Agreed 2026-11-15.

### Slot rules (per new league)
| Slots | Rule |
|---|---|
| **16 locked** | **Toronto + the 15 largest US cities** in the default set — always present |
| **10 other US slots** | Default cities below; **4–8 swapped** per new league from the US alternates pool |
| **Mexico City slot** | **Mexico City, or a random US city** from the US pool |
| **Canada #2** | **Toronto + one more**, random from the Canada-slot pool (Canadian cities plus Buffalo) |
| **4 Europe slots** | **Always a random 4** from the 16-city Europe pool (Europe only replaces Europe) |

Like-for-like: Europe replaces Europe, Canada replaces Canada; only the Mexico City slot may go to the US.

### Default 32
**Locked US 15** (largest metros in the set): New York (L), Los Angeles (L), Chicago (L ❄), Dallas (L),
Houston (L), Atlanta (L), Washington (M), Philadelphia (L), Miami (L), Boston (L ❄), Bay Area (L),
Detroit (M ❄), Seattle (M), Minneapolis (M ❄), Denver (M ❄).

**Other US 10:** Charlotte (M), St. Louis (M), Nashville (M), Las Vegas (M), Pittsburgh (M ❄),
Baltimore (M), Cleveland (M ❄), Cincinnati (M ❄), Kansas City (S ❄), New Orleans (S).

_2026-11-16: Tampa → Cincinnati and San Antonio → New Orleans (both moved to the US pool). With Tampa
out, Denver becomes the 15th locked city._

**Canada:** Toronto (L ❄, locked), Vancouver (M).
**Mexico:** Mexico City (L, high altitude).
**Europe (default draw):** London (L), Munich (M), Paris (L), Madrid (M).

### Alternates pools
- **US (18):** Tampa, San Antonio, Phoenix, San Diego, Portland, Indianapolis, Austin, Orlando,
  Salt Lake City ❄, Oklahoma City, Sacramento, Columbus ❄, Milwaukee ❄, Jacksonville, Louisville,
  Omaha ❄, Honolulu, Savannah. (2026-11-16: Raleigh, Memphis, Birmingham, Albuquerque cut; Savannah added.)
- **Canada slot (5, plus Vancouver):** Montreal ❄, Calgary ❄, Edmonton ❄, Ottawa ❄, **Buffalo ❄**
  (a US city that competes for the Canada #2 slot — cross-border market). Winnipeg cut.
- **Europe (16 incl. the default 4):** London, Munich, Paris, Madrid, Frankfurt, Berlin, Dublin,
  Barcelona, Vienna, Amsterdam, Milan, Rome, Stockholm, Copenhagen, Warsaw, Lisbon.
  (Hamburg, Düsseldorf, Brussels, Manchester cut 2026-11-16.)

Every city in every pool gets a hand-made team (part 1b): 25 US default + 18 US pool + 7 Canada slot
(Toronto, Vancouver + 5) + 1 Mexico + 16 Europe = **67 teams**. Market sizes for alternates are set in 1b.

## Pool review (every item from MANAGEMENT.md Topic 1)
| Pool item | Result |
|---|---|
| Conferences and divisions, season length, playoff format, championship | **Keep** (1–6) |
| League calendar | **Keep** (9–10) |
| Generated team names, cities, colours, logos; renamable | **Changed** → hand-made league with 4–8 swapped alternates; international cities (11–12) |
| Expansion | **Later** (16) |
| Relocation with stadium / city subsidy | **Later** (17) |
| Rebrand without relocating | **Design backlog** (18) |
| Tiered leagues, promotion / relegation | **Cut** (19) |
| City climate and weather familiarity | **Keep** (13) |
| Competition committee | **Keep, later** (21) |
| Rule changes announced a season ahead, shift the sim | **Keep, later** (21; depends on 20) |
| Late-dynasty league crises | **Later / TBD** (22) |
| Pre-generated league history | **Changed** → one set history, per slot; regenerate is a nice to have (23) |
| Start in an era | **Cut** (24) |

Added during scoping: stadium profile (14), market size (15), preseason as self-scouting (7),
all-star game (8, low priority), setup screen (25).

## What this means for code
- **Stage 1 onward:** the sim reads a `Rules` data object (OT, kickoff spot, 2-point spot, etc.).
  No rule constants in sim code. (#20)
- **Stage 4:** league structure, schedule generator, standings + tiebreakers, playoff bracket and calendar
  are all driven by data tables. The 8-team stage-4 league is just a different config of the same code.
- **Stage 4–5:** team data (67 hand-made teams across default + pools), slot rules for building a new
  league, city table (climate, altitude, time zone, country, market size, location for travel time),
  travel tiers, stadium profile. Stage 4's 8-team league is a subset.
- **Stage 1:** hash-mark width and down-by-contact are rule settings read by the sim.
- **Stage 5–6:** load the **set history** (per-slot data: champions, awards, HoF, records, legends' career lines) + records / awards storage; generate current players' past stats under the fixed records. The history itself is produced once by an internal dev tool (the fast sim with era / expansion support, then hand curation) — that tool can be rough, it never ships. **Nice to have:** in-game "generate a new history".
- **Later:** committee votes, expansion, relocation, crises, all-star game.

## Pass 3 — final review and v1 scope (done 2026-11-16)
### Leftovers
| # | Item | Decision |
|---|---|---|
| T1 | Name collision check | Run 2026-11-16 (web search) → [research/name-collision-check.md](../research/name-collision-check.md). **Renamed** (all major / near-major except London Swans, kept by Rob): DC Liberty → **DC Statesmen**, Baltimore Blues → **Baltimore Harbormasters**, Atlanta Pride → **Atlanta Firebirds**, Las Vegas High Rollers → **Las Vegas Neon**, Halcyon Pictures Stadium → **Starfall Pictures Stadium**. New names spot-checked: only defunct / minor uses (Washington Statesmen 1891, Georgia Firebirds indoor, Las Vegas Neon WTT 2014). Minor clashes accepted |
| T2 | Locked cities | Keep: Toronto + the 15 largest US cities |
| T3 | 26- / 28-team era lineups (1946–2019) | Decided when the history tool is built (stage 5–6) — only needed to produce the set history |
| T4 | 35 alternate-city teams | After v1 |
| T5 | Tiebreaker order | **Pro procedures, both locked now (pro rules review):** separate **division** and **wild-card** procedures — wild card puts conference record before common games, needs ≥ 4 common games, reduces each division to one club first, counts head-to-head only as a sweep, and restarts at step 1 whenever a club drops out. Full steps in [research/pro-rules/05-league-discipline.md](../research/pro-rules/05-league-discipline.md) |
| T6 | Weather edge size | Tuned in stage 3+ |

### Version-1 scope
| System | v1 | Later | Stage |
|---|---|---|---|
| Rules as data | Every rule the sim reads; **Classic pro and Modern pro presets**; editable values | College preset (nice to have) | 1 → |
| League structure (2×4×4, 16 games, 12-team playoffs, tiebreakers) | Full | — | 4 (8-team subset) → 6 |
| Calendar and phases | Full year order, Topic 9 sim controls | — | 4–5 |
| Teams | **Default 32** (names, colours, stadiums, history lines) | Alternates + city swaps (needs the 35 extra teams) | 4–6 |
| Logos | Two-colour placeholder SVGs (Claude) | Final art | 6 → 7 |
| Climate and weather | Climate per city; weather affects traction / ball handling | — | 3 |
| Travel fatigue | Simple travel tiers; every trip leaves the day before, you pick only the transatlantic flight day (Rob 2026-11-18) | East / west time-zone detail | 6 |
| Stadiums, market size | Basic profile data | Stadium projects | 4 |
| Set history 1946–2026 | Champions, awards, HoF, records, legends — made once with the internal tool | Generate a new history (nice to have) | 5–6 |
| New-league setup | Pick a team, main rules, business layer setting | Advanced editing (God Mode) | 6 |
| Rebrand, expansion, relocation, committee votes, crises, all-star game | — | Later | — |

## Pass 2 — part 1a (done 2026-11-15)
Re-review of 1–25: all kept. Added two rule settings (hash-mark width, down by contact) and the College
preset (nice to have). Open questions answered:

| # | Question | Answer |
|---|---|---|
| Q1 | Preseason self-scouting: what you learn | **% scouted** per player: low for unknowns (UDFAs), high for long-tenured veterans; camp and preseason reveal X% passively; snaps and performance earn extra %. Recorded in [Topic 3 #8](03-building-the-roster.md) |
| Q2 | Tiebreaker order | Pro-style chain; exact order fixed when the standings code is written |
| Q3 | Schedules for non-32 sizes | Rotation formula when the alignment fits; otherwise a balanced generator (division twice, rest even) |
| Q3b | Bye weeks | **Rob's choice for now (2026-11-17): a whole division takes its bye in the same week** (weeks 5–14). **Revisit later** — real leagues spread byes per team |
| Q4 | Weather home edge size | Tune in stage 3+ |
| Q5 | Alternates and swaps | See [Cities](#cities-pass-2): 16 locked; Europe always random 4 of 16; Canada #2 random (Canadian cities + Buffalo); Mexico City or a US city; 4–8 of the other 10 US slots swapped from an 18-city pool. _Exact lock list can be revisited in pass 3_ |
| Q6 | European teams in the alignment | **All 4 in one division** (local divisional games, natural rivalry) |
| Q7 | Travel | **Matters at almost every level**, in steps by trip length (#13a) — a built-in home-field edge |
| Q8 | International business | **All USD** (#13b); taxes / FA appeal stay with Topic 6 |
| Q9 | Logos | Claude makes simple two-colour SVG placeholders; final art and artist TBD |

## Teams — default 32 (pass 2, part 1b — in progress)
Names agreed 2026-11-16. Alignment and colours by Claude (2026-11-16, Rob: "align as you see fit";
colours match the name and are distinct within each division).
⚠ = possible issue flagged to Rob.

### Alignment
| Conference | Division | Teams |
|---|---|---|
| East | Atlantic | New York, Boston, Philadelphia, Toronto |
| East | Capital | Washington (DC), Baltimore, Pittsburgh, Cleveland |
| East | South | Miami, Atlanta, Carolina (Charlotte), Nashville |
| East | Europe | London, Munich, Paris, Madrid |
| West | North | Chicago, Detroit, Minneapolis, Cincinnati |
| West | Frontier | Kansas City, St. Louis, Denver, Las Vegas |
| West | Gulf | Dallas, Houston, New Orleans, Mexico City |
| West | Pacific | Los Angeles, Bay Area, Seattle, Vancouver |

Changes from the draft: Nashville → East South; Cincinnati → West North; St. Louis → Frontier (pairs it
with Kansas City); Southwest renamed Gulf. A swapped-in team takes the division of the slot it replaces.

### Teams
| Division | City | Team | Colours (primary, secondary) | Concept | Notes |
|---|---|---|---|---|---|
| East — Atlantic | New York | Skyline | charcoal, amber | night skyline, lit windows | |
| East — Atlantic | Boston | Freedom | brick red, cream | the red-brick Freedom Trail, lantern in the tower | ⚠ defunct WUSA Boston Freedom |
| East — Atlantic | Philadelphia | Founders | continental blue, buff | quill and cracked bell; Continental Army blue and buff | |
| East — Atlantic | Toronto | Voyageurs | spruce green, sash red | canoe paddle; voyageurs' red sash | |
| East — Capital | Washington | DC Statesmen | scarlet, navy | Capitol dome / statesman's silhouette | renamed from Liberty (pass 3 name check) |
| East — Capital | Baltimore | Harbormasters | indigo, brass | harbour, ship's wheel | renamed from Blues (pass 3 name check) |
| East — Capital | Pittsburgh | Forge | black, molten orange | hammer and anvil, sparks | |
| East — Capital | Cleveland | Iron | gunmetal, white | lake freighter, iron ore | steel rivalry with Pittsburgh Forge — kept on purpose (Rob 2026-11-16); logos must look clearly different |
| East — South | Miami | Sol | sunburst gold, ocean aqua | sun over the water | ⚠ defunct WNBA Miami Sol |
| East — South | Atlanta | Firebirds | crimson, tawny | phoenix rising from flames | renamed from Pride (pass 3 name check: Orlando Pride; Atlanta's Pride festival) |
| East — South | Charlotte | Carolina Charm | emerald, copper | horseshoe / lucky charm | regional name |
| East — South | Nashville | Troubadours | denim, cream | guitar headstock and mic | |
| East — Europe | London | Swans | royal blue, white | the Crown's Thames swans | ⚠ AFL Sydney Swans |
| East — Europe | Munich | Monks | black, gold | the monk on Munich's coat of arms; city colours | |
| East — Europe | Paris | Lumière | twilight violet, silver | City of Light, lit Eiffel silhouette | |
| East — Europe | Madrid | Imperials | crimson, gold | crown and royal palace | |
| West — North | Chicago | Blizzard | steel blue, white | whiteout swirl | |
| West — North | Detroit | Chrome | chrome silver, candy-apple red | classic-car grille | |
| West — North | Minneapolis | Pines | forest green, cedar tan | north-woods pine | |
| West — North | Cincinnati | Monarchs | royal purple, gold | Queen City crown over the river | |
| West — Frontier | Kansas City | Twisters | storm slate, sky blue | tornado funnel | |
| West — Frontier | St. Louis | Archers | navy, arrow red | bow drawn through the Arch | |
| West — Frontier | Denver | Prospectors | nugget gold, earth brown | gold pan and pickaxe | |
| West — Frontier | Las Vegas | Neon | black, neon magenta | Strip neon signs | renamed from High Rollers (pass 3 name check: pro bowling team) |
| West — Gulf | Dallas | Wranglers | saddle tan, midnight blue | lasso and horse | |
| West — Gulf | Houston | Slicks | oil black, petrol teal (oil-sheen accent) | oil-slick sheen; smooth, slippery playmakers | Rob 2026-11-16 |
| West — Gulf | New Orleans | Bayou | Mardi Gras purple, moss green | cypress swamp, gator | |
| West — Gulf | Mexico City | Quetzales | emerald, scarlet | quetzal in flight (green body, red breast) | |
| West — Pacific | Los Angeles | Comets | deep-space navy, electric cyan | comet across a starfield | |
| West — Pacific | Bay Area | Fog | fog grey, international orange | fog through bridge towers | |
| West — Pacific | Seattle | Evergreens | evergreen, gold | pine on a mountain | |
| West — Pacific | Vancouver | Orcas | black, white | leaping orca | |

### Team history (B2 — agreed 2026-11-16)
**League: the FLA — Football League of America**, founded **1946** (confirmed 2026-11-16). It kept the
name after going international (Canada 2014, Europe 2020). The full 1946–2026 past is the **set history**
(#23): fixed, shipped as data, stored per slot. Assuming a 2027 start.
**Championship game: the World Championship** (Rob 2026-11-16) — neutral site (#5).

**Expansion waves:** 1946 charter (8) → 1950s (4) → 1960s (7) → 1968–76 (3) → 1990s (3) → 2002 Las Vegas
→ **2014 Canada (Toronto + Vancouver)** → **2020 Europe (all 4)**. League size over time: 26 teams to 2013, 28 for
2014–2019, 32 from 2020.

| Team | Founded | Identity | Main rival |
|---|---|---|---|
| New York Skyline | 1946 charter | Glamour flagship; biggest market and payroll, endless media pressure | Boston |
| Boston Freedom | 1946 charter | Revolutionary underdog pride; smart, gritty, hates New York money | New York |
| Philadelphia Founders | 1946 charter | Wrote the first rulebook, never relocated; a civic institution | DC ("the 1776 game") |
| Chicago Blizzard | 1946 charter | Old-school defence, cold-weather fortress in December | Detroit |
| Detroit Chrome | 1946 charter | Motor City glamour; auto-boom owners, boom and bust | Chicago (oldest rivalry) |
| Pittsburgh Forge | 1946 charter | Steel-town trenches; "built, not bought" | Cleveland |
| Cleveland Iron | 1946 charter | Lake-freighter toughness; long-suffering, ultra-loyal fans | Pittsburgh (Steel rivalry) |
| St. Louis Archers | 1946 charter | Original river-city power; precision passing tradition | Kansas City |
| DC Statesmen | 1952 | Political owners, lobbyists in the stands; a "power franchise" | Baltimore (Beltway) |
| Baltimore Harbormasters | 1953 | Harbour town, blue-collar; masters of their own waters | DC |
| Los Angeles Comets | 1955 | First West Coast team; Hollywood owners, highlight-reel offence | Bay Area |
| Bay Area Fog | 1957 | Cerebral innovators; invent schemes the league copies | LA |
| Dallas Wranglers | 1961 | Oil and ranch money, swagger; wants to be "the league's team" | Houston |
| Minneapolis Pines | 1961 | North-woods grinders; patient, defensive, outdoor stadium | Chicago |
| Houston Slicks | 1962 | Oil-boom risk-takers; slippery, explosive playmakers | Dallas |
| Kansas City Twisters | 1963 | Chaotic, high-tempo; BBQ tailgate culture | St. Louis (Show-Me State) |
| Denver Prospectors | 1965 | Gold-rush gamblers; altitude edge, visitors fade late | Las Vegas |
| Atlanta Firebirds | 1966 | Rose from the ashes; loud, proud home crowd | Miami |
| Miami Sol | 1967 | Flashy and fast; free-agent destination | Atlanta |
| New Orleans Bayou | 1968 | Swampy, physical defence; Mardi Gras in the stands | Houston (I-10) |
| Cincinnati Monarchs | 1970 | Proud river town, royal purple tradition | Cleveland ("Ohio Cup", cross-conference) |
| Seattle Evergreens | 1976 | Rain-soaked durability; loudest outdoor stadium | Vancouver (Cascadia) |
| Carolina Charm | 1993 | Southern charm, ruthless front office; "the lucky franchise" | Nashville |
| Mexico City Quetzales | 1996 | Huge fan base, altitude; first team outside the US | LA (LA's huge Mexican fan base) |
| Nashville Troubadours | 1999 | Showmen; game day built like a concert | Carolina |
| Las Vegas Neon | 2002 | Big-bet owners; all-in on trades and FA every year | Denver |
| Toronto Voyageurs | **2014** Canada wave | The league comes to Canada; a national team for the whole country | New York |
| Vancouver Orcas | **2014** Canada wave | Pack-hunting, swarming defence; born a rival to Seattle | Seattle |
| London Swans | **2020** Europe wave | Flagship of European football; traditional, disciplined | Paris |
| Paris Lumière | **2020** Europe wave | Elegant, showtime passing | London |
| Munich Monks | **2020** Europe wave | Disciplined, efficient, quietly ruthless | Madrid |
| Madrid Imperials | **2020** Europe wave | Rich aristocrats who expect to win | Munich |

**Cross-division rivalries** (Philadelphia–DC, Mexico City–LA, Cleveland–Cincinnati): proposed as
~~guaranteed annual games~~ — **no** (Rob 2026-11-16): they meet only when the normal rotation brings them together.

**Expansion in the set history.** Canada (2014) and Europe (2020) are expansion events inside the set
history. Because the history is made once at development time, only the internal dev tool needs eras
and expansion drafts — the shipped game doesn't (so #16 stays "later"). Earlier alignments (26 and 28
teams) are drafted by Claude in pass 3. The expansion teams' slots have short histories: few records,
fewer legends, which fits their lore.

### Stadiums (B3 — approved 2026-11-16)
**Local** names are permanent. **Sponsor** names use fictional companies (checked against real companies
in pass 3); **naming rights can change over a save** (Rob 2026-11-16): sponsor names change when deals end, and you can sell naming rights even on a local-name stadium — money vs fan unhappiness. See [Topic 6 #15](06-owner-and-business.md).

| Team | Stadium | Type | Roof |
|---|---|---|---|
| NY Skyline | Five Boroughs Stadium | local | open |
| Boston Freedom | Revere Field | local | open |
| Philadelphia Founders | Independence Field | local | open |
| Toronto Voyageurs | Northway Air Centre | sponsor | retractable |
| DC Statesmen | Potomac Stadium | local | open |
| Baltimore Harbormasters | Fells Point Field | local | open |
| Pittsburgh Forge | Allegheny Works | local | open |
| Cleveland Iron | Cuyahoga Steel Field | sponsor | open |
| Miami Sol | Tidewell Insurance Stadium | sponsor | open, canopy |
| Atlanta Firebirds | Phoenix Dome | local | retractable |
| Carolina Charm | Clover Field | local | open |
| Nashville Troubadours | Music Row Stadium | local | open |
| London Swans | Thameside Stadium | local | open |
| Munich Monks | Kessler Motoren Arena | sponsor | open |
| Paris Lumière | Stade de la Lumière | local | retractable |
| Madrid Imperials | Estadio Imperial | local | retractable |
| Chicago Blizzard | The Icehouse | local | open |
| Detroit Chrome | Halvorsen Motors Dome | sponsor | dome |
| Minneapolis Pines | North Woods Stadium | local | open |
| Cincinnati Monarchs | The Crown | local | open |
| Kansas City Twisters | Heartland Grain Stadium | sponsor | open |
| St. Louis Archers | Gateway Field | local | open |
| Denver Prospectors | The Motherlode | local | open |
| Las Vegas Neon | Aurelian Casino Dome | sponsor | dome |
| Dallas Wranglers | Brazos Petroleum Stadium | sponsor | retractable |
| Houston Slicks | The Refinery | local | retractable |
| New Orleans Bayou | Crescent Dome | local | dome |
| Mexico City Quetzales | Estadio Tenochtitlan | local | open |
| Los Angeles Comets | Starfall Pictures Stadium | sponsor | canopy |
| Bay Area Fog | Quantix Field | sponsor | open |
| Seattle Evergreens | Cascade Field | local | open |
| Vancouver Orcas | Coal Harbour Stadium | local | retractable |

**Alternate-city teams (B4): deferred** (Rob 2026-11-16) — names, colours, stadiums and history for the
35 pool teams come later (pass 3 or when the team data is built).

## Pass 2 — part 1b (next)
- Team names, colours, stadium names, a bit of history / identity for every city (67 teams).
  Suggested order: the default 32 first, then the alternates pools.
- Avoid names that collide with real pro teams in any sport and league (NFL, NBA, MLB, NHL, MLS, CFL,
  UFL, European League of Football, Mexican LFA, …).
- Market sizes for the alternates.
