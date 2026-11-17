# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 108 | 109 | 131 | 131 | 133 | 143 | 114 | 123 | 104 | 132 |
| all_league | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| camp_injury | 94 | 83 | 79 | 91 | 79 | 82 | 84 | 89 | 96 | 79 |
| cash_floor | 0 | 0 | 0 | 0 | 14 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 187 | 174 | 181 | 191 | 201 | 177 | 193 | 148 | 208 | 225 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 594 | 876 | 980 | 999 | 983 | 1008 | 986 | 955 | 996 | 987 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| contract_expired | 0 | 265 | 267 | 277 | 313 | 367 | 344 | 337 | 372 | 414 |
| core_extension | 15 | 18 | 27 | 46 | 25 | 20 | 23 | 18 | 17 | 22 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 | 36 |
| elevate | 310 | 310 | 299 | 277 | 304 | 307 | 337 | 317 | 337 | 297 |
| escalator | 0 | 0 | 0 | 1 | 2 | 0 | 1 | 0 | 0 | 0 |
| extension | 20 | 205 | 169 | 178 | 176 | 141 | 109 | 116 | 139 | 271 |
| futures | 319 | 320 | 319 | 319 | 319 | 318 | 320 | 320 | 318 | 315 |
| hold_in | 2 | 1 | 0 | 1 | 4 | 2 | 6 | 10 | 9 | 12 |
| holdout | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| holdout_over | 2 | 1 | 1 | 1 | 4 | 2 | 6 | 10 | 9 | 12 |
| injury | 807 | 788 | 797 | 828 | 863 | 835 | 864 | 814 | 784 | 800 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 95 | 80 | 70 | 78 | 81 | 90 | 65 | 71 | 152 |
| offer_sheet | 0 | 3 | 1 | 2 | 5 | 2 | 2 | 3 | 4 | 1 |
| offer_sheet_matched | 0 | 3 | 1 | 2 | 5 | 2 | 2 | 3 | 4 | 1 |
| pick_traded | 274 | 265 | 251 | 250 | 241 | 232 | 218 | 209 | 232 | 238 |
| poach | 3 | 2 | 4 | 2 | 3 | 4 | 5 | 1 | 4 | 3 |
| position_change | 0 | 2 | 3 | 2 | 1 | 2 | 1 | 1 | 3 | 2 |
| practice_injury | 64 | 77 | 80 | 66 | 60 | 50 | 51 | 66 | 66 | 64 |
| pro_bowl | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 |
| promote | 103 | 122 | 104 | 118 | 117 | 117 | 118 | 116 | 114 | 135 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 546 | 374 | 277 | 262 | 287 | 254 | 305 | 291 | 262 | 292 |
| release_ps | 95 | 86 | 108 | 104 | 105 | 105 | 101 | 107 | 105 | 88 |
| reputation | 8 | 27 | 69 | 14 | 11 | 17 | 15 | 20 | 12 | 11 |
| reserve_did_not_report | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| reserve_injured_reserve | 226 | 240 | 249 | 255 | 254 | 276 | 237 | 247 | 227 | 262 |
| restructure | 7 | 2 | 7 | 7 | 20 | 28 | 30 | 29 | 33 | 32 |
| retire | 0 | 108 | 104 | 98 | 123 | 97 | 127 | 118 | 135 | 147 |
| returns_to_school | 49 | 38 | 43 | 48 | 55 | 42 | 55 | 53 | 42 | 45 |
| sign | 64 | 625 | 559 | 582 | 642 | 694 | 663 | 656 | 684 | 729 |
| sign_ps | 520 | 530 | 535 | 543 | 544 | 544 | 544 | 544 | 541 | 541 |
| tag | 238 | 221 | 218 | 221 | 219 | 217 | 219 | 221 | 223 | 222 |
| tag_broken | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| tag_franchise | 0 | 7 | 10 | 15 | 15 | 15 | 19 | 20 | 17 | 48 |
| tender | 0 | 87 | 129 | 159 | 243 | 160 | 205 | 188 | 219 | 424 |
| trade | 99 | 89 | 69 | 66 | 64 | 63 | 65 | 59 | 68 | 62 |
| trade_acquire | 161 | 151 | 123 | 113 | 113 | 103 | 109 | 91 | 107 | 102 |
| udfa | 320 | 271 | 331 | 315 | 315 | 313 | 333 | 307 | 322 | 331 |
| untag | 0 | 196 | 178 | 179 | 189 | 177 | 191 | 188 | 191 | 186 |
| verbal_agreement | 0 | 8 | 5 | 1 | 1 | 0 | 1 | 1 | 0 | 2 |
| verbal_fell_through | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| waive | 781 | 1050 | 1161 | 1190 | 1184 | 1185 | 1179 | 1103 | 1204 | 1212 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 2 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 2 | 0 | 5 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 1 | 0 | 1 |
| Baltimore Harbormasters | 63 | 0 (0) | 10 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 2 | 0 | 2 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 5 |
| Miami Sol | 62 | 0 (0) | 4 | 0 | 7 |
| Atlanta Firebirds | 63 | 0 (0) | 3 | 0 | 3 |
| Carolina Charm | 63 | 0 (0) | 2 | 0 | 4 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 3 |
| London Swans | 63 | 0 (0) | 6 | 0 | 3 |
| Munich Monks | 60 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 6 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 6 | 0 | 5 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 5 | 0 | 4 |
| Minneapolis Pines | 63 | 0 (0) | 2 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 4 | 0 | 2 |
| Kansas City Twisters | 63 | 0 (0) | 4 | 0 | 7 |
| St. Louis Archers | 63 | 0 (0) | 7 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 3 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 6 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 7 |
| New Orleans Bayou | 63 | 0 (0) | 2 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 4 |
| Bay Area Fog | 62 | 0 (0) | 6 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 6 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 14 2036 | injury | Clay Greyridge | 6 game(s) |
| Dec 14 2036 | injury | Kaden Thornfield | 1 game(s) |
| Dec 14 2036 | reserve_injured_reserve | Clay Greyridge |  |
| Dec 14 2036 | activate | Zach Greyell |  |
| Dec 21 2036 | elevate | Trequan Hollard |  |
| Dec 21 2036 | injury | Sebastian Elmberg | 2 game(s) |
| Dec 21 2036 | waive | Sebastian Elmberg | made room for an IR return |
| Dec 21 2036 | activate | Keenan Cardenas |  |
| Dec 22 2036 | cleared_waivers | Sebastian Elmberg |  |
| Dec 28 2036 | elevate | Trequan Hollard |  |
| Dec 28 2036 | injury | Daniel Okonkwo | 17 game(s) |
| Dec 28 2036 | injury | Raonte Westward | 4 game(s) |
| Dec 28 2036 | reserve_injured_reserve | Raonte Westward |  |
| Dec 28 2036 | reserve_injured_reserve | Daniel Okonkwo |  |
| Dec 28 2036 | activate | Cristian Carrley |  |
| Dec 28 2036 | promote | Trequan Hollard |  |
| Feb 9 2037 | reputation |  | now known as: cuts_injured |
| Feb 9 2037 | futures | Oakley Russell |  |
| Feb 9 2037 | futures | Shanion Granwin |  |
| Feb 9 2037 | futures | Taulia Preser |  |
| Feb 9 2037 | futures | Walter Lockworth |  |
| Feb 9 2037 | futures | Tavon McKnight |  |
| Feb 9 2037 | futures | Tyron Rutridge |  |
| Feb 9 2037 | futures | Montez Sandsley |  |
| Feb 9 2037 | futures | Whit Dunbrook |  |
| Feb 9 2037 | futures | Stacy Newwood |  |
| Feb 9 2037 | futures | Bradley Fairdale |  |
| Feb 10 2037 | pro_bowl | Sergio Belcombe | CB |
| Feb 10 2037 | pro_bowl | Lamarr Fairburn | DL |
| Feb 10 2037 | pro_bowl | Quinrick Elmdale | TE |
| Feb 10 2037 | all_league | Lamarr Fairburn | DL |
| Mar 3 2037 | tag_franchise | Quinrick Elmdale | $26.1M for 2037 |
| Mar 9 2037 | extension | Sergio Belcombe | 2 more years at $24.6M a year |
| Mar 9 2037 | negotiation | Odell Drumell | won't re-sign: cooling-off: signed on Oct 26 2036 |
| Mar 9 2037 | negotiation | Javion Belland | won't re-sign: cooling-off: signed on Nov 9 2036 |
| Mar 9 2037 | tender | Quinsean Chesterton | first_round: $15667K |
| Mar 9 2037 | tender | Javion Belland | erfa: $1570K |
| Mar 9 2037 | tender | Odell Drumell | erfa: $1500K |
| Mar 9 2037 | tender | Rex Lamcombe | erfa: $1640K |
| Mar 9 2037 | tender | Trequan Hollard | erfa: $1570K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
