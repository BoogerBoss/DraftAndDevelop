# Commentary systems: research review (2026-11-29)

Background for #110 part C (the commentator). Three research passes: how sports games build commentary, how games
choose which line to say, and how real football broadcasts are structured. Evidence labels: **[S]** sourced (primary
or developer-quoted), **[P]** practitioner or secondary accounts, **[I]** inference. Voice options are in
`commentary-feasibility.md`.

## 1. How sports games do it

- **Event → ranked hierarchy → line.** Madden's lead commentary designer: an event fires (an interception), the game
  "turns to the hierarchy", and the most significant reading of the situation wins (game-sealing pick > diving pick
  > routine pick). Library around 100–125k lines by Madden 19. [S]
- **Madden 17 rebuild:** logic rebuilt from scratch, lines aware of down, distance, players and game situation;
  lines tagged low → high intensity and close game vs blowout; trigger logic patchable apart from the audio. [S]
- **NHL 15** (the clearest mechanics on record): ~35k lines a year; ~10 variants per situation; 4–6 intensity levels
  for the lead voice; event → condition checks (time, score, star rating) → category → line; **every line in a
  category plays before any repeats**. The hardest events to keep fresh are the most frequent ones. [S]
- **NBA 2K** (widely judged best): commentators record together so lines answer each other; pacing changes with the
  game: loose story threads early, "laser-focused on the outcome" in a close fourth quarter; playoff games bring back
  the season's head-to-heads. Fans complain when long-term memory is missing (a record streak never mentioned). [S]
- **College Football 25/26:** the booth depends on the game's magnitude; Dynasty commentary refers to last season's
  results and current rankings. [S]
- **Out of the Park Baseball's text engine** (documented in its manual; the closest model to ours): 350+ event
  categories called by code; text objects with 300+ `[%token]` placeholders and conditions (e.g. age ≥ 34);
  objects shuffled per category and walked round-robin (no repeats until the list wraps); `usage_chance`,
  use-once-per-inning / per-game, mutually exclusive groups; `(nl)` splits a line into timed beats. Users can edit
  text but **not the triggers** (a limit to avoid). OOTP already has a text-to-speech option. [S]
- **Football Manager:** "hundreds of lines" officially; fan packs add thousands; a fan audio mod uses ~4,900 TTS clips
  with queues, cooldowns and priority. [P]
- Scale for recorded games: 10k–125k lines; commentators record 40–50 hours a year. Text-to-speech removes the
  biggest cost (names recorded one by one, stitching). [S/I]

## 2. Complaints, and the fix for each

| Complaint | Fix used |
|---|---|
| Repetition (the top one, for years) | play all variants before repeating; once-per-game lines; **long lines wear out fastest, short play-by-play is barely noticed** (2K audio director) [S] |
| Wrong or stale facts | lines only claim what their conditions guarantee (Ernest Adams, ex-EA) [S] |
| Late, behind the play | short lines; drop stale lines instead of playing them late [S/I] |
| Talking over the big moment | identify the play, then let the crowd carry it [P] |
| Same tone in every game | intensity tags; game magnitude; blowout vs close [S] |
| No memory | season and career storylines [S] |

## 3. Choosing the line: rule databases

- **Elan Ruskin, GDC 2012 (Valve: Left 4 Dead, TF2, Dota)** [S, speaker notes read in full]:
  - The **query** is every fact at once (event, speaker, his state, his memory, the world's state). Send the whole
    world so writers can add specific rules without new code.
  - A **rule** is a list of criteria (each a ≤ fact ≤ b); all must pass. **Score = number of criteria; the most
    specific matching rule wins**; ties random. Writers think "general case plus exceptions".
  - A **response** holds several variants (picked without repeats); matched rules **write facts back** (said this,
    expires in N s); a **follow-up** sends a new event to another speaker, looked up only when the first line ends,
    so a changed world simply stops the conversation (no interruption system needed).
  - Speed: bucket by event and speaker, test rules most-criteria first; ~50 rules × 8 criteria under 1 µs. 10,000+
    lines in Left 4 Dead. Writers worked in spreadsheets; build in-engine debug tools.
  - Regret: "already said" flags as criteria are clumsy; let a response retire itself.
- **Hades** (shipped data): `RandomRemaining` (shuffle bag), `PlayOnce`, `PlayOnceThisRun`, chance to play, **named
  cooldowns shared across many lines**, required-heard / not-heard lines, queue-or-interrupt. ~21,000 lines. [S]
- **Watch Dogs: Legion attention system:** each request has a type, a priority, the states it may play in and a
  longest wait; stale barks expire and retry later. [S]
- **Text variety:** Tracery grammars, Ink's cycle / shuffle / once-only, RimWorld's weighted conditional rule packs.
  Add a **topic** cooldown, not just a line cooldown, so different wordings of one fact also rest. [P/I]
- **What's worth saying (data-to-text):** StatsMonkey (became Narrative Science) built stories from ~35 **angles**
  (extreme or rare events, thresholds crossed, comparison with expectations, a comeback = low win chance then the
  lead), each with a priority 1–10, importance from **win-probability swing**; the top angle leads, lower ones add
  support. Neural text generators are fluent but choose content badly; template systems with an explicit content
  plan do better. Live-commentary research splits **when to speak** from **what to say**; "when" is the harder one. [S]

## 4. How a real football broadcast works

- **Roles:** play-by-play (PBP) runs the broadcast: score, time, down and distance, who has it and which way, then
  who carried, who tackled, where. The **analyst** explains why, gives opinions on decisions, and **stays quiet when he
  has nothing to add**; finishes before the snap; never talks over a live play. Analysts often have 12–15 s between
  plays. [P]
- **Register:** PBP is clipped present tense ("Hill, the 30, the 20..."), name-first, result expressions; colour is
  full sentences with a cause. Commentary is highly formulaic, which suits templates. [S]
- **Big moments:** pitch and pace rise through the run, jump at the score, then the play is identified and the crowd
  carries it; an analyst talking over a title-winning touchdown drew backlash; silence without saying what happened is
  criticised too. [S/P]
- **Between plays:** situation, matchups, player background (school, hometown, experience), in-game stats, injuries
  (only once confirmed), rules and penalties explained, coaching decisions (4th down, timeouts), drive and score
  summaries. Never guess. [P]
- **Spots and names:** a spot is the defending team's side: "at the Founders' 35"; midfield; inside the 20; first and
  goal from the 6; "fourth and inches", never fractions. Full name on first mention, surname after; describe first and
  name once sure. Left / right usually from the offense's view (not sourced; a design choice). [S/P/I]
- **Pacing:** ~11 minutes of action a game; a play lasts ~4 s; 33–40 s between snaps; ~130 snaps a game. Speech
  ~150–190 words a minute (no football-specific figure). A working budget [I]: live call 10–25 words, analyst slot
  25–40, pre-snap line 8–15, and 10–20 s of each gap left to the crowd.

## Sources
Sports games: [Game Informer, Madden 17](https://www.gameinformer.com/games/madden_nfl_17/b/xboxone/archive/2016/06/08/madden-gets-new-commentators-but-more-importantly-a-new-approach.aspx) ·
[Butler Collegian, Madden hierarchy](https://thebutlercollegian.com/?p=36726) ·
[Vice, Madden 17](https://vice.com/en/article/can-madden-17-save-sports-commentary-in-video-games) ·
[SI, how commentators are programmed (NHL 15)](https://www.si.com/extra-mustard/2014/08/21/how-are-commentators-programmed-sports-video-games) ·
[Game Informer, NBA 2K26 presentation](https://gameinformer.com/preview/2025/08/06/vp-of-development-discusses-presentation-improvements) ·
[NPR, realistic commentary](https://www.npr.org/sections/alltechconsidered/2013/11/18/245974844/calling-the-shots-realistic-commentary-heightens-video-games) ·
[SI, CFB 25 magnitude](https://www.si.com/college/2024/05/02/announcers-ea-sports-college-football-25-depend-on-magnitude-game) ·
[Insider Gaming, CFB 26](https://insider-gaming.com/college-football-26-presentation-updates-include-updated-commentary-new-mascots-and-more/) ·
[OOTP manual: text database](https://manuals.ootpdevelopments.com/index.php?man=ootp23&page=understanding_the_text_database) ·
[OOTP manual: processing text objects](http://manuals.ootpdevelopments.com/index.php?man=ootp23&page=how_the_game_processes_text_objects) ·
[Kotaku, beyond repeat performances](https://kotaku.com/taking-games-commentary-beyond-repeat-performances-5514192) ·
[Ernest Adams, how to write sports commentary](http://www.designersnotebook.com/Columns/102_How_to_Write_Sports_Commen/102_how_to_write_sports_commentary.htm) ·
[Pete Garcin, what story games can learn from sports games](https://www.gamedeveloper.com/audio/opinion-what-story-driven-games-can-learn-from-sports-games)

Line selection: [Ruskin GDC 2012 slides and notes](https://cdn.fastly.steamstatic.com/apps/valve/2012/GDC2012_Ruskin_Elan_DynamicDialog.pdf) ·
[Emily Short on the talk](https://emshort.blog/2012/03/16/gdc-2012-talk-on-dynamic-dialogue/) ·
[Ubisoft, Watch Dogs: Legion attention system](https://toronto.ubisoft.com/watch-dogs-legion-and-the-player-attention-system/) ·
[Sunshine Shuffle dialogue](https://www.gamedeveloper.com/design/deep-dive-creating-seamless-dialogue-for-sunshine-shuffle) ·
[StatsMonkey (AAAI)](https://cdn.aaai.org/ocs/2305/2305-9761-1-PB.pdf) ·
[Diakopoulos, anatomy of a robot journalist](http://www.nickdiakopoulos.com/2014/06/12/the-anatomy-of-a-robot-journalist/) ·
[Wiseman et al. 2017](https://arxiv.org/abs/1707.08052) · [Puduppully et al. 2019](https://arxiv.org/abs/1809.00582) ·
[Ishigaki et al. INLG 2021](https://aclanthology.org/2021.inlg-1.11)

Broadcasts: [NFL.com, calling the game](https://www.nfl.com/news/calling-the-game) ·
[SI, radio vs TV](https://www.si.com/nfl/2013/09/18/nfl-radio-broadcasts-versus-television) ·
[A broadcaster's guide to calling the game](https://www.oocities.org/jleahy142002/calling_the_game.htm) ·
[Science Friday, sports announcer talk](https://www.sciencefriday.com/segments/sports-announcer-talk-linguistics/) ·
[Fox Sports, 11 minutes of action](https://www.foxsports.com/stories/nfl/football-games-have-11-minutes-of-action) ·
[ESPN, time between snaps](https://www.espn.com/blog/nflnation/post/_/id/106608/inside-slant-time-between-snaps)
