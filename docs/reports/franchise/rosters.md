# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 157 | 151 | 139 | 153 | 149 | 155 | 164 | 172 | 130 | 133 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cap_set | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cash_floor | 0 | 0 | 0 | 0 | 2 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 227 | 164 | 165 | 240 | 158 | 144 | 184 | 197 | 153 | 230 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 597 | 903 | 1025 | 1002 | 964 | 974 | 981 | 1001 | 954 | 951 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 30 | 32 |
| conduct_fine | 123 | 128 | 136 | 116 | 129 | 116 | 115 | 133 | 139 | 135 |
| contract_expired | 0 | 274 | 291 | 314 | 318 | 369 | 375 | 390 | 431 | 434 |
| core_extension | 14 | 17 | 20 | 40 | 15 | 16 | 20 | 15 | 17 | 18 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 303 | 331 | 333 | 330 | 305 | 291 | 329 | 306 | 301 | 317 |
| escalator | 0 | 0 | 0 | 2 | 0 | 1 | 1 | 0 | 0 | 2 |
| exit_interview | 82 | 84 | 108 | 92 | 95 | 103 | 93 | 87 | 101 | 98 |
| extension | 15 | 224 | 145 | 171 | 170 | 130 | 149 | 127 | 146 | 288 |
| facility_order | 0 | 20 | 21 | 22 | 21 | 25 | 28 | 27 | 24 | 23 |
| facility_ready | 0 | 20 | 21 | 22 | 21 | 25 | 28 | 27 | 24 | 23 |
| flagrant_fine | 132 | 126 | 107 | 139 | 129 | 133 | 117 | 102 | 132 | 136 |
| front_load | 19 | 104 | 84 | 112 | 54 | 32 | 19 | 16 | 14 | 28 |
| futures | 316 | 312 | 319 | 317 | 313 | 317 | 320 | 316 | 320 | 320 |
| gm_fired | 4 | 3 | 8 | 3 | 6 | 6 | 6 | 5 | 6 | 1 |
| hc_fired | 0 | 1 | 6 | 1 | 4 | 3 | 4 | 3 | 6 | 1 |
| hold_in | 3 | 1 | 1 | 1 | 8 | 7 | 5 | 11 | 10 | 10 |
| holdout | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 1 | 1 | 1 | 8 | 8 | 5 | 11 | 10 | 10 |
| identity | 15 | 22 | 27 | 27 | 24 | 26 | 29 | 31 | 31 | 30 |
| injury | 807 | 779 | 798 | 831 | 841 | 814 | 859 | 826 | 790 | 787 |
| injury_aggravated | 10 | 11 | 6 | 12 | 5 | 9 | 15 | 13 | 11 | 14 |
| league_incident | 23 | 30 | 28 | 31 | 29 | 25 | 33 | 21 | 27 | 40 |
| league_ruling | 23 | 30 | 28 | 31 | 29 | 25 | 33 | 21 | 27 | 40 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| meeting | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| negotiation | 0 | 101 | 86 | 92 | 91 | 68 | 78 | 89 | 103 | 167 |
| offer_sheet | 0 | 4 | 1 | 2 | 4 | 8 | 6 | 2 | 3 | 3 |
| offer_sheet_matched | 0 | 3 | 1 | 2 | 3 | 7 | 5 | 3 | 3 | 2 |
| owner_meeting | 12 | 14 | 16 | 12 | 28 | 18 | 23 | 19 | 23 | 12 |
| owner_review | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| owner_talk | 13 | 30 | 28 | 29 | 31 | 23 | 28 | 29 | 31 | 21 |
| pick_traded | 254 | 267 | 215 | 227 | 203 | 203 | 229 | 236 | 238 | 233 |
| poach | 3 | 4 | 2 | 1 | 2 | 2 | 4 | 1 | 6 | 2 |
| position_change | 0 | 1 | 0 | 2 | 3 | 1 | 2 | 1 | 3 | 2 |
| practice_injury | 63 | 75 | 73 | 68 | 55 | 52 | 49 | 66 | 64 | 66 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 126 | 144 | 121 | 141 | 129 | 138 | 142 | 136 | 109 | 124 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 563 | 399 | 303 | 274 | 293 | 289 | 305 | 304 | 292 | 311 |
| release_ps | 77 | 67 | 98 | 85 | 100 | 87 | 78 | 91 | 109 | 98 |
| report_fine | 5 | 15 | 10 | 16 | 16 | 12 | 10 | 6 | 8 | 13 |
| report_reaction | 93 | 89 | 114 | 91 | 84 | 70 | 88 | 63 | 57 | 65 |
| reputation | 6 | 31 | 57 | 24 | 17 | 23 | 18 | 12 | 18 | 18 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 296 | 274 | 283 | 313 | 284 | 293 | 322 | 337 | 260 | 277 |
| restructure | 9 | 8 | 11 | 24 | 58 | 49 | 50 | 56 | 34 | 22 |
| retire | 2 | 116 | 105 | 97 | 124 | 117 | 129 | 122 | 157 | 141 |
| returns_to_school | 49 | 38 | 44 | 48 | 54 | 42 | 56 | 53 | 42 | 44 |
| sign | 82 | 637 | 689 | 627 | 602 | 682 | 700 | 747 | 708 | 745 |
| sign_ps | 522 | 527 | 540 | 544 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 251 | 221 | 239 | 231 | 231 | 240 | 239 | 230 | 243 | 235 |
| tag_broken | 0 | 0 | 0 | 1 | 0 | 0 | 1 | 0 | 1 | 1 |
| tag_franchise | 0 | 13 | 19 | 17 | 16 | 14 | 12 | 11 | 11 | 23 |
| team_bonding | 0 | 25 | 26 | 27 | 29 | 29 | 32 | 32 | 31 | 32 |
| tender | 0 | 96 | 120 | 182 | 285 | 209 | 235 | 241 | 251 | 469 |
| trade | 82 | 80 | 65 | 60 | 45 | 60 | 69 | 76 | 66 | 71 |
| trade_acquire | 135 | 144 | 106 | 103 | 76 | 96 | 114 | 124 | 107 | 118 |
| trade_request | 12 | 5 | 21 | 16 | 14 | 18 | 15 | 9 | 24 | 14 |
| trade_request_withdrawn | 4 | 8 | 9 | 24 | 9 | 9 | 13 | 14 | 13 | 15 |
| udfa | 320 | 271 | 331 | 314 | 316 | 314 | 332 | 306 | 323 | 331 |
| untag | 0 | 201 | 181 | 204 | 190 | 198 | 203 | 191 | 201 | 200 |
| verbal_agreement | 0 | 10 | 8 | 6 | 1 | 1 | 3 | 1 | 2 | 5 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| waive | 824 | 1067 | 1190 | 1242 | 1122 | 1118 | 1165 | 1198 | 1107 | 1181 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 4 |
| Boston Freedom | 63 | 0 (0) | 4 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 3 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 4 |
| Baltimore Harbormasters | 63 | 0 (0) | 5 | 0 | 4 |
| Pittsburgh Forge | 63 | 0 (0) | 3 | 0 | 5 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 4 |
| Miami Sol | 63 | 0 (0) | 6 | 0 | 3 |
| Atlanta Firebirds | 63 | 0 (0) | 4 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 5 | 0 | 2 |
| London Swans | 63 | 0 (0) | 7 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 7 | 0 | 2 |
| Paris Lumière | 63 | 0 (0) | 7 | 0 | 3 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 4 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 5 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 5 |
| Cincinnati Monarchs | 63 | 0 (0) | 0 | 0 | 4 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 5 |
| Denver Prospectors | 63 | 0 (0) | 9 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 4 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 7 |
| Houston Slicks | 63 | 0 (0) | 5 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 3 | 0 | 7 |
| Mexico City Quetzales | 63 | 0 (0) | 5 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 7 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 6 |
| Vancouver Orcas | 63 | 0 (0) | 5 | 0 | 4 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | owner_review |  | Make the playoffs: met; Keep the fans with us: met; Win the championship: met; The owner's condition: win at least 9 games: met -> standing Very high; pitch for facilities money accepted |
| Feb 9 2037 | futures | Tremond Greenwell |  |
| Feb 9 2037 | futures | DeVon Bircher |  |
| Feb 9 2037 | futures | Walter Lockworth |  |
| Feb 9 2037 | futures | Ralph Farnson |  |
| Feb 9 2037 | futures | Alessandro Sutbrook |  |
| Feb 9 2037 | futures | Wallace Farnwood |  |
| Feb 9 2037 | futures | Kenmari Marshberg |  |
| Feb 9 2037 | futures | Ahmad Saxbrook |  |
| Feb 9 2037 | futures | Shanante Highwin |  |
| Feb 9 2037 | futures | Odell Drumell |  |
| Feb 9 2037 | release_ps | Roman Greenley | season over |
| Feb 9 2037 | release_ps | Shanmar Flowers | season over |
| Feb 9 2037 | release_ps | Benoit Moreau | season over |
| Feb 10 2037 | pro_bowl | Rafe Aldwick | DL |
| Feb 10 2037 | pro_bowl | Shaquille Aldbrook | Edge |
| Feb 10 2037 | pro_bowl | Nathan Gladhurst | LS |
| Feb 10 2037 | pro_bowl | Judah Pemcombe | RB |
| Feb 10 2037 | pro_bowl | Quinonte Dalburn | WR |
| Feb 10 2037 | all_league | Rafe Aldwick | DL |
| Feb 10 2037 | all_league | Judah Pemcombe | RB |
| Feb 10 2037 | all_league | Quinonte Dalburn | WR |
| Mar 9 2037 | extension | Quinvonte Cartwell | 4 more years at $33.5M a year |
| Mar 9 2037 | extension | Rafe Aldwick | 2 more years at $50.5M a year |
| Mar 9 2037 | extension | Judah Blackwin | 5 more years at $51.0M a year |
| Mar 9 2037 | extension | Hugo Woodworth | 5 more years at $15.6M a year |
| Mar 9 2037 | extension | Gage Wesell | 4 more years at $11.0M a year |
| Mar 9 2037 | negotiation | DeRick Elmmore | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | extension | Rodney Walton | 3 more years at $9.00M a year |
| Mar 9 2037 | negotiation | Penei Chestercombe | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | negotiation | Leo Shawer | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | tender | Montez Garrcott | erfa: $2170K |
| Mar 9 2037 | tender | Derwin Gallegos | first_round: $15942K |
| Mar 9 2037 | tender | Quinion Sutwell | first_round: $15942K |
| Mar 9 2037 | tender | Kobe Clayley | erfa: $1915K |
| Mar 9 2037 | tender | Carter Easley | erfa: $2040K |
| Mar 9 2037 | tender | Leonard Bridgewood | erfa: $1915K |
| Mar 9 2037 | tender | Kemond Clayward | erfa: $1915K |
| Mar 9 2037 | tender | LaRick Clayberg | erfa: $2170K |
| Mar 9 2037 | tender | Penei Chestercombe | erfa: $1915K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
