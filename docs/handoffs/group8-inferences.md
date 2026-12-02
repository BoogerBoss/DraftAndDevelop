# Group 8: choices made while building (management session)

_Where the brief and proposals left room, what I chose and why. Brief: `docs/handoffs/group8-staff-career-brief.md`._

## M0 (approved 2026-11-26)

- Rob approved the plan in `group8-m0-person-plan.md`: one id, the person layer copied once at retirement, a shared
  block for group 8's new fields. He didn't answer the optional agent path (item 6), so **it stays out** until he
  says.
- Rob's note: not every retiree goes into coaching, only the few #13's odds pick (about 10–20 a season). The plan
  says so.

## M1: #95 coach tendencies

**Where the tendencies live: the one list.** The four coach-only tendencies (Run or pass, Tempo, Trick plays, Coaching
style) are added to the players' tendency list (`data/players/ratings.json`), flagged `coach`, and appended last.
Everyone carries the whole list: players (the four asleep: hidden from exports and scouting notes, read by nothing)
and staff (`Staff::tendencies`, the same vector). A coach's Aggression and Patience are therefore literally the players'
tendencies. This vector is the M0 "shared block" for tendencies.
- Appending last, and skipping the generator's dropped rolls for the four, keeps every player's other tendencies
  and the whole generator stream as before: the same players come out of the same seed.

**Seeding (T2).** Coaches have their own source table (`coaches.sources`). The personality leans follow the
proposal. Run or pass and Tempo lean on his best-known scheme (air raid and spread pass and hurry; power and zone
run), since staff have no preferred-scheme field. Tempo also leans against his own Patience, and Trick plays a
little with his Aggression. A coach's player-only tendencies (Throws deep and so on) seed from the players'
personality sources and stay frozen.

Tuned to about 1 in 6 at each end, on the 32-team league:
- The roll is wider than players' (4.6; 5.2 for Run or pass, 5.0 for Tempo, which have less personality in them).
- The base is 10.5, not 10: the ends (5 or less, 16 or more) are five values each, centred on 10.5. At 10 the low end
  always had more coaches.
- Patience and Coaching style are re-centred by one point each (`baseBy`): coaches' personalities run competitive and
  professional, which had pushed Patience low and Coaching style high.

Seeded, every end is 12–21 %, and the same after 4 seasons of drift.

**No saves to migrate.** T2's "existing saves" mapping (Taskmaster to style 15–18, and the rest) has nothing to act
on: main has no stored saves (a World is built from its seed), and proto/ui's saves replay from seed and commands,
so they rebuild with the new rolls (the load check will say the game changed, as after #94). **Not built.**

**The old traits' other effects, and whose value counts.** The traits were summed over every coach who had one. A
tendency is on every coach, so summing would multiply the effect, and each effect now reads one coach:
- **The head coach's coaching style:**
  - practice fatigue (×0.92 to ×1.12);
  - the growth lean (+0.06 coaching input at Taskmaster, the old trait's);
  - a strict room for conduct (style 13+, "Demanding");
  - the morale lean (+2 influence on reactions at Player's coach, the old trait's);
  - coach fit;
  - team talks.
- **The defence's play-caller's aggression:** the game plan's blitz lean (±0.05, the old traits' size).
- **The offence's play-caller's run or pass:** the plan's pass lean (±0.03, the old Aggressive / Conservative pass
  size; the brief moves the pass lean off aggression).
- **Each coordinator's aggression:** his unit's default dial: OC for the QB dial, DC for the defence's, the special
  teams coordinator for the returners'. Carriers have no coordinator named in T5 and stay as before.
- **The head coach's patience:** the depth chart's keep-the-starter margin (×0.4 to ×2 of today's 2 points) and how
  long a rookie waits for a starting job (from 1 point sooner to 2 points later). The chart has no "bad games before
  benching" rule to scale (it grades by ratings), so patience works through the margin and the rookie wait.

**The straight line is zero at 10** (the tendency's "neither end"), the same size at the ends as the old traits.

**Coach traits now 0–2.** With 4 of 12 traits gone, rolling 1–2 from the remaining 8 would make each of them (Teacher,
QB whisperer, Motivator...) about 1.5 times as common, and development would rise league-wide. `traitChance` 0.67
keeps each remaining trait about as common as before; a coach may now have none.

**Team talks.** The old rule: a Taskmaster always turned a rally into a demand. Now the chance of a demand over a rally
rises from 0 at style 10 to certain at 20, and an easygoing coach (below 10) may rally after a heavy loss instead of
demanding, with the same odds the other way.

**GMs (T1, open point settled by Rob).** A GM's Aggression is read from his philosophy's `aggressive` scale (the store
it always had); nothing it does changes. On screen it uses the tendency's words; the key in the philosophy data stays
`aggressive`.

**Drift (T3).** Coaches drift every off-season (the same ±1 cap and roll as players), on the six read tendencies only:
- a little toward the middle with experience;
- toward his personality's lean, but weakly (0.01 of the gap). At players' 0.1 the pull erased each coach's own roll
  and halved the ends within 4 seasons. Coaches seldom leave the league until M2's market, so there's nobody new
  to refill them, and a coach's roll is part of who he is. The pull now follows his personality's slow change;
- a young assistant (under 40, not the head coach) toward his head coach's value (a position coach toward his side's
  coordinator), times his coachability.

"Results" (a gamble that cost or won a game) **isn't built**: management has no 4th-down or 2-point record per game
until the sim plays the league (the bridge); noted in the data.

**Players' pull toward their coaches (T4, T7).** The push is `playerPull` (0.4) × the gap to the coaches' blended
value / 9.5 × his coachability share, on top of #74's pushes. The blend by tendency:
- **Aggression and Patience (shared):** head coach 40 %, his side's coordinator 40 %, his position coach 20 % (#74's
  influence blend).
- **Asleep:**
  - Run or pass and Tempo: his side's coordinator;
  - Trick plays: the play-caller and the head coach, half each;
  - Coaching style: the head coach 60 % and the position coach 40 %.

**To the sim.** The coaching record carries the head coach's aggression and patience, and the callers' run or pass,
tempo and trick plays.
- The head coach's aggression now reaches the sim as `HeadCoach::aggression` (×5, as the ratings: 10 is the sim's
  50). Before this it stayed at the sim's default 50 for every team.
- The rest wait for Part S's fields (the sim accepts them when they exist).
- **For Part S:** management's game plan already carries the play-caller's run or pass as ±3 points of pass rate,
  the size the old trait had. If Part S adds its own ±8 % run share in the sim from the same value, the two would
  stack. One of them should own it; say which.

**The soak checks (brief):**
- coaches at each end of each tendency (ok 11–22 %);
- players' mean aggression, last season minus first (ok ±0.5);
- practice fatigue from coaching, league mean, within 1 % of the old traits' mean. That mean was measured on main
  before #95 (1.01 over three 32-team leagues) and is kept in the data as `oldFatigue`.
- The 4th-down go rate needs the sim, so it was measured with a probe: every pairing of an 8-team league, 6 games
  each, through the bridge, with the seeded head coaches against every head coach at 10 (today's 50). The go rate
  moved −4 % (18.8 % vs 19.6 %) and −1 % (18.9 % vs 19.0 %) in two leagues, inside the 5 %; the pass share didn't move.

## M2: #13 staff loop

**M0's one person, built.** A retiring player the odds pick (#13 section 7: base 4 %, ×2 leadership 75+, ×1.5 mental 75+,
×1.5 eight seasons, ×1.3 competitiveness 15+, ×0.5 professionalism 8 or less) becomes a staff record **with his player
id** at the retirement step, straight into the pool. Kept: name, age, personality, mind traits, schemes, the shared
preferences, and the whole tendency list (the four asleep wake up). His ties need nothing: they're stored by id. New:
job ratings from the generator, then teaching 5–10, his side's knowledge 7–11, influence +2 for a fine career; his
group's slider 14–18 by seasons played and his side's other groups 8–12 (#95 T8); his career history gets his playing
years club by club. Everyone else retires as before. The agent path stays out.

**Group sliders: stored beside the 24 ratings, not added to them.** The design counts 33 ratings; the code keeps the
9 sliders in their own map so nothing that reads ratings by index moves. Rolled on their own stream, keyed by his id.
The design's rule (`teaching × (1 − (20 − slider) ÷ 30)`) would cut every coach's teaching by about a sixth and with it
league-wide development. So it's measured from a **neutral of 15** (a typical position coach's own groups): a coach at
15 or more teaches as before, below it less (×0.8 at 10, ×0.6 at 5). Never on game day. Read where teaching is read:
the weekly practice grade, individual training, scheme learning.

**QC coaches added:** one per side on every club, at league start on their own stream (the first rung, where most
retired players start). Section 7's other new roles (8 position coaches, AGM, analytics) aren't added: more coaches
change every club's workload and development, and that's a balance change for Rob to ask for.

**Reputation and the market** as section 4. Reputation seeds from his perceived fit + 0.06 a year over 45 + a roll;
each season it moves a third of the way to his record (head coaches and GMs: win share and playoff wins; coordinators:
their unit's rank by points; the others hold until their records exist). The head coach's honeymoon with new players
(#87) now reads his reputation. Pay: the role curve, money lean ±10 %, 62+ ×0.9, the carousel's demand ×0.85–1.2.
Not built: the tax adjustment (clubs have no tax data) and "interest in you" (an offer is at his ask).
Tuned: the head coach's top $16M and the GM's $8M (the table's $20M / $10M put the mean 25 % over the "typical").

**League-start histories (#68):** 1–3 past jobs from the rung below his, oldest first, at other clubs (more often for a
better man) or colleges; coordinators' jobs carry a unit rank from his reputation. A share of coaches played in the
league first (head coaches 30 %, position coaches 45 %), their group's slider 14–18. A GM's past follows his #44
background (scouting, coaching, cap, analytics) with the same effect as before. A **starting pool** of about 80 men out
of work (their last job ended last season) so the first carousel isn't filled by generated people.

**The carousel: no seat is ever empty.** A fired or leaving man stays in his seat until his replacement joins, then goes
to the pool (paid what's left; offsets on). A man who leaves for another club is replaced the same day **from the pool
only**, so one move can't set off a chain. Black Monday (the day after the last regular-season game): AI clubs fire
(a head coach in his second season or later by results; a bottom-six unit's coordinator), decide expiring deals,
the inflow arrives, the pool is topped up to the floor. Then one or two offers a club a day, the head coach first
(a new head coach brings his own coordinators: each goes unless their tie is Good), until camp, when anything open is
filled from the pool. A playoff club's man agrees and joins when its season is over. Your club: the AI never fires
your staff; it fills your openings unless you hire first.
- Readiness (section 5) reads his career history; a man who held the job before needs 1.5 less fit.
- Lateral moves: permission with a 50 % chance (a refusal is a morale reason, once a season). Coach trades and
  "ask for compensation" aren't built.
- Staff-hire picks: three continuous seasons on a club, then a head coach or GM elsewhere: two 3rd-rounders to that
  club (Rob 2026-11-24). `fire_gm` now hires from the pool.

**The yearly life** (at the league year): age; his job's ratings grow toward his potential (0.2 a year by learning,
age and room); decline from 60; play-calling and game preparation fall behind from 50 unless learning keeps him
current; sliders grow by coaching a group and drift up toward the head coach's; clinics land. Retirement from 58;
the pool thins after two seasons unhired.

**Staff morale** (S1, S2, S11): dated reasons (results weekly, control, career, respect, pride, promises) plus standing
ones read live (pay, last year of his deal, the hot seat, not running his scheme, overloaded or given too little, a
Hostile colleague), each scaled by his matching preference. Control, respect and career reasons also land on his tie
with you, three times the morale size, lasting a season or two. The chain's morale step (×0.88 to ×1.03, halved at
professionalism 16+) multiplies every effective duty rating, so it reaches the sim's coaching record too. Location
isn't a reason yet (clubs have no market or climate data a coach's preference can read). Staff approval: half the ties
with you (3/2/1), half morale (3/2/1).

**Requests, promises, clinics** (S5–S7, S10): raise requests on a trigger (outgrown pay at Black Monday, more
responsibility, rival interest, a breakout) with odds that drop after any request and recover over half a year;
release requests from the Checked out at Black Monday and after the draft. AI clubs answer by the GM's spending and
ruthless scales (key men and a win-now club's coordinators more often paid). Yours stay open 14 days (7 in season),
then your staff decide. Coach promises (play-calling, first in line, hiring control, a facility) are judged a season
later, as #7. Talk (#88) for staff: lands by his tie with you. Clinics: from the day after the draft until camp; +0.6
to the targets at the next league year by learning and age, a second in a year half; AI clubs book about 2–3.

**Player ↔ coach ties** (S3 + scheme fit): played for him, developed him, fairness, a liked coach fired (on his tie with
you), scheme fit (his coordinator). Position coach and coordinator ties feed his morale (a small standing reason) and
his re-signing interest.

## M3: #16 your career

**The seat.** One head of football per club: you on yours (President of Football Operations; your GM stays as your
number two), the AI GM elsewhere. `fire_gm` now fires the seat holder, so on your club it fires you, not your GM. You
are a `You` record (not a staff record): the person page (M4) reads it beside staff. The soaks play every club as AI, so
"you" exists only when a save has a club of yours (or as the soak's scripted proxy, below).

**Warnings (section 2, #15 section 6's rule).** A spell starts when standing reaches Low and ends when it climbs back
above. The emergency meeting is a warning. A review that would fire with no warning in this spell gives a **final
warning** instead: win 6 of the first 10 next season, judged at game 10 (missed: fired then). In-season firings need the
warning too, and nothing fires while the club is already searching.

**The review runs per club the day after its last game** (Black Monday for the clubs out of the playoffs, the day after
the playoffs for the rest; the playoffs are one day in the code). It runs before Black Monday's staff step. The profit
goal reads the season as the books will close (TV money, the season's cash, the operations budget), since the books
still close at season_end.

**The seat's contract (section 1).** At the review: High or better with two years or fewer left, 2–3 more years; at
expiry, Neutral gives one year and Low or worse means not renewed (an opening, no reputation cost beyond the record). AI
GMs follow the same rule; M2's Black Monday re-signing no longer touches an AI club's GM. **AI GMs retire at the review**
from 60 (10 % + 5 % a year, ×1.5 after a title, ×1.3 at Low), not at the league year, so their seats join the carousel.

**Your salary (Q3 as Rob changed it).** Your price is the GM curve at your reputation (the same curve as AI GMs:
$1.5M–$8M, × the market's demand). An offer's years come from the owner's patience (3–5). You may take up to 10 % less,
never more. Your pay counts in your club's football staff budget (the front-office line), so an expensive you leaves
less for staff. Career earnings add up at each league year.

**The search (section 4).** A fired AI GM stays on the books, marked fired, until the new man joins (M2's "no seat ever
empty"). The interim (the director of player personnel; the clubs have no assistant GM) is recorded and shown, and the
club's day-to-day carries on the old plan until the hire. The search opens when the club's season is over:
- the owner ranks everyone;
- he invites his top 3, plus you if you asked and rank in his top 6;
- first interviews by day 3;
- the top 2 meet him again by day 6;
- an offer on day 7, 3 days to reply;
- a refusal goes to the next man;
- the day before the combine, any search still open hires its best man at once.

Candidates:
- the pool (former GMs and others ready for the job);
- every club's director of player personnel (a promotion: no permission needed);
- other clubs' GMs (a lateral move: their owner's permission: yes at Low or in his last year, else about 45 %, less for a
  patient pride owner);
- your number two (a promotion);
- you.

An owner never takes back a man he fired within the year.
- **A GM hired away** leaves his old club an interim from the pool on a one-year deal (a promoted director would leave a
  second hole) and opens that club's search; the interim is a candidate there.
- **How owners rank** (the same formula for you and the AI):
  - reputation, weighted up in big markets and by spenders;
  - the resume read by the owner's leanings:
    - impatient: recent win share, the playoffs, the turnaround;
    - long-term: drafted starters and cap health;
    - profit: cap health and goals met;
    - pride: titles and the playoffs;
  - interview fit;
  - his tie with the man (owners remember);
  - the tree's standing;
  - minus "just fired" (fades over a season);
  - minus "out of the game" (2+ seasons out).
- **Interview questions** are data (`data/owner/interviews.json`). The plan question is always asked, then the two whose
  scales this owner leans on most. The second interview re-asks one of the three; a different answer costs fit.
  - Your plan answer becomes your first vision: Rebuild gives "Rebuild properly", 4 seasons; Win now gives "Build a
    playoff team", 2 seasons.
  - "Keep him" costs 6 standing if you fire the head coach in your first season.
  - "Hire my own" sends the head coach to the carousel when you join.
  - "Your say on big moves": a trade giving away a first-round pick needs the owner's yes (O2-style: likelier at good
    standing, less likely for a meddling owner).
- **AI candidates' interview fit** is a roll (about ±1). Their acceptance:
  - out of work 92 %;
  - a promotion 90 %;
  - a lateral move 45 %.

**The guarantee (Q2).**
- **Interview:** two days after Black Monday, if no club has interviewed you this cycle, the search where you rank best
  (among owners who don't hold a grudge) invites you.
- **Direct offer:** in your second cycle out (the cycle you were fired in counts as the first), the least attractive
  open seat offers you the job: the lowest last-season win share, a little for market size. If none is open, the next
  seat to open does.

This reads "after two cycles without a job" as "by the second cycle", so the soak's "hired within 2 cycles: 100 %" can
hold.

**While employed (section 6).**
- A search whose owner ranks you in his top 3 asks your owner. He says yes:
  - at Low or worse;
  - in your last contract year;
  - otherwise about 45 % (less for a patient pride owner).
- **Listen:** −4 standing, ×1.5 for a pride owner, ×0.5 if already Low. It can leak (#63 rumour), costing a little
  media approval. You join the interviews.
- **Decline publicly:** +2 and a little media approval.
- **No answer:** a quiet decline.
- **Asking to apply yourself:** −6 (pride ×1.5), and he may still say no.

These lines show on the owner's standing as "Culture" (#15's area name; until #15 they move standing directly).
Taking a job elsewhere: you leave at once; the old owner remembers you walked out; your number two runs the old club as
interim; no compensation.

**Out of work (section 3).**
- `sit_out` skips a cycle.
- `retire_you` ends the career.
- Reputation slips 1 point after 2 seasons out and 2 more after 4. A point, not a word step: a step is 4 points, too
  harsh for a placeholder.
- Your interviews, offers, approaches and your coaches' offers are exported as to-do items (`franchise-career.json`).
- Greying the club screens, Continue stopping only on job events, and Fast-forward to the next cycle belong to Part U.
  The data says you're out of work.

**The resume (section 5, R6).** One row per seat, for you and every AI GM, updated at each review:
- seasons, W–L, division titles, playoff trips and wins, conference and league titles, the turnaround against the
  season before he arrived;
- the owner's primary and secondary goals met, visions met, how it ended;
- drafted starters (his club's own picks with 8+ starts, by season);
- dead money (% of the cap), cap space, next year's commitments and roster age when he left;
- Executive of the Year, staff-hire picks, head coaches hired;
- Deals (#72): the share graded B or better, the best and the worst;
- personal reputation patterns (yours).

League-start GMs get their current seat's years and their past GM jobs (from M2's histories) as generated rows
consistent with their reputation.
- **Not built:** the head coaches' game-day decision review (#14): management has no per-coach decision grades yet
  (#14 Part B).

**Reputation (R2) for seat holders** moves 21 % of the way a season toward the season's read (a half-life of about 3
seasons). The read is:
- the win share;
- the jump on last season;
- playoff trips and wins, a title;
- goals met;
- Executive of the Year.

Being fired costs a point. M2's head-coach-style GM reputation update no longer applies to GMs.

**Personal tags (03 R4).** Every pattern your club records while you hold its seat is also counted for you, by season.
On your first day at a new club its pattern counts become half yours, half the club's, so agents read the blend.

**Owners remember (R5).** A lasting tie from "owner:TEAM" to the person:
- fired him: −30 for 3 seasons;
- walked out: the same;
- won us a title: +25, for good.

At 0.03 a point in the ranking, a grudge is about −1. The guarantee skips owners with a grudge.

**Executive of the Year (R7).** 18 media voters in three leans (hot take, beat writer, analytics) rank the seat holders
on:
- the win jump;
- the playoffs;
- #72's staff grades of the year's deals;
- drafted players (seasons 1–3) who started 8+.

Ballots score 5-3-1; the most points wins. It's logged, on the resume, and adds to reputation.

**Front-office trees (R8).** A new GM's mentor is the seat holder he served under longest as assistant GM or director of
player personnel, at least 3 seasons (read from career histories and seat rows). A new AI GM brings a director from his
tree half the time when one is out of work. An owner adds 0.12 a point the tree's GMs average over 10. Your tree is the
executives who came up under you and became GMs. Staff-hire picks were already paid by M2's rule (three continuous
seasons, then a head coach or GM job elsewhere), executives included.

**Assistants' ambitions (R9).**
- **Open to interviews:** a coordinator or position coach who is ready for the next rung and has ego or competitiveness
  14+, once his club's season is over.
- **Interviews:** a head coach or coordinator opening interviews its top three (other clubs' men, a promotion). That
  makes each a hot candidate and can leak as a rumour. Those not hired take "Interviewed with X, not hired" (passed
  over); twice running, ×1.5 on a sideways move's acceptance.
- **Your refusal:** you may refuse a coach's sideways interviews for the season (`refuse_interviews`), at −8 on his tie
  with you. A promotion can't be refused.
- **Keep him (Rob's rule):** when a club offers your coach a job and his tie with you is Good or better (15+), he brings
  it to you first (a 2-day to-do).
  - Counter: a raise, extra years, a promise. He decides by odds: the raise (10 %+), the promise, his tie, his morale,
    the pay gap. A promotion he takes 95 % of the time.
  - Let him go, or no answer: he leaves.
  - Without a Good tie he just goes (an FYI).
- **AI clubs counter:** about 30 % of the time, scaled by the GM's spending; a sideways move's acceptance then halves.
- **Not built:** "a loyal coach who stays gets a small + with the players". He gets +5 on his tie with you instead.

**Inherited promises (section 7, Q7).** A promise made before the seat holder took the seat, broken in his first
season, costs half the credibility. This applies to you and to AI GMs.

**Soak.** The league tool's franchise run turns on a scripted "you" (the proxy):
- At each Black Monday he may be "fired" (half the time, if not already out) with a median resume: four seasons at
  .44, one playoff trip, a reputation a point under the median GM's.
- He goes through the market, reading owners through the outsider's fog, and takes the first offer.
- An accepted offer counts as hired; the seat then goes to the owner's next choice, so the league plays on as all-AI.
- **"A GM's style carried with him":** measured as the share of moved GMs whose club now runs their philosophy (AV6
  puts it on the person, so it should be 100 %). The trade- and draft-behaviour correlation needs per-GM season tallies
  that don't exist yet.

**Tuning after the first soaks (M3).**
- **AI GMs' release:** an owner lets his AI GM talk to another club only at Low or worse or in the deal's last year
  (`permission.aiBase` 0), never in the GM's first 2 seasons (`minSeasons`). The 45 % in my reading of section 6 is
  kept for approaches to you only; applied to AI GMs it set off chains of poaching.
- **Poaching costs:** another club's sitting GM loses 3 points in the owner's ranking (`rank.lateral`), for the
  permission, compensation and bad blood the NFL attaches to it.
- **Directors for GM searches:** any director of player personnel with GM fit 9.5 or more (`search.directorFit`),
  below the carousel's 11.0 (which stays for M2's own readiness).
- **Proven men:** the credit for having held a seat is 1.5 (`rank.seatBefore`, was 0.6).
- **The combine deadline** never takes another club's GM (it would open that club's search past the deadline too).

## M4: #71 the person page's data

**What it is.** `person_page.h`: `person_page(w, id, viewer)` and `quick_card(w, id, viewer)` return the page model as
JSON for any id (a player, a staff member, an agent, "owner:TEAM", "you", or someone retired); `person_kind`,
`person_jobs` and `person_tabs` say what he is and which tabs show. The UI prototype calls management directly, so
the model is a function, not a file; `franchise-people.json` exports a quick card for everyone and one full page of
each kind for review.

**The fog (09 6b, principle 3).**
- **Players:**
  - his own club sees numbers: overall, potential and the ratings by group, his best role's key ratings marked;
  - everyone else sees letter ranges from their own knowledge (`believed`: the belief plus or minus its spread);
  - the public view (no viewer) sees only his role.
- **Personality:** his own club sees his archetype; another club sees it once its character work reaches 50 %.
- **Traits as words:** the fog notes the viewer's people have found.
- **Staff:** your own staff show numbers (fit, ratings, salary, group sliders, load); everyone else's show the
  quality ladder's word and no salary.
- **Morale and its reasons** show only for your own people.
- **Your owner:** his scale words as your GM has read them (fogged by time known), and standing and goals; other
  clubs' owners show neither ("standing is never shown").

**Slots read as built (nothing new computed).**
- **The personality label** is the one archetype word the game already derives ("Captain", "Steady"): #24's two-word
  pair needs end words for the nine traits, which the data doesn't have. Agents and staff use the same derivation.
- **Your tie** reads #5's tie from the person to the viewer's decision maker (you on your club, the GM elsewhere),
  in #5's words; "None" when no tie exists either way.
- **Grade lines:**
  - players: overall and potential;
  - staff: fit for his role (yours) or the quality word (others), with reputation;
  - GMs and you: reputation.
- **Contract lines:**
  - players: cap hit and years (public);
  - staff: through which season, and salary for your own;
  - you: salary and years.
- **Flags:**
  - injured, wants a trade, expiring, unrest (your own players' pressure word);
  - hot candidate and open to interviews (#16 R9);
  - burnout risk (your own coaches at Overloaded);
  - on the hot seat (only when a hot-seat story named him this season);
  - leaving, interim.
- **Actions** are labels by context (extend, release, trade, offer, interview, promote, fire); the UI wires them.

**Two jobs.** Two cases hold two jobs:
- a head coach who calls his side's plays holds "coach" twice (the same tabs, shown once);
- a director running the club as the interim GM while a search is open adds the GM tabs (the club's philosophy until
  the hire).

**Retired people (P5).** Players and staff were erased when they retired, so `World::retiredPeople` now archives
each: name, last job and club, the season and his age, the personality word and his career (a player's built from his
file's seasons, labelled "Player (GROUP)" as the staff loop writes a former player's years). His player file, with
season lines and honours, already survived. A player who goes into coaching isn't archived; he's archived when he
retires from coaching, with both careers. Generated veterans who retire before playing a simulated season show their
"seasons before the league".

**Not built (the slots stay empty until their systems exist):**
- stats percentiles (#14 D2b);
- interview reports (nothing stores them);
- a coach's growth season by season (growth is applied in place);
- a medical caseload (the health system is team-level);
- the media coverage tab (#55).

## M5: #14 Part B, the analytics

Built on `mgmt/group8` before the merge with main (Rob 2026-11-29: "Build m5 then merge"), so the models are
fitted from this branch's sim. Main's sim fixes (a catch credited to the catcher, blockers not catching) change the
records a little. Refitted after the merge (sim 3916f87, 801 games, 132,894 plays): EP 0.91 / 4.61, 35.2 points a
win, extra point 97.0 %, two-point try 59.5 %. The fit now keeps expected points from ever falling toward their goal
line (a weighted monotone fit of each down-and-distance row): the first refit had a 0.07-point dip near your own goal
line from a thin bin. The fit's own league values players with the models already in data/, so each refit plays
slightly different games. Refitted again after merging main at fcffe8e (sim c253db3, the new tackling: 801 games, 133,561 plays): EP 0.96 /
4.68, 35.3 points a win, extra point 97.1 %, two-point try 63.0 %.

**Where it lives.** The management library stays free of the sim:
- `analytics_ingest.cpp` (in `footballmgmt_play`, beside the bridge) turns each game's play records into plain counts;
- `analytics.cpp` (management) does everything else from the counts: metrics, percentiles, WAR, tidbits, advice and
  valuation;
- the store is `World::analytics`: counts per player-season and team-season. Every metric is a ratio of counts, so a
  half-season's metric (the stability harness) is the same formula.

**Who's who on a play.** The record names the passer, target, carrier, tacklers, coverage man, pressurer and sacker,
but not the four rushers or the five linemen by person. They're read from the slots (rushers persons 11-14, the line
persons 6-10), so a swing lineman or a rotated rusher on a snap is credited to the starter he replaced.
- A lineman is "holding" at 2.5 s when the record's bit says so.
- When a rusher beat his block, the record doesn't say whose. The beat (and a sack) is shared among the linemen who
  weren't holding anyone. Pass-block win rate is therefore biased down for every lineman alike (five block four, so
  one is usually free), so it ranks fairly but reads low.
- Coverage snaps are a defender's snaps times his side's dropback share that game (who's on the field isn't
  recorded).

**EPA.** Each scrimmage play's value is the expected points after the play minus before. A touchdown counts 7, a
field goal 3 and a safety -2. The half's end counts 0. A kickoff is measured against a touchback at the 25.
Expected points are "the next score in the half", fitted by down x distance x 5-yard bins, with thin bins shrunk
toward a straight-line fit. Not built: the half-ending time and score adjustment the brief names.

**Win probability.** A logistic fit on six inputs:
- (score difference) and (expected points), each over the square root of the time left;
- timeouts left;
- home or away;
- the raw score difference.

There's no pre-game spread: the league has no betting line. The team-strength gap could stand in later.

**Models with no data in the record:**
- field goals have no weather term (the record doesn't carry the weather);
- expected rush yards are by box count and distance, because the line's state at the handoff isn't recorded.

**WAR.** Each play's EPA is shared by role. The splits and grades are in `analytics.json` `war`:
- offence: pass 45/30/25 between passer, target and line;
- defence: coverage man 45 %, rushers 25 %, the other seven 30 %;
- run: carrier 55 %, line 45 %;
- grades: a lineman holding at 2.5 s, a rusher winning, a missed tackle.

Replacement level is each position group's 20th-percentile credit per play among players with 200+ plays (kickers
and punters 20+ kicks). Points per win (35-37 points of margin a win) is fitted from the sim's seasons. The shipped range is the harness's
measured one-season error (see the review).

**Director of analytics.** He's a new staff job ("Director of analytics", from the 33 ratings: game management, game
preparation and organisation; secondary scouting technique, mental, potential and cap management; paid by the
existing table, $0.25-1.2M).
- Every club gets one at league start on his own random stream, not in `teamStaff`, so the other staff generate as
  before. He leans on the GM's analytics scale: an analytics GM's director is better.
- He leaves, gets fired and is replaced through the usual staff loop.
- His quality = his fit x the film facility, spread from fit 6 (0) to 16 (1). Fit/20 alone put every director
  between 0.5 and 0.7, so a good director barely differed from a weak one.

**Tidbits.** Candidates are metrics in a player's or team's top or bottom 10 % with enough sample, plus anything
that moved 20+ percentile points in 4 weeks (your practice report).
- Relevance: opponent reports favour style and Skill metrics (game-plan use); your own report favours Luck
  (regression warnings) and change.
- Quality sets:
  - the count: round(2 + 3q);
  - how far he sorts by relevance over flash;
  - the chance he reads a Luck metric as skill: 0.6 x (1 - q), dropping the caveat;
  - context: q 0.55+, "against some of the league's weakest defences so far".
- At most two a subject.
- There is no opponent scouting report object yet, so a report's tidbits are stored as `Tidbit` rows (where =
  opponent | practice | player | writer) for the UI to put in those reports.
- Player pages get up to three Scouting tidbits; Contract when his deal ends this season or he's a free agent.

**Game-day advice.** It covers 4th downs (from the opponent's 45 in, or 4th and 3 or less past your own 30), the try
after a touchdown, and late timeouts when you trail on defence.
- Each option's WP comes from the models; no quality touches it.
- There are no challenges: the sim has no challenge logic. That waits for the sim.
- The decision review uses the same numbers on every 4th down and try the head coach called.
- Wired after the merge with main: `GameSession::advice(situation, kind)` asks your director at a decision in your
  live game; `set_advice_on` is your setting. It isn't journaled (it changes nothing in the league). Games played
  outside the engine (`record_played`) go through the same analytics ingest as the sim's.

**AI valuation (B9).** The AV6 production signal now has two sources:
- With a sim season, it blends a box-score percentile (per group: yards, touchdowns, sacks, tackles, interceptions,
  passer rating...) with a Skill composite (Skill-band metrics, plus WAR at double weight) by the GM's analytics
  scale, each against his rating's percentile.
- Without one (the franchise soak plays placeholder scores), the old production line stands, so the league soak's
  valuation is unchanged.
- The Skill view also takes luck out: half of how far his Luck-band percentiles sit from the middle. Without that,
  positions whose Skill read is mostly WAR (cornerbacks, for instance) gave the analytics GM the luck too, because
  WAR is EPA.

**The writer and the hot take (B10).** #55's media people aren't built yet.
- The writer posts 1-2 news items a week ("The numbers: ...") from the league's most extreme qualified metrics; he
  is always accurate.
- The hot-take host posts the sacks or rushing-yards leader at face value.

**Kept and pruned.**
- Kept for the current and last season: play records (in the engine's box scores), game logs and half-season
  counts.
- Older seasons keep their counts and splits.
- The engine's box map is keyed by game id, which repeats each season (the latest season's box wins). This is the
  bridge's existing behaviour; the analytics read each game as it's played, so nothing is lost.

**Not built:**
- challenges (no sim logic);
- line-combination splits;
- fumble recovery % (the record has lost fumbles only);
- the time-near-half's-end EP adjustment;
- the spread in WP;
- weather in FG %;
- the hub screens (Part C, the UI session).
