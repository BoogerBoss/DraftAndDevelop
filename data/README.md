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
| `rules/` | Rule presets (`classic-pro.json`, `modern-pro.json`). A preset may `"extends"` another and override only what differs. Groups only the on-field sim reads (clock, kick detail, enforcement, replay detail…) are checked against `rules/schema/settings.json` |
| `league/cities.json` | Cities: country, region, lat / long, time zone, altitude, climate, market size, tax level |
| `league/teams.json` | The default 32 teams: names, colours, stadium, founding year, identity, rival |
| `league/configs/*.json` | League configurations: which teams, the alignment, rule preset and overrides (`default-32`, `stage4-8`) |
| `league/travel-tiers.json` | Travel tiers by distance and their placeholder home edge |
| `league/schedule.json` | Schedule formula (pro rotation) and schedule rules (byes, transatlantic) |
| `league/tiebreakers.json` | Tiebreaker chains (division, wild card) and their plain-English names |
| `league/calendar.json` | The year's phases, which ones need a decision, and in-season events |
| `league/placeholder-results.json` | How placeholder game scores are drawn until the 11v11 sim plays games |
| `players/ratings.json` | The 79 ratings (+ juke / pass block / run block composites), 11 hidden ratings, 15 tendencies, 9 personality traits, which ratings proficiency scales |
| `players/positions.json` | 12 position groups: roles, rating weights per role, archetypes, the 6 ages, body and physical profiles, draft value by position, proficiency floors |
| `players/personality.json`, `preferences.json` | Personality archetypes (recipes + labels); the full player (13) and coach (8) preference lists, how they are rolled and how they drift with age |
| `players/development-archetypes.json`, `prospect-types.json` | Where growth goes; the 18 hidden prospect types (generation recipes) |
| `players/generator.json` | Roster shape, depth talent, ages, rating generation, draft-class curve and guardrails, college choice |
| `players/development.json` | Yearly growth / decline, injury losses, retirement, the early-decline guardrail |
| `players/names/*.json` | First / last names (+ international pools), hometowns, colleges, blocklist of real players' names (exact full names, and famous surnames at their position) |
| `staff/staff.json` | The 24 staff ratings, the role → ratings map (P9b), team staff, staff generator, scout grades, scouting workload |
| `fog/fog.json` | Scouting and fog: letter scale, error / band / reveal / confidence numbers, verdict words, potential-band minimum widths, starting knowledge, scout biases, notes, trends |
