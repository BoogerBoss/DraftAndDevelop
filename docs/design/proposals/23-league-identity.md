# #23 League identity: rebrand and create your own team — proposal

_Status: **approved 2026-11-27** (Rob: "Yes"; written 2026-11-18, refreshed 2026-11-27 against #15, #17, #18, #49, #78,
#104). Group 10 of the implementation order. Not current until approved.
Every number is a placeholder to tune. Body updated to the answers 2026-12-03 (proposal review)._

## What exists today

**Docs**
- **01 C11:** hand-made fictional teams (city, name, colours, logo, stadium name) for every city; each new league
  varies by the slot rules; **"Everything renamable."** **01 C12 / Cities:** 32 slots (25 US, 2 Canada, Mexico City,
  4 Europe); **16 locked** (Toronto + the 15 largest US cities); 10 other US slots, 4–8 swapped per league from an
  18-city pool; Mexico City slot may go to a US city; Canada #2 from its pool; Europe always a random 4 of 16.
  **Like-for-like:** Europe replaces Europe, Canada replaces Canada. A swapped-in team takes the division of the
  slot it replaces (01 Alignment).
- **01 F23 / 00 §1:** one shipped **set history** of the FLA, 1946–2026, **stored per slot**: "whichever team fills a
  slot inherits that slot's history under its own name, founding year and identity". Current players are generated
  per league with past stats that fit under the fixed records. "Generate a new history" is a nice to have.
  **01 D18:** rebrand (no move) is design backlog #23. **01 D16–D17:** expansion, relocation later.
- **01 B4:** the 35 alternate-city teams (names, colours, stadiums, history) are deferred; **01 v1 scope:**
  alternates and city swaps after v1; logos are two-colour placeholder SVGs.
- **09 7b step 2:** the team list, **rename any team** at setup; "whether the set history appears here: open (00 C9)".
  **09 7b step 4:** a grid of team cards; "Build your own team: design backlog #23".
- **00 C9:** "01 #25 exposes the set history at setup; 09 7b has no history step ... **Rob: depends on how long
  generating the history takes; measure it, then decide.**"
- **02 Legacy traits (#29):** franchise reputations earned over decades, stored per slot in the set history; build
  later.
- **05 S8 / 00 §12:** team identity is never declared, earned from what you do.
- **06 O7:** each team's fan mix comes from market size, set history and region. **06 O2:** max 2 one-off owner
  conversations a season, at key moments.
- **Name rules:** 01 pass 2 part 1b and T1: no names that collide with real pro teams in any sport; a name collision
  check was run (research/name-collision-check.md). 02 N1: a blocklist for real player names.

**Code and data**
- `data/league/teams.json`: the default 32, keyed by team id (`NY`, `BOS`...), each with `cityId`, name, colours,
  `founded`, `rivalId`, concept, identity line, stadium. `league/configs/default-32.json` places team ids in
  divisions. **There is no separate slot id:** today a team id stands for the slot.
- `data/league/cities.json` covers **the default 32 cities only** (climate, altitude, market, tax, location).
- `business.cpp` uses `founded <= 1960` to add hardcore fans (old clubs), so the founding year already matters.
- **The set history isn't built** (no history data or loader in mgmt).

## Principles
1. **The slot is the franchise.** History, division, rivalry, city and fan base belong to the slot; a name,
   colours and a logo are a costume. A created or rebranded team is the same franchise in new clothes.
2. **No real names or logos** in what ships (BRIEF; 01 C11). Shipped names and the AI name pool are checked; names
   you type are never blocked (Rob 2026-11-27, section 4).
3. **Identity is earned** (05 S8): a new name changes how a team looks, not what it is known for.
4. **No pointless knobs** (06 #18): a rebrand has a real cost and a real fan reaction.
5. **Setup stays short** (09 7b): creating your team is one optional sub-step of step 4.

## The design

### 1. Slots and identities (the data model)
- **Slot** = a place in the league: slot id, city, division position, **set history**, rival slot, founding year,
  legacy traits (later). Slots are fixed for a save (until expansion or relocation, later).
- **Identity** = name, colours, logo, stadium local name, concept line. A slot has **one current identity and a
  list of past ones** with the seasons they were used.
- The default 32 teams become 32 slot + identity pairs; the alternates (later) are extra identities and cities for
  the non-locked slots.

### 2. Create your own team (setup, 09 7b step 4)
In step 4 (Your team), next to **Random team**: **Build your own team**.

| Step inside | Rule |
|---|---|
| **a. Pick a slot** | Any slot in the league (the grid of team cards). The card shows what you inherit: city, division, rival, roster grade, cap, owner, history highlights |
| **b. City** | **Type your own city name** (Rob 2026-11-27): free text. The slot's place data (climate, altitude, market, tax, location) stays the slot's, so the name is a label on the slot's city |
| **c. Identity** | Name (any name, section 4), primary and secondary colours (palette; contrast check against the division's teams, as 01 1b kept colours distinct within each division), logo from the **logo library** (two-colour marks in the 01 placeholder style, recoloured to your colours), stadium local name (or keep). Concept line optional |
| **d. History** | **Continue** (default): the slot's past is yours, shown under your name, with the old identity listed as "formerly the ...". **Relaunch:** your team page counts from your first season; the slot's past stays in the almanac under the old identity, and the team page links to it as "the franchise's earlier era" |

**What a created team inherits (both choices):** the slot's division and schedule, rival, roster, staff, owner,
cap books, fan mix, stadium capacity / roof / surface, market size, climate. **Founding year:** the slot's (it
drives the fan mix, business.cpp), shown under Continue; under Relaunch the team page shows "relaunched 2027" beside
it. There is **no backlash** at setup: the new identity is the premise of the save.

**Generate fresh at launch** (Rob 2026-11-27): an option to replace **your team's** players, staff and the rest with newly
generated ones at random (your team only, Rob 2026-11-27) (the same generator as a new league), so a built team can start from scratch.

**Not in v1:** an empty expansion-style roster (comes with expansion), a fantasy-draft start (parked, 00 backlog),
a city that isn't in the data (it needs climate, altitude, market, tax and location data), a second team in a city.

**Renaming at setup** (09 7b step 2) stays as it is: any team's name, free, before the save locks. Build your own
team adds colours, logo and the history choice for your team.

### 3. Rebrand (in a save, 01 D18)
| Item | Rule |
|---|---|
| **When** | Offseason only: start it from season end to the draft; **unveiled on draft day** (new caps on draft night); in force for the coming season |
| **Who decides** | **You** (Rob 2026-11-27: no owner talk). Started from the Brand view |
| **What changes** | Name (full freedom), colours, logo, concept line. **Not** the city (relocation, later) or history. **Not the stadium name** (Rob 2026-11-27: it changes only at team creation or with a relocation, #104) |
| **How often** | No limit. Rebranding again within 5 seasons hits hardcore and core fans harder |
| **Cost** | A one-off **$8M** placeholder (2027 prices, growing with the price index, #17), **paid by the owner** outside your three budget areas (#49: operations are his) |
| **Fans** (06 O7) | Hardcore and core satisfaction dip, **scaled by how old and established the old identity is** (years in use, titles under it); casual, family and international rise a little. A good marketing director (#49 B7, a hired employee) softens the dip |
| **Merchandise** | New-jersey bump for 1–2 seasons (casual and international fans) |
| **Throwback option** | **Restore a former identity** from the team's own history: half the cost, hardcore fans *like* it, smaller merchandise bump |
| **History** | Unchanged and continuous; the almanac shows the identity in use each season |
| **Team identity tags** (05 S8) | Unchanged: earned, never rebranded |

**AI rebrands:** rare (about one every 10–15 seasons league-wide), from a **hand-made pool of alternate names per
city**. **In** (Rob 2026-11-27). _Open: whether AI rebrands ship in v1 or with the alternates after v1 (01 B4), and
who writes the per-city name pool, since 01 B4's alternate teams are deferred._

**Changing any team's identity outside these rules** is the editors' job (08 8.14, stage 7) and, mid-save, needs
Commissioner mode (00 §15).

### 4. Names and logos
- **No blockers on names you type** (Rob 2026-11-27: it's your custom team). Shipped names and the AI name pool stay
  fictional and checked (BRIEF: no real league names).
- **Logos come from the library** in v1. Importing your own image is an editors / mods feature (stage 7).

### 5. The set history at setup (00 C9): measured

**What was measured (2026-11-18, this PC, `build/all/tools/league/Release/league.exe`, seed 2027, 32 teams,
`--no-viewer --no-daily-checks`):** the franchise simulation that lives a league year day by day (contracts,
free agency, draft, trades, the season with **placeholder game results**, not the 11v11 sim):

| League years | Total time | Per year (marginal) |
|---|---|---|
| 0 (league built, 1-season development soak) | 0.9 s | — |
| 1 | 10.8 s | ~10 s |
| 2 | 30.2 s | ~19 s |
| 4 | 79.4 s | ~25 s (years 3–4) |
| 6 | 144.9 s | ~33 s (years 5–6) |

The fast development soak alone does 20 seasons in about 0.6 s, but it plays no games and makes no moves.

**What that means for 1946–2026 (81 seasons):**
- Even at the first year's ~10 s a season, **81 seasons ≈ 14 minutes**; with the per-year cost still rising as
  measured, **hours**. And that is without the real game sim (08 X7's target is "a league season in about a minute",
  so ~80 minutes at target) and before weekly progression (progression.md).
- The cost rises each simulated year (logs and history growing; the run also exports more JSON): worth a look by
  the management session for long saves anyway.

**So:** generating the history at setup is out. It doesn't need to be: the set history is **made once at
development time and shipped as data** (01 F23), so **showing it costs nothing**. The only per-league generation is
current players' past stats under the fixed records (01 code notes, stage 5–6), which is a small job.

**Recommendation for C9: show the shipped history at setup, read-only.**
- **Step 2 (League):** a one-line league summary ("The FLA, founded 1946 · 81 seasons · most titles: ...") with a
  link to an almanac preview.
- **Step 4 (Your team):** each team card shows its slot's titles, last title, a legend or two and its rival; the
  "Continue / Relaunch" choice for a built team.
- **"Generate a new history"** (nice to have, 01 F23) stays out of the default setup. If it is ever built, it should
  be a separate, optional step with a **light history mode** (season results, standings, awards, champions and
  legends' career lines; no day-by-day contracts or transactions), aiming under ~2 minutes, measured again then.

## What you see
- **Setup step 4:** "Build your own team" beside "Random team"; one page with the four parts (slot, city, identity,
  history) and a live preview of the team card, helmet colours and logo. Standard setup layout, defaults filled in.
- **In a save:** a **Brand** view on **Business → Tickets and fans** (09 Sections; no new screen). When the
  business layer is Off that screen is greyed (00 §14), but the Brand view stays usable because a rebrand is your
  decision, with no owner talk (Rob 2026-11-27; the owner only pays), like the owner and facilities screens. It shows the current identity, past identities, the
  rebrand and throwback buttons with cost, cooldown and the fan forecast in words ("Hardcore fans: strong dislike").
- **To-do:** "New identity unveiled" (FYI) on draft day.
- **Team page History tab** (09 6c): identities by season; under Relaunch, the link to the franchise's earlier era.
- **News:** rebrands (yours and AI teams').

## AI teams
- Never create teams. Rebrand rarely (about one every 10–15 seasons league-wide), from the hand-made pool (section 3;
  in, Rob 2026-11-27; timing open there).
- React to your rebrand only through the market: nothing (identity is cosmetic); fan and merchandise effects are
  your team's alone.

## Interactions
- **#18:** the annual meeting and the league timeline are where expansion would later create a slot.
- **#104 New stadium and relocation:** a relocation keeps the slot's history (same franchise) and changes the city;
  a new stadium may come with a rebrand, but the stadium name changes only at team creation or with a relocation,
  never in a rebrand (Rob 2026-11-27). _Open: whether a new stadium in the same city keeps the old name._
- **#17:** rebrand cost grows with the league price index.
- **#15 owner, 06 O7 fans, #49 marketing director:** approval, fan reaction, softening.
- **02 #29 legacy traits:** stay per slot, so a rebrand never resets them.
- **08 8.14 editors / 8.15 Commissioner:** free identity editing outside these rules.
- **00 §16 records:** the almanac lists teams by slot with the identity of each season.

## Soak checks
- A 20-season run with a rebrand in year 3: history, records and the almanac stay continuous; fan mix and
  confidence recover within ~2–3 seasons (to tune); merchandise bump visible.
- Every name in the shipped data and the AI pool passes the name check.

## Build notes
- **Data:** split `teams.json` into **slots** (slot id, city, division position, rival slot, founding year,
  history key) and **identities** (name, colours, logo id, stadium local name, concept); configs reference slots.
  New: `logos` library, name `blocklist`, rebrand numbers in `business.json`.
- **State (save):** each slot's identity list with seasons; the history choice (Continue / Relaunch) for display.
  Versioned migration (09 7c).
- **Code:** setup step 4 sub-flow; rebrand from the Brand view plus a dated unveiling event; fan and
  merchandise effects in the business model. History loader (stage 5–6) keyed by slot.
- **Measurement for the build:** re-run the timing above when the history loader and the "past stats for current
  players" step exist; target a setup under a few seconds.

## Questions for Rob
1. **The slot is the franchise: a created team always inherits the slot's history, with a Continue / Relaunch
   display choice?** _Recommended: yes — keeps the almanac whole; Relaunch covers "I want my own story"._
2. **Created team's city: locked slots keep theirs; other slots may pick a like-for-like pool city once that data
   exists (after v1)?** _Recommended: yes._ _Answered: you type your own city name (Rob's answers)._
3. **A created team inherits the slot's roster, staff, owner and cap (no empty expansion roster in v1)?**
   _Recommended: yes._
4. **C9: show the shipped set history at setup (read-only summary in step 2, highlights on step 4's cards), no
   generation at setup?** _Recommended: yes — 81 seasons day by day would take 14 minutes to hours as measured; the
   shipped history costs nothing to show._
5. **Rebrand: offseason, owner approval as a one-off conversation, the owner reluctant within 5 seasons, ~$8M paid
   by him, fans react?**
   _Recommended: yes._ _Answered: your decision, no owner talk; fans react (Rob's answers)._
6. **Throwback (restore a former identity) as a cheaper option hardcore fans like?** _Recommended: yes._
7. **AI rebrands: rare, from a hand-made name pool, built with the alternates (after v1)?** _Recommended: yes._ _Answered: in (Rob's
   answers); timing open, section 3._
8. **Logos from a library only in v1; your own image later via editors / mods?** _Recommended: yes._
9. **01 F23's "under its own name, founding year and identity": founding year stays the slot's (it drives fans)?**
   _Recommended: yes; fix the wording in 01 F23._
10. **Stadium name in a rebrand:** sponsors carry no naming rights (#49 B7), so the stadium's local name is yours.
    Change it with a rebrand, or any offseason on its own? _Recommended: with a rebrand, or alone when a stadium
    project finishes (#78)._ _Answered: only at team creation or with a relocation, never in a rebrand._

## Rob's answers (2026-11-27)
- **Build your own team:** type your own city name; an option to generate fresh players, staff and the rest at random
  at launch.
- **Rebrand:** your decision, no owner talk; full naming freedom.
- **AI rebrands:** in. **No blockers** on names you type. **History at setup:** shown, not generated.
- Random at launch: **your team only**. Stadium name: **only at team creation or with a relocation** (#104), never in a
  rebrand. Founding year stays the slot's (fix 01 F23's wording).
