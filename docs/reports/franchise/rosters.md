# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 156 | 152 | 154 | 150 | 156 | 146 | 158 | 153 | 129 | 143 |
| all_league | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 | 19 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 5 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 215 | 155 | 162 | 189 | 179 | 189 | 160 | 169 | 171 | 163 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 628 | 878 | 957 | 996 | 987 | 948 | 956 | 982 | 970 | 960 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 30 | 32 |
| contract_expired | 0 | 281 | 272 | 286 | 312 | 380 | 380 | 391 | 431 | 430 |
| core_extension | 14 | 15 | 24 | 38 | 17 | 15 | 19 | 17 | 18 | 14 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 282 | 269 | 273 | 286 | 308 | 297 | 321 | 270 | 310 | 315 |
| escalator | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 2 | 0 |
| extension | 15 | 217 | 164 | 168 | 152 | 157 | 120 | 157 | 159 | 277 |
| facility_decline | 0 | 0 | 0 | 26 | 16 | 0 | 19 | 11 | 0 | 2 |
| front_load | 18 | 91 | 105 | 87 | 30 | 24 | 7 | 12 | 17 | 12 |
| futures | 316 | 320 | 318 | 311 | 317 | 317 | 319 | 318 | 317 | 319 |
| hold_in | 3 | 2 | 1 | 1 | 6 | 8 | 8 | 12 | 7 | 9 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 3 | 2 | 1 | 1 | 7 | 8 | 8 | 12 | 7 | 9 |
| injury | 807 | 785 | 789 | 818 | 847 | 822 | 849 | 823 | 788 | 795 |
| injury_aggravated | 12 | 12 | 13 | 22 | 8 | 10 | 9 | 14 | 18 | 14 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 102 | 85 | 87 | 81 | 86 | 89 | 95 | 105 | 175 |
| offer_sheet | 0 | 2 | 1 | 2 | 8 | 2 | 3 | 4 | 3 | 2 |
| offer_sheet_matched | 0 | 2 | 1 | 2 | 5 | 2 | 3 | 4 | 3 | 1 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| pick_traded | 255 | 253 | 213 | 237 | 245 | 194 | 200 | 218 | 231 | 255 |
| poach | 3 | 2 | 2 | 2 | 6 | 5 | 3 | 6 | 4 | 3 |
| position_change | 0 | 1 | 2 | 1 | 0 | 0 | 0 | 1 | 0 | 2 |
| practice_injury | 64 | 73 | 74 | 63 | 57 | 51 | 50 | 67 | 66 | 63 |
| pro_bowl | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 | 70 |
| promote | 130 | 118 | 127 | 136 | 135 | 109 | 137 | 145 | 127 | 118 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 558 | 385 | 308 | 271 | 300 | 287 | 285 | 273 | 282 | 294 |
| release_ps | 74 | 90 | 88 | 90 | 86 | 113 | 85 | 75 | 96 | 104 |
| report_fine | 7 | 13 | 11 | 21 | 14 | 11 | 16 | 13 | 14 | 12 |
| report_reaction | 98 | 89 | 100 | 101 | 103 | 92 | 77 | 97 | 99 | 86 |
| reputation | 5 | 38 | 62 | 23 | 23 | 18 | 16 | 18 | 17 | 15 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 297 | 278 | 291 | 310 | 282 | 285 | 310 | 322 | 264 | 296 |
| restructure | 9 | 5 | 25 | 29 | 54 | 48 | 24 | 33 | 32 | 32 |
| retire | 1 | 117 | 110 | 112 | 128 | 112 | 118 | 131 | 152 | 145 |
| returns_to_school | 49 | 38 | 44 | 48 | 54 | 42 | 55 | 54 | 42 | 46 |
| sign | 106 | 636 | 578 | 613 | 618 | 667 | 654 | 732 | 698 | 751 |
| sign_ps | 523 | 530 | 535 | 539 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 240 | 215 | 220 | 221 | 220 | 221 | 218 | 221 | 219 | 222 |
| tag_broken | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 1 | 1 |
| tag_franchise | 0 | 14 | 19 | 15 | 14 | 19 | 16 | 13 | 17 | 22 |
| tender | 0 | 95 | 125 | 183 | 296 | 190 | 211 | 228 | 251 | 471 |
| trade | 82 | 86 | 58 | 68 | 70 | 54 | 63 | 68 | 65 | 77 |
| trade_acquire | 137 | 144 | 94 | 117 | 110 | 86 | 98 | 103 | 101 | 121 |
| udfa | 320 | 271 | 331 | 314 | 316 | 314 | 332 | 307 | 321 | 332 |
| untag | 0 | 204 | 188 | 194 | 192 | 182 | 187 | 186 | 194 | 180 |
| verbal_agreement | 0 | 11 | 4 | 2 | 0 | 3 | 2 | 3 | 3 | 0 |
| waive | 843 | 1033 | 1119 | 1185 | 1166 | 1137 | 1116 | 1151 | 1141 | 1123 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 6 | 0 | 4 |
| Boston Freedom | 63 | 0 (0) | 5 | 0 | 4 |
| Philadelphia Founders | 63 | 0 (0) | 3 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 3 | 0 | 4 |
| DC Statesmen | 63 | 0 (0) | 3 | 0 | 3 |
| Baltimore Harbormasters | 62 | 0 (0) | 9 | 0 | 5 |
| Pittsburgh Forge | 63 | 0 (0) | 5 | 0 | 6 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 3 |
| Miami Sol | 63 | 0 (0) | 5 | 0 | 6 |
| Atlanta Firebirds | 63 | 0 (0) | 5 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 5 | 0 | 2 |
| London Swans | 63 | 0 (0) | 9 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 3 | 0 | 4 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 4 |
| Madrid Imperials | 63 | 0 (0) | 5 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 4 | 0 | 5 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 3 | 0 | 7 |
| Cincinnati Monarchs | 63 | 0 (0) | 1 | 0 | 7 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 2 |
| St. Louis Archers | 63 | 0 (0) | 3 | 0 | 5 |
| Denver Prospectors | 63 | 0 (0) | 9 | 0 | 4 |
| Las Vegas Neon | 63 | 0 (0) | 8 | 0 | 3 |
| Dallas Wranglers | 63 | 0 (0) | 5 | 0 | 8 |
| Houston Slicks | 63 | 0 (0) | 4 | 0 | 6 |
| New Orleans Bayou | 63 | 0 (0) | 4 | 0 | 6 |
| Mexico City Quetzales | 63 | 0 (0) | 6 | 0 | 5 |
| Los Angeles Comets | 63 | 0 (0) | 6 | 0 | 8 |
| Bay Area Fog | 63 | 0 (0) | 4 | 0 | 4 |
| Seattle Evergreens | 63 | 0 (0) | 8 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 2 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Feb 9 2037 | reputation |  | now known as: cuts_injured |
| Feb 9 2037 | reputation |  | now known as: plays_rookies |
| Feb 9 2037 | futures | Brooks Downs |  |
| Feb 9 2037 | futures | Trent Velez |  |
| Feb 9 2037 | futures | Max Barkham |  |
| Feb 9 2037 | futures | Dayvon Kirker |  |
| Feb 9 2037 | futures | Nico Birchings |  |
| Feb 9 2037 | futures | Trejuan Birchard |  |
| Feb 9 2037 | futures | Devaughn Presdale |  |
| Feb 9 2037 | futures | Kent Selward |  |
| Feb 9 2037 | futures | Fredrick Kelburn |  |
| Feb 9 2037 | futures | Keshawn Walwin |  |
| Feb 9 2037 | release_ps | Keion Blaylock | season over |
| Feb 9 2037 | release_ps | Oliver McGrath | season over |
| Feb 10 2037 | pro_bowl | Thatcher Pemward | DL |
| Feb 10 2037 | pro_bowl | LaMari Diaz | Edge |
| Feb 10 2037 | pro_bowl | Ravin Fairmont | QB |
| Feb 10 2037 | pro_bowl | Elvis Penmore | RB |
| Mar 9 2037 | extension | Rob Warman | 3 more years at $13.8M a year |
| Mar 9 2037 | negotiation | Chidi Hayard | won't re-sign: cooling-off: signed on Oct 12 2036 |
| Mar 9 2037 | extension | Jaymarcus Ralell | 5 more years at $2.20M a year |
| Mar 9 2037 | negotiation | Chase Holings | won't re-sign: wants to test free agency |
| Mar 9 2037 | extension | Robert Darberg | 3 more years at $5.60M a year |
| Mar 9 2037 | extension | Ernest Leawell | 2 more years at $4.80M a year |
| Mar 9 2037 | extension | Clinton Williams | 5 more years at $5.30M a year |
| Mar 9 2037 | extension | Darvin Wilmont | 2 more years at $7.50M a year |
| Mar 9 2037 | negotiation | Shanante Highwin | won't re-sign: cooling-off: signed on Dec 14 2036 |
| Mar 9 2037 | negotiation | Malcolm Hollman | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | negotiation | LaMarcus Bramham | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | negotiation | Shannon Whitwell | won't re-sign: cooling-off: signed on Sep 21 2036 |
| Mar 9 2037 | tender | Lucas Clay | original_round: $7100K |
| Mar 9 2037 | tender | Shanante Highwin | erfa: $2130K |
| Mar 9 2037 | tender | Braxton Camford | erfa: $2130K |
| Mar 9 2037 | tender | Jamond Radcott | erfa: $1880K |
| Mar 9 2037 | tender | Shannon Whitwell | erfa: $2130K |
| Mar 9 2037 | tender | Marrius Rockwell | erfa: $1880K |
| Mar 9 2037 | tender | Jamie Graham | erfa: $2130K |
| Mar 9 2037 | tender | Trejuan Vincent | erfa: $2130K |
| Mar 9 2037 | tender | Malcolm Hollman | erfa: $2005K |
| Mar 9 2037 | tender | LaMarcus Bramham | erfa: $1880K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
