# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 155 | 146 | 146 | 144 | 144 | 134 | 158 | 161 | 134 | 143 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 3 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 178 | 244 | 229 | 219 | 186 | 235 | 205 | 224 | 259 | 196 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 674 | 962 | 1088 | 1112 | 1082 | 1095 | 1120 | 1113 | 1068 | 1132 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| conduct_fine | 111 | 124 | 124 | 117 | 116 | 118 | 112 | 135 | 138 | 147 |
| contract_expired | 0 | 359 | 348 | 337 | 363 | 389 | 380 | 343 | 352 | 325 |
| core_extension | 12 | 11 | 10 | 29 | 17 | 21 | 26 | 13 | 13 | 23 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 303 | 290 | 286 | 313 | 309 | 299 | 295 | 275 | 317 | 301 |
| escalator | 0 | 0 | 0 | 0 | 0 | 2 | 0 | 1 | 0 | 2 |
| exit_interview | 88 | 95 | 98 | 105 | 93 | 97 | 94 | 90 | 90 | 90 |
| extension | 15 | 195 | 129 | 143 | 155 | 159 | 134 | 111 | 137 | 294 |
| facility_order | 0 | 21 | 22 | 19 | 21 | 25 | 27 | 27 | 25 | 24 |
| facility_ready | 0 | 21 | 22 | 19 | 21 | 25 | 27 | 27 | 25 | 24 |
| flagrant_fine | 132 | 121 | 110 | 139 | 131 | 131 | 115 | 102 | 130 | 134 |
| front_load | 24 | 62 | 43 | 50 | 29 | 32 | 21 | 24 | 19 | 37 |
| futures | 320 | 319 | 320 | 319 | 318 | 320 | 316 | 317 | 320 | 316 |
| gm_fired | 3 | 5 | 4 | 6 | 2 | 4 | 5 | 5 | 6 | 4 |
| hc_fired | 0 | 3 | 1 | 3 | 1 | 2 | 2 | 2 | 4 | 3 |
| hold_in | 2 | 2 | 2 | 3 | 4 | 6 | 4 | 7 | 7 | 7 |
| holdout_over | 2 | 2 | 2 | 3 | 4 | 6 | 4 | 7 | 7 | 7 |
| identity | 26 | 27 | 28 | 27 | 26 | 26 | 31 | 28 | 29 | 30 |
| injury | 807 | 787 | 791 | 826 | 839 | 822 | 853 | 823 | 776 | 798 |
| injury_aggravated | 15 | 12 | 9 | 9 | 9 | 8 | 13 | 13 | 9 | 15 |
| june1_tender | 0 | 0 | 3 | 4 | 6 | 1 | 3 | 3 | 1 | 2 |
| league_incident | 29 | 30 | 27 | 26 | 28 | 20 | 32 | 22 | 23 | 32 |
| league_ruling | 29 | 30 | 27 | 26 | 28 | 20 | 32 | 22 | 23 | 32 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 73 | 72 | 94 | 99 | 68 | 89 | 86 | 95 | 148 |
| offer_sheet | 0 | 3 | 0 | 4 | 2 | 3 | 3 | 3 | 3 | 2 |
| offer_sheet_matched | 0 | 2 | 1 | 4 | 2 | 3 | 3 | 3 | 3 | 2 |
| owner_meeting | 14 | 15 | 21 | 20 | 14 | 21 | 32 | 28 | 16 | 18 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 28 | 29 | 33 | 31 | 32 | 30 | 31 | 30 | 28 |
| pick_traded | 256 | 242 | 232 | 243 | 237 | 203 | 240 | 243 | 227 | 240 |
| poach | 1 | 1 | 1 | 4 | 3 | 6 | 4 | 4 | 1 | 1 |
| position_change | 0 | 2 | 3 | 3 | 3 | 4 | 2 | 1 | 2 | 3 |
| practice_injury | 63 | 76 | 77 | 69 | 60 | 52 | 53 | 61 | 66 | 64 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 123 | 135 | 128 | 119 | 123 | 107 | 141 | 147 | 109 | 126 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 514 | 270 | 220 | 184 | 218 | 204 | 216 | 213 | 223 | 193 |
| release_ps | 75 | 71 | 82 | 95 | 100 | 111 | 83 | 76 | 114 | 100 |
| report_fine | 7 | 13 | 15 | 12 | 16 | 15 | 12 | 9 | 14 | 15 |
| report_reaction | 91 | 95 | 92 | 86 | 74 | 85 | 68 | 70 | 68 | 66 |
| reputation | 5 | 55 | 58 | 12 | 21 | 18 | 9 | 17 | 8 | 21 |
| reserve_injured_reserve | 298 | 278 | 295 | 306 | 270 | 277 | 299 | 329 | 264 | 290 |
| restructure | 30 | 21 | 32 | 36 | 34 | 37 | 29 | 30 | 31 | 35 |
| retire | 5 | 131 | 122 | 112 | 119 | 115 | 125 | 115 | 137 | 131 |
| returns_to_school | 49 | 39 | 44 | 48 | 54 | 42 | 56 | 53 | 42 | 47 |
| sign | 119 | 691 | 710 | 696 | 667 | 770 | 744 | 724 | 644 | 734 |
| sign_ps | 519 | 526 | 531 | 537 | 544 | 544 | 544 | 544 | 544 | 543 |
| tag | 262 | 230 | 220 | 234 | 233 | 225 | 221 | 227 | 222 | 226 |
| tag_broken | 0 | 1 | 0 | 0 | 2 | 1 | 0 | 0 | 0 | 1 |
| tag_franchise | 0 | 17 | 19 | 16 | 14 | 13 | 10 | 13 | 12 | 18 |
| team_bonding | 0 | 30 | 32 | 27 | 32 | 31 | 32 | 30 | 32 | 32 |
| tender | 0 | 96 | 117 | 184 | 282 | 197 | 226 | 242 | 234 | 460 |
| trade | 79 | 74 | 65 | 68 | 73 | 56 | 65 | 71 | 53 | 67 |
| trade_acquire | 126 | 123 | 101 | 110 | 120 | 90 | 100 | 115 | 85 | 107 |
| trade_request | 14 | 11 | 10 | 18 | 15 | 15 | 14 | 13 | 12 | 13 |
| trade_request_withdrawn | 8 | 6 | 12 | 8 | 14 | 17 | 9 | 17 | 5 | 13 |
| udfa | 320 | 271 | 330 | 315 | 316 | 314 | 332 | 306 | 323 | 331 |
| untag | 0 | 199 | 181 | 176 | 195 | 170 | 167 | 190 | 180 | 175 |
| verbal_agreement | 0 | 11 | 7 | 2 | 1 | 2 | 2 | 3 | 2 | 5 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| waive | 852 | 1206 | 1317 | 1331 | 1268 | 1330 | 1325 | 1337 | 1327 | 1328 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 7 | 0 | 4 |
| Boston Freedom | 63 | 0 (0) | 3 | 0 | 7 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 3 |
| DC Statesmen | 63 | 0 (0) | 1 | 0 | 4 |
| Baltimore Harbormasters | 63 | 0 (0) | 8 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 4 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 6 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 4 | 0 | 1 |
| London Swans | 63 | 0 (0) | 8 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 2 | 0 | 7 |
| Paris Lumière | 63 | 0 (0) | 5 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 6 | 0 | 4 |
| Detroit Chrome | 63 | 0 (0) | 3 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 5 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 4 |
| Denver Prospectors | 63 | 0 (0) | 9 | 0 | 5 |
| Las Vegas Neon | 63 | 0 (0) | 6 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 4 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 5 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 4 |
| Los Angeles Comets | 59 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 2 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 1 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | injury | Darvon Hayley | knee, 2 game(s) (team sees 1-4) |
| Dec 28 2036 | flagrant_fine | Israel Rockbrook | league fine $30000 (repeat: doubled) |
| Dec 28 2036 | reserve_injured_reserve | Willis Darwick |  |
| Dec 28 2036 | activate | Ross Langson |  |
| Jan 4 2037 | league_ruling | Devin Holwick | conduct: 2-game suspension |
| Feb 9 2037 | reputation |  | now known as: plays_rookies |
| Feb 9 2037 | reputation |  | now known as: trades_veterans |
| Feb 9 2037 | exit_interview | Darvon Hayley | captain: no requests |
| Feb 9 2037 | exit_interview | Franklin Clayham | captain: no requests |
| Feb 9 2037 | identity |  | Cutthroat (emerging) |
| Feb 9 2037 | owner_review |  | Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed -> standing Very low; pitch for facilities money accepted |
| Feb 9 2037 | gm_fired |  | the season review (Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed) |
| Feb 9 2037 | hc_fired |  | the season review (Make the playoffs: missed; Keep the fans with us: met; Win the championship: missed) |
| Feb 9 2037 | futures | Sebastian Elmberg |  |
| Feb 9 2037 | futures | Tremond Darden |  |
| Feb 9 2037 | futures | Clayton Belhurst |  |
| Feb 9 2037 | futures | Stanley Rocker |  |
| Feb 9 2037 | futures | Carter Easley |  |
| Feb 9 2037 | futures | Whit Dunbrook |  |
| Feb 9 2037 | futures | Fabian Granstone |  |
| Feb 9 2037 | futures | Max Barkham |  |
| Feb 9 2037 | futures | Callum Dorer |  |
| Feb 9 2037 | futures | Sergio Redmore |  |
| Feb 9 2037 | release_ps | Angelo Hollow | season over |
| Feb 9 2037 | release_ps | Quinarius Oakdale | season over |
| Feb 10 2037 | pro_bowl | Franklin Clayham | Edge |
| Mar 9 2037 | extension | Jarick Dean | 2 more years at $28.7M a year |
| Mar 9 2037 | extension | Jamal Hill | 5 more years at $19.0M a year |
| Mar 9 2037 | negotiation | Ernie Ellson | won't re-sign: cooling-off: signed on Oct 12 2036 |
| Mar 9 2037 | extension | Evan Bramden | 2 more years at $12.7M a year |
| Mar 9 2037 | negotiation | DeMari Kingsdale | won't re-sign: cooling-off: signed on Dec 21 2036 |
| Mar 9 2037 | negotiation | Shanrell Drumby | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | negotiation | Avery Kinney | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | negotiation | Jashawn Burmont | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | tender | Tom Gladden | right_of_first_refusal: $6897K |
| Mar 9 2037 | tender | Devaughn Presdale | erfa: $2020K |
| Mar 9 2037 | tender | Jerome Fuller | erfa: $2145K |
| Mar 9 2037 | tender | Kenyon Brathwaite | erfa: $2145K |
| Mar 9 2037 | tender | Benoit Fraser | erfa: $2145K |
| Mar 9 2037 | tender | Shanrell Drumby | erfa: $1890K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
