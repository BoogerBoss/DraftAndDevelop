# Live commentary: feasibility (2026-11-29)

_Follow-ups: the design is proposal #110 (`docs/design/proposals/110-play-events-and-calls.md`); the research behind
its commentary booth is `commentary-systems-review.md`._

Question: can the game have a commentator who calls the live game as you play it?
Short answer: **yes, and the project is unusually well set up for it.** The hard part is not
code; it's the voice (how it sounds) and the writing (how much variety). HANDOFF lists
"presentation/commentary" as open and SCOPE parks it at stage 7, so this is a look ahead, not a
plan to build now.

## 1. What the project already gives a commentator

| Need | Already there | Gap |
|---|---|---|
| What happened on each snap | `PlayRecord` (game.h): down, distance, score, clock, play type, coverage, passer, target, tackler, sacker, interceptor, air yards, YAC, missed tackles, pressure, first down, TD, turnover, foul | none: richer than most commercial games' data |
| Play-by-play text | `Game::log()` (`--game N --log`, the in-game ticker) | plain facts, one style |
| Game and player stats | `TeamStats`, `player_line`, `kicker_line` | season / career stats (management side) |
| Live moments during the snap | `PassPlay::phase()` (dropback, ball in air, after catch, over), `carrier()`, `ball_target()`, `separation(i)`, `throwing()` | no event list for snap, throw, catch, broken tackle, crossing the sticks, TD: the presentation would detect these by watching state change each tick (cheap), or the sim gains a few event types |
| Knowing a moment *before* it shows | **`LookAhead`**: the presentation already runs a copy of the play ahead | only exact for AI-driven bodies; your own stick input can't be foreseen |
| Names to say | `person_name()` returns "qb", "receiver 2" | real generated names come with the people / roster system |
| Keeping it out of the sim | Architecture: presentation reads, never feeds back | commentary must follow the same rule (it can't affect outcomes, rule 19 fairness is safe) |

The LookAhead is the standout: commercial games struggle with commentary that's late. Here, for an
AI play, the commentator can know the catch is coming a fraction of a second early and start
"...and he's got him..." on time.

## 2. Three ways to make the voice

### A. Recorded lines, stitched (Madden / FIFA / College Football)
A voice actor records thousands of lines; the game picks and chains them.
- Scale: College Football 25 reportedly recorded 68,000+ lines over 870 hours, with ~700 player
  surnames recorded one by one. Madden 13: ~82 hours, 9,000+ new lines.
- Best sound quality and emotion.
- **Poor fit here:** decision 2 says the league is generated and *fully renamable*. A recorded
  voice can't say names it never recorded (CFB 26 players complain the announcers skip renamed
  players). Cost is also far beyond a solo budget.

### B. Text lines + local neural text-to-speech (TTS)  ← recommended
The game writes the sentence (templates filled with names, yards, score), and a small speech model
running on the player's PC speaks it.
- Says any name, any number, any team: fits a generated, renamable league perfectly.
- Proven in Unreal: **Kokoro** and **Piper** voice models run offline in UE5. A ready-made Fab
  plugin ("Runtime Text To Speech") wraps both with streaming output; or Claude integrates ONNX
  Runtime + Kokoro directly in C++ (more work, no plugin cost, full control).
- Speed: short sentences synthesise in a fraction of a second, fast enough for between-play talk
  and short in-play calls ("Caught at the 40!"), especially with the LookAhead head start.
- Weakness: less emotion than a real announcer; big moments (a long TD) sound flatter. Mitigations:
  a separate "excited" voice / speed / pitch per intensity, crowd audio carrying the energy, and
  pre-baking the fixed big-moment lines at build time with the best settings.
- Licences to check before shipping: Kokoro is Apache 2.0; Piper's original release is MIT but the
  newer fork is GPL, and each voice model has its own dataset licence.

### C. A language model writing the commentary live (ChatGPT-style)
- Unlimited variety, but: cloud models add 1-3 s of delay plus cost per game and need internet; a
  local model fights Unreal for the GPU; and it can state things the sim didn't do (wrong yards,
  wrong name), which breaks trust.
- **Good use instead:** at development time, to help *write* the template bank (thousands of
  variants), which Rob curates. Nothing runs at game time.

## 3. How it would be built (option B)

1. **Commentary director** (plain C++, outside `sim/`, like the debug view): reads `PlayRecord`,
   game state and stats, picks what is worth saying (priority: TD / turnover > big play > third
   down > routine), remembers what it said recently so it doesn't repeat, and outputs text. Two
   voices: play-by-play and an analyst for between-play colour ("That's the third sack; the right
   tackle is struggling").
   Testable headless: `tune --game 1 --log --commentary` prints the commentary track for a whole
   game, so Rob can read it and judge before any voice exists. Seeded from the game seed so a replay
   says the same thing.
2. **Line bank as data** (`data/commentary/*.json`), like #88's talk templates: situation ->
   2-5 variants with slots ({carrier}, {yards}, {team}). Writing work, not code. No phrasing lifted
   from real broadcasts.
3. **Live calls**: the Unreal director watches the play's phase each tick (snap, throw, catch,
   tackle, sideline, end zone) and uses LookAhead timing for AI plays.
4. **Voice**: TTS in Unreal with a queue (a big moment interrupts small talk; nothing talks over
   the snap), ducked under crowd and hits.
5. Later: crowd reacting to the same events, broadcast cameras, replays (the rest of stage 7).

## 4. Rough size

| Step | Size | Risk |
|---|---|---|
| Director + text track + tests | small-medium | low |
| First line bank (~300 lines) | writing, ongoing | low |
| Live in-play hooks | small | low |
| TTS in Unreal (plugin) | small | medium: plugin's UE 5.8 support and price unverified |
| TTS in Unreal (own ONNX + Kokoro) | medium | medium: packaging, voice quality |
| Making it sound good (prosody, pacing, variety) | open-ended | **high: this is where every sports game struggles** |

## 5. Recommendation

Feasible. If Rob wants an early taste without breaking the stage order: build step 1 only (the
text commentary track in the game log and on-screen ticker). It costs little, uses data that
already exists, and shows whether the writing works before any voice decision. Pick the voice
(plugin vs own integration, which Kokoro / Piper voices) with a short listening test later.

## Sources
- [Vice: can Madden 17 save sports commentary](https://vice.com/en/article/can-madden-17-save-sports-commentary-in-video-games)
- [EA: Madden NFL 13 audio blog](https://www.ea.com/news/madden-nfl-13-audio-blog)
- [Kotaku: taking games commentary beyond repeat performances](https://kotaku.com/taking-games-commentary-beyond-repeat-performances-5514192)
- [SI: Chris Fowler on recording College Football 25](https://www.si.com/college/2024/05/01/chris-fowler-details-recording-calls-ea-college-football-25)
- [Boardroom: College Football 25](https://boardroom.tv/ea-sports-college-football-25-video-game/)
- [EA forums: announcers call wrong name (CFB 26)](https://forums.ea.com/discussions/college-football-26-bug-reports-en/announcers-call-wrong-name/12327887)
- [VGC: EA Sports FC uses an AI version of a commentator's voice](https://www.videogameschronicle.com/news/ea-sports-fc-commentator-lets-ea-use-an-ai-version-of-his-voice-to-record-some-lines-its-revealed)
- [UE forums: offline TTS in Unreal (Piper + Kokoro)](https://forums.unrealengine.com/t/community-tutorial-high-quality-offline-text-to-speech-in-unreal-engine-piper-kokoro/2725350)
- [UE forums / Fab: Runtime Text To Speech plugin](https://forums.unrealengine.com/t/runtime-text-to-speech-offline-cross-platform-tts-51-languages-and-2800-voices-kokoro-support/2283445)
