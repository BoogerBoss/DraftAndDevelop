# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 87 | 97 | 112 | 109 | 112 | 124 | 106 | 101 | 88 | 125 |
| all_league | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| cash_floor | 0 | 0 | 0 | 0 | 14 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 223 | 167 | 122 | 197 | 156 | 147 | 164 | 169 | 163 | 191 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 591 | 886 | 992 | 1012 | 981 | 995 | 1002 | 979 | 953 | 1040 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| contract_expired | 0 | 264 | 273 | 287 | 280 | 326 | 306 | 298 | 319 | 350 |
| core_extension | 15 | 14 | 21 | 45 | 18 | 18 | 33 | 21 | 15 | 19 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 287 | 244 | 263 | 287 | 283 | 271 | 300 | 307 | 304 | 314 |
| escalator | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 0 |
| extension | 20 | 210 | 158 | 219 | 186 | 152 | 143 | 142 | 148 | 266 |
| futures | 320 | 320 | 320 | 320 | 320 | 317 | 320 | 320 | 320 | 317 |
| hold_in | 2 | 1 | 0 | 0 | 3 | 2 | 4 | 8 | 9 | 12 |
| holdout | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 2 | 1 | 0 | 0 | 4 | 2 | 4 | 8 | 9 | 12 |
| injury | 807 | 773 | 779 | 820 | 839 | 822 | 873 | 826 | 793 | 802 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 89 | 86 | 65 | 79 | 81 | 78 | 84 | 73 | 158 |
| offer_sheet | 0 | 4 | 1 | 3 | 2 | 3 | 4 | 3 | 2 | 2 |
| offer_sheet_matched | 0 | 4 | 1 | 3 | 2 | 2 | 4 | 4 | 2 | 1 |
| pick_traded | 266 | 230 | 220 | 237 | 239 | 234 | 202 | 237 | 245 | 230 |
| poach | 2 | 2 | 4 | 3 | 4 | 4 | 3 | 3 | 1 | 0 |
| position_change | 0 | 1 | 0 | 2 | 4 | 3 | 2 | 2 | 3 | 2 |
| pro_bowl | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 |
| promote | 103 | 107 | 108 | 112 | 102 | 135 | 125 | 113 | 105 | 137 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 564 | 370 | 272 | 264 | 278 | 279 | 272 | 285 | 282 | 255 |
| release_ps | 98 | 101 | 105 | 108 | 118 | 88 | 96 | 108 | 118 | 90 |
| reputation | 7 | 30 | 45 | 12 | 8 | 9 | 12 | 14 | 8 | 14 |
| reserve_did_not_report | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 187 | 206 | 218 | 216 | 219 | 248 | 227 | 208 | 194 | 233 |
| restructure | 6 | 3 | 4 | 1 | 12 | 9 | 14 | 23 | 18 | 26 |
| retire | 3 | 111 | 111 | 117 | 120 | 118 | 113 | 113 | 138 | 131 |
| returns_to_school | 49 | 39 | 44 | 48 | 54 | 42 | 56 | 54 | 42 | 47 |
| sign | 62 | 649 | 582 | 629 | 613 | 662 | 606 | 617 | 609 | 678 |
| sign_ps | 523 | 530 | 537 | 543 | 544 | 544 | 544 | 544 | 544 | 544 |
| tag | 238 | 217 | 215 | 218 | 218 | 213 | 221 | 219 | 213 | 216 |
| tag_broken | 0 | 1 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 |
| tag_franchise | 0 | 9 | 10 | 9 | 12 | 12 | 21 | 17 | 15 | 32 |
| tender | 0 | 78 | 102 | 134 | 213 | 150 | 180 | 182 | 181 | 394 |
| trade | 93 | 74 | 65 | 63 | 69 | 68 | 54 | 61 | 73 | 61 |
| trade_acquire | 144 | 131 | 122 | 112 | 116 | 113 | 92 | 107 | 121 | 99 |
| udfa | 320 | 271 | 330 | 315 | 316 | 314 | 332 | 306 | 322 | 332 |
| untag | 0 | 192 | 186 | 181 | 191 | 180 | 178 | 189 | 181 | 172 |
| verbal_agreement | 0 | 7 | 5 | 5 | 3 | 2 | 1 | 4 | 4 | 5 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 1 | 0 | 0 | 0 | 0 | 1 |
| waive | 814 | 1053 | 1114 | 1209 | 1137 | 1142 | 1166 | 1148 | 1116 | 1231 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 6 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 1 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 2 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 1 | 0 | 1 |
| Baltimore Harbormasters | 61 | 0 (0) | 9 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 2 | 0 | 2 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 5 |
| Miami Sol | 63 | 0 (0) | 4 | 0 | 5 |
| Atlanta Firebirds | 63 | 0 (0) | 2 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 1 | 0 | 3 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 2 |
| London Swans | 63 | 0 (0) | 5 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 4 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 3 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 3 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 7 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 3 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 2 |
| Las Vegas Neon | 62 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 5 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 2 | 0 | 4 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 3 | 0 | 4 |
| Bay Area Fog | 63 | 0 (0) | 3 | 0 | 8 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 2 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 21 2036 | injury | Conrad Highwell | 2 game(s) |
| Dec 21 2036 | waive | Sebastian Elmberg | made room for an IR return |
| Dec 21 2036 | activate | LaMarcus Melberg |  |
| Dec 22 2036 | cleared_waivers | Sebastian Elmberg |  |
| Dec 28 2036 | elevate | Shanrell Drumby |  |
| Dec 28 2036 | elevate | Miles Coker |  |
| Dec 28 2036 | injury | Orlando Warburn | 17 game(s) |
| Dec 28 2036 | injury | Francis Hamton | 4 game(s) |
| Dec 28 2036 | reserve_injured_reserve | Francis Hamton |  |
| Dec 28 2036 | reserve_injured_reserve | Orlando Warburn |  |
| Dec 28 2036 | activate | Tanner Southwell |  |
| Dec 28 2036 | promote | Fredrick Kelburn |  |
| Feb 9 2037 | reputation |  | now known as: trades_veterans |
| Feb 9 2037 | futures | Trequan Hollard |  |
| Feb 9 2037 | futures | Xavier Tate |  |
| Feb 9 2037 | futures | Shanrell Drumby |  |
| Feb 9 2037 | futures | Benoit Gagnon |  |
| Feb 9 2037 | futures | Wallace Farnwood |  |
| Feb 9 2037 | futures | Miles Coker |  |
| Feb 9 2037 | futures | Tyron Rutridge |  |
| Feb 9 2037 | futures | Jamarcus Hayhurst |  |
| Feb 9 2037 | futures | Clifford Wadsley |  |
| Feb 9 2037 | futures | Knox Preshurst |  |
| Feb 9 2037 | release_ps | Fitzgerald Belcher | season over |
| Feb 10 2037 | pro_bowl | Rodney Cartden | CB |
| Feb 10 2037 | pro_bowl | Markell Selwick | LB |
| Feb 10 2037 | all_league | Rodney Cartden | CB |
| Feb 10 2037 | all_league | Markell Selwick | LB |
| Mar 3 2037 | tag_franchise | Jamal Durham | $46.3M for 2037 |
| Mar 9 2037 | negotiation | Kieran Hollins | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | Termar Granlow | won't re-sign: wants to test free agency |
| Mar 9 2037 | negotiation | LaMond Stewart | won't re-sign: cooling-off: signed on Sep 14 2036 |
| Mar 9 2037 | negotiation | Laonte Howard | won't re-sign: cooling-off: signed on Dec 7 2036 |
| Mar 9 2037 | negotiation | Fredrick Kelburn | won't re-sign: cooling-off: signed on Dec 28 2036 |
| Mar 9 2037 | tender | Walker Eastland | original_round: $7100K |
| Mar 9 2037 | tender | Curt Melwell | erfa: $1500K |
| Mar 9 2037 | tender | Marvon Hollcott | erfa: $1640K |
| Mar 9 2037 | tender | Truman Coleburn | erfa: $1640K |
| Mar 9 2037 | tender | Fredrick Kelburn | erfa: $1500K |
| Mar 9 2037 | tender | Rex Lamcombe | erfa: $1640K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
