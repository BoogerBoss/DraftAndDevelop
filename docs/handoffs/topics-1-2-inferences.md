# Topics 1–2 implementation — inference log

Every place where the design was silent or ambiguous and the implementation chose. ⚑ = a choice Rob
may disagree with. "Data" = change it in `data/` without code.

| # | Milestone | Question | Choice made | Why | Design ref | Easy to change? |
|---|---|---|---|---|---|---|
| 1 | MG1 | Data file format | JSON with `//` comments, loaded by nlohmann/json 3.11.3 (FetchContent, release archive) | Readable, diff-able, editable by hand; same library writes the report JSON. SQLite can come later for saves | Brief §4, HANDOFF §7 | Code (loader) |
| 2 | MG1 | Where data lives / how tools find it | Repo-root `data/`; path compiled in as the default, `--data <dir>` overrides | One place for every editable table | Brief §4 | Data |
| 3 | MG1 | Randomness | Sim's PCG32 wrapped with own Box–Muller normal, Fisher–Yates shuffle and weighted pick; `fork(label)` gives each subsystem its own stream; keyed noise (hash of team/player/rating) for fog | std distributions differ between compilers; forks keep one system's draws from shifting another's | CLAUDE.md determinism | Code |
| 4 | MG1 | Doctest / raylib download in the worktree | Configure points FetchContent at the main tree's already-downloaded sources (`-DFETCHCONTENT_SOURCE_DIR_DOCTEST=…`), read-only | Avoids a second download; nothing in the main tree is written | — | Build flag only |
| 5 | MG2 | What "Classic pro" and "Modern pro" mean | Classic = the pro game of the late 2010s / early 2020s (classic kickoff from the 35, touchback 25, modified sudden-death OT incl. playoffs, 4 preseason games). Modern = mid-2020s (set-up kickoff, touchback 35, both teams possess in OT, hip-drop tackle foul, emergency 3rd QB, onside only when trailing in Q4, 3 preseason games) ⚑ | Design names the presets but not their contents | T1 #20 | Data |
| 6 | MG2 | How presets relate | A preset may `"extends"` another and list only differences; a league config may add `rulesOverrides` on top | Keeps Modern pro readable as "what changed"; lets the 8-team league shorten the season without a new preset | T1 #20, #25 | Data |
| 7 | MG2 | Values the design left open | Cap $300M (2027) growing 6 %/yr, floor 89 %, max contract 7 years, contract cooldown 26 weeks (P10), rookie extension after year 3 (P10), PS 16 incl. 6 veterans, IR 4 games / 8 returns, 2 challenges, roughing strictness 60 (classic) / 70 (modern) on 0–100 | Pro-like defaults; all editable | T1 #20, T2 P10 | Data |
| 8 | MG2 | Where sliders live | Inside the rules file under `sliders` but parsed and shown separately (incl. the development randomness slider, T2 #10, default 1.0) | Design: rules and sliders both data, stored and shown separately | T1 #20 "Rules vs sliders" | Data |
| 9 | MG2 | Typos in rules files | Unknown keys are errors, not ignored | A misspelt setting would silently do nothing | — | Code |
| 10 | MG2 | Penalty list | 26 named penalties, each with on/off, frequency multiplier, yards, auto first down, loss of down; DPI yards 0 = spot foul | Design lists examples "etc."; this is the usual pro set | T1 #20 Penalties | Data |
| 11 | MG3 | Team colours as hex | Picked hex values matching the design's colour words (e.g. Skyline charcoal #36454F / amber #FFBF00); Mexico City emerald #009B77 to differ from Carolina's #00875A | Design gives colour names only | T1 Teams | Data |
| 12 | MG3 | Stadium surface and capacity | Domes / retractables mostly turf, open-air northern grass, European grounds hybrid; capacities 58,000–82,500 by market | Design gives name, type, roof only | T1 #14, Stadiums | Data |
| 13 | MG3 | Market as number | Kept the design's L/M/S and added `marketIndex` 1–5 (NY, LA, Chicago, Dallas, Mexico City, London, Paris = 5) for the viewer contract | Contract asks for 1–5 | T1 #15, SCHEMA.md | Data |
| 14 | MG3 | Tax level per city | low = no state income tax (TX, FL, NV, WA, TN); high = CA, NY, MA, MN, DC, Canada, Europe; medium otherwise | Design lists tax level but no values | T1 v1 scope | Data |
| 15 | MG3 | Climate data | Climate word + cold flag (design ❄) + average December high °C, for the weather system later | Weather needs something numeric | T1 #13 | Data |
| 16 | MG3 | Bay Area location | Lat/long between San Francisco and the peninsula (37.60, −122.20) | "Bay Area" is a region | T1 Cities | Data |
| 17 | MG3 | Travel tiers | Local ≤ 500 km, Regional ≤ 1,500, National ≤ 3,000, Cross-country ≤ 5,000, Intercontinental beyond; placeholder home edge 1.0 pt + 0.3 / 0.7 / 1.1 / 1.5 / 2.2 pts by tier | Design: "steps by trip length, illustrative, set when tuning" | T1 #13a | Data |
| 18 | MG3 | Transatlantic | A trip is transatlantic when one city is in Europe and the other in North America (`region` field) | Simple and matches the rule's purpose | T1 #13a | Data |
| 19 | MG3 | Stage-4 8-team league | NY, BOS / PIT, CLE (East) and CHI, DET / LA, BAY (West): 2×2×2, 14-game double round robin, no bye, 4-team playoff (division winners) ⚑ | Design says "8-team subset" without naming teams | T1 code notes, HANDOFF §7 | Data |
| 20 | MG3 | Rival not in a small league | A division mate stands in (flagged `rivalFromData: false`) | Every team needs a rival for the viewer | — | Code |
| 21 | MG3 | League identity | FLA, founded 1946, first season 2027, championship "World Championship" at a neutral site, in `data/league/league.json` | From the design | T1 Team history | Data |
