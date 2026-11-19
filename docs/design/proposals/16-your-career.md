# #16 Your career after a firing — proposal

_Status: proposal for Rob's review (2026-11-18). Group 8 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today

**Designed (docs):**
- **Your role:** franchise mode is the main mode; **you are the President of Football Operations**, answering only to
  the owner and board (02 #24). Setup step 1 is "You: your name as President of Football Operations; background
  traits nice to have later" (09 7b).
- **Your career (02 #25; 00 §14):** "reputation; a warning before firing; being fired continues the save; rival
  approaches; interest elsewhere hurts your standing". **"How the job market works after a firing is not designed
  yet."** 02's pool review keeps "Rival approaches, job applications".
- **The owner:**
  - personality on 5 scales, shown as words (06 U3);
  - goals in tiers plus a multi-year vision (06 #2);
  - **standing** as a 5-step label and arrow (06 U4);
  - **emergency meeting at Low** (06 O1; 00 §14);
  - **fired after a spell at Very low or a severe miss** (06 U4; 00 §14);
  - an end-of-season review (06 O1);
  - at most 2 one-off conversations a season, whose conditions become goals (06 O2).
- **Behavioural reputation:** tracked patterns turn into front-office tags that move agents, free agents, AI GMs and
  media (03 R4; 00 §13).
- **Setup:** the team card shows market size, owner personality and expectations, cap space, roster grade, key people
  and a tag such as "Rebuild" or "Cap hell" (09 7b step 4). A "you've just been hired" Black Monday start is a
  possible later option (09 7b).
- **Career timeline view** for players and coaches (07 7.10).
- **AI GMs** are people with a 7-scale philosophy (03 #39, B9).

**Built (code, `owner.cpp`, `owner.json`):**
- **Standing:** 0–100, starting at 55, moving weekly toward a target set by results against last season.
  - Impatient owners and big markets move it faster.
  - Labels: Very high 80+ · High 60+ · Neutral 40+ · Low 20+ · Very low.
- **Emergency meeting:** the first time standing reaches Low in a season. The owner says "win 2 of the next 4";
  missing it costs −8.
- **Firing:**
  - mid-season, after 6 game weeks at Very low (+1 per 5 patience), if the GM has had at least 2 seasons;
  - **or at the review**, if standing is Very low and the primary goal was missed.
  - The review runs at `season_end` (after the championship, about 30 days before the new league year), not on
    Black Monday.
- **`fire_gm`:**
  - clears the GM (and, half the time, the head coach) and **generates a brand-new GM on the spot**: no interim, no
    search, no pool;
  - rerolls the team's philosophy (stored on the team, not the person);
  - resets standing to 55 and the owner fog;
  - draws a fresh vision next league year.
  - The fired GM stays in `st.staff` with no team, and is never hired again.
- **League start:** each GM has served 0–6 seasons, so clocks are staggered.
- **Soak:** "**GMs fired a year**" target **2–7** (hard limit 12); the comment says "about 5–7 coach / GM changes a
  year" (`franchise_soak.cpp`).
- **Reputation tags:** per **team** (`reputation.json`: "the league reads what a team (and its GM) actually does").

**Gaps and conflicts:**
- **Which seat is fired.** On AI teams the decision-maker is the AI GM. On yours, **you** sit above a GM who is your
  number two (02 2c). `fire_gm` fires the "General manager" staff role, which would fire your GM, not you.
- **Warnings aren't guaranteed.** A bad review can take standing from Neutral to Very low in one step (primary −18,
  secondary −7, vision −15). It can then fire you with no warning that season, against 02 #25's "a warning before
  firing".
- **Review timing.** The review runs at `season_end`, but 09 Seg 4 lists the owner review before Black Monday (the
  day after the regular season). The job market's timing depends on this.
- **Not designed anywhere:** an unemployed phase, offers, interviews, a résumé, a personal reputation, your contract.

## Principles
1. **Being fired is a chapter, not a game over.** The save always has a way back.
2. **Same market as the AI.** Every open seat is filled from one pool (fired GMs, assistant GMs, directors of player
   personnel, you), judged the same way. AI owners follow the same rules for you as for them.
3. **Your record speaks.** The résumé is facts (public). Reputation is the league's read of them, a word with an
   arrow. Owners weigh it by their personality.
4. **Owners are people you can read.** Their personality is shown as words, a little fogged (06 U3). Reading them
   well wins interviews; promises you make there become your goals.
5. **Looking elsewhere has a price.** Interest in other jobs hurts your standing (02 #25). Approaches follow the same
   permission logic as coaches (00 §7).
6. **No warning, no firing.** You always get a warning before you're fired.
7. **No chores.** The job market appears only when you're out of work or someone approaches you.

## The design

### 1. Your seat, your contract
- **One seat per club: the head of football.**
  - On AI teams the AI GM holds it, with his philosophy (03 B9). The philosophy **moves onto the person**, so it
    travels with him between clubs.
  - On your team you hold it as **President of Football Operations**, with a GM below you (02 2c).
  - Owner firing (`fire_gm`) always targets the seat holder.
- **Your contract:**
  - **years only**, 3–5, set by the offer (§4); **no salary** (you have no money to spend; Q3);
  - "the owner gives at least 2 full seasons" (`minSeasons` = 2) shows as your **guaranteed tenure**;
  - the **grace period** for a new hire belongs to #15 (owner model) and is referenced, not redefined, here.
- **Extensions:** at the review, an owner whose standing for you is **High or better** offers 2–3 more years when you
  are in your last 2 years.
- **Expiry:**
  - at Neutral, he offers 1 year;
  - at Low or worse, he **doesn't renew**. That is a soft firing with no reputation penalty beyond the record.
- **Last contract year:** from the day after the regular season you may talk to other clubs **without permission**,
  like an out-of-contract coach (00 §7).

### 2. Warning and firing
- **Rule:** you are fired only after a **warning in your current spell at Low or Very low** (#15 §6's rule;
  consistency review, was "in the last 12 months").
- **What counts as a warning:**
  - the emergency meeting at Low (06 O1; code: "win 2 of the next 4");
  - **or** a **final warning** at the review.
- **The final warning:** if the review's result would fire you but no warning came in this spell, the owner gives a
  final warning instead: a short condition from #15 §6's worst-area table (e.g. "win 6 of the first 10"), which
  becomes a goal like an O2 condition. _(Consistency review: "plus standing set to the top of Very low" dropped,
  because #15 derives overall standing from its areas.)_
- **Firing moments** stay as in code: a spell at Very low in season, or the review. **The review moves to the day
  after your club's last game** (Black Monday if you miss the playoffs; the day after your exit otherwise; Q4). This
  puts firings on the real calendar and in the carousel.
- **When you're fired:**
  - The firing is logged on your résumé ("Fired, 2031: 21–45 in 4 seasons").
  - It arrives as a to-do **Story** item, then a short screen (no pop-up instead of a screen, 09 principles) with:
    the owner's reason; your record there; what happens next.
  - You leave the club and its screens become read-only (§3).

### 3. The unemployed phase
- **What you keep:** your résumé, reputation and personal tags, **your notes and shortlists** (notes follow the
  player, 09 6d), delegation presets, settings.
- **What you lose:** the club's scouting knowledge. Fog is per team (00 §8), so you see **public information only**:
  - box-score stats, the public consensus board and the public WP and EP tables (#14);
  - fogged grades and team words at the public level.
- **Screens:**
  - **Team, Staff, Scouting, Transactions and Business are greyed out.**
  - **League stays.**
  - **Home** keeps its calendar, now showing job-market dates (carousel, interviews, offer deadlines) and every
    game.
  - A **Job market** screen opens (§4); it runs as a live event during the carousel (09 6g, 1 day a step).
- **Time:** Continue stops only on job events (an invitation, an offer, an approach, Black Monday). **Sim to the next
  hiring cycle** fast-forwards (09 Seg 1's Fast-forward and its confirm).
- **Sitting out:** you may decline everything. A season out:
  - **clears the "just fired" penalty** (§5);
  - costs a little "out of the game" each further season (−1 reputation step after 2 seasons out, −2 after 4).
- **The guarantee (keeps the save alive, Q2):**
  - in every hiring cycle with an opening, **at least one club interviews you**;
  - after **two cycles without a job**, the least attractive open seat **offers you the job** (or the first seat to
    open after that).
- **Fired mid-season:** the openings created then are run by an interim (the AGM or director of player personnel)
  **until the club's season ends**. The search opens when the club's season ends; no president is hired mid-season
  (Q5).
- **Retiring:** a "Retire" action ends your career. The save becomes a read-only league to browse (Commissioner mode
  can take a club, 09 7a). It is shown with a confirm.

### 4. Openings, interest, interviews, offers
**Openings:**
- seats whose holder was fired (soak 2–7 a year);
- plus GMs who **retire or resign** (AI GMs age and retire like staff, #13 §7);
- plus non-renewals.

All of them appear on the Job market screen and in the Black Monday firings list (front-office toggle, #13). Each
opening shows the team card from 09 7b step 4: market, owner personality and expectations (words, fogged by how much
the league knows), cap space, roster grade, key people, tag; also status (interim / interviewing / filled), the
public candidate rumours, and your **interest in them** as you see it.

**The flow (the 09 5h shape, from the other side):**
1. **Interest.**
   - **Unemployed:** you **express interest** in any opening (no cost).
   - **Employed:** see §6.
   - A club may also **approach** you (invite you).
   - Approaches come from clubs whose owner ranks you in their top 3.
2. **First interview** (virtual). The owner asks **3 questions**, answered by choosing one of 3–4 replies (the press
   conference model, 05 S6), e.g.:
   - "What's the plan for this roster?" (Rebuild · Retool · Win now)
   - "Our head coach?" (Keep him · Evaluate him for a season · Hire my own)
   - "How involved should I be?" (Hands-off · Regular updates · Your say on big moves)
   - "What do you need from me?" (Patience · Facilities money · A bigger staff budget · Nothing)

   Answers are scored against the owner's 5 scales (06 U3). The questions and the owner's words tell you what he
   values. Reading him right wins.
3. **Second interview** (in person) for the shortlist: the owner (and, for a meddling owner, his president of
   business operations) checks fit on one or two of your answers. Contradicting your first answers costs fit.
4. **Offer.**
   - **Contract years:** 3–5, by the owner's patience.
   - **The first season's goals:** the owner's usual set (06 #2), **and your plan answer becomes the first vision**
     ("Rebuild" gives a 3–4 season rebuild vision, "Win now" a 2-season playoff vision; drawn from `owner.json`
     visions whose `when` fits).
   - **Conditions from your answers:**
     - "Keep him" means you can't fire the head coach in your first season without a standing cost;
     - "Your say on big moves" means the owner gets an O2-style yes / no on trades of first-round value.
   - A **reply deadline** (2–3 days in the carousel).
   - Several offers can be open at once. Accepting one withdraws you from the rest.

**How owners rank candidates** (same formula for AI candidates):

**score = résumé fit (by owner personality) + interview fit + reputation tags − just fired − out of the game**

| Owner leaning (06 U3) | Weighs most |
|---|---|
| Impatient · win-now | recent win share, playoffs, turnarounds |
| Long-term horizon | development, draft hits, young core, stayed within cap |
| Profit motive | cap health, profit goals met, revenue growth |
| Pride motive | titles, deep runs, identity built |
| Meddling | candidates who answered "Your say on big moves" |
| Spender | candidates who ask for budget (and big names) |

- **Market size:** a big market adds weight to reputation (pedigree).
- **Just fired:** a penalty that fades over one season.
- **Out of the game:** see §3.
- **AI candidates:**
  - assistant GMs and directors of player personnel from other clubs. These are **promotions, which can't be
    refused** (02 E2, applied to executives as 03 B7 does);
  - unemployed former GMs;
  - other clubs' GMs in a lateral move, with permission.
  - All are subject to the contact rule (#13 §6: nothing during the regular season).

### 5. The résumé and your reputation
**The résumé** (public facts, one row per job, totals at the bottom):

| Area | Lines |
|---|---|
| **Record** | seasons, W–L, win %; division titles, playoff trips and wins, conference titles, championships; **turnaround** (win share in your seasons vs the season before you arrived) |
| **Owner** | goals met by tier, visions met, how the job ended (fired / not renewed / resigned / left for another job / retired) |
| **Development** | own picks who became starters (8+ starts), Pro Bowl and All-Pro players you drafted, **draft hit rate by round vs league average** (from hindsight, 09 5g), young players' growth vs league (a percentile) |
| **Cap health** | mean dead money (% of cap), cap space and next-year commitments **when you left**, roster age when you left |
| **Hires** | head coaches hired and their records under you, coordinators who became head coaches elsewhere (your tree), staff-hire picks earned (03 B7) |
| **Behaviour** | **personal reputation tags** (03 R4 patterns counted for the decisions you made, across clubs) |

- **Reputation** = the league's read of the résumé, **recent seasons weighted most** (half-life about 3 seasons).
  Shown as a **5-step word and an arrow**: **Tarnished · Unproven · Respected · Highly rated · Elite** (wording for
  backlog #24). A new save starts **Unproven** unless setup later adds backgrounds (09 7b).
- **Tags:**
  - **Personal tags follow you** ("Keeps his word", "Lets stars walk"…), with the same thresholds and effects as
    `reputation.json`, applied to agents and free agents at your new club (Q1).
  - **Club tags stay with the club** and fade over 3 seasons as now.
  - On your first day, agents read a blend: half your personal tags, half the club's.
- **AI GMs** get the same résumé and reputation, so owners compare like with like. Generated GMs at league start get
  **a short generated past** (seasons at other clubs drawn from the set history) so the first carousel has records to
  read.

### 6. While employed: approaches and interest elsewhere
- **Contact rule (as coaches, 00 §7):** nothing during the regular season. From the day after the regular season,
  other clubs need **your owner's permission** to talk to you, unless you're in your last contract year (§1).
- **An approach** arrives as a to-do Decision: "Chicago asked your owner for permission to talk to you". The owner's
  answer shows first:
  - Granted when standing is Low or worse ("go ahead") or you're in your last year.
  - Otherwise by personality: a patient, pride-driven owner refuses more often.
  - If granted, you **Listen** or **Decline**.
- **Listening** costs standing: **−4** to #15's **Conduct and culture** area (placeholder), ×1.5 for a pride owner, ×0.5 when standing is already Low. A
  leak to the media also costs media approval (chance by the owner's involvement and your PR director, 06 U2).
- **Declining publicly** ("I'm staying"): +2 in that area and a small media +.
- **Applying elsewhere** (expressing interest yourself): you must **ask your owner's permission** first. Asking costs
  **−6** in the same area (pride ×1.5). If refused, you stay; the cost stays.
- **Taking the job:** you leave at once. No compensation passes between clubs (Q6). Your old club's AGM is interim,
  then the owner hires from the pool.
- **The standing breakdown** (#15) shows "interest elsewhere" as one − line, never a number.

### 7. Taking a new job mid-save: what you inherit
| Thing | What happens |
|---|---|
| Roster, contracts, cap, picks | As they are |
| Staff | As they are. Contracts are fully guaranteed; firing pays out (09 5h). The fired GM's seat holder is gone, so **the GM job (your number two) is open**. The AGM is interim, and you hire in this carousel |
| Head coach | Kept, unless the owner fired him with the old GM (code: 50 %) or you answered "Hire my own" |
| Owner | Personality fog resets (as code, `seasonsKnown` = 0). **Standing starts at the start value with #15's grace period.** Goals: his usual set plus your interview vision and conditions |
| Club reputation tags, team identity, history, fans, facilities, budget | The club's: unchanged |
| **Promises to players** made by the previous regime | **Carry over as the club's.** Breaking one costs **half** the usual credibility in your first season ("the old regime's promise"), full after |
| **Player tags** (03 R2) | You may **clear any tag in your first 30 days at no credibility cost** (a new regime's clean slate); after that the normal rule applies |
| Scouting knowledge | The club's (per-team fog). Your old club's knowledge stays there; your notes come with you |
| Delegation and settings | Yours |
| Your old club | Its interim runs it; the owner hires an AI GM from the pool in the same carousel. Your open promises there become the AI's to keep |

### 8. Starting a save
You start in the seat, newly hired (tenure 0; the code's 0–6 staggered tenure applies to AI teams only), with
reputation Unproven and an empty résumé. A **"just hired" Black Monday start** (09 7b) remains a later option and
would use §4's interview as its intro.

## What you see
- **Your page** (opened from your name on Home's owner card; the same shape as a coach page, 09 6b):
  - **Header:** name, title, club, contract years, reputation word and arrow, personal tags.
  - **Résumé** tab: the §5 table, every line a link.
  - **Reputation** tab: Why? with + / − lines (recent results +, fired −, out of the game −).
  - **Career timeline** (07 7.10): jobs, titles, firings, notable hires and picks.
  - **Job market** tab: only when unemployed or approached.
- **Job market screen** (unemployed; a live event during the carousel):
  - main area: the openings table (shared table, 6d) with team card columns;
  - context column: (1) status (your reputation, offers open), (2) ticker (hires and firings around the league),
    (3) To-do (invitations, offers, deadlines) · Rumours.
  - An interview runs as a short screen with the owner's questions and replies (press conference look, 05 S6).
- **Employed:**
  - approaches and permission answers as to-do Decisions;
  - the owner card on Home adds "interest elsewhere" to standing's Why? when it applies.
- **The firing screen and the final warning:** short screens with the reason, the record and the next steps
  (condition, date).
- **Front Office Handbook:** Systems entry "Your career" (warning, firing, the job market, reputation; factors, not
  formulas).

## AI teams
- **AI GMs are persistent people** with résumé, reputation and philosophy. Fired AI GMs join the pool; owners hire
  from it by the §4 formula. Philosophies move with their holders, so a club's style changes when its GM changes
  (as now, but by a person, not a reroll).
- **AI GMs:**
  - retire (age 60+, success, burnout), adding openings;
  - are approached after the regular season, as you are;
  - move to bigger seats when owners rank them first (lateral, with permission).
- **Interim:** an AI GM fired in season is replaced by an interim (AGM or director of player personnel) until the
  club's season ends. The code's instant new hire goes.
- **Staff-hire picks (03 B7):** paid when an AGM or director of player personnel you developed (#13 §5 definition)
  becomes a GM elsewhere.

## Interactions
- **#15 Owner model:** the grace period, standing broken down by area, visible expectation and pushing back on goals
  are #15's. This proposal uses its grace period for a new hire, adds "interest elsewhere" as a standing line, and
  turns interview answers into goals. **Review timing (Q4) affects #15.**
- **#13 Staff loop:** the same reputation, résumé, contact and permission machinery for executives; GM retirements
  and pool exits; staff-hire picks.
- **#14 Analytics:** your head coaches' decision grades feed the "Hires" line.
- **#10 League moves and news:** firings, hires and your approaches become news with the real "why".
- **#24 Wording:** the reputation ladder words.
- **03 R4:** personal tags alongside club tags.
- **07 7.10:** your career timeline.
- **Difficulty (08 I3):** owner patience (management difficulty) sets firing speed as now. The job market's guarantee
  and scoring are **the same at every difficulty** (Q7).

## Soak checks
| Check | Target (placeholder) |
|---|---|
| GMs fired a year (existing) | 2–7 (hard limit 12) |
| Seats opened a year (fired + retired + resigned + not renewed) | 3–9 |
| New GMs who held a GM seat before (retreads) | 20–45 % |
| New GMs promoted from AGM or director of player personnel | 40–70 % |
| Mean GM tenure | 4.5–8 seasons |
| Fired GMs rehired within 2 cycles | 25–50 % |
| Seats left with an interim past the combine | 0 |
| Warnings before every firing | 100 % (invariant) |
| **User proxy:** a scripted "you" with a median résumé fired at random, interviewed in the next cycle / hired within 2 cycles | ≥ 95 % / 100 % (the guarantee) |
| A GM's style carried with him: his old and new clubs' trade and draft behaviour correlate | positive (sanity) |

## Build notes
- **Owner and firing:**
  - Separate **the seat** from the GM staff role: on your team, `fire_gm` fires you, not your GM.
  - Move `philosophy` from `TeamFile` onto the person.
  - `fire_gm` stops generating a fresh GM: the seat holder joins the pool, an interim takes over, and the search opens
    when the club's season ends.
  - Add the warning rule (last 12 months) and the final warning.
  - Run the review per team on the day after its last game (`owner_review` runs at `season_end` today).
  - The `startTenure` stagger applies to AI teams only.
- **People:** résumé records (per person, per job: seasons, results, goals, development, cap, hires, how it ended);
  reputation score and word; personal tag counters. Generated pasts for league-start GMs.
- **Job market:** openings list; the carousel live event (shared with #13) takes executive searches; interview
  questions as data (`owner/interviews.json`: questions, replies, scale weights); offers and deadlines; the guarantee.
- **Unemployed mode:** no club; Team / Staff / Scouting / Transactions / Business greyed; public-only fog view;
  Continue stops on job events; Fast-forward to the next cycle; Retire.
- **Inheritance:** promises at half credibility in the first season; the 30-day tag clean slate; the GM vacancy.
- **Saves:** your page and résumé are part of the save, versioned like everything else (09 7c).

## Questions for Rob
1. **Personal reputation tags follow you** to a new club, while club tags stay with the club (agents read a 50 / 50
   blend at first)? _Recommend: yes. Behaviour belongs to the person; history belongs to the club._
2. **The guarantee:** at least one interview every cycle with an opening, and an offer from the least attractive seat
   after two cycles without a job? _Recommend: yes. "Being fired continues the save" shouldn't dead-end._
3. **Your contract** in years only, with no salary? _Recommend: yes. You have no personal money, so a salary would be
   a pointless number (06 #18, "no pointless knobs")._
4. **Owner review timing:** each club's review on the day after its last game (Black Monday for non-playoff teams),
   instead of after the championship for everyone? _Recommend: yes. Firings then land where the carousel is. Settle
   it together with #15._
5. **No mid-season president hires:** an interim runs the club until its season ends? _Recommend: yes (pro norm; it
   keeps the market to one window)._
6. **Leaving under contract** with your owner's permission, with **no compensation** between clubs? _Recommend: yes,
   kept simple._
7. **Difficulty leaves the job market alone** (only owner patience changes firing speed)? _Recommend: yes._
8. **A warning in the current spell at Low or Very low before any firing** (#15 §6), with a final warning at the
   review when none came? _Recommend: yes. It makes 02 #25's "warning before firing" a rule the code can check
   (consistency review: was "in the last 12 months"; aligned with #15)._
9. **Reputation words:** Tarnished · Unproven · Respected · Highly rated · Elite? _Recommend: yes, pending backlog
   #24's wording pass._
10. **Consistency:** warning rule: this proposal said "a warning in the last 12 months"; #15 says "a warning in your
   current spell at Low or Very low". Aligned here to #15's rule, and the final warning is now a condition from #15's
   worst-area table ("standing set to the top of Very low" dropped, since #15 derives overall standing). _Recommend:
   #15's rule._
11. **Consistency:** "interest elsewhere" needed an area in #15's breakdown: listening, asking and declining now move
   #15's **Conduct and culture** area (added to #15's table). _Recommend: yes._
12. **Consistency:** two proposals make exceptions to 03 R2 "breaking a tag costs credibility": #6 Q5 (no cost with
   him and his agent when he publicly demanded the trade) and #16 §7 (a new regime clears any tag in its first 30
   days at no cost; inherited promises at half credibility in year one). _Recommend: approve both together, each
   limited as written; both change an approved rule, so they need Rob's call._
13. **Consistency:** reputation words: #16 defines **Tarnished · Unproven · Respected · Highly rated · Elite** for
   you; #13 gives coaches a reputation "shown as words" with no ladder. _Recommend: one ladder for every person (you,
   GMs, coaches), #16's; added to #13's text and #24's state table._
14. **Consistency:** owner review timing: #16 Q4 moves each club's review to the day after its last game (Black
   Monday if it misses the playoffs), which fits 00 §2's order (review, then Black Monday); #15 sets next season's
   goals at the review. _Recommend: yes, one rule in both: goals and the expectation's first read at that review,
   fixed at camp opening (#15 §3)._
