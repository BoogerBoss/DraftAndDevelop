# Roster rules and moves

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_Topic 3 A (MG16). Every simulated day the league is checked: roster sizes for the phase (90 in the offseason, 53 after the cut-down), practice squads (16 + 1 international, at most 6 veterans, 4 protected), elevations (2 a game, 3 a season each), IR returns (8 + 2 in the playoffs, 2 per player), and no player in two places. Placeholder injuries and a placeholder draft stand in until the health model (MG26) and the real draft (MG19)._

## Transactions by kind

| Kind | 2027 | 2028 | 2029 | 2030 | 2031 | 2032 | 2033 | 2034 | 2035 | 2036 |
|---|---|---|---|---|---|---|---|---|---|---|
| activate | 89 | 101 | 112 | 115 | 112 | 125 | 109 | 105 | 98 | 118 |
| all_league | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 | 24 |
| cash_floor | 0 | 0 | 0 | 0 | 11 | 0 | 0 | 0 | 0 | 0 |
| champion | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| claim | 163 | 122 | 117 | 144 | 118 | 106 | 162 | 130 | 122 | 122 |
| class | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| cleared_waivers | 540 | 716 | 891 | 911 | 930 | 940 | 925 | 988 | 974 | 998 |
| comp_pick | 0 | 0 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| contract_expired | 0 | 267 | 277 | 350 | 376 | 433 | 435 | 500 | 504 | 548 |
| draft | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 | 256 |
| draft_trade | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 | 26 |
| elevate | 256 | 236 | 268 | 288 | 278 | 333 | 306 | 279 | 296 | 254 |
| extension | 0 | 138 | 141 | 142 | 125 | 118 | 112 | 103 | 109 | 218 |
| futures | 320 | 318 | 320 | 320 | 320 | 320 | 320 | 320 | 320 | 319 |
| hold_in | 2 | 4 | 1 | 3 | 3 | 2 | 5 | 8 | 6 | 8 |
| holdout | 2 | 3 | 3 | 3 | 2 | 4 | 5 | 6 | 7 | 4 |
| holdout_over | 4 | 7 | 4 | 6 | 5 | 6 | 10 | 14 | 13 | 12 |
| injury | 807 | 783 | 786 | 813 | 851 | 818 | 860 | 810 | 791 | 796 |
| league_year | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| negotiation | 0 | 91 | 87 | 72 | 63 | 64 | 54 | 52 | 64 | 96 |
| offer_sheet | 0 | 8 | 4 | 4 | 9 | 3 | 9 | 3 | 5 | 3 |
| offer_sheet_matched | 0 | 8 | 4 | 4 | 7 | 2 | 8 | 4 | 5 | 2 |
| offer_sheet_not_matched | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 |
| pick_traded | 107 | 112 | 118 | 116 | 121 | 114 | 106 | 110 | 146 | 131 |
| poach | 4 | 3 | 2 | 5 | 0 | 1 | 4 | 3 | 1 | 2 |
| position_change | 0 | 0 | 3 | 1 | 2 | 0 | 0 | 1 | 3 | 4 |
| pro_bowl | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 | 84 |
| promote | 108 | 113 | 110 | 96 | 100 | 112 | 114 | 102 | 96 | 115 |
| protect | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 | 32 |
| release | 425 | 381 | 373 | 359 | 330 | 322 | 323 | 269 | 286 | 276 |
| release_ps | 91 | 92 | 102 | 113 | 114 | 108 | 102 | 118 | 127 | 105 |
| reputation | 1 | 11 | 51 | 10 | 8 | 12 | 13 | 3 | 9 | 1 |
| reserve_did_not_report | 2 | 3 | 3 | 3 | 2 | 4 | 5 | 6 | 7 | 4 |
| reserve_injured_reserve | 188 | 211 | 214 | 211 | 220 | 242 | 218 | 206 | 198 | 228 |
| restructure | 2 | 13 | 22 | 53 | 67 | 59 | 68 | 40 | 37 | 35 |
| retire | 0 | 56 | 64 | 60 | 74 | 73 | 78 | 89 | 76 | 86 |
| returns_to_school | 49 | 38 | 43 | 49 | 55 | 40 | 54 | 51 | 43 | 48 |
| sign | 58 | 661 | 772 | 872 | 925 | 968 | 907 | 1054 | 1036 | 1086 |
| sign_ps | 523 | 526 | 534 | 534 | 534 | 541 | 540 | 543 | 544 | 541 |
| tag | 244 | 212 | 215 | 197 | 190 | 196 | 194 | 195 | 194 | 201 |
| tag_franchise | 0 | 6 | 12 | 15 | 17 | 25 | 19 | 20 | 16 | 30 |
| tender | 0 | 174 | 219 | 201 | 290 | 177 | 215 | 187 | 231 | 429 |
| trade | 11 | 14 | 14 | 8 | 10 | 8 | 7 | 10 | 21 | 16 |
| trade_acquire | 11 | 14 | 14 | 8 | 10 | 8 | 7 | 10 | 21 | 16 |
| udfa | 128 | 79 | 139 | 123 | 122 | 122 | 143 | 114 | 131 | 136 |
| untag | 0 | 210 | 194 | 198 | 180 | 177 | 181 | 172 | 175 | 166 |
| verbal_agreement | 0 | 8 | 4 | 5 | 0 | 4 | 2 | 2 | 0 | 3 |
| waive | 703 | 838 | 1008 | 1055 | 1048 | 1046 | 1087 | 1118 | 1096 | 1120 |

## Rosters now

| Team | Active | Practice squad (protected) | IR | Other reserve | IR returns used |
|---|---|---|---|---|---|
| New York Skyline | 63 | 0 (0) | 8 | 0 | 5 |
| Boston Freedom | 63 | 0 (0) | 1 | 0 | 2 |
| Philadelphia Founders | 63 | 0 (0) | 1 | 0 | 6 |
| Toronto Voyageurs | 63 | 0 (0) | 1 | 0 | 2 |
| DC Statesmen | 63 | 0 (0) | 2 | 0 | 0 |
| Baltimore Harbormasters | 62 | 0 (0) | 9 | 0 | 2 |
| Pittsburgh Forge | 63 | 0 (0) | 2 | 0 | 1 |
| Cleveland Iron | 63 | 0 (0) | 3 | 0 | 4 |
| Miami Sol | 63 | 0 (0) | 5 | 0 | 4 |
| Atlanta Firebirds | 63 | 0 (0) | 2 | 0 | 2 |
| Carolina Charm | 63 | 0 (0) | 3 | 0 | 2 |
| Nashville Troubadours | 63 | 0 (0) | 2 | 0 | 2 |
| London Swans | 63 | 0 (0) | 4 | 0 | 3 |
| Munich Monks | 63 | 0 (0) | 4 | 0 | 8 |
| Paris Lumière | 63 | 0 (0) | 4 | 0 | 8 |
| Madrid Imperials | 63 | 0 (0) | 4 | 0 | 4 |
| Chicago Blizzard | 63 | 0 (0) | 2 | 0 | 3 |
| Detroit Chrome | 63 | 0 (0) | 4 | 0 | 2 |
| Minneapolis Pines | 63 | 0 (0) | 1 | 0 | 2 |
| Cincinnati Monarchs | 63 | 0 (0) | 3 | 0 | 3 |
| Kansas City Twisters | 63 | 0 (0) | 3 | 0 | 6 |
| St. Louis Archers | 63 | 0 (0) | 5 | 0 | 2 |
| Denver Prospectors | 63 | 0 (0) | 4 | 0 | 1 |
| Las Vegas Neon | 63 | 0 (0) | 5 | 0 | 5 |
| Dallas Wranglers | 63 | 0 (0) | 3 | 0 | 5 |
| Houston Slicks | 63 | 0 (0) | 7 | 0 | 4 |
| New Orleans Bayou | 63 | 0 (0) | 1 | 0 | 5 |
| Mexico City Quetzales | 63 | 0 (0) | 3 | 0 | 4 |
| Los Angeles Comets | 63 | 0 (0) | 4 | 0 | 3 |
| Bay Area Fog | 63 | 0 (0) | 5 | 0 | 6 |
| Seattle Evergreens | 63 | 0 (0) | 5 | 0 | 3 |
| Vancouver Orcas | 63 | 0 (0) | 4 | 0 | 3 |

## Sample: the last 40 moves of the New York Skyline

| Date | Move | Player | Detail |
|---|---|---|---|
| Dec 28 2036 | elevate | Alfred Everward |  |
| Dec 28 2036 | elevate | Shanante Highwin |  |
| Dec 28 2036 | injury | Emmett Hatherridge | 17 game(s) |
| Dec 28 2036 | injury | Gil Gladland | 4 game(s) |
| Dec 28 2036 | reserve_injured_reserve | Gil Gladland |  |
| Dec 28 2036 | reserve_injured_reserve | Emmett Hatherridge |  |
| Dec 28 2036 | activate | Cedric Gladwood |  |
| Dec 28 2036 | promote | Shanante Highwin |  |
| Feb 9 2037 | futures | Mareon Deanton |  |
| Feb 9 2037 | futures | Gage Barkwood |  |
| Feb 9 2037 | futures | Allen Radden |  |
| Feb 9 2037 | futures | Raekwon Vincent |  |
| Feb 9 2037 | futures | Abel Carrward |  |
| Feb 9 2037 | futures | Micah Deanby |  |
| Feb 9 2037 | futures | Garrett Gladell |  |
| Feb 9 2037 | futures | Tunde Mbeki |  |
| Feb 9 2037 | futures | Alfred Everward |  |
| Feb 9 2037 | futures | Quentin Rios |  |
| Feb 9 2037 | release_ps | Gilbert Dorridge | season over |
| Feb 10 2037 | pro_bowl | Mario Brookcombe | CB |
| Feb 10 2037 | pro_bowl | Ed Blackward | DL |
| Feb 10 2037 | pro_bowl | Markell Selwick | LB |
| Feb 10 2037 | pro_bowl | Stefan Clayford | P |
| Feb 10 2037 | all_league | Markell Selwick | LB |
| Feb 10 2037 | all_league | Stefan Clayford | P |
| Mar 9 2037 | extension | Jarick Dean | 2 more years at $24.0M a year |
| Mar 9 2037 | extension | Jonas Saxer | 3 more years at $4.00M a year |
| Mar 9 2037 | negotiation | Marandre Thackford | won't re-sign: cooling-off: signed on Oct 19 2036 |
| Mar 9 2037 | tender | Buck Ralland | erfa: $1640K |
| Mar 9 2037 | tender | Justin Pickstone | erfa: $1640K |
| Mar 9 2037 | tender | Denzel Greenwin | original_round: $7100K |
| Mar 9 2037 | tender | Jameson Pinecott | erfa: $1500K |
| Mar 9 2037 | tender | Travis Hatherstone | first_round: $15667K |
| Mar 9 2037 | tender | Duncan Fenwood | second_round: $11227K |
| Mar 9 2037 | tender | Shanante Highwin | erfa: $1640K |
| Mar 9 2037 | tender | Marmar Garrer | first_round: $15667K |
| Mar 9 2037 | tender | Ari Greenwood | original_round: $7100K |
| Mar 9 2037 | tender | Kofi Bouchard | erfa: $1640K |
| Mar 9 2037 | tender | Darmarcus Sandell | erfa: $1640K |
| Mar 9 2037 | tender | Marandre Thackford | erfa: $1500K |

The full log is in the viewer (**Roster moves** tab) and `json/franchise.json`.
