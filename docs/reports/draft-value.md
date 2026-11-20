# Draft value — tuning examples

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_Draft value = 0.6 × overall + 0.4 × potential + the position group's shift (`data/players/positions.json` → `draftValueShift`). Every board and the AI draft use it (GMs add their own small shift). For each group: the shift now, its 4 best prospects and one mid-class example, and where each would rank in the class if the shift were 2 lower or 2 higher. True numbers (the class is the snapshot's next draft)._

## Quarterback — shift 3

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at 1 | Rank at 5 |
|---|---|---|---|---|---|---|---|---|---|
| Bradley Rutland | QB | 72 | 83 | 76.4 | +3 | 79.4 | 5 | 6 | 5 |
| Trelon Preser | QB | 69 | 75 | 71.4 | +3 | 74.4 | 13 | 16 | 8 |
| DaMari Camton | QB | 67 | 76 | 70.6 | +3 | 73.6 | 15 | 21 | 12 |
| Roy Southstone | QB | 65 | 78 | 70.2 | +3 | 73.2 | 18 | 22 | 14 |
| Alfonso Woodburn | QB | 55 | 66 | 59.4 | +3 | 62.4 | 100 | 134 | 79 |

## Running back — shift -2

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -4 | Rank at 0 |
|---|---|---|---|---|---|---|---|---|---|
| Manase Wesberg | HB | 74 | 84 | 78.0 | -2 | 76.0 | 10 | 13 | 7 |
| Martin Marson | HB | 67 | 74 | 69.8 | -2 | 67.8 | 40 | 49 | 30 |
| Howard Scott | HB | 62 | 80 | 69.2 | -2 | 67.2 | 44 | 56 | 33 |
| Cordell Haldane | Third-down back | 64 | 76 | 68.8 | -2 | 66.8 | 45 | 66 | 34 |
| Roy Medby | Third-down back | 53 | 69 | 59.4 | -2 | 57.4 | 193 | 232 | 160 |

## Fullback — shift -8

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -10 | Rank at -6 |
|---|---|---|---|---|---|---|---|---|---|
| Stacy Shawcombe | Fullback | 61 | 82 | 69.4 | -8 | 61.4 | 117 | 156 | 87 |
| Brett Glader | Fullback | 60 | 80 | 68.0 | -8 | 60.0 | 145 | 183 | 107 |
| Guy Midmont | Fullback | 60 | 71 | 64.4 | -8 | 56.4 | 212 | 246 | 175 |
| Tylon Rockburn | Fullback | 52 | 67 | 58.0 | -8 | 50.0 | 310 | 327 | 284 |

## Wide receiver — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Gerardo Branland | Slot | 85 | 92 | 87.8 | +0 | 87.8 | 2 | 2 | 1 |
| Marlen Sumham | Boundary | 82 | 92 | 86.0 | +0 | 86.0 | 3 | 3 | 3 |
| DaRon Picklow | Boundary | 77 | 82 | 79.0 | +0 | 79.0 | 6 | 7 | 5 |
| Marshawn Trevino | Gadget | 64 | 91 | 74.8 | +0 | 74.8 | 12 | 19 | 8 |
| Nathan Burson | Boundary | 54 | 71 | 60.8 | +0 | 60.8 | 131 | 159 | 100 |

## Tight end — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Daronte Granward | Inline | 61 | 79 | 68.2 | -1 | 67.2 | 43 | 57 | 32 |
| Danny Selmore | Inline | 57 | 79 | 65.8 | -1 | 64.8 | 68 | 93 | 45 |
| Malcolm Caldridge | Flex | 62 | 71 | 65.6 | -1 | 64.6 | 71 | 97 | 48 |
| Mark Kelly | Flex | 59 | 75 | 65.4 | -1 | 64.4 | 77 | 99 | 49 |
| Marandre Saxridge | Flex | 52 | 68 | 58.4 | -1 | 57.4 | 189 | 235 | 159 |

## Offensive line — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Kekoa Sherlow | LT | 66 | 92 | 76.4 | +0 | 76.4 | 8 | 12 | 7 |
| Raron Fonoti | RT | 62 | 70 | 65.2 | +0 | 65.2 | 59 | 92 | 44 |
| Anders Claycott | RT | 59 | 74 | 65.0 | +0 | 65.0 | 61 | 94 | 46 |
| Shanvon Rutmont | C | 58 | 74 | 64.4 | +0 | 64.4 | 77 | 98 | 49 |
| DeVonte Marshham | LG | 50 | 54 | 51.6 | +0 | 51.6 | 287 | 313 | 270 |

## Defensive line — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Clinton Norman | NT | 72 | 83 | 76.4 | +0 | 76.4 | 8 | 12 | 7 |
| Randall Elmwick | NT | 62 | 92 | 74.0 | +0 | 74.0 | 14 | 19 | 10 |
| Quinn Drumstone | DT | 68 | 82 | 73.6 | +0 | 73.6 | 15 | 23 | 12 |
| Feleti Dale | RDE | 66 | 81 | 72.0 | +0 | 72.0 | 21 | 29 | 16 |
| Yusuf Stanworth | DT | 53 | 69 | 59.4 | +0 | 59.4 | 159 | 189 | 127 |

## Edge rusher — shift 1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -1 | Rank at 3 |
|---|---|---|---|---|---|---|---|---|---|
| Marmar Beard | Edge | 63 | 83 | 71.0 | +1 | 72.0 | 21 | 29 | 14 |
| Maurice Bradburn | Rush specialist | 63 | 70 | 65.8 | +1 | 66.8 | 45 | 65 | 32 |
| Pierce Caldman | Edge | 58 | 74 | 64.4 | +1 | 65.4 | 56 | 83 | 43 |
| LaVin Walhurst | Edge | 58 | 73 | 64.0 | +1 | 65.0 | 61 | 93 | 47 |
| Damarion Saxridge | OLB | 47 | 72 | 57.0 | +1 | 58.0 | 184 | 213 | 147 |

## Linebacker — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Elias Wardale | Sub linebacker | 59 | 74 | 65.0 | -1 | 64.0 | 80 | 104 | 52 |
| Joshua Cartward | SAM | 50 | 84 | 63.6 | -1 | 62.6 | 97 | 131 | 72 |
| Knox Dunwick | WILL | 60 | 66 | 62.4 | -1 | 61.4 | 117 | 156 | 88 |
| Leroy Carrworth | Sub linebacker | 58 | 66 | 61.2 | -1 | 60.2 | 140 | 178 | 105 |
| Bryant Flynn | Sub linebacker | 47 | 60 | 52.2 | -1 | 51.2 | 293 | 315 | 264 |

## Cornerback — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Jasean Greyridge | Nickel | 87 | 91 | 88.6 | +0 | 88.6 | 1 | 2 | 1 |
| Buck Falland | Nickel | 77 | 91 | 82.6 | +0 | 82.6 | 4 | 4 | 4 |
| Ricky Goldard | Outside | 72 | 85 | 77.2 | +0 | 77.2 | 7 | 11 | 6 |
| Darmond Mansdale | Outside | 71 | 77 | 73.4 | +0 | 73.4 | 17 | 24 | 12 |
| LaMari Stanwick | Outside | 61 | 67 | 63.4 | +0 | 63.4 | 87 | 112 | 63 |

## Safety — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Braxton Craig | Box | 71 | 85 | 76.6 | -1 | 75.6 | 11 | 14 | 7 |
| Jabril Gallegos | Big nickel | 64 | 80 | 70.4 | -1 | 69.4 | 31 | 40 | 25 |
| DeVonte Randolph | Big nickel | 66 | 73 | 68.8 | -1 | 67.8 | 39 | 49 | 31 |
| Gilbert Presman | Two high | 61 | 77 | 67.4 | -1 | 66.4 | 47 | 73 | 35 |
| Alijah Aldwell | Big nickel | 52 | 68 | 58.4 | -1 | 57.4 | 189 | 230 | 161 |

## Specialists — shift -14

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -16 | Rank at -12 |
|---|---|---|---|---|---|---|---|---|---|
| Kevonte Nesbitt | K | 70 | 80 | 74.0 | -14 | 60.0 | 145 | 182 | 106 |
| Colby Ramworth | P | 71 | 77 | 73.4 | -14 | 59.4 | 158 | 188 | 118 |
| Jermaine Melton | P | 60 | 76 | 66.4 | -14 | 52.4 | 280 | 303 | 247 |
| Angelo Everhurst | LS | 48 | 71 | 57.2 | -14 | 43.2 | 365 | 371 | 354 |
| Termarcus Brookberg | K | 48 | 59 | 52.4 | -14 | 38.4 | 375 | 377 | 373 |

