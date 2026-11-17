# Reports

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

Everything here is written by one command (seed 2027, configuration `default-32`):

```
build\all\tools\league\Release\league.exe --out docs\reports --seed 2027 --config default-32 --fog-teams 3
```

**Start with the viewer:** double-click `index.html` (no server, no internet). Open the **Fog** tab first.

| File | What it shows |
|---|---|
| `index.html` | The report viewer: league map, schedule grid, standings + bracket, teams, player cards, draft charts and boards, the fog overlay (truth vs what a team believes), development curves, staff |
| `league.md` | Teams, alignment, cities, stadiums, travel tiers |
| `rules.md` | Classic pro and Modern pro presets side by side |
| `season.md`, `standings.csv`, `schedule.csv` | The 2027 season: standings with tiebreaker notes, seeds and why, bracket, schedule check |
| `teams/<ID>.md` | One page per team: identity, stadium, staff, roster with true ratings |
| `staff.md` | Every team's staff, fits, scout grades, hidden biases, scouting workload |
| `draft-class.md`, `draft-class.csv` | The next draft class — the truth, guardrails, hidden prospect types |
| `draft-scouting.md` | The public board and the full-fog teams' boards and scout accuracy |
| `development.md` | The 10-season development soak and its stat-sanity checks |
| `json/` | The data behind the viewer (contract: `json/SCHEMA.md`) |
| `screenshots/` | One screenshot per viewer tab (from `check_viewer.py --shots`) |

Full-detail fog teams in this run: New York Skyline · Carolina Charm · St. Louis Archers ·
