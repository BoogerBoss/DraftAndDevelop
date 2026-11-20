# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 125 | 133 | 115 | 132 | 132 | 114 | 128 | 126 | 109 | 138 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 281 | 278 | 281 | 265 | 290 | 268 | 282 | 289 | 253 | 312 |
| camp_injury | 31 | 35 | 40 | 33 | 26 | 31 | 34 | 35 | 29 | 46 |
| camp_injury_knock | 16 | 15 | 20 | 18 | 18 | 12 | 10 | 23 | 18 | 23 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 5 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 134 | 185 | 199 | 218 | 228 | 205 | 197 | 179 | 170 | 217 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 721 | 959 | 1052 | 1138 | 1095 | 1090 | 1083 | 1066 | 1084 | 1091 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 6 | 13 | 8 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 4 | 7 | 11 | 15 | 17 | 19 | 17 | 19 | 11 | 18 |
| conduct_fine | 113 | 126 | 130 | 121 | 123 | 129 | 115 | 144 | 138 | 130 |
| contract_expired | 0 | 345 | 306 | 292 | 284 | 317 | 342 | 306 | 310 | 278 |
| core_extension | 9 | 8 | 7 | 21 | 19 | 8 | 11 | 6 | 5 | 12 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 620 | 283 | 284 | 284 | 282 | 282 | 285 | 284 | 285 | 292 |
| elevate | 293 | 294 | 341 | 250 | 284 | 237 | 292 | 293 | 271 | 276 |
| escalator | 0 | 0 | 0 | 2 | 3 | 2 | 0 | 0 | 0 | 2 |
| exit_interview | 100 | 95 | 95 | 101 | 101 | 95 | 91 | 101 | 95 | 91 |
| extension | 10 | 189 | 185 | 136 | 225 | 161 | 168 | 165 | 157 | 329 |
| facility_order | 0 | 20 | 20 | 19 | 21 | 25 | 26 | 26 | 25 | 23 |
| facility_ready | 0 | 20 | 20 | 19 | 21 | 25 | 26 | 26 | 25 | 23 |
| flagrant_fine | 132 | 119 | 111 | 135 | 130 | 132 | 114 | 98 | 132 | 135 |
| front_load | 26 | 52 | 61 | 111 | 94 | 59 | 61 | 78 | 114 | 112 |
| futures | 318 | 316 | 316 | 318 | 313 | 317 | 317 | 319 | 320 | 320 |
| gm_fired | 2 | 2 | 4 | 5 | 2 | 5 | 2 | 5 | 6 | 4 |
| hc_fired | 0 | 1 | 3 | 2 | 1 | 2 | 2 | 3 | 5 | 2 |
| hold_in | 2 | 1 | 1 | 3 | 4 | 6 | 6 | 7 | 7 | 2 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 2 | 1 | 1 | 3 | 5 | 6 | 6 | 7 | 7 | 2 |
| identity | 17 | 22 | 23 | 29 | 30 | 30 | 28 | 31 | 30 | 29 |
| injury | 816 | 824 | 785 | 837 | 774 | 796 | 840 | 828 | 748 | 795 |
| injury_aggravated | 27 | 26 | 21 | 15 | 18 | 11 | 23 | 12 | 14 | 25 |
| joint_injury_knock | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 |
| joint_practice | 12 | 12 | 11 | 9 | 10 | 6 | 9 | 7 | 9 | 9 |
| knock | 493 | 470 | 473 | 474 | 499 | 514 | 510 | 477 | 482 | 481 |
| league_incident | 29 | 30 | 32 | 30 | 27 | 25 | 29 | 28 | 27 | 38 |
| league_ruling | 29 | 30 | 32 | 30 | 27 | 25 | 29 | 28 | 27 | 38 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 76 | 71 | 80 | 78 | 84 | 83 | 89 | 91 | 167 |
| offer_sheet | 0 | 7 | 2 | 2 | 4 | 1 | 3 | 1 | 1 | 2 |
| offer_sheet_matched | 0 | 5 | 3 | 2 | 4 | 1 | 2 | 2 | 1 | 1 |
| out_of_shape | 93 | 70 | 60 | 94 | 84 | 79 | 102 | 98 | 112 | 87 |
| owner_meeting | 14 | 14 | 28 | 16 | 23 | 20 | 18 | 25 | 24 | 21 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 12 | 28 | 27 | 32 | 29 | 28 | 30 | 27 | 28 | 28 |
| pick_traded | 263 | 261 | 205 | 219 | 251 | 245 | 233 | 245 | 227 | 229 |
| poach | 9 | 5 | 2 | 3 | 2 | 5 | 10 | 4 | 2 | 3 |
| position_change | 0 | 9 | 3 | 3 | 5 | 2 | 2 | 6 | 5 | 4 |
| potential_loss | 46 | 48 | 61 | 41 | 55 | 60 | 54 | 52 | 43 | 49 |
| practice_injury | 73 | 96 | 95 | 93 | 99 | 80 | 63 | 87 | 75 | 91 |
| practice_injury_knock | 44 | 46 | 52 | 55 | 51 | 53 | 41 | 55 | 39 | 50 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 118 | 129 | 118 | 119 | 129 | 114 | 123 | 123 | 107 | 117 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 492 | 272 | 259 | 202 | 224 | 242 | 228 | 245 | 213 | 227 |
| release_ps | 69 | 70 | 89 | 85 | 80 | 93 | 80 | 94 | 113 | 100 |
| report_fine | 15 | 20 | 13 | 10 | 18 | 6 | 14 | 12 | 8 | 10 |
| report_reaction | 88 | 98 | 98 | 95 | 85 | 91 | 103 | 83 | 78 | 78 |
| reputation | 7 | 37 | 48 | 9 | 21 | 13 | 13 | 18 | 13 | 16 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 262 | 263 | 256 | 253 | 270 | 255 | 270 | 278 | 240 | 284 |
| restructure | 15 | 13 | 15 | 7 | 13 | 24 | 19 | 33 | 11 | 9 |
| retire | 5 | 149 | 141 | 130 | 114 | 113 | 136 | 159 | 205 | 162 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| scuffle | 0 | 2 | 1 | 1 | 3 | 2 | 2 | 6 | 2 | 2 |
| sign | 135 | 671 | 678 | 659 | 663 | 697 | 683 | 683 | 666 | 682 |
| sign_ps | 514 | 520 | 525 | 525 | 524 | 529 | 530 | 540 | 542 | 540 |
| tag | 257 | 228 | 232 | 228 | 226 | 225 | 228 | 232 | 225 | 217 |
| tag_broken | 1 | 1 | 0 | 1 | 1 | 0 | 0 | 0 | 1 | 0 |
| tag_franchise | 0 | 18 | 19 | 10 | 14 | 9 | 6 | 6 | 8 | 9 |
| team_bonding | 0 | 30 | 28 | 28 | 27 | 27 | 32 | 31 | 31 | 30 |
| tender | 0 | 125 | 184 | 194 | 270 | 241 | 240 | 274 | 256 | 514 |
| trade | 90 | 81 | 55 | 66 | 75 | 70 | 67 | 71 | 69 | 68 |
| trade_acquire | 151 | 129 | 96 | 106 | 122 | 121 | 110 | 113 | 117 | 111 |
| trade_request | 10 | 14 | 17 | 21 | 13 | 14 | 13 | 16 | 14 | 5 |
| trade_request_withdrawn | 2 | 13 | 15 | 15 | 17 | 13 | 13 | 13 | 13 | 9 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 207 | 183 | 184 | 185 | 192 | 172 | 177 | 191 | 187 |
| verbal_agreement | 0 | 8 | 8 | 3 | 4 | 5 | 6 | 4 | 4 | 13 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 855 | 1144 | 1251 | 1356 | 1323 | 1295 | 1280 | 1245 | 1254 | 1308 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 7 | 0 | 7 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 4 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 3 | 0 | 6 |
| Pittsburgh Forge | 63 | 0 (0) | 10 | 0 | 3 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 1 |
| Miami Sol | 63 | 0 (0) | 9 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 5 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 8 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 3 |
| London Swans | 63 | 0 (0) | 8 | 0 | 4 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 9 | 0 | 6 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 6 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 2 |
| Minneapolis Pines | 63 | 0 (0) | 5 | 0 | 6 |
| Cincinnati Monarchs | 63 | 0 (0) | 7 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 6 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 4 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 4 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 3 |
| Mexico City Quetzales | 63 | 0 (0) | 7 | 0 | 6 |
| Los Angeles Comets | 63 | 0 (0) | 5 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 7 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 6 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | band_reopened | Cyrus Millton | 4 rating(s) back to +/-3 after a serious injury |
| Dec 28 2036 | injury | Cyrus Millton | Groin / adductor strain (Serious), 4 game(s) (team sees 2-5) |
| Dec 28 2036 | injury | Paxton Peters | Knee bruise (Minor), 1 game(s) (team sees 0-2) |
| Dec 28 2036 | conduct_fine | Salvador Knightridge | missed_practice: fined $40000 |
| Dec 28 2036 | flagrant_fine | Baylor Talbrook | league fine $15000 |
| Dec 28 2036 | reserve_injured_reserve | Cyrus Millton |  |
| Dec 28 2036 | sign | Jalen Elmberg | 1 yr, $2020K a year |
| Feb 9 2037 | exit_interview | Termar Knighter | captain: no requests |
| Feb 9 2037 | exit_interview | Baylor Talbrook | captain: no requests |
| Feb 9 2037 | exit_interview | Emilio Conner | captain: no requests |
| Feb 9 2037 | identity |  | Big spenders (established) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: met; The owner's condition: win at least 9 games: met; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Quade Marsher |  |
| Feb 9 2037 | futures | Quinton Fendale |  |
| Feb 9 2037 | futures | Wilson Temsley |  |
| Feb 9 2037 | futures | DaMari Meler |  |
| Feb 9 2037 | futures | Emmanuel Barkwick |  |
| Feb 9 2037 | futures | LaMari Winard |  |
| Feb 9 2037 | futures | Shanandre Picklow |  |
| Feb 9 2037 | futures | Nathaniel Easley |  |
| Feb 9 2037 | futures | Edward Wenden |  |
| Feb 9 2037 | futures | Greg Burley |  |
| Feb 9 2037 | release_ps | Tervonte Wesard | season over |
| Feb 10 2037 | pro_bowl | Baylor Talbrook | CB |
| Mar 9 2037 | extension | Jaandre Hazellow | 2 more years at $37.6M a year |
| Mar 9 2037 | negotiation | Quinton Ridgestone | won't re-sign: cooling-off: signed on Nov 16 2036 |
| Mar 9 2037 | extension | Jake Knightings | 4 more years at $8.10M a year |
| Mar 9 2037 | extension | Bishop Sutton | 2 more years at $10.3M a year |
| Mar 9 2037 | extension | Gavin Sandsley | 2 more years at $7.70M a year |
| Mar 9 2037 | negotiation | Jalen Elmberg | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | negotiation | Teague Radman | won't re-sign: cooling-off: signed on Nov 16 2036 |
| Mar 9 2037 | tender | Liam Lapointe | first_round: $15729K |
| Mar 9 2037 | tender | Freddie Atherburn | erfa: $2140K |
| Mar 9 2037 | tender | Brayan Deanhurst | original_round: $7128K |
| Mar 9 2037 | tender | Dale Darard | erfa: $2015K |
| Mar 9 2037 | tender | Teague Radman | erfa: $2015K |
| Mar 9 2037 | tender | Duane Halward | erfa: $2140K |
| Mar 9 2037 | tender | Juan Talmont | erfa: $1890K |
| Mar 9 2037 | tender | Paxton Peters | erfa: $1890K |
| Mar 9 2037 | verbal_agreement | Truman Lockmore | agreed terms: $2915K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
