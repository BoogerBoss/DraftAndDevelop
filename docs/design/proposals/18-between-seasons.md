# #18 Changes between seasons — proposal

_Status: proposal for Rob's review (2026-11-18). Group 10 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today

**Docs**
- **01 E21 (committee votes):** "Keep, build later. Each offseason a few proposals; teams vote in their own
  interest; supermajority to pass; you lobby with influence from reputation; changes announced a season ahead."
- **01 E20 / Rule settings:** every rule the sim uses is a setting; presets Classic pro (default) and Modern pro.
  **"Rules vs sliders":** rules change the game being played and the committee can vote on them; sliders tune
  difficulty and realism, never voted. `classic-pro.json` says the same of its `sliders` block.
- **00 §1 / 01 Rule settings / 09 7a:** rules lock when the save starts; afterwards only committee votes or
  Commissioner mode change them; Commissioner gives a permanent badge (00 §15).
- **01 D16–D17:** expansion and relocation later (data must allow team count to change mid-save). **01 E22:** crises
  later. **01 Q3b:** bye weeks to revisit. **01 C14 / 06 D16:** stadium projects later.
- **06 O7:** international fans grow from games played abroad. **01 C13a:** travel tiers; no back-to-back
  transatlantic trips.
- **04 A2:** coaches prefer schemes; only play-callers' schemes run; players and coaches have scheme proficiency.
  **00 §7 / 09 5h:** the coaching carousel (Black Monday, two-phase interviews, AI competing day by day).
- **03 B9:** AI GMs' positional values are data; analytics ↔ old school is one of their scales.
- **00 §13 (R4) and §14 (02 #25):** behavioural reputation, credibility, your career reputation.
- **research:** management-feature-gaps.md (committee votes; Motorsport Manager players disliked being outvoted
  by rivals with extra votes; F1 Manager's rule changes "had no jeopardy"); genre-systems-review.md 1.1 (a dated
  events timeline), 1.3 (vote support and deals), H10 (nothing stated stops a dynasty), H11 (the league never
  changes structurally), H12 (schemes follow coaches only); football-philosophy/09-counters.md (the real cycle:
  two-high defences → under-centre play-action and the run → base personnel and pressure).

**Code and data**
- `data/rules/modern-pro.json` "extends" `classic-pro.json` and changes: kickoff style modern, touchback to the 35,
  fair catch no longer a touchback, onside when trailing; both-possess overtime; hip-drop tackle foul; roughing
  strictness 70; extra challenge after one success; replay assist; emergency third QB; 3 preseason games. **That
  difference is a ready-made list of real rule changes**, and a model for what a committee change looks like:
  a few values in the `Rules` data.
- The sim reads rules through `fsim::Rules`; kicks are still rolls against rules data (rulebook.md §19: e.g.
  kickoff touchback to the 35 20 %, returns start about the 29), so kickoff changes already move field position.
- No committee, schedule-change, scheme-trend or carousel-trend code exists. Schemes are assigned to coordinators
  by the `weight` field in `schemes.json`; no coaching carousel is built yet (no Black Monday code).

## Principles
1. **The league changes, and you see it coming.** Every change is announced at least a season before it takes effect.
2. **Changes come from the league's state, not dice.** The committee reacts to what's happening (scoring, injuries,
   dead kickoffs, coin-toss overtimes, a dominant tactic). Trends come from who wins.
3. **Teams act in their own interest, by the same rules as you** (00 §13). Nothing is aimed at you; a dynasty is a
   target because it is a dynasty.
4. **Rules only, never sliders** (01 "Rules vs sliders"). Contract and cap rules are never voted (there is no CBA).
5. **The sim decides what a rule change does.** A change only flips values the sim already reads; effects on
   positions emerge from play, with AI valuation nudged at the announcement and corrected by results.
6. **No spendable points.** Lobbying uses a few calls a year; your reputation sets how well they land.
7. **No chores.** One offseason meeting, one report; a stop only when there's a vote that touches you.

## The design

### 1. The competition committee: calendar
| When (pro order, 09 Seg 4) | What |
|---|---|
| **Black Monday → combine** | The league office drafts proposals from its triggers (section 2); teams submit theirs |
| **Combine** | **Proposals published** (News, to-do FYI). AI leanings start to show |
| **Re-signings → free agency** | **Lobbying window**: your calls (section 4) |
| **Annual meeting** (late March, after the new league year; dated in `year.json`) | **Vote.** A stop only if a proposal is on the ballot |
| **Same day** | **Passed changes announced, effective from the next league year's season** (passed March Y → in force for season Y+1). So you have a full draft, free agency and season to adapt |
| **New league year Y+1** | Changes take effect; the Front Office Handbook's rulebook (09 6f) updates; "New this season" card |

### 2. Where proposals come from
**2–4 proposals a year** (placeholder), from a **catalogue of rule changes** (data), chosen by triggers:

| Trigger (league stats, rolling 2 seasons) | Proposals it raises |
|---|---|
| League scoring below band (e.g. < 20 points a team) | Offence-friendly: illegal contact emphasis, PI stays a spot foul, roughing strictness up, more two-point value |
| Scoring above band (e.g. > 26) | Defence-friendly or neutral: PI capped, PAT moved back |
| Injury rate up / concussion trend | Safety: hip-drop ban, defenceless-player list, helmet-contact ejections, kickoff changes |
| Kickoffs returned < ~40 % (dull) or injuries on kicks up | Kickoff style, touchback spot, fair-catch rule |
| Overtime: coin-toss winner wins > ~60 % | Overtime format (both possess) |
| One team or tactic far above the league in a rule-linked stat (e.g. QB sneak success, return TDs, PI drawn) | A rule aimed at that tactic (a push-play restriction, a kickoff tweak) |
| Replay controversies (overturn rate high or low) | Challenge count, booth review scope, replay assist |
| Revenue items (owners, usually during TV talks, #17) | Extra regular-season game, international games, playoff field |

- **Team proposals:** an AI team may sponsor one (about 1 a year league-wide) that suits **its own roster**.
- **Your proposal:** you may sponsor **one a year** from the catalogue (you can't invent rules; the sim must already
  support them).
- **Ratchets and cooldowns:** safety rules are rarely repealed (a repeal proposal needs a trigger the other way and
  starts with a heavy league-office "against"); a failed proposal waits 2 years, but one that failed narrowly
  returns more likely.

### 3. The vote
- **Supermajority: 3/4 of teams** (24 of 32; `ceil(0.75 × teams)` for other sizes; rules data).
- **Each AI team's vote = interest + league view + owner + noise + lobbying:**
  - **Interest:** the proposal's "who benefits" tags against the team: roster strength at affected roles (a team
    with an elite returner opposes touchbacks moving up), scheme (a press-man defence opposes an illegal-contact
    emphasis), head coach traits (Aggressive coaches like rules that reward going for it), its own record (a
    dynasty's edge is everyone else's target).
  - **League view:** the league office's stance (safety items get a strong "for").
  - **Owner:** owners vote, advised by their GM. Profit-minded owners (06 U3 motive) favour revenue items; patient
    owners resist change for its own sake.
  - **Noise:** small.
- **Your vote:** you cast it as President of Football Operations. On revenue items a meddling owner (involvement
  scale) may tell you how to vote; going against him costs a little standing (06 U4).
- **AI leanings** are shown as words: For · Leaning for · Undecided · Leaning against · Against, fogged (your pro
  report's quality, 03 #37, and your relationship with that team decide how sure each read is).

### 4. Lobbying (no points)
- **3 calls per year** (placeholder; the same for everyone). A call targets one team on one proposal.
- **Chance to move them one step** (e.g. Undecided → Leaning for) comes from **your reputation** (00 §14, your
  career reputation; titles and tenure), **credibility** (03 #26) and the **relationship** with that team (trade
  partners and former colleagues help; division rivals resist).
- **Vote swap:** you can promise your vote on another proposal (now or next year). It is a tracked promise; breaking
  it costs credibility with that team (03 R4), exactly like player promises.
- AI teams lobby too (one or two calls each, by aggressive ↔ cautious, 03 B9), including you: an AI call is a
  to-do item ("Bay Area asks for your vote on the kickoff change; they'd back your overtime proposal").

### 5. What can change (the catalogue)
**A catalogue entry is votable only when the sim reads that rule and docs/rulebook.md documents it** (rules
upkeep). Each entry names the rule key(s), the step (from → to), the trigger, "who benefits" tags and
**role value nudges** for AI valuation.

| Rule (01 Rule settings) | Steps | What it shifts | Roles that gain / lose value |
|---|---|---|---|
| **Kickoff style, touchback spot, fair catch** | classic ↔ modern; touchback 25 / 30 / 35 | Return rate, starting field position, kick injuries | Modern + touchback 35 → **returners, coverage gunners up**; deep-touchback kickers down. Classic + touchback 25 → returners down, kick power up |
| **Onside rules** (when allowed; 4th-and-15 alternative) | per catalogue | Comeback odds | Hands team, kicker touch |
| **Overtime format** | modified sudden death ↔ both possess; OT length | Coin-toss edge, OT 2-point calls | QB and offence slightly up in both-possess; game management |
| **PAT distance, 2-point spot** | PAT from the 15 / 20 / 25; 2-pt from the 2 / 1.5 | Kicking vs going for two | Kicker accuracy; short-yardage and goal-line players |
| **Pass interference enforcement** | spot ↔ capped 15 | Deep passing value | Deep receivers, deep-ball QBs up with spot; ball-hawk safeties |
| **Illegal contact / defensive holding emphasis** | distance, frequency | Press coverage cost | Press-man corners down; route runners up |
| **Roughing the passer strictness** | 50 / 60 / 70 | Pass-rush cost, QB health | Pass rushers' "dirtiness" penalised; QBs' availability up |
| **Player safety** (hip-drop ban, defenceless list, helmet-contact ejections) | on/off, strictness | Injuries, ejections, penalties | Big hitters with high dirtiness down; safeties' hit power less useful |
| **Replay** (challenges, extra challenge, booth scope, replay assist) | per catalogue | Fewer bad calls | Head coach game management matters less |
| **Roster** (game-day actives, PS size, emergency third QB, IR return designations) | ±1 steps | Depth, injuries' sting | Depth players, third QB, special-teamers |
| **Play clock / accelerated clock** | per catalogue | Snaps per game | Stamina, tempo offences |
| **Season and playoff structure** (section 6) | games, preseason, playoff field, byes | Wear, revenue, competitive balance | Depth and durability |

**Never voted:** sliders (01), the cap and every contract rule (no CBA; #17), hash-mark width and down-by-contact
(they turn the pro game into the college one; Custom or Commissioner only), anything the sim doesn't read yet.

**How a change reaches AI valuation:** each entry carries small **positional value nudges** (03 B9 already makes
positional values data). **Analytics GMs apply them at the announcement; old-school GMs after one season of
results.** After the first season under the rule, the league's measured effect (returns per game, PI yards, two-point
tries) replaces the nudge, so valuation follows what actually happened in the sim. The free-agent market follows AI
demand (#9).

### 6. Schedule changes
Voted like rules, usually as **owner revenue items** tied to TV talks (#17).

| Change | Rule | Effects |
|---|---|---|
| **An extra regular-season game** | +1 game (Classic 16 → 17, Modern 17 → 18; hard limit 18), preseason −1, all at once (01 A3 data, 01 A7). Proposed only during TV talks | +1 game of gate revenue for half the teams, the TV jump moves up a category (#17); more season wear and injuries, so depth matters more; per-game pay and contract weeks follow; **the almanac marks the era** (records per game and per season shown side by side) |
| **A second bye** | Only with 18 games | Rest, less wear |
| **International games** | A number per season (data, default placeholder 2), at neutral cities from the international pool (real cities with no league team: e.g. the Europe pool cities not in the league, Mexico City when not in the league) | Grows **international fans** (06 O7) for both teams and the league, which feeds the next TV deal (#17); travel tiers apply (01 C13a, transatlantic worst, you pick the flight day, 00 §1) |
| **Who hosts abroad** | The league asks for volunteers first, then assigns by rotation (no team more than once in 4 seasons; the 4 European teams' home games already count as international) | The host gives up a home gate (paid a league fee that roughly covers it), loses the home edge, gains international fans. You can volunteer or accept; refusing an assignment needs a reason (a stadium opening, a playoff race) once in 4 years |
| **Playoff field** | 12 → 14 teams; byes 2 → 1 per conference | More playoff games (revenue); the top seed's bye matters more |
| **Bye week spread** | Division-wide byes (01 Q3b) ↔ per-team byes | Schedule fairness; this is Rob's open revisit, so a catalogue entry once Q3b is settled |
| **New stadiums** | Later with stadium projects (01 C14, 06 D16). Hook: a stadium opening is a dated league event; its team hosts the World Championship within a few seasons; capacity, roof and surface change home edge and revenue | — |

### 7. Scheme trends
**What wins gets copied, then countered.**
- **League scheme share:** each season the League report counts teams per offensive and defensive scheme family.
- **Scheme success:** per family, rolling 2 seasons: wins of teams running it, offensive / defensive grades
  (07 G2), points; **the champion's schemes count double**.
- **Copying (AI):**
  - **Hiring:** AI teams' coach-hiring score gets a **trend term** for candidates whose preferred schemes are hot
    (on top of fit with their roster, 09 5h).
  - **New coaches:** the `weight` of each scheme for newly generated young coaches drifts toward hot schemes
    (they learn what wins); preferences of existing coaches can already drift with exposure (04 A2).
  - **Players:** AI value for a role rises with the share of teams whose schemes use it, so **demand and free-agent
    prices rise for fitting players** (#9); a scarce fit gets expensive.
- **Countering:** when an offensive family passes ~35 % of teams, defensive coordinators' scheme preferences
  (new hires and drift) tilt toward its counters, per a **counter table in data** built from
  football-philosophy/09-counters.md (e.g. two-high zone vs explosive passing; base personnel and pressure vs
  play-action and wide zone). The sim then decides who wins; the existing tendency reading (04 P7) already punishes
  predictable offences.
- **Fading:** when a hot scheme's success drops for 2 seasons, its trend term decays.
- **You:** you don't have to follow; going against the trend means cheaper players who fit you.

### 8. Coaching-carousel trends
- **Hot profiles:** after a team wins with a young offensive play-caller, AI owners chase "the next one": the
  hiring score gives a **fashion term** to candidates matching recent successful hires (side of the ball, age band,
  coaching tree). It decays as those hires fail or succeed.
- **Poaching the winners:** a champion's coordinators and position coaches get the most interview requests (09 5h
  rules apply; you earn staff-hire picks, 03 B7).
- **Salaries follow fashion:** hot profiles ask for more (#13 sets coach salaries).
- Shown as a line in the report ("Teams want young offensive minds: 5 of 7 head coach hires came from offence").

### 9. Why long saves don't feel the same, and dynasties end
No rubber band: every force is a rule all teams live by.

| Force | How it bites a dynasty |
|---|---|
| **Rules aimed at what's winning** | The committee's triggers target the dominant tactic; 31 teams vote in their own interest |
| **Scheme counters** | A dominant scheme spreads, then counters spread; its edge shrinks |
| **Carousel** | Winners' coordinators leave; the head coach's tree thins |
| **Cap (#17)** | Paid stars meet flat years; rivals with room get big years and TV jumps |
| **Existing** | Draft order, aging cliffs, comp picks, poaching (00 §13) |

And the league itself moves: kickoff eras, 16- and 17-game eras, international games, overtime formats, so 2045
plays differently from 2027.

### 10. Expansion and relocation hooks (stay later, 01 D16–D17)
- The **annual meeting is where owners would vote** on expansion and relocation (same 3/4 rule).
- **One league timeline** (genre review 1.1): dated events for TV talks and deals (#17), rule changes and their
  effective dates, schedule changes, stadium openings. Expansion and relocation later become two more event types
  on it.
- TV money is per team = deal ÷ teams, so expansion dilutes it unless the deal grows (#17 math already per team).
- Set history is per slot (01 F23), so an expansion team is a new slot with an empty past.

### 11. Settings
- **Rule changes: Off / Slow / Normal (default)** on the League tab (09 7a). Off = rules never change except by
  Commissioner; Slow = fewer proposals and a higher bar. **Locks at save start; changing it later means Commissioner
  mode** (00 §15).
- **Commissioner mode** can also force a change or veto a passed one (08 8.15).

## What you see
| Where | What |
|---|---|
| **To-do** | "Committee proposals published (3)" FYI at the combine; "Annual meeting: vote on 3 proposals" Decision (a stop only when there is a vote); AI lobbying calls |
| **Committee card** (one page, opened from the to-do or League → News) | Each proposal: plain-English change, the rule from → to, the trigger ("returns fell to 31 %"), **what it would change for you** (your affected players with their roles), league office stance, AI leanings in words with confidence meters (09 6g), sponsor, your vote. Lobby buttons beside each undecided team |
| **Results** | Tally per proposal, how each team voted, and "in force from the 2029 season" |
| **Front Office Handbook** (09 6f) | The rulebook from the active rules, a **"Coming next season"** section, and rule history by season |
| **State of the League report** (offseason, after awards; one report a year) | Rule changes and their measured effect, scheme shares and success, carousel trends, the cap outlook (#17), schedule changes. FYI only |
| **Almanac** (00 §16) | Eras marked: games per season, kickoff and overtime rules in force |

## AI teams
- Vote, propose and lobby as in sections 2–4, with the same calls and promises.
- Re-value roles at the announcement (analytics GMs) or after a season (old school) (section 5).
- Plan for changes a season ahead: an AI team facing a kickoff change that favours returns drafts or signs a
  returner; one facing a press-coverage crackdown stops paying press corners.
- Copy schemes and coach profiles with the trend terms (sections 7–8); counter when a scheme dominates.
- Volunteer for international games by owner motive and roster travel tolerance.

## Interactions
- **#17 Cap changes:** revenue proposals ride with TV talks; extra games and international games feed the TV jump.
- **#9 AI valuation:** positional value nudges and scheme-fit demand change prices.
- **#10 League moves and news:** committee results, trends and carousel lines become news.
- **#13 Staff loop:** coach salaries for hot profiles.
- **#20 Enhanced soak:** checks below.
- **06 owner (U3, U4):** owners vote on revenue items; a meddling owner can instruct you.
- **Rulebook upkeep:** each catalogue entry points to its rulebook.md section; a rule enters the catalogue only when
  the sim reads it.

## Soak checks (feed #20)
Over 30 seasons × several seeds:
- Proposals per year 2–4; **passed changes 3–8 per decade**; some years none; a rule flipped back within 5 years
  rarely (< 1 per 30 seasons).
- League scoring stays in its band over 30 seasons (the committee's loop holds it).
- Return rate and returner value move with the kickoff rule in force.
- **Scheme diversity:** no offensive family above 50 % of teams for more than 5 straight seasons; at least 3
  families with 3+ teams every season; the champion's scheme share rises then falls within ~6 seasons.
- **Dynasties:** longest run of titles by one team; titles by the top team over 20 seasons (targets set with #20).
- International games and extra games never break travel rules (no back-to-back transatlantic trips).

## Build notes
- **Data:** `rules/committee.json`: the catalogue (rule keys, steps, triggers, who-benefits tags, role nudges,
  league stance, ratchet flag, cooldown), supermajority, calls per year, proposals per year. `schemes.json`: a
  counter table. Calendar events: proposals published, annual meeting, effective date.
- **State:** active rules by season (the `Rules` data gets a dated history), pending changes, votes and
  promises, scheme share and success history, hiring fashion terms.
- **Code:** triggers from league stats (season stats already exist for the soak), AI vote and lobbying, applying
  the `Rules` patch at the new league year (the same mechanism Modern pro uses: a patch over a base), schedule
  generator reading the season's games and international slots, hiring score terms (with the carousel build).
- Rule changes need no new sim code by design.

## Questions for Rob
1. **Changes take effect the season after the vote** (voted March Y, in force season Y+1)? _Recommended: yes —
   "announced a season ahead" (01 E21) and time to adapt._
2. **Supermajority 3/4 of teams?** _Recommended: yes (24 of 32), scaled for other sizes._
3. **Lobbying = 3 calls a year plus vote-swap promises, success from reputation, credibility and relationship
   (no points)?** _Recommended: yes._
4. **You may sponsor one proposal a year from the catalogue?** _Recommended: yes._
5. **Cap and contract rules never voted?** _Recommended: yes — no CBA, so nobody can agree them._
6. **An extra regular-season game only through TV talks, hard limit 18?** _Recommended: yes._
7. **International games: league asks for volunteers, then rotates (once in 4 seasons max)?** _Recommended: yes._
8. **Scheme counters only through coach preferences, hiring and the sim (no hidden "league familiarity"
   modifier)?** _Recommended: yes — keeps results from the sim; revisit if the soak shows one scheme stuck on top._
9. **Setting "Rule changes: Off / Slow / Normal", default Normal, locked at start?** _Recommended: yes._
10. **New stadiums stay with stadium projects (later), with only the dated-event hook now?** _Recommended: yes._
11. **Consistency:** extra regular-season game timing: #17 says the extra game is "sold with" the TV deal and shifts
   its jump odds; #18 votes it at the annual meeting and applies it the season after the vote, so a game voted while
   talks are open (March E−1) would start in season E, a year before the new deal's money (cap E+1). _Recommend: an
   extra-game vote is held while talks are open, raises the jump odds, and takes effect with the new deal's first
   season (E+1): the one exception to "the season after the vote"._
12. **Consistency:** analytics GMs applying rule-change nudges at the announcement (§5) is a third definition of the
   analytics scale (#9, #14). _Recommend: one combined list (see #9 / #14)._
