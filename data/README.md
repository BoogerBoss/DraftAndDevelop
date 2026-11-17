# Management data

Everything structural for management (design Topics 1 and 2) lives here, not in code. Edit a file,
re-run the report tool, and the change shows up. The loader checks every file when it starts and
lists **every** problem it finds (file, field, what's wrong).

- **Format:** JSON, with `//` comments allowed. (SQLite may come later for saves; the data files stay
  JSON so they are easy to read and edit.)
- **Scales:** player ratings 0–99, hidden ratings 1–99, personality / staff ratings / preference
  importance 1–20, position proficiency 1–100.

| Folder / file | What it holds |
|---|---|
| `format.json` | Data format version |
| `rules/` | Rule presets (`classic-pro.json`, `modern-pro.json`). A preset may `"extends"` another and override only what differs |
| `league/cities.json` | Cities: country, region, lat / long, time zone, altitude, climate, market size, tax level |
| `league/teams.json` | The default 32 teams: names, colours, stadium, founding year, identity, rival |
| `league/configs/*.json` | League configurations: which teams, the alignment, rule preset and overrides (`default-32`, `stage4-8`) |
| `league/travel-tiers.json` | Travel tiers by distance and their placeholder home edge |
| `league/schedule.json` | Schedule formula (pro rotation) and schedule rules (byes, transatlantic) |
| `league/tiebreakers.json` | Tiebreaker chains (division, wild card) and their plain-English names |
| `league/calendar.json` | The year's phases, which ones need a decision, and in-season events |
| `players/*.json` | Rating definitions, roles and their weights, archetypes, groups and default ages, development archetypes, prospect types, personality archetypes, preferences, generator settings, development settings |
| `players/names/*.json` | First / last names, hometowns, colleges, blocklist of real players' names |
| `staff/*.json` | The 24 staff ratings, the role → ratings map (P9b), staff generator settings |
| `fog/*.json` | Scouting and fog settings: letter scale, verdict words, reveal rates, potential-band minimum widths, scout biases, note rules |
