# #56 Players' posts and reactions — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q6 yes); **built 2026-12-11** (see "As built"; not yet tested). Nice to have, group 13 (Rob 2026-11-24); brought up to date with
#101, #107 and #118. Group 7's last outward item, after #63 (rumours) and #55
(reporters). Kept small. Every number is a placeholder to tune. Built on #6 (public breaks), #88 C (public words), #5
(ties), #87 (morale), #63 (public rumours), #55 (reporters), MG32 (fans)._

## As built (2026-12-11, not yet tested or run)
- **Code:** `mgmt/src/posts.cpp` (`posts.h`); data `data/story/posts.json` (every number a placeholder, as this proposal
  says). State `World::social` (posts, the line per team, role memory, soak counters). Hooks: `voices_daily` after the
  news scan, `voices_week` after each team's fans week, `voices_season_end` before the identities (franchise.cpp).
- **Part A triggers (from the transaction log, daily):** signed / claimed, drafted, traded (his post, his friends'
  farewells on the old team, a friend or captain welcoming a star), cut (his post and his friends' farewells),
  extended, Pro Bowl / All-League, back from injured reserve, #6 breaks in a public form (speaks out, criticises a
  teammate, demands a trade publicly: the break itself as the post, a headline, #6's effects only), a team fine a
  high-ego player (15+) complains about. Weekly after a game: a big win (14+, up to two posts), promoted to starter,
  benched. Mondays: a friend in free agency ("come home"; once a pair a season). Season end: the champions and the
  playoff exits.
- **Who and how:** odds per trigger x (1 + 0.12 x (media - 10)), 0.15-2.2. Tone: Happy / Content positive, Unsettled
  neutral, Unhappy or worse cryptic at media 12+ (else quiet); his own exit negative when Unhappy with ego 14+; a
  farewell cryptic when the poster's tie with the decision-maker is -15 or worse.
- **Part B:** cryptic / negative posts (not breaks) are #63 public hints (a rumour, source "player", likelihood 0.35);
  praise (a positive post naming someone) is a +4 Good reason on the praised man's tie with the poster; a star's
  (public profile 8+) post about his own team nudges fan confidence +-0.3 (the negative softened by #122 goodwill);
  breaks and big-name moves (a star's) reach the headlines (`NewsItem` kind `post`). No morale effect from the post.
- **Q6 the social media line:** `set_social_line` (open | careful | locked; before the season only; Careful by
  default, AI teams stay Careful). Open: cryptic odds x1.3, positive fan buzz x1.25, high-media players (14+) get the
  standing reason "The open social media line" (+0.5). Locked down: cryptic odds x0.5, buzz x0.75, a post against the
  team is an infraction (a $10,000 team fine logged as `conduct_fine` "social_media: ...", the "fined" mood reason;
  internal, no media incident), high-media or high-ego players (14+) chafe ("The locked-down social media line", -1.0).
- **Part D:** `posts_feed` (News -> Posts, "My team" / "League"), `player_posts` (his page), the proto's League ->
  Voices screen and player page Posts tab, `FrontView::voices`, `franchise-story.json` `posts`.
- **Not built (their systems don't exist yet):** #101 follow alerts, #118's Voices filter (the news items carry kind
  `post` for it), #55 reporters as people (major posts go straight to the headlines instead), #107's benching and
  decision card for the infraction, AI teams choosing a line by coaching style, milestones as a trigger.

## Where things stand (at approval)
- **Nothing built** (before 2026-12-11). 05 lists players' posts as "later". The backlog line: players react publicly to trades,
  signings, benchings, contracts and results, by personality and morale; posts feed news, morale, ties and fans.
- **Already designed elsewhere:** #6's **public break forms** (speaks out to the media, criticises a teammate, public
  trade demand; media 13+ picks public forms), #88 C's public words, #63's "players" as a later public source.

## Principles
- **A post is the public face of something that already happened.** It never starts from nothing, and it never
  carries a second effect for something another system already counts.
- **Who posts and how:** the **media** trait sets how often he posts; morale, ego and his ties set the tone.
- **Small.** A short templated line each; flavour first, with a few small effects through existing channels.
- **The same for every team.**

## Part A: what triggers a post
| Event | Typical posts |
|---|---|
| **His own move** (signed, traded, cut, extended, drafted) | "Grateful for 5 years, Columbus" · "Let's work, Denver" |
| **A teammate's move** (a friend traded or cut, a big signing) | farewell to a friend; welcome to a newcomer |
| **Results** (a big win, a playoff exit, a milestone, an award) | celebration; "We'll be back" |
| **Role** (benched, promoted to starter, returned from injury) | "Back where I belong" · a cryptic post after a benching |
| **A #6 public break** (speaks out, criticises a teammate, public trade demand) | **the break itself, shown as a post** |
| **A friend in free agency** (a Good or Close tie) | "Come home, brother" |
| **Team discipline** (#107: a benching, which is public) | a cryptic post or an apology; a high-ego player may complain about a fine, which makes it public |

Only players with a real reason post. A Happy player posts positively; an Unhappy one with a high media trait may post
something cryptic.

## Part B: what posts do
| Post | Effect | Through |
|---|---|---|
| **#6 public breaks** | exactly #6's effects (no extra) | #6, #5, #87 |
| **A cryptic or negative post** | a **public hint** for #63 ("Cryptic post after his benching"): the public may read it as trouble | #63 public rumours, as the "player's camp" source |
| **Public praise of a teammate or coach** | a small Good reason on their tie | #5 |
| **A star's positive or negative post about the team** | a small nudge on fan confidence | MG32 |
| **"Come join us"** to a friend in free agency | **nothing new**: the friend tie already raises his interest (#5) | — |
| **Any post** | reporters can pick it up as a headline (#55) | #55 |
- **Posts don't move morale by themselves:** morale already moved from the event; the post just shows it.
- **No discipline chore:** criticising the team publicly is already #6's break with its decision card (Talk, Promise,
  fine). Ordinary posts never ask anything of you. If you set a social media line in the code of conduct (Q6), a
  post against it is an infraction under #107 like any other.

## Part C: how often
About **2–5 posts a team-week** in season (more around trades, cuts and the deadline), mostly positive or neutral;
negative posts rare and nearly always tied to a #6 break or a cryptic hint. Players with a low media trait rarely post.

## Part D: what you see
- **News → Posts:** a feed of short lines with the player's name, filters "My team" and "League". Major posts (#6
  breaks, big-name moves) also reach the headlines.
- **Player page:** his recent posts.
- **Following (#101):** posts by a player or team you follow arrive with their other FYI alerts (big ones only:
  moves, breaks, cryptic posts).
- **News filters (#118):** Posts is one of the feed's kinds.
- **No to-do items and no new screen.**

## Part E: AI teams
The same rules. AI GMs read public posts like any public news (a cryptic star post is a #63 hint for them too).

## Soak checks (placeholders)
- Posts a team-week: about 2–5; share negative: about 10–20 %.
- Every negative post traceable to a reason (a break, a benching, a friend cut).
- Fan-confidence movement from posts: a small share of the total.

## Build notes
- A post store (day, player, trigger, tone, text) filled from existing events: transactions, results, role changes,
  #6 breaks, friends' free agency.
- Odds per trigger by the media trait; tone from morale, ego and ties; templated lines in data.
- Hooks: #63 public hints, #5 small reasons, fan confidence, #55 headlines.
- Exports: the Posts feed and player page posts.

## Rob's answers (2026-12-01)
- **Q1–Q6** yes, including the social media line in the code of conduct (#107). Backlog: #121 fans' reactions
  feed, #122 community work.

## Questions for Rob
- **Q1.** Posts only react to real events, never posted at random? _Recommend yes._
- **Q2.** The media trait sets how often a player posts; morale, ego and ties set the tone? _Recommend yes._
- **Q3.** #6's public breaks appear as posts, so there's one public face and no second system? _Recommend yes._
- **Q4.** Small effects through existing channels only: cryptic posts as #63 public hints, praise as a small tie
  reason, stars' posts nudging fans, reporters picking them up; no morale effect from the post itself?
  _Recommend yes._
- **Q5.** A Posts feed in News and on player pages, alerts for followed players and teams (#101), no to-do items?
  _Recommend yes._
- **Q6 (new, from #107).** A **social media line in the code of conduct** at camp: Open · Careful · Locked down.
  - **Locked down:** fewer cryptic posts and public hints, and a post against the team becomes an infraction with a
    code line (fine and benching, #107); but less fan buzz, and high-media and high-ego players chafe (a standing
    morale reason, #107 point 5's rule).
  - **Open:** more fan buzz, high-media players happy; more cryptic posts and public hints for rivals and reporters.
  - **Careful** (default): in between.
  _Recommend yes, small; it replaces the old "team social media policy" backlog suggestion._

## Suggested backlog items
- ~~Team social media policy~~ now Q6, in #107's code of conduct.
- **Fans' reactions feed** (backlog #121): fans reacting to moves and results, with #55's talk radio suggestion.
- **Community work** (backlog #122): players' charity and community events (a camp, a hospital visit), posted and in the news, a
  small lift for fans and the club's reputation, more for high-loyalty players; a counterweight to the negative news.
