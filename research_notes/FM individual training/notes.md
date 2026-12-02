# Football Manager: individual training (FM24 / FM26, with FM27 notes)

Researched 2026-12-02 for the design comparison with our American football management game.

## Reliability labels

- **[OFFICIAL]**: Sports Interactive (SI) material, meaning the footballmanager.com Dugout articles, manuals or in-game text quoted by guides.
- **[COMMUNITY-TESTED]**: controlled tests (FM-Arena, the FMProjects/EBFM experiments).
- **[GUIDE]**: fan-site guides and forum consensus. Plausible, but untested.
- **[BACKGROUND]**: long-standing community knowledge about FM that I could not re-check this session. Many guide pages (SI manual, FM Scout, Passion4FM, SortItOutSi, FMInside) returned 403/404 to the fetcher. Treat these items as likely, not confirmed.

## Version context

- **FM24** (Nov 2023) is the last game of the old engine generation. Most community testing covers FM23 and FM24.
- **FM25 was cancelled.** SI announced this in Feb 2025 [BACKGROUND, widely reported]. There is no FM25 training system.
- **FM26** (Nov 2025) moved to Unity and rebuilt tactics around separate **In-Possession (IP) and Out-of-Possession (OOP) roles**, with duties removed. Training was mostly carried over, and the changes are covered in section 8.
- **FM27** (autumn 2026) has an official training overhaul. This falls outside the requested scope, so it is noted briefly in section 8.

---

## 1. Role and position training

- **Role training.** Each player is trained in a role, and the attributes that role marks as key get extra weighting in that player's individual training. [BACKGROUND + GUIDE] FM26 has two role slots: an IP role and an OOP role. [OFFICIAL: Dugout "Top Tips for Youth Development in FM26", 02.12.25: "you can set up focuses for both phases of play, as well as an additional focus"]
  - The FM26 youth article says the IP and OOP focuses "already cover many key Technical Attributes". For a young player it therefore suggests a physical additional focus, such as Agility & Balance, rather than "double training" technical attributes. [OFFICIAL, tutorial voice]
  - Age advice in the same article: at 15–17, train a general position group (defender, midfielder or attacker) and a physical focus. At 18–21, train a specific role and a technical focus. At 21 and over, alternate mental and technical focuses and add traits. [OFFICIAL tutorial, i.e. advice rather than stated mechanics]
- **New position.** You pick a role in a position the player is not natural in, and familiarity climbs through these levels: Ineffective, Awkward, Unconvincing, Competent, Accomplished, Natural. [BACKGROUND]
  - Speed depends on the hidden **Versatility** attribute and age, and **match minutes in the new position speed it up**. [GUIDE: SortItOutSi FM24 retraining guide; SI forum]
  - Rule of thumb: about **6–9 months to become useful in a completely new position, and about 12 months to reach Natural**. [GUIDE: SortItOutSi FM24, from snippets. It is not an official figure.]
  - Forum reports describe progress stalling at "Competent" in some cases. [GUIDE, older versions]
  - SI suggests choosing an additional focus that suits the new position, and mentoring the player with squad members who already play that role. [OFFICIAL: Dugout "Retraining players for success in FM21"]
- **FM26 gap.** The OOP slot only offers broad position groups. It cannot train a new position for OOP only; the reporter's example was a winger who also needs to be a pressing full-back. This was reported in the SI FM26 bug tracker ("There is currently no option to train a player's out of possession position…"). [COMMUNITY report, and I don't know whether it has been fixed]

## 2. Additional focus

- **Options.** The FM24 list, according to a guide, is: Quickness, Agility & Balance, Strength, Endurance, Defensive Positioning, Attacking Movement, Final Third, Shooting, Passing, Crossing, Ball Control, Aerial. There are also set-piece and goalkeeper focuses. [GUIDE: fmwonderkid FM24]
- **FM26/FM27 list.** A guide gives 24 options: Quickness, Agility and Balance, Resistance (the old Strength), Endurance, Chance Conversion, Chance Creation, Ball Retention, Ball Progression, Pressing, Containment, Defensive Positioning, Attacking Movement, Final Third (Composure, Decisions), Shooting, Passing, Crossing, Ball Control, Tackling, Marking, Aerial, Free Kick Taking, Corner Taking, Penalty Taking and Long Throws. [GUIDE: allthings.how FM27 guide]
  - The new "phase" focuses (Pressing, Containment, Ball Progression and so on) reflect the IP/OOP model.
  - Players complain that the dropdown does not say which attributes each focus trains. [GUIDE / forum]
- **Mapping (approximate).** [BACKGROUND]
  - Quickness: Acceleration and Pace.
  - Agility & Balance: Agility and Balance.
  - Strength/Resistance: Strength.
  - Endurance: Stamina and Natural Fitness.
  - Defensive Positioning: Positioning, Anticipation and Concentration.
  - Attacking Movement: Off the Ball, Anticipation and Composure.
  - Final Third: Composure, Decisions and Flair.
  - The skill focuses map to their namesake attributes.
- **Extra growth or reallocation?** This is the key question, and the community view is **mostly reallocation**.
  - FM-Arena posters say Additional Focus and Double intensity "change the assigned weight of attributes" and "do not affect the total attribute growth". [COMMUNITY-TESTED, FM23/24]
  - The FM-Arena thread "Training is Fake, it just assigns attributes, not grows attributes" uses large-sample tests. It found that untrained players still gain physicals (about +3.7 Pace/Acceleration/Jumping Reach in a season) while their mental and technical attributes fall. Training therefore looks like a *reweighting of naturally acquired CA*. The thread's numbers are disputed between testers. [COMMUNITY-TESTED, contested]
  - FMProjects ("We Were Wrong About Training") used players with professionalism set to 20 and no matches. It found that **not training was at least as good as any schedule for Pace, Acceleration and Jumping**. Training "appears to reassign existing CA", and Double intensity was the one setting that helped. [COMMUNITY-TESTED; version not stated, probably FM23/24]
  - EBFM testing:
    - At age 15, an Endurance focus raised Pace *more* than a Quickness focus.
    - At age 24, Quickness worked better.
    - **Strength focus was "pretty much useless as of FM23"**.
    - A tester said the result holds in FM26, but that was a single 3-year test. [COMMUNITY-TESTED, small sample]
  - Some older guides and SI forum posts claim the focus "does not take a slice of the pie" and is extra on top. [GUIDE, older] SI describes it as an extra workload item. [BACKGROUND]

## 3. Individual intensity

- **Options**: No pitch/gym work (Rest), Half, Normal and Double, plus Automatic ("Automatically set training intensity and rest based on player condition"). [OFFICIAL in-game text via guides; FM19 manual: Normal/Half/Double "adjusts the overall workload accordingly"]
- **Team defaults by condition:** Very poor means rest, Poor means Half, and anything Fair or better means Normal. Players at High or Very High injury risk get a physio recommendation of Half. [GUIDE: allthings.how, FM26/27]
- **Effects:**
  - Higher intensity means more workload and fatigue, and **higher injury risk**. Extra focus slots, trait learning and weak-foot work also add workload and risk. [OFFICIAL and GUIDE consensus]
  - Some testers say Double helps growth [COMMUNITY-TESTED: FMProjects], while others say it only reweights [FM-Arena].
  - One FM26 guide claims anything above Average "lowers growth rate and increases injuries". [GUIDE, untested, and it contradicts the testers]
  - Overwork can lower training happiness and morale. [BACKGROUND]
- **Real-world practice**: most players use Automatic, then use Half/Rest for injury-prone or older players and during fixture congestion. Sports scientists and the medical centre show workload and injury risk. [GUIDE]

## 4. Traits (PPMs)

- **How it works.** You request a trait in the Development/Training tab, and it occupies a training item that adds workload. [GUIDE]
  - The player may agree or refuse, and older or established players refuse more often. [BACKGROUND]
  - Some traits cannot be learned or removed when they are "too ingrained" or the player's habits block them. [GUIDE: fifauteam FM24]
- **Time:** it typically takes a few weeks to a few months, and the coach reports when the trait is learned or when it is failing. No official success percentage was found. [BACKGROUND / GUIDE]
- **Unlearning** is reported to be harder and slower than learning. It may require improving the relevant attributes first, and repeated attempts often fail. [GUIDE: SI forum "multiple attempts at untraining a PPM"; anecdotal]
- Coaches are said to matter. [GUIDE, vague]
- **Mentoring** can pass traits from mentor to mentee as well as personality. [BACKGROUND + GUIDE]
- **Trait limit:** in recent versions a player can hold about 5–7 traits depending on age and experience. [BACKGROUND, not verified]

## 5. Personality, mentoring, age and CA/PA

- **Professionalism is the biggest personal multiplier.** A player with Professionalism 20 grows "about twice as much per season" as one with Professionalism 10. [COMMUNITY-TESTED: FMProjects]
  - Determination and Ambition also feed development, and mentoring is the main lever for changing them. [GUIDE: SortItOutSi FM24 youth guide; Steinkelsson personalities]
- **Mentoring** puts groups of 3–5 players together. Influence flows from players with higher hierarchy status and determination, and better social bonds help. Larger groups dilute the effect. [GUIDE; FM19 tutoring guides; official FM24 "Improve your wonderkids with Mentoring" article exists but could not be fetched]
  - Mentoring is described as the *only* route to raising Determination. [GUIDE]
- **Match time dominates.** "Participation in competitive matches on a regular basis is required for development, regardless of how good the training schedule is." [COMMUNITY-TESTED: Zippo/FM-Arena]
  - The official FM26 article also says game time and general training drive most physical and technical growth, while mental attributes rise mostly with age. [OFFICIAL tutorial]
- **Age:** development "almost stopped" between ages 21 and 28 in the FM-Arena tests. [COMMUNITY-TESTED]
  - Quickness and Agility & Balance become much harder to train after the teens. [GUIDE]
  - Physical decline starts around 30 and later. [BACKGROUND]
- **CA/PA:** CA can never exceed PA (a hidden 1–200 scale). Attributes cost different amounts of CA depending on position weights, so focus choices spend a fixed budget. [BACKGROUND, long-standing and widely documented]
  - Attributes use a hidden 1–100/1–200 sub-scale, so visible 1–20 values hide progress. [COMMUNITY-TESTED discussion]

## 6. Staff and facilities

- **Coach stars** are calculated per training category from coaching attributes: Attacking, Defending, Fitness, Goalkeeping (sub-types), Mental, Tactical and Technical, plus Determination, Discipline and Motivating. They are adjusted by club reputation. [GUIDE: FM Scout coach calculators; SI forum star-formula threads]
- FM24 had **11 training areas**. FM26 merged the goalkeeping coaching attributes (3 into 1) and the fitness attributes (2 into 1). [GUIDE: FM Scout FM24/FM26 calculators]
- Assigning a coach to more than one area spreads their **workload**, and their star rating drops. [GUIDE, FM26]
- Working with Youngsters matters for youth coaches. [GUIDE]
- **Effect size:** a commonly repeated view is that it is "fairly hard to overcome a full star difference" by optimising schedules. However, coaches and facilities cannot rescue players who don't play matches. [COMMUNITY-TESTED/opinion, FM-Arena]
- **Facilities:** Training Facilities and Youth Facilities ratings (board-funded upgrades) multiply development. Facilities matter less than match time and personality. [BACKGROUND; no controlled number found]

## 7. Feedback, UI and real behaviour

- **Player Development/Training tab** shows:
  - the role(s) and focus with workload bars;
  - the average training rating;
  - an attribute progress graph over time;
  - green/red **attribute change arrows** for recent rises and falls;
  - coach and assistant reports;
  - monthly training reports.
  
  You can praise or criticise training performance, which some guides say affects morale and development. [BACKGROUND + GUIDE: fm26tactics]
- **Micro-management:**
  - Many players delegate individual training to the assistant.
  - Power users change focuses every 2–3 months, or drop a focus that shows no gain in 3 months. [GUIDE: coffeehousefm FM26; SI forum]
  - The FM-Arena community builds "meta" team schedules that weight key attributes, mostly Pace and Acceleration, because tests show those two dominate the match engine. [COMMUNITY-TESTED: FM-Arena attribute tests]
  - There are mods that "fix training" in FM24. [GUIDE: SortItOutSi]
- **Criticisms:**
  - (a) Additional focus and role training mostly *reshuffle* growth rather than add it, so the visible lever feels weak.
  - (b) The real drivers are hidden (professionalism, PA, match minutes), and the UI does not explain them.
  - (c) The focus dropdown does not say which attributes it trains.
  - (d) In FM26 specifically, reviewers called the training UI a "navigational nightmare" and said checking training progress took two or three submenus. One reviewer "stopped tweaking individual training". [Jumpdashroll review; Galaxus/Digitec review]
  - (e) Before release, users noted that training, mentoring and coach reports got no headline improvements. [FM Scout thread]
- **Measured effect sizes (best available):**
  - Professionalism 20 vs 10 gives about 2x growth.
  - No training at all still gives physical growth of a few points per season, while mental and technical attributes decline.
  - The focus effect is visible only as a redistribution: about a couple of points over seasons toward the focused group, with a total that is roughly unchanged.
  - Match minutes are a precondition for meaningful growth.

## 8. FM26 changes (and the FM27 follow-up)

- **FM26:**
  - **IP + OOP role training slots plus the additional focus**, so there are three individual items. This is the headline change. [OFFICIAL Dugout FM26 youth article; GUIDE coffeehousefm "the main change … we can also select the out of possession role to train"]
  - The focus list was renamed and expanded with phase-based focuses. [GUIDE]
  - The OOP slot cannot train a new position. [bug report]
  - **Youth and B-team training control was missing at launch** and restored in Update 3. [GUIDE: footballgpt]
  - Coach attributes were consolidated for goalkeeping and fitness. [GUIDE]
  - The UI was widely criticised. [reviews]
  - The underlying growth model appears unchanged. The one FM26 re-test reports the same focus behaviour. [COMMUNITY]
- **FM27 (official, outside scope):**
  - Training moves to the main navigation, needs fewer clicks, and copy/paste of schedules returns.
  - Each squad has a purpose, and the old attribute-centred "Units system" is replaced by match-preparation, cohesion and tactical-familiarity work tied to a new **Tactical Effectiveness** system.
  - Individual training remains: you "balance their long-term Individual Training and personal development priorities" against short-term results, and personal instructions can teach "new traits, positions and more". [OFFICIAL: footballmanager.com "FM27: Training & Tactical Effectiveness"]
  - This is an implicit admission that team training as a development lever was opaque and click-heavy.

## Sources

- SI Dugout, Top Tips for Youth Development in FM26 (02.12.25): https://www.footballmanager.com/node/1037
- SI, FM27 Training & Tactical Effectiveness: https://www.footballmanager.com/node/1111
- SI, Retraining players for success in FM21: https://footballmanager.com/node/481 (from the snippet)
- SI, Maximising individual training in FM21: https://footballmanager.com/node/498 (from the snippet)
- SI manual FM19 Training: https://community.sports-interactive.com/manual/football-manager-2019/training-r361 (from the snippet)
- FM-Arena, Training is Fake thread: https://fm-arena.com/thread/13508-training-is-fake-it-just-assigns-attributes-not-grows-attributes-results-based-on-a-large-number-of-tests/
- FMProjects, We Were Wrong About Training: https://fmprojects.substack.com/p/we-were-wrong-about-training
- FMProjects, Attributes That Actually Matter: https://fmprojects.substack.com/p/attributes-that-actually-matter
- coffeehousefm, FM26 my training regime: https://coffeehousefm.com/fmrensieblog/fm26-my-training-regime
- fm26tactics training guide: https://www.fm26tactics.com/guides/training-schedule-guide
- footballgpt FM training: https://www.footballgpt.co/fm/fm-training
- allthings.how FM27 training guide: https://allthings.how/fm27-training-guide/
- fmwonderkid FM24 individual focus: https://fmwonderkid.com/fm-training-schedules/fm24-individual-training-focus/
- SortItOutSi FM24 retraining guide: https://sortitoutsi.net/content/67473/fm24-guide-how-to-retrain-players-position
- SI FM26 bug tracker, OOP position training: https://community.sports-interactive.com/bugtracker/1644_football-manager-26-bugs-tracker/all-other-issues/there-is-currently-no-option-to-train-a-players-out-of-possession-position-the-way-you-can-with-in-possession-r33094/
- FM Scout FM26 coach rating calculator: https://www.fmscout.com/f-fm26-coach-rating-calculator.html
- Jumpdashroll FM26 review: https://www.jumpdashroll.com/article/football-manager-26-review
- Galaxus FM26 review: https://www.galaxus.de/en/page/football-manager-26-is-floundering-in-an-interface-labyrinth-40507
- FM Scout pre-release thread: https://www.fmscout.com/q-33911-Areas-not-mentioned-but-need-improved.html
- fifauteam FM24 training guide: https://fifauteam.com/football-manager-2024-training-guide/
- Operation Sports FM26 youth: https://www.operationsports.com/football-manager-26-how-to-develop-young-players
