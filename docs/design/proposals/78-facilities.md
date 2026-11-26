# #78 Facilities — proposal

_Status: proposal for Rob's review (written 2026-11-26). Group 9, after #49 (approved), which pays for it. Every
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

### F1. Nine facilities (Rob 2026-11-26: practice facility and recovery centre added, stadium yours)
| Facility | Its one job | Folds in from the backlog list |
|---|---|---|
| **Training complex** | Player development (coaching resources) | meeting and install rooms, training-camp site |
| **Practice facility** | Practice quality and practice injury risk; at Good and above it includes indoor fields, so bad weather doesn't cut practice (when the weather setting is on) | practice fields, indoor facility |
| **Medical and rehab** | Injury recovery and treatment | sports science (the medical staff's reads) |
| **Weight room** | Lifting wear and physical growth | strength and conditioning |
| **Recovery centre** | Fatigue recovery between games | nutrition, hydrotherapy, sleep |
| **Film and analytics** | Game prep, install speed, fog (report bands, #14) | — |
| **Player amenities** | Free-agent and coach-candidate pull, a small morale lean | player lounge, family areas |
| **Stadium amenities** | Fan revenue: suites, concessions, family and corporate fans | — (split out of today's Amenities) |

**Dropped:** youth academy (no local-prospect system), team HQ and offices (business is out of sight, #49), scouting
hubs (scouts have a hard cap, #49).

**The stadium is yours too** (Rob 2026-11-26), as the ninth facility with its own projects, paid from Facilities:
| Stadium project | What it changes |
|---|---|
| **Capacity** (expand or reduce seats) | ticket revenue and home atmosphere (more seats are harder to fill) |
| **Surface** (grass ↔ turf) | the sim's traction already reads it; injury odds by surface (placeholder) |
| **Roof** (open, retractable, dome) | weather at home games when the weather setting is on |
| **Condition** | ages like the others; renovation resets it; its word shows on the stadium card |

**A brand-new stadium** is too big for one year's Facilities money: it's a deal with the owner and the city (#79's
pitch, §1 relocation, public money), and the result is yours to run.

### F2. Words, not levels
Each facility shows a word on a ladder: **Outdated · Basic · Good · Excellent · State of the art** (final words with
#70), with an arrow: ↑ being built, ↓ ageing. Underneath it's still levels 1–5 plus a hidden condition. Why? names the
cause ("Ageing: no renovation for 4 years").

### F3. What each step does (diminishing)
Effects as today's table, with the **last step the smallest** (e.g. training development: −0.04 · −0.02 · 0 · +0.035
· +0.05). Stadium amenities take today's Amenities' fan and suite terms; player amenities keep the free-agent pull and
add **coach candidates' interest** (#13) and a small morale lean. **No new ratings or preferences.**

### F4. Projects
Two kinds, both started from the Facilities page and paid from the Facilities area over the build:
- **Upgrade** by any number of steps: cost rises steeply with each step jumped (today's curve), about 10 weeks a step.
- **Renovate:** restores condition (stops the ageing arrow), cheap, a few weeks.
- **Disruption:** a one-step upgrade works at the old level while it's built. A jump of **two or more steps** works
  **one step lower** during the build (a season of construction costs something).
- **One project per facility at a time;** several facilities at once if the money is there.
- Sponsor C1's discount applies to one project that reaches its size.

### F5. Ageing and upkeep
- **Upkeep** is committed automatically from Facilities at the new league year (#49: committed money), by level.
- **Everything ages:** condition falls each year even with upkeep (slowly); skipping upkeep makes it fall fast. When
  condition runs out the facility drops a step. Renovating resets condition. (06 U5: facilities decline whatever you
  spend.)
- **Can't pay upkeep:** that facility ages fast that year; the page warns before the budget letter is settled.

### F6. Who notices
- **Free agents and coach candidates:** player amenities and training complex in their pull (existing free-agent
  pull; #13 hiring through existing preferences).
- **Fans:** stadium amenities (family and corporate satisfaction, suites).
- **The owner:** a pride owner likes new projects (small Culture lean); the review's one pitch can be for a facility.
- **The league ranking:** each team's facilities ranked 1–32 overall and per facility, on the Facilities page and
  the team page.

### F7. AI teams
By owner spending and the GM's plan (#44, #54): contenders favour medical, strength and film; rebuilders training and
player amenities; profit owners stadium amenities. They renovate before upgrading, and ask their owner the same way.

## What you see
- **Club → Facilities:** nine cards, each with its word and arrow, what it does in one line, the league rank, upkeep,
  and the project buttons (Upgrade · Renovate) with cost, time and disruption shown before you commit.
- **The budget screen** (#49) shows projects and upkeep as Facilities commitments.

## Interactions
#49 budget (Facilities area, C1, C10) · #13 coach hiring · #40 free agency pull · #14 film and fog · #32 wear and
fatigue · #33 injuries · #15 owner · #79 pitching a plan · §1 relocation (the stadium).

## Soak checks
| Check | Target |
|---|---|
| Spread of facility words across the league over 20 seasons | every word in use; no league drift to all State of the art or all Outdated |
| Rich vs poor markets | a poor market can hold Good or better in 3 of 6 |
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
- New ratings, preferences or systems (weather in practice, youth academy).
- 3D anything.

## Questions for Rob
1. **Nine facilities** (training complex, practice facility, medical and rehab, weight room, recovery centre, film and analytics, player
   amenities, stadium amenities, stadium), the rest folded or dropped? _Recommend yes._
2. **The stadium is yours** (Rob 2026-11-26): capacity, surface and roof projects from Facilities; a new stadium
   through the owner and the city? _Recommend yes._
3. **Words with arrows** on screen, levels and condition underneath? _Recommend yes._
4. **Upgrade any number of steps or renovate;** a 2+ step jump runs a step lower while built? _Recommend yes._
5. **Everything ages**, upkeep slows it, renovation resets it? _Recommend yes._
6. **A league facilities ranking** on the Facilities and team pages? _Recommend yes._

**Backlog suggestion (cheap, visible):** a **ribbon-cutting news story** when a big project opens (with #103's owner
budget news).
