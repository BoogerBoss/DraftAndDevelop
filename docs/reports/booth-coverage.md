# Booth coverage and vocabulary (booth plan 2b)

Logs: season5.jsonl; 240 games. Target spacing between hearing the same variant: 3 games (Rob 2026-12-11: 3 by default; --spacing sets it); hot: an optional line more than 2 times a game. Every rule's row is in `booth-coverage.csv` (sortable).

1014 rules, 3296 variants (3.3 a rule).

| Status | Rules |
| --- | --- |
| live | 917 |
| shadowed | 49 |
| blocked | 0 |
| dead | 41 |
| dormant | 7 |

**Hot:** 15: `tally.score` (6.254/game), `tally.qb` (4.612/game), `tally.drive` (4.554/game), `pers.heavy` (4.45/game), `injup.back` (3.771/game), `tally.rush` (3.408/game), `tally.catch` (3.379/game), `inj.down.contact.away` (3.167/game), `tally.tackles` (2.642/game), `injup.out.sub` (2.525/game), `bd.cov.soft` (2.45/game), `bd.run.scheme.big` (2.25/game), `verdict.who.again` (2.233/game), `an.contested` (2.171/game), `verdict.repeat.who` (2.079/game)

**Tie-heavy:** 85: `pre.second.behind.after_spot` (2.758/game), `call.pass.incomplete.pressured` (2.308/game), `call.pass.short.yac` (2.288/game), `pre.two_minute` (2.225/game), `call.run.bounce` (2.008/game), `call.pass.screen.route` (1.946/game), `res.first.goal` (1.738/game), `call.pass.missed` (1.613/game), `flag.seen.downfield.who` (1.454/game), `call.pass.quick_side` (1.446/game), `pre.second.behind` (1.337/game), `flag.seen.downfield.target` (1.279/game), `call.pass.dropped` (1.146/game), `call.pass.medium` (0.988/game), `more.qb.day.blitzed` (0.792/game), `pre.red_zone` (0.733/game), `call.pass.pa` (0.708/game), `call.pass.pressured` (0.671/game), `call.pass.short_of_line` (0.642/game), `an.blitz.beaten` (0.521/game), `pre.first.long.cost` (0.417/game), `seg.q3.follow.pass` (0.408/game), `call.pass.dropped.third` (0.396/game), `pre.blowout` (0.392/game), `call.run.stuffed.goal` (0.375/game), `seg.q1.follow.rush` (0.367/game), `seg.q3.follow.rec` (0.367/game), `call.sack.unblocked` (0.358/game), `an.third.stop.punt` (0.35/game), `seg.half.rush2` (0.342/game)

**Padded:** 251 rules have a condition that held in more than 95% of evaluations.

**Writing worklist:** 0 rules need 0 more variants for a 3-game spacing. Top 25:

| Rule | Said a game | Variants | Needed | Median repeat gap (games) |
| --- | --- | --- | --- | --- |

**Optional events gone silent** (no line said, by reason):

| Event | Raised | none fit | resting | chance | worn | angle repeat |
| --- | --- | --- | --- | --- | --- | --- |
| Read | 25661 | 23306 | 0 | 1681 | 0 | 0 |
| Personnel | 18796 | 10026 | 0 | 6629 | 0 | 0 |
| Analyst | 23991 | 7698 | 9 | 3338 | 97 | 0 |
| AnalystMore | 12629 | 8675 | 0 | 1197 | 29 | 0 |
| ClockNote | 5399 | 3843 | 0 | 605 | 0 | 0 |
| Tally | 9445 | 3051 | 0 | 379 | 0 | 0 |
| Result | 28970 | 3114 | 0 | 0 | 0 | 0 |
| KickDecision | 2791 | 2642 | 0 | 0 | 0 | 0 |
| Story | 4465 | 1229 | 7 | 0 | 0 | 0 |
| Interview | 1639 | 713 | 0 | 259 | 0 | 0 |
| KickFollow | 1190 | 498 | 0 | 125 | 0 | 0 |
| StoryFollow | 1167 | 437 | 0 | 159 | 0 | 0 |
| Angle | 2480 | 176 | 8 | 191 | 1 | 8 |
| KickSetup | 795 | 203 | 0 | 179 | 0 | 0 |
| Momentum | 1154 | 202 | 0 | 134 | 0 | 0 |
| SegmentStats | 720 | 155 | 0 | 164 | 0 | 0 |
| InjuryUpdateFollow | 774 | 50 | 0 | 214 | 0 | 0 |
| CoachInterview | 480 | 214 | 0 | 0 | 0 | 0 |
| OpenStakes | 240 | 156 | 0 | 0 | 0 | 0 |
| Note | 1342 | 144 | 0 | 0 | 0 | 0 |
| TimeoutFollow | 380 | 9 | 0 | 130 | 0 | 0 |
| NoteFollow | 265 | 0 | 0 | 132 | 0 | 0 |
| Decision | 642 | 15 | 0 | 97 | 0 | 0 |
| Verdict | 2346 | 18 | 0 | 64 | 28 | 0 |
| SegmentFollow | 1287 | 104 | 0 | 0 | 0 | 0 |
| PenaltyVerdict | 259 | 62 | 0 | 2 | 0 | 0 |
| TimeoutsLeft | 220 | 0 | 0 | 61 | 0 | 0 |
| InjuryFollow | 57 | 12 | 0 | 25 | 0 | 0 |
| MomentumFollow | 33 | 0 | 0 | 12 | 0 | 0 |
| FlagResult | 2452 | 7 | 0 | 0 | 0 | 0 |
| Sifted | 286 | 0 | 0 | 0 | 0 | 3 |
| Follow | 4 | 0 | 0 | 2 | 0 | 0 |

**By file:**

| File | live | shadowed | blocked | dead | dormant |
| --- | --- | --- | --- | --- | --- |
| 10-presnap.json | 65 | 1 | 0 | 0 | 0 |
| 20-pass.json | 51 | 4 | 0 | 0 | 0 |
| 21-run.json | 41 | 0 | 0 | 0 | 0 |
| 22-details.json | 40 | 0 | 0 | 0 | 1 |
| 30-result.json | 21 | 1 | 0 | 0 | 0 |
| 32-today.json | 18 | 0 | 0 | 0 | 0 |
| 33-tally.json | 7 | 0 | 0 | 0 | 0 |
| 40-analyst.json | 100 | 1 | 0 | 1 | 1 |
| 41-analyst-more.json | 18 | 0 | 0 | 0 | 0 |
| 42-breakdowns.json | 36 | 0 | 0 | 0 | 0 |
| 50-angles.json | 20 | 0 | 0 | 2 | 0 |
| 52-sifted.json | 7 | 0 | 0 | 1 | 0 |
| 55-people.json | 16 | 0 | 0 | 2 | 0 |
| 56-records.json | 29 | 0 | 0 | 0 | 0 |
| 56-stories.json | 50 | 9 | 0 | 9 | 0 |
| 57-numbers.json | 33 | 0 | 0 | 0 | 0 |
| 58-roster.json | 26 | 1 | 0 | 3 | 0 |
| 59-league.json | 70 | 1 | 0 | 10 | 3 |
| 60-kicks.json | 58 | 8 | 0 | 5 | 0 |
| 70-flags-segments.json | 55 | 11 | 0 | 5 | 0 |
| 72-referee.json | 35 | 8 | 0 | 0 | 0 |
| 74-game-management.json | 36 | 1 | 0 | 2 | 1 |
| 76-reads-callbacks.json | 17 | 1 | 0 | 0 | 0 |
| 77-payoffs.json | 13 | 1 | 0 | 0 | 0 |
| 78-injuries.json | 26 | 1 | 0 | 0 | 0 |
| 79-momentum.json | 10 | 0 | 0 | 0 | 0 |
| 80-interviews.json | 19 | 0 | 0 | 1 | 1 |
