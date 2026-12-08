# Booth fix pass: the week 14 Q1 review (2026-12-08)

Checked against a regenerated Q1 of week 14, Forge at Skyline, from the current build:
`docs/sample-booth-w14-q1-v10.txt` (`leaguesim --booth 13`). Your review was of v6, so its play-by-play is a different
game from this one. Where an item's situation doesn't come up in this Q1, a test plays it over 20–30 games instead.

Status: **fixed**, **not reproducing** (it was already fixed before this pass), or **deferred** (with the reason).

## 1. Accuracy

| Item | Status | What changed |
|---|---|---|
| Drive tally "about forty-five in six plays" | fixed | The tally read the spot *before* the last snap and counted every record, flags included. A drive is now net yards from its start to the spot after the play, penalties in, over the snaps that count, said exactly ("fifty-four yards", never "about"). A flag before a drive's first snap now counts too: in v10 the drive that began at the Forge 12 with a false start is "five plays, forty-nine yards". Tests: your drive (6 plays, 54 yards) and a drive that opens with a false start. |
| "Short of the sticks" after an incompletion | fixed | The result lines that follow any play no longer say it; "short of the sticks" only follows a completion or a run. Test over 30 games. |
| "Sacked!" then still third and two | fixed | The sim records some sacks at no loss (the quarterback stepped up and was brought down at the line). Those now get a no-loss call ("Down at the line, no loss"). Test: every 0-yard sack, except a strip-sack, gets it. |
| "Gets the Skyline to" / "is up to" after a loss | fixed | Those verbs only follow a gain; the running-total lines say "has". Test over 30 games. |
| Box: "nine", then "eight or more" | not reproducing | Fixed in v7 (one box count per play). |
| "Just over ninety-five" for 97 | fixed | A man's yards are exact under 100 ("ninety-seven"). |
| "Will start sending more than four" after a blitz | fixed | The booth counts each defense's blitzes; the lines split into "hasn't blitzed yet" and "has already sent extra" versions. |
| "the forty-four" with no side | fixed | Between the 35s the side is always said ("the Forge forty-four"). |

## 2. Call and analysis agree

| Item | Status | What changed |
|---|---|---|
| "Fights for it" vs "no chance to play it" | fixed | Harmon's open-receiver read on a third-down catch needs an uncontested catch; a contested one has its own lines. Test. |
| Excited call on a failed fourth down | fixed | A fourth-down play that comes up short gets a stop call, and Harmon talks about the stop. Test over 30 games. |
| "That's ball security" on a fumble | fixed | "That's a ball-security lesson." |

## 3. Context and references

| Item | Status | What changed |
|---|---|---|
| The open | fixed | Line 1: the stadium, the week, home and away. Line 2: the stakes (from the standings), with the sellout folded in. The stadium is no longer named again in the place story two lines later. |
| "A Skyline surge" with nothing behind it | fixed | Momentum lines need three good snaps in a row that the viewer saw (first downs, big gains, takeaways, sacks, stops). |
| "Whatever the records say…" | fixed | Removed. |
| "A yard or two keeps…" not right after the result | fixed | A set-up that leans on the line before only plays if that line came immediately before it. Test. |
| "First and ten for Ingram" | not reproducing | Fixed in v7. |

## 4. Repetition

**4a, team names: done in two phases.**

Phase 1 (`tools/commentary/team_forms.py`):
- Every "the {team}" was given a token by its place in the sentence:
  - `{off.s}`: a subject whose verb agrees with a plural;
  - `.v`: a subject whose verb is the same either way ("will", "won");
  - `.o`: an object after a preposition or verb;
  - `.t`: a tag or fragment;
  - `.a`: attributive;
  - `.p`: possessive;
  - `.d`: a call's tag that can be dropped ("Touchdown {off.d}!").
- A capital base starts the sentence.
- 1,825 names were placed: 737 s, 212 v, 458 o, 180 t, 211 a, 27 d.
- 174 were left for review, in `docs/reports/team-forms-review.txt`. Those stay "the {team}" (always the nickname) until placed by hand.
- 26 line files changed.
- I hand-fixed 26 that the script placed wrongly. Examples: "against {def.o} rush" became `.a`, "than {off.o} could block" became `.v`, and "With the lead, {off.o} want…" became `.s`.
- **Byte-identical check:**
  - Three full AI games (`tune --booth 3`) are byte-identical between the old wording and the new tokens.
  - Week 6 (`leaguesim --booth 5`) is byte-identical.
  - Week 14 is byte-identical through the whole of Q1 up to the end-of-quarter scores from elsewhere. That line differs between builds because management plays the day's other games on a thread pool, so which finals exist at the Q1 break depends on timing. That is not the text.
  - Two template readers had to learn the tokens before the check passed: the phrase-family matcher, and the "long line" word count.

Phase 2 (the booth picks the form):
- **Repeats:** never the same form for the same team on consecutive lines when another form is allowed.
- **"They" / "them" / "their":** only when the line before (or earlier in the same line) had this team as its subject, and no other team was named since. That includes teams outside the game ("a loss to the Freedom").
- **The city:** every fifth mention or so, or instead of a nickname said on the line before. Never in `.s` (no template carries both verb forms yet), so never "Pittsburgh have".
- **Left out:** a touchdown or first-down call drops the team every other time ("Touchdown!").
- **The game's last word names the winner:** "The Skyline win it", not "They win it".
- **Week 14, the whole game:**

  | Team | Nickname | City | Pronoun | Left out |
  |---|---|---|---|---|
  | Skyline | 88 | 22 | 7 | 1 |
  | Forge | 100 | 22 | 10 | 2 |

  Q1 alone: Skyline 27 nickname, 5 city, 4 pronoun, 1 left out; Forge 25, 6, 2, 0. ("the Forge" in the text also counts field spots like "the Forge thirty-six", which aren't rotated.)
- **Grep, city name + plural verb:** none in the week 14 game. The test checks it over 20 games. It allows "make Boston stop it" and "lets Philadelphia run", where the verb is a bare infinitive.

**4b, phrase families: done.**
- `data/commentary/00-families.json` lists each family's pattern and rest in snaps:
  - "If I'm…" 15, "Watch…" 12, "Flag before the snap" 6;
  - the breakup idea 40, college ties 25, the draft angle 400 (one a game), standings 65;
  - "third down" 1, after-contact 1, "take a shot" 2, surge 2, "holding his…" 20.
- A resting line is passed over for anything fresh.
- If nothing fresh fits, the analyst, angles, stories, notes and tallies stay silent. The live call, the result, the flag and an answer to a hand-off still speak.
- False starts have more variants, a crowd version for the visitors after a crowd note, and a "you don't see that at home" version.
- **Deferred: the last 4b item.** Your paste ends at "Yardage", and the second paste didn't repeat it.

**4c, facts:**
- Standings: once a half (65-snap family rest). It isn't per team. Later updates only when the standings change was not built, because the booth doesn't get mid-game standings changes.
- Draft angle: once a game.
- No two angle lines about the same man within two snaps.
- A man's running total is only said again after 15 more yards.
- The breakup analysis concept rests 40 snaps.
- Injuries: "holding his…" rests 20 snaps. **Deferred:** varying the body part, because the injury data gives one body part per injury.

**4d, restating:**
- Rules can carry a `restates` tag. A rule is skipped when the line before (or an earlier line on the snap) carried the same tag.
- The referee's yards carry `penalty_cost`, so the "the penalty cost them" set-up doesn't follow the referee.
- Surge, after-contact, "take a shot" and "third down" can't come back to back (their families).
- The stadium is named once in the open.

## 5. Structure

| Item | Status | What changed |
|---|---|---|
| Fumble with no result line | fixed | Every turnover gets a result line: who has it and where, with the score when it matters. Test over 30 games. |
| Coach interview in the pre-kick pile-up | fixed | It waits for the first lull after the opening drive, in the first half. |
| "hangs on on the left" | fixed | A small word doubled where a slot meets the template is caught ("on, on" becomes one). |

## 6. Predictions and open threads

**How payoffs work:**
- A line with `"setup": {"kind": K, "who": TOKEN}` opens a thread when it's said.
- After every play, the booth checks each open thread against the play and sets a `payoff_*` fact when it's settled.
- A rule in `77-payoffs.json` with `"pays": K` speaks on that fact.
- A thread pays off at most twice.

**Before this pass:** a tested replacement (a stop, a sack, a pick or a breakup, or beaten for 10+), a man playing hurt (a 10+ run), and the crowd (the visitors' second false start).

**Added (all inside the existing payoff system, no new store):**

| Thread | Setup | Payoff |
|---|---|---|
| Play-action on a short down | `pa_call` | Called next snap: it worked / the defense held |
| "Probably a punt" | `punt_call` | They went for it instead |
| "One stop and…" | `stop_call` | They were stopped on that fourth down |
| The coach's plan in the interview | `plan_run` / `plan_pass` | His first three snaps went the other way |
| A tested man never tested | `tested` | Closes quietly after 30 snaps ("quiet day so far"), only if he hasn't touched the ball. That fixes a v10 line that called Chapman quiet right after two catches. |
| An in-game injury | — | Not reproducing: every one gets its update ("back from the medical tent", "done for the day"). In v10 that's Weber, Fleet and Chatman. |

**Not covered:** a man the other side was "going to test" who is on *offense* (Chapman, the tight end) has no payoff for a good day. The thread just stays open.

## 7. Names (report only, not built)

- **Player names:** `PlayerGenerator::identity` (mgmt/src/generator.cpp:212–257) builds them from `data/players/names/names.json`, about 5,000 surnames from a root and a suffix.
- **The existing check:** `sound_alike` (generator.cpp:190–198) only compares teammates, at generation time.
- **Unchecked:** staff names (staff.cpp:173), agents and the league office. Draft prospects have no team yet. Caldard / Dalward passes the existing check.
- **What's feasible:** a per-game check where the broadcast resolves names (mgmt/src/booth_feed.cpp:605 and :1068, the `last_name` lambdas):
  - on the ~50 players on the field;
  - a shared opening (or 4-letter prefix), or edit distance ≤ 2 on names of 6+ letters;
  - the booth then uses the first initial or the full name for one of the pair;
  - a rhyme rule (same ending, same syllable count) only within a game.
- That changes only what the booth says, not the league data.

The line linter (`tools/commentary/lint_lines.py`) is clean. It now reads the team form tokens, and the new false-start variants all mention the flag (P9).

## Tests added or extended (commentary/tests)

All 46 booth tests pass.

- **The drive tally:** your drive (6 plays, 54 yards, "fifty-four yards", never "about"), and a drive that opens with a flag.
- **The week 14 review, 30 games:**
  - loss verbs;
  - incompletion results;
  - stopped fourth downs;
  - no-loss sacks;
  - the contested third-down read;
  - the "penalty cost" set-up never right after the referee;
  - a result line on every turnover;
  - payoffs only when settled;
  - the quiet-day payoff only for a man who hasn't touched the ball (the Chapman fix; no test of its own yet);
  - the "If I'm…", "Watch…" and draft-angle rests.
- **Team names, 20 games:**
  - the city never with a plural verb;
  - a pronoun only right after its team;
  - "They" capitalised;
  - no stray space where a name was left out;
  - all four forms used, and the nickname most.
- **Rules:**
  - phrase families rest across rules and variants;
  - `restates` blocks a line that repeats the one before.
