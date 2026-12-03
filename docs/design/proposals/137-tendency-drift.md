# #137 Tendency drift and training review — proposal

_Status: **approved 2026-12-03** (Rob: Q1–Q3, Q5–Q7 yes; Q4 no career limit). From #133 (Rob: tendencies need a finer pass, especially how older players naturally
drift, before tendency training). Management (tendencies.cpp, data/players/tendencies.json). Every number is a
placeholder to tune; the age shapes are design choices, to check against real careers in a research pass if Rob
wants (Q6)._

## What exists today (built, 00 §3 and tendencies.json)
- **One roll a tendency each offseason, capped at 1 point either way:** experience (toward the disciplined end, so
  less scrambling, fewer gambles: 0.3 a year to age 26, 0.15 to 30, 0.03 after), body (his speed's change × 0.15 on scramble and bounce), coaching toward his schemes' styles
  (up to 0.5 × the staff's influence × his coachability × buy-in), habit from the season's game-plan dials (up to
  0.3), a pull toward his personality's lean (10 % of the gap), injuries (a major leg injury may drop scramble and
  bounce a step; repeated head or rib injuries may drop seeks contact and going over the middle).
- **No career limit:** small yearly drifts can add up to large moves over a long career.
- **No tendency training** (#133's draft was moved here).
- **What's thin about older players:** after 30 the experience push is nearly zero, and only speed loss and
  injuries move anything, so a 34-year-old scrambler still scrambles like he did at 25 unless his speed rating
  fell.

## The design
1. **Continuous, not an offseason roll** (Q1): tendencies are kept as decimals and move a little every week, at the
   same yearly size; injuries act when they happen; weight changes (#128) act only through the ratings they change (speed), with no separate rule (Q7). The bar on the player page moves as
   it happens. (Rob earlier: "this should all be continuous".)
2. **Every player carries every tendency** (Rob 2026-12-03: all players have all tendencies, ratings and personality
   items). Already true in the data (all 15 are seeded for everyone; the position lists in tendencies.json only pick
   which ones count for the against-type check, scheme fit and the style label). So drift, tendency work and the
   player page cover all 15 for every player, the position's main ones listed first; the sim reads any tendency
   whenever its situation comes up (a safety carrying an interception uses seeks contact, bounce and reach for it).

   **Each tendency has a type that sets how age moves it** (Q2):

   | Type | Tendencies | How age moves it |
   |---|---|---|
   | **Body** | scramble, bounce, seeks contact, goes over the middle, willingness, hit or wrap | follows his body: speed loss (scramble, bounce down), wear and injuries (contact tendencies down); a veteran avoids the hits his body can't take |
   | **Judgement** | aggression, throw away, shoots gaps, goes for sack, ball hawk, reach for it, fair catch, patience, throws deep | toward the disciplined end with experience: fast early, still moving later (veterans keep getting smarter, slower); never back toward reckless by age alone |

   Rob 2026-12-03: two types only; throws deep is judgement (not tied to arm strength), as is patience.

   **Direction of each move over time** (up = a higher bar on the 1–20 scale; Rob approved 2026-12-03):

   | Tendency | Type | Over time | What the player does |
   |---|---|---|---|
   | scramble | body | **down** as speed falls (up a little while speed rises young) | leaves the pocket less |
   | bounce | body | **down** as speed falls (up a little young) | bounces outside less, takes what's inside |
   | seeks contact | body | **down** with wear and head or rib injuries | avoids the big collision more |
   | goes over the middle | body | **down** with wear and head or rib injuries | runs the middle routes less willingly |
   | willingness | body | **down** with wear | takes on blocks less eagerly |
   | hit or wrap | body | **down** with wear (toward wrap) | wraps up more, fewer big hits |
   | aggression | judgement | **down** | fewer impulsive plays |
   | throw away | judgement | **up** | throws it away more instead of taking a sack or forcing it |
   | shoots gaps | judgement | **down** | keeps his gap more |
   | goes for sack | judgement | **down** | keeps contain more |
   | ball hawk | judgement | **down** | jumps fewer routes, plays his assignment |
   | reach for it | judgement | **down** | protects the ball more |
   | fair catch | judgement | **up** | fair-catches more instead of risking a return |
   | patience | judgement | **up** | waits for the hole more |
   | throws deep | judgement | **down** | takes fewer deep shots |

   Coaching, habit and tendency work can push any of them either way on top. Built today: the disciplined direction
   covers aggression, throw away, shoots gaps, goes for sack, hit or wrap, reach for it and fair catch; ball hawk,
   patience and throws deep are added; hit or wrap moves from judgement to body (wear).

3. **Age shapes the size of change** (Q3): young players move most, veterans least, but body tendencies speed up
   again late (the body forces it):

   Every number here is a **size of move in points a year on the 1–20 bar**; the column says which way it goes (no
   plus or minus signs, since "toward disciplined" means a lower bar for some judgement tendencies, such as
   aggression or shoots gaps, and a higher one for others, such as throw away or patience). Each type uses only its
   own column for its age move; the coaching and habit column applies to both types.

   | Age | Judgement: toward disciplined | Body: follows his body | Coaching and habit (both types): either way, at most |
   |---|---|---|---|
   | 21–25 | 0.3 | his body's change (below) | 0.5 |
   | 26–29 | 0.2 | his body's change (below) | 0.4 |
   | 30–32 | 0.1 | his body's change **× 1.5** | 0.25 |
   | 33+ | 0.05 | his body's change **× 2** | 0.15 |

   **What moves a body tendency** (the "his body's change" column), applied week by week as the ratings and wear
   change:

   | Body tendency | Moved by | Size |
   |---|---|---|
   | scramble | his **speed** rating's change | 0.15 on the bar per point of speed, the same way (as built) |
   | bounce | his **speed** rating's change | 0.15 per point of speed, the same way (as built) |
   | seeks contact, over the middle | his season **wear** (#32) and head or rib injuries | down 0.3 for a season ending Beaten up, 0.15 for the level below, nothing otherwise; repeated head or rib injuries may drop a step (as built) |
   | willingness, hit or wrap | his season **wear** (#32) | down 0.15 for a season ending Beaten up, nothing otherwise (Rob 2026-12-03: not tied to strength) |
   | scramble, bounce (injury) | a major leg injury | may drop a step (as built) |

   Young players gaining speed move scramble and bounce up a little; the age multipliers (× 1.5 at 30–32, × 2
   at 33+) apply to the rating and wear parts, not to injury steps. Example: a scrambler losing 3 speed a year at 31
   loses 3 × 0.15 × 1.5 ≈ 0.7 scramble that year.

   So the older scrambler slows his scrambling as his speed and wear go, and the veteran linebacker shoots gaps less
   and keeps his lane, without a flat age penalty.
4. **No career limit** (Q4, Rob 2026-12-03): only the 1–20 bar bounds a tendency. The yearly sizes keep natural
   drift to about 2–4 points over a typical career; sustained tendency work adds up to about **4.9** over 12 seasons from the work alone
   (Rob 2026-12-03: half of the first draft's 9.75).
5. **Tendency work as training** (Q5, from #133's draft): one of #133's options: pick any one of his 15 tendencies
   and a direction. His answer by coachability and ego: **Embraces** or **Willing** (full), **Reluctant** (half),
   **Refuses** (none; keeping it on is a small mood reason). It moves the bar toward the chosen end week by week, on top of natural
   drift, at most (Rob 2026-12-03: reduced overall and steeper with age, so a whole career of work moves about half
   the first draft's 9.75):

   | Age | Tendency work, at most a year |
   |---|---|
   | 21–25 | 0.6 |
   | 26–29 | 0.45 |
   | 30–32 | 0.2 |
   | 33+ | 0.1 |

   A career of work from 22 to 33: 4 × 0.6 + 4 × 0.45 + 3 × 0.2 + 0.1 ≈ **4.9**. Reluctant halves it. Against a body-type tendency
   it can't go where his body won't (a slow veteran can't be trained to scramble more). Shown as the bar with an arrow
   and the coach's note.
6. **What you see:** the tendency bars on the player page with a small trend arrow; a line in the coach's report when
   one moves notably ("He's scrambling less: his legs aren't what they were"); fogged as tendencies are (revealed by
   tape).

## Soak checks
- Tendency changes a year: about 1 point either way at most for young players, less for veterans except body tendencies late.
- Older players: scramble and bounce fall with speed, contact tendencies with wear; judgement tendencies keep
  edging toward disciplined.
- Natural drift (no tendency work) moves a tendency about 2–4 points over a typical career; the league's tendency
  spread stays wide (no drift to everyone being the same).
- Tendency work moves a willing young player about 0.6 a year (about 1.4 with natural drift and coaching the same
  way); a 33-year-old about 0.1 from the work; a full career of work about 4.9.

## Interactions
00 §3 tendencies and drift · #133 individual training · #128 weight · #32 wear · #33 injuries · progression (body
decline) · #87 buy-in · #95 coaching influence · #74 tendencies in the sim.

## Questions for Rob
- **Q1.** Continuous drift (decimals, weekly), injuries and weight when they happen? _Recommend yes._
- **Q2.** Two tendency types (body and judgement; Rob 2026-12-03: throws deep and patience are judgement), each moved by age its own way? _Recommend yes; move any
  tendency between types._
- **Q3.** The age table (judgement slowing with age; body faster late; coaching and habit smaller with age)?
  _Recommend yes; numbers to tune._
- **Q4.** A career limit of 6 points from his entry value? **No (Rob 2026-12-03): no career limit; the 1–20 bar is the only bound.**
- **Q5.** Tendency work as a training option (his answer by coachability and ego, up to 0.6 a year toward the chosen end, falling to 0.1 at 33+ (about 4.9 over a career),
  limited by his body)? _Recommend yes._
- **Q6.** A short research pass on real careers (how scramble rates, contact and aggression change with age) to check
  the shapes before the build? _Recommend yes; small._
- **Q7.** Weight acts only through the ratings it changes (speed → scramble and bounce), no separate rule? _Recommend yes._

## Rob's answers (2026-12-03)
- **Q1–Q3, Q5–Q7** yes. **Q4** no career limit.
- Along the way: numbers as sizes with directions in words; two types only (throws deep and patience are judgement; throws deep not tied to arm strength); body tendencies on speed and wear only (no agility, no strength); the direction table approved; tendency work halved (0.6 a year falling to 0.1 at 33+, about 4.9 a career); every player carries every tendency, rating and personality item.
- Q6's research pass runs before the build.
