# Draft value — tuning examples

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_Draft value = 0.6 × overall + 0.4 × potential + the position group's shift (`data/players/positions.json` → `draftValueShift`). Every board and the AI draft use it (GMs add their own small shift). For each group: the shift now, its 4 best prospects and one mid-class example, and where each would rank in the class if the shift were 2 lower or 2 higher. True numbers (the class is the snapshot's next draft)._

## Quarterback — shift 3

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at 1 | Rank at 5 |
|---|---|---|---|---|---|---|---|---|---|
| Damarcus Dorer | QB | 74 | 87 | 79.2 | +3 | 82.2 | 4 | 7 | 2 |
| Wade Dunham | QB | 74 | 84 | 78.0 | +3 | 81.0 | 6 | 10 | 3 |
| Ravon Elmdale | QB | 72 | 86 | 77.6 | +3 | 80.6 | 8 | 12 | 5 |
| Shane Weaver | QB | 61 | 81 | 69.0 | +3 | 72.0 | 46 | 54 | 36 |
| Jamond Goodwin | QB | 49 | 63 | 54.6 | +3 | 57.6 | 150 | 168 | 130 |

## Running back — shift -2

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -4 | Rank at 0 |
|---|---|---|---|---|---|---|---|---|---|
| Daandre Hollmore | Third-down back | 71 | 91 | 79.0 | -2 | 77.0 | 16 | 27 | 12 |
| Bryson Brookwood | HB | 70 | 88 | 77.2 | -2 | 75.2 | 28 | 38 | 16 |
| Rasean Barkridge | Goal-line back | 71 | 84 | 76.2 | -2 | 74.2 | 34 | 44 | 21 |
| DaRick Thornford | Third-down back | 69 | 85 | 75.4 | -2 | 73.4 | 39 | 47 | 30 |
| Matt Pittman | HB | 47 | 59 | 51.8 | -2 | 49.8 | 277 | 306 | 240 |

## Fullback — shift -8

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -10 | Rank at -6 |
|---|---|---|---|---|---|---|---|---|---|
| LaRon Ridgeward | Fullback | 63 | 69 | 65.4 | -8 | 57.4 | 151 | 171 | 132 |
| LaShawn Leaford | Fullback | 57 | 67 | 61.0 | -8 | 53.0 | 208 | 254 | 177 |
| Deacon Murray | Fullback | 52 | 60 | 55.2 | -8 | 47.2 | 320 | 348 | 286 |
| Dayvon Branwick | Fullback | 52 | 59 | 54.8 | -8 | 46.8 | 326 | 350 | 289 |

## Wide receiver — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Tim Eastwood | Slot | 79 | 94 | 85.0 | +0 | 85.0 | 1 | 1 | 1 |
| Steven Penmore | Slot | 71 | 93 | 79.8 | +0 | 79.8 | 11 | 13 | 5 |
| Rocco Hale | Slot | 74 | 85 | 78.4 | +0 | 78.4 | 14 | 18 | 10 |
| Dareon Hartman | Boundary | 70 | 86 | 76.4 | +0 | 76.4 | 19 | 31 | 15 |
| Tervonte Cranford | Boundary | 51 | 64 | 56.2 | +0 | 56.2 | 164 | 185 | 148 |

## Tight end — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| DaLon Walburn | Flex | 74 | 82 | 77.2 | -1 | 76.2 | 20 | 33 | 15 |
| Shaun Leota | Inline | 61 | 71 | 65.0 | -1 | 64.0 | 90 | 104 | 77 |
| Sione Goldcott | Inline | 53 | 70 | 59.8 | -1 | 58.8 | 137 | 156 | 114 |
| LaMond Kingsland | Flex | 53 | 64 | 57.4 | -1 | 56.4 | 162 | 178 | 145 |
| Ernest Walings | Inline | 48 | 58 | 52.0 | -1 | 51.0 | 255 | 283 | 210 |

## Offensive line — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Reuben Marshhurst | LG | 77 | 89 | 81.8 | +0 | 81.8 | 5 | 11 | 2 |
| Alijah Holldale | C | 75 | 85 | 79.0 | +0 | 79.0 | 12 | 15 | 6 |
| Rasheed Ralburn | C | 70 | 87 | 76.8 | +0 | 76.8 | 17 | 25 | 13 |
| Octavio Bramland | RG | 73 | 81 | 76.2 | +0 | 76.2 | 22 | 31 | 16 |
| Hank Pickden | RT | 53 | 59 | 55.4 | +0 | 55.4 | 172 | 195 | 160 |

## Defensive line — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Leonard Greenmore | RDE | 69 | 83 | 74.6 | +0 | 74.6 | 31 | 41 | 18 |
| Deshon Hamlow | DT | 67 | 83 | 73.4 | +0 | 73.4 | 39 | 45 | 29 |
| Deon Everberg | NT | 66 | 82 | 72.4 | +0 | 72.4 | 44 | 49 | 34 |
| Ellis Drumward | NT | 66 | 82 | 72.4 | +0 | 72.4 | 44 | 49 | 34 |
| Quinron Caldward | NT | 49 | 57 | 52.2 | +0 | 52.2 | 231 | 262 | 194 |

## Edge rusher — shift 1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -1 | Rank at 3 |
|---|---|---|---|---|---|---|---|---|---|
| Jayandre Cartman | Edge | 78 | 87 | 81.6 | +1 | 82.6 | 3 | 7 | 2 |
| Tre Wardworth | Edge | 73 | 89 | 79.4 | +1 | 80.4 | 9 | 13 | 4 |
| Penei Fairsley | Edge | 71 | 84 | 76.2 | +1 | 77.2 | 15 | 26 | 12 |
| Demario Cain | OLB | 69 | 84 | 75.0 | +1 | 76.0 | 23 | 35 | 16 |
| Chidi Winford | Rush specialist | 47 | 66 | 54.6 | +1 | 55.6 | 169 | 191 | 150 |

## Linebacker — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Jaime Santiago | MIKE | 76 | 85 | 79.6 | -1 | 78.6 | 13 | 17 | 8 |
| Zavier Silverworth | WILL | 73 | 83 | 77.0 | -1 | 76.0 | 23 | 34 | 15 |
| Deshon Travis | Sub linebacker | 72 | 81 | 75.6 | -1 | 74.6 | 31 | 40 | 19 |
| Drake Benmore | MIKE | 69 | 83 | 74.6 | -1 | 73.6 | 37 | 45 | 28 |
| Logan Cartton | MIKE | 53 | 65 | 57.8 | -1 | 56.8 | 157 | 177 | 138 |

## Cornerback — shift 0

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -2 | Rank at 2 |
|---|---|---|---|---|---|---|---|---|---|
| Jarell Barkwell | Nickel | 73 | 93 | 81.0 | +0 | 81.0 | 6 | 10 | 2 |
| Dax Langell | Nickel | 76 | 86 | 80.0 | +0 | 80.0 | 10 | 14 | 6 |
| Jayonte Hartby | Outside | 67 | 91 | 76.6 | +0 | 76.6 | 18 | 28 | 13 |
| Augustus Farner | Nickel | 69 | 87 | 76.2 | +0 | 76.2 | 20 | 32 | 16 |
| Darquan James | Outside | 51 | 64 | 56.2 | +0 | 56.2 | 164 | 185 | 147 |

## Safety — shift -1

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -3 | Rank at 1 |
|---|---|---|---|---|---|---|---|---|---|
| Bowen Greener | Box | 75 | 97 | 83.8 | -1 | 82.8 | 2 | 7 | 2 |
| Kelon Newwick | Big nickel | 68 | 79 | 72.4 | -1 | 71.4 | 48 | 56 | 39 |
| Terandre Calloway | Two high | 64 | 72 | 67.2 | -1 | 66.2 | 76 | 87 | 65 |
| Tershawn Sutward | Single high | 62 | 73 | 66.4 | -1 | 65.4 | 79 | 96 | 70 |
| Darsean Melsley | Two high | 51 | 62 | 55.4 | -1 | 54.4 | 183 | 223 | 163 |

## Specialists — shift -14

| Prospect | Role | Overall | Potential | Base value | Shift | Value | Rank | Rank at -16 | Rank at -12 |
|---|---|---|---|---|---|---|---|---|---|
| Tymari Kirkton | LS | 74 | 96 | 82.8 | -14 | 68.8 | 60 | 71 | 51 |
| Jayarius Chesterson | P | 76 | 92 | 82.4 | -14 | 68.4 | 63 | 75 | 52 |
| Shanvin Sutwick | K | 69 | 89 | 77.0 | -14 | 63.0 | 99 | 112 | 87 |
| Perry Camell | P | 53 | 70 | 59.8 | -14 | 45.8 | 342 | 360 | 310 |
| Luis Melell | P | 53 | 63 | 57.0 | -14 | 43.0 | 365 | 371 | 351 |

