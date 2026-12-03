# #71 One person page for everyone — proposal

_Status: **approved 2026-11-26** (Rob: "71 approved"; Q1–4 yes as condensed). Body updated to the answers 2026-12-03 (proposal review). Group 8 of the implementation order. Every number is a placeholder to tune._

## What exists today
- **09 6a, the player page** (agreed 2026-11-18): header, six tabs (Profile · Development and health · Stats and
  history · Contract · Personality and morale · Reports), the context column, the quick card (ⓘ).
- **09 6b, the coach page** (agreed 2026-11-18): "same shape as the player page", five tabs (Profile · Duties and
  workload · Development · Career and relationships · Reports). Scouts, medical and front office use it without the
  duties tab.
- **Pages promised by approved proposals:** the agent page (#42), the GM page with Deals and grades (#72), your page
  with Résumé and Job market (#16 R12), the owner card (#15), Philosophy (#44), the percentile bars on the player card
  (#14 D2b), the doctor's injury designations (#94), traits shown as words (#35), relationships and memory (#5).
- **The backlog item** (Rob 2026-11-21, from #44): one layout for every human; shared header and tabs; job tabs added
  per role; merges 6a and 6b; the personality tab moves to the shared set.

**Gaps:** two page shapes that already differ (player tabs vs coach tabs); personality sits in a player-only tab; no
page shape for agents, owners, media or you except piecemeal; a man who changes jobs (player to coach, scout to
director, coordinator to GM) has no rule for what his page becomes; the quick card is players only.

## Principles
1. **One person, one page, for life.** Changing jobs changes the tabs, never the page (Rob's one person model).
2. **The same place for the same thing.** Personality, relationships and career sit in the same tab for everyone.
3. **The fog applies everywhere** (Topic 2): you see what your staff and sources believe. Your own staff show
   numbers; everyone else shows words (09 6b).
4. **Nothing new is computed for the page.** It shows what other systems already hold.

## The design

### P1. The frame
The standard frame (09): the page in the main ~70 % and the **context column** (~30 %: Suggestions, Compare, alerts),
the same width wherever it opens. One header, then tab pills: **four shared tabs** first, then **job tabs**.

### P2. The shared header
| Slot | Everyone | Fills by job |
|---|---|---|
| **Identity** | Name, photo, age, team (or "Free agent", "Unemployed", "Retired") | Number and position (players) |
| **Role line** | His job title | Best role and archetype (players); preferred schemes (coaches); agency (agents) |
| **Personality label** | One #24 word pair (e.g. "Very patient · Driven"), fogged | |
| **Your tie** | His tie with you in #5's tie words: Hostile · Wary · Neutral · Good · Close (Rob 2026-11-26), "None" if you've never dealt | |
| **Grade line** | | Overall and potential (players, fogged); verdict word (staff); reputation word (GMs, you) |
| **Contract line** | | Cap hit and years (players); salary and years (staff, GMs, you); "Owner since 2019" (owners) |
| **Flags** | Alerts that apply | Injury, unrest, expiring, hot candidate, open to interviews, burnout risk, on the hot seat (only via a leak, #63) |
| **Actions** | Shortlist, follow, compare | Context actions as 6a/6b (extend, release, trade for, interview, promote, fire, offer…) |

### P3. The four shared tabs
| Tab | Contents (everyone) |
|---|---|
| **Profile** | Verdict line, up to 3 strengths and 3 weaknesses in words, ratings by group for his job (key ratings bold), traits as words (#35). Players keep the letter grades and role fit; coaches keep the position-group grid. |
| **Personality and relationships** | Personality words (#24), character, mood or morale with reasons, relationships (#5: ties and the memories behind them, "fired him", "won a title together"), mentor and mentees (#8), locker-room role (players, #87). |
| **Career and history** | His career history (the person layer; #68 folded in), every job and season in one timeline (playing, coaching, scouting, front office), awards and milestones, transactions. Players' stat tables move to their Stats tab; the timeline keeps one summary row per season. |
| **Reports** | Summary first, then one view per report (scouts, practice reports, interviews, media pieces about him). |

### P4. Job tabs
| Job | Job tabs (after the shared four) |
|---|---|
| **Player** | Development and health (with #94's designations) · Stats (with #14's Advanced percentile bars) · Contract |
| **Coach** | Duties and workload · Development |
| **Scout, medical, other staff** | Assignments (scouting regions or medical caseload) · Development |
| **GM, executive** | Philosophy (#44) · Deals (#72's grades) · Résumé (#16) |
| **You** | Philosophy · Deals · Résumé · Job market (#16 R12) |
| **Agent** | Clients and deals (#42) |
| **Owner** | Yours: Standing and Goals (#15). Others': none (standing is never shown) |
| **Media** | Coverage (#55, approved): beat, lean, track record (#63, "Right on 7 of his last 10"), his recent headlines and grades. His tie with you sits in the header like everyone's |

**Track record as a source (#63):** anyone who passes you rumours (another GM, an agent, your scouts, a reporter)
shows his track record in words on his page ("His tips have been right about half the time"). For reporters it's in
the Coverage tab. _Open: which tab holds it for GMs, agents and scouts._

### P5. Changing jobs
- The page stays. **Current job tabs show; past jobs live in Career and history**, each with its numbers (a former
  player's season stats, a former coordinator's units).
- **Two jobs at once** (a head coach who calls plays) show both sets of job tabs.
- **Retired** people keep their page with only the shared tabs: a record of the league's history.

### P6. The quick card, for everyone
The ⓘ after any name opens the quick card: the header line, **six job lines** (players: key ratings; coaches: the
three best duties and the verdict; GMs: reputation, record, philosophy words; agents: style and clients; owners:
personality words), flags and "Open page".

## What you see
- Every name in the game is a link to its page, and every name has an ⓘ.
- The page looks the same whoever it is: what changes is the tabs on the right of the pills.

## AI and the sim
No change. The page reads only.

## Build notes
- One page component with a header model and a tab list per job, built from the person's current and past roles.
- The UI prototype's player page (proto/ui) is the starting point. **Not in scope:** new data, new ratings, new
  metrics, 3D.

## Rob's answers (2026-11-26)
- **Approved:** one page for everyone (shared header, four shared tabs, job tabs); your tie in every header; changing
  jobs folds old job tabs into Career and history, retired people keep their page; a quick card for every person.
- **Tie words:** #5's, unchanged: Hostile · Wary · Neutral · Good · Close (Rob 2026-11-26; the draft's "Cool" list is dropped).
- **Backlog:** #101 follow anyone and #102 compare staff added.
