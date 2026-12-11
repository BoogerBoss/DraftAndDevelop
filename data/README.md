# Management data

Everything structural for management (design Topics 1 and 2) lives here, not in code. Edit a file,
re-run the report tool, and the change shows up. The loader checks every file when it starts and
lists **every** problem it finds (file, field, what's wrong).

- **Format:** JSON, with `//` comments allowed. (SQLite may come later for saves; the data files stay
  JSON so they are easy to read and edit.)
- **Scales:** player ratings 0–99, hidden traits / personality / staff ratings / preference importance / scheme
  knowledge 1–20, position proficiency 1–100.

| Folder / file | What it holds |
|---|---|
| `format.json` | Data format version |
| `rules/` | Rule presets (`classic-pro.json`, `modern-pro.json`). A preset may `"extends"` another and override only what differs. Groups only the on-field sim reads (clock, kick detail, enforcement, replay detail…) are checked against `rules/schema/settings.json` |
| `league/cities.json` | Cities: country, region, lat / long, time zone, altitude, climate, market size, tax level |
| `league/teams.json` | The default 32 teams: names, colours, stadium, founding year, identity, rival |
| `league/configs/*.json` | League configurations: which teams, the alignment, rule preset and overrides (`default-32`, `stage4-8`) |
| `league/travel-tiers.json` | Travel tiers by distance and their placeholder home edge |
| `league/schedule.json` | Schedule formula (pro rotation) and schedule rules (byes, transatlantic) |
| `league/eras.json` | #123 scheme eras: how an era is detected and named, the news lines, the Eras page, the era index, the set history's eras and scheme mix by decade |
| `league/season_review.json` | #124 season in review: how many cards each section shows, the record and milestone stats and marks, the farewells' bar, the news headline |
| `league/tiebreakers.json` | Tiebreaker chains (division, wild card) and their plain-English names |
| `league/calendar.json` | The year's phases, which ones need a decision, and in-season events |
| `league/placeholder-results.json` | How placeholder game scores are drawn until the 11v11 sim plays games |
| `players/ratings.json` | The 79 ratings (+ juke / pass block / run block composites), their growth columns (size, speed, technical, mental), 10 hidden traits (1–20), 15 tendencies, 9 personality traits, which ratings proficiency scales |
| `players/positions.json` | 12 position groups: roles, rating weights per role, archetypes, the 6 ages, body and physical profiles, draft value by position, proficiency floors |
| `players/personality.json`, `preferences.json` | Personality archetypes (recipes + labels); the full player (13) and coach (8) preference lists, how they are rolled and how they drift with age |
| `players/progression.json` | The progression rebuild (progression.md, #2): generation rolls (talent, room, ratings, potentials, dials, body, tails, the 92 cap), draft classes (volume trends, levels, position shape, facts, college year, labels) and the weekly step (practice and game growth, cost, decline, the cliff, offseason, owed injury points, leadership and hustle) |
| `players/development-archetypes.json`, `prospect-types.json` | No longer read (the old archetypes and 18 prospect types, replaced by #2's stacked rolls); kept until Rob says to delete them |
| `players/generator.json` | Roster shape, depth talent, ages, veterans' aging snap shares, tendency links, college choice |
| `players/development.json` | Position proficiency's weekly rule (#26), retirement, the early-decline guardrail |
| `players/names/*.json` | First / last names (+ international pools), hometowns, colleges, blocklist of real players' names (exact full names, and famous surnames at their position) |
| `staff/staff.json` | The 24 staff ratings, the role → ratings map (P9b), team staff, staff generator, scout grades, scouting workload |
| `fog/fog.json` | Scouting and fog: letter scale, error / band / reveal / confidence numbers, verdict words, potential-band minimum widths, starting knowledge, scout biases, notes, trends |
| `story/follow.json` | Follow anyone (#101): the public transaction kinds that alert about a followed person or team, the rumour kinds, the big roles, the remind-me choices, the alerts' words |
| `staff/compare.json` | Compare staff (#102): which roles compare as one kind (coaches from `staff.json` coachRoles; scouts, executives, medical, business) |
| `league/transactions.json` | The Transaction log's types (#86; a kind in a type is public), the kinds folded into a deal's row, pick kinds, and the trade-history settings (lopsided, even, the tie drop and the "not again" ask; placeholders) |
| `story/news_groups.json` | News filters (#118): the ten groups and every news and rumour kind in them, the name rules for kinds not listed yet, the fallback, search's results a group |
| `odds/odds.json` | Betting odds (#126): the fictional book's name, its points rating, the line (margin sd, vig, rest, travel), starters' worth and designation odds, the weather forecast, public money, futures, news thresholds (all placeholders; on/off is the rules slider `bettingLines`) |
| `plays/` | The play library (#138), read by the sim: `library.json` (every pass play and run: formation, assignments, read, tags) and `formations.json`. Format in `plays/README.md`; `tune --playcheck` checks it |
