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
