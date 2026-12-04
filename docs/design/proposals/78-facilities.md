# #78 Facilities — proposal

_Status: **approved 2026-11-26** (Rob: "Yes approved"). Body updated to the answers 2026-12-03 (proposal review). Group 9, after #49 (approved), which pays for it. Every
number is a placeholder to tune._

## What exists today
- **Design (06 U5, 00 §14):** five facilities at levels 1–5; any level bought directly at a steeply rising cost; about
  a season to build; they decline without reinvestment.
- **Code (`health.cpp`, `data/facilities/facilities.json`):** five types with one effect each:
  | Type | Effect today |
  |---|---|
  | Training | development coaching ±0.04–0.06 |
  | Medical and rehab | treatment chance ±0.04–0.06 |
  | Film and analytics | install speed and report bands ×0.9–1.12 |
  | Strength and conditioning | lifting wear ×1.2–0.6 |
  | Amenities | free-agent pull ±0.03, **and also** family and corporate fan satisfaction and suite demand (`business.cpp`) |
  - Cost = 12 × level^1.6 ($M) for the step; 10 weeks per level; upkeep 1.5 × level a year keeps condition up,
    without it condition falls 0.25 a year and at 0 the level drops.
  - The AI upgrades its weakest facility when the budget covers it, or asks the owner when it covers half.
- **#49 (approved):** Facilities is one of your three budget areas; projects are paid over the build; upkeep is
  committed money; sponsor C1 discounts a large project, C10 moves camp.
- **#78's backlog scope** listed about 14 candidate facilities.

**Gaps:** "Amenities" mixes two jobs (players and fans); nothing is shown as words; no rule for what a build disrupts;
upkeep, aging and renovation are one mechanism you never see; no ranking anyone notices; the stadium has no owner.

## Principles
1. **Few facilities, one clear job each, no overlap.** Every one must change something you can feel.
2. **Words on screen, numbers underneath** (#24).
3. **Small, stacking effects with diminishing returns:** no facility is a must-max, none a dead spend.
4. **Money from #49's Facilities area only.** A brand-new stadium also needs the owner and the city.

## The design

### F1. Groups with sub-facilities (Rob 2026-11-26)
Each group shows one word (the mix of its parts); each **sub-facility** has its own word, projects and upkeep.

**Stadium**
| Sub-facility | Its job |
|---|---|
| **Seating capacity** | Number of general seats: ticket revenue and home atmosphere (more seats are harder to fill) |
| **Seat quality** | Comfort of the general seats: satisfaction of all general-seat fans, and the ticket price they'll accept |
| **Club seating** | Premium seats: corporate fans and premium revenue |
| **Luxury boxes** | Suites: corporate revenue (a quieter crowd, as today) |
| **Loge boxes** | Small 4–8 seat boxes between club seats and suites: small-business corporate fans, premium revenue |
| **Video board** | Casual-fan growth |
| **Stadium audio** | A small home-atmosphere lift |
| **Concessions** | Concession revenue, family-fan satisfaction |
| **Restrooms** | Family and casual fan satisfaction |
| **Parking** | Tailgating: hardcore-fan satisfaction, and parking revenue |
| **Family zone** | Kids' areas: family-fan growth |
| **Team store** | Merchandise revenue and core-fan growth |
| **Season-ticket lounge** | Core-fan retention (season tickets: backlog #105) |
| **Party deck** | Social standing areas: casual-fan growth |
| **Fan plaza** | Pregame entertainment outside the gates: casual and family fans |
| **Hall of fame** | The club's museum: hardcore and core fan loyalty, tied to league history |
| **Stadium tech** | Wi-Fi, screens in seats, the team app: casual and international fan satisfaction |

- **The field is a league standard:** every team plays on the same surface quality; not a project.
- **Roofs are out:** each stadium's roof stays as it is in the league data.

**Training facilities**
| Sub-facility | Its job |
|---|---|
| **Practice field** | Practice quality and player development; indoor and outdoor by default (no weather rule) |
| **Medical centre** | Injury recovery and treatment |
| **Weight room** | Lifting wear and physical growth |
| **Recovery suite** | Physios, cold rooms, saunas, massage: fatigue recovery between games |
| **Team rooms** | Film and meeting rooms: game prep, install speed, the fog (#14) |
| **Sports science lab** | Load monitoring: lower injury odds (prevention; the medical centre treats) |
| **VR room** | Mental growth: anticipation, play recognition, pre-snap |
| **Training-camp site** | Camp quality, family fans at camp (sponsor C10) |

**Player amenities**
| Sub-facility | Its job |
|---|---|
| **Locker room** | A small room-cohesion lean (#87) and free-agent pull |
| **Player lounge** | A small morale lean |
| **Family services** | Pull for family-minded free agents and veterans (existing preferences) |
| **Staff offices** | Coach and scout candidates' interest (#13) |

**Player services** (Rob 2026-11-26: framed as upgrades like the rest: a one-time major purchase per step, and a higher
yearly upkeep at each step)
| Service | Its job |
|---|---|
| **Team hotel** | Upgrading the team hotel: rest the night before home games; housing for rookies and new signings (they settle faster) |
| **Offseason private travel** | Upgrading the travel programme: flights for players who live far away: better offseason programme attendance, pull with distant free agents |
| **Team charter** | Upgrading the charter: better road-trip flights: less road fatigue |
| **Road hotels** | Upgrading road-hotel deals: better road hotels: rest before away games |

Team charter and road hotels move from the owner's running costs (#49) into your Facilities money.

**Cut** (Rob 2026-11-26): concourses, personal chefs and meal plans, relocation and concierge, player care and
security, life and financial advisors, education programme, equipment room; earlier youth academy, team HQ, scouting
hubs.

**A brand-new stadium and relocation** are backlog **#104** (Rob 2026-11-26), not part of #78.

### F2. Words, not levels
Each facility shows a word on a ladder: **Outdated · Basic · Good · Excellent · State of the art** (final words with
#70), with an arrow: ↑ being built, ↓ due to lose a step soon (within a year of its next ageing step). Underneath
it's levels 1–5. Why? names the cause ("4 years since its last renovation").

### F3. What each step does (diminishing)
Effects as today's table, with the **last step the smallest** (e.g. training development: −0.04 · −0.02 · 0 · +0.035
· +0.05). Stadium amenities take today's Amenities' fan and suite terms; player amenities keep the free-agent pull and
add **coach candidates' interest** (#13) and a small morale lean. **No new ratings or preferences.**

### F4. Projects
Two kinds, both started from the Facilities page and paid from the Facilities area over the build:
- **Upgrade one step at a time** (Rob 2026-11-26): each step costs more than the last (today's curve). It works at its
  old level while it's built.
- **Build time varies** (Rob 2026-11-26) by the part and the step, and higher steps take longer. Placeholder bands:
  | Size | Examples | Time per step |
  |---|---|---|
  | Small | restrooms, stadium tech, video board, stadium audio, player lounge, team store | 2–6 weeks |
  | Medium | concessions, parking, family zone, fan plaza, hall of fame, team rooms, VR room, weight room, recovery suite, locker room | 2–4 months |
  | Large | seating capacity, seat quality, club seating, loge and luxury boxes, party deck, season-ticket lounge, practice field, medical centre, sports science lab, training-camp site | 6–12 months |
  | Services | team hotel, offseason travel, team charter, road hotels | 2–8 weeks (a new contract or fit-out) |
- **Renovate:** resets the ageing clock (F5), cheap, a few weeks.
- **One project per facility at a time;** several facilities at once if the money is there.
- Sponsor C1's discount applies to one project that reaches its size.

### F5. Ageing and upkeep
- **Upkeep** is committed automatically from Facilities at the new league year (#49: committed money), higher at
  each step.
- **Ageing is slow** (Rob 2026-11-26): every **5 years** (placeholder) since its last renovation or upgrade, a
  facility **loses a step**. It can't go below the lowest step. Renovating or upgrading resets the clock.

### F6. Who notices
- **Free agents and coach candidates:** player amenities and training complex in their pull (existing free-agent
  pull; #13 hiring through existing preferences).
- **Fans:** stadium amenities (family and corporate satisfaction, suites).
- **The owner:** a pride owner likes new projects (small Culture lean); the review's one pitch can be for a facility.
- **The league ranking:** each team's facilities ranked 1–32 overall and per facility, on the Facilities page and
  the team page.

### F7. AI teams
By owner spending and the GM's plan (#44 philosophy, #80 team direction): contenders favour medical, strength and film; rebuilders training and
player amenities; profit owners stadium amenities. They renovate before upgrading, and ask their owner the same way.

### F8. How facilities fit the budget (#49)
1. Everything comes from the **Facilities area**; you can move money in from Players or Staff within the limits.
2. **Upkeep first:** every part's upkeep is committed at the new league year; what's left is free for projects.
3. **Projects are paid over the build** and show in the next 3 years' commitments.
4. **Steep, diminishing:** each step costs more than the last and does less; "Good" in a few parts is cheap, State of
   the art everywhere isn't affordable.
5. **Slow ageing** (F5): a step lost every 5 years without renovation; renovating is the cheap reset.
6. **Revenue parts have the potential to pay for themselves slowly** (Rob 2026-11-26): stadium parts raise fan
   revenue, which can grow next year's budget. Training and amenity parts improve the team, not the books.
7. **Short of money:** the owner's one pitch, borrowing from next year (#49 B3), or sponsor C1's discount.
8. **Saving up works, at a loss:** the owner keeps a share of unspent money (#49 B5).

## What you see
- **Club → Facilities:** four group cards (Stadium, Training facilities, Player amenities, Player services), each opening to its sub-facility cards, each with its word and arrow, what it does in one line, the league rank, upkeep,
  and the project buttons (Upgrade · Renovate) with cost, time and disruption shown before you commit.
- **The budget screen** (#49) shows projects and upkeep as Facilities commitments.

## Interactions
#49 budget (Facilities area, C1, C10) · #13 coach hiring · #40 free agency pull · #14 film and fog · #32 wear and
fatigue · #33 injuries · #15 owner · #79 pitching a plan · §1 relocation (the stadium).

## Soak checks
| Check | Target |
|---|---|
| Spread of facility words across the league over 20 seasons | every word in use; no league drift to all State of the art or all Outdated |
| Rich vs poor markets | a poor market can hold Good or better in a fair share of its parts (_Open: the share, now that six facilities became four groups of about 33 parts_) |
| Effect of best vs worst facilities on wins | noticeable but smaller than a good coaching staff's |
| AI teams going broke on projects | none |

## Build notes
- Split `amenities` into `player_amenities` and `stadium_amenities` (business.cpp reads the stadium one); rename
  `training`, `strength` labels; add the last-step-smaller effect arrays.
- Add renovation, disruption and always-on ageing to `facilities_new_league_year`; projects commit Facilities money
  over their build (#49).
- Word ladder and rank in the export for the UI.

## Not in scope
- Building a brand-new stadium outside the owner and city deal (§1).
- Field surfaces (a league standard) and roofs (fixed in the league data); weather in practice.
- New ratings, preferences or systems (weather in practice, youth academy).
- 3D anything.

## Questions for Rob
1. **Three groups with sub-facilities** (F1), the suggested ones included? _Recommend yes._ _(Revised in review to four
   groups: Player services added.)_
2. **The stadium is yours** (Rob 2026-11-26): capacity, surface and roof projects from Facilities; a new stadium
   through the owner and the city? _Recommend yes._ _(Revised: the field is a league standard and roofs are fixed;
   a new stadium is backlog #104.)_
3. **Yes:** words with arrows on screen, levels underneath.
4. **One step at a time** (Rob), or renovate.
5. **Slow ageing** (Rob): a step lost every 5 years since the last renovation or upgrade, never below the lowest.
6. **Yes:** a league facilities ranking on the Facilities and team pages.

**Backlog:** the ribbon-cutting news story is in (#106).

## Rob's answers (2026-11-26)
- **Approved** (Rob: "Yes approved"): the groups and sub-facilities in F1 as revised in review; the field a league standard, roofs fixed; player services as upgrades; one step at a time with varying build time; slow ageing (a step every 5 years without renovation, never below the lowest); words with arrows; a league facilities ranking; revenue parts can pay for themselves. Backlog #104 new stadium and relocation, #105 season tickets, #106 ribbon-cutting news.
