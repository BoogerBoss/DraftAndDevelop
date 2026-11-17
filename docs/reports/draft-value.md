# Draft value — tuning examples

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_Draft value = 0.6 × overall + 0.4 × potential + the position group's shift (`data/players/positions.json` → `draftValueShift`). Every board and the AI draft use it (GMs add their own small shift). For each group: the shift now, its 4 best prospects and one mid-class example, and where each would rank in the class if the shift were 2 lower or 2 higher. True numbers (the class is the snapshot's next draft)._

## Quarterback — shift 3

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at 1 | Rank at 5 |
|---|---|---|---|---|---|---|---|---|---|
| Morgan Clayford | QB | 76 | 88 | 80.8 | +3 | 83.8 | 3 | 5 | 1 |
| Aaron Cranard | QB | 75 | 89 | 80.6 | +3 | 83.6 | 5 | 7 | 2 |
| Mario Willey | QB | 72 | 86 | 77.6 | +3 | 80.6 | 8 | 11 | 6 |
| Jayquan Everburn | QB | 66 | 88 | 74.8 | +3 | 77.8 | 13 | 23 | 10 |
| Drake Coleer | QB | 46 | 66 | 54.0 | +3 | 57.0 | 163 | 184 | 143 |

## Running back — shift -2

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -4 | Rank at 0 |
|---|---|---|---|---|---|---|---|---|---|
| Malachi Cranman | Goal-line back | 68 | 90 | 76.8 | -2 | 74.8 | 26 | 37 | 17 |
| Truman Ralham | Third-down back | 68 | 81 | 73.2 | -2 | 71.2 | 45 | 56 | 37 |
| Chandler Marwick | Third-down back | 67 | 80 | 72.2 | -2 | 70.2 | 52 | 65 | 39 |
| Kendall Caldard | Third-down back | 65 | 76 | 69.4 | -2 | 67.4 | 70 | 83 | 55 |
| Noel Foxard | HB | 45 | 60 | 51.0 | -2 | 49.0 | 298 | 323 | 251 |

## Fullback — shift -8

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -10 | Rank at -6 |
|---|---|---|---|---|---|---|---|---|---|
| Riley Hogan | Fullback | 65 | 72 | 67.8 | -8 | 59.8 | 138 | 152 | 120 |
| Maxwell Northridge | Fullback | 54 | 66 | 58.8 | -8 | 50.8 | 255 | 298 | 218 |
| Travis Chesterton | Fullback | 56 | 62 | 58.4 | -8 | 50.4 | 269 | 303 | 224 |
| Nalu Fairings | Fullback | 51 | 59 | 54.2 | -8 | 46.2 | 333 | 361 | 307 |

## Wide receiver — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Jacoby Kelberg | Gadget | 79 | 93 | 84.6 | +0 | 84.6 | 1 | 5 | 1 |
| Quinmond Craward | Boundary | 74 | 81 | 76.8 | +0 | 76.8 | 17 | 22 | 12 |
| DaMond Ferguson | Gadget | 73 | 81 | 76.2 | +0 | 76.2 | 22 | 28 | 14 |
| Liam Côté | Gadget | 68 | 86 | 75.2 | +0 | 75.2 | 24 | 35 | 19 |
| Reginald Ralberg | Boundary | 54 | 60 | 56.4 | +0 | 56.4 | 171 | 195 | 148 |

## Tight end — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Joaquin Edard | Inline | 79 | 89 | 83.0 | -1 | 82.0 | 6 | 9 | 3 |
| Dakota Hollbrook | Inline | 61 | 78 | 67.8 | -1 | 66.8 | 76 | 89 | 60 |
| Jayarius Crawworth | Inline | 59 | 70 | 63.4 | -1 | 62.4 | 114 | 131 | 95 |
| Trerick Drake | Flex | 50 | 80 | 62.0 | -1 | 61.0 | 128 | 141 | 109 |
| Damian Coleings | Flex | 41 | 69 | 52.2 | -1 | 51.2 | 243 | 291 | 216 |

## Offensive line — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Lachlan Birchberg | RG | 76 | 83 | 78.8 | +0 | 78.8 | 11 | 15 | 8 |
| Kerell Hatherridge | LT | 75 | 82 | 77.8 | +0 | 77.8 | 13 | 20 | 11 |
| Rory Wardward | C | 73 | 82 | 76.6 | +0 | 76.6 | 19 | 24 | 13 |
| Kirk Bramfield | RT | 69 | 88 | 76.6 | +0 | 76.6 | 19 | 24 | 13 |
| Tyler Mansbrook | C | 51 | 58 | 53.8 | +0 | 53.8 | 203 | 228 | 179 |

## Defensive line — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Cornelius Hollsley | LDE | 75 | 92 | 81.8 | +0 | 81.8 | 7 | 9 | 3 |
| Damari Knightton | DT | 69 | 90 | 77.4 | +0 | 77.4 | 16 | 23 | 10 |
| Samuel Fenman | DT | 69 | 81 | 73.8 | +0 | 73.8 | 34 | 39 | 24 |
| Simon Westton | LDE | 66 | 77 | 70.4 | +0 | 70.4 | 50 | 63 | 38 |
| Bennett Wardley | LDE | 48 | 61 | 53.2 | +0 | 53.2 | 214 | 236 | 192 |

## Edge rusher — shift 1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -1 | Rank at 3 |
|---|---|---|---|---|---|---|---|---|---|
| Nico Dorfield | Edge | 79 | 90 | 83.4 | +1 | 84.4 | 2 | 5 | 1 |
| Marandre Falell | Edge | 70 | 87 | 76.8 | +1 | 77.8 | 13 | 22 | 10 |
| Peter Sutson | Edge | 72 | 80 | 75.2 | +1 | 76.2 | 22 | 30 | 14 |
| Esteban Oakford | Edge | 68 | 81 | 73.2 | +1 | 74.2 | 31 | 36 | 23 |
| Salvador Barkley | Edge | 52 | 62 | 56.0 | +1 | 57.0 | 163 | 183 | 145 |

## Linebacker — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Herbert Silvermore | MIKE | 73 | 89 | 79.4 | -1 | 78.4 | 12 | 20 | 9 |
| Jemal Thackwood | SAM | 70 | 84 | 75.6 | -1 | 74.6 | 27 | 35 | 19 |
| Evan Pensley | MIKE | 72 | 81 | 75.6 | -1 | 74.6 | 27 | 35 | 19 |
| Chase Norsley | MIKE | 69 | 84 | 75.0 | -1 | 74.0 | 32 | 38 | 26 |
| Jeff Walberg | WILL | 52 | 66 | 57.6 | -1 | 56.6 | 168 | 193 | 146 |

## Cornerback — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Dante Sutburn | Outside | 79 | 91 | 83.8 | +0 | 83.8 | 4 | 7 | 1 |
| Malcom Dalhurst | Outside | 72 | 90 | 79.2 | +0 | 79.2 | 10 | 16 | 8 |
| Jabril Walley | Nickel | 72 | 84 | 76.8 | +0 | 76.8 | 17 | 25 | 12 |
| Brayan Thornwick | Outside | 66 | 84 | 73.2 | +0 | 73.2 | 36 | 42 | 24 |
| Keron Atherley | Outside | 53 | 66 | 58.2 | +0 | 58.2 | 146 | 171 | 136 |

## Safety — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Rhys Hamland | Single high | 74 | 92 | 81.2 | -1 | 80.2 | 9 | 12 | 6 |
| Mitchell Selworth | Box | 67 | 88 | 75.4 | -1 | 74.4 | 29 | 37 | 21 |
| DeRell Shawworth | Box | 64 | 80 | 70.4 | -1 | 69.4 | 55 | 68 | 42 |
| Gerard Bell | Big nickel | 67 | 73 | 69.4 | -1 | 68.4 | 65 | 76 | 51 |
| Jordan Radmont | Two high | 56 | 62 | 58.4 | -1 | 57.4 | 159 | 179 | 145 |

## Specialists — shift -14

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -16 | Rank at -12 |
|---|---|---|---|---|---|---|---|---|---|
| Kerius Shepard | P | 79 | 94 | 85.0 | -14 | 71.0 | 46 | 57 | 37 |
| Taulia Caldham | LS | 70 | 94 | 79.6 | -14 | 65.6 | 82 | 105 | 67 |
| Toks Caldburn | P | 68 | 89 | 76.4 | -14 | 62.4 | 111 | 132 | 95 |
| Alex Crosswin | K | 57 | 68 | 61.4 | -14 | 47.4 | 322 | 347 | 296 |
| Ethan Medsley | K | 54 | 64 | 58.0 | -14 | 44.0 | 363 | 371 | 338 |

