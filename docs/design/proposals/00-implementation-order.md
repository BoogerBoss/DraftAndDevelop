# Design backlog — groups and implementation order

_Written 2026-11-18 after progression (#1) was approved; Why? review moved first (Rob, same day). Numbers are the backlog numbers in 00-systems.md
"Design backlog". Each item has its own proposal in this folder (`NN-name.md`) for Rob's review; nothing in
them is current until Rob approves it._

The order follows dependencies: what the approved progression model (progression.md) needs first, then the
player model it reads, then the systems that sit on top. Items in one group are designed together because they
share data or would contradict each other if designed apart.

| # | Group | Items | Why here |
|---|---|---|---|
| **1** | **Why? review and adjustment** | #30 Why? scope | Rob 2026-11-18: first. Settles how much every explained number reveals before more screens and systems add new numbers to it. |
| **2** | **Practice, health and wear** | #22 practice types, schedule and participation · #32 rust, fatigue and wear · #33 injury impact on ratings and potential · #28 practice-report accuracy as a duty · #19 joint practices · #31 randomness | Progression's weekly step can't be built without the practice types' training lists, participation, wear, injury losses and the practice grade's noise. Joint practices are one more practice type. Randomness was held by the sim session pending a definition. |
| **3** | **Player model foundations** | #26 proficiency per position or per role · #27 align personality and hidden traits · #3 scheme knowledge for players · #4 tendencies coaching can shift | Progression's game growth trains "the ratings his role uses" (#26); practice grade reads personality and scheme understanding (#27, #3). Tendencies change through coaching, which needs the same per-rating machinery. |
| **4** | **Draft classes, prospects and fog** | #2 draft class and prospect rework · #21 draft soak · #25 when a rating becomes exact | Generates the profiles and curves progression defined; busts come from scouting misses, so fog and exactness belong here; the draft soak proves it. |
| **5** | **Information display** | #24 one wording standard | Before more screens are specified, settle which scales show numbers or words and the word ladders (several later items show new data). |
| **6** | **AI judgement and the market** | #9 AI valuation rules · #10 league moves and news · #11 succession planner · #12 saved depth charts | AI GMs must value players by the new potentials and curves (#9); their moves then generate news (#10). The planner and depth charts read the same projections. |
| **7** | **Locker room** | #5 player relationships and memory · #6 locker-room upside and escalation · #7 promises with conditions · #8 mentoring | Share people, events and the storyteller; mentoring is a relationship and feeds progression's mentor multiplier. |
| **8** | **Staff and your career** | #13 staff loop · #14 analytics department · #16 your career after a firing | All about people in the building and the job market; analytics adds a staff role. |
| **9** | **Owner and business** | #15 owner model · #29 sponsors | Sponsors were placed beside the owner model; both live in the business layer. |
| **10** | **League over time and setup** | #17 cap changes · #18 changes between seasons · #23 league identity (rebrand, create your own team) | The league calendar, committee and setup; long-save variety. |
| **11** | **Long-run testing** | #20 enhanced soak test | Adds checks for the systems above; the management session builds it alongside each group as they land. |

**Parked:** fantasy-draft league start (long-term nice to have).
