# #121 Fans' reactions feed, #122 Community work — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q5 yes; no new backlog item); **built 2026-12-11** (see "As built"; not yet tested). Group 13 (both from #56, nice to have). Both built on what exists; nothing new is
measured. Every number is a placeholder to tune._

## As built (2026-12-11, not yet tested or run)
- **Code:** `mgmt/src/fan_voice.cpp` (`fan_voice.h`); data `data/story/fans.json` (every number a placeholder).
- **#121 fan lines:** after each game week, a fan type whose satisfaction (MG32) moved 4+ points since its last line
  speaks (at most 3 a team-week, biggest first). The cause is the first of the type's cares that happened and agrees
  with the move (a favourite traded or cut, a big signing (public profile 6+ in the last 7 days), a 3-game streak,
  ticket or concession prices 5 % over the reference, a new facility), else the results. No effect. Moves of 8+ also
  reach the news feed (kind `fans`); every line is in `fan_lines` and `franchise-story.json`.
- **Talk radio:** for your team after each game (dated the Monday): 3 calls plus one for each fan type 15+ from 50,
  up to 5; loudest types first (distance from 50 x (0.5 + share)); the topics cycle game, player (the team's best
  known), decision (its latest move this week); mood happy at 60+, angry at 40 or less.
- **#122 players' community work:** each in-season week a Content or Happy player holds an event at 0.5 % x (1 + 0.12
  x (max(loyalty, media) - 10)), 0.3-2.2; #6's Community favourite also records one. Each: the news (kind
  `community`), his #56 post, goodwill for this season and next.
- **The club programme:** `set_community_programme` run | skip | staff (default). At the offseason programme's end
  (#49's slot is not built, so this is its own step) a team that runs it holds 2 events, Family and Core satisfaction
  +3 (fading as fan moods do), players with loyalty or media 13+ get "The club's community work" (+1.0, 8 weeks).
  The staff run it when Family + Core are 48 %+ of the base or the owner's motive is 6 or lower (Pride). The players'
  offseason time cost is not modelled.
- **Community club identity:** culture.cpp's identity rules with a fit of 0.2 + 0.2 (programme ran) + 0.05 a players'
  event this season (capped at 1).
- **Goodwill:** fans' confidence falls 30 % less for a community player's own negative or cryptic star post. The other
  bad news named in Q5 (#107 benching, #83 suspension) has no fan-confidence effect today, so there is nothing yet for
  goodwill to soften there.

## What exists today (at approval)
- **Fans (06 O7, MG32):** seven fan types (Hardcore, Core, Family, Fair-weather, Corporate, Casual, International),
  each with its own mood and fan confidence, moved by results, moves, prices, stars and facilities; they drive
  tickets (#105), merchandise and home atmosphere.
- **#56 player posts:** a post is the public face of something that already happened, with no second effect.
- **#6's "Community favourite"** upside event: a Happy player with media 12+ (or a cast member) gives fans +2 and
  media +2 approval.
- **#49:** offseason programme slots; a sponsor can take one for its events, and a growing Family and Core base can
  bring one for community events (C18).
- **#55** suggested talk radio and fan call-ins as the fans' voice.

## #121 Fans' reactions feed
1. **The fans' voice is the face of their mood** (Q1): when a fan type's mood moves notably (a trade of a favourite, a
   signing, a losing streak, a price rise, a new stadium, a benching under #107), a short line in that type's voice
   appears: Hardcore "Trading our captain for picks? Unreal.", Corporate "The new suites are worth it.", Family
   "Tickets went up again." Same rule as #56: **no extra effect**, the mood already moved.
2. **Where:** News (#118's Voices group), the fans part of your team's business view (06), and any team page (their
   fans react too).
3. **Talk radio, Monday mornings** (Q2): after each game, a short call-in recap for your market: 3–5 calls, the
   loudest fan types first, each a line on the game, a player or a decision. It tells you which fans are unhappy
   before it shows in renewals (#105).
4. **Volume:** a few lines per team-week, more around big moves; only notable mood moves make a line.
5. **Fog:** the lines are public (other teams' fans too); the fan-type moods behind them stay your business staff's
   numbers.

## #122 Community work
1. **Players' own community work** (Q3): #6's Community favourite widens into a small set of events (a youth camp, a
   hospital visit, a charity drive), more often from players with high **loyalty** or **media**, and only while
   Content or Happy. News and #56 posts carry them.
2. **A club community programme** (Q4): in an offseason programme slot (#49), you can run community events (or let
   the business staff choose). It costs the slot (and players' offseason time, like a sponsor's event), and gives:
   - a small lift for **Family and Core** fans;
   - over seasons, the earned identity **"Community club"** (05 S8; earned, never declared);
   - a small morale plus for players with high loyalty or media who take part; others shrug.
3. **Goodwill** (Q5): fans remember a player's community work. When he has bad news (a #107 benching, a #83 league
   suspension, a public break, #6), fans' confidence drops a little less for him, for a season or two. It never hides
   anything; it only softens the fans' reaction.
4. **Volume:** a few events per team a season; your programme adds one or two.

## AI teams
Their players do community work by the same odds; AI business staff use the programme slot by their owner's and
market's leanings.

## Soak checks
- Fan lines a team-week: a few; every line traceable to a mood move.
- Community events per team a season: about 2–6; "Community club" identity held by a handful of teams.
- Goodwill never more than a small share of a fan-confidence drop.

## Interactions
06 O7 fan types · MG32 fan confidence · #105 season tickets · #104 stadium · #107 and #83 discipline · #56 posts ·
#55 reporters · #118 news filters · #6 upside events · #49 programme slots · 05 S8 team identity.

## Not in scope
New fan mechanics; fan mood rules themselves.

## Rob's answers (2026-12-01)
- **Q1–Q5** yes. Fan days at camp: not a backlog item.

## Questions for Rob
- **Q1.** #121: fan lines in each fan type's voice as the face of their mood, with no extra effect? _Recommend yes._
- **Q2.** #121: a Monday talk-radio recap for your market after each game? _Recommend yes._
- **Q3.** #122: players' own community work, from loyalty and media, while Content or Happy (widening #6's
  Community favourite)? _Recommend yes._
- **Q4.** #122: a club community programme in an offseason slot, lifting Family and Core fans and earning a
  "Community club" identity over seasons? _Recommend yes._
- **Q5.** #122: goodwill softens fans' reaction to a community player's later bad news, for a season or two?
  _Recommend yes._
