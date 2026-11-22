# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 133 | 144 | 111 | 134 | 118 | 126 | 140 | 132 | 110 | 137 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| band_reopened | 271 | 297 | 278 | 272 | 258 | 297 | 312 | 302 | 252 | 300 |
| camp_injury | 30 | 34 | 37 | 34 | 25 | 29 | 31 | 37 | 31 | 47 |
| camp_injury_knock | 17 | 17 | 23 | 17 | 19 | 14 | 13 | 21 | 16 | 22 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 117 | 202 | 189 | 245 | 178 | 224 | 223 | 180 | 214 | 300 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 789 | 1021 | 1179 | 1192 | 1163 | 1222 | 1277 | 1233 | 1181 | 1261 |
| college_injury | 7 | 3 | 12 | 5 | 2 | 12 | 5 | 11 | 6 | 13 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| concussion_effects | 3 | 12 | 13 | 15 | 14 | 23 | 19 | 15 | 13 | 22 |
| conduct_fine | 119 | 131 | 137 | 114 | 122 | 127 | 115 | 139 | 128 | 133 |
| contract_expired | 0 | 406 | 352 | 316 | 289 | 316 | 335 | 302 | 346 | 309 |
| core_extension | 7 | 7 | 7 | 19 | 13 | 7 | 10 | 6 | 11 | 13 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| duty | 637 | 290 | 290 | 292 | 291 | 292 | 293 | 292 | 293 | 291 |
| elevate | 193 | 195 | 217 | 174 | 172 | 151 | 192 | 206 | 197 | 197 |
| escalator | 0 | 0 | 0 | 3 | 2 | 0 | 0 | 0 | 0 | 0 |
| exit_interview | 90 | 96 | 95 | 90 | 92 | 91 | 97 | 93 | 86 | 95 |
| extension | 8 | 187 | 199 | 150 | 193 | 186 | 180 | 189 | 189 | 363 |
| facility_order | 0 | 21 | 22 | 20 | 20 | 23 | 28 | 25 | 23 | 22 |
| facility_ready | 0 | 21 | 22 | 20 | 20 | 23 | 28 | 25 | 23 | 22 |
| flagrant_fine | 132 | 117 | 112 | 137 | 130 | 130 | 108 | 98 | 132 | 135 |
| front_load | 41 | 60 | 43 | 104 | 100 | 76 | 97 | 78 | 107 | 155 |
| futures | 319 | 313 | 310 | 317 | 314 | 316 | 314 | 318 | 317 | 317 |
| gm_fired | 3 | 6 | 3 | 8 | 3 | 2 | 4 | 5 | 5 | 2 |
| hc_fired | 0 | 3 | 3 | 4 | 3 | 2 | 3 | 2 | 4 | 1 |
| hold_in | 0 | 4 | 4 | 3 | 3 | 1 | 7 | 3 | 2 | 2 |
| holdout | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 1 | 4 | 4 | 3 | 3 | 1 | 7 | 3 | 2 | 2 |
| identity | 7 | 19 | 24 | 25 | 26 | 28 | 29 | 29 | 30 | 31 |
| injury | 799 | 835 | 781 | 836 | 767 | 813 | 838 | 846 | 736 | 794 |
| injury_aggravated | 22 | 17 | 18 | 19 | 12 | 13 | 22 | 20 | 15 | 31 |
| joint_injury_knock | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 1 | 0 |
| joint_practice | 11 | 12 | 12 | 9 | 8 | 5 | 7 | 6 | 10 | 9 |
| june1_tender | 0 | 0 | 1 | 6 | 4 | 4 | 2 | 3 | 4 | 5 |
| knock | 510 | 462 | 484 | 486 | 507 | 500 | 525 | 472 | 493 | 483 |
| league_incident | 25 | 37 | 31 | 23 | 29 | 23 | 32 | 22 | 23 | 45 |
| league_ruling | 25 | 37 | 31 | 23 | 29 | 23 | 32 | 22 | 23 | 45 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 112 | 116 | 115 | 104 | 117 | 106 | 117 | 139 | 184 |
| offer_sheet | 0 | 1 | 0 | 1 | 2 | 0 | 3 | 0 | 3 | 0 |
| offer_sheet_matched | 0 | 1 | 0 | 1 | 2 | 0 | 3 | 0 | 3 | 0 |
| out_of_shape | 88 | 85 | 89 | 86 | 95 | 80 | 77 | 91 | 101 | 79 |
| owner_meeting | 12 | 21 | 16 | 23 | 19 | 20 | 24 | 19 | 28 | 17 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 11 | 28 | 29 | 27 | 30 | 32 | 32 | 32 | 29 | 26 |
| pick_traded | 271 | 235 | 206 | 219 | 222 | 215 | 212 | 220 | 219 | 212 |
| poach | 8 | 6 | 2 | 1 | 2 | 3 | 1 | 3 | 2 | 3 |
| position_change | 0 | 3 | 3 | 2 | 1 | 2 | 2 | 5 | 4 | 4 |
| potential_loss | 40 | 49 | 59 | 44 | 54 | 66 | 54 | 48 | 46 | 50 |
| practice_injury | 89 | 77 | 92 | 81 | 77 | 83 | 89 | 78 | 79 | 104 |
| practice_injury_knock | 45 | 44 | 46 | 56 | 63 | 47 | 53 | 49 | 51 | 54 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 123 | 136 | 133 | 136 | 130 | 131 | 144 | 128 | 115 | 122 |
| protect | 117 | 171 | 164 | 222 | 181 | 114 | 103 | 149 | 122 | 107 |
| release | 457 | 308 | 301 | 275 | 310 | 260 | 290 | 295 | 353 | 260 |
| release_ps | 68 | 65 | 82 | 73 | 80 | 80 | 74 | 87 | 107 | 98 |
| report_caught | 8 | 10 | 15 | 7 | 8 | 14 | 13 | 15 | 8 | 14 |
| report_reaction | 94 | 94 | 75 | 72 | 78 | 98 | 88 | 57 | 80 | 95 |
| reputation | 8 | 47 | 42 | 12 | 12 | 17 | 21 | 21 | 18 | 22 |
| reserve_did_not_report | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 252 | 280 | 257 | 258 | 245 | 280 | 289 | 288 | 235 | 271 |
| restructure | 15 | 10 | 14 | 9 | 9 | 15 | 33 | 17 | 8 | 9 |
| retire | 28 | 157 | 159 | 137 | 126 | 111 | 139 | 126 | 186 | 177 |
| returns_to_school | 51 | 46 | 46 | 52 | 50 | 51 | 50 | 41 | 50 | 44 |
| room_extension | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 2 | 0 | 2 |
| scuffle | 0 | 5 | 2 | 2 | 0 | 2 | 1 | 4 | 3 | 2 |
| sign | 146 | 836 | 878 | 796 | 804 | 863 | 935 | 881 | 902 | 911 |
| sign_ps | 518 | 520 | 527 | 527 | 526 | 530 | 533 | 536 | 541 | 540 |
| tag | 254 | 237 | 225 | 215 | 221 | 217 | 223 | 226 | 225 | 230 |
| tag_broken | 1 | 0 | 3 | 1 | 0 | 2 | 1 | 1 | 0 | 0 |
| tag_extension | 0 | 13 | 9 | 6 | 3 | 6 | 0 | 1 | 3 | 5 |
| tag_franchise | 0 | 22 | 18 | 16 | 11 | 15 | 8 | 6 | 8 | 19 |
| talks_walked | 0 | 0 | 2 | 0 | 0 | 0 | 1 | 1 | 0 | 0 |
| team_bonding | 0 | 29 | 32 | 29 | 29 | 28 | 30 | 32 | 30 | 32 |
| tender | 0 | 155 | 232 | 251 | 336 | 310 | 350 | 355 | 348 | 657 |
| trade | 97 | 78 | 52 | 66 | 63 | 60 | 55 | 69 | 59 | 66 |
| trade_acquire | 154 | 122 | 85 | 109 | 102 | 95 | 89 | 105 | 93 | 109 |
| trade_request | 11 | 18 | 9 | 8 | 14 | 9 | 17 | 11 | 12 | 17 |
| trade_request_withdrawn | 4 | 12 | 11 | 8 | 8 | 14 | 10 | 14 | 8 | 15 |
| udfa | 320 | 269 | 325 | 320 | 314 | 322 | 319 | 321 | 329 | 311 |
| untag | 0 | 208 | 201 | 179 | 176 | 176 | 174 | 185 | 191 | 184 |
| verbal_agreement | 0 | 11 | 10 | 8 | 6 | 14 | 7 | 8 | 12 | 26 |
| verbal_fell_through | 0 | 0 | 2 | 0 | 1 | 1 | 0 | 0 | 0 | 1 |
| waive | 906 | 1223 | 1368 | 1437 | 1341 | 1446 | 1500 | 1413 | 1395 | 1561 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 7 | 0 | 5 |
| Boston Freedom | 62 | 0 (0) | 6 | 0 | 7 |
| Philadelphia Founders | 63 | 0 (0) | 4 | 0 | 3 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 5 |
| DC Statesmen | 63 | 0 (0) | 5 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 4 | 0 | 8 |
| Pittsburgh Forge | 63 | 0 (0) | 8 | 0 | 2 |
| Cleveland Iron | 63 | 0 (0) | 4 | 0 | 4 |
| Miami Sol | 63 | 0 (0) | 10 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 4 |
| Carolina Charm | 63 | 0 (0) | 4 | 0 | 7 |
| Nashville Troubadours | 63 | 0 (0) | 3 | 0 | 3 |
| London Swans | 63 | 0 (0) | 5 | 0 | 5 |
| Munich Monks | 61 | 0 (0) | 7 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 4 | 0 | 5 |
| Madrid Imperials | 63 | 0 (0) | 3 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 1 | 0 | 6 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 6 |
| Minneapolis Pines | 63 | 0 (0) | 4 | 0 | 3 |
| Cincinnati Monarchs | 63 | 0 (0) | 4 | 0 | 0 |
| Kansas City Twisters | 63 | 0 (0) | 2 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 1 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 4 |
| Houston Slicks | 63 | 0 (0) | 4 | 0 | 5 |
| New Orleans Bayou | 63 | 0 (0) | 2 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 4 | 0 | 4 |
| Vancouver Orcas | 63 | 0 (0) | 2 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | identity |  | Defensive powerhouse (emerging) |
| Feb 9 2037 | owner_review |  | Win at least 8 games: met; Keep the fans with us: met; Win the division: missed; The owner's condition: win at least 9 games: met; vision (Bring families back: family fan satisfaction 65+ within 3 seasons): met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Adonis Selstone |  |
| Feb 9 2037 | futures | Shanmar Holfield |  |
| Feb 9 2037 | futures | Amari Pemhurst |  |
| Feb 9 2037 | futures | Marrick Belby |  |
| Feb 9 2037 | futures | Deandre Stoneford |  |
| Feb 9 2037 | futures | Arthur Shawworth |  |
| Feb 9 2037 | futures | Mandla Boateng |  |
| Feb 9 2037 | futures | Raphael Darden |  |
| Feb 9 2037 | futures | Stefan Winberg |  |
| Feb 9 2037 | futures | Olu Hayson |  |
| Feb 9 2037 | release_ps | Quinn Hester | season over |
| Feb 9 2037 | release_ps | Darmond Weber | season over |
| Feb 9 2037 | release_ps | DeAndre Holford | season over |
| Feb 10 2037 | pro_bowl | Keandre Jefferson | CB |
| Feb 10 2037 | pro_bowl | Everett Amadi | LB |
| Feb 10 2037 | pro_bowl | Steve Lindfield | S |
| Mar 3 2037 | tag_franchise | Steve Lindfield | $34.8M for 2037 |
| Mar 9 2037 | extension | Jaandre Penley | 2 more years at $33.8M a year |
| Mar 9 2037 | extension | Rhys Dorby | 2 more years at $14.0M a year |
| Mar 9 2037 | extension | Nathan Claywick | 4 more years at $16.8M a year |
| Mar 9 2037 | extension | DeVin Aldard | 4 more years at $18.2M a year |
| Mar 9 2037 | extension | Duke Ellhurst | 4 more years at $14.6M a year |
| Mar 9 2037 | extension | Blake Cartdale | 5 more years at $4.30M a year |
| Mar 9 2037 | extension | Quinlen Stoneworth | 2 more years at $13.1M a year |
| Mar 9 2037 | negotiation | Alex Goldton | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Daonte Lamb | 2 more years at $4.10M a year |
| Mar 9 2037 | negotiation | LaVonte Branham | won't re-sign: cooling-off: signed on Dec 14 2036 |
| Mar 9 2037 | tender | Delvin Burman | original_round: $7114K |
| Mar 9 2037 | tender | Kenvaun Hartbrook | erfa: $2135K |
| Mar 9 2037 | tender | Alex Goldton | original_round: $7114K |
| Mar 9 2037 | tender | Brayan Deanhurst | erfa: $2135K |
| Mar 9 2037 | tender | Forrest Medworth | erfa: $1885K |
| Mar 9 2037 | tender | LaVonte Branham | second_round: $11248K |
| Mar 9 2037 | tender | LaMarcus Birchden | erfa: $1885K |
| Mar 9 2037 | tender | DeRell Drumhurst | erfa: $2135K |
| Mar 9 2037 | tender | Tristan Deanlow | erfa: $2010K |
| Mar 9 2037 | tender | Jahmal Claywood | erfa: $1885K |
| Mar 9 2037 | verbal_agreement | Jim Newworth | agreed terms: $4718K a year |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
